#include "c6/improvement_entry.hpp"
#include "c6/player_events.hpp"

#include "c6/npc.hpp"
#include "c6/clan_entry.hpp"
#include "c6/stats.hpp"
#include "c6/village.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {

// Linux XP2 RVA 0x1fe2430
std::int32_t plot_yield::Plot::GetImprovementType() const {
    return improvement;
}

// Linux XP2 RVA 0x242e6d0
std::int32_t found_city::Plot::GetImprovementOwner() const {
    return improvement_owner;
}

// Linux XP2 RVA 0x1fe2440
bool plot_yield::Plot::IsImprovementPillaged() const {
    return pillaged;
}

// Linux XP2 RVA 0x263d310
bool plot_yield::Improvement::IsGoody() const {
    return goody;
}

// Linux XP2 RVA 0x2bca510
bool plot_yield::Plot::IsGoodyHut(const Definitions& defs) const {
    const auto type = GetImprovementType();
    return type >= 0 && type < std::ssize(defs.improvements) && defs.improvements[type].IsGoody();
}

// Linux XP2 RVA 0x28325a0
bool builder::Improvement::IsBarbarianCamp() const {
    return camp;
}

// Linux XP2 RVA 0x2bec0e0
bool builder::Improvement::IsRemoveOnEntry() const {
    return remove_on_entry;
}

// Linux XP2 RVA 0x263dac0
std::int32_t builder::Improvement::GetDispersalGold() const {
    return dispersal_gold;
}

// Linux XP2 RVA 0x263d1d0
std::uint32_t builder::Improvement::GetImprovementOnRemoveHash() const {
    return on_remove;
}

// Linux XP2 RVA 0x2a3d0b0
std::int32_t builder::World::GetBarbarianCampImprovement() const {
    for (Id i = 0; i < std::ssize(definitions); ++i)
        if (definitions[i].IsBarbarianCamp()) return i;
    return -1;
}

// Linux XP2 RVA 0x2c27420
bool initialization::StartingUnit::IsBarbarian(const Initializer& game) const {
    return game.IsBarbarian(owner);
}

// Linux XP2 RVA 0x200ddf0
bool initialization::UnitType::IsMakeTradeRoute() const {
    return trader;
}

// Linux XP2 RVA 0x263d2f0
std::int32_t initialization::GrantPlayer::GetModifiedGoody(Id improvement) const {
    auto it = modified_goody.find(improvement);
    return it == modified_goody.end() ? -1 : it->second;
}

// Linux XP2 RVA 0x263dad0
std::int32_t Treasury::GetGoldDispersalForImprovmenet(std::int32_t type) const {
    auto it = dispersal_gold_q8.find(type);
    return it == dispersal_gold_q8.end() ? 0 : it->second;
}

// Linux XP2 RVA 0x263d2e0
std::int32_t religion::PlayerReligion::GetFaithFromDispersal() const {
    return dispersal_faith;
}

// Linux XP2 RVA 0x263d330
std::int32_t initialization::GrantPlayer::GetHealingFromDispersal() const {
    return dispersal_healing;
}

