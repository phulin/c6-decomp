#include "xp2/GameCore/Message/Signal.hpp"

namespace xp2::GameCore::Message {

// XP2 pending 0x2b39f20
Signal<xp2::Type<"FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> >">>::Signal(const xp2::Type<"GameCore::Message::Signal<FixedPointT<8> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8> > >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b39f20: push   r14
    0x2b39f22: push   rbx
    0x2b39f23: sub    rsp,0x38
    0x2b39f27: mov    rbx,rdi
    0x2b39f2a: mov    r14,rsp
    0x2b39f2d: mov    rdi,r14
    0x2b39f30: call   1f74410 <std::__1::function<FixedPointT<8u> (GameCore::YieldTypes)>::function(std::__1::function<FixedPointT<8u> (GameCore::YieldTypes)> const&)@plt>
    0x2b39f35: mov    rdi,rbx
    0x2b39f38: mov    rsi,r14
    0x2b39f3b: call   1f76580 <GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8u> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8u> > >::ProtoSignal(std::__1::function<FixedPointT<8u> (GameCore::YieldTypes)>)@plt>
    0x2b39f40: mov    rdi,rsp
    0x2b39f43: call   1f953d0 <std::__1::function<FixedPointT<8u> (GameCore::YieldTypes)>::~function()@plt>
    0x2b39f48: mov    rax,QWORD PTR [rip+0xfce089]        # 3b07fd8 <vtable for GameCore::Message::Signal<FixedPointT<8u> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8u> > >+0x2ada8>
    0x2b39f4f: add    rax,0x10
    0x2b39f53: mov    QWORD PTR [rbx],rax
    0x2b39f56: add    rsp,0x38
    0x2b39f5a: pop    rbx
    0x2b39f5b: pop    r14
    0x2b39f5d: ret
    0x2b39f5e: mov    rbx,rax
    0x2b39f61: mov    rdi,rsp
    0x2b39f64: call   1f953d0 <std::__1::function<FixedPointT<8u> (GameCore::YieldTypes)>::~function()@plt>
    0x2b39f69: mov    rdi,rbx
    0x2b39f6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b39f20);
}

// XP2 pending 0x2b3a1c0
Signal<xp2::Type<"GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne">>::Signal(const xp2::Type<"GameCore::Message::Signal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b3a1c0: push   r14
    0x2b3a1c2: push   rbx
    0x2b3a1c3: sub    rsp,0x38
    0x2b3a1c7: mov    rbx,rdi
    0x2b3a1ca: mov    r14,rsp
    0x2b3a1cd: mov    rdi,r14
    0x2b3a1d0: call   1f21f70 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> const&)@plt>
    0x2b3a1d5: mov    rdi,rbx
    0x2b3a1d8: mov    rsi,r14
    0x2b3a1db: call   1f48d10 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::ProtoSignal(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x2b3a1e0: mov    rdi,rsp
    0x2b3a1e3: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x2b3a1e8: mov    rax,QWORD PTR [rip+0xfd2359]        # 3b0c548 <vtable for GameCore::Message::Signal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>+0x2eeb8>
    0x2b3a1ef: add    rax,0x10
    0x2b3a1f3: mov    QWORD PTR [rbx],rax
    0x2b3a1f6: add    rsp,0x38
    0x2b3a1fa: pop    rbx
    0x2b3a1fb: pop    r14
    0x2b3a1fd: ret
    0x2b3a1fe: mov    rbx,rax
    0x2b3a201: mov    rdi,rsp
    0x2b3a204: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x2b3a209: mov    rdi,rbx
    0x2b3a20c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b3a1c0);
}

// XP2 pending 0x2b39f80
Signal<xp2::Type<"GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>">>::Signal(const xp2::Type<"GameCore::Message::Signal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b39f80: push   r14
    0x2b39f82: push   rbx
    0x2b39f83: sub    rsp,0x38
    0x2b39f87: mov    rbx,rdi
    0x2b39f8a: mov    r14,rsp
    0x2b39f8d: mov    rdi,r14
    0x2b39f90: call   1e4db60 <std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)>::function(std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)> const&)@plt>
    0x2b39f95: mov    rdi,rbx
    0x2b39f98: mov    rsi,r14
    0x2b39f9b: call   1e0d6f0 <GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::ProtoSignal(std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)>)@plt>
    0x2b39fa0: mov    rdi,rsp
    0x2b39fa3: call   1e9d760 <std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)>::~function()@plt>
    0x2b39fa8: mov    rax,QWORD PTR [rip+0xfd2e51]        # 3b0ce00 <vtable for GameCore::Message::Signal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >+0x2fb30>
    0x2b39faf: add    rax,0x10
    0x2b39fb3: mov    QWORD PTR [rbx],rax
    0x2b39fb6: add    rsp,0x38
    0x2b39fba: pop    rbx
    0x2b39fbb: pop    r14
    0x2b39fbd: ret
    0x2b39fbe: mov    rbx,rax
    0x2b39fc1: mov    rdi,rsp
    0x2b39fc4: call   1e9d760 <std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)>::~function()@plt>
    0x2b39fc9: mov    rdi,rbx
    0x2b39fcc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b39f80);
}

// XP2 pending 0x2b39fe0
Signal<xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >">>::Signal(const xp2::Type<"GameCore::Message::Signal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b39fe0: push   r14
    0x2b39fe2: push   rbx
    0x2b39fe3: sub    rsp,0x38
    0x2b39fe7: mov    rbx,rdi
    0x2b39fea: mov    r14,rsp
    0x2b39fed: mov    rdi,r14
    0x2b39ff0: call   1fa81f0 <std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>::function(std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)> const&)@plt>
    0x2b39ff5: mov    rdi,rbx
    0x2b39ff8: mov    rsi,r14
    0x2b39ffb: call   1f293e0 <GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > > >::ProtoSignal(std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>)@plt>
    0x2b3a000: mov    rdi,rsp
    0x2b3a003: call   1e815e0 <std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>::~function()@plt>
    0x2b3a008: mov    rax,QWORD PTR [rip+0xfd7c81]        # 3b11c90 <vtable for GameCore::Message::Signal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > > >+0x34920>
    0x2b3a00f: add    rax,0x10
    0x2b3a013: mov    QWORD PTR [rbx],rax
    0x2b3a016: add    rsp,0x38
    0x2b3a01a: pop    rbx
    0x2b3a01b: pop    r14
    0x2b3a01d: ret
    0x2b3a01e: mov    rbx,rax
    0x2b3a021: mov    rdi,rsp
    0x2b3a024: call   1e815e0 <std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>::~function()@plt>
    0x2b3a029: mov    rdi,rbx
    0x2b3a02c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b39fe0);
}

// XP2 pending 0x2b3a100
Signal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool>">>::Signal(const xp2::Type<"GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b3a100: push   r14
    0x2b3a102: push   rbx
    0x2b3a103: sub    rsp,0x38
    0x2b3a107: mov    rbx,rdi
    0x2b3a10a: mov    r14,rsp
    0x2b3a10d: mov    rdi,r14
    0x2b3a110: call   1f81f90 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function(std::__1::function<bool (GameCore::AI::Control::ControlPriority)> const&)@plt>
    0x2b3a115: mov    rdi,rbx
    0x2b3a118: mov    rsi,r14
    0x2b3a11b: call   1f0b980 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::ProtoSignal(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2b3a120: mov    rdi,rsp
    0x2b3a123: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2b3a128: mov    rax,QWORD PTR [rip+0xfda339]        # 3b14468 <vtable for GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >+0x36f18>
    0x2b3a12f: add    rax,0x10
    0x2b3a133: mov    QWORD PTR [rbx],rax
    0x2b3a136: add    rsp,0x38
    0x2b3a13a: pop    rbx
    0x2b3a13b: pop    r14
    0x2b3a13d: ret
    0x2b3a13e: mov    rbx,rax
    0x2b3a141: mov    rdi,rsp
    0x2b3a144: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2b3a149: mov    rdi,rbx
    0x2b3a14c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b3a100);
}

// XP2 pending 0x2b3a040
Signal<xp2::Type<"bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool>">>::Signal(const xp2::Type<"GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b3a040: push   r14
    0x2b3a042: push   rbx
    0x2b3a043: sub    rsp,0x38
    0x2b3a047: mov    rbx,rdi
    0x2b3a04a: mov    r14,rsp
    0x2b3a04d: mov    rdi,r14
    0x2b3a050: call   1f81f90 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function(std::__1::function<bool (GameCore::AI::Control::ControlPriority)> const&)@plt>
    0x2b3a055: mov    rdi,rbx
    0x2b3a058: mov    rsi,r14
    0x2b3a05b: call   1e923a0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::ProtoSignal(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2b3a060: mov    rdi,rsp
    0x2b3a063: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2b3a068: mov    rax,QWORD PTR [rip+0xfdaad9]        # 3b14b48 <vtable for GameCore::Message::Signal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >+0x37738>
    0x2b3a06f: add    rax,0x10
    0x2b3a073: mov    QWORD PTR [rbx],rax
    0x2b3a076: add    rsp,0x38
    0x2b3a07a: pop    rbx
    0x2b3a07b: pop    r14
    0x2b3a07d: ret
    0x2b3a07e: mov    rbx,rax
    0x2b3a081: mov    rdi,rsp
    0x2b3a084: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2b3a089: mov    rdi,rbx
    0x2b3a08c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b3a040);
}

// XP2 pending 0x2b3a220
Signal<xp2::Type<"bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool>">>::Signal(const xp2::Type<"GameCore::Message::Signal<bool (GameCore::AI::Control::Handle &), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b3a220: push   r14
    0x2b3a222: push   rbx
    0x2b3a223: sub    rsp,0x38
    0x2b3a227: mov    rbx,rdi
    0x2b3a22a: mov    r14,rsp
    0x2b3a22d: mov    rdi,r14
    0x2b3a230: call   1e2edb0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::function(std::__1::function<bool (GameCore::AI::Control::Handle&)> const&)@plt>
    0x2b3a235: mov    rdi,rbx
    0x2b3a238: mov    rsi,r14
    0x2b3a23b: call   1ebc500 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::ProtoSignal(std::__1::function<bool (GameCore::AI::Control::Handle&)>)@plt>
    0x2b3a240: mov    rdi,rsp
    0x2b3a243: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x2b3a248: mov    rax,QWORD PTR [rip+0xfdad79]        # 3b14fc8 <vtable for GameCore::Message::Signal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >+0x37898>
    0x2b3a24f: add    rax,0x10
    0x2b3a253: mov    QWORD PTR [rbx],rax
    0x2b3a256: add    rsp,0x38
    0x2b3a25a: pop    rbx
    0x2b3a25b: pop    r14
    0x2b3a25d: ret
    0x2b3a25e: mov    rbx,rax
    0x2b3a261: mov    rdi,rsp
    0x2b3a264: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x2b3a269: mov    rdi,rbx
    0x2b3a26c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b3a220);
}

// XP2 pending 0x2b39ec0
Signal<xp2::Type<"bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool>">>::Signal(const xp2::Type<"GameCore::Message::Signal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b39ec0: push   r14
    0x2b39ec2: push   rbx
    0x2b39ec3: sub    rsp,0x38
    0x2b39ec7: mov    rbx,rdi
    0x2b39eca: mov    r14,rsp
    0x2b39ecd: mov    rdi,r14
    0x2b39ed0: call   1eee730 <std::__1::function<bool (GameCore::UnitTypes)>::function(std::__1::function<bool (GameCore::UnitTypes)> const&)@plt>
    0x2b39ed5: mov    rdi,rbx
    0x2b39ed8: mov    rsi,r14
    0x2b39edb: call   1e24400 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::ProtoSignal(std::__1::function<bool (GameCore::UnitTypes)>)@plt>
    0x2b39ee0: mov    rdi,rsp
    0x2b39ee3: call   1f29330 <std::__1::function<bool (GameCore::UnitTypes)>::~function()@plt>
    0x2b39ee8: mov    rax,QWORD PTR [rip+0xfcde31]        # 3b07d20 <vtable for GameCore::Message::Signal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >+0x2ab90>
    0x2b39eef: add    rax,0x10
    0x2b39ef3: mov    QWORD PTR [rbx],rax
    0x2b39ef6: add    rsp,0x38
    0x2b39efa: pop    rbx
    0x2b39efb: pop    r14
    0x2b39efd: ret
    0x2b39efe: mov    rbx,rax
    0x2b39f01: mov    rdi,rsp
    0x2b39f04: call   1f29330 <std::__1::function<bool (GameCore::UnitTypes)>::~function()@plt>
    0x2b39f09: mov    rdi,rbx
    0x2b39f0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b39ec0);
}

// XP2 pending 0x241b270
Signal<xp2::Type<"void (), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x241b270: push   r14
    0x241b272: push   rbx
    0x241b273: sub    rsp,0x38
    0x241b277: mov    rbx,rdi
    0x241b27a: mov    r14,rsp
    0x241b27d: mov    rdi,r14
    0x241b280: call   1ee6690 <std::__1::function<void ()>::function(std::__1::function<void ()> const&)@plt>
    0x241b285: mov    rdi,rbx
    0x241b288: mov    rsi,r14
    0x241b28b: call   1f27ec0 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void ()>)@plt>
    0x241b290: mov    rdi,rsp
    0x241b293: call   1f17ae0 <std::__1::function<void ()>::~function()@plt>
    0x241b298: mov    rax,QWORD PTR [rip+0x1706401]        # 3b216a0 <vtable for GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >+0xb08c8>
    0x241b29f: add    rax,0x10
    0x241b2a3: mov    QWORD PTR [rbx],rax
    0x241b2a6: add    rsp,0x38
    0x241b2aa: pop    rbx
    0x241b2ab: pop    r14
    0x241b2ad: ret
    0x241b2ae: mov    rbx,rax
    0x241b2b1: mov    rdi,rsp
    0x241b2b4: call   1f17ae0 <std::__1::function<void ()>::~function()@plt>
    0x241b2b9: mov    rdi,rbx
    0x241b2bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x241b270);
}

// XP2 pending 0x2b3a340
Signal<xp2::Type<"void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b3a340: push   r14
    0x2b3a342: push   rbx
    0x2b3a343: sub    rsp,0x38
    0x2b3a347: mov    rbx,rdi
    0x2b3a34a: mov    r14,rsp
    0x2b3a34d: mov    rdi,r14
    0x2b3a350: call   1ee5d30 <std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>::function(std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)> const&)@plt>
    0x2b3a355: mov    rdi,rbx
    0x2b3a358: mov    rsi,r14
    0x2b3a35b: call   1ef5060 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>)@plt>
    0x2b3a360: mov    rdi,rsp
    0x2b3a363: call   1ec6100 <std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>::~function()@plt>
    0x2b3a368: mov    rax,QWORD PTR [rip+0xfe0459]        # 3b1a7c8 <vtable for GameCore::Message::Signal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x3ceb8>
    0x2b3a36f: add    rax,0x10
    0x2b3a373: mov    QWORD PTR [rbx],rax
    0x2b3a376: add    rsp,0x38
    0x2b3a37a: pop    rbx
    0x2b3a37b: pop    r14
    0x2b3a37d: ret
    0x2b3a37e: mov    rbx,rax
    0x2b3a381: mov    rdi,rsp
    0x2b3a384: call   1ec6100 <std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>::~function()@plt>
    0x2b3a389: mov    rdi,rbx
    0x2b3a38c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b3a340);
}

// XP2 pending 0x2b3a160
Signal<xp2::Type<"void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b3a160: push   r14
    0x2b3a162: push   rbx
    0x2b3a163: sub    rsp,0x38
    0x2b3a167: mov    rbx,rdi
    0x2b3a16a: mov    r14,rsp
    0x2b3a16d: mov    rdi,r14
    0x2b3a170: call   1f383c0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::function(std::__1::function<void (GameCore::AI::Control::ControlPriority)> const&)@plt>
    0x2b3a175: mov    rdi,rbx
    0x2b3a178: mov    rsi,r14
    0x2b3a17b: call   1f20cb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2b3a180: mov    rdi,rsp
    0x2b3a183: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2b3a188: mov    rax,QWORD PTR [rip+0xfdb1c9]        # 3b15358 <vtable for GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >+0x37d68>
    0x2b3a18f: add    rax,0x10
    0x2b3a193: mov    QWORD PTR [rbx],rax
    0x2b3a196: add    rsp,0x38
    0x2b3a19a: pop    rbx
    0x2b3a19b: pop    r14
    0x2b3a19d: ret
    0x2b3a19e: mov    rbx,rax
    0x2b3a1a1: mov    rdi,rsp
    0x2b3a1a4: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2b3a1a9: mov    rdi,rbx
    0x2b3a1ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b3a160);
}

// XP2 pending 0x2b3a0a0
Signal<xp2::Type<"void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b3a0a0: push   r14
    0x2b3a0a2: push   rbx
    0x2b3a0a3: sub    rsp,0x38
    0x2b3a0a7: mov    rbx,rdi
    0x2b3a0aa: mov    r14,rsp
    0x2b3a0ad: mov    rdi,r14
    0x2b3a0b0: call   1fb4680 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::function(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> const&)@plt>
    0x2b3a0b5: mov    rdi,rbx
    0x2b3a0b8: mov    rsi,r14
    0x2b3a0bb: call   1e119d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x2b3a0c0: mov    rdi,rsp
    0x2b3a0c3: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2b3a0c8: mov    rax,QWORD PTR [rip+0xfd68d9]        # 3b109a8 <vtable for GameCore::Message::Signal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x334f8>
    0x2b3a0cf: add    rax,0x10
    0x2b3a0d3: mov    QWORD PTR [rbx],rax
    0x2b3a0d6: add    rsp,0x38
    0x2b3a0da: pop    rbx
    0x2b3a0db: pop    r14
    0x2b3a0dd: ret
    0x2b3a0de: mov    rbx,rax
    0x2b3a0e1: mov    rdi,rsp
    0x2b3a0e4: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2b3a0e9: mov    rdi,rbx
    0x2b3a0ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b3a0a0);
}

// XP2 pending 0x2667b40
Signal<xp2::Type<"void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667b40: push   r14
    0x2667b42: push   rbx
    0x2667b43: sub    rsp,0x38
    0x2667b47: mov    rbx,rdi
    0x2667b4a: mov    r14,rsp
    0x2667b4d: mov    rdi,r14
    0x2667b50: call   1fb0fa0 <std::__1::function<void (GameCore::Barbarian::Instance*)>::function(std::__1::function<void (GameCore::Barbarian::Instance*)> const&)@plt>
    0x2667b55: mov    rdi,rbx
    0x2667b58: mov    rsi,r14
    0x2667b5b: call   1e64410 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Barbarian::Instance*)>)@plt>
    0x2667b60: mov    rdi,rsp
    0x2667b63: call   1e325f0 <std::__1::function<void (GameCore::Barbarian::Instance*)>::~function()@plt>
    0x2667b68: mov    rax,QWORD PTR [rip+0x14a8499]        # 3b10008 <vtable for GameCore::Message::Signal<void (GameCore::Barbarian::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x647d8>
    0x2667b6f: add    rax,0x10
    0x2667b73: mov    QWORD PTR [rbx],rax
    0x2667b76: add    rsp,0x38
    0x2667b7a: pop    rbx
    0x2667b7b: pop    r14
    0x2667b7d: ret
    0x2667b7e: mov    rbx,rax
    0x2667b81: mov    rdi,rsp
    0x2667b84: call   1e325f0 <std::__1::function<void (GameCore::Barbarian::Instance*)>::~function()@plt>
    0x2667b89: mov    rdi,rbx
    0x2667b8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667b40);
}

// XP2 pending 0x2667d00
Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667d00: push   r14
    0x2667d02: push   rbx
    0x2667d03: sub    rsp,0x38
    0x2667d07: mov    rbx,rdi
    0x2667d0a: mov    r14,rsp
    0x2667d0d: mov    rdi,r14
    0x2667d10: call   1f6e2b0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes)>::function(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes)> const&)@plt>
    0x2667d15: mov    rdi,rbx
    0x2667d18: mov    rsi,r14
    0x2667d1b: call   1f813a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes)>)@plt>
    0x2667d20: mov    rdi,rsp
    0x2667d23: call   1e9a390 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes)>::~function()@plt>
    0x2667d28: mov    rax,QWORD PTR [rip+0x149f409]        # 3b07138 <vtable for GameCore::Message::Signal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5b688>
    0x2667d2f: add    rax,0x10
    0x2667d33: mov    QWORD PTR [rbx],rax
    0x2667d36: add    rsp,0x38
    0x2667d3a: pop    rbx
    0x2667d3b: pop    r14
    0x2667d3d: ret
    0x2667d3e: mov    rbx,rax
    0x2667d41: mov    rdi,rsp
    0x2667d44: call   1e9a390 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes)>::~function()@plt>
    0x2667d49: mov    rdi,rbx
    0x2667d4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667d00);
}

// XP2 pending 0x2667ee0
Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667ee0: push   r14
    0x2667ee2: push   rbx
    0x2667ee3: sub    rsp,0x38
    0x2667ee7: mov    rbx,rdi
    0x2667eea: mov    r14,rsp
    0x2667eed: mov    rdi,r14
    0x2667ef0: call   1e1e5f0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)>::function(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)> const&)@plt>
    0x2667ef5: mov    rdi,rbx
    0x2667ef8: mov    rsi,r14
    0x2667efb: call   1f1a360 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)>)@plt>
    0x2667f00: mov    rdi,rsp
    0x2667f03: call   1f76200 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x2667f08: mov    rax,QWORD PTR [rip+0x14a92f9]        # 3b11208 <vtable for GameCore::Message::Signal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x65438>
    0x2667f0f: add    rax,0x10
    0x2667f13: mov    QWORD PTR [rbx],rax
    0x2667f16: add    rsp,0x38
    0x2667f1a: pop    rbx
    0x2667f1b: pop    r14
    0x2667f1d: ret
    0x2667f1e: mov    rbx,rax
    0x2667f21: mov    rdi,rsp
    0x2667f24: call   1f76200 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x2667f29: mov    rdi,rbx
    0x2667f2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667ee0);
}

// XP2 pending 0x2667e20
Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667e20: push   r14
    0x2667e22: push   rbx
    0x2667e23: sub    rsp,0x38
    0x2667e27: mov    rbx,rdi
    0x2667e2a: mov    r14,rsp
    0x2667e2d: mov    rdi,r14
    0x2667e30: call   1f99eb0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::function(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)> const&)@plt>
    0x2667e35: mov    rdi,rbx
    0x2667e38: mov    rsi,r14
    0x2667e3b: call   1e7d2c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>)@plt>
    0x2667e40: mov    rdi,rsp
    0x2667e43: call   1e35330 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::~function()@plt>
    0x2667e48: mov    rax,QWORD PTR [rip+0x14a0a31]        # 3b08880 <vtable for GameCore::Message::Signal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5cbf0>
    0x2667e4f: add    rax,0x10
    0x2667e53: mov    QWORD PTR [rbx],rax
    0x2667e56: add    rsp,0x38
    0x2667e5a: pop    rbx
    0x2667e5b: pop    r14
    0x2667e5d: ret
    0x2667e5e: mov    rbx,rax
    0x2667e61: mov    rdi,rsp
    0x2667e64: call   1e35330 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::~function()@plt>
    0x2667e69: mov    rdi,rbx
    0x2667e6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667e20);
}

// XP2 pending 0x2667dc0
Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667dc0: push   r14
    0x2667dc2: push   rbx
    0x2667dc3: sub    rsp,0x38
    0x2667dc7: mov    rbx,rdi
    0x2667dca: mov    r14,rsp
    0x2667dcd: mov    rdi,r14
    0x2667dd0: call   1e84370 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::function(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)> const&)@plt>
    0x2667dd5: mov    rdi,rbx
    0x2667dd8: mov    rsi,r14
    0x2667ddb: call   1e0e470 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>)@plt>
    0x2667de0: mov    rdi,rsp
    0x2667de3: call   1e4f4d0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x2667de8: mov    rax,QWORD PTR [rip+0x14a48d9]        # 3b0c6c8 <vtable for GameCore::Message::Signal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x60ad8>
    0x2667def: add    rax,0x10
    0x2667df3: mov    QWORD PTR [rbx],rax
    0x2667df6: add    rsp,0x38
    0x2667dfa: pop    rbx
    0x2667dfb: pop    r14
    0x2667dfd: ret
    0x2667dfe: mov    rbx,rax
    0x2667e01: mov    rdi,rsp
    0x2667e04: call   1e4f4d0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x2667e09: mov    rdi,rbx
    0x2667e0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667dc0);
}

// XP2 pending 0x2667e80
Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667e80: push   r14
    0x2667e82: push   rbx
    0x2667e83: sub    rsp,0x38
    0x2667e87: mov    rbx,rdi
    0x2667e8a: mov    r14,rsp
    0x2667e8d: mov    rdi,r14
    0x2667e90: call   1e30850 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes)>::function(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes)> const&)@plt>
    0x2667e95: mov    rdi,rbx
    0x2667e98: mov    rsi,r14
    0x2667e9b: call   1ec6bb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes)>)@plt>
    0x2667ea0: mov    rdi,rsp
    0x2667ea3: call   1e34b30 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes)>::~function()@plt>
    0x2667ea8: mov    rax,QWORD PTR [rip+0x14ae529]        # 3b163d8 <vtable for GameCore::Message::Signal<void (GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6a6a8>
    0x2667eaf: add    rax,0x10
    0x2667eb3: mov    QWORD PTR [rbx],rax
    0x2667eb6: add    rsp,0x38
    0x2667eba: pop    rbx
    0x2667ebb: pop    r14
    0x2667ebd: ret
    0x2667ebe: mov    rbx,rax
    0x2667ec1: mov    rdi,rsp
    0x2667ec4: call   1e34b30 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes)>::~function()@plt>
    0x2667ec9: mov    rdi,rbx
    0x2667ecc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667e80);
}

// XP2 pending 0x2667d60
Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667d60: push   r14
    0x2667d62: push   rbx
    0x2667d63: sub    rsp,0x38
    0x2667d67: mov    rbx,rdi
    0x2667d6a: mov    r14,rsp
    0x2667d6d: mov    rdi,r14
    0x2667d70: call   1e6bc50 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::function(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)> const&)@plt>
    0x2667d75: mov    rdi,rbx
    0x2667d78: mov    rsi,r14
    0x2667d7b: call   1e83800 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>)@plt>
    0x2667d80: mov    rdi,rsp
    0x2667d83: call   1f585b0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::~function()@plt>
    0x2667d88: mov    rax,QWORD PTR [rip+0x14b84a9]        # 3b20238 <vtable for GameCore::Message::Signal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x746e8>
    0x2667d8f: add    rax,0x10
    0x2667d93: mov    QWORD PTR [rbx],rax
    0x2667d96: add    rsp,0x38
    0x2667d9a: pop    rbx
    0x2667d9b: pop    r14
    0x2667d9d: ret
    0x2667d9e: mov    rbx,rax
    0x2667da1: mov    rdi,rsp
    0x2667da4: call   1f585b0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::~function()@plt>
    0x2667da9: mov    rdi,rbx
    0x2667dac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667d60);
}

// XP2 pending 0x2667c80
Signal<xp2::Type<"void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667c80: push   r14
    0x2667c82: push   rbx
    0x2667c83: sub    rsp,0x38
    0x2667c87: mov    rbx,rdi
    0x2667c8a: mov    r14,rsp
    0x2667c8d: mov    rdi,r14
    0x2667c90: call   1f588b0 <std::__1::function<void (GameCore::Barbarian::Instance*, int)>::function(std::__1::function<void (GameCore::Barbarian::Instance*, int)> const&)@plt>
    0x2667c95: mov    rdi,rbx
    0x2667c98: mov    rsi,r14
    0x2667c9b: call   1ecc670 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Barbarian::Instance*, int)>)@plt>
    0x2667ca0: mov    rdi,rsp
    0x2667ca3: call   1e26490 <std::__1::function<void (GameCore::Barbarian::Instance*, int)>::~function()@plt>
    0x2667ca8: mov    rax,QWORD PTR [rip+0x14a3959]        # 3b0b608 <vtable for GameCore::Message::Signal<void (GameCore::Barbarian::Instance*, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5fbf8>
    0x2667caf: add    rax,0x10
    0x2667cb3: mov    QWORD PTR [rbx],rax
    0x2667cb6: add    rsp,0x38
    0x2667cba: pop    rbx
    0x2667cbb: pop    r14
    0x2667cbd: ret
    0x2667cbe: mov    rbx,rax
    0x2667cc1: mov    rdi,rsp
    0x2667cc4: call   1e26490 <std::__1::function<void (GameCore::Barbarian::Instance*, int)>::~function()@plt>
    0x2667cc9: mov    rdi,rbx
    0x2667ccc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667c80);
}

// XP2 pending 0x2667ba0
Signal<xp2::Type<"void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667ba0: push   r14
    0x2667ba2: push   rbx
    0x2667ba3: sub    rsp,0x38
    0x2667ba7: mov    rbx,rdi
    0x2667baa: mov    r14,rsp
    0x2667bad: mov    rdi,r14
    0x2667bb0: call   1e39250 <std::__1::function<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*)>::function(std::__1::function<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*)> const&)@plt>
    0x2667bb5: mov    rdi,rbx
    0x2667bb8: mov    rsi,r14
    0x2667bbb: call   1f151a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*)>)@plt>
    0x2667bc0: mov    rdi,rsp
    0x2667bc3: call   1f4f540 <std::__1::function<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2667bc8: mov    rax,QWORD PTR [rip+0x149fc19]        # 3b077e8 <vtable for GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5bf18>
    0x2667bcf: add    rax,0x10
    0x2667bd3: mov    QWORD PTR [rbx],rax
    0x2667bd6: add    rsp,0x38
    0x2667bda: pop    rbx
    0x2667bdb: pop    r14
    0x2667bdd: ret
    0x2667bde: mov    rbx,rax
    0x2667be1: mov    rdi,rsp
    0x2667be4: call   1f4f540 <std::__1::function<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2667be9: mov    rdi,rbx
    0x2667bec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667ba0);
}

// XP2 pending 0x2b39ce0
Signal<xp2::Type<"void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b39ce0: push   r14
    0x2b39ce2: push   rbx
    0x2b39ce3: sub    rsp,0x38
    0x2b39ce7: mov    rbx,rdi
    0x2b39cea: mov    r14,rsp
    0x2b39ced: mov    rdi,r14
    0x2b39cf0: call   1f03360 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)>::function(std::__1::function<void (GameCore::BuildingTypes, unsigned int)> const&)@plt>
    0x2b39cf5: mov    rdi,rbx
    0x2b39cf8: mov    rsi,r14
    0x2b39cfb: call   1fa64d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::BuildingTypes, unsigned int)>)@plt>
    0x2b39d00: mov    rdi,rsp
    0x2b39d03: call   1f47120 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)>::~function()@plt>
    0x2b39d08: mov    rax,QWORD PTR [rip+0xfd5101]        # 3b0ee10 <vtable for GameCore::Message::Signal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x31fa0>
    0x2b39d0f: add    rax,0x10
    0x2b39d13: mov    QWORD PTR [rbx],rax
    0x2b39d16: add    rsp,0x38
    0x2b39d1a: pop    rbx
    0x2b39d1b: pop    r14
    0x2b39d1d: ret
    0x2b39d1e: mov    rbx,rax
    0x2b39d21: mov    rdi,rsp
    0x2b39d24: call   1f47120 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)>::~function()@plt>
    0x2b39d29: mov    rdi,rbx
    0x2b39d2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b39ce0);
}

