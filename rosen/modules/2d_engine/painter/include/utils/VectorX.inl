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

namespace detail {
template <typename T> struct Calculator {};

constexpr uint32_t VEC_LEN_2 = 2;
constexpr uint32_t VEC_LEN_3 = 3;
constexpr uint32_t VEC_LEN_4 = 4;

#ifdef PAINTER_USE_PLATFORM_SIMD_NEON
template <> struct Calculator<float32x2_t> {
    static inline void SetValue(float32x2_t &value, float a)
    {
        const float values[2] = { a, a };
        value = vld1_f32(values);
    }

    static inline void SetValue(float32x2_t &value, float a, float b)
    {
        const float values[2] = { a, b };
        value = vld1_f32(values);
    }

    static inline float32x2_t Add(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        return vadd_f32(lhs, rhs);
    }

    static inline float32x2_t Sub(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        return vsub_f32(lhs, rhs);
    }

    static inline float32x2_t Mul(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        return vmul_f32(lhs, rhs);
    }

    static inline float32x2_t Reciprocal(const float32x2_t &v)
    {
        float32x2_t estimate = vrecpe_f32(v);
        estimate = vmul_f32(vrecps_f32(estimate, v), estimate);
        estimate = vmul_f32(vrecps_f32(estimate, v), estimate);
        return estimate;
    }

    static inline float32x2_t Div(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        return vmul_f32(lhs, Reciprocal(rhs));
    }

    static inline float Dot(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        float32x2_t m = Mul(lhs, rhs);
        return vget_lane_f32(vpadd_f32(m, m), 0);
    }

    static inline void Simd2fRsqrtLiteration(const float32x2_t &v, float32x2_t &estimate)
    {
        float32x2_t estimate2 = vmul_f32(estimate, v);
        estimate = vmul_f32(estimate, vrsqrts_f32(estimate2, estimate));
    }

    static inline float32x2_t Simd2fRsqrt2(float32x2_t v)
    {
        float32x2_t estimate = vrsqrte_f32(v);
        Simd2fRsqrtLiteration(v, estimate);
        Simd2fRsqrtLiteration(v, estimate);
        return estimate;
    }

    static inline float32x2_t Simd2fSqrt(float32x2_t v)
    {
        return vreinterpret_f32_u32(vand_u32(vtst_u32(vreinterpret_u32_f32(v), vreinterpret_u32_f32(v)),
            vreinterpret_u32_f32(Reciprocal(Simd2fRsqrt2(v)))));
    }

    static inline float Length(const float32x2_t &v)
    {
        float32x2_t m = Mul(v, v);
        return vget_lane_f32(Simd2fSqrt(vpadd_f32(m, m)), 0);
    }

    static inline float32x2_t ComponentMin(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        return vmin_f32(lhs, rhs);
    }

    static inline float32x2_t ComponentMax(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        return vmax_f32(lhs, rhs);
    }

    static inline bool CmpAllNotEq(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        return vget_lane_u64(vreinterpret_u64_u32(vmvn_u32(vceq_f32(lhs, rhs))), 0);
    }

    static inline bool CmpAllEq(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        return !CmpAllNotEq(lhs, rhs);
    }

    static inline bool CmpAllLt(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        return vget_lane_u64(vreinterpret_u64_u32(vmvn_u32(vcge_f32(lhs, rhs))), 0);
    }

    static inline bool CmpAllLtEq(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        return vget_lane_u64(vreinterpret_u64_u32(vmvn_u32(vcgt_f32(lhs, rhs))), 0);
    }

    static inline bool CmpAllGt(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        return vget_lane_u64(vreinterpret_u64_u32(vmvn_u32(vcle_f32(lhs, rhs))), 0);
    }

    static inline bool CmpAllGtEq(const float32x2_t &lhs, const float32x2_t &rhs)
    {
        return vget_lane_u64(vreinterpret_u64_u32(vmvn_u32(vclt_f32(lhs, rhs))), 0);
    }
};

template <> struct Calculator<float32x4_t> {
    static inline void SetValue(float32x4_t &value, float a)
    {
        const float values[4] = { a, a, a, a };
        value = vld1q_f32(values);
    }

    static inline void SetValue(float32x4_t &value, float a, float b, float c, float d)
    {
        const float values[4] = { a, b, c, d };
        value = vld1q_f32(values);
    }

    static inline float32x4_t Add(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        return vaddq_f32(lhs, rhs);
    }

    static inline float32x4_t Sub(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        return vsubq_f32(lhs, rhs);
    }

    static inline float32x4_t Mul(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        return vmulq_f32(lhs, rhs);
    }

    static inline float32x4_t Simd4fReciprocal(float32x4_t v)
    {
        float32x4_t estimate = vrecpeq_f32(v);
        estimate = vmulq_f32(vrecpsq_f32(estimate, v), estimate);
        estimate = vmulq_f32(vrecpsq_f32(estimate, v), estimate);
        return estimate;
    }

    static inline float32x4_t Div(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        float32x4_t recip = Simd4fReciprocal(rhs);
        float32x4_t ret = vmulq_f32(lhs, recip);
        return ret;
    }

    static inline float32x4_t Sum(const float32x4_t &v)
    {
        float32x4_t result = vdupq_n_f32(vgetq_lane_f32(v, 0)); // 0 : idX0
        result = vaddq_f32(result, vdupq_n_f32(vgetq_lane_f32(v, 1))); // 1 : idX1
        result = vaddq_f32(result, vdupq_n_f32(vgetq_lane_f32(v, 2))); // 2 : idX2
        result = vaddq_f32(result, vdupq_n_f32(vgetq_lane_f32(v, 3))); // 3 : idX3
        return result;
    }

    static inline float Dot(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        return vgetq_lane_f32(Sum(vmulq_f32(lhs, rhs)), 0);
    }

    static inline void Simd4fRsqrtLiteration(const float32x4_t &v, float32x4_t &estimate)
    {
        float32x4_t estimate2 = vmulq_f32(estimate, v);
        estimate = vmulq_f32(estimate, vrsqrtsq_f32(estimate2, estimate));
    }

    static inline float32x4_t Simd4fRsqrt2(float32x4_t v)
    {
        float32x4_t estimate = vrsqrteq_f32(v);
        Simd4fRsqrtLiteration(v, estimate);
        Simd4fRsqrtLiteration(v, estimate);
        return estimate;
    }

    static inline float32x4_t Simd4fSqrt(float32x4_t v)
    {
        return vreinterpretq_f32_u32(vandq_u32(vtstq_u32(vreinterpretq_u32_f32(v), vreinterpretq_u32_f32(v)),
            vreinterpretq_u32_f32(Simd4fReciprocal(Simd4fRsqrt2(v)))));
    }

    static inline float Length(const float32x4_t &v)
    {
        float32x4_t sum = Sum(vmulq_f32(v, v));
        return vgetq_lane_f32(Simd4fSqrt(sum), 0);
    }

    static inline bool CmpAllNotEq(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        uint64x2_t ret = vreinterpretq_u64_u32(vmvnq_u32(vceqq_f32(lhs, rhs)));
        return vget_lane_u64(vget_low_u64(ret), 0) || vget_lane_u64(vget_high_u64(ret), 0);
    }

    static inline bool CmpAllEq(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        return !CmpAllNotEq(lhs, rhs);
    }

    static inline bool CmpAllLt(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        uint64x2_t ret = vreinterpretq_u64_u32(vmvnq_u32(vcgeq_f32(lhs, rhs)));
        return vget_lane_u64(vget_low_u64(ret), 0) || vget_lane_u64(vget_high_u64(ret), 0);
    }

    static inline bool CmpAllLtEq(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        uint64x2_t ret = vreinterpretq_u64_u32(vmvnq_u32(vcgtq_f32(lhs, rhs)));
        return vget_lane_u64(vget_low_u64(ret), 0) || vget_lane_u64(vget_high_u64(ret), 0);
    }

    static inline bool CmpAllGt(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        uint64x2_t ret = vreinterpretq_u64_u32(vmvnq_u32(vcleq_f32(lhs, rhs)));
        return vget_lane_u64(vget_low_u64(ret), 0) || vget_lane_u64(vget_high_u64(ret), 0);
    }

    static inline bool CmpAllGtEq(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        uint64x2_t ret = vreinterpretq_u64_u32(vmvnq_u32(vcltq_f32(lhs, rhs)));
        return vget_lane_u64(vget_low_u64(ret), 0) || vget_lane_u64(vget_high_u64(ret), 0);
    }

    static inline float32x4_t ComponentMin(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        return vminq_f32(lhs, rhs);
    }

    static inline float32x4_t ComponentMax(const float32x4_t &lhs, const float32x4_t &rhs)
    {
        return vmaxq_f32(lhs, rhs);
    }
};
#else
/* ********************************Vector2************************************ */
// vector2 has 2 member.
template <> struct Calculator<VecValue<2> > {
    static inline void SetValue(VecValue<VEC_LEN_2> &value, float v)
    {
        value.value[ECast(VectorEnum::VEC_X)] = v;
        value.value[ECast(VectorEnum::VEC_Y)] = v;
    }

    static inline void SetValue(VecValue<VEC_LEN_2> &value, float a, float b)
    {
        value.value[ECast(VectorEnum::VEC_X)] = a;
        value.value[ECast(VectorEnum::VEC_Y)] = b;
    }

    static inline VecValue<VEC_LEN_2> ComponentMin(const VecValue<VEC_LEN_2> &lhs, const VecValue<VEC_LEN_2> &rhs)
    {
        VecValue<VEC_LEN_2> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = fmin(lhs.value[ECast(VectorEnum::VEC_X)],
            rhs.value[ECast(VectorEnum::VEC_X)]);
        result.value[ECast(VectorEnum::VEC_Y)] = fmin(lhs.value[ECast(VectorEnum::VEC_Y)],
            rhs.value[ECast(VectorEnum::VEC_Y)]);
        return result;
    }

    static inline VecValue<VEC_LEN_2> ComponentMax(const VecValue<VEC_LEN_2> &lhs, const VecValue<VEC_LEN_2> &rhs)
    {
        VecValue<VEC_LEN_2> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = fmax(lhs.value[ECast(VectorEnum::VEC_X)],
            rhs.value[ECast(VectorEnum::VEC_X)]);
        result.value[ECast(VectorEnum::VEC_Y)] = fmax(lhs.value[ECast(VectorEnum::VEC_Y)],
            rhs.value[ECast(VectorEnum::VEC_Y)]);
        return result;
    }

    static inline bool CmpAllEq(const VecValue<VEC_LEN_2> &lhs, const VecValue<VEC_LEN_2> &rhs)
    {
        return (Math::Equal(lhs.value[ECast(VectorEnum::VEC_X)], rhs.value[ECast(VectorEnum::VEC_X)]) &&
            Math::Equal(lhs.value[ECast(VectorEnum::VEC_Y)], rhs.value[ECast(VectorEnum::VEC_Y)]));
    }

    static inline bool CmpAllLt(const VecValue<VEC_LEN_2> &lhs, const VecValue<VEC_LEN_2> &rhs)
    {
        return (lhs.value[ECast(VectorEnum::VEC_X)] < rhs.value[ECast(VectorEnum::VEC_X)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Y)] < rhs.value[ECast(VectorEnum::VEC_Y)]);
    }

