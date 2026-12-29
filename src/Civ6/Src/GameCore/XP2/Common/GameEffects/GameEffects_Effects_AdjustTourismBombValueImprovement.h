#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustTourismBombValueImprovement final : public GameEffects::Effects::UnitEffect {
    GameCore::ImprovementTypes m_eImprovementType;
    int m_iAmount;
public:
    // XP2 declaration 0x23d74d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d74e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d74f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d75b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d75d0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
