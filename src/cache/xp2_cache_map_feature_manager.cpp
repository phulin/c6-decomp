
#if 0 // XP2 scaffold
// GameCore::Cache::Map::Feature::Manager
// XP2 pending 0x28150c0
GameCore::Cache::Map::Feature::Manager::~Manager() {
    /* XP2 assembly
    0x28150c0: push   rbx
    0x28150c1: mov    rbx,rdi
    0x28150c4: call   1ed5570 <GameCore::Map::Component::IInstance::~IInstance()@plt>
    0x28150c9: mov    rdi,rbx
    0x28150cc: pop    rbx
    0x28150cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x28150c0";
}
// XP2 pending 0x2814990
const GameCore::Cache::Map::Feature::Manager & GameCore::Cache::Map::Feature::Manager::Get() {
    /* XP2 assembly
    0x2814990: push   rax
    0x2814991: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x2814996: lea    rdi,[rax+0x8]
    0x281499a: mov    rax,QWORD PTR [rip+0x1305d0f]        # 3b1a6b0 <GameCore::Cache::Map::Feature::Manager::ms_uiComponentIndex-0xe56cc>
    0x28149a1: mov    esi,DWORD PTR [rax]
    0x28149a3: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x28149a8: pop    rcx
    0x28149a9: ret
    */
    throw "TODO: reconstruct 0x2814990";
}
// XP2 pending 0x28149b0
const GameCore::Cache::Map::Feature::Manager & GameCore::Cache::Map::Feature::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x28149b0: push   rax
    0x28149b1: add    rdi,0x8
    0x28149b5: mov    rax,QWORD PTR [rip+0x1305cf4]        # 3b1a6b0 <GameCore::Cache::Map::Feature::Manager::ms_uiComponentIndex-0xe56cc>
    0x28149bc: mov    esi,DWORD PTR [rax]
    0x28149be: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x28149c3: pop    rcx
    0x28149c4: ret
    */
    throw "TODO: reconstruct 0x28149b0";
}
// XP2 pending 0x28149d0
const GameCore::Cache::Map::Feature::Manager & GameCore::Cache::Map::Feature::Manager::Get(const GameCore::Map::IInstance & kParent) {
    /* XP2 assembly
    0x28149d0: push   rax
    0x28149d1: add    rdi,0x8
    0x28149d5: mov    rax,QWORD PTR [rip+0x1305cd4]        # 3b1a6b0 <GameCore::Cache::Map::Feature::Manager::ms_uiComponentIndex-0xe56cc>
    0x28149dc: mov    esi,DWORD PTR [rax]
    0x28149de: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x28149e3: pop    rcx
    0x28149e4: ret
    */
    throw "TODO: reconstruct 0x28149d0";
}
// XP2 pending 0x28149f0
GameCore::Cache::Map::Feature::Manager & GameCore::Cache::Map::Feature::Manager::Edit() {
    /* XP2 assembly
    0x28149f0: push   rax
    0x28149f1: call   1e2abf0 <GameCore::Cache::Map::EditInstance()@plt>
    0x28149f6: lea    rdi,[rax+0x8]
    0x28149fa: mov    rax,QWORD PTR [rip+0x1305caf]        # 3b1a6b0 <GameCore::Cache::Map::Feature::Manager::ms_uiComponentIndex-0xe56cc>
    0x2814a01: mov    esi,DWORD PTR [rax]
    0x2814a03: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2814a08: pop    rcx
    0x2814a09: ret
    */
    throw "TODO: reconstruct 0x28149f0";
}
// XP2 pending 0x2814a10
GameCore::Cache::Map::Feature::Manager & GameCore::Cache::Map::Feature::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2814a10: push   rax
    0x2814a11: add    rdi,0x8
    0x2814a15: mov    rax,QWORD PTR [rip+0x1305c94]        # 3b1a6b0 <GameCore::Cache::Map::Feature::Manager::ms_uiComponentIndex-0xe56cc>
    0x2814a1c: mov    esi,DWORD PTR [rax]
    0x2814a1e: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2814a23: pop    rcx
    0x2814a24: ret
    */
    throw "TODO: reconstruct 0x2814a10";
}
// XP2 pending 0x2814a30
GameCore::Cache::Map::Feature::Manager & GameCore::Cache::Map::Feature::Manager::Edit(GameCore::Map::IInstance & kParent) {
    /* XP2 assembly
    0x2814a30: push   rax
    0x2814a31: add    rdi,0x8
    0x2814a35: mov    rax,QWORD PTR [rip+0x1305c74]        # 3b1a6b0 <GameCore::Cache::Map::Feature::Manager::ms_uiComponentIndex-0xe56cc>
    0x2814a3c: mov    esi,DWORD PTR [rax]
    0x2814a3e: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2814a43: pop    rcx
    0x2814a44: ret
    */
    throw "TODO: reconstruct 0x2814a30";
}
// XP2 pending 0x2814a50
void GameCore::Cache::Map::Feature::Manager::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2814a50: push   r15
    0x2814a52: push   r14
    0x2814a54: push   r12
    0x2814a56: push   rbx
    0x2814a57: sub    rsp,0x38
    0x2814a5b: mov    rbx,rsi
    0x2814a5e: mov    r14,rdi
    0x2814a61: call   1e2abf0 <GameCore::Cache::Map::EditInstance()@plt>
    0x2814a66: mov    r15,rax
    0x2814a69: mov    r12,rsp
    0x2814a6c: mov    rdi,r12
    0x2814a6f: mov    rsi,rbx
    0x2814a72: call   1ef9d80 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function(std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)> const&)@plt>
    0x2814a77: mov    rdi,r15
    0x2814a7a: mov    rsi,r14
    0x2814a7d: mov    rdx,r12
    0x2814a80: call   1f8a6f0 <GameCore::Map::IInstance::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x2814a85: mov    rcx,QWORD PTR [rip+0x1305c24]        # 3b1a6b0 <GameCore::Cache::Map::Feature::Manager::ms_uiComponentIndex-0xe56cc>
    0x2814a8c: mov    DWORD PTR [rcx],eax
    0x2814a8e: mov    rdi,rsp
    0x2814a91: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2814a96: add    rsp,0x38
    0x2814a9a: pop    rbx
    0x2814a9b: pop    r12
    0x2814a9d: pop    r14
    0x2814a9f: pop    r15
    0x2814aa1: ret
    0x2814aa2: mov    rbx,rax
    0x2814aa5: mov    rdi,rsp
    0x2814aa8: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2814aad: mov    rdi,rbx
    0x2814ab0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2814a50";
}
// XP2 pending 0x2814ac0
GameCore::Cache::Map::Feature::Manager * GameCore::Cache::Map::Feature::Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2814ac0: push   rbp
    0x2814ac1: push   r14
    0x2814ac3: push   rbx
    0x2814ac4: mov    rbp,rdi
    0x2814ac7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2814acc: mov    r14d,eax
    0x2814acf: lea    rdx,[rip+0x7028da]        # 2f173b0 <typeinfo name for GameCore::Cache::Lua::XP2::IUnit+0x20>
    0x2814ad6: mov    edi,0x20
    0x2814adb: mov    ecx,0x14
    0x2814ae0: mov    r8d,0x33
    0x2814ae6: xor    r9d,r9d
    0x2814ae9: mov    esi,r14d
    0x2814aec: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2814af1: mov    rbx,rax
    0x2814af4: mov    rdi,rbx
    0x2814af7: mov    rsi,rbp
    0x2814afa: call   1ed2b60 <GameCore::Cache::Map::Feature::Manager::Manager(GameCore::Map::IInstance*)@plt>
    0x2814aff: mov    rax,rbx
    0x2814b02: pop    rbx
    0x2814b03: pop    r14
    0x2814b05: pop    rbp
    0x2814b06: ret
    0x2814b07: mov    rbp,rax
    0x2814b0a: lea    rdx,[rip+0x70289f]        # 2f173b0 <typeinfo name for GameCore::Cache::Lua::XP2::IUnit+0x20>
    0x2814b11: mov    ecx,0x14
    0x2814b16: mov    r8d,0x33
    0x2814b1c: xor    r9d,r9d
    0x2814b1f: mov    rdi,rbx
    0x2814b22: mov    esi,r14d
    0x2814b25: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2814b2a: mov    rdi,rbp
    0x2814b2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2814ac0";
}
// XP2 pending 0x2814b40
GameCore::Cache::Map::Feature::Manager::Manager(GameCore::Cache::Map::Feature::Manager::ParentType * pkParent) {
    /* XP2 assembly
    0x2814b40: push   rbx
    0x2814b41: mov    rbx,rdi
    0x2814b44: call   1efc2d0 <GameCore::Cache::Map::Component::IInstance::IInstance(GameCore::Map::IInstance*)@plt>
    0x2814b49: lea    rdi,[rbx+0x18]
    0x2814b4d: call   1f84220 <GameCore::Map::Feature::IManager::IManager()@plt>
    0x2814b52: mov    rax,QWORD PTR [rip+0x130424f]        # 3b18da8 <vtable for GameCore::Cache::Map::Feature::Manager+0x5fe78>
    0x2814b59: lea    rcx,[rax+0x10]
    0x2814b5d: mov    QWORD PTR [rbx],rcx
    0x2814b60: add    rax,0x128
    0x2814b66: mov    QWORD PTR [rbx+0x18],rax
    0x2814b6a: pop    rbx
    0x2814b6b: ret
    */
    throw "TODO: reconstruct 0x2814b40";
}
// XP2 pending 0x2814b70
void GameCore::Cache::Map::Feature::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2814b70: mov    QWORD PTR [rdi+0x8],rsi
    0x2814b74: mov    rax,QWORD PTR [rdi]
    0x2814b77: mov    rax,QWORD PTR [rax+0x58]
    0x2814b7b: mov    esi,0x1
    0x2814b80: jmp    rax
    */
    throw "TODO: reconstruct 0x2814b70";
}
// XP2 pending 0x2814b90
void GameCore::Cache::Map::Feature::Manager::Uninitialize() {
    /* XP2 assembly
    0x2814b90: ret
    */
    throw "TODO: reconstruct 0x2814b90";
}
// XP2 pending 0x2814ba0
void GameCore::Cache::Map::Feature::Manager::Reset() {
    /* XP2 assembly
    0x2814ba0: ret
    */
    throw "TODO: reconstruct 0x2814ba0";
}
// XP2 pending 0x2814bb0
void GameCore::Cache::Map::Feature::Manager::InitializeCache(bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2814bb0: mov    rax,QWORD PTR [rdi]
    0x2814bb3: mov    rax,QWORD PTR [rax+0x60]
    0x2814bb7: xor    edx,edx
    0x2814bb9: jmp    rax
    */
    throw "TODO: reconstruct 0x2814bb0";
}
// XP2 pending 0x2814bc0
void GameCore::Cache::Map::Feature::Manager::UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2814bc0: ret
    */
    throw "TODO: reconstruct 0x2814bc0";
}
// XP2 pending 0x2814bd0
bool GameCore::Cache::Map::Feature::Manager::IsVolcano(int iPlotIndex) const {
    /* XP2 assembly
    0x2814bd0: push   rbx
    0x2814bd1: mov    ebx,esi
    0x2814bd3: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814bd8: mov    rcx,QWORD PTR [rax]
    0x2814bdb: mov    rcx,QWORD PTR [rcx+0x58]
    0x2814bdf: mov    rdi,rax
    0x2814be2: mov    esi,ebx
    0x2814be4: pop    rbx
    0x2814be5: jmp    rcx
    */
    throw "TODO: reconstruct 0x2814bd0";
}
// XP2 pending 0x2814c00
uint GameCore::Cache::Map::Feature::Manager::GetNumVolcanoes() const {
    /* XP2 assembly
    0x2814c00: push   rax
    0x2814c01: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814c06: mov    rcx,QWORD PTR [rax]
    0x2814c09: mov    rdi,rax
    0x2814c0c: pop    rax
    0x2814c0d: jmp    QWORD PTR [rcx+0x60]
    */
    throw "TODO: reconstruct 0x2814c00";
}
// XP2 pending 0x2814c20
uint GameCore::Cache::Map::Feature::Manager::GetNumNaturalWonderVolcanoes() const {
    /* XP2 assembly
    0x2814c20: push   rax
    0x2814c21: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814c26: mov    rcx,QWORD PTR [rax]
    0x2814c29: mov    rdi,rax
    0x2814c2c: pop    rax
    0x2814c2d: jmp    QWORD PTR [rcx+0xf0]
    */
    throw "TODO: reconstruct 0x2814c20";
}
// XP2 pending 0x2814c50
GameCore::NamedVolcanoTypes GameCore::Cache::Map::Feature::Manager::GetVolcanoTypeAtIndex(uint uiIndex) const {
    /* XP2 assembly
    0x2814c50: push   rbx
    0x2814c51: mov    ebx,esi
    0x2814c53: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814c58: mov    rcx,QWORD PTR [rax]
    0x2814c5b: mov    rcx,QWORD PTR [rcx+0x68]
    0x2814c5f: mov    rdi,rax
    0x2814c62: mov    esi,ebx
    0x2814c64: pop    rbx
    0x2814c65: jmp    rcx
    */
    throw "TODO: reconstruct 0x2814c50";
}
// XP2 pending 0x2814c80
GameCore::NamedVolcanoTypes GameCore::Cache::Map::Feature::Manager::GetVolcanoType(int iPlotIndex) const {
    /* XP2 assembly
    0x2814c80: push   rbx
    0x2814c81: mov    ebx,esi
    0x2814c83: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814c88: mov    rcx,QWORD PTR [rax]
    0x2814c8b: mov    rcx,QWORD PTR [rcx+0x70]
    0x2814c8f: mov    rdi,rax
    0x2814c92: mov    esi,ebx
    0x2814c94: pop    rbx
    0x2814c95: jmp    rcx
    */
    throw "TODO: reconstruct 0x2814c80";
}
// XP2 pending 0x2814cb0
GameCore::Cache::Map::Feature::NamedVolcanoTypesVector GameCore::Cache::Map::Feature::Manager::GetVolcanosEffecting(int iPlotIndex) const {
    /* XP2 assembly
    0x2814cb0: push   rbp
    0x2814cb1: push   rbx
    0x2814cb2: push   rax
    0x2814cb3: mov    ebp,edx
    0x2814cb5: mov    rbx,rdi
    0x2814cb8: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814cbd: mov    rcx,QWORD PTR [rax]
    0x2814cc0: mov    rdi,rbx
    0x2814cc3: mov    rsi,rax
    0x2814cc6: mov    edx,ebp
    0x2814cc8: call   QWORD PTR [rcx+0x78]
    0x2814ccb: mov    rax,rbx
    0x2814cce: add    rsp,0x8
    0x2814cd2: pop    rbx
    0x2814cd3: pop    rbp
    0x2814cd4: ret
    */
    throw "TODO: reconstruct 0x2814cb0";
}
// XP2 pending 0x2814cf0
Localization::String GameCore::Cache::Map::Feature::Manager::GetVolcanoName(int iPlotIndex) const {
    /* XP2 assembly
    0x2814cf0: push   rbp
    0x2814cf1: push   rbx
    0x2814cf2: push   rax
    0x2814cf3: mov    ebp,edx
    0x2814cf5: mov    rbx,rdi
    0x2814cf8: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814cfd: mov    rcx,QWORD PTR [rax]
    0x2814d00: mov    rdi,rbx
    0x2814d03: mov    rsi,rax
    0x2814d06: mov    edx,ebp
    0x2814d08: call   QWORD PTR [rcx+0x80]
    0x2814d0e: mov    rax,rbx
    0x2814d11: add    rsp,0x8
    0x2814d15: pop    rbx
    0x2814d16: pop    rbp
    0x2814d17: ret
    */
    throw "TODO: reconstruct 0x2814cf0";
}
// XP2 pending 0x2814d30
Localization::String GameCore::Cache::Map::Feature::Manager::GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const {
    /* XP2 assembly
    0x2814d30: push   rbp
    0x2814d31: push   rbx
    0x2814d32: push   rax
    0x2814d33: mov    ebp,edx
    0x2814d35: mov    rbx,rdi
    0x2814d38: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814d3d: mov    rcx,QWORD PTR [rax]
    0x2814d40: mov    rdi,rbx
    0x2814d43: mov    rsi,rax
    0x2814d46: mov    edx,ebp
    0x2814d48: call   QWORD PTR [rcx+0x88]
    0x2814d4e: mov    rax,rbx
    0x2814d51: add    rsp,0x8
    0x2814d55: pop    rbx
    0x2814d56: pop    rbp
    0x2814d57: ret
    */
    throw "TODO: reconstruct 0x2814d30";
}
// XP2 pending 0x2814d70
GameCore::PlotCoord GameCore::Cache::Map::Feature::Manager::GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const {
    /* XP2 assembly
    0x2814d70: push   rbp
    0x2814d71: push   rbx
    0x2814d72: push   rax
    0x2814d73: mov    ebp,edx
    0x2814d75: mov    rbx,rdi
    0x2814d78: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814d7d: mov    rcx,QWORD PTR [rax]
    0x2814d80: mov    rdi,rbx
    0x2814d83: mov    rsi,rax
    0x2814d86: mov    edx,ebp
    0x2814d88: call   QWORD PTR [rcx+0x90]
    0x2814d8e: mov    rax,rbx
    0x2814d91: add    rsp,0x8
    0x2814d95: pop    rbx
    0x2814d96: pop    rbp
    0x2814d97: ret
    */
    throw "TODO: reconstruct 0x2814d70";
}
// XP2 pending 0x2814db0
const GameCore::Cache::Map::Feature::IVolcano * GameCore::Cache::Map::Feature::Manager::GetVolcanoAt(int iPlotIndex) const {
    /* XP2 assembly
    0x2814db0: push   rbx
    0x2814db1: mov    ebx,esi
    0x2814db3: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814db8: mov    rcx,QWORD PTR [rax]
    0x2814dbb: mov    rcx,QWORD PTR [rcx+0x98]
    0x2814dc2: mov    rdi,rax
    0x2814dc5: mov    esi,ebx
    0x2814dc7: pop    rbx
    0x2814dc8: jmp    rcx
    */
    throw "TODO: reconstruct 0x2814db0";
}
// XP2 pending 0x2814de0
int GameCore::Cache::Map::Feature::Manager::GetPercentVolcanoesActive() const {
    /* XP2 assembly
    0x2814de0: push   rax
    0x2814de1: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814de6: mov    rcx,QWORD PTR [rax]
    0x2814de9: mov    rdi,rax
    0x2814dec: pop    rax
    0x2814ded: jmp    QWORD PTR [rcx+0xa0]
    */
    throw "TODO: reconstruct 0x2814de0";
}
// XP2 pending 0x2814e10
int GameCore::Cache::Map::Feature::Manager::GetNumActiveVolcanoes() const {
    /* XP2 assembly
    0x2814e10: push   rax
    0x2814e11: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814e16: mov    rcx,QWORD PTR [rax]
    0x2814e19: mov    rdi,rax
    0x2814e1c: pop    rax
    0x2814e1d: jmp    QWORD PTR [rcx+0xa8]
    */
    throw "TODO: reconstruct 0x2814e10";
}
// XP2 pending 0x2814e40
int GameCore::Cache::Map::Feature::Manager::GetTotalVolcanoes() const {
    /* XP2 assembly
    0x2814e40: push   rax
    0x2814e41: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814e46: mov    rcx,QWORD PTR [rax]
    0x2814e49: mov    rdi,rax
    0x2814e4c: pop    rax
    0x2814e4d: jmp    QWORD PTR [rcx+0xb0]
    */
    throw "TODO: reconstruct 0x2814e40";
}
// XP2 pending 0x2814e70
int GameCore::Cache::Map::Feature::Manager::GetNumNormalVolcanoes(bool bMustBeNamed) const {
    /* XP2 assembly
    0x2814e70: push   rbx
    0x2814e71: mov    ebx,esi
    0x2814e73: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814e78: mov    rcx,QWORD PTR [rax]
    0x2814e7b: mov    rcx,QWORD PTR [rcx+0xb8]
    0x2814e82: mov    rdi,rax
    0x2814e85: mov    esi,ebx
    0x2814e87: pop    rbx
    0x2814e88: jmp    rcx
    */
    throw "TODO: reconstruct 0x2814e70";
}
// XP2 pending 0x2814ea0
int GameCore::Cache::Map::Feature::Manager::GetNumEruptions() const {
    /* XP2 assembly
    0x2814ea0: push   rax
    0x2814ea1: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814ea6: mov    rcx,QWORD PTR [rax]
    0x2814ea9: mov    rdi,rax
    0x2814eac: pop    rax
    0x2814ead: jmp    QWORD PTR [rcx+0xc0]
    */
    throw "TODO: reconstruct 0x2814ea0";
}
// XP2 pending 0x2814ed0
bool GameCore::Cache::Map::Feature::Manager::CanSufferEruption(int iPlotIndex) const {
    /* XP2 assembly
    0x2814ed0: push   rbx
    0x2814ed1: mov    ebx,esi
    0x2814ed3: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814ed8: mov    rcx,QWORD PTR [rax]
    0x2814edb: mov    rcx,QWORD PTR [rcx+0xc8]
    0x2814ee2: mov    rdi,rax
    0x2814ee5: mov    esi,ebx
    0x2814ee7: pop    rbx
    0x2814ee8: jmp    rcx
    */
    throw "TODO: reconstruct 0x2814ed0";
}
// XP2 pending 0x2814f00
bool GameCore::Cache::Map::Feature::Manager::IsActive(int iPlotIndex) const {
    /* XP2 assembly
    0x2814f00: push   rbx
    0x2814f01: mov    ebx,esi
    0x2814f03: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814f08: mov    rcx,QWORD PTR [rax]
    0x2814f0b: mov    rcx,QWORD PTR [rcx+0xd0]
    0x2814f12: mov    rdi,rax
    0x2814f15: mov    esi,ebx
    0x2814f17: pop    rbx
    0x2814f18: jmp    rcx
    */
    throw "TODO: reconstruct 0x2814f00";
}
// XP2 pending 0x2814f30
bool GameCore::Cache::Map::Feature::Manager::IsErupting(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    /* XP2 assembly
    0x2814f30: push   rbp
    0x2814f31: push   r14
    0x2814f33: push   rbx
    0x2814f34: mov    r14,rcx
    0x2814f37: mov    rbx,rdx
    0x2814f3a: mov    ebp,esi
    0x2814f3c: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814f41: mov    rcx,QWORD PTR [rax]
    0x2814f44: mov    r8,QWORD PTR [rcx+0xd8]
    0x2814f4b: mov    rdi,rax
    0x2814f4e: mov    esi,ebp
    0x2814f50: mov    rdx,rbx
    0x2814f53: mov    rcx,r14
    0x2814f56: pop    rbx
    0x2814f57: pop    r14
    0x2814f59: pop    rbp
    0x2814f5a: jmp    r8
    */
    throw "TODO: reconstruct 0x2814f30";
}
// XP2 pending 0x2814f70
bool GameCore::Cache::Map::Feature::Manager::IsAffectedByEruption(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    /* XP2 assembly
    0x2814f70: push   rbp
    0x2814f71: push   r14
    0x2814f73: push   rbx
    0x2814f74: mov    r14,rcx
    0x2814f77: mov    rbx,rdx
    0x2814f7a: mov    ebp,esi
    0x2814f7c: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814f81: mov    rcx,QWORD PTR [rax]
    0x2814f84: mov    r8,QWORD PTR [rcx+0xe0]
    0x2814f8b: mov    rdi,rax
    0x2814f8e: mov    esi,ebp
    0x2814f90: mov    rdx,rbx
    0x2814f93: mov    rcx,r14
    0x2814f96: pop    rbx
    0x2814f97: pop    r14
    0x2814f99: pop    rbp
    0x2814f9a: jmp    r8
    */
    throw "TODO: reconstruct 0x2814f70";
}
// XP2 pending 0x2814fb0
GameCore::FixedPoint GameCore::Cache::Map::Feature::Manager::GetVolcanicPeriod(int plotIndex, int minSeverity) const {
    /* XP2 assembly
    0x2814fb0: push   rbp
    0x2814fb1: push   r15
    0x2814fb3: push   r14
    0x2814fb5: push   rbx
    0x2814fb6: push   rax
    0x2814fb7: mov    r14d,ecx
    0x2814fba: mov    r15d,edx
    0x2814fbd: mov    rbx,rdi
    0x2814fc0: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x2814fc5: mov    rbp,QWORD PTR [rax]
    0x2814fc8: mov    rdi,rbx
    0x2814fcb: mov    rsi,rax
    0x2814fce: mov    edx,r15d
    0x2814fd1: mov    ecx,r14d
    0x2814fd4: call   QWORD PTR [rbp+0xe8]
    0x2814fda: mov    rax,rbx
    0x2814fdd: add    rsp,0x8
    0x2814fe1: pop    rbx
    0x2814fe2: pop    r14
    0x2814fe4: pop    r15
    0x2814fe6: pop    rbp
    0x2814fe7: ret
    */
    throw "TODO: reconstruct 0x2814fb0";
}
#endif // XP2 scaffold
