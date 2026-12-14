#include "xp2/GameCore/AI/PolicyAnalysis.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2028880
void PolicyAnalysis::Initialize(GameCore::PolicyTypes policy, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2028880: push   rbp
    0x2028881: push   r15
    0x2028883: push   r14
    0x2028885: push   rbx
    0x2028886: push   rax
    0x2028887: mov    r14,rdx
    0x202888a: mov    ebp,esi
    0x202888c: mov    rbx,rdi
    0x202888f: cmp    ebp,0xffffffff
    0x2028892: je     2028922
    0x2028898: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x202889d: mov    rdi,rax
    0x20288a0: mov    esi,ebp
    0x20288a2: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x20288a7: mov    r15,rax
    0x20288aa: mov    DWORD PTR [rbx+0x28],ebp
    0x20288ad: mov    rdi,r15
    0x20288b0: call   1f77df0 <GameCore::Definition::Policy::GetSlotReference() const@plt>
    0x20288b5: mov    rdi,rax
    0x20288b8: call   1e31510 <GameCore::Definition::GovernmentSlot::GetCollectionIndex() const@plt>
    0x20288bd: mov    DWORD PTR [rbx+0x2c],eax
    0x20288c0: test   r15,r15
    0x20288c3: je     202892c
    0x20288c5: call   1f5c3d0 <GameCore::Definitions::GetPolicy_XP1Definitions()@plt>
    0x20288ca: mov    rbp,rax
    0x20288cd: mov    rdi,r15
    0x20288d0: call   1f40060 <GameCore::Definition::Policy::GetTypeHash() const@plt>
    0x20288d5: mov    rdi,rbp
    0x20288d8: mov    esi,eax
    0x20288da: call   1ed55c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::Find(unsigned int) const@plt>
    0x20288df: mov    r15,rax
    0x20288e2: test   r15,r15
    0x20288e5: je     202892c
    0x20288e7: mov    rdi,r15
    0x20288ea: call   1e9cf30 <GameCore::Definition::Policy_XP1::IsRequiresDarkAge() const@plt>
    0x20288ef: mov    BYTE PTR [rbx+0x30],al
    0x20288f2: mov    rdi,r15
    0x20288f5: call   1f86e40 <GameCore::Definition::Policy_XP1::IsRequiresGoldenAge() const@plt>
    0x20288fa: mov    BYTE PTR [rbx+0x31],al
    0x20288fd: mov    rdi,r15
    0x2028900: call   1f2f4e0 <GameCore::Definition::Policy_XP1::GetMinimumGameEraReference() const@plt>
    0x2028905: mov    rdi,rax
    0x2028908: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x202890d: mov    DWORD PTR [rbx+0x34],eax
    0x2028910: mov    rdi,r15
    0x2028913: call   1e62350 <GameCore::Definition::Policy_XP1::GetMaximumGameEraReference() const@plt>
    0x2028918: mov    rdi,rax
    0x202891b: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x2028920: jmp    202893e
    0x2028922: mov    DWORD PTR [rbx+0x28],ebp
    0x2028925: mov    DWORD PTR [rbx+0x2c],0xffffffff
    0x202892c: mov    WORD PTR [rbx+0x30],0x0
    0x2028932: mov    DWORD PTR [rbx+0x34],0xffffffff
    0x2028939: mov    eax,0xffffffff
    0x202893e: mov    DWORD PTR [rbx+0x38],eax
    0x2028941: mov    QWORD PTR [rbx+0x40],r14
    0x2028945: add    rsp,0x8
    0x2028949: pop    rbx
    0x202894a: pop    r14
    0x202894c: pop    r15
    0x202894e: pop    rbp
    0x202894f: ret
    */
    xp2::unimplemented(0x2028880);
}

