#pragma once

#include "c6/congress.hpp"
#include "c6/diplomacy.hpp"
#include "c6/eras.hpp"
#include "c6/skip_turn.hpp"

namespace c6::found_city { struct Record; }
namespace c6::stats { struct Stats; }

namespace c6::emergency {

using congress::Int;
using congress::Hash;
using Instance = congress::Emergency;

struct Reward {
    bool success;
    std::string modifier;
};

struct Definition {
    Int duration = 0, lockout = 0;
    Hash trigger = 0, goal_trigger = 0;
    std::optional<bool> hostile{}; // Absent for a missing XP2 row.
    bool no_congress = false;
    bool peace = false, war = false, end_friendship = false;
    bool open_borders = false, shared_visibility = false;
    std::vector<std::string> buffs{};
    std::vector<Reward> rewards{};
    std::string target_requirements{}, member_requirements{};
};

enum class Relation { peace, end_friendship, end_alliance, war, borders, visibility };
enum class Signal { started, ended, rejected, member_lost };
inline constexpr Hash start_event = 0x5a1081ff, member_end = 0x697de853,
                      target_end = 0xe0e14d36, update_event = 0x219c09b6;

struct EmergencySignal {
    Int target, type, start, player;
    Hash event;
    EmergencySignal(Int player, const Instance&, Hash event);
};

struct Modifier {
    Hash id;
    std::string name;
};

struct Effects {
    // Attach requests use the native true flag. The modifier system owns
    // the resulting instances and supplies the snapshot used for removal.
    std::function<void(const Instance&, const std::string&, bool)> attach{};
    std::function<std::vector<Modifier>(const Instance&)> owned{};
    std::function<void(Hash id)> clear{};
    std::function<void(Relation, Int from, Int to, bool enable)> relation{};
    std::function<void(Signal, const Instance&)> dispatch{};
    std::function<void(Int player, Hash kind, const Instance&, Int reason)> notify{};
    std::function<void(Hash kind, Int target, Int type, Int start)> report{};
    std::function<bool(const Instance&, Int player, const std::string&)> requirements{};
};

struct UnitView {
    const movement::Unit& unit;
    const skip_turn::Operations& operations;
};

struct ScoreSource {
    Int type, amount; // Resolved emergency collection index and score amount.
    std::optional<Int> source{}; // Resolved building or district index.
    std::vector<Int> replacements{};
};

struct Manager {
    congress::Manager& congress;
    diplomacy::Manager& diplomacy;
    bool enabled = true;
    eras::Speed speed{};
    std::map<Int, Definition> definitions{};
    std::map<Int, diplomacy::PlayerDiplomacy*> relations{};
    std::set<std::pair<Int, Int>> friendships{};
    std::map<Int, stats::Stats*> stats{};
    std::map<Int, const score::Player*> scores{};
    std::map<Int, Int> teams{};
    std::function<const found_city::Record*(Hash plot)> city_at{};
    std::function<std::optional<Hash>(Int player)> capital_plot{};
    std::function<Int(Int player)> religion_created{};
    std::list<EmergencySignal> signals{};
    Effects effects{};

    // Keep both referenced managers at stable addresses throughout the binding.
    Manager(congress::Manager&, diplomacy::Manager&);
    ~Manager();
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;

    // Initialize a supplied emergency in insertion order, including duration
    // and hostility for the existing Congress ballot implementation.
    Instance& add(Int target, Int type);
    void StartEmergency(Int target, Int type, Int turn, const std::function<void(Instance&)>& setup);
    void ExpandEmergencyInvitees(Instance*);
    void PrepareEmergencyForCongress(Int target, Int type);
    void RejectEmergency(Int player, Int target, Int type);
    void PlayerGlancedAtEmergency(Int player, Instance*);
    void DoTurn(Int turn);
    [[nodiscard]] Int ConfirmEmergency(const Instance*, bool check_goal) const;
    void FillEmergency(Instance*);
    void ApplyEmergency(Instance*);
    void RemoveEmergency(Instance*, bool success, Int turn);
    void ApplyBuffs(Instance*);
    void RemoveBuffs(Instance*);
    void ApplyRewards(Instance*, bool success);
    void ApplyPeace(Instance*);
    void ApplyWar(Instance*);
    void ApplyNotDeclaredFriends(Instance*);
    void ApplyOpenBorders(Instance*);
    void RemoveOpenBorders(Instance*);
    void ApplySharedVis(Instance*);
    void RemoveSharedVis(Instance*);
    void TargetNeedsToLookAtEmergency(Instance*);
    void MembersNeedToLookAtEmergency(Instance*);
    void OnPlayerTurnStarted(Int player);
    void OnPlayerDestroyed(Int player);
    void ApplyFunctionToMatchingEmergencies(Int type, const std::function<void(Instance&)>&);
    void CheckNewReligiousGoal(Int type, Hash event_turn, Int current_turn);
    void CheckReligiousProgress(Instance&, Hash event_turn, Int current_turn);
    void ChangePlayerScore(Int player, Int target, Int type, Int amount);
    void ChangePlayerScore(Int player, Int type, Int amount);
    void ScoreOnMilitaryInEnemyTerritory(const ScoreSource&,
        const std::map<Int, std::vector<UnitView>>& units,
        const std::function<std::optional<Int>(PlotCoord)>& plot_owner);
    void ScoreOnFavorPerTurn(const ScoreSource&);
    void ScoreOnCO2PerTurn(const ScoreSource&, Int worst_last_turn);
    void ScoreOnBadCO2PerTurn(const ScoreSource&);
    void ScoreFromBuilding(const ScoreSource&);
    void ScoreFromDistrict(const ScoreSource&);
};

} // namespace c6::emergency
