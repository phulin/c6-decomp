#include "xp2/GameCore/Message/SignalBase/CollectorInvocation.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::Message::SignalBase {

// XP2 pending 0x2026e50
bool CollectorInvocation<xp2::Type<"GameCore::Message::CollectorOr<bool>, bool (GameCore::AI::Control::ControlPriority)">>::Invoke(xp2::Type<"GameCore::Message::CollectorOr<bool>"> & collector, const xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> & cbf, GameCore::AI::Control::ControlPriority args) {
    /* XP2 assembly
    0x2026e50: push   rbx
    0x2026e51: mov    rbx,rsi
    0x2026e54: mov    rdi,rdx
    0x2026e57: mov    esi,ecx
    0x2026e59: call   1f51110 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::operator()(GameCore::AI::Control::ControlPriority) const@plt>
    0x2026e5e: movzx  esi,al
    0x2026e61: mov    rdi,rbx
    0x2026e64: pop    rbx
    0x2026e65: jmp    1f81630 <GameCore::Message::CollectorOr<bool>::operator()(bool)@plt>
    */
    xp2::unimplemented(0x2026e50);
}

// XP2 pending 0x20271e0
bool CollectorInvocation<xp2::Type<"GameCore::Message::CollectorOr<bool>, bool (GameCore::AI::Control::Handle &)">>::Invoke(xp2::Type<"GameCore::Message::CollectorOr<bool>"> & collector, const xp2::Type<"std::__1::function<bool (GameCore::AI::Control::Handle &)>"> & cbf, GameCore::AI::Control::Handle & args) {
    /* XP2 assembly
    0x20271e0: push   rbx
    0x20271e1: mov    rbx,rsi
    0x20271e4: mov    rdi,rdx
    0x20271e7: mov    rsi,rcx
    0x20271ea: call   1e1a340 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::operator()(GameCore::AI::Control::Handle&) const@plt>
    0x20271ef: movzx  esi,al
    0x20271f2: mov    rdi,rbx
    0x20271f5: pop    rbx
    0x20271f6: jmp    1f81630 <GameCore::Message::CollectorOr<bool>::operator()(bool)@plt>
    */
    xp2::unimplemented(0x20271e0);
}

// XP2 pending 0x21c16a0
bool CollectorInvocation<xp2::Type<"GameCore::Message::CollectorOr<bool>, bool (GameCore::UnitTypes)">>::Invoke(xp2::Type<"GameCore::Message::CollectorOr<bool>"> & collector, const xp2::Type<"std::__1::function<bool (GameCore::UnitTypes)>"> & cbf, GameCore::UnitTypes args) {
    /* XP2 assembly
    0x21c16a0: push   rbx
    0x21c16a1: mov    rbx,rsi
    0x21c16a4: mov    rdi,rdx
    0x21c16a7: mov    esi,ecx
    0x21c16a9: call   1e9b6f0 <std::__1::function<bool (GameCore::UnitTypes)>::operator()(GameCore::UnitTypes) const@plt>
    0x21c16ae: movzx  esi,al
    0x21c16b1: mov    rdi,rbx
    0x21c16b4: pop    rbx
    0x21c16b5: jmp    1f81630 <GameCore::Message::CollectorOr<bool>::operator()(bool)@plt>
    */
    xp2::unimplemented(0x21c16a0);
}

// XP2 pending 0x243f570
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void ()">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void ()>"> & cbf) {
    /* XP2 assembly
    0x243f570: push   rbx
    0x243f571: mov    rbx,rsi
    0x243f574: mov    rdi,rdx
    0x243f577: call   1e645e0 <std::__1::function<void ()>::operator()() const@plt>
    0x243f57c: mov    rdi,rbx
    0x243f57f: pop    rbx
    0x243f580: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x243f570);
}

// XP2 pending 0x2053290
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)>"> & cbf, GameCore::AI::AiEvent args, GameCore::AI::GameModifierAnalysis * args2) {
    /* XP2 assembly
    0x2053290: push   rbx
    0x2053291: mov    rbx,rsi
    0x2053294: mov    rdi,rdx
    0x2053297: mov    esi,ecx
    0x2053299: mov    rdx,r8
    0x205329c: call   1e24210 <std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>::operator()(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*) const@plt>
    0x20532a1: mov    rdi,rbx
    0x20532a4: pop    rbx
    0x20532a5: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2053290);
}

// XP2 pending 0x2027070
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::Control::ControlPriority)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority)>"> & cbf, GameCore::AI::Control::ControlPriority args) {
    /* XP2 assembly
    0x2027070: push   rbx
    0x2027071: mov    rbx,rsi
    0x2027074: mov    rdi,rdx
    0x2027077: mov    esi,ecx
    0x2027079: call   1e10190 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::operator()(GameCore::AI::Control::ControlPriority) const@plt>
    0x202707e: mov    rdi,rbx
    0x2027081: pop    rbx
    0x2027082: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2027070);
}

// XP2 pending 0x283e020
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *)>"> & cbf, GameCore::Barbarian::Instance * args) {
    /* XP2 assembly
    0x283e020: push   rbx
    0x283e021: mov    rbx,rsi
    0x283e024: mov    rdi,rdx
    0x283e027: mov    rsi,rcx
    0x283e02a: call   1e8dac0 <std::__1::function<void (GameCore::Barbarian::Instance*)>::operator()(GameCore::Barbarian::Instance*) const@plt>
    0x283e02f: mov    rdi,rbx
    0x283e032: pop    rbx
    0x283e033: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x283e020);
}

// XP2 pending 0x263f7c0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes)>"> & cbf, GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args2) {
    /* XP2 assembly
    0x263f7c0: push   rbx
    0x263f7c1: mov    rbx,rsi
    0x263f7c4: mov    rdi,rdx
    0x263f7c7: mov    rsi,rcx
    0x263f7ca: mov    edx,r8d
    0x263f7cd: call   1f37460 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes)>::operator()(GameCore::Barbarian::Instance*, GameCore::PlayerTypes) const@plt>
    0x263f7d2: mov    rdi,rbx
    0x263f7d5: pop    rbx
    0x263f7d6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x263f7c0);
}

// XP2 pending 0x26a6310
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes)>"> & cbf, GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args2, GameCore::PlayerTypes args3) {
    /* XP2 assembly
    0x26a6310: push   rbx
    0x26a6311: mov    rbx,rsi
    0x26a6314: mov    rdi,rdx
    0x26a6317: mov    rsi,rcx
    0x26a631a: mov    edx,r8d
    0x26a631d: mov    ecx,r9d
    0x26a6320: call   1f9e300 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)>::operator()(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x26a6325: mov    rdi,rbx
    0x26a6328: pop    rbx
    0x26a6329: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x26a6310);
}

// XP2 pending 0x26a58d0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes)>"> & cbf, GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args2, GameCore::UnitTypes args3) {
    /* XP2 assembly
    0x26a58d0: push   rbx
    0x26a58d1: mov    rbx,rsi
    0x26a58d4: mov    rdi,rdx
    0x26a58d7: mov    rsi,rcx
    0x26a58da: mov    edx,r8d
    0x26a58dd: mov    ecx,r9d
    0x26a58e0: call   1eaaee0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes)>::operator()(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes) const@plt>
    0x26a58e5: mov    rdi,rbx
    0x26a58e8: pop    rbx
    0x26a58e9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x26a58d0);
}

// XP2 pending 0x282c210
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::TechTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::TechTypes)>"> & cbf, GameCore::Barbarian::Instance * args, GameCore::TechTypes args2) {
    /* XP2 assembly
    0x282c210: push   rbx
    0x282c211: mov    rbx,rsi
    0x282c214: mov    rdi,rdx
    0x282c217: mov    rsi,rcx
    0x282c21a: mov    edx,r8d
    0x282c21d: call   1f038a0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::TechTypes)>::operator()(GameCore::Barbarian::Instance*, GameCore::TechTypes) const@plt>
    0x282c222: mov    rdi,rbx
    0x282c225: pop    rbx
    0x282c226: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x282c210);
}

// XP2 pending 0x26a6b70
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes)>"> & cbf, GameCore::Barbarian::Instance * args, GameCore::Unit::Instance * args2, GameCore::PlayerTypes args3) {
    /* XP2 assembly
    0x26a6b70: push   rbx
    0x26a6b71: mov    rbx,rsi
    0x26a6b74: mov    rdi,rdx
    0x26a6b77: mov    rsi,rcx
    0x26a6b7a: mov    rdx,r8
    0x26a6b7d: mov    ecx,r9d
    0x26a6b80: call   1e78ab0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes)>::operator()(GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes) const@plt>
    0x26a6b85: mov    rdi,rbx
    0x26a6b88: pop    rbx
    0x26a6b89: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x26a6b70);
}

// XP2 pending 0x263f2c0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::UnitTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes)>"> & cbf, GameCore::Barbarian::Instance * args, GameCore::UnitTypes args2) {
    /* XP2 assembly
    0x263f2c0: push   rbx
    0x263f2c1: mov    rbx,rsi
    0x263f2c4: mov    rdi,rdx
    0x263f2c7: mov    rsi,rcx
    0x263f2ca: mov    edx,r8d
    0x263f2cd: call   1ed80d0 <std::__1::function<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes)>::operator()(GameCore::Barbarian::Instance*, GameCore::UnitTypes) const@plt>
    0x263f2d2: mov    rdi,rbx
    0x263f2d5: pop    rbx
    0x263f2d6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x263f2c0);
}

// XP2 pending 0x282c290
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, int)>"> & cbf, GameCore::Barbarian::Instance * args, int args2) {
    /* XP2 assembly
    0x282c290: push   rbx
    0x282c291: mov    rbx,rsi
    0x282c294: mov    rdi,rdx
    0x282c297: mov    rsi,rcx
    0x282c29a: mov    edx,r8d
    0x282c29d: call   1e2c540 <std::__1::function<void (GameCore::Barbarian::Instance*, int)>::operator()(GameCore::Barbarian::Instance*, int) const@plt>
    0x282c2a2: mov    rdi,rbx
    0x282c2a5: pop    rbx
    0x282c2a6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x282c290);
}

// XP2 pending 0x26b3830
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *)>"> & cbf, GameCore::BarbarianNameTypes args, const GameCore::City::Instance * args2) {
    /* XP2 assembly
    0x26b3830: push   rbx
    0x26b3831: mov    rbx,rsi
    0x26b3834: mov    rdi,rdx
    0x26b3837: mov    esi,ecx
    0x26b3839: mov    rdx,r8
    0x26b383c: call   1e6e880 <std::__1::function<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*)>::operator()(GameCore::BarbarianNameTypes, GameCore::City::Instance const*) const@plt>
    0x26b3841: mov    rdi,rbx
    0x26b3844: pop    rbx
    0x26b3845: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x26b3830);
}

// XP2 pending 0x2862130
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::BuildingTypes, unsigned int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::BuildingTypes, unsigned int)>"> & cbf, GameCore::BuildingTypes args, unsigned int args2) {
    /* XP2 assembly
    0x2862130: push   rbx
    0x2862131: mov    rbx,rsi
    0x2862134: mov    rdi,rdx
    0x2862137: mov    esi,ecx
    0x2862139: mov    edx,r8d
    0x286213c: call   1e02c40 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)>::operator()(GameCore::BuildingTypes, unsigned int) const@plt>
    0x2862141: mov    rdi,rbx
    0x2862144: pop    rbx
    0x2862145: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2862130);
}

// XP2 pending 0x287ebe0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *)>"> & cbf, GameCore::City::Instance * args) {
    /* XP2 assembly
    0x287ebe0: push   rbx
    0x287ebe1: mov    rbx,rsi
    0x287ebe4: mov    rdi,rdx
    0x287ebe7: mov    rsi,rcx
    0x287ebea: call   1f7b180 <std::__1::function<void (GameCore::City::Instance*)>::operator()(GameCore::City::Instance*) const@plt>
    0x287ebef: mov    rdi,rbx
    0x287ebf2: pop    rbx
    0x287ebf3: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x287ebe0);
}

// XP2 pending 0x2a1ae30
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes)>"> & cbf, GameCore::City::Instance * args, GameCore::BeliefTypes args2, GameCore::BeliefTypes args3) {
    /* XP2 assembly
    0x2a1ae30: push   rbx
    0x2a1ae31: mov    rbx,rsi
    0x2a1ae34: mov    rdi,rdx
    0x2a1ae37: mov    rsi,rcx
    0x2a1ae3a: mov    edx,r8d
    0x2a1ae3d: mov    ecx,r9d
    0x2a1ae40: call   1fa5fa0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BeliefTypes, GameCore::BeliefTypes)>::operator()(GameCore::City::Instance*, GameCore::BeliefTypes, GameCore::BeliefTypes) const@plt>
    0x2a1ae45: mov    rdi,rbx
    0x2a1ae48: pop    rbx
    0x2a1ae49: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a1ae30);
}

// XP2 pending 0x2862000
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BuildingTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes)>"> & cbf, GameCore::City::Instance * args, GameCore::BuildingTypes args2) {
    /* XP2 assembly
    0x2862000: push   rbx
    0x2862001: mov    rbx,rsi
    0x2862004: mov    rdi,rdx
    0x2862007: mov    rsi,rcx
    0x286200a: mov    edx,r8d
    0x286200d: call   1e7baa0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes)>::operator()(GameCore::City::Instance*, GameCore::BuildingTypes) const@plt>
    0x2862012: mov    rdi,rbx
    0x2862015: pop    rbx
    0x2862016: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2862000);
}

// XP2 pending 0x2862080
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)>"> & cbf, GameCore::City::Instance * args, GameCore::BuildingTypes args2, int args3, bool args4) {
    /* XP2 assembly
    0x2862080: push   rbx
    0x2862081: mov    rbx,rsi
    0x2862084: movzx  eax,BYTE PTR [rsp+0x10]
    0x2862089: mov    rdi,rdx
    0x286208c: mov    rsi,rcx
    0x286208f: mov    edx,r8d
    0x2862092: mov    ecx,r9d
    0x2862095: mov    r8d,eax
    0x2862098: call   1ec8480 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::operator()(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool) const@plt>
    0x286209d: mov    rdi,rbx
    0x28620a0: pop    rbx
    0x28620a1: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2862080);
}

// XP2 pending 0x2a64bd0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ContinentTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::ContinentTypes)>"> & cbf, GameCore::City::Instance * args, GameCore::ContinentTypes args2) {
    /* XP2 assembly
    0x2a64bd0: push   rbx
    0x2a64bd1: mov    rbx,rsi
    0x2a64bd4: mov    rdi,rdx
    0x2a64bd7: mov    rsi,rcx
    0x2a64bda: mov    edx,r8d
    0x2a64bdd: call   1ef65a0 <std::__1::function<void (GameCore::City::Instance*, GameCore::ContinentTypes)>::operator()(GameCore::City::Instance*, GameCore::ContinentTypes) const@plt>
    0x2a64be2: mov    rdi,rbx
    0x2a64be5: pop    rbx
    0x2a64be6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a64bd0);
}

// XP2 pending 0x26547a0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::GreatWorkTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::GreatWorkTypes)>"> & cbf, GameCore::City::Instance * args, GameCore::GreatWorkTypes args2) {
    /* XP2 assembly
    0x26547a0: push   rbx
    0x26547a1: mov    rbx,rsi
    0x26547a4: mov    rdi,rdx
    0x26547a7: mov    rsi,rcx
    0x26547aa: mov    edx,r8d
    0x26547ad: call   1eb9240 <std::__1::function<void (GameCore::City::Instance*, GameCore::GreatWorkTypes)>::operator()(GameCore::City::Instance*, GameCore::GreatWorkTypes) const@plt>
    0x26547b2: mov    rdi,rbx
    0x26547b5: pop    rbx
    0x26547b6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x26547a0);
}

// XP2 pending 0x2c0e970
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::Player::Instance &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::Player::Instance &)>"> & cbf, GameCore::City::Instance * args, GameCore::Player::Instance & args2) {
    /* XP2 assembly
    0x2c0e970: push   rbx
    0x2c0e971: mov    rbx,rsi
    0x2c0e974: mov    rdi,rdx
    0x2c0e977: mov    rsi,rcx
    0x2c0e97a: mov    rdx,r8
    0x2c0e97d: call   1f34700 <std::__1::function<void (GameCore::City::Instance*, GameCore::Player::Instance&)>::operator()(GameCore::City::Instance*, GameCore::Player::Instance&) const@plt>
    0x2c0e982: mov    rdi,rbx
    0x2c0e985: pop    rbx
    0x2c0e986: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2c0e970);
}

// XP2 pending 0x2862310
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ProjectTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::ProjectTypes)>"> & cbf, GameCore::City::Instance * args, GameCore::ProjectTypes args2) {
    /* XP2 assembly
    0x2862310: push   rbx
    0x2862311: mov    rbx,rsi
    0x2862314: mov    rdi,rdx
    0x2862317: mov    rsi,rcx
    0x286231a: mov    edx,r8d
    0x286231d: call   1f711f0 <std::__1::function<void (GameCore::City::Instance*, GameCore::ProjectTypes)>::operator()(GameCore::City::Instance*, GameCore::ProjectTypes) const@plt>
    0x2862322: mov    rdi,rbx
    0x2862325: pop    rbx
    0x2862326: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2862310);
}

// XP2 pending 0x28c6080
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)>"> & cbf, GameCore::City::Instance * args, GameCore::ReligionTypes args2, GameCore::ReligionTypes args3) {
    /* XP2 assembly
    0x28c6080: push   rbx
    0x28c6081: mov    rbx,rsi
    0x28c6084: mov    rdi,rdx
    0x28c6087: mov    rsi,rcx
    0x28c608a: mov    edx,r8d
    0x28c608d: mov    ecx,r9d
    0x28c6090: call   1e10db0 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::operator()(GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes) const@plt>
    0x28c6095: mov    rdi,rbx
    0x28c6098: pop    rbx
    0x28c6099: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28c6080);
}

// XP2 pending 0x2a64a60
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, bool)>"> & cbf, GameCore::City::Instance * args, bool args2) {
    /* XP2 assembly
    0x2a64a60: push   rbx
    0x2a64a61: mov    rbx,rsi
    0x2a64a64: mov    rdi,rdx
    0x2a64a67: mov    rsi,rcx
    0x2a64a6a: mov    edx,r8d
    0x2a64a6d: call   1eb4170 <std::__1::function<void (GameCore::City::Instance*, bool)>::operator()(GameCore::City::Instance*, bool) const@plt>
    0x2a64a72: mov    rdi,rbx
    0x2a64a75: pop    rbx
    0x2a64a76: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a64a60);
}

// XP2 pending 0x281fe10
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)>"> & cbf, GameCore::City::Instance * args, const GameCore::Map::Plot::Instance * args2, GameCore::WMDTypes args3) {
    /* XP2 assembly
    0x281fe10: push   rbx
    0x281fe11: mov    rbx,rsi
    0x281fe14: mov    rdi,rdx
    0x281fe17: mov    rsi,rcx
    0x281fe1a: mov    rdx,r8
    0x281fe1d: mov    ecx,r9d
    0x281fe20: call   1e49760 <std::__1::function<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::operator()(GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes) const@plt>
    0x281fe25: mov    rdi,rbx
    0x281fe28: pop    rbx
    0x281fe29: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x281fe10);
}

// XP2 pending 0x2a9a660
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::CivicTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::CivicTypes)>"> & cbf, GameCore::CivicTypes args) {
    /* XP2 assembly
    0x2a9a660: push   rbx
    0x2a9a661: mov    rbx,rsi
    0x2a9a664: mov    rdi,rdx
    0x2a9a667: mov    esi,ecx
    0x2a9a669: call   1e0afd0 <std::__1::function<void (GameCore::CivicTypes)>::operator()(GameCore::CivicTypes) const@plt>
    0x2a9a66e: mov    rdi,rbx
    0x2a9a671: pop    rbx
    0x2a9a672: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a9a660);
}

// XP2 pending 0x29a71f0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::CommemorationTypes, GameCore::PlayerTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::CommemorationTypes, GameCore::PlayerTypes)>"> & cbf, GameCore::CommemorationTypes args, GameCore::PlayerTypes args2) {
    /* XP2 assembly
    0x29a71f0: push   rbx
    0x29a71f1: mov    rbx,rsi
    0x29a71f4: mov    rdi,rdx
    0x29a71f7: mov    esi,ecx
    0x29a71f9: mov    edx,r8d
    0x29a71fc: call   1f56890 <std::__1::function<void (GameCore::CommemorationTypes, GameCore::PlayerTypes)>::operator()(GameCore::CommemorationTypes, GameCore::PlayerTypes) const@plt>
    0x29a7201: mov    rdi,rbx
    0x29a7204: pop    rbx
    0x29a7205: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x29a71f0);
}

// XP2 pending 0x29ff440
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Configuration::MapSourceTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Configuration::MapSourceTypes)>"> & cbf, GameCore::Configuration::MapSourceTypes args) {
    /* XP2 assembly
    0x29ff440: push   rbx
    0x29ff441: mov    rbx,rsi
    0x29ff444: mov    rdi,rdx
    0x29ff447: mov    esi,ecx
    0x29ff449: call   1fa7f10 <std::__1::function<void (GameCore::Configuration::MapSourceTypes)>::operator()(GameCore::Configuration::MapSourceTypes) const@plt>
    0x29ff44e: mov    rdi,rbx
    0x29ff451: pop    rbx
    0x29ff452: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x29ff440);
}

// XP2 pending 0x2c545a0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Congress::Manager &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Congress::Manager &)>"> & cbf, GameCore::Congress::Manager & args) {
    /* XP2 assembly
    0x2c545a0: push   rbx
    0x2c545a1: mov    rbx,rsi
    0x2c545a4: mov    rdi,rdx
    0x2c545a7: mov    rsi,rcx
    0x2c545aa: call   1f6f240 <std::__1::function<void (GameCore::Congress::Manager&)>::operator()(GameCore::Congress::Manager&) const@plt>
    0x2c545af: mov    rdi,rbx
    0x2c545b2: pop    rbx
    0x2c545b3: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2c545a0);
}

// XP2 pending 0x2c54e70
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)>"> & cbf, GameCore::Congress::Manager & args, const GameCore::Congress::Resolution & args2, GameCore::PlayerTypes args3) {
    /* XP2 assembly
    0x2c54e70: push   rbx
    0x2c54e71: mov    rbx,rsi
    0x2c54e74: mov    rdi,rdx
    0x2c54e77: mov    rsi,rcx
    0x2c54e7a: mov    rdx,r8
    0x2c54e7d: mov    ecx,r9d
    0x2c54e80: call   1e840d0 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>::operator()(GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes) const@plt>
    0x2c54e85: mov    rdi,rbx
    0x2c54e88: pop    rbx
    0x2c54e89: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2c54e70);
}

// XP2 pending 0x2887020
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::District::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::District::Instance *)>"> & cbf, GameCore::District::Instance * args) {
    /* XP2 assembly
    0x2887020: push   rbx
    0x2887021: mov    rbx,rsi
    0x2887024: mov    rdi,rdx
    0x2887027: mov    rsi,rcx
    0x288702a: call   1e62600 <std::__1::function<void (GameCore::District::Instance*)>::operator()(GameCore::District::Instance*) const@plt>
    0x288702f: mov    rdi,rbx
    0x2887032: pop    rbx
    0x2887033: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2887020);
}

// XP2 pending 0x2929b50
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::District::Instance *, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::District::Instance *, bool)>"> & cbf, GameCore::District::Instance * args, bool args2) {
    /* XP2 assembly
    0x2929b50: push   rbx
    0x2929b51: mov    rbx,rsi
    0x2929b54: mov    rdi,rdx
    0x2929b57: mov    rsi,rcx
    0x2929b5a: mov    edx,r8d
    0x2929b5d: call   1e28060 <std::__1::function<void (GameCore::District::Instance*, bool)>::operator()(GameCore::District::Instance*, bool) const@plt>
    0x2929b62: mov    rdi,rbx
    0x2929b65: pop    rbx
    0x2929b66: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2929b50);
}

// XP2 pending 0x2862510
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::DistrictTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::DistrictTypes)>"> & cbf, GameCore::DistrictTypes args) {
    /* XP2 assembly
    0x2862510: push   rbx
    0x2862511: mov    rbx,rsi
    0x2862514: mov    rdi,rdx
    0x2862517: mov    esi,ecx
    0x2862519: call   1e26a70 <std::__1::function<void (GameCore::DistrictTypes)>::operator()(GameCore::DistrictTypes) const@plt>
    0x286251e: mov    rdi,rbx
    0x2862521: pop    rbx
    0x2862522: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2862510);
}

// XP2 pending 0x2929ad0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::DistrictTypes, unsigned int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::DistrictTypes, unsigned int)>"> & cbf, GameCore::DistrictTypes args, unsigned int args2) {
    /* XP2 assembly
    0x2929ad0: push   rbx
    0x2929ad1: mov    rbx,rsi
    0x2929ad4: mov    rdi,rdx
    0x2929ad7: mov    esi,ecx
    0x2929ad9: mov    edx,r8d
    0x2929adc: call   1ea7c30 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)>::operator()(GameCore::DistrictTypes, unsigned int) const@plt>
    0x2929ae1: mov    rdi,rbx
    0x2929ae4: pop    rbx
    0x2929ae5: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2929ad0);
}

// XP2 pending 0x29a7d80
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::EraTypes, GameCore::EraTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>"> & cbf, GameCore::EraTypes args, GameCore::EraTypes args2) {
    /* XP2 assembly
    0x29a7d80: push   rbx
    0x29a7d81: mov    rbx,rsi
    0x29a7d84: mov    rdi,rdx
    0x29a7d87: mov    esi,ecx
    0x29a7d89: mov    edx,r8d
    0x29a7d8c: call   1f685d0 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::operator()(GameCore::EraTypes, GameCore::EraTypes) const@plt>
    0x29a7d91: mov    rdi,rbx
    0x29a7d94: pop    rbx
    0x29a7d95: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x29a7d80);
}

// XP2 pending 0x2696050
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Game::Component::VisualStateSequence, bool &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool &)>"> & cbf, GameCore::Game::Component::VisualStateSequence args, bool & args2) {
    /* XP2 assembly
    0x2696050: push   rbx
    0x2696051: mov    rbx,rsi
    0x2696054: mov    rdi,rdx
    0x2696057: mov    esi,ecx
    0x2696059: mov    rdx,r8
    0x269605c: call   1e9dff0 <std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool&)>::operator()(GameCore::Game::Component::VisualStateSequence, bool&) const@plt>
    0x2696061: mov    rdi,rbx
    0x2696064: pop    rbx
    0x2696065: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2696050);
}

// XP2 pending 0x263f040
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *)>"> & cbf, GameCore::ImprovementTypes args, const GameCore::Unit::Instance * args2) {
    /* XP2 assembly
    0x263f040: push   rbx
    0x263f041: mov    rbx,rsi
    0x263f044: mov    rdi,rdx
    0x263f047: mov    esi,ecx
    0x263f049: mov    rdx,r8
    0x263f04c: call   1f700f0 <std::__1::function<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*)>::operator()(GameCore::ImprovementTypes, GameCore::Unit::Instance const*) const@plt>
    0x263f051: mov    rdi,rbx
    0x263f054: pop    rbx
    0x263f055: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x263f040);
}

// XP2 pending 0x2a4d1a0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Map::Instance *)>"> & cbf, GameCore::Map::Instance * args) {
    /* XP2 assembly
    0x2a4d1a0: push   rbx
    0x2a4d1a1: mov    rbx,rsi
    0x2a4d1a4: mov    rdi,rdx
    0x2a4d1a7: mov    rsi,rcx
    0x2a4d1aa: call   1ef3b30 <std::__1::function<void (GameCore::Map::Instance*)>::operator()(GameCore::Map::Instance*) const@plt>
    0x2a4d1af: mov    rdi,rbx
    0x2a4d1b2: pop    rbx
    0x2a4d1b3: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a4d1a0);
}

// XP2 pending 0x2d19de0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)>"> & cbf, GameCore::Map::Plot::Instance * args, GameCore::FeatureTypes args2) {
    /* XP2 assembly
    0x2d19de0: push   rbx
    0x2d19de1: mov    rbx,rsi
    0x2d19de4: mov    rdi,rdx
    0x2d19de7: mov    rsi,rcx
    0x2d19dea: mov    edx,r8d
    0x2d19ded: call   1ee9770 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>::operator()(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes) const@plt>
    0x2d19df2: mov    rdi,rbx
    0x2d19df5: pop    rbx
    0x2d19df6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2d19de0);
}

// XP2 pending 0x2a3e6d0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)>"> & cbf, GameCore::Map::Plot::Instance * args, GameCore::ImprovementTypes args2) {
    /* XP2 assembly
    0x2a3e6d0: push   rbx
    0x2a3e6d1: mov    rbx,rsi
    0x2a3e6d4: mov    rdi,rdx
    0x2a3e6d7: mov    rsi,rcx
    0x2a3e6da: mov    edx,r8d
    0x2a3e6dd: call   1ee5890 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::operator()(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes) const@plt>
    0x2a3e6e2: mov    rdi,rbx
    0x2a3e6e5: pop    rbx
    0x2a3e6e6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a3e6d0);
}

// XP2 pending 0x2a3e5a0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>"> & cbf, GameCore::Map::Plot::Instance * args, GameCore::PlayerTypes args2, GameCore::ImprovementTypes args3, bool args4) {
    /* XP2 assembly
    0x2a3e5a0: push   rbx
    0x2a3e5a1: mov    rbx,rsi
    0x2a3e5a4: movzx  eax,BYTE PTR [rsp+0x10]
    0x2a3e5a9: mov    rdi,rdx
    0x2a3e5ac: mov    rsi,rcx
    0x2a3e5af: mov    edx,r8d
    0x2a3e5b2: mov    ecx,r9d
    0x2a3e5b5: mov    r8d,eax
    0x2a3e5b8: call   1e912e0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>::operator()(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool) const@plt>
    0x2a3e5bd: mov    rdi,rbx
    0x2a3e5c0: pop    rbx
    0x2a3e5c1: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a3e5a0);
}

// XP2 pending 0x2d0cc90
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes)>"> & cbf, GameCore::Map::Plot::Instance * args, GameCore::ResourceTypes args2) {
    /* XP2 assembly
    0x2d0cc90: push   rbx
    0x2d0cc91: mov    rbx,rsi
    0x2d0cc94: mov    rdi,rdx
    0x2d0cc97: mov    rsi,rcx
    0x2d0cc9a: mov    edx,r8d
    0x2d0cc9d: call   1f136b0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ResourceTypes)>::operator()(GameCore::Map::Plot::Instance*, GameCore::ResourceTypes) const@plt>
    0x2d0cca2: mov    rdi,rbx
    0x2d0cca5: pop    rbx
    0x2d0cca6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2d0cc90);
}

// XP2 pending 0x2a3e650
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)>"> & cbf, GameCore::Map::Plot::Instance * args, const GameCore::ImprovementInitializationParameters & args2) {
    /* XP2 assembly
    0x2a3e650: push   rbx
    0x2a3e651: mov    rbx,rsi
    0x2a3e654: mov    rdi,rdx
    0x2a3e657: mov    rsi,rcx
    0x2a3e65a: mov    rdx,r8
    0x2a3e65d: call   1e6ac00 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>::operator()(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&) const@plt>
    0x2a3e662: mov    rdi,rbx
    0x2a3e665: pop    rbx
    0x2a3e666: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a3e650);
}

// XP2 pending 0x2df36c0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>"> & cbf, GameCore::Player::CityID args, GameCore::CoastalLowlandTypes args2) {
    /* XP2 assembly
    0x2df36c0: push   rbp
    0x2df36c1: push   r15
    0x2df36c3: push   r14
    0x2df36c5: push   rbx
    0x2df36c6: push   rax
    0x2df36c7: mov    ebp,r8d
    0x2df36ca: mov    rbx,rdx
    0x2df36cd: mov    r14,rsi
    0x2df36d0: mov    r15,rsp
    0x2df36d3: mov    rdi,r15
    0x2df36d6: mov    rsi,rcx
    0x2df36d9: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2df36de: mov    rdi,rbx
    0x2df36e1: mov    rsi,r15
    0x2df36e4: mov    edx,ebp
    0x2df36e6: call   1e934b0 <std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>::operator()(GameCore::Player::CityID, GameCore::CoastalLowlandTypes) const@plt>
    0x2df36eb: mov    rdi,r14
    0x2df36ee: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2df36f3: add    rsp,0x8
    0x2df36f7: pop    rbx
    0x2df36f8: pop    r14
    0x2df36fa: pop    r15
    0x2df36fc: pop    rbp
    0x2df36fd: ret
    */
    xp2::unimplemented(0x2df36c0);
}

