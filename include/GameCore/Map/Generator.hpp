#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Initialization/Types.hpp"

#include "Simulation/Initialization/StartPositioner.hpp"
#include <array>
#include <optional>
#include <vector>

#include <span>
#include <string_view>

namespace Simulation::Initialization { struct Initializer; struct MapParameters; }
namespace GameCore::Map {

// Map script and initializer entry points share the explicit start tree.
struct StartPosInfo {
    struct Leader { Simulation::Initialization::Hash type; };
    struct Civilization { Simulation::Initialization::Hash type; };
    Simulation::Initialization::Initializer& game;

    [[nodiscard]] const std::map<Simulation::Initialization::Id, Simulation::Initialization::StartPosInfo>& GetStartPositions() const;
    [[nodiscard]] static Simulation::Initialization::StartPosInfo Info(Simulation::Initialization::StartType type);
    [[nodiscard]] static Simulation::Initialization::StartPosInfo RandomMajor();
    [[nodiscard]] static Simulation::Initialization::StartPosInfo RandomMinor();
    [[nodiscard]] static Simulation::Initialization::StartPosInfo PlayerInfo(Simulation::Initialization::Id player);
    [[nodiscard]] Simulation::Initialization::StartPosInfo Info(Leader) const;
    [[nodiscard]] Simulation::Initialization::StartPosInfo Info(Civilization) const;
    [[nodiscard]] Simulation::Initialization::Id GetStartPositionCount(Leader) const;
    [[nodiscard]] Simulation::Initialization::Id GetStartPositionCount(Civilization) const;
    [[nodiscard]] Simulation::Initialization::Id GetStartPositionByIndex(Simulation::Initialization::Id index, Leader) const;
    [[nodiscard]] Simulation::Initialization::Id GetStartPositionByIndex(Simulation::Initialization::Id index, Civilization) const;
    void SetStartPosition(Simulation::Initialization::Id plot, Simulation::Initialization::Id player);
    void SetStartPosition(Simulation::Initialization::Id plot, Leader);
    void SetStartPosition(Simulation::Initialization::Id plot, Civilization);

public:
    static Simulation::Initialization::StartPosInfo None();
    // XP2 declaration 0x2d14250
    static void Construct();
};

} // namespace GameCore::Map

namespace Simulation::Initialization {

struct MapDefinition {
    Hash type;
    Id width, height;
};

struct InitialItemsOverrides {
    using Flags = std::array<bool, 64>;
    Flags free_techs{}, gold{}, culture{}, clear_research_queue{}, units{};
};

enum class Global { nil, function, other };
enum class LuaError { missing_entry, call_failed };

// Read the last result synchronously. Integer and Boolean return nullopt only
// for nil/absent fields, otherwise the host supplies the Lua conversion.
struct MapLua {
    struct Entry {
        std::optional<Id> numeric_key;
        std::optional<bool> boolean_value;
    };
    virtual ~MapLua() = default;
    virtual Global GetGlobal(std::string_view name) = 0;
    virtual bool CallFunction(std::optional<Id> argument, Id results) = 0;
    virtual void Error(LuaError error) = 0;
    virtual bool IsTable() const = 0;
    virtual std::optional<Id> Integer(std::string_view field) = 0;
    virtual std::optional<bool> Boolean(std::string_view field) = 0;
    // Non-tables produce an empty span. Retain lua_next order and duplicates
    // after numeric conversion. Non-numeric keys and non-booleans are nullopt.
    virtual std::span<const Entry> Entries(std::string_view field) = 0;
    virtual void CollectGarbage() = 0;
};

struct MapScripts {
    std::vector<MapDefinition> definitions;
    virtual ~MapScripts() = default;
    virtual MapLua& CreateLuaThread(std::string_view name, bool flag) = 0;
    virtual bool LoadFile(MapLua&, std::string_view path) = 0;
    virtual void FreeLuaThread(MapLua&) noexcept = 0;
    // The host may reject a protected call before entering its callback.
    virtual bool CallCFunction(MapLua&, const std::function<bool()>& callback) = 0;
    virtual void LogSeed(std::string_view function, Id seed) = 0;
    virtual void Lock() = 0;
    virtual void Unlock() = 0;

    [[nodiscard]] Hash size() const;
    [[nodiscard]] Hash GetCount() const;
    [[nodiscard]] const MapDefinition* At(Hash index) const;
    [[nodiscard]] const MapDefinition* Find(const char* name) const;
    [[nodiscard]] Id FindMap(Hash key) const;

};

struct Generator {
    Generator(Initializer&, std::string_view path);
    ~Generator();
    Generator(const Generator&) = delete;
    Generator& operator=(const Generator&) = delete;
    [[nodiscard]] bool IsValid() const noexcept;
    static GameCore::Random& GetRandom(Initializer&) noexcept;
    static std::optional<Id> GetRandomNumber(Initializer&, std::optional<Id> bound,
                                             std::optional<std::string_view> reason);

    bool GetMapInitData(MapParameters&, Hash size);
    bool GenerateRandomMap();
    bool AssignStartingPositions();
    bool GetGameInitialItemsOverrides(InitialItemsOverrides&);

    // Optional queries return the success flag written through userdata.
    // Required entry points report a Lua error as false to the protected call.
    static bool pGetMapInitData(MapLua&, const MapScripts&, MapParameters&, Hash index);
    static bool pGenerateRandomMap(MapLua&);
    static bool pSetDefaultAssignedStartingPlots(MapLua&);
    static bool pGetGameInitialItemsOverrides(MapLua&, InitialItemsOverrides&);

private:
    bool run(std::string_view name, bool (*callback)(MapLua&));
    Initializer& game;
    MapScripts* host;
    MapLua* state = nullptr;

};

} // namespace Simulation::Initialization
