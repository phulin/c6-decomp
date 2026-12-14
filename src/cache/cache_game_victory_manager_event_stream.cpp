
#if 0 // XP2 scaffold
// GameCore::Cache::GameVictory::EventStream::Entry
// XP2 pending 0x276bbb0
GameCore::Cache::GameVictory::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x276bbb0: jmp    1eea4f0 <GameCore::Cache::Game::VictoryManager::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x276bbb0";
}
// XP2 pending 0x276c570
GameCore::Cache::GameVictory::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x276c570: jmp    1e91cc0 <GameCore::Cache::Game::VictoryManager::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x276c570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameVictory::EventStream::Manager
// XP2 pending 0x276b610
GameCore::Cache::GameVictory::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x276b610: push   rbx
    0x276b611: mov    rbx,rdi
    0x276b614: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x276b619: mov    rax,QWORD PTR [rip+0x13a30e8]        # 3b0e708 <vtable for GameCore::Cache::GameVictory::EventStream::Manager+0x58908>
    0x276b620: add    rax,0x10
    0x276b624: mov    QWORD PTR [rbx],rax
    0x276b627: pop    rbx
    0x276b628: ret
    */
    throw "TODO: reconstruct 0x276b610";
}
// XP2 pending 0x276b440
uint GameCore::Cache::GameVictory::EventStream::Manager::Add(const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    /* XP2 assembly
    0x276b440: push   rbp
    0x276b441: push   r15
    0x276b443: push   r14
    0x276b445: push   rbx
    0x276b446: push   rax
    0x276b447: mov    r15,rdi
    0x276b44a: lea    r14,[rip+0x149745f]        # 3c028b0 <GameCore::Cache::GameVictory::EventStream::ms_aEventInstances>
    0x276b451: mov    rdi,r14
    0x276b454: call   1f98380 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::Alloc()@plt>
    0x276b459: mov    ebp,eax
    0x276b45b: mov    rdi,r14
    0x276b45e: mov    esi,ebp
    0x276b460: call   1f06c80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::operator[](unsigned int)@plt>
    0x276b465: mov    rbx,rax
    0x276b468: mov    rdi,r15
    0x276b46b: call   1f82c00 <GameCore::Game::Instance::GetVictoryManager() const@plt>
    0x276b470: mov    edx,0x1
    0x276b475: mov    rdi,rax
    0x276b478: mov    rsi,rbx
    0x276b47b: call   1e3ea80 <GameCore::Cache::Game::VictoryManager::Fill(GameCore::Game::VictoryManager const*, GameCore::Cache::Game::VictoryManager::Values&, bool)@plt>
    0x276b480: mov    eax,ebp
    0x276b482: add    rsp,0x8
    0x276b486: pop    rbx
    0x276b487: pop    r14
    0x276b489: pop    r15
    0x276b48b: pop    rbp
    0x276b48c: ret
    */
    throw "TODO: reconstruct 0x276b440";
}
// XP2 pending 0x276b490
void GameCore::Cache::GameVictory::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x276b490: push   r14
    0x276b492: push   rbx
    0x276b493: push   rax
    0x276b494: mov    ebx,edi
    0x276b496: lea    rdi,[rip+0x1497413]        # 3c028b0 <GameCore::Cache::GameVictory::EventStream::ms_aEventInstances>
    0x276b49d: mov    esi,ebx
    0x276b49f: call   1f52930 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::is_element_valid(unsigned int) const@plt>
    0x276b4a4: test   al,al
    0x276b4a6: je     276b4df
    0x276b4a8: lea    rdi,[rip+0x1497401]        # 3c028b0 <GameCore::Cache::GameVictory::EventStream::ms_aEventInstances>
    0x276b4af: mov    esi,ebx
    0x276b4b1: call   1f06c80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::operator[](unsigned int)@plt>
    0x276b4b6: mov    r14,rax
    0x276b4b9: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x276b4be: mov    rdi,rax
    0x276b4c1: call   1ea6680 <GameCore::Cache::Game::Instance::EditVictoryManager()@plt>
    0x276b4c6: mov    rdi,rax
    0x276b4c9: mov    rsi,r14
    0x276b4cc: call   1e973c0 <GameCore::Cache::Game::VictoryManager::Update(GameCore::Cache::Game::VictoryManager::Values const&)@plt>
    0x276b4d1: mov    edi,ebx
    0x276b4d3: add    rsp,0x8
    0x276b4d7: pop    rbx
    0x276b4d8: pop    r14
    0x276b4da: jmp    1ece1f0 <GameCore::Cache::GameVictory::EventStream::Manager::Destroy(unsigned int)@plt>
    0x276b4df: add    rsp,0x8
    0x276b4e3: pop    rbx
    0x276b4e4: pop    r14
    0x276b4e6: ret
    */
    throw "TODO: reconstruct 0x276b490";
}
// XP2 pending 0x276b4f0
void GameCore::Cache::GameVictory::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x276b4f0: mov    eax,edi
    0x276b4f2: lea    rdi,[rip+0x14973b7]        # 3c028b0 <GameCore::Cache::GameVictory::EventStream::ms_aEventInstances>
    0x276b4f9: mov    esi,eax
    0x276b4fb: jmp    1e085a0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x276b4f0";
}
// XP2 pending 0x276b500
void GameCore::Cache::GameVictory::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x276b500: lea    rdi,[rip+0x14973a9]        # 3c028b0 <GameCore::Cache::GameVictory::EventStream::ms_aEventInstances>
    0x276b507: jmp    1fa4da0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::clear()@plt>
    */
    throw "TODO: reconstruct 0x276b500";
}
// XP2 pending 0x276b1f0
void GameCore::Cache::GameVictory::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x276b1f0: push   rbx
    0x276b1f1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x276b1f6: lea    rdx,[rip+0x79def8]        # 2f090f5 <typeinfo name for GameCore::Cache::GameReligion::EventStream::Manager+0x35>
    0x276b1fd: mov    edi,0x8
    0x276b202: mov    ecx,0x1d
    0x276b207: mov    r8d,0x33
    0x276b20d: xor    r9d,r9d
    0x276b210: mov    esi,eax
    0x276b212: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x276b217: mov    rbx,rax
    0x276b21a: mov    rdi,rbx
    0x276b21d: call   1edb540 <GameCore::Cache::GameVictory::EventStream::Manager::Manager()@plt>
    0x276b222: mov    rdi,rbx
    0x276b225: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x276b22a: lea    rdi,[rip+0x79df24]        # 2f09155 <typeinfo name for GameCore::Cache::GameReligion::EventStream::Manager+0x95>
    0x276b231: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x276b236: pop    rbx
    0x276b237: jmp    1f88860 <GameCore::Cache::GameVictory::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x276b1f0";
}
// XP2 pending 0x276b370
void GameCore::Cache::GameVictory::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x276b370: lea    rdi,[rip+0x1497539]        # 3c028b0 <GameCore::Cache::GameVictory::EventStream::ms_aEventInstances>
    0x276b377: jmp    1e05700 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x276b370";
}
// XP2 pending 0x276b390
const char * GameCore::Cache::GameVictory::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x276b390: lea    rax,[rip+0x79ddd3]        # 2f0916a <typeinfo name for GameCore::Cache::GameReligion::EventStream::Manager+0xaa>
    0x276b397: ret
    */
    throw "TODO: reconstruct 0x276b390";
}
// XP2 pending 0x276b3a0
void GameCore::Cache::GameVictory::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x276b3a0: push   rbp
    0x276b3a1: push   r14
    0x276b3a3: push   rbx
    0x276b3a4: sub    rsp,0x20
    0x276b3a8: mov    rbx,rsi
    0x276b3ab: lea    r14,[rsp+0x8]
    0x276b3b0: mov    rdi,r14
    0x276b3b3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x276b3b8: mov    rdi,rbx
    0x276b3bb: mov    rsi,r14
    0x276b3be: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x276b3c3: mov    rdi,rbx
    0x276b3c6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x276b3cb: mov    DWORD PTR [rax],0x961c9a8b
    0x276b3d1: lea    r14,[rip+0x14974d8]        # 3c028b0 <GameCore::Cache::GameVictory::EventStream::ms_aEventInstances>
    0x276b3d8: mov    rdi,r14
    0x276b3db: call   1f82300 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::size() const@plt>
    0x276b3e0: mov    ebp,eax
    0x276b3e2: mov    rdi,rbx
    0x276b3e5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x276b3ea: mov    DWORD PTR [rax+0x4],ebp
    0x276b3ed: mov    rdi,r14
    0x276b3f0: call   1f6c040 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::capacity() const@plt>
    0x276b3f5: mov    ebp,eax
    0x276b3f7: mov    rdi,rbx
    0x276b3fa: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x276b3ff: mov    DWORD PTR [rax+0x8],ebp
    0x276b402: mov    rdi,r14
    0x276b405: call   1f276d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::entry_size() const@plt>
    0x276b40a: mov    ebp,eax
    0x276b40c: mov    rdi,rbx
    0x276b40f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x276b414: mov    DWORD PTR [rax+0x14],ebp
    0x276b417: mov    rdi,r14
    0x276b41a: call   1f3a2c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::max_allocated() const@plt>
    0x276b41f: mov    ebp,eax
    0x276b421: mov    rdi,rbx
    0x276b424: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x276b429: mov    DWORD PTR [rax+0xc],ebp
    0x276b42c: add    rsp,0x20
    0x276b430: pop    rbx
    0x276b431: pop    r14
    0x276b433: pop    rbp
    0x276b434: ret
    */
    throw "TODO: reconstruct 0x276b3a0";
}
// XP2 pending 0x276b240
void GameCore::Cache::GameVictory::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x276b240: push   r15
    0x276b242: push   r14
    0x276b244: push   r12
    0x276b246: push   rbx
    0x276b247: sub    rsp,0xf8
    0x276b24e: mov    r14,QWORD PTR [rip+0x13b23e3]        # 3b1d638 <GameCore::Cache::GameVictory::EventStream::Manager::OnPlayerChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13b2128>
    0x276b255: lea    r12,[rsp+0xe0]
    0x276b25d: mov    rdi,r12
    0x276b260: mov    rsi,r14
    0x276b263: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x276b268: mov    r15,QWORD PTR [rip+0x13ac3c9]        # 3b17638 <GameCore::Cache::GameVictory::EventStream::Manager::OnCacheUpdate(GameCore::Events::CacheEventData const&)+0x13ac0c8>
    0x276b26f: lea    rbx,[rsp+0xc8]
    0x276b277: mov    rdi,rbx
    0x276b27a: mov    rsi,r15
    0x276b27d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x276b282: mov    edi,0x81a4085d
    0x276b287: mov    rsi,r12
    0x276b28a: mov    rdx,rbx
    0x276b28d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x276b292: lea    r12,[rsp+0xb0]
    0x276b29a: mov    rdi,r12
    0x276b29d: mov    rsi,r14
    0x276b2a0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x276b2a5: lea    rbx,[rsp+0x98]
    0x276b2ad: mov    rdi,rbx
    0x276b2b0: mov    rsi,r15
    0x276b2b3: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x276b2b8: mov    edi,0x8953f126
    0x276b2bd: mov    rsi,r12
    0x276b2c0: mov    rdx,rbx
    0x276b2c3: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x276b2c8: lea    r12,[rsp+0x80]
    0x276b2d0: mov    rdi,r12
    0x276b2d3: mov    rsi,r14
    0x276b2d6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x276b2db: lea    rbx,[rsp+0x68]
    0x276b2e0: mov    rdi,rbx
    0x276b2e3: mov    rsi,r15
    0x276b2e6: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x276b2eb: mov    edi,0x6c4dc5c4
    0x276b2f0: mov    rsi,r12
    0x276b2f3: mov    rdx,rbx
    0x276b2f6: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x276b2fb: lea    r12,[rsp+0x50]
    0x276b300: mov    rdi,r12
    0x276b303: mov    rsi,r14
    0x276b306: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x276b30b: lea    rbx,[rsp+0x38]
    0x276b310: mov    rdi,rbx
    0x276b313: mov    rsi,r15
    0x276b316: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x276b31b: mov    edi,0xa0a8f479
    0x276b320: mov    rsi,r12
    0x276b323: mov    rdx,rbx
    0x276b326: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x276b32b: lea    r12,[rsp+0x20]
    0x276b330: mov    rdi,r12
    0x276b333: mov    rsi,r14
    0x276b336: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x276b33b: lea    rbx,[rsp+0x8]
    0x276b340: mov    rdi,rbx
    0x276b343: mov    rsi,r15
    0x276b346: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x276b34b: mov    edi,0x7ecbee7d
    0x276b350: mov    rsi,r12
    0x276b353: mov    rdx,rbx
    0x276b356: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x276b35b: add    rsp,0xf8
    0x276b362: pop    rbx
    0x276b363: pop    r12
    0x276b365: pop    r14
    0x276b367: pop    r15
    0x276b369: ret
    */
    throw "TODO: reconstruct 0x276b240";
}
// XP2 pending 0x276b380
void GameCore::Cache::GameVictory::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x276b380: ret
    */
    throw "TODO: reconstruct 0x276b380";
}
// XP2 pending 0x276b510
void GameCore::Cache::GameVictory::EventStream::Manager::OnPlayerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x276b510: push   rbp
    0x276b511: push   r15
    0x276b513: push   r14
    0x276b515: push   rbx
    0x276b516: push   rax
    0x276b517: mov    r14d,edi
    0x276b51a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x276b51f: xor    esi,esi
    0x276b521: mov    rdi,rax
    0x276b524: call   1e9c200 <GameCore::Cache::GameVictory::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x276b529: mov    ebp,eax
    0x276b52b: cmp    ebp,0xffffffff
    0x276b52e: je     276b55e
    0x276b530: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x276b535: mov    rbx,rax
    0x276b538: mov    rax,QWORD PTR [rbx]
    0x276b53b: mov    r15,QWORD PTR [rax+0xb8]
    0x276b542: mov    rdi,rsp
    0x276b545: mov    esi,0x961c9a8b
    0x276b54a: mov    edx,ebp
    0x276b54c: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x276b551: mov    rdx,QWORD PTR [rsp]
    0x276b555: mov    rdi,rbx
    0x276b558: mov    esi,r14d
    0x276b55b: call   r15
    0x276b55e: add    rsp,0x8
    0x276b562: pop    rbx
    0x276b563: pop    r14
    0x276b565: pop    r15
    0x276b567: pop    rbp
    0x276b568: ret
    */
    throw "TODO: reconstruct 0x276b510";
}
// XP2 pending 0x276b570
void GameCore::Cache::GameVictory::EventStream::Manager::OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x276b570: cmp    DWORD PTR [rdi+0x8],0x961c9a8b
    0x276b577: jne    276b581
    0x276b579: mov    edi,DWORD PTR [rdi+0xc]
    0x276b57c: jmp    1ebebc0 <GameCore::Cache::GameVictory::EventStream::Manager::Process(unsigned int)@plt>
    0x276b581: ret
    */
    throw "TODO: reconstruct 0x276b570";
}
#endif // XP2 scaffold
