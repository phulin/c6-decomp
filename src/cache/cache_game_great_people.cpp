
#if 0 // XP2 scaffold
// GameCore::Cache::Game::GreatPeople
// XP2 pending 0x2757bb0
GameCore::Cache::Game::GreatPeople::GreatPeople() {
    /* XP2 assembly
    0x2757bb0: jmp    1e22f40 <GameCore::Cache::Game::GreatPeople::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2757bb0";
}
// XP2 pending 0x2757bc0
GameCore::Cache::Game::GreatPeople::~GreatPeople() {
    /* XP2 assembly
    0x2757bc0: jmp    1e8d0a0 <GameCore::Cache::Game::GreatPeople::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2757bc0";
}
// XP2 pending 0x2757bd0
void GameCore::Cache::Game::GreatPeople::Initialize(const GameCore::Game::GreatPeople * pkGameGreatPeople, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2757bd0: mov    rax,rdi
    0x2757bd3: xor    edx,edx
    0x2757bd5: mov    rdi,rsi
    0x2757bd8: mov    rsi,rax
    0x2757bdb: jmp    1e80f70 <GameCore::Cache::Game::GreatPeople::Fill(GameCore::Game::GreatPeople const*, GameCore::Cache::Game::GreatPeople::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2757bd0";
}
// XP2 pending 0x2757e00
void GameCore::Cache::Game::GreatPeople::Uninitialize() {
    /* XP2 assembly
    0x2757e00: ret
    */
    throw "TODO: reconstruct 0x2757e00";
}
// XP2 pending 0x2757e10
void GameCore::Cache::Game::GreatPeople::Update(const GameCore::Game::GreatPeople * pkGameGreatPeople, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2757e10: push   r14
    0x2757e12: push   rbx
    0x2757e13: push   rax
    0x2757e14: mov    rbx,rsi
    0x2757e17: mov    r14,rdi
    0x2757e1a: test   ecx,ecx
    0x2757e1c: je     2757e26
    0x2757e1e: mov    rdi,rbx
    0x2757e21: call   1fac7f0 <GameCore::Cache::Game::GreatPeople::Check(GameCore::Game::GreatPeople const*, GameCore::Cache::Game::GreatPeople::Values const&)@plt>
    0x2757e26: xor    edx,edx
    0x2757e28: mov    rdi,rbx
    0x2757e2b: mov    rsi,r14
    0x2757e2e: add    rsp,0x8
    0x2757e32: pop    rbx
    0x2757e33: pop    r14
    0x2757e35: jmp    1e80f70 <GameCore::Cache::Game::GreatPeople::Fill(GameCore::Game::GreatPeople const*, GameCore::Cache::Game::GreatPeople::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2757e10";
}
// XP2 pending 0x2757f90
void GameCore::Cache::Game::GreatPeople::Update(const GameCore::Cache::Game::GreatPeople::TimelineVector & vkPresentTimeline, const GameCore::Cache::Game::GreatPeople::TimelineVector & vkPastTimeline) {
    /* XP2 assembly
    0x2757f90: push   r14
    0x2757f92: push   rbx
    0x2757f93: push   rax
    0x2757f94: mov    r14,rdx
    0x2757f97: mov    rbx,rdi
    0x2757f9a: call   1f207b0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::operator=(eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator> const&)@plt>
    0x2757f9f: add    rbx,0x20
    0x2757fa3: mov    rdi,rbx
    0x2757fa6: mov    rsi,r14
    0x2757fa9: add    rsp,0x8
    0x2757fad: pop    rbx
    0x2757fae: pop    r14
    0x2757fb0: jmp    1f207b0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::operator=(eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2757f90";
}
// XP2 pending 0x2757fc0
int GameCore::Cache::Game::GreatPeople::GetRecruitCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const {
    /* XP2 assembly
    0x2757fc0: push   rbp
    0x2757fc1: push   rbx
    0x2757fc2: push   rax
    0x2757fc3: mov    ebx,edx
    0x2757fc5: mov    ebp,esi
    0x2757fc7: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x2757fcc: mov    rdi,rax
    0x2757fcf: mov    esi,ebp
    0x2757fd1: mov    edx,ebx
    0x2757fd3: add    rsp,0x8
    0x2757fd7: pop    rbx
    0x2757fd8: pop    rbp
    0x2757fd9: jmp    1fb9108 <GameCore::Game::GreatPeople::GetRecruitCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2757fc0";
}
// XP2 pending 0x2757fe0
bool GameCore::Cache::Game::GreatPeople::CanRecruitPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const {
    /* XP2 assembly
    0x2757fe0: push   rbp
    0x2757fe1: push   rbx
    0x2757fe2: push   rax
    0x2757fe3: mov    ebx,edx
    0x2757fe5: mov    ebp,esi
    0x2757fe7: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x2757fec: mov    rdi,rax
    0x2757fef: mov    esi,ebp
    0x2757ff1: mov    edx,ebx
    0x2757ff3: add    rsp,0x8
    0x2757ff7: pop    rbx
    0x2757ff8: pop    rbp
    0x2757ff9: jmp    1fb8a70 <GameCore::Game::GreatPeople::CanRecruitPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2757fe0";
}
// XP2 pending 0x2758000
int GameCore::Cache::Game::GreatPeople::GetRejectCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const {
    /* XP2 assembly
    0x2758000: push   rbp
    0x2758001: push   rbx
    0x2758002: push   rax
    0x2758003: mov    ebx,edx
    0x2758005: mov    ebp,esi
    0x2758007: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x275800c: mov    rdi,rax
    0x275800f: mov    esi,ebp
    0x2758011: mov    edx,ebx
    0x2758013: add    rsp,0x8
    0x2758017: pop    rbx
    0x2758018: pop    rbp
    0x2758019: jmp    1fb91d8 <GameCore::Game::GreatPeople::GetRejectCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2758000";
}
// XP2 pending 0x2758020
bool GameCore::Cache::Game::GreatPeople::CanRejectPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const {
    /* XP2 assembly
    0x2758020: push   rbp
    0x2758021: push   rbx
    0x2758022: push   rax
    0x2758023: mov    ebx,edx
    0x2758025: mov    ebp,esi
    0x2758027: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x275802c: mov    rdi,rax
    0x275802f: mov    esi,ebp
    0x2758031: mov    edx,ebx
    0x2758033: add    rsp,0x8
    0x2758037: pop    rbx
    0x2758038: pop    rbp
    0x2758039: jmp    1fb9240 <GameCore::Game::GreatPeople::CanRejectPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2758020";
}
// XP2 pending 0x2758040
int GameCore::Cache::Game::GreatPeople::GetPatronizeCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x2758040: push   rbp
    0x2758041: push   r14
    0x2758043: push   rbx
    0x2758044: mov    r14d,ecx
    0x2758047: mov    ebp,edx
    0x2758049: mov    ebx,esi
    0x275804b: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x2758050: mov    rdi,rax
    0x2758053: mov    esi,ebx
    0x2758055: mov    edx,ebp
    0x2758057: mov    ecx,r14d
    0x275805a: pop    rbx
    0x275805b: pop    r14
    0x275805d: pop    rbp
    0x275805e: jmp    1fb8ac0 <GameCore::Game::GreatPeople::GetPatronizeCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2758040";
}
// XP2 pending 0x2758070
bool GameCore::Cache::Game::GreatPeople::CanPatronizePerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x2758070: push   rbp
    0x2758071: push   r14
    0x2758073: push   rbx
    0x2758074: mov    r14d,ecx
    0x2758077: mov    ebp,edx
    0x2758079: mov    ebx,esi
    0x275807b: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x2758080: mov    rdi,rax
    0x2758083: mov    esi,ebx
    0x2758085: mov    edx,ebp
    0x2758087: mov    ecx,r14d
    0x275808a: pop    rbx
    0x275808b: pop    r14
    0x275808d: pop    rbp
    0x275808e: jmp    1fb96a8 <GameCore::Game::GreatPeople::CanPatronizePerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2758070";
}
// XP2 pending 0x27580a0
String::Basic GameCore::Cache::Game::GreatPeople::GetEarnConditionsText(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const {
    /* XP2 assembly
    0x27580a0: push   rbp
    0x27580a1: push   r14
    0x27580a3: push   rbx
    0x27580a4: mov    r14d,ecx
    0x27580a7: mov    ebp,edx
    0x27580a9: mov    rbx,rdi
    0x27580ac: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x27580b1: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x27580b6: mov    rdi,rax
    0x27580b9: mov    esi,ebp
    0x27580bb: mov    edx,r14d
    0x27580be: mov    rcx,rbx
    0x27580c1: call   1ebdf10 <GameCore::Game::GreatPeople::GetEarnConditionsText(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x27580c6: mov    rax,rbx
    0x27580c9: pop    rbx
    0x27580ca: pop    r14
    0x27580cc: pop    rbp
    0x27580cd: ret
    0x27580ce: mov    rbp,rax
    0x27580d1: mov    rdi,rbx
    0x27580d4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27580d9: mov    rdi,rbp
    0x27580dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27580a0";
}
// XP2 pending 0x27580f0
int GameCore::Cache::Game::GreatPeople::CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes eClass, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27580f0: push   rbp
    0x27580f1: push   rbx
    0x27580f2: push   rax
    0x27580f3: mov    ebx,edx
    0x27580f5: mov    ebp,esi
    0x27580f7: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x27580fc: mov    rdi,rax
    0x27580ff: mov    esi,ebp
    0x2758101: mov    edx,ebx
    0x2758103: add    rsp,0x8
    0x2758107: pop    rbx
    0x2758108: pop    rbp
    0x2758109: jmp    1e88440 <GameCore::Game::GreatPeople::CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes, GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27580f0";
}
// XP2 pending 0x2758110
void GameCore::Cache::Game::GreatPeople::GetTimeline(GameCore::Cache::Game::GreatPeople::TimelineVector & kTimeline) const {
    /* XP2 assembly
    0x2758110: mov    rax,rdi
    0x2758113: mov    rdi,rsi
    0x2758116: mov    rsi,rax
    0x2758119: jmp    1f207b0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::operator=(eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2758110";
}
// XP2 pending 0x2758120
void GameCore::Cache::Game::GreatPeople::GetPastTimeline(GameCore::Cache::Game::GreatPeople::TimelineVector & kTimeline) const {
    /* XP2 assembly
    0x2758120: lea    rax,[rdi+0x20]
    0x2758124: mov    rdi,rsi
    0x2758127: mov    rsi,rax
    0x275812a: jmp    1f207b0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::operator=(eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2758120";
}
// XP2 pending 0x2757be0
void GameCore::Cache::Game::GreatPeople::Fill(const GameCore::Game::GreatPeople * pkGameGreatPeople, GameCore::Cache::Game::GreatPeople::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2757be0: push   rbp
    0x2757be1: push   r15
    0x2757be3: push   r14
    0x2757be5: push   r13
    0x2757be7: push   r12
    0x2757be9: push   rbx
    0x2757bea: sub    rsp,0x48
    0x2757bee: mov    r14,rsi
    0x2757bf1: mov    r15,rdi
    0x2757bf4: mov    rdi,r14
    0x2757bf7: call   1e29f60 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::clear()@plt>
    0x2757bfc: lea    rbp,[r15+0x108]
    0x2757c03: mov    rdi,rbp
    0x2757c06: call   1f259e0 <eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>::begin() const@plt>
    0x2757c0b: mov    rbx,rax
    0x2757c0e: mov    rdi,rbp
    0x2757c11: call   1ec16d0 <eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>::end() const@plt>
    0x2757c16: mov    r12,rax
    0x2757c19: cmp    rbx,r12
    0x2757c1c: je     2757cf9
    0x2757c22: lea    r13,[rsp+0x20]
    0x2757c27: lea    rbp,[rsp+0x8]
    0x2757c2c: nop    DWORD PTR [rax+0x0]
    0x2757c30: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2757c35: mov    esi,DWORD PTR [rbx+0x4]
    0x2757c38: mov    rdi,rax
    0x2757c3b: call   1f60e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::Find(unsigned int) const@plt>
    0x2757c40: test   rax,rax
    0x2757c43: je     2757cec
    0x2757c49: mov    rdi,rax
    0x2757c4c: call   1eac1d0 <GameCore::Definition::GreatPersonClass::IsAvailableInTimeline() const@plt>
    0x2757c51: test   al,al
    0x2757c53: je     2757cec
    0x2757c59: mov    rdi,rbp
    0x2757c5c: call   1f00e10 <GameCore::GameGreatPeople::Reflection::TimelineEntry1::TimelineEntry1()@plt>
    0x2757c61: mov    eax,DWORD PTR [rbx]
    0x2757c63: mov    DWORD PTR [rsp+0x8],eax
    0x2757c67: mov    eax,DWORD PTR [rbx+0x4]
    0x2757c6a: mov    DWORD PTR [rsp+0xc],eax
    0x2757c6e: mov    eax,DWORD PTR [rbx+0x8]
    0x2757c71: mov    DWORD PTR [rsp+0x10],eax
    0x2757c75: mov    eax,DWORD PTR [rbx+0xc]
    0x2757c78: mov    DWORD PTR [rsp+0x14],eax
    0x2757c7c: mov    eax,DWORD PTR [rbx+0x10]
    0x2757c7f: mov    DWORD PTR [rsp+0x18],eax
    0x2757c83: mov    eax,DWORD PTR [rbx+0x14]
    0x2757c86: mov    DWORD PTR [rsp+0x1c],eax
    0x2757c8a: mov    esi,DWORD PTR [rbx]
    0x2757c8c: xor    ecx,ecx
    0x2757c8e: mov    rdi,r15
    0x2757c91: mov    rdx,r13
    0x2757c94: call   1f7d1a0 <GameCore::Game::GreatPeople::GetActionNameText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool) const@plt>
    0x2757c99: mov    esi,DWORD PTR [rbx]
    0x2757c9b: xor    ecx,ecx
    0x2757c9d: mov    rdi,r15
    0x2757ca0: lea    rdx,[rsp+0x28]
    0x2757ca5: call   1efb5f0 <GameCore::Game::GreatPeople::GetActionUsageText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool) const@plt>
    0x2757caa: mov    esi,DWORD PTR [rbx]
    0x2757cac: xor    ecx,ecx
    0x2757cae: mov    rdi,r15
    0x2757cb1: lea    rdx,[rsp+0x30]
    0x2757cb6: call   1ed6f70 <GameCore::Game::GreatPeople::GetActionEffectText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool) const@plt>
    0x2757cbb: mov    esi,DWORD PTR [rbx]
    0x2757cbd: mov    rdi,r15
    0x2757cc0: lea    rdx,[rsp+0x38]
    0x2757cc5: call   1f17910 <GameCore::Game::GreatPeople::GetPassiveNameText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x2757cca: mov    esi,DWORD PTR [rbx]
    0x2757ccc: mov    rdi,r15
    0x2757ccf: lea    rdx,[rsp+0x40]
    0x2757cd4: call   1f47c70 <GameCore::Game::GreatPeople::GetPassiveEffectText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x2757cd9: mov    rdi,r14
    0x2757cdc: mov    rsi,rbp
    0x2757cdf: call   1f7ac20 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::push_back(GameCore::GameGreatPeople::Reflection::TimelineEntry1 const&)@plt>
    0x2757ce4: mov    rdi,rbp
    0x2757ce7: call   1ead0d0 <GameCore::GameGreatPeople::Reflection::TimelineEntry1::~TimelineEntry1()@plt>
    0x2757cec: add    rbx,0x18
    0x2757cf0: cmp    r12,rbx
    0x2757cf3: jne    2757c30
    0x2757cf9: lea    r12,[r15+0xd8]
    0x2757d00: mov    rdi,r12
    0x2757d03: call   1ed7780 <eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>::size() const@plt>
    0x2757d08: mov    r13d,eax
    0x2757d0b: add    r14,0x20
    0x2757d0f: mov    rdi,r14
    0x2757d12: mov    esi,r13d
    0x2757d15: call   1e01230 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::resize(unsigned int)@plt>
    0x2757d1a: mov    rdi,r14
    0x2757d1d: call   1e2b9f0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::data()@plt>
    0x2757d22: mov    rbx,rax
    0x2757d25: test   r13d,r13d
    0x2757d28: je     2757ddc
    0x2757d2e: xor    r14d,r14d
    0x2757d31: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2757d40: mov    rdi,r12
    0x2757d43: mov    esi,r14d
    0x2757d46: call   1e143a0 <eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2757d4b: mov    rbp,rax
    0x2757d4e: mov    eax,DWORD PTR [rbp+0x0]
    0x2757d51: mov    DWORD PTR [rbx],eax
    0x2757d53: mov    eax,DWORD PTR [rbp+0x4]
    0x2757d56: mov    DWORD PTR [rbx+0x4],eax
    0x2757d59: mov    eax,DWORD PTR [rbp+0x8]
    0x2757d5c: mov    DWORD PTR [rbx+0x8],eax
    0x2757d5f: mov    eax,DWORD PTR [rbp+0xc]
    0x2757d62: mov    DWORD PTR [rbx+0xc],eax
    0x2757d65: mov    eax,DWORD PTR [rbp+0x10]
    0x2757d68: mov    DWORD PTR [rbx+0x10],eax
    0x2757d6b: mov    eax,DWORD PTR [rbp+0x14]
    0x2757d6e: mov    DWORD PTR [rbx+0x14],eax
    0x2757d71: mov    esi,DWORD PTR [rbp+0x0]
    0x2757d74: lea    rdx,[rbx+0x18]
    0x2757d78: mov    ecx,0x1
    0x2757d7d: mov    rdi,r15
    0x2757d80: call   1f7d1a0 <GameCore::Game::GreatPeople::GetActionNameText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool) const@plt>
    0x2757d85: mov    esi,DWORD PTR [rbp+0x0]
    0x2757d88: lea    rdx,[rbx+0x20]
    0x2757d8c: mov    ecx,0x1
    0x2757d91: mov    rdi,r15
    0x2757d94: call   1efb5f0 <GameCore::Game::GreatPeople::GetActionUsageText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool) const@plt>
    0x2757d99: mov    esi,DWORD PTR [rbp+0x0]
    0x2757d9c: lea    rdx,[rbx+0x28]
    0x2757da0: mov    ecx,0x1
    0x2757da5: mov    rdi,r15
    0x2757da8: call   1ed6f70 <GameCore::Game::GreatPeople::GetActionEffectText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, bool) const@plt>
    0x2757dad: mov    esi,DWORD PTR [rbp+0x0]
    0x2757db0: lea    rdx,[rbx+0x30]
    0x2757db4: mov    rdi,r15
    0x2757db7: call   1f17910 <GameCore::Game::GreatPeople::GetPassiveNameText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x2757dbc: mov    esi,DWORD PTR [rbp+0x0]
    0x2757dbf: lea    rdx,[rbx+0x38]
    0x2757dc3: mov    rdi,r15
    0x2757dc6: call   1f47c70 <GameCore::Game::GreatPeople::GetPassiveEffectText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x2757dcb: add    r14d,0x1
    0x2757dcf: add    rbx,0x40
    0x2757dd3: cmp    r13d,r14d
    0x2757dd6: jne    2757d40
    0x2757ddc: add    rsp,0x48
    0x2757de0: pop    rbx
    0x2757de1: pop    r12
    0x2757de3: pop    r13
    0x2757de5: pop    r14
    0x2757de7: pop    r15
    0x2757de9: pop    rbp
    0x2757dea: ret
    0x2757deb: mov    rbx,rax
    0x2757dee: lea    rdi,[rsp+0x8]
    0x2757df3: call   1ead0d0 <GameCore::GameGreatPeople::Reflection::TimelineEntry1::~TimelineEntry1()@plt>
    0x2757df8: mov    rdi,rbx
    0x2757dfb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2757be0";
}
// XP2 pending 0x2757e40
void GameCore::Cache::Game::GreatPeople::Check(const GameCore::Game::GreatPeople * pkGameGreatPeople, const GameCore::Cache::Game::GreatPeople::Values & kValues) {
    /* XP2 assembly
    0x2757e40: push   r14
    0x2757e42: push   rbx
    0x2757e43: sub    rsp,0x48
    0x2757e47: mov    rbx,rdi
    0x2757e4a: lea    r14,[rsp+0x8]
    0x2757e4f: mov    rdi,r14
    0x2757e52: call   1e22f40 <GameCore::Cache::Game::GreatPeople::Values::Values()@plt>
    0x2757e57: xor    edx,edx
    0x2757e59: mov    rdi,rbx
    0x2757e5c: mov    rsi,r14
    0x2757e5f: call   1e80f70 <GameCore::Cache::Game::GreatPeople::Fill(GameCore::Game::GreatPeople const*, GameCore::Cache::Game::GreatPeople::Values&, bool)@plt>
    0x2757e64: lea    rdi,[rsp+0x8]
    0x2757e69: call   1e8d0a0 <GameCore::Cache::Game::GreatPeople::Values::~Values()@plt>
    0x2757e6e: add    rsp,0x48
    0x2757e72: pop    rbx
    0x2757e73: pop    r14
    0x2757e75: ret
    0x2757e76: mov    rbx,rax
    0x2757e79: lea    rdi,[rsp+0x8]
    0x2757e7e: call   1e8d0a0 <GameCore::Cache::Game::GreatPeople::Values::~Values()@plt>
    0x2757e83: mov    rdi,rbx
    0x2757e86: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2757e40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::GreatPeople::Values
// XP2 pending 0x2758140
GameCore::Cache::Game::GreatPeople::Values::Values() {
    /* XP2 assembly
    0x2758140: push   r14
    0x2758142: push   rbx
    0x2758143: push   rax
    0x2758144: mov    rbx,rdi
    0x2758147: call   1ea2680 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::vector()@plt>
    0x275814c: lea    rdi,[rbx+0x20]
    0x2758150: call   1ea2680 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::vector()@plt>
    0x2758155: add    rsp,0x8
    0x2758159: pop    rbx
    0x275815a: pop    r14
    0x275815c: ret
    0x275815d: mov    r14,rax
    0x2758160: mov    rdi,rbx
    0x2758163: call   1e24850 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::~vector()@plt>
    0x2758168: mov    rdi,r14
    0x275816b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2758140";
}
// XP2 pending 0x2758170
GameCore::Cache::Game::GreatPeople::Values::~Values() {
    /* XP2 assembly
    0x2758170: push   rbx
    0x2758171: mov    rbx,rdi
    0x2758174: lea    rdi,[rbx+0x20]
    0x2758178: call   1e24850 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::~vector()@plt>
    0x275817d: mov    rdi,rbx
    0x2758180: pop    rbx
    0x2758181: jmp    1e24850 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2758170";
}
// XP2 pending 0x2757e90
bool GameCore::Cache::Game::GreatPeople::Values::operator==(const GameCore::Cache::Game::GreatPeople::Values & rhs) const {
    /* XP2 assembly
    0x2757e90: push   rbp
    0x2757e91: push   r15
    0x2757e93: push   r14
    0x2757e95: push   r13
    0x2757e97: push   r12
    0x2757e99: push   rbx
    0x2757e9a: push   rax
    0x2757e9b: mov    r12,rsi
    0x2757e9e: mov    r13,rdi
    0x2757ea1: call   1e1a0c0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::size() const@plt>
    0x2757ea6: mov    ebp,eax
    0x2757ea8: mov    rdi,r12
    0x2757eab: call   1e1a0c0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::size() const@plt>
    0x2757eb0: cmp    ebp,eax
    0x2757eb2: jne    2757f77
    0x2757eb8: lea    r15,[r13+0x20]
    0x2757ebc: mov    rdi,r15
    0x2757ebf: call   1e1a0c0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::size() const@plt>
    0x2757ec4: mov    ebp,eax
    0x2757ec6: lea    r14,[r12+0x20]
    0x2757ecb: mov    rdi,r14
    0x2757ece: call   1e1a0c0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::size() const@plt>
    0x2757ed3: cmp    ebp,eax
    0x2757ed5: jne    2757f77
    0x2757edb: mov    rdi,r13
    0x2757ede: call   1e1a0c0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::size() const@plt>
    0x2757ee3: test   eax,eax
    0x2757ee5: je     2757f25
    0x2757ee7: xor    ebp,ebp
    0x2757ee9: nop    DWORD PTR [rax+0x0]
    0x2757ef0: mov    rdi,r13
    0x2757ef3: mov    esi,ebp
    0x2757ef5: call   1e639a0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2757efa: mov    rbx,rax
    0x2757efd: mov    rdi,r12
    0x2757f00: mov    esi,ebp
    0x2757f02: call   1e639a0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2757f07: mov    rdi,rbx
    0x2757f0a: mov    rsi,rax
    0x2757f0d: call   1ea8b70 <GameCore::GameGreatPeople::Reflection::TimelineEntry1::operator!=(GameCore::GameGreatPeople::Reflection::TimelineEntry1 const&) const@plt>
    0x2757f12: test   al,al
    0x2757f14: jne    2757f77
    0x2757f16: add    ebp,0x1
    0x2757f19: mov    rdi,r13
    0x2757f1c: call   1e1a0c0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::size() const@plt>
    0x2757f21: cmp    ebp,eax
    0x2757f23: jb     2757ef0
    0x2757f25: mov    rdi,r15
    0x2757f28: call   1e1a0c0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::size() const@plt>
    0x2757f2d: mov    r12b,0x1
    0x2757f30: test   eax,eax
    0x2757f32: je     2757f7a
    0x2757f34: xor    ebp,ebp
    0x2757f36: cs nop WORD PTR [rax+rax*1+0x0]
    0x2757f40: mov    rdi,r15
    0x2757f43: mov    esi,ebp
    0x2757f45: call   1e639a0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2757f4a: mov    rbx,rax
    0x2757f4d: mov    rdi,r14
    0x2757f50: mov    esi,ebp
    0x2757f52: call   1e639a0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2757f57: mov    rdi,rbx
    0x2757f5a: mov    rsi,rax
    0x2757f5d: call   1ea8b70 <GameCore::GameGreatPeople::Reflection::TimelineEntry1::operator!=(GameCore::GameGreatPeople::Reflection::TimelineEntry1 const&) const@plt>
    0x2757f62: test   al,al
    0x2757f64: jne    2757f77
    0x2757f66: add    ebp,0x1
    0x2757f69: mov    rdi,r15
    0x2757f6c: call   1e1a0c0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::size() const@plt>
    0x2757f71: cmp    ebp,eax
    0x2757f73: jb     2757f40
    0x2757f75: jmp    2757f7a
    0x2757f77: xor    r12d,r12d
    0x2757f7a: mov    eax,r12d
    0x2757f7d: add    rsp,0x8
    0x2757f81: pop    rbx
    0x2757f82: pop    r12
    0x2757f84: pop    r13
    0x2757f86: pop    r14
    0x2757f88: pop    r15
    0x2757f8a: pop    rbp
    0x2757f8b: ret
    */
    throw "TODO: reconstruct 0x2757e90";
}
#endif // XP2 scaffold
