#include "c6/lua/lua_utility.hpp"
#include "c6/map_generation.hpp"
#include "c6/starting_grants.hpp"
#include "c6/map_script.hpp"
#include "c6/trade_operations.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::initialization {

// Linux XP2 RVA 0x2d018a0
Generator::Generator(Initializer& game, std::string_view path)
    : game(game), host(game.map_scripts) {
    if (!host) return;
    state = &host->CreateLuaThread("Map Script", false);
    if (!host->LoadFile(*state, path)) {
        host->FreeLuaThread(*state);
        state = nullptr;
    }
}

// Linux XP2 RVA 0x2d01900
Generator::~Generator() {
    if (state) host->FreeLuaThread(*state);
}

// Linux XP2 RVA 0x2d01930
bool Generator::IsValid() const noexcept {
    return state != nullptr;
}

// Linux XP2 RVA 0x29fb8d0
Random& Generator::GetRandom(Initializer& game) noexcept {
    return game.map_random;
}

// Linux XP2 RVA 0x2cce2d0
std::optional<Id> Generator::GetRandomNumber(Initializer& game, std::optional<Id> bound,
                                              std::optional<std::string_view> reason) {
    if (!bound || !reason) return std::nullopt;
    return GetRandom(game).Get(static_cast<std::uint16_t>(*bound));
}

// Linux XP2 RVA 0x22e4100
Hash MapScripts::size() const { return static_cast<Hash>(definitions.size()); }

// Linux XP2 RVA 0x295bca0
Hash MapScripts::GetCount() const { return size(); }

// Linux XP2 RVA 0x295bcb0
const MapDefinition* MapScripts::At(Hash index) const {
    return index < definitions.size() ? &definitions[index] : nullptr;
}

// Linux XP2 RVA 0x2974b70
const MapDefinition* MapScripts::Find(const char* name) const {
    return At(static_cast<Hash>(FindMap(MakeHash(name))));
}

// Linux XP2 RVA 0x29072c0
Id MapScripts::FindMap(Hash key) const {
    if (key < GetCount()) return static_cast<Id>(key);
    const auto found = std::ranges::find(definitions, key, &MapDefinition::type);
    return found == definitions.end() ? -1 : static_cast<Id>(found - definitions.begin());
}

// Linux XP2 RVA 0x2d01a00
bool Generator::pGetMapInitData(MapLua& lua, const MapScripts& scripts, MapParameters& data,
                                Hash index) {
    if (lua.GetGlobal("GetMapInitData") != Global::function) return false;
    const auto* found = scripts.At(static_cast<Hash>(scripts.FindMap(index)));
    if (!found) throw std::logic_error("GetMapInitData requires a valid map definition");
    lua.CallFunction(static_cast<Id>(found->type), 1);
    if (!lua.IsTable()) return false;
    if (auto value = lua.Integer("Width")) data.width = *value;
    if (auto value = lua.Integer("Height")) data.height = *value;
    if (auto value = lua.Boolean("WrapX")) data.wrap_x = *value;
    if (auto value = lua.Boolean("WrapY")) data.wrap_y = *value;
    if (auto value = lua.Integer("TopLatitude")) data.top_latitude = *value;
    if (auto value = lua.Integer("BottomLatitude")) data.bottom_latitude = *value;
    return true;
}

// Linux XP2 RVA 0x2d01940
bool Generator::GetMapInitData(MapParameters& data, Hash size) {
    if (!state) return false;
    const Id index = host->FindMap(size);
    const auto* definition = host->At(static_cast<Hash>(index));
    data.height = definition ? definition->height : 32;
    data.width = definition ? definition->width : 64;
    data.size = static_cast<Hash>(index);
    bool supplied = false;
    host->CallCFunction(*state, [&] {
        supplied = pGetMapInitData(*state, *host, data, static_cast<Hash>(index));
        return true;
    });
    return supplied;
}

static bool call_required(MapLua& lua, std::string_view name) {
    if (lua.GetGlobal(name) == Global::nil) {
        lua.Error(LuaError::missing_entry);
        return false;
    }
    if (lua.CallFunction(std::nullopt, 0)) return true;
    lua.Error(LuaError::call_failed);
    return false;
}

// Linux XP2 RVA 0x2d01d30
bool Generator::pGenerateRandomMap(MapLua& lua) {
    return call_required(lua, "GenerateMap");
}

// Linux XP2 RVA 0x2d01ea0
bool Generator::pSetDefaultAssignedStartingPlots(MapLua& lua) {
    return call_required(lua, "SetDefaultAssignedStartingPlots");
}

