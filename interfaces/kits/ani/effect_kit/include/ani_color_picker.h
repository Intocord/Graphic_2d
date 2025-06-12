// 忽略了注释。
#ifndef OHOS_ANI_COLOR_PICKER_H
#define OHOS_ANI_COLOR_PICKER_H

#include <ani.h>

namespace OHOS {
namespace Rosen {
class AniColorPicker {
public:
    static ani_object GetMainColorSync(ani_env* env, ani_object obj);
    static ani_object GetMainColor(ani_env* env, ani_object obj);
    static ani_boolean IsBlackOrWhiteOrGrayColor(ani_env* env, ani_object obj, ani_double colorValue);
    static ani_object GetLargestProportionColor(ani_env* env, ani_object obj);
    static ani_object GetTopProportionColors(ani_env* env, ani_object obj, ani_double param);
    static ani_object GetHighestSaturationColor(ani_env* env, ani_object obj);
    static ani_object GetAverageColor(ani_env* env, ani_object obj);
    static ani_status Init(ani_env* env);
};
} // namespace Rosen
} // namespace OHOS
#endif // OHOS_ANI_COLOR_PICKER_H