// XP2 pending 0x202a5f0
xp2::Type<"AutoVariableString"> PolicyAnalysis::toString() const {
    /* XP2 assembly
    0x202a5f0: push   rbp
    0x202a5f1: push   r14
    0x202a5f3: push   rbx
    0x202a5f4: mov    rbx,rsi
    0x202a5f7: mov    r14,rdi
    0x202a5fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a5ff: mov    esi,0x80
    0x202a604: mov    rdi,r14
    0x202a607: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a60c: mov    ebp,DWORD PTR [rbx+0x28]
    0x202a60f: add    rbx,0x48
    0x202a613: mov    rdi,rbx
    0x202a616: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a61b: cvtss2sd xmm0,xmm0
    0x202a61f: lea    rsi,[rip+0xdd7325]        # 2e0194b <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x11b>
    0x202a626: mov    al,0x1
    0x202a628: mov    rdi,r14
    0x202a62b: mov    edx,ebp
    0x202a62d: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a632: mov    rax,r14
    0x202a635: pop    rbx
    0x202a636: pop    r14
    0x202a638: pop    rbp
    0x202a639: ret
    0x202a63a: mov    rbx,rax
    0x202a63d: mov    rdi,r14
    0x202a640: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a645: mov    rdi,rbx
    0x202a648: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202a5f0);
}

// XP2 pending 0x202afb0
PolicyAnalysis::PolicyAnalysis() {
    /* XP2 assembly
    0x202afb0: push   r14
    0x202afb2: push   rbx
    0x202afb3: push   rax
    0x202afb4: mov    rbx,rdi
    0x202afb7: call   1f4b010 <Platform::Job::Job()@plt>
    0x202afbc: mov    rax,QWORD PTR [rip+0x1ae33c5]        # 3b0e388 <vtable for GameCore::AI::PolicyAnalysis+0x106cd8>
    0x202afc3: add    rax,0x10
    0x202afc7: mov    QWORD PTR [rbx],rax
    0x202afca: mov    DWORD PTR [rbx+0x28],0xffffffff
    0x202afd1: mov    WORD PTR [rbx+0x30],0x0
    0x202afd7: mov    QWORD PTR [rbx+0x34],0xffffffffffffffff
    0x202afdf: mov    QWORD PTR [rbx+0x40],0x0
    0x202afe7: lea    rdi,[rbx+0x48]
    0x202afeb: mov    esi,0xffffffff
    0x202aff0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202aff5: add    rsp,0x8
    0x202aff9: pop    rbx
    0x202affa: pop    r14
    0x202affc: ret
    0x202affd: mov    r14,rax
    0x202b000: mov    rdi,rbx
    0x202b003: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202b008: mov    rdi,r14
    0x202b00b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202afb0);
}

// XP2 pending 0x202b010
void PolicyAnalysis::Execute(const uint32_t threadId) {
    /* XP2 assembly
    0x202b010: push   rbp
    0x202b011: push   r15
    0x202b013: push   r14
    0x202b015: push   r13
    0x202b017: push   r12
    0x202b019: push   rbx
    0x202b01a: sub    rsp,0x28
    0x202b01e: mov    rbx,rdi
    0x202b021: cmp    QWORD PTR [rbx+0x40],0x0
    0x202b026: je     202b21d
    0x202b02c: cmp    DWORD PTR [rbx+0x28],0xffffffff
    0x202b030: je     202b21d
    0x202b036: lea    r14,[rbx+0x48]
    0x202b03a: mov    ebp,0xffffffff
    0x202b03f: mov    esi,0xffffffff
    0x202b044: mov    rdi,r14
    0x202b047: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202b04c: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x202b051: mov    esi,DWORD PTR [rbx+0x28]
    0x202b054: mov    rdi,rax
    0x202b057: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x202b05c: mov    rdi,rax
    0x202b05f: call   1e57aa0 <GameCore::Definition::Policy::GetPrereqCivicReference() const@plt>
    0x202b064: test   rax,rax
    0x202b067: je     202b08b
    0x202b069: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x202b06e: mov    esi,DWORD PTR [rbx+0x28]
    0x202b071: mov    rdi,rax
    0x202b074: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x202b079: mov    rdi,rax
    0x202b07c: call   1e57aa0 <GameCore::Definition::Policy::GetPrereqCivicReference() const@plt>
    0x202b081: mov    rdi,rax
    0x202b084: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x202b089: mov    ebp,eax
    0x202b08b: cmp    BYTE PTR [rbx+0x30],0x0
    0x202b08f: je     202b1c0
    0x202b095: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x202b09a: mov    esi,DWORD PTR [rbx+0x28]
    0x202b09d: mov    rdi,rax
    0x202b0a0: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x202b0a5: mov    rdi,QWORD PTR [rbx+0x40]
    0x202b0a9: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x202b0ae: lea    rdi,[rsp+0x8]
    0x202b0b3: mov    rsi,rax
    0x202b0b6: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x202b0bb: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x202b0c0: mov    rbp,rax
    0x202b0c3: mov    rdi,QWORD PTR [rbx+0x40]
    0x202b0c7: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x202b0cc: mov    rdi,rax
    0x202b0cf: call   1e76e80 <GameCore::Player::Eras::GetGameEra() const@plt>
    0x202b0d4: mov    rdi,rbp
    0x202b0d7: mov    esi,eax
    0x202b0d9: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x202b0de: mov    rdi,rax
    0x202b0e1: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x202b0e6: mov    ebp,eax
    0x202b0e8: cmp    BYTE PTR [rbx+0x30],0x0
    0x202b0ec: je     202b107
    0x202b0ee: mov    rdi,QWORD PTR [rbx+0x40]
    0x202b0f2: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x202b0f7: mov    rdi,rax
    0x202b0fa: call   1e64440 <GameCore::Player::Eras::HasDarkAge() const@plt>
    0x202b0ff: test   al,al
    0x202b101: je     202b21d
    0x202b107: cmp    BYTE PTR [rbx+0x31],0x0
    0x202b10b: je     202b126
    0x202b10d: mov    rdi,QWORD PTR [rbx+0x40]
    0x202b111: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x202b116: mov    rdi,rax
    0x202b119: call   1e4c550 <GameCore::Player::Eras::HasGoldenAge() const@plt>
    0x202b11e: test   al,al
    0x202b120: je     202b21d
    0x202b126: mov    eax,DWORD PTR [rbx+0x34]
    0x202b129: test   eax,eax
    0x202b12b: js     202b135
    0x202b12d: cmp    ebp,eax
    0x202b12f: jl     202b21d
    0x202b135: mov    eax,DWORD PTR [rbx+0x38]
    0x202b138: test   eax,eax
    0x202b13a: js     202b144
    0x202b13c: cmp    ebp,eax
    0x202b13e: jg     202b21d
    0x202b144: mov    r12d,DWORD PTR [rbx+0x28]
    0x202b148: lea    r15,[rsp+0x10]
    0x202b14d: lea    rsi,[rsp+0x8]
    0x202b152: mov    rdi,r15
    0x202b155: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202b15a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x202b15f: mov    rdi,rax
    0x202b162: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x202b167: xor    esi,esi
    0x202b169: mov    rdi,rax
    0x202b16c: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x202b171: mov    r13d,eax
    0x202b174: mov    rbp,QWORD PTR [rbx+0x40]
    0x202b178: mov    rdi,rbp
    0x202b17b: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202b180: mov    rdi,rax
    0x202b183: call   1e2b2c0 <GameCore::AI::CultureAi::GetPolicyAnalyzers() const@plt>
    0x202b188: movsxd rsi,DWORD PTR [rbx+0x28]
    0x202b18c: mov    rdi,rax
    0x202b18f: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202b194: mov    QWORD PTR [rsp],rax
    0x202b198: lea    rbx,[rsp+0x18]
    0x202b19d: xor    ecx,ecx
    0x202b19f: mov    esi,r12d
    0x202b1a2: mov    rdi,rbx
    0x202b1a5: mov    rdx,r15
    0x202b1a8: mov    r8d,r13d
    0x202b1ab: mov    r9,rbp
    0x202b1ae: call   1eb1790 <GameCore::AI::ValueManager::Value(GameCore::PolicyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x202b1b3: mov    rdi,r14
    0x202b1b6: mov    rsi,rbx
    0x202b1b9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b1be: jmp    202b21d
    0x202b1c0: cmp    ebp,0xffffffff
    0x202b1c3: je     202b21d
    0x202b1c5: mov    rdi,QWORD PTR [rbx+0x40]
    0x202b1c9: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202b1ce: mov    rdi,rax
    0x202b1d1: mov    esi,ebp
    0x202b1d3: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x202b1d8: test   al,al
    0x202b1da: jne    202b095
    0x202b1e0: mov    rdi,QWORD PTR [rbx+0x40]
    0x202b1e4: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202b1e9: lea    r15,[rsp+0x20]
    0x202b1ee: mov    rdi,r15
    0x202b1f1: mov    rsi,rax
    0x202b1f4: mov    edx,ebp
    0x202b1f6: call   1ed2420 <GameCore::AI::CultureAi::CivicValue(GameCore::CivicTypes) const@plt>
    0x202b1fb: lea    rbp,[rsp+0x8]
    0x202b200: xor    esi,esi
    0x202b202: mov    rdi,rbp
    0x202b205: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b20a: mov    rdi,r15
    0x202b20d: mov    rsi,rbp
    0x202b210: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x202b215: test   al,al
    0x202b217: je     202b095
    0x202b21d: add    rsp,0x28
    0x202b221: pop    rbx
    0x202b222: pop    r12
    0x202b224: pop    r13
    0x202b226: pop    r14
    0x202b228: pop    r15
    0x202b22a: pop    rbp
    0x202b22b: ret
    */
    xp2::unimplemented(0x202b010);
}

