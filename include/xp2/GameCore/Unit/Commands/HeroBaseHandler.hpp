#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class HeroBaseHandler : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d84150
    HeroBaseHandler();
    // XP2 declaration 0x2d84180
    void Initialize();
    // XP2 declaration 0x2d841f0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d84430
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d844e0
    virtual int GetCurrentScaledValue(GameCore::PlayerTypes ePlayer, int iBaseValue, bool bScaleBySpeed) const;
    // XP2 declaration 0x2d84630
    virtual ~HeroBaseHandler();
private:
    bool m_bRequiresFullMovement;  // 0x10
    bool m_bRequiresAnyMovement;  // 0x11
    bool m_bEndsTurn;  // 0x12
    bool m_bOneUsePerTurn;  // 0x13
    int m_iChargesRequired;  // 0x14
    int m_iMovesCost;  // 0x18
    int m_iGrievances;  // 0x1c
    GameCore::CostProgressionModels m_eProgressionModel;  // 0x20
};

} // namespace xp2::GameCore::Unit::Commands