namespace improvement_entry {
namespace {
Id add(Id a, Id b) { return static_cast<Id>(static_cast<Hash>(a) + static_cast<Hash>(b)); }
Id whole(Id amount) { return static_cast<Id>(static_cast<Hash>(amount) << 8); }
} // namespace

// Linux XP2 RVA 0x2bebd00
void Rules::HandleImprovementVisUpdates(const Plot* plot, Id change) {
    if (!plot) return;
    const auto type = build.yields.plots.at(plot->index).GetImprovementType();
    if (type < 0 || type >= std::ssize(build.definitions) || build.definitions[type].track_visibility <= 0) return;
    const auto* current = build.yields.map.GetPlot(plot->location);
    if (!current) return;
    auto& count = build.tiles.at(current->index).visibility_count;
    const auto previous = count.value_or(0);
    const auto sum = add(previous, change);
    count = std::max(0, sum);
    // Branches at 0x2bebe1d and 0x2bebe56 test the sum before saturation.
    if (visibility_report && !previous != !sum)
        visibility_report(*current, previous ? 0xb973bf06u : 0x6461324au);
}

// Linux XP2 RVA 0x2bebfa0
void Rules::ApplyDamageAt(Damage& damage, const Plot* other, const Plot& center, Id player, Id change) {
    if (!other) return;
    const auto& tile = build.yields.plots.at(other->index);
    const auto type = tile.GetImprovementType();
    if (type == -1) return;
    const Id owner = build.game.plots.at(other->index).GetImprovementOwner();
    if (owner == -1 || tile.IsImprovementPillaged()) return;
    const auto& target = build.game.grants.game.processor.players.at(owner);
    if (!target.valid || !target.alive || !relations.IsAtWar(player, owner)) return;
    if (type < 0 || type >= std::ssize(build.definitions)) return;
    const auto& def = build.definitions[type];
    const Id points = other->location == center.location ? def.damage : def.adjacent_damage;
    if (points <= 0) return;
    damage.total = add(damage.total, points);
    auto& subtotal = damage.by_owner.at(owner);
    subtotal = add(subtotal, points);
    HandleImprovementVisUpdates(other, change);
}

// Linux XP2 RVA 0x2beb550
Id Rules::UnitTakeMovementDamage(TurnUnit* unit, PlotCoord previous) {
    if (!unit || unit->IsDelayedDeath()) return 0;
    const auto& map = build.yields.map;
    const auto* current = map.GetPlot(unit->location);
    const auto* prior = map.GetPlot(previous);
    if (!current || !prior) return 0;
    Damage damage;
    const auto owner = unit->movement.owner;
    auto scan = [&](const Plot& center, Id change) {
        map.IterateNeighbors(center.location.x, center.location.y, 1, [&](const Plot* other) {
            ApplyDamageAt(damage, other, center, owner, change);
        });
    };
    scan(*current, 1);
    combat::ChangeDamage(unit->health, damage.total, -1, health);
    for (Id id : build.game.grants.game.lists.alive) {
        const Id amount = damage.by_owner.at(id);
        if (amount > 0 && damage_signal) damage_signal(*unit, id, amount);
    }
    scan(*prior, -1);
    if (damage.total != 0) unit->movement_plot = current->index;
    return damage.total;
}

// Linux XP2 RVA 0x2bea9e0
bool Rules::UnitActivateImprovement(StartingUnit* unit, const Plot* plot) {
    const auto camp = build.GetBarbarianCampImprovement();
    auto& grants = build.game.grants;
    auto& game = grants.game;
    if (!plot) return false;
    const auto& tile = build.yields.plots.at(plot->index);
    const Id owner = unit ? unit->owner : tile.owner;
    if (owner == -1 || (unit ? unit->IsBarbarian(game) : game.IsBarbarian(owner))) return false;
    const auto type = tile.GetImprovementType();
    if (type == -1) return false;
    const auto& definition = build.definitions.at(type);
    const auto active = [&] {
        return game.capability_manager ? Clans::IsActive(*game.capability_manager) : clans_active;
    };
    if (unit && type == camp && active()) {
        if (clans) {
            TurnUnit actor{grants.State(owner).movement.units.at(unit->id), unit->health, unit->operations,
                           {}, nullptr, unit->operations.location, unit->type, -1, game.IsHuman(owner)};
            clans->OnUnitEnterBarbarianCamp(&actor, plot);
        } else {
            if (!enter_camp) throw std::logic_error("missing clan entry handler");
            enter_camp(*unit, *plot);
        }
        return true;
    }
    if (!definition.IsRemoveOnEntry() && (unit || type != camp)) return false;
    auto& player = grants.State(owner);
    const auto* live = grants.game.GetPlayer(owner);
    const auto modified = live && static_cast<Hash>(type) < live->hut_replacements.size()
        ? live->hut_replacements[type] : player.GetModifiedGoody(type);
    const auto& defs = build.yields.defs;
    auto goody = [&] {
        return tile.IsGoodyHut(defs) || (modified != -1 && defs.improvements.at(modified).IsGoody());
    };
    if (goody() && !game.IsMajor(owner)) return false;
    if (unit && unit->type >= 0 && unit->type < std::ssize(grants.types)) {
        const auto& def = grants.types[unit->type];
        if (def.IsMakeTradeRoute() || def.religious_all) return false;
    }
    if (activated) activated(unit, *plot, type);
    if (goody()) {
        const auto reward = modified == -1 ? type : modified;
        if (auto* hut = villages.at(owner)) {
            const village::Plot site{plot->location, tile.owner, tile.city_id};
            hut->ApplyGoodyHut(unit, &site, reward);
        } else {
            if (!village) throw std::logic_error("missing village reward handler");
            village(unit, *plot, reward);
        }
    }
    const Id bonus = player.treasury.GetGoldDispersalForImprovmenet(type) >> 8;
    Id gold = add(definition.GetDispersalGold(), bonus);
    if (gold && (unit || !active())) {
        if (unit) gold = grants.AdjustForGameSpeed(gold);
        player.treasury.ChangeGoldBalance(whole(gold));
        Id faith = player.religion.GetFaithFromDispersal();
        if (unit) faith = grants.AdjustForGameSpeed(faith);
        if (faith > 0) player.religion.ChangeFaithBalance(whole(faith), grants.faith, grants.faith_effects);
        if (unit) {
            const Id healing = live && live->IsInitialized()
                ? live->modifiers.healing_from_dispersal : player.GetHealingFromDispersal();
            if (healing > 0) unit->health.ChangeDamage(-healing, health);
        }
    }
    const auto& site = build.game.plots.at(plot->index);
    if (removed && (unit || site.purchased))
        removed(unit, *plot, type, site.GetImprovementOwner(), gold);
    build.SetImprovementType(plot, -1, -1, -1, false);
    if (!unit) return true;
    if (type == camp && stats.at(owner)) stats[owner]->ChangeBarbarianCampsCleared(1);
    game.GetSignals().improvement_destroyed_by_unit.Emit(type, unit);
    if (cleared) cleared(type, *unit);
    const Hash replacement = definition.GetImprovementOnRemoveHash();
    if (replacement) {
        const Id next = build.GetImprovementReference(static_cast<Id>(replacement));
        if (next != -1) build.SetImprovementType(plot, next, -1, -1, false);
    }
    return true;
}

// Linux XP2 RVA 0x2bea990
void Rules::UnitMoved(StartingUnit& unit, PlotCoord previous) {
    UnitActivateImprovement(&unit, build.yields.map.GetPlot(unit.operations.location));
    auto& movement = build.game.grants.State(unit.owner).movement.units.at(unit.id);
    TurnUnit actor{movement, unit.health, unit.operations, {}, nullptr, unit.operations.location, unit.type};
    UnitTakeMovementDamage(&actor, previous);
}

void Rules::placed(Id owner, movement::Id unit, PlotCoord previous) {
    UnitMoved(build.game.grants.State(owner).units.at(unit), previous);
}

} // namespace improvement_entry
} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement
// XP2 pending 0x223a0a0
GameCore::Definition::Improvement::Improvement() {
    throw "TODO: reconstruct 0x223a0a0";
}
// XP2 pending 0x227d350
GameCore::Definition::Improvement::~Improvement() {
    throw "TODO: reconstruct 0x227d350";
}
// XP2 pending 0x227d480
GameCore::Definition::Improvement::~Improvement() {
    throw "TODO: reconstruct 0x227d480";
}
// XP2 pending 0x2282070
int32 GameCore::Definition::Improvement::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2282070";
}
// XP2 pending 0x223a2e0
void GameCore::Definition::Improvement::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x223a2e0";
}
// XP2 pending 0x1fccd10
uint32 GameCore::Definition::Improvement::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x1fccd10";
}
// XP2 pending 0x22dd8a0
void GameCore::Definition::Improvement::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22dd8a0";
}
// XP2 pending 0x1ffbfc0
uint32 GameCore::Definition::Improvement::GetTypeHash() const {
    throw "TODO: reconstruct 0x1ffbfc0";
}
// XP2 pending 0x20e2c30
const char * GameCore::Definition::Improvement::GetTypeName() const {
    throw "TODO: reconstruct 0x20e2c30";
}
// XP2 pending 0x2a3e1e0
bool GameCore::Definition::Improvement::IsAdjacentSeaResource() const {
    throw "TODO: reconstruct 0x2a3e1e0";
}
// XP2 pending 0x223a2f0
void GameCore::Definition::Improvement::SetIsAdjacentSeaResource(bool adjacentSeaResource) {
    throw "TODO: reconstruct 0x223a2f0";
}
// XP2 pending 0x2a3e070
bool GameCore::Definition::Improvement::IsAdjacentToLand() const {
    throw "TODO: reconstruct 0x2a3e070";
}
// XP2 pending 0x223a310
void GameCore::Definition::Improvement::SetIsAdjacentToLand(bool adjacentToLand) {
    throw "TODO: reconstruct 0x223a310";
}
// XP2 pending 0x223a330
void GameCore::Definition::Improvement::SetAirSlots(int32 airSlots) {
    throw "TODO: reconstruct 0x223a330";
}
// XP2 pending 0x223a340
void GameCore::Definition::Improvement::SetAppeal(int32 appeal) {
    throw "TODO: reconstruct 0x223a340";
}
// XP2 pending 0x223a350
void GameCore::Definition::Improvement::SetIsBarbarianCamp(bool barbarianCamp) {
    throw "TODO: reconstruct 0x223a350";
}
// XP2 pending 0x2a3e110
bool GameCore::Definition::Improvement::IsBuildable() const {
    throw "TODO: reconstruct 0x2a3e110";
}
// XP2 pending 0x223a370
void GameCore::Definition::Improvement::SetIsBuildable(bool buildable) {
    throw "TODO: reconstruct 0x223a370";
}
// XP2 pending 0x2a3dff0
bool GameCore::Definition::Improvement::IsBuildInLine() const {
    throw "TODO: reconstruct 0x2a3dff0";
}
// XP2 pending 0x223a390
void GameCore::Definition::Improvement::SetIsBuildInLine(bool buildInLine) {
    throw "TODO: reconstruct 0x223a390";
}
// XP2 pending 0x2a3dfe0
bool GameCore::Definition::Improvement::IsBuildOnFrontier() const {
    throw "TODO: reconstruct 0x2a3dfe0";
}
// XP2 pending 0x223a3b0
void GameCore::Definition::Improvement::SetIsBuildOnFrontier(bool buildOnFrontier) {
    throw "TODO: reconstruct 0x223a3b0";
}
// XP2 pending 0x26d4490
bool GameCore::Definition::Improvement::IsCanBuildOutsideTerritory() const {
    throw "TODO: reconstruct 0x26d4490";
}
// XP2 pending 0x223a3d0
void GameCore::Definition::Improvement::SetIsCanBuildOutsideTerritory(bool canBuildOutsideTerritory) {
    throw "TODO: reconstruct 0x223a3d0";
}
// XP2 pending 0x2882f10
bool GameCore::Definition::Improvement::IsCapturable() const {
    throw "TODO: reconstruct 0x2882f10";
}
// XP2 pending 0x223a3f0
void GameCore::Definition::Improvement::SetIsCapturable(bool capturable) {
    throw "TODO: reconstruct 0x223a3f0";
}
// XP2 pending 0x2a3e040
bool GameCore::Definition::Improvement::IsCoast() const {
    throw "TODO: reconstruct 0x2a3e040";
}
// XP2 pending 0x223a410
void GameCore::Definition::Improvement::SetIsCoast(bool coast) {
    throw "TODO: reconstruct 0x223a410";
}
// XP2 pending 0x21d5e80
int32 GameCore::Definition::Improvement::GetDefenseModifier() const {
    throw "TODO: reconstruct 0x21d5e80";
}
// XP2 pending 0x223a430
void GameCore::Definition::Improvement::SetDefenseModifier(int32 defenseModifier) {
    throw "TODO: reconstruct 0x223a430";
}
// XP2 pending 0x21ff060
void GameCore::Definition::Improvement::SetDescription(const char * description) {
    throw "TODO: reconstruct 0x21ff060";
}
// XP2 pending 0x223a440
void GameCore::Definition::Improvement::SetDispersalGold(int32 dispersalGold) {
    throw "TODO: reconstruct 0x223a440";
}
// XP2 pending 0x2a3e060
uint32 GameCore::Definition::Improvement::GetDomainHash() const {
    throw "TODO: reconstruct 0x2a3e060";
}
// XP2 pending 0x21ff0d0
void GameCore::Definition::Improvement::SetDomain(const char * domain) {
    throw "TODO: reconstruct 0x21ff0d0";
}
// XP2 pending 0x2a3e0c0
bool GameCore::Definition::Improvement::IsEnforceTerrain() const {
    throw "TODO: reconstruct 0x2a3e0c0";
}
// XP2 pending 0x223a450
void GameCore::Definition::Improvement::SetIsEnforceTerrain(bool enforceTerrain) {
    throw "TODO: reconstruct 0x223a450";
}
// XP2 pending 0x223a470
void GameCore::Definition::Improvement::SetIsGoody(bool goody) {
    throw "TODO: reconstruct 0x223a470";
}
// XP2 pending 0x2bcae50
bool GameCore::Definition::Improvement::IsGoodyNotify() const {
    throw "TODO: reconstruct 0x2bcae50";
}
// XP2 pending 0x223a490
void GameCore::Definition::Improvement::SetIsGoodyNotify(bool goodyNotify) {
    throw "TODO: reconstruct 0x223a490";
}
// XP2 pending 0x223a4b0
void GameCore::Definition::Improvement::SetGoodyRange(const GameCore::Optional<int> & goodyRange) {
    throw "TODO: reconstruct 0x223a4b0";
}
// XP2 pending 0x21d5e90
int32 GameCore::Definition::Improvement::GetGrantFortification() const {
    throw "TODO: reconstruct 0x21d5e90";
}
// XP2 pending 0x223a4c0
void GameCore::Definition::Improvement::SetGrantFortification(int32 grantFortification) {
    throw "TODO: reconstruct 0x223a4c0";
}
// XP2 pending 0x223a4d0
void GameCore::Definition::Improvement::SetHousing(int32 housing) {
    throw "TODO: reconstruct 0x223a4d0";
}
// XP2 pending 0x21ff110
void GameCore::Definition::Improvement::SetIcon(const char * icon) {
    throw "TODO: reconstruct 0x21ff110";
}
// XP2 pending 0x21ff130
void GameCore::Definition::Improvement::SetImprovementOnRemove(const char * improvementOnRemove) {
    throw "TODO: reconstruct 0x21ff130";
}
// XP2 pending 0x20f3fc0
const char * GameCore::Definition::Improvement::GetImprovementType() const {
    throw "TODO: reconstruct 0x20f3fc0";
}
// XP2 pending 0x1fe5b50
uint32 GameCore::Definition::Improvement::GetImprovementTypeHash() const {
    throw "TODO: reconstruct 0x1fe5b50";
}
// XP2 pending 0x21ff1b0
void GameCore::Definition::Improvement::SetImprovementType(const char * improvementType) {
    throw "TODO: reconstruct 0x21ff1b0";
}
// XP2 pending 0x2a3e020
GameCore::Optional<int> GameCore::Definition::Improvement::GetMinimumAppeal() const {
    throw "TODO: reconstruct 0x2a3e020";
}
// XP2 pending 0x223a4e0
void GameCore::Definition::Improvement::SetMinimumAppeal(const GameCore::Optional<int> & minimumAppeal) {
    throw "TODO: reconstruct 0x223a4e0";
}
// XP2 pending 0x2bcad80
int32 GameCore::Definition::Improvement::GetMovementChange() const {
    throw "TODO: reconstruct 0x2bcad80";
}
// XP2 pending 0x223a4f0
void GameCore::Definition::Improvement::SetMovementChange(int32 movementChange) {
    throw "TODO: reconstruct 0x223a4f0";
}
// XP2 pending 0x242fe60
const char * GameCore::Definition::Improvement::GetName() const {
    throw "TODO: reconstruct 0x242fe60";
}
// XP2 pending 0x21ff1f0
void GameCore::Definition::Improvement::SetName(const char * name) {
    throw "TODO: reconstruct 0x21ff1f0";
}
// XP2 pending 0x2a3e050
bool GameCore::Definition::Improvement::IsNoAdjacentSpecialtyDistrict() const {
    throw "TODO: reconstruct 0x2a3e050";
}
// XP2 pending 0x223a500
void GameCore::Definition::Improvement::SetIsNoAdjacentSpecialtyDistrict(bool noAdjacentSpecialtyDistrict) {
    throw "TODO: reconstruct 0x223a500";
}
// XP2 pending 0x2882f00
bool GameCore::Definition::Improvement::IsOnePerCity() const {
    throw "TODO: reconstruct 0x2882f00";
}
// XP2 pending 0x223a520
void GameCore::Definition::Improvement::SetIsOnePerCity(bool onePerCity) {
    throw "TODO: reconstruct 0x223a520";
}
// XP2 pending 0x2a3dfd0
bool GameCore::Definition::Improvement::IsOnlyOpenBorders() const {
    throw "TODO: reconstruct 0x2a3dfd0";
}
// XP2 pending 0x223a540
void GameCore::Definition::Improvement::SetIsOnlyOpenBorders(bool onlyOpenBorders) {
    throw "TODO: reconstruct 0x223a540";
}
// XP2 pending 0x20e09a0
int32 GameCore::Definition::Improvement::GetPlunderAmount() const {
    throw "TODO: reconstruct 0x20e09a0";
}
// XP2 pending 0x223a560
void GameCore::Definition::Improvement::SetPlunderAmount(int32 plunderAmount) {
    throw "TODO: reconstruct 0x223a560";
}
// XP2 pending 0x28e0b50
uint32 GameCore::Definition::Improvement::GetPlunderTypeHash() const {
    throw "TODO: reconstruct 0x28e0b50";
}
// XP2 pending 0x21ff210
void GameCore::Definition::Improvement::SetPlunderType(const char * plunderType) {
    throw "TODO: reconstruct 0x21ff210";
}
// XP2 pending 0x2a81220
const char * GameCore::Definition::Improvement::GetPrereqCivic() const {
    throw "TODO: reconstruct 0x2a81220";
}
// XP2 pending 0x21ff250
void GameCore::Definition::Improvement::SetPrereqCivic(const char * prereqCivic) {
    throw "TODO: reconstruct 0x21ff250";
}
// XP2 pending 0x26d1580
const char * GameCore::Definition::Improvement::GetPrereqTech() const {
    throw "TODO: reconstruct 0x26d1580";
}
// XP2 pending 0x21ff2c0
void GameCore::Definition::Improvement::SetPrereqTech(const char * prereqTech) {
    throw "TODO: reconstruct 0x21ff2c0";
}
// XP2 pending 0x2bf5620
int32 GameCore::Definition::Improvement::GetReligiousUnitHealRate() const {
    throw "TODO: reconstruct 0x2bf5620";
}
// XP2 pending 0x223a570
void GameCore::Definition::Improvement::SetReligiousUnitHealRate(int32 religiousUnitHealRate) {
    throw "TODO: reconstruct 0x223a570";
}
// XP2 pending 0x223a580
void GameCore::Definition::Improvement::SetIsRemovable(bool removable) {
    throw "TODO: reconstruct 0x223a580";
}
// XP2 pending 0x223a5a0
void GameCore::Definition::Improvement::SetIsRemoveOnEntry(bool removeOnEntry) {
    throw "TODO: reconstruct 0x223a5a0";
}
// XP2 pending 0x2a3e1f0
bool GameCore::Definition::Improvement::IsRequiresAdjacentBonusOrLuxury() const {
    throw "TODO: reconstruct 0x2a3e1f0";
}
// XP2 pending 0x223a5c0
void GameCore::Definition::Improvement::SetIsRequiresAdjacentBonusOrLuxury(bool requiresAdjacentBonusOrLuxury) {
    throw "TODO: reconstruct 0x223a5c0";
}
// XP2 pending 0x2a3e200
bool GameCore::Definition::Improvement::IsRequiresAdjacentLuxury() const {
    throw "TODO: reconstruct 0x2a3e200";
}
// XP2 pending 0x223a5e0
void GameCore::Definition::Improvement::SetIsRequiresAdjacentLuxury(bool requiresAdjacentLuxury) {
    throw "TODO: reconstruct 0x223a5e0";
}
// XP2 pending 0x2a3e010
int32 GameCore::Definition::Improvement::GetRequiresRiver() const {
    throw "TODO: reconstruct 0x2a3e010";
}
// XP2 pending 0x223a600
void GameCore::Definition::Improvement::SetRequiresRiver(int32 requiresRiver) {
    throw "TODO: reconstruct 0x223a600";
}
// XP2 pending 0x2a3dfc0
bool GameCore::Definition::Improvement::IsSameAdjacentValid() const {
    throw "TODO: reconstruct 0x2a3dfc0";
}
// XP2 pending 0x223a610
void GameCore::Definition::Improvement::SetIsSameAdjacentValid(bool sameAdjacentValid) {
    throw "TODO: reconstruct 0x223a610";
}
// XP2 pending 0x223a630
void GameCore::Definition::Improvement::SetTilesPerGoody(const GameCore::Optional<int> & tilesPerGoody) {
    throw "TODO: reconstruct 0x223a630";
}
// XP2 pending 0x223a640
void GameCore::Definition::Improvement::SetTilesRequired(int32 tilesRequired) {
    throw "TODO: reconstruct 0x223a640";
}
// XP2 pending 0x21ff330
void GameCore::Definition::Improvement::SetTraitType(const char * traitType) {
    throw "TODO: reconstruct 0x21ff330";
}
// XP2 pending 0x2a3e470
int32 GameCore::Definition::Improvement::GetValidAdjacentTerrainAmount() const {
    throw "TODO: reconstruct 0x2a3e470";
}
// XP2 pending 0x223a650
void GameCore::Definition::Improvement::SetValidAdjacentTerrainAmount(int32 validAdjacentTerrainAmount) {
    throw "TODO: reconstruct 0x223a650";
}
// XP2 pending 0x281fc20
int32 GameCore::Definition::Improvement::GetWeaponSlots() const {
    throw "TODO: reconstruct 0x281fc20";
}
// XP2 pending 0x223a660
void GameCore::Definition::Improvement::SetWeaponSlots(int32 weaponSlots) {
    throw "TODO: reconstruct 0x223a660";
}
// XP2 pending 0x2870f90
bool GameCore::Definition::Improvement::IsWorkable() const {
    throw "TODO: reconstruct 0x2870f90";
}
// XP2 pending 0x223a670
void GameCore::Definition::Improvement::SetIsWorkable(bool workable) {
    throw "TODO: reconstruct 0x223a670";
}
// XP2 pending 0x2bf6a60
uint32 GameCore::Definition::Improvement::GetYieldFromAppealHash() const {
    throw "TODO: reconstruct 0x2bf6a60";
}
// XP2 pending 0x21ff3a0
void GameCore::Definition::Improvement::SetYieldFromAppeal(const char * yieldFromAppeal) {
    throw "TODO: reconstruct 0x21ff3a0";
}
// XP2 pending 0x21d5e20
int32 GameCore::Definition::Improvement::GetYieldFromAppealPercent() const {
    throw "TODO: reconstruct 0x21d5e20";
}
// XP2 pending 0x223a690
void GameCore::Definition::Improvement::SetYieldFromAppealPercent(int32 yieldFromAppealPercent) {
    throw "TODO: reconstruct 0x223a690";
}
// XP2 pending 0x21d5dc0
const GameCore::Definition::Improvement_AdjacencyReferenceCollection & GameCore::Definition::Improvement::GetAdjacencyYieldChanges() const {
    throw "TODO: reconstruct 0x21d5dc0";
}
// XP2 pending 0x2296f70
void GameCore::Definition::Improvement::SetAdjacencyYieldChanges(GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    throw "TODO: reconstruct 0x2296f70";
}
// XP2 pending 0x2a414c0
const GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection & GameCore::Definition::Improvement::GetBonusYieldChanges() const {
    throw "TODO: reconstruct 0x2a414c0";
}
// XP2 pending 0x22972f0
void GameCore::Definition::Improvement::SetBonusYieldChanges(GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges) {
    throw "TODO: reconstruct 0x22972f0";
}
// XP2 pending 0x2a3e0a0
const GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection & GameCore::Definition::Improvement::GetInvalidAdjacentFeature() const {
    throw "TODO: reconstruct 0x2a3e0a0";
}
// XP2 pending 0x2297670
void GameCore::Definition::Improvement::SetInvalidAdjacentFeature(GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature) {
    throw "TODO: reconstruct 0x2297670";
}
// XP2 pending 0x1fe2630
const GameCore::Definition::Civic * GameCore::Definition::Improvement::GetPrereqCivicReference() const {
    throw "TODO: reconstruct 0x1fe2630";
}
// XP2 pending 0x2297730
void GameCore::Definition::Improvement::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    throw "TODO: reconstruct 0x2297730";
}
// XP2 pending 0x1fe2620
const GameCore::Definition::Technology * GameCore::Definition::Improvement::GetPrereqTechReference() const {
    throw "TODO: reconstruct 0x1fe2620";
}
// XP2 pending 0x2297760
void GameCore::Definition::Improvement::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    throw "TODO: reconstruct 0x2297760";
}
// XP2 pending 0x21d5e30
const GameCore::Definition::Improvement_TourismReferenceCollection & GameCore::Definition::Improvement::GetTourismCollection() const {
    throw "TODO: reconstruct 0x21d5e30";
}
// XP2 pending 0x2297790
void GameCore::Definition::Improvement::SetTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection) {
    throw "TODO: reconstruct 0x2297790";
}
// XP2 pending 0x29f24d0
const GameCore::Definition::Trait * GameCore::Definition::Improvement::GetTraitReference() const {
    throw "TODO: reconstruct 0x29f24d0";
}
// XP2 pending 0x22977c0
void GameCore::Definition::Improvement::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    throw "TODO: reconstruct 0x22977c0";
}
// XP2 pending 0x2a3e1c0
const GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection & GameCore::Definition::Improvement::GetValidAdjacentResources() const {
    throw "TODO: reconstruct 0x2a3e1c0";
}
// XP2 pending 0x2297ab0
void GameCore::Definition::Improvement::SetValidAdjacentResources(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources) {
    throw "TODO: reconstruct 0x2297ab0";
}
// XP2 pending 0x2a3e080
const GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection & GameCore::Definition::Improvement::GetValidAdjacentTerrains() const {
    throw "TODO: reconstruct 0x2a3e080";
}
// XP2 pending 0x2297e30
void GameCore::Definition::Improvement::SetValidAdjacentTerrains(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains) {
    throw "TODO: reconstruct 0x2297e30";
}
// XP2 pending 0x21d5ea0
const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & GameCore::Definition::Improvement::GetValidBuildUnits() const {
    throw "TODO: reconstruct 0x21d5ea0";
}
// XP2 pending 0x22981b0
void GameCore::Definition::Improvement::SetValidBuildUnits(GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits) {
    throw "TODO: reconstruct 0x22981b0";
}
// XP2 pending 0x21d5fa0
const GameCore::Definition::FeatureReferenceCollection & GameCore::Definition::Improvement::GetValidFeatures() const {
    throw "TODO: reconstruct 0x21d5fa0";
}
// XP2 pending 0x2298270
void GameCore::Definition::Improvement::SetValidFeatures(GameCore::Definition::FeatureReferenceCollection && validFeatures) {
    throw "TODO: reconstruct 0x2298270";
}
// XP2 pending 0x21d5f40
const GameCore::Definition::Improvement_ValidResourceReferenceCollection & GameCore::Definition::Improvement::GetValidResources() const {
    throw "TODO: reconstruct 0x21d5f40";
}
// XP2 pending 0x2298560
void GameCore::Definition::Improvement::SetValidResources(GameCore::Definition::Improvement_ValidResourceReferenceCollection && validResources) {
    throw "TODO: reconstruct 0x2298560";
}
// XP2 pending 0x2a3e0d0
const GameCore::Definition::TerrainReferenceCollection & GameCore::Definition::Improvement::GetValidTerrains() const {
    throw "TODO: reconstruct 0x2a3e0d0";
}
// XP2 pending 0x2298620
void GameCore::Definition::Improvement::SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    throw "TODO: reconstruct 0x2298620";
}
// XP2 pending 0x21d5d70
const GameCore::Definition::Improvement_YieldChangeReferenceCollection & GameCore::Definition::Improvement::GetYieldChanges() const {
    throw "TODO: reconstruct 0x21d5d70";
}
// XP2 pending 0x2298910
void GameCore::Definition::Improvement::SetYieldChanges(GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges) {
    throw "TODO: reconstruct 0x2298910";
}
// XP2 pending 0x21d5e10
const GameCore::Definition::Yield * GameCore::Definition::Improvement::GetYieldFromAppealReference() const {
    throw "TODO: reconstruct 0x21d5e10";
}
// XP2 pending 0x22989d0
void GameCore::Definition::Improvement::SetYieldFromAppealReference(const GameCore::Definition::Yield * yieldFromAppealReference) {
    throw "TODO: reconstruct 0x22989d0";
}
// XP2 pending 0x231ca30
void GameCore::Definition::Improvement::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231ca30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Improvements::Instance
// XP2 pending 0x2bec190
GameCore::Rules::Improvements::Instance::~Instance() {
    throw "TODO: reconstruct 0x2bec190";
}
// XP2 pending 0x2bea8f0
GameCore::Rules::Improvements::Instance::Instance() {
    throw "TODO: reconstruct 0x2bea8f0";
}
// XP2 pending 0x2bea8c0
bool GameCore::Rules::Improvements::Instance::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bea8c0";
}
// XP2 pending 0x2bea8e0
bool GameCore::Rules::Improvements::Instance::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bea8e0";
}
// XP2 pending 0x2bec1b0
uint GameCore::Rules::Improvements::Instance::GetID() const {
    throw "TODO: reconstruct 0x2bec1b0";
}
// XP2 pending 0x2bea960
void GameCore::Rules::Improvements::Instance::Uninitialize() {
    throw "TODO: reconstruct 0x2bea960";
}
// XP2 pending 0x2bea920
void GameCore::Rules::Improvements::Instance::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2bea920";
}
// XP2 pending 0x2bea930
void GameCore::Rules::Improvements::Instance::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2bea930";
}
#endif // XP2 scaffold
