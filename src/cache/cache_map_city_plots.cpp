
#if 0 // XP2 scaffold
// GameCore::Cache::Map::CityPlots
// XP2 pending 0x27bb230
GameCore::Cache::Map::CityPlots::CityPlots(GameCore::Cache::Map::Instance * pkParent) {
    /* XP2 assembly
    0x27bb230: push   r14
    0x27bb232: push   rbx
    0x27bb233: push   rax
    0x27bb234: mov    r14,rsi
    0x27bb237: mov    rbx,rdi
    0x27bb23a: mov    BYTE PTR [rbx],0x0
    0x27bb23d: lea    rdi,[rbx+0x8]
    0x27bb241: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27bb246: mov    QWORD PTR [rbx+0x10],r14
    0x27bb24a: lea    rdi,[rip+0x1447b8f]        # 3c02de0 <GameCore::Cache::Map::ms_kCityAttributeCache>
    0x27bb251: mov    esi,0x100
    0x27bb256: add    rsp,0x8
    0x27bb25a: pop    rbx
    0x27bb25b: pop    r14
    0x27bb25d: jmp    1e46ab0 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::Reserve(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27bb230";
}
// XP2 pending 0x27bb270
GameCore::Cache::Map::CityPlots::~CityPlots() {
    /* XP2 assembly
    0x27bb270: ret
    */
    throw "TODO: reconstruct 0x27bb270";
}
// XP2 pending 0x27bb280
bool GameCore::Cache::Map::CityPlots::Initialize() {
    /* XP2 assembly
    0x27bb280: push   rbp
    0x27bb281: push   rbx
    0x27bb282: push   rax
    0x27bb283: mov    rbx,rdi
    0x27bb286: cmp    BYTE PTR [rbx],0x0
    0x27bb289: jne    27bb2eb
    0x27bb28b: lea    rbp,[rip+0x1447b4e]        # 3c02de0 <GameCore::Cache::Map::ms_kCityAttributeCache>
    0x27bb292: mov    rdi,rbp
    0x27bb295: call   1e3fc00 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x27bb29a: mov    rdi,rbp
    0x27bb29d: call   1e51120 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::Alloc()@plt>
    0x27bb2a2: mov    rdi,QWORD PTR [rbx+0x10]
    0x27bb2a6: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x27bb2ab: test   eax,eax
    0x27bb2ad: jle    27bb2e8
    0x27bb2af: xor    ebp,ebp
    0x27bb2b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27bb2c0: mov    rdi,QWORD PTR [rbx+0x10]
    0x27bb2c4: mov    rax,QWORD PTR [rdi]
    0x27bb2c7: mov    esi,ebp
    0x27bb2c9: call   QWORD PTR [rax+0x50]
    0x27bb2cc: mov    rcx,QWORD PTR [rax]
    0x27bb2cf: mov    rdi,rax
    0x27bb2d2: call   QWORD PTR [rcx+0x80]
    0x27bb2d8: add    ebp,0x1
    0x27bb2db: mov    rdi,QWORD PTR [rbx+0x10]
    0x27bb2df: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x27bb2e4: cmp    ebp,eax
    0x27bb2e6: jl     27bb2c0
    0x27bb2e8: mov    BYTE PTR [rbx],0x1
    0x27bb2eb: mov    al,0x1
    0x27bb2ed: add    rsp,0x8
    0x27bb2f1: pop    rbx
    0x27bb2f2: pop    rbp
    0x27bb2f3: ret
    */
    throw "TODO: reconstruct 0x27bb280";
}
// XP2 pending 0x27bb300
void GameCore::Cache::Map::CityPlots::Uninitialize() {
    /* XP2 assembly
    0x27bb300: push   rbp
    0x27bb301: push   rbx
    0x27bb302: push   rax
    0x27bb303: mov    rbx,rdi
    0x27bb306: cmp    BYTE PTR [rbx],0x0
    0x27bb309: je     27bb35a
    0x27bb30b: mov    BYTE PTR [rbx],0x0
    0x27bb30e: mov    rdi,QWORD PTR [rbx+0x10]
    0x27bb312: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x27bb317: test   eax,eax
    0x27bb319: jle    27bb348
    0x27bb31b: xor    ebp,ebp
    0x27bb31d: nop    DWORD PTR [rax]
    0x27bb320: mov    rdi,QWORD PTR [rbx+0x10]
    0x27bb324: mov    rax,QWORD PTR [rdi]
    0x27bb327: mov    esi,ebp
    0x27bb329: call   QWORD PTR [rax+0x50]
    0x27bb32c: mov    rcx,QWORD PTR [rax]
    0x27bb32f: mov    rdi,rax
    0x27bb332: call   QWORD PTR [rcx+0x88]
    0x27bb338: add    ebp,0x1
    0x27bb33b: mov    rdi,QWORD PTR [rbx+0x10]
    0x27bb33f: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x27bb344: cmp    ebp,eax
    0x27bb346: jl     27bb320
    0x27bb348: lea    rdi,[rip+0x1447a91]        # 3c02de0 <GameCore::Cache::Map::ms_kCityAttributeCache>
    0x27bb34f: add    rsp,0x8
    0x27bb353: pop    rbx
    0x27bb354: pop    rbp
    0x27bb355: jmp    1f9bd30 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::destroy()@plt>
    0x27bb35a: add    rsp,0x8
    0x27bb35e: pop    rbx
    0x27bb35f: pop    rbp
    0x27bb360: ret
    */
    throw "TODO: reconstruct 0x27bb300";
}
// XP2 pending 0x27bb370
const GameCore::Cache::City::Instance * GameCore::Cache::Map::CityPlots::GetWorkingCity(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27bb370: push   r14
    0x27bb372: push   rbx
    0x27bb373: push   rax
    0x27bb374: mov    rdi,QWORD PTR [rdi+0x10]
    0x27bb378: mov    rcx,QWORD PTR [rdi]
    0x27bb37b: mov    eax,DWORD PTR [rsi]
    0x27bb37d: mov    edx,DWORD PTR [rsi+0x4]
    0x27bb380: mov    esi,eax
    0x27bb382: call   QWORD PTR [rcx+0x68]
    0x27bb385: test   rax,rax
    0x27bb388: je     27bb3de
    0x27bb38a: mov    rcx,QWORD PTR [rax]
    0x27bb38d: mov    rdi,rax
    0x27bb390: call   QWORD PTR [rcx+0x38]
    0x27bb393: mov    rbx,rsp
    0x27bb396: mov    rdi,rbx
    0x27bb399: mov    rsi,rax
    0x27bb39c: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x27bb3a1: mov    rdi,rbx
    0x27bb3a4: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27bb3a9: test   al,al
    0x27bb3ab: je     27bb3de
    0x27bb3ad: mov    r14,rsp
    0x27bb3b0: mov    rdi,r14
    0x27bb3b3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27bb3b8: mov    edi,eax
    0x27bb3ba: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27bb3bf: mov    rdi,rax
    0x27bb3c2: call   1e060e0 <GameCore::Cache::Player::Instance::GetCities() const@plt>
    0x27bb3c7: mov    rbx,rax
    0x27bb3ca: mov    rdi,r14
    0x27bb3cd: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27bb3d2: mov    rdi,rbx
    0x27bb3d5: mov    esi,eax
    0x27bb3d7: call   1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x27bb3dc: jmp    27bb3e0
    0x27bb3de: xor    eax,eax
    0x27bb3e0: add    rsp,0x8
    0x27bb3e4: pop    rbx
    0x27bb3e5: pop    r14
    0x27bb3e7: ret
    */
    throw "TODO: reconstruct 0x27bb370";
}
// XP2 pending 0x27bb3f0
GameCore::Player::CityID GameCore::Cache::Map::CityPlots::GetWorkingCityID(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27bb3f0: push   r14
    0x27bb3f2: push   rbx
    0x27bb3f3: push   rax
    0x27bb3f4: mov    rbx,rsi
    0x27bb3f7: mov    r14,rdi
    0x27bb3fa: mov    rdi,QWORD PTR [rbx+0x10]
    0x27bb3fe: mov    rax,QWORD PTR [rdi]
    0x27bb401: mov    esi,DWORD PTR [rdx]
    0x27bb403: mov    edx,DWORD PTR [rdx+0x4]
    0x27bb406: call   QWORD PTR [rax+0x68]
    0x27bb409: test   rax,rax
    0x27bb40c: je     27bb424
    0x27bb40e: mov    rcx,QWORD PTR [rax]
    0x27bb411: mov    rdi,rax
    0x27bb414: call   QWORD PTR [rcx+0x38]
    0x27bb417: mov    rdi,r14
    0x27bb41a: mov    rsi,rax
    0x27bb41d: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x27bb422: jmp    27bb433
    0x27bb424: add    rbx,0x8
    0x27bb428: mov    rdi,r14
    0x27bb42b: mov    rsi,rbx
    0x27bb42e: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27bb433: mov    rax,r14
    0x27bb436: add    rsp,0x8
    0x27bb43a: pop    rbx
    0x27bb43b: pop    r14
    0x27bb43d: ret
    */
    throw "TODO: reconstruct 0x27bb3f0";
}
// XP2 pending 0x27bb440
const GameCore::Cache::City::Instance * GameCore::Cache::Map::CityPlots::GetPurchasedByCity(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27bb440: push   r14
    0x27bb442: push   rbx
    0x27bb443: push   rax
    0x27bb444: mov    rdi,QWORD PTR [rdi+0x10]
    0x27bb448: mov    rcx,QWORD PTR [rdi]
    0x27bb44b: mov    eax,DWORD PTR [rsi]
    0x27bb44d: mov    edx,DWORD PTR [rsi+0x4]
    0x27bb450: mov    esi,eax
    0x27bb452: call   QWORD PTR [rcx+0x68]
    0x27bb455: test   rax,rax
    0x27bb458: je     27bb4ae
    0x27bb45a: mov    rcx,QWORD PTR [rax]
    0x27bb45d: mov    rdi,rax
    0x27bb460: call   QWORD PTR [rcx+0x38]
    0x27bb463: mov    rbx,rsp
    0x27bb466: mov    rdi,rbx
    0x27bb469: mov    rsi,rax
    0x27bb46c: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x27bb471: mov    rdi,rbx
    0x27bb474: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27bb479: test   al,al
    0x27bb47b: je     27bb4ae
    0x27bb47d: mov    r14,rsp
    0x27bb480: mov    rdi,r14
    0x27bb483: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27bb488: mov    edi,eax
    0x27bb48a: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27bb48f: mov    rdi,rax
    0x27bb492: call   1e060e0 <GameCore::Cache::Player::Instance::GetCities() const@plt>
    0x27bb497: mov    rbx,rax
    0x27bb49a: mov    rdi,r14
    0x27bb49d: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27bb4a2: mov    rdi,rbx
    0x27bb4a5: mov    esi,eax
    0x27bb4a7: call   1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x27bb4ac: jmp    27bb4b0
    0x27bb4ae: xor    eax,eax
    0x27bb4b0: add    rsp,0x8
    0x27bb4b4: pop    rbx
    0x27bb4b5: pop    r14
    0x27bb4b7: ret
    */
    throw "TODO: reconstruct 0x27bb440";
}
// XP2 pending 0x27bb4c0
GameCore::Player::CityID GameCore::Cache::Map::CityPlots::GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27bb4c0: push   r14
    0x27bb4c2: push   rbx
    0x27bb4c3: push   rax
    0x27bb4c4: mov    rbx,rsi
    0x27bb4c7: mov    r14,rdi
    0x27bb4ca: mov    rdi,QWORD PTR [rbx+0x10]
    0x27bb4ce: mov    rax,QWORD PTR [rdi]
    0x27bb4d1: mov    esi,DWORD PTR [rdx]
    0x27bb4d3: mov    edx,DWORD PTR [rdx+0x4]
    0x27bb4d6: call   QWORD PTR [rax+0x68]
    0x27bb4d9: test   rax,rax
    0x27bb4dc: je     27bb4f4
    0x27bb4de: mov    rcx,QWORD PTR [rax]
    0x27bb4e1: mov    rdi,rax
    0x27bb4e4: call   QWORD PTR [rcx+0x38]
    0x27bb4e7: mov    rdi,r14
    0x27bb4ea: mov    rsi,rax
    0x27bb4ed: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x27bb4f2: jmp    27bb503
    0x27bb4f4: add    rbx,0x8
    0x27bb4f8: mov    rdi,r14
    0x27bb4fb: mov    rsi,rbx
    0x27bb4fe: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27bb503: mov    rax,r14
    0x27bb506: add    rsp,0x8
    0x27bb50a: pop    rbx
    0x27bb50b: pop    r14
    0x27bb50d: ret
    */
    throw "TODO: reconstruct 0x27bb4c0";
}
// XP2 pending 0x27bb510
uint GameCore::Cache::Map::CityPlots::GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Cache::Map::CityPlotArray & kOutput) const {
    /* XP2 assembly
    0x27bb510: push   r15
    0x27bb512: push   r14
    0x27bb514: push   r13
    0x27bb516: push   r12
    0x27bb518: push   rbx
    0x27bb519: sub    rsp,0x10
    0x27bb51d: mov    r14,rdx
    0x27bb520: mov    r15,rsi
    0x27bb523: mov    r12,rdi
    0x27bb526: mov    rdi,QWORD PTR [r12+0x10]
    0x27bb52b: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x27bb530: lea    esi,[rax-0x1]
    0x27bb533: mov    DWORD PTR [rsp+0x4],esi
    0x27bb537: test   eax,eax
    0x27bb539: je     27bb598
    0x27bb53b: lea    rbx,[rsp+0x8]
    0x27bb540: lea    r13,[rsp+0x4]
    0x27bb545: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27bb550: mov    rdi,QWORD PTR [r12+0x10]
    0x27bb555: mov    rax,QWORD PTR [rdi]
    0x27bb558: call   QWORD PTR [rax+0x58]
    0x27bb55b: mov    rcx,QWORD PTR [rax]
    0x27bb55e: mov    rdi,rax
    0x27bb561: call   QWORD PTR [rcx+0x38]
    0x27bb564: mov    rdi,rbx
    0x27bb567: mov    rsi,rax
    0x27bb56a: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x27bb56f: mov    rdi,rbx
    0x27bb572: mov    rsi,r15
    0x27bb575: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x27bb57a: test   al,al
    0x27bb57c: je     27bb589
    0x27bb57e: mov    rdi,r14
    0x27bb581: mov    rsi,r13
    0x27bb584: call   1f79c30 <eastl::vector<int, eastl::allocator>::push_back(int const&)@plt>
    0x27bb589: mov    eax,DWORD PTR [rsp+0x4]
    0x27bb58d: lea    esi,[rax-0x1]
    0x27bb590: mov    DWORD PTR [rsp+0x4],esi
    0x27bb594: test   eax,eax
    0x27bb596: jne    27bb550
    0x27bb598: mov    rdi,r14
    0x27bb59b: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x27bb5a0: add    rsp,0x10
    0x27bb5a4: pop    rbx
    0x27bb5a5: pop    r12
    0x27bb5a7: pop    r13
    0x27bb5a9: pop    r14
    0x27bb5ab: pop    r15
    0x27bb5ad: ret
    */
    throw "TODO: reconstruct 0x27bb510";
}
// XP2 pending 0x27bb5b0
const GameCore::Cache::Map::Plot::CityAttributes & GameCore::Cache::Map::CityPlots::GetAttributes(uint uiIndex) {
    /* XP2 assembly
    0x27bb5b0: push   r14
    0x27bb5b2: push   rbx
    0x27bb5b3: push   rax
    0x27bb5b4: mov    ebx,edi
    0x27bb5b6: lea    r14,[rip+0x1447823]        # 3c02de0 <GameCore::Cache::Map::ms_kCityAttributeCache>
    0x27bb5bd: mov    rdi,r14
    0x27bb5c0: mov    esi,ebx
    0x27bb5c2: call   1f5d770 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::is_element_valid(unsigned int) const@plt>
    0x27bb5c7: xor    esi,esi
    0x27bb5c9: test   al,al
    0x27bb5cb: cmovne esi,ebx
    0x27bb5ce: mov    rdi,r14
    0x27bb5d1: call   1e5cd20 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned int)@plt>
    0x27bb5d6: add    rax,0x8
    0x27bb5da: add    rsp,0x8
    0x27bb5de: pop    rbx
    0x27bb5df: pop    r14
    0x27bb5e1: ret
    */
    throw "TODO: reconstruct 0x27bb5b0";
}
// XP2 pending 0x27bb5f0
GameCore::Cache::Map::Plot::CityAttributes & GameCore::Cache::Map::CityPlots::EditAttributes(uint uiIndex) {
    /* XP2 assembly
    0x27bb5f0: push   rbx
    0x27bb5f1: mov    ebx,edi
    0x27bb5f3: lea    rdi,[rip+0x14477e6]        # 3c02de0 <GameCore::Cache::Map::ms_kCityAttributeCache>
    0x27bb5fa: mov    esi,ebx
    0x27bb5fc: call   1f5d770 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::is_element_valid(unsigned int) const@plt>
    0x27bb601: test   al,al
    0x27bb603: jne    27bb613
    0x27bb605: lea    rdi,[rip+0x14477d4]        # 3c02de0 <GameCore::Cache::Map::ms_kCityAttributeCache>
    0x27bb60c: call   1e51120 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::Alloc()@plt>
    0x27bb611: mov    ebx,eax
    0x27bb613: lea    rdi,[rip+0x14477c6]        # 3c02de0 <GameCore::Cache::Map::ms_kCityAttributeCache>
    0x27bb61a: mov    esi,ebx
    0x27bb61c: call   1e5cd20 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned int)@plt>
    0x27bb621: add    rax,0x8
    0x27bb625: pop    rbx
    0x27bb626: ret
    */
    throw "TODO: reconstruct 0x27bb5f0";
}
// XP2 pending 0x27bb630
uint GameCore::Cache::Map::CityPlots::AllocateAttributes() {
    /* XP2 assembly
    0x27bb630: lea    rdi,[rip+0x14477a9]        # 3c02de0 <GameCore::Cache::Map::ms_kCityAttributeCache>
    0x27bb637: jmp    1e51120 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::Alloc()@plt>
    */
    throw "TODO: reconstruct 0x27bb630";
}
// XP2 pending 0x27bb640
void GameCore::Cache::Map::CityPlots::DeallocateAttributes(uint uiIndex) {
    /* XP2 assembly
    0x27bb640: push   r14
    0x27bb642: push   rbx
    0x27bb643: push   rax
    0x27bb644: mov    ebx,edi
    0x27bb646: test   ebx,ebx
    0x27bb648: je     27bb67e
    0x27bb64a: lea    rdi,[rip+0x144778f]        # 3c02de0 <GameCore::Cache::Map::ms_kCityAttributeCache>
    0x27bb651: mov    esi,ebx
    0x27bb653: call   1f5d770 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::is_element_valid(unsigned int) const@plt>
    0x27bb658: test   al,al
    0x27bb65a: je     27bb67e
    0x27bb65c: lea    r14,[rip+0x144777d]        # 3c02de0 <GameCore::Cache::Map::ms_kCityAttributeCache>
    0x27bb663: mov    rdi,r14
    0x27bb666: mov    esi,ebx
    0x27bb668: call   1e5cd20 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned int)@plt>
    0x27bb66d: mov    rdi,r14
    0x27bb670: mov    esi,ebx
    0x27bb672: add    rsp,0x8
    0x27bb676: pop    rbx
    0x27bb677: pop    r14
    0x27bb679: jmp    1e702c0 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::Free(unsigned int)@plt>
    0x27bb67e: add    rsp,0x8
    0x27bb682: pop    rbx
    0x27bb683: pop    r14
    0x27bb685: ret
    */
    throw "TODO: reconstruct 0x27bb640";
}
#endif // XP2 scaffold
