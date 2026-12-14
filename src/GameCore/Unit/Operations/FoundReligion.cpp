#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Plot/Yields.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace c6::religion {
using Hash = std::uint32_t;

std::span<const ReligionData> ReligionStore::Rows() const {
    if (!initial.empty()) return initial;
    return owned;
}

std::vector<ReligionData>& ReligionStore::Edit() {
    if (!initial.empty()) {
        owned.assign(initial.begin(), initial.end());
        initial = {};
    }
    return owned;
}

// Linux XP2 RVA 0x2a15a90
void ReligionData::SetCustomName(std::string name) {
    custom_name = std::move(name);
}

// Linux XP2 RVA 0x2a15aa0
bool ReligionData::HasBelief(Hash value, const BeliefDefinitions& defs) const {
    return std::ranges::find(beliefs, defs.GetIndex(value)) != beliefs.end();
}

// Linux XP2 RVA 0x2645840
Id ReligionData::GetNumBeliefs() const {
    return Id(beliefs.size());
}

// Linux XP2 RVA 0x20a0df0
std::span<const ReligionData> GameReligion::GetReligions() const {
    return religions.Rows();
}

// Linux XP2 RVA 0x2a16ab0
ReligionData* GameReligion::EditReligionCreatedByPlayer(Id player) {
    const auto rows = GetReligions();
    const auto it = std::ranges::find(rows, player, &ReligionData::founder);
    if (it == rows.end()) return nullptr;
    return &religions.Edit()[it - rows.begin()];
}

