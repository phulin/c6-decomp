
#if 0 // XP2 scaffold
// GameCore::AI::Move
// XP2 pending 0x215af10
GameCore::AI::Move::Move() {
    /* XP2 assembly
    0x215af10: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x215af17: ret
    */
    throw "TODO: reconstruct 0x215af10";
}
// XP2 pending 0x213c9f0
GameCore::AI::MoveType GameCore::AI::Move::GetType() const {
    /* XP2 assembly
    0x213c9f0: mov    eax,DWORD PTR [rdi]
    0x213c9f2: ret
    */
    throw "TODO: reconstruct 0x213c9f0";
}
// XP2 pending 0x215b5f0
bool GameCore::AI::Move::operator<(const GameCore::AI::Move & other) const {
    /* XP2 assembly
    0x215b5f0: cmp    DWORD PTR [rdi],0xffffffff
    0x215b5f3: je     215b604
    0x215b5f5: cmp    DWORD PTR [rsi],0xffffffff
    0x215b5f8: je     215b607
    0x215b5fa: mov    eax,DWORD PTR [rdi+0x4]
    0x215b5fd: cmp    eax,DWORD PTR [rsi+0x4]
    0x215b600: setl   al
    0x215b603: ret
    0x215b604: xor    eax,eax
    0x215b606: ret
    0x215b607: mov    al,0x1
    0x215b609: ret
    */
    throw "TODO: reconstruct 0x215b5f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MoveList
// XP2 pending 0x213f8f0
GameCore::AI::MoveList & GameCore::AI::MoveList::operator=(const GameCore::AI::MoveList &) {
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
    throw "TODO: reconstruct 0x213f8f0";
}
// XP2 pending 0x215a610
GameCore::AI::MoveList::MoveList() {
    /* XP2 assembly
    0x215a610: push   r14
    0x215a612: push   rbx
    0x215a613: push   rax
    0x215a614: mov    rbx,rdi
    0x215a617: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215a61c: lea    rdi,[rbx+0x18]
    0x215a620: call   1ecd680 <Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215a625: add    rsp,0x8
    0x215a629: pop    rbx
    0x215a62a: pop    r14
    0x215a62c: ret
    0x215a62d: mov    r14,rax
    0x215a630: mov    rdi,rbx
    0x215a633: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215a638: mov    rdi,r14
    0x215a63b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215a610";
}
// XP2 pending 0x215a640
GameCore::AI::MoveList::~MoveList() {
    /* XP2 assembly
    0x215a640: push   r14
    0x215a642: push   rbx
    0x215a643: push   rax
    0x215a644: mov    r14,rdi
    0x215a647: lea    rbx,[r14+0x18]
    0x215a64b: mov    rdi,rbx
    0x215a64e: call   1e0d350 <Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215a653: mov    rdi,rbx
    0x215a656: call   1eb7bf0 <Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215a65b: mov    rdi,r14
    0x215a65e: add    rsp,0x8
    0x215a662: pop    rbx
    0x215a663: pop    r14
    0x215a665: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x215a640";
}
// XP2 pending 0x215a670
void GameCore::AI::MoveList::Initialize(const char * leaderName, GameCore::CivilizationTypes civ, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty) {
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
    throw "TODO: reconstruct 0x215a670";
}
// XP2 pending 0x215a6f0
void GameCore::AI::MoveList::Modify(GameCore::AgendaTypes agenda, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty) {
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
    throw "TODO: reconstruct 0x215a6f0";
}
// XP2 pending 0x215a750
void GameCore::AI::MoveList::Update() {
    /* XP2 assembly
    0x215a750: push   rbp
    0x215a751: push   r15
    0x215a753: push   r14
    0x215a755: push   r12
    0x215a757: push   rbx
    0x215a758: sub    rsp,0x10
    0x215a75c: mov    r15,rdi
    0x215a75f: lea    r14,[r15+0x18]
    0x215a763: mov    rdi,r14
    0x215a766: call   1e0d350 <Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215a76b: mov    rdi,r15
    0x215a76e: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215a773: mov    esi,eax
    0x215a775: mov    rdi,r14
    0x215a778: call   1eeb7a0 <Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x215a77d: mov    rdi,r15
    0x215a780: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215a785: test   eax,eax
    0x215a787: je     215a7db
    0x215a789: xor    ebx,ebx
    0x215a78b: nop    DWORD PTR [rax+rax*1+0x0]
    0x215a790: mov    rdi,r15
    0x215a793: mov    rsi,rbx
    0x215a796: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215a79b: cmp    DWORD PTR [rax],0x0
    0x215a79e: js     215a7c8
    0x215a7a0: mov    rdi,r15
    0x215a7a3: mov    rsi,rbx
    0x215a7a6: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215a7ab: mov    ebp,DWORD PTR [rax]
    0x215a7ad: mov    rdi,r14
    0x215a7b0: mov    rsi,rbx
    0x215a7b3: call   1f68510 <Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215a7b8: mov    DWORD PTR [rax+0x4],ebp
    0x215a7bb: mov    rdi,r14
    0x215a7be: mov    rsi,rbx
    0x215a7c1: call   1f68510 <Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215a7c6: mov    DWORD PTR [rax],ebx
    0x215a7c8: add    rbx,0x1
    0x215a7cc: mov    rdi,r15
    0x215a7cf: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215a7d4: mov    eax,eax
    0x215a7d6: cmp    rbx,rax
    0x215a7d9: jb     215a790
    0x215a7db: mov    rdi,r15
    0x215a7de: call   1dff900 <GameCore::AI::MoveList::begin()@plt>
    0x215a7e3: mov    r14,rax
    0x215a7e6: mov    rdi,r15
    0x215a7e9: call   1e49980 <GameCore::AI::MoveList::end()@plt>
    0x215a7ee: mov    r15,rax
    0x215a7f1: sub    rax,r14
    0x215a7f4: mov    rbx,rax
    0x215a7f7: sar    rbx,0x3
    0x215a7fb: xor    r12d,r12d
    0x215a7fe: mov    r9d,0x0
    0x215a804: cmp    rax,0x401
    0x215a80a: jl     215a81a
    0x215a80c: mov    rdi,rbx
    0x215a80f: call   1f9d6b0 <std::__1::pair<GameCore::AI::Move*, long> std::__1::get_temporary_buffer<GameCore::AI::Move>(long)@plt>
    0x215a814: mov    r12,rax
    0x215a817: mov    r9,rdx
    0x215a81a: lea    rdx,[rsp+0x8]
    0x215a81f: mov    rdi,r14
    0x215a822: mov    rsi,r15
    0x215a825: mov    rcx,rbx
    0x215a828: mov    r8,r12
    0x215a82b: call   1ea5bf0 <void std::__1::__stable_sort<std::__1::__less<GameCore::AI::Move, GameCore::AI::Move>&, GameCore::AI::Move*>(GameCore::AI::Move*, GameCore::AI::Move*, std::__1::__less<GameCore::AI::Move, GameCore::AI::Move>&, std::__1::iterator_traits<GameCore::AI::Move*>::difference_type, std::__1::iterator_traits<GameCore::AI::Move*>::value_type*, long)@plt>
    0x215a830: test   r12,r12
    0x215a833: je     215a83d
    0x215a835: mov    rdi,r12
    0x215a838: call   1e79f60 <operator delete(void*)@plt>
    0x215a83d: add    rsp,0x10
    0x215a841: pop    rbx
    0x215a842: pop    r12
    0x215a844: pop    r14
    0x215a846: pop    r15
    0x215a848: pop    rbp
    0x215a849: ret
    0x215a84a: mov    rbx,rax
    0x215a84d: test   r12,r12
    0x215a850: je     215a85a
    0x215a852: mov    rdi,r12
    0x215a855: call   1e79f60 <operator delete(void*)@plt>
    0x215a85a: mov    rdi,rbx
    0x215a85d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215a750";
}
// XP2 pending 0x215aab0
GameCore::AI::MoveList::iterator GameCore::AI::MoveList::begin() {
    /* XP2 assembly
    0x215aab0: add    rdi,0x18
    0x215aab4: jmp    1ed9000 <Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    throw "TODO: reconstruct 0x215aab0";
}
// XP2 pending 0x213c980
GameCore::AI::MoveList::const_iterator GameCore::AI::MoveList::begin() const {
    /* XP2 assembly
    0x213c980: add    rdi,0x18
    0x213c984: jmp    1ea7b40 <Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    throw "TODO: reconstruct 0x213c980";
}
// XP2 pending 0x215aac0
GameCore::AI::MoveList::iterator GameCore::AI::MoveList::end() {
    /* XP2 assembly
    0x215aac0: add    rdi,0x18
    0x215aac4: jmp    1e34540 <Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    throw "TODO: reconstruct 0x215aac0";
}
// XP2 pending 0x213c990
GameCore::AI::MoveList::const_iterator GameCore::AI::MoveList::end() const {
    /* XP2 assembly
    0x213c990: add    rdi,0x18
    0x213c994: jmp    1edcb20 <Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    throw "TODO: reconstruct 0x213c990";
}
// XP2 pending 0x215a530
AutoVariableString GameCore::AI::MoveList::toString() const {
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
    throw "TODO: reconstruct 0x215a530";
}
// XP2 pending 0x215a870
void GameCore::AI::MoveList::Init(int numFlavors) {
    /* XP2 assembly
    0x215a870: ret
    */
    throw "TODO: reconstruct 0x215a870";
}
#endif // XP2 scaffold
