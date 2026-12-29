#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitNoBarbXPLimit final : public GameEffects::Effects::UnitEffect {
    bool m_bNoLimit;
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Initialize(const GameEffects::EffectParameters & parameters) override;
    bool Apply(GameEffects::UnitReference object) override;
    bool Remove(GameEffects::UnitReference object) override;
};

} // namespace GameEffects::Effects
