#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitFriendlyTerritoryStartMovement final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x2357ad0
    static const char * GetTypeName();
    // XP2 declaration 0x2357ae0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2357af0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2357b70
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2357b90
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
