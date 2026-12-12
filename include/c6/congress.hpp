#pragma once

#include "c6/growth.hpp"
#include "c6/random.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <span>
#include <string>
#include <tuple>
#include <vector>

namespace c6::world { struct Congress; }
namespace c6::emergency { struct Manager; }

namespace c6::congress {

using Int = std::int32_t;
using Hash = std::uint32_t;
using Slots = std::array<Int, 64>;
struct Manager;

struct Penalty {
    Int divisor = 1, minimum = 0, maximum = 0;
};

struct Rules {
    Economic economic{100};
    Int baseline = 0, suzerain = 0, grievances_start = 0, owned_capital = 0;
    Penalty grievances{}, co2{};
    Int emergency_cost = 0, minimum_special_interval = 0;

    [[nodiscard]] Int GetFavorCostOfVotes(Int votes) const;
    [[nodiscard]] Int GetMaxVoteswithFavor(Int favor) const;
};

enum class Source {
    baseline, extra, suzerain, tourism, policies, buildings, co2, grievances,
    capitals, government, trade, alliances, delegation, embassy
};

struct Favor {
    Int value_q8 = 0;
    std::vector<std::pair<Source, Int>> steps_q8;
};

struct Refund { Int resolution, option, percent; };
struct City { bool original_capital; Int original_owner; bool original_major; };
struct Minor { Int suzerain, bonus; };

struct Player {
    Int id = -1;
    Int favor = 0, favor_earned = 0, entering_favor = 0;
    Int victory_points_q8 = 0, reported_points = 0;
    Int extra_favor = 0, suzerain_multiplier = 0;
    std::map<Int, Int> bonus_percent, slot_favor;
    std::vector<Refund> refunds;

    // Outputs of other player components, in whole units.
    Int tourism = 0, policies = 0, buildings = 0;
    Int trade = 0, alliances = 0, delegation = 0, embassy = 0;
    Int government = -1, government_favor = 0;
    bool anarchy = false;
    std::map<Int, Int> slot_counts, grievances_from;
    std::set<Int> met;
    std::vector<City> cities;
    Int this_co2 = 0, last_co2 = 0;
    std::function<void(Int player, Int delta)> notify_points;
    std::function<void(Int player, Int delta, Int reason)> favor_changed;

    void DoTurn();
    [[nodiscard]] Favor GetDiplomaticFavorPerTurn(const Manager&, bool detailed) const;
    void ChangeDiplomaticFavor(Int amount, Int reason);
    void StoreDiplomaticFavorEnteringCongress();
    [[nodiscard]] Int GetResolutionEffectRefundPercent(Int resolution, Int option) const;
    void ChangeResolutionEffectRefundPercent(Int resolution, Int option, Int amount);
};

struct ResolutionEffect { Int option; std::string modifier; };

struct ResolutionDefinition {
    Int id;
    Hash hash;
    bool injection = false;
    std::optional<Int> earliest{}, latest{}; // Resolved chronology indices.
    bool check_targets = false;
    bool player_target = true;
    std::vector<ResolutionEffect> effects{};
};

// Target methods here cover ResolutionPlayerTarget. Other kinds need a host implementation.
struct PlayerTarget {
    std::array<std::vector<Int>, 64> possible;
    Slots chosen{};
    Int final_target = -1;

    void FindResolutionOptions(const std::vector<Int>& alive);
    void SetPlayerChoiceToDefault(Int player);
    void SetFinalTarget(Hash index);
};

struct Resolution {
    Int type, winner = -1;
    Slots options{}, votes{};
    std::shared_ptr<PlayerTarget> target;

    explicit Resolution(Int type = -1);
    void Copy(const Resolution&);
    void Reset(bool inactive);
    [[nodiscard]] bool IsVotingAllowed(Hash segment) const;
    [[nodiscard]] Int GetPlayerVotes(Int player) const;
    bool SetPlayerVotes(Int player, Int amount);
    [[nodiscard]] Int GetTotalVotes() const;
    [[nodiscard]] Int GetSelectedOption() const;
    [[nodiscard]] Int GetSelectedOption(Int player) const;
    [[nodiscard]] bool DidPlayerChooseWinningTarget(Int player) const;
    void FindResolutionOptions(const Manager&, const ResolutionDefinition&);
    Int CalculateWinningPlayer(const Manager&);
};

struct Discussion {
    Int target = -1, proposer = -1, type = -1;
    std::vector<Int> choices{};
    Int applied_turn = -1, passed = -1;
    Slots votes{};

    [[nodiscard]] bool IsVotingAllowed(Hash segment) const;
    [[nodiscard]] bool HasPlayerInteractedWith(Int player, Hash segment) const;
    [[nodiscard]] Int GetPlayerVotes(Int player) const;
    bool SetPlayerVotes(Int player, Int amount);
};

struct DiscussionDefinition {
    Int id;
    Hash hash;
    Int emergency = -1;
};

struct Emergency {
    Int target = -1, type = -1;
    Int start = -1, end = -1;
    bool complete = false, expired = false;
    std::vector<Int> members{};
    std::optional<Int> adjusted_duration{};
    std::optional<bool> hostile{};
    bool failed = false;
    std::vector<bool> examined{}, goals{};
    Int data_type = -1;
    std::vector<Hash> data{};
    Slots scores{};

