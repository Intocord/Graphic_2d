/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#ifndef TYPEFACE_H
#define TYPEFACE_H

#include <functional>
#include <memory>
#include <cstdint>

#include "impl_interface/typeface_impl.h"
#include "text/font_arguments.h"
#include "text/font_style.h"
#include "utils/data.h"
#include "utils/memory_stream.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
class DRAWING_API Typeface {
public:
    explicit Typeface(std::shared_ptr<TypefaceImpl> typefaceImpl) noexcept;
    virtual ~Typeface() = default;

    static std::shared_ptr<Typeface> MakeDefault();
    static std::shared_ptr<Typeface> MakeFromFile(const char path[], int index = 0);
    static std::shared_ptr<Typeface> MakeFromFile(const char path[], const FontArguments& fontArguments);
    static std::shared_ptr<Typeface> MakeFromStream(std::unique_ptr<MemoryStream> memoryStream, int32_t index = 0);
    static std::shared_ptr<Typeface> MakeFromName(const char familyName[], FontStyle fontStyle);
    static void RegisterCallBackFunc(std::function<bool(std::shared_ptr<Typeface>)> func);
    static void UnRegisterCallBackFunc(std::function<bool(std::shared_ptr<Typeface>)> func);
    static std::function<bool(std::shared_ptr<Typeface>)>& GetTypefaceRegisterCallBack();
    static std::function<bool(std::shared_ptr<Typeface>)>& GetTypefaceUnRegisterCallBack();
    static std::vector<std::shared_ptr<Typeface>> GetSystemFonts();

    /**
     * @brief   Get the familyName for this typeface.
     * @return  FamilyName.
     */
    std::string GetFamilyName() const;

    std::string GetFontPath() const;

    /**
     * @brief   Get the fontStyle for this typeface.
     * @return  FontStyle.
     */
    FontStyle GetFontStyle() const;

    /**
     * @brief      Get the size of its contents for the given tag.
     * @param tag  The given table tag.
     * @return     If not present, return 0.
     */
    size_t GetTableSize(uint32_t tag) const;

    /**
     * @brief         Get the size of its contents for the given tag.
     * @param tag     The given table tag.
     * @param offset  The offset in bytes into the table's contents where the copy should start from.
     * @param length  The number of bytes.
     * @param data    Storage address.
     * @return        The number of bytes actually copied into data.
     */
    size_t GetTableData(uint32_t tag, size_t offset, size_t length, void* data) const;

    /**
     * @brief   Get fontStyle is italic.
     * @return  If fontStyle is italic, return true.
     */
    bool GetItalic() const;

    /**
     * @brief   Get a 32bit value for this typeface, unique for the underlying font data.
     * @return  UniqueID.
     */
    uint32_t GetUniqueID() const;

    int32_t GetUnitsPerEm() const;

    std::shared_ptr<Typeface> MakeClone(const FontArguments&) const;

    bool IsCustomTypeface() const;

    /**
     * @brief Serialize this typeface to a new data object.
     */
    std::shared_ptr<Data> Serialize() const;

    /**
     * @brief Serialize this typeface to a preallocated memory.
     */
    bool Serialize(void* dst, size_t dstSize) const;

    /**
     * @brief Create a new typeface instance from font data.
     */
    static std::shared_ptr<Typeface> Deserialize(const void* data, size_t size);

    template<typename T>
    T* GetImpl() const
    {
        if (typefaceImpl_) {
            return typefaceImpl_->DowncastingTo<T>();
        }
        return nullptr;
    }

    /**
     * @brief   Get a 32bit hash for this typeface, unique for the underlying font data.
     * @return  process independent hash
     */
    uint32_t GetHash() const;

    /**
     * @brief Set a 32bit hash for this typeface, unique for the underlying font data.
     */
    void SetHash(uint32_t hash);

    /**
     * @brief   Get serialized data size of typeface. If size has not been set, it is calculated.
     * @return  serialized data size
     */
    uint32_t GetSize() const;

    /**
     * @brief Set serialized data size of typeface.
     */
    void SetSize(uint32_t size);

    /**
     * @brief Calculate hash for the open type font file tables.
     * @return Hash that can be used for raw font data and instantiated typefaces.
     **/
    static uint32_t CalculateHash(const uint8_t *data, size_t datalen);

private:
    std::shared_ptr<TypefaceImpl> typefaceImpl_;
    static std::function<bool(std::shared_ptr<Typeface>)> registerTypefaceCallBack_;
    static std::function<bool(std::shared_ptr<Typeface>)> unregisterTypefaceCallBack_;
    mutable uint32_t size_ {0};
};
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
#endif
