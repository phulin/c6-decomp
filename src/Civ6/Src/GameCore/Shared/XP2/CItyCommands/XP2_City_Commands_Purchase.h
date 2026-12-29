#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City::Commands { struct Command; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/XP1/CityCommands/XP1_City_Commands_Purchase.h"

namespace GameCore::City::Commands::XP2 {

class Purchase : public GameCore::City::Commands::XP1::Purchase {
public:
    // XP2 declaration 0x2704f30
    static void Register();
    // XP2 declaration 0x2704f60
    static GameCore::City::Commands::XP2::Purchase * Create();
    // XP2 declaration 0x2704fd0
    Purchase();
    // XP2 declaration 0x2704ff0
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x27057e0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);
};

} // namespace GameCore::City::Commands::XP2
