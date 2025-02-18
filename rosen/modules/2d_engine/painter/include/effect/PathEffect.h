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

#ifndef PAINTER_INCLUDE_EFFECT_PATHEFFECT_H
#define PAINTER_INCLUDE_EFFECT_PATHEFFECT_H

#include <memory>
#include <vector>

#include "painter/Paint.h"
#include "data_stream/DataRef.h"
#include "utils/MatrixX.h"
#include "include/core/SkPathEffect.h"
#include "dstl/Vector.h"

enum class PathDashStyle {
    E_TRANSLATE,
    E_ROTATE,
    E_MORPH,
};

class Path;

class PathEffectImpl;

class PathEffect {
public:
    /**
     * @brief PathEffect's Constructor from PathEffectImpl.
     * @param impl Pointer to PathEffectImpl.
     */
    explicit PathEffect(std::shared_ptr<PathEffectImpl> impl);

    static std::shared_ptr<PathEffect> MakeDashPathEffect(const DSTL::Vector<float>& intervals, float phase);

    static std::shared_ptr<PathEffect> Make1DPathEffect(const Path& path, float advance, float phase,
        PathDashStyle style);

    static std::shared_ptr<PathEffect> Make2DPathEffect(const Path& path, const Matrix3& mat);

    static std::shared_ptr<PathEffect> MakeDiscretePathEffect(float segLength, float dev, uint32_t seedAssist = 0);

    static std::shared_ptr<PathEffect> MakeCornerPathEffect(float radius);

    static std::shared_ptr<PathEffect> MakeSumPathEffect(const PathEffect& first, const PathEffect& second);

    static std::shared_ptr<PathEffect> MakeComposePathEffect(const PathEffect& first, const PathEffect& second);

    static std::shared_ptr<PathEffect> MakeStrokePathEffect(float width, StrokeJoin join, StrokeCap cap, float miter);

    bool FilterPath(Path& dst, const Path& src, Paint& paint, float scale);

    std::shared_ptr<DataRef> Serialize() const;

    static std::shared_ptr<PathEffect> Deserialize(const void* data, const size_t size);

    bool ComputeFastBounds(Rect* bounds) const;

    sk_sp<SkPathEffect> GetSkPathEffect() const;

    bool AsDash() const;

private:
    std::shared_ptr<PathEffectImpl> mImpl;
};
#endif // PAINTER_INCLUDE_EFFECT_PATHEFFECT_H