// XP2 pending 0x2668140
Signal<xp2::Type<"void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668140: push   r14
    0x2668142: push   rbx
    0x2668143: sub    rsp,0x38
    0x2668147: mov    rbx,rdi
    0x266814a: mov    r14,rsp
    0x266814d: mov    rdi,r14
    0x2668150: call   1e87740 <std::__1::function<void (GameCore::City::Instance*)>::function(std::__1::function<void (GameCore::City::Instance*)> const&)@plt>
    0x2668155: mov    rdi,rbx
    0x2668158: mov    rsi,r14
    0x266815b: call   1ee1d90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance*)>)@plt>
    0x2668160: mov    rdi,rsp
    0x2668163: call   1f03590 <std::__1::function<void (GameCore::City::Instance*)>::~function()@plt>
    0x2668168: mov    rax,QWORD PTR [rip+0x14b8a99]        # 3b20c08 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x74a78>
    0x266816f: add    rax,0x10
    0x2668173: mov    QWORD PTR [rbx],rax
    0x2668176: add    rsp,0x38
    0x266817a: pop    rbx
    0x266817b: pop    r14
    0x266817d: ret
    0x266817e: mov    rbx,rax
    0x2668181: mov    rdi,rsp
    0x2668184: call   1f03590 <std::__1::function<void (GameCore::City::Instance*)>::~function()@plt>
    0x2668189: mov    rdi,rbx
    0x266818c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668140);
}

// XP2 pending 0x26684e0
Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26684e0: push   r14
    0x26684e2: push   rbx
    0x26684e3: sub    rsp,0x38
    0x26684e7: mov    rbx,rdi
    0x26684ea: mov    r14,rsp
    0x26684ed: mov    rdi,r14
    0x26684f0: call   1ef9140 <std::__1::function<void (GameCore::City::Instance*, GameCore::BeliefTypes, GameCore::BeliefTypes)>::function(std::__1::function<void (GameCore::City::Instance*, GameCore::BeliefTypes, GameCore::BeliefTypes)> const&)@plt>
    0x26684f5: mov    rdi,rbx
    0x26684f8: mov    rsi,r14
    0x26684fb: call   1f79520 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance*, GameCore::BeliefTypes, GameCore::BeliefTypes)>)@plt>
    0x2668500: mov    rdi,rsp
    0x2668503: call   1e97210 <std::__1::function<void (GameCore::City::Instance*, GameCore::BeliefTypes, GameCore::BeliefTypes)>::~function()@plt>
    0x2668508: mov    rax,QWORD PTR [rip+0x14aa1b1]        # 3b126c0 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance*, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x65f90>
    0x266850f: add    rax,0x10
    0x2668513: mov    QWORD PTR [rbx],rax
    0x2668516: add    rsp,0x38
    0x266851a: pop    rbx
    0x266851b: pop    r14
    0x266851d: ret
    0x266851e: mov    rbx,rax
    0x2668521: mov    rdi,rsp
    0x2668524: call   1e97210 <std::__1::function<void (GameCore::City::Instance*, GameCore::BeliefTypes, GameCore::BeliefTypes)>::~function()@plt>
    0x2668529: mov    rdi,rbx
    0x266852c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26684e0);
}

// XP2 pending 0x2668060
Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668060: push   r14
    0x2668062: push   rbx
    0x2668063: sub    rsp,0x38
    0x2668067: mov    rbx,rdi
    0x266806a: mov    r14,rsp
    0x266806d: mov    rdi,r14
    0x2668070: call   1f52a50 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes)>::function(std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes)> const&)@plt>
    0x2668075: mov    rdi,rbx
    0x2668078: mov    rsi,r14
    0x266807b: call   1fb4500 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes)>)@plt>
    0x2668080: mov    rdi,rsp
    0x2668083: call   1ec3930 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes)>::~function()@plt>
    0x2668088: mov    rax,QWORD PTR [rip+0x14b1901]        # 3b19990 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance*, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6d940>
    0x266808f: add    rax,0x10
    0x2668093: mov    QWORD PTR [rbx],rax
    0x2668096: add    rsp,0x38
    0x266809a: pop    rbx
    0x266809b: pop    r14
    0x266809d: ret
    0x266809e: mov    rbx,rax
    0x26680a1: mov    rdi,rsp
    0x26680a4: call   1ec3930 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes)>::~function()@plt>
    0x26680a9: mov    rdi,rbx
    0x26680ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668060);
}

// XP2 pending 0x2667fa0
Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667fa0: push   r14
    0x2667fa2: push   rbx
    0x2667fa3: sub    rsp,0x38
    0x2667fa7: mov    rbx,rdi
    0x2667faa: mov    r14,rsp
    0x2667fad: mov    rdi,r14
    0x2667fb0: call   1ef7a30 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::function(std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)> const&)@plt>
    0x2667fb5: mov    rdi,rbx
    0x2667fb8: mov    rsi,r14
    0x2667fbb: call   1e06eb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>)@plt>
    0x2667fc0: mov    rdi,rsp
    0x2667fc3: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x2667fc8: mov    rax,QWORD PTR [rip+0x14b7e89]        # 3b1fe58 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x73f48>
    0x2667fcf: add    rax,0x10
    0x2667fd3: mov    QWORD PTR [rbx],rax
    0x2667fd6: add    rsp,0x38
    0x2667fda: pop    rbx
    0x2667fdb: pop    r14
    0x2667fdd: ret
    0x2667fde: mov    rbx,rax
    0x2667fe1: mov    rdi,rsp
    0x2667fe4: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x2667fe9: mov    rdi,rbx
    0x2667fec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667fa0);
}

// XP2 pending 0x2668200
Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668200: push   r14
    0x2668202: push   rbx
    0x2668203: sub    rsp,0x38
    0x2668207: mov    rbx,rdi
    0x266820a: mov    r14,rsp
    0x266820d: mov    rdi,r14
    0x2668210: call   1f11170 <std::__1::function<void (GameCore::City::Instance*, GameCore::ContinentTypes)>::function(std::__1::function<void (GameCore::City::Instance*, GameCore::ContinentTypes)> const&)@plt>
    0x2668215: mov    rdi,rbx
    0x2668218: mov    rsi,r14
    0x266821b: call   1e8c540 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance*, GameCore::ContinentTypes)>)@plt>
    0x2668220: mov    rdi,rsp
    0x2668223: call   1ec54b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::ContinentTypes)>::~function()@plt>
    0x2668228: mov    rax,QWORD PTR [rip+0x14a25a9]        # 3b0a7d8 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance*, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5e508>
    0x266822f: add    rax,0x10
    0x2668233: mov    QWORD PTR [rbx],rax
    0x2668236: add    rsp,0x38
    0x266823a: pop    rbx
    0x266823b: pop    r14
    0x266823d: ret
    0x266823e: mov    rbx,rax
    0x2668241: mov    rdi,rsp
    0x2668244: call   1ec54b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::ContinentTypes)>::~function()@plt>
    0x2668249: mov    rdi,rbx
    0x266824c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668200);
}

// XP2 pending 0x266bd60
Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266bd60: push   r14
    0x266bd62: push   rbx
    0x266bd63: sub    rsp,0x38
    0x266bd67: mov    rbx,rdi
    0x266bd6a: mov    r14,rsp
    0x266bd6d: mov    rdi,r14
    0x266bd70: call   1edc510 <std::__1::function<void (GameCore::City::Instance*, GameCore::GreatWorkTypes)>::function(std::__1::function<void (GameCore::City::Instance*, GameCore::GreatWorkTypes)> const&)@plt>
    0x266bd75: mov    rdi,rbx
    0x266bd78: mov    rsi,r14
    0x266bd7b: call   1f76530 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance*, GameCore::GreatWorkTypes)>)@plt>
    0x266bd80: mov    rdi,rsp
    0x266bd83: call   1f5bed0 <std::__1::function<void (GameCore::City::Instance*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x266bd88: mov    rax,QWORD PTR [rip+0x149ae31]        # 3b06bc0 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance*, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x55030>
    0x266bd8f: add    rax,0x10
    0x266bd93: mov    QWORD PTR [rbx],rax
    0x266bd96: add    rsp,0x38
    0x266bd9a: pop    rbx
    0x266bd9b: pop    r14
    0x266bd9d: ret
    0x266bd9e: mov    rbx,rax
    0x266bda1: mov    rdi,rsp
    0x266bda4: call   1f5bed0 <std::__1::function<void (GameCore::City::Instance*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x266bda9: mov    rdi,rbx
    0x266bdac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266bd60);
}

// XP2 pending 0x266adc0
Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266adc0: push   r14
    0x266adc2: push   rbx
    0x266adc3: sub    rsp,0x38
    0x266adc7: mov    rbx,rdi
    0x266adca: mov    r14,rsp
    0x266adcd: mov    rdi,r14
    0x266add0: call   1f49f80 <std::__1::function<void (GameCore::City::Instance*, GameCore::Player::Instance&)>::function(std::__1::function<void (GameCore::City::Instance*, GameCore::Player::Instance&)> const&)@plt>
    0x266add5: mov    rdi,rbx
    0x266add8: mov    rsi,r14
    0x266addb: call   1e2cf60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Player::Instance&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance*, GameCore::Player::Instance&)>)@plt>
    0x266ade0: mov    rdi,rsp
    0x266ade3: call   1e761e0 <std::__1::function<void (GameCore::City::Instance*, GameCore::Player::Instance&)>::~function()@plt>
    0x266ade8: mov    rax,QWORD PTR [rip+0x14a0719]        # 3b0b508 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance*, GameCore::Player::Instance&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5aff8>
    0x266adef: add    rax,0x10
    0x266adf3: mov    QWORD PTR [rbx],rax
    0x266adf6: add    rsp,0x38
    0x266adfa: pop    rbx
    0x266adfb: pop    r14
    0x266adfd: ret
    0x266adfe: mov    rbx,rax
    0x266ae01: mov    rdi,rsp
    0x266ae04: call   1e761e0 <std::__1::function<void (GameCore::City::Instance*, GameCore::Player::Instance&)>::~function()@plt>
    0x266ae09: mov    rdi,rbx
    0x266ae0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266adc0);
}

// XP2 pending 0x266a780
Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a780: push   r14
    0x266a782: push   rbx
    0x266a783: sub    rsp,0x38
    0x266a787: mov    rbx,rdi
    0x266a78a: mov    r14,rsp
    0x266a78d: mov    rdi,r14
    0x266a790: call   1f886e0 <std::__1::function<void (GameCore::City::Instance*, GameCore::ProjectTypes)>::function(std::__1::function<void (GameCore::City::Instance*, GameCore::ProjectTypes)> const&)@plt>
    0x266a795: mov    rdi,rbx
    0x266a798: mov    rsi,r14
    0x266a79b: call   1eea610 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance*, GameCore::ProjectTypes)>)@plt>
    0x266a7a0: mov    rdi,rsp
    0x266a7a3: call   1e36b80 <std::__1::function<void (GameCore::City::Instance*, GameCore::ProjectTypes)>::~function()@plt>
    0x266a7a8: mov    rax,QWORD PTR [rip+0x14b02e1]        # 3b1aa90 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance*, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6aee0>
    0x266a7af: add    rax,0x10
    0x266a7b3: mov    QWORD PTR [rbx],rax
    0x266a7b6: add    rsp,0x38
    0x266a7ba: pop    rbx
    0x266a7bb: pop    r14
    0x266a7bd: ret
    0x266a7be: mov    rbx,rax
    0x266a7c1: mov    rdi,rsp
    0x266a7c4: call   1e36b80 <std::__1::function<void (GameCore::City::Instance*, GameCore::ProjectTypes)>::~function()@plt>
    0x266a7c9: mov    rdi,rbx
    0x266a7cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a780);
}

// XP2 pending 0x2668540
Signal<xp2::Type<"void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668540: push   r14
    0x2668542: push   rbx
    0x2668543: sub    rsp,0x38
    0x2668547: mov    rbx,rdi
    0x266854a: mov    r14,rsp
    0x266854d: mov    rdi,r14
    0x2668550: call   1f3ac00 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::function(std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)> const&)@plt>
    0x2668555: mov    rdi,rbx
    0x2668558: mov    rsi,r14
    0x266855b: call   1ed78e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>)@plt>
    0x2668560: mov    rdi,rsp
    0x2668563: call   1f49870 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2668568: mov    rax,QWORD PTR [rip+0x14b40b9]        # 3b1c628 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6fe58>
    0x266856f: add    rax,0x10
    0x2668573: mov    QWORD PTR [rbx],rax
    0x2668576: add    rsp,0x38
    0x266857a: pop    rbx
    0x266857b: pop    r14
    0x266857d: ret
    0x266857e: mov    rbx,rax
    0x2668581: mov    rdi,rsp
    0x2668584: call   1f49870 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2668589: mov    rdi,rbx
    0x266858c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668540);
}

// XP2 pending 0x26681a0
Signal<xp2::Type<"void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26681a0: push   r14
    0x26681a2: push   rbx
    0x26681a3: sub    rsp,0x38
    0x26681a7: mov    rbx,rdi
    0x26681aa: mov    r14,rsp
    0x26681ad: mov    rdi,r14
    0x26681b0: call   1e10a50 <std::__1::function<void (GameCore::City::Instance*, bool)>::function(std::__1::function<void (GameCore::City::Instance*, bool)> const&)@plt>
    0x26681b5: mov    rdi,rbx
    0x26681b8: mov    rsi,r14
    0x26681bb: call   1faab90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance*, bool)>)@plt>
    0x26681c0: mov    rdi,rsp
    0x26681c3: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x26681c8: mov    rax,QWORD PTR [rip+0x14a11c9]        # 3b09398 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5d168>
    0x26681cf: add    rax,0x10
    0x26681d3: mov    QWORD PTR [rbx],rax
    0x26681d6: add    rsp,0x38
    0x26681da: pop    rbx
    0x26681db: pop    r14
    0x26681dd: ret
    0x26681de: mov    rbx,rax
    0x26681e1: mov    rdi,rsp
    0x26681e4: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x26681e9: mov    rdi,rbx
    0x26681ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26681a0);
}

// XP2 pending 0x266b2c0
Signal<xp2::Type<"void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b2c0: push   r14
    0x266b2c2: push   rbx
    0x266b2c3: sub    rsp,0x38
    0x266b2c7: mov    rbx,rdi
    0x266b2ca: mov    r14,rsp
    0x266b2cd: mov    rdi,r14
    0x266b2d0: call   1e9b7d0 <std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::function(std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&)@plt>
    0x266b2d5: mov    rdi,rbx
    0x266b2d8: mov    rsi,r14
    0x266b2db: call   1e80340 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>)@plt>
    0x266b2e0: mov    rdi,rsp
    0x266b2e3: call   1e80060 <std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    0x266b2e8: mov    rax,QWORD PTR [rip+0x14adfb1]        # 3b192a0 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x686b0>
    0x266b2ef: add    rax,0x10
    0x266b2f3: mov    QWORD PTR [rbx],rax
    0x266b2f6: add    rsp,0x38
    0x266b2fa: pop    rbx
    0x266b2fb: pop    r14
    0x266b2fd: ret
    0x266b2fe: mov    rbx,rax
    0x266b301: mov    rdi,rsp
    0x266b304: call   1e80060 <std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    0x266b309: mov    rdi,rbx
    0x266b30c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b2c0);
}

// XP2 pending 0x2b39c20
Signal<xp2::Type<"void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b39c20: push   r14
    0x2b39c22: push   rbx
    0x2b39c23: sub    rsp,0x38
    0x2b39c27: mov    rbx,rdi
    0x2b39c2a: mov    r14,rsp
    0x2b39c2d: mov    rdi,r14
    0x2b39c30: call   1e74cd0 <std::__1::function<void (GameCore::CivicTypes)>::function(std::__1::function<void (GameCore::CivicTypes)> const&)@plt>
    0x2b39c35: mov    rdi,rbx
    0x2b39c38: mov    rsi,r14
    0x2b39c3b: call   1f58f80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::CivicTypes)>)@plt>
    0x2b39c40: mov    rdi,rsp
    0x2b39c43: call   1eb9290 <std::__1::function<void (GameCore::CivicTypes)>::~function()@plt>
    0x2b39c48: mov    rax,QWORD PTR [rip+0xfdd669]        # 3b172b8 <vtable for GameCore::Message::Signal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x3a580>
    0x2b39c4f: add    rax,0x10
    0x2b39c53: mov    QWORD PTR [rbx],rax
    0x2b39c56: add    rsp,0x38
    0x2b39c5a: pop    rbx
    0x2b39c5b: pop    r14
    0x2b39c5d: ret
    0x2b39c5e: mov    rbx,rax
    0x2b39c61: mov    rdi,rsp
    0x2b39c64: call   1eb9290 <std::__1::function<void (GameCore::CivicTypes)>::~function()@plt>
    0x2b39c69: mov    rdi,rbx
    0x2b39c6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b39c20);
}

// XP2 pending 0x2669660
Signal<xp2::Type<"void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669660: push   r14
    0x2669662: push   rbx
    0x2669663: sub    rsp,0x38
    0x2669667: mov    rbx,rdi
    0x266966a: mov    r14,rsp
    0x266966d: mov    rdi,r14
    0x2669670: call   1f9a6f0 <std::__1::function<void (GameCore::CommemorationTypes, GameCore::PlayerTypes)>::function(std::__1::function<void (GameCore::CommemorationTypes, GameCore::PlayerTypes)> const&)@plt>
    0x2669675: mov    rdi,rbx
    0x2669678: mov    rsi,r14
    0x266967b: call   1e6a0c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::CommemorationTypes, GameCore::PlayerTypes)>)@plt>
    0x2669680: mov    rdi,rsp
    0x2669683: call   1e95230 <std::__1::function<void (GameCore::CommemorationTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x2669688: mov    rax,QWORD PTR [rip+0x14ab619]        # 3b14ca8 <vtable for GameCore::Message::Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x669f8>
    0x266968f: add    rax,0x10
    0x2669693: mov    QWORD PTR [rbx],rax
    0x2669696: add    rsp,0x38
    0x266969a: pop    rbx
    0x266969b: pop    r14
    0x266969d: ret
    0x266969e: mov    rbx,rax
    0x26696a1: mov    rdi,rsp
    0x26696a4: call   1e95230 <std::__1::function<void (GameCore::CommemorationTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x26696a9: mov    rdi,rbx
    0x26696ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669660);
}

// XP2 pending 0x266ba40
Signal<xp2::Type<"void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266ba40: push   r14
    0x266ba42: push   rbx
    0x266ba43: sub    rsp,0x38
    0x266ba47: mov    rbx,rdi
    0x266ba4a: mov    r14,rsp
    0x266ba4d: mov    rdi,r14
    0x266ba50: call   1e7d290 <std::__1::function<void (GameCore::Configuration::MapSourceTypes)>::function(std::__1::function<void (GameCore::Configuration::MapSourceTypes)> const&)@plt>
    0x266ba55: mov    rdi,rbx
    0x266ba58: mov    rsi,r14
    0x266ba5b: call   1e69260 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Configuration::MapSourceTypes)>)@plt>
    0x266ba60: mov    rdi,rsp
    0x266ba63: call   1e2bcf0 <std::__1::function<void (GameCore::Configuration::MapSourceTypes)>::~function()@plt>
    0x266ba68: mov    rax,QWORD PTR [rip+0x14a9309]        # 3b14d78 <vtable for GameCore::Message::Signal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x63648>
    0x266ba6f: add    rax,0x10
    0x266ba73: mov    QWORD PTR [rbx],rax
    0x266ba76: add    rsp,0x38
    0x266ba7a: pop    rbx
    0x266ba7b: pop    r14
    0x266ba7d: ret
    0x266ba7e: mov    rbx,rax
    0x266ba81: mov    rdi,rsp
    0x266ba84: call   1e2bcf0 <std::__1::function<void (GameCore::Configuration::MapSourceTypes)>::~function()@plt>
    0x266ba89: mov    rdi,rbx
    0x266ba8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266ba40);
}

// XP2 pending 0x2669800
Signal<xp2::Type<"void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669800: push   r14
    0x2669802: push   rbx
    0x2669803: sub    rsp,0x38
    0x2669807: mov    rbx,rdi
    0x266980a: mov    r14,rsp
    0x266980d: mov    rdi,r14
    0x2669810: call   1e6e7e0 <std::__1::function<void (GameCore::Congress::Manager&)>::function(std::__1::function<void (GameCore::Congress::Manager&)> const&)@plt>
    0x2669815: mov    rdi,rbx
    0x2669818: mov    rsi,r14
    0x266981b: call   1f0f470 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Congress::Manager&)>)@plt>
    0x2669820: mov    rdi,rsp
    0x2669823: call   1e3f4d0 <std::__1::function<void (GameCore::Congress::Manager&)>::~function()@plt>
    0x2669828: mov    rax,QWORD PTR [rip+0x14acaf1]        # 3b16320 <vtable for GameCore::Message::Signal<void (GameCore::Congress::Manager&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x67df0>
    0x266982f: add    rax,0x10
    0x2669833: mov    QWORD PTR [rbx],rax
    0x2669836: add    rsp,0x38
    0x266983a: pop    rbx
    0x266983b: pop    r14
    0x266983d: ret
    0x266983e: mov    rbx,rax
    0x2669841: mov    rdi,rsp
    0x2669844: call   1e3f4d0 <std::__1::function<void (GameCore::Congress::Manager&)>::~function()@plt>
    0x2669849: mov    rdi,rbx
    0x266984c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669800);
}

// XP2 pending 0x26698e0
Signal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26698e0: push   r14
    0x26698e2: push   rbx
    0x26698e3: sub    rsp,0x38
    0x26698e7: mov    rbx,rdi
    0x26698ea: mov    r14,rsp
    0x26698ed: mov    rdi,r14
    0x26698f0: call   1e66550 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>::function(std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)> const&)@plt>
    0x26698f5: mov    rdi,rbx
    0x26698f8: mov    rsi,r14
    0x26698fb: call   1f92a00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>)@plt>
    0x2669900: mov    rdi,rsp
    0x2669903: call   1f96ad0 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>::~function()@plt>
    0x2669908: mov    rax,QWORD PTR [rip+0x14a1191]        # 3b0aaa0 <vtable for GameCore::Message::Signal<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5c430>
    0x266990f: add    rax,0x10
    0x2669913: mov    QWORD PTR [rbx],rax
    0x2669916: add    rsp,0x38
    0x266991a: pop    rbx
    0x266991b: pop    r14
    0x266991d: ret
    0x266991e: mov    rbx,rax
    0x2669921: mov    rdi,rsp
    0x2669924: call   1f96ad0 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>::~function()@plt>
    0x2669929: mov    rdi,rbx
    0x266992c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26698e0);
}

// XP2 pending 0x2669860
Signal<xp2::Type<"void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669860: push   r14
    0x2669862: push   rbx
    0x2669863: sub    rsp,0x38
    0x2669867: mov    rbx,rdi
    0x266986a: mov    r14,rsp
    0x266986d: mov    rdi,r14
    0x2669870: call   1e5f050 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>::function(std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)> const&)@plt>
    0x2669875: mov    rdi,rbx
    0x2669878: mov    rsi,r14
    0x266987b: call   1e0b7f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>)@plt>
    0x2669880: mov    rdi,rsp
    0x2669883: call   1f92440 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>::~function()@plt>
    0x2669888: mov    rax,QWORD PTR [rip+0x149d039]        # 3b068c8 <vtable for GameCore::Message::Signal<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x582f8>
    0x266988f: add    rax,0x10
    0x2669893: mov    QWORD PTR [rbx],rax
    0x2669896: add    rsp,0x38
    0x266989a: pop    rbx
    0x266989b: pop    r14
    0x266989d: ret
    0x266989e: mov    rbx,rax
    0x26698a1: mov    rdi,rsp
    0x26698a4: call   1f92440 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>::~function()@plt>
    0x26698a9: mov    rdi,rbx
    0x26698ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669860);
}

// XP2 pending 0x26688a0
Signal<xp2::Type<"void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26688a0: push   r14
    0x26688a2: push   rbx
    0x26688a3: sub    rsp,0x38
    0x26688a7: mov    rbx,rdi
    0x26688aa: mov    r14,rsp
    0x26688ad: mov    rdi,r14
    0x26688b0: call   1f07b60 <std::__1::function<void (GameCore::District::Instance*)>::function(std::__1::function<void (GameCore::District::Instance*)> const&)@plt>
    0x26688b5: mov    rdi,rbx
    0x26688b8: mov    rsi,r14
    0x26688bb: call   1e32c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::District::Instance*)>)@plt>
    0x26688c0: mov    rdi,rsp
    0x26688c3: call   1e49020 <std::__1::function<void (GameCore::District::Instance*)>::~function()@plt>
    0x26688c8: mov    rax,QWORD PTR [rip+0x14ae309]        # 3b16bd8 <vtable for GameCore::Message::Signal<void (GameCore::District::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x69f08>
    0x26688cf: add    rax,0x10
    0x26688d3: mov    QWORD PTR [rbx],rax
    0x26688d6: add    rsp,0x38
    0x26688da: pop    rbx
    0x26688db: pop    r14
    0x26688dd: ret
    0x26688de: mov    rbx,rax
    0x26688e1: mov    rdi,rsp
    0x26688e4: call   1e49020 <std::__1::function<void (GameCore::District::Instance*)>::~function()@plt>
    0x26688e9: mov    rdi,rbx
    0x26688ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26688a0);
}

// XP2 pending 0x2668840
Signal<xp2::Type<"void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668840: push   r14
    0x2668842: push   rbx
    0x2668843: sub    rsp,0x38
    0x2668847: mov    rbx,rdi
    0x266884a: mov    r14,rsp
    0x266884d: mov    rdi,r14
    0x2668850: call   1fa08c0 <std::__1::function<void (GameCore::District::Instance*, bool)>::function(std::__1::function<void (GameCore::District::Instance*, bool)> const&)@plt>
    0x2668855: mov    rdi,rbx
    0x2668858: mov    rsi,r14
    0x266885b: call   1f948a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::District::Instance*, bool)>)@plt>
    0x2668860: mov    rdi,rsp
    0x2668863: call   1f19840 <std::__1::function<void (GameCore::District::Instance*, bool)>::~function()@plt>
    0x2668868: mov    rax,QWORD PTR [rip+0x14b4b89]        # 3b1d3f8 <vtable for GameCore::Message::Signal<void (GameCore::District::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x707c8>
    0x266886f: add    rax,0x10
    0x2668873: mov    QWORD PTR [rbx],rax
    0x2668876: add    rsp,0x38
    0x266887a: pop    rbx
    0x266887b: pop    r14
    0x266887d: ret
    0x266887e: mov    rbx,rax
    0x2668881: mov    rdi,rsp
    0x2668884: call   1f19840 <std::__1::function<void (GameCore::District::Instance*, bool)>::~function()@plt>
    0x2668889: mov    rdi,rbx
    0x266888c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668840);
}

// XP2 pending 0x2b39e00
Signal<xp2::Type<"void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b39e00: push   r14
    0x2b39e02: push   rbx
    0x2b39e03: sub    rsp,0x38
    0x2b39e07: mov    rbx,rdi
    0x2b39e0a: mov    r14,rsp
    0x2b39e0d: mov    rdi,r14
    0x2b39e10: call   1eeb210 <std::__1::function<void (GameCore::DistrictTypes)>::function(std::__1::function<void (GameCore::DistrictTypes)> const&)@plt>
    0x2b39e15: mov    rdi,rbx
    0x2b39e18: mov    rsi,r14
    0x2b39e1b: call   1e52ec0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::DistrictTypes)>)@plt>
    0x2b39e20: mov    rdi,rsp
    0x2b39e23: call   1f08e90 <std::__1::function<void (GameCore::DistrictTypes)>::~function()@plt>
    0x2b39e28: mov    rax,QWORD PTR [rip+0xfe5981]        # 3b1f7b0 <vtable for GameCore::Message::Signal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x42760>
    0x2b39e2f: add    rax,0x10
    0x2b39e33: mov    QWORD PTR [rbx],rax
    0x2b39e36: add    rsp,0x38
    0x2b39e3a: pop    rbx
    0x2b39e3b: pop    r14
    0x2b39e3d: ret
    0x2b39e3e: mov    rbx,rax
    0x2b39e41: mov    rdi,rsp
    0x2b39e44: call   1f08e90 <std::__1::function<void (GameCore::DistrictTypes)>::~function()@plt>
    0x2b39e49: mov    rdi,rbx
    0x2b39e4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b39e00);
}

// XP2 pending 0x2b39d40
Signal<xp2::Type<"void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b39d40: push   r14
    0x2b39d42: push   rbx
    0x2b39d43: sub    rsp,0x38
    0x2b39d47: mov    rbx,rdi
    0x2b39d4a: mov    r14,rsp
    0x2b39d4d: mov    rdi,r14
    0x2b39d50: call   1f9e620 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)>::function(std::__1::function<void (GameCore::DistrictTypes, unsigned int)> const&)@plt>
    0x2b39d55: mov    rdi,rbx
    0x2b39d58: mov    rsi,r14
    0x2b39d5b: call   1f53e00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::DistrictTypes, unsigned int)>)@plt>
    0x2b39d60: mov    rdi,rsp
    0x2b39d63: call   1fa3210 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)>::~function()@plt>
    0x2b39d68: mov    rax,QWORD PTR [rip+0xfe0079]        # 3b19de8 <vtable for GameCore::Message::Signal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x3ced8>
    0x2b39d6f: add    rax,0x10
    0x2b39d73: mov    QWORD PTR [rbx],rax
    0x2b39d76: add    rsp,0x38
    0x2b39d7a: pop    rbx
    0x2b39d7b: pop    r14
    0x2b39d7d: ret
    0x2b39d7e: mov    rbx,rax
    0x2b39d81: mov    rdi,rsp
    0x2b39d84: call   1fa3210 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)>::~function()@plt>
    0x2b39d89: mov    rdi,rbx
    0x2b39d8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b39d40);
}

// XP2 pending 0x2668d40
Signal<xp2::Type<"void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668d40: push   r14
    0x2668d42: push   rbx
    0x2668d43: sub    rsp,0x38
    0x2668d47: mov    rbx,rdi
    0x2668d4a: mov    r14,rsp
    0x2668d4d: mov    rdi,r14
    0x2668d50: call   1f73f20 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::function(std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> const&)@plt>
    0x2668d55: mov    rdi,rbx
    0x2668d58: mov    rsi,r14
    0x2668d5b: call   1e21000 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>)@plt>
    0x2668d60: mov    rdi,rsp
    0x2668d63: call   1f64360 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x2668d68: mov    rax,QWORD PTR [rip+0x14a5461]        # 3b0e1d0 <vtable for GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x60d80>
    0x2668d6f: add    rax,0x10
    0x2668d73: mov    QWORD PTR [rbx],rax
    0x2668d76: add    rsp,0x38
    0x2668d7a: pop    rbx
    0x2668d7b: pop    r14
    0x2668d7d: ret
    0x2668d7e: mov    rbx,rax
    0x2668d81: mov    rdi,rsp
    0x2668d84: call   1f64360 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x2668d89: mov    rdi,rbx
    0x2668d8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668d40);
}

// XP2 pending 0x266b9c0
Signal<xp2::Type<"void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b9c0: push   r14
    0x266b9c2: push   rbx
    0x266b9c3: sub    rsp,0x38
    0x266b9c7: mov    rbx,rdi
    0x266b9ca: mov    r14,rsp
    0x266b9cd: mov    rdi,r14
    0x266b9d0: call   1f3d7c0 <std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)>::function(std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)> const&)@plt>
    0x266b9d5: mov    rdi,rbx
    0x266b9d8: mov    rsi,r14
    0x266b9db: call   1ec2dc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)>)@plt>
    0x266b9e0: mov    rdi,rsp
    0x266b9e3: call   1e1d010 <std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)>::~function()@plt>
    0x266b9e8: mov    rax,QWORD PTR [rip+0x14a1831]        # 3b0d220 <vtable for GameCore::Message::Signal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5bb90>
    0x266b9ef: add    rax,0x10
    0x266b9f3: mov    QWORD PTR [rbx],rax
    0x266b9f6: add    rsp,0x38
    0x266b9fa: pop    rbx
    0x266b9fb: pop    r14
    0x266b9fd: ret
    0x266b9fe: mov    rbx,rax
    0x266ba01: mov    rdi,rsp
    0x266ba04: call   1e1d010 <std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)>::~function()@plt>
    0x266ba09: mov    rdi,rbx
    0x266ba0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b9c0);
}