    static inline bool CmpAllLtEq(const VecValue<VEC_LEN_2> &lhs, const VecValue<VEC_LEN_2> &rhs)
    {
        return (lhs.value[ECast(VectorEnum::VEC_X)] <= rhs.value[ECast(VectorEnum::VEC_X)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Y)] <= rhs.value[ECast(VectorEnum::VEC_Y)]);
    }

    static inline bool CmpAllGt(const VecValue<VEC_LEN_2> &lhs, const VecValue<VEC_LEN_2> &rhs)
    {
        return (lhs.value[ECast(VectorEnum::VEC_X)] > rhs.value[ECast(VectorEnum::VEC_X)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Y)] > rhs.value[ECast(VectorEnum::VEC_Y)]);
    }

    static inline bool CmpAllGtEq(const VecValue<VEC_LEN_2> &lhs, const VecValue<VEC_LEN_2> &rhs)
    {
        return (lhs.value[ECast(VectorEnum::VEC_X)] >= rhs.value[ECast(VectorEnum::VEC_X)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Y)] >= rhs.value[ECast(VectorEnum::VEC_Y)]);
    }

    static inline VecValue<VEC_LEN_2> Add(const VecValue<VEC_LEN_2> &lhs, const VecValue<VEC_LEN_2> &rhs)
    {
        VecValue<VEC_LEN_2> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] +
            rhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] +
            rhs.value[ECast(VectorEnum::VEC_Y)];
        return result;
    }

    static inline VecValue<VEC_LEN_2> Sub(const VecValue<VEC_LEN_2> &lhs, const VecValue<VEC_LEN_2> &rhs)
    {
        VecValue<VEC_LEN_2> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] -
            rhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] -
            rhs.value[ECast(VectorEnum::VEC_Y)];
        return result;
    }

    static inline VecValue<VEC_LEN_2> Mul(const VecValue<VEC_LEN_2> &lhs, const VecValue<VEC_LEN_2> &rhs)
    {
        VecValue<VEC_LEN_2> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] *
            rhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] *
            rhs.value[ECast(VectorEnum::VEC_Y)];
        return result;
    }

    static inline VecValue<VEC_LEN_2> Div(const VecValue<VEC_LEN_2> &lhs, const VecValue<VEC_LEN_2> &rhs)
    {
        VecValue<VEC_LEN_2> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] /
            rhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] /
            rhs.value[ECast(VectorEnum::VEC_Y)];
        return result;
    }

    static inline float Dot(const VecValue<VEC_LEN_2> &lhs, const VecValue<VEC_LEN_2> &rhs)
    {
        return lhs.value[ECast(VectorEnum::VEC_X)] * rhs.value[ECast(VectorEnum::VEC_X)] +
            lhs.value[ECast(VectorEnum::VEC_Y)] * rhs.value[ECast(VectorEnum::VEC_Y)];
    }

    static inline float Length(const VecValue<VEC_LEN_2> &v)
    {
        return static_cast<float>(sqrt(Dot(v, v)));
    }
};

