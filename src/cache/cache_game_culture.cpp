
#if 0 // XP2 scaffold
// GameCore::Cache::Game::Culture
// XP2 pending 0x2746400
GameCore::Cache::Game::Culture::Culture() {
    /* XP2 assembly
    0x2746400: jmp    1ebb7c0 <GameCore::Cache::Game::Culture::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2746400";
}
// XP2 pending 0x2746410
GameCore::Cache::Game::Culture::~Culture() {
    /* XP2 assembly
    0x2746410: jmp    1e546d0 <GameCore::Cache::Game::Culture::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2746410";
}
// XP2 pending 0x2746430
void GameCore::Cache::Game::Culture::Initialize(const GameCore::Game::Culture * pkGameCulture, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2746430: mov    rax,rdi
    0x2746433: xor    edx,edx
    0x2746435: mov    rdi,rsi
    0x2746438: mov    rsi,rax
    0x274643b: jmp    1e42730 <GameCore::Cache::Game::Culture::Fill(GameCore::Game::Culture const*, GameCore::Cache::Game::Culture::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2746430";
}
// XP2 pending 0x2746510
void GameCore::Cache::Game::Culture::Uninitialize() {
    /* XP2 assembly
    0x2746510: ret
    */
    throw "TODO: reconstruct 0x2746510";
}
// XP2 pending 0x2746520
void GameCore::Cache::Game::Culture::Update(const GameCore::Game::Culture * pkGameCulture, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2746520: push   r14
    0x2746522: push   rbx
    0x2746523: push   rax
    0x2746524: mov    rbx,rsi
    0x2746527: mov    r14,rdi
    0x274652a: test   ecx,ecx
    0x274652c: je     2746536
    0x274652e: mov    rdi,rbx
    0x2746531: call   1f63530 <GameCore::Cache::Game::Culture::Check(GameCore::Game::Culture const*, GameCore::Cache::Game::Culture::Values const&)@plt>
    0x2746536: xor    edx,edx
    0x2746538: mov    rdi,rbx
    0x274653b: mov    rsi,r14
    0x274653e: add    rsp,0x8
    0x2746542: pop    rbx
    0x2746543: pop    r14
    0x2746545: jmp    1e42730 <GameCore::Cache::Game::Culture::Fill(GameCore::Game::Culture const*, GameCore::Cache::Game::Culture::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2746520";
}
// XP2 pending 0x27465b0
bool GameCore::Cache::Game::Culture::HasCivic(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x27465b0: push   rbx
    0x27465b1: mov    ebx,esi
    0x27465b3: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x27465b8: mov    rdi,rax
    0x27465bb: mov    esi,ebx
    0x27465bd: pop    rbx
    0x27465be: jmp    1ea7590 <GameCore::Game::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27465b0";
}
// XP2 pending 0x27465d0
uint GameCore::Cache::Game::Culture::GetNumCivics() const {
    /* XP2 assembly
    0x27465d0: push   rax
    0x27465d1: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x27465d6: mov    rdi,rax
    0x27465d9: pop    rax
    0x27465da: jmp    1e21370 <GameCore::Game::Culture::GetNumCivics() const@plt>
    */
    throw "TODO: reconstruct 0x27465d0";
}
// XP2 pending 0x27465e0
const GameCore::Cache::Game::CivicList & GameCore::Cache::Game::Culture::GetActiveCivics() const {
    /* XP2 assembly
    0x27465e0: push   rax
    0x27465e1: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x27465e6: mov    rdi,rax
    0x27465e9: call   1f03a60 <GameCore::Game::Culture::GetActiveCivics() const@plt>
    0x27465ee: pop    rcx
    0x27465ef: ret
    */
    throw "TODO: reconstruct 0x27465e0";
}
// XP2 pending 0x27465f0
int GameCore::Cache::Game::Culture::GetCivicCost(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x27465f0: push   rbx
    0x27465f1: mov    ebx,esi
    0x27465f3: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x27465f8: mov    edx,0x1
    0x27465fd: mov    rdi,rax
    0x2746600: mov    esi,ebx
    0x2746602: pop    rbx
    0x2746603: jmp    1ed4bd0 <GameCore::Game::Culture::GetCivicCost(GameCore::CivicTypes, bool) const@plt>
    */
    throw "TODO: reconstruct 0x27465f0";
}
// XP2 pending 0x2746610
const GameCore::Cache::Game::CivicList & GameCore::Cache::Game::Culture::GetCivicPrerequisites(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x2746610: push   rbx
    0x2746611: mov    ebx,esi
    0x2746613: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2746618: mov    rdi,rax
    0x274661b: mov    esi,ebx
    0x274661d: call   1e60970 <GameCore::Game::Culture::GetCivicPrerequisites(GameCore::CivicTypes) const@plt>
    0x2746622: pop    rbx
    0x2746623: ret
    */
    throw "TODO: reconstruct 0x2746610";
}
// XP2 pending 0x27465a0
const GameCore::Cache::Game::Culture::CivicNodeList & GameCore::Cache::Game::Culture::GetActiveCivicNodes() const {
    /* XP2 assembly
    0x27465a0: mov    rax,rdi
    0x27465a3: ret
    */
    throw "TODO: reconstruct 0x27465a0";
}
// XP2 pending 0x2746440
void GameCore::Cache::Game::Culture::Fill(const GameCore::Game::Culture * pkGameCulture, GameCore::Cache::Game::Culture::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2746440: push   rbp
    0x2746441: push   r15
    0x2746443: push   r14
    0x2746445: push   r13
    0x2746447: push   r12
    0x2746449: push   rbx
    0x274644a: push   rax
    0x274644b: mov    rbx,rsi
    0x274644e: mov    r14,rdi
    0x2746451: test   r14,r14
    0x2746454: je     27464f5
    0x274645a: mov    rdi,r14
    0x274645d: call   1e21370 <GameCore::Game::Culture::GetNumCivics() const@plt>
    0x2746462: mov    rdi,rbx
    0x2746465: mov    esi,eax
    0x2746467: call   1eed0e0 <eastl::vector<GameCore::GameCulture::Reflection::CivicNode1, eastl::allocator>::resize(unsigned int)@plt>
    0x274646c: mov    rdi,rbx
    0x274646f: call   1e8e8c0 <eastl::vector<GameCore::GameCulture::Reflection::CivicNode1, eastl::allocator>::data()@plt>
    0x2746474: mov    r15,rax
    0x2746477: mov    rdi,r14
    0x274647a: call   1f53e60 <GameCore::Game::Culture::begin() const@plt>
    0x274647f: mov    rbx,rax
    0x2746482: mov    rdi,r14
    0x2746485: call   1f7b160 <GameCore::Game::Culture::end() const@plt>
    0x274648a: mov    r12,rax
    0x274648d: cmp    rbx,r12
    0x2746490: je     27464f5
    0x2746492: mov    r13,rsp
    0x2746495: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27464a0: mov    esi,DWORD PTR [rbx]
    0x27464a2: mov    rdi,r14
    0x27464a5: call   1e1a630 <GameCore::Game::Culture::GetCivicNode(GameCore::CivicTypes) const@plt>
    0x27464aa: mov    rbp,rax
    0x27464ad: test   rbp,rbp
    0x27464b0: je     27464ec
    0x27464b2: mov    rdi,rbp
    0x27464b5: call   1eae740 <GameCore::Game::CivicNode::GetType() const@plt>
    0x27464ba: mov    DWORD PTR [r15],eax
    0x27464bd: mov    rdi,r13
    0x27464c0: mov    rsi,rbp
    0x27464c3: call   1f385c0 <GameCore::Game::CivicNode::GetCost() const@plt>
    0x27464c8: lea    rdi,[r15+0x4]
    0x27464cc: mov    rsi,r13
    0x27464cf: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27464d4: mov    rdi,rbp
    0x27464d7: call   1e11410 <GameCore::Game::CivicNode::GetPrereqs() const@plt>
    0x27464dc: lea    rdi,[r15+0x8]
    0x27464e0: mov    rsi,rax
    0x27464e3: call   1f31f80 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x27464e8: add    r15,0x28
    0x27464ec: add    rbx,0x4
    0x27464f0: cmp    r12,rbx
    0x27464f3: jne    27464a0
    0x27464f5: add    rsp,0x8
    0x27464f9: pop    rbx
    0x27464fa: pop    r12
    0x27464fc: pop    r13
    0x27464fe: pop    r14
    0x2746500: pop    r15
    0x2746502: pop    rbp
    0x2746503: ret
    */
    throw "TODO: reconstruct 0x2746440";
}
// XP2 pending 0x2746550
void GameCore::Cache::Game::Culture::Check(const GameCore::Game::Culture * pkGameCulture, const GameCore::Cache::Game::Culture::Values & kValues) {
    /* XP2 assembly
    0x2746550: push   r14
    0x2746552: push   rbx
    0x2746553: sub    rsp,0x28
    0x2746557: mov    rbx,rdi
    0x274655a: lea    r14,[rsp+0x8]
    0x274655f: mov    rdi,r14
    0x2746562: call   1ebb7c0 <GameCore::Cache::Game::Culture::Values::Values()@plt>
    0x2746567: xor    edx,edx
    0x2746569: mov    rdi,rbx
    0x274656c: mov    rsi,r14
    0x274656f: call   1e42730 <GameCore::Cache::Game::Culture::Fill(GameCore::Game::Culture const*, GameCore::Cache::Game::Culture::Values&, bool)@plt>
    0x2746574: lea    rdi,[rsp+0x8]
    0x2746579: call   1e546d0 <GameCore::Cache::Game::Culture::Values::~Values()@plt>
    0x274657e: add    rsp,0x28
    0x2746582: pop    rbx
    0x2746583: pop    r14
    0x2746585: ret
    0x2746586: mov    rbx,rax
    0x2746589: lea    rdi,[rsp+0x8]
    0x274658e: call   1e546d0 <GameCore::Cache::Game::Culture::Values::~Values()@plt>
    0x2746593: mov    rdi,rbx
    0x2746596: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2746550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Culture::Values
// XP2 pending 0x2746630
GameCore::Cache::Game::Culture::Values::Values() {
    /* XP2 assembly
    0x2746630: jmp    1e1a120 <eastl::vector<GameCore::GameCulture::Reflection::CivicNode1, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x2746630";
}
// XP2 pending 0x2746640
GameCore::Cache::Game::Culture::Values::~Values() {
    /* XP2 assembly
    0x2746640: jmp    1f39110 <eastl::vector<GameCore::GameCulture::Reflection::CivicNode1, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2746640";
}
// XP2 pending 0x2746420
bool GameCore::Cache::Game::Culture::Values::operator==(const GameCore::Cache::Game::Culture::Values & rhs) const {
    /* XP2 assembly
    0x2746420: jmp    1ee2f20 <bool eastl::operator==<GameCore::GameCulture::Reflection::CivicNode1, eastl::allocator>(eastl::vector<GameCore::GameCulture::Reflection::CivicNode1, eastl::allocator> const&, eastl::vector<GameCore::GameCulture::Reflection::CivicNode1, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2746420";
}
#endif // XP2 scaffold
