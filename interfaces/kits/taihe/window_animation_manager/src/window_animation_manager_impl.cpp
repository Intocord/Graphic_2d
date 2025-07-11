#include <singleton_container.h>
#include <window_adapter.h>

#include "ohos.animation.windowAnimationManager.impl.hpp"
#include "ohos.animation.windowAnimationManager.proj.hpp"
#include "rs_iwindow_animation_finished_callback.h"
#include "rs_window_animation_log.h"
#include "stdexcept"
#include "taihe/runtime.hpp"
#include "target_taihe.h"
#include "window_animation_controller_impl_taihe.h"
#include "window_animation_controller_taihe.h"

using namespace ohos::animation::windowAnimationManager;

namespace OHOS {
namespace Rosen {

class WindowAnimationFinishedCallbackImpl {
public:
    WindowAnimationFinishedCallbackImpl() {}
    WindowAnimationFinishedCallbackImpl(OHOS::sptr<OHOS::Rosen::RSIWindowAnimationFinishedCallback> finishedCallback)
    {
        finishedCallback_ = finishedCallback;
    }

    void OnAnimationFinish()
    {
        if (finishedCallback_ == nullptr) {
            return;
        }

        if (finishedCallback_.GetRefPtr()->GetSptrRefCount() == 1) {
            finishedCallback_->OnAnimationFinished();
        } else {
            finishedCallback_ = nullptr;
        }
    }

private:
    OHOS::sptr<OHOS::Rosen::RSIWindowAnimationFinishedCallback> finishedCallback_;
};

void SetController(weak::WindowAnimationController controllerImpl)
{
    WALOGD("SetController");
    if (!RSWindowAnimationController::IsSystemApp()) {
        WALOGE("SetController failed");
        TH_THROW(std::runtime_error, "WindowAnimationManager setController failed, is not system app");
        return;
    }

    sptr<RSWindowAnimationController> controller = new RSWindowAnimationController();
    sptr<WindowAnimationControllerImpl> RSControllerImpl =
        reinterpret_cast<WindowAnimationControllerImpl*>(controllerImpl->GetImplPtr());
    controller->SetJsController(RSControllerImpl);
    SingletonContainer::Get<WindowAdapter>().SetWindowAnimationController(controller);
}

WindowAnimationFinishedCallback MinimizeWindowWithAnimationAsync(weak::WindowAnimationTarget windowTarget)
{
    WALOGD("MinimizeWindowWithAnimation");
    if (!RSWindowAnimationController::IsSystemApp()) {
        WALOGE("MinimizeWindowWithAnimation failed");
        TH_THROW(std::runtime_error, "WindowAnimationManager minimizeWindowWithAnimation failed, is not system app");
        return taihe::make_holder<WindowAnimationFinishedCallbackImpl, WindowAnimationFinishedCallback>();
    }

    WindowAnimationTargetImpl* windowTargetImpl =
        reinterpret_cast<WindowAnimationTargetImpl*>(windowTarget->GetImplPtr());
    if (windowTargetImpl == nullptr) {
        WALOGE("%{public}s windowTargetImpl is nullptr", __func__);
        TH_THROW(std::runtime_error,
            "WindowAnimationManager minimizeWindowWithAnimation failed, WindowAnimationTargetImpl is nullptr");
        return taihe::make_holder<WindowAnimationFinishedCallbackImpl, WindowAnimationFinishedCallback>();
    }
    std::vector<uint32_t> windowIds = { windowTargetImpl->GetWindowId() };
    OHOS::sptr<RSIWindowAnimationFinishedCallback> finishedCallback;
    SingletonContainer::Get<WindowAdapter>().MinimizeWindowsByLauncher(windowIds, true, finishedCallback);
    if (finishedCallback == nullptr) {
        WALOGE("%{public}s finishedCallback is nullptr", __func__);
        TH_THROW(std::runtime_error,
            "WindowAnimationManager minimizeWindowWithAnimation failed, finishedCallback is nullptr");
    }
    return taihe::make_holder<WindowAnimationFinishedCallbackImpl, WindowAnimationFinishedCallback>(finishedCallback);
}
} // namespace Rosen
} // namespace OHOS

// Since these macros are auto-generate, lint will cause false positive.
// NOLINTBEGIN
TH_EXPORT_CPP_API_SetController(OHOS::Rosen::SetController);
TH_EXPORT_CPP_API_MinimizeWindowWithAnimationAsync(OHOS::Rosen::MinimizeWindowWithAnimationAsync);
// NOLINTEND