/* ********************************Vector3************************************ */
// vector3 has 3 member.
template <> struct Calculator<VecValue<3> > {
    static inline VecValue<VEC_LEN_3> Add(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        VecValue<VEC_LEN_3> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] +
            rhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] +
            rhs.value[ECast(VectorEnum::VEC_Y)];
        result.value[ECast(VectorEnum::VEC_Z)] = lhs.value[ECast(VectorEnum::VEC_Z)] +
            rhs.value[ECast(VectorEnum::VEC_Z)];
        return result;
    }

    static inline VecValue<VEC_LEN_3> Sub(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        VecValue<VEC_LEN_3> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] -
            rhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] -
            rhs.value[ECast(VectorEnum::VEC_Y)];
        result.value[ECast(VectorEnum::VEC_Z)] = lhs.value[ECast(VectorEnum::VEC_Z)] -
            rhs.value[ECast(VectorEnum::VEC_Z)];
        return result;
    }

    static inline VecValue<VEC_LEN_3> Mul(const VecValue<VEC_LEN_3> &lhs, float value)
    {
        VecValue<VEC_LEN_3> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] / value;
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] / value;
        result.value[ECast(VectorEnum::VEC_Z)] = lhs.value[ECast(VectorEnum::VEC_Z)] / value;
        return result;
    }

    static inline VecValue<VEC_LEN_3> Mul(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        VecValue<VEC_LEN_3> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] *
            rhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] *
            rhs.value[ECast(VectorEnum::VEC_Y)];
        result.value[ECast(VectorEnum::VEC_Z)] = lhs.value[ECast(VectorEnum::VEC_Z)] *
            rhs.value[ECast(VectorEnum::VEC_Z)];
        return result;
    }

    static inline VecValue<VEC_LEN_3> Div(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        VecValue<VEC_LEN_3> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] /
            rhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] /
            rhs.value[ECast(VectorEnum::VEC_Y)];
        result.value[ECast(VectorEnum::VEC_Z)] = lhs.value[ECast(VectorEnum::VEC_Z)] /
            rhs.value[ECast(VectorEnum::VEC_Z)];
        return result;
    }

    static inline float Dot(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        return lhs.value[ECast(VectorEnum::VEC_X)] * rhs.value[ECast(VectorEnum::VEC_X)] +
            lhs.value[ECast(VectorEnum::VEC_Y)] * rhs.value[ECast(VectorEnum::VEC_Y)] +
            lhs.value[ECast(VectorEnum::VEC_Z)] * rhs.value[ECast(VectorEnum::VEC_Z)];
    }

    static inline float Length(const VecValue<VEC_LEN_3> &v)
    {
        return static_cast<float>(sqrt(Dot(v, v)));
    }

    static inline float Distance(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        auto dir = Sub(lhs, rhs);
        return Length(dir);
    }

    static inline void SetValue(VecValue<VEC_LEN_3> &value, float a)
    {
        value.value[ECast(VectorEnum::VEC_X)] = a;
        value.value[ECast(VectorEnum::VEC_Y)] = a;
        value.value[ECast(VectorEnum::VEC_Z)] = a;
    }

    static inline void SetValue(VecValue<VEC_LEN_3> &value, float a, float b, float c, float)
    {
        value.value[ECast(VectorEnum::VEC_X)] = a;
        value.value[ECast(VectorEnum::VEC_Y)] = b;
        value.value[ECast(VectorEnum::VEC_Z)] = c;
    }

    static inline VecValue<VEC_LEN_3> Normalize(const VecValue<VEC_LEN_3> &lhs)
    {
        float rsqrt = 1.f / sqrt(Dot(lhs, lhs));
        return Mul(lhs, rsqrt);
    }

    static inline VecValue<VEC_LEN_3> Cross(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        VecValue<VEC_LEN_3> result = {};
        result[ECast(VectorEnum::VEC_X)] = lhs[ECast(VectorEnum::VEC_Y)] * rhs[ECast(VectorEnum::VEC_Z)] -
            lhs[ECast(VectorEnum::VEC_Z)] * rhs[ECast(VectorEnum::VEC_Y)];
        result[ECast(VectorEnum::VEC_Y)] = lhs[ECast(VectorEnum::VEC_Z)] * rhs[ECast(VectorEnum::VEC_X)] -
            lhs[ECast(VectorEnum::VEC_X)] * rhs[ECast(VectorEnum::VEC_Z)];
        result[ECast(VectorEnum::VEC_Z)] = lhs[ECast(VectorEnum::VEC_X)] * rhs[ECast(VectorEnum::VEC_Y)] -
            lhs[ECast(VectorEnum::VEC_Y)] * rhs[ECast(VectorEnum::VEC_X)];
        return result;
    }

    static inline VecValue<VEC_LEN_3> ComponentMin(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        VecValue<VEC_LEN_3> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = fmin(lhs.value[ECast(VectorEnum::VEC_X)],
            rhs.value[ECast(VectorEnum::VEC_X)]);
        result.value[ECast(VectorEnum::VEC_Y)] = fmin(lhs.value[ECast(VectorEnum::VEC_Y)],
            rhs.value[ECast(VectorEnum::VEC_Y)]);
        result.value[ECast(VectorEnum::VEC_Z)] = fmin(lhs.value[ECast(VectorEnum::VEC_Z)],
            rhs.value[ECast(VectorEnum::VEC_Z)]);
        return result;
    }

    static inline VecValue<VEC_LEN_3> ComponentMax(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        VecValue<VEC_LEN_3> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = fmax(lhs.value[ECast(VectorEnum::VEC_X)],
            rhs.value[ECast(VectorEnum::VEC_X)]);
        result.value[ECast(VectorEnum::VEC_Y)] = fmax(lhs.value[ECast(VectorEnum::VEC_Y)],
            rhs.value[ECast(VectorEnum::VEC_Y)]);
        result.value[ECast(VectorEnum::VEC_Z)] = fmax(lhs.value[ECast(VectorEnum::VEC_Z)],
            rhs.value[ECast(VectorEnum::VEC_Z)]);
        return result;
    }

    static inline bool CmpAllEq(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        return (Math::Equal(lhs.value[ECast(VectorEnum::VEC_X)], rhs.value[ECast(VectorEnum::VEC_X)]) &&
            Math::Equal(lhs.value[ECast(VectorEnum::VEC_Y)], rhs.value[ECast(VectorEnum::VEC_Y)]) &&
            Math::Equal(lhs.value[ECast(VectorEnum::VEC_Z)], rhs.value[ECast(VectorEnum::VEC_Z)]));
    }

    static inline bool CmpAllLt(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        return (lhs.value[ECast(VectorEnum::VEC_X)] < rhs.value[ECast(VectorEnum::VEC_X)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Y)] < rhs.value[ECast(VectorEnum::VEC_Y)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Z)] < rhs.value[ECast(VectorEnum::VEC_Z)]);
    }

    static inline bool CmpAllLtEq(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        return (lhs.value[ECast(VectorEnum::VEC_X)] <= rhs.value[ECast(VectorEnum::VEC_X)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Y)] <= rhs.value[ECast(VectorEnum::VEC_Y)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Z)] <= rhs.value[ECast(VectorEnum::VEC_Z)]);
    }

    static inline bool CmpAllGt(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        return (lhs.value[ECast(VectorEnum::VEC_X)] > rhs.value[ECast(VectorEnum::VEC_X)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Y)] > rhs.value[ECast(VectorEnum::VEC_Y)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Z)] > rhs.value[ECast(VectorEnum::VEC_Z)]);
    }

    static inline bool CmpAllGtEq(const VecValue<VEC_LEN_3> &lhs, const VecValue<VEC_LEN_3> &rhs)
    {
        return (lhs.value[ECast(VectorEnum::VEC_X)] >= rhs.value[ECast(VectorEnum::VEC_X)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Y)] >= rhs.value[ECast(VectorEnum::VEC_Y)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Z)] >= rhs.value[ECast(VectorEnum::VEC_Z)]);
    }
};

