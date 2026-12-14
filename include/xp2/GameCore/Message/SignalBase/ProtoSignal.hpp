#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Message/ISignal.hpp"
#include "xp2/GameCore/Message/SignalBase/CollectorInvocation.hpp"

namespace xp2::GameCore::Message::SignalBase {

// Native base: private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Player::Signals::CollectorSum<FixedPointT<8> >, FixedPointT<8> (GameCore::YieldTypes)>
template<> class ProtoSignal<xp2::Type<"FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> >">> : public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x21277e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2128430
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2132c70
    void EnsureRing();
public:
    // XP2 declaration 0x2b3a710
    ~ProtoSignal();
    // XP2 declaration 0x2b3bb10
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Player::Signals::CollectorOne, GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x1fd04d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction"> cb);
    // XP2 declaration 0x1fd06c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x1fd1d30
    void EnsureRing();
public:
    // XP2 declaration 0x2020ec0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CollectorResult Dispatch(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CollectorResult"> Dispatch(xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>"> args);
    // XP2 declaration 0x2b3a490
    ~ProtoSignal();
    // XP2 declaration 0x2b3c870
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>, GameCore::PlotCoord (GameCore::PlayerTypes, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x21a3700
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CollectorResult Dispatch(GameCore::PlayerTypes args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, int args2);
    // XP2 declaration 0x28327d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x283b8a0
    void EnsureRing();
public:
    // XP2 declaration 0x2b3a670
    ~ProtoSignal();
    // XP2 declaration 0x2b3bd30
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction"> method);
    // XP2 declaration 0x2b3bd90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2021560
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CollectorResult Dispatch(GameCore::AI::Control::ControlPriority args, int args, bool args, unsigned int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CollectorResult"> Dispatch(GameCore::AI::Control::ControlPriority args, int args2, bool args3, unsigned int args4);
    // XP2 declaration 0x26b8190
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x26b8320
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x26c1500
    void EnsureRing();
public:
    // XP2 declaration 0x2b3a620
    ~ProtoSignal();
    // XP2 declaration 0x2b3bf90
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

// Native base: private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::CollectorAnd<bool>, bool (GameCore::AI::Control::ControlPriority)>
template<> class ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool>">> : public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x1fd0350
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction"> cb);
    // XP2 declaration 0x1fd05c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x1fd1540
    void EnsureRing();
public:
    // XP2 declaration 0x2b3a530
    ~ProtoSignal();
    // XP2 declaration 0x2b3c5f0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::CollectorOr<bool>, bool (GameCore::AI::Control::ControlPriority)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x1fd0490
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> cb);
    // XP2 declaration 0x1fd0680
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x1fd1ba0
    void EnsureRing();
public:
    // XP2 declaration 0x2020cf0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CollectorResult Dispatch(GameCore::AI::Control::ControlPriority args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CollectorResult"> Dispatch(GameCore::AI::Control::ControlPriority args);
    // XP2 declaration 0x2b3a5d0
    ~ProtoSignal();
    // XP2 declaration 0x2b3c1b0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::CollectorOr<bool>, bool (GameCore::AI::Control::Handle &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x1fe3880
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x1fe3fd0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x1ff9110
    void EnsureRing();
public:
    // XP2 declaration 0x2021270
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CollectorResult Dispatch(GameCore::AI::Control::Handle & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CollectorResult"> Dispatch(GameCore::AI::Control::Handle & args);
    // XP2 declaration 0x2b3a440
    ~ProtoSignal();
    // XP2 declaration 0x2b3ca90
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::CollectorOr<bool>, bool (GameCore::UnitTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2179df0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x217a0f0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2181a80
    void EnsureRing();
public:
    // XP2 declaration 0x21c10d0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CollectorResult Dispatch(GameCore::UnitTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CollectorResult"> Dispatch(GameCore::UnitTypes args);
    // XP2 declaration 0x2b3a760
    ~ProtoSignal();
    // XP2 declaration 0x2b3b8f0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void ()">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2179db0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x217a010
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2181630
    void EnsureRing();
public:
    // XP2 declaration 0x241b350
    ~ProtoSignal();
    // XP2 declaration 0x241b470
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch();
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch();
    // XP2 declaration 0x243eed0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x203b7b0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::AI::AiEvent args, GameCore::AI::GameModifierAnalysis * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::AI::AiEvent args, GameCore::AI::GameModifierAnalysis * args2);
    // XP2 declaration 0x21ac6a0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x21acdf0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x21b3f30
    void EnsureRing();
public:
    // XP2 declaration 0x2b3d130
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2b4d330
    ~ProtoSignal();
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::Control::ControlPriority)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x1fd03f0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x1fd0640
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x1fd1870
    void EnsureRing();
public:
    // XP2 declaration 0x2021170
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::AI::Control::ControlPriority args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::AI::Control::ControlPriority args);
    // XP2 declaration 0x2b3a4e0
    ~ProtoSignal();
    // XP2 declaration 0x2b3c650
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

// Native base: private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::Control::ControlPriority, bool)>
template<> class ProtoSignal<xp2::Type<"void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x1fd02b0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x1fd0600
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x1fd1210
    void EnsureRing();
public:
    // XP2 declaration 0x2b3a580
    ~ProtoSignal();
    // XP2 declaration 0x2b3c3d0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x263db70
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x263f9f0
    void EnsureRing();
public:
    // XP2 declaration 0x266ef70
    ~ProtoSignal();
    // XP2 declaration 0x266f7e0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x266f840
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2832c00
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Barbarian::Instance * args);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x263d9e0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args2);
    // XP2 declaration 0x263dd50
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2640370
    void EnsureRing();
public:
    // XP2 declaration 0x266ed90
    ~ProtoSignal();
    // XP2 declaration 0x26705f0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2670650
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x263df30
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2640cf0
    void EnsureRing();
public:
    // XP2 declaration 0x266ecf0
    ~ProtoSignal();
    // XP2 declaration 0x26713e0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2671440
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x26a6190
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args, GameCore::PlayerTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args2, GameCore::PlayerTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x263ddf0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2640690
    void EnsureRing();
public:
    // XP2 declaration 0x266ede0
    ~ProtoSignal();
    // XP2 declaration 0x2670dc0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2670e20
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x26a5810
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args, GameCore::UnitTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args2, GameCore::UnitTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::TechTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x263dc10
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x263fd20
    void EnsureRing();
public:
    // XP2 declaration 0x266ee30
    ~ProtoSignal();
    // XP2 declaration 0x2670ab0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2670b10
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2829ae0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, GameCore::TechTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Barbarian::Instance * args, GameCore::TechTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x263de90
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x26409c0
    void EnsureRing();
public:
    // XP2 declaration 0x266ed40
    ~ProtoSignal();
    // XP2 declaration 0x26710d0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2671130
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x26a6ab0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, GameCore::Unit::Instance * args, GameCore::PlayerTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Barbarian::Instance * args, GameCore::Unit::Instance * args2, GameCore::PlayerTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::UnitTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x263d6f0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, GameCore::UnitTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Barbarian::Instance * args, GameCore::UnitTypes args2);
    // XP2 declaration 0x263dcb0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2640050
    void EnsureRing();
public:
    // XP2 declaration 0x266ee80
    ~ProtoSignal();
    // XP2 declaration 0x2670850
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x26708b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266eed0
    ~ProtoSignal();
    // XP2 declaration 0x26701e0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2670240
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2670290
    void EnsureRing();
public:
    // XP2 declaration 0x2829b70
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Barbarian::Instance * args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Barbarian::Instance * args, int args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266ef20
    ~ProtoSignal();
    // XP2 declaration 0x266fb50
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x266fbb0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x266fc00
    void EnsureRing();
public:
    // XP2 declaration 0x26b3500
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::BarbarianNameTypes args, const GameCore::City::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::BarbarianNameTypes args, const GameCore::City::Instance * args2);
    // XP2 declaration 0x29c4120
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::BuildingTypes, unsigned int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x200d8e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x200d9d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x20148c0
    void EnsureRing();
public:
    // XP2 declaration 0x2860360
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::BuildingTypes args, unsigned int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::BuildingTypes args, unsigned int args2);
    // XP2 declaration 0x2b3a8f0
    ~ProtoSignal();
    // XP2 declaration 0x2b3add0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x21ac760
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x21acd50
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x21b3c00
    void EnsureRing();
public:
    // XP2 declaration 0x266e840
    ~ProtoSignal();
    // XP2 declaration 0x26725c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2878e90
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::City::Instance * args);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2424be0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x24fe410
    void EnsureRing();
public:
    // XP2 declaration 0x266e980
    ~ProtoSignal();
    // XP2 declaration 0x2674140
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x26741a0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2a17aa0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::BeliefTypes args, GameCore::BeliefTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::City::Instance * args, GameCore::BeliefTypes args2, GameCore::BeliefTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BuildingTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x1fe3910
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x1fe4110
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x1ff9770
    void EnsureRing();
public:
    // XP2 declaration 0x266c400
    ~ProtoSignal();
    // XP2 declaration 0x2671f30
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x28601c0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::BuildingTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::City::Instance * args, GameCore::BuildingTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2424ca0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x24ff670
    void EnsureRing();
public:
    // XP2 declaration 0x266ec50
    ~ProtoSignal();
    // XP2 declaration 0x2671a00
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2671a60
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x28602b0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::BuildingTypes args, int args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::City::Instance * args, GameCore::BuildingTypes args2, int args3, bool args4);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ContinentTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266eb60
    ~ProtoSignal();
    // XP2 declaration 0x2672b50
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2672bb0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2672c00
    void EnsureRing();
public:
    // XP2 declaration 0x2a5c8c0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::ContinentTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::City::Instance * args, GameCore::ContinentTypes args2);
    // XP2 declaration 0x2b34fc0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::GreatWorkTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x242f710
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2629f90
    void EnsureRing();
public:
    // XP2 declaration 0x264cdf0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::GreatWorkTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::City::Instance * args, GameCore::GreatWorkTypes args2);
    // XP2 declaration 0x266bdc0
    ~ProtoSignal();
    // XP2 declaration 0x2690ec0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2690f20
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::Player::Instance &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266ca90
    ~ProtoSignal();
    // XP2 declaration 0x2688920
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2688980
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x26889d0
    void EnsureRing();
public:
    // XP2 declaration 0x2b02540
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2c0d3b0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::Player::Instance & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::City::Instance * args, GameCore::Player::Instance & args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ProjectTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2425c90
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2522e50
    void EnsureRing();
public:
    // XP2 declaration 0x266cef0
    ~ProtoSignal();
    // XP2 declaration 0x26856c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2685720
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x28604a0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::ProjectTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::City::Instance * args, GameCore::ProjectTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2127820
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x21284d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2132fc0
    void EnsureRing();
public:
    // XP2 declaration 0x266e930
    ~ProtoSignal();
    // XP2 declaration 0x2674450
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x28c5470
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, GameCore::ReligionTypes args, GameCore::ReligionTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::City::Instance * args, GameCore::ReligionTypes args2, GameCore::ReligionTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2424d90
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25013a0
    void EnsureRing();
public:
    // XP2 declaration 0x266ebb0
    ~ProtoSignal();
    // XP2 declaration 0x26727e0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2672840
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2a5c7b0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::City::Instance * args, bool args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266c6d0
    ~ProtoSignal();
    // XP2 declaration 0x268b3c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268b420
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x268b470
    void EnsureRing();
public:
    // XP2 declaration 0x281fc40
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::City::Instance * args, const GameCore::Map::Plot::Instance * args, GameCore::WMDTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::City::Instance * args, const GameCore::Map::Plot::Instance * args2, GameCore::WMDTypes args3);
    // XP2 declaration 0x29c7950
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::CivicTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x20377f0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x203a540
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2051810
    void EnsureRing();
public:
    // XP2 declaration 0x2a80b70
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::CivicTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::CivicTypes args);
    // XP2 declaration 0x2b3a6c0
    ~ProtoSignal();
    // XP2 declaration 0x2b3a990
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::CommemorationTypes, GameCore::PlayerTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2429ed0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25b91d0
    void EnsureRing();
public:
    // XP2 declaration 0x266db70
    ~ProtoSignal();
    // XP2 declaration 0x267c850
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267c8b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x299df80
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::CommemorationTypes args, GameCore::PlayerTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::CommemorationTypes args, GameCore::PlayerTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Configuration::MapSourceTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266bff0
    ~ProtoSignal();
    // XP2 declaration 0x268f250
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268f2b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x268f300
    void EnsureRing();
public:
    // XP2 declaration 0x29fb8e0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Configuration::MapSourceTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Configuration::MapSourceTypes args);
    // XP2 declaration 0x2d1bf40
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Congress::Manager &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x203a660
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2051e00
    void EnsureRing();
public:
    // XP2 declaration 0x266da30
    ~ProtoSignal();
    // XP2 declaration 0x267d500
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267d560
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2c4f0f0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Congress::Manager & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Congress::Manager & args);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

// Native base: private GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)>
template<> class ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void>">> : public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d9e0
    ~ProtoSignal();
    // XP2 declaration 0x267dce0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267dd40
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x267dd90
    void EnsureRing();
public:
    // XP2 declaration 0x29f51c0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d990
    ~ProtoSignal();
    // XP2 declaration 0x267d870
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267d8d0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x267d920
    void EnsureRing();
public:
    // XP2 declaration 0x2906da0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2c4f810
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Congress::Manager & args, const GameCore::Congress::Resolution & args, GameCore::PlayerTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Congress::Manager & args, const GameCore::Congress::Resolution & args2, GameCore::PlayerTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::District::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x21033f0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2103430
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x21114f0
    void EnsureRing();
public:
    // XP2 declaration 0x266e610
    ~ProtoSignal();
    // XP2 declaration 0x2675f10
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2886e00
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::District::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::District::Instance * args);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::District::Instance *, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2427c80
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2561380
    void EnsureRing();
public:
    // XP2 declaration 0x266e660
    ~ProtoSignal();
    // XP2 declaration 0x2675c00
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2675c60
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2921770
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::District::Instance * args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::District::Instance * args, bool args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::DistrictTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x1fe38c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x1fe4070
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x1ff9440
    void EnsureRing();
