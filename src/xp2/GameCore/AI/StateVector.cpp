#include "xp2/GameCore/AI/StateVector.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x206c510
xp2::Type<"GameCore::AI::StateVector::iterator"> StateVector::begin() {
    /* XP2 assembly
    0x206c510: add    rdi,0x28
    0x206c514: jmp    1e99fd0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x206c510);
}

// XP2 pending 0x206c520
xp2::Type<"GameCore::AI::StateVector::iterator"> StateVector::end() {
    /* XP2 assembly
    0x206c520: add    rdi,0x28
    0x206c524: jmp    1ee72c0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x206c520);
}

// XP2 pending 0x206d450
GameCore::AI::DiplomaticState & StateVector::operator[](int i) {
    /* XP2 assembly
    0x206d450: add    rdi,0x28
    0x206d454: movsxd rsi,esi
    0x206d457: jmp    1e6d4c0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    */
    xp2::unimplemented(0x206d450);
}

// XP2 pending 0x206d4b0
void StateVector::Uninitialize() {
    /* XP2 assembly
    0x206d4b0: push   rbx
    0x206d4b1: mov    rbx,rdi
    0x206d4b4: lea    rdi,[rbx+0x28]
    0x206d4b8: call   1e30820 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::clear()@plt>
    0x206d4bd: mov    BYTE PTR [rbx+0x3250],0x0
    0x206d4c4: pop    rbx
    0x206d4c5: ret
    */
    xp2::unimplemented(0x206d4b0);
}

// XP2 pending 0x206d930
const GameCore::AI::DiplomaticState & StateVector::operator[](int i) const {
    /* XP2 assembly
    0x206d930: add    rdi,0x28
    0x206d934: movsxd rsi,esi
    0x206d937: jmp    1f44d10 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    */
    xp2::unimplemented(0x206d930);
}

// XP2 pending 0x2076640
// XP2 pending 0x20974c0
StateVector::~StateVector() {
    /* XP2 assembly
    0x2076640: push   rbx
    0x2076641: mov    rbx,rdi
    0x2076644: mov    rax,QWORD PTR [rip+0x1a90cdd]        # 3b07328 <vtable for GameCore::AI::StateVector+0xfc1d8>
    0x207664b: add    rax,0x10
    0x207664f: mov    QWORD PTR [rbx],rax
    0x2076652: lea    rdi,[rbx+0x28]
    0x2076656: call   1ece4d0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::~Vector()@plt>
    0x207665b: mov    rdi,rbx
    0x207665e: pop    rbx
    0x207665f: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    /* XP2 assembly
    0x20974c0: push   rbx
    0x20974c1: mov    rbx,rdi
    0x20974c4: call   1f4b0b0 <GameCore::AI::StateVector::~StateVector()@plt>
    0x20974c9: mov    rdi,rbx
    0x20974cc: pop    rbx
    0x20974cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2076640);
}

// XP2 pending 0x2076720
GameCore::AI::StateVector & StateVector::operator=(GameCore::AI::StateVector &&) {
    /* XP2 assembly
    0x2076720: push   r14
    0x2076722: push   rbx
    0x2076723: push   rax
    0x2076724: mov    r14,rsi
    0x2076727: mov    rbx,rdi
    0x207672a: call   1e8ae10 <Platform::Job::operator=(Platform::Job const&)@plt>
    0x207672f: lea    rdi,[rbx+0x28]
    0x2076733: lea    rsi,[r14+0x28]
    0x2076737: call   1e504e0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::operator=(Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >&&)@plt>
    0x207673c: mov    al,BYTE PTR [r14+0x3250]
    0x2076743: mov    BYTE PTR [rbx+0x3250],al
    0x2076749: mov    rax,rbx
    0x207674c: add    rsp,0x8
    0x2076750: pop    rbx
    0x2076751: pop    r14
    0x2076753: ret
    */
    xp2::unimplemented(0x2076720);
}

// XP2 pending 0x2082590
void StateVector::ResetTurn() {
    /* XP2 assembly
    0x2082590: mov    BYTE PTR [rdi+0x3250],0x0
    0x2082597: ret
    */
    xp2::unimplemented(0x2082590);
}