/* ********************************Vector4************************************ */
// vector4 has 4 member.
template <> struct Calculator<VecValue<4> > {
    static inline VecValue<VEC_LEN_4> Add(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        VecValue<VEC_LEN_4> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] +
            rhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] +
            rhs.value[ECast(VectorEnum::VEC_Y)];
        result.value[ECast(VectorEnum::VEC_Z)] = lhs.value[ECast(VectorEnum::VEC_Z)] +
            rhs.value[ECast(VectorEnum::VEC_Z)];
        result.value[ECast(VectorEnum::VEC_W)] = lhs.value[ECast(VectorEnum::VEC_W)] +
            rhs.value[ECast(VectorEnum::VEC_W)];
        return result;
    }

    static inline VecValue<VEC_LEN_4> Sub(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        VecValue<VEC_LEN_4> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] -
            rhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] -
            rhs.value[ECast(VectorEnum::VEC_Y)];
        result.value[ECast(VectorEnum::VEC_Z)] = lhs.value[ECast(VectorEnum::VEC_Z)] -
            rhs.value[ECast(VectorEnum::VEC_Z)];
        result.value[ECast(VectorEnum::VEC_W)] = lhs.value[ECast(VectorEnum::VEC_W)] -
            rhs.value[ECast(VectorEnum::VEC_W)];
        return result;
    }

    static inline VecValue<VEC_LEN_4> Cross(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        VecValue<VEC_LEN_4> result = {};
        result[ECast(VectorEnum::VEC_X)] = lhs[ECast(VectorEnum::VEC_Y)] * rhs[ECast(VectorEnum::VEC_Z)] -
            lhs[ECast(VectorEnum::VEC_Z)] * rhs[ECast(VectorEnum::VEC_Y)];
        result[ECast(VectorEnum::VEC_Y)] = lhs[ECast(VectorEnum::VEC_Z)] * rhs[ECast(VectorEnum::VEC_X)] -
            lhs[ECast(VectorEnum::VEC_X)] * rhs[ECast(VectorEnum::VEC_Z)];
        result[ECast(VectorEnum::VEC_Z)] = lhs[ECast(VectorEnum::VEC_X)] * rhs[ECast(VectorEnum::VEC_Y)] -
            lhs[ECast(VectorEnum::VEC_Y)] * rhs[ECast(VectorEnum::VEC_X)];
        result[ECast(VectorEnum::VEC_W)] = 0.0;
        return result;
    }

    static inline VecValue<VEC_LEN_4> Mul(const VecValue<VEC_LEN_4> &lhs, float value)
    {
        VecValue<VEC_LEN_4> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] * value;
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] * value;
        result.value[ECast(VectorEnum::VEC_Z)] = lhs.value[ECast(VectorEnum::VEC_Z)] * value;
        result.value[ECast(VectorEnum::VEC_W)] = lhs.value[ECast(VectorEnum::VEC_W)] * value;
        return result;
    }

    static inline VecValue<VEC_LEN_4> Mul(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        VecValue<VEC_LEN_4> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] *
            rhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] *
            rhs.value[ECast(VectorEnum::VEC_Y)];
        result.value[ECast(VectorEnum::VEC_Z)] = lhs.value[ECast(VectorEnum::VEC_Z)] *
            rhs.value[ECast(VectorEnum::VEC_Z)];
        result.value[ECast(VectorEnum::VEC_W)] = lhs.value[ECast(VectorEnum::VEC_W)] *
            rhs.value[ECast(VectorEnum::VEC_W)];
        return result;
    }

    static inline VecValue<VEC_LEN_4> Div(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        VecValue<VEC_LEN_4> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = lhs.value[ECast(VectorEnum::VEC_X)] /
            rhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = lhs.value[ECast(VectorEnum::VEC_Y)] /
            rhs.value[ECast(VectorEnum::VEC_Y)];
        result.value[ECast(VectorEnum::VEC_Z)] = lhs.value[ECast(VectorEnum::VEC_Z)] /
            rhs.value[ECast(VectorEnum::VEC_Z)];
        result.value[ECast(VectorEnum::VEC_W)] = lhs.value[ECast(VectorEnum::VEC_W)] /
            rhs.value[ECast(VectorEnum::VEC_W)];
        return result;
    }

    static inline float Dot(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        return lhs.value[ECast(VectorEnum::VEC_X)] * rhs.value[ECast(VectorEnum::VEC_X)] +
            lhs.value[ECast(VectorEnum::VEC_Y)] * rhs.value[ECast(VectorEnum::VEC_Y)] +
            lhs.value[ECast(VectorEnum::VEC_Z)] * rhs.value[ECast(VectorEnum::VEC_Z)] +
            lhs.value[ECast(VectorEnum::VEC_W)] * rhs.value[ECast(VectorEnum::VEC_W)];
    }

    static inline float Length(const VecValue<VEC_LEN_4> &v)
    {
        return static_cast<float>(sqrt(Dot(v, v)));
    }

    static inline float Distance(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        auto dir = Sub(lhs, rhs);
        return Length(dir);
    }

    static inline void SetValue(VecValue<VEC_LEN_4> &value, float a)
    {
        value.value[ECast(VectorEnum::VEC_X)] = a;
        value.value[ECast(VectorEnum::VEC_Y)] = a;
        value.value[ECast(VectorEnum::VEC_Z)] = a;
        value.value[ECast(VectorEnum::VEC_W)] = a;
    }

    static inline void SetValue(VecValue<VEC_LEN_4> &value, float a, float b, float c, float d)
    {
        value.value[ECast(VectorEnum::VEC_X)] = a;
        value.value[ECast(VectorEnum::VEC_Y)] = b;
        value.value[ECast(VectorEnum::VEC_Z)] = c;
        value.value[ECast(VectorEnum::VEC_W)] = d;
    }

    static inline VecValue<VEC_LEN_4> Normalize(const VecValue<VEC_LEN_4> &lhs)
    {
        float rsqrt = 1.f / sqrt(Dot(lhs, lhs));
        return Mul(lhs, rsqrt);
    }

    static inline VecValue<VEC_LEN_4> ComponentMin(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        VecValue<VEC_LEN_4> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = fmin(lhs.value[ECast(VectorEnum::VEC_X)],
            rhs.value[ECast(VectorEnum::VEC_X)]);
        result.value[ECast(VectorEnum::VEC_Y)] = fmin(lhs.value[ECast(VectorEnum::VEC_Y)],
            rhs.value[ECast(VectorEnum::VEC_Y)]);
        result.value[ECast(VectorEnum::VEC_Z)] = fmin(lhs.value[ECast(VectorEnum::VEC_Z)],
            rhs.value[ECast(VectorEnum::VEC_Z)]);
        result.value[ECast(VectorEnum::VEC_W)] = fmin(lhs.value[ECast(VectorEnum::VEC_W)],
            rhs.value[ECast(VectorEnum::VEC_W)]);
        return result;
    }

    static inline VecValue<VEC_LEN_4> ComponentMax(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        VecValue<VEC_LEN_4> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = fmax(lhs.value[ECast(VectorEnum::VEC_X)],
            rhs.value[ECast(VectorEnum::VEC_X)]);
        result.value[ECast(VectorEnum::VEC_Y)] = fmax(lhs.value[ECast(VectorEnum::VEC_Y)],
            rhs.value[ECast(VectorEnum::VEC_Y)]);
        result.value[ECast(VectorEnum::VEC_Z)] = fmax(lhs.value[ECast(VectorEnum::VEC_Z)],
            rhs.value[ECast(VectorEnum::VEC_Z)]);
        result.value[ECast(VectorEnum::VEC_W)] = fmax(lhs.value[ECast(VectorEnum::VEC_W)],
            rhs.value[ECast(VectorEnum::VEC_W)]);
        return result;
    }

    static inline bool CmpAllEq(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        return (Math::Equal(lhs.value[ECast(VectorEnum::VEC_X)], rhs.value[ECast(VectorEnum::VEC_X)]) &&
            Math::Equal(lhs.value[ECast(VectorEnum::VEC_Y)], rhs.value[ECast(VectorEnum::VEC_Y)]) &&
            Math::Equal(lhs.value[ECast(VectorEnum::VEC_Z)], rhs.value[ECast(VectorEnum::VEC_Z)]) &&
            Math::Equal(lhs.value[ECast(VectorEnum::VEC_W)], rhs.value[ECast(VectorEnum::VEC_W)]));
    }

    static inline bool CmpAllLt(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        return (lhs.value[ECast(VectorEnum::VEC_X)] < rhs.value[ECast(VectorEnum::VEC_X)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Y)] < rhs.value[ECast(VectorEnum::VEC_Y)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Z)] < rhs.value[ECast(VectorEnum::VEC_Z)]) ||
            (lhs.value[ECast(VectorEnum::VEC_W)] < rhs.value[ECast(VectorEnum::VEC_W)]);
    }

    static inline bool CmpAllLtEq(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        return (lhs.value[ECast(VectorEnum::VEC_X)] <= rhs.value[ECast(VectorEnum::VEC_X)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Y)] <= rhs.value[ECast(VectorEnum::VEC_Y)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Z)] <= rhs.value[ECast(VectorEnum::VEC_Z)]) ||
            (lhs.value[ECast(VectorEnum::VEC_W)] <= rhs.value[ECast(VectorEnum::VEC_W)]);
    }

    static inline bool CmpAllGt(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        return (lhs.value[ECast(VectorEnum::VEC_X)] > rhs.value[ECast(VectorEnum::VEC_X)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Y)] > rhs.value[ECast(VectorEnum::VEC_Y)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Z)] > rhs.value[ECast(VectorEnum::VEC_Z)]) ||
            (lhs.value[ECast(VectorEnum::VEC_W)] > rhs.value[ECast(VectorEnum::VEC_W)]);
    }

    static inline bool CmpAllGtEq(const VecValue<VEC_LEN_4> &lhs, const VecValue<VEC_LEN_4> &rhs)
    {
        return (lhs.value[ECast(VectorEnum::VEC_X)] >= rhs.value[ECast(VectorEnum::VEC_X)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Y)] >= rhs.value[ECast(VectorEnum::VEC_Y)]) ||
            (lhs.value[ECast(VectorEnum::VEC_Z)] >= rhs.value[ECast(VectorEnum::VEC_Z)]) ||
            (lhs.value[ECast(VectorEnum::VEC_W)] >= rhs.value[ECast(VectorEnum::VEC_W)]);
    }

    static inline VecValue<VEC_LEN_4> GetConjugate(const VecValue<VEC_LEN_4> &lhs)
    {
        VecValue<VEC_LEN_4> result = {};
        result.value[ECast(VectorEnum::VEC_X)] = -lhs.value[ECast(VectorEnum::VEC_X)];
        result.value[ECast(VectorEnum::VEC_Y)] = -lhs.value[ECast(VectorEnum::VEC_Y)];
        result.value[ECast(VectorEnum::VEC_Z)] = -lhs.value[ECast(VectorEnum::VEC_Z)];
        result.value[ECast(VectorEnum::VEC_W)] = lhs.value[ECast(VectorEnum::VEC_W)];
        return result;
    }

    static inline VecValue<VEC_LEN_4> Madd(const VecValue<VEC_LEN_4> &mul1,
                                           const VecValue<VEC_LEN_4> &mul2, const VecValue<VEC_LEN_4> &add)
    {
        return Add(Mul(mul1, mul2), add);
    }

    static inline VecValue<4> Lerp(const VecValue<4> &src, const VecValue<4> &dest, const VecValue<4> &alpha)
    {
        return Madd(Sub(dest, src), alpha, src);
    }
};
#endif
}

