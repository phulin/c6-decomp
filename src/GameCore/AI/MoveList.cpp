#include "GameCore/AI/MoveList.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x213c980
MoveList::const_iterator MoveList::begin() const { return m_moves.begin(); }

// Linux XP2 RVA 0x213c990
MoveList::const_iterator MoveList::end() const { return m_moves.end(); }

// XP2 pending 0x213f8f0
GameCore::AI::MoveList & MoveList::operator=(const GameCore::AI::MoveList &) {
    /* XP2 assembly
    0x213f8f0: push   r14
    0x213f8f2: push   rbx
    0x213f8f3: push   rax
    0x213f8f4: mov    rbx,rsi
    0x213f8f7: mov    r14,rdi
    0x213f8fa: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x213f8ff: lea    rdi,[r14+0x18]
    0x213f903: add    rbx,0x18
    0x213f907: mov    rsi,rbx
    0x213f90a: call   1f7d970 <Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x213f90f: mov    rax,r14
    0x213f912: add    rsp,0x8
    0x213f916: pop    rbx
    0x213f917: pop    r14
    0x213f919: ret
    */
    xp2::unimplemented(0x213f8f0);
}

// XP2 pending 0x215a530
AutoVariableString MoveList::toString() const {
    /* XP2 assembly
    0x215a530: push   r15
    0x215a532: push   r14
    0x215a534: push   r12
    0x215a536: push   rbx
    0x215a537: sub    rsp,0x28
    0x215a53b: mov    r14,rsi
    0x215a53e: mov    r15,rdi
    0x215a541: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x215a546: mov    rdi,r14
    0x215a549: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215a54e: lea    esi,[rax+rax*1]
    0x215a551: add    esi,0xc
    0x215a554: mov    rdi,r15
    0x215a557: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x215a55c: lea    rsi,[rip+0xcd1cf1]        # 2e2c254 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0x74>
    0x215a563: lea    rdi,[rsp+0x8]
    0x215a568: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x215a56d: lea    rsi,[rsp+0x8]
    0x215a572: mov    rdi,r15
    0x215a575: call   1f1c8b0 <AutoVariableString::operator=(AutoVariableString const&)@plt>
    0x215a57a: lea    rdi,[rsp+0x8]
    0x215a57f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215a584: mov    rdi,r14
    0x215a587: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x215a58c: mov    rbx,rax
    0x215a58f: mov    rdi,r14
    0x215a592: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x215a597: mov    r14,rax
    0x215a59a: cmp    rbx,r14
    0x215a59d: je     215a5cf
    0x215a59f: lea    r12,[rip+0xdf7658]        # 2f51bfe <typeinfo name for CoreComponentContainer<GameCore::Game::Component::IInstance>+0x63e>
    0x215a5a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x215a5b0: mov    rdi,r15
    0x215a5b3: mov    rsi,rbx
    0x215a5b6: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x215a5bb: mov    rdi,r15
    0x215a5be: mov    rsi,r12
    0x215a5c1: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x215a5c6: add    rbx,0x4
    0x215a5ca: cmp    r14,rbx
    0x215a5cd: jne    215a5b0
    0x215a5cf: mov    rax,r15
    0x215a5d2: add    rsp,0x28
    0x215a5d6: pop    rbx
    0x215a5d7: pop    r12
    0x215a5d9: pop    r14
    0x215a5db: pop    r15
    0x215a5dd: ret
    0x215a5de: mov    rbx,rax
    0x215a5e1: lea    rdi,[rsp+0x8]
    0x215a5e6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215a5eb: jmp    215a5f4
    0x215a5ed: jmp    215a5f1
    0x215a5ef: jmp    215a5f1
    0x215a5f1: mov    rbx,rax
    0x215a5f4: mov    rdi,r15
    0x215a5f7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215a5fc: mov    rdi,rbx
    0x215a5ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215a530);
}

// Linux XP2 RVA 0x215a610
MoveList::MoveList() = default;

// Linux XP2 RVA 0x215a640
MoveList::~MoveList() { m_moves.clear(); }

// XP2 pending 0x215a670
void MoveList::Initialize(const char * leaderName, GameCore::CivilizationTypes civ, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty) {
    /* XP2 assembly
    0x215a670: push   rbp
    0x215a671: push   r15
    0x215a673: push   r14
    0x215a675: push   rbx
    0x215a676: push   rax
    0x215a677: mov    r14d,r8d
    0x215a67a: mov    r15d,edx
    0x215a67d: mov    rbx,rsi
    0x215a680: mov    rbp,rdi
    0x215a683: cmp    ecx,0x1
    0x215a686: je     215a6a3
    0x215a688: test   ecx,ecx
    0x215a68a: jne    215a6d6
    0x215a68c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215a691: mov    rdi,rax
    0x215a694: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x215a699: mov    rdi,rax
    0x215a69c: call   1e349f0 <GameCore::AI::GlobalAi::GetTacticsMoveHandler()@plt>
    0x215a6a1: jmp    215a6b8
    0x215a6a3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215a6a8: mov    rdi,rax
    0x215a6ab: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x215a6b0: mov    rdi,rax
    0x215a6b3: call   1e080b0 <GameCore::AI::GlobalAi::GetHomelandMoveHandler()@plt>
    0x215a6b8: mov    rdi,rax
    0x215a6bb: mov    rsi,rbp
    0x215a6be: mov    rdx,rbx
    0x215a6c1: mov    ecx,r15d
    0x215a6c4: mov    r8d,r14d
    0x215a6c7: add    rsp,0x8
    0x215a6cb: pop    rbx
    0x215a6cc: pop    r14
    0x215a6ce: pop    r15
    0x215a6d0: pop    rbp
    0x215a6d1: jmp    1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x215a6d6: add    rsp,0x8
    0x215a6da: pop    rbx
    0x215a6db: pop    r14
    0x215a6dd: pop    r15
    0x215a6df: pop    rbp
    0x215a6e0: ret
    */
    xp2::unimplemented(0x215a670);
}

