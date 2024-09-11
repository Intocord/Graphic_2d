// NapiResource.h

#ifndef NAPIRESOURCE_H
#define NAPIRESOURCE_H

#include <memory>
#include <mutex>
#include <vector>
#include <unordered_map>

namespace OHOS {
namespace Rosen {
class FilterNapi;
class ColorPickerNapi;
class NapiResource {
public:
    NapiResource(const NapiResource &) = delete;
    NapiResource &operator=(const NapiResource &) = delete;

    static NapiResource &getInstance();

    void AddResource(std::shared_ptr<FilterNapi> resource);
    void AddResource(std::shared_ptr<ColorPickerNapi> resource);
    void ReleaseResource(FilterNapi *resource);
    void ReleaseResource(ColorPickerNapi *resource);

private:
    NapiResource();
    ~NapiResource();
    std::unordered_map<FilterNapi *, std::shared_ptr<FilterNapi>> resourcesFilterNapi_;
    std::unordered_map<ColorPickerNapi *, std::shared_ptr<ColorPickerNapi>> resourcesColorPickerNapi_;

    mutable std::mutex mutex_;
};
}  // namespace Rosen
}  // namespace OHOS

#endif  // NAPIRESOURCE_H