inline Vector2::Vector2()
{
    detail::Calculator<MemType>::SetValue(value, 0);
}

inline Vector2::Vector2(float v)
{
    detail::Calculator<MemType>::SetValue(value, v, v);
}

inline Vector2::Vector2(float tx, float ty)
{
    detail::Calculator<MemType>::SetValue(value, tx, ty);
}

inline Vector2::Vector2(const Vector2 &v) : value(v.value) {}

inline Vector2::Vector2(MemType value) : value(value) {}

inline float &Vector2::operator [] (size_t index)
{
    return (&x)[index];
}

inline float Vector2::operator [] (size_t index) const
{
    return (&x)[index];
}

inline Vector2 &Vector2::operator += (const Vector2 &v)
{
    value = detail::Calculator<MemType>::Add(value, v.value);
    return *this;
}

inline Vector2 &Vector2::operator -= (const Vector2 &v)
{
    value = detail::Calculator<MemType>::Sub(value, v.value);
    return *this;
}

inline Vector2 &Vector2::operator *= (const Vector2 &v)
{
    value = detail::Calculator<MemType>::Mul(value, v.value);
    return *this;
}

inline Vector2 &Vector2::operator /= (const Vector2 &v)
{
    value = detail::Calculator<MemType>::Div(value, v.value);
    return *this;
}