public:
    // XP2 declaration 0x2860710
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::DistrictTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::DistrictTypes args);
    // XP2 declaration 0x2b3a800
    ~ProtoSignal();
    // XP2 declaration 0x2b3b470
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::DistrictTypes, unsigned int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x200d920
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x200db30
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2014f20
    void EnsureRing();
public:
    // XP2 declaration 0x29216d0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::DistrictTypes args, unsigned int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::DistrictTypes args, unsigned int args2);
    // XP2 declaration 0x2b3a8a0
    ~ProtoSignal();
    // XP2 declaration 0x2b3aff0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::EraTypes, GameCore::EraTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x21278a0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2128570
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x21332f0
    void EnsureRing();
public:
    // XP2 declaration 0x266e250
    ~ProtoSignal();
    // XP2 declaration 0x2678300
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x299e270
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::EraTypes args, GameCore::EraTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::EraTypes args, GameCore::EraTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Game::Component::VisualStateSequence, bool &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2667880
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Game::Component::VisualStateSequence args, bool & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Game::Component::VisualStateSequence args, bool & args2);
    // XP2 declaration 0x266c040
    ~ProtoSignal();
    // XP2 declaration 0x268ede0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268ee40
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x268ee90
    void EnsureRing();
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x263d1e0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::ImprovementTypes args, const GameCore::Unit::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::ImprovementTypes args, const GameCore::Unit::Instance * args2);
    // XP2 declaration 0x264c890
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2653690
    void EnsureRing();
public:
    // XP2 declaration 0x266dee0
    ~ProtoSignal();
    // XP2 declaration 0x267a6f0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267a750
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266c0e0
    ~ProtoSignal();
    // XP2 declaration 0x268e970
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    // XP2 declaration 0x268ea20
    void EnsureRing();
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2424d30
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25011a0
    void EnsureRing();
public:
    // XP2 declaration 0x266e3e0
    ~ProtoSignal();
    // XP2 declaration 0x26773b0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2677410
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2d19930
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Map::Plot::Instance * args, GameCore::FeatureTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Map::Plot::Instance * args, GameCore::FeatureTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2103490
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x21034d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x21117b0
    void EnsureRing();
public:
    // XP2 declaration 0x266df80
    ~ProtoSignal();
    // XP2 declaration 0x267a1c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2a3df30
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Map::Plot::Instance * args, GameCore::ImprovementTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Map::Plot::Instance * args, GameCore::ImprovementTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x241f550
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2463480
    void EnsureRing();
public:
    // XP2 declaration 0x266df30
    ~ProtoSignal();
    // XP2 declaration 0x267a3e0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267a440
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2a3dde0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Map::Plot::Instance * args, GameCore::PlayerTypes args, GameCore::ImprovementTypes args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Map::Plot::Instance * args, GameCore::PlayerTypes args2, GameCore::ImprovementTypes args3, bool args4);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2426b30
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x253cbb0
    void EnsureRing();
public:
    // XP2 declaration 0x266ce00
    ~ProtoSignal();
    // XP2 declaration 0x2686150
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x26861b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2d0cb60
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Map::Plot::Instance * args, GameCore::ResourceTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Map::Plot::Instance * args, GameCore::ResourceTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x241f4f0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2463280
    void EnsureRing();
public:
    // XP2 declaration 0x266dfd0
    ~ProtoSignal();
    // XP2 declaration 0x2679eb0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2679f10
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2a3de90
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Map::Plot::Instance * args, const GameCore::ImprovementInitializationParameters & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Map::Plot::Instance * args, const GameCore::ImprovementInitializationParameters & args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d8f0
    ~ProtoSignal();
    // XP2 declaration 0x267e5c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267e620
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x267e670
    void EnsureRing();
public:
    // XP2 declaration 0x29f0f10
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2df2100
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::CityID args, GameCore::CoastalLowlandTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::CityID args, GameCore::CoastalLowlandTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::CityID, GameCore::Player::CityID)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x1fe3950
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x1fe41b0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x1ff9aa0
    void EnsureRing();
public:
    // XP2 declaration 0x266cb30
    ~ProtoSignal();
    // XP2 declaration 0x2687d00
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2c0d450
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::CityID args, GameCore::Player::CityID args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::CityID args, GameCore::Player::CityID args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance &, GameCore::Player::Instance &, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2429e60
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25b87b0
    void EnsureRing();
public:
    // XP2 declaration 0x266d580
    ~ProtoSignal();
    // XP2 declaration 0x2680ea0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2680f00
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2988050
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance & args, GameCore::Player::Instance & args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance & args, GameCore::Player::Instance & args2, int args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2103530
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2103570
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2111a70
    void EnsureRing();
public:
    // XP2 declaration 0x263d8f0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args);
    // XP2 declaration 0x266dc60
    ~ProtoSignal();
    // XP2 declaration 0x267b2f0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x242ecd0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2626cb0
    void EnsureRing();
public:
    // XP2 declaration 0x266dd50
    ~ProtoSignal();
    // XP2 declaration 0x267b950
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267b9b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b353c0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::AgendaTypes args, GameCore::DiplomaticVisibilityTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::AgendaTypes args2, GameCore::DiplomaticVisibilityTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::CivicTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2425560
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x251c920
    void EnsureRing();
public:
    // XP2 declaration 0x266e7f0
    ~ProtoSignal();
    // XP2 declaration 0x2674df0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2674e50
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2a81090
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::CivicTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::CivicTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::EraTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2aeee00
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::EraTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::EraTypes args2);
    // XP2 declaration 0x2b01fe0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2b028c0
    void EnsureRing();
public:
    // XP2 declaration 0x2b3a7b0
    ~ProtoSignal();
    // XP2 declaration 0x2b3b690
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2b3b6f0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::GovernmentTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2426120
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2529ff0
    void EnsureRing();
public:
    // XP2 declaration 0x266e160
    ~ProtoSignal();
    // XP2 declaration 0x2678ca0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2678d00
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2a808a0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::GovernmentTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::GovernmentTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266e110
    ~ProtoSignal();
    // XP2 declaration 0x2679010
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2679070
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x26790c0
    void EnsureRing();
public:
    // XP2 declaration 0x2938990
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2b144f0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::GreatPersonClassTypes args, FixedPointT<8> args, FixedPointT<8> args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::GreatPersonClassTypes args2, xp2::Type<"FixedPointT<8>"> args3, xp2::Type<"FixedPointT<8>"> args4);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x206d500
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x206e6c0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2080530
    void EnsureRing();
public:
    // XP2 declaration 0x266d620
    ~ProtoSignal();
    // XP2 declaration 0x2680000
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2988210
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2427de0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25643e0
    void EnsureRing();
public:
    // XP2 declaration 0x266cae0
    ~ProtoSignal();
    // XP2 declaration 0x26885b0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2688610
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2c0d2c0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args, GameCore::Player::CityID args, GameCore::Player::CityID args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args2, GameCore::Player::CityID args3, GameCore::Player::CityID args4);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x1fe3990
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x1fe4210
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x1ff9cb0
    void EnsureRing();
public:
    // XP2 declaration 0x266cbd0
    ~ProtoSignal();
    // XP2 declaration 0x2687f20
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2c0d820
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args, GameCore::Player::CityID args, GameCore::Player::CityID args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args2, GameCore::Player::CityID args3, GameCore::Player::CityID args4, bool args5);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x206d540
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x206e760
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2080860
    void EnsureRing();
public:
    // XP2 declaration 0x266d670
    ~ProtoSignal();
    // XP2 declaration 0x2680840
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2ab6cb0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args, GameCore::WarTypes args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args2, GameCore::WarTypes args3, bool args4);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x24297a0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25a6340
    void EnsureRing();
public:
    // XP2 declaration 0x266c2c0
    ~ProtoSignal();
    // XP2 declaration 0x268d550
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268d5b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2ab7360
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args, const GameCore::City::Instance & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args2, const GameCore::City::Instance & args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2426470
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2530e40
    void EnsureRing();
public:
    // XP2 declaration 0x266d710
    ~ProtoSignal();
    // XP2 declaration 0x2680220
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2680280
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b25b50
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args, int args, GameCore::PlayerTypes args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::Player::Instance * args2, int args3, GameCore::PlayerTypes args4, bool args5);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::PolicyTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x242ede0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2627250
    void EnsureRing();
public:
    // XP2 declaration 0x266cf90
    ~ProtoSignal();
    // XP2 declaration 0x2684f40
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2684fa0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2a80440
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::PolicyTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::PolicyTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::ResourceTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x24260b0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25295d0
    void EnsureRing();
public:
    // XP2 declaration 0x266ccc0
    ~ProtoSignal();
    // XP2 declaration 0x2686d40
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2686da0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b74870
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::ResourceTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::ResourceTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2424e70
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2502880
    void EnsureRing();
public:
    // XP2 declaration 0x266ce50
    ~ProtoSignal();
    // XP2 declaration 0x2685e40
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2685ea0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b74dd0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::ResourceTypes args, GameCore::ResourceOwnershipTypes args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::ResourceTypes args2, GameCore::ResourceOwnershipTypes args3, int args4);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x242a5b0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25d4cd0
    void EnsureRing();
public:
    // XP2 declaration 0x266cd10
    ~ProtoSignal();
    // XP2 declaration 0x2687050
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x26870b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b74e70
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::ResourceTypes args, const GameCore::Map::Plot::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::ResourceTypes args2, const GameCore::Map::Plot::Instance * args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::TechTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2425500
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x251c720
    void EnsureRing();
public:
    // XP2 declaration 0x266cc70
    ~ProtoSignal();
    // XP2 declaration 0x2687580
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x26875e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b8e740
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, GameCore::TechTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, GameCore::TechTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2430430
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x26335a0
    void EnsureRing();
public:
    // XP2 declaration 0x266d6c0
    ~ProtoSignal();
    // XP2 declaration 0x2680530
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2680590
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b259b0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, bool args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2421f00
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Player::Instance * args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Player::Instance * args, int args2);
    // XP2 declaration 0x266c5e0
    ~ProtoSignal();
    // XP2 declaration 0x268bd60
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268bdc0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x268be10
    void EnsureRing();
public:
    // XP2 declaration 0x29c7810
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2020000
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2020a40
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2024290
    void EnsureRing();
public:
    // XP2 declaration 0x266c090
    ~ProtoSignal();
    // XP2 declaration 0x2687360
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2b855d0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, FixedPointT<8>)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266e480
    ~ProtoSignal();
    // XP2 declaration 0x2676c90
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2676cf0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2676d40
    void EnsureRing();
public:
    // XP2 declaration 0x2b62630
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, FixedPointT<8> args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, xp2::Type<"FixedPointT<8>"> args2);
    // XP2 declaration 0x2c9f0f0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x265ad90
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x265ff90
    void EnsureRing();
public:
    // XP2 declaration 0x266e430
    ~ProtoSignal();
    // XP2 declaration 0x26770a0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2677100
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b626e0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, FixedPointT<8> args, FixedPointT<8> args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, xp2::Type<"FixedPointT<8>"> args2, xp2::Type<"FixedPointT<8>"> args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::BeliefTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266c360
    ~ProtoSignal();
    // XP2 declaration 0x268d140
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268d1a0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x268d1f0
    void EnsureRing();
public:
    // XP2 declaration 0x28499d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2a17b50
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::BeliefTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::BeliefTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2429b60
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25ae4f0
    void EnsureRing();
public:
    // XP2 declaration 0x266ea70
    ~ProtoSignal();
    // XP2 declaration 0x2673810
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2673870
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x281a400
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::City::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::City::Instance * args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x241f5b0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2463680
    void EnsureRing();
public:
    // XP2 declaration 0x266d170
    ~ProtoSignal();
    // XP2 declaration 0x2683a20
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2683a80
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2882fb0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::City::Instance * args, GameCore::Map::Plot::Instance * args, GameCore::Player::CityID args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::City::Instance * args2, GameCore::Map::Plot::Instance * args3, GameCore::Player::CityID args4);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x20b46a0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x20b8ff0
    void EnsureRing();
public:
    // XP2 declaration 0x266d3f0
    ~ProtoSignal();
    // XP2 declaration 0x26815b0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2681610
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2bea180
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::City::Instance * args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::City::Instance * args2, bool args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ContinentTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x265abb0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x265f590
    void EnsureRing();
public:
    // XP2 declaration 0x266e390
    ~ProtoSignal();
    // XP2 declaration 0x26776c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2677720
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2bc55a0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::ContinentTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::ContinentTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::DefeatTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d850
    ~ProtoSignal();
    // XP2 declaration 0x267eea0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267ef00
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x267ef50
    void EnsureRing();
public:
    // XP2 declaration 0x2906a60
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2a34d10
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::DefeatTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::DefeatTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x203a700
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2052130
    void EnsureRing();
public:
    // XP2 declaration 0x206d700
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x266da80
    ~ProtoSignal();
    // XP2 declaration 0x267d2e0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2938f70
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::EmergencyTypes args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::EmergencyTypes args2, int args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2425160
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x250ecd0
    void EnsureRing();
public:
    // XP2 declaration 0x266dcb0
    ~ProtoSignal();
    // XP2 declaration 0x267c010
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267c070
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2aeee90
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::EraTypes args, GameCore::EraTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::EraTypes args2, GameCore::EraTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2645770
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2645d20
    void EnsureRing();
public:
    // XP2 declaration 0x266e340
    ~ProtoSignal();
    // XP2 declaration 0x26779d0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2677a30
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2bc56d0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::FeatureTypes args, GameCore::PlotCoord args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::FeatureTypes args2, GameCore::PlotCoord args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266cdb0
    ~ProtoSignal();
    // XP2 declaration 0x26864c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2686520
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2686570
    void EnsureRing();
public:
    // XP2 declaration 0x297aaf0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::GreatWorkTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::GreatWorkTypes args2);
    // XP2 declaration 0x29c6350
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d940
    ~ProtoSignal();
    // XP2 declaration 0x267e150
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267e1b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x267e200
    void EnsureRing();
