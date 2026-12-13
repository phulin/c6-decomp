#pragma once

#include "c6/initialization.hpp"

#include <span>
#include <string_view>

namespace c6::initialization {

// Map script and initializer entry points share the explicit start tree.
struct StartPositions {
    struct Leader { Hash type; };
    struct Civilization { Hash type; };
    Initializer& game;

    [[nodiscard]] const std::map<Id, StartPosInfo>& GetStartPositions() const;
    [[nodiscard]] static StartPosInfo Info(StartType type);
    [[nodiscard]] static StartPosInfo RandomMajor();
    [[nodiscard]] static StartPosInfo RandomMinor();
    [[nodiscard]] static StartPosInfo PlayerInfo(Id player);
    [[nodiscard]] StartPosInfo Info(Leader) const;
    [[nodiscard]] StartPosInfo Info(Civilization) const;
    [[nodiscard]] Id GetStartPositionCount(Leader) const;
    [[nodiscard]] Id GetStartPositionCount(Civilization) const;
    [[nodiscard]] Id GetStartPositionByIndex(Id index, Leader) const;
    [[nodiscard]] Id GetStartPositionByIndex(Id index, Civilization) const;
    void SetStartPosition(Id plot, Id player);
    void SetStartPosition(Id plot, Leader);
    void SetStartPosition(Id plot, Civilization);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::StartPosInfo
public:
    // XP2 declaration 0x2d14250
    StartPositions();
    // XP2 declaration 0x2d134e0
    static GameCore::Map::StartPosInfo None();
    // No separate body
    bool operator!=(const GameCore::Map::StartPosInfo &) const;
#endif // XP2 scaffold
};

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

    [[nodiscard]] Id FindMap(Hash key) const;

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>
public:
    // XP2 declaration 0x2246eb0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> &&);
    // XP2 declaration 0x2248ab0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2660
    void clear();
    // XP2 declaration 0x22e40c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e4110
    void push_back(GameCore::Definition::Map * value);
    // XP2 declaration 0x2299890
    c6::initialization::MapScripts::iterator begin();
    // No separate body
    c6::initialization::MapScripts::const_iterator begin() const;
    // No separate body
    c6::initialization::MapScripts::const_iterator cbegin() const;
    // XP2 declaration 0x22998a0
    c6::initialization::MapScripts::iterator end();
    // No separate body
    c6::initialization::MapScripts::const_iterator end() const;
    // No separate body
    c6::initialization::MapScripts::const_iterator cend() const;
    // XP2 declaration 0x295bcb0  stock catalog-lookup
    const GameCore::Definition::Map * At(uint32_t index) const;
    // XP2 declaration 0x2299c90
    const GameCore::Definition::Map * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2974b70  stock catalog-lookup
    const GameCore::Definition::Map * Find(const char * t) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e4100
    uint32_t size() const;
    // XP2 declaration 0x295bca0
    uint32_t GetCount() const;
#endif // XP2 scaffold
};

struct Generator {
    Generator(Initializer&, std::string_view path);
    ~Generator();
    Generator(const Generator&) = delete;
    Generator& operator=(const Generator&) = delete;
    [[nodiscard]] bool IsValid() const noexcept;
    static Random& GetRandom(Initializer&) noexcept;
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

#if 0 // XP2 scaffold
// GameCore::Map::Generator
private:
    // No separate body
    Generator(const GameCore::Map::Generator &);
    // No separate body
    GameCore::Map::Generator & operator=(const GameCore::Map::Generator &);
#endif // XP2 scaffold
};

} // namespace c6::initialization