inline Vector2 &Vector2::operator += (float v)
{
    value = detail::Calculator<MemType>::Add(value, Vector2(v).value);
    return *this;
}

inline Vector2 &Vector2::operator -= (float v)
{
    value = detail::Calculator<MemType>::Sub(value, Vector2(v).value);
    return *this;
}

inline Vector2 &Vector2::operator *= (float v)
{
    value = detail::Calculator<MemType>::Mul(value, Vector2(v).value);
    return *this;
}

inline Vector2 &Vector2::operator /= (float v)
{
    value = detail::Calculator<MemType>::Div(value, Vector2(v).value);
    return *this;
}

inline Vector2 &Vector2::operator = (const Vector2 &v)
{
    if (this != &v) {
        value = v.value;
    }
    return *this;
}

inline Vector2 Vector2::operator - () const
{
    return Vector2(detail::Calculator<MemType>::Sub(Vector2(0.0f).value, value));
}

inline float Vector2::Cross(const Vector2 &v) const
{
    return x * v.y - v.x * y;
}

inline float Vector2::Dot(const Vector2 &v) const
{
    return detail::Calculator<MemType>::Dot(value, v.value);
}

inline float Vector2::Length() const
{
    return detail::Calculator<MemType>::Length(value);
}

inline Vector2 Vector2::ComponentMin(const Vector2 &v) const
{
    return Vector2(detail::Calculator<MemType>::ComponentMin(value, v.value));
}