public:
    // XP2 declaration 0x29f33e0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2dea0d0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::NamedRiverTypes args, GameCore::RandomEventTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::NamedRiverTypes args2, GameCore::RandomEventTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266c270
    ~ProtoSignal();
    // XP2 declaration 0x268d8c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268d920
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x268d970
    void EnsureRing();
public:
    // XP2 declaration 0x28c5510
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::Player::Instance & args, GameCore::ReligionTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::Player::Instance & args2, GameCore::ReligionTypes args3);
    // XP2 declaration 0x2906960
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266cea0
    ~ProtoSignal();
    // XP2 declaration 0x2685a30
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2685a90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2685ae0
    void EnsureRing();
public:
    // XP2 declaration 0x2906ae0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2b258e0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::PlayerTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::PlayerTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x206d580
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x206e800
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2080bb0
    void EnsureRing();
public:
    // XP2 declaration 0x266e570
    ~ProtoSignal();
    // XP2 declaration 0x26764e0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2c6a400
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::PlayerTypes args, const GameCore::Diplomacy::Deal::Instance & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::PlayerTypes args2, const GameCore::Diplomacy::Deal::Instance & args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x206d5c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x206e8a0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2080ee0
    void EnsureRing();
public:
    // XP2 declaration 0x266e520
    ~ProtoSignal();
    // XP2 declaration 0x2676700
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2c6a4a0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::PlayerTypes args, const GameCore::Diplomacy::Deal::Item::Instance & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::PlayerTypes args2, const GameCore::Diplomacy::Deal::Item::Instance & args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlotCoord)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2424e00
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2501db0
    void EnsureRing();
public:
    // XP2 declaration 0x266de90
    ~ProtoSignal();
    // XP2 declaration 0x267ab70
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267abd0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2a09110
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::PlotCoord args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::PlotCoord args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ReligionTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2179e30
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x217a190
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2181db0
    void EnsureRing();
public:
    // XP2 declaration 0x266c310
    ~ProtoSignal();
    // XP2 declaration 0x267a950
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2a17c20
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::ReligionTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::ReligionTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x24256d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x251db50
    void EnsureRing();
public:
    // XP2 declaration 0x266eca0
    ~ProtoSignal();
    // XP2 declaration 0x26716f0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2671750
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2a179e0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::ReligionTypes args, GameCore::BeliefTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::ReligionTypes args2, GameCore::BeliefTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ResourceTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x264cea0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::ResourceTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::ResourceTypes args2);
    // XP2 declaration 0x266be10
    ~ProtoSignal();
    // XP2 declaration 0x2690b70
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2690bd0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2690c20
    void EnsureRing();
public:
    // XP2 declaration 0x29eed90
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2429730
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25a5920
    void EnsureRing();
public:
    // XP2 declaration 0x266c130
    ~ProtoSignal();
    // XP2 declaration 0x268e600
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268e660
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2dce870
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::SecretSocietyTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::SecretSocietyTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::UnitTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x265a950
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x265ea10
    void EnsureRing();
public:
    // XP2 declaration 0x266e4d0
    ~ProtoSignal();
    // XP2 declaration 0x2676920
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2676980
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2bf54f0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, GameCore::UnitTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, GameCore::UnitTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x242a0c0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25c30b0
    void EnsureRing();
public:
    // XP2 declaration 0x266dbc0
    ~ProtoSignal();
    // XP2 declaration 0x267c540
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267c5a0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x299e310
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, bool args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::City::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x214ead0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x214f7c0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2159f30
    void EnsureRing();
public:
    // XP2 declaration 0x266e6b0
    ~ProtoSignal();
    // XP2 declaration 0x26733d0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x281a320
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, const GameCore::City::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, const GameCore::City::Instance * args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266eb10
    ~ProtoSignal();
    // XP2 declaration 0x2672fc0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2673020
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2673070
    void EnsureRing();
public:
    // XP2 declaration 0x28e10c0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, const GameCore::City::Instance * args, const GameCore::Unit::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, const GameCore::City::Instance * args2, const GameCore::Unit::Instance * args3);
    // XP2 declaration 0x2906920
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::PlotCoord &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266c3b0
    ~ProtoSignal();
    // XP2 declaration 0x268ccd0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268cd30
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x268cd80
    void EnsureRing();
public:
    // XP2 declaration 0x29eb6d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2bc5880
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, const GameCore::PlotCoord & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, const GameCore::PlotCoord & args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2425020
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25089a0
    void EnsureRing();
public:
    // XP2 declaration 0x266d120
    ~ProtoSignal();
    // XP2 declaration 0x2683d30
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2683d90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2be5b80
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, const GameCore::PlotCoord & args, const GameCore::PlotCoord & args, GameCore::BuildingTypes args, GameCore::ImprovementTypes args, GameCore::PlayerTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, const GameCore::PlotCoord & args2, const GameCore::PlotCoord & args3, GameCore::BuildingTypes args4, GameCore::ImprovementTypes args5, GameCore::PlayerTypes args6);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x206d740
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x206ed40
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2082750
    void EnsureRing();
public:
    // XP2 declaration 0x266dc10
    ~ProtoSignal();
    // XP2 declaration 0x267c320
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2b25c10
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, int args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, int, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266e700
    ~ProtoSignal();
    // XP2 declaration 0x26757f0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2675850
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x26758a0
    void EnsureRing();
public:
    // XP2 declaration 0x29f13d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2b85530
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, int args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, int args2, bool args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, int, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x206d780
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x206ede0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2082a80
    void EnsureRing();
public:
    // XP2 declaration 0x2097310
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlayerTypes args, int args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlayerTypes args, int args2, int args3);
    // XP2 declaration 0x2b3a3a0
    ~ProtoSignal();
    // XP2 declaration 0x2b3cf10
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d0d0
    ~ProtoSignal();
    // XP2 declaration 0x26840a0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2684100
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2684150
    void EnsureRing();
public:
    // XP2 declaration 0x2bcac70
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlotCoord args, GameCore::Player::CityID args, GameCore::Player::CityID args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlotCoord args, GameCore::Player::CityID args2, GameCore::Player::CityID args3);
    // XP2 declaration 0x2bd7920
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266cfe0
    ~ProtoSignal();
    // XP2 declaration 0x2684b30
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2684b90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2684be0
    void EnsureRing();
public:
    // XP2 declaration 0x2906e20
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2df2220
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlotCoord args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlotCoord args, bool args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, int, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2426c60
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2543730
    void EnsureRing();
public:
    // XP2 declaration 0x266d030
    ~ProtoSignal();
    // XP2 declaration 0x26847c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2684820
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x29aaa00
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlotCoord args, int args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlotCoord args, int args2, int args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, unsigned int, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2426e70
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2549410
    void EnsureRing();
public:
    // XP2 declaration 0x266d080
    ~ProtoSignal();
    // XP2 declaration 0x26844b0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2684510
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2cc9b80
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::PlotCoord args, unsigned int args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::PlotCoord args, unsigned int args2, int args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ProjectTypes, unsigned int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2860400
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::ProjectTypes args, unsigned int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::ProjectTypes args, unsigned int args2);
    // XP2 declaration 0x2b02290
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2b03650
    void EnsureRing();
public:
    // XP2 declaration 0x2b3a850
    ~ProtoSignal();
    // XP2 declaration 0x2b3b210
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2b3b270
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::RandomEventTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d760
    ~ProtoSignal();
    // XP2 declaration 0x267fbf0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267fc50
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x267fca0
    void EnsureRing();
public:
    // XP2 declaration 0x29745d0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::RandomEventTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::RandomEventTypes args);
    // XP2 declaration 0x29f2e10
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d7b0
    ~ProtoSignal();
    // XP2 declaration 0x267f780
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267f7e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x267f830
    void EnsureRing();
public:
    // XP2 declaration 0x2906d60
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2a13a90
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::RandomEventTypes args, GameCore::PlayerTypes args, unsigned int args, unsigned int args, unsigned int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::RandomEventTypes args, GameCore::PlayerTypes args2, unsigned int args3, unsigned int args4, unsigned int args5);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d800
    ~ProtoSignal();
    // XP2 declaration 0x267f310
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267f370
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x267f3c0
    void EnsureRing();
public:
    // XP2 declaration 0x2906de0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2a139f0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::RandomEventTypes args, const GameCore::Game::PlayerRandomDamageArray & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::RandomEventTypes args, const GameCore::Game::PlayerRandomDamageArray & args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266cc20
    ~ProtoSignal();
    // XP2 declaration 0x26878f0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2687950
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x26879a0
    void EnsureRing();
public:
    // XP2 declaration 0x2887250
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2c0d1e0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::ResourceTypes args, GameCore::Player::CityID args, GameCore::Player::CityID args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::ResourceTypes args, GameCore::Player::CityID args2, GameCore::Player::CityID args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::TeamTypes, GameCore::VictoryTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d8a0
    ~ProtoSignal();
    // XP2 declaration 0x267ea30
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267ea90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x267eae0
    void EnsureRing();
public:
    // XP2 declaration 0x2906b60
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2a34db0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::TeamTypes args, GameCore::VictoryTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::TeamTypes args, GameCore::VictoryTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::TechTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2189c30
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x218a120
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x21911d0
    void EnsureRing();
public:
    // XP2 declaration 0x2b3a940
    ~ProtoSignal();
    // XP2 declaration 0x2b3abb0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2b8e6b0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::TechTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::TechTypes args);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x200dd50
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x200ddb0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2015570
    void EnsureRing();
public:
    // XP2 declaration 0x263d110
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args);
    // XP2 declaration 0x266c4a0
    ~ProtoSignal();
    // XP2 declaration 0x266ff60
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x242f2a0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2628b20
    void EnsureRing();
public:
    // XP2 declaration 0x266c900
    ~ProtoSignal();
    // XP2 declaration 0x268a150
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268a1b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b07ca0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::GoodyHutTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, GameCore::GoodyHutTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x242a260
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25c5b90
    void EnsureRing();
public:
    // XP2 declaration 0x266e070
    ~ProtoSignal();
    // XP2 declaration 0x2679730
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2679790
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2d7d130
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2429cf0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25b4630
    void EnsureRing();
public:
    // XP2 declaration 0x266e0c0
    ~ProtoSignal();
    // XP2 declaration 0x2679420
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2679480
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x29d4350
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args, GameCore::YieldTypes args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args2, GameCore::YieldTypes args3, int args4);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x265aea0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::HeroClassTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, GameCore::HeroClassTypes args2);
    // XP2 declaration 0x266beb0
    ~ProtoSignal();
    // XP2 declaration 0x2690350
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x26903b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2690400
    void EnsureRing();
public:
    // XP2 declaration 0x2906e60
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x241ef40
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x24572f0
    void EnsureRing();
public:
    // XP2 declaration 0x266efc0
    ~ProtoSignal();
    // XP2 declaration 0x266f4d0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x266f530
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2d9dca0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::Map::Plot::Instance * args, GameCore::GreatWorkTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, GameCore::Map::Plot::Instance * args2, GameCore::GreatWorkTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2427900
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2559d10
    void EnsureRing();
public:
    // XP2 declaration 0x266c770
    ~ProtoSignal();
    // XP2 declaration 0x268b050
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268b0b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2c2c5f0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::UnitAbilityTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, GameCore::UnitAbilityTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x24265b0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25370f0
    void EnsureRing();
public:
    // XP2 declaration 0x266c540
    ~ProtoSignal();
    // XP2 declaration 0x268c2d0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268c330
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2c19140
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, GameCore::UnitPromotionTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, GameCore::UnitPromotionTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::City::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x241f110
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2423d80
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, const GameCore::City::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, const GameCore::City::Instance * args2);
private:
    // XP2 declaration 0x245ba10
    void EnsureRing();
public:
    // XP2 declaration 0x266c9a0
    ~ProtoSignal();
    // XP2 declaration 0x2689610
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2689670
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266e750
    ~ProtoSignal();
    // XP2 declaration 0x2675380
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x26753e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2675430
    void EnsureRing();
public:
    // XP2 declaration 0x29069a0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2d99f30
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args, GameCore::Player::Instance & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args2, GameCore::Player::Instance & args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x21035d0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2103610
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2111d30
    void EnsureRing();
public:
    // XP2 declaration 0x266c680
    ~ProtoSignal();
    // XP2 declaration 0x268b7d0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2db9e10
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args, GameCore::WMDTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args2, GameCore::WMDTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::PlotCoord &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266c9f0
    ~ProtoSignal();
    // XP2 declaration 0x2689200
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2689260
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x26892b0
    void EnsureRing();
public:
    // XP2 declaration 0x2906ba0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2d7e4d0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, const GameCore::PlotCoord & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, const GameCore::PlotCoord & args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2424b30
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x243d170
    ~ProtoSignal();
    // XP2 declaration 0x243d230
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x24fd950
    void EnsureRing();
public:
    // XP2 declaration 0x2625130
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, const GameCore::PlotCoord & args, const GameCore::PlotCoord & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, const GameCore::PlotCoord & args2, const GameCore::PlotCoord & args3);
    // XP2 declaration 0x262a5a0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266c450
    ~ProtoSignal();
    // XP2 declaration 0x268c860
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268c8c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x268c910
    void EnsureRing();
public:
    // XP2 declaration 0x2906ce0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2dca900
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, const GameCore::PlotCoord & args, int args, GameCore::RockBandResultTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, const GameCore::PlotCoord & args2, int args3, GameCore::RockBandResultTypes args4);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266c950
    ~ProtoSignal();
    // XP2 declaration 0x26898d0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2689930
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2689980
    void EnsureRing();
public:
    // XP2 declaration 0x2906ca0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2bf1ed0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, int args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, unsigned int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x200d960
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x200da80
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2014bf0
    void EnsureRing();
public:
    // XP2 declaration 0x266c590
    ~ProtoSignal();
    // XP2 declaration 0x268c0b0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x269f080
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(GameCore::Unit::Instance * args, unsigned int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(GameCore::Unit::Instance * args, unsigned int args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x26679b0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(bool args);
    // XP2 declaration 0x266bfa0
    ~ProtoSignal();
    // XP2 declaration 0x268f6c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268f720
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x268f770
    void EnsureRing();
public:
    // XP2 declaration 0x2a5c5c0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266bf50
    ~ProtoSignal();
    // XP2 declaration 0x268fb30
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268fb90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x268fbe0
    void EnsureRing();
public:
    // XP2 declaration 0x289be80
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::City::Instance & args);
    // XP2 declaration 0x2906d20
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266ca40
    ~ProtoSignal();
    // XP2 declaration 0x2688d90
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2688df0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2688e40
    void EnsureRing();
public:
    // XP2 declaration 0x28c8b60
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance & args, GameCore::PlayerTypes args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::City::Instance & args, GameCore::PlayerTypes args2, bool args3);
    // XP2 declaration 0x2906fe0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x241efb0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2457eb0
    void EnsureRing();
public:
    // XP2 declaration 0x266e9d0
    ~ProtoSignal();
    // XP2 declaration 0x2673e30
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2673e90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x289bfb0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::City::Instance * args);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2103350
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2103390
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2111230
    void EnsureRing();
public:
    // XP2 declaration 0x266ec00
    ~ProtoSignal();
    // XP2 declaration 0x2671d10
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x28696d0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, GameCore::BuildingTypes args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::City::Instance * args, GameCore::BuildingTypes args2, bool args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x264c950
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2653ad0
    void EnsureRing();
public:
    // XP2 declaration 0x266ea20
    ~ProtoSignal();
    // XP2 declaration 0x2673b20
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2673b80
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x28bcda0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, GameCore::PlayerTypes args, GameCore::CityTransferTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::City::Instance * args, GameCore::PlayerTypes args2, GameCore::CityTransferTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::ProjectTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266cf40
    ~ProtoSignal();
    // XP2 declaration 0x26852b0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2685310
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2685360
    void EnsureRing();
public:
    // XP2 declaration 0x285f6c0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, GameCore::ProjectTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::City::Instance * args, GameCore::ProjectTypes args2);
    // XP2 declaration 0x29c6210
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::ResourceTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266e890
    ~ProtoSignal();
    // XP2 declaration 0x26749e0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2674a40
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2674a90
    void EnsureRing();
public:
    // XP2 declaration 0x28c0260
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, GameCore::ResourceTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::City::Instance * args, GameCore::ResourceTypes args2);
    // XP2 declaration 0x29f0670
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x24302b0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x262cbb0
    void EnsureRing();
public:
    // XP2 declaration 0x266e8e0
    ~ProtoSignal();
    // XP2 declaration 0x2674670
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x26746d0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x28c0380
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::City::Instance * args, bool args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2127860
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2128610
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2133620
    void EnsureRing();
public:
    // XP2 declaration 0x266eac0
    ~ProtoSignal();
    // XP2 declaration 0x26735f0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x289bf10
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::City::Instance * args, int args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, unsigned int, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2420360
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::City::Instance * args, unsigned int args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::City::Instance * args, unsigned int args2, int args3);
    // XP2 declaration 0x266bf00
    ~ProtoSignal();
    // XP2 declaration 0x268ffa0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2690000
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2690050
    void EnsureRing();
public:
    // XP2 declaration 0x269efc0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Combat::Results &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x21032b0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x21032f0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2110f70
    void EnsureRing();
public:
    // XP2 declaration 0x266e7a0
    ~ProtoSignal();
    // XP2 declaration 0x2675100
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x28e0850
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Combat::Results & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Combat::Results & args);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2428090
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x256e830
    void EnsureRing();
public:
    // XP2 declaration 0x266c180
    ~ProtoSignal();
    // XP2 declaration 0x268e2f0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268e350
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b0d880
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Governor::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Governor::Instance * args);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2429950
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25a90e0
    void EnsureRing();
public:
    // XP2 declaration 0x266c1d0
    ~ProtoSignal();
    // XP2 declaration 0x268dfe0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268e040
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b0d980
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Governor::Instance * args, GameCore::GovernorPromotionTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Governor::Instance * args, GameCore::GovernorPromotionTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *, const GameCore::City::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x24298d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x25a8670
    void EnsureRing();
public:
    // XP2 declaration 0x266c220
    ~ProtoSignal();
    // XP2 declaration 0x268dcd0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268dd30
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2a37cb0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Governor::Instance * args, const GameCore::City::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Governor::Instance * args, const GameCore::City::Instance * args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x242f380
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2628ec0
    void EnsureRing();
public:
    // XP2 declaration 0x266c8b0
    ~ProtoSignal();
    // XP2 declaration 0x268a460
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268a4c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b07d40
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Map::Plot::Instance * args, GameCore::GoodyHutTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Map::Plot::Instance * args, GameCore::GoodyHutTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Map::Plot::Instance *, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2426d70
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2545260
    void EnsureRing();
public:
    // XP2 declaration 0x266d260
    ~ProtoSignal();
    // XP2 declaration 0x2683080
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x26830e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2bd3d30
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Map::Plot::Instance * args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Map::Plot::Instance * args, int args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d1c0
    ~ProtoSignal();
    // XP2 declaration 0x2683610
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2683670
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x26836c0
    void EnsureRing();
public:
    // XP2 declaration 0x281db20
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance & args, GameCore::City::Instance * args, GameCore::Map::Plot::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance & args, GameCore::City::Instance * args2, GameCore::Map::Plot::Instance * args3);
    // XP2 declaration 0x2849a10
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::PlayerTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x214f2a0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance & args, GameCore::PlayerTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance & args, GameCore::PlayerTypes args2);
    // XP2 declaration 0x266d350
    ~ProtoSignal();
    // XP2 declaration 0x2682510
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2682570
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x26825c0
    void EnsureRing();
public:
    // XP2 declaration 0x29c7b90
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d300
    ~ProtoSignal();
    // XP2 declaration 0x26828c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2682920
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2682970
    void EnsureRing();
public:
    // XP2 declaration 0x26ddae0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance & args, GameCore::PlayerTypes args, const char * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance & args, GameCore::PlayerTypes args2, const char * args3);
    // XP2 declaration 0x29c57c0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266e020
    ~ProtoSignal();
    // XP2 declaration 0x2679aa0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2679b00
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2679b50
    void EnsureRing();
public:
    // XP2 declaration 0x29069e0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2b74980
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance & args, GameCore::ResourceTypes args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance & args, GameCore::ResourceTypes args2, int args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, int, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x21dde00
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance & args, int args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance & args, int args2, bool args3);
    // XP2 declaration 0x266d2b0
    ~ProtoSignal();
    // XP2 declaration 0x2682d30
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2682d90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2682de0
    void EnsureRing();
public:
    // XP2 declaration 0x29c76d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x206d680
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x206eb40
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2081cf0
    void EnsureRing();
public:
    // XP2 declaration 0x266ddf0
    ~ProtoSignal();
    // XP2 declaration 0x267b510
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2b350d0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266f010
    ~ProtoSignal();
    // XP2 declaration 0x266f0c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x266f120
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x266f170
    void EnsureRing();
public:
    // XP2 declaration 0x29c3ee0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2a80940
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, GameCore::GovernmentTypes args, GameCore::GovernmentTypes args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args, GameCore::GovernmentTypes args2, GameCore::GovernmentTypes args3, int args4);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::HeroClassTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266be60
    ~ProtoSignal();
    // XP2 declaration 0x2690700
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2690760
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x26907b0
    void EnsureRing();
public:
    // XP2 declaration 0x269ecd0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, GameCore::HeroClassTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args, GameCore::HeroClassTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x206d6c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x206ebe0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2082020
    void EnsureRing();
public:
    // XP2 declaration 0x266dda0
    ~ProtoSignal();
    // XP2 declaration 0x267b730
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2bf1f70
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, GameCore::PlayerIntroductionTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args, GameCore::PlayerIntroductionTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x206d600
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x206e940
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2081210
    void EnsureRing();
public:
    // XP2 declaration 0x266d4e0
    ~ProtoSignal();
    // XP2 declaration 0x2680a60
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x29882b0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x206d640
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x206ea30
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2081740
    void EnsureRing();
public:
    // XP2 declaration 0x266d5d0
    ~ProtoSignal();
    // XP2 declaration 0x2680c80
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2988380
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, GameCore::AllianceTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2, GameCore::AllianceTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x206f830
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, GameCore::Diplomacy::Deal::ProposalAction args, const GameCore::Diplomacy::Deal::Instance & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2, GameCore::Diplomacy::Deal::ProposalAction args3, const GameCore::Diplomacy::Deal::Instance & args4);
    // XP2 declaration 0x266e5c0
    ~ProtoSignal();
    // XP2 declaration 0x2676190
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x26761f0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2676240
    void EnsureRing();
public:
    // XP2 declaration 0x2987fd0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d3a0
    ~ProtoSignal();
    // XP2 declaration 0x26820a0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2682100
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2682150
    void EnsureRing();
public:
    // XP2 declaration 0x2ab89f0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, GameCore::PromiseTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2, GameCore::PromiseTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d530
    ~ProtoSignal();
    // XP2 declaration 0x26811b0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2681210
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2681250
    void EnsureRing();
public:
    // XP2 declaration 0x29c3bb0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2ab7a00
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, unsigned int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2, unsigned int args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x26457d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2645f30
    void EnsureRing();
public:
    // XP2 declaration 0x266d490
    ~ProtoSignal();
    // XP2 declaration 0x26818c0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2681920
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x28e0ee0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, const GameCore::PlotCoord & args, GameCore::WMDTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args, const GameCore::PlotCoord & args2, GameCore::WMDTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2426000
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2528380
    void EnsureRing();
public:
    // XP2 declaration 0x266c630
    ~ProtoSignal();
    // XP2 declaration 0x268b9f0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268ba50
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2b85410
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args, int args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, int, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266d440
    ~ProtoSignal();
    // XP2 declaration 0x2681c30
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2681c90
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2681ce0
    void EnsureRing();
public:
    // XP2 declaration 0x2bc6750
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, int args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args, int args2, int args3);
    // XP2 declaration 0x2c9f130
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, unsigned int, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2421880
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Player::Instance * args, unsigned int args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Player::Instance * args, unsigned int args2, int args3);
    // XP2 declaration 0x266dd00
    ~ProtoSignal();
    // XP2 declaration 0x267bcc0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267bd20
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x267bd70
    void EnsureRing();
public:
    // XP2 declaration 0x269ef40
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266cd60
    ~ProtoSignal();
    // XP2 declaration 0x2686930
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2686990
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x26869e0
    void EnsureRing();
public:
    // XP2 declaration 0x29f3610
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2bce970
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::PlotCoord & args, GameCore::RouteTypes args, GameCore::PlayerTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::PlotCoord & args, GameCore::RouteTypes args2, GameCore::PlayerTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x21ac6e0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x21aceb0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x21b4370
    void EnsureRing();
public:
    // XP2 declaration 0x266c4f0
    ~ProtoSignal();
    // XP2 declaration 0x268c5e0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x28e08e0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Unit::Instance * args);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::ContinentTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x265acf0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x265fc60
    void EnsureRing();
public:
    // XP2 declaration 0x266e2f0
    ~ProtoSignal();
    // XP2 declaration 0x2677ce0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2677d40
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2bc5640
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, GameCore::ContinentTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Unit::Instance * args, GameCore::ContinentTypes args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x265ac50
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x265f8c0
    void EnsureRing();
public:
    // XP2 declaration 0x266e2a0
    ~ProtoSignal();
    // XP2 declaration 0x2677ff0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2678050
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2bc5790
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, GameCore::FeatureTypes args, GameCore::PlotCoord args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Unit::Instance * args, GameCore::FeatureTypes args2, GameCore::PlotCoord args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266de40
    ~ProtoSignal();
    // XP2 declaration 0x267aee0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267af40
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x267af90
    void EnsureRing();
public:
    // XP2 declaration 0x2832990
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x28e0a70
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, GameCore::ImprovementTypes args, GameCore::BuildingTypes args, GameCore::DistrictTypes args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Unit::Instance * args, GameCore::ImprovementTypes args2, GameCore::BuildingTypes args3, GameCore::DistrictTypes args4, int args5);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266c7c0
    ~ProtoSignal();
    // XP2 declaration 0x268ac40
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268aca0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x268acf0
    void EnsureRing();
public:
    // XP2 declaration 0x2907060
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2bec0f0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, GameCore::PlayerTypes args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Unit::Instance * args, GameCore::PlayerTypes args2, int args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x21ac720
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x21acbf0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x21b3550
    void EnsureRing();
public:
    // XP2 declaration 0x266d210
    ~ProtoSignal();
    // XP2 declaration 0x2683390
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2c48090
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266c810
    ~ProtoSignal();
    // XP2 declaration 0x26721b0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2672210
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2672260
    void EnsureRing();
public:
    // XP2 declaration 0x28e0390
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args2);
    // XP2 declaration 0x29068a0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266cb80
    ~ProtoSignal();
    // XP2 declaration 0x26881a0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2688200
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2688250
    void EnsureRing();
public:
    // XP2 declaration 0x2c0d520
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args, GameCore::PlotCoord args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args2, GameCore::PlotCoord args3);
    // XP2 declaration 0x2c9f170
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266c720
    ~ProtoSignal();
    // XP2 declaration 0x2689d40
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2689da0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2689df0
    void EnsureRing();
public:
    // XP2 declaration 0x2906c20
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x2c191d0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Unit::Instance * args, int args2);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, int, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266c860
    ~ProtoSignal();
    // XP2 declaration 0x268a7d0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x268a830
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x268a880
    void EnsureRing();
public:
    // XP2 declaration 0x28e0ba0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameCore::Unit::Instance * args, int args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameCore::Unit::Instance * args, int args2, int args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x241da80
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x241e910
    ~ProtoSignal();
    // XP2 declaration 0x241e960
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameEffects::IRequirement * args, GameEffects::RequirementState args, GameEffects::RequirementState args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameEffects::IRequirement * args, GameEffects::RequirementState args2, GameEffects::RequirementState args3);
    // XP2 declaration 0x243a5c0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x244c930
    void EnsureRing();
