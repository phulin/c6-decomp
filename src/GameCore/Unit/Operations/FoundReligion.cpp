#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"

#include "GameCore/Game/Religion.hpp"
#include "Simulation/Religion/Store.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace Simulation::Religion {
using Hash = std::uint32_t;

std::span<const GameCore::Game::ReligionData> ReligionStore::Rows() const {
    if (!initial.empty()) return initial;
    return owned;
}

std::vector<GameCore::Game::ReligionData>& ReligionStore::Edit() {
    if (!initial.empty()) {
        owned.assign(initial.begin(), initial.end());
        initial = {};
    }
    return owned;
}

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a15a90
void ReligionData::SetCustomName(std::string name) {
    custom_name.Assign(name.data(), name.size());
}

// Linux XP2 RVA 0x2a15aa0
bool ReligionData::HasBelief(Simulation::Religion::Hash value, const Simulation::Religion::BeliefDefinitions& defs) const {
    return std::ranges::find(beliefs, BeliefTypes{defs.GetIndex(value)}) != beliefs.end();
}

// Linux XP2 RVA 0x2645840
Simulation::Religion::Id ReligionData::GetNumBeliefs() const {
    return Simulation::Religion::Id(beliefs.size());
}

// Linux XP2 RVA 0x20a0df0
std::span<const ReligionData> Religion::GetReligions() const {
    return religions.Rows();
}

// Linux XP2 RVA 0x2a16ab0
ReligionData* Religion::EditReligionCreatedByPlayer(Simulation::Religion::Id player) {
    const auto rows = GetReligions();
    const auto it = std::ranges::find(rows, player, &ReligionData::founder);
    if (it == rows.end()) return nullptr;
    return &religions.Edit()[it - rows.begin()];
}

} // namespace GameCore::Game