// XP2 pending 0x215a6f0
void MoveList::Modify(GameCore::AgendaTypes agenda, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty) {
    /* XP2 assembly
    0x215a6f0: push   rbp
    0x215a6f1: push   r14
    0x215a6f3: push   rbx
    0x215a6f4: mov    r14d,ecx
    0x215a6f7: mov    ebp,esi
    0x215a6f9: mov    rbx,rdi
    0x215a6fc: cmp    edx,0x1
    0x215a6ff: je     215a71c
    0x215a701: test   edx,edx
    0x215a703: jne    215a745
    0x215a705: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215a70a: mov    rdi,rax
    0x215a70d: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x215a712: mov    rdi,rax
    0x215a715: call   1e349f0 <GameCore::AI::GlobalAi::GetTacticsMoveHandler()@plt>
    0x215a71a: jmp    215a731
    0x215a71c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215a721: mov    rdi,rax
    0x215a724: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x215a729: mov    rdi,rax
    0x215a72c: call   1e080b0 <GameCore::AI::GlobalAi::GetHomelandMoveHandler()@plt>
    0x215a731: mov    rdi,rax
    0x215a734: mov    rsi,rbx
    0x215a737: mov    edx,ebp
    0x215a739: mov    ecx,r14d
    0x215a73c: pop    rbx
    0x215a73d: pop    r14
    0x215a73f: pop    rbp
    0x215a740: jmp    1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x215a745: pop    rbx
    0x215a746: pop    r14
    0x215a748: pop    rbp
    0x215a749: ret
    */
    xp2::unimplemented(0x215a6f0);
}

// Linux XP2 RVA 0x215a750
void MoveList::Update() {
    m_moves.clear();
    m_moves.resize(m_baseMoves.size());
    for (unsigned i = 0; i < m_baseMoves.size(); ++i) {
        if (m_baseMoves[i] < 0) continue;
        m_moves[i].m_priority = m_baseMoves[i];
        m_moves[i].m_move = static_cast<MoveType>(i);
    }
    if (m_moves.size() > 1) std::stable_sort(begin(), end());
}

// XP2 pending 0x215a870
void MoveList::Init(int numFlavors) {
    /* XP2 assembly
    0x215a870: ret
    */
    xp2::unimplemented(0x215a870);
}

// Linux XP2 RVA 0x215aab0
MoveList::iterator MoveList::begin() { return m_moves.begin(); }

// Linux XP2 RVA 0x215aac0
MoveList::iterator MoveList::end() { return m_moves.end(); }

} // namespace GameCore::AI
