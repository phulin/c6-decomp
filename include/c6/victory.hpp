#pragma once

#include "c6/geometry.hpp"
#include "c6/requirements.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

namespace c6::initialization { struct Initializer; }
namespace c6::stats { struct Stats; }

namespace c6::victory {

using Id = std::int32_t;
inline constexpr Id none = -1;

// Vector positions are collection indexes. Configuration values have already
// been resolved by type name and converted to bool by the caller.
struct Defeat {
    std::uint32_t type_hash;
    bool enabled_by_default;
    bool global;
    std::optional<bool> configured{};
};

struct Victory {
    std::uint32_t type_hash;
    bool enabled_by_default;
    bool requires_multiple_teams;
    std::optional<bool> configured{};
};

struct Player {
    Id id;
    Id team;
    bool major = true;
    bool valid = true;
    bool barbarian = false;
    bool free_cities = false;
    bool alive = true;
    bool ever_alive = true;
    bool human = false;
    bool minor = !major && !barbarian && !free_cities;
};

struct Progress {
    Id team;
    Id victory;
    std::int32_t current;
    std::int32_t total;
    bool operator==(const Progress&) const = default;
};

using requirements::Unsubscribe;
using requirements::RequirementSet;

struct DefeatCity {
    Id owner;
    bool delayed_death = false;
    PlotCoord location = PlotCoord::Default();
    bool capital = false;
};

struct DefeatUnit {
    Id owner;
    Id type;
    std::int32_t damage;
    bool delayed_death = false;
    std::optional<std::int32_t> max_damage{};
    PlotCoord location = PlotCoord::Default();

    [[nodiscard]] std::int32_t GetMaxDamage(std::int32_t combat_max_hit_points) const;
    [[nodiscard]] bool IsDead(std::int32_t combat_max_hit_points) const;
};

// The player collections include delayed victims until the host removes them.
struct DefeatRoster {
    std::int32_t combat_max_hit_points;
    std::int32_t peak_cities;
    std::int32_t peak_units;
    std::span<const DefeatCity> cities;
    std::span<const DefeatUnit> units;
};

struct DefeatNotice {
    enum class Kind { Known, Unknown, UnknownCityState };
    static constexpr std::uint32_t type = 0x85ace716;
    Id recipient;
    Kind kind;
    PlotCoord location = PlotCoord::Default();
    // Only the known-player variant carries the three additional values.
    Id player = none;
    bool met = false;
    bool remote_war = false;
    bool operator==(const DefeatNotice&) const = default;
};

class DefeatEffects {
public:
    virtual ~DefeatEffects() = default;
    virtual const DefeatRoster* GetRoster(Id subject) const = 0;
    virtual Unsubscribe SubscribeCityDestroyed(std::function<void(const DefeatCity*)> fn) = 0;
    virtual Unsubscribe SubscribeUnitDestroyed(std::function<void(const DefeatUnit*)> fn) = 0;
};

struct DefeatArguments {
    bool ignore_units = false;
    bool ignore_cities = false;
    std::string_view unit_type{};
};

class PlayerDefaultDefeat final : public requirements::SimpleRequirement {
public:
    PlayerDefaultDefeat();
    ~PlayerDefaultDefeat() override;
    using requirements::SimpleRequirement::OnInitialize;
    requirements::State Test() override;
    // Unit names are in collection-index order. Supply the resolved subject ID.
    bool OnInitialize(Id owner, std::span<const std::string_view> unit_names,
                      DefeatArguments arguments = {});
    [[nodiscard]] std::int32_t Test(const DefeatRoster* subject) const;
    // Bind a copy as the sole member of DEFAULT_DEFEAT_REQUIREMENTS.
    // The host must outlive the leaf and allow unsubscribe during dispatch.
    [[nodiscard]] std::shared_ptr<RequirementSet> Bind(
        DefeatEffects& host, requirements::Object subject = {}) const;

private:
    void OnCityDestroyed(const DefeatCity*);
    void OnUnitDestroyed(const DefeatUnit*);
    DefeatEffects* host_ = nullptr;
    Unsubscribe city_, unit_;
    Id owner_ = none;
    bool ignore_units_ = false;
    bool ignore_cities_ = false;
    Id unit_type_ = none;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDefaultDefeat
// Native base: public GameEffects::Requirements::SimpleRequirement
// Native 0x88: bool m_bIgnoreUnits;
// Native 0x89: bool m_bIgnoreCities;
// Native 0x8c: GameCore::UnitTypes m_SettlerType;
// Native 0x90: GameCore::PlayerTypes m_PlayerId;
// Native 0x98: GameCore::Message::Handle m_OnCityDestroyedEventHandle;
// Native 0xa8: GameCore::Message::Handle m_OnUnitDestroyedEventHandle;
public:
    // XP2 declaration 0x237d7f0
    virtual ~PlayerDefaultDefeat();  // virtual slot 0
    // XP2 declaration 0x237d2d0
    static const char * GetTypeName();
    // XP2 declaration 0x237d2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

enum class Scope { Game, Player, Team };
enum class Event : std::uint32_t { TeamWon = 0x1c79a5d4, PlayerDefeated = 0x81a4085d };

// The host supplies ordered views of stable player objects, requirement sets
// and synchronous signal dispatch. It must outlive its manager. A subscription
// must support removal from inside its own callback.
class VictoryEffects {
public:
    virtual ~VictoryEffects() = default;
    std::vector<Defeat> defeats;
    std::vector<Victory> victories;
    bool world_builder = false;
    std::function<void(const DefeatNotice&)> notify_defeat{};

