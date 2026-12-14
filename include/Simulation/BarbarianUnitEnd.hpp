#pragma once

#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace Simulation {

// UnitsDoEndTurn skips damage, healing and activity changes for barbarians.
// Its deferred list still owns the final disposal of failed placements.
struct BarbarianUnitEnd final : UnitEndEffects {
    GameCore::Unit::Manager& lifetime;
    NpcPlayer& player;
    std::map<Id, NpcUnit> views;
    std::optional<TurnUnit> current;
    std::function<void(Id)> removed;

    BarbarianUnitEnd(GameCore::Unit::Manager& manager, NpcPlayer& owner)
        : lifetime(manager), player(owner) {
        player.BindUnits(lifetime, views);
    }

    TurnUnit& FindUnit(Id id) override {
        auto& roster = lifetime.world.grants.players.at(player.id);
        auto& unit = roster.units.at(id);
        return current.emplace(roster.movement.units.at(id), unit.health, unit.operations);
    }
    void Destroy(Id id) override {
        current.reset();
        auto& view = views.at(id);
        if (lifetime.DoDelayedDeath(*view.record)) {
            std::erase(player.units, &view);
            if (removed) removed(id);
            views.erase(id);
        }
    }
    std::int32_t WaterDamage() const override { return 0; }
    std::int32_t FalloutDamage() const override { return 0; }
    void Kill(Combat::MeleeUnit& unit, bool delay, std::int32_t by) override { lifetime.Kill(unit, delay, by); }
    void DamageChanged(const Combat::MeleeUnit&, std::int32_t, std::int32_t, std::int32_t) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, std::int32_t, std::int32_t) override {}
    void ReportUnit(Id, std::uint32_t, std::optional<std::int32_t>) override {}
    void NotifyLoss(UnitLossNotification) override {}
    void SignalProperty(Id, std::uint32_t) override {}
    void UnitTakeMovementDamage(Id, std::int32_t) override {}
    void EndHeroTurn(Id) override {}
    void ReportActivity(Id, std::uint32_t) override {}
};

} // namespace Simulation