    [[nodiscard]] std::span<const Hash> GetData(Int kind) const;
    [[nodiscard]] Hash GetNumMembers() const;
    [[nodiscard]] bool ContainsPlayerID(Int player) const;
    [[nodiscard]] bool HasPlayerExamined(Int player) const;
    void SetPlayerExamined(Int player, bool value);
    [[nodiscard]] bool IsGoalCompleted() const;
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] Int GetTurnsRemaining(Int turn) const;
    [[nodiscard]] Int GetPlayerScore(Int player) const;
    [[nodiscard]] bool IsPlayerInFirstPlace(Int player) const;
    [[nodiscard]] bool IsPlayerInTopScoreBracket(Int player) const;
    [[nodiscard]] bool IsPlayerInBottomScoreBracket(Int player) const;
    [[nodiscard]] Int GetPlayerTier(Int player) const;
};

// Shared with the emergency manager. Expired entries retain their history
// when a new emergency starts for the same target and type.
struct EmergencyStore {
    std::list<Emergency> entries{}, evaluating{};

    using Key = std::tuple<Int, Int, Int>;
    [[nodiscard]] const Emergency* GetEmergency(Int target, Int type) const;
    [[nodiscard]] const Emergency* GetEmergency(Int target, Int type, Int start) const;
    [[nodiscard]] const Emergency* GetEmergency(Key key) const;
    Emergency* EditEmergency(Int target, Int type);
    Emergency* EditEmergency(Int target, Int type, Int start);
    Emergency* EditEmergency(Key key);
    void EditPlayersEmergencies(std::vector<Emergency*>& result, Int player);
    void GetPlayersEmergencies(std::vector<const Emergency*>& result, Int player) const;
    [[nodiscard]] std::vector<const Emergency*> GetPlayersEmergencies(Int player, Int type) const;
    [[nodiscard]] std::vector<const Emergency*> GetPlayersCompletedEmergencies(Int player, Int type) const;
    void GetCurrentEmergencies(std::vector<const Emergency*>& result, Int turn) const;
    void GetPendingEmergencies(std::vector<const Emergency*>& result, Int turn) const;
    Emergency& operator[](std::pair<Int, Int> key);
};

enum class Signal { regular_start, regular_ready, special_start, special_ready, special_event,
                    closed, notify_results, remove_effects, resolved, apply_resolution };

struct Manager {
    Rules rules{};
    bool has_player_manager = true;
    std::map<Int, Player> players;
    std::vector<Int> alive_majors;
    std::vector<Minor> alive_influence;
    Int average_last_co2 = 0;
    Hash segment = 0;
    Int current_turn = 0, chronology = 0, last_regular = -1, last_special = -1;
    std::vector<ResolutionDefinition> definitions;
    std::vector<Resolution> resolutions;
    std::map<Int, Resolution> history;
    std::vector<DiscussionDefinition> discussion_definitions;
    std::vector<Discussion> discussions;
    EmergencyStore emergencies{};
    emergency::Manager* emergency_manager = nullptr; // Borrowed while the manager is attached.

    // nullopt models a failed processor call. A successful empty result removes every entry.
    std::function<std::optional<std::vector<Hash>>(const std::vector<Hash>&)> validate_resolutions;
    std::function<std::optional<std::vector<Int>>(Int resolution, Int player,
                                                 const std::vector<Int>&)> validate_targets;
    std::function<void(Signal, Int)> signal;
    std::function<void(Int target, Int type)> prepare_emergency;
    std::function<void(Int player, Int target, Int type)> reject_emergency;
    std::function<void(Player&, Int)> change_victory_points;
    std::function<void(const std::string& modifier, Int player_target, bool)> attach_modifier;

    [[nodiscard]] Int CalculateSuzerainFavor(Int player) const;
    [[nodiscard]] Int CalculateGrievancesFavor(Int player) const;
    [[nodiscard]] Int CalculateCO2Favor(Int player) const;
    [[nodiscard]] Int CalculateOriginalCapitalFavor(Int player) const;
    void StoreFavorEnteringCongress();
    [[nodiscard]] bool GetWorldCongressHasDiscussions() const;
    [[nodiscard]] bool CanCallSpecialSession(const world::Congress&) const;
    [[nodiscard]] Int GetTurnsUntilNextNormalSession(const world::Congress&) const;
    [[nodiscard]] bool IsInSession() const;
    void OnNewPhaseStarted(Int previous, Random& gameplay);
    void OnPhaseEnded();
    void FindDiscussionInjections(Random&);
    void FindResolutionOptions();

    bool GetResolutionsToVoteOn(std::vector<Int>& result, Int player) const;
    bool GetResolutionsToDecideOn(std::vector<Int>& result, Int player) const;
    bool GetActiveResolutions(std::vector<Int>& result) const;
    bool SubmitResolutionVotes(Int player, Int resolution, Int votes);
    bool SubmitVotes(Int player, const Discussion&, Int votes);
    bool SubmitDiscussionDecision(Int player, Int target, Int discussion, const world::Congress&);
    [[nodiscard]] const Discussion* FindDiscussion(Int player, Int target) const;
    [[nodiscard]] const Emergency* DiscussionToEmergency(const Discussion&) const;
    bool GetDiscussionsToVoteOn(std::vector<const Discussion*>& result,
                                std::vector<Hash>& reasons, Int player) const;
    void GetDiscussionsToApplyThisTurn(std::vector<Discussion*>& result);
    void ApplyDiscussion(Discussion&);
    void ApplyResolution(const Resolution&);
    void RefundVotes(const Discussion&);
    void RefundVotes(const Resolution&);
};

Int RemoveAtRandom(std::vector<Int>& pool, Random& gameplay);

} // namespace c6::congress
