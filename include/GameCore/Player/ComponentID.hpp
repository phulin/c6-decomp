#pragma once

#include <cstdint>

class AutoVariableString;
namespace GameCore {
enum class PlayerTypes : int;
using IDType = unsigned int;
}

namespace GameCore::Player {

// The original union overlays the fields with a uint64. Pack and unpack
// explicitly to keep the same alignment without reading an inactive member.
struct ComponentID {
private:
    using IDType = GameCore::IDType;
protected:
    alignas(std::uint64_t) std::int16_t m_eOwner;
    std::int16_t m_eType;
    IDType m_nID;
public:
    enum Type : int {
        UNDEFINED = 0,
        UNIT = 1,
        CITY = 2,
        DISTRICT = 3,
        GAME = 4,
        GAME_CULTURE = 5,
        GAME_DIPLOMACY = 6,
        GAME_GREATPEOPLE = 7,
        GAME_QUESTMANAGER = 8,
        GAME_RELIGION = 9,
        GAME_STATS = 10,
        GAME_TRADEMANAGER = 11,
        GAME_TRADEGRAPH = 12,
        GAME_TRADEEDGE = 13,
        GAME_GOSSIP = 14,
        GAME_HISTORYMANAGER = 15,
        MAP_INSTANCE = 16,
        OBJECTPAIRING_MANAGER = 17,
        PLAYER = 18,
        PLAYER_BONUSES = 19,
        PLAYER_ERAS = 20,
        PLAYER_CITIES = 21,
        PLAYER_CITYNAMEMANAGER = 22,
        PLAYER_CULTURE = 23,
        PLAYER_DIPLOMACY = 24,
        PLAYER_DISTRICTS = 25,
        PLAYER_ESPIONAGE = 26,
        PLAYER_GOODYHUT = 27,
        PLAYER_GPPOINTS = 28,
        PLAYER_INFLUENCE = 29,
        PLAYER_QUESTS = 30,
        PLAYER_RELIGION = 31,
        PLAYER_RESOURCES = 32,
        PLAYER_STATS = 33,
        PLAYER_TECHS = 34,
        PLAYER_TRADE = 35,
        PLAYER_TREASURY = 36,
        PLAYER_VISIBILITY = 37,
        PLAYER_NOTIFICATION = 38,
        PLAYER_NOTIFICATION_LIST = 39,
        PLAYER_UNITS = 40,
        PLAYER_WMDS = 41,
        PLAYER_IMPROVEMENTS = 42,
        PLAYER_CULTURALIDENTITY = 43,
        FORMATION = 44,
        DIPLOMACY = 45,
        AI_GLOBALAI = 46,
        AI_CULTURE = 47,
        AI_DIPLOMACY = 48,
        AI_ECONOMIC = 49,
        AI_ESPIONAGE = 50,
        AI_FLAVORMANAGER = 51,
        AI_GOVERNORS = 52,
        AI_GRANDSTRATEGIC = 53,
        AI_HOMELAND = 54,
        AI_MILITARY = 55,
        AI_OPERATION = 56,
        AI_RELIGION = 57,
        AI_RESEARCH = 58,
        AI_TACTICAL = 59,
        AI_TARGETS = 60,
        AI_UNIT_PLANNING_MANAGER = 61,
        AI_BEHAVIORTREE_MANAGER = 62,
        AI_BEHAVIORTREE = 63,
        AI_CONTROL_MANAGER = 64,
        AI_INFLUENCEMAP = 65,
        AI_CONTRACT = 66,
        AI_CITYBUILD = 67,
        BARBARIAN_MANAGER = 68,
        MODIFIER_DYNAMIC = 69,
        IMPROVEMENT = 70,
        GAME_NAMEMANAGER = 71,
        GAME_NATIONALPARKS = 72,
        PLAYER_MANAGER = 73,
        GAME_CONFIGURATION = 74,
        MAP_CONFIGURATION = 75,
        PLAYER_CONFIGURATION = 76,
        GOVERNOR = 77,
        MAP_PLOT = 78,
        GAME_CLIMATE = 79,
        GAME_RANDOM_EVENTS = 80,
        GAME_TECHS = 81,
        GAME_STORM = 82,
        GAME_DROUGHT = 83,
        PLAYER_CONGRESS = 84,
        WORLD_CONGRESS = 85,
        GAME_ECONOMIC = 86,
        GAME_FIRE = 87,
        GAME_ONEOFF_EVENT = 88,
        GAME_SECRETSOCIETIESMANAGER = 89,
        GAME_HEROESMANAGER = 90,
        PLAYER_HEROES = 91,
        BARBARIAN_CLANSMANAGER = 92,
    };
    static constexpr IDType INVALID_ID = UINT32_MAX;

    ComponentID() noexcept;
    ComponentID(PlayerTypes playerID, unsigned int objectID, Type eType) noexcept;
    ComponentID(const ComponentID& rhs) noexcept;
    ComponentID(const ComponentID* prhs) noexcept;
    ComponentID(std::uint64_t newBits) noexcept;
    ComponentID& operator=(const ComponentID& rhs) noexcept;

    [[nodiscard]] PlayerTypes GetPlayer() const noexcept;
    [[nodiscard]] PlayerTypes GetOwner() const noexcept;
    [[nodiscard]] std::uint32_t GetID() const noexcept;
    void SetOwner(PlayerTypes player) noexcept;
    void SetPlayer(PlayerTypes player) noexcept;
    void SetID(std::uint32_t value) noexcept;
    void SetType(Type kind) noexcept;
    void Set(PlayerTypes player, std::uint32_t value) noexcept;
    void Set(PlayerTypes player, std::uint32_t value, Type kind) noexcept;
    void Reset() noexcept;
    [[nodiscard]] bool IsInvalid() const noexcept;
    [[nodiscard]] bool IsValid() const;
    bool operator==(const ComponentID& rhs) const;
    bool operator!=(const ComponentID& rhs) const;
    bool operator<(const ComponentID& rhs) const;
    [[nodiscard]] Type GetType() const noexcept;
    [[nodiscard]] std::uint64_t GetBits() const noexcept;

    // XP2 declaration 0x2d56260
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

static_assert(sizeof(ComponentID) == 8);

} // namespace GameCore::Player
