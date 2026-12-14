
#if 0 // XP2 scaffold
// GameCore::Cache::Game::Eras
// XP2 pending 0x274a200
GameCore::Cache::Game::Eras::Eras() {
    /* XP2 assembly
    0x274a200: jmp    1fa7a30 <GameCore::Cache::Game::Eras::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x274a200";
}
// XP2 pending 0x274a210
GameCore::Cache::Game::Eras::~Eras() {
    /* XP2 assembly
    0x274a210: jmp    1f3b3e0 <GameCore::Cache::Game::Eras::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x274a210";
}
// XP2 pending 0x274a220
void GameCore::Cache::Game::Eras::Initialize(const GameCore::Game::Eras * pkEras, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x274a220: mov    rax,rdi
    0x274a223: xor    edx,edx
    0x274a225: mov    rdi,rsi
    0x274a228: mov    rsi,rax
    0x274a22b: jmp    1fa7a20 <GameCore::Cache::Game::Eras::Fill(GameCore::Game::Eras const*, GameCore::Cache::Game::Eras::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x274a220";
}
// XP2 pending 0x274aad0
void GameCore::Cache::Game::Eras::Uninitialize() {
    /* XP2 assembly
    0x274aad0: ret
    */
    throw "TODO: reconstruct 0x274aad0";
}
// XP2 pending 0x274aae0
void GameCore::Cache::Game::Eras::Update(const GameCore::Game::Eras * pkEras, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x274aae0: push   r14
    0x274aae2: push   rbx
    0x274aae3: push   rax
    0x274aae4: mov    rbx,rsi
    0x274aae7: mov    r14,rdi
    0x274aaea: test   ecx,ecx
    0x274aaec: je     274aaf6
    0x274aaee: mov    rdi,rbx
    0x274aaf1: call   1f01840 <GameCore::Cache::Game::Eras::Check(GameCore::Game::Eras const*, GameCore::Cache::Game::Eras::Values const&)@plt>
    0x274aaf6: xor    edx,edx
    0x274aaf8: mov    rdi,rbx
    0x274aafb: mov    rsi,r14
    0x274aafe: add    rsp,0x8
    0x274ab02: pop    rbx
    0x274ab03: pop    r14
    0x274ab05: jmp    1fa7a20 <GameCore::Cache::Game::Eras::Fill(GameCore::Game::Eras const*, GameCore::Cache::Game::Eras::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x274aae0";
}
// XP2 pending 0x274ab70
void GameCore::Cache::Game::Eras::Update(const GameCore::Cache::GameEras::EventStream::Entry & kEventEntry) {
    /* XP2 assembly
    0x274ab70: jmp    1f74a10 <GameCore::Cache::Game::Eras::Values::operator=(GameCore::Cache::Game::Eras::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x274ab70";
}
// XP2 pending 0x274ab80
GameCore::EraTypes GameCore::Cache::Game::Eras::GetCurrentEra() const {
    /* XP2 assembly
    0x274ab80: mov    eax,DWORD PTR [rdi]
    0x274ab82: ret
    */
    throw "TODO: reconstruct 0x274ab80";
}
// XP2 pending 0x274ab90
int GameCore::Cache::Game::Eras::GetCurrentEraStartTurn() const {
    /* XP2 assembly
    0x274ab90: mov    eax,DWORD PTR [rdi+0x8]
    0x274ab93: ret
    */
    throw "TODO: reconstruct 0x274ab90";
}
// XP2 pending 0x274aba0
int GameCore::Cache::Game::Eras::GetCurrentEraMinimumEndTurn() const {
    /* XP2 assembly
    0x274aba0: mov    eax,DWORD PTR [rdi+0xc]
    0x274aba3: ret
    */
    throw "TODO: reconstruct 0x274aba0";
}
// XP2 pending 0x274abb0
int GameCore::Cache::Game::Eras::GetCurrentEraMaximumEndTurn() const {
    /* XP2 assembly
    0x274abb0: mov    eax,DWORD PTR [rdi+0x10]
    0x274abb3: ret
    */
    throw "TODO: reconstruct 0x274abb0";
}
// XP2 pending 0x274abc0
int GameCore::Cache::Game::Eras::GetCurrentEraNumPlayersMoreAdvanced() const {
    /* XP2 assembly
    0x274abc0: mov    eax,DWORD PTR [rdi+0x14]
    0x274abc3: ret
    */
    throw "TODO: reconstruct 0x274abc0";
}
// XP2 pending 0x274abd0
int GameCore::Cache::Game::Eras::GetCurrentEraNumPlayersAsOrLessAdvanced() const {
    /* XP2 assembly
    0x274abd0: mov    eax,DWORD PTR [rdi+0x18]
    0x274abd3: ret
    */
    throw "TODO: reconstruct 0x274abd0";
}
// XP2 pending 0x274abe0
int GameCore::Cache::Game::Eras::GetNextEraCountdown() const {
    /* XP2 assembly
    0x274abe0: mov    eax,DWORD PTR [rdi+0x1c]
    0x274abe3: ret
    */
    throw "TODO: reconstruct 0x274abe0";
}
// XP2 pending 0x274abf0
bool GameCore::Cache::Game::Eras::HasGoldenAge(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274abf0: push   rbp
    0x274abf1: push   rbx
    0x274abf2: push   rax
    0x274abf3: mov    ebp,esi
    0x274abf5: mov    rbx,rdi
    0x274abf8: test   ebp,ebp
    0x274abfa: js     274ac1f
    0x274abfc: add    rbx,0x20
    0x274ac00: mov    rdi,rbx
    0x274ac03: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274ac08: cmp    eax,ebp
    0x274ac0a: jle    274ac1f
    0x274ac0c: movsxd rsi,ebp
    0x274ac0f: mov    rdi,rbx
    0x274ac12: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274ac17: cmp    BYTE PTR [rax],0x0
    0x274ac1a: setne  al
    0x274ac1d: jmp    274ac21
    0x274ac1f: xor    eax,eax
    0x274ac21: add    rsp,0x8
    0x274ac25: pop    rbx
    0x274ac26: pop    rbp
    0x274ac27: ret
    */
    throw "TODO: reconstruct 0x274abf0";
}
// XP2 pending 0x274ac30
bool GameCore::Cache::Game::Eras::HasHeroicGoldenAge(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274ac30: push   rbp
    0x274ac31: push   rbx
    0x274ac32: push   rax
    0x274ac33: mov    ebp,esi
    0x274ac35: mov    rbx,rdi
    0x274ac38: test   ebp,ebp
    0x274ac3a: js     274ac5f
    0x274ac3c: add    rbx,0x60
    0x274ac40: mov    rdi,rbx
    0x274ac43: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274ac48: cmp    eax,ebp
    0x274ac4a: jle    274ac5f
    0x274ac4c: movsxd rsi,ebp
    0x274ac4f: mov    rdi,rbx
    0x274ac52: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274ac57: cmp    BYTE PTR [rax],0x0
    0x274ac5a: setne  al
    0x274ac5d: jmp    274ac61
    0x274ac5f: xor    eax,eax
    0x274ac61: add    rsp,0x8
    0x274ac65: pop    rbx
    0x274ac66: pop    rbp
    0x274ac67: ret
    */
    throw "TODO: reconstruct 0x274ac30";
}
// XP2 pending 0x274ac70
bool GameCore::Cache::Game::Eras::HasDarkAge(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274ac70: push   rbp
    0x274ac71: push   rbx
    0x274ac72: push   rax
    0x274ac73: mov    ebp,esi
    0x274ac75: mov    rbx,rdi
    0x274ac78: test   ebp,ebp
    0x274ac7a: js     274aca2
    0x274ac7c: add    rbx,0xa0
    0x274ac83: mov    rdi,rbx
    0x274ac86: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274ac8b: cmp    eax,ebp
    0x274ac8d: jle    274aca2
    0x274ac8f: movsxd rsi,ebp
    0x274ac92: mov    rdi,rbx
    0x274ac95: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274ac9a: cmp    BYTE PTR [rax],0x0
    0x274ac9d: setne  al
    0x274aca0: jmp    274aca4
    0x274aca2: xor    eax,eax
    0x274aca4: add    rsp,0x8
    0x274aca8: pop    rbx
    0x274aca9: pop    rbp
    0x274acaa: ret
    */
    throw "TODO: reconstruct 0x274ac70";
}
// XP2 pending 0x274acb0
void GameCore::Cache::Game::Eras::GetPlayerCommemorateChoices(GameCore::PlayerTypes ePlayer, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> & vChoices) const {
    /* XP2 assembly
    0x274acb0: push   rbp
    0x274acb1: push   r14
    0x274acb3: push   rbx
    0x274acb4: mov    r14,rdx
    0x274acb7: mov    ebp,esi
    0x274acb9: mov    rbx,rdi
    0x274acbc: mov    rdi,r14
    0x274acbf: call   1f0e080 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::clear()@plt>
    0x274acc4: test   ebp,ebp
    0x274acc6: js     274acf1
    0x274acc8: add    rbx,0x5b20
    0x274accf: mov    rdi,rbx
    0x274acd2: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274acd7: cmp    eax,ebp
    0x274acd9: jle    274acf1
    0x274acdb: movsxd rsi,ebp
    0x274acde: mov    rdi,rbx
    0x274ace1: call   1f8b940 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::operator[](unsigned long) const@plt>
    0x274ace6: mov    rdi,r14
    0x274ace9: mov    rsi,rax
    0x274acec: call   1ef39d0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x274acf1: pop    rbx
    0x274acf2: pop    r14
    0x274acf4: pop    rbp
    0x274acf5: ret
    */
    throw "TODO: reconstruct 0x274acb0";
}
// XP2 pending 0x274ad00
void GameCore::Cache::Game::Eras::GetPlayerComplimentChoices(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vChoices) const {
    /* XP2 assembly
    0x274ad00: push   rbp
    0x274ad01: push   r14
    0x274ad03: push   rbx
    0x274ad04: mov    r14,rdx
    0x274ad07: mov    ebp,esi
    0x274ad09: mov    rbx,rdi
    0x274ad0c: mov    rdi,r14
    0x274ad0f: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x274ad14: test   ebp,ebp
    0x274ad16: js     274ad42
    0x274ad18: add    rbx,0x5b20
    0x274ad1f: mov    rdi,rbx
    0x274ad22: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274ad27: cmp    eax,ebp
    0x274ad29: jle    274ad42
    0x274ad2b: movsxd rsi,ebp
    0x274ad2e: mov    rdi,rbx
    0x274ad31: call   1f8b940 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::operator[](unsigned long) const@plt>
    0x274ad36: lea    rsi,[rax+0x20]
    0x274ad3a: mov    rdi,r14
    0x274ad3d: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274ad42: pop    rbx
    0x274ad43: pop    r14
    0x274ad45: pop    rbp
    0x274ad46: ret
    */
    throw "TODO: reconstruct 0x274ad00";
}
// XP2 pending 0x274ad50
int GameCore::Cache::Game::Eras::GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274ad50: push   rbp
    0x274ad51: push   r14
    0x274ad53: push   rbx
    0x274ad54: mov    r14d,esi
    0x274ad57: mov    rbx,rdi
    0x274ad5a: xor    ebp,ebp
    0x274ad5c: test   r14d,r14d
    0x274ad5f: js     274adab
    0x274ad61: add    rbx,0x120
    0x274ad68: mov    rdi,rbx
    0x274ad6b: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274ad70: cmp    eax,r14d
    0x274ad73: jle    274adab
    0x274ad75: movsxd rsi,r14d
    0x274ad78: mov    rdi,rbx
    0x274ad7b: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274ad80: mov    r14,rax
    0x274ad83: mov    rdi,r14
    0x274ad86: call   1f1b550 <eastl::vector<int, eastl::allocator>::begin() const@plt>
    0x274ad8b: mov    rbx,rax
    0x274ad8e: mov    rdi,r14
    0x274ad91: call   1eab150 <eastl::vector<int, eastl::allocator>::end() const@plt>
    0x274ad96: cmp    rbx,rax
    0x274ad99: je     274adab
    0x274ad9b: xor    ebp,ebp
    0x274ad9d: nop    DWORD PTR [rax]
    0x274ada0: add    ebp,DWORD PTR [rbx]
    0x274ada2: add    rbx,0x4
    0x274ada6: cmp    rax,rbx
    0x274ada9: jne    274ada0
    0x274adab: mov    eax,ebp
    0x274adad: pop    rbx
    0x274adae: pop    r14
    0x274adb0: pop    rbp
    0x274adb1: ret
    */
    throw "TODO: reconstruct 0x274ad50";
}
// XP2 pending 0x274adc0
int GameCore::Cache::Game::Eras::GetPlayerPreviousScore(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274adc0: push   rbp
    0x274adc1: push   r14
    0x274adc3: push   rbx
    0x274adc4: mov    r14d,esi
    0x274adc7: mov    rbx,rdi
    0x274adca: xor    ebp,ebp
    0x274adcc: test   r14d,r14d
    0x274adcf: js     274ae1b
    0x274add1: add    rbx,0x1f20
    0x274add8: mov    rdi,rbx
    0x274addb: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274ade0: cmp    eax,r14d
    0x274ade3: jle    274ae1b
    0x274ade5: movsxd rsi,r14d
    0x274ade8: mov    rdi,rbx
    0x274adeb: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274adf0: mov    r14,rax
    0x274adf3: mov    rdi,r14
    0x274adf6: call   1f1b550 <eastl::vector<int, eastl::allocator>::begin() const@plt>
    0x274adfb: mov    rbx,rax
    0x274adfe: mov    rdi,r14
    0x274ae01: call   1eab150 <eastl::vector<int, eastl::allocator>::end() const@plt>
    0x274ae06: cmp    rbx,rax
    0x274ae09: je     274ae1b
    0x274ae0b: xor    ebp,ebp
    0x274ae0d: nop    DWORD PTR [rax]
    0x274ae10: add    ebp,DWORD PTR [rbx]
    0x274ae12: add    rbx,0x4
    0x274ae16: cmp    rax,rbx
    0x274ae19: jne    274ae10
    0x274ae1b: mov    eax,ebp
    0x274ae1d: pop    rbx
    0x274ae1e: pop    r14
    0x274ae20: pop    rbp
    0x274ae21: ret
    */
    throw "TODO: reconstruct 0x274adc0";
}
// XP2 pending 0x274ae30
void GameCore::Cache::Game::Eras::GetPlayerCurrentEraScores(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vScores) const {
    /* XP2 assembly
    0x274ae30: push   rbp
    0x274ae31: push   r14
    0x274ae33: push   rbx
    0x274ae34: mov    r14,rdx
    0x274ae37: mov    ebp,esi
    0x274ae39: mov    rbx,rdi
    0x274ae3c: mov    rdi,r14
    0x274ae3f: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x274ae44: test   ebp,ebp
    0x274ae46: js     274ae71
    0x274ae48: add    rbx,0x120
    0x274ae4f: mov    rdi,rbx
    0x274ae52: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274ae57: cmp    eax,ebp
    0x274ae59: jle    274ae71
    0x274ae5b: movsxd rsi,ebp
    0x274ae5e: mov    rdi,rbx
    0x274ae61: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274ae66: mov    rdi,r14
    0x274ae69: mov    rsi,rax
    0x274ae6c: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274ae71: pop    rbx
    0x274ae72: pop    r14
    0x274ae74: pop    rbp
    0x274ae75: ret
    */
    throw "TODO: reconstruct 0x274ae30";
}
// XP2 pending 0x274ae80
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerTechBoost(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274ae80: push   rbp
    0x274ae81: push   r14
    0x274ae83: push   rbx
    0x274ae84: mov    ebp,esi
    0x274ae86: mov    rbx,rdi
    0x274ae89: xor    r14d,r14d
    0x274ae8c: test   ebp,ebp
    0x274ae8e: js     274aeb6
    0x274ae90: lea    rdi,[rbx+0x1f20]
    0x274ae97: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274ae9c: cmp    eax,ebp
    0x274ae9e: jle    274aeb6
    0x274aea0: add    rbx,0x120
    0x274aea7: movsxd rsi,ebp
    0x274aeaa: mov    rdi,rbx
    0x274aead: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274aeb2: mov    r14d,DWORD PTR [rax+0x20]
    0x274aeb6: mov    eax,r14d
    0x274aeb9: pop    rbx
    0x274aeba: pop    r14
    0x274aebc: pop    rbp
    0x274aebd: ret
    */
    throw "TODO: reconstruct 0x274ae80";
}
// XP2 pending 0x274aec0
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274aec0: push   rbp
    0x274aec1: push   r14
    0x274aec3: push   rbx
    0x274aec4: mov    ebp,esi
    0x274aec6: mov    rbx,rdi
    0x274aec9: xor    r14d,r14d
    0x274aecc: test   ebp,ebp
    0x274aece: js     274aef6
    0x274aed0: lea    rdi,[rbx+0x1f20]
    0x274aed7: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274aedc: cmp    eax,ebp
    0x274aede: jle    274aef6
    0x274aee0: add    rbx,0x120
    0x274aee7: movsxd rsi,ebp
    0x274aeea: mov    rdi,rbx
    0x274aeed: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274aef2: mov    r14d,DWORD PTR [rax+0x24]
    0x274aef6: mov    eax,r14d
    0x274aef9: pop    rbx
    0x274aefa: pop    r14
    0x274aefc: pop    rbp
    0x274aefd: ret
    */
    throw "TODO: reconstruct 0x274aec0";
}
// XP2 pending 0x274af00
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274af00: push   rbp
    0x274af01: push   r14
    0x274af03: push   rbx
    0x274af04: mov    ebp,esi
    0x274af06: mov    rbx,rdi
    0x274af09: xor    r14d,r14d
    0x274af0c: test   ebp,ebp
    0x274af0e: js     274af32
    0x274af10: add    rbx,0x120
    0x274af17: mov    rdi,rbx
    0x274af1a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274af1f: cmp    eax,ebp
    0x274af21: jle    274af32
    0x274af23: movsxd rsi,ebp
    0x274af26: mov    rdi,rbx
    0x274af29: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274af2e: mov    r14d,DWORD PTR [rax+0x28]
    0x274af32: mov    eax,r14d
    0x274af35: pop    rbx
    0x274af36: pop    r14
    0x274af38: pop    rbp
    0x274af39: ret
    */
    throw "TODO: reconstruct 0x274af00";
}
// XP2 pending 0x274af40
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274af40: push   rbp
    0x274af41: push   r14
    0x274af43: push   rbx
    0x274af44: mov    ebp,esi
    0x274af46: mov    rbx,rdi
    0x274af49: xor    r14d,r14d
    0x274af4c: test   ebp,ebp
    0x274af4e: js     274af72
    0x274af50: add    rbx,0x120
    0x274af57: mov    rdi,rbx
    0x274af5a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274af5f: cmp    eax,ebp
    0x274af61: jle    274af72
    0x274af63: movsxd rsi,ebp
    0x274af66: mov    rdi,rbx
    0x274af69: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274af6e: mov    r14d,DWORD PTR [rax+0x2c]
    0x274af72: mov    eax,r14d
    0x274af75: pop    rbx
    0x274af76: pop    r14
    0x274af78: pop    rbp
    0x274af79: ret
    */
    throw "TODO: reconstruct 0x274af40";
}
// XP2 pending 0x274af80
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274af80: push   rbp
    0x274af81: push   r14
    0x274af83: push   rbx
    0x274af84: mov    ebp,esi
    0x274af86: mov    rbx,rdi
    0x274af89: xor    r14d,r14d
    0x274af8c: test   ebp,ebp
    0x274af8e: js     274afb6
    0x274af90: lea    rdi,[rbx+0x1f20]
    0x274af97: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274af9c: cmp    eax,ebp
    0x274af9e: jle    274afb6
    0x274afa0: add    rbx,0x120
    0x274afa7: movsxd rsi,ebp
    0x274afaa: mov    rdi,rbx
    0x274afad: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274afb2: mov    r14d,DWORD PTR [rax+0x30]
    0x274afb6: mov    eax,r14d
    0x274afb9: pop    rbx
    0x274afba: pop    r14
    0x274afbc: pop    rbp
    0x274afbd: ret
    */
    throw "TODO: reconstruct 0x274af80";
}
// XP2 pending 0x274afc0
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274afc0: push   rbp
    0x274afc1: push   r14
    0x274afc3: push   rbx
    0x274afc4: mov    ebp,esi
    0x274afc6: mov    rbx,rdi
    0x274afc9: xor    r14d,r14d
    0x274afcc: test   ebp,ebp
    0x274afce: js     274aff6
    0x274afd0: lea    rdi,[rbx+0x1f20]
    0x274afd7: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274afdc: cmp    eax,ebp
    0x274afde: jle    274aff6
    0x274afe0: add    rbx,0x120
    0x274afe7: movsxd rsi,ebp
    0x274afea: mov    rdi,rbx
    0x274afed: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274aff2: mov    r14d,DWORD PTR [rax+0x34]
    0x274aff6: mov    eax,r14d
    0x274aff9: pop    rbx
    0x274affa: pop    r14
    0x274affc: pop    rbp
    0x274affd: ret
    */
    throw "TODO: reconstruct 0x274afc0";
}
// XP2 pending 0x274b000
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b000: push   rbp
    0x274b001: push   r14
    0x274b003: push   rbx
    0x274b004: mov    ebp,esi
    0x274b006: mov    rbx,rdi
    0x274b009: xor    r14d,r14d
    0x274b00c: test   ebp,ebp
    0x274b00e: js     274b036
    0x274b010: lea    rdi,[rbx+0x1f20]
    0x274b017: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b01c: cmp    eax,ebp
    0x274b01e: jle    274b036
    0x274b020: add    rbx,0x120
    0x274b027: movsxd rsi,ebp
    0x274b02a: mov    rdi,rbx
    0x274b02d: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b032: mov    r14d,DWORD PTR [rax+0x38]
    0x274b036: mov    eax,r14d
    0x274b039: pop    rbx
    0x274b03a: pop    r14
    0x274b03c: pop    rbp
    0x274b03d: ret
    */
    throw "TODO: reconstruct 0x274b000";
}
// XP2 pending 0x274b040
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b040: push   rbp
    0x274b041: push   r14
    0x274b043: push   rbx
    0x274b044: mov    ebp,esi
    0x274b046: mov    rbx,rdi
    0x274b049: xor    r14d,r14d
    0x274b04c: test   ebp,ebp
    0x274b04e: js     274b076
    0x274b050: lea    rdi,[rbx+0x1f20]
    0x274b057: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b05c: cmp    eax,ebp
    0x274b05e: jle    274b076
    0x274b060: add    rbx,0x120
    0x274b067: movsxd rsi,ebp
    0x274b06a: mov    rdi,rbx
    0x274b06d: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b072: mov    r14d,DWORD PTR [rax+0x3c]
    0x274b076: mov    eax,r14d
    0x274b079: pop    rbx
    0x274b07a: pop    r14
    0x274b07c: pop    rbp
    0x274b07d: ret
    */
    throw "TODO: reconstruct 0x274b040";
}
// XP2 pending 0x274b080
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b080: push   rbp
    0x274b081: push   r14
    0x274b083: push   rbx
    0x274b084: mov    ebp,esi
    0x274b086: mov    rbx,rdi
    0x274b089: xor    r14d,r14d
    0x274b08c: test   ebp,ebp
    0x274b08e: js     274b0b6
    0x274b090: lea    rdi,[rbx+0x1f20]
    0x274b097: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b09c: cmp    eax,ebp
    0x274b09e: jle    274b0b6
    0x274b0a0: add    rbx,0x120
    0x274b0a7: movsxd rsi,ebp
    0x274b0aa: mov    rdi,rbx
    0x274b0ad: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b0b2: mov    r14d,DWORD PTR [rax+0x40]
    0x274b0b6: mov    eax,r14d
    0x274b0b9: pop    rbx
    0x274b0ba: pop    r14
    0x274b0bc: pop    rbp
    0x274b0bd: ret
    */
    throw "TODO: reconstruct 0x274b080";
}
// XP2 pending 0x274b0c0
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b0c0: push   rbp
    0x274b0c1: push   r14
    0x274b0c3: push   rbx
    0x274b0c4: mov    ebp,esi
    0x274b0c6: mov    rbx,rdi
    0x274b0c9: xor    r14d,r14d
    0x274b0cc: test   ebp,ebp
    0x274b0ce: js     274b0f6
    0x274b0d0: lea    rdi,[rbx+0x1f20]
    0x274b0d7: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b0dc: cmp    eax,ebp
    0x274b0de: jle    274b0f6
    0x274b0e0: add    rbx,0x120
    0x274b0e7: movsxd rsi,ebp
    0x274b0ea: mov    rdi,rbx
    0x274b0ed: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b0f2: mov    r14d,DWORD PTR [rax+0x44]
    0x274b0f6: mov    eax,r14d
    0x274b0f9: pop    rbx
    0x274b0fa: pop    r14
    0x274b0fc: pop    rbp
    0x274b0fd: ret
    */
    throw "TODO: reconstruct 0x274b0c0";
}
// XP2 pending 0x274b100
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b100: push   rbp
    0x274b101: push   r14
    0x274b103: push   rbx
    0x274b104: mov    ebp,esi
    0x274b106: mov    rbx,rdi
    0x274b109: xor    r14d,r14d
    0x274b10c: test   ebp,ebp
    0x274b10e: js     274b136
    0x274b110: lea    rdi,[rbx+0x1f20]
    0x274b117: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b11c: cmp    eax,ebp
    0x274b11e: jle    274b136
    0x274b120: add    rbx,0x120
    0x274b127: movsxd rsi,ebp
    0x274b12a: mov    rdi,rbx
    0x274b12d: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b132: mov    r14d,DWORD PTR [rax+0x48]
    0x274b136: mov    eax,r14d
    0x274b139: pop    rbx
    0x274b13a: pop    r14
    0x274b13c: pop    rbp
    0x274b13d: ret
    */
    throw "TODO: reconstruct 0x274b100";
}
// XP2 pending 0x274b140
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b140: push   rbp
    0x274b141: push   r14
    0x274b143: push   rbx
    0x274b144: mov    ebp,esi
    0x274b146: mov    rbx,rdi
    0x274b149: xor    r14d,r14d
    0x274b14c: test   ebp,ebp
    0x274b14e: js     274b176
    0x274b150: lea    rdi,[rbx+0x1f20]
    0x274b157: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b15c: cmp    eax,ebp
    0x274b15e: jle    274b176
    0x274b160: add    rbx,0x120
    0x274b167: movsxd rsi,ebp
    0x274b16a: mov    rdi,rbx
    0x274b16d: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b172: mov    r14d,DWORD PTR [rax+0x4c]
    0x274b176: mov    eax,r14d
    0x274b179: pop    rbx
    0x274b17a: pop    r14
    0x274b17c: pop    rbp
    0x274b17d: ret
    */
    throw "TODO: reconstruct 0x274b140";
}
// XP2 pending 0x274b180
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b180: push   rbp
    0x274b181: push   r14
    0x274b183: push   rbx
    0x274b184: mov    ebp,esi
    0x274b186: mov    rbx,rdi
    0x274b189: xor    r14d,r14d
    0x274b18c: test   ebp,ebp
    0x274b18e: js     274b1b6
    0x274b190: lea    rdi,[rbx+0x1f20]
    0x274b197: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b19c: cmp    eax,ebp
    0x274b19e: jle    274b1b6
    0x274b1a0: add    rbx,0x120
    0x274b1a7: movsxd rsi,ebp
    0x274b1aa: mov    rdi,rbx
    0x274b1ad: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b1b2: mov    r14d,DWORD PTR [rax+0x50]
    0x274b1b6: mov    eax,r14d
    0x274b1b9: pop    rbx
    0x274b1ba: pop    r14
    0x274b1bc: pop    rbp
    0x274b1bd: ret
    */
    throw "TODO: reconstruct 0x274b180";
}
// XP2 pending 0x274b1c0
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b1c0: push   rbp
    0x274b1c1: push   r14
    0x274b1c3: push   rbx
    0x274b1c4: mov    ebp,esi
    0x274b1c6: mov    rbx,rdi
    0x274b1c9: xor    r14d,r14d
    0x274b1cc: test   ebp,ebp
    0x274b1ce: js     274b1f6
    0x274b1d0: lea    rdi,[rbx+0x1f20]
    0x274b1d7: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b1dc: cmp    eax,ebp
    0x274b1de: jle    274b1f6
    0x274b1e0: add    rbx,0x120
    0x274b1e7: movsxd rsi,ebp
    0x274b1ea: mov    rdi,rbx
    0x274b1ed: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b1f2: mov    r14d,DWORD PTR [rax+0x54]
    0x274b1f6: mov    eax,r14d
    0x274b1f9: pop    rbx
    0x274b1fa: pop    r14
    0x274b1fc: pop    rbp
    0x274b1fd: ret
    */
    throw "TODO: reconstruct 0x274b1c0";
}
// XP2 pending 0x274b200
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b200: push   rbp
    0x274b201: push   r14
    0x274b203: push   rbx
    0x274b204: mov    ebp,esi
    0x274b206: mov    rbx,rdi
    0x274b209: xor    r14d,r14d
    0x274b20c: test   ebp,ebp
    0x274b20e: js     274b236
    0x274b210: lea    rdi,[rbx+0x1f20]
    0x274b217: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b21c: cmp    eax,ebp
    0x274b21e: jle    274b236
    0x274b220: add    rbx,0x120
    0x274b227: movsxd rsi,ebp
    0x274b22a: mov    rdi,rbx
    0x274b22d: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b232: mov    r14d,DWORD PTR [rax+0x58]
    0x274b236: mov    eax,r14d
    0x274b239: pop    rbx
    0x274b23a: pop    r14
    0x274b23c: pop    rbp
    0x274b23d: ret
    */
    throw "TODO: reconstruct 0x274b200";
}
// XP2 pending 0x274b240
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b240: push   rbp
    0x274b241: push   r14
    0x274b243: push   rbx
    0x274b244: mov    ebp,esi
    0x274b246: mov    rbx,rdi
    0x274b249: xor    r14d,r14d
    0x274b24c: test   ebp,ebp
    0x274b24e: js     274b276
    0x274b250: lea    rdi,[rbx+0x1f20]
    0x274b257: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b25c: cmp    eax,ebp
    0x274b25e: jle    274b276
    0x274b260: add    rbx,0x120
    0x274b267: movsxd rsi,ebp
    0x274b26a: mov    rdi,rbx
    0x274b26d: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b272: mov    r14d,DWORD PTR [rax+0x5c]
    0x274b276: mov    eax,r14d
    0x274b279: pop    rbx
    0x274b27a: pop    r14
    0x274b27c: pop    rbp
    0x274b27d: ret
    */
    throw "TODO: reconstruct 0x274b240";
}
// XP2 pending 0x274b280
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b280: push   rbp
    0x274b281: push   r14
    0x274b283: push   rbx
    0x274b284: mov    ebp,esi
    0x274b286: mov    rbx,rdi
    0x274b289: xor    r14d,r14d
    0x274b28c: test   ebp,ebp
    0x274b28e: js     274b2b6
    0x274b290: lea    rdi,[rbx+0x1f20]
    0x274b297: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b29c: cmp    eax,ebp
    0x274b29e: jle    274b2b6
    0x274b2a0: add    rbx,0x120
    0x274b2a7: movsxd rsi,ebp
    0x274b2aa: mov    rdi,rbx
    0x274b2ad: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b2b2: mov    r14d,DWORD PTR [rax+0x60]
    0x274b2b6: mov    eax,r14d
    0x274b2b9: pop    rbx
    0x274b2ba: pop    r14
    0x274b2bc: pop    rbp
    0x274b2bd: ret
    */
    throw "TODO: reconstruct 0x274b280";
}
// XP2 pending 0x274b2c0
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b2c0: push   rbp
    0x274b2c1: push   r14
    0x274b2c3: push   rbx
    0x274b2c4: mov    ebp,esi
    0x274b2c6: mov    rbx,rdi
    0x274b2c9: xor    r14d,r14d
    0x274b2cc: test   ebp,ebp
    0x274b2ce: js     274b2f6
    0x274b2d0: lea    rdi,[rbx+0x1f20]
    0x274b2d7: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b2dc: cmp    eax,ebp
    0x274b2de: jle    274b2f6
    0x274b2e0: add    rbx,0x120
    0x274b2e7: movsxd rsi,ebp
    0x274b2ea: mov    rdi,rbx
    0x274b2ed: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b2f2: mov    r14d,DWORD PTR [rax+0x64]
    0x274b2f6: mov    eax,r14d
    0x274b2f9: pop    rbx
    0x274b2fa: pop    r14
    0x274b2fc: pop    rbp
    0x274b2fd: ret
    */
    throw "TODO: reconstruct 0x274b2c0";
}
// XP2 pending 0x274b300
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b300: push   rbp
    0x274b301: push   r14
    0x274b303: push   rbx
    0x274b304: mov    ebp,esi
    0x274b306: mov    rbx,rdi
    0x274b309: xor    r14d,r14d
    0x274b30c: test   ebp,ebp
    0x274b30e: js     274b336
    0x274b310: lea    rdi,[rbx+0x1f20]
    0x274b317: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b31c: cmp    eax,ebp
    0x274b31e: jle    274b336
    0x274b320: add    rbx,0x120
    0x274b327: movsxd rsi,ebp
    0x274b32a: mov    rdi,rbx
    0x274b32d: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b332: mov    r14d,DWORD PTR [rax+0x68]
    0x274b336: mov    eax,r14d
    0x274b339: pop    rbx
    0x274b33a: pop    r14
    0x274b33c: pop    rbp
    0x274b33d: ret
    */
    throw "TODO: reconstruct 0x274b300";
}
// XP2 pending 0x274b340
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b340: push   rbp
    0x274b341: push   r14
    0x274b343: push   rbx
    0x274b344: mov    ebp,esi
    0x274b346: mov    rbx,rdi
    0x274b349: xor    r14d,r14d
    0x274b34c: test   ebp,ebp
    0x274b34e: js     274b376
    0x274b350: lea    rdi,[rbx+0x1f20]
    0x274b357: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b35c: cmp    eax,ebp
    0x274b35e: jle    274b376
    0x274b360: add    rbx,0x120
    0x274b367: movsxd rsi,ebp
    0x274b36a: mov    rdi,rbx
    0x274b36d: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b372: mov    r14d,DWORD PTR [rax+0x6c]
    0x274b376: mov    eax,r14d
    0x274b379: pop    rbx
    0x274b37a: pop    r14
    0x274b37c: pop    rbp
    0x274b37d: ret
    */
    throw "TODO: reconstruct 0x274b340";
}
// XP2 pending 0x274b380
int GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b380: push   rbp
    0x274b381: push   r14
    0x274b383: push   rbx
    0x274b384: mov    ebp,esi
    0x274b386: mov    rbx,rdi
    0x274b389: xor    r14d,r14d
    0x274b38c: test   ebp,ebp
    0x274b38e: js     274b3b6
    0x274b390: lea    rdi,[rbx+0x1f20]
    0x274b397: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b39c: cmp    eax,ebp
    0x274b39e: jle    274b3b6
    0x274b3a0: add    rbx,0x120
    0x274b3a7: movsxd rsi,ebp
    0x274b3aa: mov    rdi,rbx
    0x274b3ad: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b3b2: mov    r14d,DWORD PTR [rax+0x70]
    0x274b3b6: mov    eax,r14d
    0x274b3b9: pop    rbx
    0x274b3ba: pop    r14
    0x274b3bc: pop    rbp
    0x274b3bd: ret
    */
    throw "TODO: reconstruct 0x274b380";
}
// XP2 pending 0x274b3c0
void GameCore::Cache::Game::Eras::GetPlayerPreviousEraScores(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vScores) const {
    /* XP2 assembly
    0x274b3c0: push   rbp
    0x274b3c1: push   r14
    0x274b3c3: push   rbx
    0x274b3c4: mov    r14,rdx
    0x274b3c7: mov    ebp,esi
    0x274b3c9: mov    rbx,rdi
    0x274b3cc: mov    rdi,r14
    0x274b3cf: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x274b3d4: test   ebp,ebp
    0x274b3d6: js     274b401
    0x274b3d8: add    rbx,0x1f20
    0x274b3df: mov    rdi,rbx
    0x274b3e2: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b3e7: cmp    eax,ebp
    0x274b3e9: jle    274b401
    0x274b3eb: movsxd rsi,ebp
    0x274b3ee: mov    rdi,rbx
    0x274b3f1: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b3f6: mov    rdi,r14
    0x274b3f9: mov    rsi,rax
    0x274b3fc: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274b401: pop    rbx
    0x274b402: pop    r14
    0x274b404: pop    rbp
    0x274b405: ret
    */
    throw "TODO: reconstruct 0x274b3c0";
}
// XP2 pending 0x274b410
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerTechBoost(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b410: push   rbp
    0x274b411: push   r14
    0x274b413: push   rbx
    0x274b414: mov    ebp,esi
    0x274b416: mov    rbx,rdi
    0x274b419: xor    r14d,r14d
    0x274b41c: test   ebp,ebp
    0x274b41e: js     274b442
    0x274b420: add    rbx,0x1f20
    0x274b427: mov    rdi,rbx
    0x274b42a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b42f: cmp    eax,ebp
    0x274b431: jle    274b442
    0x274b433: movsxd rsi,ebp
    0x274b436: mov    rdi,rbx
    0x274b439: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b43e: mov    r14d,DWORD PTR [rax+0x20]
    0x274b442: mov    eax,r14d
    0x274b445: pop    rbx
    0x274b446: pop    r14
    0x274b448: pop    rbp
    0x274b449: ret
    */
    throw "TODO: reconstruct 0x274b410";
}
// XP2 pending 0x274b450
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b450: push   rbp
    0x274b451: push   r14
    0x274b453: push   rbx
    0x274b454: mov    ebp,esi
    0x274b456: mov    rbx,rdi
    0x274b459: xor    r14d,r14d
    0x274b45c: test   ebp,ebp
    0x274b45e: js     274b482
    0x274b460: add    rbx,0x1f20
    0x274b467: mov    rdi,rbx
    0x274b46a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b46f: cmp    eax,ebp
    0x274b471: jle    274b482
    0x274b473: movsxd rsi,ebp
    0x274b476: mov    rdi,rbx
    0x274b479: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b47e: mov    r14d,DWORD PTR [rax+0x24]
    0x274b482: mov    eax,r14d
    0x274b485: pop    rbx
    0x274b486: pop    r14
    0x274b488: pop    rbp
    0x274b489: ret
    */
    throw "TODO: reconstruct 0x274b450";
}
// XP2 pending 0x274b490
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b490: push   rbp
    0x274b491: push   r14
    0x274b493: push   rbx
    0x274b494: mov    ebp,esi
    0x274b496: mov    rbx,rdi
    0x274b499: xor    r14d,r14d
    0x274b49c: test   ebp,ebp
    0x274b49e: js     274b4c2
    0x274b4a0: add    rbx,0x1f20
    0x274b4a7: mov    rdi,rbx
    0x274b4aa: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b4af: cmp    eax,ebp
    0x274b4b1: jle    274b4c2
    0x274b4b3: movsxd rsi,ebp
    0x274b4b6: mov    rdi,rbx
    0x274b4b9: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b4be: mov    r14d,DWORD PTR [rax+0x28]
    0x274b4c2: mov    eax,r14d
    0x274b4c5: pop    rbx
    0x274b4c6: pop    r14
    0x274b4c8: pop    rbp
    0x274b4c9: ret
    */
    throw "TODO: reconstruct 0x274b490";
}
// XP2 pending 0x274b4d0
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b4d0: push   rbp
    0x274b4d1: push   r14
    0x274b4d3: push   rbx
    0x274b4d4: mov    ebp,esi
    0x274b4d6: mov    rbx,rdi
    0x274b4d9: xor    r14d,r14d
    0x274b4dc: test   ebp,ebp
    0x274b4de: js     274b502
    0x274b4e0: add    rbx,0x1f20
    0x274b4e7: mov    rdi,rbx
    0x274b4ea: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b4ef: cmp    eax,ebp
    0x274b4f1: jle    274b502
    0x274b4f3: movsxd rsi,ebp
    0x274b4f6: mov    rdi,rbx
    0x274b4f9: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b4fe: mov    r14d,DWORD PTR [rax+0x2c]
    0x274b502: mov    eax,r14d
    0x274b505: pop    rbx
    0x274b506: pop    r14
    0x274b508: pop    rbp
    0x274b509: ret
    */
    throw "TODO: reconstruct 0x274b4d0";
}
// XP2 pending 0x274b510
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b510: push   rbp
    0x274b511: push   r14
    0x274b513: push   rbx
    0x274b514: mov    ebp,esi
    0x274b516: mov    rbx,rdi
    0x274b519: xor    r14d,r14d
    0x274b51c: test   ebp,ebp
    0x274b51e: js     274b542
    0x274b520: add    rbx,0x1f20
    0x274b527: mov    rdi,rbx
    0x274b52a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b52f: cmp    eax,ebp
    0x274b531: jle    274b542
    0x274b533: movsxd rsi,ebp
    0x274b536: mov    rdi,rbx
    0x274b539: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b53e: mov    r14d,DWORD PTR [rax+0x30]
    0x274b542: mov    eax,r14d
    0x274b545: pop    rbx
    0x274b546: pop    r14
    0x274b548: pop    rbp
    0x274b549: ret
    */
    throw "TODO: reconstruct 0x274b510";
}
// XP2 pending 0x274b550
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b550: push   rbp
    0x274b551: push   r14
    0x274b553: push   rbx
    0x274b554: mov    ebp,esi
    0x274b556: mov    rbx,rdi
    0x274b559: xor    r14d,r14d
    0x274b55c: test   ebp,ebp
    0x274b55e: js     274b582
    0x274b560: add    rbx,0x1f20
    0x274b567: mov    rdi,rbx
    0x274b56a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b56f: cmp    eax,ebp
    0x274b571: jle    274b582
    0x274b573: movsxd rsi,ebp
    0x274b576: mov    rdi,rbx
    0x274b579: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b57e: mov    r14d,DWORD PTR [rax+0x34]
    0x274b582: mov    eax,r14d
    0x274b585: pop    rbx
    0x274b586: pop    r14
    0x274b588: pop    rbp
    0x274b589: ret
    */
    throw "TODO: reconstruct 0x274b550";
}
// XP2 pending 0x274b590
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b590: push   rbp
    0x274b591: push   r14
    0x274b593: push   rbx
    0x274b594: mov    ebp,esi
    0x274b596: mov    rbx,rdi
    0x274b599: xor    r14d,r14d
    0x274b59c: test   ebp,ebp
    0x274b59e: js     274b5c2
    0x274b5a0: add    rbx,0x1f20
    0x274b5a7: mov    rdi,rbx
    0x274b5aa: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b5af: cmp    eax,ebp
    0x274b5b1: jle    274b5c2
    0x274b5b3: movsxd rsi,ebp
    0x274b5b6: mov    rdi,rbx
    0x274b5b9: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b5be: mov    r14d,DWORD PTR [rax+0x38]
    0x274b5c2: mov    eax,r14d
    0x274b5c5: pop    rbx
    0x274b5c6: pop    r14
    0x274b5c8: pop    rbp
    0x274b5c9: ret
    */
    throw "TODO: reconstruct 0x274b590";
}
// XP2 pending 0x274b5d0
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b5d0: push   rbp
    0x274b5d1: push   r14
    0x274b5d3: push   rbx
    0x274b5d4: mov    ebp,esi
    0x274b5d6: mov    rbx,rdi
    0x274b5d9: xor    r14d,r14d
    0x274b5dc: test   ebp,ebp
    0x274b5de: js     274b602
    0x274b5e0: add    rbx,0x1f20
    0x274b5e7: mov    rdi,rbx
    0x274b5ea: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b5ef: cmp    eax,ebp
    0x274b5f1: jle    274b602
    0x274b5f3: movsxd rsi,ebp
    0x274b5f6: mov    rdi,rbx
    0x274b5f9: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b5fe: mov    r14d,DWORD PTR [rax+0x3c]
    0x274b602: mov    eax,r14d
    0x274b605: pop    rbx
    0x274b606: pop    r14
    0x274b608: pop    rbp
    0x274b609: ret
    */
    throw "TODO: reconstruct 0x274b5d0";
}
// XP2 pending 0x274b610
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b610: push   rbp
    0x274b611: push   r14
    0x274b613: push   rbx
    0x274b614: mov    ebp,esi
    0x274b616: mov    rbx,rdi
    0x274b619: xor    r14d,r14d
    0x274b61c: test   ebp,ebp
    0x274b61e: js     274b642
    0x274b620: add    rbx,0x1f20
    0x274b627: mov    rdi,rbx
    0x274b62a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b62f: cmp    eax,ebp
    0x274b631: jle    274b642
    0x274b633: movsxd rsi,ebp
    0x274b636: mov    rdi,rbx
    0x274b639: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b63e: mov    r14d,DWORD PTR [rax+0x40]
    0x274b642: mov    eax,r14d
    0x274b645: pop    rbx
    0x274b646: pop    r14
    0x274b648: pop    rbp
    0x274b649: ret
    */
    throw "TODO: reconstruct 0x274b610";
}
// XP2 pending 0x274b650
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b650: push   rbp
    0x274b651: push   r14
    0x274b653: push   rbx
    0x274b654: mov    ebp,esi
    0x274b656: mov    rbx,rdi
    0x274b659: xor    r14d,r14d
    0x274b65c: test   ebp,ebp
    0x274b65e: js     274b682
    0x274b660: add    rbx,0x1f20
    0x274b667: mov    rdi,rbx
    0x274b66a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b66f: cmp    eax,ebp
    0x274b671: jle    274b682
    0x274b673: movsxd rsi,ebp
    0x274b676: mov    rdi,rbx
    0x274b679: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b67e: mov    r14d,DWORD PTR [rax+0x44]
    0x274b682: mov    eax,r14d
    0x274b685: pop    rbx
    0x274b686: pop    r14
    0x274b688: pop    rbp
    0x274b689: ret
    */
    throw "TODO: reconstruct 0x274b650";
}
// XP2 pending 0x274b690
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b690: push   rbp
    0x274b691: push   r14
    0x274b693: push   rbx
    0x274b694: mov    ebp,esi
    0x274b696: mov    rbx,rdi
    0x274b699: xor    r14d,r14d
    0x274b69c: test   ebp,ebp
    0x274b69e: js     274b6c2
    0x274b6a0: add    rbx,0x1f20
    0x274b6a7: mov    rdi,rbx
    0x274b6aa: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b6af: cmp    eax,ebp
    0x274b6b1: jle    274b6c2
    0x274b6b3: movsxd rsi,ebp
    0x274b6b6: mov    rdi,rbx
    0x274b6b9: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b6be: mov    r14d,DWORD PTR [rax+0x48]
    0x274b6c2: mov    eax,r14d
    0x274b6c5: pop    rbx
    0x274b6c6: pop    r14
    0x274b6c8: pop    rbp
    0x274b6c9: ret
    */
    throw "TODO: reconstruct 0x274b690";
}
// XP2 pending 0x274b6d0
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b6d0: push   rbp
    0x274b6d1: push   r14
    0x274b6d3: push   rbx
    0x274b6d4: mov    ebp,esi
    0x274b6d6: mov    rbx,rdi
    0x274b6d9: xor    r14d,r14d
    0x274b6dc: test   ebp,ebp
    0x274b6de: js     274b702
    0x274b6e0: add    rbx,0x1f20
    0x274b6e7: mov    rdi,rbx
    0x274b6ea: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b6ef: cmp    eax,ebp
    0x274b6f1: jle    274b702
    0x274b6f3: movsxd rsi,ebp
    0x274b6f6: mov    rdi,rbx
    0x274b6f9: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b6fe: mov    r14d,DWORD PTR [rax+0x4c]
    0x274b702: mov    eax,r14d
    0x274b705: pop    rbx
    0x274b706: pop    r14
    0x274b708: pop    rbp
    0x274b709: ret
    */
    throw "TODO: reconstruct 0x274b6d0";
}
// XP2 pending 0x274b710
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b710: push   rbp
    0x274b711: push   r14
    0x274b713: push   rbx
    0x274b714: mov    ebp,esi
    0x274b716: mov    rbx,rdi
    0x274b719: xor    r14d,r14d
    0x274b71c: test   ebp,ebp
    0x274b71e: js     274b742
    0x274b720: add    rbx,0x1f20
    0x274b727: mov    rdi,rbx
    0x274b72a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b72f: cmp    eax,ebp
    0x274b731: jle    274b742
    0x274b733: movsxd rsi,ebp
    0x274b736: mov    rdi,rbx
    0x274b739: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b73e: mov    r14d,DWORD PTR [rax+0x50]
    0x274b742: mov    eax,r14d
    0x274b745: pop    rbx
    0x274b746: pop    r14
    0x274b748: pop    rbp
    0x274b749: ret
    */
    throw "TODO: reconstruct 0x274b710";
}
// XP2 pending 0x274b750
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b750: push   rbp
    0x274b751: push   r14
    0x274b753: push   rbx
    0x274b754: mov    ebp,esi
    0x274b756: mov    rbx,rdi
    0x274b759: xor    r14d,r14d
    0x274b75c: test   ebp,ebp
    0x274b75e: js     274b782
    0x274b760: add    rbx,0x1f20
    0x274b767: mov    rdi,rbx
    0x274b76a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b76f: cmp    eax,ebp
    0x274b771: jle    274b782
    0x274b773: movsxd rsi,ebp
    0x274b776: mov    rdi,rbx
    0x274b779: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b77e: mov    r14d,DWORD PTR [rax+0x54]
    0x274b782: mov    eax,r14d
    0x274b785: pop    rbx
    0x274b786: pop    r14
    0x274b788: pop    rbp
    0x274b789: ret
    */
    throw "TODO: reconstruct 0x274b750";
}
// XP2 pending 0x274b790
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b790: push   rbp
    0x274b791: push   r14
    0x274b793: push   rbx
    0x274b794: mov    ebp,esi
    0x274b796: mov    rbx,rdi
    0x274b799: xor    r14d,r14d
    0x274b79c: test   ebp,ebp
    0x274b79e: js     274b7c2
    0x274b7a0: add    rbx,0x1f20
    0x274b7a7: mov    rdi,rbx
    0x274b7aa: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b7af: cmp    eax,ebp
    0x274b7b1: jle    274b7c2
    0x274b7b3: movsxd rsi,ebp
    0x274b7b6: mov    rdi,rbx
    0x274b7b9: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b7be: mov    r14d,DWORD PTR [rax+0x58]
    0x274b7c2: mov    eax,r14d
    0x274b7c5: pop    rbx
    0x274b7c6: pop    r14
    0x274b7c8: pop    rbp
    0x274b7c9: ret
    */
    throw "TODO: reconstruct 0x274b790";
}
// XP2 pending 0x274b7d0
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b7d0: push   rbp
    0x274b7d1: push   r14
    0x274b7d3: push   rbx
    0x274b7d4: mov    ebp,esi
    0x274b7d6: mov    rbx,rdi
    0x274b7d9: xor    r14d,r14d
    0x274b7dc: test   ebp,ebp
    0x274b7de: js     274b802
    0x274b7e0: add    rbx,0x1f20
    0x274b7e7: mov    rdi,rbx
    0x274b7ea: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b7ef: cmp    eax,ebp
    0x274b7f1: jle    274b802
    0x274b7f3: movsxd rsi,ebp
    0x274b7f6: mov    rdi,rbx
    0x274b7f9: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b7fe: mov    r14d,DWORD PTR [rax+0x5c]
    0x274b802: mov    eax,r14d
    0x274b805: pop    rbx
    0x274b806: pop    r14
    0x274b808: pop    rbp
    0x274b809: ret
    */
    throw "TODO: reconstruct 0x274b7d0";
}
// XP2 pending 0x274b810
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b810: push   rbp
    0x274b811: push   r14
    0x274b813: push   rbx
    0x274b814: mov    ebp,esi
    0x274b816: mov    rbx,rdi
    0x274b819: xor    r14d,r14d
    0x274b81c: test   ebp,ebp
    0x274b81e: js     274b842
    0x274b820: add    rbx,0x1f20
    0x274b827: mov    rdi,rbx
    0x274b82a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b82f: cmp    eax,ebp
    0x274b831: jle    274b842
    0x274b833: movsxd rsi,ebp
    0x274b836: mov    rdi,rbx
    0x274b839: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b83e: mov    r14d,DWORD PTR [rax+0x60]
    0x274b842: mov    eax,r14d
    0x274b845: pop    rbx
    0x274b846: pop    r14
    0x274b848: pop    rbp
    0x274b849: ret
    */
    throw "TODO: reconstruct 0x274b810";
}
// XP2 pending 0x274b850
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b850: push   rbp
    0x274b851: push   r14
    0x274b853: push   rbx
    0x274b854: mov    ebp,esi
    0x274b856: mov    rbx,rdi
    0x274b859: xor    r14d,r14d
    0x274b85c: test   ebp,ebp
    0x274b85e: js     274b882
    0x274b860: add    rbx,0x1f20
    0x274b867: mov    rdi,rbx
    0x274b86a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b86f: cmp    eax,ebp
    0x274b871: jle    274b882
    0x274b873: movsxd rsi,ebp
    0x274b876: mov    rdi,rbx
    0x274b879: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b87e: mov    r14d,DWORD PTR [rax+0x64]
    0x274b882: mov    eax,r14d
    0x274b885: pop    rbx
    0x274b886: pop    r14
    0x274b888: pop    rbp
    0x274b889: ret
    */
    throw "TODO: reconstruct 0x274b850";
}
// XP2 pending 0x274b890
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b890: push   rbp
    0x274b891: push   r14
    0x274b893: push   rbx
    0x274b894: mov    ebp,esi
    0x274b896: mov    rbx,rdi
    0x274b899: xor    r14d,r14d
    0x274b89c: test   ebp,ebp
    0x274b89e: js     274b8c2
    0x274b8a0: add    rbx,0x1f20
    0x274b8a7: mov    rdi,rbx
    0x274b8aa: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b8af: cmp    eax,ebp
    0x274b8b1: jle    274b8c2
    0x274b8b3: movsxd rsi,ebp
    0x274b8b6: mov    rdi,rbx
    0x274b8b9: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b8be: mov    r14d,DWORD PTR [rax+0x68]
    0x274b8c2: mov    eax,r14d
    0x274b8c5: pop    rbx
    0x274b8c6: pop    r14
    0x274b8c8: pop    rbp
    0x274b8c9: ret
    */
    throw "TODO: reconstruct 0x274b890";
}
// XP2 pending 0x274b8d0
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b8d0: push   rbp
    0x274b8d1: push   r14
    0x274b8d3: push   rbx
    0x274b8d4: mov    ebp,esi
    0x274b8d6: mov    rbx,rdi
    0x274b8d9: xor    r14d,r14d
    0x274b8dc: test   ebp,ebp
    0x274b8de: js     274b902
    0x274b8e0: add    rbx,0x1f20
    0x274b8e7: mov    rdi,rbx
    0x274b8ea: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b8ef: cmp    eax,ebp
    0x274b8f1: jle    274b902
    0x274b8f3: movsxd rsi,ebp
    0x274b8f6: mov    rdi,rbx
    0x274b8f9: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b8fe: mov    r14d,DWORD PTR [rax+0x6c]
    0x274b902: mov    eax,r14d
    0x274b905: pop    rbx
    0x274b906: pop    r14
    0x274b908: pop    rbp
    0x274b909: ret
    */
    throw "TODO: reconstruct 0x274b8d0";
}
// XP2 pending 0x274b910
int GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b910: push   rbp
    0x274b911: push   r14
    0x274b913: push   rbx
    0x274b914: mov    ebp,esi
    0x274b916: mov    rbx,rdi
    0x274b919: xor    r14d,r14d
    0x274b91c: test   ebp,ebp
    0x274b91e: js     274b942
    0x274b920: add    rbx,0x1f20
    0x274b927: mov    rdi,rbx
    0x274b92a: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b92f: cmp    eax,ebp
    0x274b931: jle    274b942
    0x274b933: movsxd rsi,ebp
    0x274b936: mov    rdi,rbx
    0x274b939: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b93e: mov    r14d,DWORD PTR [rax+0x70]
    0x274b942: mov    eax,r14d
    0x274b945: pop    rbx
    0x274b946: pop    r14
    0x274b948: pop    rbp
    0x274b949: ret
    */
    throw "TODO: reconstruct 0x274b910";
}
// XP2 pending 0x274b950
void GameCore::Cache::Game::Eras::GetPlayerPreviousPreviousEraScores(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vScores) const {
    /* XP2 assembly
    0x274b950: push   rbp
    0x274b951: push   r14
    0x274b953: push   rbx
    0x274b954: mov    r14,rdx
    0x274b957: mov    ebp,esi
    0x274b959: mov    rbx,rdi
    0x274b95c: mov    rdi,r14
    0x274b95f: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x274b964: test   ebp,ebp
    0x274b966: js     274b991
    0x274b968: add    rbx,0x3d20
    0x274b96f: mov    rdi,rbx
    0x274b972: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274b977: cmp    eax,ebp
    0x274b979: jle    274b991
    0x274b97b: movsxd rsi,ebp
    0x274b97e: mov    rdi,rbx
    0x274b981: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274b986: mov    rdi,r14
    0x274b989: mov    rsi,rax
    0x274b98c: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274b991: pop    rbx
    0x274b992: pop    r14
    0x274b994: pop    rbp
    0x274b995: ret
    */
    throw "TODO: reconstruct 0x274b950";
}
// XP2 pending 0x274b9a0
void GameCore::Cache::Game::Eras::GetPlayerActiveCommemorations(GameCore::PlayerTypes ePlayer, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> & vCommemorations) const {
    /* XP2 assembly
    0x274b9a0: push   rbp
    0x274b9a1: push   r14
    0x274b9a3: push   rbx
    0x274b9a4: mov    r14,rdx
    0x274b9a7: mov    ebp,esi
    0x274b9a9: mov    rbx,rdi
    0x274b9ac: mov    rdi,r14
    0x274b9af: call   1f0e080 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::clear()@plt>
    0x274b9b4: test   ebp,ebp
    0x274b9b6: js     274b9e2
    0x274b9b8: add    rbx,0x5b20
    0x274b9bf: mov    rdi,rbx
    0x274b9c2: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274b9c7: cmp    eax,ebp
    0x274b9c9: jle    274b9e2
    0x274b9cb: movsxd rsi,ebp
    0x274b9ce: mov    rdi,rbx
    0x274b9d1: call   1f8b940 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::operator[](unsigned long) const@plt>
    0x274b9d6: lea    rsi,[rax+0x40]
    0x274b9da: mov    rdi,r14
    0x274b9dd: call   1ef39d0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x274b9e2: pop    rbx
    0x274b9e3: pop    r14
    0x274b9e5: pop    rbp
    0x274b9e6: ret
    */
    throw "TODO: reconstruct 0x274b9a0";
}
// XP2 pending 0x274b9f0
int GameCore::Cache::Game::Eras::GetPlayerNumAllowedCommemorations(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274b9f0: push   rbp
    0x274b9f1: push   r14
    0x274b9f3: push   rbx
    0x274b9f4: mov    ebp,esi
    0x274b9f6: mov    rbx,rdi
    0x274b9f9: xor    r14d,r14d
    0x274b9fc: test   ebp,ebp
    0x274b9fe: js     274ba22
    0x274ba00: add    rbx,0x5b20
    0x274ba07: mov    rdi,rbx
    0x274ba0a: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274ba0f: cmp    eax,ebp
    0x274ba11: jle    274ba22
    0x274ba13: movsxd rsi,ebp
    0x274ba16: mov    rdi,rbx
    0x274ba19: call   1f8b940 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::operator[](unsigned long) const@plt>
    0x274ba1e: mov    r14d,DWORD PTR [rax+0x60]
    0x274ba22: mov    eax,r14d
    0x274ba25: pop    rbx
    0x274ba26: pop    r14
    0x274ba28: pop    rbp
    0x274ba29: ret
    */
    throw "TODO: reconstruct 0x274b9f0";
}
// XP2 pending 0x274ba30
int GameCore::Cache::Game::Eras::GetPlayerGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274ba30: push   rbp
    0x274ba31: push   r14
    0x274ba33: push   rbx
    0x274ba34: mov    ebp,esi
    0x274ba36: mov    rbx,rdi
    0x274ba39: mov    r14d,0xa
    0x274ba3f: test   ebp,ebp
    0x274ba41: js     274ba64
    0x274ba43: add    rbx,0x7520
    0x274ba4a: mov    rdi,rbx
    0x274ba4d: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274ba52: cmp    eax,ebp
    0x274ba54: jle    274ba64
    0x274ba56: movsxd rsi,ebp
    0x274ba59: mov    rdi,rbx
    0x274ba5c: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274ba61: mov    r14d,DWORD PTR [rax]
    0x274ba64: mov    eax,r14d
    0x274ba67: pop    rbx
    0x274ba68: pop    r14
    0x274ba6a: pop    rbp
    0x274ba6b: ret
    */
    throw "TODO: reconstruct 0x274ba30";
}
// XP2 pending 0x274ba70
int GameCore::Cache::Game::Eras::GetPlayerGoldenAgeBaseThreshold(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274ba70: push   rbp
    0x274ba71: push   r14
    0x274ba73: push   rbx
    0x274ba74: mov    ebp,esi
    0x274ba76: mov    rbx,rdi
    0x274ba79: mov    r14d,0xa
    0x274ba7f: test   ebp,ebp
    0x274ba81: js     274baa5
    0x274ba83: add    rbx,0x7520
    0x274ba8a: mov    rdi,rbx
    0x274ba8d: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274ba92: cmp    eax,ebp
    0x274ba94: jle    274baa5
    0x274ba96: movsxd rsi,ebp
    0x274ba99: mov    rdi,rbx
    0x274ba9c: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274baa1: mov    r14d,DWORD PTR [rax+0x8]
    0x274baa5: mov    eax,r14d
    0x274baa8: pop    rbx
    0x274baa9: pop    r14
    0x274baab: pop    rbp
    0x274baac: ret
    */
    throw "TODO: reconstruct 0x274ba70";
}
// XP2 pending 0x274bab0
int GameCore::Cache::Game::Eras::GetPlayerDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274bab0: push   rbp
    0x274bab1: push   r14
    0x274bab3: push   rbx
    0x274bab4: mov    ebp,esi
    0x274bab6: mov    rbx,rdi
    0x274bab9: xor    r14d,r14d
    0x274babc: test   ebp,ebp
    0x274babe: js     274bae2
    0x274bac0: add    rbx,0x7520
    0x274bac7: mov    rdi,rbx
    0x274baca: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274bacf: cmp    eax,ebp
    0x274bad1: jle    274bae2
    0x274bad3: movsxd rsi,ebp
    0x274bad6: mov    rdi,rbx
    0x274bad9: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274bade: mov    r14d,DWORD PTR [rax+0x4]
    0x274bae2: mov    eax,r14d
    0x274bae5: pop    rbx
    0x274bae6: pop    r14
    0x274bae8: pop    rbp
    0x274bae9: ret
    */
    throw "TODO: reconstruct 0x274bab0";
}
// XP2 pending 0x274baf0
int GameCore::Cache::Game::Eras::GetPlayerDarkAgeBaseThreshold(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274baf0: push   rbp
    0x274baf1: push   r14
    0x274baf3: push   rbx
    0x274baf4: mov    ebp,esi
    0x274baf6: mov    rbx,rdi
    0x274baf9: xor    r14d,r14d
    0x274bafc: test   ebp,ebp
    0x274bafe: js     274bb22
    0x274bb00: add    rbx,0x7520
    0x274bb07: mov    rdi,rbx
    0x274bb0a: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274bb0f: cmp    eax,ebp
    0x274bb11: jle    274bb22
    0x274bb13: movsxd rsi,ebp
    0x274bb16: mov    rdi,rbx
    0x274bb19: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274bb1e: mov    r14d,DWORD PTR [rax+0xc]
    0x274bb22: mov    eax,r14d
    0x274bb25: pop    rbx
    0x274bb26: pop    r14
    0x274bb28: pop    rbp
    0x274bb29: ret
    */
    throw "TODO: reconstruct 0x274baf0";
}
// XP2 pending 0x274bb30
int GameCore::Cache::Game::Eras::GetPlayerThresholdBaseline(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274bb30: push   rbp
    0x274bb31: push   r14
    0x274bb33: push   rbx
    0x274bb34: mov    ebp,esi
    0x274bb36: mov    rbx,rdi
    0x274bb39: xor    r14d,r14d
    0x274bb3c: test   ebp,ebp
    0x274bb3e: js     274bb62
    0x274bb40: add    rbx,0x7520
    0x274bb47: mov    rdi,rbx
    0x274bb4a: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274bb4f: cmp    eax,ebp
    0x274bb51: jle    274bb62
    0x274bb53: movsxd rsi,ebp
    0x274bb56: mov    rdi,rbx
    0x274bb59: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274bb5e: mov    r14d,DWORD PTR [rax+0x10]
    0x274bb62: mov    eax,r14d
    0x274bb65: pop    rbx
    0x274bb66: pop    r14
    0x274bb68: pop    rbp
    0x274bb69: ret
    */
    throw "TODO: reconstruct 0x274bb30";
}
// XP2 pending 0x274bb70
void GameCore::Cache::Game::Eras::GetPlayerThresholdShifts(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vShifts) const {
    /* XP2 assembly
    0x274bb70: push   rbp
    0x274bb71: push   r14
    0x274bb73: push   rbx
    0x274bb74: mov    r14,rdx
    0x274bb77: mov    ebp,esi
    0x274bb79: mov    rbx,rdi
    0x274bb7c: mov    rdi,r14
    0x274bb7f: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x274bb84: test   ebp,ebp
    0x274bb86: js     274bbb2
    0x274bb88: add    rbx,0x7520
    0x274bb8f: mov    rdi,rbx
    0x274bb92: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274bb97: cmp    eax,ebp
    0x274bb99: jle    274bbb2
    0x274bb9b: movsxd rsi,ebp
    0x274bb9e: mov    rdi,rbx
    0x274bba1: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274bba6: lea    rsi,[rax+0x18]
    0x274bbaa: mov    rdi,r14
    0x274bbad: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274bbb2: pop    rbx
    0x274bbb3: pop    r14
    0x274bbb5: pop    rbp
    0x274bbb6: ret
    */
    throw "TODO: reconstruct 0x274bb70";
}
// XP2 pending 0x274bbc0
int GameCore::Cache::Game::Eras::GetPlayerPreviousGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274bbc0: push   rbp
    0x274bbc1: push   r14
    0x274bbc3: push   rbx
    0x274bbc4: mov    ebp,esi
    0x274bbc6: mov    rbx,rdi
    0x274bbc9: mov    r14d,0xa
    0x274bbcf: test   ebp,ebp
    0x274bbd1: js     274bbf4
    0x274bbd3: add    rbx,0x8320
    0x274bbda: mov    rdi,rbx
    0x274bbdd: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274bbe2: cmp    eax,ebp
    0x274bbe4: jle    274bbf4
    0x274bbe6: movsxd rsi,ebp
    0x274bbe9: mov    rdi,rbx
    0x274bbec: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274bbf1: mov    r14d,DWORD PTR [rax]
    0x274bbf4: mov    eax,r14d
    0x274bbf7: pop    rbx
    0x274bbf8: pop    r14
    0x274bbfa: pop    rbp
    0x274bbfb: ret
    */
    throw "TODO: reconstruct 0x274bbc0";
}
// XP2 pending 0x274bc00
int GameCore::Cache::Game::Eras::GetPlayerPreviousDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274bc00: push   rbp
    0x274bc01: push   r14
    0x274bc03: push   rbx
    0x274bc04: mov    ebp,esi
    0x274bc06: mov    rbx,rdi
    0x274bc09: xor    r14d,r14d
    0x274bc0c: test   ebp,ebp
    0x274bc0e: js     274bc32
    0x274bc10: add    rbx,0x8320
    0x274bc17: mov    rdi,rbx
    0x274bc1a: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274bc1f: cmp    eax,ebp
    0x274bc21: jle    274bc32
    0x274bc23: movsxd rsi,ebp
    0x274bc26: mov    rdi,rbx
    0x274bc29: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274bc2e: mov    r14d,DWORD PTR [rax+0x4]
    0x274bc32: mov    eax,r14d
    0x274bc35: pop    rbx
    0x274bc36: pop    r14
    0x274bc38: pop    rbp
    0x274bc39: ret
    */
    throw "TODO: reconstruct 0x274bc00";
}
// XP2 pending 0x274bc40
bool GameCore::Cache::Game::Eras::IsPlayerAlwaysAllowedCommemorationQuest(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x274bc40: push   rbp
    0x274bc41: push   rbx
    0x274bc42: push   rax
    0x274bc43: mov    ebp,esi
    0x274bc45: mov    rbx,rdi
    0x274bc48: test   ebp,ebp
    0x274bc4a: js     274bc72
    0x274bc4c: add    rbx,0xe0
    0x274bc53: mov    rdi,rbx
    0x274bc56: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bc5b: cmp    eax,ebp
    0x274bc5d: jle    274bc72
    0x274bc5f: movsxd rsi,ebp
    0x274bc62: mov    rdi,rbx
    0x274bc65: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bc6a: cmp    BYTE PTR [rax],0x0
    0x274bc6d: setne  al
    0x274bc70: jmp    274bc74
    0x274bc72: xor    eax,eax
    0x274bc74: add    rsp,0x8
    0x274bc78: pop    rbx
    0x274bc79: pop    rbp
    0x274bc7a: ret
    */
    throw "TODO: reconstruct 0x274bc40";
}
// XP2 pending 0x274bc80
GameCore::EraTypes GameCore::Cache::Game::Eras::GetFinalEra() const {
    /* XP2 assembly
    0x274bc80: mov    eax,DWORD PTR [rdi+0x4]
    0x274bc83: ret
    */
    throw "TODO: reconstruct 0x274bc80";
}
// XP2 pending 0x274a230
void GameCore::Cache::Game::Eras::Fill(const GameCore::Game::Eras * pkEras, GameCore::Cache::Game::Eras::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x274a230: push   rbp
    0x274a231: push   r15
    0x274a233: push   r14
    0x274a235: push   r13
    0x274a237: push   r12
    0x274a239: push   rbx
    0x274a23a: sub    rsp,0x98
    0x274a241: mov    rbx,rsi
    0x274a244: mov    rbp,rdi
    0x274a247: test   rbp,rbp
    0x274a24a: je     274aa60
    0x274a250: mov    eax,DWORD PTR [rbp+0xc0]
    0x274a256: mov    DWORD PTR [rbx],eax
    0x274a258: mov    rdi,rbp
    0x274a25b: call   1f42620 <GameCore::Game::Eras::GetCurrentEraStartTurn() const@plt>
    0x274a260: mov    DWORD PTR [rbx+0x8],eax
    0x274a263: mov    rdi,rbp
    0x274a266: call   1ef0e60 <GameCore::Game::Eras::GetCurrentEraMinimumEndTurn() const@plt>
    0x274a26b: mov    DWORD PTR [rbx+0xc],eax
    0x274a26e: mov    rdi,rbp
    0x274a271: call   1ed7e30 <GameCore::Game::Eras::GetCurrentEraMaximumEndTurn() const@plt>
    0x274a276: mov    DWORD PTR [rbx+0x10],eax
    0x274a279: mov    rdi,rbp
    0x274a27c: call   1f650f0 <GameCore::Game::Eras::GetCurrentEraNumPlayersMoreAdvanced() const@plt>
    0x274a281: mov    DWORD PTR [rbx+0x14],eax
    0x274a284: mov    rdi,rbp
    0x274a287: call   1e69240 <GameCore::Game::Eras::GetCurrentEraNumPlayersAsOrLessAdvanced() const@plt>
    0x274a28c: mov    DWORD PTR [rbx+0x18],eax
    0x274a28f: mov    eax,DWORD PTR [rbp+0xf0]
    0x274a295: mov    DWORD PTR [rbx+0x1c],eax
    0x274a298: mov    QWORD PTR [rsp+0x10],rbx
    0x274a29d: lea    r15,[rbx+0x20]
    0x274a2a1: mov    rdi,r15
    0x274a2a4: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274a2a9: mov    ebx,eax
    0x274a2ab: mov    QWORD PTR [rsp+0x18],rbp
    0x274a2b0: lea    r14,[rbp+0x138]
    0x274a2b7: mov    rdi,r14
    0x274a2ba: call   1f045f0 <eastl::vector<bool, eastl::allocator>::size() const@plt>
    0x274a2bf: test   ebx,ebx
    0x274a2c1: je     274a308
    0x274a2c3: mov    r12d,eax
    0x274a2c6: mov    r13d,ebx
    0x274a2c9: xor    ebp,ebp
    0x274a2cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x274a2d0: cmp    rbp,r12
    0x274a2d3: jae    274a2f0
    0x274a2d5: mov    rdi,r14
    0x274a2d8: mov    esi,ebp
    0x274a2da: call   1ebecd0 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274a2df: movzx  ebx,BYTE PTR [rax]
    0x274a2e2: jmp    274a2f2
    0x274a2e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x274a2f0: xor    ebx,ebx
    0x274a2f2: mov    rdi,r15
    0x274a2f5: mov    rsi,rbp
    0x274a2f8: call   1f5d0b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long)@plt>
    0x274a2fd: mov    BYTE PTR [rax],bl
    0x274a2ff: add    rbp,0x1
    0x274a303: cmp    r13,rbp
    0x274a306: jne    274a2d0
    0x274a308: mov    r12,QWORD PTR [rsp+0x10]
    0x274a30d: lea    r14,[r12+0x60]
    0x274a312: mov    rdi,r14
    0x274a315: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274a31a: test   eax,eax
    0x274a31c: mov    r13,QWORD PTR [rsp+0x18]
    0x274a321: je     274a352
    0x274a323: mov    r15d,eax
    0x274a326: xor    ebp,ebp
    0x274a328: nop    DWORD PTR [rax+rax*1+0x0]
    0x274a330: mov    rdi,r13
    0x274a333: mov    esi,ebp
    0x274a335: call   1f56b60 <GameCore::Game::Eras::HasHeroicGoldenAge(GameCore::PlayerTypes) const@plt>
    0x274a33a: mov    ebx,eax
    0x274a33c: mov    rdi,r14
    0x274a33f: mov    rsi,rbp
    0x274a342: call   1f5d0b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long)@plt>
    0x274a347: mov    BYTE PTR [rax],bl
    0x274a349: add    rbp,0x1
    0x274a34d: cmp    r15,rbp
    0x274a350: jne    274a330
    0x274a352: lea    r15,[r12+0xa0]
    0x274a35a: mov    rdi,r15
    0x274a35d: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274a362: mov    ebp,eax
    0x274a364: lea    r14,[r13+0x168]
    0x274a36b: mov    rdi,r14
    0x274a36e: call   1f045f0 <eastl::vector<bool, eastl::allocator>::size() const@plt>
    0x274a373: test   ebp,ebp
    0x274a375: je     274a3b8
    0x274a377: mov    r12d,eax
    0x274a37a: mov    r13d,ebp
    0x274a37d: xor    ebp,ebp
    0x274a37f: nop
    0x274a380: cmp    rbp,r12
    0x274a383: jae    274a3a0
    0x274a385: mov    rdi,r14
    0x274a388: mov    esi,ebp
    0x274a38a: call   1ebecd0 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274a38f: movzx  ebx,BYTE PTR [rax]
    0x274a392: jmp    274a3a2
    0x274a394: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x274a3a0: xor    ebx,ebx
    0x274a3a2: mov    rdi,r15
    0x274a3a5: mov    rsi,rbp
    0x274a3a8: call   1f5d0b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long)@plt>
    0x274a3ad: mov    BYTE PTR [rax],bl
    0x274a3af: add    rbp,0x1
    0x274a3b3: cmp    r13,rbp
    0x274a3b6: jne    274a380
    0x274a3b8: mov    rax,QWORD PTR [rsp+0x10]
    0x274a3bd: lea    r13,[rax+0x120]
    0x274a3c4: mov    rdi,r13
    0x274a3c7: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274a3cc: mov    ebx,eax
    0x274a3ce: mov    rax,QWORD PTR [rsp+0x18]
    0x274a3d3: lea    rdi,[rax+0x258]
    0x274a3da: mov    QWORD PTR [rsp+0x8],rdi
    0x274a3df: call   1e99810 <eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>::size() const@plt>
    0x274a3e4: test   ebx,ebx
    0x274a3e6: je     274a50d
    0x274a3ec: mov    r15d,ebx
    0x274a3ef: mov    r12d,eax
    0x274a3f2: xor    ebx,ebx
    0x274a3f4: lea    rbp,[rsp+0x20]
    0x274a3f9: nop    DWORD PTR [rax+0x0]
    0x274a400: mov    rdi,rbp
    0x274a403: call   1e0b510 <GameCore::GameEras::Reflection::PlayerScores1::PlayerScores1()@plt>
    0x274a408: cmp    rbx,r12
    0x274a40b: jae    274a4e2
    0x274a411: mov    rdi,QWORD PTR [rsp+0x8]
    0x274a416: mov    esi,ebx
    0x274a418: call   1f7be50 <eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274a41d: mov    r14,rax
    0x274a420: mov    rdi,rbp
    0x274a423: mov    rsi,r14
    0x274a426: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274a42b: mov    eax,DWORD PTR [r14+0x20]
    0x274a42f: mov    DWORD PTR [rsp+0x40],eax
    0x274a433: mov    eax,DWORD PTR [r14+0x24]
    0x274a437: mov    DWORD PTR [rsp+0x44],eax
    0x274a43b: mov    eax,DWORD PTR [r14+0x28]
    0x274a43f: mov    DWORD PTR [rsp+0x48],eax
    0x274a443: mov    eax,DWORD PTR [r14+0x2c]
    0x274a447: mov    DWORD PTR [rsp+0x4c],eax
    0x274a44b: mov    eax,DWORD PTR [r14+0x30]
    0x274a44f: mov    DWORD PTR [rsp+0x50],eax
    0x274a453: mov    eax,DWORD PTR [r14+0x34]
    0x274a457: mov    DWORD PTR [rsp+0x54],eax
    0x274a45b: mov    eax,DWORD PTR [r14+0x3c]
    0x274a45f: mov    DWORD PTR [rsp+0x58],eax
    0x274a463: mov    eax,DWORD PTR [r14+0x40]
    0x274a467: mov    DWORD PTR [rsp+0x5c],eax
    0x274a46b: mov    eax,DWORD PTR [r14+0x44]
    0x274a46f: mov    DWORD PTR [rsp+0x60],eax
    0x274a473: mov    eax,DWORD PTR [r14+0x48]
    0x274a477: mov    DWORD PTR [rsp+0x64],eax
    0x274a47b: mov    eax,DWORD PTR [r14+0x4c]
    0x274a47f: mov    DWORD PTR [rsp+0x68],eax
    0x274a483: mov    eax,DWORD PTR [r14+0x50]
    0x274a487: mov    DWORD PTR [rsp+0x6c],eax
    0x274a48b: mov    eax,DWORD PTR [r14+0x54]
    0x274a48f: mov    DWORD PTR [rsp+0x70],eax
    0x274a493: mov    eax,DWORD PTR [r14+0x58]
    0x274a497: mov    DWORD PTR [rsp+0x74],eax
    0x274a49b: mov    eax,DWORD PTR [r14+0x54]
    0x274a49f: mov    DWORD PTR [rsp+0x78],eax
    0x274a4a3: mov    eax,DWORD PTR [r14+0x60]
    0x274a4a7: mov    DWORD PTR [rsp+0x7c],eax
    0x274a4ab: mov    eax,DWORD PTR [r14+0x64]
    0x274a4af: mov    DWORD PTR [rsp+0x80],eax
    0x274a4b6: mov    eax,DWORD PTR [r14+0x68]
    0x274a4ba: mov    DWORD PTR [rsp+0x84],eax
    0x274a4c1: mov    eax,DWORD PTR [r14+0x6c]
    0x274a4c5: mov    DWORD PTR [rsp+0x88],eax
    0x274a4cc: mov    eax,DWORD PTR [r14+0x70]
    0x274a4d0: mov    DWORD PTR [rsp+0x8c],eax
    0x274a4d7: mov    eax,DWORD PTR [r14+0x74]
    0x274a4db: mov    DWORD PTR [rsp+0x90],eax
    0x274a4e2: mov    rdi,r13
    0x274a4e5: mov    rsi,rbx
    0x274a4e8: call   1e6ea80 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long)@plt>
    0x274a4ed: mov    rdi,rax
    0x274a4f0: mov    rsi,rbp
    0x274a4f3: call   1fa1ff0 <GameCore::GameEras::Reflection::PlayerScores1::operator=(GameCore::GameEras::Reflection::PlayerScores1 const&)@plt>
    0x274a4f8: mov    rdi,rbp
    0x274a4fb: call   1f83420 <GameCore::GameEras::Reflection::PlayerScores1::~PlayerScores1()@plt>
    0x274a500: add    rbx,0x1
    0x274a504: cmp    rbx,r15
    0x274a507: jb     274a400
    0x274a50d: mov    rax,QWORD PTR [rsp+0x10]
    0x274a512: lea    r13,[rax+0x1f20]
    0x274a519: mov    rdi,r13
    0x274a51c: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274a521: mov    ebx,eax
    0x274a523: mov    rax,QWORD PTR [rsp+0x18]
    0x274a528: lea    rdi,[rax+0x288]
    0x274a52f: mov    QWORD PTR [rsp+0x8],rdi
    0x274a534: call   1e99810 <eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>::size() const@plt>
    0x274a539: test   ebx,ebx
    0x274a53b: je     274a648
    0x274a541: mov    r15d,ebx
    0x274a544: mov    r12d,eax
    0x274a547: xor    ebx,ebx
    0x274a549: lea    r14,[rsp+0x20]
    0x274a54e: xchg   ax,ax
    0x274a550: mov    rdi,r14
    0x274a553: call   1e0b510 <GameCore::GameEras::Reflection::PlayerScores1::PlayerScores1()@plt>
    0x274a558: cmp    rbx,r12
    0x274a55b: jae    274a61d
    0x274a561: mov    rdi,QWORD PTR [rsp+0x8]
    0x274a566: mov    esi,ebx
    0x274a568: call   1f7be50 <eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274a56d: mov    rbp,rax
    0x274a570: mov    rdi,r14
    0x274a573: mov    rsi,rbp
    0x274a576: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274a57b: mov    eax,DWORD PTR [rbp+0x20]
    0x274a57e: mov    DWORD PTR [rsp+0x40],eax
    0x274a582: mov    eax,DWORD PTR [rbp+0x24]
    0x274a585: mov    DWORD PTR [rsp+0x44],eax
    0x274a589: mov    eax,DWORD PTR [rbp+0x28]
    0x274a58c: mov    DWORD PTR [rsp+0x48],eax
    0x274a590: mov    eax,DWORD PTR [rbp+0x2c]
    0x274a593: mov    DWORD PTR [rsp+0x4c],eax
    0x274a597: mov    eax,DWORD PTR [rbp+0x30]
    0x274a59a: mov    DWORD PTR [rsp+0x50],eax
    0x274a59e: mov    eax,DWORD PTR [rbp+0x34]
    0x274a5a1: mov    DWORD PTR [rsp+0x54],eax
    0x274a5a5: mov    eax,DWORD PTR [rbp+0x3c]
    0x274a5a8: mov    DWORD PTR [rsp+0x58],eax
    0x274a5ac: mov    eax,DWORD PTR [rbp+0x40]
    0x274a5af: mov    DWORD PTR [rsp+0x5c],eax
    0x274a5b3: mov    eax,DWORD PTR [rbp+0x44]
    0x274a5b6: mov    DWORD PTR [rsp+0x60],eax
    0x274a5ba: mov    eax,DWORD PTR [rbp+0x48]
    0x274a5bd: mov    DWORD PTR [rsp+0x64],eax
    0x274a5c1: mov    eax,DWORD PTR [rbp+0x4c]
    0x274a5c4: mov    DWORD PTR [rsp+0x68],eax
    0x274a5c8: mov    eax,DWORD PTR [rbp+0x50]
    0x274a5cb: mov    DWORD PTR [rsp+0x6c],eax
    0x274a5cf: mov    eax,DWORD PTR [rbp+0x54]
    0x274a5d2: mov    DWORD PTR [rsp+0x70],eax
    0x274a5d6: mov    eax,DWORD PTR [rbp+0x58]
    0x274a5d9: mov    DWORD PTR [rsp+0x74],eax
    0x274a5dd: mov    eax,DWORD PTR [rbp+0x5c]
    0x274a5e0: mov    DWORD PTR [rsp+0x78],eax
    0x274a5e4: mov    eax,DWORD PTR [rbp+0x60]
    0x274a5e7: mov    DWORD PTR [rsp+0x7c],eax
    0x274a5eb: mov    eax,DWORD PTR [rbp+0x64]
    0x274a5ee: mov    DWORD PTR [rsp+0x80],eax
    0x274a5f5: mov    eax,DWORD PTR [rbp+0x68]
    0x274a5f8: mov    DWORD PTR [rsp+0x84],eax
    0x274a5ff: mov    eax,DWORD PTR [rbp+0x6c]
    0x274a602: mov    DWORD PTR [rsp+0x88],eax
    0x274a609: mov    eax,DWORD PTR [rbp+0x70]
    0x274a60c: mov    DWORD PTR [rsp+0x8c],eax
    0x274a613: mov    eax,DWORD PTR [rbp+0x74]
    0x274a616: mov    DWORD PTR [rsp+0x90],eax
    0x274a61d: mov    rdi,r13
    0x274a620: mov    rsi,rbx
    0x274a623: call   1e6ea80 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long)@plt>
    0x274a628: mov    rdi,rax
    0x274a62b: mov    rsi,r14
    0x274a62e: call   1fa1ff0 <GameCore::GameEras::Reflection::PlayerScores1::operator=(GameCore::GameEras::Reflection::PlayerScores1 const&)@plt>
    0x274a633: mov    rdi,r14
    0x274a636: call   1f83420 <GameCore::GameEras::Reflection::PlayerScores1::~PlayerScores1()@plt>
    0x274a63b: add    rbx,0x1
    0x274a63f: cmp    rbx,r15
    0x274a642: jb     274a550
    0x274a648: mov    rax,QWORD PTR [rsp+0x10]
    0x274a64d: lea    r13,[rax+0x3d20]
    0x274a654: mov    rdi,r13
    0x274a657: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274a65c: mov    ebx,eax
    0x274a65e: mov    rax,QWORD PTR [rsp+0x18]
    0x274a663: lea    rdi,[rax+0x2b8]
    0x274a66a: mov    QWORD PTR [rsp+0x8],rdi
    0x274a66f: call   1e99810 <eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>::size() const@plt>
    0x274a674: test   ebx,ebx
    0x274a676: je     274a788
    0x274a67c: mov    r15d,ebx
    0x274a67f: mov    r12d,eax
    0x274a682: xor    ebx,ebx
    0x274a684: lea    r14,[rsp+0x20]
    0x274a689: nop    DWORD PTR [rax+0x0]
    0x274a690: mov    rdi,r14
    0x274a693: call   1e0b510 <GameCore::GameEras::Reflection::PlayerScores1::PlayerScores1()@plt>
    0x274a698: cmp    rbx,r12
    0x274a69b: jae    274a75d
    0x274a6a1: mov    rdi,QWORD PTR [rsp+0x8]
    0x274a6a6: mov    esi,ebx
    0x274a6a8: call   1f7be50 <eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274a6ad: mov    rbp,rax
    0x274a6b0: mov    rdi,r14
    0x274a6b3: mov    rsi,rbp
    0x274a6b6: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274a6bb: mov    eax,DWORD PTR [rbp+0x20]
    0x274a6be: mov    DWORD PTR [rsp+0x40],eax
    0x274a6c2: mov    eax,DWORD PTR [rbp+0x24]
    0x274a6c5: mov    DWORD PTR [rsp+0x44],eax
    0x274a6c9: mov    eax,DWORD PTR [rbp+0x28]
    0x274a6cc: mov    DWORD PTR [rsp+0x48],eax
    0x274a6d0: mov    eax,DWORD PTR [rbp+0x2c]
    0x274a6d3: mov    DWORD PTR [rsp+0x4c],eax
    0x274a6d7: mov    eax,DWORD PTR [rbp+0x30]
    0x274a6da: mov    DWORD PTR [rsp+0x50],eax
    0x274a6de: mov    eax,DWORD PTR [rbp+0x34]
    0x274a6e1: mov    DWORD PTR [rsp+0x54],eax
    0x274a6e5: mov    eax,DWORD PTR [rbp+0x3c]
    0x274a6e8: mov    DWORD PTR [rsp+0x58],eax
    0x274a6ec: mov    eax,DWORD PTR [rbp+0x40]
    0x274a6ef: mov    DWORD PTR [rsp+0x5c],eax
    0x274a6f3: mov    eax,DWORD PTR [rbp+0x44]
    0x274a6f6: mov    DWORD PTR [rsp+0x60],eax
    0x274a6fa: mov    eax,DWORD PTR [rbp+0x48]
    0x274a6fd: mov    DWORD PTR [rsp+0x64],eax
    0x274a701: mov    eax,DWORD PTR [rbp+0x4c]
    0x274a704: mov    DWORD PTR [rsp+0x68],eax
    0x274a708: mov    eax,DWORD PTR [rbp+0x50]
    0x274a70b: mov    DWORD PTR [rsp+0x6c],eax
    0x274a70f: mov    eax,DWORD PTR [rbp+0x54]
    0x274a712: mov    DWORD PTR [rsp+0x70],eax
    0x274a716: mov    eax,DWORD PTR [rbp+0x58]
    0x274a719: mov    DWORD PTR [rsp+0x74],eax
    0x274a71d: mov    eax,DWORD PTR [rbp+0x5c]
    0x274a720: mov    DWORD PTR [rsp+0x78],eax
    0x274a724: mov    eax,DWORD PTR [rbp+0x60]
    0x274a727: mov    DWORD PTR [rsp+0x7c],eax
    0x274a72b: mov    eax,DWORD PTR [rbp+0x64]
    0x274a72e: mov    DWORD PTR [rsp+0x80],eax
    0x274a735: mov    eax,DWORD PTR [rbp+0x68]
    0x274a738: mov    DWORD PTR [rsp+0x84],eax
    0x274a73f: mov    eax,DWORD PTR [rbp+0x6c]
    0x274a742: mov    DWORD PTR [rsp+0x88],eax
    0x274a749: mov    eax,DWORD PTR [rbp+0x70]
    0x274a74c: mov    DWORD PTR [rsp+0x8c],eax
    0x274a753: mov    eax,DWORD PTR [rbp+0x74]
    0x274a756: mov    DWORD PTR [rsp+0x90],eax
    0x274a75d: mov    rdi,r13
    0x274a760: mov    rsi,rbx
    0x274a763: call   1e6ea80 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long)@plt>
    0x274a768: mov    rdi,rax
    0x274a76b: mov    rsi,r14
    0x274a76e: call   1fa1ff0 <GameCore::GameEras::Reflection::PlayerScores1::operator=(GameCore::GameEras::Reflection::PlayerScores1 const&)@plt>
    0x274a773: mov    rdi,r14
    0x274a776: call   1f83420 <GameCore::GameEras::Reflection::PlayerScores1::~PlayerScores1()@plt>
    0x274a77b: add    rbx,0x1
    0x274a77f: cmp    rbx,r15
    0x274a782: jb     274a690
    0x274a788: mov    rax,QWORD PTR [rsp+0x10]
    0x274a78d: lea    rbx,[rax+0x5b20]
    0x274a794: mov    rdi,rbx
    0x274a797: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274a79c: mov    ebp,eax
    0x274a79e: mov    rax,QWORD PTR [rsp+0x18]
    0x274a7a3: lea    rdi,[rax+0x2e8]
    0x274a7aa: mov    QWORD PTR [rsp+0x8],rdi
    0x274a7af: call   1e97010 <eastl::vector<GameCore::Game::Eras::PlayerChoices, eastl::allocator>::size() const@plt>
    0x274a7b4: test   ebp,ebp
    0x274a7b6: je     274a845
    0x274a7bc: mov    r15d,ebp
    0x274a7bf: mov    r14d,eax
    0x274a7c2: xor    r13d,r13d
    0x274a7c5: lea    r12,[rsp+0x20]
    0x274a7ca: nop    WORD PTR [rax+rax*1+0x0]
    0x274a7d0: mov    rdi,r12
    0x274a7d3: call   1e72cb0 <GameCore::GameEras::Reflection::PlayerChoices1::PlayerChoices1()@plt>
    0x274a7d8: cmp    r13,r14
    0x274a7db: jae    274a81e
    0x274a7dd: mov    rdi,QWORD PTR [rsp+0x8]
    0x274a7e2: mov    esi,r13d
    0x274a7e5: call   1f93e80 <eastl::vector<GameCore::Game::Eras::PlayerChoices, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274a7ea: mov    rbp,rax
    0x274a7ed: mov    rdi,r12
    0x274a7f0: mov    rsi,rbp
    0x274a7f3: call   1ef39d0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x274a7f8: lea    rsi,[rbp+0x20]
    0x274a7fc: lea    rdi,[rsp+0x40]
    0x274a801: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274a806: lea    rsi,[rbp+0x40]
    0x274a80a: lea    rdi,[rsp+0x60]
    0x274a80f: call   1ef39d0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x274a814: mov    eax,DWORD PTR [rbp+0x60]
    0x274a817: mov    DWORD PTR [rsp+0x80],eax
    0x274a81e: mov    rdi,rbx
    0x274a821: mov    rsi,r13
    0x274a824: call   1e3da00 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::operator[](unsigned long)@plt>
    0x274a829: mov    rdi,rax
    0x274a82c: mov    rsi,r12
    0x274a82f: call   1f25200 <GameCore::GameEras::Reflection::PlayerChoices1::operator=(GameCore::GameEras::Reflection::PlayerChoices1 const&)@plt>
    0x274a834: mov    rdi,r12
    0x274a837: call   1e06d90 <GameCore::GameEras::Reflection::PlayerChoices1::~PlayerChoices1()@plt>
    0x274a83c: add    r13,0x1
    0x274a840: cmp    r13,r15
    0x274a843: jb     274a7d0
    0x274a845: mov    rax,QWORD PTR [rsp+0x10]
    0x274a84a: lea    r14,[rax+0x7520]
    0x274a851: mov    rdi,r14
    0x274a854: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274a859: mov    ebx,eax
    0x274a85b: mov    rax,QWORD PTR [rsp+0x18]
    0x274a860: lea    rdi,[rax+0x318]
    0x274a867: mov    QWORD PTR [rsp+0x8],rdi
    0x274a86c: call   1f775f0 <eastl::vector<GameCore::Game::Eras::PlayerThresholds, eastl::allocator>::size() const@plt>
    0x274a871: test   ebx,ebx
    0x274a873: je     274a919
    0x274a879: mov    r15d,ebx
    0x274a87c: mov    r12d,eax
    0x274a87f: xor    ebp,ebp
    0x274a881: lea    r13,[rsp+0x20]
    0x274a886: cs nop WORD PTR [rax+rax*1+0x0]
    0x274a890: mov    rdi,r13
    0x274a893: call   1e9c440 <GameCore::GameEras::Reflection::PlayerThresholds1::PlayerThresholds1()@plt>
    0x274a898: cmp    rbp,r12
    0x274a89b: jae    274a8ee
    0x274a89d: mov    rdi,QWORD PTR [rsp+0x8]
    0x274a8a2: mov    esi,ebp
    0x274a8a4: call   1e21260 <eastl::vector<GameCore::Game::Eras::PlayerThresholds, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274a8a9: mov    rbx,rax
    0x274a8ac: mov    rdi,rbx
    0x274a8af: call   1e4e590 <GameCore::Game::Eras::PlayerThresholds::GetGoldenAgeThreshold() const@plt>
    0x274a8b4: mov    DWORD PTR [rsp+0x20],eax
    0x274a8b8: mov    rdi,rbx
    0x274a8bb: call   1ee1d80 <GameCore::Game::Eras::PlayerThresholds::GetDarkAgeThreshold() const@plt>
    0x274a8c0: mov    DWORD PTR [rsp+0x24],eax
    0x274a8c4: mov    eax,DWORD PTR [rbx]
    0x274a8c6: mov    DWORD PTR [rsp+0x28],eax
    0x274a8ca: mov    eax,DWORD PTR [rbx+0x4]
    0x274a8cd: mov    DWORD PTR [rsp+0x2c],eax
    0x274a8d1: mov    rdi,rbx
    0x274a8d4: call   1eef380 <GameCore::Game::Eras::PlayerThresholds::GetBaseline() const@plt>
    0x274a8d9: mov    DWORD PTR [rsp+0x30],eax
    0x274a8dd: add    rbx,0x10
    0x274a8e1: lea    rdi,[rsp+0x38]
    0x274a8e6: mov    rsi,rbx
    0x274a8e9: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274a8ee: mov    rdi,r14
    0x274a8f1: mov    rsi,rbp
    0x274a8f4: call   1e6a950 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long)@plt>
    0x274a8f9: mov    rdi,rax
    0x274a8fc: mov    rsi,r13
    0x274a8ff: call   1f70cc0 <GameCore::GameEras::Reflection::PlayerThresholds1::operator=(GameCore::GameEras::Reflection::PlayerThresholds1 const&)@plt>
    0x274a904: mov    rdi,r13
    0x274a907: call   1f93290 <GameCore::GameEras::Reflection::PlayerThresholds1::~PlayerThresholds1()@plt>
    0x274a90c: add    rbp,0x1
    0x274a910: cmp    rbp,r15
    0x274a913: jb     274a890
    0x274a919: mov    rax,QWORD PTR [rsp+0x10]
    0x274a91e: lea    r14,[rax+0x8320]
    0x274a925: mov    rdi,r14
    0x274a928: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274a92d: mov    ebx,eax
    0x274a92f: mov    rax,QWORD PTR [rsp+0x18]
    0x274a934: lea    rdi,[rax+0x348]
    0x274a93b: mov    QWORD PTR [rsp+0x8],rdi
    0x274a940: call   1f775f0 <eastl::vector<GameCore::Game::Eras::PlayerThresholds, eastl::allocator>::size() const@plt>
    0x274a945: test   ebx,ebx
    0x274a947: je     274a9e3
    0x274a94d: mov    r15d,ebx
    0x274a950: mov    r12d,eax
    0x274a953: xor    ebp,ebp
    0x274a955: lea    r13,[rsp+0x20]
    0x274a95a: mov    rdi,r13
    0x274a95d: call   1e9c440 <GameCore::GameEras::Reflection::PlayerThresholds1::PlayerThresholds1()@plt>
    0x274a962: cmp    rbp,r12
    0x274a965: jae    274a9b8
    0x274a967: mov    rdi,QWORD PTR [rsp+0x8]
    0x274a96c: mov    esi,ebp
    0x274a96e: call   1e21260 <eastl::vector<GameCore::Game::Eras::PlayerThresholds, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274a973: mov    rbx,rax
    0x274a976: mov    rdi,rbx
    0x274a979: call   1e4e590 <GameCore::Game::Eras::PlayerThresholds::GetGoldenAgeThreshold() const@plt>
    0x274a97e: mov    DWORD PTR [rsp+0x20],eax
    0x274a982: mov    rdi,rbx
    0x274a985: call   1ee1d80 <GameCore::Game::Eras::PlayerThresholds::GetDarkAgeThreshold() const@plt>
    0x274a98a: mov    DWORD PTR [rsp+0x24],eax
    0x274a98e: mov    eax,DWORD PTR [rbx]
    0x274a990: mov    DWORD PTR [rsp+0x28],eax
    0x274a994: mov    eax,DWORD PTR [rbx+0x4]
    0x274a997: mov    DWORD PTR [rsp+0x2c],eax
    0x274a99b: mov    rdi,rbx
    0x274a99e: call   1eef380 <GameCore::Game::Eras::PlayerThresholds::GetBaseline() const@plt>
    0x274a9a3: mov    DWORD PTR [rsp+0x30],eax
    0x274a9a7: add    rbx,0x10
    0x274a9ab: lea    rdi,[rsp+0x38]
    0x274a9b0: mov    rsi,rbx
    0x274a9b3: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274a9b8: mov    rdi,r14
    0x274a9bb: mov    rsi,rbp
    0x274a9be: call   1e6a950 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long)@plt>
    0x274a9c3: mov    rdi,rax
    0x274a9c6: mov    rsi,r13
    0x274a9c9: call   1f70cc0 <GameCore::GameEras::Reflection::PlayerThresholds1::operator=(GameCore::GameEras::Reflection::PlayerThresholds1 const&)@plt>
    0x274a9ce: mov    rdi,r13
    0x274a9d1: call   1f93290 <GameCore::GameEras::Reflection::PlayerThresholds1::~PlayerThresholds1()@plt>
    0x274a9d6: add    rbp,0x1
    0x274a9da: cmp    rbp,r15
    0x274a9dd: jb     274a95a
    0x274a9e3: mov    rax,QWORD PTR [rsp+0x10]
    0x274a9e8: lea    r14,[rax+0xe0]
    0x274a9ef: mov    rdi,r14
    0x274a9f2: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274a9f7: mov    ebp,eax
    0x274a9f9: mov    rdi,QWORD PTR [rsp+0x18]
    0x274a9fe: add    rdi,0x1c8
    0x274aa05: mov    r13,rdi
    0x274aa08: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274aa0d: test   ebp,ebp
    0x274aa0f: je     274aa4b
    0x274aa11: mov    r15d,eax
    0x274aa14: mov    r12d,ebp
    0x274aa17: xor    ebp,ebp
    0x274aa19: nop    DWORD PTR [rax+0x0]
    0x274aa20: cmp    rbp,r15
    0x274aa23: jae    274aa42
    0x274aa25: mov    rdi,r13
    0x274aa28: mov    esi,ebp
    0x274aa2a: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274aa2f: mov    ebx,DWORD PTR [rax]
    0x274aa31: mov    rdi,r14
    0x274aa34: mov    rsi,rbp
    0x274aa37: call   1f5d0b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long)@plt>
    0x274aa3c: cmp    ebx,0x0
    0x274aa3f: setg   BYTE PTR [rax]
    0x274aa42: add    rbp,0x1
    0x274aa46: cmp    r12,rbp
    0x274aa49: jne    274aa20
    0x274aa4b: call   1f0b670 <GameCore::Rules::Era::Get()@plt>
    0x274aa50: mov    rdi,rax
    0x274aa53: call   1eeac50 <GameCore::Rules::Era::Shared::Instance::GetLastEra()@plt>
    0x274aa58: mov    rcx,QWORD PTR [rsp+0x10]
    0x274aa5d: mov    DWORD PTR [rcx+0x4],eax
    0x274aa60: add    rsp,0x98
    0x274aa67: pop    rbx
    0x274aa68: pop    r12
    0x274aa6a: pop    r13
    0x274aa6c: pop    r14
    0x274aa6e: pop    r15
    0x274aa70: pop    rbp
    0x274aa71: ret
    0x274aa72: jmp    274aa78
    0x274aa74: jmp    274aa78
    0x274aa76: jmp    274aa78
    0x274aa78: mov    rbx,rax
    0x274aa7b: lea    rdi,[rsp+0x20]
    0x274aa80: call   1f93290 <GameCore::GameEras::Reflection::PlayerThresholds1::~PlayerThresholds1()@plt>
    0x274aa85: mov    rdi,rbx
    0x274aa88: call   1f76d40 <_Unwind_Resume@plt>
    0x274aa8d: jmp    274aaae
    0x274aa8f: jmp    274aa91
    0x274aa91: mov    rbx,rax
    0x274aa94: lea    rdi,[rsp+0x20]
    0x274aa99: call   1e06d90 <GameCore::GameEras::Reflection::PlayerChoices1::~PlayerChoices1()@plt>
    0x274aa9e: mov    rdi,rbx
    0x274aaa1: call   1f76d40 <_Unwind_Resume@plt>
    0x274aaa6: jmp    274aaae
    0x274aaa8: jmp    274aaae
    0x274aaaa: jmp    274aaae
    0x274aaac: jmp    274aaae
    0x274aaae: mov    rbx,rax
    0x274aab1: lea    rdi,[rsp+0x20]
    0x274aab6: call   1f83420 <GameCore::GameEras::Reflection::PlayerScores1::~PlayerScores1()@plt>
    0x274aabb: mov    rdi,rbx
    0x274aabe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x274a230";
}
// XP2 pending 0x274ab10
void GameCore::Cache::Game::Eras::Check(const GameCore::Game::Eras * pkEras, const GameCore::Cache::Game::Eras::Values & kValues) {
    /* XP2 assembly
    0x274ab10: push   r14
    0x274ab12: push   rbx
    0x274ab13: sub    rsp,0x9128
    0x274ab1a: mov    rbx,rdi
    0x274ab1d: lea    r14,[rsp+0x8]
    0x274ab22: mov    rdi,r14
    0x274ab25: call   1fa7a30 <GameCore::Cache::Game::Eras::Values::Values()@plt>
    0x274ab2a: xor    edx,edx
    0x274ab2c: mov    rdi,rbx
    0x274ab2f: mov    rsi,r14
    0x274ab32: call   1fa7a20 <GameCore::Cache::Game::Eras::Fill(GameCore::Game::Eras const*, GameCore::Cache::Game::Eras::Values&, bool)@plt>
    0x274ab37: lea    rdi,[rsp+0x8]
    0x274ab3c: call   1f3b3e0 <GameCore::Cache::Game::Eras::Values::~Values()@plt>
    0x274ab41: add    rsp,0x9128
    0x274ab48: pop    rbx
    0x274ab49: pop    r14
    0x274ab4b: ret
    0x274ab4c: mov    rbx,rax
    0x274ab4f: lea    rdi,[rsp+0x8]
    0x274ab54: call   1f3b3e0 <GameCore::Cache::Game::Eras::Values::~Values()@plt>
    0x274ab59: mov    rdi,rbx
    0x274ab5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x274ab10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Eras::Values
// XP2 pending 0x274c210
GameCore::Cache::Game::Eras::Values::Values() {
    /* XP2 assembly
    0x274c210: jmp    1e83540 <GameCore::GameEras::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x274c210";
}
// XP2 pending 0x274c220
GameCore::Cache::Game::Eras::Values::~Values() {
    /* XP2 assembly
    0x274c220: jmp    1e35d30 <GameCore::GameEras::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x274c220";
}
// XP2 pending 0x274c230
GameCore::Cache::Game::Eras::Values & GameCore::Cache::Game::Eras::Values::operator=(const GameCore::Cache::Game::Eras::Values &) {
    /* XP2 assembly
    0x274c230: push   rbx
    0x274c231: mov    rbx,rdi
    0x274c234: call   1dfe730 <GameCore::GameEras::Reflection::Variants1::operator=(GameCore::GameEras::Reflection::Variants1 const&)@plt>
    0x274c239: mov    rax,rbx
    0x274c23c: pop    rbx
    0x274c23d: ret
    */
    throw "TODO: reconstruct 0x274c230";
}
// XP2 pending 0x274a1f0
bool GameCore::Cache::Game::Eras::Values::operator==(const GameCore::Cache::Game::Eras::Values & rhs) const {
    /* XP2 assembly
    0x274a1f0: jmp    1e0f960 <GameCore::GameEras::Reflection::Variants1::operator==(GameCore::GameEras::Reflection::Variants1 const&) const@plt>
    */
    throw "TODO: reconstruct 0x274a1f0";
}
#endif // XP2 scaffold
