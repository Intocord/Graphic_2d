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
#include "platform/common/rs_log.h"

#include "ui_effect/property/include/rs_ui_shader_base.h"

#include "ui_effect/effect/include/color_gradient_effect_para.h"

#include "ui_effect/property/include/rs_ui_mask_base.h"

namespace OHOS {
namespace Rosen {
using ShaderCreator = std::function<std::shared_ptr<RSNGShaderBase>()>;
using ShaderConvertor = std::function<std::shared_ptr<RSNGShaderBase>(std::shared_ptr<VisualEffectPara>)>;

static std::unordered_map<RSNGEffectType, ShaderCreator> creatorLUT = {
    {RSNGEffectType::CONTOUR_DIAGONAL_FLOW_LIGHT, [] {
            return std::make_shared<RSNGContourDiagonalFlowLight>();
        }
    },
    {RSNGEffectType::WAVY_RIPPLE_LIGHT, [] {
            return std::make_shared<RSNGWavyRippleLight>();
        }
    },
    {RSNGEffectType::AURORA_NOISE, [] {
            return std::make_shared<RSNGAuroraNoise>();
        }
    },
    {RSNGEffectType::PARTICLE_CIRCULAR_HALO, [] {
            return std::make_shared<RSNGParticleCircularHalo>();
        }
    },
    {RSNGEffectType::COLOR_GRADIENT_EFFECT, [] {
            return std::make_shared<RSNGColorGradientEffect>();
        }
    }
};

namespace {

std::shared_ptr<RSNGShaderBase> ConvertColorGradientEffectPara(std::shared_ptr<VisualEffectPara> effectPara)
{
    auto effect = RSNGShaderBase::Create(RSNGEffectType::COLOR_GRADIENT_EFFECT);
    bool isInvalid = (effect == nullptr || effectPara == nullptr);
    if (isInvalid) {
        return nullptr;
    }
    auto colorGradientEffect = std::static_pointer_cast<RSNGColorGradientEffect>(effect);
    auto colorGradientEffectPara = std::static_pointer_cast<ColorGradientEffectPara>(effectPara);

    std::vector<Vector4f> colors = colorGradientEffectPara->GetColors();
    std::vector<Vector2f> positions = colorGradientEffectPara->GetPositions();
    std::vector<float> strengths = colorGradientEffectPara->GetStrengths();

    colorGradientEffect->Setter<ColorGradientEffectColor0Tag>(
        1 <= colors.size() ? colors[0] : Vector4f{1.0f, 1.0f, 1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectColor1Tag>(
        2 <= colors.size() ? colors[1] : Vector4f{1.0f, 1.0f, 1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectColor2Tag>(
        3 <= colors.size() ? colors[2] : Vector4f{1.0f, 1.0f, 1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectColor3Tag>(
        4 <= colors.size() ? colors[3] : Vector4f{1.0f, 1.0f, 1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectColor4Tag>(
        5 <= colors.size() ? colors[4] : Vector4f{1.0f, 1.0f, 1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectColor5Tag>(
        6 <= colors.size() ? colors[5] : Vector4f{1.0f, 1.0f, 1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectColor6Tag>(
        7 <= colors.size() ? colors[6] : Vector4f{1.0f, 1.0f, 1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectColor7Tag>(
        8 <= colors.size() ? colors[7] : Vector4f{1.0f, 1.0f, 1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectColor8Tag>(
        9 <= colors.size() ? colors[8] : Vector4f{1.0f, 1.0f, 1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectColor9Tag>(
        10 <= colors.size() ? colors[9] : Vector4f{1.0f, 1.0f, 1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectColor10Tag>(
        11 <= colors.size() ? colors[10] : Vector4f{1.0f, 1.0f, 1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectColor11Tag>(
        12 <= colors.size() ? colors[11] : Vector4f{1.0f, 1.0f, 1.0f, 1.0f});

    colorGradientEffect->Setter<ColorGradientEffectPosition0Tag>(
        1 <= positions.size() ? positions[0] : Vector2f{1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectPosition1Tag>(
        2 <= positions.size() ? positions[1] : Vector2f{1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectPosition2Tag>(
        3 <= positions.size() ? positions[2] : Vector2f{1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectPosition3Tag>(
        4 <= positions.size() ? positions[3] : Vector2f{1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectPosition4Tag>(
        5 <= positions.size() ? positions[4] : Vector2f{1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectPosition5Tag>(
        6 <= positions.size() ? positions[5] : Vector2f{1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectPosition6Tag>(
        7 <= positions.size() ? positions[6] : Vector2f{1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectPosition7Tag>(
        8 <= positions.size() ? positions[7] : Vector2f{1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectPosition8Tag>(
        9 <= positions.size() ? positions[8] : Vector2f{1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectPosition9Tag>(
        10 <= positions.size() ? positions[9] : Vector2f{1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectPosition10Tag>(
        11 <= positions.size() ? positions[10] : Vector2f{1.0f, 1.0f});
    colorGradientEffect->Setter<ColorGradientEffectPosition11Tag>(
        12 <= positions.size() ? positions[11] : Vector2f{1.0f, 1.0f});

    colorGradientEffect->Setter<ColorGradientEffectStrength0Tag>(
        1 <= strengths.size() ? strengths[0] : 0.0f);
    colorGradientEffect->Setter<ColorGradientEffectStrength1Tag>(
        2 <= strengths.size() ? strengths[1] : 0.0f);
    colorGradientEffect->Setter<ColorGradientEffectStrength2Tag>(
        3 <= strengths.size() ? strengths[2] : 0.0f);
    colorGradientEffect->Setter<ColorGradientEffectStrength3Tag>(
        4 <= strengths.size() ? strengths[3] : 0.0f);
    colorGradientEffect->Setter<ColorGradientEffectStrength4Tag>(
        5 <= strengths.size() ? strengths[4] : 0.0f);
    colorGradientEffect->Setter<ColorGradientEffectStrength5Tag>(
        6 <= strengths.size() ? strengths[5] : 0.0f);
    colorGradientEffect->Setter<ColorGradientEffectStrength6Tag>(
        7 <= strengths.size() ? strengths[6] : 0.0f);
    colorGradientEffect->Setter<ColorGradientEffectStrength7Tag>(
        8 <= strengths.size() ? strengths[7] : 0.0f);
    colorGradientEffect->Setter<ColorGradientEffectStrength8Tag>(
        9 <= strengths.size() ? strengths[8] : 0.0f);
    colorGradientEffect->Setter<ColorGradientEffectStrength9Tag>(
        10 <= strengths.size() ? strengths[9] : 0.0f);
    colorGradientEffect->Setter<ColorGradientEffectStrength10Tag>(
        11 <= strengths.size() ? strengths[10] : 0.0f);
    colorGradientEffect->Setter<ColorGradientEffectStrength11Tag>(
        12 <= strengths.size() ? strengths[11] : 0.0f);

    colorGradientEffect->Setter<ColorGradientEffectMaskTag>(
        RSNGMaskBase::Create(colorGradientEffectPara->GetMask()));

    colorGradientEffect->Setter<ColorGradientEffectColorNumberTag>(strengths.size());

    return colorGradientEffect;
}
}

static std::unordered_map<VisualEffectPara::ParaType, ShaderConvertor> convertorLUT = {
    { VisualEffectPara::ParaType::COLOR_GRADIENT_EFFECT, ConvertColorGradientEffectPara },
};

std::shared_ptr<RSNGShaderBase> RSNGShaderBase::Create(RSNGEffectType type)
{
    auto it = creatorLUT.find(type);
    return it != creatorLUT.end() ? it->second() : nullptr;
}

std::shared_ptr<RSNGShaderBase> RSNGShaderBase::Create(std::shared_ptr<VisualEffectPara> effectPara)
{
    if (!effectPara) {
        return nullptr;
    }

    auto it = convertorLUT.find(effectPara->GetParaType());
    return it != convertorLUT.end() ? it->second(effectPara) : nullptr;
}

} // namespace Rosen
} // namespace OHOS
