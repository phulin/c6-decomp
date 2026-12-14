
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry
// XP2 pending 0x27db8e0
GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27db8e0: add    rdi,0x8
    0x27db8e4: jmp    1e16460 <GameCore::PlayerGreatPeoplePoints::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27db8e0";
}
// XP2 pending 0x27dc2e0
GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27dc2e0: add    rdi,0x8
    0x27dc2e4: jmp    1e383b0 <GameCore::PlayerGreatPeoplePoints::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27dc2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager
// XP2 pending 0x27db390
GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27db390: push   rbx
    0x27db391: mov    rbx,rdi
    0x27db394: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27db399: mov    rax,QWORD PTR [rip+0x132a838]        # 3b05bd8 <vtable for GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager+0x4db38>
    0x27db3a0: add    rax,0x10
    0x27db3a4: mov    QWORD PTR [rbx],rax
    0x27db3a7: pop    rbx
    0x27db3a8: ret
    */
    throw "TODO: reconstruct 0x27db390";
}
// XP2 pending 0x27db0f0
uint GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27db0f0: push   rbp
    0x27db0f1: push   r15
    0x27db0f3: push   r14
    0x27db0f5: push   rbx
    0x27db0f6: push   rax
    0x27db0f7: mov    rbx,rdi
    0x27db0fa: lea    r14,[rip+0x142821f]        # 3c03320 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::ms_aEventInstances>
    0x27db101: mov    rdi,r14
    0x27db104: call   1e77060 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::Alloc()@plt>
    0x27db109: mov    r15d,eax
    0x27db10c: mov    rdi,r14
    0x27db10f: mov    esi,r15d
    0x27db112: call   1e0d340 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::operator[](unsigned int)@plt>
    0x27db117: mov    rbp,rax
    0x27db11a: mov    rdi,rbx
    0x27db11d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27db122: mov    DWORD PTR [rbp+0x0],eax
    0x27db125: mov    rdi,rbx
    0x27db128: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x27db12d: lea    rsi,[rbp+0x8]
    0x27db131: mov    edx,0x1
    0x27db136: mov    rdi,rax
    0x27db139: call   1e96000 <GameCore::Cache::Player::GreatPeoplePoints::Fill(GameCore::Player::GreatPeoplePoints const*, GameCore::PlayerGreatPeoplePoints::Reflection::Variants1*, bool)@plt>
    0x27db13e: mov    eax,r15d
    0x27db141: add    rsp,0x8
    0x27db145: pop    rbx
    0x27db146: pop    r14
    0x27db148: pop    r15
    0x27db14a: pop    rbp
    0x27db14b: ret
    */
    throw "TODO: reconstruct 0x27db0f0";
}
// XP2 pending 0x27db200
void GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27db200: push   r14
    0x27db202: push   rbx
    0x27db203: push   rax
    0x27db204: mov    ebx,edi
    0x27db206: lea    rdi,[rip+0x1428113]        # 3c03320 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::ms_aEventInstances>
    0x27db20d: mov    esi,ebx
    0x27db20f: call   1fa44c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::is_element_valid(unsigned int) const@plt>
    0x27db214: test   al,al
    0x27db216: je     27db257
    0x27db218: lea    rdi,[rip+0x1428101]        # 3c03320 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::ms_aEventInstances>
    0x27db21f: mov    esi,ebx
    0x27db221: call   1e0d340 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::operator[](unsigned int)@plt>
    0x27db226: mov    r14,rax
    0x27db229: mov    edi,DWORD PTR [r14]
    0x27db22c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27db231: mov    rdi,rax
    0x27db234: call   1fa5f70 <GameCore::Cache::Player::Instance::EditGreatPeoplePoints()@plt>
    0x27db239: mov    edx,0x1
    0x27db23e: mov    rdi,rax
    0x27db241: mov    rsi,r14
    0x27db244: call   1efe480 <GameCore::Cache::Player::GreatPeoplePoints::Update(GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry const&, bool)@plt>
    0x27db249: mov    edi,ebx
    0x27db24b: add    rsp,0x8
    0x27db24f: pop    rbx
    0x27db250: pop    r14
    0x27db252: jmp    1e3d820 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27db257: add    rsp,0x8
    0x27db25b: pop    rbx
    0x27db25c: pop    r14
    0x27db25e: ret
    */
    throw "TODO: reconstruct 0x27db200";
}
// XP2 pending 0x27db260
void GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27db260: mov    eax,edi
    0x27db262: lea    rdi,[rip+0x14280b7]        # 3c03320 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::ms_aEventInstances>
    0x27db269: mov    esi,eax
    0x27db26b: jmp    1fac850 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27db260";
}
// XP2 pending 0x27db270
void GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27db270: lea    rdi,[rip+0x14280a9]        # 3c03320 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::ms_aEventInstances>
    0x27db277: jmp    1eefc00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27db270";
}
// XP2 pending 0x27db030
void GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27db030: push   rbx
    0x27db031: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27db036: lea    rdx,[rip+0x73a03b]        # 2f15078 <typeinfo name for GameCore::Cache::PlayerGovernors::EventStream::Manager+0x38>
    0x27db03d: mov    edi,0x8
    0x27db042: mov    ecx,0x1e
    0x27db047: mov    r8d,0x33
    0x27db04d: xor    r9d,r9d
    0x27db050: mov    esi,eax
    0x27db052: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27db057: mov    rbx,rax
    0x27db05a: mov    rdi,rbx
    0x27db05d: call   1f045a0 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Manager()@plt>
    0x27db062: mov    rdi,rbx
    0x27db065: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27db06a: lea    rdi,[rip+0x73a06c]        # 2f150dd <typeinfo name for GameCore::Cache::PlayerGovernors::EventStream::Manager+0x9d>
    0x27db071: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27db076: pop    rbx
    0x27db077: jmp    1eb7680 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27db030";
}
// XP2 pending 0x27db0d0
void GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27db0d0: lea    rdi,[rip+0x1428249]        # 3c03320 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::ms_aEventInstances>
    0x27db0d7: jmp    1fab320 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27db0d0";
}
// XP2 pending 0x27db2b0
void GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::PublishGreatPeoplePointsCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27db2b0: push   rbp
    0x27db2b1: push   r15
    0x27db2b3: push   r14
    0x27db2b5: push   rbx
    0x27db2b6: push   rax
    0x27db2b7: mov    r14d,edi
    0x27db2ba: mov    edi,esi
    0x27db2bc: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27db2c1: xor    esi,esi
    0x27db2c3: mov    rdi,rax
    0x27db2c6: call   1e96570 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27db2cb: mov    ebp,eax
    0x27db2cd: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27db2d2: mov    rbx,rax
    0x27db2d5: mov    rax,QWORD PTR [rbx]
    0x27db2d8: mov    r15,QWORD PTR [rax+0xb8]
    0x27db2df: mov    rdi,rsp
    0x27db2e2: mov    esi,0xd8e21d4e
    0x27db2e7: mov    edx,ebp
    0x27db2e9: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27db2ee: mov    rdx,QWORD PTR [rsp]
    0x27db2f2: mov    rdi,rbx
    0x27db2f5: mov    esi,r14d
    0x27db2f8: call   r15
    0x27db2fb: add    rsp,0x8
    0x27db2ff: pop    rbx
    0x27db300: pop    r14
    0x27db302: pop    r15
    0x27db304: pop    rbp
    0x27db305: ret
    */
    throw "TODO: reconstruct 0x27db2b0";
}
// XP2 pending 0x27db150
const char * GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27db150: lea    rax,[rip+0x73515e]        # 2f102b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2f5>
    0x27db157: ret
    */
    throw "TODO: reconstruct 0x27db150";
}
// XP2 pending 0x27db160
void GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27db160: push   rbp
    0x27db161: push   r14
    0x27db163: push   rbx
    0x27db164: sub    rsp,0x20
    0x27db168: mov    rbx,rsi
    0x27db16b: lea    r14,[rsp+0x8]
    0x27db170: mov    rdi,r14
    0x27db173: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27db178: mov    rdi,rbx
    0x27db17b: mov    rsi,r14
    0x27db17e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27db183: mov    rdi,rbx
    0x27db186: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27db18b: mov    DWORD PTR [rax],0xd8e21d4e
    0x27db191: lea    r14,[rip+0x1428188]        # 3c03320 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::ms_aEventInstances>
    0x27db198: mov    rdi,r14
    0x27db19b: call   1e007d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::size() const@plt>
    0x27db1a0: mov    ebp,eax
    0x27db1a2: mov    rdi,rbx
    0x27db1a5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27db1aa: mov    DWORD PTR [rax+0x4],ebp
    0x27db1ad: mov    rdi,r14
    0x27db1b0: call   1e64c60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::capacity() const@plt>
    0x27db1b5: mov    ebp,eax
    0x27db1b7: mov    rdi,rbx
    0x27db1ba: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27db1bf: mov    DWORD PTR [rax+0x8],ebp
    0x27db1c2: mov    rdi,r14
    0x27db1c5: call   1e919c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::entry_size() const@plt>
    0x27db1ca: mov    ebp,eax
    0x27db1cc: mov    rdi,rbx
    0x27db1cf: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27db1d4: mov    DWORD PTR [rax+0x14],ebp
    0x27db1d7: mov    rdi,r14
    0x27db1da: call   1edaf80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::max_allocated() const@plt>
    0x27db1df: mov    ebp,eax
    0x27db1e1: mov    rdi,rbx
    0x27db1e4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27db1e9: mov    DWORD PTR [rax+0xc],ebp
    0x27db1ec: add    rsp,0x20
    0x27db1f0: pop    rbx
    0x27db1f1: pop    r14
    0x27db1f3: pop    rbp
    0x27db1f4: ret
    */
    throw "TODO: reconstruct 0x27db160";
}
// XP2 pending 0x27db080
void GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27db080: push   r14
    0x27db082: push   rbx
    0x27db083: sub    rsp,0x38
    0x27db087: mov    rsi,QWORD PTR [rip+0x132bcf2]        # 3b06d80 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::OnGreatPeoplePointsChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x132bb00>
    0x27db08e: lea    r14,[rsp+0x20]
    0x27db093: mov    rdi,r14
    0x27db096: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27db09b: mov    rsi,QWORD PTR [rip+0x1331586]        # 3b0c628 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::OnPlayerGreatPeoplePointsCacheUpdate(GameCore::Events::CacheEventData const&)+0x1331398>
    0x27db0a2: lea    rbx,[rsp+0x8]
    0x27db0a7: mov    rdi,rbx
    0x27db0aa: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27db0af: mov    edi,0x884c48ce
    0x27db0b4: mov    rsi,r14
    0x27db0b7: mov    rdx,rbx
    0x27db0ba: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27db0bf: add    rsp,0x38
    0x27db0c3: pop    rbx
    0x27db0c4: pop    r14
    0x27db0c6: ret
    */
    throw "TODO: reconstruct 0x27db080";
}
// XP2 pending 0x27db0e0
void GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27db0e0: ret
    */
    throw "TODO: reconstruct 0x27db0e0";
}
// XP2 pending 0x27db280
void GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::OnGreatPeoplePointsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27db280: mov    esi,DWORD PTR [rsi+0x50]
    0x27db283: jmp    1f8c920 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::PublishGreatPeoplePointsCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27db280";
}
// XP2 pending 0x27db290
void GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::OnPlayerGreatPeoplePointsCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27db290: cmp    DWORD PTR [rdi+0x8],0xd8e21d4e
    0x27db297: jne    27db2a1
    0x27db299: mov    edi,DWORD PTR [rdi+0xc]
    0x27db29c: jmp    1e444e0 <GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::Process(unsigned int)@plt>
    0x27db2a1: ret
    */
    throw "TODO: reconstruct 0x27db290";
}
#endif // XP2 scaffold
