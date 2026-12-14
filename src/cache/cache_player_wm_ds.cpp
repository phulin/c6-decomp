
#if 0 // XP2 scaffold
// GameCore::Cache::Player::WMDs
// XP2 pending 0x27f6260
GameCore::Cache::Player::WMDs::WMDs(GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27f6260: mov    QWORD PTR [rdi],rsi
    0x27f6263: add    rdi,0x8
    0x27f6267: jmp    1ea3b50 <GameCore::Cache::Player::WMDs::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27f6260";
}
// XP2 pending 0x27f6270
GameCore::Cache::Player::WMDs::~WMDs() {
    /* XP2 assembly
    0x27f6270: add    rdi,0x8
    0x27f6274: jmp    1e49780 <GameCore::Cache::Player::WMDs::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27f6270";
}
// XP2 pending 0x27f6280
void GameCore::Cache::Player::WMDs::Initialize(const GameCore::Player::WMDs * pkPlayerWMDs) {
    /* XP2 assembly
    0x27f6280: xor    edx,edx
    0x27f6282: xor    ecx,ecx
    0x27f6284: jmp    1e02a00 <GameCore::Cache::Player::WMDs::Update(GameCore::Player::WMDs const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27f6280";
}
// XP2 pending 0x27f62a0
void GameCore::Cache::Player::WMDs::Uninitialize() {
    /* XP2 assembly
    0x27f62a0: ret
    */
    throw "TODO: reconstruct 0x27f62a0";
}
// XP2 pending 0x27f6290
void GameCore::Cache::Player::WMDs::Update(const GameCore::Player::WMDs * pkPlayerWMDs, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27f6290: lea    rax,[rdi+0x8]
    0x27f6294: mov    rdi,rsi
    0x27f6297: mov    rsi,rax
    0x27f629a: jmp    1e1b800 <GameCore::Cache::Player::WMDs::Fill(GameCore::Player::WMDs const*, GameCore::Cache::Player::WMDs::Values&)@plt>
    */
    throw "TODO: reconstruct 0x27f6290";
}
// XP2 pending 0x27f62f0
void GameCore::Cache::Player::WMDs::Update(const GameCore::Cache::PlayerWMDs::EventStream::Entry & kEventData) {
    /* XP2 assembly
    0x27f62f0: add    rsi,0x8
    0x27f62f4: add    rdi,0x8
    0x27f62f8: jmp    1eebd90 <GameCore::Cache::Player::WMDs::Values::operator=(GameCore::Cache::Player::WMDs::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x27f62f0";
}
// XP2 pending 0x27f62b0
void GameCore::Cache::Player::WMDs::Fill(const GameCore::Player::WMDs * pkPlayerWMDs, GameCore::Cache::Player::WMDs::Values & kValues) {
    /* XP2 assembly
    0x27f62b0: push   rbp
    0x27f62b1: push   r14
    0x27f62b3: push   rbx
    0x27f62b4: mov    rbx,rsi
    0x27f62b7: mov    r14,rdi
    0x27f62ba: call   1f84460 <GameCore::Player::WMDs::GetWMDListSize() const@plt>
    0x27f62bf: mov    ebp,eax
    0x27f62c1: mov    esi,ebp
    0x27f62c3: mov    rdi,rbx
    0x27f62c6: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27f62cb: mov    rdi,rbx
    0x27f62ce: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27f62d3: mov    rdi,r14
    0x27f62d6: mov    rsi,rax
    0x27f62d9: mov    edx,ebp
    0x27f62db: pop    rbx
    0x27f62dc: pop    r14
    0x27f62de: pop    rbp
    0x27f62df: jmp    1f22a00 <GameCore::Player::WMDs::GetWMDCounts(int*, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x27f62b0";
}
// XP2 pending 0x27f6300
int GameCore::Cache::Player::WMDs::GetWeaponCount(GameCore::WMDTypes eType) const {
    /* XP2 assembly
    0x27f6300: cmp    esi,0xffffffff
    0x27f6303: je     27f6319
    0x27f6305: push   rax
    0x27f6306: add    rdi,0x8
    0x27f630a: movsxd rsi,esi
    0x27f630d: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27f6312: mov    eax,DWORD PTR [rax]
    0x27f6314: add    rsp,0x8
    0x27f6318: ret
    0x27f6319: mov    eax,0xffffffff
    0x27f631e: ret
    */
    throw "TODO: reconstruct 0x27f6300";
}
// XP2 pending 0x27f6320
bool GameCore::Cache::Player::WMDs::CanDeployWMD(GameCore::WMDTypes eWMD) const {
    /* XP2 assembly
    0x27f6320: cmp    esi,0xffffffff
    0x27f6323: je     27f633d
    0x27f6325: push   rax
    0x27f6326: add    rdi,0x8
    0x27f632a: movsxd rsi,esi
    0x27f632d: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27f6332: cmp    DWORD PTR [rax],0x0
    0x27f6335: setg   al
    0x27f6338: add    rsp,0x8
    0x27f633c: ret
    0x27f633d: xor    eax,eax
    0x27f633f: ret
    */
    throw "TODO: reconstruct 0x27f6320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::WMDs::Values
// XP2 pending 0x27f6340
GameCore::Cache::Player::WMDs::Values::Values() {
    /* XP2 assembly
    0x27f6340: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x27f6340";
}
// XP2 pending 0x27f6350
GameCore::Cache::Player::WMDs::Values::~Values() {
    /* XP2 assembly
    0x27f6350: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27f6350";
}
// XP2 pending 0x27f6360
GameCore::Cache::Player::WMDs::Values & GameCore::Cache::Player::WMDs::Values::operator=(const GameCore::Cache::Player::WMDs::Values &) {
    /* XP2 assembly
    0x27f6360: push   rbx
    0x27f6361: mov    rbx,rdi
    0x27f6364: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27f6369: mov    rax,rbx
    0x27f636c: pop    rbx
    0x27f636d: ret
    */
    throw "TODO: reconstruct 0x27f6360";
}
// XP2 pending 0x27f6d30
GameCore::Cache::Player::WMDs::Values::Values(GameCore::Cache::Player::WMDs::Values &&) {
    /* XP2 assembly
    0x27f6d30: jmp    1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    */
    throw "TODO: reconstruct 0x27f6d30";
}
// XP2 pending 0x27f7320
GameCore::Cache::Player::WMDs::Values::Values(const GameCore::Cache::Player::WMDs::Values &) {
    /* XP2 assembly
    0x27f7320: jmp    1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    throw "TODO: reconstruct 0x27f7320";
}
#endif // XP2 scaffold
