#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::SharedParameters { struct SingleLocation; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class HeroRestoreUnitMoves : public GameCore::Unit::Commands::HeroBaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
    int m_iRange;
public:
    // XP2 declaration 0x2d893e0
    static void Register();
    // XP2 declaration 0x2d89460
    static GameCore::Unit::Commands::HeroRestoreUnitMoves * Create();
    // XP2 declaration 0x2d894d0
    HeroRestoreUnitMoves();
    // XP2 declaration 0x2d89560
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d89910
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d89b20
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d89bb0
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d89d70
    static GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d89d60
    static const GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d89810
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
};

} // namespace GameCore::Unit::Commands

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

namespace GameCore::Unit::Commands {
inline const HeroRestoreUnitMoves::ClassParameters* HeroRestoreUnitMoves::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}

namespace GameCore::Unit::Commands {
inline GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * HeroRestoreUnitMoves::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}
}
