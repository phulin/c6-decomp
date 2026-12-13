#pragma once

#if 0 // XP2 scaffold
// GameCore::Message::Signal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >
namespace GameCore::Message {
struct Signal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > > : public GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > > {
public:
    /* template argument SignalSignature = FixedPointT<8> (GameCore::YieldTypes) */
    /* template argument Collector = GameCore::Player::Signals::CollectorSum<FixedPointT<8> > */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction;
    // XP2 declaration 0x2b39f20
    Signal(const GameCore::Message::Signal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>
namespace GameCore::Message {
struct Signal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne> : public GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne> {
public:
    /* template argument SignalSignature = GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>) */
    /* template argument Collector = GameCore::Player::Signals::CollectorOne */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction;
    // XP2 declaration 0x2b3a1c0
    Signal(const GameCore::Message::Signal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >
namespace GameCore::Message {
struct Signal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > > : public GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > > {
public:
    /* template argument SignalSignature = Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int) */
    /* template argument Collector = GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction;
    // XP2 declaration 0x2b39fe0
    Signal(const GameCore::Message::Signal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >
namespace GameCore::Message {
struct Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> > : public GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> > {
public:
    /* template argument SignalSignature = bool (GameCore::AI::Control::ControlPriority) */
    /* template argument Collector = GameCore::Message::CollectorAnd<bool> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction;
    // XP2 declaration 0x2b3a100
    Signal(const GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >
namespace GameCore::Message {
struct Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> > : public GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> > {
public:
    /* template argument SignalSignature = bool (GameCore::AI::Control::ControlPriority) */
    /* template argument Collector = GameCore::Message::CollectorOr<bool> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction;
    // XP2 declaration 0x2b3a040
    Signal(const GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >
namespace GameCore::Message {
struct Signal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> > : public GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> > {
public:
    /* template argument SignalSignature = bool (GameCore::AI::Control::Handle &) */
    /* template argument Collector = GameCore::Message::CollectorOr<bool> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction;
    // XP2 declaration 0x2b3a220
    Signal(const GameCore::Message::Signal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >
namespace GameCore::Message {
struct Signal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> > : public GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> > {
public:
    /* template argument SignalSignature = bool (GameCore::UnitTypes) */
    /* template argument Collector = GameCore::Message::CollectorOr<bool> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction;
    // XP2 declaration 0x2b39ec0
    Signal(const GameCore::Message::Signal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2b3a340
    Signal(const GameCore::Message::Signal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::AI::Control::ControlPriority) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2b3a160
    Signal(const GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::AI::Control::ControlPriority, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2b3a0a0
    Signal(const GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Barbarian::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667b40
    Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667d00
    Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667ee0
    Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667e80
    Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Barbarian::Instance *, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667c80
    Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667ba0
    Signal(const GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::BuildingTypes, unsigned int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2b39ce0
    Signal(const GameCore::Message::Signal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::City::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668140
    Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26684e0
    Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::City::Instance *, GameCore::BuildingTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668060
    Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667fa0
    Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::City::Instance *, GameCore::ContinentTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668200
    Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::City::Instance *, GameCore::GreatWorkTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266bd60
    Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::City::Instance *, GameCore::Player::Instance &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266adc0
    Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::City::Instance *, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26681a0
    Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::CivicTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2b39c20
    Signal(const GameCore::Message::Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::CommemorationTypes, GameCore::PlayerTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669660
    Signal(const GameCore::Message::Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Configuration::MapSourceTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266ba40
    Signal(const GameCore::Message::Signal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Congress::Manager &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669800
    Signal(const GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669860
    Signal(const GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::District::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26688a0
    Signal(const GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::District::Instance *, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668840
    Signal(const GameCore::Message::Signal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::DistrictTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2b39e00
    Signal(const GameCore::Message::Signal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::DistrictTypes, unsigned int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2b39d40
    Signal(const GameCore::Message::Signal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::EraTypes, GameCore::EraTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668d40
    Signal(const GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26691c0
    Signal(const GameCore::Message::Signal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668b60
    Signal(const GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669100
    Signal(const GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669160
    Signal(const GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26690a0
    Signal(const GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26699e0
    Signal(const GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::CityID, GameCore::Player::CityID) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266ac20
    Signal(const GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669480
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::CivicTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668680
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::EraTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2b39e60
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::GovernmentTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668e80
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668ee0
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266ad60
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266ac80
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b700
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669d40
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266aae0
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, FixedPointT<8>) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668a80
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668b00
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::BeliefTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b680
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::City::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26683c0
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a420
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::City::Instance *, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669fe0
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::ContinentTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668bc0
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::DefeatTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669ae0
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26697a0
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669540
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::GreatWorkTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a920
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::PlayerTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a7e0
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668960
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26689c0
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667f40
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669600
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, const GameCore::City::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668300
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668280
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a480
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a4e0
    Signal(const GameCore::Message::Signal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669b60
    Signal(const GameCore::Message::Signal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266aba0
    Signal(const GameCore::Message::Signal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b0a0
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668fc0
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, GameCore::HeroClassTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266bc20
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667ae0
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, const GameCore::City::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266af40
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::City::Instance &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266bb40
    Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::City::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668480
    Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668000
    Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668420
    Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::City::Instance *, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26685a0
    Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::City::Instance *, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668360
    Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::City::Instance *, unsigned int, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266bbc0
    Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Governor::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b8a0
    Signal(const GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b840
    Signal(const GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Governor::Instance *, const GameCore::City::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b7e0
    Signal(const GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b100
    Signal(const GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667a60
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *, GameCore::HeroClassTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266bc80
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669420
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669ec0
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668900
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Unit::Instance *, GameCore::ContinentTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668c80
    Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26692e0
    Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const std::__1::shared_ptr<GameEffects::IModifierObject> &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x242a7d0
    Signal(const GameCore::Message::Signal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (std::__1::shared_ptr<GameEffects::IModifierObject> &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x241cde0
    Signal(const GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x241b2d0
    Signal(const GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold
