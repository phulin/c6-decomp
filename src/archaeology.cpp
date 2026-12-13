#include "c6/archaeology.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::player_operations {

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

Unit& component(World& world, Id owner, Hash id) {
    const auto roster = world.units.at(owner);
    const auto it = std::ranges::find(roster, id, &Unit::unit);
    if (it == roster.end()) throw std::invalid_argument("missing unit archaeology component");
    return *it;
}

const Plot& location(World& world, const StartingUnit& unit) {
    const auto* plot = world.harvest.build.yields.map.GetPlot(unit.operations.location);
    if (!plot) throw std::invalid_argument("extraction requires a placed unit");
    return *plot;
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

// Linux XP2 RVA 0x295ebf0
Record::Record(Id type, PlotCoord plot, Id player1, Id era1, Id player2, Id era2)
    : type(type), location(plot), first_player(player1), first_era(era1),
      second_player(player2), second_era(era2) {}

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
    const auto matches = [&](Id type) {
        return Hash(type) < defs.size() && defs[type].object == artifact_object &&
               defs[type].era != -1 && defs[type].era == era;
    };
    std::vector<Id> counts(defs.size());
    for (const auto& work : GetGreatWorks())
        if (matches(work.type)) ++counts[work.type];
    Id minimum = INT32_MAX;
    for (Id type = 0; Hash(type) < defs.size(); ++type)
        if (matches(type)) minimum = std::min(minimum, counts[type]);
    std::vector<Id> choices;
    for (Id type = 0; Hash(type) < defs.size(); ++type)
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
    auto& state = component(*this, unit.owner, unit.id);
    state.SetArtifactIndex(index);
    state.SetGreatWorkIndex(Id(culture.works.size()) - 1);
    return state.GetGreatWorkIndex();
}

// Linux XP2 RVA 0x2ba6c30
Hash World::GetNextExtractingArchaeologistID(Id owner) const {
    for (const auto& state : units.at(owner))
        if (state.IsChoosingArtifact()) return state.unit;
    return initialization::none;
}

// Linux XP2 RVA 0x2979530
void World::SetGreatWorkPlayer(Id work, Id player) {
    culture.works.at(work).player = player;
}

// Linux XP2 RVA 0x2979270
void World::AddArtifactToBuilding(StartingUnit& unit) {
    const auto& state = component(*this, unit.owner, unit.id);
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
            return id == initialization::none ? nullptr : &component(*this, owner, id);
        },
        [this](Id work, Id player) { SetGreatWorkPlayer(work, player); },
        [this, owner](Unit& state) {
            AddArtifactToBuilding(harvest.build.game.grants.players.at(owner).units.at(state.unit));
        },
        [&effects, owner](Hash id) { effects.Send(owner, id, {ops::EventType(archaeology_changed)}); },
        [this, owner](Hash city, Id building) { return buildings(owner, city).GetFreeSlot(building); },
        units.at(owner),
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
    const auto& state = component(world, unit.owner, unit.id);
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

// Partial. Omit the local observer and visible-unit reports.
// Linux XP2 RVA 0x2d9d990
void ExtractArtifact::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = actor(world, manager);
    manager.Send({ops::EventType::started, hash, 0});
    const auto& plot = location(world, unit);
    world.harvest.SetResourceType(plot, -1, 0);
    auto& state = component(world, unit.owner, unit.id);
    state.SetArtifactIndex(world.GetObjectAtPlot(plot.index));
    state.SetChoosingArtifact(true);
    if (world.notify) world.notify(unit.owner, choose_artifact);
    const Id type = world.AssignArtifactType(plot);
    world.AddArtifactToArchaeologist(unit, true, type);
    auto& build = world.harvest.build;
    auto& grants = build.game.grants;
    const Id owner = build.yields.plots.at(plot.index).owner;
    if (owner != -1 && owner != unit.owner && !world.at_war(owner, unit.owner)) {
        world.add_incursion(owner, unit.owner, dig_promise, grants.game.GetCurrentGameTurn());
        world.update_promise(owner, unit.owner, dig_promise);
    }
    manager.Send({ops::EventType(archaeology_changed)});
    if (type != -1 && world.extracted) world.extracted(unit, plot, type);
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
    data.remove = true;
}

} // namespace c6::archaeology
