#pragma once

#include "GameCore/Player/Processor.hpp"
#include "Simulation/CityTransfer/Types.hpp"

#include <functional>
#include <span>
#include <vector>

namespace GameCore::AI { struct CityManager; }
namespace GameCore::City { struct Instance; }
namespace Simulation { struct CityTurnInputs; }
namespace Simulation::Initialization { struct GrantPlayer; }
namespace Simulation::CityTransfer { struct Player; }

namespace Simulation::CityTransfer {

// Local binding for an initialized player's cities, units and formations.
// The game owns the objects. Activation borrows the current IDs at each visit.
struct Roster final : ActivationEffects {
    Player& player;
    Initialization::GrantPlayer& grants;
    GameCore::Player::TurnManager manager;
    GameCore::AI::CityManager* city_manager = nullptr;
    std::function<CityTurnInputs(GameCore::City::Instance&, ActivationCity&)> city_inputs{};
    std::function<void(ActivationStep)> run{};
    std::function<void(bool)> score{}, ai{};
    std::function<void(Id)> unit_start{}, promote{}, processed{};
    std::function<void(Id, Int)> attacks{};

    explicit Roster(Player& owner);
    ~Roster() override;
    Roster(const Roster&) = delete;
    Roster& operator=(const Roster&) = delete;
    void Run(ActivationStep step) override;
    void CalculateScore(bool value) override;
    void ActivateAIControl(bool first) override;
    std::span<const Id> CityOrder() const override;
    ActivationCity* FindCity(Id key) override;
    void ActivateCity(Id key) override;
    void TransferCityByCulturalIdentity(Id key, Int target) override;
    std::span<const Id> UnitOrder() const override;
    void TurnStartCheck(Id key) override;
    void CheckPromoteNotification(Id key) override;
    bool& ProcessedTurn(Id key) override;
    void ReportAttacksRemaining(Id key, Int value) override;
    void ReportProcessedTurn(Id key) override;
    std::span<const Id> FormationOrder() const override;
    void Send(Simulation::Movement::Event event) override;
private:
    mutable std::vector<Id> cities, units, formations;
};

} // namespace Simulation::CityTransfer
