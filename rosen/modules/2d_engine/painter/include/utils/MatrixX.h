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

#ifndef PAINTER_INCLUDE_UTILS_MATRIXX_H
#define PAINTER_INCLUDE_UTILS_MATRIXX_H

#define PAINTER_TYPEMASK_OPTIM_ENABLE

#include "painter/Types.h"
#include "painter/Point.h"
#include "utils/VectorX.h"
#include "utils/utils.h"
#include "dfx/PAINTERLog.h"

// Standard form matrix multiplication:
//          | a b c |       | A B C |
// Let M1 = | d e f |, M2 = | D E F |, then
//          | g h i |       | G H I |
// (M1 * M2).RC(0, 0) = (a b c) dot (A D G)
//
// In order to make interfaces implementation independent, we hide the construtors and force users
//   to use MakeXXX() to initialize matrices.

// The following is for Matrix class developers only, users don't need to read it.
//
// Matrices are by default row major, it means the following matrix
//   | x0 y0 z0 w0 |
//   | x1 y1 z1 w1 |
//   | x2 y2 z2 w2 |
//   | x3 y3 z3 w3 |
// was stored as 4 column vectors:
//   v0 = (x0, y0, z0, w0)
//   v1 = (x1, y1, z1, w1)
//   v2 = (x2, y2, z2, w2)
//   v3 = (x3, y3, z3, w3)

struct Rect;
class RRect;

class Matrix4;
class Matrix3;
class Matrix2;

// ============
// = Matrix 4 =
// ============
class Matrix4 {
    friend class MatrixPriv;

public:
    static inline constexpr size_t DIMENSION = 4;

    static inline constexpr size_t R0 = 0;
    static inline constexpr size_t R1 = 1;
    static inline constexpr size_t R2 = 2;
    static inline constexpr size_t R3 = 3;
    static inline constexpr size_t C0 = 0;
    static inline constexpr size_t C1 = 1;
    static inline constexpr size_t C2 = 2;
    static inline constexpr size_t C3 = 3;

public:
    // Default constructor: MakeIdentity()
    Matrix4();
    ~Matrix4() = default;

    Matrix4(const Matrix4& oth);
    Matrix4& operator=(const Matrix4& oth);

    bool operator==(const Matrix4& oth) const;
    bool operator!=(const Matrix4& oth) const;

    Matrix4& operator+=(const Matrix4& oth);
    Matrix4& operator-=(const Matrix4& oth);
    Matrix4& operator*=(float oth);
    Matrix4& operator/=(float oth);

    static const Matrix4& Identity();
    static const Matrix4& AllZeros();

    // Make a following Matrix4 of the standard form
    //   | rc00 rc01 rc02 rc03 |
    //   | rc10 rc11 rc12 rc13 |
    //   | rc20 rc21 rc22 rc23 |
    //   | rc30 rc31 rc32 rc33 |
    static Matrix4 MakeFromRowMajor(float rc00, float rc01, float rc02, float rc03,
                                    float rc10, float rc11, float rc12, float rc13,
                                    float rc20, float rc21, float rc22, float rc23,
                                    float rc30, float rc31, float rc32, float rc33);
    static Matrix4 MakeFromColMajor(float rc00, float rc10, float rc20, float rc30,
                                    float rc01, float rc11, float rc21, float rc31,
                                    float rc02, float rc12, float rc22, float rc32,
                                    float rc03, float rc13, float rc23, float rc33);
    static Matrix4 MakeFromRows(const Vector4& row0,
                                const Vector4& row1,
                                const Vector4& row2,
                                const Vector4& row3);
    static Matrix4 MakeIdentity();
    static Matrix4 MakeAllZeros();

    static Matrix4 MakeFromMatrix3(const Matrix3& mat3);

    void SetFromRowMajor(float rc00, float rc01, float rc02, float rc03,
                         float rc10, float rc11, float rc12, float rc13,
                         float rc20, float rc21, float rc22, float rc23,
                         float rc30, float rc31, float rc32, float rc33);
    void SetFromRows(const Vector4& row0,
                     const Vector4& row1,
                     const Vector4& row2,
                     const Vector4& row3);
    void SetIdentity();

    void SetRC(size_t r, size_t c, float value);
    float RC(size_t r, size_t c) const;
    const Vector4& Row(size_t r) const;
    Vector4 Col(size_t c) const;

    Matrix4 Transpose() const;
    bool IsIdentity() const;

