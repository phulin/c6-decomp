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

class AdjustPlayerBanCityProduction final : public GameEffects::Effects::PlayerEffect {
    GameCore::BuildingTypes m_eBuilding;
    GameCore::DistrictTypes m_eDistrict;
    GameCore::ProjectTypes m_eProject;
    bool m_bDistrictBuildings;
public:
    // XP2 declaration 0x23d2800
    static const char * GetTypeName();
    // XP2 declaration 0x23d2810
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d2820
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d2920
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d29a0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
