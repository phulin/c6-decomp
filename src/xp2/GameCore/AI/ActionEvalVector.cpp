#include "xp2/GameCore/AI/ActionEvalVector.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x206d490
xp2::Type<"GameCore::AI::ActionEvalVector::iterator"> ActionEvalVector::begin() {
    /* XP2 assembly
    0x206d490: add    rdi,0x28
    0x206d494: jmp    1e3ca80 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x206d490);
}

// XP2 pending 0x206d4a0
xp2::Type<"GameCore::AI::ActionEvalVector::iterator"> ActionEvalVector::end() {
    /* XP2 assembly
    0x206d4a0: add    rdi,0x28
    0x206d4a4: jmp    1f15da0 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x206d4a0);
}

// XP2 pending 0x206d4d0
void ActionEvalVector::Uninitialize() {
    /* XP2 assembly
    0x206d4d0: push   rbx
    0x206d4d1: mov    rbx,rdi
    0x206d4d4: lea    rdi,[rbx+0x28]
    0x206d4d8: call   1f0ad60 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::clear()@plt>
    0x206d4dd: mov    BYTE PTR [rbx+0x2250],0x0
    0x206d4e4: pop    rbx
    0x206d4e5: ret
    */
    xp2::unimplemented(0x206d4d0);
}

// XP2 pending 0x206d980
const GameCore::AI::DiplomaticActionHandler & ActionEvalVector::operator[](int i) const {
    /* XP2 assembly
    0x206d980: add    rdi,0x28
    0x206d984: movsxd rsi,esi
    0x206d987: jmp    1ea8550 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    */
    xp2::unimplemented(0x206d980);
}

// XP2 pending 0x206da00
GameCore::AI::DiplomaticActionHandler & ActionEvalVector::operator[](int i) {
    /* XP2 assembly
    0x206da00: add    rdi,0x28
    0x206da04: movsxd rsi,esi
    0x206da07: jmp    1fae4d0 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    */
    xp2::unimplemented(0x206da00);
}

// XP2 pending 0x206da20
bool ActionEvalVector::IsReady() const {
    /* XP2 assembly
    0x206da20: mov    al,BYTE PTR [rdi+0x2250]
    0x206da26: ret
    */
    xp2::unimplemented(0x206da20);
}

// XP2 pending 0x20756c0
// XP2 pending 0x208ec90
ActionEvalVector::~ActionEvalVector() {
    /* XP2 assembly
    0x20756c0: push   rbx
    0x20756c1: mov    rbx,rdi
    0x20756c4: mov    rax,QWORD PTR [rip+0x1aa6d55]        # 3b1c420 <vtable for GameCore::AI::ActionEvalVector+0x111c20>
    0x20756cb: add    rax,0x10
    0x20756cf: mov    QWORD PTR [rbx],rax
    0x20756d2: lea    rdi,[rbx+0x28]
    0x20756d6: call   1e99a60 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::~Vector()@plt>
    0x20756db: mov    rdi,rbx
    0x20756de: pop    rbx
    0x20756df: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    /* XP2 assembly
    0x208ec90: push   rbx
    0x208ec91: mov    rbx,rdi
    0x208ec94: call   1f4bfa0 <GameCore::AI::ActionEvalVector::~ActionEvalVector()@plt>
    0x208ec99: mov    rdi,rbx
    0x208ec9c: pop    rbx
    0x208ec9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20756c0);
}

// XP2 pending 0x20757a0
GameCore::AI::ActionEvalVector & ActionEvalVector::operator=(GameCore::AI::ActionEvalVector &&) {
    /* XP2 assembly
    0x20757a0: push   r14
    0x20757a2: push   rbx
    0x20757a3: push   rax
    0x20757a4: mov    r14,rsi
    0x20757a7: mov    rbx,rdi
    0x20757aa: call   1e8ae10 <Platform::Job::operator=(Platform::Job const&)@plt>
    0x20757af: lea    rdi,[rbx+0x28]
    0x20757b3: lea    rsi,[r14+0x28]
    0x20757b7: call   1faf170 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::operator=(Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >&&)@plt>
    0x20757bc: mov    al,BYTE PTR [r14+0x2250]
    0x20757c3: mov    BYTE PTR [rbx+0x2250],al
    0x20757c9: mov    rax,rbx
    0x20757cc: add    rsp,0x8
    0x20757d0: pop    rbx
    0x20757d1: pop    r14
    0x20757d3: ret
    */
    xp2::unimplemented(0x20757a0);
}

// XP2 pending 0x20825a0
void ActionEvalVector::ResetTurn() {
    /* XP2 assembly
    0x20825a0: mov    BYTE PTR [rdi+0x2250],0x0
    0x20825a7: ret
    */
    xp2::unimplemented(0x20825a0);
}

