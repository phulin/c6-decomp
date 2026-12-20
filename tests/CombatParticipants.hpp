#pragma once

#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Processor.hpp"

namespace Simulation::Test {

struct Participant : SkipTurn::Effects {
    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void Send(int, Simulation::Movement::Id, SkipTurn::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}

    Simulation::Movement::Unit mover{};
    SkipTurn::Context context{};
    GameCore::Unit::Operations::Manager orders;
    TurnUnit turn;
    UnitMaintenance maintenance{turn};
    bool promote = false, notice = false;
    PlayerPromotions promotions;
    GameCore::Unit::Experience xp;
    RangedOperations::Actor actor{orders, maintenance, {xp}};

    template<class Fixture>
    Participant(Fixture& f, GameCore::Unit::Instance& unit)
        : orders{mover, unit.operations, nullptr, context, *this},
          turn{mover, unit.health, unit.operations}, promotions{f.gameplay, 5, {}, {}},
          xp{unit, unit.health, promotions, promote, notice} {}
};

struct DistrictEffects : CityEndEffects {
    void StartDestroy(Id, int) override {}
    std::span<const Id> DistrictOrder(Id) const override { return {}; }
    TurnDistrict* FindDistrict(int, Id) override { return nullptr; }
    void SignalBesieged(Id) override {}
    void NotifyBesieged(int, Id, Id) override {}
    int GarrisonHeal() const override { return 0; }
    bool IsMajor(int) const override { return false; }
    bool CanRaze(Id, int) const override { return false; }
    void ReportDamage(Id, Id, int, int) override {}
};
} // namespace Simulation::Test
