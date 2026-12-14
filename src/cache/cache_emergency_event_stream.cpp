
#if 0 // XP2 scaffold
// GameCore::Cache::Emergency::EventStream::Manager
// XP2 pending 0x2729030
GameCore::Cache::Emergency::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x2729030: push   rbx
    0x2729031: mov    rbx,rdi
    0x2729034: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x2729039: mov    rax,QWORD PTR [rip+0x13ec858]        # 3b15898 <vtable for GameCore::Cache::Emergency::EventStream::Manager+0x60b98>
    0x2729040: add    rax,0x10
    0x2729044: mov    QWORD PTR [rbx],rax
    0x2729047: pop    rbx
    0x2729048: ret
    */
    throw "TODO: reconstruct 0x2729030";
}
// XP2 pending 0x2728cc0
uint GameCore::Cache::Emergency::EventStream::Manager::Add(const GameCore::Emergency::Instance * pkInstance, bool bChildObjects) {
    /* XP2 assembly
    0x2728cc0: push   rbx
    0x2728cc1: sub    rsp,0x20
    0x2728cc5: lea    rbx,[rsp+0x8]
    0x2728cca: mov    rsi,rsp
    0x2728ccd: mov    rdi,rbx
    0x2728cd0: call   1e862a0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Emergency::EventStream::InstanceEntry const&)@plt>
    0x2728cd5: lea    rdi,[rip+0x14d9164]        # 3c01e40 <GameCore::Cache::Emergency::EventStream::ms_aInstanceEventInstances>
    0x2728cdc: mov    rsi,rbx
    0x2728cdf: call   1f6a020 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>&&)@plt>
    0x2728ce4: add    rsp,0x20
    0x2728ce8: pop    rbx
    0x2728ce9: ret
    */
    throw "TODO: reconstruct 0x2728cc0";
}
// XP2 pending 0x2728cf0
uint GameCore::Cache::Emergency::EventStream::Manager::AddManager(bool bChildObjects) {
    /* XP2 assembly
    0x2728cf0: push   rbx
    0x2728cf1: sub    rsp,0x70
    0x2728cf5: mov    rdi,rsp
    0x2728cf8: call   1e1a7a0 <GameCore::Cache::Emergency::EventStream::ManagerEntry::ManagerEntry()@plt>
    0x2728cfd: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x2728d02: mov    rsi,rsp
    0x2728d05: mov    edx,0x1
    0x2728d0a: mov    rdi,rax
    0x2728d0d: call   1e243f0 <GameCore::Cache::Emergency::Manager::Fill(GameCore::Emergency::Manager const*, GameCore::Cache::Emergency::Manager::Values&, bool)@plt>
    0x2728d12: lea    rdi,[rsp+0x30]
    0x2728d17: mov    rsi,rsp
    0x2728d1a: call   1eb1bb0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Emergency::EventStream::ManagerEntry const&)@plt>
    0x2728d1f: lea    rdi,[rip+0x14d916a]        # 3c01e90 <GameCore::Cache::Emergency::EventStream::ms_aManagerEventInstances>
    0x2728d26: lea    rsi,[rsp+0x30]
    0x2728d2b: call   1e66d70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>&&)@plt>
    0x2728d30: mov    ebx,eax
    0x2728d32: lea    rdi,[rsp+0x30]
    0x2728d37: call   1f2d420 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x2728d3c: mov    rdi,rsp
    0x2728d3f: call   1f39380 <GameCore::Cache::Emergency::EventStream::ManagerEntry::~ManagerEntry()@plt>
    0x2728d44: mov    eax,ebx
    0x2728d46: add    rsp,0x70
    0x2728d4a: pop    rbx
    0x2728d4b: ret
    0x2728d4c: mov    rbx,rax
    0x2728d4f: lea    rdi,[rsp+0x30]
    0x2728d54: call   1f2d420 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x2728d59: jmp    2728d60
    0x2728d5b: jmp    2728d5d
    0x2728d5d: mov    rbx,rax
    0x2728d60: mov    rdi,rsp
    0x2728d63: call   1f39380 <GameCore::Cache::Emergency::EventStream::ManagerEntry::~ManagerEntry()@plt>
    0x2728d68: mov    rdi,rbx
    0x2728d6b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2728cf0";
}
// XP2 pending 0x2728d70
void GameCore::Cache::Emergency::EventStream::Manager::Process(GameCore::Cache::Emergency::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x2728d70: push   rbp
    0x2728d71: push   r14
    0x2728d73: push   rbx
    0x2728d74: mov    ebx,esi
    0x2728d76: mov    ebp,edi
    0x2728d78: cmp    ebp,0x14a2329c
    0x2728d7e: je     2728daa
    0x2728d80: cmp    ebp,0xe0b62ccb
    0x2728d86: jne    2728df7
    0x2728d88: lea    rdi,[rip+0x14d90b1]        # 3c01e40 <GameCore::Cache::Emergency::EventStream::ms_aInstanceEventInstances>
    0x2728d8f: mov    esi,ebx
    0x2728d91: call   1e03bf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::is_element_valid(unsigned int) const@plt>
    0x2728d96: test   al,al
    0x2728d98: je     2728df7
    0x2728d9a: lea    rdi,[rip+0x14d909f]        # 3c01e40 <GameCore::Cache::Emergency::EventStream::ms_aInstanceEventInstances>
    0x2728da1: mov    esi,ebx
    0x2728da3: call   1fb4ec0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::operator[](unsigned int)@plt>
    0x2728da8: jmp    2728dea
    0x2728daa: lea    rdi,[rip+0x14d90df]        # 3c01e90 <GameCore::Cache::Emergency::EventStream::ms_aManagerEventInstances>
    0x2728db1: mov    esi,ebx
    0x2728db3: call   1e88610 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::is_element_valid(unsigned int) const@plt>
    0x2728db8: test   al,al
    0x2728dba: je     2728df7
    0x2728dbc: lea    rdi,[rip+0x14d90cd]        # 3c01e90 <GameCore::Cache::Emergency::EventStream::ms_aManagerEventInstances>
    0x2728dc3: mov    esi,ebx
    0x2728dc5: call   1f1afa0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::operator[](unsigned int)@plt>
    0x2728dca: mov    r14,rax
    0x2728dcd: call   1ef1470 <GameCore::Cache::Game::EditInstance()@plt>
    0x2728dd2: mov    rdi,rax
    0x2728dd5: call   1f2ca70 <GameCore::Cache::Game::Instance::EditEmergencyManager()@plt>
    0x2728dda: mov    edx,0x1
    0x2728ddf: mov    rdi,rax
    0x2728de2: mov    rsi,r14
    0x2728de5: call   1e61a00 <GameCore::Cache::Emergency::Manager::Update(GameCore::Cache::Emergency::EventStream::ManagerEntry const&, bool)@plt>
    0x2728dea: mov    edi,ebp
    0x2728dec: mov    esi,ebx
    0x2728dee: pop    rbx
    0x2728def: pop    r14
    0x2728df1: pop    rbp
    0x2728df2: jmp    1eaa260 <GameCore::Cache::Emergency::EventStream::Manager::Destroy(GameCore::Cache::Emergency::EventStream::Type, unsigned int)@plt>
    0x2728df7: pop    rbx
    0x2728df8: pop    r14
    0x2728dfa: pop    rbp
    0x2728dfb: ret
    */
    throw "TODO: reconstruct 0x2728d70";
}
// XP2 pending 0x2728e00
void GameCore::Cache::Emergency::EventStream::Manager::Destroy(GameCore::Cache::Emergency::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x2728e00: cmp    edi,0x14a2329c
    0x2728e06: je     2728e1c
    0x2728e08: cmp    edi,0xe0b62ccb
    0x2728e0e: jne    2728e28
    0x2728e10: lea    rdi,[rip+0x14d9029]        # 3c01e40 <GameCore::Cache::Emergency::EventStream::ms_aInstanceEventInstances>
    0x2728e17: jmp    1e4eea0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>&, unsigned int)@plt>
    0x2728e1c: lea    rdi,[rip+0x14d906d]        # 3c01e90 <GameCore::Cache::Emergency::EventStream::ms_aManagerEventInstances>
    0x2728e23: jmp    1f0f1f0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>&, unsigned int)@plt>
    0x2728e28: ret
    */
    throw "TODO: reconstruct 0x2728e00";
}
// XP2 pending 0x2728e30
void GameCore::Cache::Emergency::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x2728e30: push   rax
    0x2728e31: lea    rdi,[rip+0x14d9008]        # 3c01e40 <GameCore::Cache::Emergency::EventStream::ms_aInstanceEventInstances>
    0x2728e38: call   1f32c50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::clear()@plt>
    0x2728e3d: lea    rdi,[rip+0x14d904c]        # 3c01e90 <GameCore::Cache::Emergency::EventStream::ms_aManagerEventInstances>
    0x2728e44: pop    rax
    0x2728e45: jmp    1f6f430 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2728e30";
}
// XP2 pending 0x2728870
void GameCore::Cache::Emergency::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x2728870: push   rbx
    0x2728871: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2728876: lea    rdx,[rip+0x7df8b3]        # 2f08130 <typeinfo name for GameCore::Cache::District::EventStream::Manager+0x30>
    0x272887d: mov    edi,0x8
    0x2728882: mov    ecx,0x24
    0x2728887: mov    r8d,0x33
    0x272888d: xor    r9d,r9d
    0x2728890: mov    esi,eax
    0x2728892: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2728897: mov    rbx,rax
    0x272889a: mov    rdi,rbx
    0x272889d: call   1e47d10 <GameCore::Cache::Emergency::EventStream::Manager::Manager()@plt>
    0x27288a2: mov    rdi,rbx
    0x27288a5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27288aa: lea    rdi,[rip+0x7df8d5]        # 2f08186 <typeinfo name for GameCore::Cache::District::EventStream::Manager+0x86>
    0x27288b1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27288b6: lea    rdi,[rip+0x7df8dc]        # 2f08199 <typeinfo name for GameCore::Cache::District::EventStream::Manager+0x99>
    0x27288bd: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27288c2: pop    rbx
    0x27288c3: jmp    1fab860 <GameCore::Cache::Emergency::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x2728870";
}
// XP2 pending 0x2728b60
void GameCore::Cache::Emergency::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x2728b60: push   rax
    0x2728b61: lea    rdi,[rip+0x14d92d8]        # 3c01e40 <GameCore::Cache::Emergency::EventStream::ms_aInstanceEventInstances>
    0x2728b68: call   1e90a30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::destroy()@plt>
    0x2728b6d: lea    rdi,[rip+0x14d931c]        # 3c01e90 <GameCore::Cache::Emergency::EventStream::ms_aManagerEventInstances>
    0x2728b74: pop    rax
    0x2728b75: jmp    1e60960 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x2728b60";
}
// XP2 pending 0x2728b90
const char * GameCore::Cache::Emergency::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x2728b90: lea    rax,[rip+0x77c54a]        # 2ea50e1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf9b1>
    0x2728b97: ret
    */
    throw "TODO: reconstruct 0x2728b90";
}
// XP2 pending 0x2728ba0
void GameCore::Cache::Emergency::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2728ba0: push   rbp
    0x2728ba1: push   r14
    0x2728ba3: push   rbx
    0x2728ba4: sub    rsp,0x20
    0x2728ba8: mov    rbx,rsi
    0x2728bab: lea    r14,[rsp+0x8]
    0x2728bb0: mov    rdi,r14
    0x2728bb3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2728bb8: mov    rdi,rbx
    0x2728bbb: mov    rsi,r14
    0x2728bbe: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2728bc3: mov    rdi,rbx
    0x2728bc6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2728bcb: mov    DWORD PTR [rax],0xe0b62ccb
    0x2728bd1: lea    r14,[rip+0x14d9268]        # 3c01e40 <GameCore::Cache::Emergency::EventStream::ms_aInstanceEventInstances>
    0x2728bd8: mov    rdi,r14
    0x2728bdb: call   1efea80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::size() const@plt>
    0x2728be0: mov    ebp,eax
    0x2728be2: mov    rdi,rbx
    0x2728be5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2728bea: mov    DWORD PTR [rax+0x4],ebp
    0x2728bed: mov    rdi,r14
    0x2728bf0: call   1e44980 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::capacity() const@plt>
    0x2728bf5: mov    ebp,eax
    0x2728bf7: mov    rdi,rbx
    0x2728bfa: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2728bff: mov    DWORD PTR [rax+0x8],ebp
    0x2728c02: mov    rdi,r14
    0x2728c05: call   1ec5fc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::entry_size() const@plt>
    0x2728c0a: mov    ebp,eax
    0x2728c0c: mov    rdi,rbx
    0x2728c0f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2728c14: mov    DWORD PTR [rax+0x14],ebp
    0x2728c17: mov    rdi,r14
    0x2728c1a: call   1ee7c70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::max_allocated() const@plt>
    0x2728c1f: mov    ebp,eax
    0x2728c21: mov    rdi,rbx
    0x2728c24: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2728c29: mov    DWORD PTR [rax+0xc],ebp
    0x2728c2c: lea    rbp,[rsp+0x8]
    0x2728c31: mov    rdi,rbp
    0x2728c34: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2728c39: mov    rdi,rbx
    0x2728c3c: mov    rsi,rbp
    0x2728c3f: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2728c44: mov    rdi,rbx
    0x2728c47: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2728c4c: mov    DWORD PTR [rax],0x14a2329c
    0x2728c52: lea    r14,[rip+0x14d9237]        # 3c01e90 <GameCore::Cache::Emergency::EventStream::ms_aManagerEventInstances>
    0x2728c59: mov    rdi,r14
    0x2728c5c: call   1e85470 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::size() const@plt>
    0x2728c61: mov    ebp,eax
    0x2728c63: mov    rdi,rbx
    0x2728c66: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2728c6b: mov    DWORD PTR [rax+0x4],ebp
    0x2728c6e: mov    rdi,r14
    0x2728c71: call   1f61df0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::capacity() const@plt>
    0x2728c76: mov    ebp,eax
    0x2728c78: mov    rdi,rbx
    0x2728c7b: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2728c80: mov    DWORD PTR [rax+0x8],ebp
    0x2728c83: mov    rdi,r14
    0x2728c86: call   1f3fdb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::entry_size() const@plt>
    0x2728c8b: mov    ebp,eax
    0x2728c8d: mov    rdi,rbx
    0x2728c90: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2728c95: mov    DWORD PTR [rax+0x14],ebp
    0x2728c98: mov    rdi,r14
    0x2728c9b: call   1f7fa40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::max_allocated() const@plt>
    0x2728ca0: mov    ebp,eax
    0x2728ca2: mov    rdi,rbx
    0x2728ca5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2728caa: mov    DWORD PTR [rax+0xc],ebp
    0x2728cad: add    rsp,0x20
    0x2728cb1: pop    rbx
    0x2728cb2: pop    r14
    0x2728cb4: pop    rbp
    0x2728cb5: ret
    */
    throw "TODO: reconstruct 0x2728ba0";
}
// XP2 pending 0x2728ec0
void GameCore::Cache::Emergency::EventStream::Manager::PublishInstanceCacheUpdate(uint hEvent, uint uiInstanceID) {
    /* XP2 assembly
    0x2728ec0: ret
    */
    throw "TODO: reconstruct 0x2728ec0";
}
// XP2 pending 0x2728ed0
void GameCore::Cache::Emergency::EventStream::Manager::PublishManagerCacheUpdate(uint hEvent) {
    /* XP2 assembly
    0x2728ed0: push   rbp
    0x2728ed1: push   r15
    0x2728ed3: push   r14
    0x2728ed5: push   rbx
    0x2728ed6: push   rax
    0x2728ed7: mov    r14d,edi
    0x2728eda: xor    edi,edi
    0x2728edc: call   1eaffe0 <GameCore::Cache::Emergency::EventStream::Manager::AddManager(bool)@plt>
    0x2728ee1: mov    ebp,eax
    0x2728ee3: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2728ee8: mov    rbx,rax
    0x2728eeb: mov    rax,QWORD PTR [rbx]
    0x2728eee: mov    r15,QWORD PTR [rax+0xb8]
    0x2728ef5: mov    rdi,rsp
    0x2728ef8: mov    esi,0x14a2329c
    0x2728efd: mov    edx,ebp
    0x2728eff: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x2728f04: mov    rdx,QWORD PTR [rsp]
    0x2728f08: mov    rdi,rbx
    0x2728f0b: mov    esi,r14d
    0x2728f0e: call   r15
    0x2728f11: add    rsp,0x8
    0x2728f15: pop    rbx
    0x2728f16: pop    r14
    0x2728f18: pop    r15
    0x2728f1a: pop    rbp
    0x2728f1b: ret
    */
    throw "TODO: reconstruct 0x2728ed0";
}
// XP2 pending 0x27288d0
void GameCore::Cache::Emergency::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27288d0: push   r15
    0x27288d2: push   r14
    0x27288d4: push   r13
    0x27288d6: push   r12
    0x27288d8: push   rbx
    0x27288d9: sub    rsp,0x210
    0x27288e0: mov    r14,QWORD PTR [rip+0x13f0129]        # 3b18a10 <GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyAvailable(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13efbc0>
    0x27288e7: lea    r12,[rsp+0x1f8]
    0x27288ef: mov    rdi,r12
    0x27288f2: mov    rsi,r14
    0x27288f5: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27288fa: mov    r15,QWORD PTR [rip+0x13e397f]        # 3b0c280 <GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate(GameCore::Events::CacheEventData const&)+0x13e3420>
    0x2728901: lea    rbx,[rsp+0x1e0]
    0x2728909: mov    rdi,rbx
    0x272890c: mov    rsi,r15
    0x272890f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2728914: mov    edi,0x219c09b6
    0x2728919: mov    rsi,r12
    0x272891c: mov    rdx,rbx
    0x272891f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2728924: mov    rsi,QWORD PTR [rip+0x13ef39d]        # 3b17cc8 <GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyAvailableParticipant(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13eee58>
    0x272892b: lea    r12,[rsp+0x1c8]
    0x2728933: mov    rdi,r12
    0x2728936: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x272893b: lea    rbx,[rsp+0x1b0]
    0x2728943: mov    rdi,rbx
    0x2728946: mov    rsi,r15
    0x2728949: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x272894e: mov    edi,0xd177b16e
    0x2728953: mov    rsi,r12
    0x2728956: mov    rdx,rbx
    0x2728959: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x272895e: mov    rsi,QWORD PTR [rip+0x13f7c7b]        # 3b205e0 <GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyStarted(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f7760>
    0x2728965: lea    r12,[rsp+0x198]
    0x272896d: mov    rdi,r12
    0x2728970: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2728975: lea    rbx,[rsp+0x180]
    0x272897d: mov    rdi,rbx
    0x2728980: mov    rsi,r15
    0x2728983: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2728988: mov    edi,0x5a1081ff
    0x272898d: mov    rsi,r12
    0x2728990: mov    rdx,rbx
    0x2728993: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2728998: mov    r12,QWORD PTR [rip+0x13e5a79]        # 3b0e418 <GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyComplete(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13e5588>
    0x272899f: lea    r13,[rsp+0x168]
    0x27289a7: mov    rdi,r13
    0x27289aa: mov    rsi,r12
    0x27289ad: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27289b2: lea    rbx,[rsp+0x150]
    0x27289ba: mov    rdi,rbx
    0x27289bd: mov    rsi,r15
    0x27289c0: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27289c5: mov    edi,0xe0e14d36
    0x27289ca: mov    rsi,r13
    0x27289cd: mov    rdx,rbx
    0x27289d0: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27289d5: lea    r13,[rsp+0x138]
    0x27289dd: mov    rdi,r13
    0x27289e0: mov    rsi,r12
    0x27289e3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27289e8: lea    rbx,[rsp+0x120]
    0x27289f0: mov    rdi,rbx
    0x27289f3: mov    rsi,r15
    0x27289f6: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27289fb: mov    edi,0x697de853
    0x2728a00: mov    rsi,r13
    0x2728a03: mov    rdx,rbx
    0x2728a06: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2728a0b: mov    rsi,QWORD PTR [rip+0x13f4116]        # 3b1cb28 <GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyRejected(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f3c88>
    0x2728a12: lea    r12,[rsp+0x108]
    0x2728a1a: mov    rdi,r12
    0x2728a1d: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2728a22: lea    rbx,[rsp+0xf0]
    0x2728a2a: mov    rdi,rbx
    0x2728a2d: mov    rsi,r15
    0x2728a30: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2728a35: mov    edi,0x20dcc110
    0x2728a3a: mov    rsi,r12
    0x2728a3d: mov    rdx,rbx
    0x2728a40: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2728a45: mov    rsi,QWORD PTR [rip+0x13e33c4]        # 3b0be10 <GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyPlayerScoreChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13e2f60>
    0x2728a4c: lea    r12,[rsp+0xd8]
    0x2728a54: mov    rdi,r12
    0x2728a57: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2728a5c: lea    rbx,[rsp+0xc0]
    0x2728a64: mov    rdi,rbx
    0x2728a67: mov    rsi,r15
    0x2728a6a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2728a6f: mov    edi,0x6a1f04b8
    0x2728a74: mov    rsi,r12
    0x2728a77: mov    rdx,rbx
    0x2728a7a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2728a7f: lea    r12,[rsp+0xa8]
    0x2728a87: mov    rdi,r12
    0x2728a8a: mov    rsi,r14
    0x2728a8d: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2728a92: lea    rbx,[rsp+0x90]
    0x2728a9a: mov    rdi,rbx
    0x2728a9d: mov    rsi,r15
    0x2728aa0: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2728aa5: mov    edi,0xdabc2341
    0x2728aaa: mov    rsi,r12
    0x2728aad: mov    rdx,rbx
    0x2728ab0: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2728ab5: lea    r12,[rsp+0x78]
    0x2728aba: mov    rdi,r12
    0x2728abd: mov    rsi,r14
    0x2728ac0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2728ac5: lea    rbx,[rsp+0x60]
    0x2728aca: mov    rdi,rbx
    0x2728acd: mov    rsi,r15
    0x2728ad0: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2728ad5: mov    edi,0x43b572fb
    0x2728ada: mov    rsi,r12
    0x2728add: mov    rdx,rbx
    0x2728ae0: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2728ae5: lea    r12,[rsp+0x48]
    0x2728aea: mov    rdi,r12
    0x2728aed: mov    rsi,r14
    0x2728af0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2728af5: lea    rbx,[rsp+0x30]
    0x2728afa: mov    rdi,rbx
    0x2728afd: mov    rsi,r15
    0x2728b00: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2728b05: mov    edi,0x34b2426d
    0x2728b0a: mov    rsi,r12
    0x2728b0d: mov    rdx,rbx
    0x2728b10: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2728b15: lea    r12,[rsp+0x18]
    0x2728b1a: mov    rdi,r12
    0x2728b1d: mov    rsi,r14
    0x2728b20: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2728b25: mov    rbx,rsp
    0x2728b28: mov    rdi,rbx
    0x2728b2b: mov    rsi,r15
    0x2728b2e: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2728b33: mov    edi,0x11c07b90
    0x2728b38: mov    rsi,r12
    0x2728b3b: mov    rdx,rbx
    0x2728b3e: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2728b43: add    rsp,0x210
    0x2728b4a: pop    rbx
    0x2728b4b: pop    r12
    0x2728b4d: pop    r13
    0x2728b4f: pop    r14
    0x2728b51: pop    r15
    0x2728b53: ret
    */
    throw "TODO: reconstruct 0x27288d0";
}
// XP2 pending 0x2728b80
void GameCore::Cache::Emergency::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x2728b80: ret
    */
    throw "TODO: reconstruct 0x2728b80";
}
// XP2 pending 0x2728e50
void GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyAvailable(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2728e50: jmp    1eaa350 <GameCore::Cache::Emergency::EventStream::Manager::PublishManagerCacheUpdate(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2728e50";
}
// XP2 pending 0x2728e70
void GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyAvailableParticipant(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2728e70: jmp    1eaa350 <GameCore::Cache::Emergency::EventStream::Manager::PublishManagerCacheUpdate(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2728e70";
}
// XP2 pending 0x2728e80
void GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyStarted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2728e80: jmp    1eaa350 <GameCore::Cache::Emergency::EventStream::Manager::PublishManagerCacheUpdate(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2728e80";
}
// XP2 pending 0x2728e90
void GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyComplete(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2728e90: jmp    1eaa350 <GameCore::Cache::Emergency::EventStream::Manager::PublishManagerCacheUpdate(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2728e90";
}
// XP2 pending 0x2728f20
void GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCompleteParticipants(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2728f20: jmp    1eaa350 <GameCore::Cache::Emergency::EventStream::Manager::PublishManagerCacheUpdate(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2728f20";
}
// XP2 pending 0x2728ea0
void GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyRejected(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2728ea0: jmp    1eaa350 <GameCore::Cache::Emergency::EventStream::Manager::PublishManagerCacheUpdate(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2728ea0";
}
// XP2 pending 0x2728eb0
void GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyPlayerScoreChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2728eb0: jmp    1eaa350 <GameCore::Cache::Emergency::EventStream::Manager::PublishManagerCacheUpdate(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2728eb0";
}
// XP2 pending 0x2728e60
void GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2728e60: mov    eax,DWORD PTR [rdi+0x8]
    0x2728e63: mov    esi,DWORD PTR [rdi+0xc]
    0x2728e66: mov    edi,eax
    0x2728e68: jmp    1f926d0 <GameCore::Cache::Emergency::EventStream::Manager::Process(GameCore::Cache::Emergency::EventStream::Type, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2728e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Emergency::EventStream::ManagerEntry
// XP2 pending 0x2729150
GameCore::Cache::Emergency::EventStream::ManagerEntry::ManagerEntry() {
    /* XP2 assembly
    0x2729150: jmp    1f9fea0 <GameCore::Cache::Emergency::Manager::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2729150";
}
// XP2 pending 0x27291d0
GameCore::Cache::Emergency::EventStream::ManagerEntry::~ManagerEntry() {
    /* XP2 assembly
    0x27291d0: jmp    1f17090 <GameCore::Cache::Emergency::Manager::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27291d0";
}
// XP2 pending 0x272a440
GameCore::Cache::Emergency::EventStream::ManagerEntry::ManagerEntry(GameCore::Cache::Emergency::EventStream::ManagerEntry &&) {
    /* XP2 assembly
    0x272a440: jmp    1e64e30 <GameCore::Cache::Emergency::Manager::Values::Values(GameCore::Cache::Emergency::Manager::Values&&)@plt>
    */
    throw "TODO: reconstruct 0x272a440";
}
// XP2 pending 0x272b1d0
GameCore::Cache::Emergency::EventStream::ManagerEntry::ManagerEntry(const GameCore::Cache::Emergency::EventStream::ManagerEntry &) {
    /* XP2 assembly
    0x272b1d0: jmp    1e0baa0 <GameCore::Cache::Emergency::Manager::Values::Values(GameCore::Cache::Emergency::Manager::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x272b1d0";
}
#endif // XP2 scaffold
