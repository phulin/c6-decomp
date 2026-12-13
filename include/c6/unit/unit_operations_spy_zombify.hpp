#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyZombify
namespace GameCore::Unit::Operations {
class SpyZombify : public GameCore::Unit::Operations::SpyBaseHandler {
public:
    // XP2 declaration 0x2db76b0
    virtual ~SpyZombify();  // virtual slot 0
    // XP2 declaration 0x2db63b0
    static void Register();
    // XP2 declaration 0x2db63e0
    static GameCore::Unit::Operations::SpyZombify * Create();
    // XP2 declaration 0x2db76a0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2db6450
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2db6480
    SpyZombify();
    // XP2 declaration 0x2db64b0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;  // virtual slot 3
    // XP2 declaration 0x2db66c0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);  // virtual slot 9
    // XP2 declaration 0x2db6800
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);  // virtual slot 5
    // XP2 declaration 0x2db6820
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);  // virtual slot 6
    // XP2 declaration 0x2db6830
    virtual bool TurnStartCheck(GameCore::Unit::Instance * pkUnit);  // virtual slot 7
    // XP2 declaration 0x2db6910
    virtual int GetTimeToComplete(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 19
    // XP2 declaration 0x2db6940
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2db6a00
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
    // XP2 declaration 0x2db7620
    virtual bool Deactivate(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode);  // virtual slot 13
protected:
    // XP2 declaration 0x2db6aa0
    virtual void ResolveOperation(GameCore::Unit::Instance * pkUnit);  // virtual slot 25
    // XP2 declaration 0x2db7340
    virtual void SpawnSomeZombies(GameCore::Unit::Instance * pkUnit);  // virtual slot 26
};
}
#endif // XP2 scaffold
