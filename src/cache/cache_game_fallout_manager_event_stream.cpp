
#if 0 // XP2 scaffold
// GameCore::Cache::Game::Fallout::EventStream::Manager
// XP2 pending 0x2753430
GameCore::Cache::Game::Fallout::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x2753430: push   rbx
    0x2753431: mov    rbx,rdi
    0x2753434: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x2753439: mov    rax,QWORD PTR [rip+0x13c61a8]        # 3b195e8 <vtable for GameCore::Cache::Game::Fallout::EventStream::Manager+0x63ae8>
    0x2753440: add    rax,0x10
    0x2753444: mov    QWORD PTR [rbx],rax
    0x2753447: pop    rbx
    0x2753448: ret
    */
    throw "TODO: reconstruct 0x2753430";
}
// XP2 pending 0x2753060
uint GameCore::Cache::Game::Fallout::EventStream::Manager::AddFalloutEntry(int iPlotID, int iFalloutTurnsRemaining, bool bPreventWork) {
    /* XP2 assembly
    0x2753060: push   rbp
    0x2753061: push   r15
    0x2753063: push   r14
    0x2753065: push   r12
    0x2753067: push   rbx
    0x2753068: mov    r14d,edx
    0x275306b: mov    r12d,esi
    0x275306e: mov    ebx,edi
    0x2753070: lea    r15,[rip+0x14af379]        # 3c023f0 <GameCore::Cache::Game::Fallout::EventStream::ms_aFalloutEventInstances>
    0x2753077: mov    rdi,r15
    0x275307a: call   1edddb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::Alloc()@plt>
    0x275307f: mov    ebp,eax
    0x2753081: mov    rdi,r15
    0x2753084: mov    esi,ebp
    0x2753086: call   1e302c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::operator[](unsigned int)@plt>
    0x275308b: mov    DWORD PTR [rax],ebx
    0x275308d: mov    DWORD PTR [rax+0x4],r12d
    0x2753091: mov    BYTE PTR [rax+0x8],r14b
    0x2753095: mov    eax,ebp
    0x2753097: pop    rbx
    0x2753098: pop    r12
    0x275309a: pop    r14
    0x275309c: pop    r15
    0x275309e: pop    rbp
    0x275309f: ret
    */
    throw "TODO: reconstruct 0x2753060";
}
// XP2 pending 0x27530a0
uint GameCore::Cache::Game::Fallout::EventStream::Manager::AddReactorEntry(int iPlotID) {
    /* XP2 assembly
    0x27530a0: push   rbp
    0x27530a1: push   r14
    0x27530a3: push   rbx
    0x27530a4: mov    ebx,edi
    0x27530a6: lea    r14,[rip+0x14af393]        # 3c02440 <GameCore::Cache::Game::Fallout::EventStream::ms_aReactorEventInstances>
    0x27530ad: mov    rdi,r14
    0x27530b0: call   1e4b730 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::Alloc()@plt>
    0x27530b5: mov    ebp,eax
    0x27530b7: mov    rdi,r14
    0x27530ba: mov    esi,ebp
    0x27530bc: call   1e38690 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::operator[](unsigned int)@plt>
    0x27530c1: mov    DWORD PTR [rax],ebx
    0x27530c3: mov    eax,ebp
    0x27530c5: pop    rbx
    0x27530c6: pop    r14
    0x27530c8: pop    rbp
    0x27530c9: ret
    */
    throw "TODO: reconstruct 0x27530a0";
}
// XP2 pending 0x27530d0
void GameCore::Cache::Game::Fallout::EventStream::Manager::ProcessFallout(uint uiID) {
    /* XP2 assembly
    0x27530d0: push   r14
    0x27530d2: push   rbx
    0x27530d3: push   rax
    0x27530d4: mov    ebx,edi
    0x27530d6: lea    rdi,[rip+0x14af313]        # 3c023f0 <GameCore::Cache::Game::Fallout::EventStream::ms_aFalloutEventInstances>
    0x27530dd: mov    esi,ebx
    0x27530df: call   1fb62e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::is_element_valid(unsigned int) const@plt>
    0x27530e4: test   al,al
    0x27530e6: je     2753124
    0x27530e8: lea    rdi,[rip+0x14af301]        # 3c023f0 <GameCore::Cache::Game::Fallout::EventStream::ms_aFalloutEventInstances>
    0x27530ef: mov    esi,ebx
    0x27530f1: call   1e302c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::operator[](unsigned int)@plt>
    0x27530f6: mov    r14,rax
    0x27530f9: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x27530fe: mov    rdi,rax
    0x2753101: call   1f8a3f0 <GameCore::Cache::Game::Instance::EditFalloutManager()@plt>
    0x2753106: mov    rdi,rax
    0x2753109: mov    rsi,r14
    0x275310c: call   1f364f0 <GameCore::Cache::Game::Fallout::Manager::UpdateFallout(GameCore::Cache::Game::Fallout::EventStream::FalloutEntry const&)@plt>
    0x2753111: mov    edi,0xdfd0a9eb
    0x2753116: mov    esi,ebx
    0x2753118: add    rsp,0x8
    0x275311c: pop    rbx
    0x275311d: pop    r14
    0x275311f: jmp    1ec5a10 <GameCore::Cache::Game::Fallout::EventStream::Manager::Destroy(GameCore::Cache::Game::Fallout::EventStream::Type, unsigned int)@plt>
    0x2753124: add    rsp,0x8
    0x2753128: pop    rbx
    0x2753129: pop    r14
    0x275312b: ret
    */
    throw "TODO: reconstruct 0x27530d0";
}
// XP2 pending 0x2753160
void GameCore::Cache::Game::Fallout::EventStream::Manager::ProcessReactor(uint uiID) {
    /* XP2 assembly
    0x2753160: push   r14
    0x2753162: push   rbx
    0x2753163: push   rax
    0x2753164: mov    ebx,edi
    0x2753166: lea    rdi,[rip+0x14af2d3]        # 3c02440 <GameCore::Cache::Game::Fallout::EventStream::ms_aReactorEventInstances>
    0x275316d: mov    esi,ebx
    0x275316f: call   1ef22d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::is_element_valid(unsigned int) const@plt>
    0x2753174: test   al,al
    0x2753176: je     27531b4
    0x2753178: lea    rdi,[rip+0x14af2c1]        # 3c02440 <GameCore::Cache::Game::Fallout::EventStream::ms_aReactorEventInstances>
    0x275317f: mov    esi,ebx
    0x2753181: call   1e38690 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::operator[](unsigned int)@plt>
    0x2753186: mov    r14,rax
    0x2753189: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x275318e: mov    rdi,rax
    0x2753191: call   1f8a3f0 <GameCore::Cache::Game::Instance::EditFalloutManager()@plt>
    0x2753196: mov    rdi,rax
    0x2753199: mov    rsi,r14
    0x275319c: call   1f93820 <GameCore::Cache::Game::Fallout::Manager::UpdateReactor(GameCore::Cache::Game::Fallout::EventStream::ReactorEntry const&)@plt>
    0x27531a1: mov    edi,0xf39b08f7
    0x27531a6: mov    esi,ebx
    0x27531a8: add    rsp,0x8
    0x27531ac: pop    rbx
    0x27531ad: pop    r14
    0x27531af: jmp    1ec5a10 <GameCore::Cache::Game::Fallout::EventStream::Manager::Destroy(GameCore::Cache::Game::Fallout::EventStream::Type, unsigned int)@plt>
    0x27531b4: add    rsp,0x8
    0x27531b8: pop    rbx
    0x27531b9: pop    r14
    0x27531bb: ret
    */
    throw "TODO: reconstruct 0x2753160";
}
// XP2 pending 0x2753130
void GameCore::Cache::Game::Fallout::EventStream::Manager::Destroy(GameCore::Cache::Game::Fallout::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x2753130: cmp    edi,0xf39b08f7
    0x2753136: je     275314c
    0x2753138: cmp    edi,0xdfd0a9eb
    0x275313e: jne    2753158
    0x2753140: lea    rdi,[rip+0x14af2a9]        # 3c023f0 <GameCore::Cache::Game::Fallout::EventStream::ms_aFalloutEventInstances>
    0x2753147: jmp    1eee0c0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>&, unsigned int)@plt>
    0x275314c: lea    rdi,[rip+0x14af2ed]        # 3c02440 <GameCore::Cache::Game::Fallout::EventStream::ms_aReactorEventInstances>
    0x2753153: jmp    1e10de0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>&, unsigned int)@plt>
    0x2753158: ret
    */
    throw "TODO: reconstruct 0x2753130";
}
// XP2 pending 0x27531c0
void GameCore::Cache::Game::Fallout::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27531c0: push   rax
    0x27531c1: lea    rdi,[rip+0x14af228]        # 3c023f0 <GameCore::Cache::Game::Fallout::EventStream::ms_aFalloutEventInstances>
    0x27531c8: call   1f4a600 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::clear()@plt>
    0x27531cd: lea    rdi,[rip+0x14af26c]        # 3c02440 <GameCore::Cache::Game::Fallout::EventStream::ms_aReactorEventInstances>
    0x27531d4: pop    rax
    0x27531d5: jmp    1ea6fc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27531c0";
}
// XP2 pending 0x2753290
void GameCore::Cache::Game::Fallout::EventStream::Manager::PublishFalloutUpdate(uint hEvent, int iPlotID, int iFalloutTurnsRemaining, bool bPreventWork) {
    /* XP2 assembly
    0x2753290: push   rbp
    0x2753291: push   r15
    0x2753293: push   r14
    0x2753295: push   rbx
    0x2753296: push   rax
    0x2753297: mov    r14d,edi
    0x275329a: mov    edi,esi
    0x275329c: mov    esi,edx
    0x275329e: mov    edx,ecx
    0x27532a0: call   1e6bef0 <GameCore::Cache::Game::Fallout::EventStream::Manager::AddFalloutEntry(int, int, bool)@plt>
    0x27532a5: mov    ebp,eax
    0x27532a7: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27532ac: mov    rbx,rax
    0x27532af: mov    rax,QWORD PTR [rbx]
    0x27532b2: mov    r15,QWORD PTR [rax+0xb8]
    0x27532b9: mov    rdi,rsp
    0x27532bc: mov    esi,0xdfd0a9eb
    0x27532c1: mov    edx,ebp
    0x27532c3: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27532c8: mov    rdx,QWORD PTR [rsp]
    0x27532cc: mov    rdi,rbx
    0x27532cf: mov    esi,r14d
    0x27532d2: call   r15
    0x27532d5: add    rsp,0x8
    0x27532d9: pop    rbx
    0x27532da: pop    r14
    0x27532dc: pop    r15
    0x27532de: pop    rbp
    0x27532df: ret
    */
    throw "TODO: reconstruct 0x2753290";
}
// XP2 pending 0x27532e0
void GameCore::Cache::Game::Fallout::EventStream::Manager::PublishReactorUpdate(uint hEvent, int iPlotID) {
    /* XP2 assembly
    0x27532e0: push   rbp
    0x27532e1: push   r15
    0x27532e3: push   r14
    0x27532e5: push   rbx
    0x27532e6: push   rax
    0x27532e7: mov    r14d,edi
    0x27532ea: mov    edi,esi
    0x27532ec: call   1ee22d0 <GameCore::Cache::Game::Fallout::EventStream::Manager::AddReactorEntry(int)@plt>
    0x27532f1: mov    ebp,eax
    0x27532f3: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27532f8: mov    rbx,rax
    0x27532fb: mov    rax,QWORD PTR [rbx]
    0x27532fe: mov    r15,QWORD PTR [rax+0xb8]
    0x2753305: mov    rdi,rsp
    0x2753308: mov    esi,0xf39b08f7
    0x275330d: mov    edx,ebp
    0x275330f: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x2753314: mov    rdx,QWORD PTR [rsp]
    0x2753318: mov    rdi,rbx
    0x275331b: mov    esi,r14d
    0x275331e: call   r15
    0x2753321: add    rsp,0x8
    0x2753325: pop    rbx
    0x2753326: pop    r14
    0x2753328: pop    r15
    0x275332a: pop    rbp
    0x275332b: ret
    */
    throw "TODO: reconstruct 0x27532e0";
}
// XP2 pending 0x2752e20
void GameCore::Cache::Game::Fallout::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x2752e20: push   rbx
    0x2752e21: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2752e26: lea    rdx,[rip+0x7b5cbf]        # 2f08aec <typeinfo name for GameCore::Cache::Game::EventStream::Manager+0x2c>
    0x2752e2d: mov    edi,0x8
    0x2752e32: mov    ecx,0x22
    0x2752e37: mov    r8d,0x33
    0x2752e3d: xor    r9d,r9d
    0x2752e40: mov    esi,eax
    0x2752e42: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2752e47: mov    rbx,rax
    0x2752e4a: mov    rdi,rbx
    0x2752e4d: call   1e338a0 <GameCore::Cache::Game::Fallout::EventStream::Manager::Manager()@plt>
    0x2752e52: mov    rdi,rbx
    0x2752e55: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x2752e5a: lea    rdi,[rip+0x7b5cec]        # 2f08b4d <typeinfo name for GameCore::Cache::Game::EventStream::Manager+0x8d>
    0x2752e61: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x2752e66: lea    rdi,[rip+0x7b5cf5]        # 2f08b62 <typeinfo name for GameCore::Cache::Game::EventStream::Manager+0xa2>
    0x2752e6d: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x2752e72: pop    rbx
    0x2752e73: jmp    1ee61a0 <GameCore::Cache::Game::Fallout::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x2752e20";
}
// XP2 pending 0x2752f00
void GameCore::Cache::Game::Fallout::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x2752f00: push   rax
    0x2752f01: lea    rdi,[rip+0x14af4e8]        # 3c023f0 <GameCore::Cache::Game::Fallout::EventStream::ms_aFalloutEventInstances>
    0x2752f08: call   1f2ac30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::destroy()@plt>
    0x2752f0d: lea    rdi,[rip+0x14af52c]        # 3c02440 <GameCore::Cache::Game::Fallout::EventStream::ms_aReactorEventInstances>
    0x2752f14: pop    rax
    0x2752f15: jmp    1e94df0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x2752f00";
}
// XP2 pending 0x2752f30
const char * GameCore::Cache::Game::Fallout::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x2752f30: lea    rax,[rip+0x7b1b0b]        # 2f04a42 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x502>
    0x2752f37: ret
    */
    throw "TODO: reconstruct 0x2752f30";
}
// XP2 pending 0x2752f40
void GameCore::Cache::Game::Fallout::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2752f40: push   rbp
    0x2752f41: push   r14
    0x2752f43: push   rbx
    0x2752f44: sub    rsp,0x20
    0x2752f48: mov    rbx,rsi
    0x2752f4b: lea    r14,[rsp+0x8]
    0x2752f50: mov    rdi,r14
    0x2752f53: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2752f58: mov    rdi,rbx
    0x2752f5b: mov    rsi,r14
    0x2752f5e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2752f63: mov    rdi,rbx
    0x2752f66: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2752f6b: mov    DWORD PTR [rax],0xdfd0a9eb
    0x2752f71: lea    r14,[rip+0x14af478]        # 3c023f0 <GameCore::Cache::Game::Fallout::EventStream::ms_aFalloutEventInstances>
    0x2752f78: mov    rdi,r14
    0x2752f7b: call   1e4dbf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::size() const@plt>
    0x2752f80: mov    ebp,eax
    0x2752f82: mov    rdi,rbx
    0x2752f85: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2752f8a: mov    DWORD PTR [rax+0x4],ebp
    0x2752f8d: mov    rdi,r14
    0x2752f90: call   1ed1ac0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::capacity() const@plt>
    0x2752f95: mov    ebp,eax
    0x2752f97: mov    rdi,rbx
    0x2752f9a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2752f9f: mov    DWORD PTR [rax+0x8],ebp
    0x2752fa2: mov    rdi,r14
    0x2752fa5: call   1eb8940 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::entry_size() const@plt>
    0x2752faa: mov    ebp,eax
    0x2752fac: mov    rdi,rbx
    0x2752faf: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2752fb4: mov    DWORD PTR [rax+0x14],ebp
    0x2752fb7: mov    rdi,r14
    0x2752fba: call   1fb0ba0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::max_allocated() const@plt>
    0x2752fbf: mov    ebp,eax
    0x2752fc1: mov    rdi,rbx
    0x2752fc4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2752fc9: mov    DWORD PTR [rax+0xc],ebp
    0x2752fcc: lea    rbp,[rsp+0x8]
    0x2752fd1: mov    rdi,rbp
    0x2752fd4: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2752fd9: mov    rdi,rbx
    0x2752fdc: mov    rsi,rbp
    0x2752fdf: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2752fe4: mov    rdi,rbx
    0x2752fe7: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2752fec: mov    DWORD PTR [rax],0xf39b08f7
    0x2752ff2: lea    r14,[rip+0x14af447]        # 3c02440 <GameCore::Cache::Game::Fallout::EventStream::ms_aReactorEventInstances>
    0x2752ff9: mov    rdi,r14
    0x2752ffc: call   1eb1300 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::size() const@plt>
    0x2753001: mov    ebp,eax
    0x2753003: mov    rdi,rbx
    0x2753006: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275300b: mov    DWORD PTR [rax+0x4],ebp
    0x275300e: mov    rdi,r14
    0x2753011: call   1f6ccb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::capacity() const@plt>
    0x2753016: mov    ebp,eax
    0x2753018: mov    rdi,rbx
    0x275301b: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2753020: mov    DWORD PTR [rax+0x8],ebp
    0x2753023: mov    rdi,r14
    0x2753026: call   1f13430 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::entry_size() const@plt>
    0x275302b: mov    ebp,eax
    0x275302d: mov    rdi,rbx
    0x2753030: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2753035: mov    DWORD PTR [rax+0x14],ebp
    0x2753038: mov    rdi,r14
    0x275303b: call   1ea9ac0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::max_allocated() const@plt>
    0x2753040: mov    ebp,eax
    0x2753042: mov    rdi,rbx
    0x2753045: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275304a: mov    DWORD PTR [rax+0xc],ebp
    0x275304d: add    rsp,0x20
    0x2753051: pop    rbx
    0x2753052: pop    r14
    0x2753054: pop    rbp
    0x2753055: ret
    */
    throw "TODO: reconstruct 0x2752f40";
}
// XP2 pending 0x2752e80
void GameCore::Cache::Game::Fallout::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x2752e80: push   r14
    0x2752e82: push   rbx
    0x2752e83: sub    rsp,0x68
    0x2752e87: mov    rsi,QWORD PTR [rip+0x13cbeba]        # 3b1ed48 <GameCore::Cache::Game::Fallout::EventStream::Manager::OnFalloutChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13cbb68>
    0x2752e8e: lea    r14,[rsp+0x50]
    0x2752e93: mov    rdi,r14
    0x2752e96: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2752e9b: mov    rsi,QWORD PTR [rip+0x13c0086]        # 3b12f28 <GameCore::Cache::Game::Fallout::EventStream::Manager::OnFalloutCacheUpdate(GameCore::Events::CacheEventData const&)+0x13bfd08>
    0x2752ea2: lea    rbx,[rsp+0x38]
    0x2752ea7: mov    rdi,rbx
    0x2752eaa: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2752eaf: mov    edi,0x8e5e1e95
    0x2752eb4: mov    rsi,r14
    0x2752eb7: mov    rdx,rbx
    0x2752eba: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2752ebf: mov    rsi,QWORD PTR [rip+0x13beff2]        # 3b11eb8 <GameCore::Cache::Game::Fallout::EventStream::Manager::OnReactorChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13bec78>
    0x2752ec6: lea    r14,[rsp+0x20]
    0x2752ecb: mov    rdi,r14
    0x2752ece: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2752ed3: mov    rsi,QWORD PTR [rip+0x13c721e]        # 3b1a0f8 <GameCore::Cache::Game::Fallout::EventStream::Manager::OnReactorCacheUpdate(GameCore::Events::CacheEventData const&)+0x13c6e88>
    0x2752eda: lea    rbx,[rsp+0x8]
    0x2752edf: mov    rdi,rbx
    0x2752ee2: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2752ee7: mov    edi,0x686fdce3
    0x2752eec: mov    rsi,r14
    0x2752eef: mov    rdx,rbx
    0x2752ef2: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2752ef7: add    rsp,0x68
    0x2752efb: pop    rbx
    0x2752efc: pop    r14
    0x2752efe: ret
    */
    throw "TODO: reconstruct 0x2752e80";
}
// XP2 pending 0x2752f20
void GameCore::Cache::Game::Fallout::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x2752f20: ret
    */
    throw "TODO: reconstruct 0x2752f20";
}
// XP2 pending 0x27531e0
void GameCore::Cache::Game::Fallout::EventStream::Manager::OnFalloutChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27531e0: push   rbp
    0x27531e1: push   rbx
    0x27531e2: push   rax
    0x27531e3: mov    rbx,rsi
    0x27531e6: mov    ebp,edi
    0x27531e8: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x27531ed: lea    rsi,[rbx+0x48]
    0x27531f1: mov    rdi,rax
    0x27531f4: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x27531f9: mov    edx,DWORD PTR [rbx+0x50]
    0x27531fc: xor    ecx,ecx
    0x27531fe: cmp    DWORD PTR [rbx+0x54],0x0
    0x2753202: setg   cl
    0x2753205: mov    edi,ebp
    0x2753207: mov    esi,eax
    0x2753209: add    rsp,0x8
    0x275320d: pop    rbx
    0x275320e: pop    rbp
    0x275320f: jmp    1eef660 <GameCore::Cache::Game::Fallout::EventStream::Manager::PublishFalloutUpdate(unsigned int, int, int, bool)@plt>
    */
    throw "TODO: reconstruct 0x27531e0";
}
// XP2 pending 0x2753240
void GameCore::Cache::Game::Fallout::EventStream::Manager::OnReactorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2753240: push   rbp
    0x2753241: push   rbx
    0x2753242: push   rax
    0x2753243: mov    rbx,rsi
    0x2753246: mov    ebp,edi
    0x2753248: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x275324d: add    rbx,0x48
    0x2753251: mov    rdi,rax
    0x2753254: mov    rsi,rbx
    0x2753257: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x275325c: mov    edi,ebp
    0x275325e: mov    esi,eax
    0x2753260: add    rsp,0x8
    0x2753264: pop    rbx
    0x2753265: pop    rbp
    0x2753266: jmp    1f2d0b0 <GameCore::Cache::Game::Fallout::EventStream::Manager::PublishReactorUpdate(unsigned int, int)@plt>
    */
    throw "TODO: reconstruct 0x2753240";
}
// XP2 pending 0x2753220
void GameCore::Cache::Game::Fallout::EventStream::Manager::OnFalloutCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2753220: cmp    DWORD PTR [rdi+0x8],0xdfd0a9eb
    0x2753227: jne    2753231
    0x2753229: mov    edi,DWORD PTR [rdi+0xc]
    0x275322c: jmp    1f5f530 <GameCore::Cache::Game::Fallout::EventStream::Manager::ProcessFallout(unsigned int)@plt>
    0x2753231: ret
    */
    throw "TODO: reconstruct 0x2753220";
}
// XP2 pending 0x2753270
void GameCore::Cache::Game::Fallout::EventStream::Manager::OnReactorCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2753270: cmp    DWORD PTR [rdi+0x8],0xf39b08f7
    0x2753277: jne    2753281
    0x2753279: mov    edi,DWORD PTR [rdi+0xc]
    0x275327c: jmp    1e52040 <GameCore::Cache::Game::Fallout::EventStream::Manager::ProcessReactor(unsigned int)@plt>
    0x2753281: ret
    */
    throw "TODO: reconstruct 0x2753270";
}
#endif // XP2 scaffold
