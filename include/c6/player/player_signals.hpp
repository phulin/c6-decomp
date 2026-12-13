#pragma once

#include "c6/geometry.hpp"
#include "c6/requirements.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Player::Signals
namespace GameCore::Player {
class Signals {
public:
    // XP2 declaration 0x2b4d1d0
    ~Signals();
    GameCore::Message::Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCivicCompleted;  // offset 0x0
    GameCore::Message::Signal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnTechAdded;  // offset 0x18
    GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > OnReligionCreated;  // offset 0x30
    GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > OnReligiousBeliefAdded;  // offset 0x48
    GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitCreated;  // offset 0x60
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitDamagedBy;  // offset 0x78
    GameCore::Message::Signal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnBuildingCreatedInCity;  // offset 0x90
    GameCore::Message::Signal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnDistrictCreatedInCity;  // offset 0xa8
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitCreatedInCity;  // offset 0xc0
    GameCore::Message::Signal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnProjectAdvancedInCity;  // offset 0xd8
    GameCore::Message::Signal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnStartDistrictConstruction;  // offset 0xf0
    GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDistrictDestroyed;  // offset 0x108
    GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnInfluenceGivenTo;  // offset 0x120
    GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnInfluenceReceivedFrom;  // offset 0x138
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerEraChanged;  // offset 0x150
private:
    struct CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >;
    struct CollectorOne;
    struct CollectorSum<FixedPointT<8> >;
    struct CollectorFirstValid<GameCore::PlotCoord>;
public:
    GameCore::Message::Signal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> > NeedsUnitEfficiency;  // offset 0x168
    GameCore::Message::Signal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > > YieldBonus;  // offset 0x180
    GameCore::Message::Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernmentPolicySlotsChanged;  // offset 0x198
    GameCore::Message::Signal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> > RequestCampLocation;  // offset 0x1b0
    GameCore::Message::Signal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > > OnRequestUnits;  // offset 0x1c8
    GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> > OnStartNewTurn;  // offset 0x1e0
    GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnTurnActivate;  // offset 0x1f8
    GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> > OnDoTurn;  // offset 0x210
    GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > OnDoTurnDeactivate;  // offset 0x228
    GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > OnDoTurnEnd;  // offset 0x240
    GameCore::Message::Signal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne> OnOffTurnProcessing;  // offset 0x258
    GameCore::Message::Signal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> > OnReceivedNewContract;  // offset 0x270
    GameCore::Message::Signal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > BehaviorTreeNotification;  // offset 0x288
    GameCore::Message::Signal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > ChangedDiplomaticState;  // offset 0x2a0
    GameCore::Message::Signal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> > OnAiUnitEvent;  // offset 0x2b8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>
namespace GameCore::Player {
struct Signals::CollectorFirstValid<GameCore::PlotCoord> {
public:
    /* template argument T = GameCore::PlotCoord */
    using CollectorResult = GameCore::PlotCoord;
    // XP2 declaration 0x21a6dc0
    CollectorFirstValid();
    // XP2 declaration 0x21a6dd0
    const GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>::CollectorResult & Result();
    // XP2 declaration 0x21a6e50
    bool operator()(GameCore::PlotCoord res);
private:
    GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>::CollectorResult m_result;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Signals::CollectorOne
namespace GameCore::Player {
struct Signals::CollectorOne {
public:
    using CollectorResult = bool;
    // XP2 declaration 0x2026f80
    CollectorOne();
    // XP2 declaration 0x2026f90
    const GameCore::Player::Signals::CollectorOne::CollectorResult & Result();
    // XP2 declaration 0x2027000
    bool operator()(GameCore::AI::OffTurnProcessingStatus res);
private:
    GameCore::Player::Signals::CollectorOne::CollectorResult m_result;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Signals::CollectorSum<FixedPointT<8> >
namespace GameCore::Player {
struct Signals::CollectorSum<FixedPointT<8> > {
public:
    /* template argument T = FixedPointT<8> */
    using CollectorResult = FixedPointT<8>;
    // No separate body
    CollectorSum();
    // No separate body
    const GameCore::Player::Signals::CollectorSum<FixedPointT<8> >::CollectorResult & Result();
    // No separate body
    bool operator()(FixedPointT<8>);
private:
    FixedPointT<8> m_result;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::Player {
struct Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > {
public:
    /* template argument T = Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > */
    // XP2 declaration 0x2027460
    ~CollectorVector();
    using CollectorResult = Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >;
    // XP2 declaration 0x2027340
    CollectorVector();
    // XP2 declaration 0x2027350
    const GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >::CollectorResult & Result();
    // XP2 declaration 0x2027470
    bool operator()(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > res);
private:
    GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >::CollectorResult m_result;  // offset 0x0
};
}
#endif // XP2 scaffold
