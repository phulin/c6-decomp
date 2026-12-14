
#if 0 // XP2 scaffold
// GameCore::Cache::City::Buildings
// XP2 pending 0x271b290
GameCore::Cache::City::Buildings::~Buildings() {
    /* XP2 assembly
    0x271b290: add    rdi,0x8
    0x271b294: jmp    1e115f0 <GameCore::Cache::City::Buildings::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x271b290";
}
// XP2 pending 0x270dcd0
GameCore::Cache::City::Buildings::Buildings(GameCore::Cache::City::Instance * pkParent) {
    /* XP2 assembly
    0x270dcd0: mov    QWORD PTR [rdi],rsi
    0x270dcd3: add    rdi,0x8
    0x270dcd7: jmp    1f125a0 <GameCore::Cache::City::Buildings::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x270dcd0";
}
// XP2 pending 0x270dce0
void GameCore::Cache::City::Buildings::Initialize(const GameCore::City::Buildings * pkCityBuildings, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x270dce0: xor    edx,edx
    0x270dce2: xor    ecx,ecx
    0x270dce4: jmp    1e52340 <GameCore::Cache::City::Buildings::Update(GameCore::City::Buildings const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x270dce0";
}
// XP2 pending 0x270dcf0
void GameCore::Cache::City::Buildings::Update(const GameCore::City::Buildings * pkCityBuildings, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x270dcf0: push   r14
    0x270dcf2: push   rbx
    0x270dcf3: push   rax
    0x270dcf4: mov    r14,rsi
    0x270dcf7: mov    rbx,rdi
    0x270dcfa: test   ecx,ecx
    0x270dcfc: je     270dd06
    0x270dcfe: mov    rdi,r14
    0x270dd01: call   1e62250 <GameCore::Cache::City::Buildings::Check(GameCore::City::Buildings const*, GameCore::Cache::City::Buildings::Values const&)@plt>
    0x270dd06: add    rbx,0x8
    0x270dd0a: mov    rdi,r14
    0x270dd0d: mov    rsi,rbx
    0x270dd10: add    rsp,0x8
    0x270dd14: pop    rbx
    0x270dd15: pop    r14
    0x270dd17: jmp    1f03920 <GameCore::Cache::City::Buildings::Fill(GameCore::City::Buildings const*, GameCore::Cache::City::Buildings::Values&)@plt>
    */
    throw "TODO: reconstruct 0x270dcf0";
}
// XP2 pending 0x270de00
void GameCore::Cache::City::Buildings::Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x270de00: push   r14
    0x270de02: push   rbx
    0x270de03: push   rax
    0x270de04: mov    r14,rsi
    0x270de07: mov    rbx,rdi
    0x270de0a: lea    rsi,[r14+0x28]
    0x270de0e: lea    rdi,[rbx+0x28]
    0x270de12: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270de17: add    r14,0x10
    0x270de1b: add    rbx,0x10
    0x270de1f: mov    rdi,rbx
    0x270de22: mov    rsi,r14
    0x270de25: add    rsp,0x8
    0x270de29: pop    rbx
    0x270de2a: pop    r14
    0x270de2c: jmp    1e699a0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    throw "TODO: reconstruct 0x270de00";
}
// XP2 pending 0x270de40
GameCore::Cache::City::Instance * GameCore::Cache::City::Buildings::GetCity() const {
    /* XP2 assembly
    0x270de40: mov    rax,QWORD PTR [rdi]
    0x270de43: ret
    */
    throw "TODO: reconstruct 0x270de40";
}
// XP2 pending 0x270de50
bool GameCore::Cache::City::Buildings::HasBuilding(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270de50: push   rbp
    0x270de51: push   rbx
    0x270de52: push   rax
    0x270de53: mov    rbx,rdi
    0x270de56: mov    edi,esi
    0x270de58: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270de5d: mov    ebp,eax
    0x270de5f: add    rbx,0x10
    0x270de63: mov    rdi,rbx
    0x270de66: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270de6b: cmp    ebp,eax
    0x270de6d: jae    270de83
    0x270de6f: movsxd rsi,ebp
    0x270de72: mov    rdi,rbx
    0x270de75: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270de7a: cmp    WORD PTR [rax],0x0
    0x270de7e: setns  al
    0x270de81: jmp    270de85
    0x270de83: xor    eax,eax
    0x270de85: add    rsp,0x8
    0x270de89: pop    rbx
    0x270de8a: pop    rbp
    0x270de8b: ret
    */
    throw "TODO: reconstruct 0x270de50";
}
// XP2 pending 0x270de90
int GameCore::Cache::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270de90: push   rbp
    0x270de91: push   rbx
    0x270de92: push   rax
    0x270de93: mov    rbx,rdi
    0x270de96: mov    edi,esi
    0x270de98: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270de9d: mov    ebp,eax
    0x270de9f: add    rbx,0x10
    0x270dea3: mov    rdi,rbx
    0x270dea6: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270deab: mov    ecx,eax
    0x270dead: mov    eax,0xffffffff
    0x270deb2: cmp    ebp,ecx
    0x270deb4: jae    270dec4
    0x270deb6: movsxd rsi,ebp
    0x270deb9: mov    rdi,rbx
    0x270debc: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270dec1: movsx  eax,WORD PTR [rax]
    0x270dec4: add    rsp,0x8
    0x270dec8: pop    rbx
    0x270dec9: pop    rbp
    0x270deca: ret
    */
    throw "TODO: reconstruct 0x270de90";
}
// XP2 pending 0x270ded0
int GameCore::Cache::City::Buildings::GetNumBuildingsAtLocation(int iPlotIndex) const {
    /* XP2 assembly
    0x270ded0: push   rbp
    0x270ded1: push   r14
    0x270ded3: push   rbx
    0x270ded4: mov    ebp,esi
    0x270ded6: mov    r14,rdi
    0x270ded9: add    r14,0x10
    0x270dedd: mov    rdi,r14
    0x270dee0: call   1e5c080 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x270dee5: mov    rbx,rax
    0x270dee8: mov    rdi,r14
    0x270deeb: call   1eca790 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x270def0: xor    ecx,ecx
    0x270def2: cmp    rbx,rax
    0x270def5: je     270df16
    0x270def7: nop    WORD PTR [rax+rax*1+0x0]
    0x270df00: movsx  edx,WORD PTR [rbx]
    0x270df03: xor    esi,esi
    0x270df05: cmp    edx,ebp
    0x270df07: sete   sil
    0x270df0b: add    ecx,esi
    0x270df0d: add    rbx,0x2
    0x270df11: cmp    rax,rbx
    0x270df14: jne    270df00
    0x270df16: mov    eax,ecx
    0x270df18: pop    rbx
    0x270df19: pop    r14
    0x270df1b: pop    rbp
    0x270df1c: ret
    */
    throw "TODO: reconstruct 0x270ded0";
}
// XP2 pending 0x270df20
void GameCore::Cache::City::Buildings::GetBuildingsAtLocation(int iPlotIndex, GameCore::Cache::City::Buildings::BuildingTypeArray & kBuildings) const {
    /* XP2 assembly
    0x270df20: push   rbp
    0x270df21: push   r15
    0x270df23: push   r14
    0x270df25: push   r13
    0x270df27: push   r12
    0x270df29: push   rbx
    0x270df2a: push   rax
    0x270df2b: mov    r14,rdx
    0x270df2e: mov    r15d,esi
    0x270df31: mov    rbp,rdi
    0x270df34: add    rbp,0x10
    0x270df38: mov    rdi,rbp
    0x270df3b: call   1e5c080 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x270df40: mov    r13,rax
    0x270df43: mov    rdi,rbp
    0x270df46: call   1eca790 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x270df4b: mov    rbp,rax
    0x270df4e: cmp    r13,rbp
    0x270df51: je     270df84
    0x270df53: sub    rbp,r13
    0x270df56: xor    ebx,ebx
    0x270df58: lea    r12,[rsp+0x4]
    0x270df5d: nop    DWORD PTR [rax]
    0x270df60: movsx  eax,WORD PTR [r13+rbx*2+0x0]
    0x270df66: cmp    eax,r15d
    0x270df69: jne    270df7a
    0x270df6b: mov    DWORD PTR [rsp+0x4],ebx
    0x270df6f: mov    rdi,r14
    0x270df72: mov    rsi,r12
    0x270df75: call   1e01730 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::BuildingTypes&&)@plt>
    0x270df7a: add    rbx,0x1
    0x270df7e: add    rbp,0xfffffffffffffffe
    0x270df82: jne    270df60
    0x270df84: add    rsp,0x8
    0x270df88: pop    rbx
    0x270df89: pop    r12
    0x270df8b: pop    r13
    0x270df8d: pop    r14
    0x270df8f: pop    r15
    0x270df91: pop    rbp
    0x270df92: ret
    */
    throw "TODO: reconstruct 0x270df20";
}
// XP2 pending 0x270dfa0
bool GameCore::Cache::City::Buildings::IsPillaged(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270dfa0: push   rbp
    0x270dfa1: push   rbx
    0x270dfa2: push   rax
    0x270dfa3: mov    rbx,rdi
    0x270dfa6: mov    edi,esi
    0x270dfa8: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270dfad: mov    ebp,eax
    0x270dfaf: lea    rdi,[rbx+0x10]
    0x270dfb3: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270dfb8: cmp    ebp,eax
    0x270dfba: jae    270dfd3
    0x270dfbc: add    rbx,0x28
    0x270dfc0: movsxd rsi,ebp
    0x270dfc3: mov    rdi,rbx
    0x270dfc6: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270dfcb: cmp    BYTE PTR [rax],0x0
    0x270dfce: setne  al
    0x270dfd1: jmp    270dfd5
    0x270dfd3: xor    eax,eax
    0x270dfd5: add    rsp,0x8
    0x270dfd9: pop    rbx
    0x270dfda: pop    rbp
    0x270dfdb: ret
    */
    throw "TODO: reconstruct 0x270dfa0";
}
// XP2 pending 0x270dfe0
int GameCore::Cache::City::Buildings::GetNumGreatWorkSlots(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270dfe0: push   rbp
    0x270dfe1: push   r14
    0x270dfe3: push   rbx
    0x270dfe4: sub    rsp,0x10
    0x270dfe8: mov    rbx,rdi
    0x270dfeb: mov    edi,esi
    0x270dfed: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270dff2: mov    r14d,eax
    0x270dff5: mov    rdi,QWORD PTR [rbx]
    0x270dff8: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x270dffd: mov    edi,eax
    0x270dfff: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x270e004: mov    rdi,rax
    0x270e007: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x270e00c: mov    rbp,rax
    0x270e00f: mov    rsi,QWORD PTR [rbx]
    0x270e012: lea    rbx,[rsp+0x8]
    0x270e017: mov    rdi,rbx
    0x270e01a: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270e01f: mov    rdi,rbx
    0x270e022: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x270e027: mov    rdi,rbp
    0x270e02a: mov    esi,eax
    0x270e02c: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x270e031: test   rax,rax
    0x270e034: je     270e04b
    0x270e036: mov    rdi,rax
    0x270e039: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x270e03e: mov    rdi,rax
    0x270e041: mov    esi,r14d
    0x270e044: call   1e8edb0 <GameCore::City::Buildings::GetNumGreatWorkSlots(GameCore::BuildingTypes) const@plt>
    0x270e049: jmp    270e04d
    0x270e04b: xor    eax,eax
    0x270e04d: add    rsp,0x10
    0x270e051: pop    rbx
    0x270e052: pop    r14
    0x270e054: pop    rbp
    0x270e055: ret
    */
    throw "TODO: reconstruct 0x270dfe0";
}
// XP2 pending 0x270e060
GameCore::GreatWorkListIndex GameCore::Cache::City::Buildings::GetGreatWorkInSlot(GameCore::BuildingTypes eBuilding, int iSlot) const {
    /* XP2 assembly
    0x270e060: push   rbp
    0x270e061: push   r15
    0x270e063: push   r14
    0x270e065: push   rbx
    0x270e066: push   rax
    0x270e067: mov    r14d,edx
    0x270e06a: mov    rbx,rdi
    0x270e06d: mov    edi,esi
    0x270e06f: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270e074: mov    r15d,eax
    0x270e077: mov    rdi,QWORD PTR [rbx]
    0x270e07a: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x270e07f: mov    edi,eax
    0x270e081: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x270e086: mov    rdi,rax
    0x270e089: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x270e08e: mov    rbp,rax
    0x270e091: mov    rsi,QWORD PTR [rbx]
    0x270e094: mov    rbx,rsp
    0x270e097: mov    rdi,rbx
    0x270e09a: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270e09f: mov    rdi,rbx
    0x270e0a2: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x270e0a7: mov    rdi,rbp
    0x270e0aa: mov    esi,eax
    0x270e0ac: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x270e0b1: test   rax,rax
    0x270e0b4: je     270e0ce
    0x270e0b6: mov    rdi,rax
    0x270e0b9: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x270e0be: mov    rdi,rax
    0x270e0c1: mov    esi,r15d
    0x270e0c4: mov    edx,r14d
    0x270e0c7: call   1f72970 <GameCore::City::Buildings::GetGreatWorkInSlot(GameCore::BuildingTypes, int) const@plt>
    0x270e0cc: jmp    270e0d3
    0x270e0ce: mov    eax,0xffffffff
    0x270e0d3: add    rsp,0x8
    0x270e0d7: pop    rbx
    0x270e0d8: pop    r14
    0x270e0da: pop    r15
    0x270e0dc: pop    rbp
    0x270e0dd: ret
    */
    throw "TODO: reconstruct 0x270e060";
}
// XP2 pending 0x270e0e0
GameCore::GreatWorkSlotTypes GameCore::Cache::City::Buildings::GetGreatWorkSlotType(GameCore::BuildingTypes eBuilding, int iSlot) const {
    /* XP2 assembly
    0x270e0e0: push   rbp
    0x270e0e1: push   r15
    0x270e0e3: push   r14
    0x270e0e5: push   rbx
    0x270e0e6: push   rax
    0x270e0e7: mov    r14d,edx
    0x270e0ea: mov    rbx,rdi
    0x270e0ed: mov    edi,esi
    0x270e0ef: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270e0f4: mov    r15d,eax
    0x270e0f7: mov    rdi,QWORD PTR [rbx]
    0x270e0fa: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x270e0ff: mov    edi,eax
    0x270e101: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x270e106: mov    rdi,rax
    0x270e109: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x270e10e: mov    rbp,rax
    0x270e111: mov    rsi,QWORD PTR [rbx]
    0x270e114: mov    rbx,rsp
    0x270e117: mov    rdi,rbx
    0x270e11a: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270e11f: mov    rdi,rbx
    0x270e122: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x270e127: mov    rdi,rbp
    0x270e12a: mov    esi,eax
    0x270e12c: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x270e131: test   rax,rax
    0x270e134: je     270e14e
    0x270e136: mov    rdi,rax
    0x270e139: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x270e13e: mov    rdi,rax
    0x270e141: mov    esi,r15d
    0x270e144: mov    edx,r14d
    0x270e147: call   1f3e980 <GameCore::City::Buildings::GetGreatWorkSlotType(GameCore::BuildingTypes, int) const@plt>
    0x270e14c: jmp    270e153
    0x270e14e: mov    eax,0xffffffff
    0x270e153: add    rsp,0x8
    0x270e157: pop    rbx
    0x270e158: pop    r14
    0x270e15a: pop    r15
    0x270e15c: pop    rbp
    0x270e15d: ret
    */
    throw "TODO: reconstruct 0x270e0e0";
}
// XP2 pending 0x270e160
GameCore::GreatWorkTypes GameCore::Cache::City::Buildings::GetGreatWorkTypeFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    /* XP2 assembly
    0x270e160: push   rbx
    0x270e161: mov    ebx,esi
    0x270e163: cmp    ebx,0xffffffff
    0x270e166: je     270e183
    0x270e168: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x270e16d: mov    rdi,rax
    0x270e170: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x270e175: mov    rdi,rax
    0x270e178: mov    esi,ebx
    0x270e17a: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x270e17f: mov    eax,DWORD PTR [rax]
    0x270e181: pop    rbx
    0x270e182: ret
    0x270e183: mov    eax,0xffffffff
    0x270e188: pop    rbx
    0x270e189: ret
    */
    throw "TODO: reconstruct 0x270e160";
}
// XP2 pending 0x270e190
GameCore::PlayerTypes GameCore::Cache::City::Buildings::GetPlayerFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    /* XP2 assembly
    0x270e190: push   rbx
    0x270e191: mov    ebx,esi
    0x270e193: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x270e198: mov    rdi,rax
    0x270e19b: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x270e1a0: mov    rdi,rax
    0x270e1a3: mov    esi,ebx
    0x270e1a5: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x270e1aa: mov    eax,DWORD PTR [rax+0x4]
    0x270e1ad: pop    rbx
    0x270e1ae: ret
    */
    throw "TODO: reconstruct 0x270e190";
}
// XP2 pending 0x270e1b0
int GameCore::Cache::City::Buildings::GetTurnFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    /* XP2 assembly
    0x270e1b0: push   rbx
    0x270e1b1: mov    ebx,esi
    0x270e1b3: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x270e1b8: mov    rdi,rax
    0x270e1bb: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x270e1c0: mov    rdi,rax
    0x270e1c3: mov    esi,ebx
    0x270e1c5: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x270e1ca: mov    eax,DWORD PTR [rax+0x8]
    0x270e1cd: pop    rbx
    0x270e1ce: ret
    */
    throw "TODO: reconstruct 0x270e1b0";
}
// XP2 pending 0x270e1d0
const char * GameCore::Cache::City::Buildings::GetCreatorNameFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    /* XP2 assembly
    0x270e1d0: push   r14
    0x270e1d2: push   rbx
    0x270e1d3: push   rax
    0x270e1d4: mov    ebx,esi
    0x270e1d6: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x270e1db: mov    rdi,rax
    0x270e1de: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x270e1e3: mov    rdi,rax
    0x270e1e6: mov    esi,ebx
    0x270e1e8: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x270e1ed: mov    rbx,rax
    0x270e1f0: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x270e1f5: mov    esi,DWORD PTR [rbx]
    0x270e1f7: mov    rdi,rax
    0x270e1fa: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x270e1ff: mov    rdi,rax
    0x270e202: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x270e207: mov    rdi,rax
    0x270e20a: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x270e20f: mov    rcx,QWORD PTR [rip+0x1401e9a]        # 3b100b0 <GameCore::GREATWORKOBJECT_ARTIFACT-0xf5430>
    0x270e216: cmp    eax,DWORD PTR [rcx]
    0x270e218: je     270e238
    0x270e21a: mov    rcx,QWORD PTR [rip+0x13f7f6f]        # 3b06190 <GameCore::GREATWORKOBJECT_HERO-0xff360>
    0x270e221: cmp    eax,DWORD PTR [rcx]
    0x270e223: je     270e238
    0x270e225: add    rbx,0x10
    0x270e229: mov    rdi,rbx
    0x270e22c: add    rsp,0x8
    0x270e230: pop    rbx
    0x270e231: pop    r14
    0x270e233: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x270e238: mov    edi,DWORD PTR [rbx+0x4]
    0x270e23b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x270e240: mov    r14,rax
    0x270e243: mov    rdi,r14
    0x270e246: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x270e24b: mov    rbx,rax
    0x270e24e: test   rbx,rbx
    0x270e251: je     270e258
    0x270e253: cmp    BYTE PTR [rbx],0x0
    0x270e256: jne    270e26e
    0x270e258: mov    rdi,r14
    0x270e25b: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x270e260: cmp    eax,0x972b6a23
    0x270e265: jne    270e26e
    0x270e267: lea    rbx,[rip+0x7f9989]        # 2f07bf7 <typeinfo name for GameCore::Cache::CityBuildQueue::EventStream::Manager+0x37>
    0x270e26e: mov    rax,rbx
    0x270e271: add    rsp,0x8
    0x270e275: pop    rbx
    0x270e276: pop    r14
    0x270e278: ret
    */
    throw "TODO: reconstruct 0x270e1d0";
}
// XP2 pending 0x270e280
bool GameCore::Cache::City::Buildings::IsBuildingThemedCorrectly(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270e280: push   rbp
    0x270e281: push   r14
    0x270e283: push   rbx
    0x270e284: sub    rsp,0x10
    0x270e288: mov    rbx,rdi
    0x270e28b: mov    edi,esi
    0x270e28d: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270e292: mov    r14d,eax
    0x270e295: mov    rdi,QWORD PTR [rbx]
    0x270e298: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x270e29d: mov    edi,eax
    0x270e29f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x270e2a4: mov    rdi,rax
    0x270e2a7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x270e2ac: mov    rbp,rax
    0x270e2af: mov    rsi,QWORD PTR [rbx]
    0x270e2b2: lea    rbx,[rsp+0x8]
    0x270e2b7: mov    rdi,rbx
    0x270e2ba: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270e2bf: mov    rdi,rbx
    0x270e2c2: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x270e2c7: mov    rdi,rbp
    0x270e2ca: mov    esi,eax
    0x270e2cc: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x270e2d1: test   rax,rax
    0x270e2d4: je     270e2eb
    0x270e2d6: mov    rdi,rax
    0x270e2d9: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x270e2de: mov    rdi,rax
    0x270e2e1: mov    esi,r14d
    0x270e2e4: call   1f3eef0 <GameCore::City::Buildings::IsBuildingThemedCorrectly(GameCore::BuildingTypes) const@plt>
    0x270e2e9: jmp    270e2ed
    0x270e2eb: xor    eax,eax
    0x270e2ed: add    rsp,0x10
    0x270e2f1: pop    rbx
    0x270e2f2: pop    r14
    0x270e2f4: pop    rbp
    0x270e2f5: ret
    */
    throw "TODO: reconstruct 0x270e280";
}
// XP2 pending 0x270e300
int GameCore::Cache::City::Buildings::GetBuildingYieldFromGreatWorks(GameCore::YieldTypes eYield, GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270e300: push   rbp
    0x270e301: push   r15
    0x270e303: push   r14
    0x270e305: push   rbx
    0x270e306: push   rax
    0x270e307: mov    r14d,esi
    0x270e30a: mov    rbx,rdi
    0x270e30d: mov    edi,edx
    0x270e30f: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270e314: mov    r15d,eax
    0x270e317: mov    rdi,QWORD PTR [rbx]
    0x270e31a: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x270e31f: mov    edi,eax
    0x270e321: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x270e326: mov    rdi,rax
    0x270e329: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x270e32e: mov    rbp,rax
    0x270e331: mov    rsi,QWORD PTR [rbx]
    0x270e334: mov    rbx,rsp
    0x270e337: mov    rdi,rbx
    0x270e33a: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270e33f: mov    rdi,rbx
    0x270e342: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x270e347: mov    rdi,rbp
    0x270e34a: mov    esi,eax
    0x270e34c: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x270e351: test   rax,rax
    0x270e354: je     270e36e
    0x270e356: mov    rdi,rax
    0x270e359: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x270e35e: mov    rdi,rax
    0x270e361: mov    esi,r14d
    0x270e364: mov    edx,r15d
    0x270e367: call   1f43440 <GameCore::City::Buildings::GetBuildingYieldFromGreatWorks(GameCore::YieldTypes, GameCore::BuildingTypes) const@plt>
    0x270e36c: jmp    270e370
    0x270e36e: xor    eax,eax
    0x270e370: add    rsp,0x8
    0x270e374: pop    rbx
    0x270e375: pop    r14
    0x270e377: pop    r15
    0x270e379: pop    rbp
    0x270e37a: ret
    */
    throw "TODO: reconstruct 0x270e300";
}
// XP2 pending 0x270e380
int GameCore::Cache::City::Buildings::GetBuildingTourismFromGreatWorks(bool bReligious, GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270e380: push   rbp
    0x270e381: push   r15
    0x270e383: push   r14
    0x270e385: push   rbx
    0x270e386: push   rax
    0x270e387: mov    r14d,esi
    0x270e38a: mov    rbx,rdi
    0x270e38d: mov    edi,edx
    0x270e38f: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270e394: mov    r15d,eax
    0x270e397: mov    rdi,QWORD PTR [rbx]
    0x270e39a: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x270e39f: mov    edi,eax
    0x270e3a1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x270e3a6: mov    rdi,rax
    0x270e3a9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x270e3ae: mov    rbp,rax
    0x270e3b1: mov    rsi,QWORD PTR [rbx]
    0x270e3b4: mov    rbx,rsp
    0x270e3b7: mov    rdi,rbx
    0x270e3ba: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270e3bf: mov    rdi,rbx
    0x270e3c2: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x270e3c7: mov    rdi,rbp
    0x270e3ca: mov    esi,eax
    0x270e3cc: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x270e3d1: test   rax,rax
    0x270e3d4: je     270e3ef
    0x270e3d6: mov    rdi,rax
    0x270e3d9: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x270e3de: movzx  esi,r14b
    0x270e3e2: mov    rdi,rax
    0x270e3e5: mov    edx,r15d
    0x270e3e8: call   1f62630 <GameCore::City::Buildings::GetBuildingTourismFromGreatWorks(bool, GameCore::BuildingTypes) const@plt>
    0x270e3ed: jmp    270e3f1
    0x270e3ef: xor    eax,eax
    0x270e3f1: add    rsp,0x8
    0x270e3f5: pop    rbx
    0x270e3f6: pop    r14
    0x270e3f8: pop    r15
    0x270e3fa: pop    rbp
    0x270e3fb: ret
    */
    throw "TODO: reconstruct 0x270e380";
}
// XP2 pending 0x270e400
int GameCore::Cache::City::Buildings::GetBuildingMaintenance(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270e400: push   rax
    0x270e401: mov    edi,esi
    0x270e403: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270e408: xor    eax,eax
    0x270e40a: pop    rcx
    0x270e40b: ret
    */
    throw "TODO: reconstruct 0x270e400";
}
// XP2 pending 0x270e410
bool GameCore::Cache::City::Buildings::GetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String & OutNameLocString) const {
    /* XP2 assembly
    0x270e410: push   rbp
    0x270e411: push   r15
    0x270e413: push   r14
    0x270e415: push   rbx
    0x270e416: push   rax
    0x270e417: mov    r14,rdx
    0x270e41a: mov    r15d,esi
    0x270e41d: mov    rbx,rdi
    0x270e420: mov    rdi,QWORD PTR [rbx]
    0x270e423: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x270e428: mov    edi,eax
    0x270e42a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x270e42f: mov    rdi,rax
    0x270e432: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x270e437: mov    rbp,rax
    0x270e43a: mov    rsi,QWORD PTR [rbx]
    0x270e43d: mov    rbx,rsp
    0x270e440: mov    rdi,rbx
    0x270e443: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270e448: mov    rdi,rbx
    0x270e44b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x270e450: mov    rdi,rbp
    0x270e453: mov    esi,eax
    0x270e455: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x270e45a: test   rax,rax
    0x270e45d: je     270e477
    0x270e45f: mov    rdi,rax
    0x270e462: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x270e467: mov    rdi,rax
    0x270e46a: mov    esi,r15d
    0x270e46d: mov    rdx,r14
    0x270e470: call   1f35cd0 <GameCore::City::Buildings::GetBuildingNameOverride(GameCore::BuildingTypes, Localization::String&) const@plt>
    0x270e475: jmp    270e479
    0x270e477: xor    eax,eax
    0x270e479: add    rsp,0x8
    0x270e47d: pop    rbx
    0x270e47e: pop    r14
    0x270e480: pop    r15
    0x270e482: pop    rbp
    0x270e483: ret
    */
    throw "TODO: reconstruct 0x270e410";
}
// XP2 pending 0x270dd70
void GameCore::Cache::City::Buildings::Fill(const GameCore::City::Buildings * pkCityBuildings, GameCore::Cache::City::Buildings::Values & kValues) {
    /* XP2 assembly
    0x270dd70: push   r15
    0x270dd72: push   r14
    0x270dd74: push   r13
    0x270dd76: push   r12
    0x270dd78: push   rbx
    0x270dd79: mov    rbx,rsi
    0x270dd7c: mov    r14,rdi
    0x270dd7f: lea    r12,[r14+0x8]
    0x270dd83: mov    rdi,r12
    0x270dd86: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270dd8b: lea    r13,[rbx+0x8]
    0x270dd8f: mov    r15d,eax
    0x270dd92: mov    rdi,r13
    0x270dd95: mov    rsi,r15
    0x270dd98: call   1e3d9d0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x270dd9d: mov    rdi,r13
    0x270dda0: call   1e37920 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x270dda5: mov    r13,rax
    0x270dda8: mov    rdi,r12
    0x270ddab: call   1eee6f0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270ddb0: lea    rdx,[r15+r15*1]
    0x270ddb4: mov    rdi,r13
    0x270ddb7: mov    rsi,rax
    0x270ddba: call   1e25e30 <memcpy@plt>
    0x270ddbf: add    rbx,0x20
    0x270ddc3: mov    rdi,rbx
    0x270ddc6: mov    rsi,r15
    0x270ddc9: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x270ddce: mov    rdi,rbx
    0x270ddd1: call   1efab60 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x270ddd6: mov    rbx,rax
    0x270ddd9: add    r14,0x20
    0x270dddd: mov    rdi,r14
    0x270dde0: call   1f02b50 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270dde5: mov    rdi,rbx
    0x270dde8: mov    rsi,rax
    0x270ddeb: mov    rdx,r15
    0x270ddee: pop    rbx
    0x270ddef: pop    r12
    0x270ddf1: pop    r13
    0x270ddf3: pop    r14
    0x270ddf5: pop    r15
    0x270ddf7: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x270dd70";
}
// XP2 pending 0x270dd20
void GameCore::Cache::City::Buildings::Check(const GameCore::City::Buildings * pkCityBuildings, const GameCore::Cache::City::Buildings::Values & kValues) {
    /* XP2 assembly
    0x270dd20: push   r14
    0x270dd22: push   rbx
    0x270dd23: sub    rsp,0x38
    0x270dd27: mov    rbx,rdi
    0x270dd2a: mov    r14,rsp
    0x270dd2d: mov    rdi,r14
    0x270dd30: call   1f125a0 <GameCore::Cache::City::Buildings::Values::Values()@plt>
    0x270dd35: mov    rdi,rbx
    0x270dd38: mov    rsi,r14
    0x270dd3b: call   1f03920 <GameCore::Cache::City::Buildings::Fill(GameCore::City::Buildings const*, GameCore::Cache::City::Buildings::Values&)@plt>
    0x270dd40: mov    rdi,rsp
    0x270dd43: call   1e115f0 <GameCore::Cache::City::Buildings::Values::~Values()@plt>
    0x270dd48: add    rsp,0x38
    0x270dd4c: pop    rbx
    0x270dd4d: pop    r14
    0x270dd4f: ret
    0x270dd50: mov    rbx,rax
    0x270dd53: mov    rdi,rsp
    0x270dd56: call   1e115f0 <GameCore::Cache::City::Buildings::Values::~Values()@plt>
    0x270dd5b: mov    rdi,rbx
    0x270dd5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x270dd20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Buildings::Values
// XP2 pending 0x270e490
GameCore::Cache::City::Buildings::Values::Values() {
    /* XP2 assembly
    0x270e490: push   r14
    0x270e492: push   rbx
    0x270e493: push   rax
    0x270e494: mov    rbx,rdi
    0x270e497: lea    r14,[rbx+0x8]
    0x270e49b: mov    rdi,r14
    0x270e49e: call   1ed74e0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270e4a3: add    rbx,0x20
    0x270e4a7: mov    rdi,rbx
    0x270e4aa: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270e4af: add    rsp,0x8
    0x270e4b3: pop    rbx
    0x270e4b4: pop    r14
    0x270e4b6: ret
    0x270e4b7: mov    rbx,rax
    0x270e4ba: mov    rdi,r14
    0x270e4bd: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270e4c2: mov    rdi,rbx
    0x270e4c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x270e490";
}
// XP2 pending 0x270e540
GameCore::Cache::City::Buildings::Values::~Values() {
    /* XP2 assembly
    0x270e540: push   rbx
    0x270e541: mov    rbx,rdi
    0x270e544: lea    rdi,[rbx+0x20]
    0x270e548: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270e54d: add    rbx,0x8
    0x270e551: mov    rdi,rbx
    0x270e554: pop    rbx
    0x270e555: jmp    1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x270e540";
}
#endif // XP2 scaffold
