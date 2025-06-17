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

#include "canvas_fuzzer.h"
#include <cstddef>
#include <cstdint>
#include "get_object.h"
#include "draw/canvas.h"
#include "modules/svg/include/SkSVGDOM.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
constexpr size_t MAX_SIZE = 5000;
class DDGRSDFShapeBaseTest : public Drawing::SDFShapeBase {
public:
    const std::string& Getshader() const
    {
        static const std::string ret(R"(uniform float width;
            vec4 fillStroke(float d, float th, vec3 fillCol, vec3 strokeCol)
            {
                float w = 2.0 / width;
                float a1 = step(0., -d);
                float a2 = smoothstep(-w-th, -th, d) * smoothstep(w+th, th, d);
                vec3 col = mix(fillCol, strokeCol, a2);
                float a = max(a1, a2);
                return vec4(col, a);
            }
            vec4 shading(float d)
            {
                const vec3 fillCol = vec3(0.85, 0.8, 0.95);
                const vec3 strokeCol = vec3(0.9, 0.9, 1.);
                const float thickness = 0.001;  // thickness of stroke

                vec4 col = vec4(0.);
                col = fillStroke(d, thickness, fillCol, strokeCol);

                return col;
            })");
        static const std::string res = ret + shaderCode;
        return res;
    };
    void Setshader(std::string shader)
    {
        shaderCode = shader;
    };
    float GetSize() const
    {
        return 0.0f;
    };
    float GetTranslateX() const
    {
        return 0.0f;
    };
    float GetTranslateY() const
    {
        return 0.0f;
    };
    int GetParaNum() const
    {
        return 0;
    };
    int GetFillType() const
    {
        return 0;
    };
    std::vector<float> GetPara() const
    {
        return {};
    };
    std::vector<float> GetTransPara() const
    {
        return {};
    };
    std::vector<float> GetColorPara() const
    {
        return {};
    };
    void SetBoundsRect(const Rect& rect){};
    Rect GetBoundsRect() const
    {
        Rect rect(1, 1, 1, 1);
        return rect;
    }
    int GetShapeId() const
    {
        return 0;
    };
    void SetTransparent(int transparent){};
    int GetTransparent() const
    {
        return 0;
    };
    std::vector<float> GetPaintPara() const
    {
        return {};
    };
    std::vector<float> GetPointAndColorPara() const
    {
        return {};
    };

    void UpdateTime(float time){};
    void BuildShader(){};
    void SetColor(std::string fillColor, std::string strokeColor, float alpha){};
    void SetSize(float size){};
    void SetTranslate(float dx, float dy){};

private:
    std::string shaderCode;
};

bool CanvasFuzzTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Canvas canvas;
    uint32_t count = GetObject<uint32_t>();
    bool flag = GetObject<bool>();
    canvas.AddCanvas(&canvas);
    canvas.RemoveAll();
    canvas.RestoreToCount(count);
    canvas.GetRecordingState();
    canvas.SetRecordingState(flag);
    std::shared_ptr<Drawing::Canvas> cCanvas;
    OverDrawCanvas overDrawCanvas = OverDrawCanvas(cCanvas);
    overDrawCanvas.GetDrawingType();
    int32_t width = GetObject<int32_t>();
    int32_t height = GetObject<int32_t>();
    NoDrawCanvas noDrawCanvas = NoDrawCanvas(width, height);
    noDrawCanvas.GetDrawingType();

    // CalcHpsBluredImageDimension
    Rect rect(GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>());
    scalar sigma = GetObject<scalar>();
    float saturation = GetObject<float>();
    float brightness = GetObject<float>();
    HpsBlurParameter hpsArgs(rect, rect, sigma, saturation, brightness);
    canvas.CalcHpsBluredImageDimension(hpsArgs);

    // DrawAtlas
    Bitmap bmp;
    BitmapFormat format {COLORTYPE_RGBA_8888, ALPHATYPE_OPAQUE};
    bmp.Build(GetObject<int32_t>(), GetObject<int32_t>(), format); // bitmap width and height
    bmp.ClearWithColor(GetObject<ColorQuad>());
    Image image;
    image.BuildFromBitmap(bmp);
    Brush brush;
    brush.SetAntiAlias(true);
    RSXform rsxform[] = {RSXform::Make(GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>(),
        GetObject<scalar>())};
    Rect tex[] = {rect};
    ColorQuad colors[] =  {GetObject<ColorQuad>()};
    canvas.AttachBrush(brush);
    canvas.DrawAtlas(&image, rsxform, tex, colors, 1, BlendMode::SRC_IN,
        SamplingOptions(FilterMode::NEAREST), nullptr);

    // DrawBlurImage
    canvas.DrawBlurImage(image, hpsArgs);

    bool doSave = GetObject<bool>();
    AutoCanvasRestore(canvas, doSave);
    return true;
}

