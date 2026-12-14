
#if 0 // XP2 scaffold
// GameCore::Cache::GameHistoryManager::EventStream::Manager
// XP2 pending 0x275fed0
GameCore::Cache::GameHistoryManager::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x275fed0: push   rbx
    0x275fed1: mov    rbx,rdi
    0x275fed4: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x275fed9: mov    rax,QWORD PTR [rip+0x13be908]        # 3b1e7e8 <vtable for GameCore::Cache::GameHistoryManager::EventStream::Manager+0x68b78>
    0x275fee0: add    rax,0x10
    0x275fee4: mov    QWORD PTR [rbx],rax
    0x275fee7: pop    rbx
    0x275fee8: ret
    */
    throw "TODO: reconstruct 0x275fed0";
}
// XP2 pending 0x275fbc0
uint GameCore::Cache::GameHistoryManager::EventStream::Manager::Add(GameCore::Cache::GameHistoryManager::EventStream::Type eType, const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    /* XP2 assembly
    0x275fbc0: push   r14
    0x275fbc2: push   rbx
    0x275fbc3: push   rax
    0x275fbc4: cmp    edi,0xa5fda3e0
    0x275fbca: je     275fc0e
    0x275fbcc: mov    ebx,0xffffffff
    0x275fbd1: cmp    edi,0xb40e1b81
    0x275fbd7: jne    275fc41
    0x275fbd9: lea    r14,[rip+0x14a2a70]        # 3c02650 <GameCore::Cache::GameHistoryManager::EventStream::ms_aRebuildEventInstances>
    0x275fbe0: mov    rdi,r14
    0x275fbe3: call   1f83540 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::Alloc()@plt>
    0x275fbe8: mov    ebx,eax
    0x275fbea: mov    rdi,r14
    0x275fbed: mov    esi,ebx
    0x275fbef: call   1f6f000 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::operator[](unsigned int)@plt>
    0x275fbf4: mov    r14,rax
    0x275fbf7: call   1ef1b30 <GameCore::Game::History::Manager::Get()@plt>
    0x275fbfc: mov    edx,0x1
    0x275fc01: mov    rdi,rax
    0x275fc04: mov    rsi,r14
    0x275fc07: call   1e06a10 <GameCore::Cache::Game::History::Manager::Fill(GameCore::Game::History::Manager const*, GameCore::Cache::Game::History::Manager::Values&, bool)@plt>
    0x275fc0c: jmp    275fc41
    0x275fc0e: lea    r14,[rip+0x14a2a8b]        # 3c026a0 <GameCore::Cache::GameHistoryManager::EventStream::ms_aMomentEventInstances>
    0x275fc15: mov    rdi,r14
    0x275fc18: call   1f6a820 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::Alloc()@plt>
    0x275fc1d: mov    ebx,eax
    0x275fc1f: mov    rdi,r14
    0x275fc22: mov    esi,ebx
    0x275fc24: call   1ed37e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::operator[](unsigned int)@plt>
    0x275fc29: mov    r14,rax
    0x275fc2c: call   1ef1b30 <GameCore::Game::History::Manager::Get()@plt>
    0x275fc31: mov    edx,0x1
    0x275fc36: mov    rdi,rax
    0x275fc39: mov    rsi,r14
    0x275fc3c: call   1f8cff0 <GameCore::Cache::Game::History::Manager::Fill(GameCore::Game::History::Manager const*, GameCore::GameHistoryManager::Reflection::Moment1&, bool)@plt>
    0x275fc41: mov    eax,ebx
    0x275fc43: add    rsp,0x8
    0x275fc47: pop    rbx
    0x275fc48: pop    r14
    0x275fc4a: ret
    */
    throw "TODO: reconstruct 0x275fbc0";
}
// XP2 pending 0x275fc50
void GameCore::Cache::GameHistoryManager::EventStream::Manager::Process(GameCore::Cache::GameHistoryManager::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x275fc50: push   rbp
    0x275fc51: push   r14
    0x275fc53: push   rbx
    0x275fc54: mov    ebx,esi
    0x275fc56: mov    ebp,edi
    0x275fc58: cmp    ebp,0xa5fda3e0
    0x275fc5e: je     275fca9
    0x275fc60: cmp    ebp,0xb40e1b81
    0x275fc66: jne    275fcf1
    0x275fc6c: lea    rdi,[rip+0x14a29dd]        # 3c02650 <GameCore::Cache::GameHistoryManager::EventStream::ms_aRebuildEventInstances>
    0x275fc73: mov    esi,ebx
    0x275fc75: call   1edce00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::is_element_valid(unsigned int) const@plt>
    0x275fc7a: test   al,al
    0x275fc7c: je     275fcf1
    0x275fc7e: lea    rdi,[rip+0x14a29cb]        # 3c02650 <GameCore::Cache::GameHistoryManager::EventStream::ms_aRebuildEventInstances>
    0x275fc85: mov    esi,ebx
    0x275fc87: call   1f6f000 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::operator[](unsigned int)@plt>
    0x275fc8c: mov    r14,rax
    0x275fc8f: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x275fc94: mov    rdi,rax
    0x275fc97: call   1ebb3c0 <GameCore::Cache::Game::Instance::EditHistoryManager()@plt>
    0x275fc9c: mov    rdi,rax
    0x275fc9f: mov    rsi,r14
    0x275fca2: call   1e17830 <GameCore::Cache::Game::History::Manager::Update(GameCore::Cache::Game::History::Manager::Values const&)@plt>
    0x275fca7: jmp    275fce4
    0x275fca9: lea    rdi,[rip+0x14a29f0]        # 3c026a0 <GameCore::Cache::GameHistoryManager::EventStream::ms_aMomentEventInstances>
    0x275fcb0: mov    esi,ebx
    0x275fcb2: call   1e00940 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::is_element_valid(unsigned int) const@plt>
    0x275fcb7: test   al,al
    0x275fcb9: je     275fcf1
    0x275fcbb: lea    rdi,[rip+0x14a29de]        # 3c026a0 <GameCore::Cache::GameHistoryManager::EventStream::ms_aMomentEventInstances>
    0x275fcc2: mov    esi,ebx
    0x275fcc4: call   1ed37e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::operator[](unsigned int)@plt>
    0x275fcc9: mov    r14,rax
    0x275fccc: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x275fcd1: mov    rdi,rax
    0x275fcd4: call   1ebb3c0 <GameCore::Cache::Game::Instance::EditHistoryManager()@plt>
    0x275fcd9: mov    rdi,rax
    0x275fcdc: mov    rsi,r14
    0x275fcdf: call   1e910b0 <GameCore::Cache::Game::History::Manager::Update(GameCore::GameHistoryManager::Reflection::Moment1 const&)@plt>
    0x275fce4: mov    edi,ebp
    0x275fce6: mov    esi,ebx
    0x275fce8: pop    rbx
    0x275fce9: pop    r14
    0x275fceb: pop    rbp
    0x275fcec: jmp    1e7a740 <GameCore::Cache::GameHistoryManager::EventStream::Manager::Destroy(GameCore::Cache::GameHistoryManager::EventStream::Type, unsigned int)@plt>
    0x275fcf1: pop    rbx
    0x275fcf2: pop    r14
    0x275fcf4: pop    rbp
    0x275fcf5: ret
    */
    throw "TODO: reconstruct 0x275fc50";
}
// XP2 pending 0x275fd00
void GameCore::Cache::GameHistoryManager::EventStream::Manager::Destroy(GameCore::Cache::GameHistoryManager::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x275fd00: cmp    edi,0xa5fda3e0
    0x275fd06: je     275fd1c
    0x275fd08: cmp    edi,0xb40e1b81
    0x275fd0e: jne    275fd28
    0x275fd10: lea    rdi,[rip+0x14a2939]        # 3c02650 <GameCore::Cache::GameHistoryManager::EventStream::ms_aRebuildEventInstances>
    0x275fd17: jmp    1e262e0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>&, unsigned int)@plt>
    0x275fd1c: lea    rdi,[rip+0x14a297d]        # 3c026a0 <GameCore::Cache::GameHistoryManager::EventStream::ms_aMomentEventInstances>
    0x275fd23: jmp    1e0af50 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>&, unsigned int)@plt>
    0x275fd28: ret
    */
    throw "TODO: reconstruct 0x275fd00";
}
// XP2 pending 0x275fd30
void GameCore::Cache::GameHistoryManager::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x275fd30: push   rax
    0x275fd31: lea    rdi,[rip+0x14a2918]        # 3c02650 <GameCore::Cache::GameHistoryManager::EventStream::ms_aRebuildEventInstances>
    0x275fd38: call   1e43910 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::clear()@plt>
    0x275fd3d: lea    rdi,[rip+0x14a295c]        # 3c026a0 <GameCore::Cache::GameHistoryManager::EventStream::ms_aMomentEventInstances>
    0x275fd44: pop    rax
    0x275fd45: jmp    1f93ab0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::clear()@plt>
    */
    throw "TODO: reconstruct 0x275fd30";
}
// XP2 pending 0x275f9b0
void GameCore::Cache::GameHistoryManager::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x275f9b0: push   rbx
    0x275f9b1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x275f9b6: lea    rdx,[rip+0x7a948d]        # 2f08e4a <typeinfo name for GameCore::Cache::GameHeroesManager::EventStream::Manager+0x3a>
    0x275f9bd: mov    edi,0x8
    0x275f9c2: mov    ecx,0x23
    0x275f9c7: mov    r8d,0x33
    0x275f9cd: xor    r9d,r9d
    0x275f9d0: mov    esi,eax
    0x275f9d2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x275f9d7: mov    rbx,rax
    0x275f9da: mov    rdi,rbx
    0x275f9dd: call   1e10540 <GameCore::Cache::GameHistoryManager::EventStream::Manager::Manager()@plt>
    0x275f9e2: mov    rdi,rbx
    0x275f9e5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x275f9ea: lea    rdi,[rip+0x7a94ba]        # 2f08eab <typeinfo name for GameCore::Cache::GameHeroesManager::EventStream::Manager+0x9b>
    0x275f9f1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x275f9f6: lea    rdi,[rip+0x7a94c3]        # 2f08ec0 <typeinfo name for GameCore::Cache::GameHeroesManager::EventStream::Manager+0xb0>
    0x275f9fd: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x275fa02: pop    rbx
    0x275fa03: jmp    1f20b60 <GameCore::Cache::GameHistoryManager::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x275f9b0";
}
// XP2 pending 0x275fa60
void GameCore::Cache::GameHistoryManager::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x275fa60: push   rax
    0x275fa61: lea    rdi,[rip+0x14a2be8]        # 3c02650 <GameCore::Cache::GameHistoryManager::EventStream::ms_aRebuildEventInstances>
    0x275fa68: call   1f29950 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::destroy()@plt>
    0x275fa6d: lea    rdi,[rip+0x14a2c2c]        # 3c026a0 <GameCore::Cache::GameHistoryManager::EventStream::ms_aMomentEventInstances>
    0x275fa74: pop    rax
    0x275fa75: jmp    1e5b850 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x275fa60";
}
// XP2 pending 0x275fa90
const char * GameCore::Cache::GameHistoryManager::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x275fa90: lea    rax,[rip+0x7af0f7]        # 2f0eb8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x29e>
    0x275fa97: ret
    */
    throw "TODO: reconstruct 0x275fa90";
}
// XP2 pending 0x275faa0
void GameCore::Cache::GameHistoryManager::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x275faa0: push   rbp
    0x275faa1: push   r14
    0x275faa3: push   rbx
    0x275faa4: sub    rsp,0x20
    0x275faa8: mov    rbx,rsi
    0x275faab: lea    r14,[rsp+0x8]
    0x275fab0: mov    rdi,r14
    0x275fab3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x275fab8: mov    rdi,rbx
    0x275fabb: mov    rsi,r14
    0x275fabe: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x275fac3: mov    rdi,rbx
    0x275fac6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275facb: mov    DWORD PTR [rax],0xb40e1b81
    0x275fad1: lea    r14,[rip+0x14a2b78]        # 3c02650 <GameCore::Cache::GameHistoryManager::EventStream::ms_aRebuildEventInstances>
    0x275fad8: mov    rdi,r14
    0x275fadb: call   1f66cc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::size() const@plt>
    0x275fae0: mov    ebp,eax
    0x275fae2: mov    rdi,rbx
    0x275fae5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275faea: mov    DWORD PTR [rax+0x4],ebp
    0x275faed: mov    rdi,r14
    0x275faf0: call   1f13f10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::capacity() const@plt>
    0x275faf5: mov    ebp,eax
    0x275faf7: mov    rdi,rbx
    0x275fafa: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275faff: mov    DWORD PTR [rax+0x8],ebp
    0x275fb02: mov    rdi,r14
    0x275fb05: call   1f16d90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::entry_size() const@plt>
    0x275fb0a: mov    ebp,eax
    0x275fb0c: mov    rdi,rbx
    0x275fb0f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275fb14: mov    DWORD PTR [rax+0x14],ebp
    0x275fb17: mov    rdi,r14
    0x275fb1a: call   1f14db0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::max_allocated() const@plt>
    0x275fb1f: mov    ebp,eax
    0x275fb21: mov    rdi,rbx
    0x275fb24: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275fb29: mov    DWORD PTR [rax+0xc],ebp
    0x275fb2c: lea    rbp,[rsp+0x8]
    0x275fb31: mov    rdi,rbp
    0x275fb34: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x275fb39: mov    rdi,rbx
    0x275fb3c: mov    rsi,rbp
    0x275fb3f: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x275fb44: mov    rdi,rbx
    0x275fb47: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275fb4c: mov    DWORD PTR [rax],0xa5fda3e0
    0x275fb52: lea    r14,[rip+0x14a2b47]        # 3c026a0 <GameCore::Cache::GameHistoryManager::EventStream::ms_aMomentEventInstances>
    0x275fb59: mov    rdi,r14
    0x275fb5c: call   1f88f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::size() const@plt>
    0x275fb61: mov    ebp,eax
    0x275fb63: mov    rdi,rbx
    0x275fb66: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275fb6b: mov    DWORD PTR [rax+0x4],ebp
    0x275fb6e: mov    rdi,r14
    0x275fb71: call   1f0e060 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::capacity() const@plt>
    0x275fb76: mov    ebp,eax
    0x275fb78: mov    rdi,rbx
    0x275fb7b: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275fb80: mov    DWORD PTR [rax+0x8],ebp
    0x275fb83: mov    rdi,r14
    0x275fb86: call   1e35430 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::entry_size() const@plt>
    0x275fb8b: mov    ebp,eax
    0x275fb8d: mov    rdi,rbx
    0x275fb90: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275fb95: mov    DWORD PTR [rax+0x14],ebp
    0x275fb98: mov    rdi,r14
    0x275fb9b: call   1fb1460 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::max_allocated() const@plt>
    0x275fba0: mov    ebp,eax
    0x275fba2: mov    rdi,rbx
    0x275fba5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275fbaa: mov    DWORD PTR [rax+0xc],ebp
    0x275fbad: add    rsp,0x20
    0x275fbb1: pop    rbx
    0x275fbb2: pop    r14
    0x275fbb4: pop    rbp
    0x275fbb5: ret
    */
    throw "TODO: reconstruct 0x275faa0";
}
// XP2 pending 0x275fa10
void GameCore::Cache::GameHistoryManager::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x275fa10: push   r14
    0x275fa12: push   rbx
    0x275fa13: sub    rsp,0x38
    0x275fa17: mov    rsi,QWORD PTR [rip+0x13aa8c2]        # 3b0a2e0 <GameCore::Cache::GameHistoryManager::EventStream::Manager::OnGameHistoryMomentRecorded(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13aa590>
    0x275fa1e: lea    r14,[rsp+0x20]
    0x275fa23: mov    rdi,r14
    0x275fa26: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x275fa2b: mov    rsi,QWORD PTR [rip+0x13a9276]        # 3b08ca8 <GameCore::Cache::GameHistoryManager::EventStream::Manager::OnGameHistoryCacheUpdate(GameCore::Events::CacheEventData const&)+0x13a8ef8>
    0x275fa32: lea    rbx,[rsp+0x8]
    0x275fa37: mov    rdi,rbx
    0x275fa3a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x275fa3f: mov    edi,0x4710f1a4
    0x275fa44: mov    rsi,r14
    0x275fa47: mov    rdx,rbx
    0x275fa4a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x275fa4f: add    rsp,0x38
    0x275fa53: pop    rbx
    0x275fa54: pop    r14
    0x275fa56: ret
    */
    throw "TODO: reconstruct 0x275fa10";
}
// XP2 pending 0x275fa80
void GameCore::Cache::GameHistoryManager::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x275fa80: ret
    */
    throw "TODO: reconstruct 0x275fa80";
}
// XP2 pending 0x275fd50
void GameCore::Cache::GameHistoryManager::EventStream::Manager::OnGameHistoryMomentRecorded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x275fd50: push   rbp
    0x275fd51: push   r15
    0x275fd53: push   r14
    0x275fd55: push   rbx
    0x275fd56: push   rax
    0x275fd57: mov    r14d,edi
    0x275fd5a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x275fd5f: mov    edi,0xa5fda3e0
    0x275fd64: xor    edx,edx
    0x275fd66: call   1e371e0 <GameCore::Cache::GameHistoryManager::EventStream::Manager::Add(GameCore::Cache::GameHistoryManager::EventStream::Type, GameCore::Game::Instance const*, bool)@plt>
    0x275fd6b: mov    ebp,eax
    0x275fd6d: cmp    ebp,0xffffffff
    0x275fd70: je     275fda0
    0x275fd72: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x275fd77: mov    rbx,rax
    0x275fd7a: mov    rax,QWORD PTR [rbx]
    0x275fd7d: mov    r15,QWORD PTR [rax+0xb8]
    0x275fd84: mov    rdi,rsp
    0x275fd87: mov    esi,0xa5fda3e0
    0x275fd8c: mov    edx,ebp
    0x275fd8e: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x275fd93: mov    rdx,QWORD PTR [rsp]
    0x275fd97: mov    rdi,rbx
    0x275fd9a: mov    esi,r14d
    0x275fd9d: call   r15
    0x275fda0: add    rsp,0x8
    0x275fda4: pop    rbx
    0x275fda5: pop    r14
    0x275fda7: pop    r15
    0x275fda9: pop    rbp
    0x275fdaa: ret
    */
    throw "TODO: reconstruct 0x275fd50";
}
// XP2 pending 0x275fdb0
void GameCore::Cache::GameHistoryManager::EventStream::Manager::OnGameHistoryCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x275fdb0: mov    rax,rdi
    0x275fdb3: mov    edi,DWORD PTR [rax+0x8]
    0x275fdb6: cmp    edi,0xb40e1b81
    0x275fdbc: je     275fdc6
    0x275fdbe: cmp    edi,0xa5fda3e0
    0x275fdc4: jne    275fdce
    0x275fdc6: mov    esi,DWORD PTR [rax+0xc]
    0x275fdc9: jmp    1e54110 <GameCore::Cache::GameHistoryManager::EventStream::Manager::Process(GameCore::Cache::GameHistoryManager::EventStream::Type, unsigned int)@plt>
    0x275fdce: ret
    */
    throw "TODO: reconstruct 0x275fdb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameHistoryManager::EventStream::MomentEntry
// XP2 pending 0x2761000
GameCore::Cache::GameHistoryManager::EventStream::MomentEntry::MomentEntry() {
    /* XP2 assembly
    0x2761000: jmp    1ebd6d0 <GameCore::GameHistoryManager::Reflection::Moment1::Moment1()@plt>
    */
    throw "TODO: reconstruct 0x2761000";
}
// XP2 pending 0x2761d70
GameCore::Cache::GameHistoryManager::EventStream::MomentEntry::~MomentEntry() {
    /* XP2 assembly
    0x2761d70: jmp    1fa35d0 <GameCore::GameHistoryManager::Reflection::Moment1::~Moment1()@plt>
    */
    throw "TODO: reconstruct 0x2761d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry
// XP2 pending 0x27607f0
GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry::RebuildEntry() {
    /* XP2 assembly
    0x27607f0: jmp    1e8f9a0 <GameCore::Cache::Game::History::Manager::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27607f0";
}
// XP2 pending 0x2761b60
GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry::~RebuildEntry() {
    /* XP2 assembly
    0x2761b60: jmp    1f72550 <GameCore::Cache::Game::History::Manager::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2761b60";
}
#endif // XP2 scaffold
