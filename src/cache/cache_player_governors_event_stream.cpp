
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerGovernors::EventStream::Entry
// XP2 pending 0x27d93f0
GameCore::Cache::PlayerGovernors::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27d93f0: add    rdi,0x8
    0x27d93f4: jmp    1e0bf50 <GameCore::Cache::Player::Governors::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27d93f0";
}
// XP2 pending 0x27d9470
GameCore::Cache::PlayerGovernors::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27d9470: add    rdi,0x8
    0x27d9474: jmp    1f341a0 <GameCore::Cache::Player::Governors::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27d9470";
}
// XP2 pending 0x27d9980
GameCore::Cache::PlayerGovernors::EventStream::Entry::Entry(GameCore::Cache::PlayerGovernors::EventStream::Entry &&) {
    /* XP2 assembly
    0x27d9980: mov    eax,DWORD PTR [rsi]
    0x27d9982: mov    DWORD PTR [rdi],eax
    0x27d9984: add    rdi,0x8
    0x27d9988: add    rsi,0x8
    0x27d998c: jmp    1f64d90 <GameCore::Cache::Player::Governors::Values::Values(GameCore::Cache::Player::Governors::Values&&)@plt>
    */
    throw "TODO: reconstruct 0x27d9980";
}
// XP2 pending 0x27da210
GameCore::Cache::PlayerGovernors::EventStream::Entry::Entry(const GameCore::Cache::PlayerGovernors::EventStream::Entry &) {
    /* XP2 assembly
    0x27da210: mov    eax,DWORD PTR [rsi]
    0x27da212: mov    DWORD PTR [rdi],eax
    0x27da214: add    rdi,0x8
    0x27da218: add    rsi,0x8
    0x27da21c: jmp    1f36c80 <GameCore::Cache::Player::Governors::Values::Values(GameCore::Cache::Player::Governors::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x27da210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerGovernors::EventStream::Manager
// XP2 pending 0x27d9380
GameCore::Cache::PlayerGovernors::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27d9380: push   rbx
    0x27d9381: mov    rbx,rdi
    0x27d9384: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27d9389: mov    rax,QWORD PTR [rip+0x1342a78]        # 3b1be08 <vtable for GameCore::Cache::PlayerGovernors::EventStream::Manager+0x63dc8>
    0x27d9390: add    rax,0x10
    0x27d9394: mov    QWORD PTR [rbx],rax
    0x27d9397: pop    rbx
    0x27d9398: ret
    */
    throw "TODO: reconstruct 0x27d9380";
}
// XP2 pending 0x27d9100
uint GameCore::Cache::PlayerGovernors::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27d9100: push   rbx
    0x27d9101: sub    rsp,0x80
    0x27d9108: mov    rbx,rdi
    0x27d910b: mov    rdi,rsp
    0x27d910e: call   1fb24a0 <GameCore::Cache::PlayerGovernors::EventStream::Entry::Entry()@plt>
    0x27d9113: mov    rdi,rbx
    0x27d9116: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27d911b: mov    DWORD PTR [rsp],eax
    0x27d911e: mov    rdi,rbx
    0x27d9121: call   1e0edc0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const*)@plt>
    0x27d9126: lea    rsi,[rsp+0x8]
    0x27d912b: mov    edx,0x1
    0x27d9130: mov    rdi,rax
    0x27d9133: call   1f78ad0 <GameCore::Cache::Player::Governors::Fill(GameCore::Player::Governors const*, GameCore::Cache::Player::Governors::Values&, bool)@plt>
    0x27d9138: lea    rdi,[rsp+0x38]
    0x27d913d: mov    rsi,rsp
    0x27d9140: call   1ed4be0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerGovernors::EventStream::Entry const&)@plt>
    0x27d9145: lea    rdi,[rip+0x142a184]        # 3c032d0 <GameCore::Cache::PlayerGovernors::EventStream::ms_aEventInstances>
    0x27d914c: lea    rsi,[rsp+0x38]
    0x27d9151: call   1ede2e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>&&)@plt>
    0x27d9156: mov    ebx,eax
    0x27d9158: lea    rdi,[rsp+0x38]
    0x27d915d: call   1f185d0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27d9162: mov    rdi,rsp
    0x27d9165: call   1e689a0 <GameCore::Cache::PlayerGovernors::EventStream::Entry::~Entry()@plt>
    0x27d916a: mov    eax,ebx
    0x27d916c: add    rsp,0x80
    0x27d9173: pop    rbx
    0x27d9174: ret
    0x27d9175: mov    rbx,rax
    0x27d9178: lea    rdi,[rsp+0x38]
    0x27d917d: call   1f185d0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27d9182: jmp    27d918b
    0x27d9184: jmp    27d9188
    0x27d9186: jmp    27d9188
    0x27d9188: mov    rbx,rax
    0x27d918b: mov    rdi,rsp
    0x27d918e: call   1e689a0 <GameCore::Cache::PlayerGovernors::EventStream::Entry::~Entry()@plt>
    0x27d9193: mov    rdi,rbx
    0x27d9196: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27d9100";
}
// XP2 pending 0x27d91a0
void GameCore::Cache::PlayerGovernors::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27d91a0: push   r14
    0x27d91a2: push   rbx
    0x27d91a3: push   rax
    0x27d91a4: mov    ebx,edi
    0x27d91a6: lea    rdi,[rip+0x142a123]        # 3c032d0 <GameCore::Cache::PlayerGovernors::EventStream::ms_aEventInstances>
    0x27d91ad: mov    esi,ebx
    0x27d91af: call   1e080e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::is_element_valid(unsigned int) const@plt>
    0x27d91b4: test   al,al
    0x27d91b6: je     27d91f2
    0x27d91b8: lea    rdi,[rip+0x142a111]        # 3c032d0 <GameCore::Cache::PlayerGovernors::EventStream::ms_aEventInstances>
    0x27d91bf: mov    esi,ebx
    0x27d91c1: call   1f4d930 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::operator[](unsigned int)@plt>
    0x27d91c6: mov    r14,rax
    0x27d91c9: mov    edi,DWORD PTR [r14]
    0x27d91cc: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27d91d1: mov    rdi,rax
    0x27d91d4: call   1f4bdd0 <GameCore::Cache::Player::Instance::EditGovernors()@plt>
    0x27d91d9: mov    rdi,rax
    0x27d91dc: mov    rsi,r14
    0x27d91df: call   1f79780 <GameCore::Cache::Player::Governors::Update(GameCore::Cache::PlayerGovernors::EventStream::Entry const&)@plt>
    0x27d91e4: mov    edi,ebx
    0x27d91e6: add    rsp,0x8
    0x27d91ea: pop    rbx
    0x27d91eb: pop    r14
    0x27d91ed: jmp    1ee4d60 <GameCore::Cache::PlayerGovernors::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27d91f2: add    rsp,0x8
    0x27d91f6: pop    rbx
    0x27d91f7: pop    r14
    0x27d91f9: ret
    */
    throw "TODO: reconstruct 0x27d91a0";
}
// XP2 pending 0x27d9200
void GameCore::Cache::PlayerGovernors::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27d9200: mov    eax,edi
    0x27d9202: lea    rdi,[rip+0x142a0c7]        # 3c032d0 <GameCore::Cache::PlayerGovernors::EventStream::ms_aEventInstances>
    0x27d9209: mov    esi,eax
    0x27d920b: jmp    1f3bf30 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27d9200";
}
// XP2 pending 0x27d9210
void GameCore::Cache::PlayerGovernors::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27d9210: lea    rdi,[rip+0x142a0b9]        # 3c032d0 <GameCore::Cache::PlayerGovernors::EventStream::ms_aEventInstances>
    0x27d9217: jmp    1eca510 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27d9210";
}
// XP2 pending 0x27d8e70
void GameCore::Cache::PlayerGovernors::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27d8e70: push   rbx
    0x27d8e71: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27d8e76: lea    rdx,[rip+0x73c161]        # 2f14fde <typeinfo name for GameCore::Cache::Player::EventStream::Manager+0x2e>
    0x27d8e7d: mov    edi,0x8
    0x27d8e82: mov    ecx,0x1f
    0x27d8e87: mov    r8d,0x33
    0x27d8e8d: xor    r9d,r9d
    0x27d8e90: mov    esi,eax
    0x27d8e92: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27d8e97: mov    rbx,rax
    0x27d8e9a: mov    rdi,rbx
    0x27d8e9d: call   1f247f0 <GameCore::Cache::PlayerGovernors::EventStream::Manager::Manager()@plt>
    0x27d8ea2: mov    rdi,rbx
    0x27d8ea5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27d8eaa: lea    rdi,[rip+0x6c4b68]        # 2e9da19 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x82e9>
    0x27d8eb1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27d8eb6: pop    rbx
    0x27d8eb7: jmp    1f52ce0 <GameCore::Cache::PlayerGovernors::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27d8e70";
}
// XP2 pending 0x27d9030
void GameCore::Cache::PlayerGovernors::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27d9030: lea    rdi,[rip+0x142a299]        # 3c032d0 <GameCore::Cache::PlayerGovernors::EventStream::ms_aEventInstances>
    0x27d9037: jmp    1e997c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27d9030";
}
// XP2 pending 0x27d92a0
void GameCore::Cache::PlayerGovernors::EventStream::Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27d92a0: push   rbp
    0x27d92a1: push   r15
    0x27d92a3: push   r14
    0x27d92a5: push   rbx
    0x27d92a6: push   rax
    0x27d92a7: mov    r14d,edi
    0x27d92aa: mov    edi,esi
    0x27d92ac: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27d92b1: xor    esi,esi
    0x27d92b3: mov    rdi,rax
    0x27d92b6: call   1e3fcc0 <GameCore::Cache::PlayerGovernors::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27d92bb: mov    ebp,eax
    0x27d92bd: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d92c2: mov    rbx,rax
    0x27d92c5: mov    rax,QWORD PTR [rbx]
    0x27d92c8: mov    r15,QWORD PTR [rax+0xb8]
    0x27d92cf: mov    rdi,rsp
    0x27d92d2: mov    esi,0xab584394
    0x27d92d7: mov    edx,ebp
    0x27d92d9: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27d92de: mov    rdx,QWORD PTR [rsp]
    0x27d92e2: mov    rdi,rbx
    0x27d92e5: mov    esi,r14d
    0x27d92e8: call   r15
    0x27d92eb: add    rsp,0x8
    0x27d92ef: pop    rbx
    0x27d92f0: pop    r14
    0x27d92f2: pop    r15
    0x27d92f4: pop    rbp
    0x27d92f5: ret
    */
    throw "TODO: reconstruct 0x27d92a0";
}
// XP2 pending 0x27d9050
const char * GameCore::Cache::PlayerGovernors::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27d9050: lea    rax,[rip+0x738364]        # 2f113bb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x22b>
    0x27d9057: ret
    */
    throw "TODO: reconstruct 0x27d9050";
}
// XP2 pending 0x27d9060
void GameCore::Cache::PlayerGovernors::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27d9060: push   rbp
    0x27d9061: push   r14
    0x27d9063: push   rbx
    0x27d9064: sub    rsp,0x20
    0x27d9068: mov    rbx,rsi
    0x27d906b: lea    r14,[rsp+0x8]
    0x27d9070: mov    rdi,r14
    0x27d9073: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27d9078: mov    rdi,rbx
    0x27d907b: mov    rsi,r14
    0x27d907e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27d9083: mov    rdi,rbx
    0x27d9086: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d908b: mov    DWORD PTR [rax],0xab584394
    0x27d9091: lea    r14,[rip+0x142a238]        # 3c032d0 <GameCore::Cache::PlayerGovernors::EventStream::ms_aEventInstances>
    0x27d9098: mov    rdi,r14
    0x27d909b: call   1faf860 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::size() const@plt>
    0x27d90a0: mov    ebp,eax
    0x27d90a2: mov    rdi,rbx
    0x27d90a5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d90aa: mov    DWORD PTR [rax+0x4],ebp
    0x27d90ad: mov    rdi,r14
    0x27d90b0: call   1e1d070 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::capacity() const@plt>
    0x27d90b5: mov    ebp,eax
    0x27d90b7: mov    rdi,rbx
    0x27d90ba: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d90bf: mov    DWORD PTR [rax+0x8],ebp
    0x27d90c2: mov    rdi,r14
    0x27d90c5: call   1f19f80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::entry_size() const@plt>
    0x27d90ca: mov    ebp,eax
    0x27d90cc: mov    rdi,rbx
    0x27d90cf: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d90d4: mov    DWORD PTR [rax+0x14],ebp
    0x27d90d7: mov    rdi,r14
    0x27d90da: call   1e0cbc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::max_allocated() const@plt>
    0x27d90df: mov    ebp,eax
    0x27d90e1: mov    rdi,rbx
    0x27d90e4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d90e9: mov    DWORD PTR [rax+0xc],ebp
    0x27d90ec: add    rsp,0x20
    0x27d90f0: pop    rbx
    0x27d90f1: pop    r14
    0x27d90f3: pop    rbp
    0x27d90f4: ret
    */
    throw "TODO: reconstruct 0x27d9060";
}
// XP2 pending 0x27d8ec0
void GameCore::Cache::PlayerGovernors::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27d8ec0: push   r15
    0x27d8ec2: push   r14
    0x27d8ec4: push   rbx
    0x27d8ec5: sub    rsp,0x120
    0x27d8ecc: mov    rsi,QWORD PTR [rip+0x13300dd]        # 3b08fb0 <GameCore::Cache::PlayerGovernors::EventStream::Manager::OnGovernorAppointed(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x132fd90>
    0x27d8ed3: lea    r15,[rsp+0x108]
    0x27d8edb: mov    rdi,r15
    0x27d8ede: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d8ee3: mov    r14,QWORD PTR [rip+0x13474b6]        # 3b203a0 <GameCore::Cache::PlayerGovernors::EventStream::Manager::OnPlayerGovernorsCacheUpdate(GameCore::Events::CacheEventData const&)+0x1347170>
    0x27d8eea: lea    rbx,[rsp+0xf0]
    0x27d8ef2: mov    rdi,rbx
    0x27d8ef5: mov    rsi,r14
    0x27d8ef8: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d8efd: mov    edi,0x69356374
    0x27d8f02: mov    rsi,r15
    0x27d8f05: mov    rdx,rbx
    0x27d8f08: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d8f0d: mov    rsi,QWORD PTR [rip+0x1340984]        # 3b19898 <GameCore::Cache::PlayerGovernors::EventStream::Manager::OnGovernorAssigned(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1340648>
    0x27d8f14: lea    r15,[rsp+0xd8]
    0x27d8f1c: mov    rdi,r15
    0x27d8f1f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d8f24: lea    rbx,[rsp+0xc0]
    0x27d8f2c: mov    rdi,rbx
    0x27d8f2f: mov    rsi,r14
    0x27d8f32: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d8f37: mov    edi,0xcf9c73f1
    0x27d8f3c: mov    rsi,r15
    0x27d8f3f: mov    rdx,rbx
    0x27d8f42: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d8f47: mov    rsi,QWORD PTR [rip+0x13455b2]        # 3b1e500 <GameCore::Cache::PlayerGovernors::EventStream::Manager::OnGovernorPointsChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13452a0>
    0x27d8f4e: lea    r15,[rsp+0xa8]
    0x27d8f56: mov    rdi,r15
    0x27d8f59: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d8f5e: lea    rbx,[rsp+0x90]
    0x27d8f66: mov    rdi,rbx
    0x27d8f69: mov    rsi,r14
    0x27d8f6c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d8f71: mov    edi,0xda3ef23d
    0x27d8f76: mov    rsi,r15
    0x27d8f79: mov    rdx,rbx
    0x27d8f7c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d8f81: mov    rsi,QWORD PTR [rip+0x1343e40]        # 3b1cdc8 <GameCore::Cache::PlayerGovernors::EventStream::Manager::OnGovernorChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1343b58>
    0x27d8f88: lea    r15,[rsp+0x78]
    0x27d8f8d: mov    rdi,r15
    0x27d8f90: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d8f95: lea    rbx,[rsp+0x60]
    0x27d8f9a: mov    rdi,rbx
    0x27d8f9d: mov    rsi,r14
    0x27d8fa0: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d8fa5: mov    edi,0xcb6c9e05
    0x27d8faa: mov    rsi,r15
    0x27d8fad: mov    rdx,rbx
    0x27d8fb0: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d8fb5: mov    rsi,QWORD PTR [rip+0x133c7ec]        # 3b157a8 <GameCore::Cache::PlayerGovernors::EventStream::Manager::OnGovernorPromoted(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x133c528>
    0x27d8fbc: lea    r15,[rsp+0x48]
    0x27d8fc1: mov    rdi,r15
    0x27d8fc4: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d8fc9: lea    rbx,[rsp+0x30]
    0x27d8fce: mov    rdi,rbx
    0x27d8fd1: mov    rsi,r14
    0x27d8fd4: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d8fd9: mov    edi,0x8c6b2399
    0x27d8fde: mov    rsi,r15
    0x27d8fe1: mov    rdx,rbx
    0x27d8fe4: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d8fe9: mov    rsi,QWORD PTR [rip+0x1348a38]        # 3b21a28 <GameCore::Cache::PlayerGovernors::EventStream::Manager::OnGovernorEjected(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1348798>
    0x27d8ff0: lea    r15,[rsp+0x18]
    0x27d8ff5: mov    rdi,r15
    0x27d8ff8: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d8ffd: mov    rbx,rsp
    0x27d9000: mov    rdi,rbx
    0x27d9003: mov    rsi,r14
    0x27d9006: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d900b: mov    edi,0xfcfe6900
    0x27d9010: mov    rsi,r15
    0x27d9013: mov    rdx,rbx
    0x27d9016: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d901b: add    rsp,0x120
    0x27d9022: pop    rbx
    0x27d9023: pop    r14
    0x27d9025: pop    r15
    0x27d9027: ret
    */
    throw "TODO: reconstruct 0x27d8ec0";
}
// XP2 pending 0x27d9040
void GameCore::Cache::PlayerGovernors::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27d9040: ret
    */
    throw "TODO: reconstruct 0x27d9040";
}
// XP2 pending 0x27d9220
void GameCore::Cache::PlayerGovernors::EventStream::Manager::OnGovernorAppointed(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d9220: mov    esi,DWORD PTR [rsi+0x50]
    0x27d9223: jmp    1f33e40 <GameCore::Cache::PlayerGovernors::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d9220";
}
// XP2 pending 0x27d9250
void GameCore::Cache::PlayerGovernors::EventStream::Manager::OnGovernorAssigned(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d9250: mov    esi,DWORD PTR [rsi+0x50]
    0x27d9253: jmp    1f33e40 <GameCore::Cache::PlayerGovernors::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d9250";
}
// XP2 pending 0x27d9260
void GameCore::Cache::PlayerGovernors::EventStream::Manager::OnGovernorPointsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d9260: mov    esi,DWORD PTR [rsi+0x50]
    0x27d9263: jmp    1f33e40 <GameCore::Cache::PlayerGovernors::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d9260";
}
// XP2 pending 0x27d9270
void GameCore::Cache::PlayerGovernors::EventStream::Manager::OnGovernorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d9270: mov    esi,DWORD PTR [rsi+0x50]
    0x27d9273: jmp    1f33e40 <GameCore::Cache::PlayerGovernors::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d9270";
}
// XP2 pending 0x27d9280
void GameCore::Cache::PlayerGovernors::EventStream::Manager::OnGovernorPromoted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d9280: mov    esi,DWORD PTR [rsi+0x50]
    0x27d9283: jmp    1f33e40 <GameCore::Cache::PlayerGovernors::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d9280";
}
// XP2 pending 0x27d9290
void GameCore::Cache::PlayerGovernors::EventStream::Manager::OnGovernorEjected(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d9290: mov    esi,DWORD PTR [rsi+0x50]
    0x27d9293: jmp    1f33e40 <GameCore::Cache::PlayerGovernors::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d9290";
}
// XP2 pending 0x27d9230
void GameCore::Cache::PlayerGovernors::EventStream::Manager::OnPlayerGovernorsCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27d9230: cmp    DWORD PTR [rdi+0x8],0xab584394
    0x27d9237: jne    27d9241
    0x27d9239: mov    edi,DWORD PTR [rdi+0xc]
    0x27d923c: jmp    1eb6210 <GameCore::Cache::PlayerGovernors::EventStream::Manager::Process(unsigned int)@plt>
    0x27d9241: ret
    */
    throw "TODO: reconstruct 0x27d9230";
}
#endif // XP2 scaffold
