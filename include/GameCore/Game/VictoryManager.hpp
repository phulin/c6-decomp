#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Player { struct Stats; }

namespace Simulation::Victory {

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

using Requirements::Unsubscribe;
using Requirements::RequirementSet;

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

}

namespace GameEffects::Requirements {

class PlayerDefaultDefeat final : public SimpleRequirement {
public:
    PlayerDefaultDefeat();
    ~PlayerDefaultDefeat() override;
    using SimpleRequirement::OnInitialize;
    GameEffects::RequirementState Test() override;
    // Unit names are in collection-index order. Supply the resolved subject ID.
    bool OnInitialize(Simulation::Victory::Id owner, std::span<const std::string_view> unit_names,
                      Simulation::Victory::DefeatArguments arguments = {});
    [[nodiscard]] std::int32_t Test(const Simulation::Victory::DefeatRoster* subject) const;
    // Bind a copy as the sole member of DEFAULT_DEFEAT_REQUIREMENTS.
    // The host must outlive the leaf and allow unsubscribe during dispatch.
    [[nodiscard]] std::shared_ptr<Simulation::Requirements::RequirementSet> Bind(
        Simulation::Victory::DefeatEffects& host, Simulation::Requirements::Object subject = {}) const;

private:
    void OnCityDestroyed(const Simulation::Victory::DefeatCity*);
    void OnUnitDestroyed(const Simulation::Victory::DefeatUnit*);
    Simulation::Victory::DefeatEffects* host_ = nullptr;
    Simulation::Victory::Unsubscribe city_, unit_;
    Simulation::Victory::Id owner_ = Simulation::Victory::none;
    bool ignore_units_ = false;
    bool ignore_cities_ = false;
    Simulation::Victory::Id unit_type_ = Simulation::Victory::none;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

namespace Simulation::Victory {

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

}

namespace GameCore::Game {

class VictoryManager {
public:
    explicit VictoryManager(Simulation::Victory::VictoryEffects& effects);
    ~VictoryManager();
    VictoryManager(const VictoryManager&) = delete;
    VictoryManager& operator=(const VictoryManager&) = delete;

    bool Initialize();
    [[nodiscard]] bool IsInitialized() const;
    void Uninitialize();
    bool InitializeGlobalDefeats();
    bool InitializePlayer(const Simulation::Victory::Player& player);
    // Resolve the initializer's roster ID through the manager's live player view.
    bool InitializeRosterPlayer(Simulation::Victory::Id id) {
        const auto* player = effects_.GetValidPlayer(id);
        return player && InitializePlayer(*player);
    }
    void CullRequirements();

    // Queries accept collection indexes or type hashes. Handlers take indexes.
    [[nodiscard]] bool IsDefeatEnabled(Simulation::Victory::Id type) const;
    [[nodiscard]] bool IsVictoryEnabled(Simulation::Victory::Id type) const;
    [[nodiscard]] Simulation::Victory::Id GetWinningTeam() const;
    [[nodiscard]] Simulation::Victory::Id GetWinningVictoryType() const;
    [[nodiscard]] std::shared_ptr<Simulation::Requirements::RequirementSet> GetDefeatRequirements(Simulation::Victory::Id type, Simulation::Victory::Id player) const;
    [[nodiscard]] std::shared_ptr<Simulation::Requirements::RequirementSet> GetVictoryRequirements(Simulation::Victory::Id type, Simulation::Victory::Id team) const;
    [[nodiscard]] bool GetVictoryProgress(Simulation::Victory::Id team, Simulation::Victory::Id type, std::int32_t& current,
                                          std::int32_t& total) const;
    void Fill(std::span<const Simulation::Victory::Id> team_map_order, std::vector<Simulation::Victory::Progress>& out) const;

    bool SetWinningTeam(Simulation::Victory::Id team, Simulation::Victory::Id victory);
    void HandleTeamVictory(Simulation::Victory::Id team, Simulation::Victory::Id victory);
    void HandlePlayerDefeat(Simulation::Victory::Id player, Simulation::Victory::Id defeat);
    void HandleGlobalDefeat(Simulation::Victory::Id defeat);
    void RetirePlayer(Simulation::Victory::Id player);

    struct DefeatRequirement {
        Simulation::Victory::Id owner = Simulation::Victory::none, type = Simulation::Victory::none;
        std::shared_ptr<Simulation::Requirements::RequirementSet> set;
        Simulation::Victory::Unsubscribe unsubscribe;
        DefeatRequirement() = default;
        DefeatRequirement(DefeatRequirement&&) noexcept;
        DefeatRequirement& operator=(DefeatRequirement&&) = default;

    public:
        // XP2 declaration 0x2a34a20
        static void Construct();
        // XP2 declaration 0x2a34a60
        void Destruct();
        // XP2 declaration 0x2a358d0
        VictoryManager::DefeatRequirement & Assign(VictoryManager::DefeatRequirement &&);
    };

    struct VictoryRequirement {
        Simulation::Victory::Id owner = Simulation::Victory::none, type = Simulation::Victory::none;
        bool requires_multiple_teams = false;
        std::shared_ptr<Simulation::Requirements::RequirementSet> set;
        Simulation::Victory::Unsubscribe unsubscribe;
        VictoryRequirement() = default;
        VictoryRequirement(VictoryRequirement&&) noexcept;
        VictoryRequirement& operator=(VictoryRequirement&&) = default;

    public:
        // XP2 declaration 0x2a34a90
        static void Construct();
        // XP2 declaration 0x2a34ae0
        void Destruct();
        // XP2 declaration 0x2a35940
        VictoryManager::VictoryRequirement & Assign(VictoryManager::VictoryRequirement &&);
    };

    [[nodiscard]] const std::vector<VictoryRequirement>& GetVictoryRequirements() const;

private:
    Simulation::Victory::VictoryEffects& effects_;
    bool initialized_ = false;
    Simulation::Victory::Id winning_team_ = Simulation::Victory::none;
    Simulation::Victory::Id winning_victory_ = Simulation::Victory::none;
    Simulation::Victory::Unsubscribe unsubscribe_player_;
    std::vector<bool> enabled_defeats_;
    std::vector<bool> enabled_victories_;
    std::vector<Simulation::Victory::Progress> saved_;
    std::vector<DefeatRequirement> defeats_;
    std::vector<VictoryRequirement> victories_;

    void Bind(Simulation::Victory::Scope scope, Simulation::Victory::Id owner, Simulation::Victory::Id type);
    bool MultipleTeams(std::optional<Simulation::Victory::Id> defeated) const;
    template<class Binding>
    static std::shared_ptr<Simulation::Requirements::RequirementSet> Lookup(
        const std::vector<Binding>& entries, Simulation::Victory::Id owner, Simulation::Victory::Id type);

public:

};

} // namespace GameCore::Game

namespace GameEffects::Requirements {

// Resolved game subject and player begin signal (+0x990). The signal may
// release the last owner of a condition during synchronous dispatch.
class GameTurnMaxReached final : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25105e0
    GameTurnMaxReached(const Simulation::Initialization::Initializer* game, Simulation::Requirements::Signal<Simulation::Victory::Id>& begin)
        : game_(game), begin_(begin) {}
    ~GameTurnMaxReached() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    [[nodiscard]] GameEffects::RequirementState IsTurnLimitReached() const;
    GameEffects::RequirementState Test() override;
    void OnGameTurnIncremented();

private:
    const Simulation::Initialization::Initializer* game_;
    Simulation::Requirements::Signal<Simulation::Victory::Id>& begin_;
    Simulation::Victory::Unsubscribe unsubscribe_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a740
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

// Adapt the native constant requirement to the shared leaf interface.
// Cache its raw result once. SimpleRequirement applies definition inversion.
// Linux XP2 RVA 0x24350c0
class GameVictoryEnabled final : public SimpleRequirement {
public:
    GameVictoryEnabled(const GameCore::Game::VictoryManager* manager, std::uint64_t victory_hash)
        : manager_(manager), hash_(victory_hash) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override { return result_; }

private:
    const GameCore::Game::VictoryManager* manager_;
    std::uint64_t hash_;
    GameEffects::RequirementState result_ = GameEffects::RequirementState::NeverMet;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2510df0
    static void Construct();
};

} // namespace GameEffects::Requirements

namespace Simulation::Victory {

struct DiplomaticPoints {
    Id required = 20;
    [[nodiscard]] Id DiplomaticVictoryPointsRequired() const;
};

}

namespace GameEffects::Requirements {

class TeamDiplomaticVictory final : public SimpleRequirement {
public:
    // Team is the resolved ITeamInterface result, or none for missing subjects.
    // Linux XP2 RVA 0x2633ed0
    TeamDiplomaticVictory(const Simulation::Initialization::Initializer& game, Simulation::Victory::Id team,
                          Simulation::Requirements::Signal<Simulation::Victory::Id>& begin, const Simulation::Victory::DiplomaticPoints& points)
        : game_(game), team_(team), begin_(begin), points_(points) {}
    ~TeamDiplomaticVictory() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    bool GetProgress(Simulation::Victory::Id& current, Simulation::Victory::Id& total) const override;
    GameEffects::RequirementState Test() override;
    void OnDiplomaticVPEarned(Simulation::Victory::Id player);

private:
    const Simulation::Initialization::Initializer& game_;
    Simulation::Victory::Id team_;
    Simulation::Requirements::Signal<Simulation::Victory::Id>& begin_;
    const Simulation::Victory::DiplomaticPoints& points_;
    Simulation::Victory::Unsubscribe unsubscribe_;
    std::optional<Simulation::Victory::Id> LivingPlayerPoints(Simulation::Victory::Id player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f4230
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

} // namespace GameEffects::Requirements
