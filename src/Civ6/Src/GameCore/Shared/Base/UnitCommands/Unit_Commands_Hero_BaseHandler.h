#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class HeroBaseHandler : public GameCore::Unit::Commands::BaseHandler {
public:
    enum TargetResult { NO_TARGET = 768815874, VALID_CITY = -633884362, VALID_IMPROVEMENT = 1314642329, VALID_RESOURCE = 750783848, INVALID_CITY_COMMAND_USED = 900386588, INVALID_CITY_AT_WAR = 693176028, INVALID_IMPROVEMENT_COMMAND_USED = 1893894511, INVALID_RESOURCE_IMPROVED = -1969047201, };
protected:
    bool m_bRequiresFullMovement;
    bool m_bRequiresAnyMovement;
    bool m_bEndsTurn;
    bool m_bOneUsePerTurn;
    int m_iChargesRequired;
    int m_iMovesCost;
    int m_iGrievances;
    GameCore::CostProgressionModels m_eProgressionModel;
public:
    // XP2 declaration 0x2d84150
    HeroBaseHandler();
    // XP2 declaration 0x2d84630
    virtual ~HeroBaseHandler() = default;
    // XP2 declaration 0x2d84180
    void Initialize();
    // XP2 declaration 0x2d841f0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d84430
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d844e0
    virtual int GetCurrentScaledValue(GameCore::PlayerTypes ePlayer, int iBaseValue, bool bScaleBySpeed) const;
};

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

} // namespace GameCore::Unit::Commands
