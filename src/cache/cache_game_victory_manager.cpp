
#if 0 // XP2 scaffold
// GameCore::Cache::Game::VictoryManager
// XP2 pending 0x276ac80
GameCore::Cache::Game::VictoryManager::VictoryManager() {
    /* XP2 assembly
    0x276ac80: jmp    1eea4f0 <GameCore::Cache::Game::VictoryManager::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x276ac80";
}
// XP2 pending 0x276ac90
GameCore::Cache::Game::VictoryManager::~VictoryManager() {
    /* XP2 assembly
    0x276ac90: jmp    1e91cc0 <GameCore::Cache::Game::VictoryManager::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x276ac90";
}
// XP2 pending 0x276aca0
void GameCore::Cache::Game::VictoryManager::Initialize(const GameCore::Game::VictoryManager * pkGameVictoryManager, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x276aca0: mov    rax,rdi
    0x276aca3: xor    edx,edx
    0x276aca5: mov    rdi,rsi
    0x276aca8: mov    rsi,rax
    0x276acab: jmp    1e3ea80 <GameCore::Cache::Game::VictoryManager::Fill(GameCore::Game::VictoryManager const*, GameCore::Cache::Game::VictoryManager::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x276aca0";
}
// XP2 pending 0x276acc0
void GameCore::Cache::Game::VictoryManager::Uninitialize() {
    /* XP2 assembly
    0x276acc0: ret
    */
    throw "TODO: reconstruct 0x276acc0";
}
// XP2 pending 0x276acd0
void GameCore::Cache::Game::VictoryManager::Update(const GameCore::Game::VictoryManager * pkGameVictoryManager, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x276acd0: push   r14
    0x276acd2: push   rbx
    0x276acd3: push   rax
    0x276acd4: mov    rbx,rsi
    0x276acd7: mov    r14,rdi
    0x276acda: test   ecx,ecx
    0x276acdc: je     276ace6
    0x276acde: mov    rdi,rbx
    0x276ace1: call   1e74b40 <GameCore::Cache::Game::VictoryManager::Check(GameCore::Game::VictoryManager const*, GameCore::Cache::Game::VictoryManager::Values const&)@plt>
    0x276ace6: xor    edx,edx
    0x276ace8: mov    rdi,rbx
    0x276aceb: mov    rsi,r14
    0x276acee: add    rsp,0x8
    0x276acf2: pop    rbx
    0x276acf3: pop    r14
    0x276acf5: jmp    1e3ea80 <GameCore::Cache::Game::VictoryManager::Fill(GameCore::Game::VictoryManager const*, GameCore::Cache::Game::VictoryManager::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x276acd0";
}
// XP2 pending 0x276ad50
void GameCore::Cache::Game::VictoryManager::Update(const GameCore::Cache::Game::VictoryManager::Values & kValues) {
    /* XP2 assembly
    0x276ad50: jmp    1f41850 <GameCore::Cache::Game::VictoryManager::Values::operator=(GameCore::Cache::Game::VictoryManager::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x276ad50";
}
// XP2 pending 0x276ad90
bool GameCore::Cache::Game::VictoryManager::IsDefeatEnabled(GameCore::DefeatTypes eDefeatType) const {
    /* XP2 assembly
    0x276ad90: push   rbx
    0x276ad91: mov    edi,esi
    0x276ad93: call   1f05810 <GameCore::Types::GetIndex(GameCore::DefeatTypes)@plt>
    0x276ad98: mov    ebx,eax
    0x276ad9a: cmp    ebx,0xffffffff
    0x276ad9d: je     276adb7
    0x276ad9f: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x276ada4: mov    rdi,rax
    0x276ada7: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x276adac: mov    rdi,rax
    0x276adaf: mov    esi,ebx
    0x276adb1: pop    rbx
    0x276adb2: jmp    1e59730 <GameCore::Game::VictoryManager::IsDefeatEnabled(GameCore::DefeatTypes) const@plt>
    0x276adb7: xor    eax,eax
    0x276adb9: pop    rbx
    0x276adba: ret
    */
    throw "TODO: reconstruct 0x276ad90";
}
// XP2 pending 0x276ad60
bool GameCore::Cache::Game::VictoryManager::IsVictoryEnabled(GameCore::VictoryTypes eVictoryType) const {
    /* XP2 assembly
    0x276ad60: push   rbx
    0x276ad61: mov    edi,esi
    0x276ad63: call   1f59c00 <GameCore::Types::GetIndex(GameCore::VictoryTypes)@plt>
    0x276ad68: mov    ebx,eax
    0x276ad6a: cmp    ebx,0xffffffff
    0x276ad6d: je     276ad87
    0x276ad6f: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x276ad74: mov    rdi,rax
    0x276ad77: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x276ad7c: mov    rdi,rax
    0x276ad7f: mov    esi,ebx
    0x276ad81: pop    rbx
    0x276ad82: jmp    1ef1710 <GameCore::Game::VictoryManager::IsVictoryEnabled(GameCore::VictoryTypes) const@plt>
    0x276ad87: xor    eax,eax
    0x276ad89: pop    rbx
    0x276ad8a: ret
    */
    throw "TODO: reconstruct 0x276ad60";
}
// XP2 pending 0x276adc0
GameCore::TeamTypes GameCore::Cache::Game::VictoryManager::GetWinningTeam() const {
    /* XP2 assembly
    0x276adc0: push   rax
    0x276adc1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x276adc6: mov    rdi,rax
    0x276adc9: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x276adce: mov    rdi,rax
    0x276add1: pop    rax
    0x276add2: jmp    1f06c10 <GameCore::Game::VictoryManager::GetWinningTeam() const@plt>
    */
    throw "TODO: reconstruct 0x276adc0";
}
// XP2 pending 0x276ade0
GameCore::VictoryTypes GameCore::Cache::Game::VictoryManager::GetWinningVictoryType() const {
    /* XP2 assembly
    0x276ade0: push   rax
    0x276ade1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x276ade6: mov    rdi,rax
    0x276ade9: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x276adee: mov    rdi,rax
    0x276adf1: pop    rax
    0x276adf2: jmp    1eaf3c0 <GameCore::Game::VictoryManager::GetWinningVictoryType() const@plt>
    */
    throw "TODO: reconstruct 0x276ade0";
}
// XP2 pending 0x276ae00
GameEffects::RequirementSetReference GameCore::Cache::Game::VictoryManager::GetDefeatRequirements(GameCore::DefeatTypes eDefeatType, GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x276ae00: push   rbp
    0x276ae01: push   r14
    0x276ae03: push   rbx
    0x276ae04: mov    r14d,ecx
    0x276ae07: mov    rbx,rdi
    0x276ae0a: mov    edi,edx
    0x276ae0c: call   1f05810 <GameCore::Types::GetIndex(GameCore::DefeatTypes)@plt>
    0x276ae11: mov    ebp,eax
    0x276ae13: cmp    ebp,0xffffffff
    0x276ae16: je     276ae37
    0x276ae18: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x276ae1d: mov    rdi,rax
    0x276ae20: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x276ae25: mov    rdi,rbx
    0x276ae28: mov    rsi,rax
    0x276ae2b: mov    edx,ebp
    0x276ae2d: mov    ecx,r14d
    0x276ae30: call   1e01d90 <GameCore::Game::VictoryManager::GetDefeatRequirements(GameCore::DefeatTypes, GameCore::PlayerTypes)@plt>
    0x276ae35: jmp    276ae3d
    0x276ae37: xorps  xmm0,xmm0
    0x276ae3a: movups XMMWORD PTR [rbx],xmm0
    0x276ae3d: mov    rax,rbx
    0x276ae40: pop    rbx
    0x276ae41: pop    r14
    0x276ae43: pop    rbp
    0x276ae44: ret
    */
    throw "TODO: reconstruct 0x276ae00";
}
// XP2 pending 0x276ae50
GameEffects::RequirementSetReference GameCore::Cache::Game::VictoryManager::GetVictoryRequirements(GameCore::VictoryTypes eVictoryType, GameCore::TeamTypes team) const {
    /* XP2 assembly
    0x276ae50: push   rbp
    0x276ae51: push   r14
    0x276ae53: push   rbx
    0x276ae54: mov    r14d,ecx
    0x276ae57: mov    rbx,rdi
    0x276ae5a: mov    edi,edx
    0x276ae5c: call   1f59c00 <GameCore::Types::GetIndex(GameCore::VictoryTypes)@plt>
    0x276ae61: mov    ebp,eax
    0x276ae63: cmp    ebp,0xffffffff
    0x276ae66: je     276ae87
    0x276ae68: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x276ae6d: mov    rdi,rax
    0x276ae70: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x276ae75: mov    rdi,rbx
    0x276ae78: mov    rsi,rax
    0x276ae7b: mov    edx,ebp
    0x276ae7d: mov    ecx,r14d
    0x276ae80: call   1ee1fa0 <GameCore::Game::VictoryManager::GetVictoryRequirements(GameCore::VictoryTypes, GameCore::TeamTypes)@plt>
    0x276ae85: jmp    276ae8d
    0x276ae87: xorps  xmm0,xmm0
    0x276ae8a: movups XMMWORD PTR [rbx],xmm0
    0x276ae8d: mov    rax,rbx
    0x276ae90: pop    rbx
    0x276ae91: pop    r14
    0x276ae93: pop    rbp
    0x276ae94: ret
    */
    throw "TODO: reconstruct 0x276ae50";
}
// XP2 pending 0x276aea0
bool GameCore::Cache::Game::VictoryManager::GetVictoryProgress(GameCore::TeamTypes eTeam, GameCore::VictoryTypes eVictoryType, int & current, int & total) const {
    /* XP2 assembly
    0x276aea0: push   rbp
    0x276aea1: push   r15
    0x276aea3: push   r14
    0x276aea5: push   r12
    0x276aea7: push   rbx
    0x276aea8: mov    r14,r8
    0x276aeab: mov    r15,rcx
    0x276aeae: mov    ebp,esi
    0x276aeb0: mov    r12,rdi
    0x276aeb3: mov    edi,edx
    0x276aeb5: call   1f59c00 <GameCore::Types::GetIndex(GameCore::VictoryTypes)@plt>
    0x276aeba: mov    ebx,eax
    0x276aebc: cmp    ebx,0xffffffff
    0x276aebf: je     276af32
    0x276aec1: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x276aec6: mov    rcx,QWORD PTR [rax]
    0x276aec9: mov    rdi,rax
    0x276aecc: call   QWORD PTR [rcx+0x48]
    0x276aecf: test   al,al
    0x276aed1: je     276af06
    0x276aed3: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x276aed8: mov    rdi,rax
    0x276aedb: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x276aee0: mov    rdi,rax
    0x276aee3: mov    esi,ebp
    0x276aee5: mov    edx,ebx
    0x276aee7: mov    rcx,r15
    0x276aeea: mov    r8,r14
    0x276aeed: call   1f96f60 <GameCore::Game::VictoryManager::GetVictoryProgress(GameCore::TeamTypes, GameCore::VictoryTypes, int&, int&) const@plt>
    0x276aef2: mov    ebx,eax
    0x276aef4: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x276aef9: mov    rcx,QWORD PTR [rax]
    0x276aefc: mov    rdi,rax
    0x276aeff: call   QWORD PTR [rcx+0x38]
    0x276af02: mov    eax,ebx
    0x276af04: jmp    276af34
    0x276af06: mov    rax,QWORD PTR [r12]
    0x276af0a: mov    rcx,QWORD PTR [r12+0x8]
    0x276af0f: cmp    rax,rcx
    0x276af12: je     276af32
    0x276af14: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x276af20: cmp    DWORD PTR [rax],ebp
    0x276af22: jne    276af29
    0x276af24: cmp    DWORD PTR [rax+0x4],ebx
    0x276af27: je     276af3d
    0x276af29: add    rax,0x10
    0x276af2d: cmp    rcx,rax
    0x276af30: jne    276af20
    0x276af32: xor    eax,eax
    0x276af34: pop    rbx
    0x276af35: pop    r12
    0x276af37: pop    r14
    0x276af39: pop    r15
    0x276af3b: pop    rbp
    0x276af3c: ret
    0x276af3d: mov    ecx,DWORD PTR [rax+0x8]
    0x276af40: mov    DWORD PTR [r15],ecx
    0x276af43: mov    eax,DWORD PTR [rax+0xc]
    0x276af46: mov    DWORD PTR [r14],eax
    0x276af49: mov    al,0x1
    0x276af4b: jmp    276af34
    */
    throw "TODO: reconstruct 0x276aea0";
}
// XP2 pending 0x276acb0
void GameCore::Cache::Game::VictoryManager::Fill(const GameCore::Game::VictoryManager * pkGameVictoryManager, GameCore::Cache::Game::VictoryManager::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x276acb0: jmp    1e62fd0 <GameCore::Game::VictoryManager::Fill(std::__1::vector<std::__1::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int>, std::__1::allocator<std::__1::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int> > >&) const@plt>
    */
    throw "TODO: reconstruct 0x276acb0";
}
// XP2 pending 0x276ad00
void GameCore::Cache::Game::VictoryManager::Check(const GameCore::Game::VictoryManager * pkGameVictoryManager, const GameCore::Cache::Game::VictoryManager::Values & kValues) {
    /* XP2 assembly
    0x276ad00: push   r14
    0x276ad02: push   rbx
    0x276ad03: sub    rsp,0x18
    0x276ad07: mov    rbx,rdi
    0x276ad0a: mov    r14,rsp
    0x276ad0d: mov    rdi,r14
    0x276ad10: call   1eea4f0 <GameCore::Cache::Game::VictoryManager::Values::Values()@plt>
    0x276ad15: xor    edx,edx
    0x276ad17: mov    rdi,rbx
    0x276ad1a: mov    rsi,r14
    0x276ad1d: call   1e3ea80 <GameCore::Cache::Game::VictoryManager::Fill(GameCore::Game::VictoryManager const*, GameCore::Cache::Game::VictoryManager::Values&, bool)@plt>
    0x276ad22: mov    rdi,rsp
    0x276ad25: call   1e91cc0 <GameCore::Cache::Game::VictoryManager::Values::~Values()@plt>
    0x276ad2a: add    rsp,0x18
    0x276ad2e: pop    rbx
    0x276ad2f: pop    r14
    0x276ad31: ret
    0x276ad32: mov    rbx,rax
    0x276ad35: mov    rdi,rsp
    0x276ad38: call   1e91cc0 <GameCore::Cache::Game::VictoryManager::Values::~Values()@plt>
    0x276ad3d: mov    rdi,rbx
    0x276ad40: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x276ad00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::VictoryManager::Values
// XP2 pending 0x276af50
GameCore::Cache::Game::VictoryManager::Values::Values() {
    /* XP2 assembly
    0x276af50: xorps  xmm0,xmm0
    0x276af53: movups XMMWORD PTR [rdi],xmm0
    0x276af56: mov    QWORD PTR [rdi+0x10],0x0
    0x276af5e: ret
    */
    throw "TODO: reconstruct 0x276af50";
}
// XP2 pending 0x276af60
GameCore::Cache::Game::VictoryManager::Values::~Values() {
    /* XP2 assembly
    0x276af60: jmp    1e37330 <std::__1::__vector_base<std::__1::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int>, std::__1::allocator<std::__1::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int> > >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x276af60";
}
// XP2 pending 0x276af70
GameCore::Cache::Game::VictoryManager::Values & GameCore::Cache::Game::VictoryManager::Values::operator=(const GameCore::Cache::Game::VictoryManager::Values &) {
    /* XP2 assembly
    0x276af70: push   rbx
    0x276af71: mov    rbx,rdi
    0x276af74: cmp    rbx,rsi
    0x276af77: je     276af8b
    0x276af79: mov    rax,QWORD PTR [rsi]
    0x276af7c: mov    rdx,QWORD PTR [rsi+0x8]
    0x276af80: mov    rdi,rbx
    0x276af83: mov    rsi,rax
    0x276af86: call   1e1aed0 <std::__1::enable_if<__is_forward_iterator<std::__1::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int>*>::value&&is_constructible<std::__1::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int>, std::__1::iterator_traits<std::__1::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int>*>::reference>::value, void>::type std::__1::vector<std::__1::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int>, std::__1::allocator<std::__1::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int> > >::assign<std::__1::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int>*>(std::__1::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int>*, std::__1::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int>*)@plt>
    0x276af8b: mov    rax,rbx
    0x276af8e: pop    rbx
    0x276af8f: ret
    */
    throw "TODO: reconstruct 0x276af70";
}
#endif // XP2 scaffold
