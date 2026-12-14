#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace Simulation::World { struct PossibleEvent; }

namespace GameCore::Unit::Operations::XP3 {

class CauseDisaster : public Simulation::UnitOperations::PreviewHandler {
    using Rules = Simulation::DisasterDamage::Operations;
    Rules& rules;
    explicit CauseDisaster(Rules&);
public:
    static bool Register(Simulation::UnitOperations::Registry&, Rules&);
    static std::unique_ptr<CauseDisaster> Create(Rules&);
    // XP2 declaration 0x2d99470
    static GameCore::UnitOperationTypes GetOperationType();
    using PreviewHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool, Simulation::UnitOperations::Results*) const override;
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&,
               Simulation::SkipTurn::StartData&) const override;
protected:
    Simulation::World::PossibleEvent& ChooseEvent(std::vector<Simulation::World::PossibleEvent>&) const;
public:
    // XP2 declaration 0x2d99910
    static bool MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest);
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    ~CauseDisaster() override;
};

} // namespace GameCore::Unit::Operations::XP3
