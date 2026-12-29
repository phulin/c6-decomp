#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AddCultureBombTrigger final : public GameEffects::Effects::PlayerEffect {
    GameCore::BuildingTypes m_eBuilding;
    GameCore::DistrictTypes m_eDistrict;
    GameCore::ImprovementTypes m_eImprovement;
    bool m_bCaptureOwned;
public:
    // XP2 declaration 0x23439e0
    static const char * GetTypeName();
    // XP2 declaration 0x23439f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2343a00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2343b30
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2343ba0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2343bb0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