// Linux XP2 RVA 0x2b61220
CityReligion* PlayerReligion::GetHolyCity(const GameReligion& game) const {
    for (auto* city : game.ever_alive_cities) {
        if (city->parent->location == holy_city) return city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b61230
void PlayerReligion::SetHolyCity(CityReligion* city, FoundingEffects& effects) {
    if (!city) return;
    holy_city = city->parent->location;
    effects.ReportHolyCity(*city);
}

// Linux XP2 RVA 0x2b61200
void PlayerReligion::SetGreatPersonFounder(Id individual) {
    great_person_founder = individual;
}

// Linux XP2 RVA 0x217a5a0
Id PlayerReligion::GetNumBeliefsEarned() const {
    return beliefs_earned;
}

// Linux XP2 RVA 0x2b610d0
void PlayerReligion::ChangeNumBeliefsEarned(Id delta, const GameReligion& game,
                                            FoundingEffects& effects) {
    beliefs_earned = Id(Hash(beliefs_earned) + Hash(delta));
    const auto* row = game.GetReligionCreatedByPlayer(id);
    if (row && row->GetNumBeliefs() > beliefs_earned) {
        beliefs_earned = row->GetNumBeliefs();
    } else {
        for (Id i = 0; i < delta; ++i) effects.BeliefEarned(id);
    }
    effects.ReportBeliefsEarned(id);
    CheckNotifications(game, effects);
}

// Linux XP2 RVA 0x2a16650
void GameReligion::FoundReligion(const PlayerReligion& player, Hash value, const char* name,
                                 Id turn, FoundingEffects& handlers) {
    const auto type = religious_units::ReligionDefinitions{religion_hashes}.GetIndex(value);
    const auto id = player.id;
    if (id == none || type == none || player.HasCreatedReligion(*this)) return;

    auto row = ReligionData::Founded(type, id, false, turn);
    if (const auto* holy = player.GetHolyCity(*this)) row.holy_city = holy->parent->location;
    if (name) row.SetCustomName(name);
    religions.Edit().push_back(std::move(row));
    for (auto* city : ever_alive_cities) {
        if (city->parent->owner.id == id && city->HasHolySite()) city->DoReligionFounded(type, *this);
    }
    handlers.ReportFounding(id, type);
    religion_founded.Emit(id, type);
    handlers.ReligionFounded(id, type);
    handlers.FoundedReligionAIEvent(id);
}

// Linux XP2 RVA 0x2a16910
void GameReligion::AddBelief(Id player, Hash value, FoundingEffects& handlers) {
    const auto belief = beliefs.GetIndex(value);
    if (belief == none) return;
    auto* row = EditReligionCreatedByPlayer(player);
    if (!row || row->HasBelief(belief, beliefs)) return;

    const auto type = row->type;
    row->beliefs.push_back(belief);
    belief_added.Emit(player, type, belief);
    handlers.BeliefAdded(player, type, belief);
    handlers.ReportBelief(player, belief);
    UpdateCitiesInReligion(type);
    handlers.FoundedReligionAIEvent(player);
}

// Linux XP2 RVA 0x2a16b20
void GameReligion::UpdateCitiesInReligion(Id type) const {
    for (const auto* city : alive_cities) effects.ReportReligion(*city, type);
}

namespace {
bool hasRepository() {
    return GameCore::Context::Globals::GetContext() && GameCore::Context::Globals::GetDefinitions();
}

std::optional<Hash> classHash(const BeliefDefinitions& beliefs, Id index) {
    if (hasRepository()) {
        const auto* belief = GameCore::Definitions::GetBeliefDefinitions().At(Hash(index));
        if (belief) return belief->GetBeliefClassTypeHash();
    } else if (Hash(index) < beliefs.class_hashes.size()) {
        return beliefs.class_hashes[index];
    }
    return std::nullopt;
}
} // namespace

// Linux XP2 RVA 0x2a16ed0
bool GameReligion::HasBeliefEachType(Id, const PlayerReligion& player) const {
    const auto classes = hasRepository()
        ? Id(GameCore::Definitions::GetBeliefClassDefinitions().GetCount()) : beliefs.class_count;
    return Id(Hash(player.GetNumBeliefsEarned()) + 1) >= classes;
}

// Linux XP2 RVA 0x2a16f10
bool GameReligion::IsInSomeReligion(Id belief) const {
    for (const auto& row : GetReligions()) {
        if (std::ranges::find(row.beliefs, belief) != row.beliefs.end()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a16fa0
bool GameReligion::IsNewTypeForReligion(Id belief, Id type) const {
    const auto hash = classHash(beliefs, belief);
    return hash && !HasBeliefOfClass(*hash, type);
}

// Linux XP2 RVA 0x2a16fe0
bool GameReligion::HasBeliefOfClass(Hash class_hash, Id type) const {
    for (const auto& row : GetReligions()) {
        if (row.type != type) continue;
        for (const auto belief : row.beliefs) {
            if (classHash(beliefs, belief) == class_hash)
                return true;
        }
    }
    return false;
}

} // namespace c6::religion

namespace c6::religious_units {
using initialization::StartingUnit;

// Linux XP2 RVA 0x2d9e880
FoundReligion::FoundReligion(FoundingRules& rules, std::vector<FoundingFailure>* failures)
    : BaseHandler(GetOperationHash()), rules(rules), failures(failures) {}

// Linux XP2 RVA 0x2d9eff0
Hash FoundReligion::GetOperationHash() {
    return 0xc72fe8fb;
}

// Linux XP2 RVA 0x2d9e850
Id FoundReligion::GetOperationType(const ops::Context& context) {
    for (const auto& [id, handler] : context.handlers) {
        if (handler && handler->hash == GetOperationHash()) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x2d9efd0
ops::Request FoundReligion::MakeRequest(const ops::Context& context) {
    return {{GetOperationType(context)}};
}

StartingUnit& FoundReligion::Actor(const ops::Manager& manager) const {
    auto& roster = rules.world.grants.players.at(manager.context.owner);
    auto& actor = roster.units.at(manager.context.unit_id);
    if (&actor.operations != &manager.operations || &roster.movement.units.at(actor.id) != &manager.unit)
        throw std::invalid_argument("Found Religion requires the live unit and operation queue");
    return actor;
}

// Linux XP2 RVA 0x2d9eab0
found_city::Record* FoundReligion::GetEligibleHolyCity(const StartingUnit* unit,
                                                        const Map::Plot* plot) const {
    return unit ? GetEligibleHolyCity(unit->owner, plot) : nullptr;
}

// Linux XP2 RVA 0x2d9ee10
found_city::Record* FoundReligion::GetEligibleHolyCity(Id player, const Map::Plot* plot) const {
    if (!plot) return nullptr;
    auto& world = rules.world;
    const auto& tile = world.plots.at(plot->index);
    if (tile.owner != player || !tile.purchased) return nullptr;
    const auto owner = world.players.find(tile.purchased->owner);
    if (owner == world.players.end()) return nullptr;
    const auto it = owner->second.cities.find(tile.purchased->id);
    if (it == owner->second.cities.end()) return nullptr;
    auto& city = it->second;
    if (!city.faith.HasHolySite()) return nullptr;

    const auto* districts = city.queue.effects.districts;
    if (districts) {
        for (const auto* district : districts->districts) {
            if (!district || district->plot != plot->index) continue;
            const auto& state = district->state;
            if (state.complete && !state.pillaged && Hash(state.type) < city.view.districts.size() &&
                city.view.districts[state.type].allows_holy_city)
                return &city;
            break;
        }
    }

    for (Id i = 0; Hash(i) < city.view.buildings.size(); ++i) {
        if (city.buildings.GetBuildingLocation(i) == plot->index && !city.buildings.IsPillaged(i) &&
            city.view.buildings[i].allows_holy_city)
            return &city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d9e8b0
bool FoundReligion::CanStart(const ops::Manager& manager, const ops::Operation&,
                             std::optional<PlotCoord> location, bool visible_only) const {
    if (manager.operations.IsDelayedDeath() || !manager.unit.formation || !manager.unit.CanMove())
        return false;
    const auto& unit = Actor(manager);
    const auto& grants = rules.world.grants;
    if (Hash(unit.type) >= grants.types.size() || Hash(unit.type) >= rules.can_found.size() ||
        !rules.can_found[unit.type]) return false;
    const auto count = manager.FormationFriendlyCount();
    if (count > manager.context.plot_unit_limit) return false;
    if (visible_only) return true;

    bool allowed = true;
    const auto reject = [&](FoundingFailure failure) {
        if (failures) failures->push_back(failure);
        allowed = false;
    };
    if (!grants.faith.players.at(unit.owner).HasCreatedPantheon()) reject(FoundingFailure::no_pantheon);
    const auto& game = rules.world.religions;
    if (grants.players.at(unit.owner).religion.HasCreatedReligion(game))
        reject(FoundingFailure::already_founded);
    if (!GetEligibleHolyCity(&unit, location ? game.map.GetPlot(*location) : nullptr))
        reject(FoundingFailure::no_holy_city);
    return allowed;
}

// Linux XP2 RVA 0x2d9ead0
void FoundReligion::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& actor = Actor(manager);
    auto& world = rules.world;
    auto& effects = rules.effects;
    auto& player = world.grants.players.at(actor.owner).religion;
    if (rules.observer_can_see_player)
        manager.Send({ops::EventType(0xb6b48d9c), 0, manager.operations.location.x,
                      manager.operations.location.y});
    manager.Send({ops::EventType::started, hash, 0});
    Id individual = religion::none;
    if (actor.IsGreatPerson()) {
        individual = actor.great_person_individual;
        manager.Send({ops::EventType(0x0379681d), 0, actor.great_person_class, individual});
    }
    const auto* plot = manager.context.has_plot ?
        world.religions.map.GetPlot(manager.operations.location) : nullptr;
    auto* city = GetEligibleHolyCity(&actor, plot);
    player.SetHolyCity(city ? &city->faith : nullptr, effects);
    if (rules.visible_to_local_player) manager.Send({ops::EventType(0x981a9186), 0xa4daffb5});
    manager.Send({ops::EventType(0xc1300ee7), 0, 0});
    effects.FounderActivated(actor, individual);
    world.DelayedDestroy(&actor);
    manager.Send({ops::EventType(0x45b4e4f8), 0, 0});
    player.SetGreatPersonFounder(individual);
    effects.FounderChosen(player.id);
    player.ChangeNumBeliefsEarned(rules.initial_beliefs, world.religions, effects);
    data.action = true;
}

} // namespace c6::religious_units

namespace c6::religious_units {

// Linux XP2 RVA 0x2d9f010
FoundReligion::~FoundReligion() = default;

} // namespace c6::religious_units