// XP2 pending 0x26691c0
Signal<xp2::Type<"void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26691c0: push   r14
    0x26691c2: push   rbx
    0x26691c3: sub    rsp,0x38
    0x26691c7: mov    rbx,rdi
    0x26691ca: mov    r14,rsp
    0x26691cd: mov    rdi,r14
    0x26691d0: call   1e77840 <std::__1::function<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*)>::function(std::__1::function<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*)> const&)@plt>
    0x26691d5: mov    rdi,rbx
    0x26691d8: mov    rsi,r14
    0x26691db: call   1f41a30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*)>)@plt>
    0x26691e0: mov    rdi,rsp
    0x26691e3: call   1e3e800 <std::__1::function<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*)>::~function()@plt>
    0x26691e8: mov    rax,QWORD PTR [rip+0x14a45a9]        # 3b0d798 <vtable for GameCore::Message::Signal<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5fc68>
    0x26691ef: add    rax,0x10
    0x26691f3: mov    QWORD PTR [rbx],rax
    0x26691f6: add    rsp,0x38
    0x26691fa: pop    rbx
    0x26691fb: pop    r14
    0x26691fd: ret
    0x26691fe: mov    rbx,rax
    0x2669201: mov    rdi,rsp
    0x2669204: call   1e3e800 <std::__1::function<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*)>::~function()@plt>
    0x2669209: mov    rdi,rbx
    0x266920c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26691c0);
}

// XP2 pending 0x266b960
Signal<xp2::Type<"void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b960: push   r14
    0x266b962: push   rbx
    0x266b963: sub    rsp,0x38
    0x266b967: mov    rbx,rdi
    0x266b96a: mov    r14,rsp
    0x266b96d: mov    rdi,r14
    0x266b970: call   1e22b70 <std::__1::function<void (GameCore::Map::Instance*)>::function(std::__1::function<void (GameCore::Map::Instance*)> const&)@plt>
    0x266b975: mov    rdi,rbx
    0x266b978: mov    rsi,r14
    0x266b97b: call   1e07f50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Map::Instance*)>)@plt>
    0x266b980: mov    rdi,rsp
    0x266b983: call   1ea5240 <std::__1::function<void (GameCore::Map::Instance*)>::~function()@plt>
    0x266b988: mov    rax,QWORD PTR [rip+0x14b54d1]        # 3b20e60 <vtable for GameCore::Message::Signal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6f870>
    0x266b98f: add    rax,0x10
    0x266b993: mov    QWORD PTR [rbx],rax
    0x266b996: add    rsp,0x38
    0x266b99a: pop    rbx
    0x266b99b: pop    r14
    0x266b99d: ret
    0x266b99e: mov    rbx,rax
    0x266b9a1: mov    rdi,rsp
    0x266b9a4: call   1ea5240 <std::__1::function<void (GameCore::Map::Instance*)>::~function()@plt>
    0x266b9a9: mov    rdi,rbx
    0x266b9ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b960);
}

// XP2 pending 0x2668b60
Signal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668b60: push   r14
    0x2668b62: push   rbx
    0x2668b63: sub    rsp,0x38
    0x2668b67: mov    rbx,rdi
    0x2668b6a: mov    r14,rsp
    0x2668b6d: mov    rdi,r14
    0x2668b70: call   1ec9b80 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>::function(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)> const&)@plt>
    0x2668b75: mov    rdi,rbx
    0x2668b78: mov    rsi,r14
    0x2668b7b: call   1f2da10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>)@plt>
    0x2668b80: mov    rdi,rsp
    0x2668b83: call   1f78740 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>::~function()@plt>
    0x2668b88: mov    rax,QWORD PTR [rip+0x14a45b1]        # 3b0d140 <vtable for GameCore::Message::Signal<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x60010>
    0x2668b8f: add    rax,0x10
    0x2668b93: mov    QWORD PTR [rbx],rax
    0x2668b96: add    rsp,0x38
    0x2668b9a: pop    rbx
    0x2668b9b: pop    r14
    0x2668b9d: ret
    0x2668b9e: mov    rbx,rax
    0x2668ba1: mov    rdi,rsp
    0x2668ba4: call   1f78740 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>::~function()@plt>
    0x2668ba9: mov    rdi,rbx
    0x2668bac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668b60);
}

// XP2 pending 0x2669100
Signal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669100: push   r14
    0x2669102: push   rbx
    0x2669103: sub    rsp,0x38
    0x2669107: mov    rbx,rdi
    0x266910a: mov    r14,rsp
    0x266910d: mov    rdi,r14
    0x2669110: call   1f73760 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::function(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)> const&)@plt>
    0x2669115: mov    rdi,rbx
    0x2669118: mov    rsi,r14
    0x266911b: call   1f5e180 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>)@plt>
    0x2669120: mov    rdi,rsp
    0x2669123: call   1e54620 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::~function()@plt>
    0x2669128: mov    rax,QWORD PTR [rip+0x14b7019]        # 3b20148 <vtable for GameCore::Message::Signal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x72758>
    0x266912f: add    rax,0x10
    0x2669133: mov    QWORD PTR [rbx],rax
    0x2669136: add    rsp,0x38
    0x266913a: pop    rbx
    0x266913b: pop    r14
    0x266913d: ret
    0x266913e: mov    rbx,rax
    0x2669141: mov    rdi,rsp
    0x2669144: call   1e54620 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::~function()@plt>
    0x2669149: mov    rdi,rbx
    0x266914c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669100);
}

// XP2 pending 0x2669160
Signal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669160: push   r14
    0x2669162: push   rbx
    0x2669163: sub    rsp,0x38
    0x2669167: mov    rbx,rdi
    0x266916a: mov    r14,rsp
    0x266916d: mov    rdi,r14
    0x2669170: call   1f6a780 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>::function(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)> const&)@plt>
    0x2669175: mov    rdi,rbx
    0x2669178: mov    rsi,r14
    0x266917b: call   1fadb90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>)@plt>
    0x2669180: mov    rdi,rsp
    0x2669183: call   1f8f3c0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>::~function()@plt>
    0x2669188: mov    rax,QWORD PTR [rip+0x14b17c9]        # 3b1a958 <vtable for GameCore::Message::Signal<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6cec8>
    0x266918f: add    rax,0x10
    0x2669193: mov    QWORD PTR [rbx],rax
    0x2669196: add    rsp,0x38
    0x266919a: pop    rbx
    0x266919b: pop    r14
    0x266919d: ret
    0x266919e: mov    rbx,rax
    0x26691a1: mov    rdi,rsp
    0x26691a4: call   1f8f3c0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>::~function()@plt>
    0x26691a9: mov    rdi,rbx
    0x26691ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669160);
}

// XP2 pending 0x266a8c0
Signal<xp2::Type<"void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a8c0: push   r14
    0x266a8c2: push   rbx
    0x266a8c3: sub    rsp,0x38
    0x266a8c7: mov    rbx,rdi
    0x266a8ca: mov    r14,rsp
    0x266a8cd: mov    rdi,r14
    0x266a8d0: call   1e6a0d0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ResourceTypes)>::function(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ResourceTypes)> const&)@plt>
    0x266a8d5: mov    rdi,rbx
    0x266a8d8: mov    rsi,r14
    0x266a8db: call   1e94170 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ResourceTypes)>)@plt>
    0x266a8e0: mov    rdi,rsp
    0x266a8e3: call   1e03ca0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ResourceTypes)>::~function()@plt>
    0x266a8e8: mov    rax,QWORD PTR [rip+0x14a2169]        # 3b0ca58 <vtable for GameCore::Message::Signal<void (GameCore::Map::Plot::Instance*, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5ccc8>
    0x266a8ef: add    rax,0x10
    0x266a8f3: mov    QWORD PTR [rbx],rax
    0x266a8f6: add    rsp,0x38
    0x266a8fa: pop    rbx
    0x266a8fb: pop    r14
    0x266a8fd: ret
    0x266a8fe: mov    rbx,rax
    0x266a901: mov    rdi,rsp
    0x266a904: call   1e03ca0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ResourceTypes)>::~function()@plt>
    0x266a909: mov    rdi,rbx
    0x266a90c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a8c0);
}

// XP2 pending 0x26690a0
Signal<xp2::Type<"void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26690a0: push   r14
    0x26690a2: push   rbx
    0x26690a3: sub    rsp,0x38
    0x26690a7: mov    rbx,rdi
    0x26690aa: mov    r14,rsp
    0x26690ad: mov    rdi,r14
    0x26690b0: call   1e57140 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>::function(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)> const&)@plt>
    0x26690b5: mov    rdi,rbx
    0x26690b8: mov    rsi,r14
    0x26690bb: call   1fb74a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>)@plt>
    0x26690c0: mov    rdi,rsp
    0x26690c3: call   1f31e60 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>::~function()@plt>
    0x26690c8: mov    rax,QWORD PTR [rip+0x14a60a9]        # 3b0f178 <vtable for GameCore::Message::Signal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x61828>
    0x26690cf: add    rax,0x10
    0x26690d3: mov    QWORD PTR [rbx],rax
    0x26690d6: add    rsp,0x38
    0x26690da: pop    rbx
    0x26690db: pop    r14
    0x26690dd: ret
    0x26690de: mov    rbx,rax
    0x26690e1: mov    rdi,rsp
    0x26690e4: call   1f31e60 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>::~function()@plt>
    0x26690e9: mov    rdi,rbx
    0x26690ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26690a0);
}

// XP2 pending 0x26699e0
Signal<xp2::Type<"void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26699e0: push   r14
    0x26699e2: push   rbx
    0x26699e3: sub    rsp,0x38
    0x26699e7: mov    rbx,rdi
    0x26699ea: mov    r14,rsp
    0x26699ed: mov    rdi,r14
    0x26699f0: call   1f02990 <std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>::function(std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> const&)@plt>
    0x26699f5: mov    rdi,rbx
    0x26699f8: mov    rsi,r14
    0x26699fb: call   1f59f90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>)@plt>
    0x2669a00: mov    rdi,rsp
    0x2669a03: call   1f6ef00 <std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>::~function()@plt>
    0x2669a08: mov    rax,QWORD PTR [rip+0x14aec39]        # 3b18648 <vtable for GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x69e98>
    0x2669a0f: add    rax,0x10
    0x2669a13: mov    QWORD PTR [rbx],rax
    0x2669a16: add    rsp,0x38
    0x2669a1a: pop    rbx
    0x2669a1b: pop    r14
    0x2669a1d: ret
    0x2669a1e: mov    rbx,rax
    0x2669a21: mov    rdi,rsp
    0x2669a24: call   1f6ef00 <std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>::~function()@plt>
    0x2669a29: mov    rdi,rbx
    0x2669a2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26699e0);
}

// XP2 pending 0x266ac20
Signal<xp2::Type<"void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266ac20: push   r14
    0x266ac22: push   rbx
    0x266ac23: sub    rsp,0x38
    0x266ac27: mov    rbx,rdi
    0x266ac2a: mov    r14,rsp
    0x266ac2d: mov    rdi,r14
    0x266ac30: call   1f40c00 <std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>::function(std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)> const&)@plt>
    0x266ac35: mov    rdi,rbx
    0x266ac38: mov    rsi,r14
    0x266ac3b: call   1f58040 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>)@plt>
    0x266ac40: mov    rdi,rsp
    0x266ac43: call   1e704c0 <std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>::~function()@plt>
    0x266ac48: mov    rax,QWORD PTR [rip+0x14b0711]        # 3b1b360 <vtable for GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6b0d0>
    0x266ac4f: add    rax,0x10
    0x266ac53: mov    QWORD PTR [rbx],rax
    0x266ac56: add    rsp,0x38
    0x266ac5a: pop    rbx
    0x266ac5b: pop    r14
    0x266ac5d: ret
    0x266ac5e: mov    rbx,rax
    0x266ac61: mov    rdi,rsp
    0x266ac64: call   1e704c0 <std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>::~function()@plt>
    0x266ac69: mov    rdi,rbx
    0x266ac6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266ac20);
}

// XP2 pending 0x2669f20
Signal<xp2::Type<"void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669f20: push   r14
    0x2669f22: push   rbx
    0x2669f23: sub    rsp,0x38
    0x2669f27: mov    rbx,rdi
    0x2669f2a: mov    r14,rsp
    0x2669f2d: mov    rdi,r14
    0x2669f30: call   1f3cd20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance&, int)>::function(std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance&, int)> const&)@plt>
    0x2669f35: mov    rdi,rbx
    0x2669f38: mov    rsi,r14
    0x2669f3b: call   1e26730 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance&, GameCore::Player::Instance&, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance&, int)>)@plt>
    0x2669f40: mov    rdi,rsp
    0x2669f43: call   1eca5c0 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance&, int)>::~function()@plt>
    0x2669f48: mov    rax,QWORD PTR [rip+0x14b4ba1]        # 3b1eaf0 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance&, GameCore::Player::Instance&, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6fbc0>
    0x2669f4f: add    rax,0x10
    0x2669f53: mov    QWORD PTR [rbx],rax
    0x2669f56: add    rsp,0x38
    0x2669f5a: pop    rbx
    0x2669f5b: pop    r14
    0x2669f5d: ret
    0x2669f5e: mov    rbx,rax
    0x2669f61: mov    rdi,rsp
    0x2669f64: call   1eca5c0 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance&, int)>::~function()@plt>
    0x2669f69: mov    rdi,rbx
    0x2669f6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669f20);
}

// XP2 pending 0x2669360
Signal<xp2::Type<"void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669360: push   r14
    0x2669362: push   rbx
    0x2669363: sub    rsp,0x38
    0x2669367: mov    rbx,rdi
    0x266936a: mov    r14,rsp
    0x266936d: mov    rdi,r14
    0x2669370: call   1e439b0 <std::__1::function<void (GameCore::Player::Instance*)>::function(std::__1::function<void (GameCore::Player::Instance*)> const&)@plt>
    0x2669375: mov    rdi,rbx
    0x2669378: mov    rsi,r14
    0x266937b: call   1f8ffd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x2669380: mov    rdi,rsp
    0x2669383: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x2669388: mov    rax,QWORD PTR [rip+0x14a6839]        # 3b0fbc8 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x61e18>
    0x266938f: add    rax,0x10
    0x2669393: mov    QWORD PTR [rbx],rax
    0x2669396: add    rsp,0x38
    0x266939a: pop    rbx
    0x266939b: pop    r14
    0x266939d: ret
    0x266939e: mov    rbx,rax
    0x26693a1: mov    rdi,rsp
    0x26693a4: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x26693a9: mov    rdi,rbx
    0x26693ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669360);
}

// XP2 pending 0x2669480
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669480: push   r14
    0x2669482: push   rbx
    0x2669483: sub    rsp,0x38
    0x2669487: mov    rbx,rdi
    0x266948a: mov    r14,rsp
    0x266948d: mov    rdi,r14
    0x2669490: call   1fa91e0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)> const&)@plt>
    0x2669495: mov    rdi,rbx
    0x2669498: mov    rsi,r14
    0x266949b: call   1f391c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)>)@plt>
    0x26694a0: mov    rdi,rsp
    0x26694a3: call   1e4df60 <std::__1::function<void (GameCore::Player::Instance*, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)>::~function()@plt>
    0x26694a8: mov    rax,QWORD PTR [rip+0x14b34b1]        # 3b1c960 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6e9d0>
    0x26694af: add    rax,0x10
    0x26694b3: mov    QWORD PTR [rbx],rax
    0x26694b6: add    rsp,0x38
    0x26694ba: pop    rbx
    0x26694bb: pop    r14
    0x26694bd: ret
    0x26694be: mov    rbx,rax
    0x26694c1: mov    rdi,rsp
    0x26694c4: call   1e4df60 <std::__1::function<void (GameCore::Player::Instance*, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)>::~function()@plt>
    0x26694c9: mov    rdi,rbx
    0x26694cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669480);
}

// XP2 pending 0x2668680
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668680: push   r14
    0x2668682: push   rbx
    0x2668683: sub    rsp,0x38
    0x2668687: mov    rbx,rdi
    0x266868a: mov    r14,rsp
    0x266868d: mov    rdi,r14
    0x2668690: call   1f942c0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)> const&)@plt>
    0x2668695: mov    rdi,rbx
    0x2668698: mov    rsi,r14
    0x266869b: call   1f77cc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>)@plt>
    0x26686a0: mov    rdi,rsp
    0x26686a3: call   1f28f10 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::~function()@plt>
    0x26686a8: mov    rax,QWORD PTR [rip+0x14ada91]        # 3b16140 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x69790>
    0x26686af: add    rax,0x10
    0x26686b3: mov    QWORD PTR [rbx],rax
    0x26686b6: add    rsp,0x38
    0x26686ba: pop    rbx
    0x26686bb: pop    r14
    0x26686bd: ret
    0x26686be: mov    rbx,rax
    0x26686c1: mov    rdi,rsp
    0x26686c4: call   1f28f10 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::~function()@plt>
    0x26686c9: mov    rdi,rbx
    0x26686cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668680);
}

// XP2 pending 0x2b39e60
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b39e60: push   r14
    0x2b39e62: push   rbx
    0x2b39e63: sub    rsp,0x38
    0x2b39e67: mov    rbx,rdi
    0x2b39e6a: mov    r14,rsp
    0x2b39e6d: mov    rdi,r14
    0x2b39e70: call   1e904f0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::EraTypes)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::EraTypes)> const&)@plt>
    0x2b39e75: mov    rdi,rbx
    0x2b39e78: mov    rsi,r14
    0x2b39e7b: call   1e01450 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::EraTypes)>)@plt>
    0x2b39e80: mov    rdi,rsp
    0x2b39e83: call   1e1a3d0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::EraTypes)>::~function()@plt>
    0x2b39e88: mov    rax,QWORD PTR [rip+0xfda339]        # 3b141c8 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x370d8>
    0x2b39e8f: add    rax,0x10
    0x2b39e93: mov    QWORD PTR [rbx],rax
    0x2b39e96: add    rsp,0x38
    0x2b39e9a: pop    rbx
    0x2b39e9b: pop    r14
    0x2b39e9d: ret
    0x2b39e9e: mov    rbx,rax
    0x2b39ea1: mov    rdi,rsp
    0x2b39ea4: call   1e1a3d0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::EraTypes)>::~function()@plt>
    0x2b39ea9: mov    rdi,rbx
    0x2b39eac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b39e60);
}

// XP2 pending 0x2668e80
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668e80: push   r14
    0x2668e82: push   rbx
    0x2668e83: sub    rsp,0x38
    0x2668e87: mov    rbx,rdi
    0x2668e8a: mov    r14,rsp
    0x2668e8d: mov    rdi,r14
    0x2668e90: call   1e3bec0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::GovernmentTypes)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::GovernmentTypes)> const&)@plt>
    0x2668e95: mov    rdi,rbx
    0x2668e98: mov    rsi,r14
    0x2668e9b: call   1e82300 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::GovernmentTypes)>)@plt>
    0x2668ea0: mov    rdi,rsp
    0x2668ea3: call   1e66010 <std::__1::function<void (GameCore::Player::Instance*, GameCore::GovernmentTypes)>::~function()@plt>
    0x2668ea8: mov    rax,QWORD PTR [rip+0x14a3d01]        # 3b0cbb0 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5f580>
    0x2668eaf: add    rax,0x10
    0x2668eb3: mov    QWORD PTR [rbx],rax
    0x2668eb6: add    rsp,0x38
    0x2668eba: pop    rbx
    0x2668ebb: pop    r14
    0x2668ebd: ret
    0x2668ebe: mov    rbx,rax
    0x2668ec1: mov    rdi,rsp
    0x2668ec4: call   1e66010 <std::__1::function<void (GameCore::Player::Instance*, GameCore::GovernmentTypes)>::~function()@plt>
    0x2668ec9: mov    rdi,rbx
    0x2668ecc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668e80);
}

// XP2 pending 0x2668ee0
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668ee0: push   r14
    0x2668ee2: push   rbx
    0x2668ee3: sub    rsp,0x38
    0x2668ee7: mov    rbx,rdi
    0x2668eea: mov    r14,rsp
    0x2668eed: mov    rdi,r14
    0x2668ef0: call   1e6f3b0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>)> const&)@plt>
    0x2668ef5: mov    rdi,rbx
    0x2668ef8: mov    rsi,r14
    0x2668efb: call   1e87340 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>)>)@plt>
    0x2668f00: mov    rdi,rsp
    0x2668f03: call   1e39300 <std::__1::function<void (GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>)>::~function()@plt>
    0x2668f08: mov    rax,QWORD PTR [rip+0x14a21a9]        # 3b0b0b8 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5d9e8>
    0x2668f0f: add    rax,0x10
    0x2668f13: mov    QWORD PTR [rbx],rax
    0x2668f16: add    rsp,0x38
    0x2668f1a: pop    rbx
    0x2668f1b: pop    r14
    0x2668f1d: ret
    0x2668f1e: mov    rbx,rax
    0x2668f21: mov    rdi,rsp
    0x2668f24: call   1e39300 <std::__1::function<void (GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>)>::~function()@plt>
    0x2668f29: mov    rdi,rbx
    0x2668f2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668ee0);
}

// XP2 pending 0x2669ce0
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669ce0: push   r14
    0x2669ce2: push   rbx
    0x2669ce3: sub    rsp,0x38
    0x2669ce7: mov    rbx,rdi
    0x2669cea: mov    r14,rsp
    0x2669ced: mov    rdi,r14
    0x2669cf0: call   1f07cd0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)> const&)@plt>
    0x2669cf5: mov    rdi,rbx
    0x2669cf8: mov    rsi,r14
    0x2669cfb: call   1f73ce0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>)@plt>
    0x2669d00: mov    rdi,rsp
    0x2669d03: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x2669d08: mov    rax,QWORD PTR [rip+0x14b7399]        # 3b210a8 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x72538>
    0x2669d0f: add    rax,0x10
    0x2669d13: mov    QWORD PTR [rbx],rax
    0x2669d16: add    rsp,0x38
    0x2669d1a: pop    rbx
    0x2669d1b: pop    r14
    0x2669d1d: ret
    0x2669d1e: mov    rbx,rax
    0x2669d21: mov    rdi,rsp
    0x2669d24: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x2669d29: mov    rdi,rbx
    0x2669d2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669ce0);
}

// XP2 pending 0x266ad60
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266ad60: push   r14
    0x266ad62: push   rbx
    0x266ad63: sub    rsp,0x38
    0x266ad67: mov    rbx,rdi
    0x266ad6a: mov    r14,rsp
    0x266ad6d: mov    rdi,r14
    0x266ad70: call   1e3a850 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID)> const&)@plt>
    0x266ad75: mov    rdi,rbx
    0x266ad78: mov    rsi,r14
    0x266ad7b: call   1e07d90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID)>)@plt>
    0x266ad80: mov    rdi,rsp
    0x266ad83: call   1e6dd20 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID)>::~function()@plt>
    0x266ad88: mov    rax,QWORD PTR [rip+0x14ab1f9]        # 3b15f88 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >+0x65b18>
    0x266ad8f: add    rax,0x10
    0x266ad93: mov    QWORD PTR [rbx],rax
    0x266ad96: add    rsp,0x38
    0x266ad9a: pop    rbx
    0x266ad9b: pop    r14
    0x266ad9d: ret
    0x266ad9e: mov    rbx,rax
    0x266ada1: mov    rdi,rsp
    0x266ada4: call   1e6dd20 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID)>::~function()@plt>
    0x266ada9: mov    rdi,rbx
    0x266adac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266ad60);
}

// XP2 pending 0x266ac80
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266ac80: push   r14
    0x266ac82: push   rbx
    0x266ac83: sub    rsp,0x38
    0x266ac87: mov    rbx,rdi
    0x266ac8a: mov    r14,rsp
    0x266ac8d: mov    rdi,r14
    0x266ac90: call   1f32a00 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool)> const&)@plt>
    0x266ac95: mov    rdi,rbx
    0x266ac98: mov    rsi,r14
    0x266ac9b: call   1e782c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool)>)@plt>
    0x266aca0: mov    rdi,rsp
    0x266aca3: call   1eb0db0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool)>::~function()@plt>
    0x266aca8: mov    rax,QWORD PTR [rip+0x149d309]        # 3b07fb8 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x57c88>
    0x266acaf: add    rax,0x10
    0x266acb3: mov    QWORD PTR [rbx],rax
    0x266acb6: add    rsp,0x38
    0x266acba: pop    rbx
    0x266acbb: pop    r14
    0x266acbd: ret
    0x266acbe: mov    rbx,rax
    0x266acc1: mov    rdi,rsp
    0x266acc4: call   1eb0db0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool)>::~function()@plt>
    0x266acc9: mov    rdi,rbx
    0x266accc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266ac80);
}

// XP2 pending 0x2669e00
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669e00: push   r14
    0x2669e02: push   rbx
    0x2669e03: sub    rsp,0x38
    0x2669e07: mov    rbx,rdi
    0x2669e0a: mov    r14,rsp
    0x2669e0d: mov    rdi,r14
    0x2669e10: call   1ee33c0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)> const&)@plt>
    0x2669e15: mov    rdi,rbx
    0x2669e18: mov    rsi,r14
    0x2669e1b: call   1e5a4e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>)@plt>
    0x2669e20: mov    rdi,rsp
    0x2669e23: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x2669e28: mov    rax,QWORD PTR [rip+0x149f461]        # 3b09290 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5a540>
    0x2669e2f: add    rax,0x10
    0x2669e33: mov    QWORD PTR [rbx],rax
    0x2669e36: add    rsp,0x38
    0x2669e3a: pop    rbx
    0x2669e3b: pop    r14
    0x2669e3d: ret
    0x2669e3e: mov    rbx,rax
    0x2669e41: mov    rdi,rsp
    0x2669e44: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x2669e49: mov    rdi,rbx
    0x2669e4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669e00);
}

// XP2 pending 0x266b700
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b700: push   r14
    0x266b702: push   rbx
    0x266b703: sub    rsp,0x38
    0x266b707: mov    rbx,rdi
    0x266b70a: mov    r14,rsp
    0x266b70d: mov    rdi,r14
    0x266b710: call   1f01180 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::City::Instance const&)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::City::Instance const&)> const&)@plt>
    0x266b715: mov    rdi,rbx
    0x266b718: mov    rsi,r14
    0x266b71b: call   1e46930 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::City::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::City::Instance const&)>)@plt>
    0x266b720: mov    rdi,rsp
    0x266b723: call   1e018c0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::City::Instance const&)>::~function()@plt>
    0x266b728: mov    rax,QWORD PTR [rip+0x14a88a1]        # 3b13fd0 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::City::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x62da0>
    0x266b72f: add    rax,0x10
    0x266b733: mov    QWORD PTR [rbx],rax
    0x266b736: add    rsp,0x38
    0x266b73a: pop    rbx
    0x266b73b: pop    r14
    0x266b73d: ret
    0x266b73e: mov    rbx,rax
    0x266b741: mov    rdi,rsp
    0x266b744: call   1e018c0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::City::Instance const&)>::~function()@plt>
    0x266b749: mov    rdi,rbx
    0x266b74c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b700);
}

// XP2 pending 0x2669d40
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669d40: push   r14
    0x2669d42: push   rbx
    0x2669d43: sub    rsp,0x38
    0x2669d47: mov    rbx,rdi
    0x2669d4a: mov    r14,rsp
    0x2669d4d: mov    rdi,r14
    0x2669d50: call   1f96560 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)> const&)@plt>
    0x2669d55: mov    rdi,rbx
    0x2669d58: mov    rsi,r14
    0x2669d5b: call   1f6b5a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>)@plt>
    0x2669d60: mov    rdi,rsp
    0x2669d63: call   1e15de0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>::~function()@plt>
    0x2669d68: mov    rax,QWORD PTR [rip+0x14b5981]        # 3b1f6f0 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x70ae0>
    0x2669d6f: add    rax,0x10
    0x2669d73: mov    QWORD PTR [rbx],rax
    0x2669d76: add    rsp,0x38
    0x2669d7a: pop    rbx
    0x2669d7b: pop    r14
    0x2669d7d: ret
    0x2669d7e: mov    rbx,rax
    0x2669d81: mov    rdi,rsp
    0x2669d84: call   1e15de0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>::~function()@plt>
    0x2669d89: mov    rdi,rbx
    0x2669d8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669d40);
}

// XP2 pending 0x266a6a0
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a6a0: push   r14
    0x266a6a2: push   rbx
    0x266a6a3: sub    rsp,0x38
    0x266a6a7: mov    rbx,rdi
    0x266a6aa: mov    r14,rsp
    0x266a6ad: mov    rdi,r14
    0x266a6b0: call   1ecfab0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)> const&)@plt>
    0x266a6b5: mov    rdi,rbx
    0x266a6b8: mov    rsi,r14
    0x266a6bb: call   1f86bf0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>)@plt>
    0x266a6c0: mov    rdi,rsp
    0x266a6c3: call   1e0c570 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::~function()@plt>
    0x266a6c8: mov    rax,QWORD PTR [rip+0x14b4fa9]        # 3b1f678 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6fc08>
    0x266a6cf: add    rax,0x10
    0x266a6d3: mov    QWORD PTR [rbx],rax
    0x266a6d6: add    rsp,0x38
    0x266a6da: pop    rbx
    0x266a6db: pop    r14
    0x266a6dd: ret
    0x266a6de: mov    rbx,rax
    0x266a6e1: mov    rdi,rsp
    0x266a6e4: call   1e0c570 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::~function()@plt>
    0x266a6e9: mov    rdi,rbx
    0x266a6ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a6a0);
}

// XP2 pending 0x266aa20
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266aa20: push   r14
    0x266aa22: push   rbx
    0x266aa23: sub    rsp,0x38
    0x266aa27: mov    rbx,rdi
    0x266aa2a: mov    r14,rsp
    0x266aa2d: mov    rdi,r14
    0x266aa30: call   1f0aec0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes)> const&)@plt>
    0x266aa35: mov    rdi,rbx
    0x266aa38: mov    rsi,r14
    0x266aa3b: call   1e312d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes)>)@plt>
    0x266aa40: mov    rdi,rsp
    0x266aa43: call   1e8be10 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes)>::~function()@plt>
    0x266aa48: mov    rax,QWORD PTR [rip+0x14b1671]        # 3b1c0c0 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6c150>
    0x266aa4f: add    rax,0x10
    0x266aa53: mov    QWORD PTR [rbx],rax
    0x266aa56: add    rsp,0x38
    0x266aa5a: pop    rbx
    0x266aa5b: pop    r14
    0x266aa5d: ret
    0x266aa5e: mov    rbx,rax
    0x266aa61: mov    rdi,rsp
    0x266aa64: call   1e8be10 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes)>::~function()@plt>
    0x266aa69: mov    rdi,rbx
    0x266aa6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266aa20);
}

// XP2 pending 0x266a860
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a860: push   r14
    0x266a862: push   rbx
    0x266a863: sub    rsp,0x38
    0x266a867: mov    rbx,rdi
    0x266a86a: mov    r14,rsp
    0x266a86d: mov    rdi,r14
    0x266a870: call   1e606f0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)> const&)@plt>
    0x266a875: mov    rdi,rbx
    0x266a878: mov    rsi,r14
    0x266a87b: call   1f58840 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)>)@plt>
    0x266a880: mov    rdi,rsp
    0x266a883: call   1f85ad0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)>::~function()@plt>
    0x266a888: mov    rax,QWORD PTR [rip+0x14a6ac9]        # 3b11358 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x61668>
    0x266a88f: add    rax,0x10
    0x266a893: mov    QWORD PTR [rbx],rax
    0x266a896: add    rsp,0x38
    0x266a89a: pop    rbx
    0x266a89b: pop    r14
    0x266a89d: ret
    0x266a89e: mov    rbx,rax
    0x266a8a1: mov    rdi,rsp
    0x266a8a4: call   1f85ad0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)>::~function()@plt>
    0x266a8a9: mov    rdi,rbx
    0x266a8ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a860);
}

