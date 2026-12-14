#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/Culture/TourismSort.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Player/Operations/ClanActions.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace Simulation::Components {

// Linux XP2 RVA 0x295ecb0
const GameCore::Game::Archaeology* GameArchaeologyComponent::Get(const Game& game) {
    const auto* slot = dynamic_cast<const GameArchaeologyComponent*>(game.GetComponentByIndex(game.archaeology_index));
    return slot ? &slot->world : nullptr;
}

// Linux XP2 RVA 0x295ecd0
GameCore::Game::Archaeology* GameArchaeologyComponent::Edit(Game& game) {
    auto* slot = dynamic_cast<GameArchaeologyComponent*>(game.EditComponentByIndex(game.archaeology_index));
    return slot ? &slot->world : nullptr;
}

// Linux XP2 RVA 0x295ecf0
void GameArchaeologyComponent::RegisterComponent(Game& game, const char* name, Factory factory) {
    game.archaeology_index = game.RegisterComponent(name, std::move(factory));
    game.archaeology_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x295ed70
std::unique_ptr<GameArchaeologyComponent> GameArchaeologyComponent::CreateComponent(GameCore::Game::Archaeology& world) {
    return std::make_unique<GameArchaeologyComponent>(world);
}

} // namespace Simulation::Components

// Linux XP2 RVA 0x203b760
const GameCore::Unit::Archaeology& GameCore::Unit::Instance::GetArchaeology() const {
    return archaeology;
}

namespace Simulation::Archaeology {
namespace {

Id site_resource(const GameCore::Game::Archaeology& world, bool sea) {
    const auto& defs = world.harvest.build.yields.defs.resources;
    const auto hash = GameCore::Utilities::MakeHash(sea ? "RESOURCE_SHIPWRECK" : "RESOURCE_ANTIQUITY_SITE");
    const auto it = std::ranges::find(defs, hash, &GameCore::Definition::Resource::hash);
    return it == defs.end() ? -1 : Id(it - defs.begin());
}

} // namespace
} // namespace Simulation::Archaeology

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c12010
Archaeology::Archaeology() : Archaeology(UINT32_MAX, UINT32_MAX, -1, -1, -1, false) {}

// Linux XP2 RVA 0x2c39e90
Archaeology& Archaeology::operator=(Archaeology&& rhs) noexcept {
    unit = rhs.unit;
    home_city = rhs.home_city;
    home_building = rhs.home_building;
    artifact = rhs.artifact;
    work = rhs.work;
    choosing = rhs.choosing;
    can_extract_sea = rhs.can_extract_sea;
    unsubscribe_home = std::move(rhs.unsubscribe_home);
    rhs.unsubscribe_home = {};
    return *this;
}

void Archaeology::SubscribeHome(Manager& manager, const Instance& parent) {
    if (unsubscribe_home) std::exchange(unsubscribe_home, {})();
    auto& signal = manager.world.grants.game.GetSignals().building_destroyed;
    unsubscribe_home = signal.Subscribe(
        [&manager, owner = parent.owner, id = parent.id](GameCore::City::Instance* city, Simulation::PlayerOperations::Id building, Simulation::PlayerOperations::Id plot, bool flag) {
            if (auto* live = manager.EditUnit({owner, id}); live && live->id == id)
                live->archaeology.OnHomeCityDestroyed(manager, live, city, building, plot, flag);
        });
}

// Linux XP2 RVA 0x2c120f0
void Archaeology::OnHomeCityDestroyed(Manager& manager, Instance* parent,
                                      const GameCore::City::Instance* city, Simulation::PlayerOperations::Id building, Simulation::PlayerOperations::Id, bool) {
    if (!city || !parent || parent->id != unit || city->key.owner != parent->owner ||
        city->key.id != home_city || building != home_building) return;
    manager.DestroyUnit(parent, true);
}

// Linux XP2 RVA 0x2c12090
void Archaeology::Initialize(Simulation::PlayerOperations::Hash unit_id) {
    unit = unit_id;
    Reset();
}

// Linux XP2 RVA 0x2c120d0
void Archaeology::Reset() {
    home_city = UINT32_MAX;
    home_building = artifact = work = -1;
    choosing = can_extract_sea = false;
    if (unsubscribe_home) std::exchange(unsubscribe_home, {})();
}

// Linux XP2 RVA 0x203b770
Simulation::PlayerOperations::Hash Archaeology::GetHomeCityID() const { return home_city; }

// Linux XP2 RVA 0x26b2320
Simulation::PlayerOperations::Id Archaeology::GetHomeBuilding() const { return home_building; }

// Linux XP2 RVA 0x2d9dc90
Simulation::PlayerOperations::Id Archaeology::GetArtifactIndex() const { return artifact; }

// Linux XP2 RVA 0x265b2d0
Simulation::PlayerOperations::Id Archaeology::GetGreatWorkIndex() const { return work; }

// Linux XP2 RVA 0x26b22f0
bool Archaeology::IsChoosingArtifact() const { return choosing; }

// Linux XP2 RVA 0x203b7a0
bool Archaeology::IsCanExtractSeaArtifacts() const { return can_extract_sea; }

// Linux XP2 RVA 0x297aba0
void Archaeology::SetArtifactIndex(Simulation::PlayerOperations::Id value) { artifact = value; }

