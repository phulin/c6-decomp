#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP3 {

class SacrificeUnit : public Simulation::UnitOperations::PreviewHandler {
    using Rules = Simulation::DisasterDamage::Operations;
    Rules& rules;
    explicit SacrificeUnit(Rules&);
public:
    static bool Register(Simulation::UnitOperations::Registry&, Rules&);
    static std::unique_ptr<SacrificeUnit> Create(Rules&);
    // XP2 declaration 0x2dab770
    static GameCore::UnitOperationTypes GetOperationType();
    using PreviewHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool, Simulation::UnitOperations::Results*) const override;
protected:
    bool IsValidTile(Simulation::PlotCoord, const GameCore::Unit::Instance&) const;
public:
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&,
               Simulation::SkipTurn::StartData&) const override;
    // XP2 declaration 0x2dabe90
    static GameCore::Unit::Operations::Request MakeRequest();
    // XP2 declaration 0x2dabeb0
    static bool MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2dabf50
    static bool MakeRequest(const GameCore::PlotCoord & kWhere, GameCore::Unit::Operations::Request * pkRequest);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    ~SacrificeUnit() override;
    virtual GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*) const;
    virtual const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*) const;
};

} // namespace GameCore::Unit::Operations::XP3
