#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP3::CauseDisaster
namespace GameCore::Unit::Operations::XP3 {
class CauseDisaster : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d99a40
    virtual ~CauseDisaster();  // virtual slot 0
    // XP2 declaration 0x2d99400
    static void Register();
    // XP2 declaration 0x2d99430
    static GameCore::Unit::Operations::XP3::CauseDisaster * Create();
    // XP2 declaration 0x2d999b0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d99470
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d994a0
    CauseDisaster();
    // XP2 declaration 0x2d994d0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;  // virtual slot 3
    // XP2 declaration 0x2d996b0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);  // virtual slot 9
    // XP2 declaration 0x2d99910
    static bool MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest);
protected:
    // XP2 declaration 0x2d998d0
    GameCore::Game::PossibleEvent & ChooseEvent(GameCore::Game::PossibleEventList & kPossibleEvents);
};
}
#endif // XP2 scaffold