// XP2 pending 0x266aa80
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266aa80: push   r14
    0x266aa82: push   rbx
    0x266aa83: sub    rsp,0x38
    0x266aa87: mov    rbx,rdi
    0x266aa8a: mov    r14,rsp
    0x266aa8d: mov    rdi,r14
    0x266aa90: call   1ef9d20 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::Map::Plot::Instance const*)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::Map::Plot::Instance const*)> const&)@plt>
    0x266aa95: mov    rdi,rbx
    0x266aa98: mov    rsi,r14
    0x266aa9b: call   1f500e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::Map::Plot::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::Map::Plot::Instance const*)>)@plt>
    0x266aaa0: mov    rdi,rsp
    0x266aaa3: call   1f69d10 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x266aaa8: mov    rax,QWORD PTR [rip+0x14a6551]        # 3b11000 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::Map::Plot::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x60ff0>
    0x266aaaf: add    rax,0x10
    0x266aab3: mov    QWORD PTR [rbx],rax
    0x266aab6: add    rsp,0x38
    0x266aaba: pop    rbx
    0x266aabb: pop    r14
    0x266aabd: ret
    0x266aabe: mov    rbx,rax
    0x266aac1: mov    rdi,rsp
    0x266aac4: call   1f69d10 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x266aac9: mov    rdi,rbx
    0x266aacc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266aa80);
}

// XP2 pending 0x266ab40
Signal<xp2::Type<"void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266ab40: push   r14
    0x266ab42: push   rbx
    0x266ab43: sub    rsp,0x38
    0x266ab47: mov    rbx,rdi
    0x266ab4a: mov    r14,rsp
    0x266ab4d: mov    rdi,r14
    0x266ab50: call   1f23d30 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)> const&)@plt>
    0x266ab55: mov    rdi,rbx
    0x266ab58: mov    rsi,r14
    0x266ab5b: call   1e6ddd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>)@plt>
    0x266ab60: mov    rdi,rsp
    0x266ab63: call   1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x266ab68: mov    rax,QWORD PTR [rip+0x14a8b01]        # 3b13670 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x63520>
    0x266ab6f: add    rax,0x10
    0x266ab73: mov    QWORD PTR [rbx],rax
    0x266ab76: add    rsp,0x38
    0x266ab7a: pop    rbx
    0x266ab7b: pop    r14
    0x266ab7d: ret
    0x266ab7e: mov    rbx,rax
    0x266ab81: mov    rdi,rsp
    0x266ab84: call   1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x266ab89: mov    rdi,rbx
    0x266ab8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266ab40);
}

// XP2 pending 0x2669da0
Signal<xp2::Type<"void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669da0: push   r14
    0x2669da2: push   rbx
    0x2669da3: sub    rsp,0x38
    0x2669da7: mov    rbx,rdi
    0x2669daa: mov    r14,rsp
    0x2669dad: mov    rdi,r14
    0x2669db0: call   1e0fc90 <std::__1::function<void (GameCore::Player::Instance*, bool)>::function(std::__1::function<void (GameCore::Player::Instance*, bool)> const&)@plt>
    0x2669db5: mov    rdi,rbx
    0x2669db8: mov    rsi,r14
    0x2669dbb: call   1f7a6c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, bool)>)@plt>
    0x2669dc0: mov    rdi,rsp
    0x2669dc3: call   1e8fb00 <std::__1::function<void (GameCore::Player::Instance*, bool)>::~function()@plt>
    0x2669dc8: mov    rax,QWORD PTR [rip+0x14b4551]        # 3b1e320 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6f670>
    0x2669dcf: add    rax,0x10
    0x2669dd3: mov    QWORD PTR [rbx],rax
    0x2669dd6: add    rsp,0x38
    0x2669dda: pop    rbx
    0x2669ddb: pop    r14
    0x2669ddd: ret
    0x2669dde: mov    rbx,rax
    0x2669de1: mov    rdi,rsp
    0x2669de4: call   1e8fb00 <std::__1::function<void (GameCore::Player::Instance*, bool)>::~function()@plt>
    0x2669de9: mov    rdi,rbx
    0x2669dec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669da0);
}

// XP2 pending 0x266b400
Signal<xp2::Type<"void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b400: push   r14
    0x266b402: push   rbx
    0x266b403: sub    rsp,0x38
    0x266b407: mov    rbx,rdi
    0x266b40a: mov    r14,rsp
    0x266b40d: mov    rdi,r14
    0x266b410: call   1e83e90 <std::__1::function<void (GameCore::Player::Instance*, int)>::function(std::__1::function<void (GameCore::Player::Instance*, int)> const&)@plt>
    0x266b415: mov    rdi,rbx
    0x266b418: mov    rsi,r14
    0x266b41b: call   1ef47d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance*, int)>)@plt>
    0x266b420: mov    rdi,rsp
    0x266b423: call   1ee27a0 <std::__1::function<void (GameCore::Player::Instance*, int)>::~function()@plt>
    0x266b428: mov    rax,QWORD PTR [rip+0x149f1a9]        # 3b0a5d8 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance*, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x59808>
    0x266b42f: add    rax,0x10
    0x266b433: mov    QWORD PTR [rbx],rax
    0x266b436: add    rsp,0x38
    0x266b43a: pop    rbx
    0x266b43b: pop    r14
    0x266b43d: ret
    0x266b43e: mov    rbx,rax
    0x266b441: mov    rdi,rsp
    0x266b444: call   1ee27a0 <std::__1::function<void (GameCore::Player::Instance*, int)>::~function()@plt>
    0x266b449: mov    rdi,rbx
    0x266b44c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b400);
}

// XP2 pending 0x266aae0
Signal<xp2::Type<"void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266aae0: push   r14
    0x266aae2: push   rbx
    0x266aae3: sub    rsp,0x38
    0x266aae7: mov    rbx,rdi
    0x266aaea: mov    r14,rsp
    0x266aaed: mov    rdi,r14
    0x266aaf0: call   1f15ac0 <std::__1::function<void (GameCore::PlayerTypes)>::function(std::__1::function<void (GameCore::PlayerTypes)> const&)@plt>
    0x266aaf5: mov    rdi,rbx
    0x266aaf8: mov    rsi,r14
    0x266aafb: call   1f2f470 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes)>)@plt>
    0x266ab00: mov    rdi,rsp
    0x266ab03: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x266ab08: mov    rax,QWORD PTR [rip+0x14ae5a1]        # 3b190b0 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x69000>
    0x266ab0f: add    rax,0x10
    0x266ab13: mov    QWORD PTR [rbx],rax
    0x266ab16: add    rsp,0x38
    0x266ab1a: pop    rbx
    0x266ab1b: pop    r14
    0x266ab1d: ret
    0x266ab1e: mov    rbx,rax
    0x266ab21: mov    rdi,rsp
    0x266ab24: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x266ab29: mov    rdi,rbx
    0x266ab2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266aae0);
}

// XP2 pending 0x2668a80
Signal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668a80: push   r14
    0x2668a82: push   rbx
    0x2668a83: sub    rsp,0x38
    0x2668a87: mov    rbx,rdi
    0x2668a8a: mov    r14,rsp
    0x2668a8d: mov    rdi,r14
    0x2668a90: call   1ebb610 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>)>::function(std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>)> const&)@plt>
    0x2668a95: mov    rdi,rbx
    0x2668a98: mov    rsi,r14
    0x2668a9b: call   1f46420 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8u>), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>)>)@plt>
    0x2668aa0: mov    rdi,rsp
    0x2668aa3: call   1e57550 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>)>::~function()@plt>
    0x2668aa8: mov    rax,QWORD PTR [rip+0x14ad821]        # 3b162d0 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8u>), GameCore::Message::SignalBase::CollectorDefault<void> >+0x692e0>
    0x2668aaf: add    rax,0x10
    0x2668ab3: mov    QWORD PTR [rbx],rax
    0x2668ab6: add    rsp,0x38
    0x2668aba: pop    rbx
    0x2668abb: pop    r14
    0x2668abd: ret
    0x2668abe: mov    rbx,rax
    0x2668ac1: mov    rdi,rsp
    0x2668ac4: call   1e57550 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>)>::~function()@plt>
    0x2668ac9: mov    rdi,rbx
    0x2668acc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668a80);
}

// XP2 pending 0x2668b00
Signal<xp2::Type<"void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668b00: push   r14
    0x2668b02: push   rbx
    0x2668b03: sub    rsp,0x38
    0x2668b07: mov    rbx,rdi
    0x2668b0a: mov    r14,rsp
    0x2668b0d: mov    rdi,r14
    0x2668b10: call   1f7fc80 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)>::function(std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)> const&)@plt>
    0x2668b15: mov    rdi,rbx
    0x2668b18: mov    rsi,r14
    0x2668b1b: call   1e7eac0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)>)@plt>
    0x2668b20: mov    rdi,rsp
    0x2668b23: call   1f06600 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)>::~function()@plt>
    0x2668b28: mov    rax,QWORD PTR [rip+0x14b6419]        # 3b1ef48 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>), GameCore::Message::SignalBase::CollectorDefault<void> >+0x71eb8>
    0x2668b2f: add    rax,0x10
    0x2668b33: mov    QWORD PTR [rbx],rax
    0x2668b36: add    rsp,0x38
    0x2668b3a: pop    rbx
    0x2668b3b: pop    r14
    0x2668b3d: ret
    0x2668b3e: mov    rbx,rax
    0x2668b41: mov    rdi,rsp
    0x2668b44: call   1f06600 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)>::~function()@plt>
    0x2668b49: mov    rdi,rbx
    0x2668b4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668b00);
}

// XP2 pending 0x266b680
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b680: push   r14
    0x266b682: push   rbx
    0x266b683: sub    rsp,0x38
    0x266b687: mov    rbx,rdi
    0x266b68a: mov    r14,rsp
    0x266b68d: mov    rdi,r14
    0x266b690: call   1e62af0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)> const&)@plt>
    0x266b695: mov    rdi,rbx
    0x266b698: mov    rsi,r14
    0x266b69b: call   1f6fde0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)>)@plt>
    0x266b6a0: mov    rdi,rsp
    0x266b6a3: call   1e087f0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)>::~function()@plt>
    0x266b6a8: mov    rax,QWORD PTR [rip+0x14a95b9]        # 3b14c68 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x63ad8>
    0x266b6af: add    rax,0x10
    0x266b6b3: mov    QWORD PTR [rbx],rax
    0x266b6b6: add    rsp,0x38
    0x266b6ba: pop    rbx
    0x266b6bb: pop    r14
    0x266b6bd: ret
    0x266b6be: mov    rbx,rax
    0x266b6c1: mov    rdi,rsp
    0x266b6c4: call   1e087f0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)>::~function()@plt>
    0x266b6c9: mov    rdi,rbx
    0x266b6cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b680);
}

// XP2 pending 0x26683c0
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26683c0: push   r14
    0x26683c2: push   rbx
    0x26683c3: sub    rsp,0x38
    0x26683c7: mov    rbx,rdi
    0x26683ca: mov    r14,rsp
    0x26683cd: mov    rdi,r14
    0x26683d0: call   1e8d2a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)> const&)@plt>
    0x26683d5: mov    rdi,rbx
    0x26683d8: mov    rsi,r14
    0x26683db: call   1fb14b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>)@plt>
    0x26683e0: mov    rdi,rsp
    0x26683e3: call   1f0b550 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::~function()@plt>
    0x26683e8: mov    rax,QWORD PTR [rip+0x14ac411]        # 3b14800 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x682b0>
    0x26683ef: add    rax,0x10
    0x26683f3: mov    QWORD PTR [rbx],rax
    0x26683f6: add    rsp,0x38
    0x26683fa: pop    rbx
    0x26683fb: pop    r14
    0x26683fd: ret
    0x26683fe: mov    rbx,rax
    0x2668401: mov    rdi,rsp
    0x2668404: call   1f0b550 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::~function()@plt>
    0x2668409: mov    rdi,rbx
    0x266840c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26683c0);
}

// XP2 pending 0x266a420
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a420: push   r14
    0x266a422: push   rbx
    0x266a423: sub    rsp,0x38
    0x266a427: mov    rbx,rdi
    0x266a42a: mov    r14,rsp
    0x266a42d: mov    rdi,r14
    0x266a430: call   1e6d380 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)> const&)@plt>
    0x266a435: mov    rdi,rbx
    0x266a438: mov    rsi,r14
    0x266a43b: call   1f80bd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>)@plt>
    0x266a440: mov    rdi,rsp
    0x266a443: call   1f77650 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>::~function()@plt>
    0x266a448: mov    rax,QWORD PTR [rip+0x14a7cd9]        # 3b12128 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >+0x62a78>
    0x266a44f: add    rax,0x10
    0x266a453: mov    QWORD PTR [rbx],rax
    0x266a456: add    rsp,0x38
    0x266a45a: pop    rbx
    0x266a45b: pop    r14
    0x266a45d: ret
    0x266a45e: mov    rbx,rax
    0x266a461: mov    rdi,rsp
    0x266a464: call   1f77650 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>::~function()@plt>
    0x266a469: mov    rdi,rbx
    0x266a46c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a420);
}

// XP2 pending 0x2669fe0
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669fe0: push   r14
    0x2669fe2: push   rbx
    0x2669fe3: sub    rsp,0x38
    0x2669fe7: mov    rbx,rdi
    0x2669fea: mov    r14,rsp
    0x2669fed: mov    rdi,r14
    0x2669ff0: call   1f0b330 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)> const&)@plt>
    0x2669ff5: mov    rdi,rbx
    0x2669ff8: mov    rsi,r14
    0x2669ffb: call   1ee2ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>)@plt>
    0x266a000: mov    rdi,rsp
    0x266a003: call   1e71ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::~function()@plt>
    0x266a008: mov    rax,QWORD PTR [rip+0x14b72c1]        # 3b212d0 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x72260>
    0x266a00f: add    rax,0x10
    0x266a013: mov    QWORD PTR [rbx],rax
    0x266a016: add    rsp,0x38
    0x266a01a: pop    rbx
    0x266a01b: pop    r14
    0x266a01d: ret
    0x266a01e: mov    rbx,rax
    0x266a021: mov    rdi,rsp
    0x266a024: call   1e71ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::~function()@plt>
    0x266a029: mov    rdi,rbx
    0x266a02c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669fe0);
}

// XP2 pending 0x2668bc0
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668bc0: push   r14
    0x2668bc2: push   rbx
    0x2668bc3: sub    rsp,0x38
    0x2668bc7: mov    rbx,rdi
    0x2668bca: mov    r14,rsp
    0x2668bcd: mov    rdi,r14
    0x2668bd0: call   1e48720 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)> const&)@plt>
    0x2668bd5: mov    rdi,rbx
    0x2668bd8: mov    rsi,r14
    0x2668bdb: call   1f70800 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>)@plt>
    0x2668be0: mov    rdi,rsp
    0x2668be3: call   1ed9ba0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>::~function()@plt>
    0x2668be8: mov    rax,QWORD PTR [rip+0x14a8bd1]        # 3b117c0 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x645f0>
    0x2668bef: add    rax,0x10
    0x2668bf3: mov    QWORD PTR [rbx],rax
    0x2668bf6: add    rsp,0x38
    0x2668bfa: pop    rbx
    0x2668bfb: pop    r14
    0x2668bfd: ret
    0x2668bfe: mov    rbx,rax
    0x2668c01: mov    rdi,rsp
    0x2668c04: call   1ed9ba0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>::~function()@plt>
    0x2668c09: mov    rdi,rbx
    0x2668c0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668bc0);
}

// XP2 pending 0x2669ae0
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669ae0: push   r14
    0x2669ae2: push   rbx
    0x2669ae3: sub    rsp,0x38
    0x2669ae7: mov    rbx,rdi
    0x2669aea: mov    r14,rsp
    0x2669aed: mov    rdi,r14
    0x2669af0: call   1f800d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)> const&)@plt>
    0x2669af5: mov    rdi,rbx
    0x2669af8: mov    rsi,r14
    0x2669afb: call   1f18000 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>)@plt>
    0x2669b00: mov    rdi,rsp
    0x2669b03: call   1f13d30 <std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>::~function()@plt>
    0x2669b08: mov    rax,QWORD PTR [rip+0x14a2519]        # 3b0c028 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5d738>
    0x2669b0f: add    rax,0x10
    0x2669b13: mov    QWORD PTR [rbx],rax
    0x2669b16: add    rsp,0x38
    0x2669b1a: pop    rbx
    0x2669b1b: pop    r14
    0x2669b1d: ret
    0x2669b1e: mov    rbx,rax
    0x2669b21: mov    rdi,rsp
    0x2669b24: call   1f13d30 <std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>::~function()@plt>
    0x2669b29: mov    rdi,rbx
    0x2669b2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669ae0);
}

// XP2 pending 0x26697a0
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26697a0: push   r14
    0x26697a2: push   rbx
    0x26697a3: sub    rsp,0x38
    0x26697a7: mov    rbx,rdi
    0x26697aa: mov    r14,rsp
    0x26697ad: mov    rdi,r14
    0x26697b0: call   1e48260 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> const&)@plt>
    0x26697b5: mov    rdi,rbx
    0x26697b8: mov    rsi,r14
    0x26697bb: call   1ef9a70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>)@plt>
    0x26697c0: mov    rdi,rsp
    0x26697c3: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x26697c8: mov    rax,QWORD PTR [rip+0x14ab691]        # 3b14e60 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x669d0>
    0x26697cf: add    rax,0x10
    0x26697d3: mov    QWORD PTR [rbx],rax
    0x26697d6: add    rsp,0x38
    0x26697da: pop    rbx
    0x26697db: pop    r14
    0x26697dd: ret
    0x26697de: mov    rbx,rax
    0x26697e1: mov    rdi,rsp
    0x26697e4: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x26697e9: mov    rdi,rbx
    0x26697ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26697a0);
}

// XP2 pending 0x2669540
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669540: push   r14
    0x2669542: push   rbx
    0x2669543: sub    rsp,0x38
    0x2669547: mov    rbx,rdi
    0x266954a: mov    r14,rsp
    0x266954d: mov    rdi,r14
    0x2669550: call   1ed3440 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)> const&)@plt>
    0x2669555: mov    rdi,rbx
    0x2669558: mov    rsi,r14
    0x266955b: call   1f28db0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>)@plt>
    0x2669560: mov    rdi,rsp
    0x2669563: call   1f7de70 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x2669568: mov    rax,QWORD PTR [rip+0x14abb41]        # 3b150b0 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x66fe0>
    0x266956f: add    rax,0x10
    0x2669573: mov    QWORD PTR [rbx],rax
    0x2669576: add    rsp,0x38
    0x266957a: pop    rbx
    0x266957b: pop    r14
    0x266957d: ret
    0x266957e: mov    rbx,rax
    0x2669581: mov    rdi,rsp
    0x2669584: call   1f7de70 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x2669589: mov    rdi,rbx
    0x266958c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669540);
}

// XP2 pending 0x2668c20
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668c20: push   r14
    0x2668c22: push   rbx
    0x2668c23: sub    rsp,0x38
    0x2668c27: mov    rbx,rdi
    0x2668c2a: mov    r14,rsp
    0x2668c2d: mov    rdi,r14
    0x2668c30: call   1f1d1d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)> const&)@plt>
    0x2668c35: mov    rdi,rbx
    0x2668c38: mov    rsi,r14
    0x2668c3b: call   1f2e840 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>)@plt>
    0x2668c40: mov    rdi,rsp
    0x2668c43: call   1f454b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>::~function()@plt>
    0x2668c48: mov    rax,QWORD PTR [rip+0x14a2f11]        # 3b0bb60 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5e8f0>
    0x2668c4f: add    rax,0x10
    0x2668c53: mov    QWORD PTR [rbx],rax
    0x2668c56: add    rsp,0x38
    0x2668c5a: pop    rbx
    0x2668c5b: pop    r14
    0x2668c5d: ret
    0x2668c5e: mov    rbx,rax
    0x2668c61: mov    rdi,rsp
    0x2668c64: call   1f454b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>::~function()@plt>
    0x2668c69: mov    rdi,rbx
    0x2668c6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668c20);
}

// XP2 pending 0x266a920
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a920: push   r14
    0x266a922: push   rbx
    0x266a923: sub    rsp,0x38
    0x266a927: mov    rbx,rdi
    0x266a92a: mov    r14,rsp
    0x266a92d: mov    rdi,r14
    0x266a930: call   1ea1760 <std::__1::function<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)> const&)@plt>
    0x266a935: mov    rdi,rbx
    0x266a938: mov    rsi,r14
    0x266a93b: call   1eac9d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)>)@plt>
    0x266a940: mov    rdi,rsp
    0x266a943: call   1fa4ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)>::~function()@plt>
    0x266a948: mov    rax,QWORD PTR [rip+0x14b71d1]        # 3b21b20 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x71cf0>
    0x266a94f: add    rax,0x10
    0x266a953: mov    QWORD PTR [rbx],rax
    0x266a956: add    rsp,0x38
    0x266a95a: pop    rbx
    0x266a95b: pop    r14
    0x266a95d: ret
    0x266a95e: mov    rbx,rax
    0x266a961: mov    rdi,rsp
    0x266a964: call   1fa4ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)>::~function()@plt>
    0x266a969: mov    rdi,rbx
    0x266a96c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a920);
}

// XP2 pending 0x2669960
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669960: push   r14
    0x2669962: push   rbx
    0x2669963: sub    rsp,0x38
    0x2669967: mov    rbx,rdi
    0x266996a: mov    r14,rsp
    0x266996d: mov    rdi,r14
    0x2669970: call   1f95b50 <std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)> const&)@plt>
    0x2669975: mov    rdi,rbx
    0x2669978: mov    rsi,r14
    0x266997b: call   1e2c380 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>)@plt>
    0x2669980: mov    rdi,rsp
    0x2669983: call   1f83e40 <std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>::~function()@plt>
    0x2669988: mov    rax,QWORD PTR [rip+0x149d731]        # 3b070c0 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x589b0>
    0x266998f: add    rax,0x10
    0x2669993: mov    QWORD PTR [rbx],rax
    0x2669996: add    rsp,0x38
    0x266999a: pop    rbx
    0x266999b: pop    r14
    0x266999d: ret
    0x266999e: mov    rbx,rax
    0x26699a1: mov    rdi,rsp
    0x26699a4: call   1f83e40 <std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>::~function()@plt>
    0x26699a9: mov    rdi,rbx
    0x26699ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669960);
}

// XP2 pending 0x266b760
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b760: push   r14
    0x266b762: push   rbx
    0x266b763: sub    rsp,0x38
    0x266b767: mov    rbx,rdi
    0x266b76a: mov    r14,rsp
    0x266b76d: mov    rdi,r14
    0x266b770: call   1f3ad10 <std::__1::function<void (GameCore::PlayerTypes, GameCore::Player::Instance&, GameCore::ReligionTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::Player::Instance&, GameCore::ReligionTypes)> const&)@plt>
    0x266b775: mov    rdi,rbx
    0x266b778: mov    rsi,r14
    0x266b77b: call   1e934f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance&, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::Player::Instance&, GameCore::ReligionTypes)>)@plt>
    0x266b780: mov    rdi,rsp
    0x266b783: call   1f8c050 <std::__1::function<void (GameCore::PlayerTypes, GameCore::Player::Instance&, GameCore::ReligionTypes)>::~function()@plt>
    0x266b788: mov    rax,QWORD PTR [rip+0x14b3869]        # 3b1eff8 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::Player::Instance&, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6dd28>
    0x266b78f: add    rax,0x10
    0x266b793: mov    QWORD PTR [rbx],rax
    0x266b796: add    rsp,0x38
    0x266b79a: pop    rbx
    0x266b79b: pop    r14
    0x266b79d: ret
    0x266b79e: mov    rbx,rax
    0x266b7a1: mov    rdi,rsp
    0x266b7a4: call   1f8c050 <std::__1::function<void (GameCore::PlayerTypes, GameCore::Player::Instance&, GameCore::ReligionTypes)>::~function()@plt>
    0x266b7a9: mov    rdi,rbx
    0x266b7ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b760);
}

// XP2 pending 0x266a7e0
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a7e0: push   r14
    0x266a7e2: push   rbx
    0x266a7e3: sub    rsp,0x38
    0x266a7e7: mov    rbx,rdi
    0x266a7ea: mov    r14,rsp
    0x266a7ed: mov    rdi,r14
    0x266a7f0: call   1f09010 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes)> const&)@plt>
    0x266a7f5: mov    rdi,rbx
    0x266a7f8: mov    rsi,r14
    0x266a7fb: call   1f193e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes)>)@plt>
    0x266a800: mov    rdi,rsp
    0x266a803: call   1f4a870 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x266a808: mov    rax,QWORD PTR [rip+0x14a2299]        # 3b0caa8 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5ce58>
    0x266a80f: add    rax,0x10
    0x266a813: mov    QWORD PTR [rbx],rax
    0x266a816: add    rsp,0x38
    0x266a81a: pop    rbx
    0x266a81b: pop    r14
    0x266a81d: ret
    0x266a81e: mov    rbx,rax
    0x266a821: mov    rdi,rsp
    0x266a824: call   1f4a870 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x266a829: mov    rdi,rbx
    0x266a82c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a7e0);
}

// XP2 pending 0x2668960
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668960: push   r14
    0x2668962: push   rbx
    0x2668963: sub    rsp,0x38
    0x2668967: mov    rbx,rdi
    0x266896a: mov    r14,rsp
    0x266896d: mov    rdi,r14
    0x2668970: call   1e18a70 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)> const&)@plt>
    0x2668975: mov    rdi,rbx
    0x2668978: mov    rsi,r14
    0x266897b: call   1f9e5c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)>)@plt>
    0x2668980: mov    rdi,rsp
    0x2668983: call   1fb3790 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)>::~function()@plt>
    0x2668988: mov    rax,QWORD PTR [rip+0x14a31e9]        # 3b0bb78 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5ed68>
    0x266898f: add    rax,0x10
    0x2668993: mov    QWORD PTR [rbx],rax
    0x2668996: add    rsp,0x38
    0x266899a: pop    rbx
    0x266899b: pop    r14
    0x266899d: ret
    0x266899e: mov    rbx,rax
    0x26689a1: mov    rdi,rsp
    0x26689a4: call   1fb3790 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)>::~function()@plt>
    0x26689a9: mov    rdi,rbx
    0x26689ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668960);
}

// XP2 pending 0x26689c0
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26689c0: push   r14
    0x26689c2: push   rbx
    0x26689c3: sub    rsp,0x38
    0x26689c7: mov    rbx,rdi
    0x26689ca: mov    r14,rsp
    0x26689cd: mov    rdi,r14
    0x26689d0: call   1ef06c0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)> const&)@plt>
    0x26689d5: mov    rdi,rbx
    0x26689d8: mov    rsi,r14
    0x26689db: call   1f47a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)>)@plt>
    0x26689e0: mov    rdi,rsp
    0x26689e3: call   1f14c90 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)>::~function()@plt>
    0x26689e8: mov    rax,QWORD PTR [rip+0x14a03c9]        # 3b08db8 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5bf08>
    0x26689ef: add    rax,0x10
    0x26689f3: mov    QWORD PTR [rbx],rax
    0x26689f6: add    rsp,0x38
    0x26689fa: pop    rbx
    0x26689fb: pop    r14
    0x26689fd: ret
    0x26689fe: mov    rbx,rax
    0x2668a01: mov    rdi,rsp
    0x2668a04: call   1f14c90 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)>::~function()@plt>
    0x2668a09: mov    rdi,rbx
    0x2668a0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26689c0);
}

// XP2 pending 0x2669280
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669280: push   r14
    0x2669282: push   rbx
    0x2669283: sub    rsp,0x38
    0x2669287: mov    rbx,rdi
    0x266928a: mov    r14,rsp
    0x266928d: mov    rdi,r14
    0x2669290: call   1e12f60 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)> const&)@plt>
    0x2669295: mov    rdi,rbx
    0x2669298: mov    rsi,r14
    0x266929b: call   1f6ac40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>)@plt>
    0x26692a0: mov    rdi,rsp
    0x26692a3: call   1f2c7d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>::~function()@plt>
    0x26692a8: mov    rax,QWORD PTR [rip+0x149e361]        # 3b07610 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >+0x599a0>
    0x26692af: add    rax,0x10
    0x26692b3: mov    QWORD PTR [rbx],rax
    0x26692b6: add    rsp,0x38
    0x26692ba: pop    rbx
    0x26692bb: pop    r14
    0x26692bd: ret
    0x26692be: mov    rbx,rax
    0x26692c1: mov    rdi,rsp
    0x26692c4: call   1f2c7d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>::~function()@plt>
    0x26692c9: mov    rdi,rbx
    0x26692cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669280);
}

// XP2 pending 0x2669220
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669220: push   r14
    0x2669222: push   rbx
    0x2669223: sub    rsp,0x38
    0x2669227: mov    rbx,rdi
    0x266922a: mov    r14,rsp
    0x266922d: mov    rdi,r14
    0x2669230: call   1e7dc40 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> const&)@plt>
    0x2669235: mov    rdi,rbx
    0x2669238: mov    rsi,r14
    0x266923b: call   1e81240 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>)@plt>
    0x2669240: mov    rdi,rsp
    0x2669243: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2669248: mov    rax,QWORD PTR [rip+0x14b4bd1]        # 3b1de20 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x70250>
    0x266924f: add    rax,0x10
    0x2669253: mov    QWORD PTR [rbx],rax
    0x2669256: add    rsp,0x38
    0x266925a: pop    rbx
    0x266925b: pop    r14
    0x266925d: ret
    0x266925e: mov    rbx,rax
    0x2669261: mov    rdi,rsp
    0x2669264: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2669269: mov    rdi,rbx
    0x266926c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669220);
}

// XP2 pending 0x2667f40
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667f40: push   r14
    0x2667f42: push   rbx
    0x2667f43: sub    rsp,0x38
    0x2667f47: mov    rbx,rdi
    0x2667f4a: mov    r14,rsp
    0x2667f4d: mov    rdi,r14
    0x2667f50: call   1dff4d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> const&)@plt>
    0x2667f55: mov    rdi,rbx
    0x2667f58: mov    rsi,r14
    0x2667f5b: call   1f20860 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>)@plt>
    0x2667f60: mov    rdi,rsp
    0x2667f63: call   1e010c0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>::~function()@plt>
    0x2667f68: mov    rax,QWORD PTR [rip+0x14b03a9]        # 3b18318 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6c4a8>
    0x2667f6f: add    rax,0x10
    0x2667f73: mov    QWORD PTR [rbx],rax
    0x2667f76: add    rsp,0x38
    0x2667f7a: pop    rbx
    0x2667f7b: pop    r14
    0x2667f7d: ret
    0x2667f7e: mov    rbx,rax
    0x2667f81: mov    rdi,rsp
    0x2667f84: call   1e010c0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>::~function()@plt>
    0x2667f89: mov    rdi,rbx
    0x2667f8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667f40);
}

