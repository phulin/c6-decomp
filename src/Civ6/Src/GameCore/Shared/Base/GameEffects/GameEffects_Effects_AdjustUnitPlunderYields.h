#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitPlunderYields final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
    GameCore::TerritoryTypes m_Territory;
public:
    // XP2 declaration 0x235a050
    static const char * GetTypeName();
    // XP2 declaration 0x235a060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235a070
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235a0f0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235a110
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