    // Specific methods for Matrix4
    Matrix4 Inverse() const;

    std::string DumpInfo(uint32_t indentNum = 0, const std::string& name = "Matrix") const;

private:
    Matrix4(float rc00, float rc01, float rc02, float rc03,
            float rc10, float rc11, float rc12, float rc13,
            float rc20, float rc21, float rc22, float rc23,
            float rc30, float rc31, float rc32, float rc33);
    Matrix4(const Vector4& row0,
            const Vector4& row1,
            const Vector4& row2,
            const Vector4& row3);

    Vector4 mMat[DIMENSION];
};

// Cross product of the standard form
Matrix4 operator*(const Matrix4& lhs, const Matrix4& rhs);
Vector4 operator*(const Vector4& lhs, const Matrix4& rhs);
Vector4 operator*(const Matrix4& lhs, const Vector4& rhs);

// ============
// = Matrix 3 =
// ============
class Matrix3 {
    friend class MatrixPriv;

public:
    static inline constexpr size_t DIMENSION = 3;

    // used for DataGroup::transformBuffer to encode to gpu. size must same with sizeof(Matrix3::mMat)
    struct MatrixData {
        Vector3 mat[Matrix3::DIMENSION];
        MatrixData();
        MatrixData(const MatrixData& oth);
        MatrixData& operator=(const MatrixData& oth);
        bool operator==(const Matrix3& oth) const;
        bool operator!=(const Matrix3& oth) const;
    };

    enum class MatMember : int {
        SCALE_X       = 0,
        SKEW_X        = 1,
        TRANS_X       = 2,
        SKEW_Y        = 3,
        SCALE_Y       = 4,
        TRANS_Y       = 5,
        PERSPECTIVE_0 = 6,
        PERSPECTIVE_1 = 7,
        PERSPECTIVE_2 = 8,
    };

    enum class ScaleToFit : uint8_t {
        FILL_SCALE_TO_FIT,   //!< scales in x and y to fill destination Rect
        START_SCALE_TO_FIT,  //!< scales and aligns to left and top
        CENTER_SCALE_TO_FIT, //!< scales and aligns to center
        END_SCALE_TO_FIT,    //!< scales and aligns to right and bottom
    };

    using TypeMask = uint8_t;
    enum TypeMaskBits : TypeMask {
        IDENTITY_MASK    = 0,
        TRANSLATE_MASK   = 0x01,
        SCALE_MASK       = 0x02,
        AFFINE_MASK      = 0x04,
        PERSPECTIVE_MASK = 0x08,
    };

    static inline constexpr size_t R0 = 0;
    static inline constexpr size_t R1 = 1;
    static inline constexpr size_t R2 = 2;
    static inline constexpr size_t C0 = 0;
    static inline constexpr size_t C1 = 1;
    static inline constexpr size_t C2 = 2;

public:
    // Default constructor: MakeIdentity()
    Matrix3();
    ~Matrix3() = default;

    Matrix3(const Matrix3& oth);
    Matrix3& operator=(const Matrix3& oth);

    bool operator==(const MatrixData& matData) const;
    bool operator!=(const MatrixData& matData) const;

    bool operator==(const Matrix3& oth) const;
    bool operator!=(const Matrix3& oth) const;

    Matrix3& operator+=(const Matrix3& oth);
    Matrix3& operator-=(const Matrix3& oth);
    Matrix3& operator*=(float oth);
    Matrix3& operator/=(float oth);

    // ***************
    // * Make matrix *
    // ***************
    static const Matrix3& Identity();
    static const Matrix3& AllZeros();

    // Make a following Matrix3 of the standard form
    //   | rc00 rc01 rc02 |
    //   | rc10 rc11 rc12 |
    //   | rc20 rc21 rc22 |
    static Matrix3 MakeFromRowMajor(float rc00, float rc01, float rc02,
                                    float rc10, float rc11, float rc12,
                                    float rc20, float rc21, float rc22);
    static Matrix3 MakeFromColMajor(float rc00, float rc10, float rc20,
                                    float rc01, float rc11, float rc21,
                                    float rc02, float rc12, float rc22);
    static Matrix3 MakeFromRows(const Vector3& row0,
                                const Vector3& row1,
                                const Vector3& row2);
    static Matrix3 MakeIdentity();
    static Matrix3 MakeAllZeros();