// XP2 pending 0x266bd00
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266bd00: push   r14
    0x266bd02: push   rbx
    0x266bd03: sub    rsp,0x38
    0x266bd07: mov    rbx,rdi
    0x266bd0a: mov    r14,rsp
    0x266bd0d: mov    rdi,r14
    0x266bd10: call   1f60830 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)> const&)@plt>
    0x266bd15: mov    rdi,rbx
    0x266bd18: mov    rsi,r14
    0x266bd1b: call   1ea03a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>)@plt>
    0x266bd20: mov    rdi,rsp
    0x266bd23: call   1f01490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>::~function()@plt>
    0x266bd28: mov    rax,QWORD PTR [rip+0x14a80b1]        # 3b13de0 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x622f0>
    0x266bd2f: add    rax,0x10
    0x266bd33: mov    QWORD PTR [rbx],rax
    0x266bd36: add    rsp,0x38
    0x266bd3a: pop    rbx
    0x266bd3b: pop    r14
    0x266bd3d: ret
    0x266bd3e: mov    rbx,rax
    0x266bd41: mov    rdi,rsp
    0x266bd44: call   1f01490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>::~function()@plt>
    0x266bd49: mov    rdi,rbx
    0x266bd4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266bd00);
}

// XP2 pending 0x266b900
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b900: push   r14
    0x266b902: push   rbx
    0x266b903: sub    rsp,0x38
    0x266b907: mov    rbx,rdi
    0x266b90a: mov    r14,rsp
    0x266b90d: mov    rdi,r14
    0x266b910: call   1e363e0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)> const&)@plt>
    0x266b915: mov    rdi,rbx
    0x266b918: mov    rsi,r14
    0x266b91b: call   1e542a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>)@plt>
    0x266b920: mov    rdi,rsp
    0x266b923: call   1edae00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::~function()@plt>
    0x266b928: mov    rax,QWORD PTR [rip+0x14aab29]        # 3b16458 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x64f08>
    0x266b92f: add    rax,0x10
    0x266b933: mov    QWORD PTR [rbx],rax
    0x266b936: add    rsp,0x38
    0x266b93a: pop    rbx
    0x266b93b: pop    r14
    0x266b93d: ret
    0x266b93e: mov    rbx,rax
    0x266b941: mov    rdi,rsp
    0x266b944: call   1edae00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::~function()@plt>
    0x266b949: mov    rdi,rbx
    0x266b94c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b900);
}

// XP2 pending 0x2668a20
Signal<xp2::Type<"void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668a20: push   r14
    0x2668a22: push   rbx
    0x2668a23: sub    rsp,0x38
    0x2668a27: mov    rbx,rdi
    0x2668a2a: mov    r14,rsp
    0x2668a2d: mov    rdi,r14
    0x2668a30: call   1ea4d90 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)> const&)@plt>
    0x2668a35: mov    rdi,rbx
    0x2668a38: mov    rsi,r14
    0x2668a3b: call   1ecd4c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>)@plt>
    0x2668a40: mov    rdi,rsp
    0x2668a43: call   1f4c240 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::~function()@plt>
    0x2668a48: mov    rax,QWORD PTR [rip+0x14a1d79]        # 3b0a7c8 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5d878>
    0x2668a4f: add    rax,0x10
    0x2668a53: mov    QWORD PTR [rbx],rax
    0x2668a56: add    rsp,0x38
    0x2668a5a: pop    rbx
    0x2668a5b: pop    r14
    0x2668a5d: ret
    0x2668a5e: mov    rbx,rax
    0x2668a61: mov    rdi,rsp
    0x2668a64: call   1f4c240 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::~function()@plt>
    0x2668a69: mov    rdi,rbx
    0x2668a6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668a20);
}

// XP2 pending 0x2669600
Signal<xp2::Type<"void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669600: push   r14
    0x2669602: push   rbx
    0x2669603: sub    rsp,0x38
    0x2669607: mov    rbx,rdi
    0x266960a: mov    r14,rsp
    0x266960d: mov    rdi,r14
    0x2669610: call   1e19eb0 <std::__1::function<void (GameCore::PlayerTypes, bool)>::function(std::__1::function<void (GameCore::PlayerTypes, bool)> const&)@plt>
    0x2669615: mov    rdi,rbx
    0x2669618: mov    rsi,r14
    0x266961b: call   1e92d80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, bool)>)@plt>
    0x2669620: mov    rdi,rsp
    0x2669623: call   1e7ada0 <std::__1::function<void (GameCore::PlayerTypes, bool)>::~function()@plt>
    0x2669628: mov    rax,QWORD PTR [rip+0x14a89f9]        # 3b12028 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x63e18>
    0x266962f: add    rax,0x10
    0x2669633: mov    QWORD PTR [rbx],rax
    0x2669636: add    rsp,0x38
    0x266963a: pop    rbx
    0x266963b: pop    r14
    0x266963d: ret
    0x266963e: mov    rbx,rax
    0x2669641: mov    rdi,rsp
    0x2669644: call   1e7ada0 <std::__1::function<void (GameCore::PlayerTypes, bool)>::~function()@plt>
    0x2669649: mov    rdi,rbx
    0x266964c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669600);
}

// XP2 pending 0x2668300
Signal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668300: push   r14
    0x2668302: push   rbx
    0x2668303: sub    rsp,0x38
    0x2668307: mov    rbx,rdi
    0x266830a: mov    r14,rsp
    0x266830d: mov    rdi,r14
    0x2668310: call   1e8b5b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)> const&)@plt>
    0x2668315: mov    rdi,rbx
    0x2668318: mov    rsi,r14
    0x266831b: call   1e3fb90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x2668320: mov    rdi,rsp
    0x2668323: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2668328: mov    rax,QWORD PTR [rip+0x14b2fc1]        # 3b1b2f0 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6eee0>
    0x266832f: add    rax,0x10
    0x2668333: mov    QWORD PTR [rbx],rax
    0x2668336: add    rsp,0x38
    0x266833a: pop    rbx
    0x266833b: pop    r14
    0x266833d: ret
    0x266833e: mov    rbx,rax
    0x2668341: mov    rdi,rsp
    0x2668344: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2668349: mov    rdi,rbx
    0x266834c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668300);
}

// XP2 pending 0x2668280
Signal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668280: push   r14
    0x2668282: push   rbx
    0x2668283: sub    rsp,0x38
    0x2668287: mov    rbx,rdi
    0x266828a: mov    r14,rsp
    0x266828d: mov    rdi,r14
    0x2668290: call   1e6c840 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*, GameCore::Unit::Instance const*)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*, GameCore::Unit::Instance const*)> const&)@plt>
    0x2668295: mov    rdi,rbx
    0x2668298: mov    rsi,r14
    0x266829b: call   1e09a10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*, GameCore::Unit::Instance const*)>)@plt>
    0x26682a0: mov    rdi,rsp
    0x26682a3: call   1edc6d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*, GameCore::Unit::Instance const*)>::~function()@plt>
    0x26682a8: mov    rax,QWORD PTR [rip+0x14adff9]        # 3b162a8 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance const*, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x69f38>
    0x26682af: add    rax,0x10
    0x26682b3: mov    QWORD PTR [rbx],rax
    0x26682b6: add    rsp,0x38
    0x26682ba: pop    rbx
    0x26682bb: pop    r14
    0x26682bd: ret
    0x26682be: mov    rbx,rax
    0x26682c1: mov    rdi,rsp
    0x26682c4: call   1edc6d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*, GameCore::Unit::Instance const*)>::~function()@plt>
    0x26682c9: mov    rdi,rbx
    0x26682cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668280);
}

// XP2 pending 0x266b600
Signal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b600: push   r14
    0x266b602: push   rbx
    0x266b603: sub    rsp,0x38
    0x266b607: mov    rbx,rdi
    0x266b60a: mov    r14,rsp
    0x266b60d: mov    rdi,r14
    0x266b610: call   1ef4760 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&)> const&)@plt>
    0x266b615: mov    rdi,rbx
    0x266b618: mov    rsi,r14
    0x266b61b: call   1e4bd10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&)>)@plt>
    0x266b620: mov    rdi,rsp
    0x266b623: call   1e61750 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&)>::~function()@plt>
    0x266b628: mov    rax,QWORD PTR [rip+0x14acd11]        # 3b18340 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x67250>
    0x266b62f: add    rax,0x10
    0x266b633: mov    QWORD PTR [rbx],rax
    0x266b636: add    rsp,0x38
    0x266b63a: pop    rbx
    0x266b63b: pop    r14
    0x266b63d: ret
    0x266b63e: mov    rbx,rax
    0x266b641: mov    rdi,rsp
    0x266b644: call   1e61750 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&)>::~function()@plt>
    0x266b649: mov    rdi,rbx
    0x266b64c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b600);
}

// XP2 pending 0x266a480
Signal<xp2::Type<"void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a480: push   r14
    0x266a482: push   rbx
    0x266a483: sub    rsp,0x38
    0x266a487: mov    rbx,rdi
    0x266a48a: mov    r14,rsp
    0x266a48d: mov    rdi,r14
    0x266a490: call   1e8b910 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)> const&)@plt>
    0x266a495: mov    rdi,rbx
    0x266a498: mov    rsi,r14
    0x266a49b: call   1e67f80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)>)@plt>
    0x266a4a0: mov    rdi,rsp
    0x266a4a3: call   1f0dd10 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x266a4a8: mov    rax,QWORD PTR [rip+0x14a88d1]        # 3b12d80 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x63630>
    0x266a4af: add    rax,0x10
    0x266a4b3: mov    QWORD PTR [rbx],rax
    0x266a4b6: add    rsp,0x38
    0x266a4ba: pop    rbx
    0x266a4bb: pop    r14
    0x266a4bd: ret
    0x266a4be: mov    rbx,rax
    0x266a4c1: mov    rdi,rsp
    0x266a4c4: call   1f0dd10 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x266a4c9: mov    rdi,rbx
    0x266a4cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a480);
}

// XP2 pending 0x26695a0
Signal<xp2::Type<"void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26695a0: push   r14
    0x26695a2: push   rbx
    0x26695a3: sub    rsp,0x38
    0x26695a7: mov    rbx,rdi
    0x26695aa: mov    r14,rsp
    0x26695ad: mov    rdi,r14
    0x26695b0: call   1e0c360 <std::__1::function<void (GameCore::PlayerTypes, int)>::function(std::__1::function<void (GameCore::PlayerTypes, int)> const&)@plt>
    0x26695b5: mov    rdi,rbx
    0x26695b8: mov    rsi,r14
    0x26695bb: call   1e3f2d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, int)>)@plt>
    0x26695c0: mov    rdi,rsp
    0x26695c3: call   1e337e0 <std::__1::function<void (GameCore::PlayerTypes, int)>::~function()@plt>
    0x26695c8: mov    rax,QWORD PTR [rip+0x14a8b91]        # 3b12160 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x63ff0>
    0x26695cf: add    rax,0x10
    0x26695d3: mov    QWORD PTR [rbx],rax
    0x26695d6: add    rsp,0x38
    0x26695da: pop    rbx
    0x26695db: pop    r14
    0x26695dd: ret
    0x26695de: mov    rbx,rax
    0x26695e1: mov    rdi,rsp
    0x26695e4: call   1e337e0 <std::__1::function<void (GameCore::PlayerTypes, int)>::~function()@plt>
    0x26695e9: mov    rdi,rbx
    0x26695ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26695a0);
}

// XP2 pending 0x26687c0
Signal<xp2::Type<"void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26687c0: push   r14
    0x26687c2: push   rbx
    0x26687c3: sub    rsp,0x38
    0x26687c7: mov    rbx,rdi
    0x26687ca: mov    r14,rsp
    0x26687cd: mov    rdi,r14
    0x26687d0: call   1f8f4e0 <std::__1::function<void (GameCore::PlayerTypes, int, bool)>::function(std::__1::function<void (GameCore::PlayerTypes, int, bool)> const&)@plt>
    0x26687d5: mov    rdi,rbx
    0x26687d8: mov    rsi,r14
    0x26687db: call   1ee0970 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, int, bool)>)@plt>
    0x26687e0: mov    rdi,rsp
    0x26687e3: call   1f87860 <std::__1::function<void (GameCore::PlayerTypes, int, bool)>::~function()@plt>
    0x26687e8: mov    rax,QWORD PTR [rip+0x14b0c41]        # 3b19430 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6c8a0>
    0x26687ef: add    rax,0x10
    0x26687f3: mov    QWORD PTR [rbx],rax
    0x26687f6: add    rsp,0x38
    0x26687fa: pop    rbx
    0x26687fb: pop    r14
    0x26687fd: ret
    0x26687fe: mov    rbx,rax
    0x2668801: mov    rdi,rsp
    0x2668804: call   1f87860 <std::__1::function<void (GameCore::PlayerTypes, int, bool)>::~function()@plt>
    0x2668809: mov    rdi,rbx
    0x266880c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26687c0);
}

// XP2 pending 0x2b3a2e0
Signal<xp2::Type<"void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b3a2e0: push   r14
    0x2b3a2e2: push   rbx
    0x2b3a2e3: sub    rsp,0x38
    0x2b3a2e7: mov    rbx,rdi
    0x2b3a2ea: mov    r14,rsp
    0x2b3a2ed: mov    rdi,r14
    0x2b3a2f0: call   1f75740 <std::__1::function<void (GameCore::PlayerTypes, int, int)>::function(std::__1::function<void (GameCore::PlayerTypes, int, int)> const&)@plt>
    0x2b3a2f5: mov    rdi,rbx
    0x2b3a2f8: mov    rsi,r14
    0x2b3a2fb: call   1e478e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlayerTypes, int, int)>)@plt>
    0x2b3a300: mov    rdi,rsp
    0x2b3a303: call   1f47850 <std::__1::function<void (GameCore::PlayerTypes, int, int)>::~function()@plt>
    0x2b3a308: mov    rax,QWORD PTR [rip+0xfdac39]        # 3b14f48 <vtable for GameCore::Message::Signal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x376d8>
    0x2b3a30f: add    rax,0x10
    0x2b3a313: mov    QWORD PTR [rbx],rax
    0x2b3a316: add    rsp,0x38
    0x2b3a31a: pop    rbx
    0x2b3a31b: pop    r14
    0x2b3a31d: ret
    0x2b3a31e: mov    rbx,rax
    0x2b3a321: mov    rdi,rsp
    0x2b3a324: call   1f47850 <std::__1::function<void (GameCore::PlayerTypes, int, int)>::~function()@plt>
    0x2b3a329: mov    rdi,rbx
    0x2b3a32c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b3a2e0);
}

// XP2 pending 0x266a4e0
Signal<xp2::Type<"void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a4e0: push   r14
    0x266a4e2: push   rbx
    0x266a4e3: sub    rsp,0x38
    0x266a4e7: mov    rbx,rdi
    0x266a4ea: mov    r14,rsp
    0x266a4ed: mov    rdi,r14
    0x266a4f0: call   1e4a0c0 <std::__1::function<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)>::function(std::__1::function<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)> const&)@plt>
    0x266a4f5: mov    rdi,rbx
    0x266a4f8: mov    rsi,r14
    0x266a4fb: call   1f7bf90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)>)@plt>
    0x266a500: mov    rdi,rsp
    0x266a503: call   1f89370 <std::__1::function<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)>::~function()@plt>
    0x266a508: mov    rax,QWORD PTR [rip+0x14ac729]        # 3b16c38 <vtable for GameCore::Message::Signal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >+0x67448>
    0x266a50f: add    rax,0x10
    0x266a513: mov    QWORD PTR [rbx],rax
    0x266a516: add    rsp,0x38
    0x266a51a: pop    rbx
    0x266a51b: pop    r14
    0x266a51d: ret
    0x266a51e: mov    rbx,rax
    0x266a521: mov    rdi,rsp
    0x266a524: call   1f89370 <std::__1::function<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)>::~function()@plt>
    0x266a529: mov    rdi,rbx
    0x266a52c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a4e0);
}

// XP2 pending 0x266a620
Signal<xp2::Type<"void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a620: push   r14
    0x266a622: push   rbx
    0x266a623: sub    rsp,0x38
    0x266a627: mov    rbx,rdi
    0x266a62a: mov    r14,rsp
    0x266a62d: mov    rdi,r14
    0x266a630: call   1f39270 <std::__1::function<void (GameCore::PlotCoord, bool)>::function(std::__1::function<void (GameCore::PlotCoord, bool)> const&)@plt>
    0x266a635: mov    rdi,rbx
    0x266a638: mov    rsi,r14
    0x266a63b: call   1fb3810 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlotCoord, bool)>)@plt>
    0x266a640: mov    rdi,rsp
    0x266a643: call   1fa1250 <std::__1::function<void (GameCore::PlotCoord, bool)>::~function()@plt>
    0x266a648: mov    rax,QWORD PTR [rip+0x14a9ac1]        # 3b14110 <vtable for GameCore::Message::Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x64740>
    0x266a64f: add    rax,0x10
    0x266a653: mov    QWORD PTR [rbx],rax
    0x266a656: add    rsp,0x38
    0x266a65a: pop    rbx
    0x266a65b: pop    r14
    0x266a65d: ret
    0x266a65e: mov    rbx,rax
    0x266a661: mov    rdi,rsp
    0x266a664: call   1fa1250 <std::__1::function<void (GameCore::PlotCoord, bool)>::~function()@plt>
    0x266a669: mov    rdi,rbx
    0x266a66c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a620);
}

// XP2 pending 0x266a5c0
Signal<xp2::Type<"void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a5c0: push   r14
    0x266a5c2: push   rbx
    0x266a5c3: sub    rsp,0x38
    0x266a5c7: mov    rbx,rdi
    0x266a5ca: mov    r14,rsp
    0x266a5cd: mov    rdi,r14
    0x266a5d0: call   1fa77b0 <std::__1::function<void (GameCore::PlotCoord, int, int)>::function(std::__1::function<void (GameCore::PlotCoord, int, int)> const&)@plt>
    0x266a5d5: mov    rdi,rbx
    0x266a5d8: mov    rsi,r14
    0x266a5db: call   1ef2e30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlotCoord, int, int)>)@plt>
    0x266a5e0: mov    rdi,rsp
    0x266a5e3: call   1e64880 <std::__1::function<void (GameCore::PlotCoord, int, int)>::~function()@plt>
    0x266a5e8: mov    rax,QWORD PTR [rip+0x14a81a9]        # 3b12798 <vtable for GameCore::Message::Signal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x62e68>
    0x266a5ef: add    rax,0x10
    0x266a5f3: mov    QWORD PTR [rbx],rax
    0x266a5f6: add    rsp,0x38
    0x266a5fa: pop    rbx
    0x266a5fb: pop    r14
    0x266a5fd: ret
    0x266a5fe: mov    rbx,rax
    0x266a601: mov    rdi,rsp
    0x266a604: call   1e64880 <std::__1::function<void (GameCore::PlotCoord, int, int)>::~function()@plt>
    0x266a609: mov    rdi,rbx
    0x266a60c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a5c0);
}

// XP2 pending 0x266a560
Signal<xp2::Type<"void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a560: push   r14
    0x266a562: push   rbx
    0x266a563: sub    rsp,0x38
    0x266a567: mov    rbx,rdi
    0x266a56a: mov    r14,rsp
    0x266a56d: mov    rdi,r14
    0x266a570: call   1f6b2a0 <std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>::function(std::__1::function<void (GameCore::PlotCoord, unsigned int, int)> const&)@plt>
    0x266a575: mov    rdi,rbx
    0x266a578: mov    rsi,r14
    0x266a57b: call   1f82f90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>)@plt>
    0x266a580: mov    rdi,rsp
    0x266a583: call   1e76460 <std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>::~function()@plt>
    0x266a588: mov    rax,QWORD PTR [rip+0x14a4141]        # 3b0e6d0 <vtable for GameCore::Message::Signal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5ee40>
    0x266a58f: add    rax,0x10
    0x266a593: mov    QWORD PTR [rbx],rax
    0x266a596: add    rsp,0x38
    0x266a59a: pop    rbx
    0x266a59b: pop    r14
    0x266a59d: ret
    0x266a59e: mov    rbx,rax
    0x266a5a1: mov    rdi,rsp
    0x266a5a4: call   1e76460 <std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>::~function()@plt>
    0x266a5a9: mov    rdi,rbx
    0x266a5ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a560);
}

// XP2 pending 0x2b39da0
Signal<xp2::Type<"void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b39da0: push   r14
    0x2b39da2: push   rbx
    0x2b39da3: sub    rsp,0x38
    0x2b39da7: mov    rbx,rdi
    0x2b39daa: mov    r14,rsp
    0x2b39dad: mov    rdi,r14
    0x2b39db0: call   1e1be40 <std::__1::function<void (GameCore::ProjectTypes, unsigned int)>::function(std::__1::function<void (GameCore::ProjectTypes, unsigned int)> const&)@plt>
    0x2b39db5: mov    rdi,rbx
    0x2b39db8: mov    rsi,r14
    0x2b39dbb: call   1e9c2b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::ProjectTypes, unsigned int)>)@plt>
    0x2b39dc0: mov    rdi,rsp
    0x2b39dc3: call   1e46b50 <std::__1::function<void (GameCore::ProjectTypes, unsigned int)>::~function()@plt>
    0x2b39dc8: mov    rax,QWORD PTR [rip+0xfdbf79]        # 3b15d48 <vtable for GameCore::Message::Signal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x38d98>
    0x2b39dcf: add    rax,0x10
    0x2b39dd3: mov    QWORD PTR [rbx],rax
    0x2b39dd6: add    rsp,0x38
    0x2b39dda: pop    rbx
    0x2b39ddb: pop    r14
    0x2b39ddd: ret
    0x2b39dde: mov    rbx,rax
    0x2b39de1: mov    rdi,rsp
    0x2b39de4: call   1e46b50 <std::__1::function<void (GameCore::ProjectTypes, unsigned int)>::~function()@plt>
    0x2b39de9: mov    rdi,rbx
    0x2b39dec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b39da0);
}

// XP2 pending 0x2669c60
Signal<xp2::Type<"void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669c60: push   r14
    0x2669c62: push   rbx
    0x2669c63: sub    rsp,0x38
    0x2669c67: mov    rbx,rdi
    0x2669c6a: mov    r14,rsp
    0x2669c6d: mov    rdi,r14
    0x2669c70: call   1f99a90 <std::__1::function<void (GameCore::RandomEventTypes)>::function(std::__1::function<void (GameCore::RandomEventTypes)> const&)@plt>
    0x2669c75: mov    rdi,rbx
    0x2669c78: mov    rsi,r14
    0x2669c7b: call   1f6b900 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::RandomEventTypes)>)@plt>
    0x2669c80: mov    rdi,rsp
    0x2669c83: call   1e5c0e0 <std::__1::function<void (GameCore::RandomEventTypes)>::~function()@plt>
    0x2669c88: mov    rax,QWORD PTR [rip+0x14b0801]        # 3b1a490 <vtable for GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6b9c0>
    0x2669c8f: add    rax,0x10
    0x2669c93: mov    QWORD PTR [rbx],rax
    0x2669c96: add    rsp,0x38
    0x2669c9a: pop    rbx
    0x2669c9b: pop    r14
    0x2669c9d: ret
    0x2669c9e: mov    rbx,rax
    0x2669ca1: mov    rdi,rsp
    0x2669ca4: call   1e5c0e0 <std::__1::function<void (GameCore::RandomEventTypes)>::~function()@plt>
    0x2669ca9: mov    rdi,rbx
    0x2669cac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669c60);
}

// XP2 pending 0x2669be0
Signal<xp2::Type<"void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669be0: push   r14
    0x2669be2: push   rbx
    0x2669be3: sub    rsp,0x38
    0x2669be7: mov    rbx,rdi
    0x2669bea: mov    r14,rsp
    0x2669bed: mov    rdi,r14
    0x2669bf0: call   1e46500 <std::__1::function<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)>::function(std::__1::function<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)> const&)@plt>
    0x2669bf5: mov    rdi,rbx
    0x2669bf8: mov    rsi,r14
    0x2669bfb: call   1e4e060 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)>)@plt>
    0x2669c00: mov    rdi,rsp
    0x2669c03: call   1ebf550 <std::__1::function<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)>::~function()@plt>
    0x2669c08: mov    rax,QWORD PTR [rip+0x14a7ef1]        # 3b11b00 <vtable for GameCore::Message::Signal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x630d0>
    0x2669c0f: add    rax,0x10
    0x2669c13: mov    QWORD PTR [rbx],rax
    0x2669c16: add    rsp,0x38
    0x2669c1a: pop    rbx
    0x2669c1b: pop    r14
    0x2669c1d: ret
    0x2669c1e: mov    rbx,rax
    0x2669c21: mov    rdi,rsp
    0x2669c24: call   1ebf550 <std::__1::function<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)>::~function()@plt>
    0x2669c29: mov    rdi,rbx
    0x2669c2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669be0);
}

// XP2 pending 0x2669b60
Signal<xp2::Type<"void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669b60: push   r14
    0x2669b62: push   rbx
    0x2669b63: sub    rsp,0x38
    0x2669b67: mov    rbx,rdi
    0x2669b6a: mov    r14,rsp
    0x2669b6d: mov    rdi,r14
    0x2669b70: call   1ef4fe0 <std::__1::function<void (GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&)>::function(std::__1::function<void (GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&)> const&)@plt>
    0x2669b75: mov    rdi,rbx
    0x2669b78: mov    rsi,r14
    0x2669b7b: call   1f24790 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&)>)@plt>
    0x2669b80: mov    rdi,rsp
    0x2669b83: call   1f88030 <std::__1::function<void (GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&)>::~function()@plt>
    0x2669b88: mov    rax,QWORD PTR [rip+0x14a1b79]        # 3b0b708 <vtable for GameCore::Message::Signal<void (GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5cd78>
    0x2669b8f: add    rax,0x10
    0x2669b93: mov    QWORD PTR [rbx],rax
    0x2669b96: add    rsp,0x38
    0x2669b9a: pop    rbx
    0x2669b9b: pop    r14
    0x2669b9d: ret
    0x2669b9e: mov    rbx,rax
    0x2669ba1: mov    rdi,rsp
    0x2669ba4: call   1f88030 <std::__1::function<void (GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&)>::~function()@plt>
    0x2669ba9: mov    rdi,rbx
    0x2669bac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669b60);
}

// XP2 pending 0x266aba0
Signal<xp2::Type<"void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266aba0: push   r14
    0x266aba2: push   rbx
    0x266aba3: sub    rsp,0x38
    0x266aba7: mov    rbx,rdi
    0x266abaa: mov    r14,rsp
    0x266abad: mov    rdi,r14
    0x266abb0: call   1ef53d0 <std::__1::function<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)>::function(std::__1::function<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)> const&)@plt>
    0x266abb5: mov    rdi,rbx
    0x266abb8: mov    rsi,r14
    0x266abbb: call   1ea5a50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)>)@plt>
    0x266abc0: mov    rdi,rsp
    0x266abc3: call   1e18bb0 <std::__1::function<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)>::~function()@plt>
    0x266abc8: mov    rax,QWORD PTR [rip+0x14a2b21]        # 3b0d6f0 <vtable for GameCore::Message::Signal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5d500>
    0x266abcf: add    rax,0x10
    0x266abd3: mov    QWORD PTR [rbx],rax
    0x266abd6: add    rsp,0x38
    0x266abda: pop    rbx
    0x266abdb: pop    r14
    0x266abdd: ret
    0x266abde: mov    rbx,rax
    0x266abe1: mov    rdi,rsp
    0x266abe4: call   1e18bb0 <std::__1::function<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)>::~function()@plt>
    0x266abe9: mov    rdi,rbx
    0x266abec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266aba0);
}

// XP2 pending 0x2669a60
Signal<xp2::Type<"void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669a60: push   r14
    0x2669a62: push   rbx
    0x2669a63: sub    rsp,0x38
    0x2669a67: mov    rbx,rdi
    0x2669a6a: mov    r14,rsp
    0x2669a6d: mov    rdi,r14
    0x2669a70: call   1ee8450 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::function(std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)> const&)@plt>
    0x2669a75: mov    rdi,rbx
    0x2669a78: mov    rsi,r14
    0x2669a7b: call   1e21650 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>)@plt>
    0x2669a80: mov    rdi,rsp
    0x2669a83: call   1f257e0 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::~function()@plt>
    0x2669a88: mov    rax,QWORD PTR [rip+0x14add41]        # 3b177d0 <vtable for GameCore::Message::Signal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x68f80>
    0x2669a8f: add    rax,0x10
    0x2669a93: mov    QWORD PTR [rbx],rax
    0x2669a96: add    rsp,0x38
    0x2669a9a: pop    rbx
    0x2669a9b: pop    r14
    0x2669a9d: ret
    0x2669a9e: mov    rbx,rax
    0x2669aa1: mov    rdi,rsp
    0x2669aa4: call   1f257e0 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::~function()@plt>
    0x2669aa9: mov    rdi,rbx
    0x2669aac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669a60);
}

// XP2 pending 0x2b39c80
Signal<xp2::Type<"void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b39c80: push   r14
    0x2b39c82: push   rbx
    0x2b39c83: sub    rsp,0x38
    0x2b39c87: mov    rbx,rdi
    0x2b39c8a: mov    r14,rsp
    0x2b39c8d: mov    rdi,r14
    0x2b39c90: call   1f93090 <std::__1::function<void (GameCore::TechTypes)>::function(std::__1::function<void (GameCore::TechTypes)> const&)@plt>
    0x2b39c95: mov    rdi,rbx
    0x2b39c98: mov    rsi,r14
    0x2b39c9b: call   1ed25a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::TechTypes)>)@plt>
    0x2b39ca0: mov    rdi,rsp
    0x2b39ca3: call   1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    0x2b39ca8: mov    rax,QWORD PTR [rip+0xfe21a1]        # 3b1be50 <vtable for GameCore::Message::Signal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x3f080>
    0x2b39caf: add    rax,0x10
    0x2b39cb3: mov    QWORD PTR [rbx],rax
    0x2b39cb6: add    rsp,0x38
    0x2b39cba: pop    rbx
    0x2b39cbb: pop    r14
    0x2b39cbd: ret
    0x2b39cbe: mov    rbx,rax
    0x2b39cc1: mov    rdi,rsp
    0x2b39cc4: call   1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    0x2b39cc9: mov    rdi,rbx
    0x2b39ccc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b39c80);
}

// XP2 pending 0x2667c20
Signal<xp2::Type<"void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667c20: push   r14
    0x2667c22: push   rbx
    0x2667c23: sub    rsp,0x38
    0x2667c27: mov    rbx,rdi
    0x2667c2a: mov    r14,rsp
    0x2667c2d: mov    rdi,r14
    0x2667c30: call   1eb07b0 <std::__1::function<void (GameCore::Unit::Instance*)>::function(std::__1::function<void (GameCore::Unit::Instance*)> const&)@plt>
    0x2667c35: mov    rdi,rbx
    0x2667c38: mov    rsi,r14
    0x2667c3b: call   1f82b60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x2667c40: mov    rdi,rsp
    0x2667c43: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2667c48: mov    rax,QWORD PTR [rip+0x14a5759]        # 3b0d3a8 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x61a38>
    0x2667c4f: add    rax,0x10
    0x2667c53: mov    QWORD PTR [rbx],rax
    0x2667c56: add    rsp,0x38
    0x2667c5a: pop    rbx
    0x2667c5b: pop    r14
    0x2667c5d: ret
    0x2667c5e: mov    rbx,rax
    0x2667c61: mov    rdi,rsp
    0x2667c64: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2667c69: mov    rdi,rbx
    0x2667c6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667c20);
}

