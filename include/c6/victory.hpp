#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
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

using Unsubscribe = std::function<void()>;

class RequirementSet {
public:
    virtual ~RequirementSet() = default;
    virtual std::int32_t GetState() = 0;
    virtual bool IsMet() const = 0;
    virtual bool GetProgress(std::int32_t& current, std::int32_t& total) const = 0;
    virtual Unsubscribe Subscribe(std::function<void(const RequirementSet*)> changed) = 0;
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
