#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City::Commands { struct Command; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }

#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"

namespace GameCore::City::Commands::XP1 {

class Destroy : public GameCore::City::Commands::Destroy {
    enum DirectiveTypes { LIBERATE_FOUNDER = 0, LIBERATE_PREVIOUS_OWNER = 1, KEEP = 2, RAZE = 3, REJECT = 4, HASH_LIBERATE_FOUNDER = 1686853129, HASH_LIBERATE_PREVIOUS_OWNER = 867017740, HASH_KEEP = 43670080, HASH_RAZE = -2012937988, HASH_REJECT = -1430102336, };
public:
    // XP2 declaration 0x281ff00
    static void Register();
    // XP2 declaration 0x281ff30
    static GameCore::City::Commands::XP1::Destroy * Create();
    // XP2 declaration 0x281ffa0
    Destroy();
    // XP2 declaration 0x281ffc0
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2820030
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);
};

} // namespace GameCore::City::Commands::XP1
