
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerStats::EventStream::Entry
// XP2 pending 0x27eae90
GameCore::Cache::PlayerStats::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27eae90: add    rdi,0x8
    0x27eae94: jmp    1f41e30 <GameCore::PlayerStats::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27eae90";
}
// XP2 pending 0x27eaf10
GameCore::Cache::PlayerStats::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27eaf10: add    rdi,0x8
    0x27eaf14: jmp    1fab990 <GameCore::PlayerStats::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27eaf10";
}
// XP2 pending 0x27eb430
GameCore::Cache::PlayerStats::EventStream::Entry::Entry(GameCore::Cache::PlayerStats::EventStream::Entry &&) {
    /* XP2 assembly
    0x27eb430: mov    eax,DWORD PTR [rsi]
    0x27eb432: mov    DWORD PTR [rdi],eax
    0x27eb434: add    rdi,0x8
    0x27eb438: add    rsi,0x8
    0x27eb43c: jmp    1f12d70 <GameCore::PlayerStats::Reflection::Variants1::Variants1(GameCore::PlayerStats::Reflection::Variants1&&)@plt>
    */
    throw "TODO: reconstruct 0x27eb430";
}
// XP2 pending 0x27ebaa0
GameCore::Cache::PlayerStats::EventStream::Entry::Entry(const GameCore::Cache::PlayerStats::EventStream::Entry &) {
    /* XP2 assembly
    0x27ebaa0: mov    eax,DWORD PTR [rsi]
    0x27ebaa2: mov    DWORD PTR [rdi],eax
    0x27ebaa4: add    rdi,0x8
    0x27ebaa8: add    rsi,0x8
    0x27ebaac: jmp    1ec3230 <GameCore::PlayerStats::Reflection::Variants1::Variants1(GameCore::PlayerStats::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27ebaa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerStats::EventStream::Manager
// XP2 pending 0x27eae20
GameCore::Cache::PlayerStats::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27eae20: push   rbx
    0x27eae21: mov    rbx,rdi
    0x27eae24: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27eae29: mov    rax,QWORD PTR [rip+0x131c958]        # 3b07788 <vtable for GameCore::Cache::PlayerStats::EventStream::Manager+0x4f4a8>
    0x27eae30: add    rax,0x10
    0x27eae34: mov    QWORD PTR [rbx],rax
    0x27eae37: pop    rbx
    0x27eae38: ret
    */
    throw "TODO: reconstruct 0x27eae20";
}
// XP2 pending 0x27eab50
uint GameCore::Cache::PlayerStats::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27eab50: push   rbx
    0x27eab51: sub    rsp,0x140
    0x27eab58: mov    rbx,rdi
    0x27eab5b: mov    rdi,rsp
    0x27eab5e: call   1f74290 <GameCore::Cache::PlayerStats::EventStream::Entry::Entry()@plt>
    0x27eab63: mov    rdi,rbx
    0x27eab66: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27eab6b: mov    DWORD PTR [rsp],eax
    0x27eab6e: mov    rdi,rbx
    0x27eab71: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x27eab76: lea    rsi,[rsp+0x8]
    0x27eab7b: mov    rdi,rax
    0x27eab7e: call   1e35620 <GameCore::Cache::Player::Stats::Fill(GameCore::Player::Stats const*, GameCore::PlayerStats::Reflection::Variants1*)@plt>
    0x27eab83: lea    rdi,[rsp+0x98]
    0x27eab8b: mov    rsi,rsp
    0x27eab8e: call   1eb3c90 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerStats::EventStream::Entry const&)@plt>
    0x27eab93: lea    rdi,[rip+0x14189d6]        # 3c03570 <GameCore::Cache::PlayerStats::EventStream::ms_aEventInstances>
    0x27eab9a: lea    rsi,[rsp+0x98]
    0x27eaba2: call   1f3e7c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>&&)@plt>
    0x27eaba7: mov    ebx,eax
    0x27eaba9: lea    rdi,[rsp+0x98]
    0x27eabb1: call   1ea25a0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27eabb6: mov    rdi,rsp
    0x27eabb9: call   1e5aaa0 <GameCore::Cache::PlayerStats::EventStream::Entry::~Entry()@plt>
    0x27eabbe: mov    eax,ebx
    0x27eabc0: add    rsp,0x140
    0x27eabc7: pop    rbx
    0x27eabc8: ret
    0x27eabc9: mov    rbx,rax
    0x27eabcc: lea    rdi,[rsp+0x98]
    0x27eabd4: call   1ea25a0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27eabd9: jmp    27eabe0
    0x27eabdb: jmp    27eabdd
    0x27eabdd: mov    rbx,rax
    0x27eabe0: mov    rdi,rsp
    0x27eabe3: call   1e5aaa0 <GameCore::Cache::PlayerStats::EventStream::Entry::~Entry()@plt>
    0x27eabe8: mov    rdi,rbx
    0x27eabeb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27eab50";
}
// XP2 pending 0x27eabf0
void GameCore::Cache::PlayerStats::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27eabf0: push   r14
    0x27eabf2: push   rbx
    0x27eabf3: push   rax
    0x27eabf4: mov    ebx,edi
    0x27eabf6: lea    rdi,[rip+0x1418973]        # 3c03570 <GameCore::Cache::PlayerStats::EventStream::ms_aEventInstances>
    0x27eabfd: mov    esi,ebx
    0x27eabff: call   1f671b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::is_element_valid(unsigned int) const@plt>
    0x27eac04: test   al,al
    0x27eac06: je     27eac47
    0x27eac08: lea    rdi,[rip+0x1418961]        # 3c03570 <GameCore::Cache::PlayerStats::EventStream::ms_aEventInstances>
    0x27eac0f: mov    esi,ebx
    0x27eac11: call   1f6c980 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::operator[](unsigned int)@plt>
    0x27eac16: mov    r14,rax
    0x27eac19: mov    edi,DWORD PTR [r14]
    0x27eac1c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27eac21: mov    rdi,rax
    0x27eac24: call   1e58bd0 <GameCore::Cache::Player::Instance::EditStats()@plt>
    0x27eac29: mov    edx,0x1
    0x27eac2e: mov    rdi,rax
    0x27eac31: mov    rsi,r14
    0x27eac34: call   1e41c40 <GameCore::Cache::Player::Stats::Update(GameCore::Cache::PlayerStats::EventStream::Entry const&, bool)@plt>
    0x27eac39: mov    edi,ebx
    0x27eac3b: add    rsp,0x8
    0x27eac3f: pop    rbx
    0x27eac40: pop    r14
    0x27eac42: jmp    1ea6f00 <GameCore::Cache::PlayerStats::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27eac47: add    rsp,0x8
    0x27eac4b: pop    rbx
    0x27eac4c: pop    r14
    0x27eac4e: ret
    */
    throw "TODO: reconstruct 0x27eabf0";
}
// XP2 pending 0x27eac50
void GameCore::Cache::PlayerStats::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27eac50: mov    eax,edi
    0x27eac52: lea    rdi,[rip+0x1418917]        # 3c03570 <GameCore::Cache::PlayerStats::EventStream::ms_aEventInstances>
    0x27eac59: mov    esi,eax
    0x27eac5b: jmp    1e9bc50 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27eac50";
}
// XP2 pending 0x27eac60
void GameCore::Cache::PlayerStats::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27eac60: lea    rdi,[rip+0x1418909]        # 3c03570 <GameCore::Cache::PlayerStats::EventStream::ms_aEventInstances>
    0x27eac67: jmp    1faf370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27eac60";
}
// XP2 pending 0x27ea8f0
void GameCore::Cache::PlayerStats::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27ea8f0: push   rbx
    0x27ea8f1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27ea8f6: lea    rdx,[rip+0x72ac5b]        # 2f15558 <typeinfo name for GameCore::Cache::PlayerResources::EventStream::Manager+0x38>
    0x27ea8fd: mov    edi,0x8
    0x27ea902: mov    ecx,0x1e
    0x27ea907: mov    r8d,0x33
    0x27ea90d: xor    r9d,r9d
    0x27ea910: mov    esi,eax
    0x27ea912: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27ea917: mov    rbx,rax
    0x27ea91a: mov    rdi,rbx
    0x27ea91d: call   1ec6e90 <GameCore::Cache::PlayerStats::EventStream::Manager::Manager()@plt>
    0x27ea922: mov    rdi,rbx
    0x27ea925: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27ea92a: lea    rdi,[rip+0x72ac80]        # 2f155b1 <typeinfo name for GameCore::Cache::PlayerResources::EventStream::Manager+0x91>
    0x27ea931: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27ea936: pop    rbx
    0x27ea937: jmp    1f13ad0 <GameCore::Cache::PlayerStats::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27ea8f0";
}
// XP2 pending 0x27eaa80
void GameCore::Cache::PlayerStats::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27eaa80: lea    rdi,[rip+0x1418ae9]        # 3c03570 <GameCore::Cache::PlayerStats::EventStream::ms_aEventInstances>
    0x27eaa87: jmp    1f7aba0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27eaa80";
}
// XP2 pending 0x27ead40
void GameCore::Cache::PlayerStats::EventStream::Manager::PublishStatsCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27ead40: push   rbp
    0x27ead41: push   r15
    0x27ead43: push   r14
    0x27ead45: push   rbx
    0x27ead46: push   rax
    0x27ead47: mov    r14d,edi
    0x27ead4a: mov    edi,esi
    0x27ead4c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ead51: xor    esi,esi
    0x27ead53: mov    rdi,rax
    0x27ead56: call   1e19260 <GameCore::Cache::PlayerStats::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27ead5b: mov    ebp,eax
    0x27ead5d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27ead62: mov    rbx,rax
    0x27ead65: mov    rax,QWORD PTR [rbx]
    0x27ead68: mov    r15,QWORD PTR [rax+0xb8]
    0x27ead6f: mov    rdi,rsp
    0x27ead72: mov    esi,0x8554af35
    0x27ead77: mov    edx,ebp
    0x27ead79: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27ead7e: mov    rdx,QWORD PTR [rsp]
    0x27ead82: mov    rdi,rbx
    0x27ead85: mov    esi,r14d
    0x27ead88: call   r15
    0x27ead8b: add    rsp,0x8
    0x27ead8f: pop    rbx
    0x27ead90: pop    r14
    0x27ead92: pop    r15
    0x27ead94: pop    rbp
    0x27ead95: ret
    */
    throw "TODO: reconstruct 0x27ead40";
}
// XP2 pending 0x27eaaa0
const char * GameCore::Cache::PlayerStats::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27eaaa0: lea    rax,[rip+0x725879]        # 2f10320 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x360>
    0x27eaaa7: ret
    */
    throw "TODO: reconstruct 0x27eaaa0";
}
// XP2 pending 0x27eaab0
void GameCore::Cache::PlayerStats::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27eaab0: push   rbp
    0x27eaab1: push   r14
    0x27eaab3: push   rbx
    0x27eaab4: sub    rsp,0x20
    0x27eaab8: mov    rbx,rsi
    0x27eaabb: lea    r14,[rsp+0x8]
    0x27eaac0: mov    rdi,r14
    0x27eaac3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27eaac8: mov    rdi,rbx
    0x27eaacb: mov    rsi,r14
    0x27eaace: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27eaad3: mov    rdi,rbx
    0x27eaad6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27eaadb: mov    DWORD PTR [rax],0x8554af35
    0x27eaae1: lea    r14,[rip+0x1418a88]        # 3c03570 <GameCore::Cache::PlayerStats::EventStream::ms_aEventInstances>
    0x27eaae8: mov    rdi,r14
    0x27eaaeb: call   1e9cf40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::size() const@plt>
    0x27eaaf0: mov    ebp,eax
    0x27eaaf2: mov    rdi,rbx
    0x27eaaf5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27eaafa: mov    DWORD PTR [rax+0x4],ebp
    0x27eaafd: mov    rdi,r14
    0x27eab00: call   1dffdb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::capacity() const@plt>
    0x27eab05: mov    ebp,eax
    0x27eab07: mov    rdi,rbx
    0x27eab0a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27eab0f: mov    DWORD PTR [rax+0x8],ebp
    0x27eab12: mov    rdi,r14
    0x27eab15: call   1f92e70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::entry_size() const@plt>
    0x27eab1a: mov    ebp,eax
    0x27eab1c: mov    rdi,rbx
    0x27eab1f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27eab24: mov    DWORD PTR [rax+0x14],ebp
    0x27eab27: mov    rdi,r14
    0x27eab2a: call   1e8aae0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::max_allocated() const@plt>
    0x27eab2f: mov    ebp,eax
    0x27eab31: mov    rdi,rbx
    0x27eab34: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27eab39: mov    DWORD PTR [rax+0xc],ebp
    0x27eab3c: add    rsp,0x20
    0x27eab40: pop    rbx
    0x27eab41: pop    r14
    0x27eab43: pop    rbp
    0x27eab44: ret
    */
    throw "TODO: reconstruct 0x27eaab0";
}
// XP2 pending 0x27ea940
void GameCore::Cache::PlayerStats::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27ea940: push   r15
    0x27ea942: push   r14
    0x27ea944: push   r12
    0x27ea946: push   rbx
    0x27ea947: sub    rsp,0xf8
    0x27ea94e: mov    rsi,QWORD PTR [rip+0x1328383]        # 3b12cd8 <GameCore::Cache::PlayerStats::EventStream::Manager::OnLocalPlayerStatsChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1328068>
    0x27ea955: lea    r15,[rsp+0xe0]
    0x27ea95d: mov    rdi,r15
    0x27ea960: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ea965: mov    r14,QWORD PTR [rip+0x132c484]        # 3b16df0 <GameCore::Cache::PlayerStats::EventStream::Manager::OnPlayerStatsCacheUpdate(GameCore::Events::CacheEventData const&)+0x132c160>
    0x27ea96c: lea    rbx,[rsp+0xc8]
    0x27ea974: mov    rdi,rbx
    0x27ea977: mov    rsi,r14
    0x27ea97a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ea97f: mov    edi,0x11c07b90
    0x27ea984: mov    rsi,r15
    0x27ea987: mov    rdx,rbx
    0x27ea98a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ea98f: mov    r15,QWORD PTR [rip+0x1323c62]        # 3b0e5f8 <GameCore::Cache::PlayerStats::EventStream::Manager::OnStatsChangedByPlayerEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1323948>
    0x27ea996: lea    r12,[rsp+0xb0]
    0x27ea99e: mov    rdi,r12
    0x27ea9a1: mov    rsi,r15
    0x27ea9a4: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ea9a9: lea    rbx,[rsp+0x98]
    0x27ea9b1: mov    rdi,rbx
    0x27ea9b4: mov    rsi,r14
    0x27ea9b7: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ea9bc: mov    edi,0xd7b3572b
    0x27ea9c1: mov    rsi,r12
    0x27ea9c4: mov    rdx,rbx
    0x27ea9c7: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ea9cc: lea    r12,[rsp+0x80]
    0x27ea9d4: mov    rdi,r12
    0x27ea9d7: mov    rsi,r15
    0x27ea9da: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ea9df: lea    rbx,[rsp+0x68]
    0x27ea9e4: mov    rdi,rbx
    0x27ea9e7: mov    rsi,r14
    0x27ea9ea: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ea9ef: mov    edi,0x8953f126
    0x27ea9f4: mov    rsi,r12
    0x27ea9f7: mov    rdx,rbx
    0x27ea9fa: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ea9ff: mov    rsi,QWORD PTR [rip+0x133633a]        # 3b20d40 <GameCore::Cache::PlayerStats::EventStream::Manager::OnStatsChangedByCity(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1336080>
    0x27eaa06: lea    r15,[rsp+0x50]
    0x27eaa0b: mov    rdi,r15
    0x27eaa0e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27eaa13: lea    rbx,[rsp+0x38]
    0x27eaa18: mov    rdi,rbx
    0x27eaa1b: mov    rsi,r14
    0x27eaa1e: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27eaa23: mov    edi,0x3182bc8e
    0x27eaa28: mov    rsi,r15
    0x27eaa2b: mov    rdx,rbx
    0x27eaa2e: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27eaa33: mov    rsi,QWORD PTR [rip+0x1324a66]        # 3b0f4a0 <GameCore::Cache::PlayerStats::EventStream::Manager::OnStatsChangedByUnit(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13247c0>
    0x27eaa3a: lea    r15,[rsp+0x20]
    0x27eaa3f: mov    rdi,r15
    0x27eaa42: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27eaa47: lea    rbx,[rsp+0x8]
    0x27eaa4c: mov    rdi,rbx
    0x27eaa4f: mov    rsi,r14
    0x27eaa52: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27eaa57: mov    edi,0x1a71e9f0
    0x27eaa5c: mov    rsi,r15
    0x27eaa5f: mov    rdx,rbx
    0x27eaa62: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27eaa67: add    rsp,0xf8
    0x27eaa6e: pop    rbx
    0x27eaa6f: pop    r12
    0x27eaa71: pop    r14
    0x27eaa73: pop    r15
    0x27eaa75: ret
    */
    throw "TODO: reconstruct 0x27ea940";
}
// XP2 pending 0x27eaa90
void GameCore::Cache::PlayerStats::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27eaa90: ret
    */
    throw "TODO: reconstruct 0x27eaa90";
}
// XP2 pending 0x27eac70
void GameCore::Cache::PlayerStats::EventStream::Manager::OnLocalPlayerStatsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27eac70: push   rbx
    0x27eac71: mov    ebx,edi
    0x27eac73: call   1e2cd20 <GameCore::Context::Globals::GetLocalPlayer()@plt>
    0x27eac78: mov    edi,ebx
    0x27eac7a: mov    esi,eax
    0x27eac7c: pop    rbx
    0x27eac7d: jmp    1f7d500 <GameCore::Cache::PlayerStats::EventStream::Manager::PublishStatsCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27eac70";
}
// XP2 pending 0x27eacb0
void GameCore::Cache::PlayerStats::EventStream::Manager::OnStatsChangedByPlayerEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27eacb0: mov    esi,DWORD PTR [rsi+0x50]
    0x27eacb3: jmp    1f7d500 <GameCore::Cache::PlayerStats::EventStream::Manager::PublishStatsCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27eacb0";
}
// XP2 pending 0x27eacc0
void GameCore::Cache::PlayerStats::EventStream::Manager::OnStatsChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27eacc0: push   rbx
    0x27eacc1: mov    ebx,edi
    0x27eacc3: test   rsi,rsi
    0x27eacc6: je     27eacde
    0x27eacc8: add    rsi,0x18
    0x27eaccc: mov    rdi,rsi
    0x27eaccf: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27eacd4: mov    edi,ebx
    0x27eacd6: mov    esi,eax
    0x27eacd8: pop    rbx
    0x27eacd9: jmp    1f7d500 <GameCore::Cache::PlayerStats::EventStream::Manager::PublishStatsCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27eacde: pop    rbx
    0x27eacdf: ret
    */
    throw "TODO: reconstruct 0x27eacc0";
}
// XP2 pending 0x27eace0
void GameCore::Cache::PlayerStats::EventStream::Manager::OnStatsChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27eace0: push   rbp
    0x27eace1: push   r14
    0x27eace3: push   rbx
    0x27eace4: mov    rbx,rsi
    0x27eace7: mov    r14d,edi
    0x27eacea: test   rbx,rbx
    0x27eaced: je     27ead2c
    0x27eacef: lea    rbp,[rbx+0x8]
    0x27eacf3: mov    rdi,rbp
    0x27eacf6: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27eacfb: cmp    eax,0xffffffff
    0x27eacfe: je     27ead05
    0x27ead00: mov    rdi,rbp
    0x27ead03: jmp    27ead19
    0x27ead05: add    rbx,0x18
    0x27ead09: mov    rdi,rbx
    0x27ead0c: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27ead11: cmp    eax,0xffffffff
    0x27ead14: je     27ead2c
    0x27ead16: mov    rdi,rbx
    0x27ead19: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27ead1e: mov    edi,r14d
    0x27ead21: mov    esi,eax
    0x27ead23: pop    rbx
    0x27ead24: pop    r14
    0x27ead26: pop    rbp
    0x27ead27: jmp    1f7d500 <GameCore::Cache::PlayerStats::EventStream::Manager::PublishStatsCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27ead2c: pop    rbx
    0x27ead2d: pop    r14
    0x27ead2f: pop    rbp
    0x27ead30: ret
    */
    throw "TODO: reconstruct 0x27eace0";
}
// XP2 pending 0x27eac90
void GameCore::Cache::PlayerStats::EventStream::Manager::OnPlayerStatsCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27eac90: cmp    DWORD PTR [rdi+0x8],0x8554af35
    0x27eac97: jne    27eaca1
    0x27eac99: mov    edi,DWORD PTR [rdi+0xc]
    0x27eac9c: jmp    1eddd60 <GameCore::Cache::PlayerStats::EventStream::Manager::Process(unsigned int)@plt>
    0x27eaca1: ret
    */
    throw "TODO: reconstruct 0x27eac90";
}
#endif // XP2 scaffold
