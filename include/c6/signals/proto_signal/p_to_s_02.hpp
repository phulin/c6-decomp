#pragma once

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>, GameCore::PlotCoord (GameCore::PlayerTypes, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = GameCore::PlotCoord (GameCore::PlayerTypes, int) */
    using CallbackFunction = std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)>;
    using CollectorResult = GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x283b8a0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3bd30
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> > & operator=(GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> > &&);
    // XP2 declaration 0x2b3a670
    ~ProtoSignal();
    // XP2 declaration 0x28327d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction cb);
    // XP2 declaration 0x2b3bd90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x21a3700
    GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CollectorResult Dispatch(GameCore::PlayerTypes args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x283ba00
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction & cbf);
    // XP2 declaration 0x21a6f30
    ~SignalLink();
    // XP2 declaration 0x21a6de0
    void Inc_Ref();
    // XP2 declaration 0x21a6e20
    void Dec_Ref();
    // XP2 declaration 0x21a6ef0
    void Unlink();
    // XP2 declaration 0x283b960
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void ()>, public GameCore::Message::ISignal {
private:
    /* template argument  = void () */
    using CallbackFunction = std::__1::function<void ()>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2181630
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x243eed0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x241b350
    ~ProtoSignal();
    // XP2 declaration 0x217a010
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2179db0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x241b470
    GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2181790
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2181270
    ~SignalLink();
    // XP2 declaration 0x21817b0
    void Inc_Ref();
    // XP2 declaration 0x2181200
    void Dec_Ref();
    // XP2 declaration 0x2181230
    void Unlink();
    // XP2 declaration 0x21816f0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ProjectTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::City::Instance *, GameCore::ProjectTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::City::Instance *, GameCore::ProjectTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2522e50
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26856c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cef0
    ~ProtoSignal();
    // XP2 declaration 0x2425c90
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2685720
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28604a0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::ProjectTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2522fb0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26859c0
    ~SignalLink();
    // XP2 declaration 0x2522fd0
    void Inc_Ref();
    // XP2 declaration 0x2685950
    void Dec_Ref();
    // XP2 declaration 0x2685980
    void Unlink();
    // XP2 declaration 0x2522f10
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2132fc0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2674450
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e930
    ~ProtoSignal();
    // XP2 declaration 0x21284d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2127820
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28c5470
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::ReligionTypes args, GameCore::ReligionTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2133120
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2131a00
    ~SignalLink();
    // XP2 declaration 0x2133140
    void Inc_Ref();
    // XP2 declaration 0x2131990
    void Dec_Ref();
    // XP2 declaration 0x21319c0
    void Unlink();
    // XP2 declaration 0x2133080
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &) */
    using CallbackFunction = std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x267dd90
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267dce0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d9e0
    ~ProtoSignal();
    // XP2 declaration 0x29f51c0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267dd40
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Congress::Manager &, const GameCore::Congress::Resolution &);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x267de90
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267e0e0
    ~SignalLink();
    // XP2 declaration 0x267deb0
    void Inc_Ref();
    // XP2 declaration 0x267e070
    void Dec_Ref();
    // XP2 declaration 0x267e0a0
    void Unlink();
    // XP2 declaration 0x29f5200
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x253cbb0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2686150
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ce00
    ~ProtoSignal();
    // XP2 declaration 0x2426b30
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x26861b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2d0cb60
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Map::Plot::Instance * args, GameCore::ResourceTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x253cd10
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2686450
    ~SignalLink();
    // XP2 declaration 0x253cd30
    void Inc_Ref();
    // XP2 declaration 0x26863e0
    void Dec_Ref();
    // XP2 declaration 0x2686410
    void Unlink();
    // XP2 declaration 0x253cc70
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance &, GameCore::Player::Instance &, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance &, GameCore::Player::Instance &, int) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25b87b0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2680ea0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d580
    ~ProtoSignal();
    // XP2 declaration 0x2429e60
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2680f00
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2988050
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance & args, GameCore::Player::Instance & args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25b8910
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26811a0
    ~SignalLink();
    // XP2 declaration 0x25b8930
    void Inc_Ref();
    // XP2 declaration 0x2681130
    void Dec_Ref();
    // XP2 declaration 0x2681160
    void Unlink();
    // XP2 declaration 0x25b8870
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2111a70
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267b2f0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266dc60
    ~ProtoSignal();
    // XP2 declaration 0x2103570
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2103530
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x263d8f0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2111bd0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2111a60
    ~SignalLink();
    // XP2 declaration 0x2111bf0
    void Inc_Ref();
    // XP2 declaration 0x21119f0
    void Dec_Ref();
    // XP2 declaration 0x2111a20
    void Unlink();
    // XP2 declaration 0x2111b30
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::Player::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2080530
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2680000
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d620
    ~ProtoSignal();
    // XP2 declaration 0x206e6c0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x206d500
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2988210
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2080690
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x207f6c0
    ~SignalLink();
    // XP2 declaration 0x20806b0
    void Inc_Ref();
    // XP2 declaration 0x207f650
    void Dec_Ref();
    // XP2 declaration 0x207f680
    void Unlink();
    // XP2 declaration 0x20805f0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::PolicyTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::PolicyTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::PolicyTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2627250
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2684f40
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cf90
    ~ProtoSignal();
    // XP2 declaration 0x242ede0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2684fa0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a80440
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::PolicyTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26273b0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2685240
    ~SignalLink();
    // XP2 declaration 0x26273d0
    void Inc_Ref();
    // XP2 declaration 0x26851d0
    void Dec_Ref();
    // XP2 declaration 0x2685200
    void Unlink();
    // XP2 declaration 0x2627310
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::ResourceTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::ResourceTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25295d0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2686d40
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ccc0
    ~ProtoSignal();
    // XP2 declaration 0x24260b0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2686da0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b74870
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::ResourceTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2529730
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2687040
    ~SignalLink();
    // XP2 declaration 0x2529750
    void Inc_Ref();
    // XP2 declaration 0x2686fd0
    void Dec_Ref();
    // XP2 declaration 0x2687000
    void Unlink();
    // XP2 declaration 0x2529690
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2502880
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2685e40
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ce50
    ~ProtoSignal();
    // XP2 declaration 0x2424e70
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2685ea0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b74dd0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::ResourceTypes args, GameCore::ResourceOwnershipTypes args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25029e0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2686140
    ~SignalLink();
    // XP2 declaration 0x2502a00
    void Inc_Ref();
    // XP2 declaration 0x26860d0
    void Dec_Ref();
    // XP2 declaration 0x2686100
    void Unlink();
    // XP2 declaration 0x2502940
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25d4cd0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2687050
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cd10
    ~ProtoSignal();
    // XP2 declaration 0x242a5b0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x26870b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b74e70
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::ResourceTypes args, const GameCore::Map::Plot::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25d4e30
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2687350
    ~SignalLink();
    // XP2 declaration 0x25d4e50
    void Inc_Ref();
    // XP2 declaration 0x26872e0
    void Dec_Ref();
    // XP2 declaration 0x2687310
    void Unlink();
    // XP2 declaration 0x25d4d90
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x26335a0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2680530
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d6c0
    ~ProtoSignal();
    // XP2 declaration 0x2430430
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2680590
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b259b0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2633700
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2680830
    ~SignalLink();
    // XP2 declaration 0x2633720
    void Inc_Ref();
    // XP2 declaration 0x26807c0
    void Dec_Ref();
    // XP2 declaration 0x26807f0
    void Unlink();
    // XP2 declaration 0x2633660
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, int) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x268be10
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268bd60
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c5e0
    ~ProtoSignal();
    // XP2 declaration 0x29c7810
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268bdc0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2421f00
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268bf10
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x24a45f0
    ~SignalLink();
    // XP2 declaration 0x24a44f0
    void Inc_Ref();
    // XP2 declaration 0x24a4520
    void Dec_Ref();
    // XP2 declaration 0x24a45b0
    void Unlink();
    // XP2 declaration 0x29cd410
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2645d20
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26779d0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e340
    ~ProtoSignal();
    // XP2 declaration 0x2645770
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2677a30
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bc56d0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::FeatureTypes args, GameCore::PlotCoord args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2645e80
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2677cd0
    ~SignalLink();
    // XP2 declaration 0x2645ea0
    void Inc_Ref();
    // XP2 declaration 0x2677c60
    void Dec_Ref();
    // XP2 declaration 0x2677c90
    void Unlink();
    // XP2 declaration 0x2645de0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x267e200
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267e150
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d940
    ~ProtoSignal();
    // XP2 declaration 0x29f33e0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267e1b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2dea0d0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::NamedRiverTypes args, GameCore::RandomEventTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x267e300
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267e550
    ~SignalLink();
    // XP2 declaration 0x267e320
    void Inc_Ref();
    // XP2 declaration 0x267e4e0
    void Dec_Ref();
    // XP2 declaration 0x267e510
    void Unlink();
    // XP2 declaration 0x29f3420
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x268d970
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268d8c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c270
    ~ProtoSignal();
    // XP2 declaration 0x2906960
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268d920
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28c5510
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::Player::Instance & args, GameCore::ReligionTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268da70
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268dcc0
    ~SignalLink();
    // XP2 declaration 0x268da90
    void Inc_Ref();
    // XP2 declaration 0x268dc50
    void Dec_Ref();
    // XP2 declaration 0x268dc80
    void Unlink();
    // XP2 declaration 0x2908820
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlotCoord)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::PlotCoord) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2501db0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267ab70
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266de90
    ~ProtoSignal();
    // XP2 declaration 0x2424e00
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267abd0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a09110
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::PlotCoord args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2501f10
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267ae70
    ~SignalLink();
    // XP2 declaration 0x2501f30
    void Inc_Ref();
    // XP2 declaration 0x267ae00
    void Dec_Ref();
    // XP2 declaration 0x267ae30
    void Unlink();
    // XP2 declaration 0x2501e70
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ReligionTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::ReligionTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2181db0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267a950
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c310
    ~ProtoSignal();
    // XP2 declaration 0x217a190
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2179e30
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a17c20
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::ReligionTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2181f10
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x21813d0
    ~SignalLink();
    // XP2 declaration 0x2181f30
    void Inc_Ref();
    // XP2 declaration 0x2181360
    void Dec_Ref();
    // XP2 declaration 0x2181390
    void Unlink();
    // XP2 declaration 0x2181e70
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ResourceTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::ResourceTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2690c20
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2690b70
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266be10
    ~ProtoSignal();
    // XP2 declaration 0x29eed90
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2690bd0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x264cea0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::ResourceTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2690d20
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26549d0
    ~SignalLink();
    // XP2 declaration 0x26548d0
    void Inc_Ref();
    // XP2 declaration 0x2654900
    void Dec_Ref();
    // XP2 declaration 0x2654990
    void Unlink();
    // XP2 declaration 0x29eedd0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25a5920
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268e600
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c130
    ~ProtoSignal();
    // XP2 declaration 0x2429730
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268e660
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2dce870
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::SecretSocietyTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25a5a80
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268e900
    ~SignalLink();
    // XP2 declaration 0x25a5aa0
    void Inc_Ref();
    // XP2 declaration 0x268e890
    void Dec_Ref();
    // XP2 declaration 0x268e8c0
    void Unlink();
    // XP2 declaration 0x25a59e0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::PlotCoord &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, const GameCore::PlotCoord &) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, const GameCore::PlotCoord &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x268cd80
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268ccd0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c3b0
    ~ProtoSignal();
    // XP2 declaration 0x29eb6d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268cd30
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bc5880
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, const GameCore::PlotCoord & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268ce80
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268d0d0
    ~SignalLink();
    // XP2 declaration 0x268cea0
    void Inc_Ref();
    // XP2 declaration 0x268d060
    void Dec_Ref();
    // XP2 declaration 0x268d090
    void Unlink();
    // XP2 declaration 0x29ee240
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, int) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2082750
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267c320
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266dc10
    ~ProtoSignal();
    // XP2 declaration 0x206ed40
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x206d740
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b25c10
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x20828b0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x207fcf0
    ~SignalLink();
    // XP2 declaration 0x20828d0
    void Inc_Ref();
    // XP2 declaration 0x207fc80
    void Dec_Ref();
    // XP2 declaration 0x207fcb0
    void Unlink();
    // XP2 declaration 0x2082810
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, int, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, int, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, int, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x26758a0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26757f0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e700
    ~ProtoSignal();
    // XP2 declaration 0x29f13d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2675850
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b85530
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, int args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26759a0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2675bf0
    ~SignalLink();
    // XP2 declaration 0x26759c0
    void Inc_Ref();
    // XP2 declaration 0x2675b80
    void Dec_Ref();
    // XP2 declaration 0x2675bb0
    void Unlink();
    // XP2 declaration 0x29f1410
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, int, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, int, int) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, int, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2082a80
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3cf10
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x2b3a3a0
    ~ProtoSignal();
    // XP2 declaration 0x206ede0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x206d780
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2097310
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2082be0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x207fda0
    ~SignalLink();
    // XP2 declaration 0x2082c00
    void Inc_Ref();
    // XP2 declaration 0x207fd30
    void Dec_Ref();
    // XP2 declaration 0x207fd60
    void Unlink();
    // XP2 declaration 0x2082b40
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlotCoord, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::PlotCoord, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2684be0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2684b30
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cfe0
    ~ProtoSignal();
    // XP2 declaration 0x2906e20
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2684b90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2df2220
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlotCoord args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2684ce0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2684f30
    ~SignalLink();
    // XP2 declaration 0x2684d00
    void Inc_Ref();
    // XP2 declaration 0x2684ec0
    void Dec_Ref();
    // XP2 declaration 0x2684ef0
    void Unlink();
    // XP2 declaration 0x2909700
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, int, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlotCoord, int, int) */
    using CallbackFunction = std::__1::function<void (GameCore::PlotCoord, int, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2543730
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26847c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d030
    ~ProtoSignal();
    // XP2 declaration 0x2426c60
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2684820
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x29aaa00
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlotCoord args, int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2543890
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2684ac0
    ~SignalLink();
    // XP2 declaration 0x25438b0
    void Inc_Ref();
    // XP2 declaration 0x2684a50
    void Dec_Ref();
    // XP2 declaration 0x2684a80
    void Unlink();
    // XP2 declaration 0x25437f0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, unsigned int, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlotCoord, unsigned int, int) */
    using CallbackFunction = std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2549410
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26844b0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d080
    ~ProtoSignal();
    // XP2 declaration 0x2426e70
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2684510
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2cc9b80
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlotCoord args, unsigned int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2549570
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26847b0
    ~SignalLink();
    // XP2 declaration 0x2549590
    void Inc_Ref();
    // XP2 declaration 0x2684740
    void Dec_Ref();
    // XP2 declaration 0x2684770
    void Unlink();
    // XP2 declaration 0x25494d0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ProjectTypes, unsigned int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::ProjectTypes, unsigned int) */
    using CallbackFunction = std::__1::function<void (GameCore::ProjectTypes, unsigned int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2b03650
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3b210
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x2b3a850
    ~ProtoSignal();
    // XP2 declaration 0x2b02290
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2b3b270
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2860400
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::ProjectTypes args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2b037b0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x28622b0
    ~SignalLink();
    // XP2 declaration 0x28621b0
    void Inc_Ref();
    // XP2 declaration 0x28621e0
    void Dec_Ref();
    // XP2 declaration 0x2862270
    void Unlink();
    // XP2 declaration 0x2b03710
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::RandomEventTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::RandomEventTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::RandomEventTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x267fca0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267fbf0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d760
    ~ProtoSignal();
    // XP2 declaration 0x29f2e10
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267fc50
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x29745d0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::RandomEventTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x267fda0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267fff0
    ~SignalLink();
    // XP2 declaration 0x267fdc0
    void Inc_Ref();
    // XP2 declaration 0x267ff80
    void Dec_Ref();
    // XP2 declaration 0x267ffb0
    void Unlink();
    // XP2 declaration 0x29f2e50
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int) */
    using CallbackFunction = std::__1::function<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x267f830
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267f780
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d7b0
    ~ProtoSignal();
    // XP2 declaration 0x2906d60
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267f7e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a13a90
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::RandomEventTypes args, GameCore::PlayerTypes args, unsigned int args, unsigned int args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x267f930
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267fb80
    ~SignalLink();
    // XP2 declaration 0x267f950
    void Inc_Ref();
    // XP2 declaration 0x267fb10
    void Dec_Ref();
    // XP2 declaration 0x267fb40
    void Unlink();
    // XP2 declaration 0x29094f0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2015570
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x266ff60
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c4a0
    ~ProtoSignal();
    // XP2 declaration 0x200dd50
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x200ddb0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x263d110
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x20156d0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2015820
    ~SignalLink();
    // XP2 declaration 0x20156f0
    void Inc_Ref();
    // XP2 declaration 0x20157b0
    void Dec_Ref();
    // XP2 declaration 0x20157e0
    void Unlink();
    // XP2 declaration 0x2015630
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2675430
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2675380
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e750
    ~ProtoSignal();
    // XP2 declaration 0x29069a0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x26753e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2d99f30
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args, GameCore::Player::Instance & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2675530
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2675780
    ~SignalLink();
    // XP2 declaration 0x2675550
    void Inc_Ref();
    // XP2 declaration 0x2675710
    void Dec_Ref();
    // XP2 declaration 0x2675740
    void Unlink();
    // XP2 declaration 0x29088d0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::PlotCoord &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, const GameCore::PlotCoord &) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x26892b0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2689200
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c9f0
    ~ProtoSignal();
    // XP2 declaration 0x2906ba0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2689260
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2d7e4d0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, const GameCore::PlotCoord & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26893b0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2689600
    ~SignalLink();
    // XP2 declaration 0x26893d0
    void Inc_Ref();
    // XP2 declaration 0x2689590
    void Dec_Ref();
    // XP2 declaration 0x26895c0
    void Unlink();
    // XP2 declaration 0x2908f40
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x24fd950
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x262a5a0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x243d170
    ~ProtoSignal();
    // XP2 declaration 0x2424b30
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x243d230
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2625130
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, const GameCore::PlotCoord & args, const GameCore::PlotCoord & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x24fdab0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x243d2a0
    ~SignalLink();
    // XP2 declaration 0x24fdad0
    void Inc_Ref();
    // XP2 declaration 0x243d200
    void Dec_Ref();
    // XP2 declaration 0x243d1c0
    void Unlink();
    // XP2 declaration 0x24fda10
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x268c910
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268c860
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c450
    ~ProtoSignal();
    // XP2 declaration 0x2906ce0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268c8c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2dca900
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, const GameCore::PlotCoord & args, int args, GameCore::RockBandResultTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268ca10
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268cc60
    ~SignalLink();
    // XP2 declaration 0x268ca30
    void Inc_Ref();
    // XP2 declaration 0x268cbf0
    void Dec_Ref();
    // XP2 declaration 0x268cc20
    void Unlink();
    // XP2 declaration 0x2909390
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, int) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2689980
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26898d0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c950
    ~ProtoSignal();
    // XP2 declaration 0x2906ca0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2689930
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bf1ed0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2689a80
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2689cd0
    ~SignalLink();
    // XP2 declaration 0x2689aa0
    void Inc_Ref();
    // XP2 declaration 0x2689c60
    void Dec_Ref();
    // XP2 declaration 0x2689c90
    void Unlink();
    // XP2 declaration 0x29092e0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, unsigned int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, unsigned int) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, unsigned int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2014bf0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268c0b0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c590
    ~ProtoSignal();
    // XP2 declaration 0x200da80
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x200d960
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x269f080
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2014d50
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x20148b0
    ~SignalLink();
    // XP2 declaration 0x2014d70
    void Inc_Ref();
    // XP2 declaration 0x2014840
    void Dec_Ref();
    // XP2 declaration 0x2014870
    void Unlink();
    // XP2 declaration 0x2014cb0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (bool) */
    using CallbackFunction = std::__1::function<void (bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x268f770
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268f6c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266bfa0
    ~ProtoSignal();
    // XP2 declaration 0x2a5c5c0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268f720
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x26679b0
    GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268f870
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268fac0
    ~SignalLink();
    // XP2 declaration 0x268f890
    void Inc_Ref();
    // XP2 declaration 0x268fa50
    void Dec_Ref();
    // XP2 declaration 0x268fa80
    void Unlink();
    // XP2 declaration 0x2a64820
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool) */
    using CallbackFunction = std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2688e40
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2688d90
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ca40
    ~ProtoSignal();
    // XP2 declaration 0x2906fe0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2688df0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28c8b60
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance & args, GameCore::PlayerTypes args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2688f40
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2689190
    ~SignalLink();
    // XP2 declaration 0x2688f60
    void Inc_Ref();
    // XP2 declaration 0x2689120
    void Dec_Ref();
    // XP2 declaration 0x2689150
    void Unlink();
    // XP2 declaration 0x2909e00
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::ProjectTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::City::Instance *, GameCore::ProjectTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::City::Instance *, GameCore::ProjectTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2685360
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26852b0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cf40
    ~ProtoSignal();
    // XP2 declaration 0x29c6210
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2685310
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x285f6c0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, GameCore::ProjectTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2685460
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26856b0
    ~SignalLink();
    // XP2 declaration 0x2685480
    void Inc_Ref();
    // XP2 declaration 0x2685640
    void Dec_Ref();
    // XP2 declaration 0x2685670
    void Unlink();
    // XP2 declaration 0x29cb740
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::ResourceTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::City::Instance *, GameCore::ResourceTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2674a90
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26749e0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e890
    ~ProtoSignal();
    // XP2 declaration 0x29f0670
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2674a40
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28c0260
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, GameCore::ResourceTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2674b90
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2674de0
    ~SignalLink();
    // XP2 declaration 0x2674bb0
    void Inc_Ref();
    // XP2 declaration 0x2674d70
    void Dec_Ref();
    // XP2 declaration 0x2674da0
    void Unlink();
    // XP2 declaration 0x29f06b0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Combat::Results &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Combat::Results &) */
    using CallbackFunction = std::__1::function<void (const GameCore::Combat::Results &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2110f70
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2675100
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e7a0
    ~ProtoSignal();
    // XP2 declaration 0x21032f0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x21032b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28e0850
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Combat::Results & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x21110d0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2110f60
    ~SignalLink();
    // XP2 declaration 0x21110f0
    void Inc_Ref();
    // XP2 declaration 0x2110ef0
    void Dec_Ref();
    // XP2 declaration 0x2110f20
    void Unlink();
    // XP2 declaration 0x2111030
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Map::Plot::Instance *, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Map::Plot::Instance *, int) */
    using CallbackFunction = std::__1::function<void (const GameCore::Map::Plot::Instance *, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2545260
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2683080
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d260
    ~ProtoSignal();
    // XP2 declaration 0x2426d70
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x26830e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bd3d30
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Map::Plot::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25453c0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2683380
    ~SignalLink();
    // XP2 declaration 0x25453e0
    void Inc_Ref();
    // XP2 declaration 0x2683310
    void Dec_Ref();
    // XP2 declaration 0x2683340
    void Unlink();
    // XP2 declaration 0x2545320
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x26836c0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2683610
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d1c0
    ~ProtoSignal();
    // XP2 declaration 0x2849a10
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2683670
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x281db20
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance & args, GameCore::City::Instance * args, GameCore::Map::Plot::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26837c0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2683a10
    ~SignalLink();
    // XP2 declaration 0x26837e0
    void Inc_Ref();
    // XP2 declaration 0x26839a0
    void Dec_Ref();
    // XP2 declaration 0x26839d0
    void Unlink();
    // XP2 declaration 0x284a460
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::PlayerTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance &, GameCore::PlayerTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance &, GameCore::PlayerTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x26825c0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2682510
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d350
    ~ProtoSignal();
    // XP2 declaration 0x29c7b90
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2682570
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x214f2a0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance & args, GameCore::PlayerTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26826c0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2159b70
    ~SignalLink();
    // XP2 declaration 0x2159a70
    void Inc_Ref();
    // XP2 declaration 0x2159aa0
    void Dec_Ref();
    // XP2 declaration 0x2159b30
    void Unlink();
    // XP2 declaration 0x29cda20
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2682970
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26828c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d300
    ~ProtoSignal();
    // XP2 declaration 0x29c57c0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2682920
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x26ddae0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance & args, GameCore::PlayerTypes args, const char * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2682a70
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2682cc0
    ~SignalLink();
    // XP2 declaration 0x2682a90
    void Inc_Ref();
    // XP2 declaration 0x2682c50
    void Dec_Ref();
    // XP2 declaration 0x2682c80
    void Unlink();
    // XP2 declaration 0x29ca750
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2679b50
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2679aa0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e020
    ~ProtoSignal();
    // XP2 declaration 0x29069e0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2679b00
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b74980
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance & args, GameCore::ResourceTypes args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2679c50
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2679ea0
    ~SignalLink();
    // XP2 declaration 0x2679c70
    void Inc_Ref();
    // XP2 declaration 0x2679e30
    void Dec_Ref();
    // XP2 declaration 0x2679e60
    void Unlink();
    // XP2 declaration 0x2908980
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, int, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance &, int, bool) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance &, int, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2682de0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2682d30
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d2b0
    ~ProtoSignal();
    // XP2 declaration 0x29c76d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2682d90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x21dde00
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance & args, int args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2682ee0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x21de880
    ~SignalLink();
    // XP2 declaration 0x21de780
    void Inc_Ref();
    // XP2 declaration 0x21de7b0
    void Dec_Ref();
    // XP2 declaration 0x21de840
    void Unlink();
    // XP2 declaration 0x29cd1d0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2081cf0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267b510
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ddf0
    ~ProtoSignal();
    // XP2 declaration 0x206eb40
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x206d680
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b350d0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2081e50
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x207fae0
    ~SignalLink();
    // XP2 declaration 0x2081e70
    void Inc_Ref();
    // XP2 declaration 0x207fa70
    void Dec_Ref();
    // XP2 declaration 0x207faa0
    void Unlink();
    // XP2 declaration 0x2081db0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *, const GameCore::Player::Instance *) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2081210
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2680a60
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d4e0
    ~ProtoSignal();
    // XP2 declaration 0x206e940
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x206d600
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x29882b0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2081370
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x207f980
    ~SignalLink();
    // XP2 declaration 0x2081390
    void Inc_Ref();
    // XP2 declaration 0x207f910
    void Dec_Ref();
    // XP2 declaration 0x207f940
    void Unlink();
    // XP2 declaration 0x20812d0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2682150
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26820a0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d3a0
    ~ProtoSignal();
    // No separate body
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction);
    // XP2 declaration 0x2682100
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2ab89f0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, GameCore::PromiseTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2682250
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26824a0
    ~SignalLink();
    // XP2 declaration 0x2682270
    void Inc_Ref();
    // XP2 declaration 0x2682430
    void Dec_Ref();
    // XP2 declaration 0x2682460
    void Unlink();
    // No separate body
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction &);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2681250
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26811b0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d530
    ~ProtoSignal();
    // XP2 declaration 0x29c3bb0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2681210
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2ab7a00
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2681350
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26815a0
    ~SignalLink();
    // XP2 declaration 0x2681370
    void Inc_Ref();
    // XP2 declaration 0x2681530
    void Dec_Ref();
    // XP2 declaration 0x2681560
    void Unlink();
    // XP2 declaration 0x29c7ea0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *, int) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2528380
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268b9f0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c630
    ~ProtoSignal();
    // XP2 declaration 0x2426000
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268ba50
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b85410
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25284e0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268bcf0
    ~SignalLink();
    // XP2 declaration 0x2528500
    void Inc_Ref();
    // XP2 declaration 0x268bc80
    void Dec_Ref();
    // XP2 declaration 0x268bcb0
    void Unlink();
    // XP2 declaration 0x2528440
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, int, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *, int, int) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *, int, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2681ce0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2681c30
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d440
    ~ProtoSignal();
    // XP2 declaration 0x2c9f130
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2681c90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bc6750
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2681de0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2682030
    ~SignalLink();
    // XP2 declaration 0x2681e00
    void Inc_Ref();
    // XP2 declaration 0x2681fc0
    void Dec_Ref();
    // XP2 declaration 0x2681ff0
    void Unlink();
    // XP2 declaration 0x2c9f280
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, unsigned int, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *, unsigned int, int) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *, unsigned int, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x267bd70
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267bcc0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266dd00
    ~ProtoSignal();
    // XP2 declaration 0x269ef40
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267bd20
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2421880
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, unsigned int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x267be70
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x249af50
    ~SignalLink();
    // XP2 declaration 0x249ae40
    void Inc_Ref();
    // XP2 declaration 0x249ae70
    void Dec_Ref();
    // XP2 declaration 0x249af10
    void Unlink();
    // XP2 declaration 0x26a41d0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x26869e0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2686930
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cd60
    ~ProtoSignal();
    // XP2 declaration 0x29f3610
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2686990
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bce970
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::PlotCoord & args, GameCore::RouteTypes args, GameCore::PlayerTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2686ae0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2686d30
    ~SignalLink();
    // XP2 declaration 0x2686b00
    void Inc_Ref();
    // XP2 declaration 0x2686cc0
    void Dec_Ref();
    // XP2 declaration 0x2686cf0
    void Unlink();
    // XP2 declaration 0x29f3650
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Unit::Instance *) */
    using CallbackFunction = std::__1::function<void (const GameCore::Unit::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x21b4370
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268c5e0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c4f0
    ~ProtoSignal();
    // XP2 declaration 0x21aceb0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x21ac6e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28e08e0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x21b44d0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x21b2440
    ~SignalLink();
    // XP2 declaration 0x21b44f0
    void Inc_Ref();
    // XP2 declaration 0x21b23d0
    void Dec_Ref();
    // XP2 declaration 0x21b2400
    void Unlink();
    // XP2 declaration 0x21b4430
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord) */
    using CallbackFunction = std::__1::function<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x265f8c0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2677ff0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e2a0
    ~ProtoSignal();
    // XP2 declaration 0x265ac50
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2678050
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bc5790
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, GameCore::FeatureTypes args, GameCore::PlotCoord args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x265fa20
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26782f0
    ~SignalLink();
    // XP2 declaration 0x265fa40
    void Inc_Ref();
    // XP2 declaration 0x2678280
    void Dec_Ref();
    // XP2 declaration 0x26782b0
    void Unlink();
    // XP2 declaration 0x265f980
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int) */
    using CallbackFunction = std::__1::function<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x268acf0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268ac40
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c7c0
    ~ProtoSignal();
    // XP2 declaration 0x2907060
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268aca0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bec0f0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, GameCore::PlayerTypes args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268adf0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268b040
    ~SignalLink();
    // XP2 declaration 0x268ae10
    void Inc_Ref();
    // XP2 declaration 0x268afd0
    void Dec_Ref();
    // XP2 declaration 0x268b000
    void Unlink();
    // XP2 declaration 0x2909fe0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *) */
    using CallbackFunction = std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x21b3550
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2683390
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d210
    ~ProtoSignal();
    // XP2 declaration 0x21acbf0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x21ac720
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c48090
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x21b36b0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x21b24f0
    ~SignalLink();
    // XP2 declaration 0x21b36d0
    void Inc_Ref();
    // XP2 declaration 0x21b2480
    void Dec_Ref();
    // XP2 declaration 0x21b24b0
    void Unlink();
    // XP2 declaration 0x21b3610
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *) */
    using CallbackFunction = std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2672260
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26721b0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c810
    ~ProtoSignal();
    // XP2 declaration 0x29068a0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2672210
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28e0390
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2672360
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26725b0
    ~SignalLink();
    // XP2 declaration 0x2672380
    void Inc_Ref();
    // XP2 declaration 0x2672540
    void Dec_Ref();
    // XP2 declaration 0x2672570
    void Unlink();
    // XP2 declaration 0x29085a0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord) */
    using CallbackFunction = std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2688250
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26881a0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cb80
    ~ProtoSignal();
    // XP2 declaration 0x2c9f170
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2688200
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c0d520
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args, GameCore::PlotCoord args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2688350
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26885a0
    ~SignalLink();
    // XP2 declaration 0x2688370
    void Inc_Ref();
    // XP2 declaration 0x2688530
    void Dec_Ref();
    // XP2 declaration 0x2688560
    void Unlink();
    // XP2 declaration 0x2c9f330
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Unit::Instance *, int) */
    using CallbackFunction = std::__1::function<void (const GameCore::Unit::Instance *, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2689df0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2689d40
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c720
    ~ProtoSignal();
    // XP2 declaration 0x2906c20
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2689da0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c191d0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2689ef0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268a140
    ~SignalLink();
    // XP2 declaration 0x2689f10
    void Inc_Ref();
    // XP2 declaration 0x268a0d0
    void Dec_Ref();
    // XP2 declaration 0x268a100
    void Unlink();
    // XP2 declaration 0x2909110
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, int, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Unit::Instance *, int, int) */
    using CallbackFunction = std::__1::function<void (const GameCore::Unit::Instance *, int, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x268a880
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268a7d0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c860
    ~ProtoSignal();
    // No separate body
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction);
    // XP2 declaration 0x268a830
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28e0ba0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268a980
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268abd0
    ~SignalLink();
    // XP2 declaration 0x268a9a0
    void Inc_Ref();
    // XP2 declaration 0x268ab60
    void Dec_Ref();
    // XP2 declaration 0x268ab90
    void Unlink();
    // No separate body
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction &);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState) */
    using CallbackFunction = std::__1::function<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x244c930
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2453a60
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x241e910
    ~ProtoSignal();
    // XP2 declaration 0x241da80
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x243a5c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x241e960
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameEffects::IRequirement * args, GameEffects::RequirementState args, GameEffects::RequirementState args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x244ca90
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x243a630
    ~SignalLink();
    // XP2 declaration 0x244cab0
    void Inc_Ref();
    // XP2 declaration 0x243a590
    void Dec_Ref();
    // XP2 declaration 0x243a550
    void Unlink();
    // XP2 declaration 0x244c9f0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState) */
    using CallbackFunction = std::__1::function<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2446cf0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x244c290
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x241d8d0
    ~ProtoSignal();
    // XP2 declaration 0x241c3d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x243a240
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x241dae0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameEffects::IRequirementSet * args, GameEffects::RequirementState args, GameEffects::RequirementState args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2446e50
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x243a2b0
    ~SignalLink();
    // XP2 declaration 0x2446e70
    void Inc_Ref();
    // XP2 declaration 0x243a210
    void Dec_Ref();
    // XP2 declaration 0x243a1d0
    void Unlink();
    // XP2 declaration 0x2446db0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (int, GameCore::MomentTypes, GameCore::PlayerTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (int, GameCore::MomentTypes, GameCore::PlayerTypes) */
    using CallbackFunction = std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x267cf80
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267ced0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266dad0
    ~ProtoSignal();
    // XP2 declaration 0x2906a20
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267cf30
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x29db7e0
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(int args, GameCore::MomentTypes args, GameCore::PlayerTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x267d080
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267d2d0
    ~SignalLink();
    // XP2 declaration 0x267d0a0
    void Inc_Ref();
    // XP2 declaration 0x267d260
    void Dec_Ref();
    // XP2 declaration 0x267d290
    void Unlink();
    // XP2 declaration 0x2908a30
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes) */
    using CallbackFunction = std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2629ac0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267cb60
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266db20
    ~ProtoSignal();
    // XP2 declaration 0x242f630
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267cbc0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x299e020
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(int args, GameCore::MomentTypes args, GameCore::PlayerTypes args, GameCore::PlayerTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2629c20
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267ce60
    ~SignalLink();
    // XP2 declaration 0x2629c40
    void Inc_Ref();
    // XP2 declaration 0x267cdf0
    void Dec_Ref();
    // XP2 declaration 0x267ce20
    void Unlink();
    // XP2 declaration 0x2629b80
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (unsigned int) */
    using CallbackFunction = std::__1::function<void (unsigned int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2521d80
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2678520
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e1b0
    ~ProtoSignal();
    // XP2 declaration 0x2425ab0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2678580
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a0d570
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2521ee0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2678820
    ~SignalLink();
    // XP2 declaration 0x2521f00
    void Inc_Ref();
    // XP2 declaration 0x26787b0
    void Dec_Ref();
    // XP2 declaration 0x26787e0
    void Unlink();
    // XP2 declaration 0x2521e40
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (unsigned int, int) */
    using CallbackFunction = std::__1::function<void (unsigned int, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x283b580
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3ccb0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x2b3a3f0
    ~ProtoSignal();
    // XP2 declaration 0x2832750
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2b3cd10
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x26b31d0
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(unsigned int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x283b6e0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26b3760
    ~SignalLink();
    // XP2 declaration 0x26b3660
    void Inc_Ref();
    // XP2 declaration 0x26b3690
    void Dec_Ref();
    // XP2 declaration 0x26b3720
    void Unlink();
    // XP2 declaration 0x283b640
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int, unsigned int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (unsigned int, unsigned int) */
    using CallbackFunction = std::__1::function<void (unsigned int, unsigned int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2678940
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2678890
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e200
    ~ProtoSignal();
    // XP2 declaration 0x2c4efa0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x26788f0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a0d600
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(unsigned int args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2678a40
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2678c90
    ~SignalLink();
    // XP2 declaration 0x2678a60
    void Inc_Ref();
    // XP2 declaration 0x2678c20
    void Dec_Ref();
    // XP2 declaration 0x2678c50
    void Unlink();
    // XP2 declaration 0x2c54310
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold
