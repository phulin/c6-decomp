#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/City/Religion.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Statistics.hpp"
#include "Simulation/Religion/Types.hpp"
#include "Simulation/Religion/Signals.hpp"
#include "Simulation/Religion/Store.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"

#include <algorithm>
#include <limits>
#include <map>
#include <stdexcept>


namespace Simulation::Religion {
namespace {
using I32 = std::int32_t;
using I64 = std::int64_t;

I32 add(I32 a, I32 b) { return I32(I64{a} + b); }

I32 subtract(I32 a, I32 b) { return I32(I64{a} - b); }

Q8 whole(I32 n) { return Q8(I64{n} * 256); }
}
}



namespace GameCore::Game {

// Linux XP2 RVA 0x2a16cc0
void Religion::AddBuilding(Simulation::Religion::Id type, Simulation::Religion::Id building) {
    if (auto* data = EditReligion(type)) data->enabled_buildings.push_back(BuildingTypes{building});
}

// Linux XP2 RVA 0x2a16d60
void Religion::AddUnit(Simulation::Religion::Id type, Simulation::Religion::Id unit) {
    if (auto* data = EditReligion(type)) data->enabled_units.push_back(UnitTypes{unit});
}

// Linux XP2 RVA 0x2a17290
bool Religion::IsUnitEnabledByThisReligion(Simulation::Religion::Id type, Simulation::Religion::Id unit) const {
    for (const auto& row : GetReligions()) {
        if (row.type == type && std::ranges::find(row.enabled_units, UnitTypes{unit}) != row.enabled_units.end())
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a16d90
const ReligionData* Religion::GetReligion(Simulation::Religion::Id type) const {
    for (const auto& row : GetReligions()) if (row.type == type) return &row;
    return nullptr;
}

// Linux XP2 RVA 0x2a171f0
bool Religion::IsEnabledByThisReligion(Simulation::Religion::Id type, Simulation::Religion::Id building) const {
    for (const auto& row : GetReligions()) {
        if (row.type == type &&
            std::ranges::find(row.enabled_buildings, BuildingTypes{building}) != row.enabled_buildings.end()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a16e00
const ReligionData* Religion::GetReligionCreatedByPlayer(Simulation::Religion::Id player) const {
    for (const auto& row : GetReligions()) if (row.founder == player) return &row;
    return nullptr;
}

} // namespace GameCore::Game



namespace GameCore::Game {

Religion::Religion(const GameCore::Map::IInstance& map, Simulation::Religion::Effects& effects,
                   Simulation::Religion::Rules rules, Simulation::Religion::ReligionStore rows,
                   std::span<GameCore::City::Religion* const> alive, std::span<GameCore::City::Religion* const> ever)
    : map(map), effects(effects), rules(rules), religions(std::move(rows)), alive_cities(alive), ever_alive_cities(ever) {}

// Linux XP2 RVA 0x2a15d60
Religion::Religion(const GameCore::Map::IInstance& map, Simulation::Religion::Effects& effects,
                   Simulation::World::Religion& selector)
    : map(map), effects(effects), minimum_faith_next_pantheon(std::numeric_limits<Simulation::Religion::Id>::max()),
      world(&selector), archive_id(GameCore::Player::ComponentID{GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_RELIGION}.GetBits()) {
    selector.pantheon_player = Simulation::Religion::none;
}

// Linux XP2 RVA 0x2a15f30
// Linux XP2 RVA 0x2a15f80
Religion::~Religion() = default;

// Linux XP2 RVA 0x2a15c30
const Religion* Religion::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Religion*>(game.GetComponentByIndex(game.religion_index));
}

// Linux XP2 RVA 0x2a15c50
Religion* Religion::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Religion*>(game.EditComponentByIndex(game.religion_index));
}

// Linux XP2 RVA 0x2a15c70
void Religion::RegisterComponent(Simulation::Components::Game& game, const char* name,
                                GameCore::Game::CreateComponentFunc factory) {
    game.religion_index = game.RegisterComponent(name, std::move(factory));
    game.religion_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2a15cf0
std::unique_ptr<Religion> Religion::CreateComponent(const GameCore::Map::IInstance& map, Simulation::Religion::Effects& effects,
        Simulation::World::Religion& selector) {
    return std::make_unique<Religion>(map, effects, selector);
}

// Linux XP2 RVA 0x2a15fa0
void Religion::Initialize(GameCore::Game::IInstance* game) {
    parent = game;
    Reset();
}

// Linux XP2 RVA 0x2a160c0
void Religion::DoTurn() {
    const auto& game = static_cast<Simulation::Components::Game*>(parent)->state->game;
    world->DoTurn(game.GetAliveMajors());
}

void Religion::Initialize(Simulation::World::Religion& selector) {
    world = &selector;
    Reset();
    // The remaining calls register and enable the religion CSV log.
}

// Linux XP2 RVA 0x2a15ff0
void Religion::Reset() {
    if (!world) throw std::logic_error("unbound world religion");
    religions = {};
    minimum_faith_next_pantheon = Simulation::AdjustWholeForGameSpeed(
        Simulation::Economic{rules.speed_percent}, rules.pantheon_min_faith);
    world->pantheon_player = Simulation::Religion::none;
}

// Linux XP2 RVA 0x2a16060
void Religion::Uninitialize() {
    if (!world) throw std::logic_error("unbound world religion");
    religions = {};
    world->pantheon_player = Simulation::Religion::none;
    minimum_faith_next_pantheon = std::numeric_limits<Simulation::Religion::Id>::max();
}

// Linux XP2 RVA 0x2a16480
bool Religion::IsInSomePantheon(Simulation::Religion::Id belief, const Simulation::World::Religion& world) const {
    for (const auto player : ever_alive_players) {
        const auto current = world.players.at(player).GetPantheon();
        if (current == belief && current != Simulation::Religion::none) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a164f0
void Religion::UpdatePlayerCities(Simulation::Religion::Id player) const {
    for (const auto* city : ever_alive_cities) {
        if (city->parent->owner.id == player) effects.ReportReligion(*city, 0);
    }
}

// Linux XP2 RVA 0x2a16230
void Religion::FoundPantheon(GameCore::Player::Religion& player, std::uint32_t index_or_hash,
                                Simulation::World::Religion& world, Simulation::Religion::PantheonEffects& handlers) const {
    const auto belief = beliefs.GetIndex(index_or_hash);
    const auto id = player.id;
    if (id == Simulation::Religion::none || belief == Simulation::Religion::none || IsInSomePantheon(belief, world) ||
        world.players.at(id).GetPantheon() != Simulation::Religion::none) return;

    player.SetPantheon(belief, world);
    handlers.BeliefAdded(id, 0, belief);
    player.ChangeFaithBalance(Simulation::Religion::whole(Simulation::Religion::subtract(0, GetMinimumFaithNextPantheon())), world, handlers);
    for (auto* city : ever_alive_cities) {
        if (city->parent->owner.id != id) continue;
        // XP2 +0x420. Detached religion views have no live city to dispatch.
        if (auto* live = city->parent->city.growth.parent; live && &live->faith == city && live->districts.world)
            live->districts.world->grants.game.GetSignals().city_changes_pantheon.Emit(
                live, Simulation::Religion::none, belief);
        handlers.CityPantheonChanged(*city, Simulation::Religion::none, belief);
    }
    handlers.ReportPantheon(id, belief);
    pantheon_founded.Emit(id, belief);
    handlers.PantheonFounded(id, belief);
    UpdatePlayerCities(id);
}

// Linux XP2 RVA 0x2767400
Simulation::Religion::I32 Religion::GetMinimumFaithNextPantheon() const {
    return minimum_faith_next_pantheon;
}

// Linux XP2 RVA 0x2a17330
void Religion::UpdateNextReligionForCities() const {
    for (auto* city : alive_cities) city->RecomputeNextReligion(*this);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2a173f0
void Religion::MarkNearbyCitiesDirty(Simulation::PlotCoord location) const {
    const auto distance = Simulation::Religion::add(rules.adjacent_distance, rules.adjacent_distance);
    for (auto* city : alive_cities) {
        if (map.GetPlotDistance(map.GetPlotIndex(location),
                                map.GetPlotIndex(city->parent->location)) < distance) {
            city->SetNextReligionDirty();
        }
    }
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2a16e70
bool Religion::HasBeenFounded(GameCore::ReligionTypes eReligion) const {
    for (const auto& row : GetReligions())
        if (row.type == Simulation::Religion::Id(eReligion)) return true;
    return false;
}

// Linux XP2 RVA 0x2a170a0
bool Religion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    const auto& classes = GameCore::Definitions::GetBeliefClassDefinitions();
    const auto* belief = GameCore::Definitions::GetBeliefDefinitions().At(std::uint32_t(eBelief));
    if (!belief) return false;
    const auto count = GetNumBeliefsOfClass(belief->GetBeliefClassTypeHash(), eReligion);
    const auto index = belief->GetBeliefClassTypeReference()->GetCollectionIndex();
    return count >= classes.At(index)->GetMaxInReligion();
}

// Linux XP2 RVA 0x2a17120
int Religion::GetNumBeliefsOfClass(unsigned int uiClassHash, GameCore::ReligionTypes eReligion) const {
    const auto& definitions = GameCore::Definitions::GetBeliefDefinitions();
    int count = 0;
    for (const auto& row : GetReligions()) {
        if (row.type != Simulation::Religion::Id(eReligion)) continue;
        for (const auto index : row.beliefs) {
            const auto* belief = definitions.At(std::uint32_t(index));
            if (belief && belief->GetBeliefClassTypeHash() == uiClassHash) ++count;
        }
    }
    return count;
}

} // namespace GameCore::Game
