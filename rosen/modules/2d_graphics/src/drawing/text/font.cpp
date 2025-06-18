/*
 * Copyright (c) 2023-2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "text/font.h"

#include "impl_factory.h"
#include "impl_interface/font_impl.h"
#include "text/font_mgr.h"
#include "utils/log.h"

#include "skia_adapter/skia_font.h"

#include "modules/skshaper/include/SkShaper.h"
#include "modules/skunicode/include/SkUnicode.h"
#include "src/core/SkLRUCache.h"
#include "include/private/SkMutex.h"
#include "include/core/SkSpan.h"

#include <hb.h>
#include <hb-ot.h>

namespace OHOS {
namespace Rosen {
namespace Drawing {
template <typename T,typename P,P* p> using resource = std::unique_ptr<T, SkFunctionWrapper<P, p>>;
using HBFace = resource<hb_face_t, decltype(hb_face_destroy), hb_face_destroy>;
using HBFont = resource<hb_font_t, decltype(hb_font_destroy), hb_font_destroy>;

class HBLockedFaceCache {
public:
    HBLockedFaceCache(SkLRUCache<uint32_t, HBFont>& lruCache, SkMutex& mutex)
        : fLRUCache(lruCache), fMutex(mutex)
    {
        fMutex.acquire();
    }
    HBLockedFaceCache(const HBLockedFaceCache&) = delete;
    HBLockedFaceCache& operator=(const HBLockedFaceCache&) = delete;
    // Required until C++17 copy elision
    HBLockedFaceCache(HBLockedFaceCache&&) = default;
    HBLockedFaceCache& operator=(HBLockedFaceCache&&) = delete;

    ~HBLockedFaceCache()
    {
        fMutex.release();
    }

    HBFont* find(uint32_t fontId)
    {
        return fLRUCache.find(fontId);
    }
    HBFont* insert(uint32_t fontId, HBFont hbFont)
    {
        return fLRUCache.insert(fontId, std::move(hbFont));
    }
    void reset()
    {
        fLRUCache.reset();
    }
private:
    SkLRUCache<uint32_t, HBFont>& fLRUCache;
    SkMutex& fMutex;
};

static HBLockedFaceCache get_hbFace_cache() 
{
    static SkMutex gHBFaceCacheMutex;
    static SkLRUCache<uint32_t, HBFont> gHBFaceCache(100);
    return HBLockedFaceCache(gHBFaceCache, gHBFaceCacheMutex);
}

hb_bool_t skhb_glyph(hb_font_t* hb_font, void* font_data, hb_codepoint_t unicode, hb_codepoint_t variation_selector,
    hb_codepoint_t* glyph, void* user_data)
{
    Font& font = *reinterpret_cast<Font*>(font_data);
    *glyph = font.UnicharToGlyph(unicode);
    return *glyph != 0;
}

hb_bool_t skhb_nominal_glyph(hb_font_t* hb_font, void* font_data, hb_codepoint_t unicode, hb_codepoint_t* glyph,
    void* user_data)
{
  return skhb_glyph(hb_font, font_data, unicode, 0, glyph, user_data);
}

unsigned skhb_nominal_glyphs(hb_font_t *hb_font, void *font_data,
                             unsigned int count,
                             const hb_codepoint_t *unicodes,
                             unsigned int unicode_stride,
                             hb_codepoint_t *glyphs,
                             unsigned int glyph_stride,
                             void *user_data)
{
    Font& font = *reinterpret_cast<Font*>(font_data);
    // Batch call textToGlyphs since entry cost is not cheap.
    // Copy requred because textToGlyphs is dense and hb is strided.
    SkAutoSTMalloc<256, SkUnichar> unicode(count);
    for (unsigned i = 0; i < count; i++) {
        unicode[i] = *unicodes;
        unicodes = SkTAddOffset<const hb_codepoint_t>(unicodes, unicode_stride);
    }
    SkAutoSTMalloc<256, SkGlyphID> glyph(count);
    font.TextToGlyphs(unicode.get(), count * sizeof(SkUnichar), TextEncoding::UTF32, glyph.get(), count);

    // Copy the results back to the sparse array.
    unsigned int done;
    for (done = 0; done < count && glyph[done] != 0; done++) {
        *glyphs = glyph[done];
        glyphs = SkTAddOffset<hb_codepoint_t>(glyphs, glyph_stride);
    }
    // return 'done' to allow HarfBuzz to synthesize with NFC and spaces, return 'count' to avoid
    return done;
}

hb_position_t skhb_position(SkScalar value) {
    // Treat HarfBuzz hb_position_t as 16.16 fixed-point.
    constexpr int hbPosition1 = 1 << 16;
    return SkScalarRoundToInt(value * hbPosition1);
}

hb_position_t skhb_glyph_h_advance(hb_font_t* hb_font, void* font_data, hb_codepoint_t hbGlyph, void* user_data)
{
    Font& font = *reinterpret_cast<Font*>(font_data);

    SkScalar advance;
    SkGlyphID skGlyph = SkTo<SkGlyphID>(hbGlyph);

    font.GetWidths(&skGlyph, 1, &advance);
    if (!font.IsSubpixel()) {
        advance = SkScalarRoundToInt(advance);
    }
    return skhb_position(advance);
}

hb_bool_t skhb_glyph_extents(hb_font_t* hb_font,
                             void* font_data,
                             hb_codepoint_t hbGlyph,
                             hb_glyph_extents_t* extents,
                             void* user_data) {
    Font& font = *reinterpret_cast<Font*>(font_data);
    SkASSERT(extents);

    Rect bounds;
    SkGlyphID skGlyph = SkTo<SkGlyphID>(hbGlyph);
    font.GetWidths(&skGlyph, 1, nullptr, &bounds);
    if (!font.IsSubpixel()) {
        bounds = Rect(bounds.RoundOut());
    }

    // Skia is y-down but HarfBuzz is y-up.
    extents->x_bearing = skhb_position(bounds.left_);
    extents->y_bearing = skhb_position(-bounds.top_);
    extents->width = skhb_position(bounds.GetWidth());
    extents->height = skhb_position(-bounds.GetHeight());
    return true;
}

void skhb_glyph_h_advances(hb_font_t* hb_font, void* font_data, unsigned count, const hb_codepoint_t* glyphs,
                           unsigned int glyph_stride,
                           hb_position_t* advances,
                           unsigned int advance_stride,
                           void* user_data) {
    Font& font = *reinterpret_cast<Font*>(font_data);

    // Batch call getWidths since entry cost is not cheap.
    // Copy requred because getWidths is dense and hb is strided.
    SkAutoSTMalloc<256, SkGlyphID> glyph(count);
    for (unsigned i = 0; i < count; i++) {
        glyph[i] = *glyphs;
        glyphs = SkTAddOffset<const hb_codepoint_t>(glyphs, glyph_stride);
    }
    SkAutoSTMalloc<256, SkScalar> advance(count);
    font.GetWidths(glyph.get(), count, advance.get());
    if (!font.IsSubpixel()) {
        for (unsigned i = 0; i < count; i++) {
            advance[i] = SkScalarRoundToInt(advance[i]);
        }
    }
    // Copy the results back to the sparse array.
    for (unsigned i = 0; i < count; i++) {
        *advances = skhb_position(advance[i]);
        advances = SkTAddOffset<hb_position_t>(advances, advance_stride);
    }
}

#define SK_HB_VERSION_CHECK(x, y, z) \
    (HB_VERSION_MAJOR >  (x)) || \
    (HB_VERSION_MAJOR == (x) && HB_VERSION_MINOR >  (y)) || \
    (HB_VERSION_MAJOR == (x) && HB_VERSION_MINOR == (y) && HB_VERSION_MICRO >= (z))

hb_font_funcs_t* skhb_get_font_funcs() {
    static hb_font_funcs_t* const funcs = []{
        // HarfBuzz will use the default (parent) implementation if they aren't set.
        hb_font_funcs_t* const funcs = hb_font_funcs_create();
        hb_font_funcs_set_variation_glyph_func(funcs, skhb_glyph, nullptr, nullptr);
        hb_font_funcs_set_nominal_glyph_func(funcs, skhb_nominal_glyph, nullptr, nullptr);
#if SK_HB_VERSION_CHECK(2, 0, 0)
        hb_font_funcs_set_nominal_glyphs_func(funcs, skhb_nominal_glyphs, nullptr, nullptr);
#else
        sk_ignore_unused_variable(skhb_nominal_glyphs);
#endif
        hb_font_funcs_set_glyph_h_advance_func(funcs, skhb_glyph_h_advance, nullptr, nullptr);
#if SK_HB_VERSION_CHECK(1, 8, 6)
        hb_font_funcs_set_glyph_h_advances_func(funcs, skhb_glyph_h_advances, nullptr, nullptr);
#else
        sk_ignore_unused_variable(skhb_glyph_h_advances);
#endif
        hb_font_funcs_set_glyph_extents_func(funcs, skhb_glyph_extents, nullptr, nullptr);
        hb_font_funcs_make_immutable(funcs);
        return funcs;
    }();
    SkASSERT(funcs);
    return funcs;
}

hb_blob_t* skhb_get_table(hb_face_t* face, hb_tag_t tag, void* user_data) {
    Typeface& typeface = *reinterpret_cast<Typeface*>(user_data);

    auto size = typeface.GetTableSize(tag);
    if (!size) {
        return nullptr;
    }
    auto data = std::make_unique<char[]>(size);
    if (!data) {
        return nullptr;
    }
    auto relTableSize = typeface.GetTableData(tag, 0, size, data.get());
    if (relTableSize != size) {
        return nullptr;
    }

    auto rawData = data.release();
    return hb_blob_create(rawData, size,
                          HB_MEMORY_MODE_READONLY, rawData, [](void* ctx) {
                              std::unique_ptr<char[]>((char*)ctx);
                          });
}

HBFace create_hb_face(const Typeface& typeface) {
    int index = 0;
    HBFace face;
    if (!face) {
        face.reset(hb_face_create_for_tables(
            skhb_get_table,
            const_cast<Typeface*>(std::make_unique<Typeface>(typeface).release()),
            [](void* user_data){ std::unique_ptr<Typeface>(reinterpret_cast<Typeface*>(user_data)); }));
        hb_face_set_index(face.get(), (unsigned)index);
    }
    SkASSERT(face);
    if (!face) {
        return nullptr;
    }
    hb_face_set_upem(face.get(), typeface.GetUnitsPerEm());

    return face;
}

HBFont create_typeface_hb_font(const Typeface& typeface) {
    HBFace face(create_hb_face(typeface));
    if (!face) {
        return nullptr;
    }

    HBFont otFont(hb_font_create(face.get()));
    SkASSERT(otFont);
    if (!otFont) {
        return nullptr;
    }
    hb_ot_font_set_funcs(otFont.get());

    return otFont;
}

HBFont create_sub_hb_font(const Font& font, const HBFont& typefaceFont) {
    // Creating a sub font means that non-available functions
    // are found from the parent.
    HBFont skFont(hb_font_create_sub_font(typefaceFont.get()));
    hb_font_set_funcs(skFont.get(), skhb_get_font_funcs(),
                      reinterpret_cast<void *>(std::make_unique<Font>(font).release()),
                      [](void* user_data){ std::unique_ptr<Font>(reinterpret_cast<Font*>(user_data)); });
    int scale = skhb_position(font.GetSize());
    hb_font_set_scale(skFont.get(), scale, scale);

    return skFont;
}

Font::Font() : fontImpl_(ImplFactory::CreateFontImpl()) {}

Font::Font(std::shared_ptr<Typeface> typeface, scalar size, scalar scaleX, scalar skewX)
    : fontImpl_(ImplFactory::CreateFontImpl(typeface, size, scaleX, skewX)) {}

Font::Font(const Font& font) : fontImpl_(ImplFactory::CreateFontImpl(font)) {}

void Font::SetEdging(FontEdging edging)
{
    fontImpl_->SetEdging(edging);
}

void Font::SetBaselineSnap(bool baselineSnap)
{
    fontImpl_->SetBaselineSnap(baselineSnap);
}

void Font::SetForceAutoHinting(bool isForceAutoHinting)
{
    fontImpl_->SetForceAutoHinting(isForceAutoHinting);
}

void Font::SetSubpixel(bool isSubpixel)
{
    fontImpl_->SetSubpixel(isSubpixel);
}

void Font::SetHinting(FontHinting hintingLevel)
{
    fontImpl_->SetHinting(hintingLevel);
}

void Font::SetEmbeddedBitmaps(bool embeddedBitmaps)
{
    fontImpl_->SetEmbeddedBitmaps(embeddedBitmaps);
}

void Font::SetTypeface(std::shared_ptr<Typeface> typeface)
{
    fontImpl_->SetTypeface(typeface);
}

void Font::SetSize(scalar textSize)
{
    fontImpl_->SetSize(textSize);
}

void Font::SetEmbolden(bool isEmbolden)
{
    fontImpl_->SetEmbolden(isEmbolden);
}

void Font::SetScaleX(scalar scaleX)
{
    fontImpl_->SetScaleX(scaleX);
}

void Font::SetSkewX(scalar skewX)
{
    fontImpl_->SetSkewX(skewX);
}

void Font::SetLinearMetrics(bool isLinearMetrics)
{
    fontImpl_->SetLinearMetrics(isLinearMetrics);
}

scalar Font::GetMetrics(FontMetrics* metrics) const
{
    return fontImpl_->GetMetrics(metrics);
}

void Font::GetWidths(const uint16_t glyphs[], int count, scalar widths[]) const
{
    fontImpl_->GetWidths(glyphs, count, widths);
}

void Font::GetWidths(const uint16_t glyphs[], int count, scalar widths[], Rect bounds[]) const
{
    fontImpl_->GetWidths(glyphs, count, widths, bounds);
}

scalar Font::GetSize() const
{
    return fontImpl_->GetSize();
}

std::shared_ptr<Typeface> Font::GetTypeface() const
{
    return fontImpl_->GetTypeface();
}

FontEdging Font::GetEdging() const
{
    return fontImpl_->GetEdging();
}

FontHinting Font::GetHinting() const
{
    return fontImpl_->GetHinting();
}

bool Font::IsEmbeddedBitmaps() const
{
    return fontImpl_->IsEmbeddedBitmaps();
}

scalar Font::GetScaleX() const
{
    return fontImpl_->GetScaleX();
}

scalar Font::GetSkewX() const
{
    return fontImpl_->GetSkewX();
}

bool Font::IsBaselineSnap() const
{
    return fontImpl_->IsBaselineSnap();
}

bool Font::IsForceAutoHinting() const
{
    return fontImpl_->IsForceAutoHinting();
}

bool Font::IsSubpixel() const
{
    return fontImpl_->IsSubpixel();
}

bool Font::IsLinearMetrics() const
{
    return fontImpl_->IsLinearMetrics();
}

bool Font::IsEmbolden() const
{
    return fontImpl_->IsEmbolden();
}

uint16_t Font::UnicharToGlyph(int32_t uni) const
{
    return fontImpl_->UnicharToGlyph(uni);
}

constexpr bool isLTR(SkBidiIterator::Level level) {
    return (level & 1) == 0;
}

uint16_t Font::UnicharToGlyphWithFeatures(const char* uni,
        std::shared_ptr<Drawing::DrawingFontFeatures> fontFeatures) const
{
    if (fontFeatures == nullptr) {
        return 0;
    }

    const size_t utf8Bytes = strlen(uni);
    const char* utf8Start = uni;
    const char* utf8End = utf8Start + utf8Bytes;

    hb_buffer_t *buffer1 = hb_buffer_create();

    SkAutoTCallVProc<hb_buffer_t, hb_buffer_clear_contents> autoClearBuffer(buffer1);
    hb_buffer_set_content_type(buffer1, HB_BUFFER_CONTENT_TYPE_UNICODE);
    hb_buffer_set_cluster_level(buffer1, HB_BUFFER_CLUSTER_LEVEL_MONOTONE_CHARACTERS);
    hb_buffer_add_utf8(buffer1, uni, utf8Start - uni, utf8Start - uni, 0);

    const char* utf8Current = utf8Start;
    while (utf8Current < utf8End) {
        uint32_t cluster = utf8Current - uni;
        SkUnichar val = SkUTF::NextUTF8(&utf8Current, utf8End);
        hb_codepoint_t u = val < 0 ? 0XFFDD : val;
        hb_buffer_add(buffer1, u, cluster);
    }

    // todo language 写死hbLanguage
    const hb_language_t language = hb_language_from_string("zh-Hans", -1);

    SkShaper::TrivialBiDiRunIterator bidiIter(0, strlen(uni));
    hb_direction_t direction = isLTR(bidiIter.currentLevel()) ? HB_DIRECTION_LTR : HB_DIRECTION_RTL;
    hb_buffer_set_direction(buffer1, direction);

    auto scriptIter = SkShaper::MakeSkUnicodeHbScriptRunIterator(uni, strlen(uni));
    hb_buffer_set_script(buffer1, hb_script_from_iso15924_tag((hb_tag_t)scriptIter->currentScript()));

    hb_buffer_set_language(buffer1, language);
    hb_buffer_guess_segment_properties(buffer1);

    HBFont hbFont;
    {
        HBLockedFaceCache cache = get_hbFace_cache();
        uint32_t dataId = GetTypeface()->GetUniqueID();
        HBFont* typefaceFontCached = cache.find(dataId);
        if (!typefaceFontCached) {
            std::shared_ptr<Typeface> typeFace = GetTypeface();
            HBFont typefaceFont(create_typeface_hb_font(*typeFace));
            typefaceFontCached = cache.insert(dataId, std::move(typefaceFont));
        }
        hbFont = create_sub_hb_font(*this, *typefaceFontCached);
    }
    SkSTArray<32, hb_feature_t> hbFeatures;

    struct Feature {
        SkFourByteTag tag;
        uint32_t value;
        size_t start;
        size_t end;
    };
    std::vector<Feature> features;
    for(const auto& featureMap : *fontFeatures) {
        for (const auto& [key, value] : featureMap) {
            std::string name = key;
            if (name.size() != 4) {
                return 0;
            }
            SkFourByteTag tag = SkSetFourByteTag(name[0], name[1], name[2], name[3]);
            uint32_t val = value;
            hbFeatures.push_back({(hb_tag_t)tag, val, HB_FEATURE_GLOBAL_START, HB_FEATURE_GLOBAL_END});
        }
    }

    hb_shape(hbFont.get(), buffer1, hbFeatures.data(), hbFeatures.size());
    uint32_t len = hb_buffer_get_length(buffer1);
    if (len == 0) {
        return 0;
    }
    if (direction == HB_DIRECTION_RTL) {
        hb_buffer_reverse(buffer1);
    }

    uint16_t glyphID = 0;
    hb_glyph_info_t* info = hb_buffer_get_glyph_infos(buffer1, nullptr);
    glyphID = info[0].codepoint;
    return glyphID;
}

int Font::TextToGlyphs(const void* text, size_t byteLength, TextEncoding encoding,
    uint16_t glyphs[], int maxGlyphCount) const
{
    return fontImpl_->TextToGlyphs(text, byteLength, encoding, glyphs, maxGlyphCount);
}

scalar Font::MeasureText(const void* text, size_t byteLength, TextEncoding encoding, Rect* bounds) const
{
    return fontImpl_->MeasureText(text, byteLength, encoding, bounds);
}

scalar Font::MeasureText(const void* text, size_t byteLength, TextEncoding encoding, Rect* bounds, const Brush* brush,
    const Pen* pen) const
{
    if (brush != nullptr && pen != nullptr) {
        LOGE("Font::MeasureText brush and pen are both not nullptr");
        return 0.0f;
    }
    return fontImpl_->MeasureText(text, byteLength, encoding, bounds, brush, pen);
}

void Font::GetWidthsBounds(
    const uint16_t glyphs[], int count, float widths[], Rect bounds[], const Brush* brush, const Pen* pen) const
{
    if (brush != nullptr && pen != nullptr) {
        LOGE("Font::GetWidthsBounds brush and pen are both not nullptr");
        return;
    }
    fontImpl_->GetWidthsBounds(glyphs, count, widths, bounds, brush, pen);
}

void Font::GetPos(const uint16_t glyphs[], int count, Point points[], Point origin) const
{
    fontImpl_->GetPos(glyphs, count, points, origin);
}

float Font::GetSpacing() const
{
    return fontImpl_->GetSpacing();
}

scalar Font::MeasureSingleCharacter(int32_t unicode) const
{
    scalar textWidth = 0.0f;
    uint16_t glyph = UnicharToGlyph(unicode);
    if (glyph != 0) {
        textWidth = MeasureText(&glyph, sizeof(uint16_t), TextEncoding::GLYPH_ID);
    } else {
        std::shared_ptr<Font> fallbackFont = GetFallbackFont(unicode);
        if (fallbackFont) {
            uint16_t fallbackGlyph = fallbackFont->UnicharToGlyph(unicode);
            textWidth = fallbackFont->MeasureText(&fallbackGlyph, sizeof(uint16_t), TextEncoding::GLYPH_ID);
        }
    }
    return textWidth;
}

std::shared_ptr<Font> Font::GetFallbackFont(int32_t unicode) const
{
    std::shared_ptr<FontMgr> fontMgr = FontMgr::CreateDefaultFontMgr();
    if (fontMgr == nullptr) {
        LOGE("Font::GetFallbackFont, default fontMgr is nullptr.");
        return nullptr;
    }
    std::shared_ptr<Typeface> currentTypeface = GetTypeface();
    std::shared_ptr<Typeface> fallbackTypeface = nullptr;
    if (currentTypeface) {
        fallbackTypeface = std::shared_ptr<Typeface>(fontMgr->MatchFamilyStyleCharacter(nullptr,
            currentTypeface->GetFontStyle(), nullptr, 0, unicode < 0 ? 0xFFFD : unicode));
    } else {
        std::shared_ptr<Typeface> defaultTypeface = Typeface::MakeDefault();
        fallbackTypeface = std::shared_ptr<Typeface>(fontMgr->MatchFamilyStyleCharacter(nullptr, defaultTypeface
            ? defaultTypeface->GetFontStyle() : FontStyle(), nullptr, 0, unicode < 0 ? 0xFFFD : unicode));
    }
    if (fallbackTypeface == nullptr) {
        LOGE("Font::GetFallbackFont, fallback typeface is nullptr.");
        return nullptr;
    }
    std::shared_ptr<Font> fallbackFont = std::make_shared<Font>(*this);
    fallbackFont->SetTypeface(fallbackTypeface);
    return fallbackFont;
}

int Font::CountText(const void* text, size_t byteLength, TextEncoding encoding) const
{
    return fontImpl_->CountText(text, byteLength, encoding);
}

bool Font::GetPathForGlyph(uint16_t glyph, Path* path) const
{
    return fontImpl_->GetPathForGlyph(glyph, path);
}

void Font::GetTextPath(const void* text, size_t byteLength, TextEncoding encoding, float x, float y, Path* path) const
{
    fontImpl_->GetTextPath(text, byteLength, encoding, x, y, path);
}

void Font::SetThemeFontFollowed(bool followed)
{
    themeFontFollowed_ = followed;
}

bool Font::IsThemeFontFollowed() const
{
    return themeFontFollowed_;
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
