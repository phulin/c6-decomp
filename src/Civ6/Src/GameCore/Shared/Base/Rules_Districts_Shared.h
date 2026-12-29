#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Rules::Districts::Shared {

class Instance {
public:
    // XP2 declaration 0x26ad550
    Instance();
    // XP2 declaration 0x26ad560
    bool AreSameOrReplacement(GameCore::DistrictTypes eDistrict1, GameCore::DistrictTypes eDistrict2);
    // XP2 declaration 0x26ad670
    bool DistrictsMatch(const GameCore::District::Instance * district1, const GameCore::District::Instance * district2, bool bExactMatch);
    // XP2 declaration 0x26ad710
    bool DistrictsMatch(const GameCore::District::Instance * district1, GameCore::DistrictTypes eDistrict2, bool bExactMatch);
    // XP2 declaration 0x26ad6e0
    bool DistrictsMatch(GameCore::DistrictTypes eDistrict1, GameCore::DistrictTypes eDistrict2, bool bExactMatch);
    // XP2 declaration 0x26ad7b0
    GameCore::DistrictTypes GetGenericEquivalent(const GameCore::District::Instance * district);
    // XP2 declaration 0x26ad750
    GameCore::DistrictTypes GetGenericEquivalent(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x26ad7d0
    bool CanBeBuiltAdjacentToCity(GameCore::DistrictTypes eDistrict, GameCore::PlayerTypes ePlayer);
};

} // namespace GameCore::Rules::Districts::Shared

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
