#include "GameCore/Unit/Owner.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

#include <stdexcept>

namespace Simulation::UnitOwner {

// Linux XP2 RVA 0x26af340
void Manager::ChangeOwner(Unit* old, Id owner, bool levied, bool allow_alternate, Unit** output) const {
    if (!old) return;
    auto& grants = lifetime.world.grants;
    if (&grants != &live.grants) throw std::invalid_argument("inconsistent unit rosters");
    if (levied && !initialize) throw std::invalid_argument("levy requires initialization parameters");

    const auto type = old->type;
    const auto original = grants.players.at(old->owner).movement.units.at(old->id).GetOriginalOwner();
    const auto charges = Builder::GetBuildCharges(*old);
    const auto damage = old->health.damage;
    const auto location = old->operations.location;
    const auto rank = old->military_formation;
    const auto& source = experience(*old);
    const auto points = source.GetExperiencePoints();
    const auto level = source.GetLevel();
    const bool ready = source.can_promote;
    std::vector<Id> promotions;
    for (std::size_t i = 0; i < source.player.definitions.size(); ++i) {
        if (source.HasPromotion(Id(i))) promotions.push_back(Id(i));
    }

    lifetime.Kill(old, true, -1);
    const auto hash = grants.types.at(type).hash;
    auto* next = initialize ? initialize(owner, Initialization::invalid, hash, levied)
                            : grants.InitUnit(owner, Initialization::invalid, hash);
    if (next) {
        auto& movement = grants.players.at(owner).movement;
        movement.units.at(next->id).SetOriginalOwner(original);
        // Placement::Set with option 1 validates and can substitute another plot.
        PlotCoord destination = location;
        const auto result = grants.IsValidLocation(*next, location, allow_alternate ? 0x10 : 0,
                                                   &destination, INT32_MAX);
        if (!result || !grants.Set(*next, destination, false)) {
            lifetime.Kill(next, true, -1);
        } else {
            next->levied = levied;
            if (levy_changed) levy_changed(*next);
            if (charges > 0) {
                const auto delta = Id(Hash(charges) - Hash(Builder::GetBuildCharges(*next)));
                Builder::ChangeBuildCharges(*next, delta, effects);
            }
            next->health.SetDamage(damage, health);
            live.SetMilitaryFormation(*next, rank);
            auto& xp = experience(*next);
            for (Id promotion : promotions) xp.SetPromotion(promotion);
            xp.SetLevelAndExperience(level, points);
            UnitUpgrade::ResetCanPromote(xp, ready);
            movement.FinishUnitMoves(next->id, grants.reports);
            next->processed_turn = true;
            if (processed) processed(*next);
            if (unit_signal) unit_signal(*next);
        }
    }
    // Placement failure still returns the newly allocated, dying unit.
    if (output) *output = next;
}

void Manager::operator()(Unit* unit, Id owner, bool levied, bool allow_alternate, Unit** output) const {
    ChangeOwner(unit, owner, levied, allow_alternate, output);
}

} // namespace Simulation::UnitOwner