bool Generator::run(std::string_view name, bool (*callback)(MapLua&)) {
    if (!game.map_scripts || !state) return false;
    host->LogSeed(name, static_cast<Id>(GetRandom(game).GetSeed()));
    const bool success = host->CallCFunction(*state, [&] { return callback(*state); });
    host->Lock();
    state->CollectGarbage();
    host->Unlock();
    return success;
}

// Linux XP2 RVA 0x2d01c30
bool Generator::GenerateRandomMap() {
    return run("GenerateRandomMap", pGenerateRandomMap);
}

// Linux XP2 RVA 0x2d01da0
bool Generator::AssignStartingPositions() {
    return run("SetDefaultAssignedStartingPlots", pSetDefaultAssignedStartingPlots);
}

// Linux XP2 RVA 0x2d01f70
bool Generator::pGetGameInitialItemsOverrides(MapLua& lua, InitialItemsOverrides& overrides) {
    if (lua.GetGlobal("GetGameInitialItemsOverrides") != Global::function) return false;
    lua.CallFunction(std::nullopt, 1);
    if (!lua.IsTable()) return false;
    const auto read = [&](std::string_view name, InitialItemsOverrides::Flags& flags) {
        for (const auto& [key, value] : lua.Entries(name)) {
            if (key && value && static_cast<Hash>(*key) < flags.size()) flags[*key] = *value;
        }
    };
    read("GrantInitialFreeTechsPerPlayer", overrides.free_techs);
    read("GrantInitialGoldPerPlayer", overrides.gold);
    read("GrantInitialCulturePerPlayer", overrides.culture);
    read("ClearResearchQueuePerPlayer", overrides.clear_research_queue);
    read("GrantInitialUnitsPerPlayer", overrides.units);
    return true;
}

// Linux XP2 RVA 0x2d01f10
bool Generator::GetGameInitialItemsOverrides(InitialItemsOverrides& overrides) {
    if (!state) return false;
    bool supplied = false;
    host->CallCFunction(*state, [&] {
        supplied = pGetGameInitialItemsOverrides(*state, overrides);
        return true;
    });
    return supplied;
}

namespace {
// lua_tointeger on a scoped plot yields zero in a numeric coordinate slot.
Id coordinate(const ScriptMap::Argument& arg) {
    const auto* value = std::get_if<Id>(&arg);
    return value ? *value : 0;
}
} // namespace

// Linux XP2 RVA 0x2cc35f0
std::array<Id, 2> ScriptMap::GetGridSize() const {
    return {world.grid.GetGridWidth(), world.grid.GetGridHeight()};
}

// Linux XP2 RVA 0x2cc3640
Id ScriptMap::GetPlotCount() const { return Id(world.grid.GetPlotCount()); }

// Linux XP2 RVA 0x2cc3960
Id ScriptMap::GetLandPlotCount() const { return world.GetLandPlotCount(); }

// Linux XP2 RVA 0x2cc3670
Id ScriptMap::GetResourceCount(Hash key) const { return world.GetResourceCount(key); }

// Linux XP2 RVA 0x2cc36b0
Id ScriptMap::GetLandResourceCount(Hash key) const { return world.GetLandResourceCount(key); }

// Linux XP2 RVA 0x2cc36f0
Id ScriptMap::GetFeatureCount(Hash key) const { return world.GetFeatureCount(key); }

// Linux XP2 RVA 0x2cc3730
const ScriptMap::Plot* ScriptMap::GetPlot(Id x, Id y) const {
    return world.grid.GetPlot(x, y);
}

// Linux XP2 RVA 0x2cc37a0
const ScriptMap::Plot* ScriptMap::GetPlotByIndex(Id index) const {
    return world.grid.GetPlot(index);
}

// Linux XP2 RVA 0x2cc37f0
const ScriptMap::Plot* ScriptMap::GetPlotXY(Arguments args) const {
    const auto read = [&](std::size_t i) { return i < args.size() ? coordinate(args.begin()[i]) : 0; };
    if (args.size() == 2) return world.grid.GetPlotFromDelta({0, 0}, read(0), read(1));
    return world.grid.GetPlotFromDelta({read(0), read(1)}, read(2), read(3));
}

// Linux XP2 RVA 0x2cc3c40
const ScriptMap::Plot* ScriptMap::GetAdjacentPlot(Id x, Id y, Id direction) const {
    return world.grid.GetAdjacentPlot(x, y, direction);
}

