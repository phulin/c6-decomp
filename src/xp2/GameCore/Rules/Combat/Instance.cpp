#include "xp2/GameCore/Rules/Combat/Instance.hpp"

namespace xp2::GameCore::Rules::Combat {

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

// XP2 pending 0x2bd8940
void Instance::InitializePostLoad() {
    /* XP2 assembly
    0x2bd8940: ret
    */
    xp2::unimplemented(0x2bd8940);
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

// XP2 pending 0x2bde1a0
GameCore::FixedPoint Instance::GetPopulationDefenseBoost(int iPopulation) {
    /* XP2 assembly
    0x2bde1a0: push   rbp
    0x2bde1a1: push   r14
    0x2bde1a3: push   rbx
    0x2bde1a4: sub    rsp,0x10
    0x2bde1a8: mov    r14d,edx
    0x2bde1ab: mov    rbx,rdi
    0x2bde1ae: xor    esi,esi
    0x2bde1b0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2bde1b5: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2bde1ba: mov    rdi,rax
    0x2bde1bd: call   1f6a2e0 <GameCore::Game::GlobalParameters::COMBAT_POPULATION_PER_STRENGTH() const@plt>
    0x2bde1c2: mov    ebp,eax
    0x2bde1c4: test   ebp,ebp
    0x2bde1c6: je     2bde208
    0x2bde1c8: mov    rdi,rbx
    0x2bde1cb: mov    esi,r14d
    0x2bde1ce: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2bde1d3: mov    r14,rsp
    0x2bde1d6: mov    rdi,r14
    0x2bde1d9: mov    esi,ebp
    0x2bde1db: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2bde1e0: lea    rbp,[rsp+0x8]
    0x2bde1e5: mov    rdi,rbp
    0x2bde1e8: mov    rsi,rbx
    0x2bde1eb: mov    rdx,r14
    0x2bde1ee: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2bde1f3: mov    rdi,rbp
    0x2bde1f6: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2bde1fb: call   1e1c460 <ceilf@plt>
    0x2bde200: mov    rdi,rbx
    0x2bde203: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x2bde208: mov    rax,rbx
    0x2bde20b: add    rsp,0x10
    0x2bde20f: pop    rbx
    0x2bde210: pop    r14
    0x2bde212: pop    rbp
    0x2bde213: ret
    */
    xp2::unimplemented(0x2bde1a0);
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

// XP2 pending 0x2be05b0
bool Instance::CanAttackTarget(const GameCore::District::Instance * pkAttacker, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType) {
    /* XP2 assembly
    0x2be05b0: push   r14
    0x2be05b2: push   rbx
    0x2be05b3: push   rax
    0x2be05b4: mov    r14,rdx
    0x2be05b7: mov    rbx,rsi
    0x2be05ba: test   rbx,rbx
    0x2be05bd: je     2be05f7
    0x2be05bf: test   r14,r14
    0x2be05c2: je     2be05f7
    0x2be05c4: mov    rdi,rbx
    0x2be05c7: call   1f72090 <GameCore::District::Instance::CanAttack() const@plt>
    0x2be05cc: test   al,al
    0x2be05ce: je     2be05f7
    0x2be05d0: mov    rdi,r14
    0x2be05d3: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2be05d8: cmp    eax,0x1
    0x2be05db: je     2be05f7
    0x2be05dd: mov    rdi,r14
    0x2be05e0: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2be05e5: cmp    eax,0x2
    0x2be05e8: je     2be05f7
    0x2be05ea: mov    rdi,r14
    0x2be05ed: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2be05f2: cmp    eax,0x1
    0x2be05f5: jne    2be0601
    0x2be05f7: xor    eax,eax
    0x2be05f9: add    rsp,0x8
    0x2be05fd: pop    rbx
    0x2be05fe: pop    r14
    0x2be0600: ret
    0x2be0601: mov    rdi,rbx
    0x2be0604: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2be0609: mov    ebx,eax
    0x2be060b: mov    rdi,r14
    0x2be060e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2be0613: mov    esi,ebx
    0x2be0615: mov    edx,eax
    0x2be0617: add    rsp,0x8
    0x2be061b: pop    rbx
    0x2be061c: pop    r14
    0x2be061e: jmp    1f2a7f0 <GameCore::Rules::Combat::Instance::CanAttackPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::CombatTypes)@plt>
    */
    xp2::unimplemented(0x2be05b0);
}

// XP2 pending 0x2be0630
bool Instance::CanAttackTarget(GameCore::PlayerTypes eAttacker, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType) {
    /* XP2 assembly
    0x2be0630: push   rbx
    0x2be0631: mov    ebx,esi
    0x2be0633: cmp    ebx,0xffffffff
    0x2be0636: je     2be064f
    0x2be0638: test   rdx,rdx
    0x2be063b: je     2be064f
    0x2be063d: mov    rdi,rdx
    0x2be0640: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2be0645: mov    esi,ebx
    0x2be0647: mov    edx,eax
    0x2be0649: pop    rbx
    0x2be064a: jmp    1f2a7f0 <GameCore::Rules::Combat::Instance::CanAttackPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::CombatTypes)@plt>
    0x2be064f: xor    eax,eax
    0x2be0651: pop    rbx
    0x2be0652: ret
    */
    xp2::unimplemented(0x2be0630);
}

// XP2 pending 0x2be0900
int Instance::CalculateAdditionalPlunder(const GameCore::Unit::Instance * pkAttacker, GameCore::DistrictTypes eDistrict, int iAmount) {
    /* XP2 assembly
    0x2be0900: push   rbp
    0x2be0901: push   r15
    0x2be0903: push   r14
    0x2be0905: push   rbx
    0x2be0906: push   rax
    0x2be0907: mov    r15d,ecx
    0x2be090a: mov    ebx,edx
    0x2be090c: mov    rbp,rsi
    0x2be090f: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2be0914: mov    rdi,rax
    0x2be0917: mov    esi,ebx
    0x2be0919: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x2be091e: test   rax,rax
    0x2be0921: je     2be09bc
    0x2be0927: test   rbp,rbp
    0x2be092a: je     2be09a2
    0x2be092c: mov    rdi,rbp
    0x2be092f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2be0934: cmp    eax,0xffffffff
    0x2be0937: je     2be09a2
    0x2be0939: mov    rdi,rbp
    0x2be093c: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2be0941: mov    edi,eax
    0x2be0943: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2be0948: mov    r14,rax
    0x2be094b: mov    rdi,r14
    0x2be094e: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2be0953: mov    rdi,rax
    0x2be0956: call   1f81050 <GameCore::Player::Techs::GetPercentCompleteAllTechs() const@plt>
    0x2be095b: mov    ebp,eax
    0x2be095d: mov    rdi,r14
    0x2be0960: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2be0965: mov    rdi,rax
    0x2be0968: call   1e1fb60 <GameCore::Player::Culture::GetPercentCompleteAllCivics() const@plt>
    0x2be096d: cmp    ebp,eax
    0x2be096f: cmovl  ebp,eax
    0x2be0972: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2be0977: mov    rbx,rax
    0x2be097a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2be097f: mov    rdi,rax
    0x2be0982: call   1f057e0 <GameCore::Game::GlobalParameters::GAME_COST_ESCALATION() const@plt>
    0x2be0987: mov    esi,0x1
    0x2be098c: mov    rdi,rbx
    0x2be098f: mov    edx,r15d
    0x2be0992: mov    ecx,eax
    0x2be0994: mov    r8d,ebp
    0x2be0997: mov    r9,r14
    0x2be099a: call   1f9ddb0 <GameCore::Rules::Economic::Instance::ComputeCostEscalation(GameCore::CostProgressionModels, int, int, int, GameCore::Player::Instance const*)@plt>
    0x2be099f: mov    r15d,eax
    0x2be09a2: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2be09a7: mov    rdi,rax
    0x2be09aa: mov    esi,r15d
    0x2be09ad: add    rsp,0x8
    0x2be09b1: pop    rbx
    0x2be09b2: pop    r14
    0x2be09b4: pop    r15
    0x2be09b6: pop    rbp
    0x2be09b7: jmp    1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x2be09bc: xor    eax,eax
    0x2be09be: add    rsp,0x8
    0x2be09c2: pop    rbx
    0x2be09c3: pop    r14
    0x2be09c5: pop    r15
    0x2be09c7: pop    rbp
    0x2be09c8: ret
    */
    xp2::unimplemented(0x2be0900);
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

// XP2 pending 0x2be1310
bool Instance::HasRivalUnit(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::ComponentIDFixedVector & kCompareList) {
    /* XP2 assembly
    0x2be1310: push   rbp
    0x2be1311: push   r15
    0x2be1313: push   r14
    0x2be1315: push   r13
    0x2be1317: push   r12
    0x2be1319: push   rbx
    0x2be131a: sub    rsp,0x78
    0x2be131e: mov    r14,rdx
    0x2be1321: mov    rbx,rsi
    0x2be1324: lea    rbp,[rsp+0x10]
    0x2be1329: mov    rdi,rbp
    0x2be132c: call   1e66f50 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance const*, 8u, 1u, 51u> >::Vector()@plt>
    0x2be1331: mov    rdi,rbx
    0x2be1334: mov    rsi,rbp
    0x2be1337: call   1ec13a0 <GameCore::Formation::Instance::GetUnits(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance const*, 8u, 1u, 51u> >*) const@plt>
    0x2be133c: test   eax,eax
    0x2be133e: je     2be13ca
    0x2be1344: lea    rbx,[rsp+0x10]
    0x2be1349: mov    rdi,rbx
    0x2be134c: call   1f217c0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance const*, 8u, 1u, 51u> >::begin()@plt>
    0x2be1351: mov    r12,rax
    0x2be1354: mov    rdi,rbx
    0x2be1357: call   1f60330 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance const*, 8u, 1u, 51u> >::end()@plt>
    0x2be135c: mov    QWORD PTR [rsp],rax
    0x2be1360: cmp    r12,rax
    0x2be1363: je     2be13ca
    0x2be1365: lea    r13,[rsp+0x8]
    0x2be136a: mov    rbx,QWORD PTR [r12]
    0x2be136e: mov    rdi,r14
    0x2be1371: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2be1376: mov    rbp,rax
    0x2be1379: mov    rdi,r14
    0x2be137c: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2be1381: mov    r15,rax
    0x2be1384: cmp    rbp,r15
    0x2be1387: je     2be13c0
    0x2be1389: nop    DWORD PTR [rax+0x0]
    0x2be1390: mov    rdi,r13
    0x2be1393: mov    rsi,rbp
    0x2be1396: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2be139b: mov    rdi,r13
    0x2be139e: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2be13a3: test   rax,rax
    0x2be13a6: je     2be13b7
    0x2be13a8: mov    rsi,rbx
    0x2be13ab: mov    rdx,rax
    0x2be13ae: call   1e723a0 <GameCore::Rules::Combat::Instance::AreRivalUnits(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x2be13b3: test   al,al
    0x2be13b5: jne    2be13e7
    0x2be13b7: add    rbp,0x8
    0x2be13bb: cmp    r15,rbp
    0x2be13be: jne    2be1390
    0x2be13c0: add    r12,0x8
    0x2be13c4: cmp    r12,QWORD PTR [rsp]
    0x2be13c8: jne    2be136a
    0x2be13ca: xor    ebx,ebx
    0x2be13cc: lea    rdi,[rsp+0x10]
    0x2be13d1: call   1f91270 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance const*, 8u, 1u, 51u> >::~Vector()@plt>
    0x2be13d6: mov    eax,ebx
    0x2be13d8: add    rsp,0x78
    0x2be13dc: pop    rbx
    0x2be13dd: pop    r12
    0x2be13df: pop    r13
    0x2be13e1: pop    r14
    0x2be13e3: pop    r15
    0x2be13e5: pop    rbp
    0x2be13e6: ret
    0x2be13e7: mov    bl,0x1
    0x2be13e9: jmp    2be13cc
    0x2be13eb: jmp    2be13ef
    0x2be13ed: jmp    2be13ef
    0x2be13ef: mov    rbx,rax
    0x2be13f2: lea    rdi,[rsp+0x10]
    0x2be13f7: call   1f91270 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance const*, 8u, 1u, 51u> >::~Vector()@plt>
    0x2be13fc: mov    rdi,rbx
    0x2be13ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2be1310);
}

// XP2 pending 0x2be15f0
bool Instance::HasRivalUnit(const GameCore::Map::ComponentIDFixedVector & kList1, const GameCore::Map::ComponentIDFixedVector & kList2) {
    /* XP2 assembly
    0x2be15f0: push   rbp
    0x2be15f1: push   r15
    0x2be15f3: push   r14
    0x2be15f5: push   r13
    0x2be15f7: push   r12
    0x2be15f9: push   rbx
    0x2be15fa: sub    rsp,0x18
    0x2be15fe: mov    QWORD PTR [rsp],rdx
    0x2be1602: mov    rbx,rsi
    0x2be1605: mov    rdi,rbx
    0x2be1608: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2be160d: mov    r13,rax
    0x2be1610: mov    rdi,rbx
    0x2be1613: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2be1618: mov    r15,rax
    0x2be161b: cmp    r13,r15
    0x2be161e: je     2be16a9
    0x2be1624: lea    rbx,[rsp+0x8]
    0x2be1629: nop    DWORD PTR [rax+0x0]
    0x2be1630: lea    rbp,[rsp+0x10]
    0x2be1635: mov    rdi,rbp
    0x2be1638: mov    rsi,r13
    0x2be163b: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2be1640: mov    rdi,rbp
    0x2be1643: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2be1648: mov    rbp,rax
    0x2be164b: test   rbp,rbp
    0x2be164e: je     2be16a0
    0x2be1650: mov    r14,QWORD PTR [rsp]
    0x2be1654: mov    rdi,r14
    0x2be1657: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2be165c: mov    r12,rax
    0x2be165f: mov    rdi,r14
    0x2be1662: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2be1667: mov    r14,rax
    0x2be166a: cmp    r12,r14
    0x2be166d: je     2be16a0
    0x2be166f: nop
    0x2be1670: mov    rdi,rbx
    0x2be1673: mov    rsi,r12
    0x2be1676: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2be167b: mov    rdi,rbx
    0x2be167e: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2be1683: test   rax,rax
    0x2be1686: je     2be1697
    0x2be1688: mov    rsi,rbp
    0x2be168b: mov    rdx,rax
    0x2be168e: call   1e723a0 <GameCore::Rules::Combat::Instance::AreRivalUnits(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x2be1693: test   al,al
    0x2be1695: jne    2be16ad
    0x2be1697: add    r12,0x8
    0x2be169b: cmp    r14,r12
    0x2be169e: jne    2be1670
    0x2be16a0: add    r13,0x8
    0x2be16a4: cmp    r13,r15
    0x2be16a7: jne    2be1630
    0x2be16a9: xor    eax,eax
    0x2be16ab: jmp    2be16af
    0x2be16ad: mov    al,0x1
    0x2be16af: add    rsp,0x18
    0x2be16b3: pop    rbx
    0x2be16b4: pop    r12
    0x2be16b6: pop    r13
    0x2be16b8: pop    r14
    0x2be16ba: pop    r15
    0x2be16bc: pop    rbp
    0x2be16bd: ret
    */
    xp2::unimplemented(0x2be15f0);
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

} // namespace xp2::GameCore::Rules::Combat