namespace GameCore::Player {

// Linux XP2 RVA 0x2b61220
GameCore::City::Religion* Religion::GetHolyCity(const GameCore::Game::Religion& game) const {
    for (auto* city : game.ever_alive_cities) {
        if (city->parent->location == m_kHolyCityCoord.m_value) return city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b61230
void Religion::SetHolyCity(GameCore::City::Religion* city, Simulation::Religion::FoundingEffects& effects) {
    if (!city) return;
    m_kHolyCityCoord.m_value = city->parent->location;
    effects.ReportHolyCity(*city);
}

// Linux XP2 RVA 0x2b61200
void Religion::SetGreatPersonFounder(Simulation::Religion::Id individual) {
    m_eGreatPersonFounder.m_value = individual;
}

// Linux XP2 RVA 0x217a5a0
Simulation::Religion::Id Religion::GetNumBeliefsEarned() const {
    return m_iNumBeliefsEarned.m_value;
}

// Linux XP2 RVA 0x2b610d0
void Religion::ChangeNumBeliefsEarned(Simulation::Religion::Id delta, const GameCore::Game::Religion& game,
                                            Simulation::Religion::FoundingEffects& effects) {
    auto& earned = m_iNumBeliefsEarned.m_value;
    earned = Simulation::Religion::Id(Simulation::Religion::Hash(earned) + Simulation::Religion::Hash(delta));
    const auto* row = game.GetReligionCreatedByPlayer(id);
    if (row && row->GetNumBeliefs() > earned) {
        earned = row->GetNumBeliefs();
    } else {
        for (Simulation::Religion::Id i = 0; i < delta; ++i) effects.BeliefEarned(id);
    }
    effects.ReportBeliefsEarned(id);
    CheckNotifications(game, effects);
}

} // namespace GameCore::Player

namespace GameCore::Game {

// Linux XP2 RVA 0x2a16650
void Religion::FoundReligion(const GameCore::Player::Religion& player, Simulation::Religion::Hash value, const char* name,
                                 Simulation::Religion::Id turn, Simulation::Religion::FoundingEffects& handlers) {
    const auto type = Simulation::ReligiousUnits::ReligionDefinitions{religion_hashes}.GetIndex(value);
    const auto id = player.id;
    if (id == Simulation::Religion::none || type == Simulation::Religion::none || player.HasCreatedReligion(*this)) return;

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
void Religion::AddBelief(Simulation::Religion::Id player, Simulation::Religion::Hash value, Simulation::Religion::FoundingEffects& handlers) {
    const auto belief = beliefs.GetIndex(value);
    if (belief == Simulation::Religion::none) return;
    auto* row = EditReligionCreatedByPlayer(player);
    if (!row || row->HasBelief(belief, beliefs)) return;

    const auto type = row->type;
    row->beliefs.push_back(BeliefTypes{belief});
    belief_added.Emit(player, type, belief);
    handlers.BeliefAdded(player, type, belief);
    handlers.ReportBelief(player, belief);
    UpdateCitiesInReligion(type);
    handlers.FoundedReligionAIEvent(player);
}

// Linux XP2 RVA 0x2a16b20
void Religion::UpdateCitiesInReligion(Simulation::Religion::Id type) const {
    for (const auto* city : alive_cities) effects.ReportReligion(*city, type);
}

} // namespace GameCore::Game

namespace Simulation::Religion {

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

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a16ed0
bool Religion::HasBeliefEachType(Simulation::Religion::Id, const GameCore::Player::Religion& player) const {
    const auto classes = Simulation::Religion::hasRepository()
        ? Simulation::Religion::Id(GameCore::Definitions::GetBeliefClassDefinitions().GetCount()) : beliefs.class_count;
    return Simulation::Religion::Id(Simulation::Religion::Hash(player.GetNumBeliefsEarned()) + 1) >= classes;
}

// Linux XP2 RVA 0x2a16f10
bool Religion::IsInSomeReligion(Simulation::Religion::Id belief) const {
    for (const auto& row : GetReligions()) {
        if (std::ranges::find(row.beliefs, BeliefTypes{belief}) != row.beliefs.end()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a16fa0
bool Religion::IsNewTypeForReligion(Simulation::Religion::Id belief, Simulation::Religion::Id type) const {
    const auto hash = Simulation::Religion::classHash(beliefs, belief);
    return hash && !HasBeliefOfClass(*hash, type);
}

// Linux XP2 RVA 0x2a16fe0
bool Religion::HasBeliefOfClass(Simulation::Religion::Hash class_hash, Simulation::Religion::Id type) const {
    for (const auto& row : GetReligions()) {
        if (row.type != type) continue;
        for (const auto belief : row.beliefs) {
            if (Simulation::Religion::classHash(beliefs, int(belief)) == class_hash)
                return true;
        }
    }
    return false;
}

} // namespace GameCore::Game

namespace Simulation::ReligiousUnits {

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9e880
FoundReligion::FoundReligion(Simulation::ReligiousUnits::FoundingRules& rules, std::vector<Simulation::ReligiousUnits::FoundingFailure>* failures)
    : BaseHandler(GetOperationHash()), rules(rules), failures(failures) {}

// Linux XP2 RVA 0x2d9eff0
Simulation::ReligiousUnits::Hash FoundReligion::GetOperationHash() {
    return 0xc72fe8fb;
}

// Linux XP2 RVA 0x2d9e850
Simulation::ReligiousUnits::Id FoundReligion::GetOperationType(const Simulation::SkipTurn::Context& context) {
    for (const auto& [id, handler] : context.handlers) {
        if (handler && handler->hash == GetOperationHash()) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x2d9efd0
Simulation::SkipTurn::Request FoundReligion::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return {{GetOperationType(context)}};
}

GameCore::Unit::Instance& FoundReligion::Actor(const Manager& manager) const {
    auto& roster = rules.world.grants.players.at(manager.context.owner);
    auto& actor = roster.units.at(manager.context.unit_id);
    if (&actor.operations != &manager.operations || &roster.movement.units.at(actor.id) != &manager.unit)
        throw std::invalid_argument("Found Religion requires the live unit and operation queue");
    return actor;
}

// Linux XP2 RVA 0x2d9eab0
GameCore::City::Instance* FoundReligion::GetEligibleHolyCity(const GameCore::Unit::Instance* unit,
                                                        const GameCore::Map::IInstance::Plot* plot) const {
    return unit ? GetEligibleHolyCity(unit->owner, plot) : nullptr;
}

// Linux XP2 RVA 0x2d9ee10
GameCore::City::Instance* FoundReligion::GetEligibleHolyCity(Simulation::ReligiousUnits::Id player, const GameCore::Map::IInstance::Plot* plot) const {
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
            if (state.complete && !state.pillaged && Simulation::ReligiousUnits::Hash(state.type) < city.view.districts.size() &&
                city.view.districts[state.type].allows_holy_city)
                return &city;
            break;
        }
    }

    for (Simulation::ReligiousUnits::Id i = 0; Simulation::ReligiousUnits::Hash(i) < city.view.buildings.size(); ++i) {
        if (city.buildings.GetBuildingLocation(i) == plot->index && !city.buildings.IsPillaged(i) &&
            city.view.buildings[i].allows_holy_city)
            return &city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d9e8b0
bool FoundReligion::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                             std::optional<Simulation::PlotCoord> location, bool visible_only) const {
    if (manager.operations.IsDelayedDeath() || !manager.unit.formation || !manager.unit.CanMove())
        return false;
    const auto& unit = Actor(manager);
    const auto& grants = rules.world.grants;
    if (Simulation::ReligiousUnits::Hash(unit.type) >= grants.types.size() || Simulation::ReligiousUnits::Hash(unit.type) >= rules.can_found.size() ||
        !rules.can_found[unit.type]) return false;
    const auto count = manager.FormationFriendlyCount();
    if (count > manager.context.plot_unit_limit) return false;
    if (visible_only) return true;

    bool allowed = true;
    const auto reject = [&](Simulation::ReligiousUnits::FoundingFailure failure) {
        if (failures) failures->push_back(failure);
        allowed = false;
    };
    if (!grants.faith.players.at(unit.owner).HasCreatedPantheon()) reject(Simulation::ReligiousUnits::FoundingFailure::no_pantheon);
    const auto& game = rules.world.religions;
    if (grants.players.at(unit.owner).religion.HasCreatedReligion(game))
        reject(Simulation::ReligiousUnits::FoundingFailure::already_founded);
    if (!GetEligibleHolyCity(&unit, location ? game.map.GetPlot(*location) : nullptr))
        reject(Simulation::ReligiousUnits::FoundingFailure::no_holy_city);
    return allowed;
}

// Linux XP2 RVA 0x2d9ead0
void FoundReligion::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& actor = Actor(manager);
    auto& world = rules.world;
    auto& effects = rules.effects;
    auto& player = world.grants.players.at(actor.owner).religion;
    if (rules.observer_can_see_player)
        manager.Send({Simulation::SkipTurn::EventType(0xb6b48d9c), 0, manager.operations.location.x,
                      manager.operations.location.y});
    manager.Send({Simulation::SkipTurn::EventType::started, hash, 0});
    Simulation::ReligiousUnits::Id individual = Simulation::Religion::none;
    if (actor.IsGreatPerson()) {
        individual = int(actor.GetGreatPerson().GetIndividual());
        manager.Send({Simulation::SkipTurn::EventType(0x0379681d), 0, int(actor.GetGreatPerson().GetClass()), individual});
    }
    const auto* plot = manager.context.has_plot ?
        world.religions.map.GetPlot(manager.operations.location) : nullptr;
    auto* city = GetEligibleHolyCity(&actor, plot);
    player.SetHolyCity(city ? &city->faith : nullptr, effects);
    if (rules.visible_to_local_player) manager.Send({Simulation::SkipTurn::EventType(0x981a9186), 0xa4daffb5});
    manager.Send({Simulation::SkipTurn::EventType(0xc1300ee7), 0, 0});
    effects.FounderActivated(actor, individual);
    world.DelayedDestroy(&actor);
    manager.Send({Simulation::SkipTurn::EventType(0x45b4e4f8), 0, 0});
    player.SetGreatPersonFounder(individual);
    effects.FounderChosen(player.id);
    player.ChangeNumBeliefsEarned(rules.initial_beliefs, world.religions, effects);
    data.action = true;
}

// Linux XP2 RVA 0x2d9f010
FoundReligion::~FoundReligion() = default;

} // namespace GameCore::Unit::Operations