    // Make from Jacobian and Translate (and Persp)
    static Matrix3 MakeFromJT(const Matrix2& jacobian, const Vector2& translate);
    static Matrix3 MakeFromJTP(const Matrix2& jacobian, const Vector2& translate, const Vector3& persp);
    static Matrix3 MakeFromScaleTranslate(float sx, float sy, float tx, float ty);
    // Remove the 3rd row and 3rd column, which is:
    //   | A B c D |
    //   | E F g H |    | A B D |
    //   | i j k l | => | E F H |
    //   | M N o P |    | M N P |
    static Matrix3 MakeFromMatrix4(const Matrix4& mat4);

    static Matrix3 RectToRect(const Rect& src, const Rect& dst, ScaleToFit mode = ScaleToFit::FILL_SCALE_TO_FIT);

    static Matrix3 MakeFromTranslate(float x, float y);
    static Matrix3 MakeFromRotate(float radian);
    static Matrix3 MakeFromRotate(float radian, float x, float y);
    static Matrix3 MakeFromScale(float x, float y);
    static Matrix3 MakeFromScale(float x, float y, float px, float py);
    static Matrix3 MakeFromSkew(float x, float y);
    static Matrix3 MakeFromSkew(float x, float y, float px, float py);

    // ***********************
    // * Set matrix elements *
    // ***********************
    void SetFromRowMajor(float rc00, float rc01, float rc02,
                         float rc10, float rc11, float rc12,
                         float rc20, float rc21, float rc22);
    void SetFromRows(const Vector3& row0,
                     const Vector3& row1,
                     const Vector3& row2);
    void SetIdentity();

    inline void SetRC(size_t r, size_t c, float value)
    {
        if (r >= DIMENSION || c >= DIMENSION) {
            return;
        }
        ResetTypeMask();
        mMat[r][c] = value;
    }

    Matrix3& SetScaleX(float v) { return this->Set(MatMember::SCALE_X, v); }
    Matrix3& SetScaleY(float v) { return this->Set(MatMember::SCALE_Y, v); }
    Matrix3& SetSkewY(float v) { return this->Set(MatMember::SKEW_Y, v); }
    Matrix3& SetSkewX(float v) { return this->Set(MatMember::SKEW_X, v); }
    Matrix3& SetTranslateX(float v) { return this->Set(MatMember::TRANS_X, v); }
    Matrix3& SetTranslateY(float v) { return this->Set(MatMember::TRANS_Y, v); }
    Matrix3& SetPerspX(float v) { return this->Set(MatMember::PERSPECTIVE_0, v); }
    Matrix3& SetPerspY(float v) { return this->Set(MatMember::PERSPECTIVE_1, v); }

    void SetSinCos(float sinV, float cosV, float px, float py);

    /** Sets Matrix to Matrix a multiplied by Matrix b. Either a or b may be this.

        Given:

                | A B C |      | J K L |
            a = | D E F |, b = | M N O |
                | G H I |      | P Q R |

        sets Matrix to:

                    | A B C |   | J K L |   | AJ+BM+CP AK+BN+CQ AL+BO+CR |
            a * b = | D E F | * | M N O | = | DJ+EM+FP DK+EN+FQ DL+EO+FR |
                    | G H I |   | P Q R |   | GJ+HM+IP GK+HN+IQ GL+HO+IR |

        @param a  Matrix on left side of multiply expression
        @param b  Matrix on right side of multiply expression
    */
    void SetConcat(const Matrix3& a, const Matrix3& b);
    void SetSkew(float x, float y, float dx, float dy);
    void SetSkew(float x, float y);
    bool SetPolyToPoly(const Vector2 src[], const Vector2 dst[], int count);
    void SetScaleTranslate(float sx, float sy, float tx, float ty);

    // ***********************
    // * Get matrix elements *
    // ***********************
    inline float RC(size_t r, size_t c) const
    {
        if (r >= DIMENSION || c >= DIMENSION) {
            PAINTER_LOGE("PAINTER::Matrix%{public}zu::RC() - Invalid (r, c) = (%{public}zu, %{public}zu)",
                DIMENSION, r, c);
        }
        return mMat[r][c];
    }

    /**
     * @brief get row data of matrix3
     * @param f copy row data to float** f
     * @version 1.0
     */
    inline void GetRowData(float f[][3]) const // 3 * 3
    {
        for (int r = 0; r < 3; ++r) { // 3 rows
            for (int c = 0; c < 3; ++c) { // 3 cols
                f[r][c] = mMat[r][c];
            }
        }
    }

