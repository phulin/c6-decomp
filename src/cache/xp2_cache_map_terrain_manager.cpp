
#if 0 // XP2 scaffold
// GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler
// XP2 pending 0x2817210
GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::CoastalLowlandDataHandler(GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::ParentType * pkParent) {
    /* XP2 assembly
    0x2817210: jmp    1f73520 <GameCore::Map::Terrain::CoastalLowlandDataModel::CoastalLowlandDataModel(GameCore::Map::IInstance*)@plt>
    */
    throw "TODO: reconstruct 0x2817210";
}
// XP2 pending 0x2817220
void GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::Update(const GameCore::Map::Terrain::CoastalLowlandDataModel & kSource) {
    /* XP2 assembly
    0x2817220: add    rdi,0x28
    0x2817224: add    rsi,0x38
    0x2817228: jmp    1e80080 <void CopyAssignment<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel> >(FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>&, eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2817220";
}
// XP2 pending 0x2817230
void GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::Update(const GameCore::Cache::Map::Terrain::CoastalLowland & kSource) {
    /* XP2 assembly
    0x2817230: push   r15
    0x2817232: push   r14
    0x2817234: push   rbx
    0x2817235: mov    r14,rsi
    0x2817238: add    rdi,0x28
    0x281723c: call   1f21560 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>::edit()@plt>
    0x2817241: mov    r15,rax
    0x2817244: mov    rdi,r15
    0x2817247: call   1f55b50 <eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>::begin()@plt>
    0x281724c: mov    rbx,rax
    0x281724f: mov    rdi,r15
    0x2817252: call   1f77c20 <eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>::end()@plt>
    0x2817257: cmp    rbx,rax
    0x281725a: je     2817280
    0x281725c: mov    ecx,DWORD PTR [r14+0x4]
    0x2817260: cmp    DWORD PTR [rbx+0x4],ecx
    0x2817263: je     2817270
    0x2817265: add    rbx,0x20
    0x2817269: cmp    rax,rbx
    0x281726c: jne    2817260
    0x281726e: jmp    2817280
    0x2817270: movups xmm0,XMMWORD PTR [r14]
    0x2817274: movups xmm1,XMMWORD PTR [r14+0x10]
    0x2817279: movups XMMWORD PTR [rbx+0x10],xmm1
    0x281727d: movups XMMWORD PTR [rbx],xmm0
    0x2817280: pop    rbx
    0x2817281: pop    r14
    0x2817283: pop    r15
    0x2817285: ret
    */
    throw "TODO: reconstruct 0x2817230";
}
// XP2 pending 0x2817290
void GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::Add(const GameCore::Cache::Map::Terrain::CoastalLowland & kSource) {
    /* XP2 assembly
    0x2817290: push   rbx
    0x2817291: mov    rbx,rsi
    0x2817294: add    rdi,0x28
    0x2817298: call   1f21560 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>::edit()@plt>
    0x281729d: mov    rdi,rax
    0x28172a0: mov    rsi,rbx
    0x28172a3: pop    rbx
    0x28172a4: jmp    1e524b0 <eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>::push_back(GameCore::Map::Terrain::CoastalLowland const&)@plt>
    */
    throw "TODO: reconstruct 0x2817290";
}
// XP2 pending 0x28172b0
void GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::Remove(int iPlotIndex) {
    /* XP2 assembly
    0x28172b0: push   rbp
    0x28172b1: push   r14
    0x28172b3: push   rbx
    0x28172b4: mov    r14d,esi
    0x28172b7: add    rdi,0x28
    0x28172bb: call   1f21560 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>::edit()@plt>
    0x28172c0: mov    rbx,rax
    0x28172c3: mov    rdi,rbx
    0x28172c6: call   1f55b50 <eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>::begin()@plt>
    0x28172cb: mov    rbp,rax
    0x28172ce: jmp    28172d4
    0x28172d0: add    rbp,0x20
    0x28172d4: mov    rdi,rbx
    0x28172d7: call   1f77c20 <eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>::end()@plt>
    0x28172dc: cmp    rbp,rax
    0x28172df: je     28172f6
    0x28172e1: cmp    DWORD PTR [rbp+0x4],r14d
    0x28172e5: jne    28172d0
    0x28172e7: mov    rdi,rbx
    0x28172ea: mov    rsi,rbp
    0x28172ed: pop    rbx
    0x28172ee: pop    r14
    0x28172f0: pop    rbp
    0x28172f1: jmp    1f39330 <eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>::erase(GameCore::Map::Terrain::CoastalLowland*)@plt>
    0x28172f6: pop    rbx
    0x28172f7: pop    r14
    0x28172f9: pop    rbp
    0x28172fa: ret
    */
    throw "TODO: reconstruct 0x28172b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Terrain::Manager
// XP2 pending 0x28178b0
GameCore::Cache::Map::Terrain::Manager::~Manager() {
    /* XP2 assembly
    0x28178b0: push   rbx
    0x28178b1: mov    rbx,rdi
    0x28178b4: mov    rax,QWORD PTR [rip+0x1300805]        # 3b180c0 <vtable for GameCore::Cache::Map::Terrain::Manager+0x5ebf0>
    0x28178bb: add    rax,0x10
    0x28178bf: mov    QWORD PTR [rbx],rax
    0x28178c2: lea    rdi,[rbx+0x18]
    0x28178c6: call   1ecc910 <GameCore::Map::Terrain::CoastalLowlandDataModel::~CoastalLowlandDataModel()@plt>
    0x28178cb: mov    rdi,rbx
    0x28178ce: pop    rbx
    0x28178cf: jmp    1ed5570 <GameCore::Map::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x28178b0";
}
// XP2 pending 0x28178e0
GameCore::Cache::Map::Terrain::Manager::~Manager() {
    /* XP2 assembly
    0x28178e0: push   rbx
    0x28178e1: mov    rbx,rdi
    0x28178e4: call   1e3cc00 <GameCore::Cache::Map::Terrain::Manager::~Manager()@plt>
    0x28178e9: mov    rdi,rbx
    0x28178ec: pop    rbx
    0x28178ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x28178e0";
}
// XP2 pending 0x2817300
const GameCore::Cache::Map::Terrain::Manager & GameCore::Cache::Map::Terrain::Manager::Get() {
    /* XP2 assembly
    0x2817300: push   rax
    0x2817301: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x2817306: lea    rdi,[rax+0x8]
    0x281730a: mov    rax,QWORD PTR [rip+0x12f225f]        # 3b09570 <GameCore::Cache::Map::Terrain::Manager::ms_uiComponentIndex-0xf6814>
    0x2817311: mov    esi,DWORD PTR [rax]
    0x2817313: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2817318: pop    rcx
    0x2817319: ret
    */
    throw "TODO: reconstruct 0x2817300";
}
// XP2 pending 0x2817320
const GameCore::Cache::Map::Terrain::Manager & GameCore::Cache::Map::Terrain::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2817320: push   rax
    0x2817321: add    rdi,0x8
    0x2817325: mov    rax,QWORD PTR [rip+0x12f2244]        # 3b09570 <GameCore::Cache::Map::Terrain::Manager::ms_uiComponentIndex-0xf6814>
    0x281732c: mov    esi,DWORD PTR [rax]
    0x281732e: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2817333: pop    rcx
    0x2817334: ret
    */
    throw "TODO: reconstruct 0x2817320";
}
// XP2 pending 0x2817340
const GameCore::Cache::Map::Terrain::Manager & GameCore::Cache::Map::Terrain::Manager::Get(const GameCore::Map::IInstance & kParent) {
    /* XP2 assembly
    0x2817340: push   rax
    0x2817341: add    rdi,0x8
    0x2817345: mov    rax,QWORD PTR [rip+0x12f2224]        # 3b09570 <GameCore::Cache::Map::Terrain::Manager::ms_uiComponentIndex-0xf6814>
    0x281734c: mov    esi,DWORD PTR [rax]
    0x281734e: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2817353: pop    rcx
    0x2817354: ret
    */
    throw "TODO: reconstruct 0x2817340";
}
// XP2 pending 0x2817360
GameCore::Cache::Map::Terrain::Manager & GameCore::Cache::Map::Terrain::Manager::Edit() {
    /* XP2 assembly
    0x2817360: push   rax
    0x2817361: call   1e2abf0 <GameCore::Cache::Map::EditInstance()@plt>
    0x2817366: lea    rdi,[rax+0x8]
    0x281736a: mov    rax,QWORD PTR [rip+0x12f21ff]        # 3b09570 <GameCore::Cache::Map::Terrain::Manager::ms_uiComponentIndex-0xf6814>
    0x2817371: mov    esi,DWORD PTR [rax]
    0x2817373: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2817378: pop    rcx
    0x2817379: ret
    */
    throw "TODO: reconstruct 0x2817360";
}
// XP2 pending 0x2817380
GameCore::Cache::Map::Terrain::Manager & GameCore::Cache::Map::Terrain::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2817380: push   rax
    0x2817381: add    rdi,0x8
    0x2817385: mov    rax,QWORD PTR [rip+0x12f21e4]        # 3b09570 <GameCore::Cache::Map::Terrain::Manager::ms_uiComponentIndex-0xf6814>
    0x281738c: mov    esi,DWORD PTR [rax]
    0x281738e: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2817393: pop    rcx
    0x2817394: ret
    */
    throw "TODO: reconstruct 0x2817380";
}
// XP2 pending 0x28173a0
GameCore::Cache::Map::Terrain::Manager & GameCore::Cache::Map::Terrain::Manager::Edit(GameCore::Map::IInstance & kParent) {
    /* XP2 assembly
    0x28173a0: push   rax
    0x28173a1: add    rdi,0x8
    0x28173a5: mov    rax,QWORD PTR [rip+0x12f21c4]        # 3b09570 <GameCore::Cache::Map::Terrain::Manager::ms_uiComponentIndex-0xf6814>
    0x28173ac: mov    esi,DWORD PTR [rax]
    0x28173ae: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x28173b3: pop    rcx
    0x28173b4: ret
    */
    throw "TODO: reconstruct 0x28173a0";
}
// XP2 pending 0x28173c0
void GameCore::Cache::Map::Terrain::Manager::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x28173c0: push   r15
    0x28173c2: push   r14
    0x28173c4: push   r12
    0x28173c6: push   rbx
    0x28173c7: sub    rsp,0x38
    0x28173cb: mov    rbx,rsi
    0x28173ce: mov    r14,rdi
    0x28173d1: call   1e2abf0 <GameCore::Cache::Map::EditInstance()@plt>
    0x28173d6: mov    r15,rax
    0x28173d9: mov    r12,rsp
    0x28173dc: mov    rdi,r12
    0x28173df: mov    rsi,rbx
    0x28173e2: call   1ef9d80 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function(std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)> const&)@plt>
    0x28173e7: mov    rdi,r15
    0x28173ea: mov    rsi,r14
    0x28173ed: mov    rdx,r12
    0x28173f0: call   1f8a6f0 <GameCore::Map::IInstance::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x28173f5: mov    rcx,QWORD PTR [rip+0x12f2174]        # 3b09570 <GameCore::Cache::Map::Terrain::Manager::ms_uiComponentIndex-0xf6814>
    0x28173fc: mov    DWORD PTR [rcx],eax
    0x28173fe: mov    rdi,rsp
    0x2817401: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2817406: add    rsp,0x38
    0x281740a: pop    rbx
    0x281740b: pop    r12
    0x281740d: pop    r14
    0x281740f: pop    r15
    0x2817411: ret
    0x2817412: mov    rbx,rax
    0x2817415: mov    rdi,rsp
    0x2817418: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x281741d: mov    rdi,rbx
    0x2817420: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28173c0";
}
// XP2 pending 0x2817430
GameCore::Cache::Map::Terrain::Manager * GameCore::Cache::Map::Terrain::Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2817430: push   rbp
    0x2817431: push   r14
    0x2817433: push   rbx
    0x2817434: mov    rbp,rdi
    0x2817437: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281743c: mov    r14d,eax
    0x281743f: lea    rdx,[rip+0x7001ad]        # 2f175f3 <typeinfo name for GameCore::Cache::Map::Terrain::EventStream::Manager+0x33>
    0x2817446: mov    edi,0x70
    0x281744b: mov    ecx,0x51
    0x2817450: mov    r8d,0x33
    0x2817456: xor    r9d,r9d
    0x2817459: mov    esi,r14d
    0x281745c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2817461: mov    rbx,rax
    0x2817464: mov    rdi,rbx
    0x2817467: mov    rsi,rbp
    0x281746a: call   1f27150 <GameCore::Cache::Map::Terrain::Manager::Manager(GameCore::Map::IInstance*)@plt>
    0x281746f: mov    rax,rbx
    0x2817472: pop    rbx
    0x2817473: pop    r14
    0x2817475: pop    rbp
    0x2817476: ret
    0x2817477: mov    rbp,rax
    0x281747a: lea    rdx,[rip+0x700172]        # 2f175f3 <typeinfo name for GameCore::Cache::Map::Terrain::EventStream::Manager+0x33>
    0x2817481: mov    ecx,0x51
    0x2817486: mov    r8d,0x33
    0x281748c: xor    r9d,r9d
    0x281748f: mov    rdi,rbx
    0x2817492: mov    esi,r14d
    0x2817495: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x281749a: mov    rdi,rbp
    0x281749d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2817430";
}
// XP2 pending 0x28174b0
GameCore::Cache::Map::Terrain::Manager::Manager(GameCore::Cache::Map::Terrain::Manager::ParentType * pkParent) {
    /* XP2 assembly
    0x28174b0: push   r14
    0x28174b2: push   rbx
    0x28174b3: push   rax
    0x28174b4: mov    r14,rsi
    0x28174b7: mov    rbx,rdi
    0x28174ba: call   1efc2d0 <GameCore::Cache::Map::Component::IInstance::IInstance(GameCore::Map::IInstance*)@plt>
    0x28174bf: mov    rax,QWORD PTR [rip+0x1300bfa]        # 3b180c0 <vtable for GameCore::Cache::Map::Terrain::Manager+0x5ebf0>
    0x28174c6: add    rax,0x10
    0x28174ca: mov    QWORD PTR [rbx],rax
    0x28174cd: lea    rdi,[rbx+0x18]
    0x28174d1: mov    rsi,r14
    0x28174d4: call   1ebdaa0 <GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::CoastalLowlandDataHandler(GameCore::Map::IInstance*)@plt>
    0x28174d9: add    rsp,0x8
    0x28174dd: pop    rbx
    0x28174de: pop    r14
    0x28174e0: ret
    0x28174e1: mov    r14,rax
    0x28174e4: mov    rdi,rbx
    0x28174e7: call   1ed5570 <GameCore::Map::Component::IInstance::~IInstance()@plt>
    0x28174ec: mov    rdi,r14
    0x28174ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28174b0";
}
// XP2 pending 0x2817500
void GameCore::Cache::Map::Terrain::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2817500: mov    QWORD PTR [rdi+0x8],rsi
    0x2817504: mov    rax,QWORD PTR [rdi]
    0x2817507: mov    rax,QWORD PTR [rax+0x58]
    0x281750b: mov    esi,0x1
    0x2817510: jmp    rax
    */
    throw "TODO: reconstruct 0x2817500";
}
// XP2 pending 0x2817520
void GameCore::Cache::Map::Terrain::Manager::Uninitialize() {
    /* XP2 assembly
    0x2817520: ret
    */
    throw "TODO: reconstruct 0x2817520";
}
// XP2 pending 0x2817530
void GameCore::Cache::Map::Terrain::Manager::Reset() {
    /* XP2 assembly
    0x2817530: ret
    */
    throw "TODO: reconstruct 0x2817530";
}
// XP2 pending 0x2817540
void GameCore::Cache::Map::Terrain::Manager::InitializeCache(bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2817540: mov    rax,QWORD PTR [rdi]
    0x2817543: mov    rax,QWORD PTR [rax+0x60]
    0x2817547: xor    edx,edx
    0x2817549: jmp    rax
    */
    throw "TODO: reconstruct 0x2817540";
}
// XP2 pending 0x2817550
void GameCore::Cache::Map::Terrain::Manager::UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2817550: lea    rsi,[rdi+0x18]
    0x2817554: jmp    1f88bd0 <GameCore::Cache::Map::Terrain::Manager::FillCacheFromSource(GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler*) const@plt>
    */
    throw "TODO: reconstruct 0x2817550";
}
// XP2 pending 0x2817880
const GameCore::Cache::Map::Terrain::CoastalLowlandDataModel & GameCore::Cache::Map::Terrain::Manager::GetCoastalLowlands() const {
    /* XP2 assembly
    0x2817880: lea    rax,[rdi+0x18]
    0x2817884: ret
    */
    throw "TODO: reconstruct 0x2817880";
}
// XP2 pending 0x2815d50
GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler & GameCore::Cache::Map::Terrain::Manager::EditCoastalLowlands() {
    /* XP2 assembly
    0x2815d50: lea    rax,[rdi+0x18]
    0x2815d54: ret
    */
    throw "TODO: reconstruct 0x2815d50";
}
// XP2 pending 0x2c8bff0
bool GameCore::Cache::Map::Terrain::Manager::IsFlooded(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8bff0: push   rbx
    0x2c8bff1: mov    ebx,esi
    0x2c8bff3: call   1f21b60 <GameCore::Cache::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2c8bff8: mov    rdi,rax
    0x2c8bffb: mov    esi,ebx
    0x2c8bffd: pop    rbx
    0x2c8bffe: jmp    1e24bf0 <GameCore::Map::Terrain::CoastalLowlandDataModel::IsFlooded(int) const@plt>
    */
    throw "TODO: reconstruct 0x2c8bff0";
}
// XP2 pending 0x2c8c010
bool GameCore::Cache::Map::Terrain::Manager::IsSubmerged(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8c010: push   rbx
    0x2c8c011: mov    ebx,esi
    0x2c8c013: call   1f21b60 <GameCore::Cache::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2c8c018: mov    rdi,rax
    0x2c8c01b: mov    esi,ebx
    0x2c8c01d: pop    rbx
    0x2c8c01e: jmp    1ed8380 <GameCore::Map::Terrain::CoastalLowlandDataModel::IsSubmerged(int) const@plt>
    */
    throw "TODO: reconstruct 0x2c8c010";
}
// XP2 pending 0x2817590
bool GameCore::Cache::Map::Terrain::Manager::FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const {
    /* XP2 assembly
    0x2817590: push   rbp
    0x2817591: push   rbx
    0x2817592: push   rax
    0x2817593: mov    rbx,rdx
    0x2817596: mov    ebp,esi
    0x2817598: test   rbx,rbx
    0x281759b: je     28175c3
    0x281759d: call   1f21b60 <GameCore::Cache::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x28175a2: mov    rdi,rax
    0x28175a5: mov    esi,ebp
    0x28175a7: call   1eb3c00 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetCoastalLowLand(int) const@plt>
    0x28175ac: test   rax,rax
    0x28175af: je     28175c3
    0x28175b1: movups xmm0,XMMWORD PTR [rax]
    0x28175b4: movups xmm1,XMMWORD PTR [rax+0x10]
    0x28175b8: movups XMMWORD PTR [rbx+0x10],xmm1
    0x28175bc: movups XMMWORD PTR [rbx],xmm0
    0x28175bf: mov    al,0x1
    0x28175c1: jmp    28175c5
    0x28175c3: xor    eax,eax
    0x28175c5: add    rsp,0x8
    0x28175c9: pop    rbx
    0x28175ca: pop    rbp
    0x28175cb: ret
    */
    throw "TODO: reconstruct 0x2817590";
}
// XP2 pending 0x28175d0
bool GameCore::Cache::Map::Terrain::Manager::FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLandProtection1 * pOut) const {
    /* XP2 assembly
    0x28175d0: push   rbp
    0x28175d1: push   r15
    0x28175d3: push   r14
    0x28175d5: push   r13
    0x28175d7: push   r12
    0x28175d9: push   rbx
    0x28175da: sub    rsp,0x28
    0x28175de: mov    rbx,rdx
    0x28175e1: mov    ebp,esi
    0x28175e3: mov    r12,rdi
    0x28175e6: test   rbx,rbx
    0x28175e9: je     281771d
    0x28175ef: mov    rdi,r12
    0x28175f2: call   1f21b60 <GameCore::Cache::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x28175f7: mov    rdi,rax
    0x28175fa: mov    esi,ebp
    0x28175fc: call   1eb3c00 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetCoastalLowLand(int) const@plt>
    0x2817601: mov    r14,rax
    0x2817604: test   r14,r14
    0x2817607: je     281771d
    0x281760d: mov    DWORD PTR [rbx+0x8],0x0
    0x2817614: lea    rdi,[rbx+0xc]
    0x2817618: call   1fabc70 <GameCore::HashID::SetInvalid()@plt>
    0x281761d: mov    DWORD PTR [rbx+0x10],0x0
    0x2817624: lea    r15,[rbx+0x14]
    0x2817628: mov    rdi,r15
    0x281762b: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x2817630: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x2817635: mov    rcx,QWORD PTR [rax]
    0x2817638: mov    rdi,rax
    0x281763b: mov    esi,ebp
    0x281763d: call   QWORD PTR [rcx+0x48]
    0x2817640: mov    rbp,rax
    0x2817643: test   rbp,rbp
    0x2817646: je     281774c
    0x281764c: mov    rax,QWORD PTR [rbp+0x0]
    0x2817650: mov    rdi,rbp
    0x2817653: call   QWORD PTR [rax+0x38]
    0x2817656: lea    r13,[rsp+0x20]
    0x281765b: mov    rdi,r13
    0x281765e: mov    rsi,rax
    0x2817661: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2817666: mov    rdi,r13
    0x2817669: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x281766e: test   al,al
    0x2817670: je     281774c
    0x2817676: lea    rdi,[rsp+0x20]
    0x281767b: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2817680: mov    r13,rax
    0x2817683: test   r13,r13
    0x2817686: je     281774c
    0x281768c: mov    rdi,r12
    0x281768f: call   1f21b60 <GameCore::Cache::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2817694: mov    r12,rax
    0x2817697: lea    rdi,[rsp+0x10]
    0x281769c: mov    rsi,rbp
    0x281769f: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28176a4: lea    rsi,[rsp+0x20]
    0x28176a9: lea    rcx,[rsp+0xc]
    0x28176ae: lea    r8,[rsp+0x1c]
    0x28176b3: mov    rdi,r12
    0x28176b6: lea    rdx,[rsp+0x10]
    0x28176bb: call   1e8fcf0 <GameCore::Map::Terrain::CoastalLowlandDataModel::HasFloodProtectionAt(GameCore::Player::CityID const&, GameCore::PlotCoord const&, GameCore::BuildingTypes*, int*) const@plt>
    0x28176c0: test   al,al
    0x28176c2: je     281774c
    0x28176c8: mov    DWORD PTR [rbx+0x8],0xd8a30267
    0x28176cf: mov    esi,DWORD PTR [rsp+0xc]
    0x28176d3: lea    rdi,[rsp+0x10]
    0x28176d8: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x28176dd: mov    eax,DWORD PTR [rsp+0x10]
    0x28176e1: mov    DWORD PTR [rbx+0xc],eax
    0x28176e4: mov    eax,DWORD PTR [rsp+0x1c]
    0x28176e8: mov    DWORD PTR [rbx+0x10],eax
    0x28176eb: lea    rsi,[rsp+0x20]
    0x28176f0: mov    rdi,rbx
    0x28176f3: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x28176f8: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x28176fd: mov    rbp,rax
    0x2817700: cmp    DWORD PTR [rsp+0x1c],0x64
    0x2817705: jne    2817721
    0x2817707: mov    rdi,r13
    0x281770a: call   1f15690 <GameCore::Cache::City::Instance::GetBuildings() const@plt>
    0x281770f: mov    esi,DWORD PTR [rsp+0xc]
    0x2817713: mov    rdi,rax
    0x2817716: call   1e10230 <GameCore::Cache::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const@plt>
    0x281771b: jmp    2817735
    0x281771d: xor    eax,eax
    0x281771f: jmp    281775c
    0x2817721: mov    rdi,r13
    0x2817724: call   1e4cbd0 <GameCore::Cache::City::Instance::GetBuildQueue() const@plt>
    0x2817729: mov    esi,DWORD PTR [rsp+0xc]
    0x281772d: mov    rdi,rax
    0x2817730: call   1e26d50 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::BuildingTypes) const@plt>
    0x2817735: lea    rdi,[rsp+0x10]
    0x281773a: mov    rsi,rbp
    0x281773d: mov    edx,eax
    0x281773f: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x2817744: mov    rax,QWORD PTR [rsp+0x10]
    0x2817749: mov    QWORD PTR [r15],rax
    0x281774c: mov    al,0x1
    0x281774e: cmp    BYTE PTR [r14+0x1c],0x0
    0x2817753: je     281775c
    0x2817755: mov    DWORD PTR [rbx+0x10],0x64
    0x281775c: add    rsp,0x28
    0x2817760: pop    rbx
    0x2817761: pop    r12
    0x2817763: pop    r13
    0x2817765: pop    r14
    0x2817767: pop    r15
    0x2817769: pop    rbp
    0x281776a: ret
    */
    throw "TODO: reconstruct 0x28175d0";
}
// XP2 pending 0x2817560
void GameCore::Cache::Map::Terrain::Manager::FillCacheFromSource(GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler * pkBuffer) const {
    /* XP2 assembly
    0x2817560: push   rbx
    0x2817561: mov    rbx,rsi
    0x2817564: test   rbx,rbx
    0x2817567: je     2817582
    0x2817569: call   1f8bbc0 <GameCore::Map::Terrain::Manager::Get()@plt>
    0x281756e: mov    rdi,rax
    0x2817571: call   1ec9c80 <GameCore::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2817576: mov    rdi,rbx
    0x2817579: mov    rsi,rax
    0x281757c: pop    rbx
    0x281757d: jmp    1e07190 <GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::Update(GameCore::Map::Terrain::CoastalLowlandDataModel const&)@plt>
    0x2817582: pop    rbx
    0x2817583: ret
    */
    throw "TODO: reconstruct 0x2817560";
}
// XP2 pending 0x2817770
bool GameCore::Cache::Map::Terrain::Manager::FillCacheFromSource(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const {
    /* XP2 assembly
    0x2817770: push   rbp
    0x2817771: push   rbx
    0x2817772: push   rax
    0x2817773: mov    rbx,rdx
    0x2817776: mov    ebp,esi
    0x2817778: test   rbx,rbx
    0x281777b: je     28177ab
    0x281777d: call   1f8bbc0 <GameCore::Map::Terrain::Manager::Get()@plt>
    0x2817782: mov    rdi,rax
    0x2817785: call   1ec9c80 <GameCore::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x281778a: mov    rdi,rax
    0x281778d: mov    esi,ebp
    0x281778f: call   1eb3c00 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetCoastalLowLand(int) const@plt>
    0x2817794: test   rax,rax
    0x2817797: je     28177ab
    0x2817799: movups xmm0,XMMWORD PTR [rax]
    0x281779c: movups xmm1,XMMWORD PTR [rax+0x10]
    0x28177a0: movups XMMWORD PTR [rbx+0x10],xmm1
    0x28177a4: movups XMMWORD PTR [rbx],xmm0
    0x28177a7: mov    al,0x1
    0x28177a9: jmp    28177ad
    0x28177ab: xor    eax,eax
    0x28177ad: add    rsp,0x8
    0x28177b1: pop    rbx
    0x28177b2: pop    rbp
    0x28177b3: ret
    */
    throw "TODO: reconstruct 0x2817770";
}
#endif // XP2 scaffold
