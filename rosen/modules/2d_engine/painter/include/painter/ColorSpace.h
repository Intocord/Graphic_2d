/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef PAINTER_INCLUDE_PAINTER_COLORSPACE_H
#define PAINTER_INCLUDE_PAINTER_COLORSPACE_H

#include <memory>
#include <mutex>

#include "data_stream/DataRef.h"
#include "painter/Types.h"
#include "utils/MatrixX.h"

inline constexpr float EPS_COLOR_SPACE = 1e-4;
struct TransferFunction {
    float mA = 1.0f;
    float mB = 0.0f;
    float mC = 0.0f;
    float mD = 0.0f;
    float mE = 0.0f;
    float mF = 0.0f;
    float mG = 1.0f;
};

inline bool operator==(const TransferFunction &tfb, const TransferFunction &tfa)
{
    return (tfa.mA == tfb.mA && tfa.mB == tfb.mB && tfa.mC == tfb.mC &&
        tfa.mD == tfb.mD && tfa.mE == tfb.mE && tfa.mF == tfb.mF && tfa.mG == tfb.mG);
}

namespace PresetTransferFn {
inline constexpr TransferFunction SRGB = {
    1 / 1.055f, 0.055f / 1.055f, 1 / 12.92f, 0.04045f, 0.0f, 0.0f, 2.4f};

inline constexpr TransferFunction TF2DOT2 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2.2f};

inline constexpr TransferFunction LINEAR = { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };

inline constexpr TransferFunction REC2020 = { 0.909672f, 0.0903276f, 0.222222f, 0.0812429f, 0.0f, 0.0f, 2.22222f };

inline constexpr TransferFunction PQ = {
    -107 / 128.0f, 1.0f, 32 / 2523.0f, 2413 / 128.0f, -2392 / 128.0f, 8192 / 1305.0f, -2.0f};

inline constexpr TransferFunction HLG = {2.0f, 2.0f, 1 / 0.17883277f, 0.28466892f, 0.55991073f, 0.0f, -3.0f};

inline constexpr TransferFunction SRGB_INVERSE = { 1.137283325f, -0.0f, 12.920000076f, 0.003130805f, -0.054969788f,
    -0.0f, 0.416666657f };
} // namespace PresetTransferFn

namespace PresetGamut {
inline const Matrix3 SRGB = Matrix3::MakeFromRowMajor(
    0.436065674f, 0.385147095f, 0.143066406f,
    0.222488403f, 0.716873169f, 0.060607910f,
    0.013916016f, 0.097076416f, 0.714096069f);

inline const Matrix3 ADOBE_RGB = Matrix3::MakeFromRowMajor(
    0.60974, 0.20528, 0.14919,
    0.31111, 0.62567, 0.06322,
    0.01947, 0.06087, 0.74457);

inline const Matrix3 DISPLAY_P3 = Matrix3::MakeFromRowMajor(
    0.515102f, 0.291965f, 0.157153f,
    0.241182f, 0.692236f, 0.0665819f,
    -0.00104941f, 0.0418818f, 0.784378f);

inline const Matrix3 REC2020 = Matrix3::MakeFromRowMajor(
    0.673459f, 0.165661f, 0.125100f,
    0.279033f, 0.675338f, 0.0456288f,
    -0.00193139f, 0.0299794f, 0.797162f);

inline const Matrix3 XYZ = Matrix3::MakeFromRowMajor(
    1.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 1.0f);
} // namespace PresetGamut

constexpr uint32_t COLORSPACE_SERIALIZE_SIZE = sizeof(Matrix3) + sizeof(TransferFunction);

enum class TransferFuncKind { E_BAD, E_SRGB, E_PQ, E_HLG, E_HLGINV };

class ColorSpace {
public:
    static std::shared_ptr<ColorSpace> MakeColorSpace(const TransferFunction& transferFn, const Matrix3& toXYZ);
    static std::shared_ptr<ColorSpace> MakeSRGB();
    static std::shared_ptr<ColorSpace> MakeSRGBLinear();
    static ColorSpace& PeekSRGB();
    bool IsLinear() const;

    /**
     * @brief Determines whether the current ColorSpace is SRGB.
     * @return Returns true if the current ColorSpace is SRGB, otherwise returns false.
     * @version 1.0
     */
    bool IsSRGB() const;
    Matrix3 ToXYZD50() const { return mToXYZD50; }
    const TransferFunction& TransferFn() const { return mTransferFn; }
    /**
     * @brief Return hash value of toXYZD50 mat(calculated when ColorSpace constructed)
     * @return the hash value
     * @version 1.0
     */
    uint32_t ToXYZD50Hash() const { return mToXYZD50Hash; }
    /**
     * @brief Return hash value of transfer function(calculated when ColorSpace constructed)
     * @return the hash value
     * @version 1.0
     */
    uint32_t TransferFnHash() const { return mTransferFnHash; }
    uint64_t Hash() const { return static_cast<uint64_t>(mTransferFnHash) << 32 | mToXYZD50Hash; } // shift 32 bit
    /**
     * @brief Determine whether two ColorSpaces are the same strictly (matrix & fn).
     * @param x First operand to be compared.
     * @param y Second operand to be compared.
     * @return True if they are the same, otherwise false.
     * @version 1.0
     */
    static bool Equals(const std::shared_ptr<ColorSpace>& x, const std::shared_ptr<ColorSpace>& y)
    {
        return Equals(x.get(), y.get());
    }

    /**
     * @brief Determine whether two ColorSpaces are the same strictly (matrix & fn).
     * @param x First operand to be compared.
     * @param y Second operand to be compared.
     * @return True if they are the same, otherwise false.
     * @version 1.0
     */
    static bool Equals(const ColorSpace* x, const ColorSpace* y);

    std::shared_ptr<DataRef> Serialize() const;
    static std::shared_ptr<ColorSpace> Deserialize(const void* data, const size_t size);

    /**
     * @brief Writes text representation of ColorSpace to string.
     * @param indentNum     The number of spaces preceding each line.
     * @return              A string that has already been written into ColorSpace's information.
     */
    std::string DumpInfo(uint32_t indentNum = 0) const;

    /**
     * @brief Return the inversion of toXYZD50 mat(lazily calculated when first called)
     * @return The inversed matrix.
     * @version 1.0
     */
    const Matrix3& ToXYZD50Inverse() const
    {
        InitLazyFields();
        return mToXYZD50Inverse;
    }
    /**
     * @brief Return the inversion of transfer function(lazily calculated when first called)
     * @return The inversed transfer function.
     * @version 1.0
     */
    const TransferFunction& TransferFnInverse() const
    {
        InitLazyFields();
        return mTransferFnInverse;
    }
    ColorSpace(const TransferFunction& transferFn, const Matrix3& toXYZ);
private:
    static std::shared_ptr<ColorSpace> GetSRGBSingleton();
    static std::shared_ptr<ColorSpace> GetSRGBLinearSingleton();
    void InitLazyFields() const;
    TransferFunction mTransferFn = PresetTransferFn::SRGB;
    Matrix3 mToXYZD50 = PresetGamut::SRGB;

    mutable Matrix3 mToXYZD50Inverse;
    mutable TransferFunction mTransferFnInverse;
    mutable std::once_flag mLazyComputeOnce;

    uint32_t mTransferFnHash;
    uint32_t mToXYZD50Hash;
};
#endif // PAINTER_INCLUDE_PAINTER_COLORSPACE_H
