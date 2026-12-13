#pragma once

#if 0 // XP2 scaffold
// GameCore::Message::Signal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >
namespace GameCore::Message {
struct Signal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> > : public GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> > {
public:
    /* template argument SignalSignature = GameCore::PlotCoord (GameCore::PlayerTypes, int) */
    /* template argument Collector = GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction;
    // XP2 declaration 0x2b39f80
    Signal(const GameCore::Message::Signal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void () */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x241b270
    Signal(const GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667e20
    Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Barbarian::Instance *, GameCore::TechTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667dc0
    Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Barbarian::Instance *, GameCore::UnitTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667d60
    Signal(const GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::City::Instance *, GameCore::ProjectTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a780
    Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668540
    Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b2c0
    Signal(const GameCore::Message::Signal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26698e0
    Signal(const GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Game::Component::VisualStateSequence, bool &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b9c0
    Signal(const GameCore::Message::Signal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Map::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b960
    Signal(const GameCore::Message::Signal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a8c0
    Signal(const GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance &, GameCore::Player::Instance &, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669f20
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669360
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::Player::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669ce0
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669e00
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::PolicyTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a6a0
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::ResourceTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266aa20
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a860
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266aa80
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, GameCore::TechTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266ab40
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669da0
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Player::Instance *, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b400
    Signal(const GameCore::Message::Signal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668c20
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669960
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b760
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::PlotCoord) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669280
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::ReligionTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669220
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::ResourceTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266bd00
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b900
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, GameCore::UnitTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668a20
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, const GameCore::PlotCoord &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b600
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26695a0
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, int, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26687c0
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlayerTypes, int, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2b3a2e0
    Signal(const GameCore::Message::Signal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlotCoord, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a620
    Signal(const GameCore::Message::Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlotCoord, int, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a5c0
    Signal(const GameCore::Message::Signal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::PlotCoord, unsigned int, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a560
    Signal(const GameCore::Message::Signal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::ProjectTypes, unsigned int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2b39da0
    Signal(const GameCore::Message::Signal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::RandomEventTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669c60
    Signal(const GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669be0
    Signal(const GameCore::Message::Signal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::TeamTypes, GameCore::VictoryTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669a60
    Signal(const GameCore::Message::Signal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::TechTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2b39c80
    Signal(const GameCore::Message::Signal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2667c20
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668f60
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b260
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b4c0
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668740
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b340
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, const GameCore::PlotCoord &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266aec0
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x262a540
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b580
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266afa0
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (GameCore::Unit::Instance *, unsigned int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b460
    Signal(const GameCore::Message::Signal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266bac0
    Signal(const GameCore::Message::Signal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266ae40
    Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::City::Instance *, GameCore::ProjectTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a700
    Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::City::Instance *, GameCore::ResourceTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668600
    Signal(const GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Combat::Results &) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26686e0
    Signal(const GameCore::Message::Signal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Map::Plot::Instance *, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a2e0
    Signal(const GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a3a0
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance &, GameCore::PlayerTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a1a0
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a200
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669020
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance &, int, bool) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a280
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26693c0
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *, const GameCore::Player::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669e60
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a120
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669f80
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a040
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b3a0
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *, int, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a0a0
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Player::Instance *, unsigned int, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26694e0
    Signal(const GameCore::Message::Signal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a9a0
    Signal(const GameCore::Message::Signal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Unit::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b520
    Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668ce0
    Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b1e0
    Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266a340
    Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26680c0
    Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266ace0
    Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Unit::Instance *, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b020
    Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameCore::Unit::Instance *, int, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x266b160
    Signal(const GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x241e7c0
    Signal(const GameCore::Message::Signal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x241d7f0
    Signal(const GameCore::Message::Signal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (int, GameCore::MomentTypes, GameCore::PlayerTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2669720
    Signal(const GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x26696c0
    Signal(const GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (unsigned int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668da0
    Signal(const GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (unsigned int, int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2b3a280
    Signal(const GameCore::Message::Signal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::Signal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message {
struct Signal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : public GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > {
public:
    /* template argument SignalSignature = void (unsigned int, unsigned int) */
    /* template argument Collector = GameCore::Message::SignalBase::CollectorDefault<void> */
    using CallbackFunction = GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction;
    // XP2 declaration 0x2668e00
    Signal(const GameCore::Message::Signal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & method);
};
}
#endif // XP2 scaffold