    virtual Unsubscribe SubscribePlayer(std::function<void(const Player&)> added) = 0;
    virtual std::shared_ptr<RequirementSet> GetRequirementSet(Scope scope, Id owner, Id type) = 0;
    virtual const Player* GetValidPlayer(Id player) const = 0;
    virtual const DefeatRoster* GetRoster(Id subject) const = 0;
    virtual std::span<const Player* const> GetAlive() const = 0;
    virtual std::span<const Player* const> GetAliveMajors() const = 0;
    virtual Id GetLocalPlayer() const = 0;
    virtual bool HasMet(Id observer, Id player) const = 0;
    virtual bool IsAtWarWith(Id observer, Id player) const = 0;
    virtual void TeamWon(Id team, Id victory) = 0;
    virtual void PlayerDefeated(Id player, Id defeat) = 0;
    virtual void Report(Event event, Id owner, Id type) = 0;
    virtual void RequestSession(Id player, Id local_player, std::uint32_t statement) = 0;
};

class VictoryManager {
public:
    explicit VictoryManager(VictoryEffects& effects);
    ~VictoryManager();
    VictoryManager(const VictoryManager&) = delete;
    VictoryManager& operator=(const VictoryManager&) = delete;

    bool Initialize();
    [[nodiscard]] bool IsInitialized() const;
    void Uninitialize();
    bool InitializeGlobalDefeats();
    bool InitializePlayer(const Player& player);
    // Resolve the initializer's roster ID through the manager's live player view.
    bool InitializeRosterPlayer(Id id) {
        const auto* player = effects_.GetValidPlayer(id);
        return player && InitializePlayer(*player);
    }
    void CullRequirements();

    // Queries accept collection indexes or type hashes. Handlers take indexes.
    [[nodiscard]] bool IsDefeatEnabled(Id type) const;
    [[nodiscard]] bool IsVictoryEnabled(Id type) const;
    [[nodiscard]] Id GetWinningTeam() const;
    [[nodiscard]] Id GetWinningVictoryType() const;
    [[nodiscard]] std::shared_ptr<RequirementSet> GetDefeatRequirements(Id type, Id player) const;
    [[nodiscard]] std::shared_ptr<RequirementSet> GetVictoryRequirements(Id type, Id team) const;
    [[nodiscard]] bool GetVictoryProgress(Id team, Id type, std::int32_t& current,
                                          std::int32_t& total) const;
    void Fill(std::span<const Id> team_map_order, std::vector<Progress>& out) const;

    bool SetWinningTeam(Id team, Id victory);
    void HandleTeamVictory(Id team, Id victory);
    void HandlePlayerDefeat(Id player, Id defeat);
    void HandleGlobalDefeat(Id defeat);
    void RetirePlayer(Id player);

    struct DefeatRequirement {
        Id owner = none, type = none;
        std::shared_ptr<RequirementSet> set;
        Unsubscribe unsubscribe;
        DefeatRequirement() = default;
        DefeatRequirement(DefeatRequirement&&) noexcept;
        DefeatRequirement& operator=(DefeatRequirement&&) = default;
    };

    struct VictoryRequirement {
        Id owner = none, type = none;
        bool requires_multiple_teams = false;
        std::shared_ptr<RequirementSet> set;
        Unsubscribe unsubscribe;
        VictoryRequirement() = default;
        VictoryRequirement(VictoryRequirement&&) noexcept;
        VictoryRequirement& operator=(VictoryRequirement&&) = default;
    };

    [[nodiscard]] const std::vector<VictoryRequirement>& GetVictoryRequirements() const;

private:
    VictoryEffects& effects_;
    bool initialized_ = false;
    Id winning_team_ = none;
    Id winning_victory_ = none;
    Unsubscribe unsubscribe_player_;
    std::vector<bool> enabled_defeats_;
    std::vector<bool> enabled_victories_;
    std::vector<Progress> saved_;
    std::vector<DefeatRequirement> defeats_;
    std::vector<VictoryRequirement> victories_;

    void Bind(Scope scope, Id owner, Id type);
    bool MultipleTeams(std::optional<Id> defeated) const;
    template<class Binding>
    static std::shared_ptr<RequirementSet> Lookup(
        const std::vector<Binding>& entries, Id owner, Id type);

#if 0 // XP2 scaffold
// GameCore::Game::VictoryManager
public:
    // No separate body
    VictoryManager(const GameCore::Game::VictoryManager &);
    // No separate body
    GameCore::Game::VictoryManager & operator=(const GameCore::Game::VictoryManager &);
    // No separate body
    const c6::victory::VictoryManager::DefeatRequirementVector & GetDefeatRequirements() const;
#endif // XP2 scaffold
};

// Resolved game subject and player begin signal (+0x990). The signal may
// release the last owner of a condition during synchronous dispatch.
class GameTurnMaxReached final : public requirements::SimpleRequirement {
public:
    // Linux XP2 RVA 0x25105e0
    GameTurnMaxReached(const initialization::Initializer* game, requirements::Signal<Id>& begin)
        : game_(game), begin_(begin) {}
    ~GameTurnMaxReached() override;
    bool OnInitialize(const requirements::Parameters&) override;
    [[nodiscard]] requirements::State IsTurnLimitReached() const;
    requirements::State Test() override;
    void OnGameTurnIncremented();

private:
    const initialization::Initializer* game_;
    requirements::Signal<Id>& begin_;
    Unsubscribe unsubscribe_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameTurnMaxReached
public:
    // XP2 declaration 0x237a9b0
    virtual ~GameTurnMaxReached();  // virtual slot 0
    // XP2 declaration 0x237a720
    static const char * GetTypeName();
    // XP2 declaration 0x237a730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a740
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
#endif // XP2 scaffold
};

// Adapt the native constant requirement to the shared leaf interface.
// Cache its raw result once. SimpleRequirement applies definition inversion.
class GameVictoryEnabled final : public requirements::SimpleRequirement {
public:
    GameVictoryEnabled(const VictoryManager* manager, std::uint64_t victory_hash)
        : manager_(manager), hash_(victory_hash) {}
    bool OnInitialize(const requirements::Parameters&) override;
    requirements::State Test() override { return result_; }

private:
    const VictoryManager* manager_;
    std::uint64_t hash_;
    requirements::State result_ = requirements::NeverMet;

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameVictoryEnabled
public:
    // XP2 declaration 0x24350c0
    virtual ~GameVictoryEnabled();  // virtual slot 0
    // XP2 declaration 0x2510df0
    GameVictoryEnabled();
    // XP2 declaration 0x237a9f0
    static const char * GetTypeName();
    // XP2 declaration 0x237aa00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct DiplomaticPoints {
    Id required = 20;
    [[nodiscard]] Id DiplomaticVictoryPointsRequired() const;
};

class TeamDiplomaticVictory final : public requirements::SimpleRequirement {
public:
    // Team is the resolved ITeamInterface result, or none for missing subjects.
    // Linux XP2 RVA 0x2633ed0
    TeamDiplomaticVictory(const initialization::Initializer& game, Id team,
                          requirements::Signal<Id>& begin, const DiplomaticPoints& points)
        : game_(game), team_(team), begin_(begin), points_(points) {}
    ~TeamDiplomaticVictory() override;
    bool OnInitialize(const requirements::Parameters&) override;
    bool GetProgress(Id& current, Id& total) const override;
    requirements::State Test() override;
    void OnDiplomaticVPEarned(Id player);

private:
    const initialization::Initializer& game_;
    Id team_;
    requirements::Signal<Id>& begin_;
    const DiplomaticPoints& points_;
    Unsubscribe unsubscribe_;
    std::optional<Id> LivingPlayerPoints(Id player) const;

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamDiplomaticVictory
public:
    // XP2 declaration 0x23f40d0
    virtual ~TeamDiplomaticVictory();  // virtual slot 0
    // XP2 declaration 0x23f3e40
    static const char * GetTypeName();
    // XP2 declaration 0x23f3e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f4230
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
#endif // XP2 scaffold
};

} // namespace c6::victory

#if 0 // XP2 scaffold
// GameCore::Game::VictoryManager::DefeatRequirement
namespace GameCore::Game {
struct VictoryManager::DefeatRequirement {
public:
    // XP2 declaration 0x2a34a20
    DefeatRequirement();
    // XP2 declaration 0x2a34a60
    ~DefeatRequirement();
    // XP2 declaration 0x2a358d0
    GameCore::Game::VictoryManager::DefeatRequirement & operator=(GameCore::Game::VictoryManager::DefeatRequirement &&);
    GameCore::PlayerTypes PlayerId;  // offset 0x0
    GameCore::DefeatTypes DefeatType;  // offset 0x4
    GameEffects::RequirementSetReference RequirementSet;  // offset 0x8
    GameCore::Message::Handle RequirementSetEventHandle;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::VictoryManager::VictoryRequirement
namespace GameCore::Game {
struct VictoryManager::VictoryRequirement {
public:
    // XP2 declaration 0x2a34a90
    VictoryRequirement();
    // XP2 declaration 0x2a34ae0
    ~VictoryRequirement();
    // XP2 declaration 0x2a35940
    GameCore::Game::VictoryManager::VictoryRequirement & operator=(GameCore::Game::VictoryManager::VictoryRequirement &&);
    GameCore::TeamTypes TeamId;  // offset 0x0
    GameCore::VictoryTypes VictoryType;  // offset 0x4
    bool RequiresMultipleTeams;  // offset 0x8
    GameEffects::RequirementSetReference RequirementSet;  // offset 0x10
    GameCore::Message::Handle RequirementSetEventHandle;  // offset 0x20
};
}
#endif // XP2 scaffold
