#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Message/SignalBase/ProtoSignal.hpp"

namespace xp2::GameCore::Message {

template<> class Signal<xp2::Type<"FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> >">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> >">> {
public:
    // XP2 declaration 0x2b39f20
    // DWARF: Signal(const GameCore::Message::Signal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne">> {
public:
    // XP2 declaration 0x2b3a1c0
    // DWARF: Signal(const GameCore::Message::Signal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>">> {
public:
    // XP2 declaration 0x2b39f80
    // DWARF: Signal(const GameCore::Message::Signal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >">> {
public:
    // XP2 declaration 0x2b39fe0
    // DWARF: Signal(const GameCore::Message::Signal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool>">> {
public:
    // XP2 declaration 0x2b3a100
    // DWARF: Signal(const GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool>">> {
public:
    // XP2 declaration 0x2b3a040
    // DWARF: Signal(const GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool>">> {
public:
    // XP2 declaration 0x2b3a220
    // DWARF: Signal(const GameCore::Message::Signal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool>">> {
public:
    // XP2 declaration 0x2b39ec0
    // DWARF: Signal(const GameCore::Message::Signal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x241b270
    // DWARF: Signal(const GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2b3a340
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2b3a160
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2b3a0a0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667b40
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667d00
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667ee0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667e20
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667dc0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667e80
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667d60
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667c80
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667ba0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2b39ce0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668140
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26684e0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668060
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667fa0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668200
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266bd60
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266adc0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a780
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668540
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26681a0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b2c0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2b39c20
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669660
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266ba40
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669800
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26698e0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669860
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26688a0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668840
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2b39e00
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2b39d40
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668d40
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b9c0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26691c0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b960
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668b60
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669100
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669160
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a8c0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26690a0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26699e0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266ac20
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669f20
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669360
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669480
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668680
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2b39e60
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668e80
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668ee0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669ce0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266ad60
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266ac80
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669e00
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b700
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669d40
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a6a0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266aa20
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a860
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266aa80
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266ab40
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669da0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b400
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266aae0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668a80
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668b00
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b680
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26683c0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a420
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669fe0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668bc0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669ae0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26697a0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669540
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668c20
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a920
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669960
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b760
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a7e0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668960
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26689c0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669280
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669220
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667f40
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266bd00
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b900
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668a20
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669600
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668300
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668280
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b600
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a480
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26695a0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26687c0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2b3a2e0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a4e0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a620
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a5c0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a560
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2b39da0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669c60
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669be0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669b60
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266aba0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669a60
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2b39c80
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667c20
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b0a0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668fc0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668f60
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266bc20
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667ae0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b260
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b4c0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266af40
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668740
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b340
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266aec0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x262a540
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b580
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266afa0
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b460
    // DWARF: Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266bac0
    // DWARF: Signal(const GameCore::Message::Signal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266bb40
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266ae40
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668480
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668000
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668420
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a700
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668600
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26685a0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668360
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266bbc0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26686e0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b8a0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b840
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b7e0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b100
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a2e0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a3a0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a1a0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a200
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669020
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a280
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26693c0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2667a60
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266bc80
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669420
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669e60
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669ec0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668900
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a120
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669f80
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a040
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b3a0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a0a0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26694e0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a9a0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b520
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668c80
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668ce0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26692e0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b1e0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266a340
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26680c0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266ace0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b020
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x266b160
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x241e7c0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x241d7f0
    // DWARF: Signal(const GameCore::Message::Signal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x242a7d0
    // DWARF: Signal(const GameCore::Message::Signal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2669720
    // DWARF: Signal(const GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x26696c0
    // DWARF: Signal(const GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x241cde0
    // DWARF: Signal(const GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x241b2d0
    // DWARF: Signal(const GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668da0
    // DWARF: Signal(const GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2b3a280
    // DWARF: Signal(const GameCore::Message::Signal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

template<> class Signal<xp2::Type<"void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::SignalBase::ProtoSignal<xp2::Type<"void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> {
public:
    // XP2 declaration 0x2668e00
    // DWARF: Signal(const GameCore::Message::Signal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
    Signal(const xp2::Type<"GameCore::Message::Signal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method);
};

} // namespace xp2::GameCore::Message
