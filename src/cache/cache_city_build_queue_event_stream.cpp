
#if 0 // XP2 scaffold
// GameCore::Cache::CityBuildQueue::EventStream::Entry
// XP2 pending 0x270cb10
GameCore::Cache::CityBuildQueue::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x270cb10: add    rdi,0x8
    0x270cb14: jmp    1e44520 <GameCore::Cache::City::BuildQueue::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x270cb10";
}
// XP2 pending 0x270d4d0
GameCore::Cache::CityBuildQueue::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x270d4d0: add    rdi,0x8
    0x270d4d4: jmp    1e7fb20 <GameCore::Cache::City::BuildQueue::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x270d4d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::CityBuildQueue::EventStream::Manager
// XP2 pending 0x270c580
GameCore::Cache::CityBuildQueue::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x270c580: push   rbx
    0x270c581: mov    rbx,rdi
    0x270c584: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x270c589: mov    rax,QWORD PTR [rip+0x1413288]        # 3b1f818 <vtable for GameCore::Cache::CityBuildQueue::EventStream::Manager+0x6aee8>
    0x270c590: add    rax,0x10
    0x270c594: mov    QWORD PTR [rbx],rax
    0x270c597: pop    rbx
    0x270c598: ret
    */
    throw "TODO: reconstruct 0x270c580";
}
// XP2 pending 0x270c380
uint GameCore::Cache::CityBuildQueue::EventStream::Manager::Add(const GameCore::City::Instance * pkCity, bool bChildObjects) {
    /* XP2 assembly
    0x270c380: push   rbp
    0x270c381: push   r15
    0x270c383: push   r14
    0x270c385: push   rbx
    0x270c386: push   rax
    0x270c387: mov    rbx,rdi
    0x270c38a: lea    r14,[rip+0x14f56ff]        # 3c01a90 <GameCore::Cache::CityBuildQueue::EventStream::ms_aEventInstances>
    0x270c391: mov    rdi,r14
    0x270c394: call   1f4f420 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::Alloc()@plt>
    0x270c399: mov    r15d,eax
    0x270c39c: mov    rdi,r14
    0x270c39f: mov    esi,r15d
    0x270c3a2: call   1e76e60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::operator[](unsigned int)@plt>
    0x270c3a7: mov    rbp,rax
    0x270c3aa: mov    rdi,rbx
    0x270c3ad: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x270c3b2: mov    DWORD PTR [rbp+0x0],eax
    0x270c3b5: mov    rdi,rbx
    0x270c3b8: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x270c3bd: mov    DWORD PTR [rbp+0x4],eax
    0x270c3c0: mov    rdi,rbx
    0x270c3c3: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270c3c8: lea    rsi,[rbp+0x8]
    0x270c3cc: mov    rdi,rax
    0x270c3cf: call   1fa90b0 <GameCore::Cache::City::BuildQueue::Fill(GameCore::City::BuildQueue const*, GameCore::Cache::City::BuildQueue::Values&)@plt>
    0x270c3d4: mov    eax,r15d
    0x270c3d7: add    rsp,0x8
    0x270c3db: pop    rbx
    0x270c3dc: pop    r14
    0x270c3de: pop    r15
    0x270c3e0: pop    rbp
    0x270c3e1: ret
    */
    throw "TODO: reconstruct 0x270c380";
}
// XP2 pending 0x270c3f0
void GameCore::Cache::CityBuildQueue::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x270c3f0: push   r14
    0x270c3f2: push   rbx
    0x270c3f3: push   rax
    0x270c3f4: mov    ebx,edi
    0x270c3f6: lea    rdi,[rip+0x14f5693]        # 3c01a90 <GameCore::Cache::CityBuildQueue::EventStream::ms_aEventInstances>
    0x270c3fd: mov    esi,ebx
    0x270c3ff: call   1f57fa0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::is_element_valid(unsigned int) const@plt>
    0x270c404: test   al,al
    0x270c406: je     270c447
    0x270c408: lea    rdi,[rip+0x14f5681]        # 3c01a90 <GameCore::Cache::CityBuildQueue::EventStream::ms_aEventInstances>
    0x270c40f: mov    esi,ebx
    0x270c411: call   1e76e60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::operator[](unsigned int)@plt>
    0x270c416: mov    r14,rax
    0x270c419: mov    edi,DWORD PTR [r14]
    0x270c41c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x270c421: mov    rdi,rax
    0x270c424: call   1e3e210 <GameCore::Cache::Player::Instance::EditCities()@plt>
    0x270c429: mov    edx,0x1
    0x270c42e: mov    rdi,rax
    0x270c431: mov    rsi,r14
    0x270c434: call   1ec7080 <GameCore::Cache::Player::Cities::Update(GameCore::Cache::CityBuildQueue::EventStream::Entry const&, bool)@plt>
    0x270c439: mov    edi,ebx
    0x270c43b: add    rsp,0x8
    0x270c43f: pop    rbx
    0x270c440: pop    r14
    0x270c442: jmp    1f791d0 <GameCore::Cache::CityBuildQueue::EventStream::Manager::Destroy(unsigned int)@plt>
    0x270c447: add    rsp,0x8
    0x270c44b: pop    rbx
    0x270c44c: pop    r14
    0x270c44e: ret
    */
    throw "TODO: reconstruct 0x270c3f0";
}
// XP2 pending 0x270c450
void GameCore::Cache::CityBuildQueue::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x270c450: mov    eax,edi
    0x270c452: lea    rdi,[rip+0x14f5637]        # 3c01a90 <GameCore::Cache::CityBuildQueue::EventStream::ms_aEventInstances>
    0x270c459: mov    esi,eax
    0x270c45b: jmp    1e356a0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x270c450";
}
// XP2 pending 0x270c460
void GameCore::Cache::CityBuildQueue::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x270c460: lea    rdi,[rip+0x14f5629]        # 3c01a90 <GameCore::Cache::CityBuildQueue::EventStream::ms_aEventInstances>
    0x270c467: jmp    1e9ffe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::clear()@plt>
    */
    throw "TODO: reconstruct 0x270c460";
}
// XP2 pending 0x270c4a0
void GameCore::Cache::CityBuildQueue::EventStream::Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x270c4a0: push   rbp
    0x270c4a1: push   r15
    0x270c4a3: push   r14
    0x270c4a5: push   rbx
    0x270c4a6: push   rax
    0x270c4a7: mov    r14d,edi
    0x270c4aa: mov    rdi,rsi
    0x270c4ad: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270c4b2: test   rax,rax
    0x270c4b5: je     270c4f1
    0x270c4b7: xor    esi,esi
    0x270c4b9: mov    rdi,rax
    0x270c4bc: call   1ea8fd0 <GameCore::Cache::CityBuildQueue::EventStream::Manager::Add(GameCore::City::Instance const*, bool)@plt>
    0x270c4c1: mov    ebp,eax
    0x270c4c3: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270c4c8: mov    rbx,rax
    0x270c4cb: mov    rax,QWORD PTR [rbx]
    0x270c4ce: mov    r15,QWORD PTR [rax+0xb8]
    0x270c4d5: mov    rdi,rsp
    0x270c4d8: mov    esi,0x5253e6ee
    0x270c4dd: mov    edx,ebp
    0x270c4df: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x270c4e4: mov    rdx,QWORD PTR [rsp]
    0x270c4e8: mov    rdi,rbx
    0x270c4eb: mov    esi,r14d
    0x270c4ee: call   r15
    0x270c4f1: add    rsp,0x8
    0x270c4f5: pop    rbx
    0x270c4f6: pop    r14
    0x270c4f8: pop    r15
    0x270c4fa: pop    rbp
    0x270c4fb: ret
    */
    throw "TODO: reconstruct 0x270c4a0";
}
// XP2 pending 0x270c160
void GameCore::Cache::CityBuildQueue::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x270c160: push   rbx
    0x270c161: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x270c166: lea    rdx,[rip+0x7fb9df]        # 2f07b4c <typeinfo name for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0xec>
    0x270c16d: mov    edi,0x8
    0x270c172: mov    ecx,0x1e
    0x270c177: mov    r8d,0x33
    0x270c17d: xor    r9d,r9d
    0x270c180: mov    esi,eax
    0x270c182: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x270c187: mov    rbx,rax
    0x270c18a: mov    rdi,rbx
    0x270c18d: call   1e2f240 <GameCore::Cache::CityBuildQueue::EventStream::Manager::Manager()@plt>
    0x270c192: mov    rdi,rbx
    0x270c195: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x270c19a: lea    rdi,[rip+0x7fba07]        # 2f07ba8 <typeinfo name for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0x148>
    0x270c1a1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x270c1a6: pop    rbx
    0x270c1a7: jmp    1e2c640 <GameCore::Cache::CityBuildQueue::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x270c160";
}
// XP2 pending 0x270c2b0
void GameCore::Cache::CityBuildQueue::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x270c2b0: lea    rdi,[rip+0x14f57d9]        # 3c01a90 <GameCore::Cache::CityBuildQueue::EventStream::ms_aEventInstances>
    0x270c2b7: jmp    1f3bfe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x270c2b0";
}
// XP2 pending 0x270c2d0
const char * GameCore::Cache::CityBuildQueue::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x270c2d0: lea    rax,[rip+0x7fdcdf]        # 2f09fb6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2a6>
    0x270c2d7: ret
    */
    throw "TODO: reconstruct 0x270c2d0";
}
// XP2 pending 0x270c2e0
void GameCore::Cache::CityBuildQueue::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x270c2e0: push   rbp
    0x270c2e1: push   r14
    0x270c2e3: push   rbx
    0x270c2e4: sub    rsp,0x20
    0x270c2e8: mov    rbx,rsi
    0x270c2eb: lea    r14,[rsp+0x8]
    0x270c2f0: mov    rdi,r14
    0x270c2f3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x270c2f8: mov    rdi,rbx
    0x270c2fb: mov    rsi,r14
    0x270c2fe: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x270c303: mov    rdi,rbx
    0x270c306: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x270c30b: mov    DWORD PTR [rax],0x5253e6ee
    0x270c311: lea    r14,[rip+0x14f5778]        # 3c01a90 <GameCore::Cache::CityBuildQueue::EventStream::ms_aEventInstances>
    0x270c318: mov    rdi,r14
    0x270c31b: call   1fb7fe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::size() const@plt>
    0x270c320: mov    ebp,eax
    0x270c322: mov    rdi,rbx
    0x270c325: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x270c32a: mov    DWORD PTR [rax+0x4],ebp
    0x270c32d: mov    rdi,r14
    0x270c330: call   1ed7120 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::capacity() const@plt>
    0x270c335: mov    ebp,eax
    0x270c337: mov    rdi,rbx
    0x270c33a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x270c33f: mov    DWORD PTR [rax+0x8],ebp
    0x270c342: mov    rdi,r14
    0x270c345: call   1f65590 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::entry_size() const@plt>
    0x270c34a: mov    ebp,eax
    0x270c34c: mov    rdi,rbx
    0x270c34f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x270c354: mov    DWORD PTR [rax+0x14],ebp
    0x270c357: mov    rdi,r14
    0x270c35a: call   1f8fc30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::max_allocated() const@plt>
    0x270c35f: mov    ebp,eax
    0x270c361: mov    rdi,rbx
    0x270c364: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x270c369: mov    DWORD PTR [rax+0xc],ebp
    0x270c36c: add    rsp,0x20
    0x270c370: pop    rbx
    0x270c371: pop    r14
    0x270c373: pop    rbp
    0x270c374: ret
    */
    throw "TODO: reconstruct 0x270c2e0";
}
// XP2 pending 0x270c1b0
void GameCore::Cache::CityBuildQueue::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x270c1b0: push   r15
    0x270c1b2: push   r14
    0x270c1b4: push   r12
    0x270c1b6: push   rbx
    0x270c1b7: sub    rsp,0xc8
    0x270c1be: mov    r14,QWORD PTR [rip+0x14058eb]        # 3b11ab0 <GameCore::Cache::CityBuildQueue::EventStream::Manager::OnBuildQueueChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1405640>
    0x270c1c5: lea    r12,[rsp+0xb0]
    0x270c1cd: mov    rdi,r12
    0x270c1d0: mov    rsi,r14
    0x270c1d3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x270c1d8: mov    r15,QWORD PTR [rip+0x1410179]        # 3b1c358 <GameCore::Cache::CityBuildQueue::EventStream::Manager::OnCityBuildQueueCacheUpdate(GameCore::Events::CacheEventData const&)+0x140fed8>
    0x270c1df: lea    rbx,[rsp+0x98]
    0x270c1e7: mov    rdi,rbx
    0x270c1ea: mov    rsi,r15
    0x270c1ed: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x270c1f2: mov    edi,0x2842ce14
    0x270c1f7: mov    rsi,r12
    0x270c1fa: mov    rdx,rbx
    0x270c1fd: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x270c202: lea    r12,[rsp+0x80]
    0x270c20a: mov    rdi,r12
    0x270c20d: mov    rsi,r14
    0x270c210: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x270c215: lea    rbx,[rsp+0x68]
    0x270c21a: mov    rdi,rbx
    0x270c21d: mov    rsi,r15
    0x270c220: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x270c225: mov    edi,0x4d2a6519
    0x270c22a: mov    rsi,r12
    0x270c22d: mov    rdx,rbx
    0x270c230: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x270c235: lea    r12,[rsp+0x50]
    0x270c23a: mov    rdi,r12
    0x270c23d: mov    rsi,r14
    0x270c240: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x270c245: lea    rbx,[rsp+0x38]
    0x270c24a: mov    rdi,rbx
    0x270c24d: mov    rsi,r15
    0x270c250: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x270c255: mov    edi,0x3182bc8e
    0x270c25a: mov    rsi,r12
    0x270c25d: mov    rdx,rbx
    0x270c260: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x270c265: lea    r12,[rsp+0x20]
    0x270c26a: mov    rdi,r12
    0x270c26d: mov    rsi,r14
    0x270c270: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x270c275: lea    rbx,[rsp+0x8]
    0x270c27a: mov    rdi,rbx
    0x270c27d: mov    rsi,r15
    0x270c280: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x270c285: mov    edi,0x92492f56
    0x270c28a: mov    rsi,r12
    0x270c28d: mov    rdx,rbx
    0x270c290: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x270c295: add    rsp,0xc8
    0x270c29c: pop    rbx
    0x270c29d: pop    r12
    0x270c29f: pop    r14
    0x270c2a1: pop    r15
    0x270c2a3: ret
    */
    throw "TODO: reconstruct 0x270c1b0";
}
// XP2 pending 0x270c2c0
void GameCore::Cache::CityBuildQueue::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x270c2c0: ret
    */
    throw "TODO: reconstruct 0x270c2c0";
}
// XP2 pending 0x270c470
void GameCore::Cache::CityBuildQueue::EventStream::Manager::OnBuildQueueChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x270c470: add    rsi,0x18
    0x270c474: jmp    1e27470 <GameCore::Cache::CityBuildQueue::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x270c470";
}
// XP2 pending 0x270c480
void GameCore::Cache::CityBuildQueue::EventStream::Manager::OnCityBuildQueueCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x270c480: cmp    DWORD PTR [rdi+0x8],0x5253e6ee
    0x270c487: jne    270c491
    0x270c489: mov    edi,DWORD PTR [rdi+0xc]
    0x270c48c: jmp    1ea8820 <GameCore::Cache::CityBuildQueue::EventStream::Manager::Process(unsigned int)@plt>
    0x270c491: ret
    */
    throw "TODO: reconstruct 0x270c480";
}
#endif // XP2 scaffold
