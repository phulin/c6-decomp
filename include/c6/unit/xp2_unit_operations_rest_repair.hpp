#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::RestRepair
namespace GameCore::Unit::Operations::XP2 {
class RestRepair : public GameCore::Unit::Operations::RestRepair {
public:
    // XP2 declaration 0x2dc8530
    virtual ~RestRepair();  // virtual slot 0
    // XP2 declaration 0x2dc7f00
    static void Register();
    // XP2 declaration 0x2dc7f30
    static GameCore::Unit::Operations::XP2::RestRepair * Create();
    // XP2 declaration 0x2dc8520
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc7fa0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc7fd0
    RestRepair();
    // XP2 declaration 0x2dc8000
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;  // virtual slot 3
};
}
#endif // XP2 scaffold
