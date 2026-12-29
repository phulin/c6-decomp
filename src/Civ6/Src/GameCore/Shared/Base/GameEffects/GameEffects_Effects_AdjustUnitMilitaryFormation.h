#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitMilitaryFormation final : public GameEffects::Effects::UnitEffect {
    GameCore::MilitaryFormationTypes m_eFormationType;
public:
    // XP2 declaration 0x23596e0
    static const char * GetTypeName();
    // XP2 declaration 0x23596f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359700
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23597b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23597d0
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x23597e0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