// XP2 pending 0x2c0e9f0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::CityID, GameCore::Player::CityID)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>"> & cbf, GameCore::Player::CityID args, GameCore::Player::CityID args2) {
    /* XP2 assembly
    0x2c0e9f0: push   r15
    0x2c0e9f2: push   r14
    0x2c0e9f4: push   r13
    0x2c0e9f6: push   r12
    0x2c0e9f8: push   rbx
    0x2c0e9f9: sub    rsp,0x10
    0x2c0e9fd: mov    rbx,r8
    0x2c0ea00: mov    r14,rdx
    0x2c0ea03: mov    r15,rsi
    0x2c0ea06: lea    r12,[rsp+0x8]
    0x2c0ea0b: mov    rdi,r12
    0x2c0ea0e: mov    rsi,rcx
    0x2c0ea11: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c0ea16: mov    r13,rsp
    0x2c0ea19: mov    rdi,r13
    0x2c0ea1c: mov    rsi,rbx
    0x2c0ea1f: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c0ea24: mov    rdi,r14
    0x2c0ea27: mov    rsi,r12
    0x2c0ea2a: mov    rdx,r13
    0x2c0ea2d: call   1ea9ca0 <std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>::operator()(GameCore::Player::CityID, GameCore::Player::CityID) const@plt>
    0x2c0ea32: mov    rdi,r15
    0x2c0ea35: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2c0ea3a: add    rsp,0x10
    0x2c0ea3e: pop    rbx
    0x2c0ea3f: pop    r12
    0x2c0ea41: pop    r13
    0x2c0ea43: pop    r14
    0x2c0ea45: pop    r15
    0x2c0ea47: ret
    */
    xp2::unimplemented(0x2c0e9f0);
}