inline Vector2 Vector2::ComponentMax(const Vector2 &v) const
{
    return Vector2(detail::Calculator<MemType>::ComponentMax(value, v.value));
}

inline bool Vector2::IsEqual(const Vector2 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllEq(value, rhs.value);
}

inline bool Vector2::IsLessThan(const Vector2 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllLt(value, rhs.value);
}

inline bool Vector2::IsLessEqualThan(const Vector2 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllLtEq(value, rhs.value);
}

inline bool Vector2::IsGreaterThan(const Vector2 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllGt(value, rhs.value);
}

inline bool Vector2::IsGreaterEqualThan(const Vector2 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllGtEq(value, rhs.value);
}

inline float Vector2::GetMaxElement() const
{
    return std::max<float>(x, y);
}

inline float Vector2::GetMinElement() const
{
    return std::min<float>(x, y);
}

inline Vector2& Vector2::Normalize()
{
    *this /= Length();
    return *this;
}

inline Vector3::Vector3()
{
    detail::Calculator<MemType>::SetValue(value, 0);
}

inline Vector3::Vector3(float v)
{
    detail::Calculator<MemType>::SetValue(value, v);
}

inline Vector3::Vector3(float tx, float ty, float tz)
{
    detail::Calculator<MemType>::SetValue(value, tx, ty, tz, 0);
}

inline Vector3::Vector3(const Vector3 &v) : value(v.value) {}

inline Vector3::Vector3(const Vector4 &v)
{
    detail::Calculator<MemType>::SetValue(value, v.x, v.y, v.z, 0);
}

inline Vector3::Vector3(MemType v) : value(v) {}

inline Vector3 &Vector3::operator = (const Vector3 &v)
{
    if (this != &v) {
        value = v.value;
    }
    return *this;
}

inline Vector3 &Vector3::operator += (const Vector3 &v)
{
    value = detail::Calculator<MemType>::Add(value, v.value);
    return *this;
}

inline Vector3 &Vector3::operator -= (const Vector3 &v)
{
    value = detail::Calculator<MemType>::Sub(value, v.value);
    return *this;
}

inline Vector3 &Vector3::operator += (float v)
{
    value = detail::Calculator<MemType>::Add(value, Vector3 { v, v, v }.value);
    return *this;
}

inline Vector3 &Vector3::operator -= (float v)
{
    value = detail::Calculator<MemType>::Sub(value, Vector3 { v, v, v }.value);
    return *this;
}

inline Vector3 &Vector3::operator *= (const Vector3 &v)
{
    value = detail::Calculator<MemType>::Mul(value, v.value);
    return *this;
}

inline Vector3 &Vector3::operator /= (const Vector3 &v)
{
    value = detail::Calculator<MemType>::Div(value, v.value);
    return *this;
}

inline Vector3 &Vector3::operator *= (float v)
{
    value = detail::Calculator<MemType>::Mul(value, Vector3 { v, v, v }.value);
    return *this;
}

inline Vector3 &Vector3::operator /= (float v)
{
    value = detail::Calculator<MemType>::Div(value, Vector3 { v }.value);
    return *this;
}

inline bool Vector3::operator == (const Vector3 &v) const
{
    return detail::Calculator<MemType>::CmpAllEq(value, v.value);
}

inline bool Vector3::operator != (const Vector3 &v) const
{
    return !(*this == v);
}

inline float &Vector3::operator [] (size_t index)
{
    return (&x)[index];
}

inline float Vector3::operator [] (size_t index) const
{
    return (&x)[index];
}

