
#if 0 // XP2 scaffold
// GameCore::Cache::GameNationalParks::EventStream::Entry
// XP2 pending 0x2765c30
GameCore::Cache::GameNationalParks::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x2765c30: jmp    1f33ac0 <GameCore::Cache::Game::NationalParks::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2765c30";
}
// XP2 pending 0x27665f0
GameCore::Cache::GameNationalParks::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27665f0: jmp    1f2d520 <GameCore::Cache::Game::NationalParks::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27665f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameNationalParks::EventStream::Manager
// XP2 pending 0x2765690
GameCore::Cache::GameNationalParks::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x2765690: push   rbx
    0x2765691: mov    rbx,rdi
    0x2765694: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x2765699: mov    rax,QWORD PTR [rip+0x13b76a8]        # 3b1cd48 <vtable for GameCore::Cache::GameNationalParks::EventStream::Manager+0x67008>
    0x27656a0: add    rax,0x10
    0x27656a4: mov    QWORD PTR [rbx],rax
    0x27656a7: pop    rbx
    0x27656a8: ret
    */
    throw "TODO: reconstruct 0x2765690";
}
// XP2 pending 0x27654d0
uint GameCore::Cache::GameNationalParks::EventStream::Manager::Add(const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    /* XP2 assembly
    0x27654d0: push   rbp
    0x27654d1: push   rbx
    0x27654d2: push   rax
    0x27654d3: lea    rbx,[rip+0x149d276]        # 3c02750 <GameCore::Cache::GameNationalParks::EventStream::ms_aEventInstances>
    0x27654da: mov    rdi,rbx
    0x27654dd: call   1fa3ec0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::Alloc()@plt>
    0x27654e2: mov    ebp,eax
    0x27654e4: mov    rdi,rbx
    0x27654e7: mov    esi,ebp
    0x27654e9: call   1f4b920 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::operator[](unsigned int)@plt>
    0x27654ee: mov    rbx,rax
    0x27654f1: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x27654f6: mov    edx,0x1
    0x27654fb: mov    rdi,rax
    0x27654fe: mov    rsi,rbx
    0x2765501: call   1f32c60 <GameCore::Cache::Game::NationalParks::Fill(GameCore::Game::NationalParks const*, GameCore::Cache::Game::NationalParks::Values&, bool)@plt>
    0x2765506: mov    eax,ebp
    0x2765508: add    rsp,0x8
    0x276550c: pop    rbx
    0x276550d: pop    rbp
    0x276550e: ret
    */
    throw "TODO: reconstruct 0x27654d0";
}
// XP2 pending 0x2765510
void GameCore::Cache::GameNationalParks::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x2765510: push   r14
    0x2765512: push   rbx
    0x2765513: push   rax
    0x2765514: mov    ebx,edi
    0x2765516: lea    rdi,[rip+0x149d233]        # 3c02750 <GameCore::Cache::GameNationalParks::EventStream::ms_aEventInstances>
    0x276551d: mov    esi,ebx
    0x276551f: call   1f56170 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x2765524: test   al,al
    0x2765526: je     276555f
    0x2765528: lea    rdi,[rip+0x149d221]        # 3c02750 <GameCore::Cache::GameNationalParks::EventStream::ms_aEventInstances>
    0x276552f: mov    esi,ebx
    0x2765531: call   1f4b920 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::operator[](unsigned int)@plt>
    0x2765536: mov    r14,rax
    0x2765539: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x276553e: mov    rdi,rax
    0x2765541: call   1fb00a0 <GameCore::Cache::Game::Instance::EditNationalParks()@plt>
    0x2765546: mov    rdi,rax
    0x2765549: mov    rsi,r14
    0x276554c: call   1f51990 <GameCore::Cache::Game::NationalParks::Update(eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator> const&)@plt>
    0x2765551: mov    edi,ebx
    0x2765553: add    rsp,0x8
    0x2765557: pop    rbx
    0x2765558: pop    r14
    0x276555a: jmp    1f0b130 <GameCore::Cache::GameNationalParks::EventStream::Manager::Destroy(unsigned int)@plt>
    0x276555f: add    rsp,0x8
    0x2765563: pop    rbx
    0x2765564: pop    r14
    0x2765566: ret
    */
    throw "TODO: reconstruct 0x2765510";
}
// XP2 pending 0x2765570
void GameCore::Cache::GameNationalParks::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x2765570: mov    eax,edi
    0x2765572: lea    rdi,[rip+0x149d1d7]        # 3c02750 <GameCore::Cache::GameNationalParks::EventStream::ms_aEventInstances>
    0x2765579: mov    esi,eax
    0x276557b: jmp    1fa0720 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2765570";
}
// XP2 pending 0x2765580
void GameCore::Cache::GameNationalParks::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x2765580: lea    rdi,[rip+0x149d1c9]        # 3c02750 <GameCore::Cache::GameNationalParks::EventStream::ms_aEventInstances>
    0x2765587: jmp    1f0e500 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2765580";
}
// XP2 pending 0x2765320
void GameCore::Cache::GameNationalParks::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x2765320: push   rbx
    0x2765321: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2765326: lea    rdx,[rip+0x7a3c63]        # 2f08f90 <typeinfo name for GameCore::Cache::Game::Instance+0x20>
    0x276532d: mov    edi,0x8
    0x2765332: mov    ecx,0x1e
    0x2765337: mov    r8d,0x33
    0x276533d: xor    r9d,r9d
    0x2765340: mov    esi,eax
    0x2765342: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2765347: mov    rbx,rax
    0x276534a: mov    rdi,rbx
    0x276534d: call   1fb5050 <GameCore::Cache::GameNationalParks::EventStream::Manager::Manager()@plt>
    0x2765352: mov    rdi,rbx
    0x2765355: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x276535a: lea    rdi,[rip+0x7a3c8e]        # 2f08fef <typeinfo name for GameCore::Cache::Game::Instance+0x7f>
    0x2765361: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x2765366: pop    rbx
    0x2765367: jmp    1e65e10 <GameCore::Cache::GameNationalParks::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x2765320";
}
// XP2 pending 0x2765400
void GameCore::Cache::GameNationalParks::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x2765400: lea    rdi,[rip+0x149d349]        # 3c02750 <GameCore::Cache::GameNationalParks::EventStream::ms_aEventInstances>
    0x2765407: jmp    1e77500 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x2765400";
}
// XP2 pending 0x2765420
const char * GameCore::Cache::GameNationalParks::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x2765420: lea    rax,[rip+0x7a7f24]        # 2f0d34b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x4fb>
    0x2765427: ret
    */
    throw "TODO: reconstruct 0x2765420";
}
// XP2 pending 0x2765430
void GameCore::Cache::GameNationalParks::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2765430: push   rbp
    0x2765431: push   r14
    0x2765433: push   rbx
    0x2765434: sub    rsp,0x20
    0x2765438: mov    rbx,rsi
    0x276543b: lea    r14,[rsp+0x8]
    0x2765440: mov    rdi,r14
    0x2765443: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2765448: mov    rdi,rbx
    0x276544b: mov    rsi,r14
    0x276544e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2765453: mov    rdi,rbx
    0x2765456: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x276545b: mov    DWORD PTR [rax],0xb9588eb8
    0x2765461: lea    r14,[rip+0x149d2e8]        # 3c02750 <GameCore::Cache::GameNationalParks::EventStream::ms_aEventInstances>
    0x2765468: mov    rdi,r14
    0x276546b: call   1efaec0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::size() const@plt>
    0x2765470: mov    ebp,eax
    0x2765472: mov    rdi,rbx
    0x2765475: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x276547a: mov    DWORD PTR [rax+0x4],ebp
    0x276547d: mov    rdi,r14
    0x2765480: call   1e388a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::capacity() const@plt>
    0x2765485: mov    ebp,eax
    0x2765487: mov    rdi,rbx
    0x276548a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x276548f: mov    DWORD PTR [rax+0x8],ebp
    0x2765492: mov    rdi,r14
    0x2765495: call   1faaff0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::entry_size() const@plt>
    0x276549a: mov    ebp,eax
    0x276549c: mov    rdi,rbx
    0x276549f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27654a4: mov    DWORD PTR [rax+0x14],ebp
    0x27654a7: mov    rdi,r14
    0x27654aa: call   1f34d30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::max_allocated() const@plt>
    0x27654af: mov    ebp,eax
    0x27654b1: mov    rdi,rbx
    0x27654b4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27654b9: mov    DWORD PTR [rax+0xc],ebp
    0x27654bc: add    rsp,0x20
    0x27654c0: pop    rbx
    0x27654c1: pop    r14
    0x27654c3: pop    rbp
    0x27654c4: ret
    */
    throw "TODO: reconstruct 0x2765430";
}
// XP2 pending 0x2765370
void GameCore::Cache::GameNationalParks::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x2765370: push   r15
    0x2765372: push   r14
    0x2765374: push   r12
    0x2765376: push   rbx
    0x2765377: sub    rsp,0x68
    0x276537b: mov    r14,QWORD PTR [rip+0x13afbce]        # 3b14f50 <GameCore::Cache::GameNationalParks::EventStream::Manager::OnNationalParksChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13af9c0>
    0x2765382: lea    r12,[rsp+0x50]
    0x2765387: mov    rdi,r12
    0x276538a: mov    rsi,r14
    0x276538d: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2765392: mov    r15,QWORD PTR [rip+0x13b5157]        # 3b1a4f0 <GameCore::Cache::GameNationalParks::EventStream::Manager::OnGameNationalParksCacheUpdate(GameCore::Events::CacheEventData const&)+0x13b4f00>
    0x2765399: lea    rbx,[rsp+0x38]
    0x276539e: mov    rdi,rbx
    0x27653a1: mov    rsi,r15
    0x27653a4: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27653a9: mov    edi,0xbe698d56
    0x27653ae: mov    rsi,r12
    0x27653b1: mov    rdx,rbx
    0x27653b4: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27653b9: lea    r12,[rsp+0x20]
    0x27653be: mov    rdi,r12
    0x27653c1: mov    rsi,r14
    0x27653c4: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27653c9: lea    rbx,[rsp+0x8]
    0x27653ce: mov    rdi,rbx
    0x27653d1: mov    rsi,r15
    0x27653d4: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27653d9: mov    edi,0x6359a82c
    0x27653de: mov    rsi,r12
    0x27653e1: mov    rdx,rbx
    0x27653e4: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27653e9: add    rsp,0x68
    0x27653ed: pop    rbx
    0x27653ee: pop    r12
    0x27653f0: pop    r14
    0x27653f2: pop    r15
    0x27653f4: ret
    */
    throw "TODO: reconstruct 0x2765370";
}
// XP2 pending 0x2765410
void GameCore::Cache::GameNationalParks::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x2765410: ret
    */
    throw "TODO: reconstruct 0x2765410";
}
// XP2 pending 0x2765590
void GameCore::Cache::GameNationalParks::EventStream::Manager::OnNationalParksChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2765590: push   rbp
    0x2765591: push   r15
    0x2765593: push   r14
    0x2765595: push   rbx
    0x2765596: push   rax
    0x2765597: mov    r14d,edi
    0x276559a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x276559f: xor    esi,esi
    0x27655a1: call   1f35c10 <GameCore::Cache::GameNationalParks::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x27655a6: mov    ebp,eax
    0x27655a8: cmp    ebp,0xffffffff
    0x27655ab: je     27655db
    0x27655ad: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27655b2: mov    rbx,rax
    0x27655b5: mov    rax,QWORD PTR [rbx]
    0x27655b8: mov    r15,QWORD PTR [rax+0xb8]
    0x27655bf: mov    rdi,rsp
    0x27655c2: mov    esi,0xb9588eb8
    0x27655c7: mov    edx,ebp
    0x27655c9: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27655ce: mov    rdx,QWORD PTR [rsp]
    0x27655d2: mov    rdi,rbx
    0x27655d5: mov    esi,r14d
    0x27655d8: call   r15
    0x27655db: add    rsp,0x8
    0x27655df: pop    rbx
    0x27655e0: pop    r14
    0x27655e2: pop    r15
    0x27655e4: pop    rbp
    0x27655e5: ret
    */
    throw "TODO: reconstruct 0x2765590";
}
// XP2 pending 0x27655f0
void GameCore::Cache::GameNationalParks::EventStream::Manager::OnGameNationalParksCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27655f0: cmp    DWORD PTR [rdi+0x8],0xb9588eb8
    0x27655f7: jne    2765601
    0x27655f9: mov    edi,DWORD PTR [rdi+0xc]
    0x27655fc: jmp    1ebfb30 <GameCore::Cache::GameNationalParks::EventStream::Manager::Process(unsigned int)@plt>
    0x2765601: ret
    */
    throw "TODO: reconstruct 0x27655f0";
}
#endif // XP2 scaffold
