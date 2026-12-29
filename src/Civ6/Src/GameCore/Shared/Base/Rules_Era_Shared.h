#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Rules::Era::Shared {

class Instance {
public:
    // XP2 declaration 0x26adc10
    Instance();
    // XP2 declaration 0x26adc20
    GameCore::EraTypes GetFirstEra();
    // XP2 declaration 0x26adcb0
    GameCore::EraTypes GetLastEra();
    // XP2 declaration 0x26add40
    GameCore::EraTypes GetNextEra(GameCore::EraTypes currentEra);
    // XP2 declaration 0x26ade70
    GameCore::EraTypes GetMaxEra(GameCore::EraTypes a, GameCore::EraTypes b);
    // XP2 declaration 0x26adee0
    GameCore::EraTypes GetEraOfPrereqs(GameCore::UnitTypes unit);
    // XP2 declaration 0x26adfb0
    GameCore::EraTypes GetEraOfPrereqs(GameCore::DistrictTypes district);
    // XP2 declaration 0x26ae080
    GameCore::EraTypes GetEraOfPrereqs(GameCore::BuildingTypes building);
    // XP2 declaration 0x26ae150
    GameCore::EraTypes GetEraOfPrereqs(GameCore::PolicyTypes policy);
};

} // namespace GameCore::Rules::Era::Shared