// Linux XP2 RVA 0x297abb0
void Archaeology::SetGreatWorkIndex(Simulation::PlayerOperations::Id value) { work = value; }

// Linux XP2 RVA 0x2b59770
void Archaeology::SetChoosingArtifact(bool value) { choosing = value; }

// Linux XP2 RVA 0x24228c0
void Archaeology::SetCanExtractSeaArtifacts(bool value) { can_extract_sea = value; }

// Linux XP2 RVA 0x2c12390
bool Archaeology::GetExtractArtifact(const GameCore::Game::Archaeology& world, const Instance* parent,
                                     const GameCore::Map::IInstance::Plot* plot) const {
    if (!plot || !parent || parent->id != unit) return false;
    const auto& build = world.harvest.build;
    const auto& grants = build.game.grants;
    if (!grants.IsValidLocation(*parent, plot->location, 0, nullptr, INT32_MAX)) return false;
    const auto* type = parent->GetDefinition(grants);
    if (!type || !type->archaeologist) return false;
    const Simulation::PlayerOperations::Id resource = build.yields.plots.at(plot->index).resource;
    return resource >= 0 && (resource == Simulation::Archaeology::site_resource(world, false) ||
           (resource == Simulation::Archaeology::site_resource(world, true) && parent->GetArchaeology().IsCanExtractSeaArtifacts()));
}

// Linux XP2 RVA 0x2c121d0
void Archaeology::GetActivationPlots(const GameCore::Game::Archaeology& world, const Instance& parent,
                                     std::vector<Simulation::CultureOperations::ActivationPlot>& out, Simulation::PlayerOperations::Id range) const {
    out.clear();
    const auto& map = world.harvest.build.yields.map;
    const auto& sight = world.harvest.visibility.GetVisibility(parent.owner);
    const auto visit = [&](const GameCore::Map::IInstance::Plot* plot) {
        if (plot && sight.IsRevealed(plot->location) && GetExtractArtifact(world, &parent, plot))
            out.emplace_back(plot->index);
    };
    if (range == -1) {
        for (Simulation::PlayerOperations::Id i = 0; i < Simulation::PlayerOperations::Id(map.GetPlotCount()); ++i) visit(map.GetPlot(i));
    } else {
        const auto* center = map.GetPlot(parent.operations.location);
        if (!center) throw std::logic_error("local artifact search requires a placed unit");
        map.IterateNeighbors(center, Simulation::PlayerOperations::Hash(range), visit);
    }
}

} // namespace GameCore::Unit

