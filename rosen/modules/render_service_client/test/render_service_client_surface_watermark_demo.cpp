#include <iostream>
#include <surface.h>

#include "foundation/window/window_manager/interfaces/innerkits/wm/window.h"

#include "image_source.h"
#include "pixel_map.h"
#include "transaction/rs_interfaces.h"
#include "transaction/rs_transaction.h"
#include "ui/rs_root_node.h"
#include "ui/rs_display_node.h"
#include "ui/rs_surface_node.h"
#include "ui/rs_surface_extractor.h"
#include "ui/rs_ui_director.h"

using namespace OHOS;
using namespace OHOS::Rosen;
using namespace std;

#define MY_LOGE(...) Println("[ERR]", "(", __FUNCTION__, ":", __LINE__, ")", ":", ##__VA_ARGS__)
template<class... Args>

void Println(Args&&... args)
{
    (cout << ... << std::forward<Args>(args)) << "\n";
}

[[maybe_unused]]
shared_ptr<Media::PixelMap> DecodePicture(const string& pathName,
    const Media::AllocatorType& allocatorType = Media::AllocatorType::SHARE_MEM_ALLOC)
{
    MY_LOGE("decode start: ------------ ", pathName);
    MY_LOGE("decode 1: CreateImageSource");
    uint32_t errCode = 0;
    unique_ptr<Media::ImageSource> imageSource =
        Media::ImageSource::CreateImageSource(pathName, Media::SourceOptions(), errCode);
    if (imageSource == nullptr || errCode != 0) {
        MY_LOGE("imageSource : ", (imageSource != nullptr), ", err:", errCode);
        return nullptr;
    }

    MY_LOGE("decode 2: CreatePixelMap");
    Media::DecodeOptions decodeOpt;
    decodeOpt.allocatorType = allocatorType;
    shared_ptr<Media::PixelMap> pixelmap = imageSource->CreatePixelMap(decodeOpt, errCode);
    if (pixelmap == nullptr || errCode != 0) {
        MY_LOGE("pixelmap == nullptr, err:", errCode);
        return nullptr;
    }
    MY_LOGE("w x h: ", pixelmap->GetWidth(), "x", pixelmap->GetHeight());
    MY_LOGE("AllocatorType: ", (int)pixelmap->GetAllocatorType());
    MY_LOGE("fd: ", (!pixelmap->GetFd() ? "null" : to_string(*(int*)pixelmap->GetFd())));
    MY_LOGE("decode success: ------------");
    return pixelmap;
}

constexpr float MAX_ZORDER = 1e5f;
constexpr size_t VIEWPORT_WIDTH = 1400;
constexpr size_t VIEWPORT_HEIGHT = 1050;
constexpr uint32_t BACKGROUND_COLOR = 0xFFFF0000;
// if you never set the pixelmap of the surface watermark,
// the color of the surface watermark will be filled with this color.
constexpr uint32_t SURFACE_WATERMARK_COLOR = 0x6F0000FF;
constexpr const char* SURFACE_WATERMARK_NAME = "SurfaceWatermarkTest";

int main()
{
    auto& rsInterfaces = RSInterfaces::GetInstance();
    auto screenId = rsInterfaces.GetDefaultScreenId();
    if (screenId == INVALID_SCREEN_ID) {
        MY_LOGE("GetDefaultScreenId failed");
        screenId = 0;
    }
    auto rsUiDirector = RSUIDirector::Create();
    if (rsUiDirector == nullptr) {
        MY_LOGE("rsUiDirector is nullptr");
        return EXIT_FAILURE;
    }
    RSSurfaceNodeConfig config {
        .SurfaceNodeName = "SurfaceWatermarkTest",
        .isSync = true,
    };
    RSSurfaceNodeType type = RSSurfaceNodeType::SELF_DRAWING_WINDOW_NODE;
    auto rsUIContext = rsUiDirector->GetRSUIContext();
    auto surfaceNode = RSUIDirector::CreateSurfaceNode(config, type, true, false, rsUIContext);
    if (surfaceNode == nullptr) {
        MY_LOGE("surfaceNode is nullptr");
        return EXIT_FAILURE;
    }

    surfaceNode->SetPositionZ(MAX_ZORDER);
    surfaceNode->SetBounds({0, 0, VIEWPORT_WIDTH, VIEWPORT_HEIGHT});
    surfaceNode->SetBackgroundColor(BACKGROUND_COLOR);
    surfaceNode->SetFrameGravity(RSGravity::RESIZE_ASPECT);
    RSTransaction::FlushImplicitTransaction();

    surfaceNode->AttachToDisplay(screenId);
    RSTransaction::FlushImplicitTransaction();

    // init watermark
    std::shared_ptr<Media::PixelMap> pixelmap;
    constexpr auto isUsePicture = false;
    constexpr const char* picturePath = "/data/test.png";
    if constexpr (isUsePicture) {
        pixelmap = DecodePicture(picturePath);
    } else {
        constexpr uint32_t color[1] = { SURFACE_WATERMARK_COLOR };
        uint32_t colorLength = std::size(color);
        constexpr int32_t offset = 0;
        Media::InitializationOptions opts;
        opts.size.width = 1;
        opts.size.height = 1;
        opts.pixelFormat = Media::PixelFormat::RGBA_8888;
        opts.alphaType = Media::AlphaType::IMAGE_ALPHA_TYPE_OPAQUE;
        int32_t stride = opts.size.width;
        pixelmap = Media::PixelMap::Create(color, colorLength, offset, stride, opts);
    }

    rsInterfaces.SetWatermark(SURFACE_WATERMARK_NAME, pixelmap);
    sleep(1);

    surfaceNode->SetWatermarkEnabled(SURFACE_WATERMARK_NAME, true);
    surfaceNode->SetDrawRegion(std::make_shared<RectF>(0, 0, VIEWPORT_WIDTH, VIEWPORT_HEIGHT));
    RSTransaction::FlushImplicitTransaction();
    sleep(8);

    surfaceNode->SetWatermarkEnabled(SURFACE_WATERMARK_NAME, false);
    surfaceNode->SetDrawRegion(std::make_shared<RectF>(0, 0, VIEWPORT_WIDTH, VIEWPORT_HEIGHT));
    RSTransaction::FlushImplicitTransaction();
    sleep(8);
    return EXIT_SUCCESS;
}