// XP2 pending 0x20379e0
GameCore::FixedPoint PolicyAnalysis::Value() const {
    /* XP2 assembly
    0x20379e0: push   rbx
    0x20379e1: mov    rbx,rdi
    0x20379e4: add    rsi,0x48
    0x20379e8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20379ed: mov    rax,rbx
    0x20379f0: pop    rbx
    0x20379f1: ret
    */
    xp2::unimplemented(0x20379e0);
}

// XP2 pending 0x203bbf0
GameCore::PolicyTypes PolicyAnalysis::Policy() const {
    /* XP2 assembly
    0x203bbf0: mov    eax,DWORD PTR [rdi+0x28]
    0x203bbf3: ret
    */
    xp2::unimplemented(0x203bbf0);
}

// XP2 pending 0x203bc00
PolicyAnalysis::~PolicyAnalysis() {
    /* XP2 assembly
    0x203bc00: push   rbx
    0x203bc01: mov    rbx,rdi
    0x203bc04: call   1e147b0 <Platform::Job::~Job()@plt>
    0x203bc09: mov    rdi,rbx
    0x203bc0c: pop    rbx
    0x203bc0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x203bc00);
}

// XP2 pending 0x203bd40
GameCore::GovernmentSlotTypes PolicyAnalysis::SlotType() const {
    /* XP2 assembly
    0x203bd40: mov    eax,DWORD PTR [rdi+0x2c]
    0x203bd43: ret
    */
    xp2::unimplemented(0x203bd40);
}

