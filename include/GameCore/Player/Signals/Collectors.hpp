#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Message/CollectorOr.hpp"
#include "GameCore/Message/Signal.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameCore::AI {
enum class OffTurnProcessingStatus : int { NOT_PROCESSED = 0, PROCESSED_CONTINUE = 1, PROCESSED_STOP = 2 };
}

namespace Simulation {
struct DistrictWork;
}

namespace GameCore::Unit { struct Instance; }

namespace GameCore::Player {

// Per-player signal storage. Non-void collectors start without callbacks.
// Their dispatch policies and external turn-control providers are separate.
struct Signals {
    using Int = std::int32_t;
    using Index = std::uint32_t;
    template<class... Args> using Signal = Simulation::Requirements::Signal<Args...>;
    template<class Signature> using Callbacks = std::vector<std::function<Signature>>;

    using Priority = GameCore::AI::Control::ControlPriority;
    using Status = GameCore::AI::OffTurnProcessingStatus;
    using Units = std::vector<Index>;
    using Any = GameCore::Message::CollectorOr<bool>;

    template<class T> class CollectorFirstValid {
    public:
        using CollectorResult = T;

        // Linux XP2 RVA 0x21a6dc0
        CollectorFirstValid() : m_result(T::Default()) {}
        // Linux XP2 RVA 0x21a6dd0
        const CollectorResult& Result() { return m_result; }
        // Linux XP2 RVA 0x21a6e50
        bool operator()(T res) {
            if (!m_result.IsValid() && res.IsValid()) m_result = res;
            return true;
        }

    private:
        CollectorResult m_result;
    };

    template<class T> struct CollectorSum {
        using CollectorResult = T;
        const CollectorResult& Result() { return m_result; }
        bool operator()(T value) {
            m_result += value;
            return true;
        }
        T m_result{};
    };

    template<class T> class CollectorVector {
    public:
        using CollectorResult = T;

        // Linux XP2 RVA 0x2027340
        CollectorVector() = default;
        // Linux XP2 RVA 0x2027350
        const CollectorResult& Result() { return m_result; }
        // Linux XP2 RVA 0x2027460
        ~CollectorVector() = default;
        // Linux XP2 RVA 0x2027470
        bool operator()(T res) {
            m_result.insert(m_result.end(), res.begin(), res.end());
            return true;
        }

    private:
        CollectorResult m_result;
    };

    class CollectorOne {
    public:
        using CollectorResult = bool;

        CollectorOne();
        const CollectorResult& Result();
        bool operator()(Status res);

    private:
        CollectorResult m_result;
    };

    // Linux XP2 RVA 0x2b34300
    Signals() = default;

    Signal<Int> civic_completed, tech_added;
    Signal<> religion_created, religious_belief_added;
    Signal<GameCore::Unit::Instance*> unit_created;
    Signal<const GameCore::Unit::Instance*> unit_damaged_by;
    Signal<Int, Index> building_created_in_city, district_created_in_city;
    Signal<GameCore::Unit::Instance*, Index> unit_created_in_city;
    Signal<Int, Index> project_advanced;
    GameCore::Message::Signal<void(GameCore::DistrictTypes)> start_district_construction;
    Signal<Simulation::DistrictWork*> district_destroyed;
    Signal<Int, Int> influence_given_to, influence_received_from, era_changed;
    GameCore::Message::Signal<bool(GameCore::UnitTypes), Any> needs_unit_efficiency;
    GameCore::Message::Signal<FixedPoint(YieldTypes), CollectorSum<FixedPoint>> YieldBonus;
    Signal<Int> government_policy_slots_changed;
    GameCore::Message::Signal<Simulation::PlotCoord(GameCore::PlayerTypes, Int), CollectorFirstValid<Simulation::PlotCoord>> request_camp_location;
    GameCore::Message::Signal<Units(Priority, Int, bool, Index), CollectorVector<Units>> request_units;
    GameCore::Message::Signal<bool(Priority), Any> start_new_turn;
    Signal<Int, bool> turn_activate;
    Callbacks<bool(Int)> do_turn;
    Signal<Int> turn_deactivate, turn_end;
    GameCore::Message::Signal<Status(std::function<Status()>), CollectorOne> off_turn_processing;
    GameCore::Message::Signal<bool(GameCore::AI::Control::Handle&), Any> received_new_contract;
    Signal<Index, Int> behavior_tree_notification;
    Signal<Int, Int, Int> changed_diplomatic_state;
    Signal<GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*> unit_event;

    ~Signals();
};

} // namespace GameCore::Player
