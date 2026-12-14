#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Signals {
public:
    template<class> class CollectorFirstValid;
    class CollectorOne;
    template<class> class CollectorVector;
    // XP2 declaration 0x2b4d1d0
    ~Signals();
private:
    xp2::Type<"GameCore::Message::Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCivicCompleted;  // 0x0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnTechAdded;  // 0x18
    xp2::Type<"GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnReligionCreated;  // 0x30
    xp2::Type<"GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnReligiousBeliefAdded;  // 0x48
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitCreated;  // 0x60
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitDamagedBy;  // 0x78
    xp2::Type<"GameCore::Message::Signal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBuildingCreatedInCity;  // 0x90
    xp2::Type<"GameCore::Message::Signal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDistrictCreatedInCity;  // 0xa8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitCreatedInCity;  // 0xc0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnProjectAdvancedInCity;  // 0xd8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnStartDistrictConstruction;  // 0xf0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDistrictDestroyed;  // 0x108
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnInfluenceGivenTo;  // 0x120
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnInfluenceReceivedFrom;  // 0x138
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerEraChanged;  // 0x150
    xp2::Type<"GameCore::Message::Signal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >"> NeedsUnitEfficiency;  // 0x168
    xp2::Type<"GameCore::Message::Signal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >"> YieldBonus;  // 0x180
    xp2::Type<"GameCore::Message::Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGovernmentPolicySlotsChanged;  // 0x198
    xp2::Type<"GameCore::Message::Signal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >"> RequestCampLocation;  // 0x1b0
    xp2::Type<"GameCore::Message::Signal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >"> OnRequestUnits;  // 0x1c8
    xp2::Type<"GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >"> OnStartNewTurn;  // 0x1e0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnTurnActivate;  // 0x1f8
    xp2::Type<"GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >"> OnDoTurn;  // 0x210
    xp2::Type<"GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDoTurnDeactivate;  // 0x228
    xp2::Type<"GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDoTurnEnd;  // 0x240
    xp2::Type<"GameCore::Message::Signal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>"> OnOffTurnProcessing;  // 0x258
    xp2::Type<"GameCore::Message::Signal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >"> OnReceivedNewContract;  // 0x270
    xp2::Type<"GameCore::Message::Signal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> BehaviorTreeNotification;  // 0x288
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> ChangedDiplomaticState;  // 0x2a0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnAiUnitEvent;  // 0x2b8
};

template<> class Signals::CollectorFirstValid<xp2::Type<"GameCore::PlotCoord">> {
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

class Signals::CollectorOne {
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

template<> class Signals::CollectorVector<xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >">> {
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

} // namespace xp2::GameCore::Player