inline float Vector3::Dot(const Vector3 &v) const
{
    return detail::Calculator<MemType>::Dot(value, v.value);
}

inline Vector3 Vector3::Cross(const Vector3 &v) const
{
    return Vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
}

inline float Vector3::Length() const
{
    return detail::Calculator<MemType>::Length(value);
}

inline Vector3 Vector3::ComponentMin(const Vector3 &v) const
{
    return Vector3(detail::Calculator<MemType>::ComponentMin(value, v.value));
}

inline Vector3 Vector3::ComponentMax(const Vector3 &v) const
{
    return Vector3(detail::Calculator<MemType>::ComponentMin(value, v.value));
}

inline bool Vector3::IsLessThan(const Vector3 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllLt(value, rhs.value);
}

inline bool Vector3::IsLessEqualThan(const Vector3 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllLtEq(value, rhs.value);
}

inline bool Vector3::IsGreaterThan(const Vector3 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllGt(value, rhs.value);
}

inline bool Vector3::IsGreaterEqualThan(const Vector3 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllGtEq(value, rhs.value);
}

inline bool Vector3::IsEqual(const Vector3 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllEq(value, rhs.value);
}

inline float Vector3::GetMaxElement() const
{
    return std::max<float>(x, std::max<float>(y, z));
}

inline float Vector3::GetMinElement() const
{
    return std::min<float>(x, std::min<float>(y, z));
}

inline bool Vector3::IsValid() const
{
    if (std::isnan(x) || std::isinf(x) || std::isnan(y) || std::isinf(y) || std::isnan(z) || std::isinf(z)) {
        return false;
    }
    return true;
}

inline Vector3 &Vector3::Normalize()
{
    *this /= Length();
    return *this;
}

inline Vector4::Vector4()
{
    detail::Calculator<MemType>::SetValue(value, 0.0f);
}

inline Vector4::Vector4(float v)
{
    detail::Calculator<MemType>::SetValue(value, v);
}

inline Vector4::Vector4(float tx, float ty, float tz, float tw)
{
    detail::Calculator<MemType>::SetValue(value, tx, ty, tz, tw);
}

inline Vector4::Vector4(const Vector3 &v, float w)
{
    detail::Calculator<MemType>::SetValue(value, v.x, v.y, v.z, w);
}

inline Vector4::Vector4(const Vector2 &v1, const Vector2 &v2)
{
    detail::Calculator<MemType>::SetValue(value, v1.x, v1.y, v2.x, v2.y);
}

inline Vector4::Vector4(const Vector4 &v) : value(v.value) {}

inline Vector4 &Vector4::operator = (const Vector4 &v)
{
    if (this != &v) {
        detail::Calculator<MemType>::SetValue(value, v.x, v.y, v.z, v.w);
    }
    return *this;
}

inline Vector4::Vector4(MemType v) : value(v) {}

inline Vector4 &Vector4::operator += (const Vector4 &v)
{
    value = detail::Calculator<MemType>::Add(value, v.value);
    return *this;
}

inline Vector4 &Vector4::operator -= (const Vector4 &v)
{
    value = detail::Calculator<MemType>::Sub(value, v.value);
    return *this;
}

inline Vector4 &Vector4::operator *= (const Vector4 &v)
{
    value = detail::Calculator<MemType>::Mul(value, v.value);
    return *this;
}

inline Vector4 &Vector4::operator /= (const Vector4 &v)
{
    value = detail::Calculator<MemType>::Div(value, v.value);
    return *this;
}

inline Vector4 &Vector4::operator += (float v)
{
    value = detail::Calculator<MemType>::Add(value, Vector4(v).value);
    return *this;
}

inline Vector4 &Vector4::operator -= (float v)
{
    value = detail::Calculator<MemType>::Sub(value, Vector4(v).value);
    return *this;
}

inline Vector4 &Vector4::operator *= (float v)
{
    value = detail::Calculator<MemType>::Mul(value, Vector4(v).value);
    return *this;
}

inline Vector4 &Vector4::operator /= (float v)
{
    value = detail::Calculator<MemType>::Div(value, Vector4(v).value);
    return *this;
}

inline bool Vector4::operator == (const Vector4 &v) const
{
    return detail::Calculator<MemType>::CmpAllEq(value, v.value);
}

inline bool Vector4::operator != (const Vector4 &v) const
{
    return !(*this == v);
}

inline float &Vector4::operator [] (size_t index)
{
    return (&x)[index];
}

inline float Vector4::operator [] (size_t index) const
{
    return (&x)[index];
}

inline float Vector4::Dot(const Vector4 &v) const
{
    return detail::Calculator<MemType>::Dot(value, v.value);
}

inline float Vector4::Length() const
{
    return detail::Calculator<MemType>::Length(value);
}

inline float Vector4::Distance(const Vector4 &v) const
{
    return (Vector4(*this) - v).Length();
}

inline Vector4 &Vector4::Normalize()
{
    *this /= Length();
    return *this;
}

inline Vector4 Vector4::ComponentMin(const Vector4 &v) const
{
    return Vector4(detail::Calculator<MemType>::ComponentMin(value, v.value));
}

inline Vector4 Vector4::ComponentMax(const Vector4 &v) const
{
    return Vector4(detail::Calculator<MemType>::ComponentMax(value, v.value));
}

inline bool Vector4::IsLessThan(const Vector4 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllLt(value, rhs.value);
}

inline bool Vector4::IsLessEqualThan(const Vector4 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllLtEq(value, rhs.value);
}


inline bool Vector4::IsGreaterThan(const Vector4 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllGt(value, rhs.value);
}


inline bool Vector4::IsGreaterEqualThan(const Vector4 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllGtEq(value, rhs.value);
}

inline bool Vector4::IsEqual(const Vector4 &rhs) const
{
    return detail::Calculator<MemType>::CmpAllEq(value, rhs.value);
}