#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::District { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Player {

class Signals {
    template<class T>
    struct CollectorVector;
    struct CollectorOne;
    template<class T>
    struct CollectorSum;
    template<class T>
    struct CollectorFirstValid;
public:
    GameCore::Message::Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCivicCompleted;
    GameCore::Message::Signal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnTechAdded;
    GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > OnReligionCreated;
    GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > OnReligiousBeliefAdded;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitCreated;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitDamagedBy;
    GameCore::Message::Signal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnBuildingCreatedInCity;
    GameCore::Message::Signal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnDistrictCreatedInCity;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitCreatedInCity;
    GameCore::Message::Signal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnProjectAdvancedInCity;
    GameCore::Message::Signal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnStartDistrictConstruction;
    GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDistrictDestroyed;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnInfluenceGivenTo;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnInfluenceReceivedFrom;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerEraChanged;
private:
    template<class T>
    struct CollectorVector {
        using CollectorResult = T;
    private:
        CollectorResult m_result;
    public:
        // XP2 declaration 0x2027340
        CollectorVector();
        // XP2 declaration 0x2027350
        const CollectorResult & Result();
        // XP2 declaration 0x2027470
        bool operator()(T res);
    };
    struct CollectorOne {
        using CollectorResult = bool;
    private:
        GameCore::Player::Signals::CollectorOne::CollectorResult m_result;
    public:
        // XP2 declaration 0x2026f80
        CollectorOne();
        // XP2 declaration 0x2026f90
        const GameCore::Player::Signals::CollectorOne::CollectorResult & Result();
        // XP2 declaration 0x2027000
        bool operator()(GameCore::AI::OffTurnProcessingStatus res);
    };
    template<class T>
    struct CollectorSum {
        using CollectorResult = T;
    private:
        T m_result;
    public:
        CollectorSum();
        const CollectorResult & Result();
        bool operator()(T);
    };
    template<class T>
    struct CollectorFirstValid {
        using CollectorResult = T;
    private:
        CollectorResult m_result;
    public:
        // XP2 declaration 0x21a6dc0
        CollectorFirstValid();
        // XP2 declaration 0x21a6dd0
        const CollectorResult & Result();
        // XP2 declaration 0x21a6e50
        bool operator()(T res);
    };
public:
    GameCore::Message::Signal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> > NeedsUnitEfficiency;
    GameCore::Message::Signal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > > YieldBonus;
    GameCore::Message::Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernmentPolicySlotsChanged;
    GameCore::Message::Signal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> > RequestCampLocation;
    GameCore::Message::Signal<::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > > > OnRequestUnits;
    GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> > OnStartNewTurn;
    GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnTurnActivate;
    GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> > OnDoTurn;
    GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > OnDoTurnDeactivate;
    GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > OnDoTurnEnd;
    GameCore::Message::Signal<GameCore::AI::OffTurnProcessingStatus (std::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne> OnOffTurnProcessing;
    GameCore::Message::Signal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> > OnReceivedNewContract;
    GameCore::Message::Signal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > BehaviorTreeNotification;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > ChangedDiplomaticState;
    GameCore::Message::Signal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> > OnAiUnitEvent;
};

// Linux XP2 RVA 0x21a6dc0
template<class T>
Signals::CollectorFirstValid<T>::CollectorFirstValid() = default;

// Linux XP2 RVA 0x21a6dd0
template<class T>
auto Signals::CollectorFirstValid<T>::Result() -> const CollectorResult& { return m_result; }

// Linux XP2 RVA 0x21a6e50
template<class T>
bool Signals::CollectorFirstValid<T>::operator()(T res) {
    if (!m_result.IsValid() && res.IsValid()) m_result = res;
    return true;
}

// The implicit destructor releases the ::Types::Vector member.
// Linux XP2 RVA 0x2027460
// Linux XP2 RVA 0x2027340
template<class T>
Signals::CollectorVector<T>::CollectorVector() = default;

// Linux XP2 RVA 0x2027350
template<class T>
auto Signals::CollectorVector<T>::Result() -> const CollectorResult& { return m_result; }

// Linux XP2 RVA 0x2027470
template<class T>
bool Signals::CollectorVector<T>::operator()(T res) {
    m_result.push_back(res.begin(), res.size());
    return true;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2026f80
inline Signals::CollectorOne::CollectorOne()
    : m_result(false) {}

// Linux XP2 RVA 0x2026f90
inline auto Signals::CollectorOne::Result() -> const CollectorResult& { return m_result; }

// Linux XP2 RVA 0x2027000
inline bool Signals::CollectorOne::operator()(AI::OffTurnProcessingStatus res) {
    m_result |= res != AI::OffTurnProcessingStatus::NOT_PROCESSED;
    return res != AI::OffTurnProcessingStatus::PROCESSED_STOP;
}

} // namespace GameCore::Player