    inline const Vector3& Row(size_t r) const
    {
        if (r >= DIMENSION) {
            PAINTER_LOGE("PAINTER::Matrix3::Row() - Invalid r = %{public}zu", r);
        }
        return mMat[r];
    }
    Vector3 Col(size_t c) const;

    float GetScale() const;
    float GetMaxScaleFactor() const;
    float GetMinScaleFactor() const;
    bool GetMinMaxScales(float scaleFactors[2]) const;

    float GetScaleX() const { return this->GetMemberByIndex(MatMember::SCALE_X); }
    float GetScaleY() const { return this->GetMemberByIndex(MatMember::SCALE_Y); }
    float GetSkewY() const { return this->GetMemberByIndex(MatMember::SKEW_Y); }
    float GetSkewX() const { return this->GetMemberByIndex(MatMember::SKEW_X); }
    float GetTranslateX() const { return this->GetMemberByIndex(MatMember::TRANS_X); }
    float GetTranslateY() const { return this->GetMemberByIndex(MatMember::TRANS_Y); }
    float GetPerspX() const { return this->GetMemberByIndex(MatMember::PERSPECTIVE_0); }
    float GetPerspY() const { return this->GetMemberByIndex(MatMember::PERSPECTIVE_1); }
    float GetPerspS() const { return this->GetMemberByIndex(MatMember::PERSPECTIVE_2); }

    Matrix2 GetJacobian() const;
    Vector2 GetTranslate() const;
    Vector3 GetPersp() const;

    // ***********************
    // * Get matrix property *
    // ***********************
    inline bool IsIdentity() const { return GetTypeMask() == IDENTITY_MASK; }

    bool IsRotationWithoutScale() const;
    bool IsRotationWithEqualScale() const;
    // Returns true if the matrix is of the following format
    //     | Acosθ -Bsinθ |
    // M = | Bsinθ  Acosθ |
    bool IsSimilarity() const;
    bool IsTranslate() const;
    bool IsScaleTranslate() const;

    /** True if Matrix is 3 by 3 affine matrix

        @return true if Matrix does not contain perspective
    */
    bool IsAffine() const;
   
    /** Fills affine in row major order. Sets affine to:

            | scale-x  skew-x translate-x |
            | skew-y  scale-y translate-y |

        If Matrix contains perspective, returns false and leaves affine unchanged.

        @param affine  storage for 3 by 2 affine matrix; may be nullptr
        @return        true if Matrix does not contain perspective
    */
    bool AsAffine(float affine[6]) const;
    inline TypeMask GetTypeMask() const { return GetFullTypeMask() & PUBLIC_TYPE_MASKS; }
    inline TypeMask GetFullTypeMask() const
    {
        if (mTypeMask & UNKNOWN_TYPE_MASK) {
            mTypeMask = ComputeTypeMask();
        }
        return mTypeMask;
    }

    /** Returns true Matrix maps Rect to another Rect. If true, Matrix is identity,
        or scales, or rotates a multiple of 90 degrees, or mirrors on axes. In all
        cases, Matrix may also have translation. Matrix form is either:

            | scale-x    0    translate-x |
            |    0    scale-y translate-y |
            |    0       0         1      |

        or

            |    0     rotate-x translate-x |
            | rotate-y    0     translate-y |
            |    0        0          1      |

        for non-zero values of scale-x, scale-y, rotate-x, and rotate-y.

        @return  true if Matrix maps one Rect into another
    */
    bool RectStaysRect() const {
        if (mTypeMask & UNKNOWN_TYPE_MASK) {
            mTypeMask = this->ComputeTypeMask();
        }
        return (mTypeMask & RECTSTAYSRECT_MASK) != 0;
    }
    bool IsAxisAligned() const;
    bool HasRotation() const;
    bool HasPerspective() const;

    // *******************
    // * Apply transform *
    // *******************
    void PreTranslate(float x, float y);
    void PostTranslate(float x, float y);
    void PreRotate(float radian);
    void PostRotate(float radian);
    void PreRotate(float radian, float x, float y);
    void PostRotate(float radian, float x, float y);
    void PreScale(float x, float y);
    void PostScale(float x, float y);
    void PreScale(float x, float y, float px, float py);
    void PostScale(float x, float y, float px, float py);
    void PreSkew(float x, float y);
    void PostSkew(float x, float y);
    void PreSkew(float x, float y, float dx, float dy);
    void PostSkew(float x, float y, float dx, float dy);