namespace Simulation::Archaeology {
namespace {

GameCore::Unit::Instance& actor(GameCore::Game::Archaeology& world, const GameCore::Unit::Operations::Manager& manager) {
    auto& player = world.harvest.build.game.grants.players.at(manager.context.owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("archaeology requires the live unit and queue");
    return unit;
}

const Plot& location(GameCore::Game::Archaeology& world, const GameCore::Unit::Instance& unit) {
    const auto* plot = world.harvest.build.yields.map.GetPlot(unit.operations.location);
    if (!plot) throw std::invalid_argument("extraction requires a placed unit");
    return *plot;
}

std::span<const GameCore::Game::History::Moment> site_history(const GameCore::Game::Archaeology& world) {
    const auto* game = world.harvest.build.game.grants.game.components;
    const auto* manager = game ? GameCore::Game::History::Manager::Get(*game) : world.live_history;
    return manager ? std::span(manager->GetMomentList()) : world.history;
}

Id artifact_type(Hash moment) {
    switch (moment) {
    case 0x9c51164c: return 1;
    case 0xcc33031a:
    case 0xe1a9060b: return 2;
    case 0xba979044: return 3;
    case 0x4f0a785e: return 4;
    default: return 0;
    }
}

} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23576a0
bool AdjustUnitExtractSeaArtifacts::Initialize(std::optional<bool> argument) {
    extract = argument.value_or(false);
    return true;
}

// Linux XP2 RVA 0x2357700
bool AdjustUnitExtractSeaArtifacts::Apply(Simulation::Archaeology::Unit& unit) const {
    unit.SetCanExtractSeaArtifacts(extract);
    return true;
}

// Linux XP2 RVA 0x2357720
bool AdjustUnitExtractSeaArtifacts::Remove(Simulation::Archaeology::Unit& unit) const {
    unit.SetCanExtractSeaArtifacts(!extract);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::Archaeology {

// Linux XP2 RVA 0x2961340
Site::Site(Id index, Id value, Id source) : plot(index), priority(value), moment(source) {}

}

namespace GameCore::Game {

// Linux XP2 RVA 0x295ebd0
ArchaeologicalRecord::ArchaeologicalRecord() : ArchaeologicalRecord(0, Simulation::PlotCoord::Default(), -1, -1, -1, -1) {}

// Linux XP2 RVA 0x2961040
ArchaeologicalRecord::ArchaeologicalRecord(const ArchaeologicalRecord&) = default;

// Linux XP2 RVA 0x2962670
ArchaeologicalRecord::ArchaeologicalRecord(ArchaeologicalRecord&&) noexcept = default;

// Linux XP2 RVA 0x295ebf0
ArchaeologicalRecord::ArchaeologicalRecord(Simulation::Archaeology::Id type, Simulation::PlotCoord plot, Simulation::Archaeology::Id player1, Simulation::Archaeology::Id era1, Simulation::Archaeology::Id player2, Simulation::Archaeology::Id era2)
    : type(type), location(plot), first_player(player1), first_era(era1),
      second_player(player2), second_era(era2) {}

// Linux XP2 RVA 0x295ede0
Archaeology::Archaeology(Simulation::Harvest::World& harvest, Simulation::Relics::Culture& culture, Simulation::Archaeology::Id artifact_object)
    : harvest(harvest), culture(culture), artifact_object(artifact_object) {}

// Linux XP2 RVA 0x295ef90
void Archaeology::Initialize() { Reset(); }

// Linux XP2 RVA 0x295f000
void Archaeology::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x295f010
void Archaeology::DoTurn() {}

// Linux XP2 RVA 0x295efa0
void Archaeology::Reset() {
    records.clear();
    land_generated = sea_generated = false;
}

// Linux XP2 RVA 0x295f770
void Archaeology::WriteRecord(Simulation::Archaeology::Id type, Simulation::PlotCoord plot, Simulation::Archaeology::Id player, Simulation::Archaeology::Id era) {
    WriteRecord(type, plot, player, era, -1, -1);
}

// Linux XP2 RVA 0x295f680
bool Archaeology::CreateCustomAntiquitySite(Simulation::Archaeology::Id type, Simulation::Archaeology::Id player, Simulation::PlotCoord where) {
    if (!type || player == -1) return false;
    auto& build = harvest.build;
    const auto* plot = build.yields.map.GetPlot(where);
    if (!plot) return false;
    const Simulation::Archaeology::Id resource = Simulation::Archaeology::site_resource(*this, build.yields.plots.at(plot->index).IsWater(build.yields.defs));
    if (resource == -1) return false;
    WriteRecord(type, where, player, build.game.grants.game.players.at(player).era);
    harvest.SetResourceType(*plot, resource, 1);
    return true;
}

// Linux XP2 RVA 0x295fc90
bool Archaeology::CanHaveAntiquitySite(Simulation::Archaeology::Id index, bool land, bool sea) const {
    const auto& yields = harvest.build.yields;
    const auto& tile = yields.plots.at(index);
    if (tile.resource != -1 || tile.GetImprovementType() != -1 ||
        tile.GetDistrictType() != -1 || tile.impassable) return false;
    if (land && tile.IsWater(yields.defs)) return false;
    if (sea) {
        if (!tile.IsWater(yields.defs)) return false;
        if (!landmasses || &landmasses->builder != &harvest.build)
            throw std::logic_error("shipwreck generation requires the live lake query");
        if (landmasses->IsLake(*yields.map.GetPlot(index))) return false;
    }
    return !tile.IsNaturalWonder(yields.defs);
}

// Linux XP2 RVA 0x295fd40
Simulation::Archaeology::Id Archaeology::GetAntiquitySitePriority(Simulation::Archaeology::Id index) const {
    const auto& build = harvest.build;
    const auto& tile = build.yields.plots.at(index);
    if (tile.terrain == -1) return 0;
    Simulation::Archaeology::Hash score = Simulation::Archaeology::Hash(terrain_priority.at(tile.terrain));
    if (tile.feature != -1) score += Simulation::Archaeology::Hash(feature_priority.at(tile.feature));
    score += Simulation::Archaeology::Hash(index % 10);
    if (!routes.empty() && routes.size() != build.yields.plots.size())
        throw std::invalid_argument("archaeology route layer size");
    if (routes.empty() || routes[index].GetRouteType() == -1) score *= 2;
    if (tile.owner == -1) score *= 3;
    else if (build.game.grants.game.IsMajor(tile.owner)) score *= 2;
    if (!Simulation::Initialization::GetUnitCount(build.game.grants, *build.yields.map.GetPlot(index))) score *= 2;
    return Simulation::Archaeology::Id(score);
}

// Linux XP2 RVA 0x295fe70
bool Archaeology::HavePlot(Simulation::Archaeology::Id plot) const { return candidates.contains(plot); }

// Linux XP2 RVA 0x29604f0
bool Archaeology::HaveAdjacentPlot(Simulation::Archaeology::Id plot) const {
    const auto& map = harvest.build.yields.map;
    const auto where = map.GetPlotXY(plot);
    for (Simulation::Archaeology::Id direction = 0; direction < 6; ++direction) {
        const auto* other = map.GetAdjacentPlot(where, direction);
        if (other && HavePlot(other->index)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x295fe40
bool Archaeology::ClearWithinOneHex(Simulation::Archaeology::Id plot) const { return !HavePlot(plot) && !HaveAdjacentPlot(plot); }

// Linux XP2 RVA 0x295fed0
void Archaeology::TrackPlayerUsage(std::span<const Simulation::Archaeology::Site> sites, Simulation::Archaeology::Id count) {
    const auto history = Simulation::Archaeology::site_history(*this);
    usage.assign(64, 0);
    for (const auto& site : sites) {
        if (site.moment >= 0) {
            if (Simulation::Archaeology::Hash(site.moment) >= history.size()) throw std::out_of_range("missing site moment");
            const auto& moment = history[site.moment];
            if (Simulation::Archaeology::Id player = moment.GetActingPlayerID(); player != -1) ++usage.at(player);
            if (Simulation::Archaeology::Id player = moment.GetExtraData(0xa6fe45c4); player != -1) ++usage.at(player);
        }
        if (count <= 1) break;
        --count;
    }
}

// Linux XP2 RVA 0x29614a0
Simulation::Archaeology::Id Archaeology::GetPlayerCount(Simulation::Archaeology::Id player) const { return usage.at(player); }

// Linux XP2 RVA 0x2960280
Simulation::Archaeology::Id Archaeology::GetBestFakePlayer(Simulation::Archaeology::Id plot, Simulation::Archaeology::Id except) const {
    const auto& map = harvest.build.yields.map;
    const auto& game = harvest.build.game.grants.game;
    Simulation::Archaeology::Id best = -1, minimum = INT32_MAX;
    for (Simulation::Archaeology::Id id : game.lists.ever_alive) {
        if (id == except) continue;
        const auto start = game.players.at(id).GetStartingValues().GetLocation();
        const Simulation::Archaeology::Id distance = map.GetPlotDistance(map.GetPlotXY(plot), start);
        const Simulation::Archaeology::Id score = Simulation::Archaeology::Id(Simulation::Archaeology::Hash(distance) + Simulation::Archaeology::Hash(GetPlayerCount(id)) * 2);
        if (score < minimum) {
            minimum = score;
            best = id;
        }
    }
    return best;
}

// Linux XP2 RVA 0x2960390
Simulation::Archaeology::Id Archaeology::GetRandomEra(Simulation::Archaeology::Id era) const {
    auto& game = harvest.build.game.grants.game;
    const Simulation::Archaeology::Id chronology = game.config.eras.at(era).chronology;
    std::vector<Simulation::Archaeology::Id> choices;
    for (Simulation::Archaeology::Id i = 0; i < chronology; ++i)
        for (Simulation::Archaeology::Id j = i - 1; j < chronology; ++j) choices.push_back(i);
    return Simulation::Archaeology::ChooseAtRandom(choices, game.gameplay);
}

// Linux XP2 RVA 0x295ffd0
void Archaeology::RecordSite(const Simulation::Archaeology::Site& site, Simulation::Archaeology::Id land_resource, Simulation::Archaeology::Id sea_resource) {
    const auto history = Simulation::Archaeology::site_history(*this);
    const auto& build = harvest.build;
    const auto* plot = build.yields.map.GetPlot(site.plot);
    Simulation::Archaeology::Id type, first, second, era1, era2;
    if (!plot) throw std::out_of_range("missing site plot");
    if (site.moment >= 0) {
        if (Simulation::Archaeology::Hash(site.moment) >= history.size()) throw std::out_of_range("missing site moment");
        const auto& moment = history[site.moment];
        type = Simulation::Archaeology::artifact_type(moment.GetType());
        first = moment.GetActingPlayerID();
        era1 = moment.GetExtraData(0x4de4292b);
        second = moment.GetExtraData(0xa6fe45c4);
        era2 = moment.GetExtraData(0x569de29b);
    } else {
        type = build.yields.plots.at(site.plot).IsWater(build.yields.defs) ? 4 : 3;
        first = GetBestFakePlayer(site.plot, -1);
        era1 = era2 = GetRandomEra(build.game.grants.game.players.at(first).era);
        second = GetBestFakePlayer(site.plot, first);
        ++usage.at(first);
        ++usage.at(second);
    }
    const Simulation::Archaeology::Id resource = type == 4 ? sea_resource : land_resource;
    if (resource != -1) {
        WriteRecord(type, plot->location, first, std::min(era1, max_era), second, std::min(era2, max_era));
        harvest.SetResourceType(*plot, resource, 1);
    }
}

} // namespace GameCore::Game

namespace Simulation::Archaeology {

// Linux XP2 RVA 0x2960aa0
bool Site::HigherPriority(const Site& first, const Site& second) {
    return first.priority > second.priority;
}

}

namespace GameCore::Game {

// Linux XP2 RVA 0x295f060
void Archaeology::GenerateAntiquitySites(bool sea, Simulation::Archaeology::Id count) {
    const auto history = Simulation::Archaeology::site_history(*this);
    const Simulation::Archaeology::Id land_resource = Simulation::Archaeology::site_resource(*this, false);
    const Simulation::Archaeology::Id sea_resource = Simulation::Archaeology::site_resource(*this, true);
    auto& generated = sea ? sea_generated : land_generated;
    if (generated) return;
    generated = true;
    if ((sea ? sea_resource : land_resource) == -1) return;

    candidates.clear();
    const auto& map = harvest.build.yields.map;
    const auto consider = [&](Simulation::Archaeology::Id plot, Simulation::Archaeology::Id multiplier, Simulation::Archaeology::Id moment) {
        if (!CanHaveAntiquitySite(plot, !sea, sea) || !ClearWithinOneHex(plot)) return false;
        const Simulation::Archaeology::Id priority = Simulation::Archaeology::Id(Simulation::Archaeology::Hash(GetAntiquitySitePriority(plot)) * Simulation::Archaeology::Hash(multiplier));
        candidates.try_emplace(plot, plot, priority, moment);
        return true;
    };
    for (Simulation::Archaeology::Id i = 0; Simulation::Archaeology::Hash(i) < history.size(); ++i) {
        const auto& moment = history[i];
        const Simulation::Archaeology::Id type = Simulation::Archaeology::artifact_type(moment.GetType());
        if (!type || (type == 4) != sea || !moment.GetActionPlot().IsValid()) continue;
        const auto* plot = map.GetPlot(moment.GetActionPlot());
        if (!plot || consider(plot->index, 100, i)) continue;
        for (Simulation::Archaeology::Id direction = 0; direction < 6; ++direction) {
            const auto* other = map.GetAdjacentPlot(plot->location, direction);
            if (other && !HavePlot(other->index)) consider(other->index, 50, i);
        }
    }
    if (Simulation::Archaeology::Id(candidates.size()) < count)
        for (Simulation::Archaeology::Id index = 0; Simulation::Archaeology::Hash(index) < map.GetPlotCount(); ++index) consider(index, 1, -1);

    std::vector<Simulation::Archaeology::Site> sites;
    for (const auto& pair : candidates) sites.push_back(pair.second);
    Simulation::Detail::SortTourismEntries(std::span(sites), Simulation::Archaeology::Site::HigherPriority);
    TrackPlayerUsage(sites, count);
    for (const auto& site : sites) {
        RecordSite(site, land_resource, sea_resource);
        if (count <= 1) break;
        --count;
    }
}

// Linux XP2 RVA 0x295f020
void Archaeology::GenerateLandSites() {
    const Simulation::Archaeology::Hash majors = Simulation::Archaeology::Hash(harvest.build.game.grants.game.lists.ever_majors.size());
    GenerateAntiquitySites(false, Simulation::Archaeology::Id(Simulation::Archaeology::Hash(land_per_civ) * majors));
}

// Linux XP2 RVA 0x295f640
void Archaeology::GenerateNavalSites() {
    const Simulation::Archaeology::Hash majors = Simulation::Archaeology::Hash(harvest.build.game.grants.game.lists.ever_majors.size());
    GenerateAntiquitySites(true, Simulation::Archaeology::Id(Simulation::Archaeology::Hash(sea_per_civ) * majors));
}

// Linux XP2 RVA 0x2960470
void Archaeology::WriteRecord(Simulation::Archaeology::Id type, Simulation::PlotCoord plot, Simulation::Archaeology::Id player1, Simulation::Archaeology::Id era1, Simulation::Archaeology::Id player2, Simulation::Archaeology::Id era2) {
    records.emplace_back(type, plot, player1, era1, player2, era2);
}

// Linux XP2 RVA 0x295fc80
const std::vector<ArchaeologicalRecord>& Archaeology::GetArchaeologyList() const { return records; }

// Linux XP2 RVA 0x295f7d0
Simulation::Archaeology::Id Archaeology::GetObjectAtPlot(Simulation::Archaeology::Id index) const {
    const auto coord = harvest.build.yields.map.GetPlotXY(index);
    const auto it = std::ranges::find(records, coord, &ArchaeologicalRecord::location);
    return it == records.end() ? -1 : Simulation::Archaeology::Id(it - records.begin());
}

// Linux XP2 RVA 0x203b910
const std::vector<GreatWork>& Archaeology::GetGreatWorks() const { return culture.works; }

// Linux XP2 RVA 0x265b210
Simulation::Archaeology::Id Archaeology::FindGreatWork(Simulation::Archaeology::Hash value) const {
    if (work_definitions) return work_definitions->FindIndex(value);
    const auto count = culture.rules.definitions.size();
    if (value < count) return Simulation::Archaeology::Id(value);
    const auto it = work_indices.find(value);
    return it != work_indices.end() && Simulation::Archaeology::Hash(it->second) < count ? it->second : -1;
}

} // namespace GameCore::Game

namespace Simulation::Archaeology {

// Linux XP2 RVA 0x264cda0
Id ChooseAtRandom(std::span<const Id> candidates, GameCore::Random& gameplay) {
    if (candidates.empty()) throw std::invalid_argument("empty artifact candidate list");
    return GameCore::Utilities::WeightedVector<Id, 1>::ChooseAtRandom(candidates, gameplay);
}

}

namespace GameCore::Game {

// Linux XP2 RVA 0x295f870
Simulation::Archaeology::Id Archaeology::AssignArtifactType(const Simulation::Archaeology::Plot& plot) const {
    const Simulation::Archaeology::Id index = GetObjectAtPlot(plot.index);
    if (index == -1) return -1;
    if (const auto it = plot_override.find(plot.index); it != plot_override.end()) {
        const Simulation::Archaeology::Id type = FindGreatWork(it->second);
        if (type != -1) return type;
    }
    auto& game = harvest.build.game.grants.game;
    const auto& eras = game.config.eras;
    const auto chronology = [&](Simulation::Archaeology::Id era) {
        return Simulation::Archaeology::Hash(era) < eras.size() ? eras[era].chronology : Simulation::Archaeology::Id(eras.size()) - 1;
    };
    const auto& record = records[index];
    const Simulation::Archaeology::Id era = chronology(record.first_era) < chronology(record.second_era)
                 ? record.first_era : record.second_era;
    const auto& defs = culture.rules.definitions;
    const auto count = work_definitions ? work_definitions->GetCount() : Simulation::Archaeology::Hash(defs.size());
    const Simulation::Archaeology::Id object = culture.objects ? culture.objects->artifact : artifact_object;
    using GameCore::Definition::Utility;
    Utility::ObjectIds ids{.artifact = object};
    if (culture.objects) {
        const auto& o = *culture.objects;
        ids = {o.music, o.writing, o.artifact, o.portrait, o.landscape,
               o.hero, o.product, o.religious, o.sculpture, o.relic};
    }
    const auto matches = [&](Simulation::Archaeology::Id type) {
        if (work_definitions) {
            const auto* row = work_definitions->At(type);
            if (!row || Utility::NameToGreatWorkObjectType(row->GetGreatWorkObjectTypeHash(), ids) != object)
                return false;
            const auto* reference = row->GetEraReference();
            return reference && Simulation::Archaeology::Id(reference->GetCollectionIndex()) == era;
        }
        return Simulation::Archaeology::Hash(type) < defs.size() && defs[type].object == object &&
               defs[type].era != -1 && defs[type].era == era;
    };
    std::vector<Simulation::Archaeology::Id> counts(count);
    for (const auto& work : GetGreatWorks())
        if (matches(work.type)) ++counts[work.type];
    Simulation::Archaeology::Id minimum = INT32_MAX;
    for (Simulation::Archaeology::Id type = 0; Simulation::Archaeology::Hash(type) < count; ++type)
        if (matches(type)) minimum = std::min(minimum, counts[type]);
    std::vector<Simulation::Archaeology::Id> choices;
    for (Simulation::Archaeology::Id type = 0; Simulation::Archaeology::Hash(type) < count; ++type)
        if (matches(type) && counts[type] == minimum) choices.push_back(type);
    return choices.empty() ? -1 : Simulation::Archaeology::ChooseAtRandom(choices, game.gameplay);
}

// Linux XP2 RVA 0x29790f0
Simulation::Archaeology::Id Archaeology::AddArtifactToArchaeologist(const GameCore::Unit::Instance& unit, bool first, Simulation::Archaeology::Id type) {
    if (type == -1) return -1;
    const Simulation::Archaeology::Id turn = harvest.build.game.grants.game.GetCurrentGameTurn();
    const Simulation::Archaeology::Id index = GetObjectAtPlot(Simulation::Archaeology::location(*this, unit).index);
    const auto& list = GetArchaeologyList();
    if (Simulation::Archaeology::Hash(index) >= list.size()) return -1;
    const Simulation::Archaeology::Id player = first ? list[index].first_player : list[index].second_player;
    culture.works.emplace_back(type, player, unit_name ? unit_name(unit) : std::string{}, turn);
    auto& state = harvest.build.game.grants.players.at(unit.owner).units.at(unit.id).archaeology;
    state.SetArtifactIndex(index);
    state.SetGreatWorkIndex(Simulation::Archaeology::Id(culture.works.size()) - 1);
    return state.GetGreatWorkIndex();
}

// Linux XP2 RVA 0x2ba6c30
Simulation::Archaeology::Hash Archaeology::GetNextExtractingArchaeologistID(Simulation::Archaeology::Id owner) const {
    for (const auto& [id, unit] : harvest.build.game.grants.players.at(owner).units)
        if (unit.GetArchaeology().IsChoosingArtifact()) return id;
    return Simulation::Initialization::none;
}

// Linux XP2 RVA 0x2979530
void Archaeology::SetGreatWorkPlayer(Simulation::Archaeology::Id work, Simulation::Archaeology::Id player) {
    culture.works.at(work).player = player;
}

// Linux XP2 RVA 0x2979270
void Archaeology::AddArtifactToBuilding(GameCore::Unit::Instance& unit) {
    const auto& state = unit.GetArchaeology();
    const Simulation::Archaeology::Id work = state.GetGreatWorkIndex();
    if (Simulation::Archaeology::Hash(work) >= GetGreatWorks().size()) return;
    const Simulation::Archaeology::Id type = GetGreatWorks()[work].type;
    if (Simulation::Archaeology::Hash(type) < culture.rules.definitions.size()) {
        auto* heroes = harvest.build.game.grants.hero_manager;
        if (heroes && heroes->TryAddHeroArtifactToBuilding(&unit)) return;
    }
    const Simulation::Archaeology::Id building = state.GetHomeBuilding();
    auto& home = buildings(unit.owner, state.GetHomeCityID());
    const Simulation::Archaeology::Id slot = home.GetFreeSlot(building);
    if (slot < 0) return;
    home.AddGreatWorkToSlot(work, building, slot, culture);
    if (culture.report) culture.report({unit.owner, unit.id, home.city.location, building, work});
}

Simulation::PlayerOperations::Artifacts Archaeology::Choices(Simulation::Archaeology::Id owner, Simulation::SkipTurn::Effects& effects) {
    return {
        [this, owner]() -> Simulation::Archaeology::Unit* {
            const Simulation::Archaeology::Hash id = GetNextExtractingArchaeologistID(owner);
            return id == Simulation::Initialization::none ? nullptr
                : &harvest.build.game.grants.players.at(owner).units.at(id).archaeology;
        },
        [this](Simulation::Archaeology::Id work, Simulation::Archaeology::Id player) { SetGreatWorkPlayer(work, player); },
        [this, owner](Simulation::Archaeology::Unit& state) {
            AddArtifactToBuilding(harvest.build.game.grants.players.at(owner).units.at(state.unit));
        },
        [&effects, owner](Simulation::Archaeology::Hash id) { effects.Send(owner, id, {Simulation::SkipTurn::EventType(Simulation::Archaeology::archaeology_changed)}); },
        [this, owner](Simulation::Archaeology::Hash city, Simulation::Archaeology::Id building) { return buildings(owner, city).GetFreeSlot(building); },
        [this, owner](const auto& visit) {
            for (const auto& pair : harvest.build.game.grants.players.at(owner).units)
                visit(pair.second.GetArchaeology());
        },
        [&effects, owner](Simulation::Archaeology::Hash id, Simulation::Archaeology::Id value) { effects.Send(owner, id, {Simulation::SkipTurn::EventType(0xc1300ee7), 0, value}); },
        [this, owner](Simulation::Archaeology::Hash id) {
            auto& game = harvest.build.game;
            game.DelayedDestroy(&game.grants.players.at(owner).units.at(id));
        }
    };
}

} // namespace GameCore::Game

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9d880
ExtractArtifact::ExtractArtifact(GameCore::Game::Archaeology& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2d9d810
std::unique_ptr<ExtractArtifact> ExtractArtifact::Create(GameCore::Game::Archaeology& world) {
    return std::make_unique<ExtractArtifact>(world);
}

} // namespace GameCore::Unit::Operations

namespace Simulation::Archaeology {

// Linux XP2 RVA 0x2d9d7e0
bool Register(Registry& registry, GameCore::Game::Archaeology& world) {
    if (&world.culture.gameplay != &world.harvest.build.game.grants.game.gameplay)
        throw std::invalid_argument("archaeology requires the shared gameplay RNG");
    return registry.Register(GameCore::Unit::Operations::ExtractArtifact::Create(world));
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9dc80
Simulation::Archaeology::Hash ExtractArtifact::GetOperationHash() { return 0x5c533acc; }

// Linux XP2 RVA 0x2d9d850
Simulation::Archaeology::Id ExtractArtifact::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9d8b0
bool ExtractArtifact::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                               std::optional<Simulation::PlotCoord> coord, bool) const {
    const auto& unit = Simulation::Archaeology::actor(world, manager);
    const auto& build = world.harvest.build;
    const auto& types = build.game.grants.types;
    if (Simulation::Archaeology::Hash(unit.type) >= types.size() || !types[unit.type].archaeologist) return false;
    const auto& state = unit.GetArchaeology();
    if (state.GetArtifactIndex() >= 0) return false;
    const auto* plot = coord ? build.yields.map.GetPlot(*coord) : nullptr;
    if (!plot) return false;
    const Simulation::Archaeology::Id resource = build.yields.plots.at(plot->index).resource;
    const auto& defs = build.yields.defs.resources;
    if (Simulation::Archaeology::Hash(resource) >= defs.size()) return false;
    const auto hash = defs[resource].hash;
    return hash == GameCore::Utilities::MakeHash("RESOURCE_ANTIQUITY_SITE") ||
           (hash == GameCore::Utilities::MakeHash("RESOURCE_SHIPWRECK") && state.IsCanExtractSeaArtifacts());
}

// Linux XP2 RVA 0x2d9d990
void ExtractArtifact::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    const auto* registry = world.harvest.build.game.grants.game.components;
    const auto* sites = registry ? Simulation::Components::GameArchaeologyComponent::Get(*registry) : &world;
    if (sites != &world) throw std::logic_error("extraction requires the registered archaeology world");
    auto& unit = Simulation::Archaeology::actor(world, manager);
    Simulation::CultureOperations::ReportStart(manager, unit, world.harvest.build.game.grants.game,
                                    &world.harvest.visibility, hash, 0x438e7ea2);
    const auto& plot = Simulation::Archaeology::location(world, unit);
    world.harvest.SetResourceType(plot, -1, 0);
    auto& state = unit.archaeology;
    state.SetArtifactIndex(sites->GetObjectAtPlot(plot.index));
    state.SetChoosingArtifact(true);
    if (world.notify) world.notify(unit.owner, Simulation::Archaeology::choose_artifact);
    const Simulation::Archaeology::Id type = sites->AssignArtifactType(plot);
    world.AddArtifactToArchaeologist(unit, true, type);
    auto& build = world.harvest.build;
    auto& grants = build.game.grants;
    const Simulation::Archaeology::Id owner = build.yields.plots.at(plot.index).owner;
    if (owner != -1 && owner != unit.owner && !world.at_war(owner, unit.owner)) {
        world.add_incursion(owner, unit.owner, Simulation::Archaeology::dig_promise, grants.game.GetCurrentGameTurn());
        world.update_promise(owner, unit.owner, Simulation::Archaeology::dig_promise);
    }
    manager.Send({Simulation::SkipTurn::EventType(Simulation::Archaeology::archaeology_changed)});
    if (type != -1) {
        grants.game.GetSignals().artifact_extracted.Emit(&unit, &plot, type);
        if (world.extracted) world.extracted(unit, plot, type);
    }
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
    data.remove = true;
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Game {

// XP2 pending 0x295ec30
AutoVariableString ArchaeologicalRecord::toString() const {
    /* XP2 assembly
    0x295ec30: push   r14
    0x295ec32: push   rbx
    0x295ec33: push   rax
    0x295ec34: mov    rbx,rsi
    0x295ec37: mov    r14,rdi
    0x295ec3a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x295ec3f: mov    esi,0x100
    0x295ec44: mov    rdi,r14
    0x295ec47: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x295ec4c: mov    edx,DWORD PTR [rbx]
    0x295ec4e: mov    ecx,DWORD PTR [rbx+0x4]
    0x295ec51: mov    r8d,DWORD PTR [rbx+0x8]
    0x295ec55: mov    r9d,DWORD PTR [rbx+0xc]
    0x295ec59: mov    r10d,DWORD PTR [rbx+0x10]
    0x295ec5d: mov    r11d,DWORD PTR [rbx+0x14]
    0x295ec61: mov    ebx,DWORD PTR [rbx+0x18]
    0x295ec64: sub    rsp,0x8
    0x295ec68: lea    rsi,[rip+0x5d6f7f]        # 2f35bee <typeinfo name for GameCore::Game::Archaeology+0x1e>
    0x295ec6f: mov    eax,0x0
    0x295ec74: mov    rdi,r14
    0x295ec77: push   rbx
    0x295ec78: push   r11
    0x295ec7a: push   r10
    0x295ec7c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x295ec81: add    rsp,0x20
    0x295ec85: mov    rax,r14
    0x295ec88: add    rsp,0x8
    0x295ec8c: pop    rbx
    0x295ec8d: pop    r14
    0x295ec8f: ret
    0x295ec90: mov    rbx,rax
    0x295ec93: mov    rdi,r14
    0x295ec96: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x295ec9b: mov    rdi,rbx
    0x295ec9e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x295ec30);
}

// XP2 pending 0x29614c0
// XP2 pending 0x2961520
void Archaeology::Destruct() {
    /* XP2 assembly
    0x29614c0: push   rbx
    0x29614c1: mov    rbx,rdi
    0x29614c4: mov    rax,QWORD PTR [rip+0x11ba955]        # 3b1be20 <vtable for GameCore::Game::Archaeology+0x53fc0>
    0x29614cb: add    rax,0x10
    0x29614cf: mov    QWORD PTR [rbx],rax
    0x29614d2: lea    rdi,[rbx+0x140]
    0x29614d9: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x29614de: lea    rdi,[rbx+0x110]
    0x29614e5: call   1f61ee0 <eastl::rbtree<int, eastl::pair<int const, GameCore::Game::TempArchaeologicalRecord>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, GameCore::Game::TempArchaeologicalRecord> >, true, true>::~rbtree()@plt>
    0x29614ea: lea    rdi,[rbx+0xf8]
    0x29614f1: call   1f256d0 <FAutoVariable<bool, GameCore::Game::Archaeology>::~FAutoVariable()@plt>
    0x29614f6: lea    rdi,[rbx+0xe0]
    0x29614fd: call   1f256d0 <FAutoVariable<bool, GameCore::Game::Archaeology>::~FAutoVariable()@plt>
    0x2961502: lea    rdi,[rbx+0xb0]
    0x2961509: call   1fab070 <FAutoVariable<eastl::vector<GameCore::Game::ArchaeologicalRecord, eastl::allocator>, GameCore::Game::Archaeology>::~FAutoVariable()@plt>
    0x296150e: lea    rdi,[rbx+0x18]
    0x2961512: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2961517: mov    rdi,rbx
    0x296151a: pop    rbx
    0x296151b: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2961520: push   rbx
    0x2961521: mov    rbx,rdi
    0x2961524: call   1e51580 <GameCore::Game::Archaeology::~Archaeology()@plt>
    0x2961529: mov    rdi,rbx
    0x296152c: pop    rbx
    0x296152d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29614c0);
}

} // namespace GameCore::Game

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9dd40
ExtractArtifact::~ExtractArtifact() = default;

} // namespace GameCore::Unit::Operations

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357680
const char* AdjustUnitExtractSeaArtifacts::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXTRACT_SEA_ARTIFACTS"; }

// Linux XP2 RVA 0x2357690
void AdjustUnitExtractSeaArtifacts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b8d10
void AdjustUnitExtractSeaArtifacts::Construct() {
    /* XP2 assembly
    0x24b8d10: push   rbx
    0x24b8d11: mov    rbx,rdi
    0x24b8d14: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b8d19: mov    rax,QWORD PTR [rip+0x1667240]        # 3b1ff60 <vtable for GameEffects::Effects::AdjustUnitExtractSeaArtifacts+0xdd388>
    0x24b8d20: add    rax,0x10
    0x24b8d24: mov    QWORD PTR [rbx],rax
    0x24b8d27: pop    rbx
    0x24b8d28: ret
    */
    ::xp2::unimplemented(0x24b8d10);
}

} // namespace GameEffects::Effects
