
#if 0 // XP2 scaffold
// GameCore::Cache::Game::Religion
// XP2 pending 0x2766ce0
GameCore::Cache::Game::Religion::Religion() {
    /* XP2 assembly
    0x2766ce0: jmp    1f89e20 <GameCore::Cache::Game::Religion::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2766ce0";
}
// XP2 pending 0x2766cf0
GameCore::Cache::Game::Religion::~Religion() {
    /* XP2 assembly
    0x2766cf0: jmp    1fb5850 <GameCore::Cache::Game::Religion::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2766cf0";
}
// XP2 pending 0x2766d00
void GameCore::Cache::Game::Religion::Initialize(const GameCore::Game::Religion * pkGameReligion, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2766d00: mov    rax,rdi
    0x2766d03: xor    edx,edx
    0x2766d05: mov    rdi,rsi
    0x2766d08: mov    rsi,rax
    0x2766d0b: jmp    1eb42e0 <GameCore::Cache::Game::Religion::Fill(GameCore::Game::Religion const*, GameCore::Cache::Game::Religion::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2766d00";
}
// XP2 pending 0x2766df0
void GameCore::Cache::Game::Religion::Uninitialize() {
    /* XP2 assembly
    0x2766df0: ret
    */
    throw "TODO: reconstruct 0x2766df0";
}
// XP2 pending 0x2766e00
void GameCore::Cache::Game::Religion::Update(const GameCore::Game::Religion * pkGameReligion, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2766e00: push   r14
    0x2766e02: push   rbx
    0x2766e03: push   rax
    0x2766e04: mov    rbx,rsi
    0x2766e07: mov    r14,rdi
    0x2766e0a: test   ecx,ecx
    0x2766e0c: je     2766e16
    0x2766e0e: mov    rdi,rbx
    0x2766e11: call   1ee47a0 <GameCore::Cache::Game::Religion::Check(GameCore::Game::Religion const*, GameCore::Cache::Game::Religion::Values const&)@plt>
    0x2766e16: xor    edx,edx
    0x2766e18: mov    rdi,rbx
    0x2766e1b: mov    rsi,r14
    0x2766e1e: add    rsp,0x8
    0x2766e22: pop    rbx
    0x2766e23: pop    r14
    0x2766e25: jmp    1eb42e0 <GameCore::Cache::Game::Religion::Fill(GameCore::Game::Religion const*, GameCore::Cache::Game::Religion::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2766e00";
}
// XP2 pending 0x2766e80
void GameCore::Cache::Game::Religion::Update(const GameCore::Cache::Game::Religion::ReligionList & kReligions) {
    /* XP2 assembly
    0x2766e80: jmp    1fad9d0 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::operator=(eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2766e80";
}
// XP2 pending 0x2766e90
void GameCore::Cache::Game::Religion::GetReligions(GameCore::Cache::Game::Religion::ReligionList & kReligions) const {
    /* XP2 assembly
    0x2766e90: mov    rax,rdi
    0x2766e93: mov    rdi,rsi
    0x2766e96: mov    rsi,rax
    0x2766e99: jmp    1fad9d0 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::operator=(eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2766e90";
}
// XP2 pending 0x2766ea0
Localization::String GameCore::Cache::Game::Religion::GetName(GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2766ea0: push   rbp
    0x2766ea1: push   r15
    0x2766ea3: push   r14
    0x2766ea5: push   r13
    0x2766ea7: push   r12
    0x2766ea9: push   rbx
    0x2766eaa: push   rax
    0x2766eab: mov    ebp,edx
    0x2766ead: mov    r12,rsi
    0x2766eb0: mov    r14,rdi
    0x2766eb3: cmp    ebp,0xffffffff
    0x2766eb6: je     2766f25
    0x2766eb8: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x2766ebd: mov    r15,rax
    0x2766ec0: mov    rdi,r15
    0x2766ec3: mov    esi,ebp
    0x2766ec5: call   1e82290 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::At(unsigned int) const@plt>
    0x2766eca: mov    rdi,rax
    0x2766ecd: call   1e83a90 <GameCore::Definition::Religion::IsRequiresCustomName() const@plt>
    0x2766ed2: test   al,al
    0x2766ed4: je     2766f06
    0x2766ed6: mov    rdi,r12
    0x2766ed9: call   1e1f210 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::size() const@plt>
    0x2766ede: mov    r13d,eax
    0x2766ee1: test   r13d,r13d
    0x2766ee4: je     2766f06
    0x2766ee6: xor    ebx,ebx
    0x2766ee8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2766ef0: mov    rdi,r12
    0x2766ef3: mov    esi,ebx
    0x2766ef5: call   1e27240 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2766efa: cmp    DWORD PTR [rax],ebp
    0x2766efc: je     2766f3f
    0x2766efe: add    ebx,0x1
    0x2766f01: cmp    ebx,r13d
    0x2766f04: jb     2766ef0
    0x2766f06: mov    rdi,r15
    0x2766f09: mov    esi,ebp
    0x2766f0b: call   1e82290 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::At(unsigned int) const@plt>
    0x2766f10: mov    rdi,rax
    0x2766f13: call   1eb21f0 <GameCore::Definition::Religion::GetName() const@plt>
    0x2766f18: mov    rdi,r14
    0x2766f1b: mov    rsi,rax
    0x2766f1e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2766f23: jmp    2766f2d
    0x2766f25: mov    rdi,r14
    0x2766f28: call   1eeb740 <Localization::String::String()@plt>
    0x2766f2d: mov    rax,r14
    0x2766f30: add    rsp,0x8
    0x2766f34: pop    rbx
    0x2766f35: pop    r12
    0x2766f37: pop    r13
    0x2766f39: pop    r14
    0x2766f3b: pop    r15
    0x2766f3d: pop    rbp
    0x2766f3e: ret
    0x2766f3f: add    rax,0x10
    0x2766f43: mov    rdi,rax
    0x2766f46: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2766f4b: mov    rdi,r14
    0x2766f4e: mov    rsi,rax
    0x2766f51: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2766f56: jmp    2766f2d
    */
    throw "TODO: reconstruct 0x2766ea0";
}
// XP2 pending 0x2766f60
bool GameCore::Cache::Game::Religion::HasBeenFounded(GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2766f60: push   rbx
    0x2766f61: mov    ebx,esi
    0x2766f63: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2766f68: mov    rdi,rax
    0x2766f6b: mov    esi,ebx
    0x2766f6d: pop    rbx
    0x2766f6e: jmp    1fb8cc8 <GameCore::Game::Religion::HasBeenFounded(GameCore::ReligionTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2766f60";
}
// XP2 pending 0x2766f80
bool GameCore::Cache::Game::Religion::HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2766f80: push   rbp
    0x2766f81: push   rbx
    0x2766f82: push   rax
    0x2766f83: mov    ebx,edx
    0x2766f85: mov    ebp,esi
    0x2766f87: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2766f8c: mov    rdi,rax
    0x2766f8f: mov    esi,ebp
    0x2766f91: mov    edx,ebx
    0x2766f93: add    rsp,0x8
    0x2766f97: pop    rbx
    0x2766f98: pop    rbp
    0x2766f99: jmp    1fb8990 <GameCore::Game::Religion::HasBeliefEachType(GameCore::ReligionTypes, GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2766f80";
}
// XP2 pending 0x2766fa0
bool GameCore::Cache::Game::Religion::IsInSomePantheon(GameCore::BeliefTypes eBelief) const {
    /* XP2 assembly
    0x2766fa0: push   rbx
    0x2766fa1: mov    ebx,esi
    0x2766fa3: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2766fa8: mov    rdi,rax
    0x2766fab: mov    esi,ebx
    0x2766fad: pop    rbx
    0x2766fae: jmp    1fb91f0 <GameCore::Game::Religion::IsInSomePantheon(GameCore::BeliefTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2766fa0";
}
// XP2 pending 0x2766fc0
bool GameCore::Cache::Game::Religion::IsInSomeReligion(GameCore::BeliefTypes eBelief) const {
    /* XP2 assembly
    0x2766fc0: push   rbp
    0x2766fc1: push   r15
    0x2766fc3: push   r14
    0x2766fc5: push   r12
    0x2766fc7: push   rbx
    0x2766fc8: mov    ebp,esi
    0x2766fca: mov    r14,rdi
    0x2766fcd: call   1f3d3a0 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::begin() const@plt>
    0x2766fd2: mov    r15,rax
    0x2766fd5: mov    rdi,r14
    0x2766fd8: call   1e40780 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::end() const@plt>
    0x2766fdd: cmp    r15,rax
    0x2766fe0: je     276703b
    0x2766fe2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2766ff0: lea    r12,[r15+0x18]
    0x2766ff4: mov    rdi,r12
    0x2766ff7: call   1fa3350 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::begin() const@plt>
    0x2766ffc: mov    rbx,rax
    0x2766fff: mov    rdi,r12
    0x2767002: call   1eafc00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::end() const@plt>
    0x2767007: cmp    rbx,rax
    0x276700a: je     276701d
    0x276700c: nop    DWORD PTR [rax+0x0]
    0x2767010: cmp    DWORD PTR [rbx],ebp
    0x2767012: je     276701d
    0x2767014: add    rbx,0x4
    0x2767018: cmp    rax,rbx
    0x276701b: jne    2767010
    0x276701d: mov    rdi,r12
    0x2767020: call   1eafc00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::end() const@plt>
    0x2767025: cmp    rbx,rax
    0x2767028: jne    276703f
    0x276702a: add    r15,0x38
    0x276702e: mov    rdi,r14
    0x2767031: call   1e40780 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::end() const@plt>
    0x2767036: cmp    r15,rax
    0x2767039: jne    2766ff0
    0x276703b: xor    eax,eax
    0x276703d: jmp    2767041
    0x276703f: mov    al,0x1
    0x2767041: pop    rbx
    0x2767042: pop    r12
    0x2767044: pop    r14
    0x2767046: pop    r15
    0x2767048: pop    rbp
    0x2767049: ret
    */
    throw "TODO: reconstruct 0x2766fc0";
}
// XP2 pending 0x2767050
bool GameCore::Cache::Game::Religion::IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2767050: push   rbp
    0x2767051: push   rbx
    0x2767052: push   rax
    0x2767053: mov    ebx,edx
    0x2767055: mov    ebp,esi
    0x2767057: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x276705c: mov    rdi,rax
    0x276705f: mov    esi,ebp
    0x2767061: mov    edx,ebx
    0x2767063: add    rsp,0x8
    0x2767067: pop    rbx
    0x2767068: pop    rbp
    0x2767069: jmp    1fb94f0 <GameCore::Game::Religion::IsNewTypeForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2767050";
}
// XP2 pending 0x2767070
bool GameCore::Cache::Game::Religion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2767070: push   rbp
    0x2767071: push   rbx
    0x2767072: push   rax
    0x2767073: mov    ebx,edx
    0x2767075: mov    ebp,esi
    0x2767077: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x276707c: mov    rdi,rax
    0x276707f: mov    esi,ebp
    0x2767081: mov    edx,ebx
    0x2767083: add    rsp,0x8
    0x2767087: pop    rbx
    0x2767088: pop    rbp
    0x2767089: jmp    1fb8fb8 <GameCore::Game::Religion::IsTooManyForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2767070";
}
// XP2 pending 0x2767090
int GameCore::Cache::Game::Religion::GetMinimumFaithNextPantheon() const {
    /* XP2 assembly
    0x2767090: push   rax
    0x2767091: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2767096: mov    rdi,rax
    0x2767099: pop    rax
    0x276709a: jmp    1f8af90 <GameCore::Game::Religion::GetMinimumFaithNextPantheon() const@plt>
    */
    throw "TODO: reconstruct 0x2767090";
}
// XP2 pending 0x2766d10
void GameCore::Cache::Game::Religion::Fill(const GameCore::Game::Religion * pkGameReligion, GameCore::Cache::Game::Religion::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2766d10: push   rbp
    0x2766d11: push   r15
    0x2766d13: push   r14
    0x2766d15: push   r13
    0x2766d17: push   r12
    0x2766d19: push   rbx
    0x2766d1a: sub    rsp,0x18
    0x2766d1e: mov    rbx,rsi
    0x2766d21: mov    QWORD PTR [rsp+0x8],rdi
    0x2766d26: lea    r15,[rdi+0xc0]
    0x2766d2d: mov    rdi,r15
    0x2766d30: call   1f52610 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::size() const@plt>
    0x2766d35: mov    r12d,eax
    0x2766d38: mov    rdi,rbx
    0x2766d3b: mov    esi,r12d
    0x2766d3e: call   1faad10 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::resize(unsigned int)@plt>
    0x2766d43: mov    rdi,rbx
    0x2766d46: call   1f61970 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::data()@plt>
    0x2766d4b: mov    rbx,rax
    0x2766d4e: test   r12d,r12d
    0x2766d51: je     2766dc8
    0x2766d53: xor    ebp,ebp
    0x2766d55: lea    r13,[rsp+0x10]
    0x2766d5a: nop    WORD PTR [rax+rax*1+0x0]
    0x2766d60: mov    rdi,r15
    0x2766d63: mov    esi,ebp
    0x2766d65: call   1eaac80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2766d6a: mov    r14,rax
    0x2766d6d: mov    esi,DWORD PTR [r14]
    0x2766d70: mov    DWORD PTR [rbx],esi
    0x2766d72: mov    eax,DWORD PTR [r14+0x4]
    0x2766d76: mov    DWORD PTR [rbx+0x4],eax
    0x2766d79: mov    eax,DWORD PTR [r14+0x8]
    0x2766d7d: mov    DWORD PTR [rbx+0x8],eax
    0x2766d80: mov    rdi,QWORD PTR [rsp+0x8]
    0x2766d85: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x2766d8a: mov    rdi,r13
    0x2766d8d: mov    rsi,rax
    0x2766d90: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x2766d95: add    rbx,0x10
    0x2766d99: mov    rdi,rbx
    0x2766d9c: mov    rsi,r13
    0x2766d9f: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2766da4: mov    rdi,r13
    0x2766da7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2766dac: add    r14,0x20
    0x2766db0: lea    rdi,[rbx+0x8]
    0x2766db4: mov    rsi,r14
    0x2766db7: call   1e4a0a0 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::operator=(eastl::vector<GameCore::BeliefTypes, eastl::allocator> const&)@plt>
    0x2766dbc: add    ebp,0x1
    0x2766dbf: add    rbx,0x28
    0x2766dc3: cmp    ebp,r12d
    0x2766dc6: jb     2766d60
    0x2766dc8: add    rsp,0x18
    0x2766dcc: pop    rbx
    0x2766dcd: pop    r12
    0x2766dcf: pop    r13
    0x2766dd1: pop    r14
    0x2766dd3: pop    r15
    0x2766dd5: pop    rbp
    0x2766dd6: ret
    0x2766dd7: mov    rbx,rax
    0x2766dda: lea    rdi,[rsp+0x10]
    0x2766ddf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2766de4: mov    rdi,rbx
    0x2766de7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2766d10";
}
// XP2 pending 0x2766e30
void GameCore::Cache::Game::Religion::Check(const GameCore::Game::Religion * pkGameReligion, const GameCore::Cache::Game::Religion::Values & kValues) {
    /* XP2 assembly
    0x2766e30: push   r14
    0x2766e32: push   rbx
    0x2766e33: sub    rsp,0x28
    0x2766e37: mov    rbx,rdi
    0x2766e3a: lea    r14,[rsp+0x8]
    0x2766e3f: mov    rdi,r14
    0x2766e42: call   1f89e20 <GameCore::Cache::Game::Religion::Values::Values()@plt>
    0x2766e47: xor    edx,edx
    0x2766e49: mov    rdi,rbx
    0x2766e4c: mov    rsi,r14
    0x2766e4f: call   1eb42e0 <GameCore::Cache::Game::Religion::Fill(GameCore::Game::Religion const*, GameCore::Cache::Game::Religion::Values&, bool)@plt>
    0x2766e54: lea    rdi,[rsp+0x8]
    0x2766e59: call   1fb5850 <GameCore::Cache::Game::Religion::Values::~Values()@plt>
    0x2766e5e: add    rsp,0x28
    0x2766e62: pop    rbx
    0x2766e63: pop    r14
    0x2766e65: ret
    0x2766e66: mov    rbx,rax
    0x2766e69: lea    rdi,[rsp+0x8]
    0x2766e6e: call   1fb5850 <GameCore::Cache::Game::Religion::Values::~Values()@plt>
    0x2766e73: mov    rdi,rbx
    0x2766e76: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2766e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Religion::Values
// XP2 pending 0x27670a0
GameCore::Cache::Game::Religion::Values::Values() {
    /* XP2 assembly
    0x27670a0: jmp    1f83000 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x27670a0";
}
// XP2 pending 0x27670b0
GameCore::Cache::Game::Religion::Values::~Values() {
    /* XP2 assembly
    0x27670b0: jmp    1e91c60 <eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x27670b0";
}
#endif // XP2 scaffold