bool CanvasFuzzTest002Part1(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Canvas canvas;
    Brush brush;
    brush.SetColor(GetObject<ColorQuad>());
    canvas.AttachBrush(brush);
    auto p = Point(GetObject<scalar>(), GetObject<scalar>());
    canvas.DrawCircle(p, GetObject<float>());

    canvas.DrawColor(GetObject<ColorQuad>());

    Bitmap bmp;
    BitmapFormat format { COLORTYPE_RGBA_8888, ALPHATYPE_OPAQUE };
    bmp.Build(GetObject<int32_t>(), GetObject<int32_t>(), format);
    bmp.ClearWithColor(GetObject<ColorQuad>());
    Image image;
    image.BuildFromBitmap(bmp);
    SamplingOptions sampling(FilterMode::NEAREST, MipmapMode::NEAREST);
    canvas.DrawImage(image, GetObject<scalar>(), GetObject<scalar>(), sampling);
    return true;
}

bool CanvasFuzzTest002Part2(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Canvas canvas;
    Bitmap bmp;
    BitmapFormat format { COLORTYPE_RGBA_8888, ALPHATYPE_OPAQUE };
    bmp.Build(GetObject<int32_t>(), GetObject<int32_t>(), format);
    Image image;
    image.BuildFromBitmap(bmp);

    auto srcRect = Rect(GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>());
    auto dstRect = Rect(GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>());
    SrcRectConstraint constraint = GetObject<SrcRectConstraint>();
    SamplingOptions sampling(FilterMode::NEAREST, MipmapMode::NEAREST);
    canvas.DrawImageRect(image, srcRect, dstRect, sampling, constraint);

    Lattice lattice;
    auto rect = Rect(GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>());
    canvas.DrawImageLattice(&image, lattice, rect, FilterMode::LINEAR);

    canvas.DrawImageNine(&image,
        RectI(GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>()), rect,
        FilterMode::NEAREST);
    return true;
}

bool CanvasFuzzTest002Part3(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Canvas canvas;
    auto rect = Rect(GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>());
    RoundRect rrect(rect, GetObject<scalar>(), GetObject<scalar>());
    RoundRect rrect2(rect, GetObject<scalar>(), GetObject<scalar>());
    canvas.DrawNestedRoundRect(rrect, rrect2);
    // 12 is number of cubics
    Point cubics[12] = { { GetObject<scalar>(), GetObject<scalar>() }, { GetObject<scalar>(), GetObject<scalar>() },
        { GetObject<scalar>(), GetObject<scalar>() }, { GetObject<scalar>(), GetObject<scalar>() },
        { GetObject<scalar>(), GetObject<scalar>() }, { GetObject<scalar>(), GetObject<scalar>() },
        { GetObject<scalar>(), GetObject<scalar>() }, { GetObject<scalar>(), GetObject<scalar>() },
        { GetObject<scalar>(), GetObject<scalar>() }, { GetObject<scalar>(), GetObject<scalar>() },
        { GetObject<scalar>(), GetObject<scalar>() }, { GetObject<scalar>(), GetObject<scalar>() } };
    // 4 is number of colors
    ColorQuad colors1[4] = { GetObject<ColorQuad>(), GetObject<ColorQuad>(), GetObject<ColorQuad>(),
        GetObject<ColorQuad>() };
    // 4 is number of Point
    Point texCoords[4] = { { GetObject<scalar>(), GetObject<scalar>() }, { GetObject<scalar>(), GetObject<scalar>() },
        { GetObject<scalar>(), GetObject<scalar>() }, { GetObject<scalar>(), GetObject<scalar>() } };
    canvas.DrawPatch(cubics, colors1, texCoords, BlendMode::PLUS);
    std::shared_ptr<Picture> pic = std::make_shared<Picture>();
    canvas.DrawPicture(*pic.get());

    bool doSave = GetObject<bool>();
    AutoCanvasRestore(canvas, doSave);
    return true;
}