// XP2 pending 0x266b0a0
Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b0a0: push   r14
    0x266b0a2: push   rbx
    0x266b0a3: sub    rsp,0x38
    0x266b0a7: mov    rbx,rdi
    0x266b0aa: mov    r14,rsp
    0x266b0ad: mov    rdi,r14
    0x266b0b0: call   1f976f0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)> const&)@plt>
    0x266b0b5: mov    rdi,rbx
    0x266b0b8: mov    rsi,r14
    0x266b0bb: call   1ef7360 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>)@plt>
    0x266b0c0: mov    rdi,rsp
    0x266b0c3: call   1ec54e0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x266b0c8: mov    rax,QWORD PTR [rip+0x14af129]        # 3b1a1f8 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x69928>
    0x266b0cf: add    rax,0x10
    0x266b0d3: mov    QWORD PTR [rbx],rax
    0x266b0d6: add    rsp,0x38
    0x266b0da: pop    rbx
    0x266b0db: pop    r14
    0x266b0dd: ret
    0x266b0de: mov    rbx,rax
    0x266b0e1: mov    rdi,rsp
    0x266b0e4: call   1ec54e0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x266b0e9: mov    rdi,rbx
    0x266b0ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b0a0);
}

// XP2 pending 0x2668fc0
Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668fc0: push   r14
    0x2668fc2: push   rbx
    0x2668fc3: sub    rsp,0x38
    0x2668fc7: mov    rbx,rdi
    0x2668fca: mov    r14,rsp
    0x2668fcd: mov    rdi,r14
    0x2668fd0: call   1fae790 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)> const&)@plt>
    0x2668fd5: mov    rdi,rbx
    0x2668fd8: mov    rsi,r14
    0x2668fdb: call   1f7cbe0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>)@plt>
    0x2668fe0: mov    rdi,rsp
    0x2668fe3: call   1e776b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>::~function()@plt>
    0x2668fe8: mov    rax,QWORD PTR [rip+0x14a6079]        # 3b0f068 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x61858>
    0x2668fef: add    rax,0x10
    0x2668ff3: mov    QWORD PTR [rbx],rax
    0x2668ff6: add    rsp,0x38
    0x2668ffa: pop    rbx
    0x2668ffb: pop    r14
    0x2668ffd: ret
    0x2668ffe: mov    rbx,rax
    0x2669001: mov    rdi,rsp
    0x2669004: call   1e776b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>::~function()@plt>
    0x2669009: mov    rdi,rbx
    0x266900c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668fc0);
}

// XP2 pending 0x2668f60
Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668f60: push   r14
    0x2668f62: push   rbx
    0x2668f63: sub    rsp,0x38
    0x2668f67: mov    rbx,rdi
    0x2668f6a: mov    r14,rsp
    0x2668f6d: mov    rdi,r14
    0x2668f70: call   1e49910 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)> const&)@plt>
    0x2668f75: mov    rdi,rbx
    0x2668f78: mov    rsi,r14
    0x2668f7b: call   1f8e850 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>)@plt>
    0x2668f80: mov    rdi,rsp
    0x2668f83: call   1e00140 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::~function()@plt>
    0x2668f88: mov    rax,QWORD PTR [rip+0x14b1099]        # 3b1a028 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6c8b8>
    0x2668f8f: add    rax,0x10
    0x2668f93: mov    QWORD PTR [rbx],rax
    0x2668f96: add    rsp,0x38
    0x2668f9a: pop    rbx
    0x2668f9b: pop    r14
    0x2668f9d: ret
    0x2668f9e: mov    rbx,rax
    0x2668fa1: mov    rdi,rsp
    0x2668fa4: call   1e00140 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::~function()@plt>
    0x2668fa9: mov    rdi,rbx
    0x2668fac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668f60);
}

// XP2 pending 0x266bc20
Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266bc20: push   r14
    0x266bc22: push   rbx
    0x266bc23: sub    rsp,0x38
    0x266bc27: mov    rbx,rdi
    0x266bc2a: mov    r14,rsp
    0x266bc2d: mov    rdi,r14
    0x266bc30: call   1fab5c0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)> const&)@plt>
    0x266bc35: mov    rdi,rbx
    0x266bc38: mov    rsi,r14
    0x266bc3b: call   1fb0290 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>)@plt>
    0x266bc40: mov    rdi,rsp
    0x266bc43: call   1ef71b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::~function()@plt>
    0x266bc48: mov    rax,QWORD PTR [rip+0x14b0a41]        # 3b1c690 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6ace0>
    0x266bc4f: add    rax,0x10
    0x266bc53: mov    QWORD PTR [rbx],rax
    0x266bc56: add    rsp,0x38
    0x266bc5a: pop    rbx
    0x266bc5b: pop    r14
    0x266bc5d: ret
    0x266bc5e: mov    rbx,rax
    0x266bc61: mov    rdi,rsp
    0x266bc64: call   1ef71b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::~function()@plt>
    0x266bc69: mov    rdi,rbx
    0x266bc6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266bc20);
}

// XP2 pending 0x2667ae0
Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667ae0: push   r14
    0x2667ae2: push   rbx
    0x2667ae3: sub    rsp,0x38
    0x2667ae7: mov    rbx,rdi
    0x2667aea: mov    r14,rsp
    0x2667aed: mov    rdi,r14
    0x2667af0: call   1e08430 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)> const&)@plt>
    0x2667af5: mov    rdi,rbx
    0x2667af8: mov    rsi,r14
    0x2667afb: call   1f46350 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>)@plt>
    0x2667b00: mov    rdi,rsp
    0x2667b03: call   1f65070 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x2667b08: mov    rax,QWORD PTR [rip+0x14aa809]        # 3b12318 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x66b88>
    0x2667b0f: add    rax,0x10
    0x2667b13: mov    QWORD PTR [rbx],rax
    0x2667b16: add    rsp,0x38
    0x2667b1a: pop    rbx
    0x2667b1b: pop    r14
    0x2667b1d: ret
    0x2667b1e: mov    rbx,rax
    0x2667b21: mov    rdi,rsp
    0x2667b24: call   1f65070 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x2667b29: mov    rdi,rbx
    0x2667b2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667ae0);
}

// XP2 pending 0x266b260
Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b260: push   r14
    0x266b262: push   rbx
    0x266b263: sub    rsp,0x38
    0x266b267: mov    rbx,rdi
    0x266b26a: mov    r14,rsp
    0x266b26d: mov    rdi,r14
    0x266b270: call   1e45300 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)> const&)@plt>
    0x266b275: mov    rdi,rbx
    0x266b278: mov    rsi,r14
    0x266b27b: call   1f019b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>)@plt>
    0x266b280: mov    rdi,rsp
    0x266b283: call   1e3dee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::~function()@plt>
    0x266b288: mov    rax,QWORD PTR [rip+0x14af651]        # 3b1a8e0 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x69d90>
    0x266b28f: add    rax,0x10
    0x266b293: mov    QWORD PTR [rbx],rax
    0x266b296: add    rsp,0x38
    0x266b29a: pop    rbx
    0x266b29b: pop    r14
    0x266b29d: ret
    0x266b29e: mov    rbx,rax
    0x266b2a1: mov    rdi,rsp
    0x266b2a4: call   1e3dee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::~function()@plt>
    0x266b2a9: mov    rdi,rbx
    0x266b2ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b260);
}

// XP2 pending 0x266b4c0
Signal<xp2::Type<"void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b4c0: push   r14
    0x266b4c2: push   rbx
    0x266b4c3: sub    rsp,0x38
    0x266b4c7: mov    rbx,rdi
    0x266b4ca: mov    r14,rsp
    0x266b4cd: mov    rdi,r14
    0x266b4d0: call   1e5b340 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)> const&)@plt>
    0x266b4d5: mov    rdi,rbx
    0x266b4d8: mov    rsi,r14
    0x266b4db: call   1f14e10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>)@plt>
    0x266b4e0: mov    rdi,rsp
    0x266b4e3: call   1faa860 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::~function()@plt>
    0x266b4e8: mov    rax,QWORD PTR [rip+0x14b47f1]        # 3b1fce0 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6edd0>
    0x266b4ef: add    rax,0x10
    0x266b4f3: mov    QWORD PTR [rbx],rax
    0x266b4f6: add    rsp,0x38
    0x266b4fa: pop    rbx
    0x266b4fb: pop    r14
    0x266b4fd: ret
    0x266b4fe: mov    rbx,rax
    0x266b501: mov    rdi,rsp
    0x266b504: call   1faa860 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::~function()@plt>
    0x266b509: mov    rdi,rbx
    0x266b50c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b4c0);
}

// XP2 pending 0x266af40
Signal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266af40: push   r14
    0x266af42: push   rbx
    0x266af43: sub    rsp,0x38
    0x266af47: mov    rbx,rdi
    0x266af4a: mov    r14,rsp
    0x266af4d: mov    rdi,r14
    0x266af50: call   1e04c20 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)> const&)@plt>
    0x266af55: mov    rdi,rbx
    0x266af58: mov    rsi,r14
    0x266af5b: call   1fb0e50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>)@plt>
    0x266af60: mov    rdi,rsp
    0x266af63: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x266af68: mov    rax,QWORD PTR [rip+0x14aa5e9]        # 3b15558 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x64e68>
    0x266af6f: add    rax,0x10
    0x266af73: mov    QWORD PTR [rbx],rax
    0x266af76: add    rsp,0x38
    0x266af7a: pop    rbx
    0x266af7b: pop    r14
    0x266af7d: ret
    0x266af7e: mov    rbx,rax
    0x266af81: mov    rdi,rsp
    0x266af84: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x266af89: mov    rdi,rbx
    0x266af8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266af40);
}

// XP2 pending 0x2668740
Signal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668740: push   r14
    0x2668742: push   rbx
    0x2668743: sub    rsp,0x38
    0x2668747: mov    rbx,rdi
    0x266874a: mov    r14,rsp
    0x266874d: mov    rdi,r14
    0x2668750: call   1e18710 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::Player::Instance&)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::Player::Instance&)> const&)@plt>
    0x2668755: mov    rdi,rbx
    0x2668758: mov    rsi,r14
    0x266875b: call   1e630a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::Player::Instance&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::Player::Instance&)>)@plt>
    0x2668760: mov    rdi,rsp
    0x2668763: call   1e2cb60 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::Player::Instance&)>::~function()@plt>
    0x2668768: mov    rax,QWORD PTR [rip+0x14b1da1]        # 3b1a510 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::Player::Instance&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6da20>
    0x266876f: add    rax,0x10
    0x2668773: mov    QWORD PTR [rbx],rax
    0x2668776: add    rsp,0x38
    0x266877a: pop    rbx
    0x266877b: pop    r14
    0x266877d: ret
    0x266877e: mov    rbx,rax
    0x2668781: mov    rdi,rsp
    0x2668784: call   1e2cb60 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::Player::Instance&)>::~function()@plt>
    0x2668789: mov    rdi,rbx
    0x266878c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668740);
}

// XP2 pending 0x266b340
Signal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b340: push   r14
    0x266b342: push   rbx
    0x266b343: sub    rsp,0x38
    0x266b347: mov    rbx,rdi
    0x266b34a: mov    r14,rsp
    0x266b34d: mov    rdi,r14
    0x266b350: call   1e373f0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)> const&)@plt>
    0x266b355: mov    rdi,rbx
    0x266b358: mov    rsi,r14
    0x266b35b: call   1fb5f30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>)@plt>
    0x266b360: mov    rdi,rsp
    0x266b363: call   1e85ac0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    0x266b368: mov    rax,QWORD PTR [rip+0x14ac801]        # 3b17b70 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x66ee0>
    0x266b36f: add    rax,0x10
    0x266b373: mov    QWORD PTR [rbx],rax
    0x266b376: add    rsp,0x38
    0x266b37a: pop    rbx
    0x266b37b: pop    r14
    0x266b37d: ret
    0x266b37e: mov    rbx,rax
    0x266b381: mov    rdi,rsp
    0x266b384: call   1e85ac0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    0x266b389: mov    rdi,rbx
    0x266b38c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b340);
}

// XP2 pending 0x266aec0
Signal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266aec0: push   r14
    0x266aec2: push   rbx
    0x266aec3: sub    rsp,0x38
    0x266aec7: mov    rbx,rdi
    0x266aeca: mov    r14,rsp
    0x266aecd: mov    rdi,r14
    0x266aed0: call   1f209c0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&)> const&)@plt>
    0x266aed5: mov    rdi,rbx
    0x266aed8: mov    rsi,r14
    0x266aedb: call   1f214b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&)>)@plt>
    0x266aee0: mov    rdi,rsp
    0x266aee3: call   1e920f0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&)>::~function()@plt>
    0x266aee8: mov    rax,QWORD PTR [rip+0x149b8c1]        # 3b067b0 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x56160>
    0x266aeef: add    rax,0x10
    0x266aef3: mov    QWORD PTR [rbx],rax
    0x266aef6: add    rsp,0x38
    0x266aefa: pop    rbx
    0x266aefb: pop    r14
    0x266aefd: ret
    0x266aefe: mov    rbx,rax
    0x266af01: mov    rdi,rsp
    0x266af04: call   1e920f0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&)>::~function()@plt>
    0x266af09: mov    rdi,rbx
    0x266af0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266aec0);
}

// XP2 pending 0x262a540
Signal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x262a540: push   r14
    0x262a542: push   rbx
    0x262a543: sub    rsp,0x38
    0x262a547: mov    rbx,rdi
    0x262a54a: mov    r14,rsp
    0x262a54d: mov    rdi,r14
    0x262a550: call   1f58ba0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)> const&)@plt>
    0x262a555: mov    rdi,rbx
    0x262a558: mov    rsi,r14
    0x262a55b: call   1e458d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>)@plt>
    0x262a560: mov    rdi,rsp
    0x262a563: call   1eb4890 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::~function()@plt>
    0x262a568: mov    rax,QWORD PTR [rip+0x14f6541]        # 3b20ab0 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x78b48>
    0x262a56f: add    rax,0x10
    0x262a573: mov    QWORD PTR [rbx],rax
    0x262a576: add    rsp,0x38
    0x262a57a: pop    rbx
    0x262a57b: pop    r14
    0x262a57d: ret
    0x262a57e: mov    rbx,rax
    0x262a581: mov    rdi,rsp
    0x262a584: call   1eb4890 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::~function()@plt>
    0x262a589: mov    rdi,rbx
    0x262a58c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x262a540);
}

// XP2 pending 0x266b580
Signal<xp2::Type<"void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b580: push   r14
    0x266b582: push   rbx
    0x266b583: sub    rsp,0x38
    0x266b587: mov    rbx,rdi
    0x266b58a: mov    r14,rsp
    0x266b58d: mov    rdi,r14
    0x266b590: call   1f619d0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)> const&)@plt>
    0x266b595: mov    rdi,rbx
    0x266b598: mov    rsi,r14
    0x266b59b: call   1e1e130 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>)@plt>
    0x266b5a0: mov    rdi,rsp
    0x266b5a3: call   1e465c0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::~function()@plt>
    0x266b5a8: mov    rax,QWORD PTR [rip+0x14aa289]        # 3b15838 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x647e8>
    0x266b5af: add    rax,0x10
    0x266b5b3: mov    QWORD PTR [rbx],rax
    0x266b5b6: add    rsp,0x38
    0x266b5ba: pop    rbx
    0x266b5bb: pop    r14
    0x266b5bd: ret
    0x266b5be: mov    rbx,rax
    0x266b5c1: mov    rdi,rsp
    0x266b5c4: call   1e465c0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::~function()@plt>
    0x266b5c9: mov    rdi,rbx
    0x266b5cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b580);
}

// XP2 pending 0x266afa0
Signal<xp2::Type<"void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266afa0: push   r14
    0x266afa2: push   rbx
    0x266afa3: sub    rsp,0x38
    0x266afa7: mov    rbx,rdi
    0x266afaa: mov    r14,rsp
    0x266afad: mov    rdi,r14
    0x266afb0: call   1f03950 <std::__1::function<void (GameCore::Unit::Instance*, int)>::function(std::__1::function<void (GameCore::Unit::Instance*, int)> const&)@plt>
    0x266afb5: mov    rdi,rbx
    0x266afb8: mov    rsi,r14
    0x266afbb: call   1f8f7e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, int)>)@plt>
    0x266afc0: mov    rdi,rsp
    0x266afc3: call   1f6af20 <std::__1::function<void (GameCore::Unit::Instance*, int)>::~function()@plt>
    0x266afc8: mov    rax,QWORD PTR [rip+0x14a2291]        # 3b0d260 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5cad0>
    0x266afcf: add    rax,0x10
    0x266afd3: mov    QWORD PTR [rbx],rax
    0x266afd6: add    rsp,0x38
    0x266afda: pop    rbx
    0x266afdb: pop    r14
    0x266afdd: ret
    0x266afde: mov    rbx,rax
    0x266afe1: mov    rdi,rsp
    0x266afe4: call   1f6af20 <std::__1::function<void (GameCore::Unit::Instance*, int)>::~function()@plt>
    0x266afe9: mov    rdi,rbx
    0x266afec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266afa0);
}

// XP2 pending 0x266b460
Signal<xp2::Type<"void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b460: push   r14
    0x266b462: push   rbx
    0x266b463: sub    rsp,0x38
    0x266b467: mov    rbx,rdi
    0x266b46a: mov    r14,rsp
    0x266b46d: mov    rdi,r14
    0x266b470: call   1f87ea0 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::function(std::__1::function<void (GameCore::Unit::Instance*, unsigned int)> const&)@plt>
    0x266b475: mov    rdi,rbx
    0x266b478: mov    rsi,r14
    0x266b47b: call   1f9bfd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>)@plt>
    0x266b480: mov    rdi,rsp
    0x266b483: call   1fa8710 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::~function()@plt>
    0x266b488: mov    rax,QWORD PTR [rip+0x14a6c29]        # 3b120b8 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x61248>
    0x266b48f: add    rax,0x10
    0x266b493: mov    QWORD PTR [rbx],rax
    0x266b496: add    rsp,0x38
    0x266b49a: pop    rbx
    0x266b49b: pop    r14
    0x266b49d: ret
    0x266b49e: mov    rbx,rax
    0x266b4a1: mov    rdi,rsp
    0x266b4a4: call   1fa8710 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::~function()@plt>
    0x266b4a9: mov    rdi,rbx
    0x266b4ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b460);
}

// XP2 pending 0x266bac0
Signal<xp2::Type<"void (bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266bac0: push   r14
    0x266bac2: push   rbx
    0x266bac3: sub    rsp,0x38
    0x266bac7: mov    rbx,rdi
    0x266baca: mov    r14,rsp
    0x266bacd: mov    rdi,r14
    0x266bad0: call   1ed48b0 <std::__1::function<void (bool)>::function(std::__1::function<void (bool)> const&)@plt>
    0x266bad5: mov    rdi,rbx
    0x266bad8: mov    rsi,r14
    0x266badb: call   1ea5180 <GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (bool)>)@plt>
    0x266bae0: mov    rdi,rsp
    0x266bae3: call   1f7efb0 <std::__1::function<void (bool)>::~function()@plt>
    0x266bae8: mov    rax,QWORD PTR [rip+0x14b5fd9]        # 3b21ac8 <vtable for GameCore::Message::Signal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x702f8>
    0x266baef: add    rax,0x10
    0x266baf3: mov    QWORD PTR [rbx],rax
    0x266baf6: add    rsp,0x38
    0x266bafa: pop    rbx
    0x266bafb: pop    r14
    0x266bafd: ret
    0x266bafe: mov    rbx,rax
    0x266bb01: mov    rdi,rsp
    0x266bb04: call   1f7efb0 <std::__1::function<void (bool)>::~function()@plt>
    0x266bb09: mov    rdi,rbx
    0x266bb0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266bac0);
}

// XP2 pending 0x266bb40
Signal<xp2::Type<"void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266bb40: push   r14
    0x266bb42: push   rbx
    0x266bb43: sub    rsp,0x38
    0x266bb47: mov    rbx,rdi
    0x266bb4a: mov    r14,rsp
    0x266bb4d: mov    rdi,r14
    0x266bb50: call   1fac090 <std::__1::function<void (GameCore::City::Instance const&)>::function(std::__1::function<void (GameCore::City::Instance const&)> const&)@plt>
    0x266bb55: mov    rdi,rbx
    0x266bb58: mov    rsi,r14
    0x266bb5b: call   1f75fd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance const&)>)@plt>
    0x266bb60: mov    rdi,rsp
    0x266bb63: call   1eea320 <std::__1::function<void (GameCore::City::Instance const&)>::~function()@plt>
    0x266bb68: mov    rax,QWORD PTR [rip+0x14b3959]        # 3b1f4c8 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6dc58>
    0x266bb6f: add    rax,0x10
    0x266bb73: mov    QWORD PTR [rbx],rax
    0x266bb76: add    rsp,0x38
    0x266bb7a: pop    rbx
    0x266bb7b: pop    r14
    0x266bb7d: ret
    0x266bb7e: mov    rbx,rax
    0x266bb81: mov    rdi,rsp
    0x266bb84: call   1eea320 <std::__1::function<void (GameCore::City::Instance const&)>::~function()@plt>
    0x266bb89: mov    rdi,rbx
    0x266bb8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266bb40);
}

// XP2 pending 0x266ae40
Signal<xp2::Type<"void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266ae40: push   r14
    0x266ae42: push   rbx
    0x266ae43: sub    rsp,0x38
    0x266ae47: mov    rbx,rdi
    0x266ae4a: mov    r14,rsp
    0x266ae4d: mov    rdi,r14
    0x266ae50: call   1eb9b50 <std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>::function(std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)> const&)@plt>
    0x266ae55: mov    rdi,rbx
    0x266ae58: mov    rsi,r14
    0x266ae5b: call   1e472a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>)@plt>
    0x266ae60: mov    rdi,rsp
    0x266ae63: call   1f13550 <std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>::~function()@plt>
    0x266ae68: mov    rax,QWORD PTR [rip+0x14a5689]        # 3b104f8 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5ff48>
    0x266ae6f: add    rax,0x10
    0x266ae73: mov    QWORD PTR [rbx],rax
    0x266ae76: add    rsp,0x38
    0x266ae7a: pop    rbx
    0x266ae7b: pop    r14
    0x266ae7d: ret
    0x266ae7e: mov    rbx,rax
    0x266ae81: mov    rdi,rsp
    0x266ae84: call   1f13550 <std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>::~function()@plt>
    0x266ae89: mov    rdi,rbx
    0x266ae8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266ae40);
}

// XP2 pending 0x2668480
Signal<xp2::Type<"void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668480: push   r14
    0x2668482: push   rbx
    0x2668483: sub    rsp,0x38
    0x2668487: mov    rbx,rdi
    0x266848a: mov    r14,rsp
    0x266848d: mov    rdi,r14
    0x2668490: call   1e0b320 <std::__1::function<void (GameCore::City::Instance const*)>::function(std::__1::function<void (GameCore::City::Instance const*)> const&)@plt>
    0x2668495: mov    rdi,rbx
    0x2668498: mov    rsi,r14
    0x266849b: call   1e842f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance const*)>)@plt>
    0x26684a0: mov    rdi,rsp
    0x26684a3: call   1ec1060 <std::__1::function<void (GameCore::City::Instance const*)>::~function()@plt>
    0x26684a8: mov    rax,QWORD PTR [rip+0x14b4369]        # 3b1c818 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x70188>
    0x26684af: add    rax,0x10
    0x26684b3: mov    QWORD PTR [rbx],rax
    0x26684b6: add    rsp,0x38
    0x26684ba: pop    rbx
    0x26684bb: pop    r14
    0x26684bd: ret
    0x26684be: mov    rbx,rax
    0x26684c1: mov    rdi,rsp
    0x26684c4: call   1ec1060 <std::__1::function<void (GameCore::City::Instance const*)>::~function()@plt>
    0x26684c9: mov    rdi,rbx
    0x26684cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668480);
}

// XP2 pending 0x2668000
Signal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668000: push   r14
    0x2668002: push   rbx
    0x2668003: sub    rsp,0x38
    0x2668007: mov    rbx,rdi
    0x266800a: mov    r14,rsp
    0x266800d: mov    rdi,r14
    0x2668010: call   1f12cb0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::function(std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)> const&)@plt>
    0x2668015: mov    rdi,rbx
    0x2668018: mov    rsi,r14
    0x266801b: call   1e2c740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>)@plt>
    0x2668020: mov    rdi,rsp
    0x2668023: call   1ef11c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::~function()@plt>
    0x2668028: mov    rax,QWORD PTR [rip+0x14af479]        # 3b174a8 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6b4f8>
    0x266802f: add    rax,0x10
    0x2668033: mov    QWORD PTR [rbx],rax
    0x2668036: add    rsp,0x38
    0x266803a: pop    rbx
    0x266803b: pop    r14
    0x266803d: ret
    0x266803e: mov    rbx,rax
    0x2668041: mov    rdi,rsp
    0x2668044: call   1ef11c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::~function()@plt>
    0x2668049: mov    rdi,rbx
    0x266804c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668000);
}

// XP2 pending 0x2668420
Signal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668420: push   r14
    0x2668422: push   rbx
    0x2668423: sub    rsp,0x38
    0x2668427: mov    rbx,rdi
    0x266842a: mov    r14,rsp
    0x266842d: mov    rdi,r14
    0x2668430: call   1e1d2c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::function(std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)> const&)@plt>
    0x2668435: mov    rdi,rbx
    0x2668438: mov    rsi,r14
    0x266843b: call   1f3e360 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>)@plt>
    0x2668440: mov    rdi,rsp
    0x2668443: call   1ec8ab0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::~function()@plt>
    0x2668448: mov    rax,QWORD PTR [rip+0x14b5f39]        # 3b1e388 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x71d98>
    0x266844f: add    rax,0x10
    0x2668453: mov    QWORD PTR [rbx],rax
    0x2668456: add    rsp,0x38
    0x266845a: pop    rbx
    0x266845b: pop    r14
    0x266845d: ret
    0x266845e: mov    rbx,rax
    0x2668461: mov    rdi,rsp
    0x2668464: call   1ec8ab0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::~function()@plt>
    0x2668469: mov    rdi,rbx
    0x266846c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668420);
}

// XP2 pending 0x266a700
Signal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a700: push   r14
    0x266a702: push   rbx
    0x266a703: sub    rsp,0x38
    0x266a707: mov    rbx,rdi
    0x266a70a: mov    r14,rsp
    0x266a70d: mov    rdi,r14
    0x266a710: call   1f8a040 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ProjectTypes)>::function(std::__1::function<void (GameCore::City::Instance const*, GameCore::ProjectTypes)> const&)@plt>
    0x266a715: mov    rdi,rbx
    0x266a718: mov    rsi,r14
    0x266a71b: call   1f95000 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance const*, GameCore::ProjectTypes)>)@plt>
    0x266a720: mov    rdi,rsp
    0x266a723: call   1e88ac0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ProjectTypes)>::~function()@plt>
    0x266a728: mov    rax,QWORD PTR [rip+0x14b4c09]        # 3b1f338 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance const*, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6f828>
    0x266a72f: add    rax,0x10
    0x266a733: mov    QWORD PTR [rbx],rax
    0x266a736: add    rsp,0x38
    0x266a73a: pop    rbx
    0x266a73b: pop    r14
    0x266a73d: ret
    0x266a73e: mov    rbx,rax
    0x266a741: mov    rdi,rsp
    0x266a744: call   1e88ac0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ProjectTypes)>::~function()@plt>
    0x266a749: mov    rdi,rbx
    0x266a74c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a700);
}

// XP2 pending 0x2668600
Signal<xp2::Type<"void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668600: push   r14
    0x2668602: push   rbx
    0x2668603: sub    rsp,0x38
    0x2668607: mov    rbx,rdi
    0x266860a: mov    r14,rsp
    0x266860d: mov    rdi,r14
    0x2668610: call   1eb8e70 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>::function(std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)> const&)@plt>
    0x2668615: mov    rdi,rbx
    0x2668618: mov    rsi,r14
    0x266861b: call   1e99f00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>)@plt>
    0x2668620: mov    rdi,rsp
    0x2668623: call   1f67e80 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>::~function()@plt>
    0x2668628: mov    rax,QWORD PTR [rip+0x14a19b1]        # 3b09fe0 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance const*, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5d6d0>
    0x266862f: add    rax,0x10
    0x2668633: mov    QWORD PTR [rbx],rax
    0x2668636: add    rsp,0x38
    0x266863a: pop    rbx
    0x266863b: pop    r14
    0x266863d: ret
    0x266863e: mov    rbx,rax
    0x2668641: mov    rdi,rsp
    0x2668644: call   1f67e80 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>::~function()@plt>
    0x2668649: mov    rdi,rbx
    0x266864c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668600);
}

// XP2 pending 0x26685a0
Signal<xp2::Type<"void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26685a0: push   r14
    0x26685a2: push   rbx
    0x26685a3: sub    rsp,0x38
    0x26685a7: mov    rbx,rdi
    0x26685aa: mov    r14,rsp
    0x26685ad: mov    rdi,r14
    0x26685b0: call   1edfaa0 <std::__1::function<void (GameCore::City::Instance const*, bool)>::function(std::__1::function<void (GameCore::City::Instance const*, bool)> const&)@plt>
    0x26685b5: mov    rdi,rbx
    0x26685b8: mov    rsi,r14
    0x26685bb: call   1e3dbe0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance const*, bool)>)@plt>
    0x26685c0: mov    rdi,rsp
    0x26685c3: call   1f94120 <std::__1::function<void (GameCore::City::Instance const*, bool)>::~function()@plt>
    0x26685c8: mov    rax,QWORD PTR [rip+0x14b0911]        # 3b18ee0 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance const*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6c670>
    0x26685cf: add    rax,0x10
    0x26685d3: mov    QWORD PTR [rbx],rax
    0x26685d6: add    rsp,0x38
    0x26685da: pop    rbx
    0x26685db: pop    r14
    0x26685dd: ret
    0x26685de: mov    rbx,rax
    0x26685e1: mov    rdi,rsp
    0x26685e4: call   1f94120 <std::__1::function<void (GameCore::City::Instance const*, bool)>::~function()@plt>
    0x26685e9: mov    rdi,rbx
    0x26685ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26685a0);
}

// XP2 pending 0x2668360
Signal<xp2::Type<"void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668360: push   r14
    0x2668362: push   rbx
    0x2668363: sub    rsp,0x38
    0x2668367: mov    rbx,rdi
    0x266836a: mov    r14,rsp
    0x266836d: mov    rdi,r14
    0x2668370: call   1fa58b0 <std::__1::function<void (GameCore::City::Instance const*, int)>::function(std::__1::function<void (GameCore::City::Instance const*, int)> const&)@plt>
    0x2668375: mov    rdi,rbx
    0x2668378: mov    rsi,r14
    0x266837b: call   1e1a410 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance const*, int)>)@plt>
    0x2668380: mov    rdi,rsp
    0x2668383: call   1e281f0 <std::__1::function<void (GameCore::City::Instance const*, int)>::~function()@plt>
    0x2668388: mov    rax,QWORD PTR [rip+0x14a4de9]        # 3b0d178 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x60cc8>
    0x266838f: add    rax,0x10
    0x2668393: mov    QWORD PTR [rbx],rax
    0x2668396: add    rsp,0x38
    0x266839a: pop    rbx
    0x266839b: pop    r14
    0x266839d: ret
    0x266839e: mov    rbx,rax
    0x26683a1: mov    rdi,rsp
    0x26683a4: call   1e281f0 <std::__1::function<void (GameCore::City::Instance const*, int)>::~function()@plt>
    0x26683a9: mov    rdi,rbx
    0x26683ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668360);
}

