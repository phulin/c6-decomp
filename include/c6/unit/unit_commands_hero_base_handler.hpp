#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroBaseHandler
namespace GameCore::Unit::Commands {
class HeroBaseHandler : public GameCore::Unit::Commands::BaseHandler {
private:
    enum TargetResult { NO_TARGET = 768815874, VALID_CITY = -633884362, VALID_IMPROVEMENT = 1314642329, VALID_RESOURCE = 750783848, INVALID_CITY_COMMAND_USED = 900386588, INVALID_CITY_AT_WAR = 693176028, INVALID_IMPROVEMENT_COMMAND_USED = 1893894511, INVALID_RESOURCE_IMPROVED = -1969047201, };
public:
    // XP2 declaration 0x2d84150
    HeroBaseHandler();
    // XP2 declaration 0x2d84630
    virtual ~HeroBaseHandler();  // virtual slot 0
    // XP2 declaration 0x2d84180
    void Initialize();
    // XP2 declaration 0x2d841f0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d84430
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d844e0
    virtual int GetCurrentScaledValue(GameCore::PlayerTypes ePlayer, int iBaseValue, bool bScaleBySpeed) const;  // virtual slot 10
protected:
    bool m_bRequiresFullMovement;  // offset 0x10
    bool m_bRequiresAnyMovement;  // offset 0x11
    bool m_bEndsTurn;  // offset 0x12
    bool m_bOneUsePerTurn;  // offset 0x13
    int m_iChargesRequired;  // offset 0x14
    int m_iMovesCost;  // offset 0x18
    int m_iGrievances;  // offset 0x1c
    GameCore::CostProgressionModels m_eProgressionModel;  // offset 0x20
};
}
#endif // XP2 scaffold