public:
    // XP2 declaration 0x2453a60
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x241c3d0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x241d8d0
    ~ProtoSignal();
    // XP2 declaration 0x241dae0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const GameEffects::IRequirementSet * args, GameEffects::RequirementState args, GameEffects::RequirementState args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const GameEffects::IRequirementSet * args, GameEffects::RequirementState args2, GameEffects::RequirementState args3);
    // XP2 declaration 0x243a240
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2446cf0
    void EnsureRing();
public:
    // XP2 declaration 0x244c290
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const std::__1::shared_ptr<GameEffects::IModifierObject> &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2427d70
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x242a850
    ~ProtoSignal();
    // XP2 declaration 0x242a8e0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(const std::__1::shared_ptr<GameEffects::IModifierObject> & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(const xp2::Type<"std::__1::shared_ptr<GameEffects::IModifierObject>"> & args);
    // XP2 declaration 0x242aaa0
    unsigned int GetSubscriptionCount();
    // XP2 declaration 0x243c7d0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2562760
    void EnsureRing();
public:
    // XP2 declaration 0x25deb40
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (int, GameCore::MomentTypes, GameCore::PlayerTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266dad0
    ~ProtoSignal();
    // XP2 declaration 0x267ced0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267cf30
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x267cf80
    void EnsureRing();
public:
    // XP2 declaration 0x2906a20
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x29db7e0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(int args, GameCore::MomentTypes args, GameCore::PlayerTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(int args, GameCore::MomentTypes args2, GameCore::PlayerTypes args3);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x242f630
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2629ac0
    void EnsureRing();
public:
    // XP2 declaration 0x266db20
    ~ProtoSignal();
    // XP2 declaration 0x267cb60
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x267cbc0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x299e020
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(int args, GameCore::MomentTypes args, GameCore::PlayerTypes args, GameCore::PlayerTypes args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(int args, GameCore::MomentTypes args2, GameCore::PlayerTypes args3, GameCore::PlayerTypes args4);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (std::__1::shared_ptr<GameEffects::IModifierObject> &)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x241bee0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(std::__1::shared_ptr<GameEffects::IModifierObject> & args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(xp2::Type<"std::__1::shared_ptr<GameEffects::IModifierObject>"> & args);
    // XP2 declaration 0x241bf70
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x241cef0
    ~ProtoSignal();
    // XP2 declaration 0x243a060
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x24431c0
    void EnsureRing();
public:
    // XP2 declaration 0x2449f90
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x241b3b0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(std::__1::shared_ptr<GameEffects::IModifierObject> & args, bool args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(xp2::Type<"std::__1::shared_ptr<GameEffects::IModifierObject>"> & args, bool args2);
    // XP2 declaration 0x241c4a0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
    // XP2 declaration 0x243a750
    ~ProtoSignal();
    // XP2 declaration 0x243a810
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x243f160
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
private:
    // XP2 declaration 0x243f1d0
    void EnsureRing();
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x2425ab0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x2521d80
    void EnsureRing();
public:
    // XP2 declaration 0x266e1b0
    ~ProtoSignal();
    // XP2 declaration 0x2678520
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2678580
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
    // XP2 declaration 0x2a0d570
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(unsigned int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(unsigned int args);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int, int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x26b31d0
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(unsigned int args, int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(unsigned int args, int args2);
    // XP2 declaration 0x2832750
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    // XP2 declaration 0x283b580
    void EnsureRing();
public:
    // XP2 declaration 0x2b3a3f0
    ~ProtoSignal();
    // XP2 declaration 0x2b3ccb0
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x2b3cd10
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

template<> class ProtoSignal<xp2::Type<"void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">> : private GameCore::Message::SignalBase::CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int, unsigned int)">>, public GameCore::Message::ISignal {
public:
    class SignalLink;
protected:
    ProtoSignal() = default;
public:
    // XP2 declaration 0x266e200
    ~ProtoSignal();
    // XP2 declaration 0x2678890
    // DWARF: ProtoSignal(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction method);
    ProtoSignal(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> method);
    // XP2 declaration 0x26788f0
    virtual bool Unsubscribe(GameCore::Message::Handle & connection);
private:
    // XP2 declaration 0x2678940
    void EnsureRing();
public:
    // XP2 declaration 0x2a0d600
    // DWARF: GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult Dispatch(unsigned int args, unsigned int args);
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CollectorResult"> Dispatch(unsigned int args, unsigned int args2);
    // XP2 declaration 0x2c4efa0
    // DWARF: GameCore::Message::Handle Subscribe(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction cb);
    GameCore::Message::Handle Subscribe(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> cb);
private:
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink"> * m_callbackRing;  // 0x8
    unsigned int m_count;  // 0x10
};

class ProtoSignal<xp2::Type<"FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> >">>::SignalLink {
public:
    // XP2 declaration 0x21318e0
    void Dec_Ref();
    // XP2 declaration 0x2131910
    void Unlink();
    // XP2 declaration 0x2131950
    ~SignalLink();
    // XP2 declaration 0x2132d30
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction"> & callback);
    // XP2 declaration 0x2132dd0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2132df0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> >">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> >">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne">>::SignalLink {
public:
    // XP2 declaration 0x1fd1df0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction"> & callback);
    // XP2 declaration 0x1fd1e90
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction"> & cbf);
    // XP2 declaration 0x1fd1eb0
    void Inc_Ref();
    // XP2 declaration 0x1fd2460
    void Dec_Ref();
    // XP2 declaration 0x1fd2490
    void Unlink();
    // XP2 declaration 0x1fd24d0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>">>::SignalLink {
public:
    // XP2 declaration 0x21a6de0
    void Inc_Ref();
    // XP2 declaration 0x21a6e20
    void Dec_Ref();
    // XP2 declaration 0x21a6ef0
    void Unlink();
    // XP2 declaration 0x21a6f30
    ~SignalLink();
    // XP2 declaration 0x283b960
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction"> & callback);
    // XP2 declaration 0x283ba00
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction"> & cbf);
private:
    ProtoSignal<xp2::Type<"GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >">>::SignalLink {
public:
    // XP2 declaration 0x20273c0
    void Inc_Ref();
    // XP2 declaration 0x2027430
    void Dec_Ref();
    // XP2 declaration 0x2027530
    void Unlink();
    // XP2 declaration 0x2027570
    ~SignalLink();
    // XP2 declaration 0x26c15c0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction"> & callback);
    // XP2 declaration 0x26c1660
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction"> & cbf);
private:
    ProtoSignal<xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool>">>::SignalLink {
public:
    // XP2 declaration 0x1fd1600
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction"> & callback);
    // XP2 declaration 0x1fd16a0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x1fd16c0
    void Inc_Ref();
    // XP2 declaration 0x1fd21d0
    void Dec_Ref();
    // XP2 declaration 0x1fd2200
    void Unlink();
    // XP2 declaration 0x1fd2240
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool>">>::SignalLink {
public:
    // XP2 declaration 0x1fd1c60
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> & callback);
    // XP2 declaration 0x1fd1d00
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x1fd1d20
    void Inc_Ref();
    // XP2 declaration 0x1fd23b0
    void Dec_Ref();
    // XP2 declaration 0x1fd23e0
    void Unlink();
    // XP2 declaration 0x1fd2420
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool>">>::SignalLink {
public:
    // XP2 declaration 0x1ff87a0
    void Dec_Ref();
    // XP2 declaration 0x1ff87d0
    void Unlink();
    // XP2 declaration 0x1ff8810
    ~SignalLink();
    // XP2 declaration 0x1ff91d0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> & callback);
    // XP2 declaration 0x1ff9270
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x1ff9290
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool>">>::SignalLink {
public:
    // XP2 declaration 0x21812b0
    void Dec_Ref();
    // XP2 declaration 0x21812e0
    void Unlink();
    // XP2 declaration 0x2181320
    ~SignalLink();
    // XP2 declaration 0x2181b40
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2181be0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2181c00
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2181200
    void Dec_Ref();
    // XP2 declaration 0x2181230
    void Unlink();
    // XP2 declaration 0x2181270
    ~SignalLink();
    // XP2 declaration 0x21816f0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2181790
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x21817b0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2053280
    void Inc_Ref();
    // XP2 declaration 0x20532b0
    void Dec_Ref();
    // XP2 declaration 0x2053340
    void Unlink();
    // XP2 declaration 0x2053380
    ~SignalLink();
    // XP2 declaration 0x21b3ff0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x21b4090
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
private:
    ProtoSignal<xp2::Type<"void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x1fd1930
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x1fd19d0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x1fd19f0
    void Inc_Ref();
    // XP2 declaration 0x1fd2330
    void Dec_Ref();
    // XP2 declaration 0x1fd2360
    void Unlink();
    // XP2 declaration 0x1fd23a0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x1fd12d0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x1fd1370
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x1fd1390
    void Inc_Ref();
    // XP2 declaration 0x1fd2280
    void Dec_Ref();
    // XP2 declaration 0x1fd22b0
    void Unlink();
    // XP2 declaration 0x1fd22f0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x263fab0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x263fb50
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x263fb70
    void Inc_Ref();
    // XP2 declaration 0x266fa70
    void Dec_Ref();
    // XP2 declaration 0x266faa0
    void Unlink();
    // XP2 declaration 0x266fae0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x263f7b0
    void Inc_Ref();
    // XP2 declaration 0x263f7e0
    void Dec_Ref();
    // XP2 declaration 0x263f870
    void Unlink();
    // XP2 declaration 0x263f8b0
    ~SignalLink();
    // XP2 declaration 0x2640430
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x26404d0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2640db0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2640e50
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2640e70
    void Inc_Ref();
    // XP2 declaration 0x2671670
    void Dec_Ref();
    // XP2 declaration 0x26716a0
    void Unlink();
    // XP2 declaration 0x26716e0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2640750
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x26407f0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2640810
    void Inc_Ref();
    // XP2 declaration 0x2671050
    void Dec_Ref();
    // XP2 declaration 0x2671080
    void Unlink();
    // XP2 declaration 0x26710c0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x263fde0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x263fe80
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x263fea0
    void Inc_Ref();
    // XP2 declaration 0x2670d40
    void Dec_Ref();
    // XP2 declaration 0x2670d70
    void Unlink();
    // XP2 declaration 0x2670db0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2640a80
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2640b20
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2640b40
    void Inc_Ref();
    // XP2 declaration 0x2671360
    void Dec_Ref();
    // XP2 declaration 0x2671390
    void Unlink();
    // XP2 declaration 0x26713d0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x263f2b0
    void Inc_Ref();
    // XP2 declaration 0x263f2e0
    void Dec_Ref();
    // XP2 declaration 0x263f370
    void Unlink();
    // XP2 declaration 0x263f3b0
    ~SignalLink();
    // XP2 declaration 0x2640110
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x26401b0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2670390
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x26703b0
    void Inc_Ref();
    // XP2 declaration 0x2670570
    void Dec_Ref();
    // XP2 declaration 0x26705a0
    void Unlink();
    // XP2 declaration 0x26705e0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x266fd00
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x266fd20
    void Inc_Ref();
    // XP2 declaration 0x266fee0
    void Dec_Ref();
    // XP2 declaration 0x266ff10
    void Unlink();
    // XP2 declaration 0x266ff50
    ~SignalLink();
    // XP2 declaration 0x29c86f0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x20146e0
    void Dec_Ref();
    // XP2 declaration 0x2014710
    void Unlink();
    // XP2 declaration 0x2014750
    ~SignalLink();
    // XP2 declaration 0x2014980
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2014a20
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2014a40
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x21b2530
    void Dec_Ref();
    // XP2 declaration 0x21b2560
    void Unlink();
    // XP2 declaration 0x21b25a0
    ~SignalLink();
    // XP2 declaration 0x21b3cc0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x21b3d60
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x21b3d80
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x24fe4d0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x24fe570
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x24fe590
    void Inc_Ref();
    // XP2 declaration 0x26743d0
    void Dec_Ref();
    // XP2 declaration 0x2674400
    void Unlink();
    // XP2 declaration 0x2674440
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x1ff8900
    void Dec_Ref();
    // XP2 declaration 0x1ff8930
    void Unlink();
    // XP2 declaration 0x1ff8970
    ~SignalLink();
    // XP2 declaration 0x1ff9830
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x1ff98d0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x1ff98f0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x24ff730
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x24ff7d0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x24ff7f0
    void Inc_Ref();
    // XP2 declaration 0x2671c90
    void Dec_Ref();
    // XP2 declaration 0x2671cc0
    void Unlink();
    // XP2 declaration 0x2671d00
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2672d00
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2672d20
    void Inc_Ref();
    // XP2 declaration 0x2672ee0
    void Dec_Ref();
    // XP2 declaration 0x2672f10
    void Unlink();
    // XP2 declaration 0x2672f50
    ~SignalLink();
    // XP2 declaration 0x2b4db30
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x262a050
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x262a0f0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x262a110
    void Inc_Ref();
    // XP2 declaration 0x26547c0
    void Dec_Ref();
    // XP2 declaration 0x2654850
    void Unlink();
    // XP2 declaration 0x2654890
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2688ad0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2688af0
    void Inc_Ref();
    // XP2 declaration 0x2688cb0
    void Dec_Ref();
    // XP2 declaration 0x2688ce0
    void Unlink();
    // XP2 declaration 0x2688d20
    ~SignalLink();
    // XP2 declaration 0x2b043e0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2522f10
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2522fb0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2522fd0
    void Inc_Ref();
    // XP2 declaration 0x2685950
    void Dec_Ref();
    // XP2 declaration 0x2685980
    void Unlink();
    // XP2 declaration 0x26859c0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2131990
    void Dec_Ref();
    // XP2 declaration 0x21319c0
    void Unlink();
    // XP2 declaration 0x2131a00
    ~SignalLink();
    // XP2 declaration 0x2133080
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2133120
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2133140
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2501460
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2501500
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2501520
    void Inc_Ref();
    // XP2 declaration 0x2672a70
    void Dec_Ref();
    // XP2 declaration 0x2672aa0
    void Unlink();
    // XP2 declaration 0x2672ae0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x268b570
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x268b590
    void Inc_Ref();
    // XP2 declaration 0x268b750
    void Dec_Ref();
    // XP2 declaration 0x268b780
    void Unlink();
    // XP2 declaration 0x268b7c0
    ~SignalLink();
    // XP2 declaration 0x29cd650
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x204b6a0
    void Dec_Ref();
    // XP2 declaration 0x204b6d0
    void Unlink();
    // XP2 declaration 0x204b710
    ~SignalLink();
    // XP2 declaration 0x20518d0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2051970
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2051990
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25b9290
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25b9330
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25b9350
    void Inc_Ref();
    // XP2 declaration 0x267cae0
    void Dec_Ref();
    // XP2 declaration 0x267cb10
    void Unlink();
    // XP2 declaration 0x267cb50
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x268f400
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x268f420
    void Inc_Ref();
    // XP2 declaration 0x268f5e0
    void Dec_Ref();
    // XP2 declaration 0x268f610
    void Unlink();
    // XP2 declaration 0x268f650
    ~SignalLink();
    // XP2 declaration 0x2d1e000
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2051ec0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2051f60
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2051f80
    void Inc_Ref();
    // XP2 declaration 0x267d790
    void Dec_Ref();
    // XP2 declaration 0x267d7c0
    void Unlink();
    // XP2 declaration 0x267d800
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x267de90
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x267deb0
    void Inc_Ref();
    // XP2 declaration 0x267e070
    void Dec_Ref();
    // XP2 declaration 0x267e0a0
    void Unlink();
    // XP2 declaration 0x267e0e0
    ~SignalLink();
    // XP2 declaration 0x29f5200
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x267da20
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x267da40
    void Inc_Ref();
    // XP2 declaration 0x267dc00
    void Dec_Ref();
    // XP2 declaration 0x267dc30
    void Unlink();
    // XP2 declaration 0x267dc70
    ~SignalLink();
    // XP2 declaration 0x29095a0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2111470
    void Dec_Ref();
    // XP2 declaration 0x21114a0
    void Unlink();
    // XP2 declaration 0x21114e0
    ~SignalLink();
    // XP2 declaration 0x21115b0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2111650
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2111670
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2561440
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25614e0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2561500
    void Inc_Ref();
    // XP2 declaration 0x2675e90
    void Dec_Ref();
    // XP2 declaration 0x2675ec0
    void Unlink();
    // XP2 declaration 0x2675f00
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x1ff8850
    void Dec_Ref();
    // XP2 declaration 0x1ff8880
    void Unlink();
    // XP2 declaration 0x1ff88c0
    ~SignalLink();
    // XP2 declaration 0x1ff9500
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x1ff95a0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x1ff95c0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2014790
    void Dec_Ref();
    // XP2 declaration 0x20147c0
    void Unlink();
    // XP2 declaration 0x2014800
    ~SignalLink();
    // XP2 declaration 0x2014fe0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2015080
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x20150a0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2131af0
    void Dec_Ref();
    // XP2 declaration 0x2131b20
    void Unlink();
    // XP2 declaration 0x2131b60
    ~SignalLink();
    // XP2 declaration 0x21333b0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2133450
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2133470
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x268ef90
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x268efb0
    void Inc_Ref();
    // XP2 declaration 0x268f170
    void Dec_Ref();
    // XP2 declaration 0x268f1a0
    void Unlink();
    // XP2 declaration 0x268f1e0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x263f030
    void Inc_Ref();
    // XP2 declaration 0x263f060
    void Dec_Ref();
    // XP2 declaration 0x263f0f0
    void Unlink();
    // XP2 declaration 0x263f130
    ~SignalLink();
    // XP2 declaration 0x2653750
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x26537f0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
private:
    ProtoSignal<xp2::Type<"void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x268eb20
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x268eb40
    void Inc_Ref();
    // XP2 declaration 0x268ed00
    void Dec_Ref();
    // XP2 declaration 0x268ed30
    void Unlink();
    // XP2 declaration 0x268ed70
    ~SignalLink();
    // XP2 declaration 0x2695e80
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2501260
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2501300
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2501320
    void Inc_Ref();
    // XP2 declaration 0x2677640
    void Dec_Ref();
    // XP2 declaration 0x2677670
    void Unlink();
    // XP2 declaration 0x26776b0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2111730
    void Dec_Ref();
    // XP2 declaration 0x2111760
    void Unlink();
    // XP2 declaration 0x21117a0
    ~SignalLink();
    // XP2 declaration 0x2111870
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2111910
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2111930
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2463540
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x24635e0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2463600
    void Inc_Ref();
    // XP2 declaration 0x267a670
    void Dec_Ref();
    // XP2 declaration 0x267a6a0
    void Unlink();
    // XP2 declaration 0x267a6e0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x253cc70
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x253cd10
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x253cd30
    void Inc_Ref();
    // XP2 declaration 0x26863e0
    void Dec_Ref();
    // XP2 declaration 0x2686410
    void Unlink();
    // XP2 declaration 0x2686450
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2463340
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x24633e0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2463400
    void Inc_Ref();
    // XP2 declaration 0x267a140
    void Dec_Ref();
    // XP2 declaration 0x267a170
    void Unlink();
    // XP2 declaration 0x267a1b0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x267e770
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x267e790
    void Inc_Ref();
    // XP2 declaration 0x267e950
    void Dec_Ref();
    // XP2 declaration 0x267e980
    void Unlink();
    // XP2 declaration 0x267e9c0
    ~SignalLink();
    // XP2 declaration 0x29f0f50
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x1ff89b0
    void Dec_Ref();
    // XP2 declaration 0x1ff89e0
    void Unlink();
    // XP2 declaration 0x1ff8a20
    ~SignalLink();
    // XP2 declaration 0x1ff9b60
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x1ff9c00
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x1ff9c20
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25b8870
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25b8910
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25b8930
    void Inc_Ref();
    // XP2 declaration 0x2681130
    void Dec_Ref();
    // XP2 declaration 0x2681160
    void Unlink();
    // XP2 declaration 0x26811a0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x21119f0
    void Dec_Ref();
    // XP2 declaration 0x2111a20
    void Unlink();
    // XP2 declaration 0x2111a60
    ~SignalLink();
    // XP2 declaration 0x2111b30
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2111bd0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2111bf0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2626d70
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2626e10
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2626e30
    void Inc_Ref();
    // XP2 declaration 0x267bbe0
    void Dec_Ref();
    // XP2 declaration 0x267bc10
    void Unlink();
    // XP2 declaration 0x267bc50
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x251c9e0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x251ca80
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x251caa0
    void Inc_Ref();
    // XP2 declaration 0x2675080
    void Dec_Ref();
    // XP2 declaration 0x26750b0
    void Unlink();
    // XP2 declaration 0x26750f0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2aefc30
    void Inc_Ref();
    // XP2 declaration 0x2aefc60
    void Dec_Ref();
    // XP2 declaration 0x2aefcf0
    void Unlink();
    // XP2 declaration 0x2aefd30
    ~SignalLink();
    // XP2 declaration 0x2b02980
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2b02a20
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x252a0b0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x252a150
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x252a170
    void Inc_Ref();
    // XP2 declaration 0x2678f30
    void Dec_Ref();
    // XP2 declaration 0x2678f60
    void Unlink();
    // XP2 declaration 0x2678fa0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x26791c0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x26791e0
    void Inc_Ref();
    // XP2 declaration 0x26793a0
    void Dec_Ref();
    // XP2 declaration 0x26793d0
    void Unlink();
    // XP2 declaration 0x2679410
    ~SignalLink();
    // XP2 declaration 0x293a5b0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x207f650
    void Dec_Ref();
    // XP2 declaration 0x207f680
    void Unlink();
    // XP2 declaration 0x207f6c0
    ~SignalLink();
    // XP2 declaration 0x20805f0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2080690
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x20806b0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25644a0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2564540
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2564560
    void Inc_Ref();
    // XP2 declaration 0x2688840
    void Dec_Ref();
    // XP2 declaration 0x2688870
    void Unlink();
    // XP2 declaration 0x26888b0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x1ff8a60
    void Dec_Ref();
    // XP2 declaration 0x1ff8a90
    void Unlink();
    // XP2 declaration 0x1ff8ad0
    ~SignalLink();
    // XP2 declaration 0x1ff9d70
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x1ff9e10
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x1ff9e30
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x207f700
    void Dec_Ref();
    // XP2 declaration 0x207f730
    void Unlink();
    // XP2 declaration 0x207f770
    ~SignalLink();
    // XP2 declaration 0x2080920
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x20809c0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x20809e0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25a6400
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25a64a0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25a64c0
    void Inc_Ref();
    // XP2 declaration 0x268d7e0
    void Dec_Ref();
    // XP2 declaration 0x268d810
    void Unlink();
    // XP2 declaration 0x268d850
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2530f00
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2530fa0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2530fc0
    void Inc_Ref();
    // XP2 declaration 0x26804b0
    void Dec_Ref();
    // XP2 declaration 0x26804e0
    void Unlink();
    // XP2 declaration 0x2680520
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2627310
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x26273b0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x26273d0
    void Inc_Ref();
    // XP2 declaration 0x26851d0
    void Dec_Ref();
    // XP2 declaration 0x2685200
    void Unlink();
    // XP2 declaration 0x2685240
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2529690
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2529730
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2529750
    void Inc_Ref();
    // XP2 declaration 0x2686fd0
    void Dec_Ref();
    // XP2 declaration 0x2687000
    void Unlink();
    // XP2 declaration 0x2687040
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2502940
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25029e0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2502a00
    void Inc_Ref();
    // XP2 declaration 0x26860d0
    void Dec_Ref();
    // XP2 declaration 0x2686100
    void Unlink();
    // XP2 declaration 0x2686140
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25d4d90
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25d4e30
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25d4e50
    void Inc_Ref();
    // XP2 declaration 0x26872e0
    void Dec_Ref();
    // XP2 declaration 0x2687310
    void Unlink();
    // XP2 declaration 0x2687350
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x251c7e0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x251c880
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x251c8a0
    void Inc_Ref();
    // XP2 declaration 0x2687810
    void Dec_Ref();
    // XP2 declaration 0x2687840
    void Unlink();
    // XP2 declaration 0x2687880
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2633660
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2633700
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2633720
    void Inc_Ref();
    // XP2 declaration 0x26807c0
    void Dec_Ref();
    // XP2 declaration 0x26807f0
    void Unlink();
    // XP2 declaration 0x2680830
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x24a44f0
    void Inc_Ref();
    // XP2 declaration 0x24a4520
    void Dec_Ref();
    // XP2 declaration 0x24a45b0
    void Unlink();
    // XP2 declaration 0x24a45f0
    ~SignalLink();
    // XP2 declaration 0x268bf10
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x29cd410
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2024350
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x20243f0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2024410
    void Inc_Ref();
    // XP2 declaration 0x2026860
    void Dec_Ref();
    // XP2 declaration 0x2026890
    void Unlink();
    // XP2 declaration 0x20268d0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2676e40
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2676e60
    void Inc_Ref();
    // XP2 declaration 0x2677020
    void Dec_Ref();
    // XP2 declaration 0x2677050
    void Unlink();
    // XP2 declaration 0x2677090
    ~SignalLink();
    // XP2 declaration 0x2c9f1b0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2660050
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x26600f0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2660110
    void Inc_Ref();
    // XP2 declaration 0x2677330
    void Dec_Ref();
    // XP2 declaration 0x2677360
    void Unlink();
    // XP2 declaration 0x26773a0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x268d2f0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x268d310
    void Inc_Ref();
    // XP2 declaration 0x268d4d0
    void Dec_Ref();
    // XP2 declaration 0x268d500
    void Unlink();
    // XP2 declaration 0x268d540
    ~SignalLink();
    // XP2 declaration 0x284a3a0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25ae5b0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25ae650
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25ae670
    void Inc_Ref();
    // XP2 declaration 0x2673aa0
    void Dec_Ref();
    // XP2 declaration 0x2673ad0
    void Unlink();
    // XP2 declaration 0x2673b10
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2463740
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x24637e0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2463800
    void Inc_Ref();
    // XP2 declaration 0x2683cb0
    void Dec_Ref();
    // XP2 declaration 0x2683ce0
    void Unlink();
    // XP2 declaration 0x2683d20
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x20b90b0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x20b9150
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x20b9170
    void Inc_Ref();
    // XP2 declaration 0x2681840
    void Dec_Ref();
    // XP2 declaration 0x2681870
    void Unlink();
    // XP2 declaration 0x26818b0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x265f650
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x265f6f0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x265f710
    void Inc_Ref();
    // XP2 declaration 0x2677950
    void Dec_Ref();
    // XP2 declaration 0x2677980
    void Unlink();
    // XP2 declaration 0x26779c0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x267f050
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x267f070
    void Inc_Ref();
    // XP2 declaration 0x267f230
    void Dec_Ref();
    // XP2 declaration 0x267f260
    void Unlink();
    // XP2 declaration 0x267f2a0
    ~SignalLink();
    // XP2 declaration 0x2908ae0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x20521f0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2052290
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x20522b0
    void Inc_Ref();
    // XP2 declaration 0x207fbd0
    void Dec_Ref();
    // XP2 declaration 0x207fc00
    void Unlink();
    // XP2 declaration 0x207fc40
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x250ed90
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x250ee30
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x250ee50
    void Inc_Ref();
    // XP2 declaration 0x267c2a0
    void Dec_Ref();
    // XP2 declaration 0x267c2d0
    void Unlink();
    // XP2 declaration 0x267c310
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2645de0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2645e80
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2645ea0
    void Inc_Ref();
    // XP2 declaration 0x2677c60
    void Dec_Ref();
    // XP2 declaration 0x2677c90
    void Unlink();
    // XP2 declaration 0x2677cd0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2686670
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2686690
    void Inc_Ref();
    // XP2 declaration 0x2686850
    void Dec_Ref();
    // XP2 declaration 0x2686880
    void Unlink();
    // XP2 declaration 0x26868c0
    ~SignalLink();
    // XP2 declaration 0x29cb980
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x267e300
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x267e320
    void Inc_Ref();
    // XP2 declaration 0x267e4e0
    void Dec_Ref();
    // XP2 declaration 0x267e510
    void Unlink();
    // XP2 declaration 0x267e550
    ~SignalLink();
    // XP2 declaration 0x29f3420
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x268da70
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x268da90
    void Inc_Ref();
    // XP2 declaration 0x268dc50
    void Dec_Ref();
    // XP2 declaration 0x268dc80
    void Unlink();
    // XP2 declaration 0x268dcc0
    ~SignalLink();
    // XP2 declaration 0x2908820
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2685be0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2685c00
    void Inc_Ref();
    // XP2 declaration 0x2685dc0
    void Dec_Ref();
    // XP2 declaration 0x2685df0
    void Unlink();
    // XP2 declaration 0x2685e30
    ~SignalLink();
    // XP2 declaration 0x2908cb0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x207f7b0
    void Dec_Ref();
    // XP2 declaration 0x207f7e0
    void Unlink();
    // XP2 declaration 0x207f820
    ~SignalLink();
    // XP2 declaration 0x2080c70
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2080d10
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2080d30
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x207f860
    void Dec_Ref();
    // XP2 declaration 0x207f890
    void Unlink();
    // XP2 declaration 0x207f8d0
    ~SignalLink();
    // XP2 declaration 0x2080fa0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2081040
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2081060
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2501e70
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2501f10
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2501f30
    void Inc_Ref();
    // XP2 declaration 0x267ae00
    void Dec_Ref();
    // XP2 declaration 0x267ae30
    void Unlink();
    // XP2 declaration 0x267ae70
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2181360
    void Dec_Ref();
    // XP2 declaration 0x2181390
    void Unlink();
    // XP2 declaration 0x21813d0
    ~SignalLink();
    // XP2 declaration 0x2181e70
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2181f10
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2181f30
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x251dc10
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x251dcb0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x251dcd0
    void Inc_Ref();
    // XP2 declaration 0x2671980
    void Dec_Ref();
    // XP2 declaration 0x26719b0
    void Unlink();
    // XP2 declaration 0x26719f0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x26548d0
    void Inc_Ref();
    // XP2 declaration 0x2654900
    void Dec_Ref();
    // XP2 declaration 0x2654990
    void Unlink();
    // XP2 declaration 0x26549d0
    ~SignalLink();
    // XP2 declaration 0x2690d20
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x29eedd0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25a59e0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25a5a80
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25a5aa0
    void Inc_Ref();
    // XP2 declaration 0x268e890
    void Dec_Ref();
    // XP2 declaration 0x268e8c0
    void Unlink();
    // XP2 declaration 0x268e900
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x265ead0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x265eb70
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x265eb90
    void Inc_Ref();
    // XP2 declaration 0x2676bb0
    void Dec_Ref();
    // XP2 declaration 0x2676be0
    void Unlink();
    // XP2 declaration 0x2676c20
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25c3170
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25c3210
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25c3230
    void Inc_Ref();
    // XP2 declaration 0x267c7d0
    void Dec_Ref();
    // XP2 declaration 0x267c800
    void Unlink();
    // XP2 declaration 0x267c840
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2159560
    void Dec_Ref();
    // XP2 declaration 0x2159590
    void Unlink();
    // XP2 declaration 0x21595d0
    ~SignalLink();
    // XP2 declaration 0x2159ff0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x215a090
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x215a0b0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2673170
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2673190
    void Inc_Ref();
    // XP2 declaration 0x2673350
    void Dec_Ref();
    // XP2 declaration 0x2673380
    void Unlink();
    // XP2 declaration 0x26733c0
    ~SignalLink();
    // XP2 declaration 0x2908770
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x268ce80
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x268cea0
    void Inc_Ref();
    // XP2 declaration 0x268d060
    void Dec_Ref();
    // XP2 declaration 0x268d090
    void Unlink();
    // XP2 declaration 0x268d0d0
    ~SignalLink();
    // XP2 declaration 0x29ee240
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2508a60
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2508b00
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2508b20
    void Inc_Ref();
    // XP2 declaration 0x2683fc0
    void Dec_Ref();
    // XP2 declaration 0x2683ff0
    void Unlink();
    // XP2 declaration 0x2684030
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x207fc80
    void Dec_Ref();
    // XP2 declaration 0x207fcb0
    void Unlink();
    // XP2 declaration 0x207fcf0
    ~SignalLink();
    // XP2 declaration 0x2082810
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x20828b0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x20828d0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x26759a0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x26759c0
    void Inc_Ref();
    // XP2 declaration 0x2675b80
    void Dec_Ref();
    // XP2 declaration 0x2675bb0
    void Unlink();
    // XP2 declaration 0x2675bf0
    ~SignalLink();
    // XP2 declaration 0x29f1410
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x207fd30
    void Dec_Ref();
    // XP2 declaration 0x207fd60
    void Unlink();
    // XP2 declaration 0x207fda0
    ~SignalLink();
    // XP2 declaration 0x2082b40
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2082be0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2082c00
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2684250
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2684270
    void Inc_Ref();
    // XP2 declaration 0x2684430
    void Dec_Ref();
    // XP2 declaration 0x2684460
    void Unlink();
    // XP2 declaration 0x26844a0
    ~SignalLink();
    // XP2 declaration 0x2bd7c40
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2684ce0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2684d00
    void Inc_Ref();
    // XP2 declaration 0x2684ec0
    void Dec_Ref();
    // XP2 declaration 0x2684ef0
    void Unlink();
    // XP2 declaration 0x2684f30
    ~SignalLink();
    // XP2 declaration 0x2909700
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25437f0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2543890
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25438b0
    void Inc_Ref();
    // XP2 declaration 0x2684a50
    void Dec_Ref();
    // XP2 declaration 0x2684a80
    void Unlink();
    // XP2 declaration 0x2684ac0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25494d0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2549570
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2549590
    void Inc_Ref();
    // XP2 declaration 0x2684740
    void Dec_Ref();
    // XP2 declaration 0x2684770
    void Unlink();
    // XP2 declaration 0x26847b0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x28621b0
    void Inc_Ref();
    // XP2 declaration 0x28621e0
    void Dec_Ref();
    // XP2 declaration 0x2862270
    void Unlink();
    // XP2 declaration 0x28622b0
    ~SignalLink();
    // XP2 declaration 0x2b03710
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2b037b0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
private:
    ProtoSignal<xp2::Type<"void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x267fda0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x267fdc0
    void Inc_Ref();
    // XP2 declaration 0x267ff80
    void Dec_Ref();
    // XP2 declaration 0x267ffb0
    void Unlink();
    // XP2 declaration 0x267fff0
    ~SignalLink();
    // XP2 declaration 0x29f2e50
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x267f930
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x267f950
    void Inc_Ref();
    // XP2 declaration 0x267fb10
    void Dec_Ref();
    // XP2 declaration 0x267fb40
    void Unlink();
    // XP2 declaration 0x267fb80
    ~SignalLink();
    // XP2 declaration 0x29094f0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x267f4c0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x267f4e0
    void Inc_Ref();
    // XP2 declaration 0x267f6a0
    void Dec_Ref();
    // XP2 declaration 0x267f6d0
    void Unlink();
    // XP2 declaration 0x267f710
    ~SignalLink();
    // XP2 declaration 0x2909650
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2687aa0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2687ac0
    void Inc_Ref();
    // XP2 declaration 0x2687c80
    void Dec_Ref();
    // XP2 declaration 0x2687cb0
    void Unlink();
    // XP2 declaration 0x2687cf0
    ~SignalLink();
    // XP2 declaration 0x2887290
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x267ebe0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x267ec00
    void Inc_Ref();
    // XP2 declaration 0x267edc0
    void Dec_Ref();
    // XP2 declaration 0x267edf0
    void Unlink();
    // XP2 declaration 0x267ee30
    ~SignalLink();
    // XP2 declaration 0x2908e90
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2190a20
    void Dec_Ref();
    // XP2 declaration 0x2190a50
    void Unlink();
    // XP2 declaration 0x2190a90
    ~SignalLink();
    // XP2 declaration 0x2191290
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2191330
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2191350
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2015630
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x20156d0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x20156f0
    void Inc_Ref();
    // XP2 declaration 0x20157b0
    void Dec_Ref();
    // XP2 declaration 0x20157e0
    void Unlink();
    // XP2 declaration 0x2015820
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2628be0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2628c80
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2628ca0
    void Inc_Ref();
    // XP2 declaration 0x268a3e0
    void Dec_Ref();
    // XP2 declaration 0x268a410
    void Unlink();
    // XP2 declaration 0x268a450
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25c5c50
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25c5cf0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25c5d10
    void Inc_Ref();
    // XP2 declaration 0x26799c0
    void Dec_Ref();
    // XP2 declaration 0x26799f0
    void Unlink();
    // XP2 declaration 0x2679a30
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25b46f0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25b4790
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25b47b0
    void Inc_Ref();
    // XP2 declaration 0x26796b0
    void Dec_Ref();
    // XP2 declaration 0x26796e0
    void Unlink();
    // XP2 declaration 0x2679720
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2660350
    void Inc_Ref();
    // XP2 declaration 0x2660380
    void Dec_Ref();
    // XP2 declaration 0x2660410
    void Unlink();
    // XP2 declaration 0x2660450
    ~SignalLink();
    // XP2 declaration 0x2690500
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x29097b0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x24573b0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2457450
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2457470
    void Inc_Ref();
    // XP2 declaration 0x266f760
    void Dec_Ref();
    // XP2 declaration 0x266f790
    void Unlink();
    // XP2 declaration 0x266f7d0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2559dd0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2559e70
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2559e90
    void Inc_Ref();
    // XP2 declaration 0x268b2e0
    void Dec_Ref();
    // XP2 declaration 0x268b310
    void Unlink();
    // XP2 declaration 0x268b350
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25371b0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2537250
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2537270
    void Inc_Ref();
    // XP2 declaration 0x268c560
    void Dec_Ref();
    // XP2 declaration 0x268c590
    void Unlink();
    // XP2 declaration 0x268c5d0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x245bad0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x245bb70
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x245bb90
    void Inc_Ref();
    // XP2 declaration 0x24e7ba0
    void Dec_Ref();
    // XP2 declaration 0x24e7c30
    void Unlink();
    // XP2 declaration 0x24e7c70
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2675530
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2675550
    void Inc_Ref();
    // XP2 declaration 0x2675710
    void Dec_Ref();
    // XP2 declaration 0x2675740
    void Unlink();
    // XP2 declaration 0x2675780
    ~SignalLink();
    // XP2 declaration 0x29088d0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2111cb0
    void Dec_Ref();
    // XP2 declaration 0x2111ce0
    void Unlink();
    // XP2 declaration 0x2111d20
    ~SignalLink();
    // XP2 declaration 0x2111df0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2111e90
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2111eb0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x26893b0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x26893d0
    void Inc_Ref();
    // XP2 declaration 0x2689590
    void Dec_Ref();
    // XP2 declaration 0x26895c0
    void Unlink();
    // XP2 declaration 0x2689600
    ~SignalLink();
    // XP2 declaration 0x2908f40
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x243d1c0
    void Unlink();
    // XP2 declaration 0x243d200
    void Dec_Ref();
    // XP2 declaration 0x243d2a0
    ~SignalLink();
    // XP2 declaration 0x24fda10
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x24fdab0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x24fdad0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x268ca10
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x268ca30
    void Inc_Ref();
    // XP2 declaration 0x268cbf0
    void Dec_Ref();
    // XP2 declaration 0x268cc20
    void Unlink();
    // XP2 declaration 0x268cc60
    ~SignalLink();
    // XP2 declaration 0x2909390
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2689a80
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2689aa0
    void Inc_Ref();
    // XP2 declaration 0x2689c60
    void Dec_Ref();
    // XP2 declaration 0x2689c90
    void Unlink();
    // XP2 declaration 0x2689cd0
    ~SignalLink();
    // XP2 declaration 0x29092e0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2014840
    void Dec_Ref();
    // XP2 declaration 0x2014870
    void Unlink();
    // XP2 declaration 0x20148b0
    ~SignalLink();
    // XP2 declaration 0x2014cb0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2014d50
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2014d70
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x268f870
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x268f890
    void Inc_Ref();
    // XP2 declaration 0x268fa50
    void Dec_Ref();
    // XP2 declaration 0x268fa80
    void Unlink();
    // XP2 declaration 0x268fac0
    ~SignalLink();
    // XP2 declaration 0x2a64820
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x268fce0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x268fd00
    void Inc_Ref();
    // XP2 declaration 0x268fec0
    void Dec_Ref();
    // XP2 declaration 0x268fef0
    void Unlink();
    // XP2 declaration 0x268ff30
    ~SignalLink();
    // XP2 declaration 0x2909440
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2688f40
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2688f60
    void Inc_Ref();
    // XP2 declaration 0x2689120
    void Dec_Ref();
    // XP2 declaration 0x2689150
    void Unlink();
    // XP2 declaration 0x2689190
    ~SignalLink();
    // XP2 declaration 0x2909e00
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2457f70
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2458010
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2458030
    void Inc_Ref();
    // XP2 declaration 0x26740c0
    void Dec_Ref();
    // XP2 declaration 0x26740f0
    void Unlink();
    // XP2 declaration 0x2674130
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x21111b0
    void Dec_Ref();
    // XP2 declaration 0x21111e0
    void Unlink();
    // XP2 declaration 0x2111220
    ~SignalLink();
    // XP2 declaration 0x21112f0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2111390
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x21113b0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2653b90
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2653c30
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2653c50
    void Inc_Ref();
    // XP2 declaration 0x2673db0
    void Dec_Ref();
    // XP2 declaration 0x2673de0
    void Unlink();
    // XP2 declaration 0x2673e20
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2685460
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2685480
    void Inc_Ref();
    // XP2 declaration 0x2685640
    void Dec_Ref();
    // XP2 declaration 0x2685670
    void Unlink();
    // XP2 declaration 0x26856b0
    ~SignalLink();
    // XP2 declaration 0x29cb740
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2674b90
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2674bb0
    void Inc_Ref();
    // XP2 declaration 0x2674d70
    void Dec_Ref();
    // XP2 declaration 0x2674da0
    void Unlink();
    // XP2 declaration 0x2674de0
    ~SignalLink();
    // XP2 declaration 0x29f06b0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x262cc70
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x262cd10
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x262cd30
    void Inc_Ref();
    // XP2 declaration 0x2674900
    void Dec_Ref();
    // XP2 declaration 0x2674930
    void Unlink();
    // XP2 declaration 0x2674970
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2131a40
    void Dec_Ref();
    // XP2 declaration 0x2131a70
    void Unlink();
    // XP2 declaration 0x2131ab0
    ~SignalLink();
    // XP2 declaration 0x21336e0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2133780
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x21337a0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2477360
    void Inc_Ref();
    // XP2 declaration 0x2477390
    void Dec_Ref();
    // XP2 declaration 0x2477430
    void Unlink();
    // XP2 declaration 0x2477470
    ~SignalLink();
    // XP2 declaration 0x2690150
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x26a43a0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2110ef0
    void Dec_Ref();
    // XP2 declaration 0x2110f20
    void Unlink();
    // XP2 declaration 0x2110f60
    ~SignalLink();
    // XP2 declaration 0x2111030
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x21110d0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x21110f0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x256e8f0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x256e990
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x256e9b0
    void Inc_Ref();
    // XP2 declaration 0x268e580
    void Dec_Ref();
    // XP2 declaration 0x268e5b0
    void Unlink();
    // XP2 declaration 0x268e5f0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25a91a0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25a9240
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25a9260
    void Inc_Ref();
    // XP2 declaration 0x268e270
    void Dec_Ref();
    // XP2 declaration 0x268e2a0
    void Unlink();
    // XP2 declaration 0x268e2e0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x25a8730
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25a87d0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25a87f0
    void Inc_Ref();
    // XP2 declaration 0x268df60
    void Dec_Ref();
    // XP2 declaration 0x268df90
    void Unlink();
    // XP2 declaration 0x268dfd0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2628f80
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2629020
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2629040
    void Inc_Ref();
    // XP2 declaration 0x268a6f0
    void Dec_Ref();
    // XP2 declaration 0x268a720
    void Unlink();
    // XP2 declaration 0x268a760
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2545320
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25453c0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25453e0
    void Inc_Ref();
    // XP2 declaration 0x2683310
    void Dec_Ref();
    // XP2 declaration 0x2683340
    void Unlink();
    // XP2 declaration 0x2683380
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x26837c0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x26837e0
    void Inc_Ref();
    // XP2 declaration 0x26839a0
    void Dec_Ref();
    // XP2 declaration 0x26839d0
    void Unlink();
    // XP2 declaration 0x2683a10
    ~SignalLink();
    // XP2 declaration 0x284a460
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2159a70
    void Inc_Ref();
    // XP2 declaration 0x2159aa0
    void Dec_Ref();
    // XP2 declaration 0x2159b30
    void Unlink();
    // XP2 declaration 0x2159b70
    ~SignalLink();
    // XP2 declaration 0x26826c0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x29cda20
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2682a70
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2682a90
    void Inc_Ref();
    // XP2 declaration 0x2682c50
    void Dec_Ref();
    // XP2 declaration 0x2682c80
    void Unlink();
    // XP2 declaration 0x2682cc0
    ~SignalLink();
    // XP2 declaration 0x29ca750
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2679c50
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2679c70
    void Inc_Ref();
    // XP2 declaration 0x2679e30
    void Dec_Ref();
    // XP2 declaration 0x2679e60
    void Unlink();
    // XP2 declaration 0x2679ea0
    ~SignalLink();
    // XP2 declaration 0x2908980
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x21de780
    void Inc_Ref();
    // XP2 declaration 0x21de7b0
    void Dec_Ref();
    // XP2 declaration 0x21de840
    void Unlink();
    // XP2 declaration 0x21de880
    ~SignalLink();
    // XP2 declaration 0x2682ee0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x29cd1d0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x207fa70
    void Dec_Ref();
    // XP2 declaration 0x207faa0
    void Unlink();
    // XP2 declaration 0x207fae0
    ~SignalLink();
    // XP2 declaration 0x2081db0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2081e50
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2081e70
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x266f270
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x266f290
    void Inc_Ref();
    // XP2 declaration 0x266f450
    void Dec_Ref();
    // XP2 declaration 0x266f480
    void Unlink();
    // XP2 declaration 0x266f4c0
    ~SignalLink();
    // XP2 declaration 0x29c8320
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x26908b0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x26908d0
    void Inc_Ref();
    // XP2 declaration 0x2690a90
    void Dec_Ref();
    // XP2 declaration 0x2690ac0
    void Unlink();
    // XP2 declaration 0x2690b00
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x207fb20
    void Dec_Ref();
    // XP2 declaration 0x207fb50
    void Unlink();
    // XP2 declaration 0x207fb90
    ~SignalLink();
    // XP2 declaration 0x20820e0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2082180
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x20821a0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x207f910
    void Dec_Ref();
    // XP2 declaration 0x207f940
    void Unlink();
    // XP2 declaration 0x207f980
    ~SignalLink();
    // XP2 declaration 0x20812d0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2081370
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2081390
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x207f9c0
    void Dec_Ref();
    // XP2 declaration 0x207f9f0
    void Unlink();
    // XP2 declaration 0x207fa30
    ~SignalLink();
    // XP2 declaration 0x2081800
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x20818a0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x20818c0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2083c00
    void Inc_Ref();
    // XP2 declaration 0x2083c40
    void Dec_Ref();
    // XP2 declaration 0x2083ce0
    void Unlink();
    // XP2 declaration 0x2083d20
    ~SignalLink();
    // XP2 declaration 0x2676340
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2992f20
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2682250
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2682270
    void Inc_Ref();
    // XP2 declaration 0x2682430
    void Dec_Ref();
    // XP2 declaration 0x2682460
    void Unlink();
    // XP2 declaration 0x26824a0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2681350
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2681370
    void Inc_Ref();
    // XP2 declaration 0x2681530
    void Dec_Ref();
    // XP2 declaration 0x2681560
    void Unlink();
    // XP2 declaration 0x26815a0
    ~SignalLink();
    // XP2 declaration 0x29c7ea0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2645ff0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2646090
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x26460b0
    void Inc_Ref();
    // XP2 declaration 0x2681b50
    void Dec_Ref();
    // XP2 declaration 0x2681b80
    void Unlink();
    // XP2 declaration 0x2681bc0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2528440
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25284e0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2528500
    void Inc_Ref();
    // XP2 declaration 0x268bc80
    void Dec_Ref();
    // XP2 declaration 0x268bcb0
    void Unlink();
    // XP2 declaration 0x268bcf0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2681de0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2681e00
    void Inc_Ref();
    // XP2 declaration 0x2681fc0
    void Dec_Ref();
    // XP2 declaration 0x2681ff0
    void Unlink();
    // XP2 declaration 0x2682030
    ~SignalLink();
    // XP2 declaration 0x2c9f280
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x249ae40
    void Inc_Ref();
    // XP2 declaration 0x249ae70
    void Dec_Ref();
    // XP2 declaration 0x249af10
    void Unlink();
    // XP2 declaration 0x249af50
    ~SignalLink();
    // XP2 declaration 0x267be70
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x26a41d0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2686ae0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2686b00
    void Inc_Ref();
    // XP2 declaration 0x2686cc0
    void Dec_Ref();
    // XP2 declaration 0x2686cf0
    void Unlink();
    // XP2 declaration 0x2686d30
    ~SignalLink();
    // XP2 declaration 0x29f3650
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x21b23d0
    void Dec_Ref();
    // XP2 declaration 0x21b2400
    void Unlink();
    // XP2 declaration 0x21b2440
    ~SignalLink();
    // XP2 declaration 0x21b4430
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x21b44d0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x21b44f0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x265fd20
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x265fdc0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x265fde0
    void Inc_Ref();
    // XP2 declaration 0x2677f70
    void Dec_Ref();
    // XP2 declaration 0x2677fa0
    void Unlink();
    // XP2 declaration 0x2677fe0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x265f980
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x265fa20
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x265fa40
    void Inc_Ref();
    // XP2 declaration 0x2678280
    void Dec_Ref();
    // XP2 declaration 0x26782b0
    void Unlink();
    // XP2 declaration 0x26782f0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x267b090
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x267b0b0
    void Inc_Ref();
    // XP2 declaration 0x267b270
    void Dec_Ref();
    // XP2 declaration 0x267b2a0
    void Unlink();
    // XP2 declaration 0x267b2e0
    ~SignalLink();
    // XP2 declaration 0x283c1b0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x268adf0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x268ae10
    void Inc_Ref();
    // XP2 declaration 0x268afd0
    void Dec_Ref();
    // XP2 declaration 0x268b000
    void Unlink();
    // XP2 declaration 0x268b040
    ~SignalLink();
    // XP2 declaration 0x2909fe0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x21b2480
    void Dec_Ref();
    // XP2 declaration 0x21b24b0
    void Unlink();
    // XP2 declaration 0x21b24f0
    ~SignalLink();
    // XP2 declaration 0x21b3610
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x21b36b0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x21b36d0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2672360
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2672380
    void Inc_Ref();
    // XP2 declaration 0x2672540
    void Dec_Ref();
    // XP2 declaration 0x2672570
    void Unlink();
    // XP2 declaration 0x26725b0
    ~SignalLink();
    // XP2 declaration 0x29085a0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2688350
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2688370
    void Inc_Ref();
    // XP2 declaration 0x2688530
    void Dec_Ref();
    // XP2 declaration 0x2688560
    void Unlink();
    // XP2 declaration 0x26885a0
    ~SignalLink();
    // XP2 declaration 0x2c9f330
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2689ef0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2689f10
    void Inc_Ref();
    // XP2 declaration 0x268a0d0
    void Dec_Ref();
    // XP2 declaration 0x268a100
    void Unlink();
    // XP2 declaration 0x268a140
    ~SignalLink();
    // XP2 declaration 0x2909110
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x268a980
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x268a9a0
    void Inc_Ref();
    // XP2 declaration 0x268ab60
    void Dec_Ref();
    // XP2 declaration 0x268ab90
    void Unlink();
    // XP2 declaration 0x268abd0
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x243a550
    void Unlink();
    // XP2 declaration 0x243a590
    void Dec_Ref();
    // XP2 declaration 0x243a630
    ~SignalLink();
    // XP2 declaration 0x244c9f0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x244ca90
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x244cab0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x243a1d0
    void Unlink();
    // XP2 declaration 0x243a210
    void Dec_Ref();
    // XP2 declaration 0x243a2b0
    ~SignalLink();
    // XP2 declaration 0x2446db0
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2446e50
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2446e70
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x243c760
    void Unlink();
    // XP2 declaration 0x243c7a0
    void Dec_Ref();
    // XP2 declaration 0x243c840
    ~SignalLink();
    // XP2 declaration 0x2562820
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x25628c0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x25628e0
    void Inc_Ref();
private:
    ProtoSignal<xp2::Type<"void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x267d080
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x267d0a0
    void Inc_Ref();
    // XP2 declaration 0x267d260
    void Dec_Ref();
    // XP2 declaration 0x267d290
    void Unlink();
    // XP2 declaration 0x267d2d0
    ~SignalLink();
    // XP2 declaration 0x2908a30
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2629b80
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2629c20
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2629c40
    void Inc_Ref();
    // XP2 declaration 0x267cdf0
    void Dec_Ref();
    // XP2 declaration 0x267ce20
    void Unlink();
    // XP2 declaration 0x267ce60
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2439ff0
    void Unlink();
    // XP2 declaration 0x243a030
    void Dec_Ref();
    // XP2 declaration 0x243a0d0
    ~SignalLink();
    // XP2 declaration 0x2443140
    void Inc_Ref();
    // XP2 declaration 0x2443280
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2443320
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
private:
    ProtoSignal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x243a7a0
    void Unlink();
    // XP2 declaration 0x243a7e0
    void Dec_Ref();
    // XP2 declaration 0x243a880
    ~SignalLink();
    // XP2 declaration 0x243f2d0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x243f2f0
    void Inc_Ref();
    // XP2 declaration 0x2447100
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2521e40
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x2521ee0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2521f00
    void Inc_Ref();
    // XP2 declaration 0x26787b0
    void Dec_Ref();
    // XP2 declaration 0x26787e0
    void Unlink();
    // XP2 declaration 0x2678820
    ~SignalLink();
private:
    ProtoSignal<xp2::Type<"void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x26b3660
    void Inc_Ref();
    // XP2 declaration 0x26b3690
    void Dec_Ref();
    // XP2 declaration 0x26b3720
    void Unlink();
    // XP2 declaration 0x26b3760
    ~SignalLink();
    // XP2 declaration 0x283b640
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
    // XP2 declaration 0x283b6e0
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
private:
    ProtoSignal<xp2::Type<"void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

class ProtoSignal<xp2::Type<"void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink {
public:
    // XP2 declaration 0x2678a40
    // DWARF: SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    SignalLink(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & cbf);
    // XP2 declaration 0x2678a60
    void Inc_Ref();
    // XP2 declaration 0x2678c20
    void Dec_Ref();
    // XP2 declaration 0x2678c50
    void Unlink();
    // XP2 declaration 0x2678c90
    ~SignalLink();
    // XP2 declaration 0x2c54310
    // DWARF: size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    size_t AddBefore(const xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & callback);
private:
    ProtoSignal<xp2::Type<"void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Next;  // 0x0
    ProtoSignal<xp2::Type<"void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::SignalLink * Prev;  // 0x8
    xp2::Type<"GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> Function;  // 0x10
    int RefCount;  // 0x40
};

} // namespace xp2::GameCore::Message::SignalBase