bool CanvasFuzzTest002(const uint8_t* data, size_t size)
{
    return CanvasFuzzTest002Part1(data, size) && CanvasFuzzTest002Part2(data, size) &&
           CanvasFuzzTest002Part3(data, size);
}

bool CanvasFuzzTest003(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Canvas canvas;
    // DrawPie
    auto rect = Rect(GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>());
    canvas.DrawPie(rect, GetObject<scalar>(), GetObject<scalar>());

    // DrawPoint
    canvas.DrawPoint(Point(GetObject<scalar>(), GetObject<scalar>()));

    // DrawSdf
    DDGRSDFShapeBaseTest shape;
    static const std::string str(
        R"(float sdCircle(vec2 p, float r)
        {
            return length(p) - r;
        }

        vec4 main(vec2 drawing_coord)
        {
            vec2 p = drawing_coord.xy / width;
            p.y = 1. - p.y;
            p -= 0.5;
            p *= 2.0;
            vec2 p0 = p;
            float d1 = sdCircle(p0,  0.6);
            vec4 col = shading(d1);
            return vec4(col.rgb * col.a, col.a);
        })");
    shape.Setshader(str);
    canvas.DrawSdf(shape);

    // DrawSymbol
    DrawingHMSymbolData drawingHMSymbolData;
    Path path;
    drawingHMSymbolData.path_ = path;
    DrawingRenderGroup group;
    int32_t max = 5000;
    std::vector<size_t> layerIndexes { GetObject<size_t>() % max };
    std::vector<size_t> maskIndexes { GetObject<size_t>() % max };
    DrawingGroupInfo info { layerIndexes, maskIndexes };
    group.groupInfos = {info};
    drawingHMSymbolData.symbolInfo_.renderGroups = {group};
    Point locate;
    canvas.DrawSymbol(drawingHMSymbolData, locate);

    bool doSave = GetObject<bool>();
    AutoCanvasRestore(canvas, doSave);
    return true;
}

bool CanvasFuzzTest004(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Canvas canvas;
    // DrawVertices
    BuilderFlags flags = BuilderFlags::HAS_COLORS_BUILDER_FLAG;
    int indexCount = 0;
    int vertCounts = 3;
    Point points[] = { {GetObject<scalar>(), GetObject<scalar>()}, {GetObject<scalar>(), GetObject<scalar>()},
        {GetObject<scalar>(), GetObject<scalar>()} };
    ColorQuad colors2[] = { GetObject<ColorQuad>(), GetObject<ColorQuad>(), GetObject<ColorQuad>()};
    Brush brush;
    brush.SetColor(GetObject<ColorQuad>());
    Drawing::Vertices::Builder builder(Drawing::VertexMode::TRIANGLES_VERTEXMODE, vertCounts, indexCount,
        static_cast<uint32_t>(flags));
    errno_t ret = memcpy_s(builder.Positions(), vertCounts * sizeof(Drawing::Point),
        points, vertCounts * sizeof(Drawing::Point));
    if (ret != EOK) {
        return true;
    }
    ret = memcpy_s(builder.Colors(), vertCounts * sizeof(Drawing::ColorQuad), colors2,
        vertCounts * sizeof(Drawing::ColorQuad));
    if (ret != EOK) {
        return true;
    }
    Drawing::Point* posPtr = builder.Positions();
    // 3 is point number
    for (uint32_t idx = 0; idx < 3; ++idx) {
        posPtr[idx] = points[idx] + Drawing::Point(GetObject<scalar>(), GetObject<scalar>());
    }
    canvas.AttachBrush(brush);
    canvas.DrawVertices(*builder.Detach(), Drawing::BlendMode::DST);
    canvas.DetachBrush();

    // OpCalculateAfter
    auto rect = Rect(GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>());
    canvas.OpCalculateAfter(rect);

    // OpCalculateBefore
    Matrix matrix;
    canvas.OpCalculateBefore(matrix);

    // QuickReject
    canvas.QuickReject(rect);

    bool doSave = GetObject<bool>();
    AutoCanvasRestore(canvas, doSave);
    return true;
}

bool CanvasFuzzTest005(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Canvas canvas;
    // SetGrContext
    std::shared_ptr<Drawing::Canvas> canvasPtr = std::make_shared<Drawing::Canvas>();
    OverDrawCanvas canvas2(canvasPtr);
    std::shared_ptr<GPUContext> gpuContext = std::make_shared<GPUContext>();
    canvas2.SetGrContext(gpuContext);

    // BuildOverDraw
    canvas.BuildOverDraw(canvasPtr);

    // DDGRPath::operator=
    Path path;
    path.MoveTo(GetObject<scalar>(), GetObject<scalar>());
    Drawing::Path path1;
    path1.MoveTo(GetObject<scalar>(), GetObject<scalar>());
    path1.LineTo(GetObject<scalar>(), GetObject<scalar>());
    path = path1;

    bool doSave = GetObject<bool>();
    AutoCanvasRestore(canvas, doSave);
    return true;
}

bool CanvasFuzzTest006(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Canvas canvas(DrawingType::COMMON);
    // DrawCircle
    Brush brush;
    brush.SetColor(GetObject<ColorQuad>());
    canvas.AttachBrush(brush);

    // 1. DrawTextBlob
    uint32_t strSize = GetObject<uint32_t>() % MAX_SIZE + 1;
    auto dataPtr = std::make_unique<uint8_t[]>(strSize);
    for (size_t i = 0; i < strSize; i++) {
        dataPtr[i] = GetObject<uint8_t>();
    }
    dataPtr[strSize - 1] = '\0';
    Font font;
    std::shared_ptr<TextBlob> blob = TextBlob::MakeFromText(dataPtr.get(), strSize, font);
    canvas.DrawTextBlob(blob.get(), GetObject<scalar>(), GetObject<scalar>());

    // 2. DrawBitmap
    Bitmap bitmap;
    BitmapFormat format {COLORTYPE_RGBA_8888, ALPHATYPE_OPAQUE};
    bitmap.Build(GetObject<int32_t>(), GetObject<int32_t>(), format); // bitmap width and height
    bitmap.ClearWithColor(GetObject<ColorQuad>());
    canvas.DrawBitmap(bitmap, GetObject<scalar>(), GetObject<scalar>());

    // 3. DrawSVGDOM
    SkMemoryStream stream(dataPtr.get(), strSize);
    auto svgDom_ = SkSVGDOM::MakeFromStream(stream);
    canvas.DrawSVGDOM(svgDom_);

    // 4. DrawSymbol
    DrawingSymbolLayers symbolInfo { GetObject<uint32_t>() };
    Path path;
    std::string pathStr(reinterpret_cast<char*>(dataPtr.get()));
    path.BuildFromSVGString(pathStr);
    uint64_t symbolId = GetObject<uint64_t>();
    DrawingHMSymbolData symbol { symbolInfo, path, symbolId };
    canvas.DrawSymbol(symbol, Point(GetObject<scalar>(), GetObject<scalar>()));
    return true;
}

