#pragma once

#include "c6/requirements.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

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
};

struct DefeatUnit {
    Id owner;
    Id type;
    std::int32_t damage;
    bool delayed_death = false;
    std::optional<std::int32_t> max_damage{};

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

class PlayerDefaultDefeat {
public:
    // Unit names are in collection-index order. Supply the resolved subject ID.
    bool OnInitialize(Id owner, std::span<const std::string_view> unit_names,
                      DefeatArguments arguments = {});
    [[nodiscard]] std::int32_t Test(const DefeatRoster* subject) const;
    // Bind a copy as the sole member of DEFAULT_DEFEAT_REQUIREMENTS.
    // The host must outlive the leaf and allow unsubscribe during dispatch.
    [[nodiscard]] std::shared_ptr<RequirementSet> Bind(
        DefeatEffects& host, requirements::Object subject = {}) const;

private:
    class Leaf;
    Id owner_ = none;
    bool ignore_units_ = false;
    bool ignore_cities_ = false;
    Id unit_type_ = none;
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

    virtual Unsubscribe SubscribePlayer(std::function<void(const Player&)> added) = 0;
    virtual std::shared_ptr<RequirementSet> GetRequirementSet(Scope scope, Id owner, Id type) = 0;
    virtual const Player* GetValidPlayer(Id player) const = 0;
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

private:
    struct Binding {
        Id owner;
        Id type;
        std::shared_ptr<RequirementSet> set;
        Unsubscribe unsubscribe;
        bool requires_multiple_teams;
    };

    VictoryEffects& effects_;
    bool initialized_ = false;
    Id winning_team_ = none;
    Id winning_victory_ = none;
    Unsubscribe unsubscribe_player_;
    std::vector<bool> enabled_defeats_;
    std::vector<bool> enabled_victories_;
    std::vector<Progress> saved_;
    std::vector<Binding> defeats_;
    std::vector<Binding> victories_;

    void Bind(Scope scope, Id owner, Id type);
    bool MultipleTeams(std::optional<Id> defeated) const;
    static std::shared_ptr<RequirementSet> Lookup(
        const std::vector<Binding>& entries, Id owner, Id type);
};

} // namespace c6::victory
