
#if 0 // XP2 scaffold
// GameCore::Cache::UnitTrade::EventStream::Entry
// XP2 pending 0x280a600
GameCore::Cache::UnitTrade::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x280a600: add    rdi,0x8
    0x280a604: jmp    1fb3390 <GameCore::UnitTrade::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x280a600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::UnitTrade::EventStream::Manager
// XP2 pending 0x280a070
GameCore::Cache::UnitTrade::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x280a070: push   rbx
    0x280a071: mov    rbx,rdi
    0x280a074: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x280a079: mov    rax,QWORD PTR [rip+0x13076a0]        # 3b11720 <vtable for GameCore::Cache::UnitTrade::EventStream::Manager+0x58f20>
    0x280a080: add    rax,0x10
    0x280a084: mov    QWORD PTR [rbx],rax
    0x280a087: pop    rbx
    0x280a088: ret
    */
    throw "TODO: reconstruct 0x280a070";
}
// XP2 pending 0x2809e70
uint GameCore::Cache::UnitTrade::EventStream::Manager::Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects) {
    /* XP2 assembly
    0x2809e70: push   rbp
    0x2809e71: push   r15
    0x2809e73: push   r14
    0x2809e75: push   rbx
    0x2809e76: push   rax
    0x2809e77: mov    rbx,rdi
    0x2809e7a: lea    r14,[rip+0x13f9b17]        # 3c03998 <GameCore::Cache::UnitTrade::EventStream::ms_aEventInstances>
    0x2809e81: mov    rdi,r14
    0x2809e84: call   1e7af60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::Alloc()@plt>
    0x2809e89: mov    r15d,eax
    0x2809e8c: mov    rdi,r14
    0x2809e8f: mov    esi,r15d
    0x2809e92: call   1f84f40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::operator[](unsigned int)@plt>
    0x2809e97: mov    rbp,rax
    0x2809e9a: mov    rdi,rbx
    0x2809e9d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2809ea2: mov    DWORD PTR [rbp+0x0],eax
    0x2809ea5: mov    rdi,rbx
    0x2809ea8: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2809ead: mov    DWORD PTR [rbp+0x4],eax
    0x2809eb0: mov    rdi,rbx
    0x2809eb3: call   1f7ef30 <GameCore::Unit::Instance::GetTrade() const@plt>
    0x2809eb8: lea    rsi,[rbp+0x8]
    0x2809ebc: mov    rdi,rax
    0x2809ebf: call   1f48c70 <GameCore::Cache::Unit::Trade::Fill(GameCore::Unit::Trade const*, GameCore::UnitTrade::Reflection::Variants1*)@plt>
    0x2809ec4: mov    eax,r15d
    0x2809ec7: add    rsp,0x8
    0x2809ecb: pop    rbx
    0x2809ecc: pop    r14
    0x2809ece: pop    r15
    0x2809ed0: pop    rbp
    0x2809ed1: ret
    */
    throw "TODO: reconstruct 0x2809e70";
}
// XP2 pending 0x2809ee0
void GameCore::Cache::UnitTrade::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x2809ee0: push   r14
    0x2809ee2: push   rbx
    0x2809ee3: push   rax
    0x2809ee4: mov    ebx,edi
    0x2809ee6: lea    rdi,[rip+0x13f9aab]        # 3c03998 <GameCore::Cache::UnitTrade::EventStream::ms_aEventInstances>
    0x2809eed: mov    esi,ebx
    0x2809eef: call   1ece140 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::is_element_valid(unsigned int) const@plt>
    0x2809ef4: test   al,al
    0x2809ef6: je     2809f37
    0x2809ef8: lea    rdi,[rip+0x13f9a99]        # 3c03998 <GameCore::Cache::UnitTrade::EventStream::ms_aEventInstances>
    0x2809eff: mov    esi,ebx
    0x2809f01: call   1f84f40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::operator[](unsigned int)@plt>
    0x2809f06: mov    r14,rax
    0x2809f09: mov    edi,DWORD PTR [r14]
    0x2809f0c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2809f11: mov    rdi,rax
    0x2809f14: call   1ead6d0 <GameCore::Cache::Player::Instance::EditUnits()@plt>
    0x2809f19: mov    edx,0x1
    0x2809f1e: mov    rdi,rax
    0x2809f21: mov    rsi,r14
    0x2809f24: call   1e99930 <GameCore::Cache::Player::Units::Update(GameCore::Cache::UnitTrade::EventStream::Entry const&, bool)@plt>
    0x2809f29: mov    edi,ebx
    0x2809f2b: add    rsp,0x8
    0x2809f2f: pop    rbx
    0x2809f30: pop    r14
    0x2809f32: jmp    1f31cb0 <GameCore::Cache::UnitTrade::EventStream::Manager::Destroy(unsigned int)@plt>
    0x2809f37: add    rsp,0x8
    0x2809f3b: pop    rbx
    0x2809f3c: pop    r14
    0x2809f3e: ret
    */
    throw "TODO: reconstruct 0x2809ee0";
}
// XP2 pending 0x2809f40
void GameCore::Cache::UnitTrade::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x2809f40: mov    eax,edi
    0x2809f42: lea    rdi,[rip+0x13f9a4f]        # 3c03998 <GameCore::Cache::UnitTrade::EventStream::ms_aEventInstances>
    0x2809f49: mov    esi,eax
    0x2809f4b: jmp    1ef15c0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2809f40";
}
// XP2 pending 0x2809f50
void GameCore::Cache::UnitTrade::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x2809f50: lea    rdi,[rip+0x13f9a41]        # 3c03998 <GameCore::Cache::UnitTrade::EventStream::ms_aEventInstances>
    0x2809f57: jmp    1f0bca0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2809f50";
}
// XP2 pending 0x2809d00
void GameCore::Cache::UnitTrade::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x2809d00: push   rbx
    0x2809d01: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2809d06: lea    rdx,[rip+0x70c168]        # 2f15e75 <typeinfo name for GameCore::Cache::UnitRockBand::EventStream::Manager+0x35>
    0x2809d0d: mov    edi,0x8
    0x2809d12: mov    ecx,0x1e
    0x2809d17: mov    r8d,0x33
    0x2809d1d: xor    r9d,r9d
    0x2809d20: mov    esi,eax
    0x2809d22: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2809d27: mov    rbx,rax
    0x2809d2a: mov    rdi,rbx
    0x2809d2d: call   1f6d3f0 <GameCore::Cache::UnitTrade::EventStream::Manager::Manager()@plt>
    0x2809d32: mov    rdi,rbx
    0x2809d35: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x2809d3a: lea    rdi,[rip+0x5f0618]        # 2dfa359 <_fini+0x385>
    0x2809d41: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x2809d46: pop    rbx
    0x2809d47: jmp    1fa4c30 <GameCore::Cache::UnitTrade::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x2809d00";
}
// XP2 pending 0x2809da0
void GameCore::Cache::UnitTrade::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x2809da0: lea    rdi,[rip+0x13f9bf1]        # 3c03998 <GameCore::Cache::UnitTrade::EventStream::ms_aEventInstances>
    0x2809da7: jmp    1e90000 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x2809da0";
}
// XP2 pending 0x2809f60
void GameCore::Cache::UnitTrade::EventStream::Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x2809f60: push   rbp
    0x2809f61: push   r15
    0x2809f63: push   r14
    0x2809f65: push   rbx
    0x2809f66: push   rax
    0x2809f67: mov    r14d,edi
    0x2809f6a: mov    rdi,rsi
    0x2809f6d: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2809f72: xor    esi,esi
    0x2809f74: mov    rdi,rax
    0x2809f77: call   1ecc920 <GameCore::Cache::UnitTrade::EventStream::Manager::Add(GameCore::Unit::Instance const*, bool)@plt>
    0x2809f7c: mov    ebp,eax
    0x2809f7e: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2809f83: mov    rbx,rax
    0x2809f86: mov    rax,QWORD PTR [rbx]
    0x2809f89: mov    r15,QWORD PTR [rax+0xb8]
    0x2809f90: mov    rdi,rsp
    0x2809f93: mov    esi,0x6e4da9b
    0x2809f98: mov    edx,ebp
    0x2809f9a: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x2809f9f: mov    rdx,QWORD PTR [rsp]
    0x2809fa3: mov    rdi,rbx
    0x2809fa6: mov    esi,r14d
    0x2809fa9: call   r15
    0x2809fac: add    rsp,0x8
    0x2809fb0: pop    rbx
    0x2809fb1: pop    r14
    0x2809fb3: pop    r15
    0x2809fb5: pop    rbp
    0x2809fb6: ret
    */
    throw "TODO: reconstruct 0x2809f60";
}
// XP2 pending 0x2809dc0
const char * GameCore::Cache::UnitTrade::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x2809dc0: lea    rax,[rip+0x709c7e]        # 2f13a45 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x495>
    0x2809dc7: ret
    */
    throw "TODO: reconstruct 0x2809dc0";
}
// XP2 pending 0x2809dd0
void GameCore::Cache::UnitTrade::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2809dd0: push   rbp
    0x2809dd1: push   r14
    0x2809dd3: push   rbx
    0x2809dd4: sub    rsp,0x20
    0x2809dd8: mov    rbx,rsi
    0x2809ddb: lea    r14,[rsp+0x8]
    0x2809de0: mov    rdi,r14
    0x2809de3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2809de8: mov    rdi,rbx
    0x2809deb: mov    rsi,r14
    0x2809dee: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2809df3: mov    rdi,rbx
    0x2809df6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2809dfb: mov    DWORD PTR [rax],0x6e4da9b
    0x2809e01: lea    r14,[rip+0x13f9b90]        # 3c03998 <GameCore::Cache::UnitTrade::EventStream::ms_aEventInstances>
    0x2809e08: mov    rdi,r14
    0x2809e0b: call   1e7fba0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::size() const@plt>
    0x2809e10: mov    ebp,eax
    0x2809e12: mov    rdi,rbx
    0x2809e15: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2809e1a: mov    DWORD PTR [rax+0x4],ebp
    0x2809e1d: mov    rdi,r14
    0x2809e20: call   1e9b470 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::capacity() const@plt>
    0x2809e25: mov    ebp,eax
    0x2809e27: mov    rdi,rbx
    0x2809e2a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2809e2f: mov    DWORD PTR [rax+0x8],ebp
    0x2809e32: mov    rdi,r14
    0x2809e35: call   1f5cfb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::entry_size() const@plt>
    0x2809e3a: mov    ebp,eax
    0x2809e3c: mov    rdi,rbx
    0x2809e3f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2809e44: mov    DWORD PTR [rax+0x14],ebp
    0x2809e47: mov    rdi,r14
    0x2809e4a: call   1f03600 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::max_allocated() const@plt>
    0x2809e4f: mov    ebp,eax
    0x2809e51: mov    rdi,rbx
    0x2809e54: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2809e59: mov    DWORD PTR [rax+0xc],ebp
    0x2809e5c: add    rsp,0x20
    0x2809e60: pop    rbx
    0x2809e61: pop    r14
    0x2809e63: pop    rbp
    0x2809e64: ret
    */
    throw "TODO: reconstruct 0x2809dd0";
}
// XP2 pending 0x2809d50
void GameCore::Cache::UnitTrade::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x2809d50: push   r14
    0x2809d52: push   rbx
    0x2809d53: sub    rsp,0x38
    0x2809d57: mov    rsi,QWORD PTR [rip+0x12fc15a]        # 3b05eb8 <GameCore::Cache::UnitTrade::EventStream::Manager::OnUnitTradeChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x12fbef8>
    0x2809d5e: lea    r14,[rsp+0x20]
    0x2809d63: mov    rdi,r14
    0x2809d66: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2809d6b: mov    rsi,QWORD PTR [rip+0x131243e]        # 3b1c1b0 <GameCore::Cache::UnitTrade::EventStream::Manager::OnUnitTradeCacheUpdate(GameCore::Events::CacheEventData const&)+0x13121e0>
    0x2809d72: lea    rbx,[rsp+0x8]
    0x2809d77: mov    rdi,rbx
    0x2809d7a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2809d7f: mov    edi,0xf210a56c
    0x2809d84: mov    rsi,r14
    0x2809d87: mov    rdx,rbx
    0x2809d8a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2809d8f: add    rsp,0x38
    0x2809d93: pop    rbx
    0x2809d94: pop    r14
    0x2809d96: ret
    */
    throw "TODO: reconstruct 0x2809d50";
}
// XP2 pending 0x2809db0
void GameCore::Cache::UnitTrade::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x2809db0: ret
    */
    throw "TODO: reconstruct 0x2809db0";
}
// XP2 pending 0x2809fc0
void GameCore::Cache::UnitTrade::EventStream::Manager::OnUnitTradeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2809fc0: add    rsi,0x8
    0x2809fc4: jmp    1f4f300 <GameCore::Cache::UnitTrade::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x2809fc0";
}
// XP2 pending 0x2809fd0
void GameCore::Cache::UnitTrade::EventStream::Manager::OnUnitTradeCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2809fd0: cmp    DWORD PTR [rdi+0x8],0x6e4da9b
    0x2809fd7: jne    2809fe1
    0x2809fd9: mov    edi,DWORD PTR [rdi+0xc]
    0x2809fdc: jmp    1ed7ff0 <GameCore::Cache::UnitTrade::EventStream::Manager::Process(unsigned int)@plt>
    0x2809fe1: ret
    */
    throw "TODO: reconstruct 0x2809fd0";
}
#endif // XP2 scaffold
