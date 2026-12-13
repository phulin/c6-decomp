#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP3::SacrificeUnit
namespace GameCore::Unit::Operations::XP3 {
class SacrificeUnit : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2dac380
    virtual ~SacrificeUnit();  // virtual slot 0
    // XP2 declaration 0x2dab700
    static void Register();
    // XP2 declaration 0x2dab730
    static GameCore::Unit::Operations::XP3::SacrificeUnit * Create();
    // XP2 declaration 0x2dac1d0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dab770
    static GameCore::UnitOperationTypes GetOperationType();
private:
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2dab7a0
    SacrificeUnit();
    // XP2 declaration 0x2dab7d0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;  // virtual slot 3
    // XP2 declaration 0x2dabc80
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);  // virtual slot 9
    // XP2 declaration 0x2dac010
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 16
    // XP2 declaration 0x2dac3a0
    virtual GameCore::Unit::Operations::XP3::SacrificeUnit::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2dac3b0
    virtual const GameCore::Unit::Operations::XP3::SacrificeUnit::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
    // XP2 declaration 0x2dabe90
    static GameCore::Unit::Operations::Request MakeRequest();
    // XP2 declaration 0x2dabeb0
    static bool MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2dabf50
    static bool MakeRequest(const GameCore::PlotCoord & kWhere, GameCore::Unit::Operations::Request * pkRequest);
protected:
    // XP2 declaration 0x2dabb40
    bool IsValidTile(GameCore::PlotCoord kTile, const GameCore::Unit::Instance * pkUnit) const;
};
}
#endif // XP2 scaffold
