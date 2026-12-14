#include "c6/archaeology.hpp"
#include "c6/culture_components.hpp"
#include "c6/definition/definition_converter.hpp"
#include "c6/definition/definition_era.hpp"
#include "c6/definition/definition_great_work.hpp"
#include "c6/player_events.hpp"
#include "tourism_sort.hpp"
#include "c6/culture_operations.hpp"
#include "c6/clan_actions.hpp"
#include "c6/unit_pillage.hpp"
#include "c6/wonders.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace GameCore::Definition {
// Linux XP2 RVA 0x203b930
template const GreatWork* DefinitionCollectionWithTypeIndex<GreatWork>::At(std::uint32_t) const;
// Linux XP2 RVA 0x22d8850
template std::uint32_t DefinitionCollectionWithTypeIndex<GreatWork>::size() const;
// Linux XP2 RVA 0x295c690
template std::uint32_t DefinitionCollectionWithTypeIndex<GreatWork>::GetCount() const;
} // namespace GameCore::Definition

namespace c6::components {

// Linux XP2 RVA 0x295ecb0
const archaeology::World* GameArchaeologyComponent::Get(const Game& game) {
    const auto* slot = dynamic_cast<const GameArchaeologyComponent*>(game.GetComponentByIndex(game.archaeology_index));
    return slot ? &slot->world : nullptr;
}

// Linux XP2 RVA 0x295ecd0
archaeology::World* GameArchaeologyComponent::Edit(Game& game) {
    auto* slot = dynamic_cast<GameArchaeologyComponent*>(game.EditComponentByIndex(game.archaeology_index));
    return slot ? &slot->world : nullptr;
}

// Linux XP2 RVA 0x295ecf0
void GameArchaeologyComponent::RegisterComponent(Game& game, const char* name, Factory factory) {
    game.archaeology_index = game.RegisterComponent(name, std::move(factory));
    game.archaeology_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x295ed70
std::unique_ptr<GameArchaeologyComponent> GameArchaeologyComponent::CreateComponent(archaeology::World& world) {
    return std::make_unique<GameArchaeologyComponent>(world);
}

} // namespace c6::components

// Linux XP2 RVA 0x203b760
const c6::player_operations::Archaeology& c6::initialization::StartingUnit::GetArchaeology() const {
    return archaeology;
}

namespace c6::archaeology {
namespace {

Id site_resource(const World& world, bool sea) {
    const auto& defs = world.harvest.build.yields.defs.resources;
    const auto hash = initialization::MakeHash(sea ? "RESOURCE_SHIPWRECK" : "RESOURCE_ANTIQUITY_SITE");
    const auto it = std::ranges::find(defs, hash, &plot_yield::Resource::hash);
    return it == defs.end() ? -1 : Id(it - defs.begin());
}

} // namespace
} // namespace c6::archaeology

namespace c6::player_operations {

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

void Archaeology::SubscribeHome(unit_lifetime::Manager& manager, const initialization::StartingUnit& parent) {
    if (unsubscribe_home) std::exchange(unsubscribe_home, {})();
    auto& signal = manager.world.grants.game.GetSignals().building_destroyed;
    unsubscribe_home = signal.Subscribe(
        [&manager, owner = parent.owner, id = parent.id](found_city::Record* city, Id building, Id plot, bool flag) {
            if (auto* live = manager.EditUnit({owner, id}); live && live->id == id)
                live->archaeology.OnHomeCityDestroyed(manager, live, city, building, plot, flag);
        });
}

// Linux XP2 RVA 0x2c120f0
void Archaeology::OnHomeCityDestroyed(unit_lifetime::Manager& manager, initialization::StartingUnit* parent,
                                      const found_city::Record* city, Id building, Id, bool) {
    if (!city || !parent || parent->id != unit || city->key.owner != parent->owner ||
        city->key.id != home_city || building != home_building) return;
    manager.DestroyUnit(parent, true);
}

// Linux XP2 RVA 0x2c12090
void Archaeology::Initialize(Hash unit_id) {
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
Hash Archaeology::GetHomeCityID() const { return home_city; }

// Linux XP2 RVA 0x26b2320
Id Archaeology::GetHomeBuilding() const { return home_building; }

// Linux XP2 RVA 0x2d9dc90
Id Archaeology::GetArtifactIndex() const { return artifact; }

// Linux XP2 RVA 0x265b2d0
Id Archaeology::GetGreatWorkIndex() const { return work; }

// Linux XP2 RVA 0x26b22f0
bool Archaeology::IsChoosingArtifact() const { return choosing; }

// Linux XP2 RVA 0x203b7a0
bool Archaeology::IsCanExtractSeaArtifacts() const { return can_extract_sea; }

// Linux XP2 RVA 0x297aba0
void Archaeology::SetArtifactIndex(Id value) { artifact = value; }

// Linux XP2 RVA 0x297abb0
void Archaeology::SetGreatWorkIndex(Id value) { work = value; }

// Linux XP2 RVA 0x2b59770
void Archaeology::SetChoosingArtifact(bool value) { choosing = value; }

// Linux XP2 RVA 0x24228c0
void Archaeology::SetCanExtractSeaArtifacts(bool value) { can_extract_sea = value; }

// Linux XP2 RVA 0x2c12390
bool Archaeology::GetExtractArtifact(const archaeology::World& world, const initialization::StartingUnit* parent,
                                     const Map::Plot* plot) const {
    if (!plot || !parent || parent->id != unit) return false;
    const auto& build = world.harvest.build;
    const auto& grants = build.game.grants;
    if (!grants.IsValidLocation(*parent, plot->location, 0, nullptr, INT32_MAX)) return false;
    const auto* type = parent->GetDefinition(grants);
    if (!type || !type->archaeologist) return false;
    const Id resource = build.yields.plots.at(plot->index).resource;
    return resource >= 0 && (resource == archaeology::site_resource(world, false) ||
           (resource == archaeology::site_resource(world, true) && parent->GetArchaeology().IsCanExtractSeaArtifacts()));
}

// Linux XP2 RVA 0x2c121d0
void Archaeology::GetActivationPlots(const archaeology::World& world, const initialization::StartingUnit& parent,
                                     std::vector<culture_operations::ActivationPlot>& out, Id range) const {
    out.clear();
    const auto& map = world.harvest.build.yields.map;
    const auto& sight = world.harvest.visibility.GetVisibility(parent.owner);
    const auto visit = [&](const Map::Plot* plot) {
        if (plot && sight.IsRevealed(plot->location) && GetExtractArtifact(world, &parent, plot))
            out.emplace_back(plot->index);
    };
    if (range == -1) {
        for (Id i = 0; i < Id(map.GetPlotCount()); ++i) visit(map.GetPlot(i));
    } else {
        const auto* center = map.GetPlot(parent.operations.location);
        if (!center) throw std::logic_error("local artifact search requires a placed unit");
        map.IterateNeighbors(center, Hash(range), visit);
    }
}

} // namespace c6::player_operations

namespace c6::archaeology {
namespace {

StartingUnit& actor(World& world, const ops::Manager& manager) {
    auto& player = world.harvest.build.game.grants.players.at(manager.context.owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("archaeology requires the live unit and queue");
    return unit;
}

const Plot& location(World& world, const StartingUnit& unit) {
    const auto* plot = world.harvest.build.yields.map.GetPlot(unit.operations.location);
    if (!plot) throw std::invalid_argument("extraction requires a placed unit");
    return *plot;
}

std::span<const Moment> site_history(const World& world) {
    const auto* game = world.harvest.build.game.grants.game.components;
    const auto* manager = game ? history::Manager::Get(*game) : world.live_history;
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

// Linux XP2 RVA 0x23576a0
bool AdjustUnitExtractSeaArtifacts::Initialize(std::optional<bool> argument) {
    extract = argument.value_or(false);
    return true;
}

// Linux XP2 RVA 0x2357700
bool AdjustUnitExtractSeaArtifacts::Apply(Unit& unit) const {
    unit.SetCanExtractSeaArtifacts(extract);
    return true;
}

// Linux XP2 RVA 0x2357720
bool AdjustUnitExtractSeaArtifacts::Remove(Unit& unit) const {
    unit.SetCanExtractSeaArtifacts(!extract);
    return true;
}

// Linux XP2 RVA 0x2961340
Site::Site(Id index, Id value, Id source) : plot(index), priority(value), moment(source) {}

// Linux XP2 RVA 0x295ebd0
Record::Record() : Record(0, PlotCoord::Default(), -1, -1, -1, -1) {}

// Linux XP2 RVA 0x2961040
Record::Record(const Record&) = default;

// Linux XP2 RVA 0x2962670
Record::Record(Record&&) noexcept = default;

// Linux XP2 RVA 0x295ebf0
Record::Record(Id type, PlotCoord plot, Id player1, Id era1, Id player2, Id era2)
    : type(type), location(plot), first_player(player1), first_era(era1),
      second_player(player2), second_era(era2) {}

// Linux XP2 RVA 0x295ede0
World::World(harvest::World& harvest, relics::Culture& culture, Id artifact_object)
    : harvest(harvest), culture(culture), artifact_object(artifact_object) {}

// Linux XP2 RVA 0x295ef90
void World::Initialize() { Reset(); }

// Linux XP2 RVA 0x295f000
void World::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x295f010
void World::DoTurn() {}

// Linux XP2 RVA 0x295efa0
void World::Reset() {
    records.clear();
    land_generated = sea_generated = false;
}

// Linux XP2 RVA 0x295f770
void World::WriteRecord(Id type, PlotCoord plot, Id player, Id era) {
    WriteRecord(type, plot, player, era, -1, -1);
}

// Linux XP2 RVA 0x295f680
bool World::CreateCustomAntiquitySite(Id type, Id player, PlotCoord where) {
    if (!type || player == -1) return false;
    auto& build = harvest.build;
    const auto* plot = build.yields.map.GetPlot(where);
    if (!plot) return false;
    const Id resource = site_resource(*this, build.yields.plots.at(plot->index).IsWater(build.yields.defs));
    if (resource == -1) return false;
    WriteRecord(type, where, player, build.game.grants.game.players.at(player).era);
    harvest.SetResourceType(*plot, resource, 1);
    return true;
}

// Linux XP2 RVA 0x295fc90
bool World::CanHaveAntiquitySite(Id index, bool land, bool sea) const {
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
Id World::GetAntiquitySitePriority(Id index) const {
    const auto& build = harvest.build;
    const auto& tile = build.yields.plots.at(index);
    if (tile.terrain == -1) return 0;
    Hash score = Hash(terrain_priority.at(tile.terrain));
    if (tile.feature != -1) score += Hash(feature_priority.at(tile.feature));
    score += Hash(index % 10);
    if (!routes.empty() && routes.size() != build.yields.plots.size())
        throw std::invalid_argument("archaeology route layer size");
    if (routes.empty() || routes[index].GetRouteType() == -1) score *= 2;
    if (tile.owner == -1) score *= 3;
    else if (build.game.grants.game.IsMajor(tile.owner)) score *= 2;
    if (!initialization::GetUnitCount(build.game.grants, *build.yields.map.GetPlot(index))) score *= 2;
    return Id(score);
}

// Linux XP2 RVA 0x295fe70
bool World::HavePlot(Id plot) const { return candidates.contains(plot); }

// Linux XP2 RVA 0x29604f0
bool World::HaveAdjacentPlot(Id plot) const {
    const auto& map = harvest.build.yields.map;
    const auto where = map.GetPlotXY(plot);
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* other = map.GetAdjacentPlot(where, direction);
        if (other && HavePlot(other->index)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x295fe40
bool World::ClearWithinOneHex(Id plot) const { return !HavePlot(plot) && !HaveAdjacentPlot(plot); }

// Linux XP2 RVA 0x295fed0
void World::TrackPlayerUsage(std::span<const Site> sites, Id count) {
    const auto history = site_history(*this);
    usage.assign(64, 0);
    for (const auto& site : sites) {
        if (site.moment >= 0) {
            if (Hash(site.moment) >= history.size()) throw std::out_of_range("missing site moment");
            const auto& moment = history[site.moment];
            if (Id player = moment.GetActingPlayerID(); player != -1) ++usage.at(player);
            if (Id player = moment.GetExtraData(0xa6fe45c4); player != -1) ++usage.at(player);
        }
        if (count <= 1) break;
        --count;
    }
}

// Linux XP2 RVA 0x29614a0
Id World::GetPlayerCount(Id player) const { return usage.at(player); }

// Linux XP2 RVA 0x2960280
Id World::GetBestFakePlayer(Id plot, Id except) const {
    const auto& map = harvest.build.yields.map;
    const auto& game = harvest.build.game.grants.game;
    Id best = -1, minimum = INT32_MAX;
    for (Id id : game.lists.ever_alive) {
        if (id == except) continue;
        const auto start = game.players.at(id).GetStartingValues().GetLocation();
        const Id distance = map.GetPlotDistance(map.GetPlotXY(plot), start);
        const Id score = Id(Hash(distance) + Hash(GetPlayerCount(id)) * 2);
        if (score < minimum) {
            minimum = score;
            best = id;
        }
    }
    return best;
}

// Linux XP2 RVA 0x2960390
Id World::GetRandomEra(Id era) const {
    auto& game = harvest.build.game.grants.game;
    const Id chronology = game.config.eras.at(era).chronology;
    std::vector<Id> choices;
    for (Id i = 0; i < chronology; ++i)
        for (Id j = i - 1; j < chronology; ++j) choices.push_back(i);
    return ChooseAtRandom(choices, game.gameplay);
}

// Linux XP2 RVA 0x295ffd0
void World::RecordSite(const Site& site, Id land_resource, Id sea_resource) {
    const auto history = site_history(*this);
    const auto& build = harvest.build;
    const auto* plot = build.yields.map.GetPlot(site.plot);
    Id type, first, second, era1, era2;
    if (!plot) throw std::out_of_range("missing site plot");
    if (site.moment >= 0) {
        if (Hash(site.moment) >= history.size()) throw std::out_of_range("missing site moment");
        const auto& moment = history[site.moment];
        type = artifact_type(moment.GetType());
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
    const Id resource = type == 4 ? sea_resource : land_resource;
    if (resource != -1) {
        WriteRecord(type, plot->location, first, std::min(era1, max_era), second, std::min(era2, max_era));
        harvest.SetResourceType(*plot, resource, 1);
    }
}

// Linux XP2 RVA 0x2960aa0
bool Site::HigherPriority(const Site& first, const Site& second) {
    return first.priority > second.priority;
}

// Linux XP2 RVA 0x295f060
void World::GenerateAntiquitySites(bool sea, Id count) {
    const auto history = site_history(*this);
    const Id land_resource = site_resource(*this, false);
    const Id sea_resource = site_resource(*this, true);
    auto& generated = sea ? sea_generated : land_generated;
    if (generated) return;
    generated = true;
    if ((sea ? sea_resource : land_resource) == -1) return;

    candidates.clear();
    const auto& map = harvest.build.yields.map;
    const auto consider = [&](Id plot, Id multiplier, Id moment) {
        if (!CanHaveAntiquitySite(plot, !sea, sea) || !ClearWithinOneHex(plot)) return false;
        const Id priority = Id(Hash(GetAntiquitySitePriority(plot)) * Hash(multiplier));
        candidates.try_emplace(plot, plot, priority, moment);
        return true;
    };
    for (Id i = 0; Hash(i) < history.size(); ++i) {
        const auto& moment = history[i];
        const Id type = artifact_type(moment.GetType());
        if (!type || (type == 4) != sea || !moment.GetActionPlot().IsValid()) continue;
        const auto* plot = map.GetPlot(moment.GetActionPlot());
        if (!plot || consider(plot->index, 100, i)) continue;
        for (Id direction = 0; direction < 6; ++direction) {
            const auto* other = map.GetAdjacentPlot(plot->location, direction);
            if (other && !HavePlot(other->index)) consider(other->index, 50, i);
        }
    }
    if (Id(candidates.size()) < count)
        for (Id index = 0; Hash(index) < map.GetPlotCount(); ++index) consider(index, 1, -1);

    std::vector<Site> sites;
    for (const auto& pair : candidates) sites.push_back(pair.second);
    c6::detail::SortTourismEntries(std::span(sites), Site::HigherPriority);
    TrackPlayerUsage(sites, count);
    for (const auto& site : sites) {
        RecordSite(site, land_resource, sea_resource);
        if (count <= 1) break;
        --count;
    }
}

// Linux XP2 RVA 0x295f020
void World::GenerateLandSites() {
    const Hash majors = Hash(harvest.build.game.grants.game.lists.ever_majors.size());
    GenerateAntiquitySites(false, Id(Hash(land_per_civ) * majors));
}

// Linux XP2 RVA 0x295f640
void World::GenerateNavalSites() {
    const Hash majors = Hash(harvest.build.game.grants.game.lists.ever_majors.size());
    GenerateAntiquitySites(true, Id(Hash(sea_per_civ) * majors));
}

// Linux XP2 RVA 0x2960470
void World::WriteRecord(Id type, PlotCoord plot, Id player1, Id era1, Id player2, Id era2) {
    records.emplace_back(type, plot, player1, era1, player2, era2);
}

// Linux XP2 RVA 0x295fc80
const std::vector<Record>& World::GetArchaeologyList() const { return records; }

// Linux XP2 RVA 0x295f7d0
Id World::GetObjectAtPlot(Id index) const {
    const auto coord = harvest.build.yields.map.GetPlotXY(index);
    const auto it = std::ranges::find(records, coord, &Record::location);
    return it == records.end() ? -1 : Id(it - records.begin());
}

// Linux XP2 RVA 0x203b910
const std::vector<relics::GreatWork>& World::GetGreatWorks() const { return culture.works; }

// Linux XP2 RVA 0x265b210
Id World::FindGreatWork(Hash value) const {
    if (work_definitions) return work_definitions->FindIndex(value);
    const auto count = culture.rules.definitions.size();
    if (value < count) return Id(value);
    const auto it = work_indices.find(value);
    return it != work_indices.end() && Hash(it->second) < count ? it->second : -1;
}

// Linux XP2 RVA 0x264cda0
Id ChooseAtRandom(std::span<const Id> candidates, Random& gameplay) {
    if (candidates.empty()) throw std::invalid_argument("empty artifact candidate list");
    return candidates[gameplay.Get(std::uint16_t(candidates.size()))];
}

// Linux XP2 RVA 0x295f870
Id World::AssignArtifactType(const Plot& plot) const {
    const Id index = GetObjectAtPlot(plot.index);
    if (index == -1) return -1;
    if (const auto it = plot_override.find(plot.index); it != plot_override.end()) {
        const Id type = FindGreatWork(it->second);
        if (type != -1) return type;
    }
    auto& game = harvest.build.game.grants.game;
    const auto& eras = game.config.eras;
    const auto chronology = [&](Id era) {
        return Hash(era) < eras.size() ? eras[era].chronology : Id(eras.size()) - 1;
    };
    const auto& record = records[index];
    const Id era = chronology(record.first_era) < chronology(record.second_era)
                 ? record.first_era : record.second_era;
    const auto& defs = culture.rules.definitions;
    const auto count = work_definitions ? work_definitions->GetCount() : Hash(defs.size());
    const Id object = culture.objects ? culture.objects->artifact : artifact_object;
    using GameCore::Definition::Utility;
    Utility::ObjectIds ids{.artifact = object};
    if (culture.objects) {
        const auto& o = *culture.objects;
        ids = {o.music, o.writing, o.artifact, o.portrait, o.landscape,
               o.hero, o.product, o.religious, o.sculpture, o.relic};
    }
    const auto matches = [&](Id type) {
        if (work_definitions) {
            const auto* row = work_definitions->At(type);
            if (!row || Utility::NameToGreatWorkObjectType(row->GetGreatWorkObjectTypeHash(), ids) != object)
                return false;
            const auto* reference = row->GetEraReference();
            return reference && Id(reference->GetCollectionIndex()) == era;
        }
        return Hash(type) < defs.size() && defs[type].object == object &&
               defs[type].era != -1 && defs[type].era == era;
    };
    std::vector<Id> counts(count);
    for (const auto& work : GetGreatWorks())
        if (matches(work.type)) ++counts[work.type];
    Id minimum = INT32_MAX;
    for (Id type = 0; Hash(type) < count; ++type)
        if (matches(type)) minimum = std::min(minimum, counts[type]);
    std::vector<Id> choices;
    for (Id type = 0; Hash(type) < count; ++type)
        if (matches(type) && counts[type] == minimum) choices.push_back(type);
    return choices.empty() ? -1 : ChooseAtRandom(choices, game.gameplay);
}

// Linux XP2 RVA 0x29790f0
Id World::AddArtifactToArchaeologist(const StartingUnit& unit, bool first, Id type) {
    if (type == -1) return -1;
    const Id turn = harvest.build.game.grants.game.GetCurrentGameTurn();
    const Id index = GetObjectAtPlot(location(*this, unit).index);
    const auto& list = GetArchaeologyList();
    if (Hash(index) >= list.size()) return -1;
    const Id player = first ? list[index].first_player : list[index].second_player;
    culture.works.emplace_back(type, player, unit_name ? unit_name(unit) : std::string{}, turn);
    auto& state = harvest.build.game.grants.players.at(unit.owner).units.at(unit.id).archaeology;
    state.SetArtifactIndex(index);
    state.SetGreatWorkIndex(Id(culture.works.size()) - 1);
    return state.GetGreatWorkIndex();
}

// Linux XP2 RVA 0x2ba6c30
Hash World::GetNextExtractingArchaeologistID(Id owner) const {
    for (const auto& [id, unit] : harvest.build.game.grants.players.at(owner).units)
        if (unit.GetArchaeology().IsChoosingArtifact()) return id;
    return initialization::none;
}

// Linux XP2 RVA 0x2979530
void World::SetGreatWorkPlayer(Id work, Id player) {
    culture.works.at(work).player = player;
}

// Linux XP2 RVA 0x2979270
void World::AddArtifactToBuilding(StartingUnit& unit) {
    const auto& state = unit.GetArchaeology();
    const Id work = state.GetGreatWorkIndex();
    if (Hash(work) >= GetGreatWorks().size()) return;
    const Id type = GetGreatWorks()[work].type;
    if (Hash(type) < culture.rules.definitions.size() && try_hero_artifact && try_hero_artifact(unit))
        return;
    const Id building = state.GetHomeBuilding();
    auto& home = buildings(unit.owner, state.GetHomeCityID());
    const Id slot = home.GetFreeSlot(building);
    if (slot < 0) return;
    home.AddGreatWorkToSlot(work, building, slot, culture);
    if (culture.report) culture.report({unit.owner, unit.id, home.city.location, building, work});
}

player_operations::Artifacts World::Choices(Id owner, ops::Effects& effects) {
    return {
        [this, owner]() -> Unit* {
            const Hash id = GetNextExtractingArchaeologistID(owner);
            return id == initialization::none ? nullptr
                : &harvest.build.game.grants.players.at(owner).units.at(id).archaeology;
        },
        [this](Id work, Id player) { SetGreatWorkPlayer(work, player); },
        [this, owner](Unit& state) {
            AddArtifactToBuilding(harvest.build.game.grants.players.at(owner).units.at(state.unit));
        },
        [&effects, owner](Hash id) { effects.Send(owner, id, {ops::EventType(archaeology_changed)}); },
        [this, owner](Hash city, Id building) { return buildings(owner, city).GetFreeSlot(building); },
        [this, owner](const auto& visit) {
            for (const auto& pair : harvest.build.game.grants.players.at(owner).units)
                visit(pair.second.GetArchaeology());
        },
        [&effects, owner](Hash id, Id value) { effects.Send(owner, id, {ops::EventType(0xc1300ee7), 0, value}); },
        [this, owner](Hash id) {
            auto& game = harvest.build.game;
            game.DelayedDestroy(&game.grants.players.at(owner).units.at(id));
        }
    };
}

// Linux XP2 RVA 0x2d9d880
ExtractArtifact::ExtractArtifact(World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2d9d810
std::unique_ptr<ExtractArtifact> ExtractArtifact::Create(World& world) {
    return std::make_unique<ExtractArtifact>(world);
}

// Linux XP2 RVA 0x2d9d7e0
bool Register(Registry& registry, World& world) {
    if (&world.culture.gameplay != &world.harvest.build.game.grants.game.gameplay)
        throw std::invalid_argument("archaeology requires the shared gameplay RNG");
    return registry.Register(ExtractArtifact::Create(world));
}

// Linux XP2 RVA 0x2d9dc80
Hash ExtractArtifact::GetOperationHash() { return 0x5c533acc; }

// Linux XP2 RVA 0x2d9d850
Id ExtractArtifact::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9d8b0
bool ExtractArtifact::CanStart(const ops::Manager& manager, const ops::Operation&,
                               std::optional<PlotCoord> coord, bool) const {
    const auto& unit = actor(world, manager);
    const auto& build = world.harvest.build;
    const auto& types = build.game.grants.types;
    if (Hash(unit.type) >= types.size() || !types[unit.type].archaeologist) return false;
    const auto& state = unit.GetArchaeology();
    if (state.GetArtifactIndex() >= 0) return false;
    const auto* plot = coord ? build.yields.map.GetPlot(*coord) : nullptr;
    if (!plot) return false;
    const Id resource = build.yields.plots.at(plot->index).resource;
    const auto& defs = build.yields.defs.resources;
    if (Hash(resource) >= defs.size()) return false;
    const auto hash = defs[resource].hash;
    return hash == initialization::MakeHash("RESOURCE_ANTIQUITY_SITE") ||
           (hash == initialization::MakeHash("RESOURCE_SHIPWRECK") && state.IsCanExtractSeaArtifacts());
}

// Linux XP2 RVA 0x2d9d990
void ExtractArtifact::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    const auto* registry = world.harvest.build.game.grants.game.components;
    const auto* sites = registry ? components::GameArchaeologyComponent::Get(*registry) : &world;
    if (sites != &world) throw std::logic_error("extraction requires the registered archaeology world");
    auto& unit = actor(world, manager);
    culture_operations::ReportStart(manager, unit, world.harvest.build.game.grants.game,
                                    &world.harvest.visibility, hash, 0x438e7ea2);
    const auto& plot = location(world, unit);
    world.harvest.SetResourceType(plot, -1, 0);
    auto& state = unit.archaeology;
    state.SetArtifactIndex(sites->GetObjectAtPlot(plot.index));
    state.SetChoosingArtifact(true);
    if (world.notify) world.notify(unit.owner, choose_artifact);
    const Id type = sites->AssignArtifactType(plot);
    world.AddArtifactToArchaeologist(unit, true, type);
    auto& build = world.harvest.build;
    auto& grants = build.game.grants;
    const Id owner = build.yields.plots.at(plot.index).owner;
    if (owner != -1 && owner != unit.owner && !world.at_war(owner, unit.owner)) {
        world.add_incursion(owner, unit.owner, dig_promise, grants.game.GetCurrentGameTurn());
        world.update_promise(owner, unit.owner, dig_promise);
    }
    manager.Send({ops::EventType(archaeology_changed)});
    if (type != -1) {
        grants.game.GetSignals().artifact_extracted.Emit(&unit, &plot, type);
        if (world.extracted) world.extracted(unit, plot, type);
    }
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
    data.remove = true;
}

} // namespace c6::archaeology

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>
// XP2 pending 0x2246c90
c6::archaeology::World::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246c90: xorps  xmm0,xmm0
    0x2246c93: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246c97: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246c9b: movups XMMWORD PTR [rdi],xmm0
    0x2246c9e: ret
    */
    throw "TODO: reconstruct 0x2246c90";
}
// XP2 pending 0x2248ef0
c6::archaeology::World::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248ef0: push   rbx
    0x2248ef1: mov    rbx,rdi
    0x2248ef4: call   1e56730 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::clear()@plt>
    0x2248ef9: lea    rdi,[rbx+0x18]
    0x2248efd: call   1f37fd0 <std::__1::__vector_base<GameCore::Definition::GreatWork*, std::__1::allocator<GameCore::Definition::GreatWork*> >::~__vector_base()@plt>
    0x2248f02: mov    rdi,rbx
    0x2248f05: pop    rbx
    0x2248f06: jmp    1f37fd0 <std::__1::__vector_base<GameCore::Definition::GreatWork*, std::__1::allocator<GameCore::Definition::GreatWork*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248ef0";
}
// XP2 pending 0x22a1780
void c6::archaeology::World::clear() {
    /* XP2 assembly
    0x22a1780: push   r15
    0x22a1782: push   r14
    0x22a1784: push   rbx
    0x22a1785: mov    r14,rdi
    0x22a1788: mov    rbx,QWORD PTR [r14]
    0x22a178b: mov    r15,QWORD PTR [r14+0x8]
    0x22a178f: cmp    rbx,r15
    0x22a1792: je     22a17b7
    0x22a1794: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a17a0: mov    rdi,QWORD PTR [rbx]
    0x22a17a3: test   rdi,rdi
    0x22a17a6: je     22a17ae
    0x22a17a8: mov    rax,QWORD PTR [rdi]
    0x22a17ab: call   QWORD PTR [rax+0x8]
    0x22a17ae: add    rbx,0x8
    0x22a17b2: cmp    r15,rbx
    0x22a17b5: jne    22a17a0
    0x22a17b7: mov    rax,QWORD PTR [r14]
    0x22a17ba: mov    rcx,QWORD PTR [r14+0x18]
    0x22a17be: mov    QWORD PTR [r14+0x8],rax
    0x22a17c2: mov    QWORD PTR [r14+0x20],rcx
    0x22a17c6: pop    rbx
    0x22a17c7: pop    r14
    0x22a17c9: pop    r15
    0x22a17cb: ret
    */
    throw "TODO: reconstruct 0x22a1780";
}
// XP2 pending 0x22d8810
void c6::archaeology::World::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d8810: push   r14
    0x22d8812: push   rbx
    0x22d8813: push   rax
    0x22d8814: mov    rbx,rdi
    0x22d8817: mov    r14d,esi
    0x22d881a: mov    rsi,r14
    0x22d881d: call   1f7c300 <std::__1::vector<GameCore::Definition::GreatWork*, std::__1::allocator<GameCore::Definition::GreatWork*> >::reserve(unsigned long)@plt>
    0x22d8822: add    rbx,0x18
    0x22d8826: mov    rdi,rbx
    0x22d8829: mov    rsi,r14
    0x22d882c: add    rsp,0x8
    0x22d8830: pop    rbx
    0x22d8831: pop    r14
    0x22d8833: jmp    1f7c300 <std::__1::vector<GameCore::Definition::GreatWork*, std::__1::allocator<GameCore::Definition::GreatWork*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d8810";
}
// XP2 pending 0x22d8860
void c6::archaeology::World::push_back(GameCore::Definition::GreatWork * value) {
    /* XP2 assembly
    0x22d8860: push   r14
    0x22d8862: push   rbx
    0x22d8863: push   rax
    0x22d8864: mov    rbx,rdi
    0x22d8867: mov    QWORD PTR [rsp],rsi
    0x22d886b: test   rsi,rsi
    0x22d886e: je     22d88b8
    0x22d8870: mov    rax,QWORD PTR [rbx+0x8]
    0x22d8874: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d8878: jae    22d8888
    0x22d887a: mov    rcx,QWORD PTR [rsp]
    0x22d887e: mov    QWORD PTR [rax],rcx
    0x22d8881: add    QWORD PTR [rbx+0x8],0x8
    0x22d8886: jmp    22d8893
    0x22d8888: mov    rsi,rsp
    0x22d888b: mov    rdi,rbx
    0x22d888e: call   1f7ced0 <void std::__1::vector<GameCore::Definition::GreatWork*, std::__1::allocator<GameCore::Definition::GreatWork*> >::__emplace_back_slow_path<GameCore::Definition::GreatWork*&>(GameCore::Definition::GreatWork*&)@plt>
    0x22d8893: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d8897: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d889b: lea    rbx,[rbx+0x18]
    0x22d889f: mov    r14,rsp
    0x22d88a2: mov    rdx,r14
    0x22d88a5: call   1f342a0 <std::__1::__wrap_iter<GameCore::Definition::GreatWork**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GreatWork**>, GameCore::Definition::GreatWork*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::push_back(GameCore::Definition::GreatWork*)::{lambda(GameCore::Definition::GreatWork const*, GameCore::Definition::GreatWork const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GreatWork**>, std::__1::__wrap_iter<GameCore::Definition::GreatWork**>, GameCore::Definition::GreatWork* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::push_back(GameCore::Definition::GreatWork*)::{lambda(GameCore::Definition::GreatWork const*, GameCore::Definition::GreatWork const*)#1})@plt>
    0x22d88aa: mov    rdi,rbx
    0x22d88ad: mov    rsi,rax
    0x22d88b0: mov    rdx,r14
    0x22d88b3: call   1f42d20 <std::__1::__wrap_iter<GameCore::Definition::GreatWork**> std::__1::vector<GameCore::Definition::GreatWork*, std::__1::allocator<GameCore::Definition::GreatWork*> >::emplace<GameCore::Definition::GreatWork*&>(std::__1::__wrap_iter<GameCore::Definition::GreatWork* const*>, GameCore::Definition::GreatWork*&)@plt>
    0x22d88b8: add    rsp,0x8
    0x22d88bc: pop    rbx
    0x22d88bd: pop    r14
    0x22d88bf: ret
    */
    throw "TODO: reconstruct 0x22d8860";
}
// XP2 pending 0x2296430
c6::archaeology::World::iterator c6::archaeology::World::begin() {
    /* XP2 assembly
    0x2296430: mov    rax,QWORD PTR [rdi]
    0x2296433: ret
    */
    throw "TODO: reconstruct 0x2296430";
}
// XP2 pending 0x264cce0
c6::archaeology::World::const_iterator c6::archaeology::World::begin() const {
    /* XP2 assembly
    0x264cce0: mov    rax,QWORD PTR [rdi]
    0x264cce3: ret
    */
    throw "TODO: reconstruct 0x264cce0";
}
// XP2 pending 0x2296440
c6::archaeology::World::iterator c6::archaeology::World::end() {
    /* XP2 assembly
    0x2296440: mov    rax,QWORD PTR [rdi+0x8]
    0x2296444: ret
    */
    throw "TODO: reconstruct 0x2296440";
}
// XP2 pending 0x264ccf0
c6::archaeology::World::const_iterator c6::archaeology::World::end() const {
    /* XP2 assembly
    0x264ccf0: mov    rax,QWORD PTR [rdi+0x8]
    0x264ccf4: ret
    */
    throw "TODO: reconstruct 0x264ccf0";
}
// XP2 pending 0x22960b0
const GameCore::Definition::GreatWork * c6::archaeology::World::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22960b0: push   rbp
    0x22960b1: push   r15
    0x22960b3: push   r14
    0x22960b5: push   rbx
    0x22960b6: push   rax
    0x22960b7: mov    r15d,esi
    0x22960ba: mov    rbx,QWORD PTR [rdi]
    0x22960bd: mov    rbp,QWORD PTR [rdi+0x8]
    0x22960c1: xor    r14d,r14d
    0x22960c4: cmp    rbx,rbp
    0x22960c7: je     22960eb
    0x22960c9: nop    DWORD PTR [rax+0x0]
    0x22960d0: mov    rdi,QWORD PTR [rbx]
    0x22960d3: call   1eff7f0 <GameCore::Definition::GreatWork::GetDatabaseRowId() const@plt>
    0x22960d8: cmp    eax,r15d
    0x22960db: je     22960e8
    0x22960dd: add    rbx,0x8
    0x22960e1: cmp    rbp,rbx
    0x22960e4: jne    22960d0
    0x22960e6: jmp    22960eb
    0x22960e8: mov    r14,QWORD PTR [rbx]
    0x22960eb: mov    rax,r14
    0x22960ee: add    rsp,0x8
    0x22960f2: pop    rbx
    0x22960f3: pop    r14
    0x22960f5: pop    r15
    0x22960f7: pop    rbp
    0x22960f8: ret
    */
    throw "TODO: reconstruct 0x22960b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::ArchaeologicalRecord
// XP2 pending 0x295ec30
AutoVariableString c6::archaeology::Record::toString() const {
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
    throw "TODO: reconstruct 0x295ec30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Archaeology
// XP2 pending 0x29614c0
c6::archaeology::World::~World() {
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
    throw "TODO: reconstruct 0x29614c0";
}
// XP2 pending 0x2961520
c6::archaeology::World::~World() {
    /* XP2 assembly
    0x2961520: push   rbx
    0x2961521: mov    rbx,rdi
    0x2961524: call   1e51580 <GameCore::Game::Archaeology::~Archaeology()@plt>
    0x2961529: mov    rdi,rbx
    0x296152c: pop    rbx
    0x296152d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2961520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ExtractArtifact
// XP2 pending 0x2d9dd40
c6::archaeology::ExtractArtifact::~ExtractArtifact() {
    /* XP2 assembly
    0x2d9dd40: push   rbx
    0x2d9dd41: mov    rbx,rdi
    0x2d9dd44: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9dd49: mov    rdi,rbx
    0x2d9dd4c: pop    rbx
    0x2d9dd4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d9dd40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExtractSeaArtifacts
// XP2 pending 0x2432f70
c6::archaeology::AdjustUnitExtractSeaArtifacts::~AdjustUnitExtractSeaArtifacts() {
    /* XP2 assembly
    0x2432f70: push   rbx
    0x2432f71: mov    rbx,rdi
    0x2432f74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432f79: mov    rdi,rbx
    0x2432f7c: pop    rbx
    0x2432f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432f70";
}
// XP2 pending 0x24b8d10
c6::archaeology::AdjustUnitExtractSeaArtifacts::AdjustUnitExtractSeaArtifacts() {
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
    throw "TODO: reconstruct 0x24b8d10";
}
// XP2 pending 0x2357680
const char * c6::archaeology::AdjustUnitExtractSeaArtifacts::GetTypeName() {
    /* XP2 assembly
    0x2357680: lea    rax,[rip+0xb41723]        # 2e98daa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x367a>
    0x2357687: ret
    */
    throw "TODO: reconstruct 0x2357680";
}
// XP2 pending 0x2357690
void c6::archaeology::AdjustUnitExtractSeaArtifacts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357690: ret
    */
    throw "TODO: reconstruct 0x2357690";
}
#endif // XP2 scaffold