    // ********************
    // * Matrix operation *
    // ********************
    Rect MapRect(const Rect& r) const;
    Vector2 MapPoint(const Vector2& p) const;
    Vector2 MapVector2(const Vector2& vec2) const;
    float MapRadius(float r) const;

    bool DecomposeScale(Vector2& size, Matrix3* remaining = nullptr) const;
    Matrix3 Transpose() const;
    Matrix3 Inverse() const;

    void PreConcat(const Matrix3& mat);
    void PostConcat(const Matrix3& mat);
    // only for AxisAlign opt
    RRect MapRRectForAxisAlign(const RRect &rrect) const;

    // ****************
    // * Matrix utils *
    // ****************

    /**
     * @brief Writes text representation of Matrix3 to string.
     * @param indentNum     The number of spaces preceding each line.
     * @param name          The name of Matrix3.
     * @return              A string that has already been written into Matrix3's information.
     */
    std::string DumpInfo(uint32_t indentNum = 0, const std::string& name = "Matrix") const;
    const MatrixData& GetData() const;
    bool SetRectToRect(const Rect& src, const Rect& dst, ScaleToFit mode);

private:
    static bool SetPoly2Proc(const Vector2 srcPt[], Matrix3& dst);
    static bool SetPoly3Proc(const Vector2 srcPt[], Matrix3& dst);
    static bool SetPoly4Proc(const Vector2 srcPt[], Matrix3& dst);
    Matrix3(float rc00, float rc01, float rc02,
            float rc10, float rc11, float rc12,
            float rc20, float rc21, float rc22,
            TypeMask typeMask = UNKNOWN_TYPE_MASK);
    Matrix3(const Vector3& row0,
            const Vector3& row1,
            const Vector3& row2);

    inline void CrossImpl(const Matrix3& lhs, const Matrix3& rhs)
    {
#ifdef PAINTER_TYPEMASK_OPTIM_ENABLE
        if (lhs.IsIdentity()) {
            *this = rhs;
            return;
        }
        if (rhs.IsIdentity()) {
            *this = lhs;
            return;
        }
        TypeMask lType = lhs.GetTypeMask();
        TypeMask rType = rhs.GetTypeMask();
        if (((lType | rType) & (AFFINE_MASK | PERSPECTIVE_MASK)) == 0) {
            SetScaleTranslate(lhs.mMat[R0][C0] * rhs.mMat[R0][C0],
                            lhs.mMat[R1][C1] * rhs.mMat[R1][C1],
                            lhs.mMat[R0][C0] * rhs.mMat[R0][C2] + lhs.mMat[R0][C2],
                            lhs.mMat[R1][C1] * rhs.mMat[R1][C2] + lhs.mMat[R1][C2]);
            return;
        }
#endif
        ResetTypeMask();
        const Vector3& c0 = rhs.Row(R0);
        const Vector3& c1 = rhs.Row(R1);
        const Vector3& c2 = rhs.Row(R2);
        auto compute = [&c0, &c1, &c2](const Vector3 &r) {
            return c0 * r[C0] + c1 * r[C1] + c2 * r[C2];
        };
        Vector3 r0 = compute(lhs.Row(R0));
        Vector3 r1 = compute(lhs.Row(R1));
        Vector3 r2 = compute(lhs.Row(R2));

        mMat[R0] = r0;
        mMat[R1] = r1;
        mMat[R2] = r2;
    }
    Vector3 mMat[DIMENSION];
    float& GetMemberByIndex(MatMember i);
    float GetMemberByIndex(MatMember i) const;
    Matrix3& Set(MatMember i, float value)
    {
        ResetTypeMask();
        this->GetMemberByIndex(i) = value;
        return *this;
    }
    static bool IsDataEqual(const Matrix3& lhs, const MatrixData& rhs);

