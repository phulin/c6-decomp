#pragma once

#include "GameCore/Barbarian/Manager.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Game/StartingGrants.hpp"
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

    BarbarianUnitEnd(GameCore::Unit::Manager& manager, NpcPlayer& owner);

    TurnUnit& FindUnit(Id id) override;
    void Destroy(Id id) override;
    std::int32_t WaterDamage() const override;
    std::int32_t FalloutDamage() const override;
    void Kill(Combat::MeleeUnit& unit, bool delay, std::int32_t by) override;
    void DamageChanged(const Combat::MeleeUnit&, std::int32_t, std::int32_t, std::int32_t) override;
    bool HealOperationAtFront(const Combat::MeleeUnit&) override;
    void ClearOperations(Combat::MeleeUnit&) override;
    void UnitHealed(const Combat::MeleeUnit&, std::int32_t, std::int32_t) override;
    void ReportUnit(Id, std::uint32_t, std::optional<std::int32_t>) override;
    void NotifyLoss(UnitLossNotification) override;
    void SignalProperty(Id, std::uint32_t) override;
    void UnitTakeMovementDamage(Id, std::int32_t) override;
    void EndHeroTurn(Id) override;
    void ReportActivity(Id, std::uint32_t) override;
};

} // namespace Simulation