// XP2 pending 0x266bbc0
Signal<xp2::Type<"void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266bbc0: push   r14
    0x266bbc2: push   rbx
    0x266bbc3: sub    rsp,0x38
    0x266bbc7: mov    rbx,rdi
    0x266bbca: mov    r14,rsp
    0x266bbcd: mov    rdi,r14
    0x266bbd0: call   1ec9e40 <std::__1::function<void (GameCore::City::Instance const*, unsigned int, int)>::function(std::__1::function<void (GameCore::City::Instance const*, unsigned int, int)> const&)@plt>
    0x266bbd5: mov    rdi,rbx
    0x266bbd8: mov    rsi,r14
    0x266bbdb: call   1e8a6c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::City::Instance const*, unsigned int, int)>)@plt>
    0x266bbe0: mov    rdi,rsp
    0x266bbe3: call   1f2acc0 <std::__1::function<void (GameCore::City::Instance const*, unsigned int, int)>::~function()@plt>
    0x266bbe8: mov    rax,QWORD PTR [rip+0x14ab099]        # 3b16c88 <vtable for GameCore::Message::Signal<void (GameCore::City::Instance const*, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x65378>
    0x266bbef: add    rax,0x10
    0x266bbf3: mov    QWORD PTR [rbx],rax
    0x266bbf6: add    rsp,0x38
    0x266bbfa: pop    rbx
    0x266bbfb: pop    r14
    0x266bbfd: ret
    0x266bbfe: mov    rbx,rax
    0x266bc01: mov    rdi,rsp
    0x266bc04: call   1f2acc0 <std::__1::function<void (GameCore::City::Instance const*, unsigned int, int)>::~function()@plt>
    0x266bc09: mov    rdi,rbx
    0x266bc0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266bbc0);
}

// XP2 pending 0x26686e0
Signal<xp2::Type<"void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26686e0: push   r14
    0x26686e2: push   rbx
    0x26686e3: sub    rsp,0x38
    0x26686e7: mov    rbx,rdi
    0x26686ea: mov    r14,rsp
    0x26686ed: mov    rdi,r14
    0x26686f0: call   1eb3280 <std::__1::function<void (GameCore::Combat::Results const&)>::function(std::__1::function<void (GameCore::Combat::Results const&)> const&)@plt>
    0x26686f5: mov    rdi,rbx
    0x26686f8: mov    rsi,r14
    0x26686fb: call   1f16350 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Combat::Results const&)>)@plt>
    0x2668700: mov    rdi,rsp
    0x2668703: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x2668708: mov    rax,QWORD PTR [rip+0x14b41e1]        # 3b1c8f0 <vtable for GameCore::Message::Signal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6fea0>
    0x266870f: add    rax,0x10
    0x2668713: mov    QWORD PTR [rbx],rax
    0x2668716: add    rsp,0x38
    0x266871a: pop    rbx
    0x266871b: pop    r14
    0x266871d: ret
    0x266871e: mov    rbx,rax
    0x2668721: mov    rdi,rsp
    0x2668724: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x2668729: mov    rdi,rbx
    0x266872c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26686e0);
}

// XP2 pending 0x266b8a0
Signal<xp2::Type<"void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b8a0: push   r14
    0x266b8a2: push   rbx
    0x266b8a3: sub    rsp,0x38
    0x266b8a7: mov    rbx,rdi
    0x266b8aa: mov    r14,rsp
    0x266b8ad: mov    rdi,r14
    0x266b8b0: call   1edc350 <std::__1::function<void (GameCore::Governor::Instance const*)>::function(std::__1::function<void (GameCore::Governor::Instance const*)> const&)@plt>
    0x266b8b5: mov    rdi,rbx
    0x266b8b8: mov    rsi,r14
    0x266b8bb: call   1e86150 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Governor::Instance const*)>)@plt>
    0x266b8c0: mov    rdi,rsp
    0x266b8c3: call   1f9d8e0 <std::__1::function<void (GameCore::Governor::Instance const*)>::~function()@plt>
    0x266b8c8: mov    rax,QWORD PTR [rip+0x14b3e61]        # 3b1f730 <vtable for GameCore::Message::Signal<void (GameCore::Governor::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6e280>
    0x266b8cf: add    rax,0x10
    0x266b8d3: mov    QWORD PTR [rbx],rax
    0x266b8d6: add    rsp,0x38
    0x266b8da: pop    rbx
    0x266b8db: pop    r14
    0x266b8dd: ret
    0x266b8de: mov    rbx,rax
    0x266b8e1: mov    rdi,rsp
    0x266b8e4: call   1f9d8e0 <std::__1::function<void (GameCore::Governor::Instance const*)>::~function()@plt>
    0x266b8e9: mov    rdi,rbx
    0x266b8ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b8a0);
}

// XP2 pending 0x266b840
Signal<xp2::Type<"void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b840: push   r14
    0x266b842: push   rbx
    0x266b843: sub    rsp,0x38
    0x266b847: mov    rbx,rdi
    0x266b84a: mov    r14,rsp
    0x266b84d: mov    rdi,r14
    0x266b850: call   1fa0fb0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::function(std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)> const&)@plt>
    0x266b855: mov    rdi,rbx
    0x266b858: mov    rsi,r14
    0x266b85b: call   1e37680 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>)@plt>
    0x266b860: mov    rdi,rsp
    0x266b863: call   1f81cd0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::~function()@plt>
    0x266b868: mov    rax,QWORD PTR [rip+0x14a7c59]        # 3b134c8 <vtable for GameCore::Message::Signal<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x620b8>
    0x266b86f: add    rax,0x10
    0x266b873: mov    QWORD PTR [rbx],rax
    0x266b876: add    rsp,0x38
    0x266b87a: pop    rbx
    0x266b87b: pop    r14
    0x266b87d: ret
    0x266b87e: mov    rbx,rax
    0x266b881: mov    rdi,rsp
    0x266b884: call   1f81cd0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::~function()@plt>
    0x266b889: mov    rdi,rbx
    0x266b88c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b840);
}

// XP2 pending 0x266b7e0
Signal<xp2::Type<"void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b7e0: push   r14
    0x266b7e2: push   rbx
    0x266b7e3: sub    rsp,0x38
    0x266b7e7: mov    rbx,rdi
    0x266b7ea: mov    r14,rsp
    0x266b7ed: mov    rdi,r14
    0x266b7f0: call   1f285c0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::City::Instance const*)>::function(std::__1::function<void (GameCore::Governor::Instance const*, GameCore::City::Instance const*)> const&)@plt>
    0x266b7f5: mov    rdi,rbx
    0x266b7f8: mov    rsi,r14
    0x266b7fb: call   1ea7720 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Governor::Instance const*, GameCore::City::Instance const*)>)@plt>
    0x266b800: mov    rdi,rsp
    0x266b803: call   1eb1d20 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::City::Instance const*)>::~function()@plt>
    0x266b808: mov    rax,QWORD PTR [rip+0x14b44f9]        # 3b1fd08 <vtable for GameCore::Message::Signal<void (GameCore::Governor::Instance const*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6e998>
    0x266b80f: add    rax,0x10
    0x266b813: mov    QWORD PTR [rbx],rax
    0x266b816: add    rsp,0x38
    0x266b81a: pop    rbx
    0x266b81b: pop    r14
    0x266b81d: ret
    0x266b81e: mov    rbx,rax
    0x266b821: mov    rdi,rsp
    0x266b824: call   1eb1d20 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::City::Instance const*)>::~function()@plt>
    0x266b829: mov    rdi,rbx
    0x266b82c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b7e0);
}

// XP2 pending 0x266b100
Signal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b100: push   r14
    0x266b102: push   rbx
    0x266b103: sub    rsp,0x38
    0x266b107: mov    rbx,rdi
    0x266b10a: mov    r14,rsp
    0x266b10d: mov    rdi,r14
    0x266b110: call   1e9f420 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)>::function(std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)> const&)@plt>
    0x266b115: mov    rdi,rbx
    0x266b118: mov    rsi,r14
    0x266b11b: call   1f04870 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)>)@plt>
    0x266b120: mov    rdi,rsp
    0x266b123: call   1e74170 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x266b128: mov    rax,QWORD PTR [rip+0x14a3619]        # 3b0e748 <vtable for GameCore::Message::Signal<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5ddd8>
    0x266b12f: add    rax,0x10
    0x266b133: mov    QWORD PTR [rbx],rax
    0x266b136: add    rsp,0x38
    0x266b13a: pop    rbx
    0x266b13b: pop    r14
    0x266b13d: ret
    0x266b13e: mov    rbx,rax
    0x266b141: mov    rdi,rsp
    0x266b144: call   1e74170 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x266b149: mov    rdi,rbx
    0x266b14c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b100);
}

// XP2 pending 0x266a2e0
Signal<xp2::Type<"void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a2e0: push   r14
    0x266a2e2: push   rbx
    0x266a2e3: sub    rsp,0x38
    0x266a2e7: mov    rbx,rdi
    0x266a2ea: mov    r14,rsp
    0x266a2ed: mov    rdi,r14
    0x266a2f0: call   1ea54c0 <std::__1::function<void (GameCore::Map::Plot::Instance const*, int)>::function(std::__1::function<void (GameCore::Map::Plot::Instance const*, int)> const&)@plt>
    0x266a2f5: mov    rdi,rbx
    0x266a2f8: mov    rsi,r14
    0x266a2fb: call   1f24200 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Map::Plot::Instance const*, int)>)@plt>
    0x266a300: mov    rdi,rsp
    0x266a303: call   1e60730 <std::__1::function<void (GameCore::Map::Plot::Instance const*, int)>::~function()@plt>
    0x266a308: mov    rax,QWORD PTR [rip+0x14b42e9]        # 3b1e5f8 <vtable for GameCore::Message::Signal<void (GameCore::Map::Plot::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6f128>
    0x266a30f: add    rax,0x10
    0x266a313: mov    QWORD PTR [rbx],rax
    0x266a316: add    rsp,0x38
    0x266a31a: pop    rbx
    0x266a31b: pop    r14
    0x266a31d: ret
    0x266a31e: mov    rbx,rax
    0x266a321: mov    rdi,rsp
    0x266a324: call   1e60730 <std::__1::function<void (GameCore::Map::Plot::Instance const*, int)>::~function()@plt>
    0x266a329: mov    rdi,rbx
    0x266a32c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a2e0);
}

// XP2 pending 0x266a3a0
Signal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a3a0: push   r14
    0x266a3a2: push   rbx
    0x266a3a3: sub    rsp,0x38
    0x266a3a7: mov    rbx,rdi
    0x266a3aa: mov    r14,rsp
    0x266a3ad: mov    rdi,r14
    0x266a3b0: call   1e64b70 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>::function(std::__1::function<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)> const&)@plt>
    0x266a3b5: mov    rdi,rbx
    0x266a3b8: mov    rsi,r14
    0x266a3bb: call   1e2ad40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>)@plt>
    0x266a3c0: mov    rdi,rsp
    0x266a3c3: call   1f82680 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>::~function()@plt>
    0x266a3c8: mov    rax,QWORD PTR [rip+0x149c321]        # 3b066f0 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x570e0>
    0x266a3cf: add    rax,0x10
    0x266a3d3: mov    QWORD PTR [rbx],rax
    0x266a3d6: add    rsp,0x38
    0x266a3da: pop    rbx
    0x266a3db: pop    r14
    0x266a3dd: ret
    0x266a3de: mov    rbx,rax
    0x266a3e1: mov    rdi,rsp
    0x266a3e4: call   1f82680 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>::~function()@plt>
    0x266a3e9: mov    rdi,rbx
    0x266a3ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a3a0);
}

// XP2 pending 0x266a1a0
Signal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a1a0: push   r14
    0x266a1a2: push   rbx
    0x266a1a3: sub    rsp,0x38
    0x266a1a7: mov    rbx,rdi
    0x266a1aa: mov    r14,rsp
    0x266a1ad: mov    rdi,r14
    0x266a1b0: call   1f6c060 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::PlayerTypes)>::function(std::__1::function<void (GameCore::Player::Instance const&, GameCore::PlayerTypes)> const&)@plt>
    0x266a1b5: mov    rdi,rbx
    0x266a1b8: mov    rsi,r14
    0x266a1bb: call   1e99450 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const&, GameCore::PlayerTypes)>)@plt>
    0x266a1c0: mov    rdi,rsp
    0x266a1c3: call   1e9df80 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::PlayerTypes)>::~function()@plt>
    0x266a1c8: mov    rax,QWORD PTR [rip+0x14b27b9]        # 3b1c988 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const&, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6d698>
    0x266a1cf: add    rax,0x10
    0x266a1d3: mov    QWORD PTR [rbx],rax
    0x266a1d6: add    rsp,0x38
    0x266a1da: pop    rbx
    0x266a1db: pop    r14
    0x266a1dd: ret
    0x266a1de: mov    rbx,rax
    0x266a1e1: mov    rdi,rsp
    0x266a1e4: call   1e9df80 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::PlayerTypes)>::~function()@plt>
    0x266a1e9: mov    rdi,rbx
    0x266a1ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a1a0);
}

// XP2 pending 0x266a200
Signal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a200: push   r14
    0x266a202: push   rbx
    0x266a203: sub    rsp,0x38
    0x266a207: mov    rbx,rdi
    0x266a20a: mov    r14,rsp
    0x266a20d: mov    rdi,r14
    0x266a210: call   1e87730 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*)>::function(std::__1::function<void (GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*)> const&)@plt>
    0x266a215: mov    rdi,rbx
    0x266a218: mov    rsi,r14
    0x266a21b: call   1fb2c70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*)>)@plt>
    0x266a220: mov    rdi,rsp
    0x266a223: call   1e8ff60 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*)>::~function()@plt>
    0x266a228: mov    rax,QWORD PTR [rip+0x14b2e71]        # 3b1d0a0 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6dd10>
    0x266a22f: add    rax,0x10
    0x266a233: mov    QWORD PTR [rbx],rax
    0x266a236: add    rsp,0x38
    0x266a23a: pop    rbx
    0x266a23b: pop    r14
    0x266a23d: ret
    0x266a23e: mov    rbx,rax
    0x266a241: mov    rdi,rsp
    0x266a244: call   1e8ff60 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*)>::~function()@plt>
    0x266a249: mov    rdi,rbx
    0x266a24c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a200);
}

// XP2 pending 0x2669020
Signal<xp2::Type<"void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669020: push   r14
    0x2669022: push   rbx
    0x2669023: sub    rsp,0x38
    0x2669027: mov    rbx,rdi
    0x266902a: mov    r14,rsp
    0x266902d: mov    rdi,r14
    0x2669030: call   1f4af50 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::ResourceTypes, int)>::function(std::__1::function<void (GameCore::Player::Instance const&, GameCore::ResourceTypes, int)> const&)@plt>
    0x2669035: mov    rdi,rbx
    0x2669038: mov    rsi,r14
    0x266903b: call   1f4edc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const&, GameCore::ResourceTypes, int)>)@plt>
    0x2669040: mov    rdi,rsp
    0x2669043: call   1e3ae00 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::ResourceTypes, int)>::~function()@plt>
    0x2669048: mov    rax,QWORD PTR [rip+0x149fef9]        # 3b08f48 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const&, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5b698>
    0x266904f: add    rax,0x10
    0x2669053: mov    QWORD PTR [rbx],rax
    0x2669056: add    rsp,0x38
    0x266905a: pop    rbx
    0x266905b: pop    r14
    0x266905d: ret
    0x266905e: mov    rbx,rax
    0x2669061: mov    rdi,rsp
    0x2669064: call   1e3ae00 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::ResourceTypes, int)>::~function()@plt>
    0x2669069: mov    rdi,rbx
    0x266906c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669020);
}

// XP2 pending 0x266a280
Signal<xp2::Type<"void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a280: push   r14
    0x266a282: push   rbx
    0x266a283: sub    rsp,0x38
    0x266a287: mov    rbx,rdi
    0x266a28a: mov    r14,rsp
    0x266a28d: mov    rdi,r14
    0x266a290: call   1e549b0 <std::__1::function<void (GameCore::Player::Instance const&, int, bool)>::function(std::__1::function<void (GameCore::Player::Instance const&, int, bool)> const&)@plt>
    0x266a295: mov    rdi,rbx
    0x266a298: mov    rsi,r14
    0x266a29b: call   1e0c070 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const&, int, bool)>)@plt>
    0x266a2a0: mov    rdi,rsp
    0x266a2a3: call   1e04e50 <std::__1::function<void (GameCore::Player::Instance const&, int, bool)>::~function()@plt>
    0x266a2a8: mov    rax,QWORD PTR [rip+0x14a7381]        # 3b11630 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const&, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0x62200>
    0x266a2af: add    rax,0x10
    0x266a2b3: mov    QWORD PTR [rbx],rax
    0x266a2b6: add    rsp,0x38
    0x266a2ba: pop    rbx
    0x266a2bb: pop    r14
    0x266a2bd: ret
    0x266a2be: mov    rbx,rax
    0x266a2c1: mov    rdi,rsp
    0x266a2c4: call   1e04e50 <std::__1::function<void (GameCore::Player::Instance const&, int, bool)>::~function()@plt>
    0x266a2c9: mov    rdi,rbx
    0x266a2cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a280);
}

// XP2 pending 0x26693c0
Signal<xp2::Type<"void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26693c0: push   r14
    0x26693c2: push   rbx
    0x26693c3: sub    rsp,0x38
    0x26693c7: mov    rbx,rdi
    0x26693ca: mov    r14,rsp
    0x26693cd: mov    rdi,r14
    0x26693d0: call   1f18500 <std::__1::function<void (GameCore::Player::Instance const*)>::function(std::__1::function<void (GameCore::Player::Instance const*)> const&)@plt>
    0x26693d5: mov    rdi,rbx
    0x26693d8: mov    rsi,r14
    0x26693db: call   1f5c140 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*)>)@plt>
    0x26693e0: mov    rdi,rsp
    0x26693e3: call   1e43e30 <std::__1::function<void (GameCore::Player::Instance const*)>::~function()@plt>
    0x26693e8: mov    rax,QWORD PTR [rip+0x149f9a1]        # 3b08d90 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5af40>
    0x26693ef: add    rax,0x10
    0x26693f3: mov    QWORD PTR [rbx],rax
    0x26693f6: add    rsp,0x38
    0x26693fa: pop    rbx
    0x26693fb: pop    r14
    0x26693fd: ret
    0x26693fe: mov    rbx,rax
    0x2669401: mov    rdi,rsp
    0x2669404: call   1e43e30 <std::__1::function<void (GameCore::Player::Instance const*)>::~function()@plt>
    0x2669409: mov    rdi,rbx
    0x266940c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26693c0);
}

// XP2 pending 0x2667a60
Signal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2667a60: push   r14
    0x2667a62: push   rbx
    0x2667a63: sub    rsp,0x38
    0x2667a67: mov    rbx,rdi
    0x2667a6a: mov    r14,rsp
    0x2667a6d: mov    rdi,r14
    0x2667a70: call   1ead230 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)>::function(std::__1::function<void (GameCore::Player::Instance const*, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)> const&)@plt>
    0x2667a75: mov    rdi,rbx
    0x2667a78: mov    rsi,r14
    0x2667a7b: call   1f30c90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)>)@plt>
    0x2667a80: mov    rdi,rsp
    0x2667a83: call   1e80fb0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)>::~function()@plt>
    0x2667a88: mov    rax,QWORD PTR [rip+0x14a5af1]        # 3b0d580 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x61e88>
    0x2667a8f: add    rax,0x10
    0x2667a93: mov    QWORD PTR [rbx],rax
    0x2667a96: add    rsp,0x38
    0x2667a9a: pop    rbx
    0x2667a9b: pop    r14
    0x2667a9d: ret
    0x2667a9e: mov    rbx,rax
    0x2667aa1: mov    rdi,rsp
    0x2667aa4: call   1e80fb0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)>::~function()@plt>
    0x2667aa9: mov    rdi,rbx
    0x2667aac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2667a60);
}

// XP2 pending 0x266bc80
Signal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266bc80: push   r14
    0x266bc82: push   rbx
    0x266bc83: sub    rsp,0x38
    0x266bc87: mov    rbx,rdi
    0x266bc8a: mov    r14,rsp
    0x266bc8d: mov    rdi,r14
    0x266bc90: call   1e41580 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::HeroClassTypes)>::function(std::__1::function<void (GameCore::Player::Instance const*, GameCore::HeroClassTypes)> const&)@plt>
    0x266bc95: mov    rdi,rbx
    0x266bc98: mov    rsi,r14
    0x266bc9b: call   1f61d10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*, GameCore::HeroClassTypes)>)@plt>
    0x266bca0: mov    rdi,rsp
    0x266bca3: call   1ebd8a0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::HeroClassTypes)>::~function()@plt>
    0x266bca8: mov    rax,QWORD PTR [rip+0x149d639]        # 3b092e8 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x57898>
    0x266bcaf: add    rax,0x10
    0x266bcb3: mov    QWORD PTR [rbx],rax
    0x266bcb6: add    rsp,0x38
    0x266bcba: pop    rbx
    0x266bcbb: pop    r14
    0x266bcbd: ret
    0x266bcbe: mov    rbx,rax
    0x266bcc1: mov    rdi,rsp
    0x266bcc4: call   1ebd8a0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::HeroClassTypes)>::~function()@plt>
    0x266bcc9: mov    rdi,rbx
    0x266bccc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266bc80);
}

// XP2 pending 0x2669420
Signal<xp2::Type<"void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669420: push   r14
    0x2669422: push   rbx
    0x2669423: sub    rsp,0x38
    0x2669427: mov    rbx,rdi
    0x266942a: mov    r14,rsp
    0x266942d: mov    rdi,r14
    0x2669430: call   1e524c0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::function(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)> const&)@plt>
    0x2669435: mov    rdi,rbx
    0x2669438: mov    rsi,r14
    0x266943b: call   1f13d10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>)@plt>
    0x2669440: mov    rdi,rsp
    0x2669443: call   1e18300 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::~function()@plt>
    0x2669448: mov    rax,QWORD PTR [rip+0x14b3169]        # 3b1c5b8 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6e6c8>
    0x266944f: add    rax,0x10
    0x2669453: mov    QWORD PTR [rbx],rax
    0x2669456: add    rsp,0x38
    0x266945a: pop    rbx
    0x266945b: pop    r14
    0x266945d: ret
    0x266945e: mov    rbx,rax
    0x2669461: mov    rdi,rsp
    0x2669464: call   1e18300 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::~function()@plt>
    0x2669469: mov    rdi,rbx
    0x266946c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669420);
}

// XP2 pending 0x2669e60
Signal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669e60: push   r14
    0x2669e62: push   rbx
    0x2669e63: sub    rsp,0x38
    0x2669e67: mov    rbx,rdi
    0x2669e6a: mov    r14,rsp
    0x2669e6d: mov    rdi,r14
    0x2669e70: call   1ec5b80 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::function(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)> const&)@plt>
    0x2669e75: mov    rdi,rbx
    0x2669e78: mov    rsi,r14
    0x2669e7b: call   1e560c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>)@plt>
    0x2669e80: mov    rdi,rsp
    0x2669e83: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x2669e88: mov    rax,QWORD PTR [rip+0x14b8139]        # 3b21fc8 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x731d8>
    0x2669e8f: add    rax,0x10
    0x2669e93: mov    QWORD PTR [rbx],rax
    0x2669e96: add    rsp,0x38
    0x2669e9a: pop    rbx
    0x2669e9b: pop    r14
    0x2669e9d: ret
    0x2669e9e: mov    rbx,rax
    0x2669ea1: mov    rdi,rsp
    0x2669ea4: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x2669ea9: mov    rdi,rbx
    0x2669eac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669e60);
}

// XP2 pending 0x2669ec0
Signal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669ec0: push   r14
    0x2669ec2: push   rbx
    0x2669ec3: sub    rsp,0x38
    0x2669ec7: mov    rbx,rdi
    0x2669eca: mov    r14,rsp
    0x2669ecd: mov    rdi,r14
    0x2669ed0: call   1ea4600 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::function(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)> const&)@plt>
    0x2669ed5: mov    rdi,rbx
    0x2669ed8: mov    rsi,r14
    0x2669edb: call   1e72070 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>)@plt>
    0x2669ee0: mov    rdi,rsp
    0x2669ee3: call   1f4ea00 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::~function()@plt>
    0x2669ee8: mov    rax,QWORD PTR [rip+0x14b5b11]        # 3b1fa00 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x70b70>
    0x2669eef: add    rax,0x10
    0x2669ef3: mov    QWORD PTR [rbx],rax
    0x2669ef6: add    rsp,0x38
    0x2669efa: pop    rbx
    0x2669efb: pop    r14
    0x2669efd: ret
    0x2669efe: mov    rbx,rax
    0x2669f01: mov    rdi,rsp
    0x2669f04: call   1f4ea00 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::~function()@plt>
    0x2669f09: mov    rdi,rbx
    0x2669f0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669ec0);
}

// XP2 pending 0x2668900
Signal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668900: push   r14
    0x2668902: push   rbx
    0x2668903: sub    rsp,0x38
    0x2668907: mov    rbx,rdi
    0x266890a: mov    r14,rsp
    0x266890d: mov    rdi,r14
    0x2668910: call   1e4bf60 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)>::function(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)> const&)@plt>
    0x2668915: mov    rdi,rbx
    0x2668918: mov    rsi,r14
    0x266891b: call   1e9a450 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)>)@plt>
    0x2668920: mov    rdi,rsp
    0x2668923: call   1f53ca0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)>::~function()@plt>
    0x2668928: mov    rax,QWORD PTR [rip+0x14b7141]        # 3b1fa70 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x72d00>
    0x266892f: add    rax,0x10
    0x2668933: mov    QWORD PTR [rbx],rax
    0x2668936: add    rsp,0x38
    0x266893a: pop    rbx
    0x266893b: pop    r14
    0x266893d: ret
    0x266893e: mov    rbx,rax
    0x2668941: mov    rdi,rsp
    0x2668944: call   1f53ca0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)>::~function()@plt>
    0x2668949: mov    rdi,rbx
    0x266894c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668900);
}

// XP2 pending 0x266a120
Signal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a120: push   r14
    0x266a122: push   rbx
    0x266a123: sub    rsp,0x38
    0x266a127: mov    rbx,rdi
    0x266a12a: mov    r14,rsp
    0x266a12d: mov    rdi,r14
    0x266a130: call   1f68a50 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::PromiseTypes)>::function(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::PromiseTypes)> const&)@plt>
    0x266a135: mov    rdi,rbx
    0x266a138: mov    rsi,r14
    0x266a13b: call   1e2f790 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::PromiseTypes)>)@plt>
    0x266a140: mov    rdi,rsp
    0x266a143: call   1f5c370 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::PromiseTypes)>::~function()@plt>
    0x266a148: mov    rax,QWORD PTR [rip+0x14a8699]        # 3b127e8 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x63598>
    0x266a14f: add    rax,0x10
    0x266a153: mov    QWORD PTR [rbx],rax
    0x266a156: add    rsp,0x38
    0x266a15a: pop    rbx
    0x266a15b: pop    r14
    0x266a15d: ret
    0x266a15e: mov    rbx,rax
    0x266a161: mov    rdi,rsp
    0x266a164: call   1f5c370 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::PromiseTypes)>::~function()@plt>
    0x266a169: mov    rdi,rbx
    0x266a16c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a120);
}

// XP2 pending 0x2669f80
Signal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669f80: push   r14
    0x2669f82: push   rbx
    0x2669f83: sub    rsp,0x38
    0x2669f87: mov    rbx,rdi
    0x2669f8a: mov    r14,rsp
    0x2669f8d: mov    rdi,r14
    0x2669f90: call   1edd520 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::function(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)> const&)@plt>
    0x2669f95: mov    rdi,rbx
    0x2669f98: mov    rsi,r14
    0x2669f9b: call   1e3ff50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>)@plt>
    0x2669fa0: mov    rdi,rsp
    0x2669fa3: call   1eaf390 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::~function()@plt>
    0x2669fa8: mov    rax,QWORD PTR [rip+0x14b62e9]        # 3b20298 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x712c8>
    0x2669faf: add    rax,0x10
    0x2669fb3: mov    QWORD PTR [rbx],rax
    0x2669fb6: add    rsp,0x38
    0x2669fba: pop    rbx
    0x2669fbb: pop    r14
    0x2669fbd: ret
    0x2669fbe: mov    rbx,rax
    0x2669fc1: mov    rdi,rsp
    0x2669fc4: call   1eaf390 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::~function()@plt>
    0x2669fc9: mov    rdi,rbx
    0x2669fcc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669f80);
}

// XP2 pending 0x266a040
Signal<xp2::Type<"void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a040: push   r14
    0x266a042: push   rbx
    0x266a043: sub    rsp,0x38
    0x266a047: mov    rbx,rdi
    0x266a04a: mov    r14,rsp
    0x266a04d: mov    rdi,r14
    0x266a050: call   1f15a90 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::function(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)> const&)@plt>
    0x266a055: mov    rdi,rbx
    0x266a058: mov    rsi,r14
    0x266a05b: call   1e75b10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>)@plt>
    0x266a060: mov    rdi,rsp
    0x266a063: call   1f56e40 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::~function()@plt>
    0x266a068: mov    rax,QWORD PTR [rip+0x149e861]        # 3b088d0 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x597c0>
    0x266a06f: add    rax,0x10
    0x266a073: mov    QWORD PTR [rbx],rax
    0x266a076: add    rsp,0x38
    0x266a07a: pop    rbx
    0x266a07b: pop    r14
    0x266a07d: ret
    0x266a07e: mov    rbx,rax
    0x266a081: mov    rdi,rsp
    0x266a084: call   1f56e40 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::~function()@plt>
    0x266a089: mov    rdi,rbx
    0x266a08c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a040);
}

// XP2 pending 0x266b3a0
Signal<xp2::Type<"void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b3a0: push   r14
    0x266b3a2: push   rbx
    0x266b3a3: sub    rsp,0x38
    0x266b3a7: mov    rbx,rdi
    0x266b3aa: mov    r14,rsp
    0x266b3ad: mov    rdi,r14
    0x266b3b0: call   1ee12f0 <std::__1::function<void (GameCore::Player::Instance const*, int)>::function(std::__1::function<void (GameCore::Player::Instance const*, int)> const&)@plt>
    0x266b3b5: mov    rdi,rbx
    0x266b3b8: mov    rsi,r14
    0x266b3bb: call   1f75480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*, int)>)@plt>
    0x266b3c0: mov    rdi,rsp
    0x266b3c3: call   1f73390 <std::__1::function<void (GameCore::Player::Instance const*, int)>::~function()@plt>
    0x266b3c8: mov    rax,QWORD PTR [rip+0x14a7971]        # 3b12d40 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x62010>
    0x266b3cf: add    rax,0x10
    0x266b3d3: mov    QWORD PTR [rbx],rax
    0x266b3d6: add    rsp,0x38
    0x266b3da: pop    rbx
    0x266b3db: pop    r14
    0x266b3dd: ret
    0x266b3de: mov    rbx,rax
    0x266b3e1: mov    rdi,rsp
    0x266b3e4: call   1f73390 <std::__1::function<void (GameCore::Player::Instance const*, int)>::~function()@plt>
    0x266b3e9: mov    rdi,rbx
    0x266b3ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b3a0);
}

// XP2 pending 0x266a0a0
Signal<xp2::Type<"void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a0a0: push   r14
    0x266a0a2: push   rbx
    0x266a0a3: sub    rsp,0x38
    0x266a0a7: mov    rbx,rdi
    0x266a0aa: mov    r14,rsp
    0x266a0ad: mov    rdi,r14
    0x266a0b0: call   1f36ce0 <std::__1::function<void (GameCore::Player::Instance const*, int, int)>::function(std::__1::function<void (GameCore::Player::Instance const*, int, int)> const&)@plt>
    0x266a0b5: mov    rdi,rbx
    0x266a0b8: mov    rsi,r14
    0x266a0bb: call   1f2e720 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*, int, int)>)@plt>
    0x266a0c0: mov    rdi,rsp
    0x266a0c3: call   1fae330 <std::__1::function<void (GameCore::Player::Instance const*, int, int)>::~function()@plt>
    0x266a0c8: mov    rax,QWORD PTR [rip+0x149ed31]        # 3b08e00 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x59c50>
    0x266a0cf: add    rax,0x10
    0x266a0d3: mov    QWORD PTR [rbx],rax
    0x266a0d6: add    rsp,0x38
    0x266a0da: pop    rbx
    0x266a0db: pop    r14
    0x266a0dd: ret
    0x266a0de: mov    rbx,rax
    0x266a0e1: mov    rdi,rsp
    0x266a0e4: call   1fae330 <std::__1::function<void (GameCore::Player::Instance const*, int, int)>::~function()@plt>
    0x266a0e9: mov    rdi,rbx
    0x266a0ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a0a0);
}

