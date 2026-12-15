#include "Simulation/BarbarianUnitEnd.hpp"
#include "GameCore/City/Founding.hpp"

namespace Simulation {

BarbarianUnitEnd::BarbarianUnitEnd(GameCore::Unit::Manager& manager, NpcPlayer& owner)
    : lifetime(manager), player(owner) {
    player.BindUnits(lifetime, views);
}

TurnUnit& BarbarianUnitEnd::FindUnit(Id id) {
    auto& roster = lifetime.world.grants.players.at(player.id);
    auto& unit = roster.units.at(id);
    return current.emplace(roster.movement.units.at(id), unit.health, unit.operations);
}

void BarbarianUnitEnd::Destroy(Id id) {
    current.reset();
    auto& view = views.at(id);
    if (lifetime.DoDelayedDeath(*view.record)) {
        std::erase(player.units, &view);
        if (removed) removed(id);
        views.erase(id);
    }
}

std::int32_t BarbarianUnitEnd::WaterDamage() const { return 0; }

std::int32_t BarbarianUnitEnd::FalloutDamage() const { return 0; }

void BarbarianUnitEnd::Kill(Combat::MeleeUnit& unit, bool delay, std::int32_t by) { lifetime.Kill(unit, delay, by); }

void BarbarianUnitEnd::DamageChanged(const Combat::MeleeUnit&, std::int32_t, std::int32_t, std::int32_t) {}

bool BarbarianUnitEnd::HealOperationAtFront(const Combat::MeleeUnit&) { return false; }

void BarbarianUnitEnd::ClearOperations(Combat::MeleeUnit&) {}

void BarbarianUnitEnd::UnitHealed(const Combat::MeleeUnit&, std::int32_t, std::int32_t) {}

void BarbarianUnitEnd::ReportUnit(Id, std::uint32_t, std::optional<std::int32_t>) {}

void BarbarianUnitEnd::NotifyLoss(UnitLossNotification) {}

void BarbarianUnitEnd::SignalProperty(Id, std::uint32_t) {}

void BarbarianUnitEnd::UnitTakeMovementDamage(Id, std::int32_t) {}

void BarbarianUnitEnd::EndHeroTurn(Id) {}

void BarbarianUnitEnd::ReportActivity(Id, std::uint32_t) {}

} // namespace Simulation
