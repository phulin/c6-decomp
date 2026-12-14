
#if 0 // XP2 scaffold
// GameCore::Cache::Emergency::Manager
// XP2 pending 0x272ccb0
GameCore::Cache::Emergency::Manager::Manager() {
    /* XP2 assembly
    0x272ccb0: jmp    1f9fea0 <GameCore::Cache::Emergency::Manager::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x272ccb0";
}
// XP2 pending 0x272ccc0
GameCore::Cache::Emergency::Manager::~Manager() {
    /* XP2 assembly
    0x272ccc0: jmp    1f17090 <GameCore::Cache::Emergency::Manager::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x272ccc0";
}
// XP2 pending 0x272ccd0
void GameCore::Cache::Emergency::Manager::Initialize(const GameCore::Emergency::Manager * pkEmergencyManager, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x272ccd0: mov    rax,rdi
    0x272ccd3: xor    edx,edx
    0x272ccd5: mov    rdi,rsi
    0x272ccd8: mov    rsi,rax
    0x272ccdb: jmp    1e243f0 <GameCore::Cache::Emergency::Manager::Fill(GameCore::Emergency::Manager const*, GameCore::Cache::Emergency::Manager::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x272ccd0";
}
// XP2 pending 0x272e710
void GameCore::Cache::Emergency::Manager::Uninitialize() {
    /* XP2 assembly
    0x272e710: ret
    */
    throw "TODO: reconstruct 0x272e710";
}
// XP2 pending 0x272e720
void GameCore::Cache::Emergency::Manager::Update(const GameCore::Emergency::Manager * pkEmergencyManager, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x272e720: push   r14
    0x272e722: push   rbx
    0x272e723: push   rax
    0x272e724: mov    rbx,rsi
    0x272e727: mov    r14,rdi
    0x272e72a: test   ecx,ecx
    0x272e72c: je     272e736
    0x272e72e: mov    rdi,rbx
    0x272e731: call   1f74860 <GameCore::Cache::Emergency::Manager::Check(GameCore::Emergency::Manager const*, GameCore::Cache::Emergency::Manager::Values const&)@plt>
    0x272e736: xor    edx,edx
    0x272e738: mov    rdi,rbx
    0x272e73b: mov    rsi,r14
    0x272e73e: call   1e243f0 <GameCore::Cache::Emergency::Manager::Fill(GameCore::Emergency::Manager const*, GameCore::Cache::Emergency::Manager::Values&, bool)@plt>
    0x272e743: mov    rdi,rsp
    0x272e746: mov    esi,0x281d81d2
    0x272e74b: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x272e750: mov    rdi,QWORD PTR [rsp]
    0x272e754: call   1ef19d0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type)@plt>
    0x272e759: add    rsp,0x8
    0x272e75d: pop    rbx
    0x272e75e: pop    r14
    0x272e760: ret
    */
    throw "TODO: reconstruct 0x272e720";
}
// XP2 pending 0x272e7c0
void GameCore::Cache::Emergency::Manager::Update(const GameCore::Cache::Emergency::EventStream::ManagerEntry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x272e7c0: jmp    1e50de0 <GameCore::Cache::Emergency::Manager::Values::operator=(GameCore::Cache::Emergency::Manager::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x272e7c0";
}
// XP2 pending 0x272e7d0
const GameCore::Cache::Emergency::Manager::Values & GameCore::Cache::Emergency::Manager::GetCacheValues() const {
    /* XP2 assembly
    0x272e7d0: mov    rax,rdi
    0x272e7d3: ret
    */
    throw "TODO: reconstruct 0x272e7d0";
}
// XP2 pending 0x272cce0
void GameCore::Cache::Emergency::Manager::Fill(const GameCore::Emergency::Manager * pkEmergencyManager, GameCore::Cache::Emergency::Manager::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x272cce0: push   rbp
    0x272cce1: push   r15
    0x272cce3: push   r14
    0x272cce5: push   r13
    0x272cce7: push   r12
    0x272cce9: push   rbx
    0x272ccea: sub    rsp,0x408
    0x272ccf1: mov    r13,rsi
    0x272ccf4: mov    rbx,rdi
    0x272ccf7: lea    rbp,[rsp+0xd8]
    0x272ccff: mov    rdi,rbp
    0x272cd02: call   1ed1080 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272cd07: mov    rdi,rbx
    0x272cd0a: mov    rsi,rbp
    0x272cd0d: call   1f2e810 <GameCore::Emergency::Manager::GetCurrentEmergencies(Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x272cd12: lea    rdi,[rsp+0xc0]
    0x272cd1a: call   1ed1080 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272cd1f: lea    rsi,[rsp+0xc0]
    0x272cd27: mov    rdi,rbx
    0x272cd2a: call   1ecfe90 <GameCore::Emergency::Manager::GetPendingEmergencies(Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x272cd2f: lea    rdi,[rsp+0xd8]
    0x272cd37: call   1eb84a0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272cd3c: mov    esi,eax
    0x272cd3e: mov    rdi,r13
    0x272cd41: call   1e59310 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x272cd46: lea    r15,[r13+0x18]
    0x272cd4a: lea    rdi,[rsp+0xc0]
    0x272cd52: call   1eb84a0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272cd57: mov    esi,eax
    0x272cd59: mov    rdi,r15
    0x272cd5c: call   1e59310 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x272cd61: lea    rdi,[rsp+0xd8]
    0x272cd69: call   1eb84a0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272cd6e: mov    ebx,eax
    0x272cd70: lea    rdi,[rsp+0xc0]
    0x272cd78: call   1eb84a0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272cd7d: add    eax,ebx
    0x272cd7f: jne    272cdad
    0x272cd81: lea    rdi,[rsp+0xc0]
    0x272cd89: call   1fac630 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272cd8e: lea    rdi,[rsp+0xd8]
    0x272cd96: call   1fac630 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272cd9b: add    rsp,0x408
    0x272cda2: pop    rbx
    0x272cda3: pop    r12
    0x272cda5: pop    r13
    0x272cda7: pop    r14
    0x272cda9: pop    r15
    0x272cdab: pop    rbp
    0x272cdac: ret
    0x272cdad: xor    r12d,r12d
    0x272cdb0: lea    rbp,[rsp+0xd8]
    0x272cdb8: lea    r14,[rsp+0xc0]
    0x272cdc0: mov    QWORD PTR [rsp+0x100],r13
    0x272cdc8: mov    rdi,r13
    0x272cdcb: call   1eed330 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x272cdd0: mov    rdi,rbp
    0x272cdd3: call   1eb84a0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272cdd8: mov    eax,eax
    0x272cdda: cmp    r12,rax
    0x272cddd: jae    272ce00
    0x272cddf: mov    rdi,r13
    0x272cde2: call   1eed330 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x272cde7: imul   rcx,r12,0x1d8
    0x272cdee: add    rcx,rax
    0x272cdf1: mov    QWORD PTR [rsp+0x8],rcx
    0x272cdf6: mov    rdi,rbp
    0x272cdf9: mov    rsi,r12
    0x272cdfc: jmp    272ce37
    0x272cdfe: xchg   ax,ax
    0x272ce00: mov    rdi,r15
    0x272ce03: call   1eed330 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x272ce08: mov    rbx,rax
    0x272ce0b: mov    rdi,rbp
    0x272ce0e: call   1eb84a0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272ce13: mov    ecx,r12d
    0x272ce16: sub    ecx,eax
    0x272ce18: imul   rax,rcx,0x1d8
    0x272ce1f: add    rax,rbx
    0x272ce22: mov    QWORD PTR [rsp+0x8],rax
    0x272ce27: mov    rdi,rbp
    0x272ce2a: call   1eb84a0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272ce2f: mov    esi,r12d
    0x272ce32: sub    esi,eax
    0x272ce34: mov    rdi,r14
    0x272ce37: call   1e69940 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x272ce3c: mov    rbx,QWORD PTR [rax]
    0x272ce3f: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x272ce44: mov    esi,DWORD PTR [rbx+0x4]
    0x272ce47: mov    rdi,rax
    0x272ce4a: call   1ec78b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::Find(unsigned int) const@plt>
    0x272ce4f: mov    QWORD PTR [rsp+0x10],rbx
    0x272ce54: test   rax,rax
    0x272ce57: je     272e460
    0x272ce5d: mov    QWORD PTR [rsp+0x18],rax
    0x272ce62: mov    QWORD PTR [rsp+0x28],r12
    0x272ce67: call   1e32a90 <GameCore::Definitions::GetEmergencyAlliance_XP2Definitions()@plt>
    0x272ce6c: mov    rbx,rax
    0x272ce6f: mov    rbp,QWORD PTR [rsp+0x8]
    0x272ce74: mov    rdi,QWORD PTR [rsp+0x18]
    0x272ce79: call   1e325c0 <GameCore::Definition::EmergencyAlliance::GetEmergencyTypeHash() const@plt>
    0x272ce7e: mov    rdi,rbx
    0x272ce81: mov    esi,eax
    0x272ce83: call   1efb480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::Find(unsigned int) const@plt>
    0x272ce88: mov    r12,rax
    0x272ce8b: mov    eax,DWORD PTR [rbp+0x0]
    0x272ce8e: mov    r13,QWORD PTR [rsp+0x10]
    0x272ce93: cmp    eax,DWORD PTR [r13+0x0]
    0x272ce97: jne    272d420
    0x272ce9d: mov    eax,DWORD PTR [rbp+0x4]
    0x272cea0: cmp    eax,DWORD PTR [r13+0x4]
    0x272cea4: jne    272d420
    0x272ceaa: lea    rdi,[rbp+0xc0]
    0x272ceb1: lea    rsi,[rip+0x6cfe9a]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x272ceb8: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x272cebd: test   al,al
    0x272cebf: mov    r13,QWORD PTR [rsp+0x10]
    0x272cec4: je     272d420
    0x272ceca: xor    ebx,ebx
    0x272cecc: mov    r12,QWORD PTR [rsp+0x28]
    0x272ced1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x272ced6: mov    rdi,rax
    0x272ced9: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x272cede: mov    QWORD PTR [rsp+0x28],rax
    0x272cee3: test   bl,bl
    0x272cee5: jne    272cef9
    0x272cee7: mov    rax,QWORD PTR [rsp+0x28]
    0x272ceec: lea    eax,[rax-0x1]
    0x272ceef: cmp    DWORD PTR [r13+0x8],eax
    0x272cef3: jne    272e346
    0x272cef9: cmp    DWORD PTR [r13+0xc],0xffffffff
    0x272cefe: lea    r14,[rbp+0x120]
    0x272cf05: setne  BYTE PTR [rbp+0x180]
    0x272cf0c: mov    rdi,r14
    0x272cf0f: call   1ebef80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272cf14: lea    rbx,[r13+0x30]
    0x272cf18: mov    rdi,rbx
    0x272cf1b: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272cf20: mov    esi,eax
    0x272cf22: mov    rdi,r14
    0x272cf25: call   1f3f360 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x272cf2a: mov    rdi,rbx
    0x272cf2d: call   1ebcf70 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x272cf32: mov    rbp,rax
    0x272cf35: mov    QWORD PTR [rsp+0x30],rbx
    0x272cf3a: mov    rdi,rbx
    0x272cf3d: call   1f1a920 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x272cf42: mov    rbx,rax
    0x272cf45: cmp    rbp,rbx
    0x272cf48: je     272cf6d
    0x272cf4a: nop    WORD PTR [rax+rax*1+0x0]
    0x272cf50: mov    eax,DWORD PTR [rbp+0x0]
    0x272cf53: mov    DWORD PTR [rsp+0x40],eax
    0x272cf57: mov    rdi,r14
    0x272cf5a: lea    rsi,[rsp+0x40]
    0x272cf5f: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x272cf64: add    rbp,0x4
    0x272cf68: cmp    rbx,rbp
    0x272cf6b: jne    272cf50
    0x272cf6d: mov    rax,QWORD PTR [rsp+0x8]
    0x272cf72: lea    r14,[rax+0x168]
    0x272cf79: mov    rdi,r14
    0x272cf7c: call   1ebef80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272cf81: mov    rbx,QWORD PTR [rsp+0x30]
    0x272cf86: mov    rdi,rbx
    0x272cf89: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272cf8e: lea    esi,[rax+0x1]
    0x272cf91: mov    rdi,r14
    0x272cf94: call   1f3f360 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x272cf99: mov    rdi,r14
    0x272cf9c: mov    rsi,r13
    0x272cf9f: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x272cfa4: mov    rdi,rbx
    0x272cfa7: call   1ebcf70 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x272cfac: mov    rbp,rax
    0x272cfaf: mov    rdi,rbx
    0x272cfb2: call   1f1a920 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x272cfb7: mov    rbx,rax
    0x272cfba: cmp    rbp,rbx
    0x272cfbd: je     272cfdd
    0x272cfbf: nop
    0x272cfc0: mov    eax,DWORD PTR [rbp+0x0]
    0x272cfc3: mov    DWORD PTR [rsp+0x40],eax
    0x272cfc7: mov    rdi,r14
    0x272cfca: lea    rsi,[rsp+0x40]
    0x272cfcf: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x272cfd4: add    rbp,0x4
    0x272cfd8: cmp    rbx,rbp
    0x272cfdb: jne    272cfc0
    0x272cfdd: mov    rax,QWORD PTR [rsp+0x8]
    0x272cfe2: lea    rdi,[rax+0x138]
    0x272cfe9: mov    QWORD PTR [rsp+0x20],rdi
    0x272cfee: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272cff3: xor    esi,esi
    0x272cff5: mov    rdi,r13
    0x272cff8: call   1ec6dd0 <GameCore::Emergency::Instance::GetData(GameCore::Emergency::Instance::DataTypes) const@plt>
    0x272cffd: mov    r14,rax
    0x272d000: mov    rdi,r13
    0x272d003: call   1f9b560 <GameCore::Emergency::Instance::GetDataEnd() const@plt>
    0x272d008: cmp    r14,rax
    0x272d00b: lea    rbp,[rsp+0x108]
    0x272d013: je     272d270
    0x272d019: mov    rax,QWORD PTR [rsp+0x8]
    0x272d01e: lea    rax,[rax+0x150]
    0x272d025: mov    QWORD PTR [rsp+0x38],rax
    0x272d02a: mov    edi,DWORD PTR [r14]
    0x272d02d: call   1f7df10 <GameCore::City::CManager::GetCityAt(unsigned int)@plt>
    0x272d032: mov    rbx,rax
    0x272d035: test   rbx,rbx
    0x272d038: je     272d064
    0x272d03a: mov    rdi,QWORD PTR [rsp+0x18]
    0x272d03f: call   1ea5270 <GameCore::Definition::EmergencyAlliance::GetGoalTriggerHash() const@plt>
    0x272d044: cmp    eax,0xda9861cd
    0x272d049: jne    272d0b6
    0x272d04b: lea    rbp,[r14+0x4]
    0x272d04f: mov    rdi,r13
    0x272d052: call   1f9b560 <GameCore::Emergency::Instance::GetDataEnd() const@plt>
    0x272d057: cmp    rbp,rax
    0x272d05a: lea    rbp,[rsp+0x108]
    0x272d062: je     272d0b6
    0x272d064: lea    rbx,[rsp+0x40]
    0x272d069: mov    rdi,rbx
    0x272d06c: lea    rsi,[rip+0x6cfcdf]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x272d073: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x272d078: mov    rdi,QWORD PTR [rsp+0x20]
    0x272d07d: mov    rsi,rbx
    0x272d080: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272d085: mov    rdi,rbx
    0x272d088: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272d08d: mov    rdi,rbx
    0x272d090: lea    rsi,[rip+0x6cfcbb]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x272d097: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x272d09c: mov    rdi,QWORD PTR [rsp+0x38]
    0x272d0a1: mov    rsi,rbx
    0x272d0a4: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272d0a9: mov    rdi,rbx
    0x272d0ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272d0b1: jmp    272d25b
    0x272d0b6: mov    rdi,QWORD PTR [rsp+0x18]
    0x272d0bb: call   1e5af80 <GameCore::Definition::EmergencyAlliance::GetGoalTextBlock() const@plt>
    0x272d0c0: mov    rdi,rax
    0x272d0c3: call   1e98900 <GameCore::Definition::EmergencyGoalText::GetListGoal() const@plt>
    0x272d0c8: lea    rdi,[rsp+0x40]
    0x272d0cd: mov    rsi,rax
    0x272d0d0: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d0d5: mov    rdi,QWORD PTR [rsp+0x18]
    0x272d0da: call   1e5af80 <GameCore::Definition::EmergencyAlliance::GetGoalTextBlock() const@plt>
    0x272d0df: mov    rdi,rax
    0x272d0e2: call   1e575d0 <GameCore::Definition::EmergencyGoalText::GetTargetListGoal() const@plt>
    0x272d0e7: mov    rdi,rbp
    0x272d0ea: mov    rsi,rax
    0x272d0ed: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d0f2: mov    rax,QWORD PTR [rbx]
    0x272d0f5: mov    rdi,rbx
    0x272d0f8: call   QWORD PTR [rax+0x30]
    0x272d0fb: lea    rdi,[rsp+0x40]
    0x272d100: mov    rsi,rax
    0x272d103: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272d108: mov    rax,QWORD PTR [rbx]
    0x272d10b: mov    rdi,rbx
    0x272d10e: call   QWORD PTR [rax+0x30]
    0x272d111: mov    rdi,rbp
    0x272d114: mov    rsi,rax
    0x272d117: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272d11c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x272d121: mov    esi,DWORD PTR [r13+0x0]
    0x272d125: mov    rdi,rax
    0x272d128: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x272d12d: mov    rdi,rax
    0x272d130: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x272d135: mov    rdi,rax
    0x272d138: call   1f71e60 <GameCore::Player::Religion::GetReligionCreated() const@plt>
    0x272d13d: test   rax,rax
    0x272d140: lea    r13,[rsp+0x40]
    0x272d145: je     272d1ee
    0x272d14b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x272d150: mov    rcx,QWORD PTR [rsp+0x10]
    0x272d155: mov    esi,DWORD PTR [rcx]
    0x272d157: mov    rdi,rax
    0x272d15a: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x272d15f: mov    rdi,rax
    0x272d162: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x272d167: mov    rdi,rax
    0x272d16a: call   1f71e60 <GameCore::Player::Religion::GetReligionCreated() const@plt>
    0x272d16f: lea    rdi,[rsp+0x388]
    0x272d177: mov    rsi,rax
    0x272d17a: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x272d17f: lea    rdi,[rsp+0x388]
    0x272d187: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272d18c: mov    rdi,r13
    0x272d18f: mov    rsi,rax
    0x272d192: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272d197: mov    rdi,r13
    0x272d19a: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272d19f: mov    rdi,r13
    0x272d1a2: mov    esi,eax
    0x272d1a4: lea    rdx,[rip+0x7db067]        # 2f08212 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x62>
    0x272d1ab: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272d1b0: lea    rdi,[rsp+0x388]
    0x272d1b8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272d1bd: mov    rdi,rbp
    0x272d1c0: mov    rsi,rax
    0x272d1c3: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272d1c8: mov    rdi,rbp
    0x272d1cb: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272d1d0: mov    rdi,rbp
    0x272d1d3: mov    esi,eax
    0x272d1d5: lea    rdx,[rip+0x7db036]        # 2f08212 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x62>
    0x272d1dc: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272d1e1: lea    rdi,[rsp+0x388]
    0x272d1e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272d1ee: mov    rdi,r13
    0x272d1f1: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272d1f6: lea    rbx,[rsp+0x388]
    0x272d1fe: mov    rdi,rbx
    0x272d201: mov    rsi,rax
    0x272d204: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x272d209: mov    rdi,QWORD PTR [rsp+0x20]
    0x272d20e: mov    rsi,rbx
    0x272d211: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272d216: mov    rdi,rbx
    0x272d219: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272d21e: mov    rdi,rbp
    0x272d221: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272d226: mov    rdi,rbx
    0x272d229: mov    rsi,rax
    0x272d22c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x272d231: mov    rdi,QWORD PTR [rsp+0x38]
    0x272d236: mov    rsi,rbx
    0x272d239: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272d23e: mov    rdi,rbx
    0x272d241: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272d246: mov    rdi,rbp
    0x272d249: call   1e2f960 <Localization::String::~String()@plt>
    0x272d24e: mov    rdi,r13
    0x272d251: call   1e2f960 <Localization::String::~String()@plt>
    0x272d256: mov    r13,QWORD PTR [rsp+0x10]
    0x272d25b: add    r14,0x4
    0x272d25f: mov    rdi,r13
    0x272d262: call   1f9b560 <GameCore::Emergency::Instance::GetDataEnd() const@plt>
    0x272d267: cmp    r14,rax
    0x272d26a: jne    272d02a
    0x272d270: mov    rbp,QWORD PTR [rsp+0x8]
    0x272d275: lea    rbx,[rbp+0x188]
    0x272d27c: mov    rdi,rbx
    0x272d27f: call   1e1d4e0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272d284: mov    rdi,r13
    0x272d287: call   1f988b0 <GameCore::Emergency::Instance::GetNumGoals() const@plt>
    0x272d28c: mov    esi,eax
    0x272d28e: mov    rdi,rbx
    0x272d291: call   1ea2130 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x272d296: mov    BYTE PTR [rbp+0x1d0],0x1
    0x272d29d: mov    rdi,r13
    0x272d2a0: call   1f988b0 <GameCore::Emergency::Instance::GetNumGoals() const@plt>
    0x272d2a5: test   eax,eax
    0x272d2a7: je     272d2ef
    0x272d2a9: xor    ebp,ebp
    0x272d2ab: mov    rdi,r13
    0x272d2ae: mov    esi,ebp
    0x272d2b0: call   1e6a740 <GameCore::Emergency::Instance::GetStatus(unsigned int) const@plt>
    0x272d2b5: mov    BYTE PTR [rsp+0x40],al
    0x272d2b9: mov    rdi,rbx
    0x272d2bc: lea    rsi,[rsp+0x40]
    0x272d2c1: call   1fafa00 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::push_back(bool&&)@plt>
    0x272d2c6: mov    rdi,r13
    0x272d2c9: mov    esi,ebp
    0x272d2cb: call   1e6a740 <GameCore::Emergency::Instance::GetStatus(unsigned int) const@plt>
    0x272d2d0: test   al,al
    0x272d2d2: jne    272d2e0
    0x272d2d4: mov    rax,QWORD PTR [rsp+0x8]
    0x272d2d9: mov    BYTE PTR [rax+0x1d0],0x0
    0x272d2e0: add    ebp,0x1
    0x272d2e3: mov    rdi,r13
    0x272d2e6: call   1f988b0 <GameCore::Emergency::Instance::GetNumGoals() const@plt>
    0x272d2eb: cmp    ebp,eax
    0x272d2ed: jb     272d2ab
    0x272d2ef: mov    rcx,QWORD PTR [rsp+0x28]
    0x272d2f4: not    ecx
    0x272d2f6: add    ecx,DWORD PTR [r13+0xc]
    0x272d2fa: mov    rax,QWORD PTR [rsp+0x8]
    0x272d2ff: mov    DWORD PTR [rax+0x1d4],ecx
    0x272d305: lea    rbx,[rax+0x1a0]
    0x272d30c: mov    rdi,rbx
    0x272d30f: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272d314: mov    DWORD PTR [rsp+0x40],0x0
    0x272d31c: mov    esi,0x40
    0x272d321: mov    QWORD PTR [rsp+0x18],rbx
    0x272d326: mov    rdi,rbx
    0x272d329: lea    rdx,[rsp+0x40]
    0x272d32e: call   1f88220 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, int const&)@plt>
    0x272d333: mov    r14,QWORD PTR [rsp+0x30]
    0x272d338: mov    rdi,r14
    0x272d33b: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272d340: test   eax,eax
    0x272d342: je     272d38a
    0x272d344: xor    ebp,ebp
    0x272d346: mov    rdi,r14
    0x272d349: mov    rsi,rbp
    0x272d34c: call   1e59460 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x272d351: mov    esi,DWORD PTR [rax]
    0x272d353: mov    rdi,r13
    0x272d356: call   1e886b0 <GameCore::Emergency::Instance::GetPlayerScore(GameCore::PlayerTypes) const@plt>
    0x272d35b: mov    ebx,eax
    0x272d35d: mov    rdi,r14
    0x272d360: mov    rsi,rbp
    0x272d363: call   1e59460 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x272d368: movsxd rsi,DWORD PTR [rax]
    0x272d36b: mov    rdi,QWORD PTR [rsp+0x18]
    0x272d370: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x272d375: mov    DWORD PTR [rax],ebx
    0x272d377: add    rbp,0x1
    0x272d37b: mov    rdi,r14
    0x272d37e: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272d383: mov    eax,eax
    0x272d385: cmp    rbp,rax
    0x272d388: jb     272d346
    0x272d38a: mov    rbx,QWORD PTR [rsp+0x8]
    0x272d38f: add    rbx,0x1b8
    0x272d396: mov    rdi,rbx
    0x272d399: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272d39e: mov    DWORD PTR [rsp+0x40],0xffffffff
    0x272d3a6: mov    esi,0x40
    0x272d3ab: mov    r14,rbx
    0x272d3ae: mov    rdi,rbx
    0x272d3b1: lea    rdx,[rsp+0x40]
    0x272d3b6: call   1f88220 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, int const&)@plt>
    0x272d3bb: mov    r13,QWORD PTR [rsp+0x30]
    0x272d3c0: mov    rdi,r13
    0x272d3c3: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272d3c8: test   eax,eax
    0x272d3ca: je     272e460
    0x272d3d0: xor    ebx,ebx
    0x272d3d2: mov    rdi,r13
    0x272d3d5: mov    rsi,rbx
    0x272d3d8: call   1e59460 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x272d3dd: mov    esi,DWORD PTR [rax]
    0x272d3df: mov    rdi,QWORD PTR [rsp+0x10]
    0x272d3e4: call   1e39310 <GameCore::Emergency::Instance::GetPlayerTier(GameCore::PlayerTypes) const@plt>
    0x272d3e9: mov    ebp,eax
    0x272d3eb: mov    rdi,r13
    0x272d3ee: mov    rsi,rbx
    0x272d3f1: call   1e59460 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x272d3f6: movsxd rsi,DWORD PTR [rax]
    0x272d3f9: mov    rdi,r14
    0x272d3fc: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x272d401: mov    DWORD PTR [rax],ebp
    0x272d403: add    rbx,0x1
    0x272d407: mov    rdi,r13
    0x272d40a: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272d40f: mov    eax,eax
    0x272d411: cmp    rbx,rax
    0x272d414: jb     272d3d2
    0x272d416: jmp    272e460
    0x272d41b: nop    DWORD PTR [rax+rax*1+0x0]
    0x272d420: mov    eax,DWORD PTR [r13+0x0]
    0x272d424: mov    DWORD PTR [rbp+0x0],eax
    0x272d427: mov    eax,DWORD PTR [r13+0x4]
    0x272d42b: mov    DWORD PTR [rbp+0x4],eax
    0x272d42e: lea    r14,[rbp+0xa0]
    0x272d435: mov    rdi,r14
    0x272d438: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272d43d: mov    rdi,QWORD PTR [rsp+0x18]
    0x272d442: call   1e22950 <GameCore::Definition::EmergencyAlliance::GetEffects() const@plt>
    0x272d447: mov    rdi,rax
    0x272d44a: call   1ec2bc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::GetCount() const@plt>
    0x272d44f: mov    esi,eax
    0x272d451: mov    rdi,r14
    0x272d454: call   1edb2a0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x272d459: mov    QWORD PTR [rsp+0x30],r15
    0x272d45e: mov    rdi,QWORD PTR [rsp+0x18]
    0x272d463: call   1e22950 <GameCore::Definition::EmergencyAlliance::GetEffects() const@plt>
    0x272d468: mov    rbx,rax
    0x272d46b: mov    rdi,rbx
    0x272d46e: call   1e34980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::begin() const@plt>
    0x272d473: mov    rbp,rax
    0x272d476: mov    rdi,rbx
    0x272d479: call   1e44d20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::end() const@plt>
    0x272d47e: mov    r15,rax
    0x272d481: cmp    rbp,r15
    0x272d484: je     272d4f8
    0x272d486: cs nop WORD PTR [rax+rax*1+0x0]
    0x272d490: mov    rbx,QWORD PTR [rbp+0x0]
    0x272d494: mov    rdi,rbx
    0x272d497: call   1f41600 <GameCore::Definition::EmergencyBuff::GetDescription() const@plt>
    0x272d49c: test   rax,rax
    0x272d49f: je     272d4ef
    0x272d4a1: mov    rdi,rbx
    0x272d4a4: call   1f41600 <GameCore::Definition::EmergencyBuff::GetDescription() const@plt>
    0x272d4a9: lea    rbx,[rsp+0x40]
    0x272d4ae: mov    rdi,rbx
    0x272d4b1: mov    rsi,rax
    0x272d4b4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d4b9: mov    rdi,rbx
    0x272d4bc: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272d4c1: lea    r13,[rsp+0x108]
    0x272d4c9: mov    rdi,r13
    0x272d4cc: mov    rsi,rax
    0x272d4cf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x272d4d4: mov    rdi,r14
    0x272d4d7: mov    rsi,r13
    0x272d4da: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272d4df: mov    rdi,r13
    0x272d4e2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272d4e7: mov    rdi,rbx
    0x272d4ea: call   1e2f960 <Localization::String::~String()@plt>
    0x272d4ef: add    rbp,0x8
    0x272d4f3: cmp    r15,rbp
    0x272d4f6: jne    272d490
    0x272d4f8: mov    r15,QWORD PTR [rsp+0x8]
    0x272d4fd: lea    rdi,[r15+0x20]
    0x272d501: mov    QWORD PTR [rsp+0x20],rdi
    0x272d506: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272d50b: lea    rdi,[r15+0x38]
    0x272d50f: mov    QWORD PTR [rsp+0xf8],rdi
    0x272d517: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272d51c: lea    rdi,[r15+0x50]
    0x272d520: mov    QWORD PTR [rsp+0x38],rdi
    0x272d525: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272d52a: lea    rdi,[r15+0x68]
    0x272d52e: mov    QWORD PTR [rsp+0xf0],rdi
    0x272d536: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272d53b: sub    r15,0xffffffffffffff80
    0x272d53f: mov    rdi,r15
    0x272d542: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272d547: mov    rdi,QWORD PTR [rsp+0x18]
    0x272d54c: call   1e33980 <GameCore::Definition::EmergencyAlliance::GetRewards() const@plt>
    0x272d551: mov    rbp,rax
    0x272d554: mov    rdi,rbp
    0x272d557: call   1e30c30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::begin() const@plt>
    0x272d55c: mov    rbx,rax
    0x272d55f: mov    rdi,rbp
    0x272d562: call   1f40220 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::end() const@plt>
    0x272d567: mov    r14,rax
    0x272d56a: cmp    rbx,r14
    0x272d56d: je     272d793
    0x272d573: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x272d580: mov    r13,QWORD PTR [rbx]
    0x272d583: mov    rdi,r13
    0x272d586: call   1e9d330 <GameCore::Definition::EmergencyReward::GetDescription() const@plt>
    0x272d58b: test   rax,rax
    0x272d58e: je     272d786
    0x272d594: mov    rdi,r13
    0x272d597: call   1f0a730 <GameCore::Definition::EmergencyReward::IsOnSuccess() const@plt>
    0x272d59c: test   al,al
    0x272d59e: je     272d736
    0x272d5a4: mov    rdi,r13
    0x272d5a7: call   1edc330 <GameCore::Definition::EmergencyReward::IsFirstPlace() const@plt>
    0x272d5ac: test   al,al
    0x272d5ae: je     272d602
    0x272d5b0: mov    rdi,r13
    0x272d5b3: call   1e9d330 <GameCore::Definition::EmergencyReward::GetDescription() const@plt>
    0x272d5b8: lea    rbp,[rsp+0x40]
    0x272d5bd: mov    rdi,rbp
    0x272d5c0: mov    rsi,rax
    0x272d5c3: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d5c8: mov    rdi,rbp
    0x272d5cb: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272d5d0: lea    rbp,[rsp+0x108]
    0x272d5d8: mov    rdi,rbp
    0x272d5db: mov    rsi,rax
    0x272d5de: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x272d5e3: mov    rdi,QWORD PTR [rsp+0x20]
    0x272d5e8: mov    rsi,rbp
    0x272d5eb: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272d5f0: mov    rdi,rbp
    0x272d5f3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272d5f8: lea    rdi,[rsp+0x40]
    0x272d5fd: call   1e2f960 <Localization::String::~String()@plt>
    0x272d602: mov    rdi,r13
    0x272d605: call   1f916e0 <GameCore::Definition::EmergencyReward::IsBottomTier() const@plt>
    0x272d60a: test   al,al
    0x272d60c: je     272d660
    0x272d60e: mov    rdi,r13
    0x272d611: call   1e9d330 <GameCore::Definition::EmergencyReward::GetDescription() const@plt>
    0x272d616: lea    rbp,[rsp+0x40]
    0x272d61b: mov    rdi,rbp
    0x272d61e: mov    rsi,rax
    0x272d621: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d626: mov    rdi,rbp
    0x272d629: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272d62e: lea    rbp,[rsp+0x108]
    0x272d636: mov    rdi,rbp
    0x272d639: mov    rsi,rax
    0x272d63c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x272d641: mov    rdi,QWORD PTR [rsp+0x38]
    0x272d646: mov    rsi,rbp
    0x272d649: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272d64e: mov    rdi,rbp
    0x272d651: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272d656: lea    rdi,[rsp+0x40]
    0x272d65b: call   1e2f960 <Localization::String::~String()@plt>
    0x272d660: mov    rdi,r13
    0x272d663: call   1ed1a10 <GameCore::Definition::EmergencyReward::IsTopTier() const@plt>
    0x272d668: test   al,al
    0x272d66a: je     272d6c1
    0x272d66c: mov    rdi,r13
    0x272d66f: call   1e9d330 <GameCore::Definition::EmergencyReward::GetDescription() const@plt>
    0x272d674: lea    rbp,[rsp+0x40]
    0x272d679: mov    rdi,rbp
    0x272d67c: mov    rsi,rax
    0x272d67f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d684: mov    rdi,rbp
    0x272d687: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272d68c: lea    rbp,[rsp+0x108]
    0x272d694: mov    rdi,rbp
    0x272d697: mov    rsi,rax
    0x272d69a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x272d69f: mov    rdi,QWORD PTR [rsp+0xf8]
    0x272d6a7: mov    rsi,rbp
    0x272d6aa: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272d6af: mov    rdi,rbp
    0x272d6b2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272d6b7: lea    rdi,[rsp+0x40]
    0x272d6bc: call   1e2f960 <Localization::String::~String()@plt>
    0x272d6c1: mov    rdi,r13
    0x272d6c4: call   1f916e0 <GameCore::Definition::EmergencyReward::IsBottomTier() const@plt>
    0x272d6c9: test   al,al
    0x272d6cb: jne    272d786
    0x272d6d1: mov    rdi,r13
    0x272d6d4: call   1ed1a10 <GameCore::Definition::EmergencyReward::IsTopTier() const@plt>
    0x272d6d9: test   al,al
    0x272d6db: jne    272d786
    0x272d6e1: mov    rdi,r13
    0x272d6e4: call   1edc330 <GameCore::Definition::EmergencyReward::IsFirstPlace() const@plt>
    0x272d6e9: test   al,al
    0x272d6eb: jne    272d786
    0x272d6f1: mov    rdi,r13
    0x272d6f4: call   1e9d330 <GameCore::Definition::EmergencyReward::GetDescription() const@plt>
    0x272d6f9: lea    rbp,[rsp+0x40]
    0x272d6fe: mov    rdi,rbp
    0x272d701: mov    rsi,rax
    0x272d704: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d709: mov    rdi,rbp
    0x272d70c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272d711: lea    rbp,[rsp+0x108]
    0x272d719: mov    rdi,rbp
    0x272d71c: mov    rsi,rax
    0x272d71f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x272d724: mov    rdi,QWORD PTR [rsp+0xf0]
    0x272d72c: mov    rsi,rbp
    0x272d72f: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272d734: jmp    272d774
    0x272d736: mov    rdi,r13
    0x272d739: call   1e9d330 <GameCore::Definition::EmergencyReward::GetDescription() const@plt>
    0x272d73e: lea    rbp,[rsp+0x40]
    0x272d743: mov    rdi,rbp
    0x272d746: mov    rsi,rax
    0x272d749: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d74e: mov    rdi,rbp
    0x272d751: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272d756: lea    rbp,[rsp+0x108]
    0x272d75e: mov    rdi,rbp
    0x272d761: mov    rsi,rax
    0x272d764: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x272d769: mov    rdi,r15
    0x272d76c: mov    rsi,rbp
    0x272d76f: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272d774: mov    rdi,rbp
    0x272d777: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272d77c: lea    rdi,[rsp+0x40]
    0x272d781: call   1e2f960 <Localization::String::~String()@plt>
    0x272d786: add    rbx,0x8
    0x272d78a: cmp    r14,rbx
    0x272d78d: jne    272d580
    0x272d793: mov    rax,QWORD PTR [rsp+0x8]
    0x272d798: lea    r14,[rax+0x108]
    0x272d79f: mov    rdi,r14
    0x272d7a2: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272d7a7: test   r12,r12
    0x272d7aa: je     272d848
    0x272d7b0: mov    rdi,r12
    0x272d7b3: call   1e9f720 <GameCore::Definition::EmergencyAlliance_XP2::GetScoreSources() const@plt>
    0x272d7b8: mov    rbx,rax
    0x272d7bb: mov    rdi,rbx
    0x272d7be: call   1f0ebe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::begin() const@plt>
    0x272d7c3: mov    rbp,rax
    0x272d7c6: mov    rdi,rbx
    0x272d7c9: call   1eb4950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::end() const@plt>
    0x272d7ce: mov    r15,rax
    0x272d7d1: cmp    rbp,r15
    0x272d7d4: je     272d848
    0x272d7d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x272d7e0: mov    rbx,QWORD PTR [rbp+0x0]
    0x272d7e4: mov    rdi,rbx
    0x272d7e7: call   1ebad00 <GameCore::Definition::EmergencyScoreSource::GetDescription() const@plt>
    0x272d7ec: test   rax,rax
    0x272d7ef: je     272d83f
    0x272d7f1: mov    rdi,rbx
    0x272d7f4: call   1ebad00 <GameCore::Definition::EmergencyScoreSource::GetDescription() const@plt>
    0x272d7f9: lea    r12,[rsp+0x40]
    0x272d7fe: mov    rdi,r12
    0x272d801: mov    rsi,rax
    0x272d804: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d809: mov    rdi,r12
    0x272d80c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272d811: lea    rbx,[rsp+0x108]
    0x272d819: mov    rdi,rbx
    0x272d81c: mov    rsi,rax
    0x272d81f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x272d824: mov    rdi,r14
    0x272d827: mov    rsi,rbx
    0x272d82a: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272d82f: mov    rdi,rbx
    0x272d832: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272d837: mov    rdi,r12
    0x272d83a: call   1e2f960 <Localization::String::~String()@plt>
    0x272d83f: add    rbp,0x8
    0x272d843: cmp    r15,rbp
    0x272d846: jne    272d7e0
    0x272d848: mov    rdi,QWORD PTR [rsp+0x18]
    0x272d84d: call   1e8ff50 <GameCore::Definition::EmergencyAlliance::GetName() const@plt>
    0x272d852: mov    r15,QWORD PTR [rsp+0x30]
    0x272d857: lea    r13,[rsp+0x108]
    0x272d85f: mov    rcx,QWORD PTR [rsp+0x8]
    0x272d864: lea    rdi,[rcx+0xc0]
    0x272d86b: mov    rsi,rax
    0x272d86e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x272d873: mov    rbx,QWORD PTR [rsp+0x18]
    0x272d878: mov    rdi,rbx
    0x272d87b: call   1ed1b40 <GameCore::Definition::EmergencyAlliance::GetEmergencyTextBlock() const@plt>
    0x272d880: mov    rdi,rax
    0x272d883: call   1e3d5a0 <GameCore::Definition::EmergencyText::GetDescription() const@plt>
    0x272d888: lea    rdi,[rsp+0x40]
    0x272d88d: mov    rsi,rax
    0x272d890: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d895: mov    rdi,rbx
    0x272d898: call   1ed1b40 <GameCore::Definition::EmergencyAlliance::GetEmergencyTextBlock() const@plt>
    0x272d89d: mov    rdi,rax
    0x272d8a0: call   1e8e1d0 <GameCore::Definition::EmergencyText::GetDescriptionShorter() const@plt>
    0x272d8a5: mov    rdi,r13
    0x272d8a8: mov    rsi,rax
    0x272d8ab: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d8b0: mov    rdi,rbx
    0x272d8b3: call   1e5af80 <GameCore::Definition::EmergencyAlliance::GetGoalTextBlock() const@plt>
    0x272d8b8: mov    rdi,rax
    0x272d8bb: call   1f5cb90 <GameCore::Definition::EmergencyGoalText::GetGoalDescription() const@plt>
    0x272d8c0: lea    r14,[rsp+0x388]
    0x272d8c8: mov    rdi,r14
    0x272d8cb: mov    rsi,rax
    0x272d8ce: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d8d3: mov    rdi,rbx
    0x272d8d6: call   1e5af80 <GameCore::Definition::EmergencyAlliance::GetGoalTextBlock() const@plt>
    0x272d8db: mov    rdi,rax
    0x272d8de: call   1e47610 <GameCore::Definition::EmergencyGoalText::GetTentativeGoalDescription() const@plt>
    0x272d8e3: lea    r12,[rsp+0x208]
    0x272d8eb: mov    rdi,r12
    0x272d8ee: mov    rsi,rax
    0x272d8f1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d8f6: mov    rbx,QWORD PTR [rsp+0x18]
    0x272d8fb: mov    rdi,rbx
    0x272d8fe: call   1e5af80 <GameCore::Definition::EmergencyAlliance::GetGoalTextBlock() const@plt>
    0x272d903: mov    rdi,rax
    0x272d906: call   1f38c30 <GameCore::Definition::EmergencyGoalText::GetShortGoalDescription() const@plt>
    0x272d90b: lea    rdi,[rsp+0x308]
    0x272d913: mov    rsi,rax
    0x272d916: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d91b: mov    rdi,rbx
    0x272d91e: call   1e5af80 <GameCore::Definition::EmergencyAlliance::GetGoalTextBlock() const@plt>
    0x272d923: mov    rdi,rax
    0x272d926: call   1f1ec40 <GameCore::Definition::EmergencyGoalText::GetShortTargetGoalDescription() const@plt>
    0x272d92b: lea    rdi,[rsp+0x288]
    0x272d933: mov    rsi,rax
    0x272d936: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272d93b: mov    rax,QWORD PTR [rsp+0x10]
    0x272d940: cmp    DWORD PTR [rax],0xffffffff
    0x272d943: lea    rbp,[rip+0x7da897]        # 2f081e1 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x31>
    0x272d94a: je     272d9f5
    0x272d950: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x272d955: mov    rcx,QWORD PTR [rsp+0x10]
    0x272d95a: mov    esi,DWORD PTR [rcx]
    0x272d95c: mov    rdi,rax
    0x272d95f: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x272d964: mov    rdi,rax
    0x272d967: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x272d96c: mov    rbx,rax
    0x272d96f: lea    rdi,[rsp+0x40]
    0x272d974: mov    rsi,rbx
    0x272d977: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272d97c: lea    rdi,[rsp+0x40]
    0x272d981: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272d986: lea    rdi,[rsp+0x40]
    0x272d98b: mov    esi,eax
    0x272d98d: mov    rdx,rbp
    0x272d990: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272d995: mov    rdi,r13
    0x272d998: mov    rsi,rbx
    0x272d99b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272d9a0: mov    rdi,r13
    0x272d9a3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272d9a8: mov    rdi,r13
    0x272d9ab: mov    esi,eax
    0x272d9ad: mov    rdx,rbp
    0x272d9b0: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272d9b5: mov    rdi,r14
    0x272d9b8: mov    rsi,rbx
    0x272d9bb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272d9c0: mov    rdi,r14
    0x272d9c3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272d9c8: mov    rdi,r14
    0x272d9cb: mov    esi,eax
    0x272d9cd: mov    rdx,rbp
    0x272d9d0: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272d9d5: mov    rdi,r12
    0x272d9d8: mov    rsi,rbx
    0x272d9db: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272d9e0: mov    rdi,r12
    0x272d9e3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272d9e8: mov    rdi,r12
    0x272d9eb: mov    esi,eax
    0x272d9ed: mov    rdx,rbp
    0x272d9f0: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272d9f5: xor    edx,edx
    0x272d9f7: lea    rbp,[rsp+0x188]
    0x272d9ff: mov    rdi,rbp
    0x272da02: mov    rsi,QWORD PTR [rsp+0x10]
    0x272da07: call   1f4e320 <GameCore::Emergency::Instance::GetStringData(unsigned int) const@plt>
    0x272da0c: mov    rdi,rbp
    0x272da0f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272da14: lea    rbx,[rsp+0x40]
    0x272da19: mov    rdi,rbx
    0x272da1c: mov    rsi,rax
    0x272da1f: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272da24: mov    rdi,rbx
    0x272da27: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272da2c: mov    rdi,rbx
    0x272da2f: mov    esi,eax
    0x272da31: lea    rdx,[rip+0x7da7b4]        # 2f081ec <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3c>
    0x272da38: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272da3d: mov    rdi,rbp
    0x272da40: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272da45: mov    rdi,r13
    0x272da48: mov    rsi,rax
    0x272da4b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272da50: mov    rdi,r13
    0x272da53: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272da58: mov    rdi,r13
    0x272da5b: mov    esi,eax
    0x272da5d: lea    rdx,[rip+0x7da788]        # 2f081ec <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3c>
    0x272da64: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272da69: mov    rdi,rbp
    0x272da6c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272da71: mov    rdi,r14
    0x272da74: mov    rsi,rax
    0x272da77: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272da7c: mov    rdi,r14
    0x272da7f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272da84: mov    rdi,r14
    0x272da87: mov    esi,eax
    0x272da89: lea    rdx,[rip+0x7da75c]        # 2f081ec <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3c>
    0x272da90: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272da95: mov    rdi,rbp
    0x272da98: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272da9d: mov    rdi,r12
    0x272daa0: mov    rsi,rax
    0x272daa3: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272daa8: mov    rdi,r12
    0x272daab: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272dab0: mov    rdi,r12
    0x272dab3: mov    esi,eax
    0x272dab5: lea    rdx,[rip+0x7da730]        # 2f081ec <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3c>
    0x272dabc: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272dac1: mov    rdi,rbp
    0x272dac4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272dac9: mov    rcx,QWORD PTR [rsp+0x8]
    0x272dace: lea    rdi,[rcx+0x100]
    0x272dad5: mov    QWORD PTR [rsp+0x20],rdi
    0x272dada: mov    rsi,rax
    0x272dadd: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x272dae2: mov    rdi,rbp
    0x272dae5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272daea: mov    edx,0x1
    0x272daef: mov    rdi,rbp
    0x272daf2: mov    rsi,QWORD PTR [rsp+0x10]
    0x272daf7: call   1f4e320 <GameCore::Emergency::Instance::GetStringData(unsigned int) const@plt>
    0x272dafc: mov    rdi,rbp
    0x272daff: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272db04: mov    rdi,rbx
    0x272db07: mov    rsi,rax
    0x272db0a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272db0f: mov    rdi,rbx
    0x272db12: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272db17: mov    rdi,rbx
    0x272db1a: mov    esi,eax
    0x272db1c: lea    rdx,[rip+0x7da6d5]        # 2f081f8 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x48>
    0x272db23: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272db28: mov    rdi,rbp
    0x272db2b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272db30: mov    rdi,r13
    0x272db33: mov    rsi,rax
    0x272db36: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272db3b: mov    rdi,r13
    0x272db3e: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272db43: mov    rdi,r13
    0x272db46: mov    esi,eax
    0x272db48: lea    rdx,[rip+0x7da6a9]        # 2f081f8 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x48>
    0x272db4f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272db54: mov    rdi,rbp
    0x272db57: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272db5c: mov    rdi,r14
    0x272db5f: mov    rsi,rax
    0x272db62: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272db67: mov    rdi,r14
    0x272db6a: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272db6f: mov    rdi,r14
    0x272db72: mov    esi,eax
    0x272db74: lea    rdx,[rip+0x7da67d]        # 2f081f8 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x48>
    0x272db7b: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272db80: mov    rdi,rbp
    0x272db83: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272db88: mov    rdi,r12
    0x272db8b: mov    rsi,rax
    0x272db8e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272db93: mov    rdi,r12
    0x272db96: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272db9b: mov    rdi,r12
    0x272db9e: mov    esi,eax
    0x272dba0: lea    rdx,[rip+0x7da651]        # 2f081f8 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x48>
    0x272dba7: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272dbac: mov    rdi,rbp
    0x272dbaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272dbb4: mov    edx,0x2
    0x272dbb9: mov    rdi,rbp
    0x272dbbc: mov    rsi,QWORD PTR [rsp+0x10]
    0x272dbc1: call   1f4e320 <GameCore::Emergency::Instance::GetStringData(unsigned int) const@plt>
    0x272dbc6: mov    rdi,rbp
    0x272dbc9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272dbce: mov    rdi,rbx
    0x272dbd1: mov    rsi,rax
    0x272dbd4: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272dbd9: mov    rdi,rbx
    0x272dbdc: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272dbe1: mov    rdi,rbx
    0x272dbe4: mov    esi,eax
    0x272dbe6: lea    rdx,[rip+0x7da617]        # 2f08204 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x54>
    0x272dbed: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272dbf2: mov    rdi,rbp
    0x272dbf5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272dbfa: mov    rdi,r13
    0x272dbfd: mov    rsi,rax
    0x272dc00: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272dc05: mov    rdi,r13
    0x272dc08: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272dc0d: mov    rdi,r13
    0x272dc10: mov    esi,eax
    0x272dc12: lea    rdx,[rip+0x7da5eb]        # 2f08204 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x54>
    0x272dc19: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272dc1e: mov    rdi,rbp
    0x272dc21: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272dc26: mov    rdi,r14
    0x272dc29: mov    rsi,rax
    0x272dc2c: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272dc31: mov    rdi,r14
    0x272dc34: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272dc39: mov    rdi,r14
    0x272dc3c: mov    esi,eax
    0x272dc3e: lea    rdx,[rip+0x7da5bf]        # 2f08204 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x54>
    0x272dc45: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272dc4a: mov    rdi,rbp
    0x272dc4d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272dc52: mov    rdi,r12
    0x272dc55: mov    rsi,rax
    0x272dc58: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272dc5d: mov    rdi,r12
    0x272dc60: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272dc65: mov    rdi,r12
    0x272dc68: mov    esi,eax
    0x272dc6a: lea    rdx,[rip+0x7da593]        # 2f08204 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x54>
    0x272dc71: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272dc76: mov    rdi,rbp
    0x272dc79: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272dc7e: xor    esi,esi
    0x272dc80: mov    rdi,QWORD PTR [rsp+0x10]
    0x272dc85: call   1ec6dd0 <GameCore::Emergency::Instance::GetData(GameCore::Emergency::Instance::DataTypes) const@plt>
    0x272dc8a: mov    rbx,rax
    0x272dc8d: mov    r12,QWORD PTR [rsp+0x28]
    0x272dc92: lea    rbp,[rip+0x6d3ef5]        # 2e01b8e <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x35e>
    0x272dc99: mov    rdi,QWORD PTR [rsp+0x10]
    0x272dc9e: call   1f9b560 <GameCore::Emergency::Instance::GetDataEnd() const@plt>
    0x272dca3: cmp    rbx,rax
    0x272dca6: je     272dfe8
    0x272dcac: xor    esi,esi
    0x272dcae: mov    rdi,QWORD PTR [rsp+0x10]
    0x272dcb3: call   1ec6dd0 <GameCore::Emergency::Instance::GetData(GameCore::Emergency::Instance::DataTypes) const@plt>
    0x272dcb8: mov    edi,DWORD PTR [rax]
    0x272dcba: call   1f7df10 <GameCore::City::CManager::GetCityAt(unsigned int)@plt>
    0x272dcbf: mov    rbx,rax
    0x272dcc2: test   rbx,rbx
    0x272dcc5: je     272dfe8
    0x272dccb: mov    rax,QWORD PTR [rbx]
    0x272dcce: mov    rdi,rbx
    0x272dcd1: call   QWORD PTR [rax+0x30]
    0x272dcd4: lea    rdi,[rsp+0x40]
    0x272dcd9: mov    rsi,rax
    0x272dcdc: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272dce1: lea    rdi,[rsp+0x40]
    0x272dce6: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272dceb: lea    rdi,[rsp+0x40]
    0x272dcf0: mov    esi,eax
    0x272dcf2: lea    rdx,[rip+0x7da4f6]        # 2f081ef <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3f>
    0x272dcf9: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272dcfe: mov    rax,QWORD PTR [rbx]
    0x272dd01: mov    rdi,rbx
    0x272dd04: call   QWORD PTR [rax+0x30]
    0x272dd07: mov    rdi,r13
    0x272dd0a: mov    rsi,rax
    0x272dd0d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272dd12: mov    rdi,r13
    0x272dd15: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272dd1a: mov    rdi,r13
    0x272dd1d: mov    esi,eax
    0x272dd1f: lea    rdx,[rip+0x7da4c9]        # 2f081ef <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3f>
    0x272dd26: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272dd2b: mov    rax,QWORD PTR [rbx]
    0x272dd2e: mov    rdi,rbx
    0x272dd31: call   QWORD PTR [rax+0x30]
    0x272dd34: mov    rdi,r14
    0x272dd37: mov    rsi,rax
    0x272dd3a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272dd3f: mov    rdi,r14
    0x272dd42: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272dd47: mov    rdi,r14
    0x272dd4a: mov    esi,eax
    0x272dd4c: lea    rdx,[rip+0x7da49c]        # 2f081ef <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3f>
    0x272dd53: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272dd58: mov    rax,QWORD PTR [rbx]
    0x272dd5b: mov    rdi,rbx
    0x272dd5e: call   QWORD PTR [rax+0x30]
    0x272dd61: lea    rdi,[rsp+0x208]
    0x272dd69: mov    rsi,rax
    0x272dd6c: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272dd71: lea    rdi,[rsp+0x208]
    0x272dd79: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272dd7e: lea    rdi,[rsp+0x208]
    0x272dd86: mov    esi,eax
    0x272dd88: lea    rdx,[rip+0x7da460]        # 2f081ef <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3f>
    0x272dd8f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272dd94: mov    rax,QWORD PTR [rbx]
    0x272dd97: mov    rdi,rbx
    0x272dd9a: call   QWORD PTR [rax+0x30]
    0x272dd9d: lea    rdi,[rsp+0x308]
    0x272dda5: mov    rsi,rax
    0x272dda8: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272ddad: lea    rdi,[rsp+0x308]
    0x272ddb5: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272ddba: lea    rdi,[rsp+0x308]
    0x272ddc2: mov    esi,eax
    0x272ddc4: lea    rdx,[rip+0x7da424]        # 2f081ef <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3f>
    0x272ddcb: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272ddd0: mov    rax,QWORD PTR [rbx]
    0x272ddd3: mov    rdi,rbx
    0x272ddd6: call   QWORD PTR [rax+0x30]
    0x272ddd9: lea    rdi,[rsp+0x288]
    0x272dde1: mov    rsi,rax
    0x272dde4: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272dde9: lea    rdi,[rsp+0x288]
    0x272ddf1: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272ddf6: lea    rdi,[rsp+0x288]
    0x272ddfe: mov    esi,eax
    0x272de00: lea    rdx,[rip+0x7da3e8]        # 2f081ef <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3f>
    0x272de07: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272de0c: mov    rax,QWORD PTR [rbx]
    0x272de0f: mov    rdi,rbx
    0x272de12: call   QWORD PTR [rax+0x30]
    0x272de15: mov    rdi,QWORD PTR [rsp+0x20]
    0x272de1a: mov    rsi,rax
    0x272de1d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x272de22: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x272de27: mov    rcx,QWORD PTR [rsp+0x10]
    0x272de2c: mov    esi,DWORD PTR [rcx]
    0x272de2e: mov    rdi,rax
    0x272de31: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x272de36: mov    rdi,rax
    0x272de39: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x272de3e: mov    rdi,rax
    0x272de41: call   1f71e60 <GameCore::Player::Religion::GetReligionCreated() const@plt>
    0x272de46: test   rax,rax
    0x272de49: je     272dfe8
    0x272de4f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x272de54: mov    rcx,QWORD PTR [rsp+0x10]
    0x272de59: mov    esi,DWORD PTR [rcx]
    0x272de5b: mov    rdi,rax
    0x272de5e: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x272de63: mov    rdi,rax
    0x272de66: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x272de6b: mov    rdi,rax
    0x272de6e: call   1f71e60 <GameCore::Player::Religion::GetReligionCreated() const@plt>
    0x272de73: lea    rdi,[rsp+0x188]
    0x272de7b: mov    rsi,rax
    0x272de7e: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x272de83: lea    rdi,[rsp+0x188]
    0x272de8b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272de90: lea    rbx,[rsp+0x40]
    0x272de95: mov    rdi,rbx
    0x272de98: mov    rsi,rax
    0x272de9b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272dea0: mov    rdi,rbx
    0x272dea3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272dea8: mov    rdi,rbx
    0x272deab: mov    esi,eax
    0x272dead: lea    rdx,[rip+0x7da35e]        # 2f08212 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x62>
    0x272deb4: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272deb9: lea    rdi,[rsp+0x188]
    0x272dec1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272dec6: mov    rdi,r13
    0x272dec9: mov    rsi,rax
    0x272decc: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272ded1: mov    rdi,r13
    0x272ded4: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272ded9: mov    rdi,r13
    0x272dedc: mov    esi,eax
    0x272dede: lea    rdx,[rip+0x7da32d]        # 2f08212 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x62>
    0x272dee5: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272deea: lea    rdi,[rsp+0x188]
    0x272def2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272def7: mov    rdi,r14
    0x272defa: mov    rsi,rax
    0x272defd: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272df02: mov    rdi,r14
    0x272df05: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272df0a: mov    rdi,r14
    0x272df0d: mov    esi,eax
    0x272df0f: lea    rdx,[rip+0x7da2fc]        # 2f08212 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x62>
    0x272df16: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272df1b: lea    rdi,[rsp+0x188]
    0x272df23: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272df28: lea    rdi,[rsp+0x208]
    0x272df30: mov    rsi,rax
    0x272df33: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272df38: lea    rdi,[rsp+0x208]
    0x272df40: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272df45: lea    rdi,[rsp+0x208]
    0x272df4d: mov    esi,eax
    0x272df4f: lea    rdx,[rip+0x7da2bc]        # 2f08212 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x62>
    0x272df56: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272df5b: lea    rdi,[rsp+0x188]
    0x272df63: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272df68: lea    rdi,[rsp+0x308]
    0x272df70: mov    rsi,rax
    0x272df73: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272df78: lea    rdi,[rsp+0x308]
    0x272df80: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272df85: lea    rdi,[rsp+0x308]
    0x272df8d: mov    esi,eax
    0x272df8f: lea    rdx,[rip+0x7da27c]        # 2f08212 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x62>
    0x272df96: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272df9b: lea    rdi,[rsp+0x188]
    0x272dfa3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272dfa8: lea    rdi,[rsp+0x288]
    0x272dfb0: mov    rsi,rax
    0x272dfb3: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x272dfb8: lea    rdi,[rsp+0x288]
    0x272dfc0: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272dfc5: lea    rdi,[rsp+0x288]
    0x272dfcd: mov    esi,eax
    0x272dfcf: lea    rdx,[rip+0x7da23c]        # 2f08212 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x62>
    0x272dfd6: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272dfdb: lea    rdi,[rsp+0x188]
    0x272dfe3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272dfe8: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x272dfed: mov    rbx,rax
    0x272dff0: mov    rdi,QWORD PTR [rsp+0x18]
    0x272dff5: call   1eae4e0 <GameCore::Definition::EmergencyAlliance::GetDuration() const@plt>
    0x272dffa: mov    edx,0xafc894aa
    0x272dfff: mov    rdi,rbx
    0x272e002: mov    esi,eax
    0x272e004: call   1ee6750 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int, GameCore::GameSpeed_ScalingTypes)@plt>
    0x272e009: mov    ebx,eax
    0x272e00b: lea    rdi,[rsp+0x40]
    0x272e010: mov    esi,ebx
    0x272e012: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x272e017: lea    rdi,[rsp+0x40]
    0x272e01c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272e021: lea    rdi,[rsp+0x40]
    0x272e026: mov    esi,eax
    0x272e028: mov    rdx,rbp
    0x272e02b: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272e030: mov    rdi,r13
    0x272e033: mov    esi,ebx
    0x272e035: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x272e03a: mov    rdi,r13
    0x272e03d: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272e042: mov    rdi,r13
    0x272e045: mov    esi,eax
    0x272e047: mov    rdx,rbp
    0x272e04a: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272e04f: mov    rdi,r14
    0x272e052: mov    esi,ebx
    0x272e054: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x272e059: mov    rdi,r14
    0x272e05c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272e061: mov    rdi,r14
    0x272e064: mov    esi,eax
    0x272e066: mov    rdx,rbp
    0x272e069: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272e06e: lea    rdi,[rsp+0x208]
    0x272e076: mov    esi,ebx
    0x272e078: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x272e07d: lea    rdi,[rsp+0x208]
    0x272e085: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272e08a: lea    rdi,[rsp+0x208]
    0x272e092: mov    esi,eax
    0x272e094: mov    rdx,rbp
    0x272e097: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272e09c: mov    ebp,ebx
    0x272e09e: shr    ebp,0x1f
    0x272e0a1: add    ebp,ebx
    0x272e0a3: sar    ebp,1
    0x272e0a5: add    ebp,0x1
    0x272e0a8: lea    rbx,[rsp+0x40]
    0x272e0ad: mov    rdi,rbx
    0x272e0b0: mov    esi,ebp
    0x272e0b2: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x272e0b7: mov    rdi,rbx
    0x272e0ba: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272e0bf: mov    rdi,rbx
    0x272e0c2: mov    esi,eax
    0x272e0c4: lea    rdx,[rip+0x7da153]        # 2f0821e <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x6e>
    0x272e0cb: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272e0d0: lea    rdi,[rsp+0x108]
    0x272e0d8: mov    esi,ebp
    0x272e0da: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x272e0df: lea    rdi,[rsp+0x108]
    0x272e0e7: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272e0ec: lea    rdi,[rsp+0x108]
    0x272e0f4: mov    esi,eax
    0x272e0f6: lea    rdx,[rip+0x7da121]        # 2f0821e <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x6e>
    0x272e0fd: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272e102: mov    rdi,r14
    0x272e105: mov    esi,ebp
    0x272e107: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x272e10c: mov    rdi,r14
    0x272e10f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272e114: mov    rdi,r14
    0x272e117: mov    esi,eax
    0x272e119: lea    rdx,[rip+0x7da0fe]        # 2f0821e <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x6e>
    0x272e120: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272e125: lea    rdi,[rsp+0x208]
    0x272e12d: mov    esi,ebp
    0x272e12f: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x272e134: lea    rdi,[rsp+0x208]
    0x272e13c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x272e141: lea    rdi,[rsp+0x208]
    0x272e149: mov    esi,eax
    0x272e14b: lea    rdx,[rip+0x7da0cc]        # 2f0821e <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x6e>
    0x272e152: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x272e157: mov    rdi,rbx
    0x272e15a: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272e15f: lea    r13,[rsp+0x108]
    0x272e167: mov    rcx,QWORD PTR [rsp+0x8]
    0x272e16c: lea    rdi,[rcx+0xd8]
    0x272e173: mov    rsi,rax
    0x272e176: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x272e17b: mov    rdi,r13
    0x272e17e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272e183: mov    rcx,QWORD PTR [rsp+0x8]
    0x272e188: lea    rdi,[rcx+0xe0]
    0x272e18f: mov    rsi,rax
    0x272e192: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x272e197: mov    rdi,r14
    0x272e19a: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272e19f: mov    rcx,QWORD PTR [rsp+0x8]
    0x272e1a4: lea    rdi,[rcx+0xe8]
    0x272e1ab: mov    rsi,rax
    0x272e1ae: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x272e1b3: lea    rdi,[rsp+0x208]
    0x272e1bb: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272e1c0: mov    rcx,QWORD PTR [rsp+0x8]
    0x272e1c5: lea    rdi,[rcx+0xd0]
    0x272e1cc: mov    rsi,rax
    0x272e1cf: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x272e1d4: lea    rdi,[rsp+0x308]
    0x272e1dc: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272e1e1: mov    rcx,QWORD PTR [rsp+0x8]
    0x272e1e6: lea    rdi,[rcx+0xf0]
    0x272e1ed: mov    rsi,rax
    0x272e1f0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x272e1f5: lea    rdi,[rsp+0x288]
    0x272e1fd: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272e202: mov    rcx,QWORD PTR [rsp+0x8]
    0x272e207: lea    rdi,[rcx+0xf8]
    0x272e20e: mov    rsi,rax
    0x272e211: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x272e216: mov    rdi,QWORD PTR [rsp+0x18]
    0x272e21b: call   1ed1b40 <GameCore::Definition::EmergencyAlliance::GetEmergencyTextBlock() const@plt>
    0x272e220: mov    rdi,rax
    0x272e223: call   1e659b0 <GameCore::Definition::EmergencyText::GetFlavor() const@plt>
    0x272e228: lea    rbx,[rsp+0x188]
    0x272e230: mov    rdi,rbx
    0x272e233: mov    rsi,rax
    0x272e236: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272e23b: mov    rdi,rbx
    0x272e23e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272e243: lea    rbx,[rsp+0x40]
    0x272e248: mov    rcx,QWORD PTR [rsp+0x8]
    0x272e24d: lea    rdi,[rcx+0xc8]
    0x272e254: mov    rsi,rax
    0x272e257: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x272e25c: lea    rbp,[rsp+0x188]
    0x272e264: mov    rdi,rbp
    0x272e267: call   1e2f960 <Localization::String::~String()@plt>
    0x272e26c: mov    rdi,QWORD PTR [rsp+0x18]
    0x272e271: call   1ed1b40 <GameCore::Definition::EmergencyAlliance::GetEmergencyTextBlock() const@plt>
    0x272e276: mov    rdi,rax
    0x272e279: call   1e7eff0 <GameCore::Definition::EmergencyText::GetExtraEffects() const@plt>
    0x272e27e: mov    rdi,rbp
    0x272e281: mov    rsi,rax
    0x272e284: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272e289: mov    rdi,rbp
    0x272e28c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272e291: mov    rcx,QWORD PTR [rsp+0x8]
    0x272e296: lea    rdi,[rcx+0xb8]
    0x272e29d: mov    rsi,rax
    0x272e2a0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x272e2a5: lea    rbp,[rsp+0x188]
    0x272e2ad: mov    rdi,rbp
    0x272e2b0: call   1e2f960 <Localization::String::~String()@plt>
    0x272e2b5: mov    rdi,QWORD PTR [rsp+0x18]
    0x272e2ba: call   1ed1b40 <GameCore::Definition::EmergencyAlliance::GetEmergencyTextBlock() const@plt>
    0x272e2bf: mov    rdi,rax
    0x272e2c2: call   1f5b7f0 <GameCore::Definition::EmergencyText::GetExtraRewards() const@plt>
    0x272e2c7: mov    rdi,rbp
    0x272e2ca: mov    rsi,rax
    0x272e2cd: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x272e2d2: mov    rdi,rbp
    0x272e2d5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x272e2da: mov    rbp,QWORD PTR [rsp+0x8]
    0x272e2df: lea    rdi,[rbp+0x98]
    0x272e2e6: mov    rsi,rax
    0x272e2e9: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x272e2ee: lea    rdi,[rsp+0x188]
    0x272e2f6: call   1e2f960 <Localization::String::~String()@plt>
    0x272e2fb: lea    rdi,[rsp+0x288]
    0x272e303: call   1e2f960 <Localization::String::~String()@plt>
    0x272e308: lea    rdi,[rsp+0x308]
    0x272e310: call   1e2f960 <Localization::String::~String()@plt>
    0x272e315: lea    rdi,[rsp+0x208]
    0x272e31d: call   1e2f960 <Localization::String::~String()@plt>
    0x272e322: mov    rdi,r14
    0x272e325: call   1e2f960 <Localization::String::~String()@plt>
    0x272e32a: mov    rdi,r13
    0x272e32d: call   1e2f960 <Localization::String::~String()@plt>
    0x272e332: mov    rdi,rbx
    0x272e335: call   1e2f960 <Localization::String::~String()@plt>
    0x272e33a: mov    bl,0x1
    0x272e33c: mov    r13,QWORD PTR [rsp+0x10]
    0x272e341: jmp    272ced1
    0x272e346: lea    rbx,[rbp+0x188]
    0x272e34d: mov    rdi,rbx
    0x272e350: call   1e1d4e0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272e355: mov    rdi,r13
    0x272e358: call   1f988b0 <GameCore::Emergency::Instance::GetNumGoals() const@plt>
    0x272e35d: mov    esi,eax
    0x272e35f: mov    rdi,rbx
    0x272e362: call   1ea2130 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x272e367: mov    BYTE PTR [rbp+0x1d0],0x1
    0x272e36e: mov    rdi,r13
    0x272e371: call   1f988b0 <GameCore::Emergency::Instance::GetNumGoals() const@plt>
    0x272e376: test   eax,eax
    0x272e378: je     272e3c0
    0x272e37a: xor    ebp,ebp
    0x272e37c: mov    rdi,r13
    0x272e37f: mov    esi,ebp
    0x272e381: call   1e6a740 <GameCore::Emergency::Instance::GetStatus(unsigned int) const@plt>
    0x272e386: mov    BYTE PTR [rsp+0x40],al
    0x272e38a: mov    rdi,rbx
    0x272e38d: lea    rsi,[rsp+0x40]
    0x272e392: call   1fafa00 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::push_back(bool&&)@plt>
    0x272e397: mov    rdi,r13
    0x272e39a: mov    esi,ebp
    0x272e39c: call   1e6a740 <GameCore::Emergency::Instance::GetStatus(unsigned int) const@plt>
    0x272e3a1: test   al,al
    0x272e3a3: jne    272e3b1
    0x272e3a5: mov    rax,QWORD PTR [rsp+0x8]
    0x272e3aa: mov    BYTE PTR [rax+0x1d0],0x0
    0x272e3b1: add    ebp,0x1
    0x272e3b4: mov    rdi,r13
    0x272e3b7: call   1f988b0 <GameCore::Emergency::Instance::GetNumGoals() const@plt>
    0x272e3bc: cmp    ebp,eax
    0x272e3be: jb     272e37c
    0x272e3c0: mov    rax,QWORD PTR [rsp+0x28]
    0x272e3c5: not    eax
    0x272e3c7: add    eax,DWORD PTR [r13+0xc]
    0x272e3cb: mov    rbx,QWORD PTR [rsp+0x8]
    0x272e3d0: mov    DWORD PTR [rbx+0x1d4],eax
    0x272e3d6: add    rbx,0x1a0
    0x272e3dd: mov    rdi,rbx
    0x272e3e0: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x272e3e5: mov    DWORD PTR [rsp+0x40],0x0
    0x272e3ed: mov    esi,0x40
    0x272e3f2: mov    rdi,rbx
    0x272e3f5: lea    rdx,[rsp+0x40]
    0x272e3fa: call   1f88220 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, int const&)@plt>
    0x272e3ff: mov    rax,r13
    0x272e402: mov    r13,rbx
    0x272e405: lea    r14,[rax+0x30]
    0x272e409: mov    rdi,r14
    0x272e40c: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272e411: test   eax,eax
    0x272e413: je     272e460
    0x272e415: xor    ebp,ebp
    0x272e417: mov    rdi,r14
    0x272e41a: mov    rsi,rbp
    0x272e41d: call   1e59460 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x272e422: mov    esi,DWORD PTR [rax]
    0x272e424: mov    rdi,QWORD PTR [rsp+0x10]
    0x272e429: call   1e886b0 <GameCore::Emergency::Instance::GetPlayerScore(GameCore::PlayerTypes) const@plt>
    0x272e42e: mov    ebx,eax
    0x272e430: mov    rdi,r14
    0x272e433: mov    rsi,rbp
    0x272e436: call   1e59460 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x272e43b: movsxd rsi,DWORD PTR [rax]
    0x272e43e: mov    rdi,r13
    0x272e441: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x272e446: mov    DWORD PTR [rax],ebx
    0x272e448: add    rbp,0x1
    0x272e44c: mov    rdi,r14
    0x272e44f: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272e454: mov    eax,eax
    0x272e456: cmp    rbp,rax
    0x272e459: jb     272e417
    0x272e45b: nop    DWORD PTR [rax+rax*1+0x0]
    0x272e460: add    r12,0x1
    0x272e464: lea    rbp,[rsp+0xd8]
    0x272e46c: mov    rdi,rbp
    0x272e46f: call   1eb84a0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272e474: mov    ebx,eax
    0x272e476: lea    r14,[rsp+0xc0]
    0x272e47e: mov    rdi,r14
    0x272e481: call   1eb84a0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272e486: add    eax,ebx
    0x272e488: cmp    r12,rax
    0x272e48b: mov    r13,QWORD PTR [rsp+0x100]
    0x272e493: jb     272cdc8
    0x272e499: jmp    272cd81
    0x272e49e: mov    rbx,rax
    0x272e4a1: jmp    272e6ec
    0x272e4a6: mov    rbx,rax
    0x272e4a9: jmp    272e6ec
    0x272e4ae: jmp    272e6dc
    0x272e4b3: mov    rbx,rax
    0x272e4b6: jmp    272e66a
    0x272e4bb: jmp    272e6dc
    0x272e4c0: jmp    272e4dc
    0x272e4c2: mov    rbx,rax
    0x272e4c5: jmp    272e66a
    0x272e4ca: mov    rbx,rax
    0x272e4cd: jmp    272e66a
    0x272e4d2: jmp    272e4dc
    0x272e4d4: mov    rbx,rax
    0x272e4d7: jmp    272e66a
    0x272e4dc: mov    rbx,rax
    0x272e4df: lea    rdi,[rsp+0x188]
    0x272e4e7: call   1e2f960 <Localization::String::~String()@plt>
    0x272e4ec: jmp    272e66a
    0x272e4f1: mov    rbx,rax
    0x272e4f4: jmp    272e66a
    0x272e4f9: jmp    272e6dc
    0x272e4fe: jmp    272e6dc
    0x272e503: jmp    272e57b
    0x272e505: jmp    272e57b
    0x272e507: jmp    272e65a
    0x272e50c: mov    rbx,rax
    0x272e50f: jmp    272e66a
    0x272e514: mov    rbx,rax
    0x272e517: jmp    272e69e
    0x272e51c: jmp    272e52b
    0x272e51e: mov    rbx,rax
    0x272e521: jmp    272e69e
    0x272e526: jmp    272e6dc
    0x272e52b: mov    rbx,rax
    0x272e52e: lea    rdi,[rsp+0x40]
    0x272e533: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272e538: jmp    272e6df
    0x272e53d: mov    rbx,rax
    0x272e540: jmp    272e69e
    0x272e545: jmp    272e6dc
    0x272e54a: jmp    272e6b5
    0x272e54f: mov    rbx,rax
    0x272e552: jmp    272e66a
    0x272e557: mov    rbx,rax
    0x272e55a: jmp    272e69e
    0x272e55f: jmp    272e6dc
    0x272e564: jmp    272e6dc
    0x272e569: jmp    272e6cd
    0x272e56e: jmp    272e6dc
    0x272e573: mov    rbx,rax
    0x272e576: jmp    272e66a
    0x272e57b: mov    rbx,rax
    0x272e57e: lea    rdi,[rsp+0x388]
    0x272e586: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272e58b: jmp    272e69e
    0x272e590: jmp    272e6dc
    0x272e595: jmp    272e6dc
    0x272e59a: jmp    272e6dc
    0x272e59f: mov    rbx,rax
    0x272e5a2: jmp    272e66a
    0x272e5a7: jmp    272e6cd
    0x272e5ac: jmp    272e6dc
    0x272e5b1: mov    rbx,rax
    0x272e5b4: jmp    272e69e
    0x272e5b9: jmp    272e6dc
    0x272e5be: jmp    272e6dc
    0x272e5c3: jmp    272e6dc
    0x272e5c8: mov    rbx,rax
    0x272e5cb: jmp    272e66a
    0x272e5d0: jmp    272e6b5
    0x272e5d5: mov    rbx,rax
    0x272e5d8: jmp    272e677
    0x272e5dd: jmp    272e6b5
    0x272e5e2: mov    rbx,rax
    0x272e5e5: jmp    272e684
    0x272e5ea: mov    rbx,rax
    0x272e5ed: jmp    272e66a
    0x272e5ef: jmp    272e6b5
    0x272e5f4: mov    rbx,rax
    0x272e5f7: jmp    272e691
    0x272e5fc: mov    rbx,rax
    0x272e5ff: jmp    272e69e
    0x272e604: jmp    272e6cd
    0x272e609: jmp    272e6dc
    0x272e60e: jmp    272e6b5
    0x272e613: jmp    272e65a
    0x272e615: jmp    272e6dc
    0x272e61a: jmp    272e6dc
    0x272e61f: jmp    272e6cd
    0x272e624: jmp    272e6dc
    0x272e629: jmp    272e6cd
    0x272e62e: jmp    272e6b5
    0x272e633: jmp    272e65a
    0x272e635: jmp    272e6dc
    0x272e63a: jmp    272e6cd
    0x272e63f: jmp    272e6dc
    0x272e644: jmp    272e6dc
    0x272e649: jmp    272e6dc
    0x272e64e: jmp    272e6cd
    0x272e650: mov    rbx,rax
    0x272e653: jmp    272e66a
    0x272e655: jmp    272e6dc
    0x272e65a: mov    rbx,rax
    0x272e65d: lea    rdi,[rsp+0x188]
    0x272e665: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272e66a: lea    rdi,[rsp+0x288]
    0x272e672: call   1e2f960 <Localization::String::~String()@plt>
    0x272e677: lea    rdi,[rsp+0x308]
    0x272e67f: call   1e2f960 <Localization::String::~String()@plt>
    0x272e684: lea    rdi,[rsp+0x208]
    0x272e68c: call   1e2f960 <Localization::String::~String()@plt>
    0x272e691: lea    rdi,[rsp+0x388]
    0x272e699: call   1e2f960 <Localization::String::~String()@plt>
    0x272e69e: lea    rdi,[rsp+0x108]
    0x272e6a6: call   1e2f960 <Localization::String::~String()@plt>
    0x272e6ab: jmp    272e6d0
    0x272e6ad: jmp    272e6cd
    0x272e6af: jmp    272e6dc
    0x272e6b1: jmp    272e6dc
    0x272e6b3: jmp    272e6dc
    0x272e6b5: mov    rbx,rax
    0x272e6b8: lea    rdi,[rsp+0x108]
    0x272e6c0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272e6c5: jmp    272e6d0
    0x272e6c7: jmp    272e6dc
    0x272e6c9: jmp    272e6dc
    0x272e6cb: jmp    272e6dc
    0x272e6cd: mov    rbx,rax
    0x272e6d0: lea    rdi,[rsp+0x40]
    0x272e6d5: call   1e2f960 <Localization::String::~String()@plt>
    0x272e6da: jmp    272e6df
    0x272e6dc: mov    rbx,rax
    0x272e6df: lea    rdi,[rsp+0xc0]
    0x272e6e7: call   1fac630 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272e6ec: lea    rdi,[rsp+0xd8]
    0x272e6f4: call   1fac630 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272e6f9: mov    rdi,rbx
    0x272e6fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272cce0";
}
// XP2 pending 0x272e770
void GameCore::Cache::Emergency::Manager::Check(const GameCore::Emergency::Manager * pkEmergencyManager, const GameCore::Cache::Emergency::Manager::Values & kValues) {
    /* XP2 assembly
    0x272e770: push   r14
    0x272e772: push   rbx
    0x272e773: sub    rsp,0x38
    0x272e777: mov    rbx,rdi
    0x272e77a: lea    r14,[rsp+0x8]
    0x272e77f: mov    rdi,r14
    0x272e782: call   1f9fea0 <GameCore::Cache::Emergency::Manager::Values::Values()@plt>
    0x272e787: xor    edx,edx
    0x272e789: mov    rdi,rbx
    0x272e78c: mov    rsi,r14
    0x272e78f: call   1e243f0 <GameCore::Cache::Emergency::Manager::Fill(GameCore::Emergency::Manager const*, GameCore::Cache::Emergency::Manager::Values&, bool)@plt>
    0x272e794: lea    rdi,[rsp+0x8]
    0x272e799: call   1f17090 <GameCore::Cache::Emergency::Manager::Values::~Values()@plt>
    0x272e79e: add    rsp,0x38
    0x272e7a2: pop    rbx
    0x272e7a3: pop    r14
    0x272e7a5: ret
    0x272e7a6: mov    rbx,rax
    0x272e7a9: lea    rdi,[rsp+0x8]
    0x272e7ae: call   1f17090 <GameCore::Cache::Emergency::Manager::Values::~Values()@plt>
    0x272e7b3: mov    rdi,rbx
    0x272e7b6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272e770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Emergency::Manager::EmergencyInfoCache
// XP2 pending 0x2729760
GameCore::Cache::Emergency::Manager::EmergencyInfoCache::~EmergencyInfoCache() {
    /* XP2 assembly
    0x2729760: push   rbx
    0x2729761: mov    rbx,rdi
    0x2729764: lea    rdi,[rbx+0x188]
    0x272976b: call   1dfe8f0 <GameCore::Emergency::Reflection::Status1::~Status1()@plt>
    0x2729770: lea    rdi,[rbx+0x120]
    0x2729777: call   1ed7b80 <GameCore::Emergency::Reflection::DynamicData1::~DynamicData1()@plt>
    0x272977c: mov    rdi,rbx
    0x272977f: pop    rbx
    0x2729780: jmp    1f68620 <GameCore::Emergency::Reflection::Constants1::~Constants1()@plt>
    */
    throw "TODO: reconstruct 0x2729760";
}
// XP2 pending 0x272a740
GameCore::Cache::Emergency::Manager::EmergencyInfoCache::EmergencyInfoCache(GameCore::Cache::Emergency::Manager::EmergencyInfoCache &&) {
    /* XP2 assembly
    0x272a740: push   r15
    0x272a742: push   r14
    0x272a744: push   rbx
    0x272a745: mov    rbx,rsi
    0x272a748: mov    r15,rdi
    0x272a74b: call   1e24870 <GameCore::Emergency::Reflection::Constants1::Constants1(GameCore::Emergency::Reflection::Constants1&&)@plt>
    0x272a750: lea    r14,[r15+0x120]
    0x272a757: lea    rsi,[rbx+0x120]
    0x272a75e: mov    rdi,r14
    0x272a761: call   1e0e970 <GameCore::Emergency::Reflection::DynamicData1::DynamicData1(GameCore::Emergency::Reflection::DynamicData1&&)@plt>
    0x272a766: lea    rdi,[r15+0x188]
    0x272a76d: add    rbx,0x188
    0x272a774: mov    rsi,rbx
    0x272a777: call   1f94b70 <GameCore::Emergency::Reflection::Status1::Status1(GameCore::Emergency::Reflection::Status1&&)@plt>
    0x272a77c: pop    rbx
    0x272a77d: pop    r14
    0x272a77f: pop    r15
    0x272a781: ret
    0x272a782: mov    rbx,rax
    0x272a785: mov    rdi,r14
    0x272a788: call   1ed7b80 <GameCore::Emergency::Reflection::DynamicData1::~DynamicData1()@plt>
    0x272a78d: jmp    272a792
    0x272a78f: mov    rbx,rax
    0x272a792: mov    rdi,r15
    0x272a795: call   1f68620 <GameCore::Emergency::Reflection::Constants1::~Constants1()@plt>
    0x272a79a: mov    rdi,rbx
    0x272a79d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272a740";
}
// XP2 pending 0x272b310
GameCore::Cache::Emergency::Manager::EmergencyInfoCache::EmergencyInfoCache(const GameCore::Cache::Emergency::Manager::EmergencyInfoCache &) {
    /* XP2 assembly
    0x272b310: push   r15
    0x272b312: push   r14
    0x272b314: push   rbx
    0x272b315: mov    rbx,rsi
    0x272b318: mov    r15,rdi
    0x272b31b: call   1ef89a0 <GameCore::Emergency::Reflection::Constants1::Constants1(GameCore::Emergency::Reflection::Constants1 const&)@plt>
    0x272b320: lea    r14,[r15+0x120]
    0x272b327: lea    rsi,[rbx+0x120]
    0x272b32e: mov    rdi,r14
    0x272b331: call   1efd5c0 <GameCore::Emergency::Reflection::DynamicData1::DynamicData1(GameCore::Emergency::Reflection::DynamicData1 const&)@plt>
    0x272b336: lea    rdi,[r15+0x188]
    0x272b33d: add    rbx,0x188
    0x272b344: mov    rsi,rbx
    0x272b347: call   1e53bd0 <GameCore::Emergency::Reflection::Status1::Status1(GameCore::Emergency::Reflection::Status1 const&)@plt>
    0x272b34c: pop    rbx
    0x272b34d: pop    r14
    0x272b34f: pop    r15
    0x272b351: ret
    0x272b352: mov    rbx,rax
    0x272b355: mov    rdi,r14
    0x272b358: call   1ed7b80 <GameCore::Emergency::Reflection::DynamicData1::~DynamicData1()@plt>
    0x272b35d: jmp    272b362
    0x272b35f: mov    rbx,rax
    0x272b362: mov    rdi,r15
    0x272b365: call   1f68620 <GameCore::Emergency::Reflection::Constants1::~Constants1()@plt>
    0x272b36a: mov    rdi,rbx
    0x272b36d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272b310";
}
// XP2 pending 0x272ed90
GameCore::Cache::Emergency::Manager::EmergencyInfoCache::EmergencyInfoCache() {
    /* XP2 assembly
    0x272ed90: push   r15
    0x272ed92: push   r14
    0x272ed94: push   rbx
    0x272ed95: mov    rbx,rdi
    0x272ed98: call   1efb760 <GameCore::Emergency::Reflection::Constants1::Constants1()@plt>
    0x272ed9d: lea    r14,[rbx+0x120]
    0x272eda4: mov    rdi,r14
    0x272eda7: call   1e39d10 <GameCore::Emergency::Reflection::DynamicData1::DynamicData1()@plt>
    0x272edac: lea    rdi,[rbx+0x188]
    0x272edb3: call   1f870d0 <GameCore::Emergency::Reflection::Status1::Status1()@plt>
    0x272edb8: pop    rbx
    0x272edb9: pop    r14
    0x272edbb: pop    r15
    0x272edbd: ret
    0x272edbe: mov    r15,rax
    0x272edc1: mov    rdi,r14
    0x272edc4: call   1ed7b80 <GameCore::Emergency::Reflection::DynamicData1::~DynamicData1()@plt>
    0x272edc9: jmp    272edce
    0x272edcb: mov    r15,rax
    0x272edce: mov    rdi,rbx
    0x272edd1: call   1f68620 <GameCore::Emergency::Reflection::Constants1::~Constants1()@plt>
    0x272edd6: mov    rdi,r15
    0x272edd9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272ed90";
}
// XP2 pending 0x2785f00
GameCore::Cache::Emergency::Manager::EmergencyInfoCache & GameCore::Cache::Emergency::Manager::EmergencyInfoCache::operator=(const GameCore::Cache::Emergency::Manager::EmergencyInfoCache &) {
    /* XP2 assembly
    0x2785f00: push   r14
    0x2785f02: push   rbx
    0x2785f03: push   rax
    0x2785f04: mov    rbx,rsi
    0x2785f07: mov    r14,rdi
    0x2785f0a: call   1e43380 <GameCore::Emergency::Reflection::Constants1::operator=(GameCore::Emergency::Reflection::Constants1 const&)@plt>
    0x2785f0f: lea    rdi,[r14+0x120]
    0x2785f16: lea    rsi,[rbx+0x120]
    0x2785f1d: call   1f220c0 <GameCore::Emergency::Reflection::DynamicData1::operator=(GameCore::Emergency::Reflection::DynamicData1 const&)@plt>
    0x2785f22: lea    rdi,[r14+0x188]
    0x2785f29: add    rbx,0x188
    0x2785f30: mov    rsi,rbx
    0x2785f33: call   1f84070 <GameCore::Emergency::Reflection::Status1::operator=(GameCore::Emergency::Reflection::Status1 const&)@plt>
    0x2785f38: mov    rax,r14
    0x2785f3b: add    rsp,0x8
    0x2785f3f: pop    rbx
    0x2785f40: pop    r14
    0x2785f42: ret
    */
    throw "TODO: reconstruct 0x2785f00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Emergency::Manager::Values
// XP2 pending 0x2729610
GameCore::Cache::Emergency::Manager::Values::Values() {
    /* XP2 assembly
    0x2729610: push   r14
    0x2729612: push   rbx
    0x2729613: push   rax
    0x2729614: mov    rbx,rdi
    0x2729617: call   1f1a630 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272961c: lea    rdi,[rbx+0x18]
    0x2729620: call   1f1a630 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2729625: add    rsp,0x8
    0x2729629: pop    rbx
    0x272962a: pop    r14
    0x272962c: ret
    0x272962d: mov    r14,rax
    0x2729630: mov    rdi,rbx
    0x2729633: call   1f89560 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2729638: mov    rdi,r14
    0x272963b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2729610";
}
// XP2 pending 0x27298c0
GameCore::Cache::Emergency::Manager::Values::~Values() {
    /* XP2 assembly
    0x27298c0: push   rbx
    0x27298c1: mov    rbx,rdi
    0x27298c4: lea    rdi,[rbx+0x18]
    0x27298c8: call   1f89560 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27298cd: mov    rdi,rbx
    0x27298d0: pop    rbx
    0x27298d1: jmp    1f89560 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27298c0";
}
// XP2 pending 0x272a450
GameCore::Cache::Emergency::Manager::Values::Values(GameCore::Cache::Emergency::Manager::Values &&) {
    /* XP2 assembly
    0x272a450: push   r14
    0x272a452: push   rbx
    0x272a453: push   rax
    0x272a454: mov    rbx,rsi
    0x272a457: mov    r14,rdi
    0x272a45a: call   1e360f0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272a45f: lea    rdi,[r14+0x18]
    0x272a463: add    rbx,0x18
    0x272a467: mov    rsi,rbx
    0x272a46a: call   1e360f0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272a46f: add    rsp,0x8
    0x272a473: pop    rbx
    0x272a474: pop    r14
    0x272a476: ret
    0x272a477: mov    rbx,rax
    0x272a47a: mov    rdi,r14
    0x272a47d: call   1f89560 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272a482: mov    rdi,rbx
    0x272a485: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272a450";
}
// XP2 pending 0x272b1e0
GameCore::Cache::Emergency::Manager::Values::Values(const GameCore::Cache::Emergency::Manager::Values &) {
    /* XP2 assembly
    0x272b1e0: push   r14
    0x272b1e2: push   rbx
    0x272b1e3: push   rax
    0x272b1e4: mov    rbx,rsi
    0x272b1e7: mov    r14,rdi
    0x272b1ea: call   1eab620 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b1ef: lea    rdi,[r14+0x18]
    0x272b1f3: add    rbx,0x18
    0x272b1f7: mov    rsi,rbx
    0x272b1fa: call   1eab620 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b1ff: add    rsp,0x8
    0x272b203: pop    rbx
    0x272b204: pop    r14
    0x272b206: ret
    0x272b207: mov    rbx,rax
    0x272b20a: mov    rdi,r14
    0x272b20d: call   1f89560 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b212: mov    rdi,rbx
    0x272b215: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272b1e0";
}
// XP2 pending 0x272e7f0
GameCore::Cache::Emergency::Manager::Values & GameCore::Cache::Emergency::Manager::Values::operator=(const GameCore::Cache::Emergency::Manager::Values &) {
    /* XP2 assembly
    0x272e7f0: push   r14
    0x272e7f2: push   rbx
    0x272e7f3: push   rax
    0x272e7f4: mov    rbx,rsi
    0x272e7f7: mov    r14,rdi
    0x272e7fa: call   1e6fca0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272e7ff: lea    rdi,[r14+0x18]
    0x272e803: add    rbx,0x18
    0x272e807: mov    rsi,rbx
    0x272e80a: call   1e6fca0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272e80f: mov    rax,r14
    0x272e812: add    rsp,0x8
    0x272e816: pop    rbx
    0x272e817: pop    r14
    0x272e819: ret
    */
    throw "TODO: reconstruct 0x272e7f0";
}
#endif // XP2 scaffold
