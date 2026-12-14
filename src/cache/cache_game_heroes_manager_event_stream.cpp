
#if 0 // XP2 scaffold
// GameCore::Cache::GameHeroesManager::EventStream::Entry
// XP2 pending 0x275cca0
GameCore::Cache::GameHeroesManager::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x275cca0: jmp    1f9c140 <GameCore::Cache::Game::HeroesManager::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x275cca0";
}
// XP2 pending 0x275d660
GameCore::Cache::GameHeroesManager::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x275d660: jmp    1e11bc0 <GameCore::Cache::Game::HeroesManager::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x275d660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameHeroesManager::EventStream::Manager
// XP2 pending 0x275c700
GameCore::Cache::GameHeroesManager::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x275c700: push   rbx
    0x275c701: mov    rbx,rdi
    0x275c704: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x275c709: mov    rax,QWORD PTR [rip+0x13bd660]        # 3b19d70 <vtable for GameCore::Cache::GameHeroesManager::EventStream::Manager+0x64160>
    0x275c710: add    rax,0x10
    0x275c714: mov    QWORD PTR [rbx],rax
    0x275c717: pop    rbx
    0x275c718: ret
    */
    throw "TODO: reconstruct 0x275c700";
}
// XP2 pending 0x275c480
uint GameCore::Cache::GameHeroesManager::EventStream::Manager::Add(const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    /* XP2 assembly
    0x275c480: push   rbp
    0x275c481: push   rbx
    0x275c482: push   rax
    0x275c483: lea    rbx,[rip+0x14a6116]        # 3c025a0 <GameCore::Cache::GameHeroesManager::EventStream::ms_aEventInstances>
    0x275c48a: mov    rdi,rbx
    0x275c48d: call   1e376d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::Alloc()@plt>
    0x275c492: mov    ebp,eax
    0x275c494: mov    rdi,rbx
    0x275c497: mov    esi,ebp
    0x275c499: call   1ef8d60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::operator[](unsigned int)@plt>
    0x275c49e: mov    rbx,rax
    0x275c4a1: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x275c4a6: mov    rdi,rax
    0x275c4a9: mov    rsi,rbx
    0x275c4ac: call   1ee6f40 <GameCore::Cache::Game::HeroesManager::Fill(GameCore::Game::HeroesManager const*, GameCore::Cache::Game::HeroesManager::Values&)@plt>
    0x275c4b1: mov    eax,ebp
    0x275c4b3: add    rsp,0x8
    0x275c4b7: pop    rbx
    0x275c4b8: pop    rbp
    0x275c4b9: ret
    */
    throw "TODO: reconstruct 0x275c480";
}
// XP2 pending 0x275c4c0
void GameCore::Cache::GameHeroesManager::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x275c4c0: push   r14
    0x275c4c2: push   rbx
    0x275c4c3: push   rax
    0x275c4c4: mov    ebx,edi
    0x275c4c6: lea    rdi,[rip+0x14a60d3]        # 3c025a0 <GameCore::Cache::GameHeroesManager::EventStream::ms_aEventInstances>
    0x275c4cd: mov    esi,ebx
    0x275c4cf: call   1ebe7c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::is_element_valid(unsigned int) const@plt>
    0x275c4d4: test   al,al
    0x275c4d6: je     275c50f
    0x275c4d8: lea    rdi,[rip+0x14a60c1]        # 3c025a0 <GameCore::Cache::GameHeroesManager::EventStream::ms_aEventInstances>
    0x275c4df: mov    esi,ebx
    0x275c4e1: call   1ef8d60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::operator[](unsigned int)@plt>
    0x275c4e6: mov    r14,rax
    0x275c4e9: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x275c4ee: mov    rdi,rax
    0x275c4f1: call   1e0c430 <GameCore::Cache::Game::Instance::EditHeroesManager()@plt>
    0x275c4f6: mov    rdi,rax
    0x275c4f9: mov    rsi,r14
    0x275c4fc: call   1f8fd10 <GameCore::Cache::Game::HeroesManager::Update(GameCore::Cache::Game::HeroesManager::Values const&)@plt>
    0x275c501: mov    edi,ebx
    0x275c503: add    rsp,0x8
    0x275c507: pop    rbx
    0x275c508: pop    r14
    0x275c50a: jmp    1e765b0 <GameCore::Cache::GameHeroesManager::EventStream::Manager::Destroy(unsigned int)@plt>
    0x275c50f: add    rsp,0x8
    0x275c513: pop    rbx
    0x275c514: pop    r14
    0x275c516: ret
    */
    throw "TODO: reconstruct 0x275c4c0";
}
// XP2 pending 0x275c520
void GameCore::Cache::GameHeroesManager::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x275c520: mov    eax,edi
    0x275c522: lea    rdi,[rip+0x14a6077]        # 3c025a0 <GameCore::Cache::GameHeroesManager::EventStream::ms_aEventInstances>
    0x275c529: mov    esi,eax
    0x275c52b: jmp    1f519a0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x275c520";
}
// XP2 pending 0x275c530
void GameCore::Cache::GameHeroesManager::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x275c530: lea    rdi,[rip+0x14a6069]        # 3c025a0 <GameCore::Cache::GameHeroesManager::EventStream::ms_aEventInstances>
    0x275c537: jmp    1e71ca0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::clear()@plt>
    */
    throw "TODO: reconstruct 0x275c530";
}
// XP2 pending 0x275c2a0
void GameCore::Cache::GameHeroesManager::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x275c2a0: push   rbx
    0x275c2a1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x275c2a6: lea    rdx,[rip+0x7acaeb]        # 2f08d98 <typeinfo name for GameCore::Cache::GameGreatPeople::EventStream::Manager+0x38>
    0x275c2ad: mov    edi,0x8
    0x275c2b2: mov    ecx,0x1d
    0x275c2b7: mov    r8d,0x33
    0x275c2bd: xor    r9d,r9d
    0x275c2c0: mov    esi,eax
    0x275c2c2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x275c2c7: mov    rbx,rax
    0x275c2ca: mov    rdi,rbx
    0x275c2cd: call   1edcad0 <GameCore::Cache::GameHeroesManager::EventStream::Manager::Manager()@plt>
    0x275c2d2: mov    rdi,rbx
    0x275c2d5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x275c2da: lea    rdi,[rip+0x7acb17]        # 2f08df8 <typeinfo name for GameCore::Cache::GameGreatPeople::EventStream::Manager+0x98>
    0x275c2e1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x275c2e6: pop    rbx
    0x275c2e7: jmp    1fa8720 <GameCore::Cache::GameHeroesManager::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x275c2a0";
}
// XP2 pending 0x275c3b0
void GameCore::Cache::GameHeroesManager::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x275c3b0: lea    rdi,[rip+0x14a61e9]        # 3c025a0 <GameCore::Cache::GameHeroesManager::EventStream::ms_aEventInstances>
    0x275c3b7: jmp    1f82ea0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x275c3b0";
}
// XP2 pending 0x275c3d0
const char * GameCore::Cache::GameHeroesManager::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x275c3d0: lea    rax,[rip+0x7b0f44]        # 2f0d31b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x4cb>
    0x275c3d7: ret
    */
    throw "TODO: reconstruct 0x275c3d0";
}
// XP2 pending 0x275c3e0
void GameCore::Cache::GameHeroesManager::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x275c3e0: push   rbp
    0x275c3e1: push   r14
    0x275c3e3: push   rbx
    0x275c3e4: sub    rsp,0x20
    0x275c3e8: mov    rbx,rsi
    0x275c3eb: lea    r14,[rsp+0x8]
    0x275c3f0: mov    rdi,r14
    0x275c3f3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x275c3f8: mov    rdi,rbx
    0x275c3fb: mov    rsi,r14
    0x275c3fe: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x275c403: mov    rdi,rbx
    0x275c406: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275c40b: mov    DWORD PTR [rax],0xa1fce661
    0x275c411: lea    r14,[rip+0x14a6188]        # 3c025a0 <GameCore::Cache::GameHeroesManager::EventStream::ms_aEventInstances>
    0x275c418: mov    rdi,r14
    0x275c41b: call   1e9e770 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::size() const@plt>
    0x275c420: mov    ebp,eax
    0x275c422: mov    rdi,rbx
    0x275c425: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275c42a: mov    DWORD PTR [rax+0x4],ebp
    0x275c42d: mov    rdi,r14
    0x275c430: call   1f38390 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::capacity() const@plt>
    0x275c435: mov    ebp,eax
    0x275c437: mov    rdi,rbx
    0x275c43a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275c43f: mov    DWORD PTR [rax+0x8],ebp
    0x275c442: mov    rdi,r14
    0x275c445: call   1e6ae10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::entry_size() const@plt>
    0x275c44a: mov    ebp,eax
    0x275c44c: mov    rdi,rbx
    0x275c44f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275c454: mov    DWORD PTR [rax+0x14],ebp
    0x275c457: mov    rdi,r14
    0x275c45a: call   1e4ae20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::max_allocated() const@plt>
    0x275c45f: mov    ebp,eax
    0x275c461: mov    rdi,rbx
    0x275c464: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275c469: mov    DWORD PTR [rax+0xc],ebp
    0x275c46c: add    rsp,0x20
    0x275c470: pop    rbx
    0x275c471: pop    r14
    0x275c473: pop    rbp
    0x275c474: ret
    */
    throw "TODO: reconstruct 0x275c3e0";
}
// XP2 pending 0x275c2f0
void GameCore::Cache::GameHeroesManager::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x275c2f0: push   r15
    0x275c2f2: push   r14
    0x275c2f4: push   rbx
    0x275c2f5: sub    rsp,0x90
    0x275c2fc: mov    rsi,QWORD PTR [rip+0x13b42ed]        # 3b105f0 <GameCore::Cache::GameHeroesManager::EventStream::Manager::OnHeroDiscovered(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13b40b0>
    0x275c303: lea    r15,[rsp+0x78]
    0x275c308: mov    rdi,r15
    0x275c30b: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x275c310: mov    r14,QWORD PTR [rip+0x13b8019]        # 3b14330 <GameCore::Cache::GameHeroesManager::EventStream::Manager::OnGameHeroesManagerCacheUpdate(GameCore::Events::CacheEventData const&)+0x13b7d90>
    0x275c317: lea    rbx,[rsp+0x60]
    0x275c31c: mov    rdi,rbx
    0x275c31f: mov    rsi,r14
    0x275c322: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x275c327: mov    edi,0xf133f3c8
    0x275c32c: mov    rsi,r15
    0x275c32f: mov    rdx,rbx
    0x275c332: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x275c337: mov    rsi,QWORD PTR [rip+0x13bca62]        # 3b18da0 <GameCore::Cache::GameHeroesManager::EventStream::Manager::OnHeroUnitCreated(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13bc7e0>
    0x275c33e: lea    r15,[rsp+0x48]
    0x275c343: mov    rdi,r15
    0x275c346: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x275c34b: lea    rbx,[rsp+0x30]
    0x275c350: mov    rdi,rbx
    0x275c353: mov    rsi,r14
    0x275c356: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x275c35b: mov    edi,0x9b294d70
    0x275c360: mov    rsi,r15
    0x275c363: mov    rdx,rbx
    0x275c366: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x275c36b: mov    rsi,QWORD PTR [rip+0x13bfcb6]        # 3b1c028 <GameCore::Cache::GameHeroesManager::EventStream::Manager::OnPlayerCanConstructChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13bfa08>
    0x275c372: lea    r15,[rsp+0x18]
    0x275c377: mov    rdi,r15
    0x275c37a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x275c37f: mov    rbx,rsp
    0x275c382: mov    rdi,rbx
    0x275c385: mov    rsi,r14
    0x275c388: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x275c38d: mov    edi,0xa8dbf775
    0x275c392: mov    rsi,r15
    0x275c395: mov    rdx,rbx
    0x275c398: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x275c39d: add    rsp,0x90
    0x275c3a4: pop    rbx
    0x275c3a5: pop    r14
    0x275c3a7: pop    r15
    0x275c3a9: ret
    */
    throw "TODO: reconstruct 0x275c2f0";
}
// XP2 pending 0x275c3c0
void GameCore::Cache::GameHeroesManager::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x275c3c0: ret
    */
    throw "TODO: reconstruct 0x275c3c0";
}
// XP2 pending 0x275c540
void GameCore::Cache::GameHeroesManager::EventStream::Manager::OnHeroDiscovered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x275c540: push   rbp
    0x275c541: push   r15
    0x275c543: push   r14
    0x275c545: push   rbx
    0x275c546: push   rax
    0x275c547: mov    r14d,edi
    0x275c54a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x275c54f: xor    esi,esi
    0x275c551: call   1e26920 <GameCore::Cache::GameHeroesManager::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x275c556: mov    ebp,eax
    0x275c558: cmp    ebp,0xffffffff
    0x275c55b: je     275c58b
    0x275c55d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x275c562: mov    rbx,rax
    0x275c565: mov    rax,QWORD PTR [rbx]
    0x275c568: mov    r15,QWORD PTR [rax+0xb8]
    0x275c56f: mov    rdi,rsp
    0x275c572: mov    esi,0xa1fce661
    0x275c577: mov    edx,ebp
    0x275c579: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x275c57e: mov    rdx,QWORD PTR [rsp]
    0x275c582: mov    rdi,rbx
    0x275c585: mov    esi,r14d
    0x275c588: call   r15
    0x275c58b: add    rsp,0x8
    0x275c58f: pop    rbx
    0x275c590: pop    r14
    0x275c592: pop    r15
    0x275c594: pop    rbp
    0x275c595: ret
    */
    throw "TODO: reconstruct 0x275c540";
}
// XP2 pending 0x275c5c0
void GameCore::Cache::GameHeroesManager::EventStream::Manager::OnHeroUnitCreated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x275c5c0: push   rbp
    0x275c5c1: push   r15
    0x275c5c3: push   r14
    0x275c5c5: push   rbx
    0x275c5c6: push   rax
    0x275c5c7: mov    r14d,edi
    0x275c5ca: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x275c5cf: xor    esi,esi
    0x275c5d1: call   1e26920 <GameCore::Cache::GameHeroesManager::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x275c5d6: mov    ebp,eax
    0x275c5d8: cmp    ebp,0xffffffff
    0x275c5db: je     275c60b
    0x275c5dd: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x275c5e2: mov    rbx,rax
    0x275c5e5: mov    rax,QWORD PTR [rbx]
    0x275c5e8: mov    r15,QWORD PTR [rax+0xb8]
    0x275c5ef: mov    rdi,rsp
    0x275c5f2: mov    esi,0xa1fce661
    0x275c5f7: mov    edx,ebp
    0x275c5f9: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x275c5fe: mov    rdx,QWORD PTR [rsp]
    0x275c602: mov    rdi,rbx
    0x275c605: mov    esi,r14d
    0x275c608: call   r15
    0x275c60b: add    rsp,0x8
    0x275c60f: pop    rbx
    0x275c610: pop    r14
    0x275c612: pop    r15
    0x275c614: pop    rbp
    0x275c615: ret
    */
    throw "TODO: reconstruct 0x275c5c0";
}
// XP2 pending 0x275c620
void GameCore::Cache::GameHeroesManager::EventStream::Manager::OnPlayerCanConstructChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x275c620: push   rbp
    0x275c621: push   r15
    0x275c623: push   r14
    0x275c625: push   rbx
    0x275c626: push   rax
    0x275c627: mov    r14d,edi
    0x275c62a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x275c62f: xor    esi,esi
    0x275c631: call   1e26920 <GameCore::Cache::GameHeroesManager::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x275c636: mov    ebp,eax
    0x275c638: cmp    ebp,0xffffffff
    0x275c63b: je     275c66b
    0x275c63d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x275c642: mov    rbx,rax
    0x275c645: mov    rax,QWORD PTR [rbx]
    0x275c648: mov    r15,QWORD PTR [rax+0xb8]
    0x275c64f: mov    rdi,rsp
    0x275c652: mov    esi,0xa1fce661
    0x275c657: mov    edx,ebp
    0x275c659: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x275c65e: mov    rdx,QWORD PTR [rsp]
    0x275c662: mov    rdi,rbx
    0x275c665: mov    esi,r14d
    0x275c668: call   r15
    0x275c66b: add    rsp,0x8
    0x275c66f: pop    rbx
    0x275c670: pop    r14
    0x275c672: pop    r15
    0x275c674: pop    rbp
    0x275c675: ret
    */
    throw "TODO: reconstruct 0x275c620";
}
// XP2 pending 0x275c5a0
void GameCore::Cache::GameHeroesManager::EventStream::Manager::OnGameHeroesManagerCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x275c5a0: cmp    DWORD PTR [rdi+0x8],0xa1fce661
    0x275c5a7: jne    275c5b1
    0x275c5a9: mov    edi,DWORD PTR [rdi+0xc]
    0x275c5ac: jmp    1f1fa70 <GameCore::Cache::GameHeroesManager::EventStream::Manager::Process(unsigned int)@plt>
    0x275c5b1: ret
    */
    throw "TODO: reconstruct 0x275c5a0";
}
#endif // XP2 scaffold