// XP2 pending 0x203cf00
GameCore::AI::PolicyAnalysis & PolicyAnalysis::operator=(const GameCore::AI::PolicyAnalysis &) {
    /* XP2 assembly
    0x203cf00: push   r14
    0x203cf02: push   rbx
    0x203cf03: push   rax
    0x203cf04: mov    rbx,rsi
    0x203cf07: mov    r14,rdi
    0x203cf0a: call   1e8ae10 <Platform::Job::operator=(Platform::Job const&)@plt>
    0x203cf0f: movups xmm0,XMMWORD PTR [rbx+0x28]
    0x203cf13: movups xmm1,XMMWORD PTR [rbx+0x38]
    0x203cf17: movups XMMWORD PTR [r14+0x28],xmm0
    0x203cf1c: movups XMMWORD PTR [r14+0x38],xmm1
    0x203cf21: lea    rdi,[r14+0x48]
    0x203cf25: add    rbx,0x48
    0x203cf29: mov    rsi,rbx
    0x203cf2c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203cf31: mov    rax,r14
    0x203cf34: add    rsp,0x8
    0x203cf38: pop    rbx
    0x203cf39: pop    r14
    0x203cf3b: ret
    */
    xp2::unimplemented(0x203cf00);
}

// XP2 pending 0x2048f00
PolicyAnalysis::PolicyAnalysis(GameCore::AI::PolicyAnalysis &&) {
    /* XP2 assembly
    0x2048f00: push   r14
    0x2048f02: push   rbx
    0x2048f03: push   rax
    0x2048f04: mov    rbx,rsi
    0x2048f07: mov    r14,rdi
    0x2048f0a: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x2048f0f: mov    rax,QWORD PTR [rip+0x1ac5472]        # 3b0e388 <vtable for GameCore::AI::PolicyAnalysis+0x106cd8>
    0x2048f16: add    rax,0x10
    0x2048f1a: mov    QWORD PTR [r14],rax
    0x2048f1d: movups xmm0,XMMWORD PTR [rbx+0x28]
    0x2048f21: movups xmm1,XMMWORD PTR [rbx+0x38]
    0x2048f25: movups XMMWORD PTR [r14+0x38],xmm1
    0x2048f2a: movups XMMWORD PTR [r14+0x28],xmm0
    0x2048f2f: lea    rdi,[r14+0x48]
    0x2048f33: add    rbx,0x48
    0x2048f37: mov    rsi,rbx
    0x2048f3a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2048f3f: add    rsp,0x8
    0x2048f43: pop    rbx
    0x2048f44: pop    r14
    0x2048f46: ret
    0x2048f47: mov    rbx,rax
    0x2048f4a: mov    rdi,r14
    0x2048f4d: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2048f52: mov    rdi,rbx
    0x2048f55: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2048f00);
}

// XP2 pending 0x20525b0
PolicyAnalysis::PolicyAnalysis(const GameCore::AI::PolicyAnalysis &) {
    /* XP2 assembly
    0x20525b0: push   r14
    0x20525b2: push   rbx
    0x20525b3: push   rax
    0x20525b4: mov    rbx,rsi
    0x20525b7: mov    r14,rdi
    0x20525ba: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x20525bf: mov    rax,QWORD PTR [rip+0x1abbdc2]        # 3b0e388 <vtable for GameCore::AI::PolicyAnalysis+0x106cd8>
    0x20525c6: add    rax,0x10
    0x20525ca: mov    QWORD PTR [r14],rax
    0x20525cd: movups xmm0,XMMWORD PTR [rbx+0x28]
    0x20525d1: movups xmm1,XMMWORD PTR [rbx+0x38]
    0x20525d5: movups XMMWORD PTR [r14+0x38],xmm1
    0x20525da: movups XMMWORD PTR [r14+0x28],xmm0
    0x20525df: lea    rdi,[r14+0x48]
    0x20525e3: add    rbx,0x48
    0x20525e7: mov    rsi,rbx
    0x20525ea: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20525ef: add    rsp,0x8
    0x20525f3: pop    rbx
    0x20525f4: pop    r14
    0x20525f6: ret
    0x20525f7: mov    rbx,rax
    0x20525fa: mov    rdi,r14
    0x20525fd: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2052602: mov    rdi,rbx
    0x2052605: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20525b0);
}

} // namespace xp2::GameCore::AI