// XP2 pending 0x29930f0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance &, GameCore::Player::Instance &, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int)>"> & cbf, GameCore::Player::Instance & args, GameCore::Player::Instance & args2, int args3) {
    /* XP2 assembly
    0x29930f0: push   rbx
    0x29930f1: mov    rbx,rsi
    0x29930f4: mov    rdi,rdx
    0x29930f7: mov    rsi,rcx
    0x29930fa: mov    rdx,r8
    0x29930fd: mov    ecx,r9d
    0x2993100: call   1edeaf0 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance&, int)>::operator()(GameCore::Player::Instance&, GameCore::Player::Instance&, int) const@plt>
    0x2993105: mov    rdi,rbx
    0x2993108: pop    rbx
    0x2993109: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x29930f0);
}

// XP2 pending 0x263f730
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *)>"> & cbf, GameCore::Player::Instance * args) {
    /* XP2 assembly
    0x263f730: push   rbx
    0x263f731: mov    rbx,rsi
    0x263f734: mov    rdi,rdx
    0x263f737: mov    rsi,rcx
    0x263f73a: call   1e2afe0 <std::__1::function<void (GameCore::Player::Instance*)>::operator()(GameCore::Player::Instance*) const@plt>
    0x263f73f: mov    rdi,rbx
    0x263f742: pop    rbx
    0x263f743: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x263f730);
}

// XP2 pending 0x2b4e270
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::AgendaTypes args2, GameCore::DiplomaticVisibilityTypes args3) {
    /* XP2 assembly
    0x2b4e270: push   rbx
    0x2b4e271: mov    rbx,rsi
    0x2b4e274: mov    rdi,rdx
    0x2b4e277: mov    rsi,rcx
    0x2b4e27a: mov    edx,r8d
    0x2b4e27d: mov    ecx,r9d
    0x2b4e280: call   1e30f20 <std::__1::function<void (GameCore::Player::Instance*, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)>::operator()(GameCore::Player::Instance*, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes) const@plt>
    0x2b4e285: mov    rdi,rbx
    0x2b4e288: pop    rbx
    0x2b4e289: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b4e270);
}

// XP2 pending 0x2a9b330
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::CivicTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::CivicTypes args2) {
    /* XP2 assembly
    0x2a9b330: push   rbx
    0x2a9b331: mov    rbx,rsi
    0x2a9b334: mov    rdi,rdx
    0x2a9b337: mov    rsi,rcx
    0x2a9b33a: mov    edx,r8d
    0x2a9b33d: call   1f25d40 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::operator()(GameCore::Player::Instance*, GameCore::CivicTypes) const@plt>
    0x2a9b342: mov    rdi,rbx
    0x2a9b345: pop    rbx
    0x2a9b346: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a9b330);
}

// XP2 pending 0x2aefc40
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::EraTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::EraTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::EraTypes args2) {
    /* XP2 assembly
    0x2aefc40: push   rbx
    0x2aefc41: mov    rbx,rsi
    0x2aefc44: mov    rdi,rdx
    0x2aefc47: mov    rsi,rcx
    0x2aefc4a: mov    edx,r8d
    0x2aefc4d: call   1f56000 <std::__1::function<void (GameCore::Player::Instance*, GameCore::EraTypes)>::operator()(GameCore::Player::Instance*, GameCore::EraTypes) const@plt>
    0x2aefc52: mov    rdi,rbx
    0x2aefc55: pop    rbx
    0x2aefc56: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2aefc40);
}

// XP2 pending 0x2a9a3a0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::GovernmentTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::GovernmentTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::GovernmentTypes args2) {
    /* XP2 assembly
    0x2a9a3a0: push   rbx
    0x2a9a3a1: mov    rbx,rsi
    0x2a9a3a4: mov    rdi,rdx
    0x2a9a3a7: mov    rsi,rcx
    0x2a9a3aa: mov    edx,r8d
    0x2a9a3ad: call   1ebf2a0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::GovernmentTypes)>::operator()(GameCore::Player::Instance*, GameCore::GovernmentTypes) const@plt>
    0x2a9a3b2: mov    rdi,rbx
    0x2a9a3b5: pop    rbx
    0x2a9a3b6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a9a3a0);
}

// XP2 pending 0x2b1bf80
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)>"> & cbf, GameCore::Player::Instance * args, GameCore::GreatPersonClassTypes args2, xp2::Type<"FixedPointT<8>"> args3, xp2::Type<"FixedPointT<8>"> args4) {
    /* XP2 assembly
    0x2b1bf80: push   rbp
    0x2b1bf81: push   r15
    0x2b1bf83: push   r14
    0x2b1bf85: push   r13
    0x2b1bf87: push   r12
    0x2b1bf89: push   rbx
    0x2b1bf8a: sub    rsp,0x18
    0x2b1bf8e: mov    r14d,r8d
    0x2b1bf91: mov    rbx,rcx
    0x2b1bf94: mov    rbp,rdx
    0x2b1bf97: mov    r15,rsi
    0x2b1bf9a: lea    r13,[rsp+0x10]
    0x2b1bf9f: mov    rdi,r13
    0x2b1bfa2: mov    rsi,r9
    0x2b1bfa5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2b1bfaa: lea    r12,[rsp+0x8]
    0x2b1bfaf: mov    rdi,r12
    0x2b1bfb2: mov    rsi,QWORD PTR [rsp+0x50]
    0x2b1bfb7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2b1bfbc: mov    rdi,rbp
    0x2b1bfbf: mov    rsi,rbx
    0x2b1bfc2: mov    edx,r14d
    0x2b1bfc5: mov    rcx,r13
    0x2b1bfc8: mov    r8,r12
    0x2b1bfcb: call   1e076c0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>)>::operator()(GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>) const@plt>
    0x2b1bfd0: mov    rdi,r15
    0x2b1bfd3: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2b1bfd8: add    rsp,0x18
    0x2b1bfdc: pop    rbx
    0x2b1bfdd: pop    r12
    0x2b1bfdf: pop    r13
    0x2b1bfe1: pop    r14
    0x2b1bfe3: pop    r15
    0x2b1bfe5: pop    rbp
    0x2b1bfe6: ret
    */
    xp2::unimplemented(0x2b1bf80);
}

// XP2 pending 0x2993170
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *)>"> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args2) {
    /* XP2 assembly
    0x2993170: push   rbx
    0x2993171: mov    rbx,rsi
    0x2993174: mov    rdi,rdx
    0x2993177: mov    rsi,rcx
    0x299317a: mov    rdx,r8
    0x299317d: call   1e9c150 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::operator()(GameCore::Player::Instance*, GameCore::Player::Instance*) const@plt>
    0x2993182: mov    rdi,rbx
    0x2993185: pop    rbx
    0x2993186: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2993170);
}

// XP2 pending 0x2c0e8a0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID)>"> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args2, GameCore::Player::CityID args3, GameCore::Player::CityID args4) {
    /* XP2 assembly
    0x2c0e8a0: push   rbp
    0x2c0e8a1: push   r15
    0x2c0e8a3: push   r14
    0x2c0e8a5: push   r13
    0x2c0e8a7: push   r12
    0x2c0e8a9: push   rbx
    0x2c0e8aa: sub    rsp,0x18
    0x2c0e8ae: mov    r14,r8
    0x2c0e8b1: mov    r15,rcx
    0x2c0e8b4: mov    rbx,rdx
    0x2c0e8b7: mov    r12,rsi
    0x2c0e8ba: lea    rbp,[rsp+0x10]
    0x2c0e8bf: mov    rdi,rbp
    0x2c0e8c2: mov    rsi,r9
    0x2c0e8c5: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c0e8ca: lea    r13,[rsp+0x8]
    0x2c0e8cf: mov    rdi,r13
    0x2c0e8d2: mov    rsi,QWORD PTR [rsp+0x50]
    0x2c0e8d7: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c0e8dc: mov    rdi,rbx
    0x2c0e8df: mov    rsi,r15
    0x2c0e8e2: mov    rdx,r14
    0x2c0e8e5: mov    rcx,rbp
    0x2c0e8e8: mov    r8,r13
    0x2c0e8eb: call   1f1e830 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID)>::operator()(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID) const@plt>
    0x2c0e8f0: mov    rdi,r12
    0x2c0e8f3: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2c0e8f8: add    rsp,0x18
    0x2c0e8fc: pop    rbx
    0x2c0e8fd: pop    r12
    0x2c0e8ff: pop    r13
    0x2c0e901: pop    r14
    0x2c0e903: pop    r15
    0x2c0e905: pop    rbp
    0x2c0e906: ret
    */
    xp2::unimplemented(0x2c0e8a0);
}

// XP2 pending 0x2c0ec00
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)>"> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args2, GameCore::Player::CityID args3, GameCore::Player::CityID args4, bool args5) {
    /* XP2 assembly
    0x2c0ec00: push   rbp
    0x2c0ec01: push   r15
    0x2c0ec03: push   r14
    0x2c0ec05: push   r13
    0x2c0ec07: push   r12
    0x2c0ec09: push   rbx
    0x2c0ec0a: sub    rsp,0x18
    0x2c0ec0e: mov    r14,r8
    0x2c0ec11: mov    r15,rcx
    0x2c0ec14: mov    rbx,rdx
    0x2c0ec17: mov    r12,rsi
    0x2c0ec1a: lea    rbp,[rsp+0x10]
    0x2c0ec1f: mov    rdi,rbp
    0x2c0ec22: mov    rsi,r9
    0x2c0ec25: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c0ec2a: lea    r13,[rsp+0x8]
    0x2c0ec2f: mov    rdi,r13
    0x2c0ec32: mov    rsi,QWORD PTR [rsp+0x50]
    0x2c0ec37: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c0ec3c: movzx  r9d,BYTE PTR [rsp+0x58]
    0x2c0ec42: mov    rdi,rbx
    0x2c0ec45: mov    rsi,r15
    0x2c0ec48: mov    rdx,r14
    0x2c0ec4b: mov    rcx,rbp
    0x2c0ec4e: mov    r8,r13
    0x2c0ec51: call   1f36df0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool)>::operator()(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool) const@plt>
    0x2c0ec56: mov    rdi,r12
    0x2c0ec59: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2c0ec5e: add    rsp,0x18
    0x2c0ec62: pop    rbx
    0x2c0ec63: pop    r12
    0x2c0ec65: pop    r13
    0x2c0ec67: pop    r14
    0x2c0ec69: pop    r15
    0x2c0ec6b: pop    rbp
    0x2c0ec6c: ret
    */
    xp2::unimplemented(0x2c0ec00);
}

// XP2 pending 0x2ad7860
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)>"> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args2, GameCore::WarTypes args3, bool args4) {
    /* XP2 assembly
    0x2ad7860: push   rbx
    0x2ad7861: mov    rbx,rsi
    0x2ad7864: movzx  eax,BYTE PTR [rsp+0x10]
    0x2ad7869: mov    rdi,rdx
    0x2ad786c: mov    rsi,rcx
    0x2ad786f: mov    rdx,r8
    0x2ad7872: mov    ecx,r9d
    0x2ad7875: mov    r8d,eax
    0x2ad7878: call   1e57a00 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::operator()(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool) const@plt>
    0x2ad787d: mov    rdi,rbx
    0x2ad7880: pop    rbx
    0x2ad7881: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2ad7860);
}

// XP2 pending 0x2ad8190
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &)>"> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args2, const GameCore::City::Instance & args3) {
    /* XP2 assembly
    0x2ad8190: push   rbx
    0x2ad8191: mov    rbx,rsi
    0x2ad8194: mov    rdi,rdx
    0x2ad8197: mov    rsi,rcx
    0x2ad819a: mov    rdx,r8
    0x2ad819d: mov    rcx,r9
    0x2ad81a0: call   1f11da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::City::Instance const&)>::operator()(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::City::Instance const&) const@plt>
    0x2ad81a5: mov    rdi,rbx
    0x2ad81a8: pop    rbx
    0x2ad81a9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2ad8190);
}

// XP2 pending 0x2b2ae70
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool)>"> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args2, int args3, GameCore::PlayerTypes args4, bool args5) {
    /* XP2 assembly
    0x2b2ae70: push   r14
    0x2b2ae72: push   rbx
    0x2b2ae73: push   rax
    0x2b2ae74: mov    r14,rsi
    0x2b2ae77: mov    eax,DWORD PTR [rsp+0x20]
    0x2b2ae7b: movzx  ebx,BYTE PTR [rsp+0x28]
    0x2b2ae80: mov    rdi,rdx
    0x2b2ae83: mov    rsi,rcx
    0x2b2ae86: mov    rdx,r8
    0x2b2ae89: mov    ecx,r9d
    0x2b2ae8c: mov    r8d,eax
    0x2b2ae8f: mov    r9d,ebx
    0x2b2ae92: call   1f8d7d0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>::operator()(GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool) const@plt>
    0x2b2ae97: mov    rdi,r14
    0x2b2ae9a: add    rsp,0x8
    0x2b2ae9e: pop    rbx
    0x2b2ae9f: pop    r14
    0x2b2aea1: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b2ae70);
}

// XP2 pending 0x2a9a140
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::PolicyTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::PolicyTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::PolicyTypes args2) {
    /* XP2 assembly
    0x2a9a140: push   rbx
    0x2a9a141: mov    rbx,rsi
    0x2a9a144: mov    rdi,rdx
    0x2a9a147: mov    rsi,rcx
    0x2a9a14a: mov    edx,r8d
    0x2a9a14d: call   1f435d0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::operator()(GameCore::Player::Instance*, GameCore::PolicyTypes) const@plt>
    0x2a9a152: mov    rdi,rbx
    0x2a9a155: pop    rbx
    0x2a9a156: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a9a140);
}

// XP2 pending 0x2b7b2f0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::ResourceTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::ResourceTypes args2) {
    /* XP2 assembly
    0x2b7b2f0: push   rbx
    0x2b7b2f1: mov    rbx,rsi
    0x2b7b2f4: mov    rdi,rdx
    0x2b7b2f7: mov    rsi,rcx
    0x2b7b2fa: mov    edx,r8d
    0x2b7b2fd: call   1e60bb0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes)>::operator()(GameCore::Player::Instance*, GameCore::ResourceTypes) const@plt>
    0x2b7b302: mov    rdi,rbx
    0x2b7b305: pop    rbx
    0x2b7b306: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b7b2f0);
}

// XP2 pending 0x2b7bc90
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)>"> & cbf, GameCore::Player::Instance * args, GameCore::ResourceTypes args2, GameCore::ResourceOwnershipTypes args3, int args4) {
    /* XP2 assembly
    0x2b7bc90: push   rbx
    0x2b7bc91: mov    rbx,rsi
    0x2b7bc94: mov    eax,DWORD PTR [rsp+0x10]
    0x2b7bc98: mov    rdi,rdx
    0x2b7bc9b: mov    rsi,rcx
    0x2b7bc9e: mov    edx,r8d
    0x2b7bca1: mov    ecx,r9d
    0x2b7bca4: mov    r8d,eax
    0x2b7bca7: call   1f2eb80 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)>::operator()(GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int) const@plt>
    0x2b7bcac: mov    rdi,rbx
    0x2b7bcaf: pop    rbx
    0x2b7bcb0: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b7bc90);
}

// XP2 pending 0x2b7bd40
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *)>"> & cbf, GameCore::Player::Instance * args, GameCore::ResourceTypes args2, const GameCore::Map::Plot::Instance * args3) {
    /* XP2 assembly
    0x2b7bd40: push   rbx
    0x2b7bd41: mov    rbx,rsi
    0x2b7bd44: mov    rdi,rdx
    0x2b7bd47: mov    rsi,rcx
    0x2b7bd4a: mov    edx,r8d
    0x2b7bd4d: mov    rcx,r9
    0x2b7bd50: call   1f889d0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::Map::Plot::Instance const*)>::operator()(GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x2b7bd55: mov    rdi,rbx
    0x2b7bd58: pop    rbx
    0x2b7bd59: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b7bd40);
}

// XP2 pending 0x2b927b0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::TechTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::TechTypes args2) {
    /* XP2 assembly
    0x2b927b0: push   rbx
    0x2b927b1: mov    rbx,rsi
    0x2b927b4: mov    rdi,rdx
    0x2b927b7: mov    rsi,rcx
    0x2b927ba: mov    edx,r8d
    0x2b927bd: call   1f49a80 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::operator()(GameCore::Player::Instance*, GameCore::TechTypes) const@plt>
    0x2b927c2: mov    rdi,rbx
    0x2b927c5: pop    rbx
    0x2b927c6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b927b0);
}

// XP2 pending 0x2b2adf0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, bool)>"> & cbf, GameCore::Player::Instance * args, bool args2) {
    /* XP2 assembly
    0x2b2adf0: push   rbx
    0x2b2adf1: mov    rbx,rsi
    0x2b2adf4: mov    rdi,rdx
    0x2b2adf7: mov    rsi,rcx
    0x2b2adfa: mov    edx,r8d
    0x2b2adfd: call   1f8aea0 <std::__1::function<void (GameCore::Player::Instance*, bool)>::operator()(GameCore::Player::Instance*, bool) const@plt>
    0x2b2ae02: mov    rdi,rbx
    0x2b2ae05: pop    rbx
    0x2b2ae06: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b2adf0);
}

// XP2 pending 0x24a4500
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, int)>"> & cbf, GameCore::Player::Instance * args, int args2) {
    /* XP2 assembly
    0x24a4500: push   rbx
    0x24a4501: mov    rbx,rsi
    0x24a4504: mov    rdi,rdx
    0x24a4507: mov    rsi,rcx
    0x24a450a: mov    edx,r8d
    0x24a450d: call   1e67a20 <std::__1::function<void (GameCore::Player::Instance*, int)>::operator()(GameCore::Player::Instance*, int) const@plt>
    0x24a4512: mov    rdi,rbx
    0x24a4515: pop    rbx
    0x24a4516: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x24a4500);
}

// XP2 pending 0x2b89f10
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes)>"> & cbf, GameCore::PlayerTypes args) {
    /* XP2 assembly
    0x2b89f10: push   rbx
    0x2b89f11: mov    rbx,rsi
    0x2b89f14: mov    rdi,rdx
    0x2b89f17: mov    esi,ecx
    0x2b89f19: call   1e61c20 <std::__1::function<void (GameCore::PlayerTypes)>::operator()(GameCore::PlayerTypes) const@plt>
    0x2b89f1e: mov    rdi,rbx
    0x2b89f21: pop    rbx
    0x2b89f22: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b89f10);
}

// XP2 pending 0x2b6ae40
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, FixedPointT<8>)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8>)>"> & cbf, GameCore::PlayerTypes args, xp2::Type<"FixedPointT<8>"> args2) {
    /* XP2 assembly
    0x2b6ae40: push   rbp
    0x2b6ae41: push   r15
    0x2b6ae43: push   r14
    0x2b6ae45: push   rbx
    0x2b6ae46: push   rax
    0x2b6ae47: mov    ebp,ecx
    0x2b6ae49: mov    rbx,rdx
    0x2b6ae4c: mov    r14,rsi
    0x2b6ae4f: mov    r15,rsp
    0x2b6ae52: mov    rdi,r15
    0x2b6ae55: mov    rsi,r8
    0x2b6ae58: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2b6ae5d: mov    rdi,rbx
    0x2b6ae60: mov    esi,ebp
    0x2b6ae62: mov    rdx,r15
    0x2b6ae65: call   1fb4520 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>)>::operator()(GameCore::PlayerTypes, FixedPointT<8u>) const@plt>
    0x2b6ae6a: mov    rdi,r14
    0x2b6ae6d: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2b6ae72: add    rsp,0x8
    0x2b6ae76: pop    rbx
    0x2b6ae77: pop    r14
    0x2b6ae79: pop    r15
    0x2b6ae7b: pop    rbp
    0x2b6ae7c: ret
    */
    xp2::unimplemented(0x2b6ae40);
}

// XP2 pending 0x2b6aee0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)>"> & cbf, GameCore::PlayerTypes args, xp2::Type<"FixedPointT<8>"> args2, xp2::Type<"FixedPointT<8>"> args3) {
    /* XP2 assembly
    0x2b6aee0: push   rbp
    0x2b6aee1: push   r15
    0x2b6aee3: push   r14
    0x2b6aee5: push   r13
    0x2b6aee7: push   r12
    0x2b6aee9: push   rbx
    0x2b6aeea: sub    rsp,0x18
    0x2b6aeee: mov    rbx,r9
    0x2b6aef1: mov    r14d,ecx
    0x2b6aef4: mov    rbp,rdx
    0x2b6aef7: mov    r15,rsi
    0x2b6aefa: lea    r12,[rsp+0x10]
    0x2b6aeff: mov    rdi,r12
    0x2b6af02: mov    rsi,r8
    0x2b6af05: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2b6af0a: lea    r13,[rsp+0x8]
    0x2b6af0f: mov    rdi,r13
    0x2b6af12: mov    rsi,rbx
    0x2b6af15: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2b6af1a: mov    rdi,rbp
    0x2b6af1d: mov    esi,r14d
    0x2b6af20: mov    rdx,r12
    0x2b6af23: mov    rcx,r13
    0x2b6af26: call   1e0e600 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)>::operator()(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>) const@plt>
    0x2b6af2b: mov    rdi,r15
    0x2b6af2e: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2b6af33: add    rsp,0x18
    0x2b6af37: pop    rbx
    0x2b6af38: pop    r12
    0x2b6af3a: pop    r13
    0x2b6af3c: pop    r14
    0x2b6af3e: pop    r15
    0x2b6af40: pop    rbp
    0x2b6af41: ret
    */
    xp2::unimplemented(0x2b6aee0);
}