// XP2 pending 0x20953b0
xp2::Type<"AutoVariableString"> StateVector::toString() const {
    /* XP2 assembly
    0x20953b0: push   r14
    0x20953b2: push   rbx
    0x20953b3: push   rax
    0x20953b4: mov    r14,rsi
    0x20953b7: mov    rbx,rdi
    0x20953ba: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x20953bf: mov    esi,0x80
    0x20953c4: mov    rdi,rbx
    0x20953c7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x20953cc: add    r14,0x28
    0x20953d0: mov    rdi,rbx
    0x20953d3: mov    rsi,r14
    0x20953d6: call   1e61ee0 <AutoVariableString& operator<< <GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> > const&)@plt>
    0x20953db: mov    rax,rbx
    0x20953de: add    rsp,0x8
    0x20953e2: pop    rbx
    0x20953e3: pop    r14
    0x20953e5: ret
    0x20953e6: mov    r14,rax
    0x20953e9: mov    rdi,rbx
    0x20953ec: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20953f1: mov    rdi,r14
    0x20953f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20953b0);
}

// XP2 pending 0x2096650
StateVector::StateVector() {
    /* XP2 assembly
    0x2096650: push   r14
    0x2096652: push   rbx
    0x2096653: push   rax
    0x2096654: mov    rbx,rdi
    0x2096657: call   1f4b010 <Platform::Job::Job()@plt>
    0x209665c: mov    rax,QWORD PTR [rip+0x1a70cc5]        # 3b07328 <vtable for GameCore::AI::StateVector+0xfc1d8>
    0x2096663: add    rax,0x10
    0x2096667: mov    QWORD PTR [rbx],rax
    0x209666a: lea    rdi,[rbx+0x28]
    0x209666e: call   1e71e40 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::Vector()@plt>
    0x2096673: mov    BYTE PTR [rbx+0x3250],0x0
    0x209667a: add    rsp,0x8
    0x209667e: pop    rbx
    0x209667f: pop    r14
    0x2096681: ret
    0x2096682: mov    r14,rax
    0x2096685: mov    rdi,rbx
    0x2096688: call   1e147b0 <Platform::Job::~Job()@plt>
    0x209668d: mov    rdi,r14
    0x2096690: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2096650);
}

// XP2 pending 0x20966a0
void StateVector::Initialize(int numPlayers) {
    /* XP2 assembly
    0x20966a0: add    rdi,0x28
    0x20966a4: movsxd rsi,esi
    0x20966a7: jmp    1e5c280 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::resize(unsigned long)@plt>
    */
    xp2::unimplemented(0x20966a0);
}

// XP2 pending 0x20966b0
void StateVector::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x20966b0: push   r15
    0x20966b2: push   r14
    0x20966b4: push   r13
    0x20966b6: push   r12
    0x20966b8: push   rbx
    0x20966b9: mov    r14,rdi
    0x20966bc: lea    rbx,[r14+0x28]
    0x20966c0: mov    rdi,rbx
    0x20966c3: call   1e99fd0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::begin()@plt>
    0x20966c8: mov    r12,rax
    0x20966cb: mov    rdi,rbx
    0x20966ce: call   1ee72c0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::end()@plt>
    0x20966d3: mov    r15,rax
    0x20966d6: cmp    r12,r15
    0x20966d9: jne    20966ec
    0x20966db: jmp    2096746
    0x20966dd: nop    DWORD PTR [rax]
    0x20966e0: add    r12,0xc8
    0x20966e7: cmp    r12,r15
    0x20966ea: je     2096746
    0x20966ec: mov    rdi,r12
    0x20966ef: call   1e95060 <GameCore::AI::DiplomaticState::IsValid() const@plt>
    0x20966f4: test   al,al
    0x20966f6: je     20966e0
    0x20966f8: cmp    DWORD PTR [r12],0xffffffff
    0x20966fd: je     20966e0
    0x20966ff: mov    r13,r12
    0x2096702: sub    r13,0xffffffffffffff80
    0x2096706: mov    rdi,r13
    0x2096709: call   1e78cb0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::begin()@plt>
    0x209670e: mov    rbx,rax
    0x2096711: mov    rdi,r13
    0x2096714: call   1fb2130 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::end()@plt>
    0x2096719: mov    r13,rax
    0x209671c: cmp    rbx,r13
    0x209671f: je     20966e0
    0x2096721: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2096730: mov    rdi,rbx
    0x2096733: call   1f50ac0 <GameCore::AI::DiplomaticTransition::EvaluateTransition()@plt>
    0x2096738: add    rbx,0xc8
    0x209673f: cmp    r13,rbx
    0x2096742: jne    2096730
    0x2096744: jmp    20966e0
    0x2096746: mov    BYTE PTR [r14+0x3250],0x1
    0x209674e: pop    rbx
    0x209674f: pop    r12
    0x2096751: pop    r13
    0x2096753: pop    r14
    0x2096755: pop    r15
    0x2096757: ret
    */
    xp2::unimplemented(0x20966b0);
}

} // namespace xp2::GameCore::AI
