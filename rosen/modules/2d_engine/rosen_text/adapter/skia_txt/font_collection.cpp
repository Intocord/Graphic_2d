/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "font_collection.h"

#include "convert.h"
#include "text/typeface.h"
#include "utils/text_log.h"

namespace OHOS {
namespace Rosen {
#define OHOS_THEME_FONT "OhosThemeFont"

std::shared_ptr<FontCollection> FontCollection::Create()
{
    static std::shared_ptr<FontCollection> instance = std::make_shared<AdapterTxt::FontCollection>();
    return instance;
}

std::shared_ptr<FontCollection> FontCollection::From(std::shared_ptr<txt::FontCollection> fontCollection)
{
    return std::make_shared<AdapterTxt::FontCollection>(fontCollection);
}

namespace AdapterTxt {
FontCollection::FontCollection(std::shared_ptr<txt::FontCollection> fontCollection)
    : fontCollection_(fontCollection), dfmanager_(Drawing::FontMgr::CreateDynamicFontMgr())
{
    if (fontCollection_ == nullptr) {
        fontCollection_ = std::make_shared<txt::FontCollection>();
    }
    fontCollection_->SetupDefaultFontManager();
    fontCollection_->SetDynamicFontManager(dfmanager_);
}

FontCollection::~FontCollection()
{
    if (Drawing::Typeface::GetTypefaceUnRegisterCallBack() == nullptr) {
        return;
    }

    std::unique_lock<std::mutex> lock(mutex_);
    for (const auto& [id, typeface] : typefaces_) {
        auto strong = typeface.lock();
        if (strong) {
            // in principle we should not release typefaces forcibly
            // but the typeface register should hold reference counts by token
            Drawing::Typeface::GetTypefaceUnRegisterCallBack()(strong);
        }
    }
    typefaces_.clear();
}

std::shared_ptr<txt::FontCollection> FontCollection::Get()
{
    return fontCollection_;
}

void FontCollection::DisableFallback()
{
    fontCollection_->DisableFontFallback();
}

void FontCollection::DisableSystemFont()
{
    fontCollection_->SetDefaultFontManager(nullptr);
}

std::shared_ptr<Drawing::FontMgr> FontCollection::GetFontMgr()
{
    return dfmanager_;
}

bool FontCollection::RegisterTypeface(std::shared_ptr<Drawing::Typeface> typeface)
{
    if (!typeface || !Drawing::Typeface::GetTypefaceRegisterCallBack()) {
        return false;
    }

    ScopeTrace t(__func__);

    auto hash = typeface->GetHash();

    std::unique_lock<std::mutex> lock(mutex_);
    const auto iterator = typefaces_.find(hash);
    if (iterator != typefaces_.end()) {
        if (auto typeface = iterator->second.lock()) {
            TEXT_LOGI("Find same typeface:familyname:%{public}s, uniqueid:%{public}u",
                typeface->GetFamilyName().c_str(), typeface->GetUniqueID());
            return true;
        }
    }

    // Holding the lock while registering typeface, this may take long time in server
    // Currently it is safer to keep this locked, still
    if (!Drawing::Typeface::GetTypefaceRegisterCallBack()(typeface)) {
        return false;
    }
    TEXT_LOGI("Reg fontcollection typeface:familyname:%{public}s, uniqueid:%{public}u",
        typeface->GetFamilyName().c_str(), typeface->GetUniqueID());
    typefaces_.emplace(hash, typeface);
    return true;
}

std::shared_ptr<Drawing::Typeface> FontCollection::CheckIfExists(const uint8_t *data, size_t datalen, uint32_t& hash_value)
{
    std::shared_ptr<Drawing::Typeface> typeface;
    hash_value = Drawing::Typeface::CalculateHash(data, datalen);
    if (datalen) {
        std::unique_lock<std::mutex> lock(mutex_);
        auto existing = typefaces_.find(hash_value);
        if (existing != typefaces_.cend()) {
            typeface = existing->second.lock();
        }
    }
    return typeface;
}

std::shared_ptr<Drawing::Typeface> FontCollection::LoadFont(
    const std::string &familyName, const uint8_t *data, size_t datalen)
{
    uint32_t hash_value{0};
    std::shared_ptr<Drawing::Typeface> typeface = CheckIfExists(data, datalen, hash_value);
    if (!typeface) {
        typeface.reset(dfmanager_->LoadDynamicFont(familyName, data, datalen));
        if (typeface) {
            typeface->SetHash(hash_value); // no need to recalculate
            if (!RegisterTypeface(typeface)) {
                TEXT_LOGE("register typeface failed.");
                return nullptr;
            }
        }
    }
    fontCollection_->ClearFontFamilyCache();
    return typeface;
}

std::shared_ptr<Drawing::Typeface> FontCollection::CreateTypeFace(const uint8_t *data, size_t datalen)
{
    if (datalen != 0 && data != nullptr) {
        auto stream = std::make_unique<Drawing::MemoryStream>(data, datalen, true);
        return Drawing::Typeface::MakeFromStream(std::move(stream));
    }
    // ArkUI uses null data to purge old references, check if there are
    // weak refs that are hold only by font registration
    std::unique_lock<std::mutex> lock(mutex_);
    for (auto typeface = themeTypefaces_.cbegin() ; typeface != themeTypefaces_.cend();) {
        if ( typeface->use_count() < 2) {
            auto strong = typeface->lock();
            if (strong) {
                Drawing::Typeface::GetTypefaceUnRegisterCallBack()(strong);
            }
            if (typeface->expired()) {
                typeface = themeTypefaces_.erase(typeface);
                continue;
            }
        }
        typeface++;
    }
    for (auto typeface = typefaces_.cbegin() ; typeface != typefaces_.cend();) {
        if (typeface->second.expired()) {
            TEXT_LOGD("### time to clean up %{public}u", typeface->first);
            typeface = typefaces_.erase(typeface);
            continue;
        }
        typeface++;
    }
    return nullptr;
}

std::shared_ptr<Drawing::Typeface> FontCollection::LoadThemeFont(
    const std::string &familyName, const uint8_t *data, size_t datalen)
{
    ScopeTrace t(__func__);

    uint32_t hash_value{0};
    std::shared_ptr<Drawing::Typeface> typeface = CheckIfExists(data, datalen, hash_value);
    if (typeface) {
        return typeface;
    }
    if (!datalen) {
        // not really creating anything, but run the purge
        CreateTypeFace(data, datalen);
    }

    typeface.reset(dfmanager_->LoadThemeFont(familyName, OHOS_THEME_FONT, data, datalen));
    if (typeface) {
        themeTypefaces_.push_back(typeface);
        typeface->SetHash(hash_value);
        if (!RegisterTypeface(typeface)) {
            TEXT_LOGE("register typeface failed.");
        }
    }
    fontCollection_->ClearFontFamilyCache();
    return typeface;
}

void FontCollection::ClearCaches()
{
    fontCollection_->ClearFontFamilyCache();
}
} // namespace AdapterTxt
} // namespace Rosen
} // namespace OHOS