// XP2 pending 0x26694e0
Signal<xp2::Type<"void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26694e0: push   r14
    0x26694e2: push   rbx
    0x26694e3: sub    rsp,0x38
    0x26694e7: mov    rbx,rdi
    0x26694ea: mov    r14,rsp
    0x26694ed: mov    rdi,r14
    0x26694f0: call   1f88a10 <std::__1::function<void (GameCore::Player::Instance const*, unsigned int, int)>::function(std::__1::function<void (GameCore::Player::Instance const*, unsigned int, int)> const&)@plt>
    0x26694f5: mov    rdi,rbx
    0x26694f8: mov    rsi,r14
    0x26694fb: call   1e1c530 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Player::Instance const*, unsigned int, int)>)@plt>
    0x2669500: mov    rdi,rsp
    0x2669503: call   1e6b440 <std::__1::function<void (GameCore::Player::Instance const*, unsigned int, int)>::~function()@plt>
    0x2669508: mov    rax,QWORD PTR [rip+0x149c819]        # 3b05d28 <vtable for GameCore::Message::Signal<void (GameCore::Player::Instance const*, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x57cf8>
    0x266950f: add    rax,0x10
    0x2669513: mov    QWORD PTR [rbx],rax
    0x2669516: add    rsp,0x38
    0x266951a: pop    rbx
    0x266951b: pop    r14
    0x266951d: ret
    0x266951e: mov    rbx,rax
    0x2669521: mov    rdi,rsp
    0x2669524: call   1e6b440 <std::__1::function<void (GameCore::Player::Instance const*, unsigned int, int)>::~function()@plt>
    0x2669529: mov    rdi,rbx
    0x266952c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26694e0);
}

// XP2 pending 0x266a9a0
Signal<xp2::Type<"void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a9a0: push   r14
    0x266a9a2: push   rbx
    0x266a9a3: sub    rsp,0x38
    0x266a9a7: mov    rbx,rdi
    0x266a9aa: mov    r14,rsp
    0x266a9ad: mov    rdi,r14
    0x266a9b0: call   1dfee90 <std::__1::function<void (GameCore::PlotCoord const&, GameCore::RouteTypes, GameCore::PlayerTypes)>::function(std::__1::function<void (GameCore::PlotCoord const&, GameCore::RouteTypes, GameCore::PlayerTypes)> const&)@plt>
    0x266a9b5: mov    rdi,rbx
    0x266a9b8: mov    rsi,r14
    0x266a9bb: call   1f53a80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord const&, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::PlotCoord const&, GameCore::RouteTypes, GameCore::PlayerTypes)>)@plt>
    0x266a9c0: mov    rdi,rsp
    0x266a9c3: call   1f3b4f0 <std::__1::function<void (GameCore::PlotCoord const&, GameCore::RouteTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x266a9c8: mov    rax,QWORD PTR [rip+0x14aeae9]        # 3b194b8 <vtable for GameCore::Message::Signal<void (GameCore::PlotCoord const&, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x695e8>
    0x266a9cf: add    rax,0x10
    0x266a9d3: mov    QWORD PTR [rbx],rax
    0x266a9d6: add    rsp,0x38
    0x266a9da: pop    rbx
    0x266a9db: pop    r14
    0x266a9dd: ret
    0x266a9de: mov    rbx,rax
    0x266a9e1: mov    rdi,rsp
    0x266a9e4: call   1f3b4f0 <std::__1::function<void (GameCore::PlotCoord const&, GameCore::RouteTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x266a9e9: mov    rdi,rbx
    0x266a9ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a9a0);
}

// XP2 pending 0x266b520
Signal<xp2::Type<"void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b520: push   r14
    0x266b522: push   rbx
    0x266b523: sub    rsp,0x38
    0x266b527: mov    rbx,rdi
    0x266b52a: mov    r14,rsp
    0x266b52d: mov    rdi,r14
    0x266b530: call   1fa6ee0 <std::__1::function<void (GameCore::Unit::Instance const*)>::function(std::__1::function<void (GameCore::Unit::Instance const*)> const&)@plt>
    0x266b535: mov    rdi,rbx
    0x266b538: mov    rsi,r14
    0x266b53b: call   1edb310 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance const*)>)@plt>
    0x266b540: mov    rdi,rsp
    0x266b543: call   1eab5f0 <std::__1::function<void (GameCore::Unit::Instance const*)>::~function()@plt>
    0x266b548: mov    rax,QWORD PTR [rip+0x14a0f09]        # 3b0c458 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5b4a8>
    0x266b54f: add    rax,0x10
    0x266b553: mov    QWORD PTR [rbx],rax
    0x266b556: add    rsp,0x38
    0x266b55a: pop    rbx
    0x266b55b: pop    r14
    0x266b55d: ret
    0x266b55e: mov    rbx,rax
    0x266b561: mov    rdi,rsp
    0x266b564: call   1eab5f0 <std::__1::function<void (GameCore::Unit::Instance const*)>::~function()@plt>
    0x266b569: mov    rdi,rbx
    0x266b56c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b520);
}

// XP2 pending 0x2668c80
Signal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668c80: push   r14
    0x2668c82: push   rbx
    0x2668c83: sub    rsp,0x38
    0x2668c87: mov    rbx,rdi
    0x2668c8a: mov    r14,rsp
    0x2668c8d: mov    rdi,r14
    0x2668c90: call   1ef3300 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes)> const&)@plt>
    0x2668c95: mov    rdi,rbx
    0x2668c98: mov    rsi,r14
    0x2668c9b: call   1f0d2e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes)>)@plt>
    0x2668ca0: mov    rdi,rsp
    0x2668ca3: call   1e6c8f0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes)>::~function()@plt>
    0x2668ca8: mov    rax,QWORD PTR [rip+0x14ac2d1]        # 3b14f80 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x67c70>
    0x2668caf: add    rax,0x10
    0x2668cb3: mov    QWORD PTR [rbx],rax
    0x2668cb6: add    rsp,0x38
    0x2668cba: pop    rbx
    0x2668cbb: pop    r14
    0x2668cbd: ret
    0x2668cbe: mov    rbx,rax
    0x2668cc1: mov    rdi,rsp
    0x2668cc4: call   1e6c8f0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes)>::~function()@plt>
    0x2668cc9: mov    rdi,rbx
    0x2668ccc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668c80);
}

// XP2 pending 0x2668ce0
Signal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668ce0: push   r14
    0x2668ce2: push   rbx
    0x2668ce3: sub    rsp,0x38
    0x2668ce7: mov    rbx,rdi
    0x2668cea: mov    r14,rsp
    0x2668ced: mov    rdi,r14
    0x2668cf0: call   1e1e1d0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)> const&)@plt>
    0x2668cf5: mov    rdi,rbx
    0x2668cf8: mov    rsi,r14
    0x2668cfb: call   1e5bdc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)>)@plt>
    0x2668d00: mov    rdi,rsp
    0x2668d03: call   1eb9b80 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)>::~function()@plt>
    0x2668d08: mov    rax,QWORD PTR [rip+0x14a4099]        # 3b0cda8 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5f9f8>
    0x2668d0f: add    rax,0x10
    0x2668d13: mov    QWORD PTR [rbx],rax
    0x2668d16: add    rsp,0x38
    0x2668d1a: pop    rbx
    0x2668d1b: pop    r14
    0x2668d1d: ret
    0x2668d1e: mov    rbx,rax
    0x2668d21: mov    rdi,rsp
    0x2668d24: call   1eb9b80 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)>::~function()@plt>
    0x2668d29: mov    rdi,rbx
    0x2668d2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668ce0);
}

// XP2 pending 0x26692e0
Signal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26692e0: push   r14
    0x26692e2: push   rbx
    0x26692e3: sub    rsp,0x38
    0x26692e7: mov    rbx,rdi
    0x26692ea: mov    r14,rsp
    0x26692ed: mov    rdi,r14
    0x26692f0: call   1ed92a0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)> const&)@plt>
    0x26692f5: mov    rdi,rbx
    0x26692f8: mov    rsi,r14
    0x26692fb: call   1fb3430 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>)@plt>
    0x2669300: mov    rdi,rsp
    0x2669303: call   1eae450 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>::~function()@plt>
    0x2669308: mov    rax,QWORD PTR [rip+0x14affa9]        # 3b192b8 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6b5a8>
    0x266930f: add    rax,0x10
    0x2669313: mov    QWORD PTR [rbx],rax
    0x2669316: add    rsp,0x38
    0x266931a: pop    rbx
    0x266931b: pop    r14
    0x266931d: ret
    0x266931e: mov    rbx,rax
    0x2669321: mov    rdi,rsp
    0x2669324: call   1eae450 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>::~function()@plt>
    0x2669329: mov    rdi,rbx
    0x266932c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26692e0);
}

// XP2 pending 0x266b1e0
Signal<xp2::Type<"void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b1e0: push   r14
    0x266b1e2: push   rbx
    0x266b1e3: sub    rsp,0x38
    0x266b1e7: mov    rbx,rdi
    0x266b1ea: mov    r14,rsp
    0x266b1ed: mov    rdi,r14
    0x266b1f0: call   1e9c7f0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlayerTypes, int)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlayerTypes, int)> const&)@plt>
    0x266b1f5: mov    rdi,rbx
    0x266b1f8: mov    rsi,r14
    0x266b1fb: call   1ec3750 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlayerTypes, int)>)@plt>
    0x266b200: mov    rdi,rsp
    0x266b203: call   1eb9d70 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlayerTypes, int)>::~function()@plt>
    0x266b208: mov    rax,QWORD PTR [rip+0x14a5341]        # 3b10550 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance const*, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5faa0>
    0x266b20f: add    rax,0x10
    0x266b213: mov    QWORD PTR [rbx],rax
    0x266b216: add    rsp,0x38
    0x266b21a: pop    rbx
    0x266b21b: pop    r14
    0x266b21d: ret
    0x266b21e: mov    rbx,rax
    0x266b221: mov    rdi,rsp
    0x266b224: call   1eb9d70 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlayerTypes, int)>::~function()@plt>
    0x266b229: mov    rdi,rbx
    0x266b22c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b1e0);
}

// XP2 pending 0x266a340
Signal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266a340: push   r14
    0x266a342: push   rbx
    0x266a343: sub    rsp,0x38
    0x266a347: mov    rbx,rdi
    0x266a34a: mov    r14,rsp
    0x266a34d: mov    rdi,r14
    0x266a350: call   1e85f90 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)> const&)@plt>
    0x266a355: mov    rdi,rbx
    0x266a358: mov    rsi,r14
    0x266a35b: call   1e473e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)>)@plt>
    0x266a360: mov    rdi,rsp
    0x266a363: call   1e2f970 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x266a368: mov    rax,QWORD PTR [rip+0x149e741]        # 3b08ab0 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x59540>
    0x266a36f: add    rax,0x10
    0x266a373: mov    QWORD PTR [rbx],rax
    0x266a376: add    rsp,0x38
    0x266a37a: pop    rbx
    0x266a37b: pop    r14
    0x266a37d: ret
    0x266a37e: mov    rbx,rax
    0x266a381: mov    rdi,rsp
    0x266a384: call   1e2f970 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x266a389: mov    rdi,rbx
    0x266a38c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266a340);
}

// XP2 pending 0x26680c0
Signal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26680c0: push   r14
    0x26680c2: push   rbx
    0x26680c3: sub    rsp,0x38
    0x26680c7: mov    rbx,rdi
    0x26680ca: mov    r14,rsp
    0x26680cd: mov    rdi,r14
    0x26680d0: call   1eb56a0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)> const&)@plt>
    0x26680d5: mov    rdi,rbx
    0x26680d8: mov    rsi,r14
    0x26680db: call   1f1b060 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)>)@plt>
    0x26680e0: mov    rdi,rsp
    0x26680e3: call   1e62db0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)>::~function()@plt>
    0x26680e8: mov    rax,QWORD PTR [rip+0x14ae179]        # 3b16268 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6a178>
    0x26680ef: add    rax,0x10
    0x26680f3: mov    QWORD PTR [rbx],rax
    0x26680f6: add    rsp,0x38
    0x26680fa: pop    rbx
    0x26680fb: pop    r14
    0x26680fd: ret
    0x26680fe: mov    rbx,rax
    0x2668101: mov    rdi,rsp
    0x2668104: call   1e62db0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)>::~function()@plt>
    0x2668109: mov    rdi,rbx
    0x266810c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26680c0);
}

// XP2 pending 0x266ace0
Signal<xp2::Type<"void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266ace0: push   r14
    0x266ace2: push   rbx
    0x266ace3: sub    rsp,0x38
    0x266ace7: mov    rbx,rdi
    0x266acea: mov    r14,rsp
    0x266aced: mov    rdi,r14
    0x266acf0: call   1e88a50 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)> const&)@plt>
    0x266acf5: mov    rdi,rbx
    0x266acf8: mov    rsi,r14
    0x266acfb: call   1e871e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>)@plt>
    0x266ad00: mov    rdi,rsp
    0x266ad03: call   1e96ca0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>::~function()@plt>
    0x266ad08: mov    rax,QWORD PTR [rip+0x14ae4c1]        # 3b191d0 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >+0x68e00>
    0x266ad0f: add    rax,0x10
    0x266ad13: mov    QWORD PTR [rbx],rax
    0x266ad16: add    rsp,0x38
    0x266ad1a: pop    rbx
    0x266ad1b: pop    r14
    0x266ad1d: ret
    0x266ad1e: mov    rbx,rax
    0x266ad21: mov    rdi,rsp
    0x266ad24: call   1e96ca0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>::~function()@plt>
    0x266ad29: mov    rdi,rbx
    0x266ad2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266ace0);
}

// XP2 pending 0x266b020
Signal<xp2::Type<"void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b020: push   r14
    0x266b022: push   rbx
    0x266b023: sub    rsp,0x38
    0x266b027: mov    rbx,rdi
    0x266b02a: mov    r14,rsp
    0x266b02d: mov    rdi,r14
    0x266b030: call   1f681b0 <std::__1::function<void (GameCore::Unit::Instance const*, int)>::function(std::__1::function<void (GameCore::Unit::Instance const*, int)> const&)@plt>
    0x266b035: mov    rdi,rbx
    0x266b038: mov    rsi,r14
    0x266b03b: call   1f36ee0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance const*, int)>)@plt>
    0x266b040: mov    rdi,rsp
    0x266b043: call   1ee3e60 <std::__1::function<void (GameCore::Unit::Instance const*, int)>::~function()@plt>
    0x266b048: mov    rax,QWORD PTR [rip+0x14a41b9]        # 3b0f208 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5e9d8>
    0x266b04f: add    rax,0x10
    0x266b053: mov    QWORD PTR [rbx],rax
    0x266b056: add    rsp,0x38
    0x266b05a: pop    rbx
    0x266b05b: pop    r14
    0x266b05d: ret
    0x266b05e: mov    rbx,rax
    0x266b061: mov    rdi,rsp
    0x266b064: call   1ee3e60 <std::__1::function<void (GameCore::Unit::Instance const*, int)>::~function()@plt>
    0x266b069: mov    rdi,rbx
    0x266b06c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b020);
}

// XP2 pending 0x266b160
Signal<xp2::Type<"void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x266b160: push   r14
    0x266b162: push   rbx
    0x266b163: sub    rsp,0x38
    0x266b167: mov    rbx,rdi
    0x266b16a: mov    r14,rsp
    0x266b16d: mov    rdi,r14
    0x266b170: call   1f422a0 <std::__1::function<void (GameCore::Unit::Instance const*, int, int)>::function(std::__1::function<void (GameCore::Unit::Instance const*, int, int)> const&)@plt>
    0x266b175: mov    rdi,rbx
    0x266b178: mov    rsi,r14
    0x266b17b: call   1ef9650 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameCore::Unit::Instance const*, int, int)>)@plt>
    0x266b180: mov    rdi,rsp
    0x266b183: call   1f75c30 <std::__1::function<void (GameCore::Unit::Instance const*, int, int)>::~function()@plt>
    0x266b188: mov    rax,QWORD PTR [rip+0x14a8841]        # 3b139d0 <vtable for GameCore::Message::Signal<void (GameCore::Unit::Instance const*, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x62fc0>
    0x266b18f: add    rax,0x10
    0x266b193: mov    QWORD PTR [rbx],rax
    0x266b196: add    rsp,0x38
    0x266b19a: pop    rbx
    0x266b19b: pop    r14
    0x266b19d: ret
    0x266b19e: mov    rbx,rax
    0x266b1a1: mov    rdi,rsp
    0x266b1a4: call   1f75c30 <std::__1::function<void (GameCore::Unit::Instance const*, int, int)>::~function()@plt>
    0x266b1a9: mov    rdi,rbx
    0x266b1ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x266b160);
}

// XP2 pending 0x241e7c0
Signal<xp2::Type<"void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x241e7c0: push   r14
    0x241e7c2: push   rbx
    0x241e7c3: sub    rsp,0x38
    0x241e7c7: mov    rbx,rdi
    0x241e7ca: mov    r14,rsp
    0x241e7cd: mov    rdi,r14
    0x241e7d0: call   1e0eac0 <std::__1::function<void (GameEffects::IRequirement const*, GameEffects::RequirementState, GameEffects::RequirementState)>::function(std::__1::function<void (GameEffects::IRequirement const*, GameEffects::RequirementState, GameEffects::RequirementState)> const&)@plt>
    0x241e7d5: mov    rdi,rbx
    0x241e7d8: mov    rsi,r14
    0x241e7db: call   1f442b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameEffects::IRequirement const*, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameEffects::IRequirement const*, GameEffects::RequirementState, GameEffects::RequirementState)>)@plt>
    0x241e7e0: mov    rdi,rsp
    0x241e7e3: call   1fa0980 <std::__1::function<void (GameEffects::IRequirement const*, GameEffects::RequirementState, GameEffects::RequirementState)>::~function()@plt>
    0x241e7e8: mov    rax,QWORD PTR [rip+0x16f3f69]        # 3b12758 <vtable for GameCore::Message::Signal<void (GameEffects::IRequirement const*, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >+0xa0960>
    0x241e7ef: add    rax,0x10
    0x241e7f3: mov    QWORD PTR [rbx],rax
    0x241e7f6: add    rsp,0x38
    0x241e7fa: pop    rbx
    0x241e7fb: pop    r14
    0x241e7fd: ret
    0x241e7fe: mov    rbx,rax
    0x241e801: mov    rdi,rsp
    0x241e804: call   1fa0980 <std::__1::function<void (GameEffects::IRequirement const*, GameEffects::RequirementState, GameEffects::RequirementState)>::~function()@plt>
    0x241e809: mov    rdi,rbx
    0x241e80c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x241e7c0);
}

// XP2 pending 0x241d7f0
Signal<xp2::Type<"void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x241d7f0: push   r14
    0x241d7f2: push   rbx
    0x241d7f3: sub    rsp,0x38
    0x241d7f7: mov    rbx,rdi
    0x241d7fa: mov    r14,rsp
    0x241d7fd: mov    rdi,r14
    0x241d800: call   1f51680 <std::__1::function<void (GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState)>::function(std::__1::function<void (GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState)> const&)@plt>
    0x241d805: mov    rdi,rbx
    0x241d808: mov    rsi,r14
    0x241d80b: call   1f87e10 <GameCore::Message::SignalBase::ProtoSignal<void (GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState)>)@plt>
    0x241d810: mov    rdi,rsp
    0x241d813: call   1f8f660 <std::__1::function<void (GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState)>::~function()@plt>
    0x241d818: mov    rax,QWORD PTR [rip+0x16f9f09]        # 3b17728 <vtable for GameCore::Message::Signal<void (GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >+0xa5fa0>
    0x241d81f: add    rax,0x10
    0x241d823: mov    QWORD PTR [rbx],rax
    0x241d826: add    rsp,0x38
    0x241d82a: pop    rbx
    0x241d82b: pop    r14
    0x241d82d: ret
    0x241d82e: mov    rbx,rax
    0x241d831: mov    rdi,rsp
    0x241d834: call   1f8f660 <std::__1::function<void (GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState)>::~function()@plt>
    0x241d839: mov    rdi,rbx
    0x241d83c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x241d7f0);
}

// XP2 pending 0x242a7d0
Signal<xp2::Type<"void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x242a7d0: push   r14
    0x242a7d2: push   rbx
    0x242a7d3: sub    rsp,0x38
    0x242a7d7: mov    rbx,rdi
    0x242a7da: mov    r14,rsp
    0x242a7dd: mov    rdi,r14
    0x242a7e0: call   1ee4b40 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&)>::function(std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&)> const&)@plt>
    0x242a7e5: mov    rdi,rbx
    0x242a7e8: mov    rsi,r14
    0x242a7eb: call   1efc830 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&)>)@plt>
    0x242a7f0: mov    rdi,rsp
    0x242a7f3: call   1edd670 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&)>::~function()@plt>
    0x242a7f8: mov    rax,QWORD PTR [rip+0x16f6e91]        # 3b21690 <vtable for GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&), GameCore::Message::SignalBase::CollectorDefault<void> >+0x84738>
    0x242a7ff: add    rax,0x10
    0x242a803: mov    QWORD PTR [rbx],rax
    0x242a806: add    rsp,0x38
    0x242a80a: pop    rbx
    0x242a80b: pop    r14
    0x242a80d: ret
    0x242a80e: mov    rbx,rax
    0x242a811: mov    rdi,rsp
    0x242a814: call   1edd670 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&)>::~function()@plt>
    0x242a819: mov    rdi,rbx
    0x242a81c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x242a7d0);
}

// XP2 pending 0x2669720
Signal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2669720: push   r14
    0x2669722: push   rbx
    0x2669723: sub    rsp,0x38
    0x2669727: mov    rbx,rdi
    0x266972a: mov    r14,rsp
    0x266972d: mov    rdi,r14
    0x2669730: call   1e3cef0 <std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes)>::function(std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes)> const&)@plt>
    0x2669735: mov    rdi,rbx
    0x2669738: mov    rsi,r14
    0x266973b: call   1f136d0 <GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes)>)@plt>
    0x2669740: mov    rdi,rsp
    0x2669743: call   1e49b60 <std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x2669748: mov    rax,QWORD PTR [rip+0x149fe19]        # 3b09568 <vtable for GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x5b178>
    0x266974f: add    rax,0x10
    0x2669753: mov    QWORD PTR [rbx],rax
    0x2669756: add    rsp,0x38
    0x266975a: pop    rbx
    0x266975b: pop    r14
    0x266975d: ret
    0x266975e: mov    rbx,rax
    0x2669761: mov    rdi,rsp
    0x2669764: call   1e49b60 <std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x2669769: mov    rdi,rbx
    0x266976c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2669720);
}

// XP2 pending 0x26696c0
Signal<xp2::Type<"void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x26696c0: push   r14
    0x26696c2: push   rbx
    0x26696c3: sub    rsp,0x38
    0x26696c7: mov    rbx,rdi
    0x26696ca: mov    r14,rsp
    0x26696cd: mov    rdi,r14
    0x26696d0: call   1e76800 <std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)>::function(std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)> const&)@plt>
    0x26696d5: mov    rdi,rbx
    0x26696d8: mov    rsi,r14
    0x26696db: call   1e16100 <GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)>)@plt>
    0x26696e0: mov    rdi,rsp
    0x26696e3: call   1f3ba70 <std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x26696e8: mov    rax,QWORD PTR [rip+0x14a6b71]        # 3b10260 <vtable for GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >+0x61f10>
    0x26696ef: add    rax,0x10
    0x26696f3: mov    QWORD PTR [rbx],rax
    0x26696f6: add    rsp,0x38
    0x26696fa: pop    rbx
    0x26696fb: pop    r14
    0x26696fd: ret
    0x26696fe: mov    rbx,rax
    0x2669701: mov    rdi,rsp
    0x2669704: call   1f3ba70 <std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)>::~function()@plt>
    0x2669709: mov    rdi,rbx
    0x266970c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26696c0);
}

// XP2 pending 0x241cde0
Signal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x241cde0: push   r14
    0x241cde2: push   rbx
    0x241cde3: sub    rsp,0x38
    0x241cde7: mov    rbx,rdi
    0x241cdea: mov    r14,rsp
    0x241cded: mov    rdi,r14
    0x241cdf0: call   1f92fa0 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&)>::function(std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&)> const&)@plt>
    0x241cdf5: mov    rdi,rbx
    0x241cdf8: mov    rsi,r14
    0x241cdfb: call   1e5b4f0 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject>&), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&)>)@plt>
    0x241ce00: mov    rdi,rsp
    0x241ce03: call   1fa45e0 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&)>::~function()@plt>
    0x241ce08: mov    rax,QWORD PTR [rip+0x16ff4a9]        # 3b1c2b8 <vtable for GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject>&), GameCore::Message::SignalBase::CollectorDefault<void> >+0xaab60>
    0x241ce0f: add    rax,0x10
    0x241ce13: mov    QWORD PTR [rbx],rax
    0x241ce16: add    rsp,0x38
    0x241ce1a: pop    rbx
    0x241ce1b: pop    r14
    0x241ce1d: ret
    0x241ce1e: mov    rbx,rax
    0x241ce21: mov    rdi,rsp
    0x241ce24: call   1fa45e0 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&)>::~function()@plt>
    0x241ce29: mov    rdi,rbx
    0x241ce2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x241cde0);
}

// XP2 pending 0x241b2d0
Signal<xp2::Type<"void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x241b2d0: push   r14
    0x241b2d2: push   rbx
    0x241b2d3: sub    rsp,0x38
    0x241b2d7: mov    rbx,rdi
    0x241b2da: mov    r14,rsp
    0x241b2dd: mov    rdi,r14
    0x241b2e0: call   1ecb000 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&, bool)>::function(std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&, bool)> const&)@plt>
    0x241b2e5: mov    rdi,rbx
    0x241b2e8: mov    rsi,r14
    0x241b2eb: call   1e81d30 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject>&, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&, bool)>)@plt>
    0x241b2f0: mov    rdi,rsp
    0x241b2f3: call   1f19260 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&, bool)>::~function()@plt>
    0x241b2f8: mov    rax,QWORD PTR [rip+0x16ff2b9]        # 3b1a5b8 <vtable for GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject>&, bool), GameCore::Message::SignalBase::CollectorDefault<void> >+0xa9798>
    0x241b2ff: add    rax,0x10
    0x241b303: mov    QWORD PTR [rbx],rax
    0x241b306: add    rsp,0x38
    0x241b30a: pop    rbx
    0x241b30b: pop    r14
    0x241b30d: ret
    0x241b30e: mov    rbx,rax
    0x241b311: mov    rdi,rsp
    0x241b314: call   1f19260 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&, bool)>::~function()@plt>
    0x241b319: mov    rdi,rbx
    0x241b31c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x241b2d0);
}

// XP2 pending 0x2668da0
Signal<xp2::Type<"void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668da0: push   r14
    0x2668da2: push   rbx
    0x2668da3: sub    rsp,0x38
    0x2668da7: mov    rbx,rdi
    0x2668daa: mov    r14,rsp
    0x2668dad: mov    rdi,r14
    0x2668db0: call   1eb3a90 <std::__1::function<void (unsigned int)>::function(std::__1::function<void (unsigned int)> const&)@plt>
    0x2668db5: mov    rdi,rbx
    0x2668db8: mov    rsi,r14
    0x2668dbb: call   1e33c50 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (unsigned int)>)@plt>
    0x2668dc0: mov    rdi,rsp
    0x2668dc3: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2668dc8: mov    rax,QWORD PTR [rip+0x14aa6b9]        # 3b13488 <vtable for GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x65f98>
    0x2668dcf: add    rax,0x10
    0x2668dd3: mov    QWORD PTR [rbx],rax
    0x2668dd6: add    rsp,0x38
    0x2668dda: pop    rbx
    0x2668ddb: pop    r14
    0x2668ddd: ret
    0x2668dde: mov    rbx,rax
    0x2668de1: mov    rdi,rsp
    0x2668de4: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2668de9: mov    rdi,rbx
    0x2668dec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668da0);
}

// XP2 pending 0x2b3a280
Signal<xp2::Type<"void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2b3a280: push   r14
    0x2b3a282: push   rbx
    0x2b3a283: sub    rsp,0x38
    0x2b3a287: mov    rbx,rdi
    0x2b3a28a: mov    r14,rsp
    0x2b3a28d: mov    rdi,r14
    0x2b3a290: call   1e463e0 <std::__1::function<void (unsigned int, int)>::function(std::__1::function<void (unsigned int, int)> const&)@plt>
    0x2b3a295: mov    rdi,rbx
    0x2b3a298: mov    rsi,r14
    0x2b3a29b: call   1e72e40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (unsigned int, int)>)@plt>
    0x2b3a2a0: mov    rdi,rsp
    0x2b3a2a3: call   1f44740 <std::__1::function<void (unsigned int, int)>::~function()@plt>
    0x2b3a2a8: mov    rax,QWORD PTR [rip+0xfe5dc1]        # 3b20070 <vtable for GameCore::Message::Signal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x428a0>
    0x2b3a2af: add    rax,0x10
    0x2b3a2b3: mov    QWORD PTR [rbx],rax
    0x2b3a2b6: add    rsp,0x38
    0x2b3a2ba: pop    rbx
    0x2b3a2bb: pop    r14
    0x2b3a2bd: ret
    0x2b3a2be: mov    rbx,rax
    0x2b3a2c1: mov    rdi,rsp
    0x2b3a2c4: call   1f44740 <std::__1::function<void (unsigned int, int)>::~function()@plt>
    0x2b3a2c9: mov    rdi,rbx
    0x2b3a2cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b3a280);
}

// XP2 pending 0x2668e00
Signal<xp2::Type<"void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void>">>::Signal(const xp2::Type<"GameCore::Message::Signal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction"> & method) {
    /* XP2 assembly
    0x2668e00: push   r14
    0x2668e02: push   rbx
    0x2668e03: sub    rsp,0x38
    0x2668e07: mov    rbx,rdi
    0x2668e0a: mov    r14,rsp
    0x2668e0d: mov    rdi,r14
    0x2668e10: call   1ec04d0 <std::__1::function<void (unsigned int, unsigned int)>::function(std::__1::function<void (unsigned int, unsigned int)> const&)@plt>
    0x2668e15: mov    rdi,rbx
    0x2668e18: mov    rsi,r14
    0x2668e1b: call   1e107c0 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::ProtoSignal(std::__1::function<void (unsigned int, unsigned int)>)@plt>
    0x2668e20: mov    rdi,rsp
    0x2668e23: call   1e14d40 <std::__1::function<void (unsigned int, unsigned int)>::~function()@plt>
    0x2668e28: mov    rax,QWORD PTR [rip+0x14b3a71]        # 3b1c8a0 <vtable for GameCore::Message::Signal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >+0x6f310>
    0x2668e2f: add    rax,0x10
    0x2668e33: mov    QWORD PTR [rbx],rax
    0x2668e36: add    rsp,0x38
    0x2668e3a: pop    rbx
    0x2668e3b: pop    r14
    0x2668e3d: ret
    0x2668e3e: mov    rbx,rax
    0x2668e41: mov    rdi,rsp
    0x2668e44: call   1e14d40 <std::__1::function<void (unsigned int, unsigned int)>::~function()@plt>
    0x2668e49: mov    rdi,rbx
    0x2668e4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2668e00);
}

} // namespace xp2::GameCore::Message
