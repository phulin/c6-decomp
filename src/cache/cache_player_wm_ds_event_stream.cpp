
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerWMDs::EventStream::Entry
// XP2 pending 0x27f6780
GameCore::Cache::PlayerWMDs::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27f6780: add    rdi,0x8
    0x27f6784: jmp    1ea3b50 <GameCore::Cache::Player::WMDs::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27f6780";
}
// XP2 pending 0x27f6800
GameCore::Cache::PlayerWMDs::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27f6800: add    rdi,0x8
    0x27f6804: jmp    1e49780 <GameCore::Cache::Player::WMDs::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27f6800";
}
// XP2 pending 0x27f6d10
GameCore::Cache::PlayerWMDs::EventStream::Entry::Entry(GameCore::Cache::PlayerWMDs::EventStream::Entry &&) {
    /* XP2 assembly
    0x27f6d10: mov    eax,DWORD PTR [rsi]
    0x27f6d12: mov    DWORD PTR [rdi],eax
    0x27f6d14: add    rdi,0x8
    0x27f6d18: add    rsi,0x8
    0x27f6d1c: jmp    1f1a380 <GameCore::Cache::Player::WMDs::Values::Values(GameCore::Cache::Player::WMDs::Values&&)@plt>
    */
    throw "TODO: reconstruct 0x27f6d10";
}
// XP2 pending 0x27f7300
GameCore::Cache::PlayerWMDs::EventStream::Entry::Entry(const GameCore::Cache::PlayerWMDs::EventStream::Entry &) {
    /* XP2 assembly
    0x27f7300: mov    eax,DWORD PTR [rsi]
    0x27f7302: mov    DWORD PTR [rdi],eax
    0x27f7304: add    rdi,0x8
    0x27f7308: add    rsi,0x8
    0x27f730c: jmp    1e5fb40 <GameCore::Cache::Player::WMDs::Values::Values(GameCore::Cache::Player::WMDs::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x27f7300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerWMDs::EventStream::Manager
// XP2 pending 0x27f6710
GameCore::Cache::PlayerWMDs::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27f6710: push   rbx
    0x27f6711: mov    rbx,rdi
    0x27f6714: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27f6719: mov    rax,QWORD PTR [rip+0x1313328]        # 3b09a48 <vtable for GameCore::Cache::PlayerWMDs::EventStream::Manager+0x515e8>
    0x27f6720: add    rax,0x10
    0x27f6724: mov    QWORD PTR [rbx],rax
    0x27f6727: pop    rbx
    0x27f6728: ret
    */
    throw "TODO: reconstruct 0x27f6710";
}
// XP2 pending 0x27f64f0
uint GameCore::Cache::PlayerWMDs::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27f64f0: push   rbx
    0x27f64f1: sub    rsp,0x50
    0x27f64f5: mov    rbx,rdi
    0x27f64f8: mov    rdi,rsp
    0x27f64fb: call   1e9ba00 <GameCore::Cache::PlayerWMDs::EventStream::Entry::Entry()@plt>
    0x27f6500: mov    rdi,rbx
    0x27f6503: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27f6508: mov    DWORD PTR [rsp],eax
    0x27f650b: mov    rdi,rbx
    0x27f650e: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x27f6513: lea    rsi,[rsp+0x8]
    0x27f6518: mov    rdi,rax
    0x27f651b: call   1e1b800 <GameCore::Cache::Player::WMDs::Fill(GameCore::Player::WMDs const*, GameCore::Cache::Player::WMDs::Values&)@plt>
    0x27f6520: lea    rdi,[rsp+0x20]
    0x27f6525: mov    rsi,rsp
    0x27f6528: call   1ea71d0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerWMDs::EventStream::Entry const&)@plt>
    0x27f652d: lea    rdi,[rip+0x140d184]        # 3c036b8 <GameCore::Cache::PlayerWMDs::EventStream::ms_aEventInstances>
    0x27f6534: lea    rsi,[rsp+0x20]
    0x27f6539: call   1eda670 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>&&)@plt>
    0x27f653e: mov    ebx,eax
    0x27f6540: lea    rdi,[rsp+0x20]
    0x27f6545: call   1f98a90 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27f654a: mov    rdi,rsp
    0x27f654d: call   1e47b40 <GameCore::Cache::PlayerWMDs::EventStream::Entry::~Entry()@plt>
    0x27f6552: mov    eax,ebx
    0x27f6554: add    rsp,0x50
    0x27f6558: pop    rbx
    0x27f6559: ret
    0x27f655a: mov    rbx,rax
    0x27f655d: lea    rdi,[rsp+0x20]
    0x27f6562: call   1f98a90 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27f6567: jmp    27f656e
    0x27f6569: jmp    27f656b
    0x27f656b: mov    rbx,rax
    0x27f656e: mov    rdi,rsp
    0x27f6571: call   1e47b40 <GameCore::Cache::PlayerWMDs::EventStream::Entry::~Entry()@plt>
    0x27f6576: mov    rdi,rbx
    0x27f6579: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27f64f0";
}
// XP2 pending 0x27f6580
void GameCore::Cache::PlayerWMDs::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27f6580: push   r14
    0x27f6582: push   rbx
    0x27f6583: push   rax
    0x27f6584: mov    ebx,edi
    0x27f6586: lea    rdi,[rip+0x140d12b]        # 3c036b8 <GameCore::Cache::PlayerWMDs::EventStream::ms_aEventInstances>
    0x27f658d: mov    esi,ebx
    0x27f658f: call   1e7f0f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27f6594: test   al,al
    0x27f6596: je     27f65d2
    0x27f6598: lea    rdi,[rip+0x140d119]        # 3c036b8 <GameCore::Cache::PlayerWMDs::EventStream::ms_aEventInstances>
    0x27f659f: mov    esi,ebx
    0x27f65a1: call   1e142e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::operator[](unsigned int)@plt>
    0x27f65a6: mov    r14,rax
    0x27f65a9: mov    edi,DWORD PTR [r14]
    0x27f65ac: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27f65b1: mov    rdi,rax
    0x27f65b4: call   1e551a0 <GameCore::Cache::Player::Instance::EditWMDs()@plt>
    0x27f65b9: mov    rdi,rax
    0x27f65bc: mov    rsi,r14
    0x27f65bf: call   1f6e3e0 <GameCore::Cache::Player::WMDs::Update(GameCore::Cache::PlayerWMDs::EventStream::Entry const&)@plt>
    0x27f65c4: mov    edi,ebx
    0x27f65c6: add    rsp,0x8
    0x27f65ca: pop    rbx
    0x27f65cb: pop    r14
    0x27f65cd: jmp    1e6d260 <GameCore::Cache::PlayerWMDs::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27f65d2: add    rsp,0x8
    0x27f65d6: pop    rbx
    0x27f65d7: pop    r14
    0x27f65d9: ret
    */
    throw "TODO: reconstruct 0x27f6580";
}
// XP2 pending 0x27f65e0
void GameCore::Cache::PlayerWMDs::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27f65e0: mov    eax,edi
    0x27f65e2: lea    rdi,[rip+0x140d0cf]        # 3c036b8 <GameCore::Cache::PlayerWMDs::EventStream::ms_aEventInstances>
    0x27f65e9: mov    esi,eax
    0x27f65eb: jmp    1e5f920 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27f65e0";
}
// XP2 pending 0x27f65f0
void GameCore::Cache::PlayerWMDs::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27f65f0: lea    rdi,[rip+0x140d0c1]        # 3c036b8 <GameCore::Cache::PlayerWMDs::EventStream::ms_aEventInstances>
    0x27f65f7: jmp    1f1e1d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27f65f0";
}
// XP2 pending 0x27f6380
void GameCore::Cache::PlayerWMDs::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27f6380: push   rbx
    0x27f6381: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27f6386: lea    rdx,[rip+0x71f4ff]        # 2f1588c <typeinfo name for GameCore::Cache::PlayerTreasury::EventStream::Manager+0xec>
    0x27f638d: mov    edi,0x8
    0x27f6392: mov    ecx,0x1e
    0x27f6397: mov    r8d,0x33
    0x27f639d: xor    r9d,r9d
    0x27f63a0: mov    esi,eax
    0x27f63a2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27f63a7: mov    rbx,rax
    0x27f63aa: mov    rdi,rbx
    0x27f63ad: call   1e299b0 <GameCore::Cache::PlayerWMDs::EventStream::Manager::Manager()@plt>
    0x27f63b2: mov    rdi,rbx
    0x27f63b5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27f63ba: lea    rdi,[rip+0x71f523]        # 2f158e4 <typeinfo name for GameCore::Cache::PlayerTreasury::EventStream::Manager+0x144>
    0x27f63c1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27f63c6: pop    rbx
    0x27f63c7: jmp    1e46e30 <GameCore::Cache::PlayerWMDs::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27f6380";
}
// XP2 pending 0x27f6420
void GameCore::Cache::PlayerWMDs::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27f6420: lea    rdi,[rip+0x140d291]        # 3c036b8 <GameCore::Cache::PlayerWMDs::EventStream::ms_aEventInstances>
    0x27f6427: jmp    1f3d2b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27f6420";
}
// XP2 pending 0x27f6630
void GameCore::Cache::PlayerWMDs::EventStream::Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27f6630: push   rbp
    0x27f6631: push   r15
    0x27f6633: push   r14
    0x27f6635: push   rbx
    0x27f6636: push   rax
    0x27f6637: mov    r14d,edi
    0x27f663a: mov    edi,esi
    0x27f663c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27f6641: mov    rdi,rax
    0x27f6644: call   1ee7060 <GameCore::Cache::PlayerWMDs::EventStream::Manager::Add(GameCore::Player::Instance const*)@plt>
    0x27f6649: mov    ebp,eax
    0x27f664b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27f6650: mov    rbx,rax
    0x27f6653: mov    rax,QWORD PTR [rbx]
    0x27f6656: mov    r15,QWORD PTR [rax+0xb8]
    0x27f665d: mov    rdi,rsp
    0x27f6660: mov    esi,0x4e19834f
    0x27f6665: mov    edx,ebp
    0x27f6667: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27f666c: mov    rdx,QWORD PTR [rsp]
    0x27f6670: mov    rdi,rbx
    0x27f6673: mov    esi,r14d
    0x27f6676: call   r15
    0x27f6679: add    rsp,0x8
    0x27f667d: pop    rbx
    0x27f667e: pop    r14
    0x27f6680: pop    r15
    0x27f6682: pop    rbp
    0x27f6683: ret
    */
    throw "TODO: reconstruct 0x27f6630";
}
// XP2 pending 0x27f6440
const char * GameCore::Cache::PlayerWMDs::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27f6440: lea    rax,[rip+0x719eb1]        # 2f102f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x338>
    0x27f6447: ret
    */
    throw "TODO: reconstruct 0x27f6440";
}
// XP2 pending 0x27f6450
void GameCore::Cache::PlayerWMDs::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27f6450: push   rbp
    0x27f6451: push   r14
    0x27f6453: push   rbx
    0x27f6454: sub    rsp,0x20
    0x27f6458: mov    rbx,rsi
    0x27f645b: lea    r14,[rsp+0x8]
    0x27f6460: mov    rdi,r14
    0x27f6463: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27f6468: mov    rdi,rbx
    0x27f646b: mov    rsi,r14
    0x27f646e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27f6473: mov    rdi,rbx
    0x27f6476: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27f647b: mov    DWORD PTR [rax],0x4e19834f
    0x27f6481: lea    r14,[rip+0x140d230]        # 3c036b8 <GameCore::Cache::PlayerWMDs::EventStream::ms_aEventInstances>
    0x27f6488: mov    rdi,r14
    0x27f648b: call   1fb37f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::size() const@plt>
    0x27f6490: mov    ebp,eax
    0x27f6492: mov    rdi,rbx
    0x27f6495: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27f649a: mov    DWORD PTR [rax+0x4],ebp
    0x27f649d: mov    rdi,r14
    0x27f64a0: call   1eb92c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::capacity() const@plt>
    0x27f64a5: mov    ebp,eax
    0x27f64a7: mov    rdi,rbx
    0x27f64aa: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27f64af: mov    DWORD PTR [rax+0x8],ebp
    0x27f64b2: mov    rdi,r14
    0x27f64b5: call   1efdb00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::entry_size() const@plt>
    0x27f64ba: mov    ebp,eax
    0x27f64bc: mov    rdi,rbx
    0x27f64bf: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27f64c4: mov    DWORD PTR [rax+0x14],ebp
    0x27f64c7: mov    rdi,r14
    0x27f64ca: call   1ee77d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::max_allocated() const@plt>
    0x27f64cf: mov    ebp,eax
    0x27f64d1: mov    rdi,rbx
    0x27f64d4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27f64d9: mov    DWORD PTR [rax+0xc],ebp
    0x27f64dc: add    rsp,0x20
    0x27f64e0: pop    rbx
    0x27f64e1: pop    r14
    0x27f64e3: pop    rbp
    0x27f64e4: ret
    */
    throw "TODO: reconstruct 0x27f6450";
}
// XP2 pending 0x27f63d0
void GameCore::Cache::PlayerWMDs::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27f63d0: push   r14
    0x27f63d2: push   rbx
    0x27f63d3: sub    rsp,0x38
    0x27f63d7: mov    rsi,QWORD PTR [rip+0x1316e7a]        # 3b0d258 <GameCore::Cache::PlayerWMDs::EventStream::Manager::OnWMDCountChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1316c58>
    0x27f63de: lea    r14,[rsp+0x20]
    0x27f63e3: mov    rdi,r14
    0x27f63e6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f63eb: mov    rsi,QWORD PTR [rip+0x13233d6]        # 3b197c8 <GameCore::Cache::PlayerWMDs::EventStream::Manager::OnCacheUpdate(GameCore::Events::CacheEventData const&)+0x13231b8>
    0x27f63f2: lea    rbx,[rsp+0x8]
    0x27f63f7: mov    rdi,rbx
    0x27f63fa: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f63ff: mov    edi,0x23f12549
    0x27f6404: mov    rsi,r14
    0x27f6407: mov    rdx,rbx
    0x27f640a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f640f: add    rsp,0x38
    0x27f6413: pop    rbx
    0x27f6414: pop    r14
    0x27f6416: ret
    */
    throw "TODO: reconstruct 0x27f63d0";
}
// XP2 pending 0x27f6430
void GameCore::Cache::PlayerWMDs::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27f6430: ret
    */
    throw "TODO: reconstruct 0x27f6430";
}
// XP2 pending 0x27f6600
void GameCore::Cache::PlayerWMDs::EventStream::Manager::OnWMDCountChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27f6600: mov    esi,DWORD PTR [rsi+0x50]
    0x27f6603: jmp    1ec9580 <GameCore::Cache::PlayerWMDs::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27f6600";
}
// XP2 pending 0x27f6610
void GameCore::Cache::PlayerWMDs::EventStream::Manager::OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27f6610: cmp    DWORD PTR [rdi+0x8],0x4e19834f
    0x27f6617: jne    27f6621
    0x27f6619: mov    edi,DWORD PTR [rdi+0xc]
    0x27f661c: jmp    1f92030 <GameCore::Cache::PlayerWMDs::EventStream::Manager::Process(unsigned int)@plt>
    0x27f6621: ret
    */
    throw "TODO: reconstruct 0x27f6610";
}
#endif // XP2 scaffold
