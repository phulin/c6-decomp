#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29eb750
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)>">) {
    /* XP2 assembly
    0x29eb750: push   r15
    0x29eb752: push   r14
    0x29eb754: push   rbx
    0x29eb755: sub    rsp,0x40
    0x29eb759: mov    r14,rsi
    0x29eb75c: mov    rbx,rdi
    0x29eb75f: lea    r15,[rsp+0x10]
    0x29eb764: mov    rdi,r15
    0x29eb767: mov    rsi,rdx
    0x29eb76a: call   1fab5c0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)> const&)@plt>
    0x29eb76f: mov    rdi,rsp
    0x29eb772: mov    rsi,r14
    0x29eb775: mov    rdx,r15
    0x29eb778: call   1e893f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>)@plt>
    0x29eb77d: lea    rdi,[rsp+0x10]
    0x29eb782: call   1ef71b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::~function()@plt>
    0x29eb787: mov    rdi,QWORD PTR [rbx+0x10]
    0x29eb78b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29eb78f: jae    29eb7a0
    0x29eb791: mov    rsi,rsp
    0x29eb794: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29eb799: add    QWORD PTR [rbx+0x10],0x10
    0x29eb79e: jmp    29eb7af
    0x29eb7a0: add    rbx,0x8
    0x29eb7a4: mov    rsi,rsp
    0x29eb7a7: mov    rdi,rbx
    0x29eb7aa: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29eb7af: mov    rdi,rsp
    0x29eb7b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eb7b7: add    rsp,0x40
    0x29eb7bb: pop    rbx
    0x29eb7bc: pop    r14
    0x29eb7be: pop    r15
    0x29eb7c0: ret
    0x29eb7c1: mov    rbx,rax
    0x29eb7c4: mov    rdi,rsp
    0x29eb7c7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eb7cc: mov    rdi,rbx
    0x29eb7cf: call   1f76d40 <_Unwind_Resume@plt>
    0x29eb7d4: mov    rbx,rax
    0x29eb7d7: lea    rdi,[rsp+0x10]
    0x29eb7dc: call   1ef71b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::~function()@plt>
    0x29eb7e1: mov    rdi,rbx
    0x29eb7e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29eb750);
}

// XP2 pending 0x29eb890
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>">) {
    /* XP2 assembly
    0x29eb890: push   r15
    0x29eb892: push   r14
    0x29eb894: push   rbx
    0x29eb895: sub    rsp,0x40
    0x29eb899: mov    r14,rsi
    0x29eb89c: mov    rbx,rdi
    0x29eb89f: lea    r15,[rsp+0x10]
    0x29eb8a4: mov    rdi,r15
    0x29eb8a7: mov    rsi,rdx
    0x29eb8aa: call   1f60830 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)> const&)@plt>
    0x29eb8af: mov    rdi,rsp
    0x29eb8b2: mov    rsi,r14
    0x29eb8b5: mov    rdx,r15
    0x29eb8b8: call   1e48c70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>)@plt>
    0x29eb8bd: lea    rdi,[rsp+0x10]
    0x29eb8c2: call   1f01490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>::~function()@plt>
    0x29eb8c7: mov    rdi,QWORD PTR [rbx+0x10]
    0x29eb8cb: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29eb8cf: jae    29eb8e0
    0x29eb8d1: mov    rsi,rsp
    0x29eb8d4: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29eb8d9: add    QWORD PTR [rbx+0x10],0x10
    0x29eb8de: jmp    29eb8ef
    0x29eb8e0: add    rbx,0x8
    0x29eb8e4: mov    rsi,rsp
    0x29eb8e7: mov    rdi,rbx
    0x29eb8ea: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29eb8ef: mov    rdi,rsp
    0x29eb8f2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eb8f7: add    rsp,0x40
    0x29eb8fb: pop    rbx
    0x29eb8fc: pop    r14
    0x29eb8fe: pop    r15
    0x29eb900: ret
    0x29eb901: mov    rbx,rax
    0x29eb904: mov    rdi,rsp
    0x29eb907: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eb90c: mov    rdi,rbx
    0x29eb90f: call   1f76d40 <_Unwind_Resume@plt>
    0x29eb914: mov    rbx,rax
    0x29eb917: lea    rdi,[rsp+0x10]
    0x29eb91c: call   1f01490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>::~function()@plt>
    0x29eb921: mov    rdi,rbx
    0x29eb924: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29eb890);
}

// XP2 pending 0x29eb980
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)>">) {
    /* XP2 assembly
    0x29eb980: push   r15
    0x29eb982: push   r14
    0x29eb984: push   rbx
    0x29eb985: sub    rsp,0x70
    0x29eb989: mov    r14,rsi
    0x29eb98c: mov    rbx,rdi
    0x29eb98f: lea    r15,[rsp+0x40]
    0x29eb994: mov    rdi,r15
    0x29eb997: mov    rsi,rdx
    0x29eb99a: call   1ea27f0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)> const&)@plt>
    0x29eb99f: lea    rdi,[rsp+0x10]
    0x29eb9a4: mov    rsi,r15
    0x29eb9a7: call   1e0e0a0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::function<std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)>, void>(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)>)@plt>
    0x29eb9ac: mov    rdi,rsp
    0x29eb9af: lea    rdx,[rsp+0x10]
    0x29eb9b4: mov    rsi,r14
    0x29eb9b7: call   1ec18e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>)@plt>
    0x29eb9bc: lea    rdi,[rsp+0x10]
    0x29eb9c1: call   1f65070 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x29eb9c6: lea    rdi,[rsp+0x40]
    0x29eb9cb: call   1f03040 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x29eb9d0: mov    rdi,QWORD PTR [rbx+0x10]
    0x29eb9d4: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29eb9d8: jae    29eb9e9
    0x29eb9da: mov    rsi,rsp
    0x29eb9dd: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29eb9e2: add    QWORD PTR [rbx+0x10],0x10
    0x29eb9e7: jmp    29eb9f8
    0x29eb9e9: add    rbx,0x8
    0x29eb9ed: mov    rsi,rsp
    0x29eb9f0: mov    rdi,rbx
    0x29eb9f3: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29eb9f8: mov    rdi,rsp
    0x29eb9fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eba00: add    rsp,0x70
    0x29eba04: pop    rbx
    0x29eba05: pop    r14
    0x29eba07: pop    r15
    0x29eba09: ret
    0x29eba0a: mov    rbx,rax
    0x29eba0d: mov    rdi,rsp
    0x29eba10: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eba15: mov    rdi,rbx
    0x29eba18: call   1f76d40 <_Unwind_Resume@plt>
    0x29eba1d: mov    rbx,rax
    0x29eba20: lea    rdi,[rsp+0x10]
    0x29eba25: call   1f65070 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x29eba2a: jmp    29eba2f
    0x29eba2c: mov    rbx,rax
    0x29eba2f: lea    rdi,[rsp+0x40]
    0x29eba34: call   1f03040 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x29eba39: mov    rdi,rbx
    0x29eba3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29eb980);
}

// XP2 pending 0x29ebac0
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>">) {
    /* XP2 assembly
    0x29ebac0: push   r15
    0x29ebac2: push   r14
    0x29ebac4: push   rbx
    0x29ebac5: sub    rsp,0x40
    0x29ebac9: mov    r14,rsi
    0x29ebacc: mov    rbx,rdi
    0x29ebacf: lea    r15,[rsp+0x10]
    0x29ebad4: mov    rdi,r15
    0x29ebad7: mov    rsi,rdx
    0x29ebada: call   1dff4d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> const&)@plt>
    0x29ebadf: mov    rdi,rsp
    0x29ebae2: mov    rsi,r14
    0x29ebae5: mov    rdx,r15
    0x29ebae8: call   1f6e260 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>)@plt>
    0x29ebaed: lea    rdi,[rsp+0x10]
    0x29ebaf2: call   1e010c0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>::~function()@plt>
    0x29ebaf7: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ebafb: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ebaff: jae    29ebb10
    0x29ebb01: mov    rsi,rsp
    0x29ebb04: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ebb09: add    QWORD PTR [rbx+0x10],0x10
    0x29ebb0e: jmp    29ebb1f
    0x29ebb10: add    rbx,0x8
    0x29ebb14: mov    rsi,rsp
    0x29ebb17: mov    rdi,rbx
    0x29ebb1a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ebb1f: mov    rdi,rsp
    0x29ebb22: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebb27: add    rsp,0x40
    0x29ebb2b: pop    rbx
    0x29ebb2c: pop    r14
    0x29ebb2e: pop    r15
    0x29ebb30: ret
    0x29ebb31: mov    rbx,rax
    0x29ebb34: mov    rdi,rsp
    0x29ebb37: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebb3c: mov    rdi,rbx
    0x29ebb3f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ebb44: mov    rbx,rax
    0x29ebb47: lea    rdi,[rsp+0x10]
    0x29ebb4c: call   1e010c0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>::~function()@plt>
    0x29ebb51: mov    rdi,rbx
    0x29ebb54: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ebac0);
}

// XP2 pending 0x29ebbe0
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, bool)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, bool)>">) {
    /* XP2 assembly
    0x29ebbe0: push   r15
    0x29ebbe2: push   r14
    0x29ebbe4: push   rbx
    0x29ebbe5: sub    rsp,0x70
    0x29ebbe9: mov    r14,rsi
    0x29ebbec: mov    rbx,rdi
    0x29ebbef: lea    r15,[rsp+0x40]
    0x29ebbf4: mov    rdi,r15
    0x29ebbf7: mov    rsi,rdx
    0x29ebbfa: call   1edfaa0 <std::__1::function<void (GameCore::City::Instance const*, bool)>::function(std::__1::function<void (GameCore::City::Instance const*, bool)> const&)@plt>
    0x29ebbff: lea    rdi,[rsp+0x10]
    0x29ebc04: mov    rsi,r15
    0x29ebc07: call   1f00e70 <std::__1::function<void (GameCore::City::Instance*, bool)>::function<std::__1::function<void (GameCore::City::Instance const*, bool)>, void>(std::__1::function<void (GameCore::City::Instance const*, bool)>)@plt>
    0x29ebc0c: mov    rdi,rsp
    0x29ebc0f: lea    rdx,[rsp+0x10]
    0x29ebc14: mov    rsi,r14
    0x29ebc17: call   1f79a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, bool)>)@plt>
    0x29ebc1c: lea    rdi,[rsp+0x10]
    0x29ebc21: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x29ebc26: lea    rdi,[rsp+0x40]
    0x29ebc2b: call   1f94120 <std::__1::function<void (GameCore::City::Instance const*, bool)>::~function()@plt>
    0x29ebc30: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ebc34: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ebc38: jae    29ebc49
    0x29ebc3a: mov    rsi,rsp
    0x29ebc3d: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ebc42: add    QWORD PTR [rbx+0x10],0x10
    0x29ebc47: jmp    29ebc58
    0x29ebc49: add    rbx,0x8
    0x29ebc4d: mov    rsi,rsp
    0x29ebc50: mov    rdi,rbx
    0x29ebc53: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ebc58: mov    rdi,rsp
    0x29ebc5b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebc60: add    rsp,0x70
    0x29ebc64: pop    rbx
    0x29ebc65: pop    r14
    0x29ebc67: pop    r15
    0x29ebc69: ret
    0x29ebc6a: mov    rbx,rax
    0x29ebc6d: mov    rdi,rsp
    0x29ebc70: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebc75: mov    rdi,rbx
    0x29ebc78: call   1f76d40 <_Unwind_Resume@plt>
    0x29ebc7d: mov    rbx,rax
    0x29ebc80: lea    rdi,[rsp+0x10]
    0x29ebc85: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x29ebc8a: jmp    29ebc8f
    0x29ebc8c: mov    rbx,rax
    0x29ebc8f: lea    rdi,[rsp+0x40]
    0x29ebc94: call   1f94120 <std::__1::function<void (GameCore::City::Instance const*, bool)>::~function()@plt>
    0x29ebc99: mov    rdi,rbx
    0x29ebc9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ebbe0);
}

// XP2 pending 0x29ebd00
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)>">) {
    /* XP2 assembly
    0x29ebd00: push   r15
    0x29ebd02: push   r14
    0x29ebd04: push   rbx
    0x29ebd05: sub    rsp,0x70
    0x29ebd09: mov    r14,rsi
    0x29ebd0c: mov    rbx,rdi
    0x29ebd0f: lea    r15,[rsp+0x40]
    0x29ebd14: mov    rdi,r15
    0x29ebd17: mov    rsi,rdx
    0x29ebd1a: call   1f54d10 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::function(std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)> const&)@plt>
    0x29ebd1f: lea    rdi,[rsp+0x10]
    0x29ebd24: mov    rsi,r15
    0x29ebd27: call   1e6f160 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::function<std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)>, void>(std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)>)@plt>
    0x29ebd2c: mov    rdi,rsp
    0x29ebd2f: lea    rdx,[rsp+0x10]
    0x29ebd34: mov    rsi,r14
    0x29ebd37: call   1e37e00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>)@plt>
    0x29ebd3c: lea    rdi,[rsp+0x10]
    0x29ebd41: call   1f49870 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x29ebd46: lea    rdi,[rsp+0x40]
    0x29ebd4b: call   1ec7ef0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x29ebd50: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ebd54: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ebd58: jae    29ebd69
    0x29ebd5a: mov    rsi,rsp
    0x29ebd5d: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ebd62: add    QWORD PTR [rbx+0x10],0x10
    0x29ebd67: jmp    29ebd78
    0x29ebd69: add    rbx,0x8
    0x29ebd6d: mov    rsi,rsp
    0x29ebd70: mov    rdi,rbx
    0x29ebd73: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ebd78: mov    rdi,rsp
    0x29ebd7b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebd80: add    rsp,0x70
    0x29ebd84: pop    rbx
    0x29ebd85: pop    r14
    0x29ebd87: pop    r15
    0x29ebd89: ret
    0x29ebd8a: mov    rbx,rax
    0x29ebd8d: mov    rdi,rsp
    0x29ebd90: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebd95: mov    rdi,rbx
    0x29ebd98: call   1f76d40 <_Unwind_Resume@plt>
    0x29ebd9d: mov    rbx,rax
    0x29ebda0: lea    rdi,[rsp+0x10]
    0x29ebda5: call   1f49870 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x29ebdaa: jmp    29ebdaf
    0x29ebdac: mov    rbx,rax
    0x29ebdaf: lea    rdi,[rsp+0x40]
    0x29ebdb4: call   1ec7ef0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x29ebdb9: mov    rdi,rbx
    0x29ebdbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ebd00);
}

// XP2 pending 0x29ebe40
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, int)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, int)>">) {
    /* XP2 assembly
    0x29ebe40: push   r15
    0x29ebe42: push   r14
    0x29ebe44: push   rbx
    0x29ebe45: sub    rsp,0x40
    0x29ebe49: mov    r14,rsi
    0x29ebe4c: mov    rbx,rdi
    0x29ebe4f: lea    r15,[rsp+0x10]
    0x29ebe54: mov    rdi,r15
    0x29ebe57: mov    rsi,rdx
    0x29ebe5a: call   1fa58b0 <std::__1::function<void (GameCore::City::Instance const*, int)>::function(std::__1::function<void (GameCore::City::Instance const*, int)> const&)@plt>
    0x29ebe5f: mov    rdi,rsp
    0x29ebe62: mov    rsi,r14
    0x29ebe65: mov    rdx,r15
    0x29ebe68: call   1e4b670 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, int)>)@plt>
    0x29ebe6d: lea    rdi,[rsp+0x10]
    0x29ebe72: call   1e281f0 <std::__1::function<void (GameCore::City::Instance const*, int)>::~function()@plt>
    0x29ebe77: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ebe7b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ebe7f: jae    29ebe90
    0x29ebe81: mov    rsi,rsp
    0x29ebe84: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ebe89: add    QWORD PTR [rbx+0x10],0x10
    0x29ebe8e: jmp    29ebe9f
    0x29ebe90: add    rbx,0x8
    0x29ebe94: mov    rsi,rsp
    0x29ebe97: mov    rdi,rbx
    0x29ebe9a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ebe9f: mov    rdi,rsp
    0x29ebea2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebea7: add    rsp,0x40
    0x29ebeab: pop    rbx
    0x29ebeac: pop    r14
    0x29ebeae: pop    r15
    0x29ebeb0: ret
    0x29ebeb1: mov    rbx,rax
    0x29ebeb4: mov    rdi,rsp
    0x29ebeb7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebebc: mov    rdi,rbx
    0x29ebebf: call   1f76d40 <_Unwind_Resume@plt>
    0x29ebec4: mov    rbx,rax
    0x29ebec7: lea    rdi,[rsp+0x10]
    0x29ebecc: call   1e281f0 <std::__1::function<void (GameCore::City::Instance const*, int)>::~function()@plt>
    0x29ebed1: mov    rdi,rbx
    0x29ebed4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ebe40);
}

// XP2 pending 0x29ebf30
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)>">) {
    /* XP2 assembly
    0x29ebf30: push   r15
    0x29ebf32: push   r14
    0x29ebf34: push   rbx
    0x29ebf35: sub    rsp,0x40
    0x29ebf39: mov    r14,rsi
    0x29ebf3c: mov    rbx,rdi
    0x29ebf3f: lea    r15,[rsp+0x10]
    0x29ebf44: mov    rdi,r15
    0x29ebf47: mov    rsi,rdx
    0x29ebf4a: call   1eb8e70 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>::function(std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)> const&)@plt>
    0x29ebf4f: mov    rdi,rsp
    0x29ebf52: mov    rsi,r14
    0x29ebf55: mov    rdx,r15
    0x29ebf58: call   1f0f2a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>)@plt>
    0x29ebf5d: lea    rdi,[rsp+0x10]
    0x29ebf62: call   1f67e80 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>::~function()@plt>
    0x29ebf67: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ebf6b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ebf6f: jae    29ebf80
    0x29ebf71: mov    rsi,rsp
    0x29ebf74: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ebf79: add    QWORD PTR [rbx+0x10],0x10
    0x29ebf7e: jmp    29ebf8f
    0x29ebf80: add    rbx,0x8
    0x29ebf84: mov    rsi,rsp
    0x29ebf87: mov    rdi,rbx
    0x29ebf8a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ebf8f: mov    rdi,rsp
    0x29ebf92: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebf97: add    rsp,0x40
    0x29ebf9b: pop    rbx
    0x29ebf9c: pop    r14
    0x29ebf9e: pop    r15
    0x29ebfa0: ret
    0x29ebfa1: mov    rbx,rax
    0x29ebfa4: mov    rdi,rsp
    0x29ebfa7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebfac: mov    rdi,rbx
    0x29ebfaf: call   1f76d40 <_Unwind_Resume@plt>
    0x29ebfb4: mov    rbx,rax
    0x29ebfb7: lea    rdi,[rsp+0x10]
    0x29ebfbc: call   1f67e80 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>::~function()@plt>
    0x29ebfc1: mov    rdi,rbx
    0x29ebfc4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ebf30);
}

// XP2 pending 0x29ec020
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>">) {
    /* XP2 assembly
    0x29ec020: push   r15
    0x29ec022: push   r14
    0x29ec024: push   rbx
    0x29ec025: sub    rsp,0x40
    0x29ec029: mov    r14,rsi
    0x29ec02c: mov    rbx,rdi
    0x29ec02f: lea    r15,[rsp+0x10]
    0x29ec034: mov    rdi,r15
    0x29ec037: mov    rsi,rdx
    0x29ec03a: call   1e1d2c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::function(std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)> const&)@plt>
    0x29ec03f: mov    rdi,rsp
    0x29ec042: mov    rsi,r14
    0x29ec045: mov    rdx,r15
    0x29ec048: call   1f1f880 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>)@plt>
    0x29ec04d: lea    rdi,[rsp+0x10]
    0x29ec052: call   1ec8ab0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::~function()@plt>
    0x29ec057: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec05b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec05f: jae    29ec070
    0x29ec061: mov    rsi,rsp
    0x29ec064: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec069: add    QWORD PTR [rbx+0x10],0x10
    0x29ec06e: jmp    29ec07f
    0x29ec070: add    rbx,0x8
    0x29ec074: mov    rsi,rsp
    0x29ec077: mov    rdi,rbx
    0x29ec07a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec07f: mov    rdi,rsp
    0x29ec082: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec087: add    rsp,0x40
    0x29ec08b: pop    rbx
    0x29ec08c: pop    r14
    0x29ec08e: pop    r15
    0x29ec090: ret
    0x29ec091: mov    rbx,rax
    0x29ec094: mov    rdi,rsp
    0x29ec097: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec09c: mov    rdi,rbx
    0x29ec09f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec0a4: mov    rbx,rax
    0x29ec0a7: lea    rdi,[rsp+0x10]
    0x29ec0ac: call   1ec8ab0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::~function()@plt>
    0x29ec0b1: mov    rdi,rbx
    0x29ec0b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ec020);
}

// XP2 pending 0x29ec110
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)>">) {
    /* XP2 assembly
    0x29ec110: push   r15
    0x29ec112: push   r14
    0x29ec114: push   rbx
    0x29ec115: sub    rsp,0x40
    0x29ec119: mov    r14,rsi
    0x29ec11c: mov    rbx,rdi
    0x29ec11f: lea    r15,[rsp+0x10]
    0x29ec124: mov    rdi,r15
    0x29ec127: mov    rsi,rdx
    0x29ec12a: call   1f942c0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)> const&)@plt>
    0x29ec12f: mov    rdi,rsp
    0x29ec132: mov    rsi,r14
    0x29ec135: mov    rdx,r15
    0x29ec138: call   1ec0c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>)@plt>
    0x29ec13d: lea    rdi,[rsp+0x10]
    0x29ec142: call   1f28f10 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::~function()@plt>
    0x29ec147: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec14b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec14f: jae    29ec160
    0x29ec151: mov    rsi,rsp
    0x29ec154: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec159: add    QWORD PTR [rbx+0x10],0x10
    0x29ec15e: jmp    29ec16f
    0x29ec160: add    rbx,0x8
    0x29ec164: mov    rsi,rsp
    0x29ec167: mov    rdi,rbx
    0x29ec16a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec16f: mov    rdi,rsp
    0x29ec172: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec177: add    rsp,0x40
    0x29ec17b: pop    rbx
    0x29ec17c: pop    r14
    0x29ec17e: pop    r15
    0x29ec180: ret
    0x29ec181: mov    rbx,rax
    0x29ec184: mov    rdi,rsp
    0x29ec187: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec18c: mov    rdi,rbx
    0x29ec18f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec194: mov    rbx,rax
    0x29ec197: lea    rdi,[rsp+0x10]
    0x29ec19c: call   1f28f10 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::~function()@plt>
    0x29ec1a1: mov    rdi,rbx
    0x29ec1a4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ec110);
}

// XP2 pending 0x29ec200
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>">) {
    /* XP2 assembly
    0x29ec200: push   r15
    0x29ec202: push   r14
    0x29ec204: push   rbx
    0x29ec205: sub    rsp,0x40
    0x29ec209: mov    r14,rsi
    0x29ec20c: mov    rbx,rdi
    0x29ec20f: lea    r15,[rsp+0x10]
    0x29ec214: mov    rdi,r15
    0x29ec217: mov    rsi,rdx
    0x29ec21a: call   1f02990 <std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>::function(std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> const&)@plt>
    0x29ec21f: mov    rdi,rsp
    0x29ec222: mov    rsi,r14
    0x29ec225: mov    rdx,r15
    0x29ec228: call   1f4f0f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>)@plt>
    0x29ec22d: lea    rdi,[rsp+0x10]
    0x29ec232: call   1f6ef00 <std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>::~function()@plt>
    0x29ec237: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec23b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec23f: jae    29ec250
    0x29ec241: mov    rsi,rsp
    0x29ec244: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec249: add    QWORD PTR [rbx+0x10],0x10
    0x29ec24e: jmp    29ec25f
    0x29ec250: add    rbx,0x8
    0x29ec254: mov    rsi,rsp
    0x29ec257: mov    rdi,rbx
    0x29ec25a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec25f: mov    rdi,rsp
    0x29ec262: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec267: add    rsp,0x40
    0x29ec26b: pop    rbx
    0x29ec26c: pop    r14
    0x29ec26e: pop    r15
    0x29ec270: ret
    0x29ec271: mov    rbx,rax
    0x29ec274: mov    rdi,rsp
    0x29ec277: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec27c: mov    rdi,rbx
    0x29ec27f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec284: mov    rbx,rax
    0x29ec287: lea    rdi,[rsp+0x10]
    0x29ec28c: call   1f6ef00 <std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>::~function()@plt>
    0x29ec291: mov    rdi,rbx
    0x29ec294: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ec200);
}

// XP2 pending 0x29ec300
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, int, bool)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, int, bool)>">) {
    /* XP2 assembly
    0x29ec300: push   r15
    0x29ec302: push   r14
    0x29ec304: push   rbx
    0x29ec305: sub    rsp,0x40
    0x29ec309: mov    r14,rsi
    0x29ec30c: mov    rbx,rdi
    0x29ec30f: lea    r15,[rsp+0x10]
    0x29ec314: mov    rdi,r15
    0x29ec317: mov    rsi,rdx
    0x29ec31a: call   1f8f4e0 <std::__1::function<void (GameCore::PlayerTypes, int, bool)>::function(std::__1::function<void (GameCore::PlayerTypes, int, bool)> const&)@plt>
    0x29ec31f: mov    rdi,rsp
    0x29ec322: mov    rsi,r14
    0x29ec325: mov    rdx,r15
    0x29ec328: call   1ed3190 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, int, bool)>)@plt>
    0x29ec32d: lea    rdi,[rsp+0x10]
    0x29ec332: call   1f87860 <std::__1::function<void (GameCore::PlayerTypes, int, bool)>::~function()@plt>
    0x29ec337: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec33b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec33f: jae    29ec350
    0x29ec341: mov    rsi,rsp
    0x29ec344: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec349: add    QWORD PTR [rbx+0x10],0x10
    0x29ec34e: jmp    29ec35f
    0x29ec350: add    rbx,0x8
    0x29ec354: mov    rsi,rsp
    0x29ec357: mov    rdi,rbx
    0x29ec35a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec35f: mov    rdi,rsp
    0x29ec362: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec367: add    rsp,0x40
    0x29ec36b: pop    rbx
    0x29ec36c: pop    r14
    0x29ec36e: pop    r15
    0x29ec370: ret
    0x29ec371: mov    rbx,rax
    0x29ec374: mov    rdi,rsp
    0x29ec377: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec37c: mov    rdi,rbx
    0x29ec37f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec384: mov    rbx,rax
    0x29ec387: lea    rdi,[rsp+0x10]
    0x29ec38c: call   1f87860 <std::__1::function<void (GameCore::PlayerTypes, int, bool)>::~function()@plt>
    0x29ec391: mov    rdi,rbx
    0x29ec394: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ec300);
}

// XP2 pending 0x29ec3f0
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>">) {
    /* XP2 assembly
    0x29ec3f0: push   r15
    0x29ec3f2: push   r14
    0x29ec3f4: push   rbx
    0x29ec3f5: sub    rsp,0x40
    0x29ec3f9: mov    r14,rsi
    0x29ec3fc: mov    rbx,rdi
    0x29ec3ff: lea    r15,[rsp+0x10]
    0x29ec404: mov    rdi,r15
    0x29ec407: mov    rsi,rdx
    0x29ec40a: call   1e8b5b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)> const&)@plt>
    0x29ec40f: mov    rdi,rsp
    0x29ec412: mov    rsi,r14
    0x29ec415: mov    rdx,r15
    0x29ec418: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x29ec41d: lea    rdi,[rsp+0x10]
    0x29ec422: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x29ec427: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec42b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec42f: jae    29ec440
    0x29ec431: mov    rsi,rsp
    0x29ec434: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec439: add    QWORD PTR [rbx+0x10],0x10
    0x29ec43e: jmp    29ec44f
    0x29ec440: add    rbx,0x8
    0x29ec444: mov    rsi,rsp
    0x29ec447: mov    rdi,rbx
    0x29ec44a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec44f: mov    rdi,rsp
    0x29ec452: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec457: add    rsp,0x40
    0x29ec45b: pop    rbx
    0x29ec45c: pop    r14
    0x29ec45e: pop    r15
    0x29ec460: ret
    0x29ec461: mov    rbx,rax
    0x29ec464: mov    rdi,rsp
    0x29ec467: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec46c: mov    rdi,rbx
    0x29ec46f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec474: mov    rbx,rax
    0x29ec477: lea    rdi,[rsp+0x10]
    0x29ec47c: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x29ec481: mov    rdi,rbx
    0x29ec484: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ec3f0);
}

// XP2 pending 0x29ec4f0
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>">) {
    /* XP2 assembly
    0x29ec4f0: push   r15
    0x29ec4f2: push   r14
    0x29ec4f4: push   rbx
    0x29ec4f5: sub    rsp,0x40
    0x29ec4f9: mov    r14,rsi
    0x29ec4fc: mov    rbx,rdi
    0x29ec4ff: lea    r15,[rsp+0x10]
    0x29ec504: mov    rdi,r15
    0x29ec507: mov    rsi,rdx
    0x29ec50a: call   1e48260 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> const&)@plt>
    0x29ec50f: mov    rdi,rsp
    0x29ec512: mov    rsi,r14
    0x29ec515: mov    rdx,r15
    0x29ec518: call   1ec5740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>)@plt>
    0x29ec51d: lea    rdi,[rsp+0x10]
    0x29ec522: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x29ec527: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec52b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec52f: jae    29ec540
    0x29ec531: mov    rsi,rsp
    0x29ec534: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec539: add    QWORD PTR [rbx+0x10],0x10
    0x29ec53e: jmp    29ec54f
    0x29ec540: add    rbx,0x8
    0x29ec544: mov    rsi,rsp
    0x29ec547: mov    rdi,rbx
    0x29ec54a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec54f: mov    rdi,rsp
    0x29ec552: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec557: add    rsp,0x40
    0x29ec55b: pop    rbx
    0x29ec55c: pop    r14
    0x29ec55e: pop    r15
    0x29ec560: ret
    0x29ec561: mov    rbx,rax
    0x29ec564: mov    rdi,rsp
    0x29ec567: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec56c: mov    rdi,rbx
    0x29ec56f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec574: mov    rbx,rax
    0x29ec577: lea    rdi,[rsp+0x10]
    0x29ec57c: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x29ec581: mov    rdi,rbx
    0x29ec584: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ec4f0);
}

// XP2 pending 0x29ec5e0
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>">) {
    /* XP2 assembly
    0x29ec5e0: push   r15
    0x29ec5e2: push   r14
    0x29ec5e4: push   rbx
    0x29ec5e5: sub    rsp,0x40
    0x29ec5e9: mov    r14,rsi
    0x29ec5ec: mov    rbx,rdi
    0x29ec5ef: lea    r15,[rsp+0x10]
    0x29ec5f4: mov    rdi,r15
    0x29ec5f7: mov    rsi,rdx
    0x29ec5fa: call   1f73f20 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::function(std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> const&)@plt>
    0x29ec5ff: mov    rdi,rsp
    0x29ec602: mov    rsi,r14
    0x29ec605: mov    rdx,r15
    0x29ec608: call   1e685e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>)@plt>
    0x29ec60d: lea    rdi,[rsp+0x10]
    0x29ec612: call   1f64360 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x29ec617: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec61b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec61f: jae    29ec630
    0x29ec621: mov    rsi,rsp
    0x29ec624: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec629: add    QWORD PTR [rbx+0x10],0x10
    0x29ec62e: jmp    29ec63f
    0x29ec630: add    rbx,0x8
    0x29ec634: mov    rsi,rsp
    0x29ec637: mov    rdi,rbx
    0x29ec63a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec63f: mov    rdi,rsp
    0x29ec642: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec647: add    rsp,0x40
    0x29ec64b: pop    rbx
    0x29ec64c: pop    r14
    0x29ec64e: pop    r15
    0x29ec650: ret
    0x29ec651: mov    rbx,rax
    0x29ec654: mov    rdi,rsp
    0x29ec657: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec65c: mov    rdi,rbx
    0x29ec65f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec664: mov    rbx,rax
    0x29ec667: lea    rdi,[rsp+0x10]
    0x29ec66c: call   1f64360 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x29ec671: mov    rdi,rbx
    0x29ec674: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ec5e0);
}

// XP2 pending 0x29ec6e0
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)>">) {
    /* XP2 assembly
    0x29ec6e0: push   r15
    0x29ec6e2: push   r14
    0x29ec6e4: push   rbx
    0x29ec6e5: sub    rsp,0x40
    0x29ec6e9: mov    r14,rsi
    0x29ec6ec: mov    rbx,rdi
    0x29ec6ef: lea    r15,[rsp+0x10]
    0x29ec6f4: mov    rdi,r15
    0x29ec6f7: mov    rsi,rdx
    0x29ec6fa: call   1fa0fb0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::function(std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)> const&)@plt>
    0x29ec6ff: mov    rdi,rsp
    0x29ec702: mov    rsi,r14
    0x29ec705: mov    rdx,r15
    0x29ec708: call   1efa220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>)@plt>
    0x29ec70d: lea    rdi,[rsp+0x10]
    0x29ec712: call   1f81cd0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::~function()@plt>
    0x29ec717: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec71b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec71f: jae    29ec730
    0x29ec721: mov    rsi,rsp
    0x29ec724: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec729: add    QWORD PTR [rbx+0x10],0x10
    0x29ec72e: jmp    29ec73f
    0x29ec730: add    rbx,0x8
    0x29ec734: mov    rsi,rsp
    0x29ec737: mov    rdi,rbx
    0x29ec73a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec73f: mov    rdi,rsp
    0x29ec742: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec747: add    rsp,0x40
    0x29ec74b: pop    rbx
    0x29ec74c: pop    r14
    0x29ec74e: pop    r15
    0x29ec750: ret
    0x29ec751: mov    rbx,rax
    0x29ec754: mov    rdi,rsp
    0x29ec757: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec75c: mov    rdi,rbx
    0x29ec75f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec764: mov    rbx,rax
    0x29ec767: lea    rdi,[rsp+0x10]
    0x29ec76c: call   1f81cd0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::~function()@plt>
    0x29ec771: mov    rdi,rbx
    0x29ec774: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ec6e0);
}

// XP2 pending 0x29ec7d0
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Governor::Instance *)>">) {
    /* XP2 assembly
    0x29ec7d0: push   r15
    0x29ec7d2: push   r14
    0x29ec7d4: push   rbx
    0x29ec7d5: sub    rsp,0x40
    0x29ec7d9: mov    r14,rsi
    0x29ec7dc: mov    rbx,rdi
    0x29ec7df: lea    r15,[rsp+0x10]
    0x29ec7e4: mov    rdi,r15
    0x29ec7e7: mov    rsi,rdx
    0x29ec7ea: call   1edc350 <std::__1::function<void (GameCore::Governor::Instance const*)>::function(std::__1::function<void (GameCore::Governor::Instance const*)> const&)@plt>
    0x29ec7ef: mov    rdi,rsp
    0x29ec7f2: mov    rsi,r14
    0x29ec7f5: mov    rdx,r15
    0x29ec7f8: call   1f959c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Governor::Instance const*)>)@plt>
    0x29ec7fd: lea    rdi,[rsp+0x10]
    0x29ec802: call   1f9d8e0 <std::__1::function<void (GameCore::Governor::Instance const*)>::~function()@plt>
    0x29ec807: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec80b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec80f: jae    29ec820
    0x29ec811: mov    rsi,rsp
    0x29ec814: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec819: add    QWORD PTR [rbx+0x10],0x10
    0x29ec81e: jmp    29ec82f
    0x29ec820: add    rbx,0x8
    0x29ec824: mov    rsi,rsp
    0x29ec827: mov    rdi,rbx
    0x29ec82a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec82f: mov    rdi,rsp
    0x29ec832: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec837: add    rsp,0x40
    0x29ec83b: pop    rbx
    0x29ec83c: pop    r14
    0x29ec83e: pop    r15
    0x29ec840: ret
    0x29ec841: mov    rbx,rax
    0x29ec844: mov    rdi,rsp
    0x29ec847: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec84c: mov    rdi,rbx
    0x29ec84f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec854: mov    rbx,rax
    0x29ec857: lea    rdi,[rsp+0x10]
    0x29ec85c: call   1f9d8e0 <std::__1::function<void (GameCore::Governor::Instance const*)>::~function()@plt>
    0x29ec861: mov    rdi,rbx
    0x29ec864: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ec7d0);
}

// XP2 pending 0x29ec8f0
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>">) {
    /* XP2 assembly
    0x29ec8f0: push   r15
    0x29ec8f2: push   r14
    0x29ec8f4: push   rbx
    0x29ec8f5: sub    rsp,0x40
    0x29ec8f9: mov    r14,rsi
    0x29ec8fc: mov    rbx,rdi
    0x29ec8ff: lea    r15,[rsp+0x10]
    0x29ec904: mov    rdi,r15
    0x29ec907: mov    rsi,rdx
    0x29ec90a: call   1e7dc40 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> const&)@plt>
    0x29ec90f: mov    rdi,rsp
    0x29ec912: mov    rsi,r14
    0x29ec915: mov    rdx,r15
    0x29ec918: call   1f481e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>)@plt>
    0x29ec91d: lea    rdi,[rsp+0x10]
    0x29ec922: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x29ec927: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec92b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec92f: jae    29ec940
    0x29ec931: mov    rsi,rsp
    0x29ec934: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec939: add    QWORD PTR [rbx+0x10],0x10
    0x29ec93e: jmp    29ec94f
    0x29ec940: add    rbx,0x8
    0x29ec944: mov    rsi,rsp
    0x29ec947: mov    rdi,rbx
    0x29ec94a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec94f: mov    rdi,rsp
    0x29ec952: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec957: add    rsp,0x40
    0x29ec95b: pop    rbx
    0x29ec95c: pop    r14
    0x29ec95e: pop    r15
    0x29ec960: ret
    0x29ec961: mov    rbx,rax
    0x29ec964: mov    rdi,rsp
    0x29ec967: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec96c: mov    rdi,rbx
    0x29ec96f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec974: mov    rbx,rax
    0x29ec977: lea    rdi,[rsp+0x10]
    0x29ec97c: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x29ec981: mov    rdi,rbx
    0x29ec984: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ec8f0);
}

// XP2 pending 0x29ec9e0
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>">) {
    /* XP2 assembly
    0x29ec9e0: push   r15
    0x29ec9e2: push   r14
    0x29ec9e4: push   rbx
    0x29ec9e5: sub    rsp,0x40
    0x29ec9e9: mov    r14,rsi
    0x29ec9ec: mov    rbx,rdi
    0x29ec9ef: lea    r15,[rsp+0x10]
    0x29ec9f4: mov    rdi,r15
    0x29ec9f7: mov    rsi,rdx
    0x29ec9fa: call   1e12f60 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)> const&)@plt>
    0x29ec9ff: mov    rdi,rsp
    0x29eca02: mov    rsi,r14
    0x29eca05: mov    rdx,r15
    0x29eca08: call   1f67500 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>)@plt>
    0x29eca0d: lea    rdi,[rsp+0x10]
    0x29eca12: call   1f2c7d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>::~function()@plt>
    0x29eca17: mov    rdi,QWORD PTR [rbx+0x10]
    0x29eca1b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29eca1f: jae    29eca30
    0x29eca21: mov    rsi,rsp
    0x29eca24: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29eca29: add    QWORD PTR [rbx+0x10],0x10
    0x29eca2e: jmp    29eca3f
    0x29eca30: add    rbx,0x8
    0x29eca34: mov    rsi,rsp
    0x29eca37: mov    rdi,rbx
    0x29eca3a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29eca3f: mov    rdi,rsp
    0x29eca42: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eca47: add    rsp,0x40
    0x29eca4b: pop    rbx
    0x29eca4c: pop    r14
    0x29eca4e: pop    r15
    0x29eca50: ret
    0x29eca51: mov    rbx,rax
    0x29eca54: mov    rdi,rsp
    0x29eca57: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eca5c: mov    rdi,rbx
    0x29eca5f: call   1f76d40 <_Unwind_Resume@plt>
    0x29eca64: mov    rbx,rax
    0x29eca67: lea    rdi,[rsp+0x10]
    0x29eca6c: call   1f2c7d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>::~function()@plt>
    0x29eca71: mov    rdi,rbx
    0x29eca74: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ec9e0);
}

// XP2 pending 0x29ecb00
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::RandomEventTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::RandomEventTypes)>">) {
    /* XP2 assembly
    0x29ecb00: push   r15
    0x29ecb02: push   r14
    0x29ecb04: push   rbx
    0x29ecb05: sub    rsp,0x40
    0x29ecb09: mov    r14,rsi
    0x29ecb0c: mov    rbx,rdi
    0x29ecb0f: lea    r15,[rsp+0x10]
    0x29ecb14: mov    rdi,r15
    0x29ecb17: mov    rsi,rdx
    0x29ecb1a: call   1f99a90 <std::__1::function<void (GameCore::RandomEventTypes)>::function(std::__1::function<void (GameCore::RandomEventTypes)> const&)@plt>
    0x29ecb1f: mov    rdi,rsp
    0x29ecb22: mov    rsi,r14
    0x29ecb25: mov    rdx,r15
    0x29ecb28: call   1f943a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::RandomEventTypes)>)@plt>
    0x29ecb2d: lea    rdi,[rsp+0x10]
    0x29ecb32: call   1e5c0e0 <std::__1::function<void (GameCore::RandomEventTypes)>::~function()@plt>
    0x29ecb37: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ecb3b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ecb3f: jae    29ecb50
    0x29ecb41: mov    rsi,rsp
    0x29ecb44: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ecb49: add    QWORD PTR [rbx+0x10],0x10
    0x29ecb4e: jmp    29ecb5f
    0x29ecb50: add    rbx,0x8
    0x29ecb54: mov    rsi,rsp
    0x29ecb57: mov    rdi,rbx
    0x29ecb5a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ecb5f: mov    rdi,rsp
    0x29ecb62: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecb67: add    rsp,0x40
    0x29ecb6b: pop    rbx
    0x29ecb6c: pop    r14
    0x29ecb6e: pop    r15
    0x29ecb70: ret
    0x29ecb71: mov    rbx,rax
    0x29ecb74: mov    rdi,rsp
    0x29ecb77: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecb7c: mov    rdi,rbx
    0x29ecb7f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ecb84: mov    rbx,rax
    0x29ecb87: lea    rdi,[rsp+0x10]
    0x29ecb8c: call   1e5c0e0 <std::__1::function<void (GameCore::RandomEventTypes)>::~function()@plt>
    0x29ecb91: mov    rdi,rbx
    0x29ecb94: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ecb00);
}

// XP2 pending 0x29ecc50
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>">) {
    /* XP2 assembly
    0x29ecc50: push   r15
    0x29ecc52: push   r14
    0x29ecc54: push   rbx
    0x29ecc55: sub    rsp,0x40
    0x29ecc59: mov    r14,rsi
    0x29ecc5c: mov    rbx,rdi
    0x29ecc5f: lea    r15,[rsp+0x10]
    0x29ecc64: mov    rdi,r15
    0x29ecc67: mov    rsi,rdx
    0x29ecc6a: call   1f95b50 <std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)> const&)@plt>
    0x29ecc6f: mov    rdi,rsp
    0x29ecc72: mov    rsi,r14
    0x29ecc75: mov    rdx,r15
    0x29ecc78: call   1e7d910 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>)@plt>
    0x29ecc7d: lea    rdi,[rsp+0x10]
    0x29ecc82: call   1f83e40 <std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>::~function()@plt>
    0x29ecc87: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ecc8b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ecc8f: jae    29ecca0
    0x29ecc91: mov    rsi,rsp
    0x29ecc94: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ecc99: add    QWORD PTR [rbx+0x10],0x10
    0x29ecc9e: jmp    29eccaf
    0x29ecca0: add    rbx,0x8
    0x29ecca4: mov    rsi,rsp
    0x29ecca7: mov    rdi,rbx
    0x29eccaa: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29eccaf: mov    rdi,rsp
    0x29eccb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eccb7: add    rsp,0x40
    0x29eccbb: pop    rbx
    0x29eccbc: pop    r14
    0x29eccbe: pop    r15
    0x29eccc0: ret
    0x29eccc1: mov    rbx,rax
    0x29eccc4: mov    rdi,rsp
    0x29eccc7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecccc: mov    rdi,rbx
    0x29ecccf: call   1f76d40 <_Unwind_Resume@plt>
    0x29eccd4: mov    rbx,rax
    0x29eccd7: lea    rdi,[rsp+0x10]
    0x29eccdc: call   1f83e40 <std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>::~function()@plt>
    0x29ecce1: mov    rdi,rbx
    0x29ecce4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ecc50);
}

// XP2 pending 0x29ecd50
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>">) {
    /* XP2 assembly
    0x29ecd50: push   r15
    0x29ecd52: push   r14
    0x29ecd54: push   rbx
    0x29ecd55: sub    rsp,0x40
    0x29ecd59: mov    r14,rsi
    0x29ecd5c: mov    rbx,rdi
    0x29ecd5f: lea    r15,[rsp+0x10]
    0x29ecd64: mov    rdi,r15
    0x29ecd67: mov    rsi,rdx
    0x29ecd6a: call   1f23d30 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)> const&)@plt>
    0x29ecd6f: mov    rdi,rsp
    0x29ecd72: mov    rsi,r14
    0x29ecd75: mov    rdx,r15
    0x29ecd78: call   1f10490 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>)@plt>
    0x29ecd7d: lea    rdi,[rsp+0x10]
    0x29ecd82: call   1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x29ecd87: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ecd8b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ecd8f: jae    29ecda0
    0x29ecd91: mov    rsi,rsp
    0x29ecd94: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ecd99: add    QWORD PTR [rbx+0x10],0x10
    0x29ecd9e: jmp    29ecdaf
    0x29ecda0: add    rbx,0x8
    0x29ecda4: mov    rsi,rsp
    0x29ecda7: mov    rdi,rbx
    0x29ecdaa: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ecdaf: mov    rdi,rsp
    0x29ecdb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecdb7: add    rsp,0x40
    0x29ecdbb: pop    rbx
    0x29ecdbc: pop    r14
    0x29ecdbe: pop    r15
    0x29ecdc0: ret
    0x29ecdc1: mov    rbx,rax
    0x29ecdc4: mov    rdi,rsp
    0x29ecdc7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecdcc: mov    rdi,rbx
    0x29ecdcf: call   1f76d40 <_Unwind_Resume@plt>
    0x29ecdd4: mov    rbx,rax
    0x29ecdd7: lea    rdi,[rsp+0x10]
    0x29ecddc: call   1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x29ecde1: mov    rdi,rbx
    0x29ecde4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ecd50);
}

// XP2 pending 0x29ece40
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)>">) {
    /* XP2 assembly
    0x29ece40: push   r15
    0x29ece42: push   r14
    0x29ece44: push   rbx
    0x29ece45: sub    rsp,0x40
    0x29ece49: mov    r14,rsi
    0x29ece4c: mov    rbx,rdi
    0x29ece4f: lea    r15,[rsp+0x10]
    0x29ece54: mov    rdi,r15
    0x29ece57: mov    rsi,rdx
    0x29ece5a: call   1eb9b50 <std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>::function(std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)> const&)@plt>
    0x29ece5f: mov    rdi,rsp
    0x29ece62: mov    rsi,r14
    0x29ece65: mov    rdx,r15
    0x29ece68: call   1e2ae40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>)@plt>
    0x29ece6d: lea    rdi,[rsp+0x10]
    0x29ece72: call   1f13550 <std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>::~function()@plt>
    0x29ece77: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ece7b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ece7f: jae    29ece90
    0x29ece81: mov    rsi,rsp
    0x29ece84: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ece89: add    QWORD PTR [rbx+0x10],0x10
    0x29ece8e: jmp    29ece9f
    0x29ece90: add    rbx,0x8
    0x29ece94: mov    rsi,rsp
    0x29ece97: mov    rdi,rbx
    0x29ece9a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ece9f: mov    rdi,rsp
    0x29ecea2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecea7: add    rsp,0x40
    0x29eceab: pop    rbx
    0x29eceac: pop    r14
    0x29eceae: pop    r15
    0x29eceb0: ret
    0x29eceb1: mov    rbx,rax
    0x29eceb4: mov    rdi,rsp
    0x29eceb7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecebc: mov    rdi,rbx
    0x29ecebf: call   1f76d40 <_Unwind_Resume@plt>
    0x29ecec4: mov    rbx,rax
    0x29ecec7: lea    rdi,[rsp+0x10]
    0x29ececc: call   1f13550 <std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>::~function()@plt>
    0x29eced1: mov    rdi,rbx
    0x29eced4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ece40);
}

// XP2 pending 0x29ecf40
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *)>">) {
    /* XP2 assembly
    0x29ecf40: push   r15
    0x29ecf42: push   r14
    0x29ecf44: push   rbx
    0x29ecf45: sub    rsp,0x40
    0x29ecf49: mov    r14,rsi
    0x29ecf4c: mov    rbx,rdi
    0x29ecf4f: lea    r15,[rsp+0x10]
    0x29ecf54: mov    rdi,r15
    0x29ecf57: mov    rsi,rdx
    0x29ecf5a: call   1fa6ee0 <std::__1::function<void (GameCore::Unit::Instance const*)>::function(std::__1::function<void (GameCore::Unit::Instance const*)> const&)@plt>
    0x29ecf5f: mov    rdi,rsp
    0x29ecf62: mov    rsi,r14
    0x29ecf65: mov    rdx,r15
    0x29ecf68: call   1f576e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance const*)>)@plt>
    0x29ecf6d: lea    rdi,[rsp+0x10]
    0x29ecf72: call   1eab5f0 <std::__1::function<void (GameCore::Unit::Instance const*)>::~function()@plt>
    0x29ecf77: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ecf7b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ecf7f: jae    29ecf90
    0x29ecf81: mov    rsi,rsp
    0x29ecf84: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ecf89: add    QWORD PTR [rbx+0x10],0x10
    0x29ecf8e: jmp    29ecf9f
    0x29ecf90: add    rbx,0x8
    0x29ecf94: mov    rsi,rsp
    0x29ecf97: mov    rdi,rbx
    0x29ecf9a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ecf9f: mov    rdi,rsp
    0x29ecfa2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecfa7: add    rsp,0x40
    0x29ecfab: pop    rbx
    0x29ecfac: pop    r14
    0x29ecfae: pop    r15
    0x29ecfb0: ret
    0x29ecfb1: mov    rbx,rax
    0x29ecfb4: mov    rdi,rsp
    0x29ecfb7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecfbc: mov    rdi,rbx
    0x29ecfbf: call   1f76d40 <_Unwind_Resume@plt>
    0x29ecfc4: mov    rbx,rax
    0x29ecfc7: lea    rdi,[rsp+0x10]
    0x29ecfcc: call   1eab5f0 <std::__1::function<void (GameCore::Unit::Instance const*)>::~function()@plt>
    0x29ecfd1: mov    rdi,rbx
    0x29ecfd4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ecf40);
}

// XP2 pending 0x29ed080
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)>">) {
    /* XP2 assembly
    0x29ed080: push   r15
    0x29ed082: push   r14
    0x29ed084: push   rbx
    0x29ed085: sub    rsp,0x70
    0x29ed089: mov    r14,rsi
    0x29ed08c: mov    rbx,rdi
    0x29ed08f: lea    r15,[rsp+0x40]
    0x29ed094: mov    rdi,r15
    0x29ed097: mov    rsi,rdx
    0x29ed09a: call   1e3e1f0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)> const&)@plt>
    0x29ed09f: lea    rdi,[rsp+0x10]
    0x29ed0a4: mov    rsi,r15
    0x29ed0a7: call   1e3f2b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::function<std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)>, void>(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)>)@plt>
    0x29ed0ac: mov    rdi,rsp
    0x29ed0af: lea    rdx,[rsp+0x10]
    0x29ed0b4: mov    rsi,r14
    0x29ed0b7: call   1f05340 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>)@plt>
    0x29ed0bc: lea    rdi,[rsp+0x10]
    0x29ed0c1: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x29ed0c6: lea    rdi,[rsp+0x40]
    0x29ed0cb: call   1f9d7d0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)>::~function()@plt>
    0x29ed0d0: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ed0d4: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ed0d8: jae    29ed0e9
    0x29ed0da: mov    rsi,rsp
    0x29ed0dd: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ed0e2: add    QWORD PTR [rbx+0x10],0x10
    0x29ed0e7: jmp    29ed0f8
    0x29ed0e9: add    rbx,0x8
    0x29ed0ed: mov    rsi,rsp
    0x29ed0f0: mov    rdi,rbx
    0x29ed0f3: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ed0f8: mov    rdi,rsp
    0x29ed0fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed100: add    rsp,0x70
    0x29ed104: pop    rbx
    0x29ed105: pop    r14
    0x29ed107: pop    r15
    0x29ed109: ret
    0x29ed10a: mov    rbx,rax
    0x29ed10d: mov    rdi,rsp
    0x29ed110: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed115: mov    rdi,rbx
    0x29ed118: call   1f76d40 <_Unwind_Resume@plt>
    0x29ed11d: mov    rbx,rax
    0x29ed120: lea    rdi,[rsp+0x10]
    0x29ed125: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x29ed12a: jmp    29ed12f
    0x29ed12c: mov    rbx,rax
    0x29ed12f: lea    rdi,[rsp+0x40]
    0x29ed134: call   1f9d7d0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)>::~function()@plt>
    0x29ed139: mov    rdi,rbx
    0x29ed13c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ed080);
}

// XP2 pending 0x29ed1c0
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)>">) {
    /* XP2 assembly
    0x29ed1c0: push   r15
    0x29ed1c2: push   r14
    0x29ed1c4: push   rbx
    0x29ed1c5: sub    rsp,0x70
    0x29ed1c9: mov    r14,rsi
    0x29ed1cc: mov    rbx,rdi
    0x29ed1cf: lea    r15,[rsp+0x40]
    0x29ed1d4: mov    rdi,r15
    0x29ed1d7: mov    rsi,rdx
    0x29ed1da: call   1f86540 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)> const&)@plt>
    0x29ed1df: lea    rdi,[rsp+0x10]
    0x29ed1e4: mov    rsi,r15
    0x29ed1e7: call   1ecd1f0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::function<std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>, void>(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>)@plt>
    0x29ed1ec: mov    rdi,rsp
    0x29ed1ef: lea    rdx,[rsp+0x10]
    0x29ed1f4: mov    rsi,r14
    0x29ed1f7: call   1fb2bc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>)@plt>
    0x29ed1fc: lea    rdi,[rsp+0x10]
    0x29ed201: call   1e465c0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::~function()@plt>
    0x29ed206: lea    rdi,[rsp+0x40]
    0x29ed20b: call   1f81c40 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::~function()@plt>
    0x29ed210: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ed214: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ed218: jae    29ed229
    0x29ed21a: mov    rsi,rsp
    0x29ed21d: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ed222: add    QWORD PTR [rbx+0x10],0x10
    0x29ed227: jmp    29ed238
    0x29ed229: add    rbx,0x8
    0x29ed22d: mov    rsi,rsp
    0x29ed230: mov    rdi,rbx
    0x29ed233: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ed238: mov    rdi,rsp
    0x29ed23b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed240: add    rsp,0x70
    0x29ed244: pop    rbx
    0x29ed245: pop    r14
    0x29ed247: pop    r15
    0x29ed249: ret
    0x29ed24a: mov    rbx,rax
    0x29ed24d: mov    rdi,rsp
    0x29ed250: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed255: mov    rdi,rbx
    0x29ed258: call   1f76d40 <_Unwind_Resume@plt>
    0x29ed25d: mov    rbx,rax
    0x29ed260: lea    rdi,[rsp+0x10]
    0x29ed265: call   1e465c0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::~function()@plt>
    0x29ed26a: jmp    29ed26f
    0x29ed26c: mov    rbx,rax
    0x29ed26f: lea    rdi,[rsp+0x40]
    0x29ed274: call   1f81c40 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::~function()@plt>
    0x29ed279: mov    rdi,rbx
    0x29ed27c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ed1c0);
}

// XP2 pending 0x29ed300
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)>">) {
    /* XP2 assembly
    0x29ed300: push   r15
    0x29ed302: push   r14
    0x29ed304: push   rbx
    0x29ed305: sub    rsp,0x40
    0x29ed309: mov    r14,rsi
    0x29ed30c: mov    rbx,rdi
    0x29ed30f: lea    r15,[rsp+0x10]
    0x29ed314: mov    rdi,r15
    0x29ed317: mov    rsi,rdx
    0x29ed31a: call   1e5f050 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>::function(std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)> const&)@plt>
    0x29ed31f: mov    rdi,rsp
    0x29ed322: mov    rsi,r14
    0x29ed325: mov    rdx,r15
    0x29ed328: call   1f0d0d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>)@plt>
    0x29ed32d: lea    rdi,[rsp+0x10]
    0x29ed332: call   1f92440 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>::~function()@plt>
    0x29ed337: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ed33b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ed33f: jae    29ed350
    0x29ed341: mov    rsi,rsp
    0x29ed344: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ed349: add    QWORD PTR [rbx+0x10],0x10
    0x29ed34e: jmp    29ed35f
    0x29ed350: add    rbx,0x8
    0x29ed354: mov    rsi,rsp
    0x29ed357: mov    rdi,rbx
    0x29ed35a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ed35f: mov    rdi,rsp
    0x29ed362: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed367: add    rsp,0x40
    0x29ed36b: pop    rbx
    0x29ed36c: pop    r14
    0x29ed36e: pop    r15
    0x29ed370: ret
    0x29ed371: mov    rbx,rax
    0x29ed374: mov    rdi,rsp
    0x29ed377: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed37c: mov    rdi,rbx
    0x29ed37f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ed384: mov    rbx,rax
    0x29ed387: lea    rdi,[rsp+0x10]
    0x29ed38c: call   1f92440 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>::~function()@plt>
    0x29ed391: mov    rdi,rbx
    0x29ed394: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ed300);
}

// XP2 pending 0x29ed3f0
void IHistoricMomentDispatcher::Listen(xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, xp2::Type<"std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)>"> slot, xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)>">) {
    /* XP2 assembly
    0x29ed3f0: push   r15
    0x29ed3f2: push   r14
    0x29ed3f4: push   rbx
    0x29ed3f5: sub    rsp,0x40
    0x29ed3f9: mov    r14,rsi
    0x29ed3fc: mov    rbx,rdi
    0x29ed3ff: lea    r15,[rsp+0x10]
    0x29ed404: mov    rdi,r15
    0x29ed407: mov    rsi,rdx
    0x29ed40a: call   1e66550 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>::function(std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)> const&)@plt>
    0x29ed40f: mov    rdi,rsp
    0x29ed412: mov    rsi,r14
    0x29ed415: mov    rdx,r15
    0x29ed418: call   1ed23e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>)@plt>
    0x29ed41d: lea    rdi,[rsp+0x10]
    0x29ed422: call   1f96ad0 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>::~function()@plt>
    0x29ed427: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ed42b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ed42f: jae    29ed440
    0x29ed431: mov    rsi,rsp
    0x29ed434: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ed439: add    QWORD PTR [rbx+0x10],0x10
    0x29ed43e: jmp    29ed44f
    0x29ed440: add    rbx,0x8
    0x29ed444: mov    rsi,rsp
    0x29ed447: mov    rdi,rbx
    0x29ed44a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ed44f: mov    rdi,rsp
    0x29ed452: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed457: add    rsp,0x40
    0x29ed45b: pop    rbx
    0x29ed45c: pop    r14
    0x29ed45e: pop    r15
    0x29ed460: ret
    0x29ed461: mov    rbx,rax
    0x29ed464: mov    rdi,rsp
    0x29ed467: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed46c: mov    rdi,rbx
    0x29ed46f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ed474: mov    rbx,rax
    0x29ed477: lea    rdi,[rsp+0x10]
    0x29ed47c: call   1f96ad0 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>::~function()@plt>
    0x29ed481: mov    rdi,rbx
    0x29ed484: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ed3f0);
}

// XP2 pending 0x29ed4f0
void IHistoricMomentDispatcher::Shutdown() {
    /* XP2 assembly
    0x29ed4f0: push   r14
    0x29ed4f2: push   rbx
    0x29ed4f3: push   rax
    0x29ed4f4: mov    rbx,QWORD PTR [rdi+0x8]
    0x29ed4f8: mov    r14,QWORD PTR [rdi+0x10]
    0x29ed4fc: cmp    rbx,r14
    0x29ed4ff: je     29ed521
    0x29ed501: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x29ed510: mov    rdi,rbx
    0x29ed513: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x29ed518: add    rbx,0x10
    0x29ed51c: cmp    r14,rbx
    0x29ed51f: jne    29ed510
    0x29ed521: add    rsp,0x8
    0x29ed525: pop    rbx
    0x29ed526: pop    r14
    0x29ed528: ret
    */
    xp2::unimplemented(0x29ed4f0);
}