// XP2 pending 0x2084460
xp2::Type<"AutoVariableString"> ActionEvalVector::toString() const {
    /* XP2 assembly
    0x2084460: push   r14
    0x2084462: push   rbx
    0x2084463: push   rax
    0x2084464: mov    r14,rsi
    0x2084467: mov    rbx,rdi
    0x208446a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x208446f: mov    esi,0x80
    0x2084474: mov    rdi,rbx
    0x2084477: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x208447c: movzx  edx,BYTE PTR [r14+0x2250]
    0x2084484: lea    rsi,[rip+0xd81f40]        # 2e063cb <typeinfo name for GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1}+0xdb>
    0x208448b: xor    eax,eax
    0x208448d: mov    rdi,rbx
    0x2084490: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2084495: add    r14,0x28
    0x2084499: mov    rdi,rbx
    0x208449c: mov    rsi,r14
    0x208449f: call   1e19cd0 <AutoVariableString& operator<< <GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> > const&)@plt>
    0x20844a4: mov    rax,rbx
    0x20844a7: add    rsp,0x8
    0x20844ab: pop    rbx
    0x20844ac: pop    r14
    0x20844ae: ret
    0x20844af: mov    r14,rax
    0x20844b2: mov    rdi,rbx
    0x20844b5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20844ba: mov    rdi,r14
    0x20844bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2084460);
}

// XP2 pending 0x2086380
ActionEvalVector::ActionEvalVector() {
    /* XP2 assembly
    0x2086380: push   r14
    0x2086382: push   rbx
    0x2086383: push   rax
    0x2086384: mov    rbx,rdi
    0x2086387: call   1f4b010 <Platform::Job::Job()@plt>
    0x208638c: mov    rax,QWORD PTR [rip+0x1a9608d]        # 3b1c420 <vtable for GameCore::AI::ActionEvalVector+0x111c20>
    0x2086393: add    rax,0x10
    0x2086397: mov    QWORD PTR [rbx],rax
    0x208639a: lea    rdi,[rbx+0x28]
    0x208639e: call   1ec4b70 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::Vector()@plt>
    0x20863a3: mov    BYTE PTR [rbx+0x2250],0x0
    0x20863aa: add    rsp,0x8
    0x20863ae: pop    rbx
    0x20863af: pop    r14
    0x20863b1: ret
    0x20863b2: mov    r14,rax
    0x20863b5: mov    rdi,rbx
    0x20863b8: call   1e147b0 <Platform::Job::~Job()@plt>
    0x20863bd: mov    rdi,r14
    0x20863c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2086380);
}

// XP2 pending 0x20863d0
void ActionEvalVector::Initialize(int numPlayers) {
    /* XP2 assembly
    0x20863d0: add    rdi,0x28
    0x20863d4: movsxd rsi,esi
    0x20863d7: jmp    1f6e8a0 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::resize(unsigned long)@plt>
    */
    xp2::unimplemented(0x20863d0);
}

// XP2 pending 0x20863e0
void ActionEvalVector::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x20863e0: push   r15
    0x20863e2: push   r14
    0x20863e4: push   rbx
    0x20863e5: mov    r14,rdi
    0x20863e8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20863ed: mov    rdi,rax
    0x20863f0: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20863f5: lea    r15,[r14+0x28]
    0x20863f9: mov    rdi,r15
    0x20863fc: call   1e3ca80 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::begin()@plt>
    0x2086401: mov    rbx,rax
    0x2086404: mov    rdi,r15
    0x2086407: call   1f15da0 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::end()@plt>
    0x208640c: mov    r15,rax
    0x208640f: cmp    rbx,r15
    0x2086412: je     2086440
    0x2086414: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2086420: cmp    DWORD PTR [rbx+0x10],0xffffffff
    0x2086424: je     2086434
    0x2086426: cmp    DWORD PTR [rbx+0x14],0xffffffff
    0x208642a: je     2086434
    0x208642c: mov    rdi,rbx
    0x208642f: call   1f71ff0 <GameCore::AI::DiplomaticActionHandler::Execute(unsigned int)@plt>
    0x2086434: add    rbx,0x88
    0x208643b: cmp    r15,rbx
    0x208643e: jne    2086420
    0x2086440: mov    BYTE PTR [r14+0x2250],0x1
    0x2086448: pop    rbx
    0x2086449: pop    r14
    0x208644b: pop    r15
    0x208644d: ret
    */
    xp2::unimplemented(0x20863e0);
}

} // namespace xp2::GameCore::AI