// Linux XP2 RVA 0x2cc91b0
bool ScriptMap::GetPlotLocation(Arguments args, PlotCoord& out, Id first, Id trailing, Id* next) const {
    const auto count = std::ssize(args) + 1 - first - trailing;
    if (next) *next = first;
    if (first < 1 || trailing < 0 || count <= 0) return false;
    const auto* value = args.begin() + (first - 1);
    if (const auto* plot = std::get_if<const Plot*>(value)) {
        out = *plot ? (*plot)->GetLocation() : PlotCoord{-1, -1};
    } else if (count == 1) {
        out = world.grid.GetPlotXY(coordinate(*value));
    } else if (count == 2) {
        out = {coordinate(value[0]), coordinate(value[1])};
        if (next) *next = first + 2;
        return true;
    } else {
        return false;
    }
    if (next) *next = first + 1;
    return true;
}

// Linux XP2 RVA 0x2cc9390
bool ScriptMap::EditPlotInstance(Arguments args, const Plot*& out, Id first, Id trailing, Id* next) const {
    const auto count = std::ssize(args) + 1 - first - trailing;
    if (next) *next = first;
    if (first < 1 || trailing < 0 || (count != 1 && count != 2)) return false;
    const auto* value = args.begin() + (first - 1);
    if (count == 2) {
        out = world.EditPlot(coordinate(value[0]), coordinate(value[1]));
    } else if (const auto* plot = std::get_if<const Plot*>(value)) {
        out = *plot;
    } else {
        out = world.EditPlot(coordinate(*value));
    }
    if (next) *next = first + Id(count);
    return true;
}

// Linux XP2 RVA 0x2ccd900
void ScriptMap::SetTerrainType(Arguments args) {
    const Plot* plot;
    Id next;
    if (!EditPlotInstance(args, plot, 1, 1, &next)) return;
    const auto* type = std::get_if<Id>(args.begin() + (next - 1));
    if (!type) throw std::invalid_argument("expected terrain type");
    world.GetTerrainBuilder().SetTerrainType(plot, *type);
}

// Linux XP2 RVA 0x2cc55a0
void ScriptMap::CalculateAreas() {
    world.GetAreaBuilder().Calculate();
}

// Linux XP2 RVA 0x2cc5580
void ScriptMap::RecalculateAreas() {
    world.GetAreaBuilder().Recalculate();
}

// Linux XP2 RVA 0x2cce4e0
bool ScriptMap::GetFeatureParameters(const FeatureArgument& argument, terrain::FeatureParam& param,
                                     terrain::FeatureCheckOptions& options) {
    const auto* table = std::get_if<FeatureTable>(&argument);
    if (!table) return false;
    if (table->ignore_existing) options.ignore_existing = *table->ignore_existing;
    if (table->check_multi_tiled) options.check_multi_tiled = *table->check_multi_tiled;
    if (table->dont_check_multi_tiled) options.check_multi_tiled = !*table->dont_check_multi_tiled;
    if (table->direction) param.direction = *table->direction;
    if (table->feature) param.type = *table->feature;
    return true;
}

// Linux XP2 RVA 0x2ccdb40
bool ScriptMap::CanHaveFeature(const Plot& p, Id feature, const FeatureArgument& argument) const {
    terrain::FeatureParam param(feature, -1);
    terrain::FeatureCheckOptions options;
    if (!GetFeatureParameters(argument, param, options)) {
        const bool* skip = std::get_if<bool>(&argument);
        options.check_multi_tiled = !GameCore::luaL_optbool(skip ? std::optional{*skip} : std::nullopt, true);
    }
    return world.GetTerrainBuilder().CanHaveFeature(p, param, options);
}

// Linux XP2 RVA 0x2ccdc10
std::optional<std::vector<Id>> ScriptMap::GetFeaturePlacementPlotList(
        const Plot& p, Id feature, const FeatureArgument& argument) const {
    terrain::FeatureParam param(feature, -1);
    terrain::FeatureCheckOptions options;
    GetFeatureParameters(argument, param, options);
    std::vector<Id> plots;
    // XP2 tests the vector length even if the shape search failed.
    (void)world.GetTerrainBuilder().GetFeaturePlacementPlotList(p, param, options, plots);
    if (plots.empty()) return std::nullopt;
    return plots;
}

// Linux XP2 RVA 0x2ccd960
bool ScriptMap::SetFeatureType(const Plot& p, Id feature) {
    return world.GetTerrainBuilder().SetFeatureType(p, feature, -1);
}

// Linux XP2 RVA 0x2ccd9c0
bool ScriptMap::SetMultiPlotFeatureType(const std::vector<Id>* plots, Id feature) {
    if (!plots) return false;
    return world.GetTerrainBuilder().SetMultiTiledFeatureType(*plots, terrain::FeatureParam(feature));
}