bool CanvasFuzzTest007(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Canvas canvas(DrawingType::COMMON);
    Brush brush;
    brush.SetColor(GetObject<ColorQuad>());
    canvas.AttachBrush(brush);

    bool addDrawOpImmediate = GetObject<bool>();
    scalar l = GetObject<scalar>();
    scalar t = GetObject<scalar>();
    scalar r = GetObject<scalar>();
    scalar b = GetObject<scalar>();
    int il = GetObject<int>();
    int it = GetObject<int>();
    int ir = GetObject<int>();
    int ib = GetObject<int>();
    ClipOp clipOp = GetObject<ClipOp>();
    // 1. ClipRect
    Rect rect(l, t, r, b);
    canvas.ClipRect(rect, clipOp, addDrawOpImmediate);

    // 2. ClipIRect
    RectI recti(il, it, ir, ib);
    canvas.ClipIRect(recti, clipOp);

    // 3. ClipRoundRect
    RoundRect roundRect(rect, l, t);
    std::vector<Point> pts = { { l, t }, { r, b } };
    canvas.ClipRoundRect(roundRect, clipOp, addDrawOpImmediate);
    canvas.ClipRoundRect(rect, pts, addDrawOpImmediate);

    // 4. ClipPath
    uint32_t strSize = GetObject<uint32_t>() % MAX_SIZE + 1;
    auto dataPtr = std::make_unique<uint8_t[]>(strSize);
    for (size_t i = 0; i < strSize; i++) {
        dataPtr[i] = GetObject<uint8_t>();
    }
    dataPtr[strSize - 1] = '\0';
    Path path;
    std::string pathStr(reinterpret_cast<char*>(dataPtr.get()));
    path.BuildFromSVGString(pathStr);
    path.AddRect(rect);
    canvas.ClipPath(path, clipOp, addDrawOpImmediate);

    // 5. ClipRegion
    Region region;
    region.SetRect(recti);
    canvas.ClipRegion(region, clipOp);

    // 6. QuickReject
    canvas.QuickReject(path);
    canvas.QuickReject(rect);
    return true;
}

bool CanvasFuzzTest008(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Canvas canvas(DrawingType::COMMON);
    Brush brush;
    brush.SetColor(GetObject<ColorQuad>());
    canvas.AttachBrush(brush);

    scalar dx = GetObject<scalar>();
    scalar dy = GetObject<scalar>();
    scalar dz = GetObject<scalar>();
    scalar df = GetObject<scalar>();
    ColorQuad color = GetObject<ColorQuad>();

    Matrix matrix;
    matrix.SetMatrix(GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>(),
        GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>(), GetObject<scalar>());
    canvas.SetMatrix(matrix);
    canvas.ResetMatrix();
    canvas.ConcatMatrix(matrix);
    matrix.Reset();
    canvas.Translate(dx, dy);
    canvas.Scale(dx, dy);
    canvas.Rotate(dx, dy, dz);
    canvas.Shear(dx, dy);
    canvas.Flush();
    canvas.Clear(color);
    canvas.Save();
    Rect rect(dx, dy, dz, df);
    SaveLayerOps saveLayerRec(&rect, &brush);
    canvas.SaveLayer(saveLayerRec);
    canvas.Restore();
    canvas.GetSaveCount();
    return true;
}

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::CanvasFuzzTest001(data, size);
    OHOS::Rosen::Drawing::CanvasFuzzTest002(data, size);
    OHOS::Rosen::Drawing::CanvasFuzzTest003(data, size);
    OHOS::Rosen::Drawing::CanvasFuzzTest004(data, size);
    OHOS::Rosen::Drawing::CanvasFuzzTest005(data, size);
    OHOS::Rosen::Drawing::CanvasFuzzTest006(data, size);
    OHOS::Rosen::Drawing::CanvasFuzzTest007(data, size);
    OHOS::Rosen::Drawing::CanvasFuzzTest008(data, size);
    return 0;
}