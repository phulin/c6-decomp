#pragma once

#include "c6/geometry.hpp"
#include "c6/requirements/requirements.hpp"

namespace c6 {
struct DistrictWork;
namespace initialization {
struct StartingUnit;

// Per-player signal storage. Non-void collectors start without callbacks.
// Their dispatch policies and external turn-control providers are separate.
struct PlayerSignals {
    using Int = std::int32_t;
    using Index = std::uint32_t;
    template<class... Args> using Signal = requirements::Signal<Args...>;
    template<class Signature> using Callbacks = std::vector<std::function<Signature>>;

    // Linux XP2 RVA 0x2b34300
    PlayerSignals() = default;

    Signal<Int> civic_completed, tech_added;
    Signal<> religion_created, religious_belief_added;
    Signal<StartingUnit*> unit_created;
    Signal<const StartingUnit*> unit_damaged_by;
    Signal<Int, Index> building_created_in_city, district_created_in_city;
    Signal<StartingUnit*, Index> unit_created_in_city;
    Signal<Int, Index> project_advanced;
    Signal<Int> start_district_construction;
    Signal<DistrictWork*> district_destroyed;
    Signal<Int, Int> influence_given_to, influence_received_from, era_changed;
    Callbacks<bool(Int)> needs_unit_efficiency;
    Callbacks<Int(Int)> yield_bonus_q8;
    Signal<Int> government_policy_slots_changed;
    Callbacks<PlotCoord(Int, Int)> request_camp_location;
    Callbacks<std::vector<Index>(Int, Int, bool, Index)> request_units;
    Callbacks<bool(Int)> start_new_turn;
    Signal<Int, bool> turn_activate;
    Callbacks<bool(Int)> do_turn;
    Signal<Int> turn_deactivate, turn_end;
    Callbacks<Int(std::function<Int()>)> off_turn_processing;
    struct ControlHandle;
    Callbacks<bool(ControlHandle&)> received_new_contract;
    Signal<Index, Int> behavior_tree_notification;
    Signal<Int, Int, Int> changed_diplomatic_state;
    struct ModifierAnalysis;
    Signal<Int, ModifierAnalysis*> unit_event;
};

} // namespace initialization
} // namespace c6
