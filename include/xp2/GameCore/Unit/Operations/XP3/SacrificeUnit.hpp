#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations::XP3 {

class SacrificeUnit : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2dab700
    static void Register();
    // XP2 declaration 0x2dab730
    static GameCore::Unit::Operations::XP3::SacrificeUnit * Create();
    // XP2 declaration 0x2dab770
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dab7a0
    SacrificeUnit();
    // XP2 declaration 0x2dab7d0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
protected:
    // XP2 declaration 0x2dabb40
    bool IsValidTile(GameCore::PlotCoord kTile, const GameCore::Unit::Instance * pkUnit) const;
public:
    // XP2 declaration 0x2dabc80
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dabe90
    static GameCore::Unit::Operations::Request MakeRequest();
    // XP2 declaration 0x2dabeb0
    static bool MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2dabf50
    static bool MakeRequest(const GameCore::PlotCoord & kWhere, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2dac010
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2dac1d0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dac380
    virtual ~SacrificeUnit();
    // XP2 declaration 0x2dac3a0
    // DWARF: virtual GameCore::Unit::Operations::XP3::SacrificeUnit::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    virtual xp2::Type<"GameCore::Unit::Operations::XP3::SacrificeUnit::ClassParameters"> * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dac3b0
    // DWARF: virtual const GameCore::Unit::Operations::XP3::SacrificeUnit::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    virtual const xp2::Type<"GameCore::Unit::Operations::XP3::SacrificeUnit::ClassParameters"> * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
};

} // namespace xp2::GameCore::Unit::Operations::XP3