// XP2 pending 0x2a1aec0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::BeliefTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::BeliefTypes args2) {
    /* XP2 assembly
    0x2a1aec0: push   rbx
    0x2a1aec1: mov    rbx,rsi
    0x2a1aec4: mov    rdi,rdx
    0x2a1aec7: mov    esi,ecx
    0x2a1aec9: mov    edx,r8d
    0x2a1aecc: call   1e6d270 <std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)>::operator()(GameCore::PlayerTypes, GameCore::BeliefTypes) const@plt>
    0x2a1aed1: mov    rdi,rbx
    0x2a1aed4: pop    rbx
    0x2a1aed5: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a1aec0);
}

// XP2 pending 0x281a6b0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *)>"> & cbf, GameCore::PlayerTypes args, GameCore::City::Instance * args2) {
    /* XP2 assembly
    0x281a6b0: push   rbx
    0x281a6b1: mov    rbx,rsi
    0x281a6b4: mov    rdi,rdx
    0x281a6b7: mov    esi,ecx
    0x281a6b9: mov    rdx,r8
    0x281a6bc: call   1f61a90 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::operator()(GameCore::PlayerTypes, GameCore::City::Instance*) const@plt>
    0x281a6c1: mov    rdi,rbx
    0x281a6c4: pop    rbx
    0x281a6c5: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x281a6b0);
}

// XP2 pending 0x2884810
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)>"> & cbf, GameCore::PlayerTypes args, GameCore::City::Instance * args2, GameCore::Map::Plot::Instance * args3, GameCore::Player::CityID args4) {
    /* XP2 assembly
    0x2884810: push   rbp
    0x2884811: push   r15
    0x2884813: push   r14
    0x2884815: push   r13
    0x2884817: push   r12
    0x2884819: push   rbx
    0x288481a: push   rax
    0x288481b: mov    r14,r9
    0x288481e: mov    r15,r8
    0x2884821: mov    ebp,ecx
    0x2884823: mov    rbx,rdx
    0x2884826: mov    r12,rsi
    0x2884829: mov    rsi,QWORD PTR [rsp+0x40]
    0x288482e: mov    r13,rsp
    0x2884831: mov    rdi,r13
    0x2884834: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2884839: mov    rdi,rbx
    0x288483c: mov    esi,ebp
    0x288483e: mov    rdx,r15
    0x2884841: mov    rcx,r14
    0x2884844: mov    r8,r13
    0x2884847: call   1e1e740 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>::operator()(GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID) const@plt>
    0x288484c: mov    rdi,r12
    0x288484f: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2884854: add    rsp,0x8
    0x2884858: pop    rbx
    0x2884859: pop    r12
    0x288485b: pop    r13
    0x288485d: pop    r14
    0x288485f: pop    r15
    0x2884861: pop    rbp
    0x2884862: ret
    */
    xp2::unimplemented(0x2884810);
}

// XP2 pending 0x2bea520
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool)>"> & cbf, GameCore::PlayerTypes args, GameCore::City::Instance * args2, bool args3) {
    /* XP2 assembly
    0x2bea520: push   rbx
    0x2bea521: mov    rbx,rsi
    0x2bea524: mov    rdi,rdx
    0x2bea527: mov    esi,ecx
    0x2bea529: mov    rdx,r8
    0x2bea52c: mov    ecx,r9d
    0x2bea52f: call   1e108d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::operator()(GameCore::PlayerTypes, GameCore::City::Instance*, bool) const@plt>
    0x2bea534: mov    rdi,rbx
    0x2bea537: pop    rbx
    0x2bea538: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2bea520);
}

// XP2 pending 0x2bc5cd0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ContinentTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::ContinentTypes args2) {
    /* XP2 assembly
    0x2bc5cd0: push   rbx
    0x2bc5cd1: mov    rbx,rsi
    0x2bc5cd4: mov    rdi,rdx
    0x2bc5cd7: mov    esi,ecx
    0x2bc5cd9: mov    edx,r8d
    0x2bc5cdc: call   1e60590 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>::operator()(GameCore::PlayerTypes, GameCore::ContinentTypes) const@plt>
    0x2bc5ce1: mov    rdi,rbx
    0x2bc5ce4: pop    rbx
    0x2bc5ce5: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2bc5cd0);
}

// XP2 pending 0x2a36330
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::DefeatTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::DefeatTypes args2) {
    /* XP2 assembly
    0x2a36330: push   rbx
    0x2a36331: mov    rbx,rsi
    0x2a36334: mov    rdi,rdx
    0x2a36337: mov    esi,ecx
    0x2a36339: mov    edx,r8d
    0x2a3633c: call   1f03020 <std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>::operator()(GameCore::PlayerTypes, GameCore::DefeatTypes) const@plt>
    0x2a36341: mov    rdi,rbx
    0x2a36344: pop    rbx
    0x2a36345: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a36330);
}

// XP2 pending 0x293a9f0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>"> & cbf, GameCore::PlayerTypes args, GameCore::EmergencyTypes args2, int args3) {
    /* XP2 assembly
    0x293a9f0: push   rbx
    0x293a9f1: mov    rbx,rsi
    0x293a9f4: mov    rdi,rdx
    0x293a9f7: mov    esi,ecx
    0x293a9f9: mov    edx,r8d
    0x293a9fc: mov    ecx,r9d
    0x293a9ff: call   1ef1e60 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::operator()(GameCore::PlayerTypes, GameCore::EmergencyTypes, int) const@plt>
    0x293aa04: mov    rdi,rbx
    0x293aa07: pop    rbx
    0x293aa08: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x293a9f0);
}

// XP2 pending 0x2aefd90
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::EraTypes args2, GameCore::EraTypes args3) {
    /* XP2 assembly
    0x2aefd90: push   rbx
    0x2aefd91: mov    rbx,rsi
    0x2aefd94: mov    rdi,rdx
    0x2aefd97: mov    esi,ecx
    0x2aefd99: mov    edx,r8d
    0x2aefd9c: mov    ecx,r9d
    0x2aefd9f: call   1e489f0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>::operator()(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes) const@plt>
    0x2aefda4: mov    rdi,rbx
    0x2aefda7: pop    rbx
    0x2aefda8: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2aefd90);
}

// XP2 pending 0x2bc5dd0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>"> & cbf, GameCore::PlayerTypes args, GameCore::FeatureTypes args2, GameCore::PlotCoord args3) {
    /* XP2 assembly
    0x2bc5dd0: push   rbp
    0x2bc5dd1: push   r15
    0x2bc5dd3: push   r14
    0x2bc5dd5: push   r12
    0x2bc5dd7: push   rbx
    0x2bc5dd8: sub    rsp,0x10
    0x2bc5ddc: mov    r14d,r8d
    0x2bc5ddf: mov    ebp,ecx
    0x2bc5de1: mov    rbx,rdx
    0x2bc5de4: mov    r15,rsi
    0x2bc5de7: lea    r12,[rsp+0x8]
    0x2bc5dec: mov    rdi,r12
    0x2bc5def: mov    rsi,r9
    0x2bc5df2: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2bc5df7: mov    rdi,rbx
    0x2bc5dfa: mov    esi,ebp
    0x2bc5dfc: mov    edx,r14d
    0x2bc5dff: mov    rcx,r12
    0x2bc5e02: call   1e34970 <std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>::operator()(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord) const@plt>
    0x2bc5e07: mov    rdi,r15
    0x2bc5e0a: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2bc5e0f: add    rsp,0x10
    0x2bc5e13: pop    rbx
    0x2bc5e14: pop    r12
    0x2bc5e16: pop    r14
    0x2bc5e18: pop    r15
    0x2bc5e1a: pop    rbp
    0x2bc5e1b: ret
    */
    xp2::unimplemented(0x2bc5dd0);
}

// XP2 pending 0x297f5f0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::GreatWorkTypes args2) {
    /* XP2 assembly
    0x297f5f0: push   rbx
    0x297f5f1: mov    rbx,rsi
    0x297f5f4: mov    rdi,rdx
    0x297f5f7: mov    esi,ecx
    0x297f5f9: mov    edx,r8d
    0x297f5fc: call   1f94040 <std::__1::function<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)>::operator()(GameCore::PlayerTypes, GameCore::GreatWorkTypes) const@plt>
    0x297f601: mov    rdi,rbx
    0x297f604: pop    rbx
    0x297f605: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x297f5f0);
}

// XP2 pending 0x2decea0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::NamedRiverTypes args2, GameCore::RandomEventTypes args3) {
    /* XP2 assembly
    0x2decea0: push   rbx
    0x2decea1: mov    rbx,rsi
    0x2decea4: mov    rdi,rdx
    0x2decea7: mov    esi,ecx
    0x2decea9: mov    edx,r8d
    0x2deceac: mov    ecx,r9d
    0x2deceaf: call   1efb530 <std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>::operator()(GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes) const@plt>
    0x2deceb4: mov    rdi,rbx
    0x2deceb7: pop    rbx
    0x2deceb8: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2decea0);
}

// XP2 pending 0x28c6110
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::Player::Instance & args2, GameCore::ReligionTypes args3) {
    /* XP2 assembly
    0x28c6110: push   rbx
    0x28c6111: mov    rbx,rsi
    0x28c6114: mov    rdi,rdx
    0x28c6117: mov    esi,ecx
    0x28c6119: mov    rdx,r8
    0x28c611c: mov    ecx,r9d
    0x28c611f: call   1e2a7c0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::Player::Instance&, GameCore::ReligionTypes)>::operator()(GameCore::PlayerTypes, GameCore::Player::Instance&, GameCore::ReligionTypes) const@plt>
    0x28c6124: mov    rdi,rbx
    0x28c6127: pop    rbx
    0x28c6128: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28c6110);
}

// XP2 pending 0x2b2ad70
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::PlayerTypes args2) {
    /* XP2 assembly
    0x2b2ad70: push   rbx
    0x2b2ad71: mov    rbx,rsi
    0x2b2ad74: mov    rdi,rdx
    0x2b2ad77: mov    esi,ecx
    0x2b2ad79: mov    edx,r8d
    0x2b2ad7c: call   1e24580 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes)>::operator()(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2b2ad81: mov    rdi,rbx
    0x2b2ad84: pop    rbx
    0x2b2ad85: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b2ad70);
}

// XP2 pending 0x2c6afa0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)>"> & cbf, GameCore::PlayerTypes args, GameCore::PlayerTypes args2, const GameCore::Diplomacy::Deal::Instance & args3) {
    /* XP2 assembly
    0x2c6afa0: push   rbx
    0x2c6afa1: mov    rbx,rsi
    0x2c6afa4: mov    rdi,rdx
    0x2c6afa7: mov    esi,ecx
    0x2c6afa9: mov    edx,r8d
    0x2c6afac: mov    rcx,r9
    0x2c6afaf: call   1e95970 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)>::operator()(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&) const@plt>
    0x2c6afb4: mov    rdi,rbx
    0x2c6afb7: pop    rbx
    0x2c6afb8: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2c6afa0);
}

// XP2 pending 0x2c6b020
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &)>"> & cbf, GameCore::PlayerTypes args, GameCore::PlayerTypes args2, const GameCore::Diplomacy::Deal::Item::Instance & args3) {
    /* XP2 assembly
    0x2c6b020: push   rbx
    0x2c6b021: mov    rbx,rsi
    0x2c6b024: mov    rdi,rdx
    0x2c6b027: mov    esi,ecx
    0x2c6b029: mov    edx,r8d
    0x2c6b02c: mov    rcx,r9
    0x2c6b02f: call   1e2ca20 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)>::operator()(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&) const@plt>
    0x2c6b034: mov    rdi,rbx
    0x2c6b037: pop    rbx
    0x2c6b038: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2c6b020);
}

// XP2 pending 0x2a0ac70
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlotCoord)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>"> & cbf, GameCore::PlayerTypes args, GameCore::PlotCoord args2) {
    /* XP2 assembly
    0x2a0ac70: push   rbp
    0x2a0ac71: push   r15
    0x2a0ac73: push   r14
    0x2a0ac75: push   rbx
    0x2a0ac76: push   rax
    0x2a0ac77: mov    ebp,ecx
    0x2a0ac79: mov    rbx,rdx
    0x2a0ac7c: mov    r14,rsi
    0x2a0ac7f: mov    r15,rsp
    0x2a0ac82: mov    rdi,r15
    0x2a0ac85: mov    rsi,r8
    0x2a0ac88: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2a0ac8d: mov    rdi,rbx
    0x2a0ac90: mov    esi,ebp
    0x2a0ac92: mov    rdx,r15
    0x2a0ac95: call   1f4fa70 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>::operator()(GameCore::PlayerTypes, GameCore::PlotCoord) const@plt>
    0x2a0ac9a: mov    rdi,r14
    0x2a0ac9d: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2a0aca2: add    rsp,0x8
    0x2a0aca6: pop    rbx
    0x2a0aca7: pop    r14
    0x2a0aca9: pop    r15
    0x2a0acab: pop    rbp
    0x2a0acac: ret
    */
    xp2::unimplemented(0x2a0ac70);
}

// XP2 pending 0x2a1b230
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ReligionTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::ReligionTypes args2) {
    /* XP2 assembly
    0x2a1b230: push   rbx
    0x2a1b231: mov    rbx,rsi
    0x2a1b234: mov    rdi,rdx
    0x2a1b237: mov    esi,ecx
    0x2a1b239: mov    edx,r8d
    0x2a1b23c: call   1e4a7b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::operator()(GameCore::PlayerTypes, GameCore::ReligionTypes) const@plt>
    0x2a1b241: mov    rdi,rbx
    0x2a1b244: pop    rbx
    0x2a1b245: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a1b230);
}

// XP2 pending 0x2a1ada0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::ReligionTypes args2, GameCore::BeliefTypes args3) {
    /* XP2 assembly
    0x2a1ada0: push   rbx
    0x2a1ada1: mov    rbx,rsi
    0x2a1ada4: mov    rdi,rdx
    0x2a1ada7: mov    esi,ecx
    0x2a1ada9: mov    edx,r8d
    0x2a1adac: mov    ecx,r9d
    0x2a1adaf: call   1f93d20 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>::operator()(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes) const@plt>
    0x2a1adb4: mov    rdi,rbx
    0x2a1adb7: pop    rbx
    0x2a1adb8: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a1ada0);
}

// XP2 pending 0x26548e0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ResourceTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::ResourceTypes args2) {
    /* XP2 assembly
    0x26548e0: push   rbx
    0x26548e1: mov    rbx,rsi
    0x26548e4: mov    rdi,rdx
    0x26548e7: mov    esi,ecx
    0x26548e9: mov    edx,r8d
    0x26548ec: call   1ee6dd0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>::operator()(GameCore::PlayerTypes, GameCore::ResourceTypes) const@plt>
    0x26548f1: mov    rdi,rbx
    0x26548f4: pop    rbx
    0x26548f5: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x26548e0);
}

// XP2 pending 0x2dd0ac0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::SecretSocietyTypes args2) {
    /* XP2 assembly
    0x2dd0ac0: push   rbx
    0x2dd0ac1: mov    rbx,rsi
    0x2dd0ac4: mov    rdi,rdx
    0x2dd0ac7: mov    esi,ecx
    0x2dd0ac9: mov    edx,r8d
    0x2dd0acc: call   1f87320 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::operator()(GameCore::PlayerTypes, GameCore::SecretSocietyTypes) const@plt>
    0x2dd0ad1: mov    rdi,rbx
    0x2dd0ad4: pop    rbx
    0x2dd0ad5: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2dd0ac0);
}

// XP2 pending 0x2bf56f0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::UnitTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::UnitTypes args2) {
    /* XP2 assembly
    0x2bf56f0: push   rbx
    0x2bf56f1: mov    rbx,rsi
    0x2bf56f4: mov    rdi,rdx
    0x2bf56f7: mov    esi,ecx
    0x2bf56f9: mov    edx,r8d
    0x2bf56fc: call   1ed8ba0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::operator()(GameCore::PlayerTypes, GameCore::UnitTypes) const@plt>
    0x2bf5701: mov    rdi,rbx
    0x2bf5704: pop    rbx
    0x2bf5705: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2bf56f0);
}

// XP2 pending 0x29a7e00
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, bool)>"> & cbf, GameCore::PlayerTypes args, bool args2) {
    /* XP2 assembly
    0x29a7e00: push   rbx
    0x29a7e01: mov    rbx,rsi
    0x29a7e04: mov    rdi,rdx
    0x29a7e07: mov    esi,ecx
    0x29a7e09: mov    edx,r8d
    0x29a7e0c: call   1ea2480 <std::__1::function<void (GameCore::PlayerTypes, bool)>::operator()(GameCore::PlayerTypes, bool) const@plt>
    0x29a7e11: mov    rdi,rbx
    0x29a7e14: pop    rbx
    0x29a7e15: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x29a7e00);
}

// XP2 pending 0x281a630
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::City::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>"> & cbf, GameCore::PlayerTypes args, const GameCore::City::Instance * args2) {
    /* XP2 assembly
    0x281a630: push   rbx
    0x281a631: mov    rbx,rsi
    0x281a634: mov    rdi,rdx
    0x281a637: mov    esi,ecx
    0x281a639: mov    rdx,r8
    0x281a63c: call   1e69520 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::operator()(GameCore::PlayerTypes, GameCore::City::Instance const*) const@plt>
    0x281a641: mov    rdi,rbx
    0x281a644: pop    rbx
    0x281a645: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x281a630);
}

// XP2 pending 0x28e2720
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *)>"> & cbf, GameCore::PlayerTypes args, const GameCore::City::Instance * args2, const GameCore::Unit::Instance * args3) {
    /* XP2 assembly
    0x28e2720: push   rbx
    0x28e2721: mov    rbx,rsi
    0x28e2724: mov    rdi,rdx
    0x28e2727: mov    esi,ecx
    0x28e2729: mov    rdx,r8
    0x28e272c: mov    rcx,r9
    0x28e272f: call   1e05c10 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*, GameCore::Unit::Instance const*)>::operator()(GameCore::PlayerTypes, GameCore::City::Instance const*, GameCore::Unit::Instance const*) const@plt>
    0x28e2734: mov    rdi,rbx
    0x28e2737: pop    rbx
    0x28e2738: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28e2720);
}

// XP2 pending 0x2bc5f30
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::PlotCoord &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::PlotCoord &)>"> & cbf, GameCore::PlayerTypes args, const GameCore::PlotCoord & args2) {
    /* XP2 assembly
    0x2bc5f30: push   rbx
    0x2bc5f31: mov    rbx,rsi
    0x2bc5f34: mov    rdi,rdx
    0x2bc5f37: mov    esi,ecx
    0x2bc5f39: mov    rdx,r8
    0x2bc5f3c: call   1f34710 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&)>::operator()(GameCore::PlayerTypes, GameCore::PlotCoord const&) const@plt>
    0x2bc5f41: mov    rdi,rbx
    0x2bc5f44: pop    rbx
    0x2bc5f45: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2bc5f30);
}

// XP2 pending 0x2be5fa0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)>"> & cbf, GameCore::PlayerTypes args, const GameCore::PlotCoord & args2, const GameCore::PlotCoord & args3, GameCore::BuildingTypes args4, GameCore::ImprovementTypes args5, GameCore::PlayerTypes args6) {
    /* XP2 assembly
    0x2be5fa0: push   r14
    0x2be5fa2: push   rbx
    0x2be5fa3: push   rax
    0x2be5fa4: mov    r14,rsi
    0x2be5fa7: mov    eax,DWORD PTR [rsp+0x20]
    0x2be5fab: mov    ebx,DWORD PTR [rsp+0x28]
    0x2be5faf: mov    esi,DWORD PTR [rsp+0x30]
    0x2be5fb3: mov    DWORD PTR [rsp],esi
    0x2be5fb6: mov    rdi,rdx
    0x2be5fb9: mov    esi,ecx
    0x2be5fbb: mov    rdx,r8
    0x2be5fbe: mov    rcx,r9
    0x2be5fc1: mov    r8d,eax
    0x2be5fc4: mov    r9d,ebx
    0x2be5fc7: call   1ed53d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)>::operator()(GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes) const@plt>
    0x2be5fcc: mov    rdi,r14
    0x2be5fcf: add    rsp,0x8
    0x2be5fd3: pop    rbx
    0x2be5fd4: pop    r14
    0x2be5fd6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2be5fa0);
}

// XP2 pending 0x2b2af30
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, int)>"> & cbf, GameCore::PlayerTypes args, int args2) {
    /* XP2 assembly
    0x2b2af30: push   rbx
    0x2b2af31: mov    rbx,rsi
    0x2b2af34: mov    rdi,rdx
    0x2b2af37: mov    esi,ecx
    0x2b2af39: mov    edx,r8d
    0x2b2af3c: call   1e2eed0 <std::__1::function<void (GameCore::PlayerTypes, int)>::operator()(GameCore::PlayerTypes, int) const@plt>
    0x2b2af41: mov    rdi,rbx
    0x2b2af44: pop    rbx
    0x2b2af45: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b2af30);
}

// XP2 pending 0x2b89e80
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, int, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, int, bool)>"> & cbf, GameCore::PlayerTypes args, int args2, bool args3) {
    /* XP2 assembly
    0x2b89e80: push   rbx
    0x2b89e81: mov    rbx,rsi
    0x2b89e84: mov    rdi,rdx
    0x2b89e87: mov    esi,ecx
    0x2b89e89: mov    edx,r8d
    0x2b89e8c: mov    ecx,r9d
    0x2b89e8f: call   1e83330 <std::__1::function<void (GameCore::PlayerTypes, int, bool)>::operator()(GameCore::PlayerTypes, int, bool) const@plt>
    0x2b89e94: mov    rdi,rbx
    0x2b89e97: pop    rbx
    0x2b89e98: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b89e80);
}

// XP2 pending 0x209aa60
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, int, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, int, int)>"> & cbf, GameCore::PlayerTypes args, int args2, int args3) {
    /* XP2 assembly
    0x209aa60: push   rbx
    0x209aa61: mov    rbx,rsi
    0x209aa64: mov    rdi,rdx
    0x209aa67: mov    esi,ecx
    0x209aa69: mov    edx,r8d
    0x209aa6c: mov    ecx,r9d
    0x209aa6f: call   1ed2db0 <std::__1::function<void (GameCore::PlayerTypes, int, int)>::operator()(GameCore::PlayerTypes, int, int) const@plt>
    0x209aa74: mov    rdi,rbx
    0x209aa77: pop    rbx
    0x209aa78: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x209aa60);
}

// XP2 pending 0x2bcaea0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)>"> & cbf, GameCore::PlotCoord args, GameCore::Player::CityID args2, GameCore::Player::CityID args3) {
    /* XP2 assembly
    0x2bcaea0: push   rbp
    0x2bcaea1: push   r15
    0x2bcaea3: push   r14
    0x2bcaea5: push   r13
    0x2bcaea7: push   r12
    0x2bcaea9: push   rbx
    0x2bcaeaa: sub    rsp,0x18
    0x2bcaeae: mov    r14,r9
    0x2bcaeb1: mov    rbx,r8
    0x2bcaeb4: mov    r15,rdx
    0x2bcaeb7: mov    r12,rsi
    0x2bcaeba: lea    r13,[rsp+0x10]
    0x2bcaebf: mov    rdi,r13
    0x2bcaec2: mov    rsi,rcx
    0x2bcaec5: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2bcaeca: lea    rbp,[rsp+0x8]
    0x2bcaecf: mov    rdi,rbp
    0x2bcaed2: mov    rsi,rbx
    0x2bcaed5: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2bcaeda: mov    rbx,rsp
    0x2bcaedd: mov    rdi,rbx
    0x2bcaee0: mov    rsi,r14
    0x2bcaee3: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2bcaee8: mov    rdi,r15
    0x2bcaeeb: mov    rsi,r13
    0x2bcaeee: mov    rdx,rbp
    0x2bcaef1: mov    rcx,rbx
    0x2bcaef4: call   1e76e30 <std::__1::function<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)>::operator()(GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID) const@plt>
    0x2bcaef9: mov    rdi,r12
    0x2bcaefc: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2bcaf01: add    rsp,0x18
    0x2bcaf05: pop    rbx
    0x2bcaf06: pop    r12
    0x2bcaf08: pop    r13
    0x2bcaf0a: pop    r14
    0x2bcaf0c: pop    r15
    0x2bcaf0e: pop    rbp
    0x2bcaf0f: ret
    */
    xp2::unimplemented(0x2bcaea0);
}

// XP2 pending 0x2df3760
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlotCoord, bool)>"> & cbf, GameCore::PlotCoord args, bool args2) {
    /* XP2 assembly
    0x2df3760: push   rbp
    0x2df3761: push   r15
    0x2df3763: push   r14
    0x2df3765: push   rbx
    0x2df3766: push   rax
    0x2df3767: mov    ebp,r8d
    0x2df376a: mov    rbx,rdx
    0x2df376d: mov    r14,rsi
    0x2df3770: mov    r15,rsp
    0x2df3773: mov    rdi,r15
    0x2df3776: mov    rsi,rcx
    0x2df3779: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2df377e: mov    rdi,rbx
    0x2df3781: mov    rsi,r15
    0x2df3784: mov    edx,ebp
    0x2df3786: call   1fb4660 <std::__1::function<void (GameCore::PlotCoord, bool)>::operator()(GameCore::PlotCoord, bool) const@plt>
    0x2df378b: mov    rdi,r14
    0x2df378e: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2df3793: add    rsp,0x8
    0x2df3797: pop    rbx
    0x2df3798: pop    r14
    0x2df379a: pop    r15
    0x2df379c: pop    rbp
    0x2df379d: ret
    */
    xp2::unimplemented(0x2df3760);
}

// XP2 pending 0x29ad170
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, int, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlotCoord, int, int)>"> & cbf, GameCore::PlotCoord args, int args2, int args3) {
    /* XP2 assembly
    0x29ad170: push   rbp
    0x29ad171: push   r15
    0x29ad173: push   r14
    0x29ad175: push   r12
    0x29ad177: push   rbx
    0x29ad178: sub    rsp,0x10
    0x29ad17c: mov    r14d,r9d
    0x29ad17f: mov    ebp,r8d
    0x29ad182: mov    rbx,rdx
    0x29ad185: mov    r15,rsi
    0x29ad188: lea    r12,[rsp+0x8]
    0x29ad18d: mov    rdi,r12
    0x29ad190: mov    rsi,rcx
    0x29ad193: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x29ad198: mov    rdi,rbx
    0x29ad19b: mov    rsi,r12
    0x29ad19e: mov    edx,ebp
    0x29ad1a0: mov    ecx,r14d
    0x29ad1a3: call   1f3cc20 <std::__1::function<void (GameCore::PlotCoord, int, int)>::operator()(GameCore::PlotCoord, int, int) const@plt>
    0x29ad1a8: mov    rdi,r15
    0x29ad1ab: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x29ad1b0: add    rsp,0x10
    0x29ad1b4: pop    rbx
    0x29ad1b5: pop    r12
    0x29ad1b7: pop    r14
    0x29ad1b9: pop    r15
    0x29ad1bb: pop    rbp
    0x29ad1bc: ret
    */
    xp2::unimplemented(0x29ad170);
}

// XP2 pending 0x2cca150
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, unsigned int, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>"> & cbf, GameCore::PlotCoord args, unsigned int args2, int args3) {
    /* XP2 assembly
    0x2cca150: push   rbp
    0x2cca151: push   r15
    0x2cca153: push   r14
    0x2cca155: push   r12
    0x2cca157: push   rbx
    0x2cca158: sub    rsp,0x10
    0x2cca15c: mov    r14d,r9d
    0x2cca15f: mov    ebp,r8d
    0x2cca162: mov    rbx,rdx
    0x2cca165: mov    r15,rsi
    0x2cca168: lea    r12,[rsp+0x8]
    0x2cca16d: mov    rdi,r12
    0x2cca170: mov    rsi,rcx
    0x2cca173: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2cca178: mov    rdi,rbx
    0x2cca17b: mov    rsi,r12
    0x2cca17e: mov    edx,ebp
    0x2cca180: mov    ecx,r14d
    0x2cca183: call   1e594e0 <std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>::operator()(GameCore::PlotCoord, unsigned int, int) const@plt>
    0x2cca188: mov    rdi,r15
    0x2cca18b: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2cca190: add    rsp,0x10
    0x2cca194: pop    rbx
    0x2cca195: pop    r12
    0x2cca197: pop    r14
    0x2cca199: pop    r15
    0x2cca19b: pop    rbp
    0x2cca19c: ret
    */
    xp2::unimplemented(0x2cca150);
}

// XP2 pending 0x28621c0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ProjectTypes, unsigned int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::ProjectTypes, unsigned int)>"> & cbf, GameCore::ProjectTypes args, unsigned int args2) {
    /* XP2 assembly
    0x28621c0: push   rbx
    0x28621c1: mov    rbx,rsi
    0x28621c4: mov    rdi,rdx
    0x28621c7: mov    esi,ecx
    0x28621c9: mov    edx,r8d
    0x28621cc: call   1ef1080 <std::__1::function<void (GameCore::ProjectTypes, unsigned int)>::operator()(GameCore::ProjectTypes, unsigned int) const@plt>
    0x28621d1: mov    rdi,rbx
    0x28621d4: pop    rbx
    0x28621d5: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28621c0);
}

// XP2 pending 0x2976010
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::RandomEventTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::RandomEventTypes)>"> & cbf, GameCore::RandomEventTypes args) {
    /* XP2 assembly
    0x2976010: push   rbx
    0x2976011: mov    rbx,rsi
    0x2976014: mov    rdi,rdx
    0x2976017: mov    esi,ecx
    0x2976019: call   1f3d460 <std::__1::function<void (GameCore::RandomEventTypes)>::operator()(GameCore::RandomEventTypes) const@plt>
    0x297601e: mov    rdi,rbx
    0x2976021: pop    rbx
    0x2976022: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2976010);
}

// XP2 pending 0x2a15480
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)>"> & cbf, GameCore::RandomEventTypes args, GameCore::PlayerTypes args2, unsigned int args3, unsigned int args4, unsigned int args5) {
    /* XP2 assembly
    0x2a15480: push   r14
    0x2a15482: push   rbx
    0x2a15483: push   rax
    0x2a15484: mov    r14,rsi
    0x2a15487: mov    eax,DWORD PTR [rsp+0x20]
    0x2a1548b: mov    ebx,DWORD PTR [rsp+0x28]
    0x2a1548f: mov    rdi,rdx
    0x2a15492: mov    esi,ecx
    0x2a15494: mov    edx,r8d
    0x2a15497: mov    ecx,r9d
    0x2a1549a: mov    r8d,eax
    0x2a1549d: mov    r9d,ebx
    0x2a154a0: call   1eb7b50 <std::__1::function<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)>::operator()(GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int) const@plt>
    0x2a154a5: mov    rdi,r14
    0x2a154a8: add    rsp,0x8
    0x2a154ac: pop    rbx
    0x2a154ad: pop    r14
    0x2a154af: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a15480);
}

// XP2 pending 0x2a15400
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &)>"> & cbf, GameCore::RandomEventTypes args, const GameCore::Game::PlayerRandomDamageArray & args2) {
    /* XP2 assembly
    0x2a15400: push   rbx
    0x2a15401: mov    rbx,rsi
    0x2a15404: mov    rdi,rdx
    0x2a15407: mov    esi,ecx
    0x2a15409: mov    rdx,r8
    0x2a1540c: call   1fb7840 <std::__1::function<void (GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&)>::operator()(GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&) const@plt>
    0x2a15411: mov    rdi,rbx
    0x2a15414: pop    rbx
    0x2a15415: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a15400);
}

// XP2 pending 0x2c0e7d0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)>"> & cbf, GameCore::ResourceTypes args, GameCore::Player::CityID args2, GameCore::Player::CityID args3) {
    /* XP2 assembly
    0x2c0e7d0: push   rbp
    0x2c0e7d1: push   r15
    0x2c0e7d3: push   r14
    0x2c0e7d5: push   r13
    0x2c0e7d7: push   r12
    0x2c0e7d9: push   rbx
    0x2c0e7da: sub    rsp,0x18
    0x2c0e7de: mov    rbx,r9
    0x2c0e7e1: mov    r14d,ecx
    0x2c0e7e4: mov    rbp,rdx
    0x2c0e7e7: mov    r15,rsi
    0x2c0e7ea: lea    r12,[rsp+0x10]
    0x2c0e7ef: mov    rdi,r12
    0x2c0e7f2: mov    rsi,r8
    0x2c0e7f5: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c0e7fa: lea    r13,[rsp+0x8]
    0x2c0e7ff: mov    rdi,r13
    0x2c0e802: mov    rsi,rbx
    0x2c0e805: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c0e80a: mov    rdi,rbp
    0x2c0e80d: mov    esi,r14d
    0x2c0e810: mov    rdx,r12
    0x2c0e813: mov    rcx,r13
    0x2c0e816: call   1f71700 <std::__1::function<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)>::operator()(GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID) const@plt>
    0x2c0e81b: mov    rdi,r15
    0x2c0e81e: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2c0e823: add    rsp,0x18
    0x2c0e827: pop    rbx
    0x2c0e828: pop    r12
    0x2c0e82a: pop    r13
    0x2c0e82c: pop    r14
    0x2c0e82e: pop    r15
    0x2c0e830: pop    rbp
    0x2c0e831: ret
    */
    xp2::unimplemented(0x2c0e7d0);
}

// XP2 pending 0x2a363b0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::TeamTypes, GameCore::VictoryTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>"> & cbf, GameCore::TeamTypes args, GameCore::VictoryTypes args2) {
    /* XP2 assembly
    0x2a363b0: push   rbx
    0x2a363b1: mov    rbx,rsi
    0x2a363b4: mov    rdi,rdx
    0x2a363b7: mov    esi,ecx
    0x2a363b9: mov    edx,r8d
    0x2a363bc: call   1e53710 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::operator()(GameCore::TeamTypes, GameCore::VictoryTypes) const@plt>
    0x2a363c1: mov    rdi,rbx
    0x2a363c4: pop    rbx
    0x2a363c5: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a363b0);
}

// XP2 pending 0x2b92790
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::TechTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::TechTypes)>"> & cbf, GameCore::TechTypes args) {
    /* XP2 assembly
    0x2b92790: push   rbx
    0x2b92791: mov    rbx,rsi
    0x2b92794: mov    rdi,rdx
    0x2b92797: mov    esi,ecx
    0x2b92799: call   1f285f0 <std::__1::function<void (GameCore::TechTypes)>::operator()(GameCore::TechTypes) const@plt>
    0x2b9279e: mov    rdi,rbx
    0x2b927a1: pop    rbx
    0x2b927a2: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b92790);
}

// XP2 pending 0x263efb0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *)>"> & cbf, GameCore::Unit::Instance * args) {
    /* XP2 assembly
    0x263efb0: push   rbx
    0x263efb1: mov    rbx,rsi
    0x263efb4: mov    rdi,rdx
    0x263efb7: mov    rsi,rcx
    0x263efba: call   1ee2460 <std::__1::function<void (GameCore::Unit::Instance*)>::operator()(GameCore::Unit::Instance*) const@plt>
    0x263efbf: mov    rdi,rbx
    0x263efc2: pop    rbx
    0x263efc3: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x263efb0);
}

// XP2 pending 0x2b09160
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)>"> & cbf, GameCore::Unit::Instance * args, GameCore::GoodyHutTypes args2) {
    /* XP2 assembly
    0x2b09160: push   rbx
    0x2b09161: mov    rbx,rsi
    0x2b09164: mov    rdi,rdx
    0x2b09167: mov    rsi,rcx
    0x2b0916a: mov    edx,r8d
    0x2b0916d: call   1e68df0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::operator()(GameCore::Unit::Instance*, GameCore::GoodyHutTypes) const@plt>
    0x2b09172: mov    rdi,rbx
    0x2b09175: pop    rbx
    0x2b09176: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b09160);
}

// XP2 pending 0x2d7d210
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)>"> & cbf, GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args2) {
    /* XP2 assembly
    0x2d7d210: push   rbx
    0x2d7d211: mov    rbx,rsi
    0x2d7d214: mov    rdi,rdx
    0x2d7d217: mov    rsi,rcx
    0x2d7d21a: mov    edx,r8d
    0x2d7d21d: call   1e48290 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>::operator()(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes) const@plt>
    0x2d7d222: mov    rdi,rbx
    0x2d7d225: pop    rbx
    0x2d7d226: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2d7d210);
}

// XP2 pending 0x29d9810
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>"> & cbf, GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args2, GameCore::YieldTypes args3, int args4) {
    /* XP2 assembly
    0x29d9810: push   rbx
    0x29d9811: mov    rbx,rsi
    0x29d9814: mov    eax,DWORD PTR [rsp+0x10]
    0x29d9818: mov    rdi,rdx
    0x29d981b: mov    rsi,rcx
    0x29d981e: mov    edx,r8d
    0x29d9821: mov    ecx,r9d
    0x29d9824: mov    r8d,eax
    0x29d9827: call   1ee7010 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::operator()(GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int) const@plt>
    0x29d982c: mov    rdi,rbx
    0x29d982f: pop    rbx
    0x29d9830: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x29d9810);
}

// XP2 pending 0x2660360
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)>"> & cbf, GameCore::Unit::Instance * args, GameCore::HeroClassTypes args2) {
    /* XP2 assembly
    0x2660360: push   rbx
    0x2660361: mov    rbx,rsi
    0x2660364: mov    rdi,rdx
    0x2660367: mov    rsi,rcx
    0x266036a: mov    edx,r8d
    0x266036d: call   1e12920 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::operator()(GameCore::Unit::Instance*, GameCore::HeroClassTypes) const@plt>
    0x2660372: mov    rdi,rbx
    0x2660375: pop    rbx
    0x2660376: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2660360);
}

// XP2 pending 0x2d9dd60
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)>"> & cbf, GameCore::Unit::Instance * args, GameCore::Map::Plot::Instance * args2, GameCore::GreatWorkTypes args3) {
    /* XP2 assembly
    0x2d9dd60: push   rbx
    0x2d9dd61: mov    rbx,rsi
    0x2d9dd64: mov    rdi,rdx
    0x2d9dd67: mov    rsi,rcx
    0x2d9dd6a: mov    rdx,r8
    0x2d9dd6d: mov    ecx,r9d
    0x2d9dd70: call   1e05fd0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::operator()(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes) const@plt>
    0x2d9dd75: mov    rdi,rbx
    0x2d9dd78: pop    rbx
    0x2d9dd79: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2d9dd60);
}

// XP2 pending 0x2c40ed0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes)>"> & cbf, GameCore::Unit::Instance * args, GameCore::UnitAbilityTypes args2) {
    /* XP2 assembly
    0x2c40ed0: push   rbx
    0x2c40ed1: mov    rbx,rsi
    0x2c40ed4: mov    rdi,rdx
    0x2c40ed7: mov    rsi,rcx
    0x2c40eda: mov    edx,r8d
    0x2c40edd: call   1ed6430 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::operator()(GameCore::Unit::Instance*, GameCore::UnitAbilityTypes) const@plt>
    0x2c40ee2: mov    rdi,rbx
    0x2c40ee5: pop    rbx
    0x2c40ee6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2c40ed0);
}

// XP2 pending 0x2c193b0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes)>"> & cbf, GameCore::Unit::Instance * args, GameCore::UnitPromotionTypes args2) {
    /* XP2 assembly
    0x2c193b0: push   rbx
    0x2c193b1: mov    rbx,rsi
    0x2c193b4: mov    rdi,rdx
    0x2c193b7: mov    rsi,rcx
    0x2c193ba: mov    edx,r8d
    0x2c193bd: call   1e0d260 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::operator()(GameCore::Unit::Instance*, GameCore::UnitPromotionTypes) const@plt>
    0x2c193c2: mov    rdi,rbx
    0x2c193c5: pop    rbx
    0x2c193c6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2c193b0);
}

// XP2 pending 0x24e7b80
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::City::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::City::Instance *)>"> & cbf, GameCore::Unit::Instance * args, const GameCore::City::Instance * args2) {
    /* XP2 assembly
    0x24e7b80: push   rbx
    0x24e7b81: mov    rbx,rsi
    0x24e7b84: mov    rdi,rdx
    0x24e7b87: mov    rsi,rcx
    0x24e7b8a: mov    rdx,r8
    0x24e7b8d: call   1e65650 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::operator()(GameCore::Unit::Instance*, GameCore::City::Instance const*) const@plt>
    0x24e7b92: mov    rdi,rbx
    0x24e7b95: pop    rbx
    0x24e7b96: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x24e7b80);
}

// XP2 pending 0x2d99ff0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &)>"> & cbf, GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args2, GameCore::Player::Instance & args3) {
    /* XP2 assembly
    0x2d99ff0: push   rbx
    0x2d99ff1: mov    rbx,rsi
    0x2d99ff4: mov    rdi,rdx
    0x2d99ff7: mov    rsi,rcx
    0x2d99ffa: mov    rdx,r8
    0x2d99ffd: mov    rcx,r9
    0x2d9a000: call   1e5b500 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::Player::Instance&)>::operator()(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::Player::Instance&) const@plt>
    0x2d9a005: mov    rdi,rbx
    0x2d9a008: pop    rbx
    0x2d9a009: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2d99ff0);
}

// XP2 pending 0x2db9fb0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)>"> & cbf, GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args2, GameCore::WMDTypes args3) {
    /* XP2 assembly
    0x2db9fb0: push   rbx
    0x2db9fb1: mov    rbx,rsi
    0x2db9fb4: mov    rdi,rdx
    0x2db9fb7: mov    rsi,rcx
    0x2db9fba: mov    rdx,r8
    0x2db9fbd: mov    ecx,r9d
    0x2db9fc0: call   1e6d9e0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::operator()(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes) const@plt>
    0x2db9fc5: mov    rdi,rbx
    0x2db9fc8: pop    rbx
    0x2db9fc9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2db9fb0);
}

// XP2 pending 0x2d7e640
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::PlotCoord &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &)>"> & cbf, GameCore::Unit::Instance * args, const GameCore::PlotCoord & args2) {
    /* XP2 assembly
    0x2d7e640: push   rbx
    0x2d7e641: mov    rbx,rsi
    0x2d7e644: mov    rdi,rdx
    0x2d7e647: mov    rsi,rcx
    0x2d7e64a: mov    rdx,r8
    0x2d7e64d: call   1f6f9b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&)>::operator()(GameCore::Unit::Instance*, GameCore::PlotCoord const&) const@plt>
    0x2d7e652: mov    rdi,rbx
    0x2d7e655: pop    rbx
    0x2d7e656: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2d7e640);
}

// XP2 pending 0x2625260
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &)>"> & cbf, GameCore::Unit::Instance * args, const GameCore::PlotCoord & args2, const GameCore::PlotCoord & args3) {
    /* XP2 assembly
    0x2625260: push   rbx
    0x2625261: mov    rbx,rsi
    0x2625264: mov    rdi,rdx
    0x2625267: mov    rsi,rcx
    0x262526a: mov    rdx,r8
    0x262526d: mov    rcx,r9
    0x2625270: call   1f550c0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::operator()(GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2625275: mov    rdi,rbx
    0x2625278: pop    rbx
    0x2625279: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2625260);
}

// XP2 pending 0x2dca9e0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)>"> & cbf, GameCore::Unit::Instance * args, const GameCore::PlotCoord & args2, int args3, GameCore::RockBandResultTypes args4) {
    /* XP2 assembly
    0x2dca9e0: push   rbx
    0x2dca9e1: mov    rbx,rsi
    0x2dca9e4: mov    eax,DWORD PTR [rsp+0x10]
    0x2dca9e8: mov    rdi,rdx
    0x2dca9eb: mov    rsi,rcx
    0x2dca9ee: mov    rdx,r8
    0x2dca9f1: mov    ecx,r9d
    0x2dca9f4: mov    r8d,eax
    0x2dca9f7: call   1ea1070 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::operator()(GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes) const@plt>
    0x2dca9fc: mov    rdi,rbx
    0x2dca9ff: pop    rbx
    0x2dcaa00: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2dca9e0);
}

// XP2 pending 0x2bf2030
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, int)>"> & cbf, GameCore::Unit::Instance * args, int args2) {
    /* XP2 assembly
    0x2bf2030: push   rbx
    0x2bf2031: mov    rbx,rsi
    0x2bf2034: mov    rdi,rdx
    0x2bf2037: mov    rsi,rcx
    0x2bf203a: mov    edx,r8d
    0x2bf203d: call   1f6dc90 <std::__1::function<void (GameCore::Unit::Instance*, int)>::operator()(GameCore::Unit::Instance*, int) const@plt>
    0x2bf2042: mov    rdi,rbx
    0x2bf2045: pop    rbx
    0x2bf2046: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2bf2030);
}

// XP2 pending 0x26a46a0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, unsigned int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, unsigned int)>"> & cbf, GameCore::Unit::Instance * args, unsigned int args2) {
    /* XP2 assembly
    0x26a46a0: push   rbx
    0x26a46a1: mov    rbx,rsi
    0x26a46a4: mov    rdi,rdx
    0x26a46a7: mov    rsi,rcx
    0x26a46aa: mov    edx,r8d
    0x26a46ad: call   1ee9c10 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::operator()(GameCore::Unit::Instance*, unsigned int) const@plt>
    0x26a46b2: mov    rdi,rbx
    0x26a46b5: pop    rbx
    0x26a46b6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x26a46a0);
}

// XP2 pending 0x2696120
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (bool)>"> & cbf, bool args) {
    /* XP2 assembly
    0x2696120: push   rbx
    0x2696121: mov    rbx,rsi
    0x2696124: mov    rdi,rdx
    0x2696127: mov    esi,ecx
    0x2696129: call   1eb6c70 <std::__1::function<void (bool)>::operator()(bool) const@plt>
    0x269612e: mov    rdi,rbx
    0x2696131: pop    rbx
    0x2696132: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2696120);
}

// XP2 pending 0x28b7ec0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance &)>"> & cbf, const GameCore::City::Instance & args) {
    /* XP2 assembly
    0x28b7ec0: push   rbx
    0x28b7ec1: mov    rbx,rsi
    0x28b7ec4: mov    rdi,rdx
    0x28b7ec7: mov    rsi,rcx
    0x28b7eca: call   1f0d780 <std::__1::function<void (GameCore::City::Instance const&)>::operator()(GameCore::City::Instance const&) const@plt>
    0x28b7ecf: mov    rdi,rbx
    0x28b7ed2: pop    rbx
    0x28b7ed3: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28b7ec0);
}

// XP2 pending 0x28c8e90
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)>"> & cbf, const GameCore::City::Instance & args, GameCore::PlayerTypes args2, bool args3) {
    /* XP2 assembly
    0x28c8e90: push   rbx
    0x28c8e91: mov    rbx,rsi
    0x28c8e94: mov    rdi,rdx
    0x28c8e97: mov    rsi,rcx
    0x28c8e9a: mov    edx,r8d
    0x28c8e9d: mov    ecx,r9d
    0x28c8ea0: call   1f33200 <std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>::operator()(GameCore::City::Instance const&, GameCore::PlayerTypes, bool) const@plt>
    0x28c8ea5: mov    rdi,rbx
    0x28c8ea8: pop    rbx
    0x28c8ea9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28c8e90);
}

// XP2 pending 0x28b8010
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *)>"> & cbf, const GameCore::City::Instance * args) {
    /* XP2 assembly
    0x28b8010: push   rbx
    0x28b8011: mov    rbx,rsi
    0x28b8014: mov    rdi,rdx
    0x28b8017: mov    rsi,rcx
    0x28b801a: call   1e6c4a0 <std::__1::function<void (GameCore::City::Instance const*)>::operator()(GameCore::City::Instance const*) const@plt>
    0x28b801f: mov    rdi,rbx
    0x28b8022: pop    rbx
    0x28b8023: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28b8010);
}

// XP2 pending 0x286c2a0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)>"> & cbf, const GameCore::City::Instance * args, GameCore::BuildingTypes args2, bool args3) {
    /* XP2 assembly
    0x286c2a0: push   rbx
    0x286c2a1: mov    rbx,rsi
    0x286c2a4: mov    rdi,rdx
    0x286c2a7: mov    rsi,rcx
    0x286c2aa: mov    edx,r8d
    0x286c2ad: mov    ecx,r9d
    0x286c2b0: call   1f3d850 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::operator()(GameCore::City::Instance const*, GameCore::BuildingTypes, bool) const@plt>
    0x286c2b5: mov    rdi,rbx
    0x286c2b8: pop    rbx
    0x286c2b9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x286c2a0);
}

// XP2 pending 0x28bd0f0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>"> & cbf, const GameCore::City::Instance * args, GameCore::PlayerTypes args2, GameCore::CityTransferTypes args3) {
    /* XP2 assembly
    0x28bd0f0: push   rbx
    0x28bd0f1: mov    rbx,rsi
    0x28bd0f4: mov    rdi,rdx
    0x28bd0f7: mov    rsi,rcx
    0x28bd0fa: mov    edx,r8d
    0x28bd0fd: mov    ecx,r9d
    0x28bd100: call   1f20520 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::operator()(GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes) const@plt>
    0x28bd105: mov    rdi,rbx
    0x28bd108: pop    rbx
    0x28bd109: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28bd0f0);
}

// XP2 pending 0x2861b80
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::ProjectTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::ProjectTypes)>"> & cbf, const GameCore::City::Instance * args, GameCore::ProjectTypes args2) {
    /* XP2 assembly
    0x2861b80: push   rbx
    0x2861b81: mov    rbx,rsi
    0x2861b84: mov    rdi,rdx
    0x2861b87: mov    rsi,rcx
    0x2861b8a: mov    edx,r8d
    0x2861b8d: call   1ed37d0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ProjectTypes)>::operator()(GameCore::City::Instance const*, GameCore::ProjectTypes) const@plt>
    0x2861b92: mov    rdi,rbx
    0x2861b95: pop    rbx
    0x2861b96: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2861b80);
}

// XP2 pending 0x28c2120
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::ResourceTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)>"> & cbf, const GameCore::City::Instance * args, GameCore::ResourceTypes args2) {
    /* XP2 assembly
    0x28c2120: push   rbx
    0x28c2121: mov    rbx,rsi
    0x28c2124: mov    rdi,rdx
    0x28c2127: mov    rsi,rcx
    0x28c212a: mov    edx,r8d
    0x28c212d: call   1f86d20 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>::operator()(GameCore::City::Instance const*, GameCore::ResourceTypes) const@plt>
    0x28c2132: mov    rdi,rbx
    0x28c2135: pop    rbx
    0x28c2136: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28c2120);
}

// XP2 pending 0x28c2560
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, bool)>"> & cbf, const GameCore::City::Instance * args, bool args2) {
    /* XP2 assembly
    0x28c2560: push   rbx
    0x28c2561: mov    rbx,rsi
    0x28c2564: mov    rdi,rdx
    0x28c2567: mov    rsi,rcx
    0x28c256a: mov    edx,r8d
    0x28c256d: call   1f5bbc0 <std::__1::function<void (GameCore::City::Instance const*, bool)>::operator()(GameCore::City::Instance const*, bool) const@plt>
    0x28c2572: mov    rdi,rbx
    0x28c2575: pop    rbx
    0x28c2576: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28c2560);
}

// XP2 pending 0x28b7f90
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, int)>"> & cbf, const GameCore::City::Instance * args, int args2) {
    /* XP2 assembly
    0x28b7f90: push   rbx
    0x28b7f91: mov    rbx,rsi
    0x28b7f94: mov    rdi,rdx
    0x28b7f97: mov    rsi,rcx
    0x28b7f9a: mov    edx,r8d
    0x28b7f9d: call   1fa7250 <std::__1::function<void (GameCore::City::Instance const*, int)>::operator()(GameCore::City::Instance const*, int) const@plt>
    0x28b7fa2: mov    rdi,rbx
    0x28b7fa5: pop    rbx
    0x28b7fa6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28b7f90);
}

// XP2 pending 0x2477370
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, unsigned int, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, unsigned int, int)>"> & cbf, const GameCore::City::Instance * args, unsigned int args2, int args3) {
    /* XP2 assembly
    0x2477370: push   rbx
    0x2477371: mov    rbx,rsi
    0x2477374: mov    rdi,rdx
    0x2477377: mov    rsi,rcx
    0x247737a: mov    edx,r8d
    0x247737d: mov    ecx,r9d
    0x2477380: call   1f5c7f0 <std::__1::function<void (GameCore::City::Instance const*, unsigned int, int)>::operator()(GameCore::City::Instance const*, unsigned int, int) const@plt>
    0x2477385: mov    rdi,rbx
    0x2477388: pop    rbx
    0x2477389: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2477370);
}

// XP2 pending 0x28e1a10
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Combat::Results &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Combat::Results &)>"> & cbf, const GameCore::Combat::Results & args) {
    /* XP2 assembly
    0x28e1a10: push   rbx
    0x28e1a11: mov    rbx,rsi
    0x28e1a14: mov    rdi,rdx
    0x28e1a17: mov    rsi,rcx
    0x28e1a1a: call   1f53dd0 <std::__1::function<void (GameCore::Combat::Results const&)>::operator()(GameCore::Combat::Results const&) const@plt>
    0x28e1a1f: mov    rdi,rbx
    0x28e1a22: pop    rbx
    0x28e1a23: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28e1a10);
}

// XP2 pending 0x2b10990
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *)>"> & cbf, const GameCore::Governor::Instance * args) {
    /* XP2 assembly
    0x2b10990: push   rbx
    0x2b10991: mov    rbx,rsi
    0x2b10994: mov    rdi,rdx
    0x2b10997: mov    rsi,rcx
    0x2b1099a: call   1f86890 <std::__1::function<void (GameCore::Governor::Instance const*)>::operator()(GameCore::Governor::Instance const*) const@plt>
    0x2b1099f: mov    rdi,rbx
    0x2b109a2: pop    rbx
    0x2b109a3: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b10990);
}

// XP2 pending 0x2b10a10
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)>"> & cbf, const GameCore::Governor::Instance * args, GameCore::GovernorPromotionTypes args2) {
    /* XP2 assembly
    0x2b10a10: push   rbx
    0x2b10a11: mov    rbx,rsi
    0x2b10a14: mov    rdi,rdx
    0x2b10a17: mov    rsi,rcx
    0x2b10a1a: mov    edx,r8d
    0x2b10a1d: call   1e37450 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::operator()(GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes) const@plt>
    0x2b10a22: mov    rdi,rbx
    0x2b10a25: pop    rbx
    0x2b10a26: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b10a10);
}

// XP2 pending 0x2a38f60
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *, const GameCore::City::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *)>"> & cbf, const GameCore::Governor::Instance * args, const GameCore::City::Instance * args2) {
    /* XP2 assembly
    0x2a38f60: push   rbx
    0x2a38f61: mov    rbx,rsi
    0x2a38f64: mov    rdi,rdx
    0x2a38f67: mov    rsi,rcx
    0x2a38f6a: mov    rdx,r8
    0x2a38f6d: call   1f57170 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::City::Instance const*)>::operator()(GameCore::Governor::Instance const*, GameCore::City::Instance const*) const@plt>
    0x2a38f72: mov    rdi,rbx
    0x2a38f75: pop    rbx
    0x2a38f76: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a38f60);
}

// XP2 pending 0x2b091e0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)>"> & cbf, const GameCore::Map::Plot::Instance * args, GameCore::GoodyHutTypes args2) {
    /* XP2 assembly
    0x2b091e0: push   rbx
    0x2b091e1: mov    rbx,rsi
    0x2b091e4: mov    rdi,rdx
    0x2b091e7: mov    rsi,rcx
    0x2b091ea: mov    edx,r8d
    0x2b091ed: call   1f851d0 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)>::operator()(GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes) const@plt>
    0x2b091f2: mov    rdi,rbx
    0x2b091f5: pop    rbx
    0x2b091f6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b091e0);
}

// XP2 pending 0x2bd3e40
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Map::Plot::Instance *, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Map::Plot::Instance *, int)>"> & cbf, const GameCore::Map::Plot::Instance * args, int args2) {
    /* XP2 assembly
    0x2bd3e40: push   rbx
    0x2bd3e41: mov    rbx,rsi
    0x2bd3e44: mov    rdi,rdx
    0x2bd3e47: mov    rsi,rcx
    0x2bd3e4a: mov    edx,r8d
    0x2bd3e4d: call   1ef8bf0 <std::__1::function<void (GameCore::Map::Plot::Instance const*, int)>::operator()(GameCore::Map::Plot::Instance const*, int) const@plt>
    0x2bd3e52: mov    rdi,rbx
    0x2bd3e55: pop    rbx
    0x2bd3e56: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2bd3e40);
}

// XP2 pending 0x281dcc0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *)>"> & cbf, const GameCore::Player::Instance & args, GameCore::City::Instance * args2, GameCore::Map::Plot::Instance * args3) {
    /* XP2 assembly
    0x281dcc0: push   rbx
    0x281dcc1: mov    rbx,rsi
    0x281dcc4: mov    rdi,rdx
    0x281dcc7: mov    rsi,rcx
    0x281dcca: mov    rdx,r8
    0x281dccd: mov    rcx,r9
    0x281dcd0: call   1fb7ac0 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>::operator()(GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*) const@plt>
    0x281dcd5: mov    rdi,rbx
    0x281dcd8: pop    rbx
    0x281dcd9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x281dcc0);
}

// XP2 pending 0x2159a80
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::PlayerTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance &, GameCore::PlayerTypes)>"> & cbf, const GameCore::Player::Instance & args, GameCore::PlayerTypes args2) {
    /* XP2 assembly
    0x2159a80: push   rbx
    0x2159a81: mov    rbx,rsi
    0x2159a84: mov    rdi,rdx
    0x2159a87: mov    rsi,rcx
    0x2159a8a: mov    edx,r8d
    0x2159a8d: call   1f62b10 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::PlayerTypes)>::operator()(GameCore::Player::Instance const&, GameCore::PlayerTypes) const@plt>
    0x2159a92: mov    rdi,rbx
    0x2159a95: pop    rbx
    0x2159a96: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2159a80);
}

// XP2 pending 0x26ddcc0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *)>"> & cbf, const GameCore::Player::Instance & args, GameCore::PlayerTypes args2, const char * args3) {
    /* XP2 assembly
    0x26ddcc0: push   rbx
    0x26ddcc1: mov    rbx,rsi
    0x26ddcc4: mov    rdi,rdx
    0x26ddcc7: mov    rsi,rcx
    0x26ddcca: mov    edx,r8d
    0x26ddccd: mov    rcx,r9
    0x26ddcd0: call   1f60980 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*)>::operator()(GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*) const@plt>
    0x26ddcd5: mov    rdi,rbx
    0x26ddcd8: pop    rbx
    0x26ddcd9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x26ddcc0);
}

// XP2 pending 0x2b7b370
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int)>"> & cbf, const GameCore::Player::Instance & args, GameCore::ResourceTypes args2, int args3) {
    /* XP2 assembly
    0x2b7b370: push   rbx
    0x2b7b371: mov    rbx,rsi
    0x2b7b374: mov    rdi,rdx
    0x2b7b377: mov    rsi,rcx
    0x2b7b37a: mov    edx,r8d
    0x2b7b37d: mov    ecx,r9d
    0x2b7b380: call   1e9ee60 <std::__1::function<void (GameCore::Player::Instance const&, GameCore::ResourceTypes, int)>::operator()(GameCore::Player::Instance const&, GameCore::ResourceTypes, int) const@plt>
    0x2b7b385: mov    rdi,rbx
    0x2b7b388: pop    rbx
    0x2b7b389: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b7b370);
}

// XP2 pending 0x21de790
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, int, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance &, int, bool)>"> & cbf, const GameCore::Player::Instance & args, int args2, bool args3) {
    /* XP2 assembly
    0x21de790: push   rbx
    0x21de791: mov    rbx,rsi
    0x21de794: mov    rdi,rdx
    0x21de797: mov    rsi,rcx
    0x21de79a: mov    edx,r8d
    0x21de79d: mov    ecx,r9d
    0x21de7a0: call   1f3f1f0 <std::__1::function<void (GameCore::Player::Instance const&, int, bool)>::operator()(GameCore::Player::Instance const&, int, bool) const@plt>
    0x21de7a5: mov    rdi,rbx
    0x21de7a8: pop    rbx
    0x21de7a9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x21de790);
}

// XP2 pending 0x2b4df40
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *)>"> & cbf, const GameCore::Player::Instance * args) {
    /* XP2 assembly
    0x2b4df40: push   rbx
    0x2b4df41: mov    rbx,rsi
    0x2b4df44: mov    rdi,rdx
    0x2b4df47: mov    rsi,rcx
    0x2b4df4a: call   1eaa600 <std::__1::function<void (GameCore::Player::Instance const*)>::operator()(GameCore::Player::Instance const*) const@plt>
    0x2b4df4f: mov    rdi,rbx
    0x2b4df52: pop    rbx
    0x2b4df53: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b4df40);
}

// XP2 pending 0x2a9a420
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)>"> & cbf, const GameCore::Player::Instance * args, GameCore::GovernmentTypes args2, GameCore::GovernmentTypes args3, int args4) {
    /* XP2 assembly
    0x2a9a420: push   rbx
    0x2a9a421: mov    rbx,rsi
    0x2a9a424: mov    eax,DWORD PTR [rsp+0x10]
    0x2a9a428: mov    rdi,rdx
    0x2a9a42b: mov    rsi,rcx
    0x2a9a42e: mov    edx,r8d
    0x2a9a431: mov    ecx,r9d
    0x2a9a434: mov    r8d,eax
    0x2a9a437: call   1e37260 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)>::operator()(GameCore::Player::Instance const*, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int) const@plt>
    0x2a9a43c: mov    rdi,rbx
    0x2a9a43f: pop    rbx
    0x2a9a440: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a9a420);
}

// XP2 pending 0x26a3e10
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::HeroClassTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes)>"> & cbf, const GameCore::Player::Instance * args, GameCore::HeroClassTypes args2) {
    /* XP2 assembly
    0x26a3e10: push   rbx
    0x26a3e11: mov    rbx,rsi
    0x26a3e14: mov    rdi,rdx
    0x26a3e17: mov    rsi,rcx
    0x26a3e1a: mov    edx,r8d
    0x26a3e1d: call   1f3aa60 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::HeroClassTypes)>::operator()(GameCore::Player::Instance const*, GameCore::HeroClassTypes) const@plt>
    0x26a3e22: mov    rdi,rbx
    0x26a3e25: pop    rbx
    0x26a3e26: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x26a3e10);
}

// XP2 pending 0x2bf20b0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)>"> & cbf, const GameCore::Player::Instance * args, GameCore::PlayerIntroductionTypes args2) {
    /* XP2 assembly
    0x2bf20b0: push   rbx
    0x2bf20b1: mov    rbx,rsi
    0x2bf20b4: mov    rdi,rdx
    0x2bf20b7: mov    rsi,rcx
    0x2bf20ba: mov    edx,r8d
    0x2bf20bd: call   1fa97e0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::operator()(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes) const@plt>
    0x2bf20c2: mov    rdi,rbx
    0x2bf20c5: pop    rbx
    0x2bf20c6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2bf20b0);
}

// XP2 pending 0x29931f0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)>"> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2) {
    /* XP2 assembly
    0x29931f0: push   rbx
    0x29931f1: mov    rbx,rsi
    0x29931f4: mov    rdi,rdx
    0x29931f7: mov    rsi,rcx
    0x29931fa: mov    rdx,r8
    0x29931fd: call   1eea170 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::operator()(GameCore::Player::Instance const*, GameCore::Player::Instance const*) const@plt>
    0x2993202: mov    rdi,rbx
    0x2993205: pop    rbx
    0x2993206: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x29931f0);
}

// XP2 pending 0x2993220
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)>"> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2, GameCore::AllianceTypes args3) {
    /* XP2 assembly
    0x2993220: push   rbx
    0x2993221: mov    rbx,rsi
    0x2993224: mov    rdi,rdx
    0x2993227: mov    rsi,rcx
    0x299322a: mov    rdx,r8
    0x299322d: mov    ecx,r9d
    0x2993230: call   1ee3190 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::operator()(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes) const@plt>
    0x2993235: mov    rdi,rbx
    0x2993238: pop    rbx
    0x2993239: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2993220);
}

// XP2 pending 0x2083c10
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)>"> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2, GameCore::Diplomacy::Deal::ProposalAction args3, const GameCore::Diplomacy::Deal::Instance & args4) {
    /* XP2 assembly
    0x2083c10: push   rbx
    0x2083c11: mov    rbx,rsi
    0x2083c14: mov    rax,QWORD PTR [rsp+0x10]
    0x2083c19: mov    rdi,rdx
    0x2083c1c: mov    rsi,rcx
    0x2083c1f: mov    rdx,r8
    0x2083c22: mov    ecx,r9d
    0x2083c25: mov    r8,rax
    0x2083c28: call   1e63470 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)>::operator()(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&) const@plt>
    0x2083c2d: mov    rdi,rbx
    0x2083c30: pop    rbx
    0x2083c31: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2083c10);
}

// XP2 pending 0x2ada300
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes)>"> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2, GameCore::PromiseTypes args3) {
    /* XP2 assembly
    0x2ada300: push   rbx
    0x2ada301: mov    rbx,rsi
    0x2ada304: mov    rdi,rdx
    0x2ada307: mov    rsi,rcx
    0x2ada30a: mov    rdx,r8
    0x2ada30d: mov    ecx,r9d
    0x2ada310: call   1e21160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::PromiseTypes)>::operator()(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::PromiseTypes) const@plt>
    0x2ada315: mov    rdi,rbx
    0x2ada318: pop    rbx
    0x2ada319: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2ada300);
}

// XP2 pending 0x2ad85f0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)>"> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2, unsigned int args3) {
    /* XP2 assembly
    0x2ad85f0: push   rbx
    0x2ad85f1: mov    rbx,rsi
    0x2ad85f4: mov    rdi,rdx
    0x2ad85f7: mov    rsi,rcx
    0x2ad85fa: mov    rdx,r8
    0x2ad85fd: mov    ecx,r9d
    0x2ad8600: call   1e81a80 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::operator()(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int) const@plt>
    0x2ad8605: mov    rdi,rbx
    0x2ad8608: pop    rbx
    0x2ad8609: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2ad85f0);
}

// XP2 pending 0x28e26a0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes)>"> & cbf, const GameCore::Player::Instance * args, const GameCore::PlotCoord & args2, GameCore::WMDTypes args3) {
    /* XP2 assembly
    0x28e26a0: push   rbx
    0x28e26a1: mov    rbx,rsi
    0x28e26a4: mov    rdi,rdx
    0x28e26a7: mov    rsi,rcx
    0x28e26aa: mov    rdx,r8
    0x28e26ad: mov    ecx,r9d
    0x28e26b0: call   1ecc3b0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::operator()(GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes) const@plt>
    0x28e26b5: mov    rdi,rbx
    0x28e26b8: pop    rbx
    0x28e26b9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28e26a0);
}

// XP2 pending 0x2b89d10
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, int)>"> & cbf, const GameCore::Player::Instance * args, int args2) {
    /* XP2 assembly
    0x2b89d10: push   rbx
    0x2b89d11: mov    rbx,rsi
    0x2b89d14: mov    rdi,rdx
    0x2b89d17: mov    rsi,rcx
    0x2b89d1a: mov    edx,r8d
    0x2b89d1d: call   1e70c80 <std::__1::function<void (GameCore::Player::Instance const*, int)>::operator()(GameCore::Player::Instance const*, int) const@plt>
    0x2b89d22: mov    rdi,rbx
    0x2b89d25: pop    rbx
    0x2b89d26: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2b89d10);
}

// XP2 pending 0x2bc7fa0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, int, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, int, int)>"> & cbf, const GameCore::Player::Instance * args, int args2, int args3) {
    /* XP2 assembly
    0x2bc7fa0: push   rbx
    0x2bc7fa1: mov    rbx,rsi
    0x2bc7fa4: mov    rdi,rdx
    0x2bc7fa7: mov    rsi,rcx
    0x2bc7faa: mov    edx,r8d
    0x2bc7fad: mov    ecx,r9d
    0x2bc7fb0: call   1ec4830 <std::__1::function<void (GameCore::Player::Instance const*, int, int)>::operator()(GameCore::Player::Instance const*, int, int) const@plt>
    0x2bc7fb5: mov    rdi,rbx
    0x2bc7fb8: pop    rbx
    0x2bc7fb9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2bc7fa0);
}

// XP2 pending 0x249ae50
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, unsigned int, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, unsigned int, int)>"> & cbf, const GameCore::Player::Instance * args, unsigned int args2, int args3) {
    /* XP2 assembly
    0x249ae50: push   rbx
    0x249ae51: mov    rbx,rsi
    0x249ae54: mov    rdi,rdx
    0x249ae57: mov    rsi,rcx
    0x249ae5a: mov    edx,r8d
    0x249ae5d: mov    ecx,r9d
    0x249ae60: call   1fb1960 <std::__1::function<void (GameCore::Player::Instance const*, unsigned int, int)>::operator()(GameCore::Player::Instance const*, unsigned int, int) const@plt>
    0x249ae65: mov    rdi,rbx
    0x249ae68: pop    rbx
    0x249ae69: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x249ae50);
}

// XP2 pending 0x2bcecc0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes)>"> & cbf, const GameCore::PlotCoord & args, GameCore::RouteTypes args2, GameCore::PlayerTypes args3) {
    /* XP2 assembly
    0x2bcecc0: push   rbx
    0x2bcecc1: mov    rbx,rsi
    0x2bcecc4: mov    rdi,rdx
    0x2bcecc7: mov    rsi,rcx
    0x2bcecca: mov    edx,r8d
    0x2bceccd: mov    ecx,r9d
    0x2bcecd0: call   1ee3250 <std::__1::function<void (GameCore::PlotCoord const&, GameCore::RouteTypes, GameCore::PlayerTypes)>::operator()(GameCore::PlotCoord const&, GameCore::RouteTypes, GameCore::PlayerTypes) const@plt>
    0x2bcecd5: mov    rdi,rbx
    0x2bcecd8: pop    rbx
    0x2bcecd9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2bcecc0);
}

// XP2 pending 0x28e1a80
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *)>"> & cbf, const GameCore::Unit::Instance * args) {
    /* XP2 assembly
    0x28e1a80: push   rbx
    0x28e1a81: mov    rbx,rsi
    0x28e1a84: mov    rdi,rdx
    0x28e1a87: mov    rsi,rcx
    0x28e1a8a: call   1f54dd0 <std::__1::function<void (GameCore::Unit::Instance const*)>::operator()(GameCore::Unit::Instance const*) const@plt>
    0x28e1a8f: mov    rdi,rbx
    0x28e1a92: pop    rbx
    0x28e1a93: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28e1a80);
}

// XP2 pending 0x2bc5d50
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::ContinentTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes)>"> & cbf, const GameCore::Unit::Instance * args, GameCore::ContinentTypes args2) {
    /* XP2 assembly
    0x2bc5d50: push   rbx
    0x2bc5d51: mov    rbx,rsi
    0x2bc5d54: mov    rdi,rdx
    0x2bc5d57: mov    rsi,rcx
    0x2bc5d5a: mov    edx,r8d
    0x2bc5d5d: call   1ee4580 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes)>::operator()(GameCore::Unit::Instance const*, GameCore::ContinentTypes) const@plt>
    0x2bc5d62: mov    rdi,rbx
    0x2bc5d65: pop    rbx
    0x2bc5d66: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2bc5d50);
}

// XP2 pending 0x2bc5e80
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord)>"> & cbf, const GameCore::Unit::Instance * args, GameCore::FeatureTypes args2, GameCore::PlotCoord args3) {
    /* XP2 assembly
    0x2bc5e80: push   rbp
    0x2bc5e81: push   r15
    0x2bc5e83: push   r14
    0x2bc5e85: push   r12
    0x2bc5e87: push   rbx
    0x2bc5e88: sub    rsp,0x10
    0x2bc5e8c: mov    r14d,r8d
    0x2bc5e8f: mov    rbx,rcx
    0x2bc5e92: mov    rbp,rdx
    0x2bc5e95: mov    r15,rsi
    0x2bc5e98: lea    r12,[rsp+0x8]
    0x2bc5e9d: mov    rdi,r12
    0x2bc5ea0: mov    rsi,r9
    0x2bc5ea3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2bc5ea8: mov    rdi,rbp
    0x2bc5eab: mov    rsi,rbx
    0x2bc5eae: mov    edx,r14d
    0x2bc5eb1: mov    rcx,r12
    0x2bc5eb4: call   1ebb250 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)>::operator()(GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord) const@plt>
    0x2bc5eb9: mov    rdi,r15
    0x2bc5ebc: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2bc5ec1: add    rsp,0x10
    0x2bc5ec5: pop    rbx
    0x2bc5ec6: pop    r12
    0x2bc5ec8: pop    r14
    0x2bc5eca: pop    r15
    0x2bc5ecc: pop    rbp
    0x2bc5ecd: ret
    */
    xp2::unimplemented(0x2bc5e80);
}

// XP2 pending 0x28e1b00
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>"> & cbf, const GameCore::Unit::Instance * args, GameCore::ImprovementTypes args2, GameCore::BuildingTypes args3, GameCore::DistrictTypes args4, int args5) {
    /* XP2 assembly
    0x28e1b00: push   r14
    0x28e1b02: push   rbx
    0x28e1b03: push   rax
    0x28e1b04: mov    r14,rsi
    0x28e1b07: mov    eax,DWORD PTR [rsp+0x20]
    0x28e1b0b: mov    ebx,DWORD PTR [rsp+0x28]
    0x28e1b0f: mov    rdi,rdx
    0x28e1b12: mov    rsi,rcx
    0x28e1b15: mov    edx,r8d
    0x28e1b18: mov    ecx,r9d
    0x28e1b1b: mov    r8d,eax
    0x28e1b1e: mov    r9d,ebx
    0x28e1b21: call   1ee8b80 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>::operator()(GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int) const@plt>
    0x28e1b26: mov    rdi,r14
    0x28e1b29: add    rsp,0x8
    0x28e1b2d: pop    rbx
    0x28e1b2e: pop    r14
    0x28e1b30: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28e1b00);
}

// XP2 pending 0x2bec1c0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int)>"> & cbf, const GameCore::Unit::Instance * args, GameCore::PlayerTypes args2, int args3) {
    /* XP2 assembly
    0x2bec1c0: push   rbx
    0x2bec1c1: mov    rbx,rsi
    0x2bec1c4: mov    rdi,rdx
    0x2bec1c7: mov    rsi,rcx
    0x2bec1ca: mov    edx,r8d
    0x2bec1cd: mov    ecx,r9d
    0x2bec1d0: call   1e47290 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlayerTypes, int)>::operator()(GameCore::Unit::Instance const*, GameCore::PlayerTypes, int) const@plt>
    0x2bec1d5: mov    rdi,rbx
    0x2bec1d8: pop    rbx
    0x2bec1d9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2bec1c0);
}

// XP2 pending 0x2c48480
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *)>"> & cbf, const GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args2) {
    /* XP2 assembly
    0x2c48480: push   rbx
    0x2c48481: mov    rbx,rsi
    0x2c48484: mov    rdi,rdx
    0x2c48487: mov    rsi,rcx
    0x2c4848a: mov    rdx,r8
    0x2c4848d: call   1e53430 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)>::operator()(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*) const@plt>
    0x2c48492: mov    rdi,rbx
    0x2c48495: pop    rbx
    0x2c48496: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2c48480);
}

// XP2 pending 0x28e1990
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *)>"> & cbf, const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args2) {
    /* XP2 assembly
    0x28e1990: push   rbx
    0x28e1991: mov    rbx,rsi
    0x28e1994: mov    rdi,rdx
    0x28e1997: mov    rsi,rcx
    0x28e199a: mov    rdx,r8
    0x28e199d: call   1e590a0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)>::operator()(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*) const@plt>
    0x28e19a2: mov    rdi,rbx
    0x28e19a5: pop    rbx
    0x28e19a6: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28e1990);
}

// XP2 pending 0x2c0eaa0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord)>"> & cbf, const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args2, GameCore::PlotCoord args3) {
    /* XP2 assembly
    0x2c0eaa0: push   r15
    0x2c0eaa2: push   r14
    0x2c0eaa4: push   r13
    0x2c0eaa6: push   r12
    0x2c0eaa8: push   rbx
    0x2c0eaa9: sub    rsp,0x10
    0x2c0eaad: mov    r14,r8
    0x2c0eab0: mov    r15,rcx
    0x2c0eab3: mov    rbx,rdx
    0x2c0eab6: mov    r12,rsi
    0x2c0eab9: lea    r13,[rsp+0x8]
    0x2c0eabe: mov    rdi,r13
    0x2c0eac1: mov    rsi,r9
    0x2c0eac4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c0eac9: mov    rdi,rbx
    0x2c0eacc: mov    rsi,r15
    0x2c0eacf: mov    rdx,r14
    0x2c0ead2: mov    rcx,r13
    0x2c0ead5: call   1e2ee30 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>::operator()(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord) const@plt>
    0x2c0eada: mov    rdi,r12
    0x2c0eadd: call   1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    0x2c0eae2: add    rsp,0x10
    0x2c0eae6: pop    rbx
    0x2c0eae7: pop    r12
    0x2c0eae9: pop    r13
    0x2c0eaeb: pop    r14
    0x2c0eaed: pop    r15
    0x2c0eaef: ret
    */
    xp2::unimplemented(0x2c0eaa0);
}

// XP2 pending 0x2c19430
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, int)>"> & cbf, const GameCore::Unit::Instance * args, int args2) {
    /* XP2 assembly
    0x2c19430: push   rbx
    0x2c19431: mov    rbx,rsi
    0x2c19434: mov    rdi,rdx
    0x2c19437: mov    rsi,rcx
    0x2c1943a: mov    edx,r8d
    0x2c1943d: call   1e52fb0 <std::__1::function<void (GameCore::Unit::Instance const*, int)>::operator()(GameCore::Unit::Instance const*, int) const@plt>
    0x2c19442: mov    rdi,rbx
    0x2c19445: pop    rbx
    0x2c19446: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2c19430);
}

// XP2 pending 0x28e1bc0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, int, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, int, int)>"> & cbf, const GameCore::Unit::Instance * args, int args2, int args3) {
    /* XP2 assembly
    0x28e1bc0: push   rbx
    0x28e1bc1: mov    rbx,rsi
    0x28e1bc4: mov    rdi,rdx
    0x28e1bc7: mov    rsi,rcx
    0x28e1bca: mov    edx,r8d
    0x28e1bcd: mov    ecx,r9d
    0x28e1bd0: call   1ed5f60 <std::__1::function<void (GameCore::Unit::Instance const*, int, int)>::operator()(GameCore::Unit::Instance const*, int, int) const@plt>
    0x28e1bd5: mov    rdi,rbx
    0x28e1bd8: pop    rbx
    0x28e1bd9: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x28e1bc0);
}

// XP2 pending 0x2455570
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState)>"> & cbf, const GameEffects::IRequirement * args, GameEffects::RequirementState args2, GameEffects::RequirementState args3) {
    /* XP2 assembly
    0x2455570: push   rbx
    0x2455571: mov    rbx,rsi
    0x2455574: mov    rdi,rdx
    0x2455577: mov    rsi,rcx
    0x245557a: mov    edx,r8d
    0x245557d: mov    ecx,r9d
    0x2455580: call   1f28bf0 <std::__1::function<void (GameEffects::IRequirement const*, GameEffects::RequirementState, GameEffects::RequirementState)>::operator()(GameEffects::IRequirement const*, GameEffects::RequirementState, GameEffects::RequirementState) const@plt>
    0x2455585: mov    rdi,rbx
    0x2455588: pop    rbx
    0x2455589: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2455570);
}

// XP2 pending 0x244cc80
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState)>"> & cbf, const GameEffects::IRequirementSet * args, GameEffects::RequirementState args2, GameEffects::RequirementState args3) {
    /* XP2 assembly
    0x244cc80: push   rbx
    0x244cc81: mov    rbx,rsi
    0x244cc84: mov    rdi,rdx
    0x244cc87: mov    rsi,rcx
    0x244cc8a: mov    edx,r8d
    0x244cc8d: mov    ecx,r9d
    0x244cc90: call   1eb37d0 <std::__1::function<void (GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState)>::operator()(GameEffects::IRequirementSet const*, GameEffects::RequirementState, GameEffects::RequirementState) const@plt>
    0x244cc95: mov    rdi,rbx
    0x244cc98: pop    rbx
    0x244cc99: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x244cc80);
}

// XP2 pending 0x25ded90
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const std::__1::shared_ptr<GameEffects::IModifierObject> &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &)>"> & cbf, const xp2::Type<"std::__1::shared_ptr<GameEffects::IModifierObject>"> & args) {
    /* XP2 assembly
    0x25ded90: push   rbx
    0x25ded91: mov    rbx,rsi
    0x25ded94: mov    rdi,rdx
    0x25ded97: mov    rsi,rcx
    0x25ded9a: call   1f71f20 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> const&)>::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x25ded9f: mov    rdi,rbx
    0x25deda2: pop    rbx
    0x25deda3: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x25ded90);
}

// XP2 pending 0x29ddfb0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (int, GameCore::MomentTypes, GameCore::PlayerTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes)>"> & cbf, int args, GameCore::MomentTypes args2, GameCore::PlayerTypes args3) {
    /* XP2 assembly
    0x29ddfb0: push   rbx
    0x29ddfb1: mov    rbx,rsi
    0x29ddfb4: mov    rdi,rdx
    0x29ddfb7: mov    esi,ecx
    0x29ddfb9: mov    edx,r8d
    0x29ddfbc: mov    ecx,r9d
    0x29ddfbf: call   1f3b0d0 <std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes)>::operator()(int, GameCore::MomentTypes, GameCore::PlayerTypes) const@plt>
    0x29ddfc4: mov    rdi,rbx
    0x29ddfc7: pop    rbx
    0x29ddfc8: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x29ddfb0);
}

// XP2 pending 0x29a7270
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)>"> & cbf, int args, GameCore::MomentTypes args2, GameCore::PlayerTypes args3, GameCore::PlayerTypes args4) {
    /* XP2 assembly
    0x29a7270: push   rbx
    0x29a7271: mov    rbx,rsi
    0x29a7274: mov    eax,DWORD PTR [rsp+0x10]
    0x29a7278: mov    rdi,rdx
    0x29a727b: mov    esi,ecx
    0x29a727d: mov    edx,r8d
    0x29a7280: mov    ecx,r9d
    0x29a7283: mov    r8d,eax
    0x29a7286: call   1f49830 <std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)>::operator()(int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x29a728b: mov    rdi,rbx
    0x29a728e: pop    rbx
    0x29a728f: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x29a7270);
}

// XP2 pending 0x2443150
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (std::__1::shared_ptr<GameEffects::IModifierObject> &)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> &)>"> & cbf, xp2::Type<"std::__1::shared_ptr<GameEffects::IModifierObject>"> & args) {
    /* XP2 assembly
    0x2443150: push   rbx
    0x2443151: mov    rbx,rsi
    0x2443154: mov    rdi,rdx
    0x2443157: mov    rsi,rcx
    0x244315a: call   1ed39f0 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&)>::operator()(std::__1::shared_ptr<GameEffects::IModifierObject>&) const@plt>
    0x244315f: mov    rdi,rbx
    0x2443162: pop    rbx
    0x2443163: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2443150);
}

// XP2 pending 0x243f4f0
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool)>"> & cbf, xp2::Type<"std::__1::shared_ptr<GameEffects::IModifierObject>"> & args, bool args2) {
    /* XP2 assembly
    0x243f4f0: push   rbx
    0x243f4f1: mov    rbx,rsi
    0x243f4f4: mov    rdi,rdx
    0x243f4f7: mov    rsi,rcx
    0x243f4fa: mov    edx,r8d
    0x243f4fd: call   1e065b0 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&, bool)>::operator()(std::__1::shared_ptr<GameEffects::IModifierObject>&, bool) const@plt>
    0x243f502: mov    rdi,rbx
    0x243f505: pop    rbx
    0x243f506: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x243f4f0);
}

// XP2 pending 0x2a0d980
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (unsigned int)>"> & cbf, unsigned int args) {
    /* XP2 assembly
    0x2a0d980: push   rbx
    0x2a0d981: mov    rbx,rsi
    0x2a0d984: mov    rdi,rdx
    0x2a0d987: mov    esi,ecx
    0x2a0d989: call   1e27a20 <std::__1::function<void (unsigned int)>::operator()(unsigned int) const@plt>
    0x2a0d98e: mov    rdi,rbx
    0x2a0d991: pop    rbx
    0x2a0d992: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a0d980);
}

// XP2 pending 0x26b3670
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int, int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (unsigned int, int)>"> & cbf, unsigned int args, int args2) {
    /* XP2 assembly
    0x26b3670: push   rbx
    0x26b3671: mov    rbx,rsi
    0x26b3674: mov    rdi,rdx
    0x26b3677: mov    esi,ecx
    0x26b3679: mov    edx,r8d
    0x26b367c: call   1f27f50 <std::__1::function<void (unsigned int, int)>::operator()(unsigned int, int) const@plt>
    0x26b3681: mov    rdi,rbx
    0x26b3684: pop    rbx
    0x26b3685: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x26b3670);
}

// XP2 pending 0x2a0da00
bool CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int, unsigned int)">>::Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (unsigned int, unsigned int)>"> & cbf, unsigned int args, unsigned int args2) {
    /* XP2 assembly
    0x2a0da00: push   rbx
    0x2a0da01: mov    rbx,rsi
    0x2a0da04: mov    rdi,rdx
    0x2a0da07: mov    esi,ecx
    0x2a0da09: mov    edx,r8d
    0x2a0da0c: call   1f5e880 <std::__1::function<void (unsigned int, unsigned int)>::operator()(unsigned int, unsigned int) const@plt>
    0x2a0da11: mov    rdi,rbx
    0x2a0da14: pop    rbx
    0x2a0da15: jmp    1e86200 <GameCore::Message::SignalBase::CollectorDefault<void>::operator()()@plt>
    */
    xp2::unimplemented(0x2a0da00);
}

// XP2 pending 0x21a6df0
bool CollectorInvocation<xp2::Type<"GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>, GameCore::PlotCoord (GameCore::PlayerTypes, int)">>::Invoke(xp2::Type<"GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>"> & collector, const xp2::Type<"std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)>"> & cbf, GameCore::PlayerTypes args, int args2) {
    /* XP2 assembly
    0x21a6df0: push   r14
    0x21a6df2: push   rbx
    0x21a6df3: push   rax
    0x21a6df4: mov    rbx,rsi
    0x21a6df7: mov    r14,rsp
    0x21a6dfa: mov    rdi,r14
    0x21a6dfd: mov    rsi,rdx
    0x21a6e00: mov    edx,ecx
    0x21a6e02: mov    ecx,r8d
    0x21a6e05: call   1ef8cf0 <std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)>::operator()(GameCore::PlayerTypes, int) const@plt>
    0x21a6e0a: mov    rdi,rbx
    0x21a6e0d: mov    rsi,r14
    0x21a6e10: call   1f555b0 <GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>::operator()(GameCore::PlotCoord)@plt>
    0x21a6e15: add    rsp,0x8
    0x21a6e19: pop    rbx
    0x21a6e1a: pop    r14
    0x21a6e1c: ret
    */
    xp2::unimplemented(0x21a6df0);
}

// XP2 pending 0x2026fa0
bool CollectorInvocation<xp2::Type<"GameCore::Player::Signals::CollectorOne, GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)">>::Invoke(xp2::Type<"GameCore::Player::Signals::CollectorOne"> & collector, const xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>"> & cbf, xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>"> args) {
    /* XP2 assembly
    0x2026fa0: push   r15
    0x2026fa2: push   r14
    0x2026fa4: push   rbx
    0x2026fa5: sub    rsp,0x30
    0x2026fa9: mov    rbx,rdx
    0x2026fac: mov    r14,rsi
    0x2026faf: mov    r15,rsp
    0x2026fb2: mov    rdi,r15
    0x2026fb5: mov    rsi,rcx
    0x2026fb8: call   1f04c10 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::function(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> const&)@plt>
    0x2026fbd: mov    rdi,rbx
    0x2026fc0: mov    rsi,r15
    0x2026fc3: call   1f9b6e0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::operator()(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>) const@plt>
    0x2026fc8: mov    rdi,r14
    0x2026fcb: mov    esi,eax
    0x2026fcd: call   1ef94d0 <GameCore::Player::Signals::CollectorOne::operator()(GameCore::AI::OffTurnProcessingStatus)@plt>
    0x2026fd2: mov    ebx,eax
    0x2026fd4: mov    rdi,rsp
    0x2026fd7: call   1e87670 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::~function()@plt>
    0x2026fdc: mov    eax,ebx
    0x2026fde: add    rsp,0x30
    0x2026fe2: pop    rbx
    0x2026fe3: pop    r14
    0x2026fe5: pop    r15
    0x2026fe7: ret
    0x2026fe8: mov    rbx,rax
    0x2026feb: mov    rdi,rsp
    0x2026fee: call   1e87670 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::~function()@plt>
    0x2026ff3: mov    rdi,rbx
    0x2026ff6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2026fa0);
}

// XP2 pending 0x20273d0
bool CollectorInvocation<xp2::Type<"GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)">>::Invoke(xp2::Type<"GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >"> & collector, const xp2::Type<"std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>"> & cbf, GameCore::AI::Control::ControlPriority args, int args2, bool args3, unsigned int args4) {
    /* XP2 assembly
    0x20273d0: push   r14
    0x20273d2: push   rbx
    0x20273d3: sub    rsp,0x18
    0x20273d7: mov    rbx,rsi
    0x20273da: mov    eax,DWORD PTR [rsp+0x30]
    0x20273de: mov    r14,rsp
    0x20273e1: mov    rdi,r14
    0x20273e4: mov    rsi,rdx
    0x20273e7: mov    edx,ecx
    0x20273e9: mov    ecx,r8d
    0x20273ec: mov    r8d,r9d
    0x20273ef: mov    r9d,eax
    0x20273f2: call   1e8f700 <std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>::operator()(GameCore::AI::Control::ControlPriority, int, bool, unsigned int) const@plt>
    0x20273f7: mov    rdi,rbx
    0x20273fa: mov    rsi,r14
    0x20273fd: call   1e83680 <GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > >::operator()(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >)@plt>
    0x2027402: mov    ebx,eax
    0x2027404: mov    rdi,rsp
    0x2027407: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202740c: mov    eax,ebx
    0x202740e: add    rsp,0x18
    0x2027412: pop    rbx
    0x2027413: pop    r14
    0x2027415: ret
    0x2027416: mov    rbx,rax
    0x2027419: mov    rdi,rsp
    0x202741c: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2027421: mov    rdi,rbx
    0x2027424: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20273d0);
}

} // namespace xp2::GameCore::Message::SignalBase