// Linux XP2 RVA 0x2ccdd40
Id ScriptMap::GetAdjacentFeatureCount(const Plot* p, Id feature) const {
    Id count = 0;
    if (p) {
        for (Id d = 0; d < 6; ++d) {
            const auto* adjacent = world.grid.GetAdjacentPlot(p->GetLocation(), d);
            if (!adjacent) continue;
            const Id type = world.View(adjacent->index).GetFeature().GetType();
            if (type != -1 && type == feature) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2ccadf0
Id ScriptMap::CanHaveResource(const Plot& p, Hash key, const std::function<void(bool)>& push_boolean) const {
    const auto& rows = world.build.yields.defs.resources;
    Id type = Id(key);
    if (key >= rows.size()) {
        // DefinitionCollection::Find accepts a hash even below the IsHash threshold.
        auto it = std::ranges::find(rows, key, &plot_yield::Resource::hash);
        if (it == rows.end()) return 1; // The existing Lua stack top becomes the result.
        type = Id(it - rows.begin());
    }
    push_boolean(world.GetResourceBuilder().reveal.CanHaveResource(
        &p, type, false, world.GetTerrainBuilder().land));
    return 1;
}

// Linux XP2 RVA 0x2ccac30
void ScriptMap::SetResourceType(const Plot& p, Hash key, std::optional<Id> quantity) {
    const Id type = trade_operations::Resources{world.build.yields.defs}.GetIndex(key);
    if (type != -1 && !quantity) throw std::invalid_argument("expected resource quantity");
    world.GetResourceBuilder().SetResourceType(p, type, type == -1 ? 0 : *quantity);
}

// Linux XP2 RVA 0x2ccaca0
void ScriptMap::SetResourceCount(const Plot& p, Id quantity) {
    world.GetResourceBuilder().SetResourceCount(p, std::max(quantity, 0));
}

// Linux XP2 RVA 0x2ccada0
void ScriptMap::ChangeResourceCount(const Plot& p, Id delta) {
    world.GetResourceBuilder().ChangeResourceCount(p, delta);
}

// Linux XP2 RVA 0x2ccad10
Id ScriptMap::GetAdjacentResourceCount(Arguments args) const {
    PlotCoord location;
    if (!GetPlotLocation(args, location, 1, 0, nullptr)) return 0;
    Id count = 0;
    for (Id d = 0; d < 6; ++d) {
        if (const auto* adjacent = world.grid.GetAdjacentPlot(location, d))
            count += world.build.tiles.at(adjacent->index).GetResourceCount();
    }
    return count;
}

// Linux XP2 RVA 0x2cd3130
Player* ScriptMap::GetPlayerInstance(std::optional<Id> reference) const {
    if (!world.game.IsPlayerManagerInitialized() || !reference) return nullptr;
    return world.game.EditValidPlayer(*reference);
}

// Linux XP2 RVA 0x2cd2900
std::optional<const ScriptMap::Plot*> ScriptMap::GetStartingPlot(std::optional<Id> reference) const {
    const auto* player = GetPlayerInstance(reference);
    if (!player) return std::nullopt;
    return world.grid.GetPlot(player->GetStartingValues().GetLocation());
}

// Linux XP2 RVA 0x2cd2960
void ScriptMap::SetStartingPlot(std::optional<Id> reference, const Plot& p) {
    if (auto* player = GetPlayerInstance(reference))
        world.game.SetLocation(player->GetID(), p.GetLocation());
}

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>
// XP2 pending 0x2246eb0
c6::initialization::MapScripts::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2246eb0";
}
// XP2 pending 0x2248ab0
c6::initialization::MapScripts::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2248ab0";
}
// XP2 pending 0x22a2660
void c6::initialization::MapScripts::clear() {
    throw "TODO: reconstruct 0x22a2660";
}
// XP2 pending 0x22e40c0
void c6::initialization::MapScripts::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x22e40c0";
}
// XP2 pending 0x22e4110
void c6::initialization::MapScripts::push_back(GameCore::Definition::Map * value) {
    throw "TODO: reconstruct 0x22e4110";
}
// XP2 pending 0x2299890
c6::initialization::MapScripts::iterator c6::initialization::MapScripts::begin() {
    throw "TODO: reconstruct 0x2299890";
}
// XP2 pending 0x22998a0
c6::initialization::MapScripts::iterator c6::initialization::MapScripts::end() {
    throw "TODO: reconstruct 0x22998a0";
}
// XP2 pending 0x2299c90
const GameCore::Definition::Map * c6::initialization::MapScripts::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x2299c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::StartPosInfo
// XP2 pending 0x2d14250
c6::initialization::StartPositions::StartPositions() {
    throw "TODO: reconstruct 0x2d14250";
}
// XP2 pending 0x2d134e0
GameCore::Map::StartPosInfo c6::initialization::StartPositions::None() {
    throw "TODO: reconstruct 0x2d134e0";
}
#endif // XP2 scaffold