// XP2 pending 0x29ed790
// XP2 pending 0x29eda10
IHistoricMomentDispatcher::~IHistoricMomentDispatcher() {
    /* XP2 assembly
    0x29ed790: mov    rax,QWORD PTR [rip+0x1129c79]        # 3b17410 <vtable for GameCore::Game::History::IHistoricMomentDispatcher+0x45d68>
    0x29ed797: add    rax,0x10
    0x29ed79b: mov    QWORD PTR [rdi],rax
    0x29ed79e: add    rdi,0x8
    0x29ed7a2: jmp    1f986f0 <std::__1::__vector_base<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::~__vector_base()@plt>
    */
    /* XP2 assembly
    0x29eda10: ud2
    */
    xp2::unimplemented(0x29ed790);
}

// XP2 pending 0x29ee6a0
IHistoricMomentDispatcher::IHistoricMomentDispatcher() {
    /* XP2 assembly
    0x29ee6a0: mov    rax,QWORD PTR [rip+0x1128d69]        # 3b17410 <vtable for GameCore::Game::History::IHistoricMomentDispatcher+0x45d68>
    0x29ee6a7: add    rax,0x10
    0x29ee6ab: mov    QWORD PTR [rdi],rax
    0x29ee6ae: xorps  xmm0,xmm0
    0x29ee6b1: movups XMMWORD PTR [rdi+0x8],xmm0
    0x29ee6b5: mov    QWORD PTR [rdi+0x18],0x0
    0x29ee6bd: ret
    */
    xp2::unimplemented(0x29ee6a0);
}

} // namespace xp2::GameCore::Game::History
