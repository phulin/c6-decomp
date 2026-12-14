
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerTrade::EventStream::Entry
// XP2 pending 0x27ef460
GameCore::Cache::PlayerTrade::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27ef460: add    rdi,0x8
    0x27ef464: jmp    1f58f70 <GameCore::PlayerTrade::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27ef460";
}
// XP2 pending 0x27ef4e0
GameCore::Cache::PlayerTrade::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27ef4e0: add    rdi,0x8
    0x27ef4e4: jmp    1f7c8a0 <GameCore::PlayerTrade::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27ef4e0";
}
// XP2 pending 0x27ef9f0
GameCore::Cache::PlayerTrade::EventStream::Entry::Entry(GameCore::Cache::PlayerTrade::EventStream::Entry &&) {
    /* XP2 assembly
    0x27ef9f0: mov    eax,DWORD PTR [rsi]
    0x27ef9f2: mov    DWORD PTR [rdi],eax
    0x27ef9f4: add    rdi,0x8
    0x27ef9f8: add    rsi,0x8
    0x27ef9fc: jmp    1e49d50 <GameCore::PlayerTrade::Reflection::Variants1::Variants1(GameCore::PlayerTrade::Reflection::Variants1&&)@plt>
    */
    throw "TODO: reconstruct 0x27ef9f0";
}
// XP2 pending 0x27efff0
GameCore::Cache::PlayerTrade::EventStream::Entry::Entry(const GameCore::Cache::PlayerTrade::EventStream::Entry &) {
    /* XP2 assembly
    0x27efff0: mov    eax,DWORD PTR [rsi]
    0x27efff2: mov    DWORD PTR [rdi],eax
    0x27efff4: add    rdi,0x8
    0x27efff8: add    rsi,0x8
    0x27efffc: jmp    1f396f0 <GameCore::PlayerTrade::Reflection::Variants1::Variants1(GameCore::PlayerTrade::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27efff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerTrade::EventStream::Manager
// XP2 pending 0x27ef430
GameCore::Cache::PlayerTrade::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27ef430: push   rbx
    0x27ef431: mov    rbx,rdi
    0x27ef434: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27ef439: mov    rax,QWORD PTR [rip+0x1331458]        # 3b20898 <vtable for GameCore::Cache::PlayerTrade::EventStream::Manager+0x684f8>
    0x27ef440: add    rax,0x10
    0x27ef444: mov    QWORD PTR [rbx],rax
    0x27ef447: pop    rbx
    0x27ef448: ret
    */
    throw "TODO: reconstruct 0x27ef430";
}
// XP2 pending 0x27ef150
uint GameCore::Cache::PlayerTrade::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27ef150: push   rbx
    0x27ef151: sub    rsp,0x90
    0x27ef158: mov    rbx,rdi
    0x27ef15b: mov    rdi,rsp
    0x27ef15e: call   1f6f280 <GameCore::Cache::PlayerTrade::EventStream::Entry::Entry()@plt>
    0x27ef163: mov    rdi,rbx
    0x27ef166: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27ef16b: mov    DWORD PTR [rsp],eax
    0x27ef16e: mov    rdi,rbx
    0x27ef171: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x27ef176: lea    rsi,[rsp+0x8]
    0x27ef17b: mov    rdi,rax
    0x27ef17e: call   1e73160 <GameCore::Cache::Player::Trade::Fill(GameCore::Player::Trade const*, GameCore::PlayerTrade::Reflection::Variants1*)@plt>
    0x27ef183: lea    rdi,[rsp+0x40]
    0x27ef188: mov    rsi,rsp
    0x27ef18b: call   1f2ef00 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerTrade::EventStream::Entry const&)@plt>
    0x27ef190: lea    rdi,[rip+0x1414479]        # 3c03610 <GameCore::Cache::PlayerTrade::EventStream::ms_aEventInstances>
    0x27ef197: lea    rsi,[rsp+0x40]
    0x27ef19c: call   1f46890 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>&&)@plt>
    0x27ef1a1: mov    ebx,eax
    0x27ef1a3: lea    rdi,[rsp+0x40]
    0x27ef1a8: call   1e847e0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27ef1ad: mov    rdi,rsp
    0x27ef1b0: call   1f738c0 <GameCore::Cache::PlayerTrade::EventStream::Entry::~Entry()@plt>
    0x27ef1b5: mov    eax,ebx
    0x27ef1b7: add    rsp,0x90
    0x27ef1be: pop    rbx
    0x27ef1bf: ret
    0x27ef1c0: mov    rbx,rax
    0x27ef1c3: lea    rdi,[rsp+0x40]
    0x27ef1c8: call   1e847e0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27ef1cd: jmp    27ef1d4
    0x27ef1cf: jmp    27ef1d1
    0x27ef1d1: mov    rbx,rax
    0x27ef1d4: mov    rdi,rsp
    0x27ef1d7: call   1f738c0 <GameCore::Cache::PlayerTrade::EventStream::Entry::~Entry()@plt>
    0x27ef1dc: mov    rdi,rbx
    0x27ef1df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ef150";
}
// XP2 pending 0x27ef2a0
void GameCore::Cache::PlayerTrade::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27ef2a0: push   r14
    0x27ef2a2: push   rbx
    0x27ef2a3: push   rax
    0x27ef2a4: mov    ebx,edi
    0x27ef2a6: lea    rdi,[rip+0x1414363]        # 3c03610 <GameCore::Cache::PlayerTrade::EventStream::ms_aEventInstances>
    0x27ef2ad: mov    esi,ebx
    0x27ef2af: call   1f1c750 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::is_element_valid(unsigned int) const@plt>
    0x27ef2b4: test   al,al
    0x27ef2b6: je     27ef2f7
    0x27ef2b8: lea    rdi,[rip+0x1414351]        # 3c03610 <GameCore::Cache::PlayerTrade::EventStream::ms_aEventInstances>
    0x27ef2bf: mov    esi,ebx
    0x27ef2c1: call   1f3ce40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::operator[](unsigned int)@plt>
    0x27ef2c6: mov    r14,rax
    0x27ef2c9: mov    edi,DWORD PTR [r14]
    0x27ef2cc: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27ef2d1: mov    rdi,rax
    0x27ef2d4: call   1f42ae0 <GameCore::Cache::Player::Instance::EditTrade()@plt>
    0x27ef2d9: mov    edx,0x1
    0x27ef2de: mov    rdi,rax
    0x27ef2e1: mov    rsi,r14
    0x27ef2e4: call   1f574f0 <GameCore::Cache::Player::Trade::Update(GameCore::Cache::PlayerTrade::EventStream::Entry const&, bool)@plt>
    0x27ef2e9: mov    edi,ebx
    0x27ef2eb: add    rsp,0x8
    0x27ef2ef: pop    rbx
    0x27ef2f0: pop    r14
    0x27ef2f2: jmp    1e74e70 <GameCore::Cache::PlayerTrade::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27ef2f7: add    rsp,0x8
    0x27ef2fb: pop    rbx
    0x27ef2fc: pop    r14
    0x27ef2fe: ret
    */
    throw "TODO: reconstruct 0x27ef2a0";
}
// XP2 pending 0x27ef300
void GameCore::Cache::PlayerTrade::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27ef300: mov    eax,edi
    0x27ef302: lea    rdi,[rip+0x1414307]        # 3c03610 <GameCore::Cache::PlayerTrade::EventStream::ms_aEventInstances>
    0x27ef309: mov    esi,eax
    0x27ef30b: jmp    1f91970 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27ef300";
}
// XP2 pending 0x27ef310
void GameCore::Cache::PlayerTrade::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27ef310: lea    rdi,[rip+0x14142f9]        # 3c03610 <GameCore::Cache::PlayerTrade::EventStream::ms_aEventInstances>
    0x27ef317: jmp    1f986e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27ef310";
}
// XP2 pending 0x27ef020
void GameCore::Cache::PlayerTrade::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27ef020: push   rbx
    0x27ef021: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27ef026: lea    rdx,[rip+0x726667]        # 2f15694 <typeinfo name for GameCore::Cache::PlayerTechs::EventStream::Manager+0x34>
    0x27ef02d: mov    edi,0x8
    0x27ef032: mov    ecx,0x1e
    0x27ef037: mov    r8d,0x33
    0x27ef03d: xor    r9d,r9d
    0x27ef040: mov    esi,eax
    0x27ef042: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27ef047: mov    rbx,rax
    0x27ef04a: mov    rdi,rbx
    0x27ef04d: call   1e3d3d0 <GameCore::Cache::PlayerTrade::EventStream::Manager::Manager()@plt>
    0x27ef052: mov    rdi,rbx
    0x27ef055: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27ef05a: lea    rdi,[rip+0x72668c]        # 2f156ed <typeinfo name for GameCore::Cache::PlayerTechs::EventStream::Manager+0x8d>
    0x27ef061: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27ef066: pop    rbx
    0x27ef067: jmp    1eee980 <GameCore::Cache::PlayerTrade::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27ef020";
}
// XP2 pending 0x27ef130
void GameCore::Cache::PlayerTrade::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27ef130: lea    rdi,[rip+0x14144d9]        # 3c03610 <GameCore::Cache::PlayerTrade::EventStream::ms_aEventInstances>
    0x27ef137: jmp    1e8e3f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27ef130";
}
// XP2 pending 0x27ef350
void GameCore::Cache::PlayerTrade::EventStream::Manager::PublishTradeCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27ef350: push   rbp
    0x27ef351: push   r15
    0x27ef353: push   r14
    0x27ef355: push   rbx
    0x27ef356: push   rax
    0x27ef357: mov    r14d,edi
    0x27ef35a: mov    edi,esi
    0x27ef35c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ef361: xor    esi,esi
    0x27ef363: mov    rdi,rax
    0x27ef366: call   1e93560 <GameCore::Cache::PlayerTrade::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27ef36b: mov    ebp,eax
    0x27ef36d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27ef372: mov    rbx,rax
    0x27ef375: mov    rax,QWORD PTR [rbx]
    0x27ef378: mov    r15,QWORD PTR [rax+0xb8]
    0x27ef37f: mov    rdi,rsp
    0x27ef382: mov    esi,0xac098bf9
    0x27ef387: mov    edx,ebp
    0x27ef389: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27ef38e: mov    rdx,QWORD PTR [rsp]
    0x27ef392: mov    rdi,rbx
    0x27ef395: mov    esi,r14d
    0x27ef398: call   r15
    0x27ef39b: add    rsp,0x8
    0x27ef39f: pop    rbx
    0x27ef3a0: pop    r14
    0x27ef3a2: pop    r15
    0x27ef3a4: pop    rbp
    0x27ef3a5: ret
    */
    throw "TODO: reconstruct 0x27ef350";
}
// XP2 pending 0x27ef1f0
const char * GameCore::Cache::PlayerTrade::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27ef1f0: lea    rax,[rip+0x721072]        # 2f10269 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2a9>
    0x27ef1f7: ret
    */
    throw "TODO: reconstruct 0x27ef1f0";
}
// XP2 pending 0x27ef200
void GameCore::Cache::PlayerTrade::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27ef200: push   rbp
    0x27ef201: push   r14
    0x27ef203: push   rbx
    0x27ef204: sub    rsp,0x20
    0x27ef208: mov    rbx,rsi
    0x27ef20b: lea    r14,[rsp+0x8]
    0x27ef210: mov    rdi,r14
    0x27ef213: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27ef218: mov    rdi,rbx
    0x27ef21b: mov    rsi,r14
    0x27ef21e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27ef223: mov    rdi,rbx
    0x27ef226: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ef22b: mov    DWORD PTR [rax],0xac098bf9
    0x27ef231: lea    r14,[rip+0x14143d8]        # 3c03610 <GameCore::Cache::PlayerTrade::EventStream::ms_aEventInstances>
    0x27ef238: mov    rdi,r14
    0x27ef23b: call   1e1b2c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::size() const@plt>
    0x27ef240: mov    ebp,eax
    0x27ef242: mov    rdi,rbx
    0x27ef245: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ef24a: mov    DWORD PTR [rax+0x4],ebp
    0x27ef24d: mov    rdi,r14
    0x27ef250: call   1ef0140 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::capacity() const@plt>
    0x27ef255: mov    ebp,eax
    0x27ef257: mov    rdi,rbx
    0x27ef25a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ef25f: mov    DWORD PTR [rax+0x8],ebp
    0x27ef262: mov    rdi,r14
    0x27ef265: call   1ea0dc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::entry_size() const@plt>
    0x27ef26a: mov    ebp,eax
    0x27ef26c: mov    rdi,rbx
    0x27ef26f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ef274: mov    DWORD PTR [rax+0x14],ebp
    0x27ef277: mov    rdi,r14
    0x27ef27a: call   1ef9850 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::max_allocated() const@plt>
    0x27ef27f: mov    ebp,eax
    0x27ef281: mov    rdi,rbx
    0x27ef284: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ef289: mov    DWORD PTR [rax+0xc],ebp
    0x27ef28c: add    rsp,0x20
    0x27ef290: pop    rbx
    0x27ef291: pop    r14
    0x27ef293: pop    rbp
    0x27ef294: ret
    */
    throw "TODO: reconstruct 0x27ef200";
}
// XP2 pending 0x27ef070
void GameCore::Cache::PlayerTrade::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27ef070: push   r15
    0x27ef072: push   r14
    0x27ef074: push   r12
    0x27ef076: push   rbx
    0x27ef077: sub    rsp,0x98
    0x27ef07e: mov    r14,QWORD PTR [rip+0x132ffc3]        # 3b1f048 <GameCore::Cache::PlayerTrade::EventStream::Manager::OnTradeChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x132fd28>
    0x27ef085: lea    r12,[rsp+0x80]
    0x27ef08d: mov    rdi,r12
    0x27ef090: mov    rsi,r14
    0x27ef093: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ef098: mov    r15,QWORD PTR [rip+0x132f7d1]        # 3b1e870 <GameCore::Cache::PlayerTrade::EventStream::Manager::OnPlayerTradeCacheUpdate(GameCore::Events::CacheEventData const&)+0x132f540>
    0x27ef09f: lea    rbx,[rsp+0x68]
    0x27ef0a4: mov    rdi,rbx
    0x27ef0a7: mov    rsi,r15
    0x27ef0aa: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ef0af: mov    edi,0x5d706996
    0x27ef0b4: mov    rsi,r12
    0x27ef0b7: mov    rdx,rbx
    0x27ef0ba: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ef0bf: lea    r12,[rsp+0x50]
    0x27ef0c4: mov    rdi,r12
    0x27ef0c7: mov    rsi,r14
    0x27ef0ca: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ef0cf: lea    rbx,[rsp+0x38]
    0x27ef0d4: mov    rdi,rbx
    0x27ef0d7: mov    rsi,r15
    0x27ef0da: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ef0df: mov    edi,0xa5423bfe
    0x27ef0e4: mov    rsi,r12
    0x27ef0e7: mov    rdx,rbx
    0x27ef0ea: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ef0ef: lea    r12,[rsp+0x20]
    0x27ef0f4: mov    rdi,r12
    0x27ef0f7: mov    rsi,r14
    0x27ef0fa: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ef0ff: lea    rbx,[rsp+0x8]
    0x27ef104: mov    rdi,rbx
    0x27ef107: mov    rsi,r15
    0x27ef10a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ef10f: mov    edi,0x39a17bf7
    0x27ef114: mov    rsi,r12
    0x27ef117: mov    rdx,rbx
    0x27ef11a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ef11f: add    rsp,0x98
    0x27ef126: pop    rbx
    0x27ef127: pop    r12
    0x27ef129: pop    r14
    0x27ef12b: pop    r15
    0x27ef12d: ret
    */
    throw "TODO: reconstruct 0x27ef070";
}
// XP2 pending 0x27ef140
void GameCore::Cache::PlayerTrade::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27ef140: ret
    */
    throw "TODO: reconstruct 0x27ef140";
}
// XP2 pending 0x27ef320
void GameCore::Cache::PlayerTrade::EventStream::Manager::OnTradeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ef320: mov    esi,DWORD PTR [rsi+0x50]
    0x27ef323: jmp    1e10af0 <GameCore::Cache::PlayerTrade::EventStream::Manager::PublishTradeCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27ef320";
}
// XP2 pending 0x27ef330
void GameCore::Cache::PlayerTrade::EventStream::Manager::OnPlayerTradeCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27ef330: cmp    DWORD PTR [rdi+0x8],0xac098bf9
    0x27ef337: jne    27ef341
    0x27ef339: mov    edi,DWORD PTR [rdi+0xc]
    0x27ef33c: jmp    1f8adc0 <GameCore::Cache::PlayerTrade::EventStream::Manager::Process(unsigned int)@plt>
    0x27ef341: ret
    */
    throw "TODO: reconstruct 0x27ef330";
}
#endif // XP2 scaffold
