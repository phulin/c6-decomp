#pragma once

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2640690
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2670dc0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ede0
    ~ProtoSignal();
    // XP2 declaration 0x263ddf0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2670e20
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x26a5810
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args, GameCore::UnitTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26407f0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26710c0
    ~SignalLink();
    // XP2 declaration 0x2640810
    void Inc_Ref();
    // XP2 declaration 0x2671050
    void Dec_Ref();
    // XP2 declaration 0x2671080
    void Unlink();
    // XP2 declaration 0x2640750
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::TechTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Barbarian::Instance *, GameCore::TechTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::TechTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x263fd20
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2670ab0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ee30
    ~ProtoSignal();
    // XP2 declaration 0x263dc10
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2670b10
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2829ae0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, GameCore::TechTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x263fe80
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2670db0
    ~SignalLink();
    // XP2 declaration 0x263fea0
    void Inc_Ref();
    // XP2 declaration 0x2670d40
    void Dec_Ref();
    // XP2 declaration 0x2670d70
    void Unlink();
    // XP2 declaration 0x263fde0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::UnitTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Barbarian::Instance *, GameCore::UnitTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2640050
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2670850
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ee80
    ~ProtoSignal();
    // XP2 declaration 0x263dcb0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x26708b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x263d6f0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, GameCore::UnitTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26401b0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x263f3b0
    ~SignalLink();
    // XP2 declaration 0x263f2b0
    void Inc_Ref();
    // XP2 declaration 0x263f2e0
    void Dec_Ref();
    // XP2 declaration 0x263f370
    void Unlink();
    // XP2 declaration 0x2640110
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x268b470
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268b3c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c6d0
    ~ProtoSignal();
    // XP2 declaration 0x29c7950
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268b420
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x281fc40
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, const GameCore::Map::Plot::Instance * args, GameCore::WMDTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268b570
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268b7c0
    ~SignalLink();
    // XP2 declaration 0x268b590
    void Inc_Ref();
    // XP2 declaration 0x268b750
    void Dec_Ref();
    // XP2 declaration 0x268b780
    void Unlink();
    // XP2 declaration 0x29cd650
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Game::Component::VisualStateSequence, bool &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Game::Component::VisualStateSequence, bool &) */
    using CallbackFunction = std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x268ee90
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268ede0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c040
    ~ProtoSignal();
    // No separate body
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction);
    // XP2 declaration 0x268ee40
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2667880
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Game::Component::VisualStateSequence args, bool & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268ef90
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268f1e0
    ~SignalLink();
    // XP2 declaration 0x268efb0
    void Inc_Ref();
    // XP2 declaration 0x268f170
    void Dec_Ref();
    // XP2 declaration 0x268f1a0
    void Unlink();
    // No separate body
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction &);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2080860
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2680840
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d670
    ~ProtoSignal();
    // XP2 declaration 0x206e760
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x206d540
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2ab6cb0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args, GameCore::WarTypes args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x20809c0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x207f770
    ~SignalLink();
    // XP2 declaration 0x20809e0
    void Inc_Ref();
    // XP2 declaration 0x207f700
    void Dec_Ref();
    // XP2 declaration 0x207f730
    void Unlink();
    // XP2 declaration 0x2080920
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::TechTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::TechTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x251c720
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2687580
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cc70
    ~ProtoSignal();
    // XP2 declaration 0x2425500
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x26875e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b8e740
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::TechTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x251c880
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2687880
    ~SignalLink();
    // XP2 declaration 0x251c8a0
    void Inc_Ref();
    // XP2 declaration 0x2687810
    void Dec_Ref();
    // XP2 declaration 0x2687840
    void Unlink();
    // XP2 declaration 0x251c7e0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::UnitTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::UnitTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x265ea10
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2676920
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e4d0
    ~ProtoSignal();
    // XP2 declaration 0x265a950
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2676980
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bf54f0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::UnitTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x265eb70
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2676c20
    ~SignalLink();
    // XP2 declaration 0x265eb90
    void Inc_Ref();
    // XP2 declaration 0x2676bb0
    void Dec_Ref();
    // XP2 declaration 0x2676be0
    void Unlink();
    // XP2 declaration 0x265ead0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::TeamTypes, GameCore::VictoryTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::TeamTypes, GameCore::VictoryTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x267eae0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267ea30
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d8a0
    ~ProtoSignal();
    // XP2 declaration 0x2906b60
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267ea90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a34db0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::TeamTypes args, GameCore::VictoryTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x267ebe0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267ee30
    ~SignalLink();
    // XP2 declaration 0x267ec00
    void Inc_Ref();
    // XP2 declaration 0x267edc0
    void Dec_Ref();
    // XP2 declaration 0x267edf0
    void Unlink();
    // XP2 declaration 0x2908e90
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::TechTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::TechTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::TechTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x21911d0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3abb0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x2b3a940
    ~ProtoSignal();
    // XP2 declaration 0x218a120
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2189c30
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b8e6b0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::TechTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2191330
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2190a90
    ~SignalLink();
    // XP2 declaration 0x2191350
    void Inc_Ref();
    // XP2 declaration 0x2190a20
    void Dec_Ref();
    // XP2 declaration 0x2190a50
    void Unlink();
    // XP2 declaration 0x2191290
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25b4630
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2679420
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e0c0
    ~ProtoSignal();
    // XP2 declaration 0x2429cf0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2679480
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x29d4350
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args, GameCore::YieldTypes args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25b4790
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2679720
    ~SignalLink();
    // XP2 declaration 0x25b47b0
    void Inc_Ref();
    // XP2 declaration 0x26796b0
    void Dec_Ref();
    // XP2 declaration 0x26796e0
    void Unlink();
    // XP2 declaration 0x25b46f0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2559d10
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268b050
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c770
    ~ProtoSignal();
    // XP2 declaration 0x2427900
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268b0b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c2c5f0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::UnitAbilityTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2559e70
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268b350
    ~SignalLink();
    // XP2 declaration 0x2559e90
    void Inc_Ref();
    // XP2 declaration 0x268b2e0
    void Dec_Ref();
    // XP2 declaration 0x268b310
    void Unlink();
    // XP2 declaration 0x2559dd0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25370f0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268c2d0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c540
    ~ProtoSignal();
    // XP2 declaration 0x24265b0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268c330
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c19140
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::UnitPromotionTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2537250
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268c5d0
    ~SignalLink();
    // XP2 declaration 0x2537270
    void Inc_Ref();
    // XP2 declaration 0x268c560
    void Dec_Ref();
    // XP2 declaration 0x268c590
    void Unlink();
    // XP2 declaration 0x25371b0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2111d30
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268b7d0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c680
    ~ProtoSignal();
    // XP2 declaration 0x2103610
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x21035d0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2db9e10
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args, GameCore::WMDTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2111e90
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2111d20
    ~SignalLink();
    // XP2 declaration 0x2111eb0
    void Inc_Ref();
    // XP2 declaration 0x2111cb0
    void Dec_Ref();
    // XP2 declaration 0x2111ce0
    void Unlink();
    // XP2 declaration 0x2111df0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2645f30
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26818c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d490
    ~ProtoSignal();
    // XP2 declaration 0x26457d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2681920
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28e0ee0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, const GameCore::PlotCoord & args, GameCore::WMDTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2646090
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2681bc0
    ~SignalLink();
    // XP2 declaration 0x26460b0
    void Inc_Ref();
    // XP2 declaration 0x2681b50
    void Dec_Ref();
    // XP2 declaration 0x2681b80
    void Unlink();
    // XP2 declaration 0x2645ff0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold
