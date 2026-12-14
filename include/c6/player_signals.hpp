#pragma once

#include "xp2/types.hpp"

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

public:
    template<class> class CollectorFirstValid;
    template<class> class CollectorVector;
    class CollectorOne;
    // XP2 declaration 0x2b4d1d0
    void Destruct();
};

} // namespace initialization
} // namespace c6

namespace c6::initialization {

template<> class PlayerSignals::CollectorFirstValid<xp2::Type<"GameCore::PlotCoord">> {
public:
    // XP2 declaration 0x21a6dc0
    CollectorFirstValid();
    // XP2 declaration 0x21a6dd0
    // DWARF: const GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>::CollectorResult & Result();
    const xp2::Type<"GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>::CollectorResult"> & Result();
    // XP2 declaration 0x21a6e50
    bool operator()(GameCore::PlotCoord res);
private:
    xp2::Type<"GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>::CollectorResult"> m_result;  // 0x0
};

template<> class PlayerSignals::CollectorVector<xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x2027340
    CollectorVector();
    // XP2 declaration 0x2027350
    // DWARF: const GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >::CollectorResult & Result();
    const xp2::Type<"GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >::CollectorResult"> & Result();
    // XP2 declaration 0x2027460
    ~CollectorVector();
    // XP2 declaration 0x2027470
    // DWARF: bool operator()(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > res);
    bool operator()(xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> res);
private:
    xp2::Type<"GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >::CollectorResult"> m_result;  // 0x0
};

class PlayerSignals::CollectorOne {
public:
    // XP2 declaration 0x2026f80
    CollectorOne();
    // XP2 declaration 0x2026f90
    // DWARF: const GameCore::Player::Signals::CollectorOne::CollectorResult & Result();
    const xp2::Type<"GameCore::Player::Signals::CollectorOne::CollectorResult"> & Result();
    // XP2 declaration 0x2027000
    bool operator()(GameCore::AI::OffTurnProcessingStatus res);
private:
    xp2::Type<"GameCore::Player::Signals::CollectorOne::CollectorResult"> m_result;  // 0x0
};

} // namespace c6::initialization
