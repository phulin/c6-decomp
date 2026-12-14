
#if 0 // XP2 scaffold
// GameCore::Cache::Game::History::Manager
// XP2 pending 0x275dd50
GameCore::Cache::Game::History::Manager::Manager() {
    /* XP2 assembly
    0x275dd50: jmp    1e8f9a0 <GameCore::Cache::Game::History::Manager::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x275dd50";
}
// XP2 pending 0x275dd60
GameCore::Cache::Game::History::Manager::~Manager() {
    /* XP2 assembly
    0x275dd60: jmp    1f72550 <GameCore::Cache::Game::History::Manager::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x275dd60";
}
// XP2 pending 0x275dd70
void GameCore::Cache::Game::History::Manager::Initialize(const GameCore::Game::History::Manager * pkGameHistoryManager, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x275dd70: mov    rax,rdi
    0x275dd73: xor    edx,edx
    0x275dd75: mov    rdi,rsi
    0x275dd78: mov    rsi,rax
    0x275dd7b: jmp    1e06a10 <GameCore::Cache::Game::History::Manager::Fill(GameCore::Game::History::Manager const*, GameCore::Cache::Game::History::Manager::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x275dd70";
}
// XP2 pending 0x275de00
void GameCore::Cache::Game::History::Manager::Uninitialize() {
    /* XP2 assembly
    0x275de00: ret
    */
    throw "TODO: reconstruct 0x275de00";
}
// XP2 pending 0x275de10
void GameCore::Cache::Game::History::Manager::Update(const GameCore::Game::History::Manager * pkGameHistoryManager, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x275de10: push   r14
    0x275de12: push   rbx
    0x275de13: push   rax
    0x275de14: mov    rbx,rsi
    0x275de17: mov    r14,rdi
    0x275de1a: test   ecx,ecx
    0x275de1c: je     275de26
    0x275de1e: mov    rdi,rbx
    0x275de21: call   1f9cc60 <GameCore::Cache::Game::History::Manager::Check(GameCore::Game::History::Manager const*, GameCore::Cache::Game::History::Manager::Values const&)@plt>
    0x275de26: xor    edx,edx
    0x275de28: mov    rdi,rbx
    0x275de2b: mov    rsi,r14
    0x275de2e: add    rsp,0x8
    0x275de32: pop    rbx
    0x275de33: pop    r14
    0x275de35: jmp    1e06a10 <GameCore::Cache::Game::History::Manager::Fill(GameCore::Game::History::Manager const*, GameCore::Cache::Game::History::Manager::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x275de10";
}
// XP2 pending 0x275de90
void GameCore::Cache::Game::History::Manager::Update(const GameCore::Cache::Game::History::Manager::Values & kValues) {
    /* XP2 assembly
    0x275de90: jmp    1fa8630 <GameCore::Cache::Game::History::Manager::Values::operator=(GameCore::Cache::Game::History::Manager::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x275de90";
}
// XP2 pending 0x275dea0
void GameCore::Cache::Game::History::Manager::Update(const GameCore::Cache::Game::History::Manager::Moment & kValues) {
    /* XP2 assembly
    0x275dea0: cmp    DWORD PTR [rsi+0x18],0xffffffff
    0x275dea4: je     275deab
    0x275dea6: jmp    1f32be0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::push_back(GameCore::GameHistoryManager::Reflection::Moment1 const&)@plt>
    0x275deab: ret
    */
    throw "TODO: reconstruct 0x275dea0";
}
// XP2 pending 0x275deb0
GameCore::MomentTypes GameCore::Cache::Game::History::Manager::GetMomentType(int iID) const {
    /* XP2 assembly
    0x275deb0: push   rax
    0x275deb1: call   1f6f840 <GameCore::Cache::Game::History::Manager::GetMoment(int) const@plt>
    0x275deb6: test   rax,rax
    0x275deb9: je     275debf
    0x275debb: mov    eax,DWORD PTR [rax]
    0x275debd: pop    rcx
    0x275debe: ret
    0x275debf: mov    eax,0xffffffff
    0x275dec4: pop    rcx
    0x275dec5: ret
    */
    throw "TODO: reconstruct 0x275deb0";
}
// XP2 pending 0x275df60
int GameCore::Cache::Game::History::Manager::GetMomentTurn(int iID) const {
    /* XP2 assembly
    0x275df60: push   rax
    0x275df61: call   1f6f840 <GameCore::Cache::Game::History::Manager::GetMoment(int) const@plt>
    0x275df66: test   rax,rax
    0x275df69: je     275df70
    0x275df6b: mov    eax,DWORD PTR [rax+0x10]
    0x275df6e: pop    rcx
    0x275df6f: ret
    0x275df70: mov    eax,0xffffffff
    0x275df75: pop    rcx
    0x275df76: ret
    */
    throw "TODO: reconstruct 0x275df60";
}
// XP2 pending 0x275df80
GameCore::EraTypes GameCore::Cache::Game::History::Manager::GetMomentGameEra(int iID) const {
    /* XP2 assembly
    0x275df80: push   rax
    0x275df81: call   1f6f840 <GameCore::Cache::Game::History::Manager::GetMoment(int) const@plt>
    0x275df86: test   rax,rax
    0x275df89: je     275df90
    0x275df8b: mov    eax,DWORD PTR [rax+0x14]
    0x275df8e: pop    rcx
    0x275df8f: ret
    0x275df90: mov    eax,0xffffffff
    0x275df95: pop    rcx
    0x275df96: ret
    */
    throw "TODO: reconstruct 0x275df80";
}
// XP2 pending 0x275dfa0
GameCore::PlayerTypes GameCore::Cache::Game::History::Manager::GetMomentActingPlayer(int iID) const {
    /* XP2 assembly
    0x275dfa0: push   rax
    0x275dfa1: call   1f6f840 <GameCore::Cache::Game::History::Manager::GetMoment(int) const@plt>
    0x275dfa6: test   rax,rax
    0x275dfa9: je     275dfb0
    0x275dfab: mov    eax,DWORD PTR [rax+0x4]
    0x275dfae: pop    rcx
    0x275dfaf: ret
    0x275dfb0: mov    eax,0xffffffff
    0x275dfb5: pop    rcx
    0x275dfb6: ret
    */
    throw "TODO: reconstruct 0x275dfa0";
}
// XP2 pending 0x275dfc0
void GameCore::Cache::Game::History::Manager::GetMomentExtraData(int iID, eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> & vExtraData) const {
    /* XP2 assembly
    0x275dfc0: push   rbp
    0x275dfc1: push   r14
    0x275dfc3: push   rbx
    0x275dfc4: mov    r14,rdx
    0x275dfc7: mov    ebp,esi
    0x275dfc9: mov    rbx,rdi
    0x275dfcc: mov    rdi,r14
    0x275dfcf: call   1e1bb50 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::clear()@plt>
    0x275dfd4: mov    rdi,rbx
    0x275dfd7: mov    esi,ebp
    0x275dfd9: call   1f6f840 <GameCore::Cache::Game::History::Manager::GetMoment(int) const@plt>
    0x275dfde: test   rax,rax
    0x275dfe1: je     275dff2
    0x275dfe3: add    rax,0x28
    0x275dfe7: mov    rdi,r14
    0x275dfea: mov    rsi,rax
    0x275dfed: call   1f32db0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::operator=(eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> const&)@plt>
    0x275dff2: pop    rbx
    0x275dff3: pop    r14
    0x275dff5: pop    rbp
    0x275dff6: ret
    */
    throw "TODO: reconstruct 0x275dfc0";
}
// XP2 pending 0x275e000
int GameCore::Cache::Game::History::Manager::GetMomentCount() const {
    /* XP2 assembly
    0x275e000: jmp    1e35ca0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::size() const@plt>
    */
    throw "TODO: reconstruct 0x275e000";
}
// XP2 pending 0x275ded0
const GameCore::Cache::Game::History::Manager::Moment * GameCore::Cache::Game::History::Manager::GetMoment(int iID) const {
    /* XP2 assembly
    0x275ded0: push   rbp
    0x275ded1: push   r14
    0x275ded3: push   rbx
    0x275ded4: mov    r14d,esi
    0x275ded7: mov    rbx,rdi
    0x275deda: test   r14d,r14d
    0x275dedd: js     275df15
    0x275dedf: mov    rdi,rbx
    0x275dee2: call   1e35ca0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::size() const@plt>
    0x275dee7: cmp    eax,r14d
    0x275deea: jle    275df15
    0x275deec: mov    rdi,rbx
    0x275deef: mov    esi,r14d
    0x275def2: call   1ebb010 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::operator[](unsigned int) const@plt>
    0x275def7: mov    rdi,rbx
    0x275defa: mov    esi,r14d
    0x275defd: call   1ebb010 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::operator[](unsigned int) const@plt>
    0x275df02: cmp    DWORD PTR [rax+0x18],r14d
    0x275df06: jne    275df15
    0x275df08: mov    rdi,rbx
    0x275df0b: mov    esi,r14d
    0x275df0e: call   1ebb010 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::operator[](unsigned int) const@plt>
    0x275df13: jmp    275df53
    0x275df15: mov    rdi,rbx
    0x275df18: call   1ecec80 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::begin() const@plt>
    0x275df1d: mov    rbp,rax
    0x275df20: jmp    275df34
    0x275df22: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x275df30: add    rbp,0x50
    0x275df34: mov    rdi,rbx
    0x275df37: call   1f8c8d0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::end() const@plt>
    0x275df3c: cmp    rbp,rax
    0x275df3f: je     275df4e
    0x275df41: test   rbp,rbp
    0x275df44: je     275df30
    0x275df46: cmp    DWORD PTR [rbp+0x18],r14d
    0x275df4a: jne    275df30
    0x275df4c: jmp    275df50
    0x275df4e: xor    ebp,ebp
    0x275df50: mov    rax,rbp
    0x275df53: pop    rbx
    0x275df54: pop    r14
    0x275df56: pop    rbp
    0x275df57: ret
    */
    throw "TODO: reconstruct 0x275ded0";
}
// XP2 pending 0x275e1b0
const GameCore::Cache::Game::History::Manager::MomentVector * GameCore::Cache::Game::History::Manager::GetAllMoments() const {
    /* XP2 assembly
    0x275e1b0: mov    rax,rdi
    0x275e1b3: ret
    */
    throw "TODO: reconstruct 0x275e1b0";
}
// XP2 pending 0x275dd80
void GameCore::Cache::Game::History::Manager::Fill(const GameCore::Game::History::Manager * pkGameHistoryManager, GameCore::Cache::Game::History::Manager::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x275dd80: push   rbp
    0x275dd81: push   r15
    0x275dd83: push   r14
    0x275dd85: push   rbx
    0x275dd86: push   rax
    0x275dd87: mov    rbx,rsi
    0x275dd8a: mov    r14,rdi
    0x275dd8d: test   r14,r14
    0x275dd90: je     275ddf1
    0x275dd92: add    r14,0xc0
    0x275dd99: mov    rdi,r14
    0x275dd9c: call   1ea1aa0 <eastl::vector<GameCore::Game::History::Moment, eastl::allocator>::size() const@plt>
    0x275dda1: mov    r15d,eax
    0x275dda4: mov    rdi,rbx
    0x275dda7: mov    esi,r15d
    0x275ddaa: call   1f234f0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::resize(unsigned int)@plt>
    0x275ddaf: mov    rdi,rbx
    0x275ddb2: call   1e8e550 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::data()@plt>
    0x275ddb7: mov    rbx,rax
    0x275ddba: test   r15d,r15d
    0x275ddbd: je     275ddf1
    0x275ddbf: xor    ebp,ebp
    0x275ddc1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x275ddd0: mov    rdi,r14
    0x275ddd3: mov    esi,ebp
    0x275ddd5: call   1ef7730 <eastl::vector<GameCore::Game::History::Moment, eastl::allocator>::operator[](unsigned int) const@plt>
    0x275ddda: mov    rdi,rbx
    0x275dddd: mov    rsi,rax
    0x275dde0: call   1f4baf0 <GameCore::Cache::Game::History::Manager::CopyMoment(GameCore::GameHistoryManager::Reflection::Moment1&, GameCore::Game::History::Moment const&)@plt>
    0x275dde5: add    rbx,0x50
    0x275dde9: add    ebp,0x1
    0x275ddec: cmp    r15d,ebp
    0x275ddef: jne    275ddd0
    0x275ddf1: add    rsp,0x8
    0x275ddf5: pop    rbx
    0x275ddf6: pop    r14
    0x275ddf8: pop    r15
    0x275ddfa: pop    rbp
    0x275ddfb: ret
    */
    throw "TODO: reconstruct 0x275dd80";
}
// XP2 pending 0x275e150
void GameCore::Cache::Game::History::Manager::Fill(const GameCore::Game::History::Manager * pkGameHistoryManager, GameCore::Cache::Game::History::Manager::Moment & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x275e150: push   r14
    0x275e152: push   rbx
    0x275e153: push   rax
    0x275e154: mov    r14,rsi
    0x275e157: mov    rbx,rdi
    0x275e15a: mov    DWORD PTR [r14+0x18],0xffffffff
    0x275e162: test   rbx,rbx
    0x275e165: je     275e199
    0x275e167: add    rbx,0xc0
    0x275e16e: mov    rdi,rbx
    0x275e171: call   1ea1aa0 <eastl::vector<GameCore::Game::History::Moment, eastl::allocator>::size() const@plt>
    0x275e176: test   eax,eax
    0x275e178: je     275e199
    0x275e17a: add    eax,0xffffffff
    0x275e17d: mov    rdi,rbx
    0x275e180: mov    esi,eax
    0x275e182: call   1ef7730 <eastl::vector<GameCore::Game::History::Moment, eastl::allocator>::operator[](unsigned int) const@plt>
    0x275e187: mov    rdi,r14
    0x275e18a: mov    rsi,rax
    0x275e18d: add    rsp,0x8
    0x275e191: pop    rbx
    0x275e192: pop    r14
    0x275e194: jmp    1f4baf0 <GameCore::Cache::Game::History::Manager::CopyMoment(GameCore::GameHistoryManager::Reflection::Moment1&, GameCore::Game::History::Moment const&)@plt>
    0x275e199: add    rsp,0x8
    0x275e19d: pop    rbx
    0x275e19e: pop    r14
    0x275e1a0: ret
    */
    throw "TODO: reconstruct 0x275e150";
}
// XP2 pending 0x275de40
void GameCore::Cache::Game::History::Manager::Check(const GameCore::Game::History::Manager * pkGameHistoryManager, const GameCore::Cache::Game::History::Manager::Values & kValues) {
    /* XP2 assembly
    0x275de40: push   r14
    0x275de42: push   rbx
    0x275de43: sub    rsp,0x28
    0x275de47: mov    rbx,rdi
    0x275de4a: lea    r14,[rsp+0x8]
    0x275de4f: mov    rdi,r14
    0x275de52: call   1e8f9a0 <GameCore::Cache::Game::History::Manager::Values::Values()@plt>
    0x275de57: xor    edx,edx
    0x275de59: mov    rdi,rbx
    0x275de5c: mov    rsi,r14
    0x275de5f: call   1e06a10 <GameCore::Cache::Game::History::Manager::Fill(GameCore::Game::History::Manager const*, GameCore::Cache::Game::History::Manager::Values&, bool)@plt>
    0x275de64: lea    rdi,[rsp+0x8]
    0x275de69: call   1f72550 <GameCore::Cache::Game::History::Manager::Values::~Values()@plt>
    0x275de6e: add    rsp,0x28
    0x275de72: pop    rbx
    0x275de73: pop    r14
    0x275de75: ret
    0x275de76: mov    rbx,rax
    0x275de79: lea    rdi,[rsp+0x8]
    0x275de7e: call   1f72550 <GameCore::Cache::Game::History::Manager::Values::~Values()@plt>
    0x275de83: mov    rdi,rbx
    0x275de86: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x275de40";
}
// XP2 pending 0x275e0a0
void GameCore::Cache::Game::History::Manager::CopyMoment(GameCore::Cache::Game::History::Manager::Moment & kDest, const GameCore::Game::History::Moment & kSrc) {
    /* XP2 assembly
    0x275e0a0: push   r15
    0x275e0a2: push   r14
    0x275e0a4: push   rbx
    0x275e0a5: sub    rsp,0x80
    0x275e0ac: mov    r14,rsi
    0x275e0af: mov    rbx,rdi
    0x275e0b2: mov    eax,DWORD PTR [r14]
    0x275e0b5: mov    DWORD PTR [rbx],eax
    0x275e0b7: mov    eax,DWORD PTR [r14+0x4]
    0x275e0bb: mov    DWORD PTR [rbx+0x4],eax
    0x275e0be: lea    rdi,[rbx+0x8]
    0x275e0c2: lea    rsi,[r14+0x8]
    0x275e0c6: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x275e0cb: mov    eax,DWORD PTR [r14+0x10]
    0x275e0cf: mov    DWORD PTR [rbx+0x10],eax
    0x275e0d2: mov    eax,DWORD PTR [r14+0x14]
    0x275e0d6: mov    DWORD PTR [rbx+0x14],eax
    0x275e0d9: mov    eax,DWORD PTR [r14+0x18]
    0x275e0dd: mov    DWORD PTR [rbx+0x18],eax
    0x275e0e0: mov    eax,DWORD PTR [r14+0x1c]
    0x275e0e4: mov    DWORD PTR [rbx+0x1c],eax
    0x275e0e7: mov    al,BYTE PTR [r14+0x20]
    0x275e0eb: mov    BYTE PTR [rbx+0x20],al
    0x275e0ee: mov    r15,rsp
    0x275e0f1: mov    rdi,r15
    0x275e0f4: mov    rsi,r14
    0x275e0f7: call   1e457c0 <GameCore::Game::History::Moment::GenerateInstanceDescription() const@plt>
    0x275e0fc: mov    rdi,r15
    0x275e0ff: call   1e68110 <Localization::String::toUTF8()@plt>
    0x275e104: lea    rdi,[rbx+0x48]
    0x275e108: mov    rsi,rax
    0x275e10b: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x275e110: mov    rdi,rsp
    0x275e113: call   1e2f960 <Localization::String::~String()@plt>
    0x275e118: add    r14,0x28
    0x275e11c: add    rbx,0x28
    0x275e120: mov    rdi,rbx
    0x275e123: mov    rsi,r14
    0x275e126: call   1f32db0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::operator=(eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> const&)@plt>
    0x275e12b: add    rsp,0x80
    0x275e132: pop    rbx
    0x275e133: pop    r14
    0x275e135: pop    r15
    0x275e137: ret
    0x275e138: mov    rbx,rax
    0x275e13b: mov    rdi,rsp
    0x275e13e: call   1e2f960 <Localization::String::~String()@plt>
    0x275e143: mov    rdi,rbx
    0x275e146: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x275e0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::History::Manager::Values
// XP2 pending 0x275e1c0
GameCore::Cache::Game::History::Manager::Values::Values() {
    /* XP2 assembly
    0x275e1c0: jmp    1fa5c90 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x275e1c0";
}
// XP2 pending 0x275e1d0
GameCore::Cache::Game::History::Manager::Values::~Values() {
    /* XP2 assembly
    0x275e1d0: jmp    1f38050 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x275e1d0";
}
// XP2 pending 0x275e1e0
GameCore::Cache::Game::History::Manager::Values & GameCore::Cache::Game::History::Manager::Values::operator=(const GameCore::Cache::Game::History::Manager::Values &) {
    /* XP2 assembly
    0x275e1e0: push   rbx
    0x275e1e1: mov    rbx,rdi
    0x275e1e4: call   1f37a40 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::operator=(eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator> const&)@plt>
    0x275e1e9: mov    rax,rbx
    0x275e1ec: pop    rbx
    0x275e1ed: ret
    */
    throw "TODO: reconstruct 0x275e1e0";
}
// XP2 pending 0x275e010
bool GameCore::Cache::Game::History::Manager::Values::operator==(const GameCore::Cache::Game::History::Manager::Values & rhs) const {
    /* XP2 assembly
    0x275e010: push   rbp
    0x275e011: push   r15
    0x275e013: push   r14
    0x275e015: push   r12
    0x275e017: push   rbx
    0x275e018: mov    r14,rsi
    0x275e01b: mov    r12,rdi
    0x275e01e: call   1e35ca0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::size() const@plt>
    0x275e023: mov    ebp,eax
    0x275e025: mov    rdi,r14
    0x275e028: call   1e35ca0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::size() const@plt>
    0x275e02d: cmp    ebp,eax
    0x275e02f: jne    275e087
    0x275e031: mov    rdi,r12
    0x275e034: call   1e35ca0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::size() const@plt>
    0x275e039: mov    r15b,0x1
    0x275e03c: test   eax,eax
    0x275e03e: je     275e08a
    0x275e040: xor    ebp,ebp
    0x275e042: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x275e050: mov    rdi,r12
    0x275e053: mov    esi,ebp
    0x275e055: call   1ebb010 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::operator[](unsigned int) const@plt>
    0x275e05a: mov    rbx,rax
    0x275e05d: mov    rdi,r14
    0x275e060: mov    esi,ebp
    0x275e062: call   1ebb010 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::operator[](unsigned int) const@plt>
    0x275e067: mov    rdi,rbx
    0x275e06a: mov    rsi,rax
    0x275e06d: call   1f9fda0 <GameCore::GameHistoryManager::Reflection::Moment1::operator!=(GameCore::GameHistoryManager::Reflection::Moment1 const&) const@plt>
    0x275e072: test   al,al
    0x275e074: jne    275e087
    0x275e076: add    ebp,0x1
    0x275e079: mov    rdi,r12
    0x275e07c: call   1e35ca0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::size() const@plt>
    0x275e081: cmp    ebp,eax
    0x275e083: jb     275e050
    0x275e085: jmp    275e08a
    0x275e087: xor    r15d,r15d
    0x275e08a: mov    eax,r15d
    0x275e08d: pop    rbx
    0x275e08e: pop    r12
    0x275e090: pop    r14
    0x275e092: pop    r15
    0x275e094: pop    rbp
    0x275e095: ret
    */
    throw "TODO: reconstruct 0x275e010";
}
#endif // XP2 scaffold
