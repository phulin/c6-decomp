#include "c6/map_generation.hpp"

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

// Linux XP2 RVA 0x29072c0
Id MapScripts::FindMap(Hash key) const {
    if (key < definitions.size()) return static_cast<Id>(key);
    const auto found = std::ranges::find(definitions, key, &MapDefinition::type);
    return found == definitions.end() ? -1 : static_cast<Id>(found - definitions.begin());
}

// Linux XP2 RVA 0x2d01a00
bool Generator::pGetMapInitData(MapLua& lua, const MapScripts& scripts, MapParameters& data,
                                Hash index) {
    if (lua.GetGlobal("GetMapInitData") != Global::function) return false;
    const Id found = scripts.FindMap(index);
    if (found == -1) throw std::logic_error("GetMapInitData requires a valid map definition");
    lua.CallFunction(static_cast<Id>(scripts.definitions[found].type), 1);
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
    data.height = index == -1 ? 32 : host->definitions[index].height;
    data.width = index == -1 ? 64 : host->definitions[index].width;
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

} // namespace c6::initialization
