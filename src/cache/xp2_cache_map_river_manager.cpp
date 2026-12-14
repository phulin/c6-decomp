
#if 0 // XP2 scaffold
// GameCore::Cache::Map::River::Manager
// XP2 pending 0x2815710
GameCore::Cache::Map::River::Manager::~Manager() {
    /* XP2 assembly
    0x2815710: push   rbx
    0x2815711: mov    rbx,rdi
    0x2815714: lea    rdi,[rbx+0x18]
    0x2815718: call   1f46860 <GameCore::Map::River::IRiverDataModel::~IRiverDataModel()@plt>
    0x281571d: mov    rdi,rbx
    0x2815720: pop    rbx
    0x2815721: jmp    1ed5570 <GameCore::Map::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2815710";
}
// XP2 pending 0x2815730
GameCore::Cache::Map::River::Manager::~Manager() {
    /* XP2 assembly
    0x2815730: push   rbx
    0x2815731: mov    rbx,rdi
    0x2815734: call   1fac460 <GameCore::Cache::Map::River::Manager::~Manager()@plt>
    0x2815739: mov    rdi,rbx
    0x281573c: pop    rbx
    0x281573d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2815730";
}
// XP2 pending 0x28150f0
const GameCore::Cache::Map::River::Manager & GameCore::Cache::Map::River::Manager::Get() {
    /* XP2 assembly
    0x28150f0: push   rax
    0x28150f1: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x28150f6: lea    rdi,[rax+0x8]
    0x28150fa: mov    rax,QWORD PTR [rip+0x12f47b7]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x2815101: mov    esi,DWORD PTR [rax]
    0x2815103: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2815108: pop    rcx
    0x2815109: ret
    */
    throw "TODO: reconstruct 0x28150f0";
}
// XP2 pending 0x2815110
const GameCore::Cache::Map::River::Manager & GameCore::Cache::Map::River::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2815110: push   rax
    0x2815111: add    rdi,0x8
    0x2815115: mov    rax,QWORD PTR [rip+0x12f479c]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x281511c: mov    esi,DWORD PTR [rax]
    0x281511e: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2815123: pop    rcx
    0x2815124: ret
    */
    throw "TODO: reconstruct 0x2815110";
}
// XP2 pending 0x2815130
const GameCore::Cache::Map::River::Manager & GameCore::Cache::Map::River::Manager::Get(const GameCore::Map::IInstance & kParent) {
    /* XP2 assembly
    0x2815130: push   rax
    0x2815131: add    rdi,0x8
    0x2815135: mov    rax,QWORD PTR [rip+0x12f477c]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x281513c: mov    esi,DWORD PTR [rax]
    0x281513e: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2815143: pop    rcx
    0x2815144: ret
    */
    throw "TODO: reconstruct 0x2815130";
}
// XP2 pending 0x2815150
GameCore::Cache::Map::River::Manager & GameCore::Cache::Map::River::Manager::Edit() {
    /* XP2 assembly
    0x2815150: push   rax
    0x2815151: call   1e2abf0 <GameCore::Cache::Map::EditInstance()@plt>
    0x2815156: lea    rdi,[rax+0x8]
    0x281515a: mov    rax,QWORD PTR [rip+0x12f4757]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x2815161: mov    esi,DWORD PTR [rax]
    0x2815163: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2815168: pop    rcx
    0x2815169: ret
    */
    throw "TODO: reconstruct 0x2815150";
}
// XP2 pending 0x2815170
GameCore::Cache::Map::River::Manager & GameCore::Cache::Map::River::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2815170: push   rax
    0x2815171: add    rdi,0x8
    0x2815175: mov    rax,QWORD PTR [rip+0x12f473c]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x281517c: mov    esi,DWORD PTR [rax]
    0x281517e: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2815183: pop    rcx
    0x2815184: ret
    */
    throw "TODO: reconstruct 0x2815170";
}
// XP2 pending 0x2815190
GameCore::Cache::Map::River::Manager & GameCore::Cache::Map::River::Manager::Edit(GameCore::Map::IInstance & kParent) {
    /* XP2 assembly
    0x2815190: push   rax
    0x2815191: add    rdi,0x8
    0x2815195: mov    rax,QWORD PTR [rip+0x12f471c]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x281519c: mov    esi,DWORD PTR [rax]
    0x281519e: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x28151a3: pop    rcx
    0x28151a4: ret
    */
    throw "TODO: reconstruct 0x2815190";
}
// XP2 pending 0x28151b0
void GameCore::Cache::Map::River::Manager::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x28151b0: push   r15
    0x28151b2: push   r14
    0x28151b4: push   r12
    0x28151b6: push   rbx
    0x28151b7: sub    rsp,0x38
    0x28151bb: mov    rbx,rsi
    0x28151be: mov    r14,rdi
    0x28151c1: call   1e2abf0 <GameCore::Cache::Map::EditInstance()@plt>
    0x28151c6: mov    r15,rax
    0x28151c9: mov    r12,rsp
    0x28151cc: mov    rdi,r12
    0x28151cf: mov    rsi,rbx
    0x28151d2: call   1ef9d80 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function(std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)> const&)@plt>
    0x28151d7: mov    rdi,r15
    0x28151da: mov    rsi,r14
    0x28151dd: mov    rdx,r12
    0x28151e0: call   1f8a6f0 <GameCore::Map::IInstance::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x28151e5: mov    rcx,QWORD PTR [rip+0x12f46cc]        # 3b098b8 <GameCore::Cache::Map::River::Manager::ms_uiComponentIndex-0xf64c8>
    0x28151ec: mov    DWORD PTR [rcx],eax
    0x28151ee: mov    rdi,rsp
    0x28151f1: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x28151f6: add    rsp,0x38
    0x28151fa: pop    rbx
    0x28151fb: pop    r12
    0x28151fd: pop    r14
    0x28151ff: pop    r15
    0x2815201: ret
    0x2815202: mov    rbx,rax
    0x2815205: mov    rdi,rsp
    0x2815208: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x281520d: mov    rdi,rbx
    0x2815210: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28151b0";
}
// XP2 pending 0x2815220
GameCore::Cache::Map::River::Manager * GameCore::Cache::Map::River::Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2815220: push   rbp
    0x2815221: push   r14
    0x2815223: push   rbx
    0x2815224: mov    rbp,rdi
    0x2815227: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281522c: mov    r14d,eax
    0x281522f: lea    rdx,[rip+0x70222b]        # 2f17461 <typeinfo name for GameCore::Map::Feature::IManager+0x21>
    0x2815236: mov    edi,0x20
    0x281523b: mov    ecx,0x15
    0x2815240: mov    r8d,0x33
    0x2815246: xor    r9d,r9d
    0x2815249: mov    esi,r14d
    0x281524c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2815251: mov    rbx,rax
    0x2815254: mov    rdi,rbx
    0x2815257: mov    rsi,rbp
    0x281525a: call   1e80cf0 <GameCore::Cache::Map::River::Manager::Manager(GameCore::Map::IInstance*)@plt>
    0x281525f: mov    rax,rbx
    0x2815262: pop    rbx
    0x2815263: pop    r14
    0x2815265: pop    rbp
    0x2815266: ret
    0x2815267: mov    rbp,rax
    0x281526a: lea    rdx,[rip+0x7021f0]        # 2f17461 <typeinfo name for GameCore::Map::Feature::IManager+0x21>
    0x2815271: mov    ecx,0x15
    0x2815276: mov    r8d,0x33
    0x281527c: xor    r9d,r9d
    0x281527f: mov    rdi,rbx
    0x2815282: mov    esi,r14d
    0x2815285: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x281528a: mov    rdi,rbp
    0x281528d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2815220";
}
// XP2 pending 0x28152a0
GameCore::Cache::Map::River::Manager::Manager(GameCore::Cache::Map::River::Manager::ParentType * pkParent) {
    /* XP2 assembly
    0x28152a0: push   rbx
    0x28152a1: mov    rbx,rdi
    0x28152a4: call   1efc2d0 <GameCore::Cache::Map::Component::IInstance::IInstance(GameCore::Map::IInstance*)@plt>
    0x28152a9: mov    rax,QWORD PTR [rip+0x12f30f8]        # 3b083a8 <vtable for GameCore::Cache::Map::River::Manager+0x4f1a8>
    0x28152b0: add    rax,0x10
    0x28152b4: mov    QWORD PTR [rbx],rax
    0x28152b7: add    rbx,0x18
    0x28152bb: mov    rdi,rbx
    0x28152be: pop    rbx
    0x28152bf: jmp    1f34b80 <GameCore::Cache::Map::River::RiverDataModel::RiverDataModel()@plt>
    */
    throw "TODO: reconstruct 0x28152a0";
}
// XP2 pending 0x28152d0
void GameCore::Cache::Map::River::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x28152d0: mov    QWORD PTR [rdi+0x8],rsi
    0x28152d4: mov    rax,QWORD PTR [rdi]
    0x28152d7: mov    rax,QWORD PTR [rax+0x58]
    0x28152db: mov    esi,0x1
    0x28152e0: jmp    rax
    */
    throw "TODO: reconstruct 0x28152d0";
}
// XP2 pending 0x28152f0
void GameCore::Cache::Map::River::Manager::Uninitialize() {
    /* XP2 assembly
    0x28152f0: ret
    */
    throw "TODO: reconstruct 0x28152f0";
}
// XP2 pending 0x2815300
void GameCore::Cache::Map::River::Manager::Reset() {
    /* XP2 assembly
    0x2815300: ret
    */
    throw "TODO: reconstruct 0x2815300";
}
// XP2 pending 0x2815310
void GameCore::Cache::Map::River::Manager::InitializeCache(bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2815310: mov    rax,QWORD PTR [rdi]
    0x2815313: mov    rax,QWORD PTR [rax+0x60]
    0x2815317: xor    edx,edx
    0x2815319: jmp    rax
    */
    throw "TODO: reconstruct 0x2815310";
}
// XP2 pending 0x2815320
void GameCore::Cache::Map::River::Manager::UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2815320: ret
    */
    throw "TODO: reconstruct 0x2815320";
}
// XP2 pending 0x2c8bce0
const GameCore::Cache::Map::River::RiverDataModel & GameCore::Cache::Map::River::Manager::GetRiverModel() const {
    /* XP2 assembly
    0x2c8bce0: lea    rax,[rdi+0x18]
    0x2c8bce4: ret
    */
    throw "TODO: reconstruct 0x2c8bce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::River::RiverDataModel
// XP2 pending 0x28156c0
GameCore::Cache::Map::River::RiverDataModel::RiverDataModel() {
    /* XP2 assembly
    0x28156c0: push   rbx
    0x28156c1: mov    rbx,rdi
    0x28156c4: call   1e47ca0 <GameCore::Map::River::IRiverDataModel::IRiverDataModel()@plt>
    0x28156c9: mov    rax,QWORD PTR [rip+0x1307a98]        # 3b1d168 <vtable for GameCore::Cache::Map::River::RiverDataModel+0x63ef0>
    0x28156d0: add    rax,0x10
    0x28156d4: mov    QWORD PTR [rbx],rax
    0x28156d7: pop    rbx
    0x28156d8: ret
    */
    throw "TODO: reconstruct 0x28156c0";
}
// XP2 pending 0x28156f0
GameCore::Cache::Map::River::RiverDataModel::~RiverDataModel() {
    /* XP2 assembly
    0x28156f0: push   rbx
    0x28156f1: mov    rbx,rdi
    0x28156f4: call   1f46860 <GameCore::Map::River::IRiverDataModel::~IRiverDataModel()@plt>
    0x28156f9: mov    rdi,rbx
    0x28156fc: pop    rbx
    0x28156fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x28156f0";
}
// XP2 pending 0x2815330
uint GameCore::Cache::Map::River::RiverDataModel::GetNumRivers() const {
    /* XP2 assembly
    0x2815330: push   rax
    0x2815331: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815336: mov    rdi,rax
    0x2815339: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x281533e: mov    rdi,rax
    0x2815341: pop    rax
    0x2815342: jmp    1f1a210 <GameCore::Map::River::RiverDataModel::GetNumRivers() const@plt>
    */
    throw "TODO: reconstruct 0x2815330";
}
// XP2 pending 0x2815350
GameCore::NamedRiverTypes GameCore::Cache::Map::River::RiverDataModel::GetRiverTypeAtIndex(uint uiIndex) const {
    /* XP2 assembly
    0x2815350: push   rbx
    0x2815351: mov    ebx,esi
    0x2815353: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815358: mov    rdi,rax
    0x281535b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815360: mov    rdi,rax
    0x2815363: mov    esi,ebx
    0x2815365: pop    rbx
    0x2815366: jmp    1f0a190 <GameCore::Map::River::RiverDataModel::GetRiverTypeAtIndex(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2815350";
}
// XP2 pending 0x2815370
GameCore::Cache::Map::River::RiverID GameCore::Cache::Map::River::RiverDataModel::GetRiverIDAtIndex(uint uiIndex) const {
    /* XP2 assembly
    0x2815370: push   rbx
    0x2815371: mov    ebx,esi
    0x2815373: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815378: mov    rdi,rax
    0x281537b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815380: mov    rdi,rax
    0x2815383: mov    esi,ebx
    0x2815385: pop    rbx
    0x2815386: jmp    1ec5b00 <GameCore::Map::River::RiverDataModel::GetRiverIDAtIndex(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2815370";
}
// XP2 pending 0x2815390
int GameCore::Cache::Map::River::RiverDataModel::GetRiverIndexByID(GameCore::Cache::Map::River::RiverID kID) const {
    /* XP2 assembly
    0x2815390: push   rbx
    0x2815391: mov    ebx,esi
    0x2815393: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815398: mov    rdi,rax
    0x281539b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28153a0: mov    rdi,rax
    0x28153a3: mov    esi,ebx
    0x28153a5: pop    rbx
    0x28153a6: jmp    1f74a40 <GameCore::Map::River::RiverDataModel::GetRiverIndexByID(int) const@plt>
    */
    throw "TODO: reconstruct 0x2815390";
}
// XP2 pending 0x28153b0
GameCore::Cache::Map::River::NamedRiverTypesVector GameCore::Cache::Map::River::RiverDataModel::GetRiverTypes(int iPlotIndex) const {
    /* XP2 assembly
    0x28153b0: push   rbp
    0x28153b1: push   rbx
    0x28153b2: push   rax
    0x28153b3: mov    ebp,edx
    0x28153b5: mov    rbx,rdi
    0x28153b8: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28153bd: mov    rdi,rax
    0x28153c0: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28153c5: mov    rdi,rbx
    0x28153c8: mov    rsi,rax
    0x28153cb: mov    edx,ebp
    0x28153cd: call   1e35ea0 <GameCore::Map::River::RiverDataModel::GetRiverTypes(int) const@plt>
    0x28153d2: mov    rax,rbx
    0x28153d5: add    rsp,0x8
    0x28153d9: pop    rbx
    0x28153da: pop    rbp
    0x28153db: ret
    */
    throw "TODO: reconstruct 0x28153b0";
}
// XP2 pending 0x28153e0
const GameCore::Cache::Map::River::RiverIDVector & GameCore::Cache::Map::River::RiverDataModel::GetRiverIDs(int iPlotIndex) const {
    /* XP2 assembly
    0x28153e0: push   rbx
    0x28153e1: mov    ebx,esi
    0x28153e3: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28153e8: mov    rdi,rax
    0x28153eb: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28153f0: mov    rdi,rax
    0x28153f3: mov    esi,ebx
    0x28153f5: call   1f7d9d0 <GameCore::Map::River::RiverDataModel::GetRiverIDs(int) const@plt>
    0x28153fa: pop    rbx
    0x28153fb: ret
    */
    throw "TODO: reconstruct 0x28153e0";
}
// XP2 pending 0x2815400
GameCore::Cache::Map::River::RiverID GameCore::Cache::Map::River::RiverDataModel::GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const {
    /* XP2 assembly
    0x2815400: push   rbp
    0x2815401: push   rbx
    0x2815402: push   rax
    0x2815403: mov    ebx,edx
    0x2815405: mov    ebp,esi
    0x2815407: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x281540c: mov    rdi,rax
    0x281540f: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815414: mov    rdi,rax
    0x2815417: mov    esi,ebp
    0x2815419: mov    edx,ebx
    0x281541b: add    rsp,0x8
    0x281541f: pop    rbx
    0x2815420: pop    rbp
    0x2815421: jmp    1e05960 <GameCore::Map::River::RiverDataModel::GetRiverIDAtEdge(int, GameCore::DirectionTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2815400";
}
// XP2 pending 0x2815430
Localization::String GameCore::Cache::Map::River::RiverDataModel::GetRiverNameString(int iPlotIndex) const {
    /* XP2 assembly
    0x2815430: push   rbp
    0x2815431: push   rbx
    0x2815432: push   rax
    0x2815433: mov    ebp,edx
    0x2815435: mov    rbx,rdi
    0x2815438: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x281543d: mov    rdi,rax
    0x2815440: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815445: mov    rdi,rbx
    0x2815448: mov    rsi,rax
    0x281544b: mov    edx,ebp
    0x281544d: call   1e3b540 <GameCore::Map::River::RiverDataModel::GetRiverNameString(int) const@plt>
    0x2815452: mov    rax,rbx
    0x2815455: add    rsp,0x8
    0x2815459: pop    rbx
    0x281545a: pop    rbp
    0x281545b: ret
    */
    throw "TODO: reconstruct 0x2815430";
}
// XP2 pending 0x2815460
Localization::String GameCore::Cache::Map::River::RiverDataModel::GetRiverName(GameCore::NamedRiverTypes eRiver) const {
    /* XP2 assembly
    0x2815460: push   rbp
    0x2815461: push   rbx
    0x2815462: push   rax
    0x2815463: mov    ebp,edx
    0x2815465: mov    rbx,rdi
    0x2815468: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x281546d: mov    rdi,rax
    0x2815470: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815475: mov    rdi,rbx
    0x2815478: mov    rsi,rax
    0x281547b: mov    edx,ebp
    0x281547d: call   1e0e1c0 <GameCore::Map::River::RiverDataModel::GetRiverName(GameCore::NamedRiverTypes) const@plt>
    0x2815482: mov    rax,rbx
    0x2815485: add    rsp,0x8
    0x2815489: pop    rbx
    0x281548a: pop    rbp
    0x281548b: ret
    */
    throw "TODO: reconstruct 0x2815460";
}
// XP2 pending 0x2815490
GameCore::Cache::Map::River::PlotIndexPairVectorPtr GameCore::Cache::Map::River::RiverDataModel::GetRiverEdges(GameCore::NamedRiverTypes eRiver) const {
    /* XP2 assembly
    0x2815490: push   rbx
    0x2815491: mov    ebx,esi
    0x2815493: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815498: mov    rdi,rax
    0x281549b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28154a0: mov    rdi,rax
    0x28154a3: mov    esi,ebx
    0x28154a5: pop    rbx
    0x28154a6: jmp    1e3c8e0 <GameCore::Map::River::RiverDataModel::GetRiverEdges(GameCore::NamedRiverTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2815490";
}
// XP2 pending 0x28154b0
GameCore::Cache::Map::River::PlotIndexPairVectorPtr GameCore::Cache::Map::River::RiverDataModel::GetRiverEdgesAtIndex(uint uiIndex) const {
    /* XP2 assembly
    0x28154b0: push   rbx
    0x28154b1: mov    ebx,esi
    0x28154b3: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28154b8: mov    rdi,rax
    0x28154bb: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28154c0: mov    rdi,rax
    0x28154c3: mov    esi,ebx
    0x28154c5: pop    rbx
    0x28154c6: jmp    1e4e030 <GameCore::Map::River::RiverDataModel::GetRiverEdgesAtIndex(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x28154b0";
}
// XP2 pending 0x28154d0
GameCore::Cache::Map::River::PlotIndexVectorPtr GameCore::Cache::Map::River::RiverDataModel::GetRiverPlotsAtIndex(uint uiIndex) const {
    /* XP2 assembly
    0x28154d0: push   rbx
    0x28154d1: mov    ebx,esi
    0x28154d3: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28154d8: mov    rdi,rax
    0x28154db: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28154e0: mov    rdi,rax
    0x28154e3: mov    esi,ebx
    0x28154e5: pop    rbx
    0x28154e6: jmp    1f91e20 <GameCore::Map::River::RiverDataModel::GetRiverPlotsAtIndex(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x28154d0";
}
// XP2 pending 0x28154f0
GameCore::PlotCoord GameCore::Cache::Map::River::RiverDataModel::GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const {
    /* XP2 assembly
    0x28154f0: push   rbp
    0x28154f1: push   rbx
    0x28154f2: push   rax
    0x28154f3: mov    ebp,edx
    0x28154f5: mov    rbx,rdi
    0x28154f8: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28154fd: mov    rdi,rax
    0x2815500: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815505: mov    rdi,rbx
    0x2815508: mov    rsi,rax
    0x281550b: mov    edx,ebp
    0x281550d: call   1fb6f70 <GameCore::Map::River::RiverDataModel::GetFloodplainLocation(GameCore::NamedRiverTypes) const@plt>
    0x2815512: mov    rax,rbx
    0x2815515: add    rsp,0x8
    0x2815519: pop    rbx
    0x281551a: pop    rbp
    0x281551b: ret
    */
    throw "TODO: reconstruct 0x28154f0";
}
// XP2 pending 0x2815520
GameCore::Cache::Map::River::PlotIndexVectorPtr GameCore::Cache::Map::River::RiverDataModel::GetFloodplainPlots(GameCore::NamedRiverTypes eRiver) const {
    /* XP2 assembly
    0x2815520: push   rbx
    0x2815521: mov    ebx,esi
    0x2815523: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815528: mov    rdi,rax
    0x281552b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815530: mov    rdi,rax
    0x2815533: mov    esi,ebx
    0x2815535: pop    rbx
    0x2815536: jmp    1e57570 <GameCore::Map::River::RiverDataModel::GetFloodplainPlots(GameCore::NamedRiverTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2815520";
}
// XP2 pending 0x2815540
GameCore::Cache::Map::River::PlotIndexVectorPtr GameCore::Cache::Map::River::RiverDataModel::GetFloodplainPlotsAtIndex(uint uiIndex) const {
    /* XP2 assembly
    0x2815540: push   rbx
    0x2815541: mov    ebx,esi
    0x2815543: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815548: mov    rdi,rax
    0x281554b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815550: mov    rdi,rax
    0x2815553: mov    esi,ebx
    0x2815555: pop    rbx
    0x2815556: jmp    1e31290 <GameCore::Map::River::RiverDataModel::GetFloodplainPlotsAtIndex(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2815540";
}
// XP2 pending 0x2815560
int GameCore::Cache::Map::River::RiverDataModel::GetNumFloodableRivers() const {
    /* XP2 assembly
    0x2815560: push   rax
    0x2815561: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815566: mov    rdi,rax
    0x2815569: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x281556e: mov    rdi,rax
    0x2815571: pop    rax
    0x2815572: jmp    1f55f70 <GameCore::Map::River::RiverDataModel::GetNumFloodableRivers() const@plt>
    */
    throw "TODO: reconstruct 0x2815560";
}
// XP2 pending 0x2815580
int GameCore::Cache::Map::River::RiverDataModel::GetNumFloods() const {
    /* XP2 assembly
    0x2815580: push   rax
    0x2815581: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2815586: mov    rdi,rax
    0x2815589: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x281558e: mov    rdi,rax
    0x2815591: pop    rax
    0x2815592: jmp    1e39970 <GameCore::Map::River::RiverDataModel::GetNumFloods() const@plt>
    */
    throw "TODO: reconstruct 0x2815580";
}
// XP2 pending 0x28155a0
GameCore::NamedRiverTypes GameCore::Cache::Map::River::RiverDataModel::GetRiverForFloodplain(int iPlotIndex) const {
    /* XP2 assembly
    0x28155a0: push   rbx
    0x28155a1: mov    ebx,esi
    0x28155a3: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28155a8: mov    rdi,rax
    0x28155ab: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28155b0: mov    rdi,rax
    0x28155b3: mov    esi,ebx
    0x28155b5: pop    rbx
    0x28155b6: jmp    1e2bf90 <GameCore::Map::River::RiverDataModel::GetRiverForFloodplain(int) const@plt>
    */
    throw "TODO: reconstruct 0x28155a0";
}
// XP2 pending 0x28155c0
bool GameCore::Cache::Map::River::RiverDataModel::CanBeFlooded(int iPlotIndex) const {
    /* XP2 assembly
    0x28155c0: push   rbx
    0x28155c1: mov    ebx,esi
    0x28155c3: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28155c8: mov    rdi,rax
    0x28155cb: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28155d0: mov    rdi,rax
    0x28155d3: mov    esi,ebx
    0x28155d5: pop    rbx
    0x28155d6: jmp    1ead1b0 <GameCore::Map::River::RiverDataModel::CanBeFlooded(int) const@plt>
    */
    throw "TODO: reconstruct 0x28155c0";
}
// XP2 pending 0x28155e0
bool GameCore::Cache::Map::River::RiverDataModel::IsFlooded(int iPlotIndex, GameCore::Cache::Map::River::FloodInfo * pkFloodInfo) const {
    /* XP2 assembly
    0x28155e0: push   rbp
    0x28155e1: push   rbx
    0x28155e2: push   rax
    0x28155e3: mov    rbx,rdx
    0x28155e6: mov    ebp,esi
    0x28155e8: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x28155ed: mov    rdi,rax
    0x28155f0: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28155f5: mov    rdi,rax
    0x28155f8: mov    esi,ebp
    0x28155fa: mov    rdx,rbx
    0x28155fd: add    rsp,0x8
    0x2815601: pop    rbx
    0x2815602: pop    rbp
    0x2815603: jmp    1e07870 <GameCore::Map::River::RiverDataModel::IsFlooded(int, GameCore::Map::Reflection::RiverFlood1*) const@plt>
    */
    throw "TODO: reconstruct 0x28155e0";
}
// XP2 pending 0x2815610
bool GameCore::Cache::Map::River::RiverDataModel::HasDistrictOnFloodplain(GameCore::DistrictTypes eDistrict, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const {
    /* XP2 assembly
    0x2815610: push   rbp
    0x2815611: push   r15
    0x2815613: push   r14
    0x2815615: push   r12
    0x2815617: push   rbx
    0x2815618: mov    r14,r9
    0x281561b: mov    r15d,r8d
    0x281561e: mov    r12d,ecx
    0x2815621: mov    ebp,edx
    0x2815623: mov    ebx,esi
    0x2815625: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x281562a: mov    rdi,rax
    0x281562d: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815632: mov    rdi,rax
    0x2815635: mov    esi,ebx
    0x2815637: mov    edx,ebp
    0x2815639: mov    ecx,r12d
    0x281563c: mov    r8d,r15d
    0x281563f: mov    r9,r14
    0x2815642: pop    rbx
    0x2815643: pop    r12
    0x2815645: pop    r14
    0x2815647: pop    r15
    0x2815649: pop    rbp
    0x281564a: jmp    1f29570 <GameCore::Map::River::RiverDataModel::HasDistrictOnFloodplain(GameCore::DistrictTypes, GameCore::NamedRiverTypes, bool, GameCore::PlayerTypes, GameCore::PlayerTypes&) const@plt>
    */
    throw "TODO: reconstruct 0x2815610";
}
// XP2 pending 0x2815650
bool GameCore::Cache::Map::River::RiverDataModel::HasWonderOnFloodplain(GameCore::BuildingTypes eBuilding, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const {
    /* XP2 assembly
    0x2815650: push   rbp
    0x2815651: push   r15
    0x2815653: push   r14
    0x2815655: push   r12
    0x2815657: push   rbx
    0x2815658: mov    r14,r9
    0x281565b: mov    r15d,r8d
    0x281565e: mov    r12d,ecx
    0x2815661: mov    ebp,edx
    0x2815663: mov    ebx,esi
    0x2815665: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x281566a: mov    rdi,rax
    0x281566d: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2815672: mov    rdi,rax
    0x2815675: mov    esi,ebx
    0x2815677: mov    edx,ebp
    0x2815679: mov    ecx,r12d
    0x281567c: mov    r8d,r15d
    0x281567f: mov    r9,r14
    0x2815682: pop    rbx
    0x2815683: pop    r12
    0x2815685: pop    r14
    0x2815687: pop    r15
    0x2815689: pop    rbp
    0x281568a: jmp    1e1e2b0 <GameCore::Map::River::RiverDataModel::HasWonderOnFloodplain(GameCore::BuildingTypes, GameCore::NamedRiverTypes, bool, GameCore::PlayerTypes, GameCore::PlayerTypes&) const@plt>
    */
    throw "TODO: reconstruct 0x2815650";
}
// XP2 pending 0x2815690
bool GameCore::Cache::Map::River::RiverDataModel::AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const {
    /* XP2 assembly
    0x2815690: push   rbp
    0x2815691: push   rbx
    0x2815692: push   rax
    0x2815693: mov    ebx,edx
    0x2815695: mov    ebp,esi
    0x2815697: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x281569c: mov    rdi,rax
    0x281569f: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x28156a4: mov    rdi,rax
    0x28156a7: mov    esi,ebp
    0x28156a9: mov    edx,ebx
    0x28156ab: add    rsp,0x8
    0x28156af: pop    rbx
    0x28156b0: pop    rbp
    0x28156b1: jmp    1e7e930 <GameCore::Map::River::RiverDataModel::AvoidsRandomEvent(int, GameCore::RandomEventTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2815690";
}
#endif // XP2 scaffold