    inline void ResetTypeMask() { mTypeMask = UNKNOWN_TYPE_MASK; }
    inline void SetTypeMask(TypeMask typeMask)
    {
#ifdef PAINTER_TYPEMASK_OPTIM_ENABLE
        if (!(typeMask == UNKNOWN_TYPE_MASK || (typeMask & FULL_TYPE_MASKS) == typeMask)) {
            return;
        }
        mTypeMask = typeMask;
#else
        mTypeMask = UNKNOWN_TYPE_MASK;
#endif
    }
    inline void AndTypeMask(TypeMask typeMask)
    {
#ifdef PAINTER_TYPEMASK_OPTIM_ENABLE
        if (typeMask == UNKNOWN_TYPE_MASK) {
            return;
        }
        mTypeMask &= typeMask;
#else
        mTypeMask = UNKNOWN_TYPE_MASK;
#endif
    }
    inline void OrTypeMask(TypeMask typeMask)
    {
#ifdef PAINTER_TYPEMASK_OPTIM_ENABLE
        if (typeMask == UNKNOWN_TYPE_MASK) {
            return;
        }
        mTypeMask |= typeMask;
#else
        mTypeMask = UNKNOWN_TYPE_MASK;
#endif
    }
    TypeMask ComputeTypeMask() const;
    double ComputeDeterminant() const;
    Matrix3 InverseInner() const;

    static constexpr TypeMask RECTSTAYSRECT_MASK = 0x10;
    static constexpr TypeMask UNKNOWN_TYPE_MASK = 0x80;
    static constexpr TypeMask PUBLIC_TYPE_MASKS = 0x0F;
    static constexpr TypeMask FULL_TYPE_MASKS = 0x1F;
    mutable TypeMask mTypeMask = UNKNOWN_TYPE_MASK;
};
using Matrix3Data = Matrix3::MatrixData;

// Cross product of the standard form
Matrix3 operator*(const Matrix3& lhs, const Matrix3& rhs);
Vector3 operator*(const Vector3& lhs, const Matrix3& rhs);
Vector3 operator*(const Matrix3& lhs, const Vector3& rhs);

// ============
// = Matrix 2 =
// ============
class Matrix2 {
    friend class MatrixPriv;

public:
    static inline constexpr size_t DIMENSION = 2;

public:
    // Default constructor: MakeIdentity()
    Matrix2();
    ~Matrix2() = default;

    Matrix2(const Matrix2& oth);
    Matrix2& operator=(const Matrix2& oth);

    bool operator==(const Matrix2& oth) const;
    bool operator!=(const Matrix2& oth) const;

    Matrix2& operator+=(const Matrix2& oth);
    Matrix2& operator-=(const Matrix2& oth);
    Matrix2& operator*=(float oth);
    Matrix2& operator/=(float oth);

    static const Matrix2& Identity();
    static const Matrix2& AllZeros();

    // Make a following Matrix2 of the standard form
    //   | rc00 rc01 |
    //   | rc10 rc11 |
    static Matrix2 MakeFromRowMajor(float rc00, float rc01,
                                    float rc10, float rc11);
    static Matrix2 MakeFromColMajor(float rc00, float rc10,
                                    float rc01, float rc11);
    static Matrix2 MakeFromRows(const Vector2& row0,
                                const Vector2& row1);
    static Matrix2 MakeIdentity();
    static Matrix2 MakeAllZeros();

    void SetFromRowMajor(float rc00, float rc01,
                         float rc10, float rc11);
    void SetFromRows(const Vector2& row0,
                     const Vector2& row1);
    void SetIdentity();

    void SetRC(size_t r, size_t c, float value);
    float RC(size_t r, size_t c) const;
    const Vector2& Row(size_t r) const;
    Vector2 Col(size_t c) const;

    Matrix2 Transpose() const;
    bool IsIdentity() const;

    // Specific methods for Matrix2
    Matrix2 Inverse() const;

    // optimize for only scale Matrix2.
    Matrix2 InverseOpt(bool onlyScale) const;

    // used for Jacobian matrix
    inline bool IsAxisAligned() const
    {
        return (Math::Equal(RC(0, 0), 0.0f, Math::MATRIX_EPS) && Math::Equal(RC(1, 1), 0.0f, Math::MATRIX_EPS)) ||
            (Math::Equal(RC(0, 1), 0.0f, Math::MATRIX_EPS) && Math::Equal(RC(1, 0), 0.0f, Math::MATRIX_EPS));
    }

    bool IsRotationWithEqualScale() const;

private:
    Matrix2(float rc00, float rc01,
            float rc10, float rc11);
    Matrix2(const Vector2& row0,
            const Vector2& row1);

    Vector2 mMat[DIMENSION];
};

// Cross product of the standard form
Matrix2 operator*(const Matrix2& lhs, const Matrix2& rhs);
Vector2 operator*(const Vector2& lhs, const Matrix2& rhs);
Vector2 operator*(const Matrix2& lhs, const Vector2& rhs);

#endif // PAINTER_INCLUDE_UTILS_MATRIXX_H
