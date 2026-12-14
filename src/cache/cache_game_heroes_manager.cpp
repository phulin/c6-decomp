
#if 0 // XP2 scaffold
// GameCore::Cache::Game::HeroesManager
// XP2 pending 0x275aab0
GameCore::Cache::Game::HeroesManager::HeroesManager() {
    /* XP2 assembly
    0x275aab0: add    rdi,0x8
    0x275aab4: jmp    1f9c140 <GameCore::Cache::Game::HeroesManager::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x275aab0";
}
// XP2 pending 0x275aac0
GameCore::Cache::Game::HeroesManager::~HeroesManager() {
    /* XP2 assembly
    0x275aac0: add    rdi,0x8
    0x275aac4: jmp    1e11bc0 <GameCore::Cache::Game::HeroesManager::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x275aac0";
}
// XP2 pending 0x275aad0
void GameCore::Cache::Game::HeroesManager::Initialize(const GameCore::Game::HeroesManager * pkGameHeroesManager) {
    /* XP2 assembly
    0x275aad0: lea    rax,[rdi+0x8]
    0x275aad4: mov    rdi,rsi
    0x275aad7: mov    rsi,rax
    0x275aada: jmp    1ee6f40 <GameCore::Cache::Game::HeroesManager::Fill(GameCore::Game::HeroesManager const*, GameCore::Cache::Game::HeroesManager::Values&)@plt>
    */
    throw "TODO: reconstruct 0x275aad0";
}
// XP2 pending 0x275ad20
void GameCore::Cache::Game::HeroesManager::Uninitialize() {
    /* XP2 assembly
    0x275ad20: ret
    */
    throw "TODO: reconstruct 0x275ad20";
}
// XP2 pending 0x275ad30
void GameCore::Cache::Game::HeroesManager::Update(const GameCore::Game::HeroesManager * pkGameHeroesManager, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x275ad30: push   r14
    0x275ad32: push   rbx
    0x275ad33: push   rax
    0x275ad34: mov    r14,rsi
    0x275ad37: mov    rbx,rdi
    0x275ad3a: test   ecx,ecx
    0x275ad3c: je     275ad46
    0x275ad3e: mov    rdi,r14
    0x275ad41: call   1f819c0 <GameCore::Cache::Game::HeroesManager::Check(GameCore::Game::HeroesManager const*, GameCore::Cache::Game::HeroesManager::Values const&)@plt>
    0x275ad46: add    rbx,0x8
    0x275ad4a: mov    rdi,r14
    0x275ad4d: mov    rsi,rbx
    0x275ad50: add    rsp,0x8
    0x275ad54: pop    rbx
    0x275ad55: pop    r14
    0x275ad57: jmp    1ee6f40 <GameCore::Cache::Game::HeroesManager::Fill(GameCore::Game::HeroesManager const*, GameCore::Cache::Game::HeroesManager::Values&)@plt>
    */
    throw "TODO: reconstruct 0x275ad30";
}
// XP2 pending 0x275adb0
void GameCore::Cache::Game::HeroesManager::Update(const GameCore::Cache::Game::HeroesManager::Values & kValues) {
    /* XP2 assembly
    0x275adb0: add    rdi,0x8
    0x275adb4: jmp    1ec91c0 <GameCore::Cache::Game::HeroesManager::Values::operator=(GameCore::Cache::Game::HeroesManager::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x275adb0";
}
// XP2 pending 0x275adc0
GameCore::HeroClassTypes GameCore::Cache::Game::HeroesManager::GetUnitHeroClass(GameCore::UnitTypes eUnitType) const {
    /* XP2 assembly
    0x275adc0: push   rbx
    0x275adc1: mov    ebx,esi
    0x275adc3: cmp    ebx,0xffffffff
    0x275adc6: je     275add5
    0x275adc8: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x275adcd: mov    edi,ebx
    0x275adcf: pop    rbx
    0x275add0: jmp    1e253f0 <GameCore::Game::HeroesManager::GetUnitHeroClassType(GameCore::UnitTypes)@plt>
    0x275add5: mov    eax,0xffffffff
    0x275adda: pop    rbx
    0x275addb: ret
    */
    throw "TODO: reconstruct 0x275adc0";
}
// XP2 pending 0x275ae30
bool GameCore::Cache::Game::HeroesManager::IsHeroDiscovered(GameCore::PlayerTypes ePlayer, GameCore::HeroClassTypes eHeroClass) {
    /* XP2 assembly
    0x275ae30: push   rbp
    0x275ae31: push   r14
    0x275ae33: push   rbx
    0x275ae34: mov    r14d,edx
    0x275ae37: mov    ebp,esi
    0x275ae39: mov    rbx,rdi
    0x275ae3c: cmp    ebp,0xffffffff
    0x275ae3f: je     275ae88
    0x275ae41: add    rbx,0x8
    0x275ae45: mov    rdi,rbx
    0x275ae48: call   1f86450 <eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>::size() const@plt>
    0x275ae4d: cmp    eax,ebp
    0x275ae4f: jle    275ae88
    0x275ae51: mov    rdi,rbx
    0x275ae54: mov    esi,ebp
    0x275ae56: call   1f80180 <eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>::operator[](unsigned int)@plt>
    0x275ae5b: mov    rbx,rax
    0x275ae5e: cmp    r14d,0xffffffff
    0x275ae62: je     275ae88
    0x275ae64: add    rbx,0x8
    0x275ae68: mov    rdi,rbx
    0x275ae6b: call   1f045f0 <eastl::vector<bool, eastl::allocator>::size() const@plt>
    0x275ae70: cmp    eax,r14d
    0x275ae73: jle    275ae88
    0x275ae75: mov    rdi,rbx
    0x275ae78: mov    esi,r14d
    0x275ae7b: call   1ebecd0 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int) const@plt>
    0x275ae80: cmp    BYTE PTR [rax],0x0
    0x275ae83: setne  al
    0x275ae86: jmp    275ae8a
    0x275ae88: xor    eax,eax
    0x275ae8a: pop    rbx
    0x275ae8b: pop    r14
    0x275ae8d: pop    rbp
    0x275ae8e: ret
    */
    throw "TODO: reconstruct 0x275ae30";
}
// XP2 pending 0x275ae90
GameCore::PlayerTypes GameCore::Cache::Game::HeroesManager::GetHeroClaimPlayer(GameCore::HeroClassTypes eHeroClass) {
    /* XP2 assembly
    0x275ae90: push   rbp
    0x275ae91: push   r14
    0x275ae93: push   rbx
    0x275ae94: mov    ebp,esi
    0x275ae96: mov    rbx,rdi
    0x275ae99: mov    r14d,0xffffffff
    0x275ae9f: cmp    ebp,0xffffffff
    0x275aea2: je     275aec1
    0x275aea4: add    rbx,0x28
    0x275aea8: mov    rdi,rbx
    0x275aeab: call   1e76130 <eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator>::size() const@plt>
    0x275aeb0: cmp    eax,ebp
    0x275aeb2: jle    275aec1
    0x275aeb4: mov    rdi,rbx
    0x275aeb7: mov    esi,ebp
    0x275aeb9: call   1e161a0 <eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator>::operator[](unsigned int)@plt>
    0x275aebe: mov    r14d,DWORD PTR [rax]
    0x275aec1: mov    eax,r14d
    0x275aec4: pop    rbx
    0x275aec5: pop    r14
    0x275aec7: pop    rbp
    0x275aec8: ret
    */
    throw "TODO: reconstruct 0x275ae90";
}
// XP2 pending 0x275aed0
GameCore::Player::CityID GameCore::Cache::Game::HeroesManager::GetHeroOriginCityID(GameCore::HeroClassTypes eHeroClass) const {
    /* XP2 assembly
    0x275aed0: push   rbp
    0x275aed1: push   r14
    0x275aed3: push   rbx
    0x275aed4: mov    ebp,edx
    0x275aed6: mov    rbx,rsi
    0x275aed9: mov    r14,rdi
    0x275aedc: cmp    ebp,0xffffffff
    0x275aedf: je     275af09
    0x275aee1: add    rbx,0x28
    0x275aee5: mov    rdi,rbx
    0x275aee8: call   1e76130 <eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator>::size() const@plt>
    0x275aeed: cmp    eax,ebp
    0x275aeef: jle    275af09
    0x275aef1: mov    rdi,rbx
    0x275aef4: mov    esi,ebp
    0x275aef6: call   1ec0fc0 <eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator>::operator[](unsigned int) const@plt>
    0x275aefb: lea    rsi,[rax+0x8]
    0x275aeff: mov    rdi,r14
    0x275af02: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x275af07: jmp    275af11
    0x275af09: mov    rdi,r14
    0x275af0c: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x275af11: mov    rax,r14
    0x275af14: pop    rbx
    0x275af15: pop    r14
    0x275af17: pop    rbp
    0x275af18: ret
    */
    throw "TODO: reconstruct 0x275aed0";
}
// XP2 pending 0x275af20
GameCore::BuildingTypes GameCore::Cache::Game::HeroesManager::GetPlayerHeroOriginBuildingType(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x275af20: push   rbp
    0x275af21: push   r14
    0x275af23: push   rbx
    0x275af24: mov    ebp,esi
    0x275af26: mov    rbx,rdi
    0x275af29: mov    r14d,0xffffffff
    0x275af2f: cmp    ebp,0xffffffff
    0x275af32: je     275af52
    0x275af34: add    rbx,0x8
    0x275af38: mov    rdi,rbx
    0x275af3b: call   1f86450 <eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>::size() const@plt>
    0x275af40: cmp    eax,ebp
    0x275af42: jle    275af52
    0x275af44: mov    rdi,rbx
    0x275af47: mov    esi,ebp
    0x275af49: call   1f40520 <eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>::operator[](unsigned int) const@plt>
    0x275af4e: mov    r14d,DWORD PTR [rax+0x28]
    0x275af52: mov    eax,r14d
    0x275af55: pop    rbx
    0x275af56: pop    r14
    0x275af58: pop    rbp
    0x275af59: ret
    */
    throw "TODO: reconstruct 0x275af20";
}
// XP2 pending 0x275aae0
void GameCore::Cache::Game::HeroesManager::Fill(const GameCore::Game::HeroesManager * pkGameHeroesManager, GameCore::Cache::Game::HeroesManager::Values & kValues) {
    /* XP2 assembly
    0x275aae0: push   rbp
    0x275aae1: push   r15
    0x275aae3: push   r14
    0x275aae5: push   r13
    0x275aae7: push   r12
    0x275aae9: push   rbx
    0x275aaea: sub    rsp,0x58
    0x275aaee: mov    rbp,rsi
    0x275aaf1: mov    rbx,rdi
    0x275aaf4: lea    r14,[rbp+0x20]
    0x275aaf8: mov    rdi,r14
    0x275aafb: call   1f93230 <eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator>::clear()@plt>
    0x275ab00: mov    QWORD PTR [rsp+0x18],rbp
    0x275ab05: mov    rdi,rbp
    0x275ab08: call   1f96b30 <eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>::clear()@plt>
    0x275ab0d: call   1e87a90 <GameCore::Game::HeroesManager::IsActive()@plt>
    0x275ab12: test   al,al
    0x275ab14: je     275acf2
    0x275ab1a: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x275ab1f: mov    QWORD PTR [rsp+0x8],r14
    0x275ab24: mov    r14,rax
    0x275ab27: mov    rdi,r14
    0x275ab2a: call   1e39800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::begin() const@plt>
    0x275ab2f: mov    rbp,rax
    0x275ab32: mov    QWORD PTR [rsp+0x10],r14
    0x275ab37: mov    rdi,r14
    0x275ab3a: call   1ebac70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::end() const@plt>
    0x275ab3f: mov    r12,rax
    0x275ab42: cmp    rbp,r12
    0x275ab45: je     275abb4
    0x275ab47: lea    r15,[rsp+0x20]
    0x275ab4c: lea    r13,[rsp+0x50]
    0x275ab51: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x275ab60: mov    rdi,QWORD PTR [rbp+0x0]
    0x275ab64: call   1f87570 <GameCore::Definition::HeroClass::GetCollectionIndex() const@plt>
    0x275ab69: mov    r14d,eax
    0x275ab6c: mov    rdi,r15
    0x275ab6f: call   1eac3b0 <GameCore::Cache::Game::HeroesManager::HeroCacheData::HeroCacheData()@plt>
    0x275ab74: mov    rdi,rbx
    0x275ab77: mov    esi,r14d
    0x275ab7a: call   1e50fc0 <GameCore::Game::HeroesManager::GetHeroClaimPlayer(GameCore::HeroClassTypes) const@plt>
    0x275ab7f: mov    DWORD PTR [rsp+0x20],eax
    0x275ab83: mov    rdi,r13
    0x275ab86: mov    rsi,rbx
    0x275ab89: mov    edx,r14d
    0x275ab8c: call   1f6e3d0 <GameCore::Game::HeroesManager::GetHeroOriginCityID(GameCore::HeroClassTypes) const@plt>
    0x275ab91: lea    rdi,[rsp+0x28]
    0x275ab96: mov    rsi,r13
    0x275ab99: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x275ab9e: mov    rdi,QWORD PTR [rsp+0x8]
    0x275aba3: mov    rsi,r15
    0x275aba6: call   1eb65b0 <eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator>::push_back(GameCore::Cache::Game::HeroesManager::HeroCacheData const&)@plt>
    0x275abab: add    rbp,0x8
    0x275abaf: cmp    r12,rbp
    0x275abb2: jne    275ab60
    0x275abb4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x275abb9: mov    rdi,rax
    0x275abbc: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x275abc1: mov    rbx,rax
    0x275abc4: mov    rdi,rbx
    0x275abc7: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x275abcc: mov    r15,rax
    0x275abcf: mov    rdi,rbx
    0x275abd2: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x275abd7: mov    r12,rax
    0x275abda: cmp    r15,r12
    0x275abdd: je     275acf2
    0x275abe3: mov    QWORD PTR [rsp+0x8],r12
    0x275abe8: nop    DWORD PTR [rax+rax*1+0x0]
    0x275abf0: mov    r13,QWORD PTR [r15]
    0x275abf3: test   r13,r13
    0x275abf6: je     275ace5
    0x275abfc: mov    rbx,QWORD PTR [rsp+0x10]
    0x275ac01: mov    rdi,rbx
    0x275ac04: call   1e39800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::begin() const@plt>
    0x275ac09: mov    rbp,rax
    0x275ac0c: mov    rdi,rbx
    0x275ac0f: call   1ebac70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::end() const@plt>
    0x275ac14: mov    r14,rax
    0x275ac17: cmp    rbp,r14
    0x275ac1a: je     275ac61
    0x275ac1c: nop    DWORD PTR [rax+0x0]
    0x275ac20: mov    rbx,QWORD PTR [rbp+0x0]
    0x275ac24: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x275ac29: mov    r12,rax
    0x275ac2c: mov    rdi,rbx
    0x275ac2f: call   1edab70 <GameCore::Definition::HeroClass::GetCreationProjectTypeHash() const@plt>
    0x275ac34: mov    rdi,r12
    0x275ac37: mov    esi,eax
    0x275ac39: call   1e7cb60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::Find(unsigned int) const@plt>
    0x275ac3e: test   rax,rax
    0x275ac41: je     275ac53
    0x275ac43: mov    rdi,rax
    0x275ac46: call   1edcf60 <GameCore::Definition::Project::GetRequiredBuildingReference() const@plt>
    0x275ac4b: mov    r12,rax
    0x275ac4e: test   r12,r12
    0x275ac51: jne    275ac6e
    0x275ac53: add    rbp,0x8
    0x275ac57: cmp    r14,rbp
    0x275ac5a: jne    275ac20
    0x275ac5c: mov    r12,QWORD PTR [rsp+0x8]
    0x275ac61: lea    rbp,[rsp+0x20]
    0x275ac66: mov    r14d,0xffffffff
    0x275ac6c: jmp    275ac98
    0x275ac6e: mov    rdi,r13
    0x275ac71: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x275ac76: mov    rbx,rax
    0x275ac79: mov    rdi,r12
    0x275ac7c: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x275ac81: mov    rdi,rbx
    0x275ac84: mov    esi,eax
    0x275ac86: call   1f3ba00 <GameCore::Player::Cities::GetBuildBuilding(GameCore::BuildingTypes) const@plt>
    0x275ac8b: mov    r14d,eax
    0x275ac8e: mov    r12,QWORD PTR [rsp+0x8]
    0x275ac93: lea    rbp,[rsp+0x20]
    0x275ac98: mov    rdi,r13
    0x275ac9b: call   1e6a2b0 <GameCore::Player::Instance::GetHeroes() const@plt>
    0x275aca0: mov    rbx,rax
    0x275aca3: mov    rdi,rbp
    0x275aca6: call   1e19750 <GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData::PlayerHeroesCacheData()@plt>
    0x275acab: mov    rdi,r13
    0x275acae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x275acb3: mov    DWORD PTR [rsp+0x20],eax
    0x275acb7: add    rbx,0xc8
    0x275acbe: lea    rdi,[rsp+0x28]
    0x275acc3: mov    rsi,rbx
    0x275acc6: call   1f243d0 <eastl::vector<bool, eastl::allocator>::operator=(eastl::vector<bool, eastl::allocator> const&)@plt>
    0x275accb: mov    DWORD PTR [rsp+0x48],r14d
    0x275acd0: mov    rdi,QWORD PTR [rsp+0x18]
    0x275acd5: mov    rsi,rbp
    0x275acd8: call   1e4e7a0 <eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>::push_back(GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData const&)@plt>
    0x275acdd: mov    rdi,rbp
    0x275ace0: call   1f11f80 <GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData::~PlayerHeroesCacheData()@plt>
    0x275ace5: add    r15,0x8
    0x275ace9: cmp    r15,r12
    0x275acec: jne    275abf0
    0x275acf2: add    rsp,0x58
    0x275acf6: pop    rbx
    0x275acf7: pop    r12
    0x275acf9: pop    r13
    0x275acfb: pop    r14
    0x275acfd: pop    r15
    0x275acff: pop    rbp
    0x275ad00: ret
    0x275ad01: mov    rbx,rax
    0x275ad04: lea    rdi,[rsp+0x20]
    0x275ad09: call   1f11f80 <GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData::~PlayerHeroesCacheData()@plt>
    0x275ad0e: mov    rdi,rbx
    0x275ad11: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x275aae0";
}
// XP2 pending 0x275ad60
void GameCore::Cache::Game::HeroesManager::Check(const GameCore::Game::HeroesManager * pkGameHeroesManager, const GameCore::Cache::Game::HeroesManager::Values & kValues) {
    /* XP2 assembly
    0x275ad60: push   r14
    0x275ad62: push   rbx
    0x275ad63: sub    rsp,0x48
    0x275ad67: mov    rbx,rdi
    0x275ad6a: lea    r14,[rsp+0x8]
    0x275ad6f: mov    rdi,r14
    0x275ad72: call   1f9c140 <GameCore::Cache::Game::HeroesManager::Values::Values()@plt>
    0x275ad77: mov    rdi,rbx
    0x275ad7a: mov    rsi,r14
    0x275ad7d: call   1ee6f40 <GameCore::Cache::Game::HeroesManager::Fill(GameCore::Game::HeroesManager const*, GameCore::Cache::Game::HeroesManager::Values&)@plt>
    0x275ad82: lea    rdi,[rsp+0x8]
    0x275ad87: call   1e11bc0 <GameCore::Cache::Game::HeroesManager::Values::~Values()@plt>
    0x275ad8c: add    rsp,0x48
    0x275ad90: pop    rbx
    0x275ad91: pop    r14
    0x275ad93: ret
    0x275ad94: mov    rbx,rax
    0x275ad97: lea    rdi,[rsp+0x8]
    0x275ad9c: call   1e11bc0 <GameCore::Cache::Game::HeroesManager::Values::~Values()@plt>
    0x275ada1: mov    rdi,rbx
    0x275ada4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x275ad60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::HeroesManager::HeroCacheData
// XP2 pending 0x275b020
GameCore::Cache::Game::HeroesManager::HeroCacheData::HeroCacheData() {
    /* XP2 assembly
    0x275b020: add    rdi,0x8
    0x275b024: jmp    1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    */
    throw "TODO: reconstruct 0x275b020";
}
// XP2 pending 0x275bb60
GameCore::Cache::Game::HeroesManager::HeroCacheData & GameCore::Cache::Game::HeroesManager::HeroCacheData::operator=(const GameCore::Cache::Game::HeroesManager::HeroCacheData &) {
    /* XP2 assembly
    0x275bb60: push   rbx
    0x275bb61: mov    rbx,rdi
    0x275bb64: mov    eax,DWORD PTR [rsi]
    0x275bb66: mov    DWORD PTR [rbx],eax
    0x275bb68: lea    rdi,[rbx+0x8]
    0x275bb6c: add    rsi,0x8
    0x275bb70: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x275bb75: mov    rax,rbx
    0x275bb78: pop    rbx
    0x275bb79: ret
    */
    throw "TODO: reconstruct 0x275bb60";
}
// XP2 pending 0x275bc70
GameCore::Cache::Game::HeroesManager::HeroCacheData::HeroCacheData(const GameCore::Cache::Game::HeroesManager::HeroCacheData &) {
    /* XP2 assembly
    0x275bc70: mov    eax,DWORD PTR [rsi]
    0x275bc72: mov    DWORD PTR [rdi],eax
    0x275bc74: add    rdi,0x8
    0x275bc78: add    rsi,0x8
    0x275bc7c: jmp    1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    */
    throw "TODO: reconstruct 0x275bc70";
}
// XP2 pending 0x275bdb0
GameCore::Cache::Game::HeroesManager::HeroCacheData::HeroCacheData(GameCore::Cache::Game::HeroesManager::HeroCacheData &&) {
    /* XP2 assembly
    0x275bdb0: mov    eax,DWORD PTR [rsi]
    0x275bdb2: mov    DWORD PTR [rdi],eax
    0x275bdb4: add    rdi,0x8
    0x275bdb8: add    rsi,0x8
    0x275bdbc: jmp    1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    */
    throw "TODO: reconstruct 0x275bdb0";
}
// XP2 pending 0x275bed0
GameCore::Cache::Game::HeroesManager::HeroCacheData & GameCore::Cache::Game::HeroesManager::HeroCacheData::operator=(GameCore::Cache::Game::HeroesManager::HeroCacheData &&) {
    /* XP2 assembly
    0x275bed0: push   rbx
    0x275bed1: mov    rbx,rdi
    0x275bed4: mov    eax,DWORD PTR [rsi]
    0x275bed6: mov    DWORD PTR [rbx],eax
    0x275bed8: lea    rdi,[rbx+0x8]
    0x275bedc: add    rsi,0x8
    0x275bee0: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x275bee5: mov    rax,rbx
    0x275bee8: pop    rbx
    0x275bee9: ret
    */
    throw "TODO: reconstruct 0x275bed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData
// XP2 pending 0x275b6c0
GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData & GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData::operator=(const GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData &) {
    /* XP2 assembly
    0x275b6c0: push   r14
    0x275b6c2: push   rbx
    0x275b6c3: push   rax
    0x275b6c4: mov    r14,rsi
    0x275b6c7: mov    rbx,rdi
    0x275b6ca: mov    eax,DWORD PTR [r14]
    0x275b6cd: mov    DWORD PTR [rbx],eax
    0x275b6cf: lea    rdi,[rbx+0x8]
    0x275b6d3: lea    rsi,[r14+0x8]
    0x275b6d7: call   1f243d0 <eastl::vector<bool, eastl::allocator>::operator=(eastl::vector<bool, eastl::allocator> const&)@plt>
    0x275b6dc: mov    eax,DWORD PTR [r14+0x28]
    0x275b6e0: mov    DWORD PTR [rbx+0x28],eax
    0x275b6e3: mov    rax,rbx
    0x275b6e6: add    rsp,0x8
    0x275b6ea: pop    rbx
    0x275b6eb: pop    r14
    0x275b6ed: ret
    */
    throw "TODO: reconstruct 0x275b6c0";
}
// XP2 pending 0x275b7e0
GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData::PlayerHeroesCacheData(const GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData &) {
    /* XP2 assembly
    0x275b7e0: push   r14
    0x275b7e2: push   rbx
    0x275b7e3: push   rax
    0x275b7e4: mov    rbx,rsi
    0x275b7e7: mov    r14,rdi
    0x275b7ea: mov    eax,DWORD PTR [rbx]
    0x275b7ec: mov    DWORD PTR [r14],eax
    0x275b7ef: lea    rdi,[r14+0x8]
    0x275b7f3: lea    rsi,[rbx+0x8]
    0x275b7f7: call   1f28020 <eastl::vector<bool, eastl::allocator>::vector(eastl::vector<bool, eastl::allocator> const&)@plt>
    0x275b7fc: mov    eax,DWORD PTR [rbx+0x28]
    0x275b7ff: mov    DWORD PTR [r14+0x28],eax
    0x275b803: add    rsp,0x8
    0x275b807: pop    rbx
    0x275b808: pop    r14
    0x275b80a: ret
    */
    throw "TODO: reconstruct 0x275b7e0";
}
// XP2 pending 0x275b060
GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData::PlayerHeroesCacheData() {
    /* XP2 assembly
    0x275b060: push   rbx
    0x275b061: mov    rbx,rdi
    0x275b064: lea    rdi,[rbx+0x8]
    0x275b068: call   1fa3ae0 <eastl::vector<bool, eastl::allocator>::vector()@plt>
    0x275b06d: mov    DWORD PTR [rbx+0x28],0xffffffff
    0x275b074: pop    rbx
    0x275b075: ret
    */
    throw "TODO: reconstruct 0x275b060";
}
// XP2 pending 0x275b180
GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData::~PlayerHeroesCacheData() {
    /* XP2 assembly
    0x275b180: add    rdi,0x8
    0x275b184: jmp    1e5fcf0 <eastl::vector<bool, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x275b180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::HeroesManager::Values
// XP2 pending 0x275af60
GameCore::Cache::Game::HeroesManager::Values::Values() {
    /* XP2 assembly
    0x275af60: push   r14
    0x275af62: push   rbx
    0x275af63: push   rax
    0x275af64: mov    rbx,rdi
    0x275af67: call   1fa20f0 <eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>::vector()@plt>
    0x275af6c: lea    rdi,[rbx+0x20]
    0x275af70: call   1e24f30 <eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator>::vector()@plt>
    0x275af75: add    rsp,0x8
    0x275af79: pop    rbx
    0x275af7a: pop    r14
    0x275af7c: ret
    0x275af7d: mov    r14,rax
    0x275af80: mov    rdi,rbx
    0x275af83: call   1ed8b40 <eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>::~vector()@plt>
    0x275af88: mov    rdi,r14
    0x275af8b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x275af60";
}
// XP2 pending 0x275af90
GameCore::Cache::Game::HeroesManager::Values::~Values() {
    /* XP2 assembly
    0x275af90: push   rbx
    0x275af91: mov    rbx,rdi
    0x275af94: lea    rdi,[rbx+0x20]
    0x275af98: call   1eee580 <eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator>::~vector()@plt>
    0x275af9d: mov    rdi,rbx
    0x275afa0: pop    rbx
    0x275afa1: jmp    1ed8b40 <eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x275af90";
}
// XP2 pending 0x275afb0
GameCore::Cache::Game::HeroesManager::Values & GameCore::Cache::Game::HeroesManager::Values::operator=(const GameCore::Cache::Game::HeroesManager::Values &) {
    /* XP2 assembly
    0x275afb0: push   r14
    0x275afb2: push   rbx
    0x275afb3: push   rax
    0x275afb4: mov    rbx,rsi
    0x275afb7: mov    r14,rdi
    0x275afba: call   1fb8170 <eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>::operator=(eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator> const&)@plt>
    0x275afbf: lea    rdi,[r14+0x20]
    0x275afc3: add    rbx,0x20
    0x275afc7: mov    rsi,rbx
    0x275afca: call   1e6f2e0 <eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator>::operator=(eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator> const&)@plt>
    0x275afcf: mov    rax,r14
    0x275afd2: add    rsp,0x8
    0x275afd6: pop    rbx
    0x275afd7: pop    r14
    0x275afd9: ret
    */
    throw "TODO: reconstruct 0x275afb0";
}
// XP2 pending 0x275ade0
bool GameCore::Cache::Game::HeroesManager::Values::operator==(const GameCore::Cache::Game::HeroesManager::Values & rhs) const {
    /* XP2 assembly
    0x275ade0: push   rbp
    0x275ade1: push   r14
    0x275ade3: push   rbx
    0x275ade4: mov    r14,rsi
    0x275ade7: mov    rbx,rdi
    0x275adea: lea    rdi,[rbx+0x20]
    0x275adee: call   1e76130 <eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator>::size() const@plt>
    0x275adf3: mov    ebp,eax
    0x275adf5: lea    rdi,[r14+0x20]
    0x275adf9: call   1e76130 <eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator>::size() const@plt>
    0x275adfe: cmp    ebp,eax
    0x275ae00: jne    275ae1b
    0x275ae02: mov    rdi,rbx
    0x275ae05: call   1f86450 <eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>::size() const@plt>
    0x275ae0a: mov    ebx,eax
    0x275ae0c: mov    rdi,r14
    0x275ae0f: call   1f86450 <eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>::size() const@plt>
    0x275ae14: cmp    ebx,eax
    0x275ae16: sete   al
    0x275ae19: jmp    275ae1d
    0x275ae1b: xor    eax,eax
    0x275ae1d: pop    rbx
    0x275ae1e: pop    r14
    0x275ae20: pop    rbp
    0x275ae21: ret
    */
    throw "TODO: reconstruct 0x275ade0";
}
#endif // XP2 scaffold
