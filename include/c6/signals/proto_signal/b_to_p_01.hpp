#pragma once

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >
namespace GameCore::Message::SignalBase {
class ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Player::Signals::CollectorSum<FixedPointT<8> >, FixedPointT<8> (GameCore::YieldTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = FixedPointT<8> (GameCore::YieldTypes) */
    using CallbackFunction = std::__1::function<FixedPointT<8> (GameCore::YieldTypes)>;
    using CollectorResult = GameCore::Player::Signals::CollectorSum<FixedPointT<8> >::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2132c70
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3bb10
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > > & operator=(const GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > > & operator=(GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > > &&);
    // XP2 declaration 0x2b3a710
    ~ProtoSignal();
    // XP2 declaration 0x2128430
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction cb);
    // XP2 declaration 0x21277e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CollectorResult Dispatch(GameCore::YieldTypes);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2132dd0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction & cbf);
    // XP2 declaration 0x2131950
    ~SignalLink();
    // XP2 declaration 0x2132df0
    void Inc_Ref();
    // XP2 declaration 0x21318e0
    void Dec_Ref();
    // XP2 declaration 0x2131910
    void Unlink();
    // XP2 declaration 0x2132d30
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>
namespace GameCore::Message::SignalBase {
class ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne> : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Player::Signals::CollectorOne, GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>, public GameCore::Message::ISignal {
private:
    /* template argument  = GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>) */
    using CallbackFunction = std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>;
    using CollectorResult = GameCore::Player::Signals::CollectorOne::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x1fd1d30
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3c870
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne> &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne> &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne> & operator=(const GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne> &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne> & operator=(GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne> &&);
    // XP2 declaration 0x2b3a490
    ~ProtoSignal();
    // XP2 declaration 0x1fd04d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction cb);
    // XP2 declaration 0x1fd06c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2020ec0
    GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CollectorResult Dispatch(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x1fd1e90
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction & cbf);
    // XP2 declaration 0x1fd24d0
    ~SignalLink();
    // XP2 declaration 0x1fd1eb0
    void Inc_Ref();
    // XP2 declaration 0x1fd2460
    void Dec_Ref();
    // XP2 declaration 0x1fd2490
    void Unlink();
    // XP2 declaration 0x1fd1df0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >
namespace GameCore::Message::SignalBase {
class ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int) */
    using CallbackFunction = std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>;
    using CollectorResult = GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x26c1500
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3bf90
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > > & operator=(const GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > > & operator=(GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > > &&);
    // XP2 declaration 0x2b3a620
    ~ProtoSignal();
    // XP2 declaration 0x26b8320
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction cb);
    // XP2 declaration 0x26b8190
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2021560
    GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CollectorResult Dispatch(GameCore::AI::Control::ControlPriority args, int args, bool args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26c1660
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction & cbf);
    // XP2 declaration 0x2027570
    ~SignalLink();
    // XP2 declaration 0x20273c0
    void Inc_Ref();
    // XP2 declaration 0x2027430
    void Dec_Ref();
    // XP2 declaration 0x2027530
    void Unlink();
    // XP2 declaration 0x26c15c0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::CollectorAnd<bool>, bool (GameCore::AI::Control::ControlPriority)>, public GameCore::Message::ISignal {
private:
    /* template argument  = bool (GameCore::AI::Control::ControlPriority) */
    using CallbackFunction = std::__1::function<bool (GameCore::AI::Control::ControlPriority)>;
    using CollectorResult = GameCore::Message::CollectorAnd<bool>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x1fd1540
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3c5f0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> > & operator=(GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> > &&);
    // XP2 declaration 0x2b3a530
    ~ProtoSignal();
    // XP2 declaration 0x1fd0350
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction cb);
    // XP2 declaration 0x1fd05c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CollectorResult Dispatch(GameCore::AI::Control::ControlPriority);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x1fd16a0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction & cbf);
    // XP2 declaration 0x1fd2240
    ~SignalLink();
    // XP2 declaration 0x1fd16c0
    void Inc_Ref();
    // XP2 declaration 0x1fd21d0
    void Dec_Ref();
    // XP2 declaration 0x1fd2200
    void Unlink();
    // XP2 declaration 0x1fd1600
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::CollectorOr<bool>, bool (GameCore::AI::Control::ControlPriority)>, public GameCore::Message::ISignal {
private:
    /* template argument  = bool (GameCore::AI::Control::ControlPriority) */
    using CallbackFunction = std::__1::function<bool (GameCore::AI::Control::ControlPriority)>;
    using CollectorResult = GameCore::Message::CollectorOr<bool>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x1fd1ba0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3c1b0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> > & operator=(GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> > &&);
    // XP2 declaration 0x2b3a5d0
    ~ProtoSignal();
    // XP2 declaration 0x1fd0490
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction cb);
    // XP2 declaration 0x1fd0680
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2020cf0
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CollectorResult Dispatch(GameCore::AI::Control::ControlPriority args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x1fd1d00
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction & cbf);
    // XP2 declaration 0x1fd2420
    ~SignalLink();
    // XP2 declaration 0x1fd1d20
    void Inc_Ref();
    // XP2 declaration 0x1fd23b0
    void Dec_Ref();
    // XP2 declaration 0x1fd23e0
    void Unlink();
    // XP2 declaration 0x1fd1c60
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::CollectorOr<bool>, bool (GameCore::AI::Control::Handle &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = bool (GameCore::AI::Control::Handle &) */
    using CallbackFunction = std::__1::function<bool (GameCore::AI::Control::Handle &)>;
    using CollectorResult = GameCore::Message::CollectorOr<bool>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x1ff9110
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3ca90
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> > & operator=(GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> > &&);
    // XP2 declaration 0x2b3a440
    ~ProtoSignal();
    // XP2 declaration 0x1fe3fd0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction cb);
    // XP2 declaration 0x1fe3880
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2021270
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CollectorResult Dispatch(GameCore::AI::Control::Handle & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x1ff9270
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction & cbf);
    // XP2 declaration 0x1ff8810
    ~SignalLink();
    // XP2 declaration 0x1ff9290
    void Inc_Ref();
    // XP2 declaration 0x1ff87a0
    void Dec_Ref();
    // XP2 declaration 0x1ff87d0
    void Unlink();
    // XP2 declaration 0x1ff91d0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::CollectorOr<bool>, bool (GameCore::UnitTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = bool (GameCore::UnitTypes) */
    using CallbackFunction = std::__1::function<bool (GameCore::UnitTypes)>;
    using CollectorResult = GameCore::Message::CollectorOr<bool>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2181a80
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3b8f0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> > & operator=(GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> > &&);
    // XP2 declaration 0x2b3a760
    ~ProtoSignal();
    // XP2 declaration 0x217a0f0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction cb);
    // XP2 declaration 0x2179df0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x21c10d0
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CollectorResult Dispatch(GameCore::UnitTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2181be0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction & cbf);
    // XP2 declaration 0x2181320
    ~SignalLink();
    // XP2 declaration 0x2181c00
    void Inc_Ref();
    // XP2 declaration 0x21812b0
    void Dec_Ref();
    // XP2 declaration 0x21812e0
    void Unlink();
    // XP2 declaration 0x2181b40
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *) */
    using CallbackFunction = std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x21b3f30
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3d130
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x2b4d330
    ~ProtoSignal();
    // XP2 declaration 0x21acdf0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x21ac6a0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x203b7b0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::AI::AiEvent args, GameCore::AI::GameModifierAnalysis * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x21b4090
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2053380
    ~SignalLink();
    // XP2 declaration 0x2053280
    void Inc_Ref();
    // XP2 declaration 0x20532b0
    void Dec_Ref();
    // XP2 declaration 0x2053340
    void Unlink();
    // XP2 declaration 0x21b3ff0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::Control::ControlPriority)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::AI::Control::ControlPriority) */
    using CallbackFunction = std::__1::function<void (GameCore::AI::Control::ControlPriority)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x1fd1870
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3c650
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x2b3a4e0
    ~ProtoSignal();
    // XP2 declaration 0x1fd03f0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x1fd0640
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2021170
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::AI::Control::ControlPriority args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x1fd19d0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x1fd23a0
    ~SignalLink();
    // XP2 declaration 0x1fd19f0
    void Inc_Ref();
    // XP2 declaration 0x1fd2330
    void Dec_Ref();
    // XP2 declaration 0x1fd2360
    void Unlink();
    // XP2 declaration 0x1fd1930
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::Control::ControlPriority, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::AI::Control::ControlPriority, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x1fd1210
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3c3d0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x2b3a580
    ~ProtoSignal();
    // XP2 declaration 0x1fd02b0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x1fd0600
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::AI::Control::ControlPriority, bool);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x1fd1370
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x1fd22f0
    ~SignalLink();
    // XP2 declaration 0x1fd1390
    void Inc_Ref();
    // XP2 declaration 0x1fd2280
    void Dec_Ref();
    // XP2 declaration 0x1fd22b0
    void Unlink();
    // XP2 declaration 0x1fd12d0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Barbarian::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::Barbarian::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x263f9f0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x266f7e0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ef70
    ~ProtoSignal();
    // XP2 declaration 0x263db70
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x266f840
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2832c00
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x263fb50
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x266fae0
    ~SignalLink();
    // XP2 declaration 0x263fb70
    void Inc_Ref();
    // XP2 declaration 0x266fa70
    void Dec_Ref();
    // XP2 declaration 0x266faa0
    void Unlink();
    // XP2 declaration 0x263fab0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2640370
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26705f0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ed90
    ~ProtoSignal();
    // XP2 declaration 0x263dd50
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2670650
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x263d9e0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26404d0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x263f8b0
    ~SignalLink();
    // XP2 declaration 0x263f7b0
    void Inc_Ref();
    // XP2 declaration 0x263f7e0
    void Dec_Ref();
    // XP2 declaration 0x263f870
    void Unlink();
    // XP2 declaration 0x2640430
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2640cf0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26713e0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ecf0
    ~ProtoSignal();
    // XP2 declaration 0x263df30
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2671440
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x26a6190
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args, GameCore::PlayerTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2640e50
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26716e0
    ~SignalLink();
    // XP2 declaration 0x2640e70
    void Inc_Ref();
    // XP2 declaration 0x2671670
    void Dec_Ref();
    // XP2 declaration 0x26716a0
    void Unlink();
    // XP2 declaration 0x2640db0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x26409c0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26710d0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ed40
    ~ProtoSignal();
    // XP2 declaration 0x263de90
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2671130
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x26a6ab0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, GameCore::Unit::Instance * args, GameCore::PlayerTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2640b20
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26713d0
    ~SignalLink();
    // XP2 declaration 0x2640b40
    void Inc_Ref();
    // XP2 declaration 0x2671360
    void Dec_Ref();
    // XP2 declaration 0x2671390
    void Unlink();
    // XP2 declaration 0x2640a80
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Barbarian::Instance *, int) */
    using CallbackFunction = std::__1::function<void (GameCore::Barbarian::Instance *, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2670290
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26701e0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266eed0
    ~ProtoSignal();
    // No separate body
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction);
    // XP2 declaration 0x2670240
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2829b70
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2670390
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26705e0
    ~SignalLink();
    // XP2 declaration 0x26703b0
    void Inc_Ref();
    // XP2 declaration 0x2670570
    void Dec_Ref();
    // XP2 declaration 0x26705a0
    void Unlink();
    // No separate body
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction &);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x266fc00
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x266fb50
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ef20
    ~ProtoSignal();
    // XP2 declaration 0x29c4120
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x266fbb0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x26b3500
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::BarbarianNameTypes args, const GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x266fd00
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x266ff50
    ~SignalLink();
    // XP2 declaration 0x266fd20
    void Inc_Ref();
    // XP2 declaration 0x266fee0
    void Dec_Ref();
    // XP2 declaration 0x266ff10
    void Unlink();
    // XP2 declaration 0x29c86f0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::BuildingTypes, unsigned int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::BuildingTypes, unsigned int) */
    using CallbackFunction = std::__1::function<void (GameCore::BuildingTypes, unsigned int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x20148c0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3add0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x2b3a8f0
    ~ProtoSignal();
    // XP2 declaration 0x200d9d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x200d8e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2860360
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::BuildingTypes args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2014a20
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2014750
    ~SignalLink();
    // XP2 declaration 0x2014a40
    void Inc_Ref();
    // XP2 declaration 0x20146e0
    void Dec_Ref();
    // XP2 declaration 0x2014710
    void Unlink();
    // XP2 declaration 0x2014980
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::City::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::City::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x21b3c00
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26725c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e840
    ~ProtoSignal();
    // XP2 declaration 0x21acd50
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x21ac760
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2878e90
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x21b3d60
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x21b25a0
    ~SignalLink();
    // XP2 declaration 0x21b3d80
    void Inc_Ref();
    // XP2 declaration 0x21b2530
    void Dec_Ref();
    // XP2 declaration 0x21b2560
    void Unlink();
    // XP2 declaration 0x21b3cc0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x24fe410
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2674140
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e980
    ~ProtoSignal();
    // XP2 declaration 0x2424be0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x26741a0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a17aa0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::BeliefTypes args, GameCore::BeliefTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x24fe570
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2674440
    ~SignalLink();
    // XP2 declaration 0x24fe590
    void Inc_Ref();
    // XP2 declaration 0x26743d0
    void Dec_Ref();
    // XP2 declaration 0x2674400
    void Unlink();
    // XP2 declaration 0x24fe4d0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BuildingTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::City::Instance *, GameCore::BuildingTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x1ff9770
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2671f30
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c400
    ~ProtoSignal();
    // XP2 declaration 0x1fe4110
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x1fe3910
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28601c0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::BuildingTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x1ff98d0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x1ff8970
    ~SignalLink();
    // XP2 declaration 0x1ff98f0
    void Inc_Ref();
    // XP2 declaration 0x1ff8900
    void Dec_Ref();
    // XP2 declaration 0x1ff8930
    void Unlink();
    // XP2 declaration 0x1ff9830
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x24ff670
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2671a00
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ec50
    ~ProtoSignal();
    // XP2 declaration 0x2424ca0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2671a60
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28602b0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::BuildingTypes args, int args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x24ff7d0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2671d00
    ~SignalLink();
    // XP2 declaration 0x24ff7f0
    void Inc_Ref();
    // XP2 declaration 0x2671c90
    void Dec_Ref();
    // XP2 declaration 0x2671cc0
    void Unlink();
    // XP2 declaration 0x24ff730
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ContinentTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::City::Instance *, GameCore::ContinentTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::City::Instance *, GameCore::ContinentTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2672c00
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2672b50
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266eb60
    ~ProtoSignal();
    // XP2 declaration 0x2b34fc0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2672bb0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a5c8c0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::ContinentTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2672d00
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2672f50
    ~SignalLink();
    // XP2 declaration 0x2672d20
    void Inc_Ref();
    // XP2 declaration 0x2672ee0
    void Dec_Ref();
    // XP2 declaration 0x2672f10
    void Unlink();
    // XP2 declaration 0x2b4db30
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::GreatWorkTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::City::Instance *, GameCore::GreatWorkTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::City::Instance *, GameCore::GreatWorkTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2629f90
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2690ec0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266bdc0
    ~ProtoSignal();
    // XP2 declaration 0x242f710
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2690f20
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x264cdf0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::GreatWorkTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x262a0f0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2654890
    ~SignalLink();
    // XP2 declaration 0x262a110
    void Inc_Ref();
    // XP2 declaration 0x26547c0
    void Dec_Ref();
    // XP2 declaration 0x2654850
    void Unlink();
    // XP2 declaration 0x262a050
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::Player::Instance &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::City::Instance *, GameCore::Player::Instance &) */
    using CallbackFunction = std::__1::function<void (GameCore::City::Instance *, GameCore::Player::Instance &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x26889d0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2688920
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ca90
    ~ProtoSignal();
    // XP2 declaration 0x2b02540
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2688980
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c0d3b0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::Player::Instance & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2688ad0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2688d20
    ~SignalLink();
    // XP2 declaration 0x2688af0
    void Inc_Ref();
    // XP2 declaration 0x2688cb0
    void Dec_Ref();
    // XP2 declaration 0x2688ce0
    void Unlink();
    // XP2 declaration 0x2b043e0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::City::Instance *, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::City::Instance *, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25013a0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26727e0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ebb0
    ~ProtoSignal();
    // XP2 declaration 0x2424d90
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2672840
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a5c7b0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2501500
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2672ae0
    ~SignalLink();
    // XP2 declaration 0x2501520
    void Inc_Ref();
    // XP2 declaration 0x2672a70
    void Dec_Ref();
    // XP2 declaration 0x2672aa0
    void Unlink();
    // XP2 declaration 0x2501460
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::CivicTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::CivicTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::CivicTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2051810
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3a990
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x2b3a6c0
    ~ProtoSignal();
    // XP2 declaration 0x203a540
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x20377f0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a80b70
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::CivicTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2051970
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x204b710
    ~SignalLink();
    // XP2 declaration 0x2051990
    void Inc_Ref();
    // XP2 declaration 0x204b6a0
    void Dec_Ref();
    // XP2 declaration 0x204b6d0
    void Unlink();
    // XP2 declaration 0x20518d0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::CommemorationTypes, GameCore::PlayerTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::CommemorationTypes, GameCore::PlayerTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::CommemorationTypes, GameCore::PlayerTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25b91d0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267c850
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266db70
    ~ProtoSignal();
    // XP2 declaration 0x2429ed0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267c8b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x299df80
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::CommemorationTypes args, GameCore::PlayerTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25b9330
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267cb50
    ~SignalLink();
    // XP2 declaration 0x25b9350
    void Inc_Ref();
    // XP2 declaration 0x267cae0
    void Dec_Ref();
    // XP2 declaration 0x267cb10
    void Unlink();
    // XP2 declaration 0x25b9290
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Configuration::MapSourceTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Configuration::MapSourceTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Configuration::MapSourceTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x268f300
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268f250
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266bff0
    ~ProtoSignal();
    // XP2 declaration 0x2d1bf40
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268f2b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x29fb8e0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Configuration::MapSourceTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268f400
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268f650
    ~SignalLink();
    // XP2 declaration 0x268f420
    void Inc_Ref();
    // XP2 declaration 0x268f5e0
    void Dec_Ref();
    // XP2 declaration 0x268f610
    void Unlink();
    // XP2 declaration 0x2d1e000
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Congress::Manager &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Congress::Manager &) */
    using CallbackFunction = std::__1::function<void (GameCore::Congress::Manager &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2051e00
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267d500
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266da30
    ~ProtoSignal();
    // XP2 declaration 0x203a660
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267d560
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c4f0f0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Congress::Manager & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2051f60
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267d800
    ~SignalLink();
    // XP2 declaration 0x2051f80
    void Inc_Ref();
    // XP2 declaration 0x267d790
    void Dec_Ref();
    // XP2 declaration 0x267d7c0
    void Unlink();
    // XP2 declaration 0x2051ec0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x267d920
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267d870
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d990
    ~ProtoSignal();
    // XP2 declaration 0x2906da0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267d8d0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c4f810
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Congress::Manager & args, const GameCore::Congress::Resolution & args, GameCore::PlayerTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x267da20
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267dc70
    ~SignalLink();
    // XP2 declaration 0x267da40
    void Inc_Ref();
    // XP2 declaration 0x267dc00
    void Dec_Ref();
    // XP2 declaration 0x267dc30
    void Unlink();
    // XP2 declaration 0x29095a0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::District::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::District::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::District::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x21114f0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2675f10
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e610
    ~ProtoSignal();
    // XP2 declaration 0x2103430
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x21033f0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2886e00
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::District::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2111650
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x21114e0
    ~SignalLink();
    // XP2 declaration 0x2111670
    void Inc_Ref();
    // XP2 declaration 0x2111470
    void Dec_Ref();
    // XP2 declaration 0x21114a0
    void Unlink();
    // XP2 declaration 0x21115b0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::District::Instance *, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::District::Instance *, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::District::Instance *, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2561380
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2675c00
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e660
    ~ProtoSignal();
    // XP2 declaration 0x2427c80
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2675c60
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2921770
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::District::Instance * args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25614e0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2675f00
    ~SignalLink();
    // XP2 declaration 0x2561500
    void Inc_Ref();
    // XP2 declaration 0x2675e90
    void Dec_Ref();
    // XP2 declaration 0x2675ec0
    void Unlink();
    // XP2 declaration 0x2561440
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::DistrictTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::DistrictTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::DistrictTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x1ff9440
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3b470
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x2b3a800
    ~ProtoSignal();
    // XP2 declaration 0x1fe4070
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x1fe38c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2860710
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::DistrictTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x1ff95a0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x1ff88c0
    ~SignalLink();
    // XP2 declaration 0x1ff95c0
    void Inc_Ref();
    // XP2 declaration 0x1ff8850
    void Dec_Ref();
    // XP2 declaration 0x1ff8880
    void Unlink();
    // XP2 declaration 0x1ff9500
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::DistrictTypes, unsigned int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::DistrictTypes, unsigned int) */
    using CallbackFunction = std::__1::function<void (GameCore::DistrictTypes, unsigned int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2014f20
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3aff0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x2b3a8a0
    ~ProtoSignal();
    // XP2 declaration 0x200db30
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x200d920
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x29216d0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::DistrictTypes args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2015080
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2014800
    ~SignalLink();
    // XP2 declaration 0x20150a0
    void Inc_Ref();
    // XP2 declaration 0x2014790
    void Dec_Ref();
    // XP2 declaration 0x20147c0
    void Unlink();
    // XP2 declaration 0x2014fe0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::EraTypes, GameCore::EraTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::EraTypes, GameCore::EraTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x21332f0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2678300
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e250
    ~ProtoSignal();
    // XP2 declaration 0x2128570
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x21278a0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x299e270
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::EraTypes args, GameCore::EraTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2133450
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2131b60
    ~SignalLink();
    // XP2 declaration 0x2133470
    void Inc_Ref();
    // XP2 declaration 0x2131af0
    void Dec_Ref();
    // XP2 declaration 0x2131b20
    void Unlink();
    // XP2 declaration 0x21333b0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2653690
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267a6f0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266dee0
    ~ProtoSignal();
    // XP2 declaration 0x264c890
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267a750
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x263d1e0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::ImprovementTypes args, const GameCore::Unit::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26537f0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x263f130
    ~SignalLink();
    // XP2 declaration 0x263f030
    void Inc_Ref();
    // XP2 declaration 0x263f060
    void Dec_Ref();
    // XP2 declaration 0x263f0f0
    void Unlink();
    // XP2 declaration 0x2653750
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25011a0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26773b0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e3e0
    ~ProtoSignal();
    // XP2 declaration 0x2424d30
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2677410
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2d19930
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Map::Plot::Instance * args, GameCore::FeatureTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2501300
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26776b0
    ~SignalLink();
    // XP2 declaration 0x2501320
    void Inc_Ref();
    // XP2 declaration 0x2677640
    void Dec_Ref();
    // XP2 declaration 0x2677670
    void Unlink();
    // XP2 declaration 0x2501260
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x21117b0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267a1c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266df80
    ~ProtoSignal();
    // XP2 declaration 0x21034d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2103490
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a3df30
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Map::Plot::Instance * args, GameCore::ImprovementTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2111910
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x21117a0
    ~SignalLink();
    // XP2 declaration 0x2111930
    void Inc_Ref();
    // XP2 declaration 0x2111730
    void Dec_Ref();
    // XP2 declaration 0x2111760
    void Unlink();
    // XP2 declaration 0x2111870
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2463480
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267a3e0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266df30
    ~ProtoSignal();
    // XP2 declaration 0x241f550
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267a440
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a3dde0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Map::Plot::Instance * args, GameCore::PlayerTypes args, GameCore::ImprovementTypes args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x24635e0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267a6e0
    ~SignalLink();
    // XP2 declaration 0x2463600
    void Inc_Ref();
    // XP2 declaration 0x267a670
    void Dec_Ref();
    // XP2 declaration 0x267a6a0
    void Unlink();
    // XP2 declaration 0x2463540
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &) */
    using CallbackFunction = std::__1::function<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2463280
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2679eb0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266dfd0
    ~ProtoSignal();
    // XP2 declaration 0x241f4f0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2679f10
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a3de90
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Map::Plot::Instance * args, const GameCore::ImprovementInitializationParameters & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x24633e0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267a1b0
    ~SignalLink();
    // XP2 declaration 0x2463400
    void Inc_Ref();
    // XP2 declaration 0x267a140
    void Dec_Ref();
    // XP2 declaration 0x267a170
    void Unlink();
    // XP2 declaration 0x2463340
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x267e670
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267e5c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d8f0
    ~ProtoSignal();
    // XP2 declaration 0x29f0f10
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267e620
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2df2100
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::CityID args, GameCore::CoastalLowlandTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x267e770
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267e9c0
    ~SignalLink();
    // XP2 declaration 0x267e790
    void Inc_Ref();
    // XP2 declaration 0x267e950
    void Dec_Ref();
    // XP2 declaration 0x267e980
    void Unlink();
    // XP2 declaration 0x29f0f50
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::CityID, GameCore::Player::CityID)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::CityID, GameCore::Player::CityID) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x1ff9aa0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2687d00
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cb30
    ~ProtoSignal();
    // XP2 declaration 0x1fe41b0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x1fe3950
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c0d450
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::CityID args, GameCore::Player::CityID args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x1ff9c00
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x1ff8a20
    ~SignalLink();
    // XP2 declaration 0x1ff9c20
    void Inc_Ref();
    // XP2 declaration 0x1ff89b0
    void Dec_Ref();
    // XP2 declaration 0x1ff89e0
    void Unlink();
    // XP2 declaration 0x1ff9b60
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2626cb0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267b950
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266dd50
    ~ProtoSignal();
    // XP2 declaration 0x242ecd0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267b9b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b353c0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::AgendaTypes args, GameCore::DiplomaticVisibilityTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2626e10
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267bc50
    ~SignalLink();
    // XP2 declaration 0x2626e30
    void Inc_Ref();
    // XP2 declaration 0x267bbe0
    void Dec_Ref();
    // XP2 declaration 0x267bc10
    void Unlink();
    // XP2 declaration 0x2626d70
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::CivicTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::CivicTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x251c920
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2674df0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e7f0
    ~ProtoSignal();
    // XP2 declaration 0x2425560
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2674e50
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a81090
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::CivicTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x251ca80
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26750f0
    ~SignalLink();
    // XP2 declaration 0x251caa0
    void Inc_Ref();
    // XP2 declaration 0x2675080
    void Dec_Ref();
    // XP2 declaration 0x26750b0
    void Unlink();
    // XP2 declaration 0x251c9e0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::EraTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::EraTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::EraTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2b028c0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2b3b690
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x2b3a7b0
    ~ProtoSignal();
    // XP2 declaration 0x2b01fe0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2b3b6f0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2aeee00
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::EraTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2b02a20
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2aefd30
    ~SignalLink();
    // XP2 declaration 0x2aefc30
    void Inc_Ref();
    // XP2 declaration 0x2aefc60
    void Dec_Ref();
    // XP2 declaration 0x2aefcf0
    void Unlink();
    // XP2 declaration 0x2b02980
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::GovernmentTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::GovernmentTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::GovernmentTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2529ff0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2678ca0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e160
    ~ProtoSignal();
    // XP2 declaration 0x2426120
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2678d00
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a808a0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::GovernmentTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x252a150
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2678fa0
    ~SignalLink();
    // XP2 declaration 0x252a170
    void Inc_Ref();
    // XP2 declaration 0x2678f30
    void Dec_Ref();
    // XP2 declaration 0x2678f60
    void Unlink();
    // XP2 declaration 0x252a0b0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x26790c0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2679010
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e110
    ~ProtoSignal();
    // XP2 declaration 0x2938990
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2679070
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b144f0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::GreatPersonClassTypes args, FixedPointT<8> args, FixedPointT<8> args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26791c0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2679410
    ~SignalLink();
    // XP2 declaration 0x26791e0
    void Inc_Ref();
    // XP2 declaration 0x26793a0
    void Dec_Ref();
    // XP2 declaration 0x26793d0
    void Unlink();
    // XP2 declaration 0x293a5b0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25643e0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26885b0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cae0
    ~ProtoSignal();
    // XP2 declaration 0x2427de0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2688610
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c0d2c0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args, GameCore::Player::CityID args, GameCore::Player::CityID args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2564540
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26888b0
    ~SignalLink();
    // XP2 declaration 0x2564560
    void Inc_Ref();
    // XP2 declaration 0x2688840
    void Dec_Ref();
    // XP2 declaration 0x2688870
    void Unlink();
    // XP2 declaration 0x25644a0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x1ff9cb0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2687f20
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cbd0
    ~ProtoSignal();
    // XP2 declaration 0x1fe4210
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x1fe3990
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c0d820
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args, GameCore::Player::CityID args, GameCore::Player::CityID args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x1ff9e10
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x1ff8ad0
    ~SignalLink();
    // XP2 declaration 0x1ff9e30
    void Inc_Ref();
    // XP2 declaration 0x1ff8a60
    void Dec_Ref();
    // XP2 declaration 0x1ff8a90
    void Unlink();
    // XP2 declaration 0x1ff9d70
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25a6340
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268d550
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c2c0
    ~ProtoSignal();
    // XP2 declaration 0x24297a0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268d5b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2ab7360
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args, const GameCore::City::Instance & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25a64a0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268d850
    ~SignalLink();
    // XP2 declaration 0x25a64c0
    void Inc_Ref();
    // XP2 declaration 0x268d7e0
    void Dec_Ref();
    // XP2 declaration 0x268d810
    void Unlink();
    // XP2 declaration 0x25a6400
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2530e40
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2680220
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d710
    ~ProtoSignal();
    // XP2 declaration 0x2426470
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2680280
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b25b50
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args, int args, GameCore::PlayerTypes args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2530fa0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2680520
    ~SignalLink();
    // XP2 declaration 0x2530fc0
    void Inc_Ref();
    // XP2 declaration 0x26804b0
    void Dec_Ref();
    // XP2 declaration 0x26804e0
    void Unlink();
    // XP2 declaration 0x2530f00
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2024290
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2687360
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c090
    ~ProtoSignal();
    // XP2 declaration 0x2020000
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2020a40
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b855d0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x20243f0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x20268d0
    ~SignalLink();
    // XP2 declaration 0x2024410
    void Inc_Ref();
    // XP2 declaration 0x2026860
    void Dec_Ref();
    // XP2 declaration 0x2026890
    void Unlink();
    // XP2 declaration 0x2024350
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, FixedPointT<8>)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, FixedPointT<8>) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8>)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2676d40
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2676c90
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e480
    ~ProtoSignal();
    // XP2 declaration 0x2c9f0f0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2676cf0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b62630
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, FixedPointT<8> args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2676e40
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2677090
    ~SignalLink();
    // XP2 declaration 0x2676e60
    void Inc_Ref();
    // XP2 declaration 0x2677020
    void Dec_Ref();
    // XP2 declaration 0x2677050
    void Unlink();
    // XP2 declaration 0x2c9f1b0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x265ff90
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26770a0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e430
    ~ProtoSignal();
    // XP2 declaration 0x265ad90
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2677100
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b626e0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, FixedPointT<8> args, FixedPointT<8> args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26600f0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26773a0
    ~SignalLink();
    // XP2 declaration 0x2660110
    void Inc_Ref();
    // XP2 declaration 0x2677330
    void Dec_Ref();
    // XP2 declaration 0x2677360
    void Unlink();
    // XP2 declaration 0x2660050
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::BeliefTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::BeliefTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x268d1f0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268d140
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c360
    ~ProtoSignal();
    // XP2 declaration 0x28499d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268d1a0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a17b50
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::BeliefTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268d2f0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268d540
    ~SignalLink();
    // XP2 declaration 0x268d310
    void Inc_Ref();
    // XP2 declaration 0x268d4d0
    void Dec_Ref();
    // XP2 declaration 0x268d500
    void Unlink();
    // XP2 declaration 0x284a3a0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::City::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25ae4f0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2673810
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ea70
    ~ProtoSignal();
    // XP2 declaration 0x2429b60
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2673870
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x281a400
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25ae650
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2673b10
    ~SignalLink();
    // XP2 declaration 0x25ae670
    void Inc_Ref();
    // XP2 declaration 0x2673aa0
    void Dec_Ref();
    // XP2 declaration 0x2673ad0
    void Unlink();
    // XP2 declaration 0x25ae5b0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2463680
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2683a20
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d170
    ~ProtoSignal();
    // XP2 declaration 0x241f5b0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2683a80
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2882fb0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::City::Instance * args, GameCore::Map::Plot::Instance * args, GameCore::Player::CityID args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x24637e0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2683d20
    ~SignalLink();
    // XP2 declaration 0x2463800
    void Inc_Ref();
    // XP2 declaration 0x2683cb0
    void Dec_Ref();
    // XP2 declaration 0x2683ce0
    void Unlink();
    // XP2 declaration 0x2463740
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::City::Instance *, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x20b8ff0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26815b0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d3f0
    ~ProtoSignal();
    // XP2 declaration 0x20b46a0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2681610
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bea180
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::City::Instance * args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x20b9150
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26818b0
    ~SignalLink();
    // XP2 declaration 0x20b9170
    void Inc_Ref();
    // XP2 declaration 0x2681840
    void Dec_Ref();
    // XP2 declaration 0x2681870
    void Unlink();
    // XP2 declaration 0x20b90b0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ContinentTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::ContinentTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x265f590
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26776c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e390
    ~ProtoSignal();
    // XP2 declaration 0x265abb0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2677720
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bc55a0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::ContinentTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x265f6f0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26779c0
    ~SignalLink();
    // XP2 declaration 0x265f710
    void Inc_Ref();
    // XP2 declaration 0x2677950
    void Dec_Ref();
    // XP2 declaration 0x2677980
    void Unlink();
    // XP2 declaration 0x265f650
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::DefeatTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::DefeatTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x267ef50
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267eea0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d850
    ~ProtoSignal();
    // XP2 declaration 0x2906a60
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267ef00
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a34d10
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::DefeatTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x267f050
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267f2a0
    ~SignalLink();
    // XP2 declaration 0x267f070
    void Inc_Ref();
    // XP2 declaration 0x267f230
    void Dec_Ref();
    // XP2 declaration 0x267f260
    void Unlink();
    // XP2 declaration 0x2908ae0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2052130
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267d2e0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266da80
    ~ProtoSignal();
    // XP2 declaration 0x203a700
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x206d700
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2938f70
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::EmergencyTypes args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2052290
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x207fc40
    ~SignalLink();
    // XP2 declaration 0x20522b0
    void Inc_Ref();
    // XP2 declaration 0x207fbd0
    void Dec_Ref();
    // XP2 declaration 0x207fc00
    void Unlink();
    // XP2 declaration 0x20521f0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x250ecd0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267c010
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266dcb0
    ~ProtoSignal();
    // XP2 declaration 0x2425160
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267c070
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2aeee90
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::EraTypes args, GameCore::EraTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x250ee30
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267c310
    ~SignalLink();
    // XP2 declaration 0x250ee50
    void Inc_Ref();
    // XP2 declaration 0x267c2a0
    void Dec_Ref();
    // XP2 declaration 0x267c2d0
    void Unlink();
    // XP2 declaration 0x250ed90
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::GreatWorkTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2686570
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26864c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cdb0
    ~ProtoSignal();
    // XP2 declaration 0x29c6350
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2686520
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x297aaf0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::GreatWorkTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2686670
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26868c0
    ~SignalLink();
    // XP2 declaration 0x2686690
    void Inc_Ref();
    // XP2 declaration 0x2686850
    void Dec_Ref();
    // XP2 declaration 0x2686880
    void Unlink();
    // XP2 declaration 0x29cb980
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::PlayerTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2685ae0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2685a30
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cea0
    ~ProtoSignal();
    // XP2 declaration 0x2906ae0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2685a90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b258e0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::PlayerTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2685be0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2685e30
    ~SignalLink();
    // XP2 declaration 0x2685c00
    void Inc_Ref();
    // XP2 declaration 0x2685dc0
    void Dec_Ref();
    // XP2 declaration 0x2685df0
    void Unlink();
    // XP2 declaration 0x2908cb0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2080bb0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26764e0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e570
    ~ProtoSignal();
    // XP2 declaration 0x206e800
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x206d580
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c6a400
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::PlayerTypes args, const GameCore::Diplomacy::Deal::Instance & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2080d10
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x207f820
    ~SignalLink();
    // XP2 declaration 0x2080d30
    void Inc_Ref();
    // XP2 declaration 0x207f7b0
    void Dec_Ref();
    // XP2 declaration 0x207f7e0
    void Unlink();
    // XP2 declaration 0x2080c70
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2080ee0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2676700
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e520
    ~ProtoSignal();
    // XP2 declaration 0x206e8a0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x206d5c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c6a4a0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::PlayerTypes args, const GameCore::Diplomacy::Deal::Item::Instance & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2081040
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x207f8d0
    ~SignalLink();
    // XP2 declaration 0x2081060
    void Inc_Ref();
    // XP2 declaration 0x207f860
    void Dec_Ref();
    // XP2 declaration 0x207f890
    void Unlink();
    // XP2 declaration 0x2080fa0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x251db50
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26716f0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266eca0
    ~ProtoSignal();
    // XP2 declaration 0x24256d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2671750
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a179e0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::ReligionTypes args, GameCore::BeliefTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x251dcb0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26719f0
    ~SignalLink();
    // XP2 declaration 0x251dcd0
    void Inc_Ref();
    // XP2 declaration 0x2671980
    void Dec_Ref();
    // XP2 declaration 0x26719b0
    void Unlink();
    // XP2 declaration 0x251dc10
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, bool) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25c30b0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267c540
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266dbc0
    ~ProtoSignal();
    // XP2 declaration 0x242a0c0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267c5a0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x299e310
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25c3210
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267c840
    ~SignalLink();
    // XP2 declaration 0x25c3230
    void Inc_Ref();
    // XP2 declaration 0x267c7d0
    void Dec_Ref();
    // XP2 declaration 0x267c800
    void Unlink();
    // XP2 declaration 0x25c3170
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::City::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, const GameCore::City::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2159f30
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26733d0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e6b0
    ~ProtoSignal();
    // XP2 declaration 0x214f7c0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x214ead0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x281a320
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, const GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x215a090
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x21595d0
    ~SignalLink();
    // XP2 declaration 0x215a0b0
    void Inc_Ref();
    // XP2 declaration 0x2159560
    void Dec_Ref();
    // XP2 declaration 0x2159590
    void Unlink();
    // XP2 declaration 0x2159ff0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2673070
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2672fc0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266eb10
    ~ProtoSignal();
    // XP2 declaration 0x2906920
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2673020
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28e10c0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, const GameCore::City::Instance * args, const GameCore::Unit::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2673170
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26733c0
    ~SignalLink();
    // XP2 declaration 0x2673190
    void Inc_Ref();
    // XP2 declaration 0x2673350
    void Dec_Ref();
    // XP2 declaration 0x2673380
    void Unlink();
    // XP2 declaration 0x2908770
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25089a0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2683d30
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d120
    ~ProtoSignal();
    // XP2 declaration 0x2425020
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2683d90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2be5b80
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, const GameCore::PlotCoord & args, const GameCore::PlotCoord & args, GameCore::BuildingTypes args, GameCore::ImprovementTypes args, GameCore::PlayerTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2508b00
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2684030
    ~SignalLink();
    // XP2 declaration 0x2508b20
    void Inc_Ref();
    // XP2 declaration 0x2683fc0
    void Dec_Ref();
    // XP2 declaration 0x2683ff0
    void Unlink();
    // XP2 declaration 0x2508a60
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID) */
    using CallbackFunction = std::__1::function<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2684150
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26840a0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d0d0
    ~ProtoSignal();
    // XP2 declaration 0x2bd7920
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2684100
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bcac70
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlotCoord args, GameCore::Player::CityID args, GameCore::Player::CityID args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2684250
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x26844a0
    ~SignalLink();
    // XP2 declaration 0x2684270
    void Inc_Ref();
    // XP2 declaration 0x2684430
    void Dec_Ref();
    // XP2 declaration 0x2684460
    void Unlink();
    // XP2 declaration 0x2bd7c40
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &) */
    using CallbackFunction = std::__1::function<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x267f3c0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267f310
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d800
    ~ProtoSignal();
    // XP2 declaration 0x2906de0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267f370
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a139f0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::RandomEventTypes args, const GameCore::Game::PlayerRandomDamageArray & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x267f4c0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267f710
    ~SignalLink();
    // XP2 declaration 0x267f4e0
    void Inc_Ref();
    // XP2 declaration 0x267f6a0
    void Dec_Ref();
    // XP2 declaration 0x267f6d0
    void Unlink();
    // XP2 declaration 0x2909650
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID) */
    using CallbackFunction = std::__1::function<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x26879a0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26878f0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266cc20
    ~ProtoSignal();
    // XP2 declaration 0x2887250
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2687950
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2c0d1e0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::ResourceTypes args, GameCore::Player::CityID args, GameCore::Player::CityID args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2687aa0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2687cf0
    ~SignalLink();
    // XP2 declaration 0x2687ac0
    void Inc_Ref();
    // XP2 declaration 0x2687c80
    void Dec_Ref();
    // XP2 declaration 0x2687cb0
    void Unlink();
    // XP2 declaration 0x2887290
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2628b20
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268a150
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c900
    ~ProtoSignal();
    // XP2 declaration 0x242f2a0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268a1b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b07ca0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::GoodyHutTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2628c80
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268a450
    ~SignalLink();
    // XP2 declaration 0x2628ca0
    void Inc_Ref();
    // XP2 declaration 0x268a3e0
    void Dec_Ref();
    // XP2 declaration 0x268a410
    void Unlink();
    // XP2 declaration 0x2628be0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25c5b90
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2679730
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e070
    ~ProtoSignal();
    // XP2 declaration 0x242a260
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2679790
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2d7d130
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25c5cf0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2679a30
    ~SignalLink();
    // XP2 declaration 0x25c5d10
    void Inc_Ref();
    // XP2 declaration 0x26799c0
    void Dec_Ref();
    // XP2 declaration 0x26799f0
    void Unlink();
    // XP2 declaration 0x25c5c50
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, GameCore::HeroClassTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2690400
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2690350
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266beb0
    ~ProtoSignal();
    // XP2 declaration 0x2906e60
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x26903b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x265aea0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::HeroClassTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2690500
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2660450
    ~SignalLink();
    // XP2 declaration 0x2660350
    void Inc_Ref();
    // XP2 declaration 0x2660380
    void Dec_Ref();
    // XP2 declaration 0x2660410
    void Unlink();
    // XP2 declaration 0x29097b0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x24572f0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x266f4d0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266efc0
    ~ProtoSignal();
    // XP2 declaration 0x241ef40
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x266f530
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2d9dca0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::Map::Plot::Instance * args, GameCore::GreatWorkTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2457450
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x266f7d0
    ~SignalLink();
    // XP2 declaration 0x2457470
    void Inc_Ref();
    // XP2 declaration 0x266f760
    void Dec_Ref();
    // XP2 declaration 0x266f790
    void Unlink();
    // XP2 declaration 0x24573b0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::City::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (GameCore::Unit::Instance *, const GameCore::City::Instance *) */
    using CallbackFunction = std::__1::function<void (GameCore::Unit::Instance *, const GameCore::City::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x245ba10
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2689610
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c9a0
    ~ProtoSignal();
    // XP2 declaration 0x241f110
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2689670
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2423d80
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, const GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x245bb70
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x24e7c70
    ~SignalLink();
    // XP2 declaration 0x245bb90
    void Inc_Ref();
    // XP2 declaration 0x24e7ba0
    void Dec_Ref();
    // XP2 declaration 0x24e7c30
    void Unlink();
    // XP2 declaration 0x245bad0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::City::Instance &) */
    using CallbackFunction = std::__1::function<void (const GameCore::City::Instance &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x268fbe0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268fb30
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266bf50
    ~ProtoSignal();
    // XP2 declaration 0x2906d20
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268fb90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x289be80
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268fce0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268ff30
    ~SignalLink();
    // XP2 declaration 0x268fd00
    void Inc_Ref();
    // XP2 declaration 0x268fec0
    void Dec_Ref();
    // XP2 declaration 0x268fef0
    void Unlink();
    // XP2 declaration 0x2909440
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::City::Instance *) */
    using CallbackFunction = std::__1::function<void (const GameCore::City::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2457eb0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2673e30
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e9d0
    ~ProtoSignal();
    // XP2 declaration 0x241efb0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2673e90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x289bfb0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2458010
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2674130
    ~SignalLink();
    // XP2 declaration 0x2458030
    void Inc_Ref();
    // XP2 declaration 0x26740c0
    void Dec_Ref();
    // XP2 declaration 0x26740f0
    void Unlink();
    // XP2 declaration 0x2457f70
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool) */
    using CallbackFunction = std::__1::function<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2111230
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2671d10
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ec00
    ~ProtoSignal();
    // XP2 declaration 0x2103390
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2103350
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28696d0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, GameCore::BuildingTypes args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2111390
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2111220
    ~SignalLink();
    // XP2 declaration 0x21113b0
    void Inc_Ref();
    // XP2 declaration 0x21111b0
    void Dec_Ref();
    // XP2 declaration 0x21111e0
    void Unlink();
    // XP2 declaration 0x21112f0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2653ad0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2673b20
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266ea20
    ~ProtoSignal();
    // XP2 declaration 0x264c950
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2673b80
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28bcda0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, GameCore::PlayerTypes args, GameCore::CityTransferTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2653c30
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2673e20
    ~SignalLink();
    // XP2 declaration 0x2653c50
    void Inc_Ref();
    // XP2 declaration 0x2673db0
    void Dec_Ref();
    // XP2 declaration 0x2673de0
    void Unlink();
    // XP2 declaration 0x2653b90
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::City::Instance *, bool) */
    using CallbackFunction = std::__1::function<void (const GameCore::City::Instance *, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x262cbb0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2674670
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e8e0
    ~ProtoSignal();
    // XP2 declaration 0x24302b0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x26746d0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28c0380
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x262cd10
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2674970
    ~SignalLink();
    // XP2 declaration 0x262cd30
    void Inc_Ref();
    // XP2 declaration 0x2674900
    void Dec_Ref();
    // XP2 declaration 0x2674930
    void Unlink();
    // XP2 declaration 0x262cc70
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::City::Instance *, int) */
    using CallbackFunction = std::__1::function<void (const GameCore::City::Instance *, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2133620
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x26735f0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266eac0
    ~ProtoSignal();
    // XP2 declaration 0x2128610
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2127860
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x289bf10
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2133780
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2131ab0
    ~SignalLink();
    // XP2 declaration 0x21337a0
    void Inc_Ref();
    // XP2 declaration 0x2131a40
    void Dec_Ref();
    // XP2 declaration 0x2131a70
    void Unlink();
    // XP2 declaration 0x21336e0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, unsigned int, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::City::Instance *, unsigned int, int) */
    using CallbackFunction = std::__1::function<void (const GameCore::City::Instance *, unsigned int, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2690050
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268ffa0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266bf00
    ~ProtoSignal();
    // XP2 declaration 0x269efc0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2690000
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2420360
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, unsigned int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2690150
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2477470
    ~SignalLink();
    // XP2 declaration 0x2477360
    void Inc_Ref();
    // XP2 declaration 0x2477390
    void Dec_Ref();
    // XP2 declaration 0x2477430
    void Unlink();
    // XP2 declaration 0x26a43a0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Governor::Instance *) */
    using CallbackFunction = std::__1::function<void (const GameCore::Governor::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x256e830
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268e2f0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c180
    ~ProtoSignal();
    // XP2 declaration 0x2428090
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268e350
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b0d880
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Governor::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x256e990
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268e5f0
    ~SignalLink();
    // XP2 declaration 0x256e9b0
    void Inc_Ref();
    // XP2 declaration 0x268e580
    void Dec_Ref();
    // XP2 declaration 0x268e5b0
    void Unlink();
    // XP2 declaration 0x256e8f0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25a90e0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268dfe0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c1d0
    ~ProtoSignal();
    // XP2 declaration 0x2429950
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268e040
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b0d980
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Governor::Instance * args, GameCore::GovernorPromotionTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25a9240
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268e2e0
    ~SignalLink();
    // XP2 declaration 0x25a9260
    void Inc_Ref();
    // XP2 declaration 0x268e270
    void Dec_Ref();
    // XP2 declaration 0x268e2a0
    void Unlink();
    // XP2 declaration 0x25a91a0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *, const GameCore::City::Instance *)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Governor::Instance *, const GameCore::City::Instance *) */
    using CallbackFunction = std::__1::function<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x25a8670
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268dcd0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c220
    ~ProtoSignal();
    // XP2 declaration 0x24298d0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268dd30
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a37cb0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Governor::Instance * args, const GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25a87d0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268dfd0
    ~SignalLink();
    // XP2 declaration 0x25a87f0
    void Inc_Ref();
    // XP2 declaration 0x268df60
    void Dec_Ref();
    // XP2 declaration 0x268df90
    void Unlink();
    // XP2 declaration 0x25a8730
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2628ec0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x268a460
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266c8b0
    ~ProtoSignal();
    // XP2 declaration 0x242f380
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x268a4c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2b07d40
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Map::Plot::Instance * args, GameCore::GoodyHutTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2629020
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268a760
    ~SignalLink();
    // XP2 declaration 0x2629040
    void Inc_Ref();
    // XP2 declaration 0x268a6f0
    void Dec_Ref();
    // XP2 declaration 0x268a720
    void Unlink();
    // XP2 declaration 0x2628f80
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x266f170
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x266f0c0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266f010
    ~ProtoSignal();
    // XP2 declaration 0x29c3ee0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x266f120
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2a80940
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, GameCore::GovernmentTypes args, GameCore::GovernmentTypes args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x266f270
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x266f4c0
    ~SignalLink();
    // XP2 declaration 0x266f290
    void Inc_Ref();
    // XP2 declaration 0x266f450
    void Dec_Ref();
    // XP2 declaration 0x266f480
    void Unlink();
    // XP2 declaration 0x29c8320
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::HeroClassTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *, GameCore::HeroClassTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x26907b0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2690700
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266be60
    ~ProtoSignal();
    // No separate body
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction);
    // XP2 declaration 0x2690760
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x269ecd0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, GameCore::HeroClassTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x26908b0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2690b00
    ~SignalLink();
    // XP2 declaration 0x26908d0
    void Inc_Ref();
    // XP2 declaration 0x2690a90
    void Dec_Ref();
    // XP2 declaration 0x2690ac0
    void Unlink();
    // No separate body
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction &);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2082020
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267b730
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266dda0
    ~ProtoSignal();
    // XP2 declaration 0x206ebe0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x206d6c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bf1f70
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, GameCore::PlayerIntroductionTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2082180
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x207fb90
    ~SignalLink();
    // XP2 declaration 0x20821a0
    void Inc_Ref();
    // XP2 declaration 0x207fb20
    void Dec_Ref();
    // XP2 declaration 0x207fb50
    void Unlink();
    // XP2 declaration 0x20820e0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2081740
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2680c80
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266d5d0
    ~ProtoSignal();
    // XP2 declaration 0x206ea30
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x206d640
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2988380
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, GameCore::AllianceTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x20818a0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x207fa30
    ~SignalLink();
    // XP2 declaration 0x20818c0
    void Inc_Ref();
    // XP2 declaration 0x207f9c0
    void Dec_Ref();
    // XP2 declaration 0x207f9f0
    void Unlink();
    // XP2 declaration 0x2081800
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &) */
    using CallbackFunction = std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2676240
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2676190
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e5c0
    ~ProtoSignal();
    // XP2 declaration 0x2987fd0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x26761f0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x206f830
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, GameCore::Diplomacy::Deal::ProposalAction args, const GameCore::Diplomacy::Deal::Instance & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2676340
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2083d20
    ~SignalLink();
    // XP2 declaration 0x2083c00
    void Inc_Ref();
    // XP2 declaration 0x2083c40
    void Dec_Ref();
    // XP2 declaration 0x2083ce0
    void Unlink();
    // XP2 declaration 0x2992f20
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::ContinentTypes)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Unit::Instance *, GameCore::ContinentTypes) */
    using CallbackFunction = std::__1::function<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x265fc60
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2677ce0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266e2f0
    ~ProtoSignal();
    // XP2 declaration 0x265acf0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x2677d40
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x2bc5640
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, GameCore::ContinentTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x265fdc0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x2677fe0
    ~SignalLink();
    // XP2 declaration 0x265fde0
    void Inc_Ref();
    // XP2 declaration 0x2677f70
    void Dec_Ref();
    // XP2 declaration 0x2677fa0
    void Unlink();
    // XP2 declaration 0x265fd20
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int) */
    using CallbackFunction = std::__1::function<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x267af90
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x267aee0
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x266de40
    ~ProtoSignal();
    // XP2 declaration 0x2832990
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x267af40
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x28e0a70
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, GameCore::ImprovementTypes args, GameCore::BuildingTypes args, GameCore::DistrictTypes args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x267b090
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x267b2e0
    ~SignalLink();
    // XP2 declaration 0x267b0b0
    void Inc_Ref();
    // XP2 declaration 0x267b270
    void Dec_Ref();
    // XP2 declaration 0x267b2a0
    void Unlink();
    // XP2 declaration 0x283c1b0
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const std::__1::shared_ptr<GameEffects::IModifierObject> &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (const std::__1::shared_ptr<GameEffects::IModifierObject> &) */
    using CallbackFunction = std::__1::function<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x2562760
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x25deb40
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x242a850
    ~ProtoSignal();
    // XP2 declaration 0x2427d70
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x243c7d0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // XP2 declaration 0x242aaa0
    uint GetSubscriptionCount();
    // XP2 declaration 0x242a8e0
    GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const std::__1::shared_ptr<GameEffects::IModifierObject> & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x25628c0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x243c840
    ~SignalLink();
    // XP2 declaration 0x25628e0
    void Inc_Ref();
    // XP2 declaration 0x243c7a0
    void Dec_Ref();
    // XP2 declaration 0x243c760
    void Unlink();
    // XP2 declaration 0x2562820
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (std::__1::shared_ptr<GameEffects::IModifierObject> &)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (std::__1::shared_ptr<GameEffects::IModifierObject> &) */
    using CallbackFunction = std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> &)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x24431c0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x2449f90
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x241cef0
    ~ProtoSignal();
    // XP2 declaration 0x241bf70
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x243a060
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x241bee0
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(std::__1::shared_ptr<GameEffects::IModifierObject> & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x2443320
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x243a0d0
    ~SignalLink();
    // XP2 declaration 0x2443140
    void Inc_Ref();
    // XP2 declaration 0x243a030
    void Dec_Ref();
    // XP2 declaration 0x2439ff0
    void Unlink();
    // XP2 declaration 0x2443280
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >
namespace GameCore::Message::SignalBase {
class ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > : private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool)>, public GameCore::Message::ISignal {
private:
    /* template argument  = void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool) */
    using CallbackFunction = std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool)>;
    using CollectorResult = GameCore::Message::SignalBase::CollectorDefault<void>::CollectorResult;
    struct SignalLink;
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * m_callbackRing;  // offset 0x8
    // XP2 declaration 0x243f1d0
    void EnsureRing();
    uint m_count;  // offset 0x10
public:
    // XP2 declaration 0x243f160
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    // No separate body
    ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    ProtoSignal(GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &);
    // No separate body
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & operator=(GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > &&);
    // XP2 declaration 0x243a750
    ~ProtoSignal();
    // XP2 declaration 0x241c4a0
    GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    // XP2 declaration 0x243a810
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);  // virtual slot 0
    // No separate body
    uint GetSubscriptionCount();
    // XP2 declaration 0x241b3b0
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(std::__1::shared_ptr<GameEffects::IModifierObject> & args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x243f2d0
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x243a880
    ~SignalLink();
    // XP2 declaration 0x243f2f0
    void Inc_Ref();
    // XP2 declaration 0x243a7e0
    void Dec_Ref();
    // XP2 declaration 0x243a7a0
    void Unlink();
    // XP2 declaration 0x2447100
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold
