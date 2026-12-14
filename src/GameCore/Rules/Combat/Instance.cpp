#include "GameCore/Rules/Combat/Instance.hpp"

namespace GameCore::Rules::Combat {

// XP2 pending 0x2bd88b0
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bd88b0: mov    al,0x1
    0x2bd88b2: cmp    esi,0x8256dbe1
    0x2bd88b8: je     2bd88be
    0x2bd88ba: test   esi,esi
    0x2bd88bc: jne    2bd88bf
    0x2bd88be: ret
    0x2bd88bf: xor    eax,eax
    0x2bd88c1: ret
    */
    xp2::unimplemented(0x2bd88b0);
}

// XP2 pending 0x2bd88d0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bd88d0: cmp    esi,0x8256dbe1
    0x2bd88d6: sete   al
    0x2bd88d9: ret
    */
    xp2::unimplemented(0x2bd88d0);
}

// XP2 pending 0x2bd88e0
Instance::Instance() {
    /* XP2 assembly
    0x2bd88e0: push   rbx
    0x2bd88e1: mov    rbx,rdi
    0x2bd88e4: call   1f937b0 <GameCore::Rules::Combat::Shared::Instance::Instance()@plt>
    0x2bd88e9: mov    rdi,rbx
    0x2bd88ec: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bd88f1: mov    rax,QWORD PTR [rip+0xf38718]        # 3b11010 <vtable for GameCore::Rules::Combat::Instance+0x2e010>
    0x2bd88f8: add    rax,0x10
    0x2bd88fc: mov    QWORD PTR [rbx],rax
    0x2bd88ff: mov    DWORD PTR [rbx+0x8],0x0
    0x2bd8906: pop    rbx
    0x2bd8907: ret
    */
    xp2::unimplemented(0x2bd88e0);
}

// XP2 pending 0x2bd8910
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bd8910: lea    rax,[rdi+0x8]
    0x2bd8914: mov    rdi,rsi
    0x2bd8917: mov    rsi,rax
    0x2bd891a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x2bd8910);
}

// XP2 pending 0x2bd8920
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bd8920: ret
    */
    xp2::unimplemented(0x2bd8920);
}

// XP2 pending 0x2bd8950
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2bd8950: mov    rdi,QWORD PTR [rip+0x102de09]        # 3c06760 <GameCore::Rules::Combat::ms_pkInstance>
    0x2bd8957: test   rdi,rdi
    0x2bd895a: je     2bd8967
    0x2bd895c: push   rax
    0x2bd895d: mov    rax,QWORD PTR [rdi]
    0x2bd8960: call   QWORD PTR [rax+0x8]
    0x2bd8963: add    rsp,0x8
    0x2bd8967: mov    QWORD PTR [rip+0x102ddee],0x0        # 3c06760 <GameCore::Rules::Combat::ms_pkInstance>
    0x2bd8972: ret
    */
    xp2::unimplemented(0x2bd8950);
}

// XP2 pending 0x2be0030
bool Instance::IsBetterAntiAirThan(const GameCore::Unit::Instance * pNewUnit, const GameCore::Unit::Instance * pExistingUnit, const GameCore::District::Instance * pkAttacker) {
    /* XP2 assembly
    0x2be0030: push   r15
    0x2be0032: push   r14
    0x2be0034: push   r13
    0x2be0036: push   r12
    0x2be0038: push   rbx
    0x2be0039: sub    rsp,0x20
    0x2be003d: mov    r14,rcx
    0x2be0040: mov    r12,rdx
    0x2be0043: mov    rbx,rsi
    0x2be0046: mov    r15,rdi
    0x2be0049: test   r12,r12
    0x2be004c: je     2be0105
    0x2be0052: test   rbx,rbx
    0x2be0055: je     2be0109
    0x2be005b: mov    rdi,rbx
    0x2be005e: call   1e16070 <GameCore::Unit::Instance::GetAntiAirCombat() const@plt>
    0x2be0063: lea    rdi,[rsp+0x10]
    0x2be0068: mov    esi,eax
    0x2be006a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2be006f: mov    rdi,r12
    0x2be0072: call   1e16070 <GameCore::Unit::Instance::GetAntiAirCombat() const@plt>
    0x2be0077: lea    rdi,[rsp+0x8]
    0x2be007c: mov    esi,eax
    0x2be007e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2be0083: test   r14,r14
    0x2be0086: je     2be00f4
    0x2be0088: lea    r13,[rsp+0x18]
    0x2be008d: mov    ecx,0x0
    0x2be0092: mov    r9d,0x46a0d8c5
    0x2be0098: mov    rdi,r13
    0x2be009b: mov    rsi,r15
    0x2be009e: mov    rdx,rbx
    0x2be00a1: mov    r8,r14
    0x2be00a4: push   0x1
    0x2be00a6: push   0x0
    0x2be00a8: call   1e55510 <GameCore::Rules::Combat::Instance::GetDefenseStrengthModifier(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::District::Instance const*, GameCore::CombatTypes, GameCore::Combat::Results*, GameCore::Combat::CombatMemberTypes)@plt>
    0x2be00ad: add    rsp,0x10
    0x2be00b1: lea    rdi,[rsp+0x10]
    0x2be00b6: mov    rsi,r13
    0x2be00b9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2be00be: lea    rbx,[rsp+0x18]
    0x2be00c3: mov    ecx,0x0
    0x2be00c8: mov    r9d,0x46a0d8c5
    0x2be00ce: mov    rdi,rbx
    0x2be00d1: mov    rsi,r15
    0x2be00d4: mov    rdx,r12
    0x2be00d7: mov    r8,r14
    0x2be00da: push   0x1
    0x2be00dc: push   0x0
    0x2be00de: call   1e55510 <GameCore::Rules::Combat::Instance::GetDefenseStrengthModifier(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::District::Instance const*, GameCore::CombatTypes, GameCore::Combat::Results*, GameCore::Combat::CombatMemberTypes)@plt>
    0x2be00e3: add    rsp,0x10
    0x2be00e7: lea    rdi,[rsp+0x8]
    0x2be00ec: mov    rsi,rbx
    0x2be00ef: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2be00f4: lea    rdi,[rsp+0x10]
    0x2be00f9: lea    rsi,[rsp+0x8]
    0x2be00fe: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2be0103: jmp    2be010b
    0x2be0105: mov    al,0x1
    0x2be0107: jmp    2be010b
    0x2be0109: xor    eax,eax
    0x2be010b: add    rsp,0x20
    0x2be010f: pop    rbx
    0x2be0110: pop    r12
    0x2be0112: pop    r13
    0x2be0114: pop    r14
    0x2be0116: pop    r15
    0x2be0118: ret
    */
    xp2::unimplemented(0x2be0030);
}

// XP2 pending 0x2be0dd0
bool Instance::CanDeployWMD(const GameCore::District::Instance * pkAttacker, int iInitialDamage, GameCore::Combat::Results * pkResults) {
    /* XP2 assembly
    0x2be0dd0: push   rbp
    0x2be0dd1: push   r14
    0x2be0dd3: push   rbx
    0x2be0dd4: mov    r14,rcx
    0x2be0dd7: mov    ebp,edx
    0x2be0dd9: test   rsi,rsi
    0x2be0ddc: je     2be0e15
    0x2be0dde: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2be0de3: mov    rdi,rax
    0x2be0de6: call   1e2f490 <GameCore::Game::GlobalParameters::COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE() const@plt>
    0x2be0deb: mov    ebx,eax
    0x2be0ded: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2be0df2: mov    rdi,rax
    0x2be0df5: call   1e96d40 <GameCore::Game::GlobalParameters::COMBAT_MAX_HIT_POINTS() const@plt>
    0x2be0dfa: mov    ecx,0x64
    0x2be0dff: sub    ecx,ebp
    0x2be0e01: cmp    ecx,ebx
    0x2be0e03: jge    2be0e2b
    0x2be0e05: test   eax,eax
    0x2be0e07: jle    2be0e2b
    0x2be0e09: test   r14,r14
    0x2be0e0c: je     2be0e27
    0x2be0e0e: mov    esi,0xf9a6f7ae
    0x2be0e13: jmp    2be0e1f
    0x2be0e15: test   r14,r14
    0x2be0e18: je     2be0e27
    0x2be0e1a: mov    esi,0x705bcd2e
    0x2be0e1f: mov    rdi,r14
    0x2be0e22: call   1f1b9b0 <GameCore::Combat::Results::SetWMDStatus(GameCore::WMDStatus)@plt>
    0x2be0e27: xor    ebp,ebp
    0x2be0e29: jmp    2be0e40
    0x2be0e2b: mov    bpl,0x1
    0x2be0e2e: test   r14,r14
    0x2be0e31: je     2be0e40
    0x2be0e33: mov    esi,0x1aac97de
    0x2be0e38: mov    rdi,r14
    0x2be0e3b: call   1f1b9b0 <GameCore::Combat::Results::SetWMDStatus(GameCore::WMDStatus)@plt>
    0x2be0e40: mov    eax,ebp
    0x2be0e42: pop    rbx
    0x2be0e43: pop    r14
    0x2be0e45: pop    rbp
    0x2be0e46: ret
    */
    xp2::unimplemented(0x2be0dd0);
}

// XP2 pending 0x2be0e50
bool Instance::CanWMDStrikePlayer(GameCore::PlayerTypes eAttackingPlayer, GameCore::PlayerTypes eDefendingPlayer) {
    /* XP2 assembly
    0x2be0e50: jmp    1f2a7f0 <GameCore::Rules::Combat::Instance::CanAttackPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::CombatTypes)@plt>
    */
    xp2::unimplemented(0x2be0e50);
}

// XP2 pending 0x2be0e60
bool Instance::CanWMDStrikePlot(const GameCore::PlayerTypes eAttacker, const GameCore::WMDTypes eWMD, const GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2be0e60: push   rbp
    0x2be0e61: push   r15
    0x2be0e63: push   r14
    0x2be0e65: push   r12
    0x2be0e67: push   rbx
    0x2be0e68: sub    rsp,0x70
    0x2be0e6c: mov    r15,rcx
    0x2be0e6f: mov    r14d,edx
    0x2be0e72: mov    ebp,esi
    0x2be0e74: mov    rbx,rdi
    0x2be0e77: xor    eax,eax
    0x2be0e79: cmp    ebp,0xffffffff
    0x2be0e7c: je     2be0f45
    0x2be0e82: test   r15,r15
    0x2be0e85: je     2be0f45
    0x2be0e8b: mov    edi,ebp
    0x2be0e8d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2be0e92: mov    rdi,rax
    0x2be0e95: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2be0e9a: mov    BYTE PTR [rsp+0x1f],0x1
    0x2be0e9f: mov    QWORD PTR [rsp+0x20],rbx
    0x2be0ea4: mov    DWORD PTR [rsp+0x28],ebp
    0x2be0ea8: lea    rax,[rsp+0x1f]
    0x2be0ead: mov    QWORD PTR [rsp+0x30],rax
    0x2be0eb2: lea    rdi,[rsp+0x20]
    0x2be0eb7: mov    rsi,r15
    0x2be0eba: call   2be0f70 <GameCore::Rules::Combat::Instance::CanWMDStrikePlot(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::Map::Plot::Instance const*)::$_0::operator()(GameCore::Map::Plot::Instance const*) const>
    0x2be0ebf: cmp    BYTE PTR [rsp+0x1f],0x0
    0x2be0ec4: je     2be0f43
    0x2be0ec6: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2be0ecb: mov    rdi,rax
    0x2be0ece: mov    esi,r14d
    0x2be0ed1: call   1e57b20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::At(unsigned int) const@plt>
    0x2be0ed6: test   rax,rax
    0x2be0ed9: je     2be0f39
    0x2be0edb: mov    rdi,rax
    0x2be0ede: call   1eba730 <GameCore::Definition::WMD::GetBlastRadius() const@plt>
    0x2be0ee3: mov    r12d,eax
    0x2be0ee6: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2be0eeb: mov    rbp,rax
    0x2be0eee: lea    r14,[rsp+0x38]
    0x2be0ef3: mov    rdi,r14
    0x2be0ef6: mov    rsi,r15
    0x2be0ef9: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2be0efe: mov    rax,QWORD PTR [rsp+0x30]
    0x2be0f03: mov    QWORD PTR [rsp+0x10],rax
    0x2be0f08: movups xmm0,XMMWORD PTR [rsp+0x20]
    0x2be0f0d: movups XMMWORD PTR [rsp],xmm0
    0x2be0f11: lea    rbx,[rsp+0x40]
    0x2be0f16: mov    rdi,rbx
    0x2be0f19: call   2be1090 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Rules::Combat::Instance::CanWMDStrikePlot(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::Map::Plot::Instance const*)::$_0, void>(GameCore::Rules::Combat::Instance::CanWMDStrikePlot(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::Map::Plot::Instance const*)::$_0)>
    0x2be0f1e: mov    rdi,rbp
    0x2be0f21: mov    rsi,r14
    0x2be0f24: mov    edx,r12d
    0x2be0f27: mov    rcx,rbx
    0x2be0f2a: call   1e78ac0 <GameCore::Map::IInstance::IterateRing(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2be0f2f: lea    rdi,[rsp+0x40]
    0x2be0f34: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2be0f39: cmp    BYTE PTR [rsp+0x1f],0x0
    0x2be0f3e: setne  al
    0x2be0f41: jmp    2be0f45
    0x2be0f43: xor    eax,eax
    0x2be0f45: add    rsp,0x70
    0x2be0f49: pop    rbx
    0x2be0f4a: pop    r12
    0x2be0f4c: pop    r14
    0x2be0f4e: pop    r15
    0x2be0f50: pop    rbp
    0x2be0f51: ret
    0x2be0f52: mov    rbx,rax
    0x2be0f55: lea    rdi,[rsp+0x40]
    0x2be0f5a: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2be0f5f: mov    rdi,rbx
    0x2be0f62: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2be0e60);
}

// XP2 pending 0x2be25b0
Instance::~Instance() {
    /* XP2 assembly
    0x2be25b0: push   rbx
    0x2be25b1: mov    rbx,rdi
    0x2be25b4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2be25b9: mov    rdi,rbx
    0x2be25bc: pop    rbx
    0x2be25bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2be25b0);
}

// XP2 pending 0x2be25d0
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2be25d0: mov    eax,0x8256dbe1
    0x2be25d5: ret
    */
    xp2::unimplemented(0x2be25d0);
}

} // namespace GameCore::Rules::Combat
