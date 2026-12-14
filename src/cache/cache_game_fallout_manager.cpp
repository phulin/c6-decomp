
#if 0 // XP2 scaffold
// GameCore::Cache::Game::Fallout::Manager
// XP2 pending 0x27520d0
GameCore::Cache::Game::Fallout::Manager::Manager() {
    /* XP2 assembly
    0x27520d0: add    rdi,0x8
    0x27520d4: jmp    1e9cd40 <GameCore::Cache::Game::Fallout::Manager::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27520d0";
}
// XP2 pending 0x27520e0
GameCore::Cache::Game::Fallout::Manager::~Manager() {
    /* XP2 assembly
    0x27520e0: add    rdi,0x8
    0x27520e4: jmp    1f79620 <GameCore::Cache::Game::Fallout::Manager::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27520e0";
}
// XP2 pending 0x27520f0
void GameCore::Cache::Game::Fallout::Manager::Initialize(const GameCore::Game::Fallout::Manager * pkParent) {
    /* XP2 assembly
    0x27520f0: mov    QWORD PTR [rdi],rsi
    0x27520f3: xor    edx,edx
    0x27520f5: xor    ecx,ecx
    0x27520f7: jmp    1e3aea0 <GameCore::Cache::Game::Fallout::Manager::Update(GameCore::Game::Fallout::Manager const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27520f0";
}
// XP2 pending 0x2752110
void GameCore::Cache::Game::Fallout::Manager::Uninitialize() {
    /* XP2 assembly
    0x2752110: push   rbx
    0x2752111: mov    rbx,rdi
    0x2752114: lea    rdi,[rbx+0x8]
    0x2752118: call   1ed8160 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::clear()@plt>
    0x275211d: add    rbx,0x30
    0x2752121: mov    rdi,rbx
    0x2752124: pop    rbx
    0x2752125: jmp    1edcb00 <eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2752110";
}
// XP2 pending 0x2752100
void GameCore::Cache::Game::Fallout::Manager::Update(const GameCore::Game::Fallout::Manager * pkParent, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2752100: lea    rax,[rdi+0x8]
    0x2752104: mov    rdi,rsi
    0x2752107: mov    rsi,rax
    0x275210a: jmp    1e9f6a0 <GameCore::Cache::Game::Fallout::Manager::Fill(GameCore::Game::Fallout::Manager const*, GameCore::Cache::Game::Fallout::Manager::Values&)@plt>
    */
    throw "TODO: reconstruct 0x2752100";
}
// XP2 pending 0x2752190
void GameCore::Cache::Game::Fallout::Manager::UpdateFallout(const GameCore::Cache::Game::Fallout::EventStream::FalloutEntry & kEventEntry) {
    /* XP2 assembly
    0x2752190: push   rbp
    0x2752191: push   r14
    0x2752193: push   rbx
    0x2752194: mov    r14,rsi
    0x2752197: mov    rbx,rdi
    0x275219a: mov    ebp,DWORD PTR [r14]
    0x275219d: add    rbx,0x8
    0x27521a1: mov    rdi,rbx
    0x27521a4: call   1ec8840 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::size() const@plt>
    0x27521a9: cmp    ebp,eax
    0x27521ab: jae    27521d1
    0x27521ad: mov    esi,DWORD PTR [r14]
    0x27521b0: mov    ebp,DWORD PTR [r14+0x4]
    0x27521b4: mov    rdi,rbx
    0x27521b7: call   1ed05e0 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::operator[](unsigned int)@plt>
    0x27521bc: mov    DWORD PTR [rax],ebp
    0x27521be: mov    bpl,BYTE PTR [r14+0x8]
    0x27521c2: mov    esi,DWORD PTR [r14]
    0x27521c5: mov    rdi,rbx
    0x27521c8: call   1ed05e0 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::operator[](unsigned int)@plt>
    0x27521cd: mov    BYTE PTR [rax+0x4],bpl
    0x27521d1: pop    rbx
    0x27521d2: pop    r14
    0x27521d4: pop    rbp
    0x27521d5: ret
    */
    throw "TODO: reconstruct 0x2752190";
}
// XP2 pending 0x27521e0
void GameCore::Cache::Game::Fallout::Manager::UpdateReactor(const GameCore::Cache::Game::Fallout::EventStream::ReactorEntry & kEventEntry) {
    /* XP2 assembly
    0x27521e0: push   rbp
    0x27521e1: push   rbx
    0x27521e2: push   rax
    0x27521e3: mov    rbx,rdi
    0x27521e6: mov    ebp,DWORD PTR [rsi]
    0x27521e8: lea    rdi,[rbx+0x8]
    0x27521ec: call   1ec8840 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::size() const@plt>
    0x27521f1: cmp    ebp,eax
    0x27521f3: jae    275220f
    0x27521f5: call   1f8ec00 <GameCore::Game::Fallout::Manager::GetInstance()@plt>
    0x27521fa: add    rbx,0x30
    0x27521fe: mov    rdi,rax
    0x2752201: mov    rsi,rbx
    0x2752204: add    rsp,0x8
    0x2752208: pop    rbx
    0x2752209: pop    rbp
    0x275220a: jmp    1e2c440 <GameCore::Game::Fallout::Manager::GetReactorData(eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>&) const@plt>
    0x275220f: add    rsp,0x8
    0x2752213: pop    rbx
    0x2752214: pop    rbp
    0x2752215: ret
    */
    throw "TODO: reconstruct 0x27521e0";
}
// XP2 pending 0x2752130
void GameCore::Cache::Game::Fallout::Manager::Fill(const GameCore::Game::Fallout::Manager * pkFallout, GameCore::Cache::Game::Fallout::Manager::Values & kValues) {
    /* XP2 assembly
    0x2752130: push   rbp
    0x2752131: push   r14
    0x2752133: push   rbx
    0x2752134: mov    rbx,rsi
    0x2752137: mov    r14,rdi
    0x275213a: lea    rdi,[r14+0xc0]
    0x2752141: call   1ec8840 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::size() const@plt>
    0x2752146: mov    ebp,eax
    0x2752148: mov    rdi,rbx
    0x275214b: mov    esi,ebp
    0x275214d: call   1f74bb0 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::resize(unsigned int)@plt>
    0x2752152: mov    rdi,rbx
    0x2752155: call   1f4d8c0 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::data()@plt>
    0x275215a: mov    rdi,r14
    0x275215d: mov    rsi,rax
    0x2752160: mov    edx,ebp
    0x2752162: call   1e5d110 <GameCore::Game::Fallout::Manager::GetFalloutData(GameCore::Game::Fallout::Instance*, unsigned int) const@plt>
    0x2752167: mov    rdi,r14
    0x275216a: call   1e98d80 <GameCore::Game::Fallout::Manager::GetFalloutDamageOverride() const@plt>
    0x275216f: mov    DWORD PTR [rbx+0x20],eax
    0x2752172: add    rbx,0x28
    0x2752176: mov    rdi,r14
    0x2752179: mov    rsi,rbx
    0x275217c: pop    rbx
    0x275217d: pop    r14
    0x275217f: pop    rbp
    0x2752180: jmp    1e2c440 <GameCore::Game::Fallout::Manager::GetReactorData(eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>&) const@plt>
    */
    throw "TODO: reconstruct 0x2752130";
}
// XP2 pending 0x2752220
int GameCore::Cache::Game::Fallout::Manager::GetFalloutTurnsRemaining(int iPlotID) {
    /* XP2 assembly
    0x2752220: push   rbp
    0x2752221: push   rbx
    0x2752222: push   rax
    0x2752223: mov    ebp,esi
    0x2752225: mov    rbx,rdi
    0x2752228: add    rbx,0x8
    0x275222c: mov    rdi,rbx
    0x275222f: call   1ec8840 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::size() const@plt>
    0x2752234: mov    ecx,eax
    0x2752236: xor    eax,eax
    0x2752238: cmp    ecx,ebp
    0x275223a: jle    2752248
    0x275223c: mov    rdi,rbx
    0x275223f: mov    esi,ebp
    0x2752241: call   1ed05e0 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::operator[](unsigned int)@plt>
    0x2752246: mov    eax,DWORD PTR [rax]
    0x2752248: add    rsp,0x8
    0x275224c: pop    rbx
    0x275224d: pop    rbp
    0x275224e: ret
    */
    throw "TODO: reconstruct 0x2752220";
}
// XP2 pending 0x2752250
bool GameCore::Cache::Game::Fallout::Manager::HasFallout(int iPlotID) {
    /* XP2 assembly
    0x2752250: push   rbp
    0x2752251: push   rbx
    0x2752252: push   rax
    0x2752253: mov    ebp,esi
    0x2752255: mov    rbx,rdi
    0x2752258: add    rbx,0x8
    0x275225c: mov    rdi,rbx
    0x275225f: call   1ec8840 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::size() const@plt>
    0x2752264: cmp    eax,ebp
    0x2752266: jle    275227a
    0x2752268: mov    rdi,rbx
    0x275226b: mov    esi,ebp
    0x275226d: call   1ed05e0 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::operator[](unsigned int)@plt>
    0x2752272: cmp    DWORD PTR [rax],0x0
    0x2752275: setg   al
    0x2752278: jmp    275227c
    0x275227a: xor    eax,eax
    0x275227c: add    rsp,0x8
    0x2752280: pop    rbx
    0x2752281: pop    rbp
    0x2752282: ret
    */
    throw "TODO: reconstruct 0x2752250";
}
// XP2 pending 0x2752290
bool GameCore::Cache::Game::Fallout::Manager::GetFalloutPreventsWork(int iPlotID) {
    /* XP2 assembly
    0x2752290: push   rbp
    0x2752291: push   rbx
    0x2752292: push   rax
    0x2752293: mov    ebp,esi
    0x2752295: mov    rbx,rdi
    0x2752298: add    rbx,0x8
    0x275229c: mov    rdi,rbx
    0x275229f: call   1ec8840 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::size() const@plt>
    0x27522a4: cmp    eax,ebp
    0x27522a6: jle    27522bb
    0x27522a8: mov    rdi,rbx
    0x27522ab: mov    esi,ebp
    0x27522ad: call   1ed05e0 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::operator[](unsigned int)@plt>
    0x27522b2: cmp    BYTE PTR [rax+0x4],0x0
    0x27522b6: setne  al
    0x27522b9: jmp    27522bd
    0x27522bb: xor    eax,eax
    0x27522bd: add    rsp,0x8
    0x27522c1: pop    rbx
    0x27522c2: pop    rbp
    0x27522c3: ret
    */
    throw "TODO: reconstruct 0x2752290";
}
// XP2 pending 0x2786ab0
int GameCore::Cache::Game::Fallout::Manager::GetFalloutDamageOverride() const {
    /* XP2 assembly
    0x2786ab0: mov    eax,DWORD PTR [rdi+0x28]
    0x2786ab3: ret
    */
    throw "TODO: reconstruct 0x2786ab0";
}
// XP2 pending 0x27522d0
int GameCore::Cache::Game::Fallout::Manager::GetReactorAge(int iPlotIndex) {
    /* XP2 assembly
    0x27522d0: push   rbp
    0x27522d1: push   r15
    0x27522d3: push   r14
    0x27522d5: push   rbx
    0x27522d6: push   rax
    0x27522d7: mov    r15d,esi
    0x27522da: mov    rbx,rdi
    0x27522dd: xor    r14d,r14d
    0x27522e0: test   r15d,r15d
    0x27522e3: js     275231b
    0x27522e5: add    rbx,0x30
    0x27522e9: mov    rdi,rbx
    0x27522ec: call   1ea7820 <eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>::begin()@plt>
    0x27522f1: mov    rbp,rax
    0x27522f4: jmp    2752304
    0x27522f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2752300: add    rbp,0x10
    0x2752304: mov    rdi,rbx
    0x2752307: call   1f205d0 <eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>::end()@plt>
    0x275230c: cmp    rbp,rax
    0x275230f: je     275231b
    0x2752311: cmp    DWORD PTR [rbp+0x0],r15d
    0x2752315: jne    2752300
    0x2752317: mov    r14d,DWORD PTR [rbp+0x8]
    0x275231b: mov    eax,r14d
    0x275231e: add    rsp,0x8
    0x2752322: pop    rbx
    0x2752323: pop    r14
    0x2752325: pop    r15
    0x2752327: pop    rbp
    0x2752328: ret
    */
    throw "TODO: reconstruct 0x27522d0";
}
// XP2 pending 0x2752330
int GameCore::Cache::Game::Fallout::Manager::GetReactorAge(const GameCore::Cache::City::Instance * pkCity) {
    /* XP2 assembly
    0x2752330: push   r15
    0x2752332: push   r14
    0x2752334: push   r13
    0x2752336: push   r12
    0x2752338: push   rbx
    0x2752339: mov    r14,rdi
    0x275233c: test   rsi,rsi
    0x275233f: je     27523ba
    0x2752341: mov    rdi,rsi
    0x2752344: call   1f15690 <GameCore::Cache::City::Instance::GetBuildings() const@plt>
    0x2752349: mov    r15,rax
    0x275234c: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2752351: mov    r12,rax
    0x2752354: mov    rdi,r12
    0x2752357: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x275235c: mov    rbx,rax
    0x275235f: mov    rdi,r12
    0x2752362: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2752367: mov    r12,rax
    0x275236a: cmp    rbx,r12
    0x275236d: je     27523ba
    0x275236f: nop
    0x2752370: call   1f20d10 <GameCore::Definitions::GetBuilding_XP2Definitions()@plt>
    0x2752375: mov    r13,rax
    0x2752378: mov    rdi,QWORD PTR [rbx]
    0x275237b: call   1f3e390 <GameCore::Definition::Building::GetTypeHash() const@plt>
    0x2752380: mov    rdi,r13
    0x2752383: mov    esi,eax
    0x2752385: call   1ef6f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::Find(unsigned int) const@plt>
    0x275238a: test   rax,rax
    0x275238d: je     27523b1
    0x275238f: mov    rdi,rax
    0x2752392: call   1efbf20 <GameCore::Definition::Building_XP2::IsNuclearReactor() const@plt>
    0x2752397: test   al,al
    0x2752399: je     27523b1
    0x275239b: mov    rdi,QWORD PTR [rbx]
    0x275239e: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x27523a3: mov    rdi,r15
    0x27523a6: mov    esi,eax
    0x27523a8: call   1e10230 <GameCore::Cache::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const@plt>
    0x27523ad: test   eax,eax
    0x27523af: jns    27523c6
    0x27523b1: add    rbx,0x8
    0x27523b5: cmp    r12,rbx
    0x27523b8: jne    2752370
    0x27523ba: xor    eax,eax
    0x27523bc: pop    rbx
    0x27523bd: pop    r12
    0x27523bf: pop    r13
    0x27523c1: pop    r14
    0x27523c3: pop    r15
    0x27523c5: ret
    0x27523c6: mov    rdi,r14
    0x27523c9: mov    esi,eax
    0x27523cb: pop    rbx
    0x27523cc: pop    r12
    0x27523ce: pop    r13
    0x27523d0: pop    r14
    0x27523d2: pop    r15
    0x27523d4: jmp    1e971d0 <GameCore::Cache::Game::Fallout::Manager::GetReactorAge(int)@plt>
    */
    throw "TODO: reconstruct 0x2752330";
}
// XP2 pending 0x27523e0
int GameCore::Cache::Game::Fallout::Manager::GetReactorAccidentThreshold(const GameCore::Cache::City::Instance * pkCity) {
    /* XP2 assembly
    0x27523e0: push   rbp
    0x27523e1: push   r15
    0x27523e3: push   r14
    0x27523e5: push   r13
    0x27523e7: push   r12
    0x27523e9: push   rbx
    0x27523ea: push   rax
    0x27523eb: mov    r12,rdi
    0x27523ee: xor    r15d,r15d
    0x27523f1: test   rsi,rsi
    0x27523f4: je     2752541
    0x27523fa: mov    rdi,rsi
    0x27523fd: call   1f15690 <GameCore::Cache::City::Instance::GetBuildings() const@plt>
    0x2752402: mov    r14,rax
    0x2752405: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x275240a: mov    rbx,rax
    0x275240d: mov    rdi,rbx
    0x2752410: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x2752415: mov    rbp,rax
    0x2752418: mov    rdi,rbx
    0x275241b: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2752420: mov    r13,rax
    0x2752423: cmp    rbp,r13
    0x2752426: je     2752541
    0x275242c: nop    DWORD PTR [rax+0x0]
    0x2752430: call   1f20d10 <GameCore::Definitions::GetBuilding_XP2Definitions()@plt>
    0x2752435: mov    rbx,rax
    0x2752438: mov    rdi,QWORD PTR [rbp+0x0]
    0x275243c: call   1f3e390 <GameCore::Definition::Building::GetTypeHash() const@plt>
    0x2752441: mov    rdi,rbx
    0x2752444: mov    esi,eax
    0x2752446: call   1ef6f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::Find(unsigned int) const@plt>
    0x275244b: test   rax,rax
    0x275244e: je     275245c
    0x2752450: mov    rdi,rax
    0x2752453: call   1efbf20 <GameCore::Definition::Building_XP2::IsNuclearReactor() const@plt>
    0x2752458: test   al,al
    0x275245a: jne    275246a
    0x275245c: add    rbp,0x8
    0x2752460: cmp    r13,rbp
    0x2752463: jne    2752430
    0x2752465: jmp    2752541
    0x275246a: mov    rdi,QWORD PTR [rbp+0x0]
    0x275246e: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x2752473: mov    rdi,r14
    0x2752476: mov    esi,eax
    0x2752478: call   1e10230 <GameCore::Cache::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const@plt>
    0x275247d: mov    ebx,eax
    0x275247f: test   ebx,ebx
    0x2752481: js     2752541
    0x2752487: add    r12,0x30
    0x275248b: mov    rdi,r12
    0x275248e: call   1ea7820 <eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>::begin()@plt>
    0x2752493: mov    rbp,rax
    0x2752496: jmp    27524a4
    0x2752498: nop    DWORD PTR [rax+rax*1+0x0]
    0x27524a0: add    rbp,0x10
    0x27524a4: mov    rdi,r12
    0x27524a7: call   1f205d0 <eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>::end()@plt>
    0x27524ac: cmp    rbp,rax
    0x27524af: je     2752541
    0x27524b5: cmp    DWORD PTR [rbp+0x0],ebx
    0x27524b8: jne    27524a0
    0x27524ba: mov    r13d,DWORD PTR [rbp+0x8]
    0x27524be: test   r13d,r13d
    0x27524c1: jle    2752541
    0x27524c7: call   1f9baa0 <GameCore::Definitions::GetRandomEventDefinitions()@plt>
    0x27524cc: mov    rbp,rax
    0x27524cf: mov    rdi,rbp
    0x27524d2: call   1ecdc20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::begin() const@plt>
    0x27524d7: mov    rbx,rax
    0x27524da: mov    rdi,rbp
    0x27524dd: call   1e15020 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::end() const@plt>
    0x27524e2: mov    r14,rax
    0x27524e5: cmp    rbx,r14
    0x27524e8: je     2752541
    0x27524ea: xor    r15d,r15d
    0x27524ed: nop    DWORD PTR [rax]
    0x27524f0: mov    rbp,QWORD PTR [rbx]
    0x27524f3: mov    rdi,rbp
    0x27524f6: call   1e23620 <GameCore::Definition::RandomEvent::GetEffectOperatorTypeHash() const@plt>
    0x27524fb: cmp    eax,0x3965526f
    0x2752500: jne    2752538
    0x2752502: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2752507: mov    r12,rax
    0x275250a: mov    rdi,rbp
    0x275250d: call   1f51100 <GameCore::Definition::RandomEvent::GetMinTurnAtRisk() const@plt>
    0x2752512: mov    rdi,r12
    0x2752515: mov    esi,eax
    0x2752517: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x275251c: mov    rdi,rbp
    0x275251f: call   1f51100 <GameCore::Definition::RandomEvent::GetMinTurnAtRisk() const@plt>
    0x2752524: cmp    r13d,eax
    0x2752527: jl     2752538
    0x2752529: mov    rdi,rbp
    0x275252c: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2752531: mov    r15d,eax
    0x2752534: add    r15d,0x1
    0x2752538: add    rbx,0x8
    0x275253c: cmp    r14,rbx
    0x275253f: jne    27524f0
    0x2752541: mov    eax,r15d
    0x2752544: add    rsp,0x8
    0x2752548: pop    rbx
    0x2752549: pop    r12
    0x275254b: pop    r13
    0x275254d: pop    r14
    0x275254f: pop    r15
    0x2752551: pop    rbp
    0x2752552: ret
    */
    throw "TODO: reconstruct 0x27523e0";
}
// XP2 pending 0x2812660
int GameCore::Cache::Game::Fallout::Manager::GetReactorCount() const {
    /* XP2 assembly
    0x2812660: add    rdi,0x30
    0x2812664: jmp    1e1f510 <eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2812660";
}
// XP2 pending 0x2752560
const GameCore::Cache::Game::Fallout::NuclearReactors * GameCore::Cache::Game::Fallout::Manager::GetReactorByIndex(int iIndex) const {
    /* XP2 assembly
    0x2752560: push   rbp
    0x2752561: push   rbx
    0x2752562: push   rax
    0x2752563: mov    ebp,esi
    0x2752565: mov    rbx,rdi
    0x2752568: add    rbx,0x30
    0x275256c: mov    rdi,rbx
    0x275256f: call   1e1f510 <eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>::size() const@plt>
    0x2752574: cmp    eax,ebp
    0x2752576: jbe    2752584
    0x2752578: mov    rdi,rbx
    0x275257b: mov    esi,ebp
    0x275257d: call   1f1adf0 <eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2752582: jmp    2752586
    0x2752584: xor    eax,eax
    0x2752586: add    rsp,0x8
    0x275258a: pop    rbx
    0x275258b: pop    rbp
    0x275258c: ret
    */
    throw "TODO: reconstruct 0x2752560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Fallout::Manager::Values
// XP2 pending 0x2752590
GameCore::Cache::Game::Fallout::Manager::Values::Values() {
    /* XP2 assembly
    0x2752590: push   r14
    0x2752592: push   rbx
    0x2752593: push   rax
    0x2752594: mov    rbx,rdi
    0x2752597: call   1f3b0b0 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::vector()@plt>
    0x275259c: lea    rdi,[rbx+0x28]
    0x27525a0: call   1ef6ae0 <eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>::vector()@plt>
    0x27525a5: add    rsp,0x8
    0x27525a9: pop    rbx
    0x27525aa: pop    r14
    0x27525ac: ret
    0x27525ad: mov    r14,rax
    0x27525b0: mov    rdi,rbx
    0x27525b3: call   1e49d90 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::~vector()@plt>
    0x27525b8: mov    rdi,r14
    0x27525bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2752590";
}
// XP2 pending 0x27525c0
GameCore::Cache::Game::Fallout::Manager::Values::~Values() {
    /* XP2 assembly
    0x27525c0: push   rbx
    0x27525c1: mov    rbx,rdi
    0x27525c4: lea    rdi,[rbx+0x28]
    0x27525c8: call   1e65c60 <eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>::~vector()@plt>
    0x27525cd: mov    rdi,rbx
    0x27525d0: pop    rbx
    0x27525d1: jmp    1e49d90 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x27525c0";
}
#endif // XP2 scaffold
