#pragma once

#include "c6/ranged_operations/ranged_operations.hpp"
#include "effect_owner_fixture.hpp"

namespace {
namespace ops = skip_turn;

struct Participant : ops::Effects {
    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void Send(int, movement::Id, ops::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}

    movement::Unit mover{};
    ops::Context context{};
    ops::Manager orders;
    TurnUnit turn;
    UnitMaintenance maintenance{turn};
    bool promote = false, notice = false;
    PlayerPromotions promotions;
    UnitExperience xp;
    ranged_operations::Actor actor{orders, maintenance, {xp}};

    Participant(OwnerFixture& f, init::StartingUnit& unit)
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
} // namespace
