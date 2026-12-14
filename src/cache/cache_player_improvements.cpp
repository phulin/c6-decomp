
#if 0 // XP2 scaffold
// GameCore::Cache::Player::Improvements
// XP2 pending 0x27dc9d0
GameCore::Cache::Player::Improvements::Improvements(GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27dc9d0: mov    QWORD PTR [rdi],rsi
    0x27dc9d3: add    rdi,0x8
    0x27dc9d7: jmp    1f78220 <GameCore::Cache::Player::Improvements::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27dc9d0";
}
// XP2 pending 0x27dc9e0
GameCore::Cache::Player::Improvements::~Improvements() {
    /* XP2 assembly
    0x27dc9e0: add    rdi,0x8
    0x27dc9e4: jmp    1f33920 <GameCore::Cache::Player::Improvements::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27dc9e0";
}
// XP2 pending 0x27dc9f0
void GameCore::Cache::Player::Improvements::Initialize(const GameCore::Player::Improvements * pkPlayerImprovements) {
    /* XP2 assembly
    0x27dc9f0: xor    edx,edx
    0x27dc9f2: xor    ecx,ecx
    0x27dc9f4: jmp    1e87c20 <GameCore::Cache::Player::Improvements::Update(GameCore::Player::Improvements const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27dc9f0";
}
// XP2 pending 0x27dca10
void GameCore::Cache::Player::Improvements::Uninitialize() {
    /* XP2 assembly
    0x27dca10: ret
    */
    throw "TODO: reconstruct 0x27dca10";
}
// XP2 pending 0x27dca00
void GameCore::Cache::Player::Improvements::Update(const GameCore::Player::Improvements * pkPlayerImprovements, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27dca00: lea    rax,[rdi+0x8]
    0x27dca04: mov    rdi,rsi
    0x27dca07: mov    rsi,rax
    0x27dca0a: jmp    1f5f9b0 <GameCore::Cache::Player::Improvements::Fill(GameCore::Player::Improvements const*, GameCore::Cache::Player::Improvements::Values&)@plt>
    */
    throw "TODO: reconstruct 0x27dca00";
}
// XP2 pending 0x27dca60
void GameCore::Cache::Player::Improvements::Update(const GameCore::Cache::PlayerImprovements::EventStream::Entry & kEventData) {
    /* XP2 assembly
    0x27dca60: add    rsi,0x8
    0x27dca64: add    rdi,0x8
    0x27dca68: jmp    1e3d4a0 <GameCore::Cache::Player::Improvements::Values::operator=(GameCore::Cache::Player::Improvements::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x27dca60";
}
// XP2 pending 0x27dca20
void GameCore::Cache::Player::Improvements::Fill(const GameCore::Player::Improvements * pkPlayerImprovements, GameCore::Cache::Player::Improvements::Values & kValues) {
    /* XP2 assembly
    0x27dca20: push   rbp
    0x27dca21: push   r14
    0x27dca23: push   rbx
    0x27dca24: mov    rbx,rsi
    0x27dca27: mov    r14,rdi
    0x27dca2a: call   1e11540 <GameCore::Player::Improvements::GetImprovementPlotListSize() const@plt>
    0x27dca2f: mov    ebp,eax
    0x27dca31: mov    esi,ebp
    0x27dca33: mov    rdi,rbx
    0x27dca36: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27dca3b: mov    rdi,rbx
    0x27dca3e: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27dca43: mov    rdi,r14
    0x27dca46: mov    rsi,rax
    0x27dca49: mov    edx,ebp
    0x27dca4b: pop    rbx
    0x27dca4c: pop    r14
    0x27dca4e: pop    rbp
    0x27dca4f: jmp    1f5be40 <GameCore::Player::Improvements::GetImprovementPlots(int*, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x27dca20";
}
// XP2 pending 0x27dca70
void GameCore::Cache::Player::Improvements::GetImprovementPlots(GameCore::Cache::Player::Improvements::ImprovementLocationArray & kImprovements) const {
    /* XP2 assembly
    0x27dca70: push   r15
    0x27dca72: push   r14
    0x27dca74: push   rbx
    0x27dca75: mov    r14,rsi
    0x27dca78: mov    r15,rdi
    0x27dca7b: add    r15,0x8
    0x27dca7f: mov    rdi,r15
    0x27dca82: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27dca87: test   eax,eax
    0x27dca89: je     27dcab9
    0x27dca8b: xor    ebx,ebx
    0x27dca8d: nop    DWORD PTR [rax]
    0x27dca90: mov    rdi,r15
    0x27dca93: mov    rsi,rbx
    0x27dca96: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27dca9b: mov    rdi,r14
    0x27dca9e: mov    rsi,rax
    0x27dcaa1: call   1e1bfd0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int const&)@plt>
    0x27dcaa6: add    rbx,0x1
    0x27dcaaa: mov    rdi,r15
    0x27dcaad: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27dcab2: mov    eax,eax
    0x27dcab4: cmp    rbx,rax
    0x27dcab7: jb     27dca90
    0x27dcab9: pop    rbx
    0x27dcaba: pop    r14
    0x27dcabc: pop    r15
    0x27dcabe: ret
    */
    throw "TODO: reconstruct 0x27dca70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Improvements::Values
// XP2 pending 0x27dcac0
GameCore::Cache::Player::Improvements::Values::Values() {
    /* XP2 assembly
    0x27dcac0: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x27dcac0";
}
// XP2 pending 0x27dcad0
GameCore::Cache::Player::Improvements::Values::~Values() {
    /* XP2 assembly
    0x27dcad0: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27dcad0";
}
// XP2 pending 0x27dcae0
GameCore::Cache::Player::Improvements::Values & GameCore::Cache::Player::Improvements::Values::operator=(const GameCore::Cache::Player::Improvements::Values &) {
    /* XP2 assembly
    0x27dcae0: push   rbx
    0x27dcae1: mov    rbx,rdi
    0x27dcae4: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27dcae9: mov    rax,rbx
    0x27dcaec: pop    rbx
    0x27dcaed: ret
    */
    throw "TODO: reconstruct 0x27dcae0";
}
// XP2 pending 0x27dd4f0
GameCore::Cache::Player::Improvements::Values::Values(GameCore::Cache::Player::Improvements::Values &&) {
    /* XP2 assembly
    0x27dd4f0: jmp    1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    */
    throw "TODO: reconstruct 0x27dd4f0";
}
// XP2 pending 0x27ddae0
GameCore::Cache::Player::Improvements::Values::Values(const GameCore::Cache::Player::Improvements::Values &) {
    /* XP2 assembly
    0x27ddae0: jmp    1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    throw "TODO: reconstruct 0x27ddae0";
}
#endif // XP2 scaffold
