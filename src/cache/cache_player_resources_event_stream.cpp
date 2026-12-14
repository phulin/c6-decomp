
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerResources::EventStream::Entry
// XP2 pending 0x27e93c0
GameCore::Cache::PlayerResources::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27e93c0: add    rdi,0x8
    0x27e93c4: jmp    1e24a20 <GameCore::Cache::Player::Resources::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27e93c0";
}
// XP2 pending 0x27e9d80
GameCore::Cache::PlayerResources::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27e9d80: add    rdi,0x8
    0x27e9d84: jmp    1e4bf50 <GameCore::Cache::Player::Resources::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27e9d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerResources::EventStream::Manager
// XP2 pending 0x27e8e30
GameCore::Cache::PlayerResources::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27e8e30: push   rbx
    0x27e8e31: mov    rbx,rdi
    0x27e8e34: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27e8e39: mov    rax,QWORD PTR [rip+0x1333bc8]        # 3b1ca08 <vtable for GameCore::Cache::PlayerResources::EventStream::Manager+0x64788>
    0x27e8e40: add    rax,0x10
    0x27e8e44: mov    QWORD PTR [rbx],rax
    0x27e8e47: pop    rbx
    0x27e8e48: ret
    */
    throw "TODO: reconstruct 0x27e8e30";
}
// XP2 pending 0x27e8bd0
uint GameCore::Cache::PlayerResources::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27e8bd0: push   rbp
    0x27e8bd1: push   r15
    0x27e8bd3: push   r14
    0x27e8bd5: push   rbx
    0x27e8bd6: push   rax
    0x27e8bd7: mov    rbx,rdi
    0x27e8bda: lea    r14,[rip+0x141a93f]        # 3c03520 <GameCore::Cache::PlayerResources::EventStream::ms_aEventInstances>
    0x27e8be1: mov    rdi,r14
    0x27e8be4: call   1e31bf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::Alloc()@plt>
    0x27e8be9: mov    r15d,eax
    0x27e8bec: mov    rdi,r14
    0x27e8bef: mov    esi,r15d
    0x27e8bf2: call   1f98960 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::operator[](unsigned int)@plt>
    0x27e8bf7: mov    rbp,rax
    0x27e8bfa: mov    rdi,rbx
    0x27e8bfd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27e8c02: mov    DWORD PTR [rbp+0x0],eax
    0x27e8c05: mov    rdi,rbx
    0x27e8c08: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x27e8c0d: lea    rsi,[rbp+0x8]
    0x27e8c11: mov    edx,0x1
    0x27e8c16: mov    rdi,rax
    0x27e8c19: call   1e87460 <GameCore::Cache::Player::Resources::Fill(GameCore::Player::Resources const*, GameCore::Cache::Player::Resources::Values&, bool)@plt>
    0x27e8c1e: mov    eax,r15d
    0x27e8c21: add    rsp,0x8
    0x27e8c25: pop    rbx
    0x27e8c26: pop    r14
    0x27e8c28: pop    r15
    0x27e8c2a: pop    rbp
    0x27e8c2b: ret
    */
    throw "TODO: reconstruct 0x27e8bd0";
}
// XP2 pending 0x27e8c30
void GameCore::Cache::PlayerResources::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27e8c30: push   r14
    0x27e8c32: push   rbx
    0x27e8c33: push   rax
    0x27e8c34: mov    ebx,edi
    0x27e8c36: lea    rdi,[rip+0x141a8e3]        # 3c03520 <GameCore::Cache::PlayerResources::EventStream::ms_aEventInstances>
    0x27e8c3d: mov    esi,ebx
    0x27e8c3f: call   1e1ace0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::is_element_valid(unsigned int) const@plt>
    0x27e8c44: test   al,al
    0x27e8c46: je     27e8c87
    0x27e8c48: lea    rdi,[rip+0x141a8d1]        # 3c03520 <GameCore::Cache::PlayerResources::EventStream::ms_aEventInstances>
    0x27e8c4f: mov    esi,ebx
    0x27e8c51: call   1f98960 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::operator[](unsigned int)@plt>
    0x27e8c56: mov    r14,rax
    0x27e8c59: mov    edi,DWORD PTR [r14]
    0x27e8c5c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27e8c61: mov    rdi,rax
    0x27e8c64: call   1eba5a0 <GameCore::Cache::Player::Instance::EditResources()@plt>
    0x27e8c69: mov    edx,0x1
    0x27e8c6e: mov    rdi,rax
    0x27e8c71: mov    rsi,r14
    0x27e8c74: call   1faed90 <GameCore::Cache::Player::Resources::Update(GameCore::Cache::PlayerResources::EventStream::Entry const&, bool)@plt>
    0x27e8c79: mov    edi,ebx
    0x27e8c7b: add    rsp,0x8
    0x27e8c7f: pop    rbx
    0x27e8c80: pop    r14
    0x27e8c82: jmp    1f6fe30 <GameCore::Cache::PlayerResources::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27e8c87: add    rsp,0x8
    0x27e8c8b: pop    rbx
    0x27e8c8c: pop    r14
    0x27e8c8e: ret
    */
    throw "TODO: reconstruct 0x27e8c30";
}
// XP2 pending 0x27e8c90
void GameCore::Cache::PlayerResources::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27e8c90: mov    eax,edi
    0x27e8c92: lea    rdi,[rip+0x141a887]        # 3c03520 <GameCore::Cache::PlayerResources::EventStream::ms_aEventInstances>
    0x27e8c99: mov    esi,eax
    0x27e8c9b: jmp    1f0bbf0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27e8c90";
}
// XP2 pending 0x27e8ca0
void GameCore::Cache::PlayerResources::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27e8ca0: lea    rdi,[rip+0x141a879]        # 3c03520 <GameCore::Cache::PlayerResources::EventStream::ms_aEventInstances>
    0x27e8ca7: jmp    1f89f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27e8ca0";
}
// XP2 pending 0x27e8970
void GameCore::Cache::PlayerResources::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27e8970: push   rbx
    0x27e8971: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27e8976: lea    rdx,[rip+0x72cb2a]        # 2f154a7 <typeinfo name for GameCore::Cache::PlayerReligion::EventStream::Manager+0x37>
    0x27e897d: mov    edi,0x8
    0x27e8982: mov    ecx,0x1f
    0x27e8987: mov    r8d,0x33
    0x27e898d: xor    r9d,r9d
    0x27e8990: mov    esi,eax
    0x27e8992: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27e8997: mov    rbx,rax
    0x27e899a: mov    rdi,rbx
    0x27e899d: call   1e0c940 <GameCore::Cache::PlayerResources::EventStream::Manager::Manager()@plt>
    0x27e89a2: mov    rdi,rbx
    0x27e89a5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27e89aa: lea    rdi,[rip+0x72cb53]        # 2f15504 <typeinfo name for GameCore::Cache::PlayerReligion::EventStream::Manager+0x94>
    0x27e89b1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27e89b6: pop    rbx
    0x27e89b7: jmp    1f8fa40 <GameCore::Cache::PlayerResources::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27e8970";
}
// XP2 pending 0x27e8b00
void GameCore::Cache::PlayerResources::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27e8b00: lea    rdi,[rip+0x141aa19]        # 3c03520 <GameCore::Cache::PlayerResources::EventStream::ms_aEventInstances>
    0x27e8b07: jmp    1f5d800 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27e8b00";
}
// XP2 pending 0x27e8d50
void GameCore::Cache::PlayerResources::EventStream::Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27e8d50: push   rbp
    0x27e8d51: push   r15
    0x27e8d53: push   r14
    0x27e8d55: push   rbx
    0x27e8d56: push   rax
    0x27e8d57: mov    r14d,edi
    0x27e8d5a: mov    edi,esi
    0x27e8d5c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e8d61: xor    esi,esi
    0x27e8d63: mov    rdi,rax
    0x27e8d66: call   1fa71f0 <GameCore::Cache::PlayerResources::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27e8d6b: mov    ebp,eax
    0x27e8d6d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27e8d72: mov    rbx,rax
    0x27e8d75: mov    rax,QWORD PTR [rbx]
    0x27e8d78: mov    r15,QWORD PTR [rax+0xb8]
    0x27e8d7f: mov    rdi,rsp
    0x27e8d82: mov    esi,0x8b1a1d66
    0x27e8d87: mov    edx,ebp
    0x27e8d89: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27e8d8e: mov    rdx,QWORD PTR [rsp]
    0x27e8d92: mov    rdi,rbx
    0x27e8d95: mov    esi,r14d
    0x27e8d98: call   r15
    0x27e8d9b: add    rsp,0x8
    0x27e8d9f: pop    rbx
    0x27e8da0: pop    r14
    0x27e8da2: pop    r15
    0x27e8da4: pop    rbp
    0x27e8da5: ret
    */
    throw "TODO: reconstruct 0x27e8d50";
}
// XP2 pending 0x27e8b20
const char * GameCore::Cache::PlayerResources::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27e8b20: lea    rax,[rip+0x7276f3]        # 2f1021a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x25a>
    0x27e8b27: ret
    */
    throw "TODO: reconstruct 0x27e8b20";
}
// XP2 pending 0x27e8b30
void GameCore::Cache::PlayerResources::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27e8b30: push   rbp
    0x27e8b31: push   r14
    0x27e8b33: push   rbx
    0x27e8b34: sub    rsp,0x20
    0x27e8b38: mov    rbx,rsi
    0x27e8b3b: lea    r14,[rsp+0x8]
    0x27e8b40: mov    rdi,r14
    0x27e8b43: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27e8b48: mov    rdi,rbx
    0x27e8b4b: mov    rsi,r14
    0x27e8b4e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27e8b53: mov    rdi,rbx
    0x27e8b56: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e8b5b: mov    DWORD PTR [rax],0x8b1a1d66
    0x27e8b61: lea    r14,[rip+0x141a9b8]        # 3c03520 <GameCore::Cache::PlayerResources::EventStream::ms_aEventInstances>
    0x27e8b68: mov    rdi,r14
    0x27e8b6b: call   1e892f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::size() const@plt>
    0x27e8b70: mov    ebp,eax
    0x27e8b72: mov    rdi,rbx
    0x27e8b75: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e8b7a: mov    DWORD PTR [rax+0x4],ebp
    0x27e8b7d: mov    rdi,r14
    0x27e8b80: call   1fb3150 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::capacity() const@plt>
    0x27e8b85: mov    ebp,eax
    0x27e8b87: mov    rdi,rbx
    0x27e8b8a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e8b8f: mov    DWORD PTR [rax+0x8],ebp
    0x27e8b92: mov    rdi,r14
    0x27e8b95: call   1fa3900 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::entry_size() const@plt>
    0x27e8b9a: mov    ebp,eax
    0x27e8b9c: mov    rdi,rbx
    0x27e8b9f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e8ba4: mov    DWORD PTR [rax+0x14],ebp
    0x27e8ba7: mov    rdi,r14
    0x27e8baa: call   1e0e280 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::max_allocated() const@plt>
    0x27e8baf: mov    ebp,eax
    0x27e8bb1: mov    rdi,rbx
    0x27e8bb4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e8bb9: mov    DWORD PTR [rax+0xc],ebp
    0x27e8bbc: add    rsp,0x20
    0x27e8bc0: pop    rbx
    0x27e8bc1: pop    r14
    0x27e8bc3: pop    rbp
    0x27e8bc4: ret
    */
    throw "TODO: reconstruct 0x27e8b30";
}
// XP2 pending 0x27e8cb0
void GameCore::Cache::PlayerResources::EventStream::Manager::OnPlayerResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27e8cb0: mov    esi,DWORD PTR [rsi+0x50]
    0x27e8cb3: jmp    1ec8c10 <GameCore::Cache::PlayerResources::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27e8cb0";
}
// XP2 pending 0x27e8ce0
void GameCore::Cache::PlayerResources::EventStream::Manager::OnCityProductionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27e8ce0: push   rbx
    0x27e8ce1: mov    ebx,edi
    0x27e8ce3: lea    rdi,[rsi+0x18]
    0x27e8ce7: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27e8cec: mov    edi,ebx
    0x27e8cee: mov    esi,eax
    0x27e8cf0: pop    rbx
    0x27e8cf1: jmp    1ec8c10 <GameCore::Cache::PlayerResources::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27e8ce0";
}
// XP2 pending 0x27e8d00
void GameCore::Cache::PlayerResources::EventStream::Manager::OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27e8d00: push   rbp
    0x27e8d01: push   rbx
    0x27e8d02: push   rax
    0x27e8d03: mov    ebx,edi
    0x27e8d05: add    rsi,0x8
    0x27e8d09: mov    rbp,rsp
    0x27e8d0c: mov    rdi,rbp
    0x27e8d0f: call   1f2d3a0 <GameCore::Player::UnitID::UnitID(GameCore::Player::UnitID const&)@plt>
    0x27e8d14: mov    rdi,rbp
    0x27e8d17: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27e8d1c: mov    ebp,eax
    0x27e8d1e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e8d23: mov    rdi,rax
    0x27e8d26: mov    esi,ebp
    0x27e8d28: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e8d2d: cmp    ebp,0xffffffff
    0x27e8d30: je     27e8d3f
    0x27e8d32: test   al,al
    0x27e8d34: je     27e8d3f
    0x27e8d36: mov    edi,ebx
    0x27e8d38: mov    esi,ebp
    0x27e8d3a: call   1ec8c10 <GameCore::Cache::PlayerResources::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27e8d3f: add    rsp,0x8
    0x27e8d43: pop    rbx
    0x27e8d44: pop    rbp
    0x27e8d45: ret
    */
    throw "TODO: reconstruct 0x27e8d00";
}
// XP2 pending 0x27e8cc0
void GameCore::Cache::PlayerResources::EventStream::Manager::OnPlayerResourceCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27e8cc0: cmp    DWORD PTR [rdi+0x8],0x8b1a1d66
    0x27e8cc7: jne    27e8cd1
    0x27e8cc9: mov    edi,DWORD PTR [rdi+0xc]
    0x27e8ccc: jmp    1f52990 <GameCore::Cache::PlayerResources::EventStream::Manager::Process(unsigned int)@plt>
    0x27e8cd1: ret
    */
    throw "TODO: reconstruct 0x27e8cc0";
}
// XP2 pending 0x27e89c0
void GameCore::Cache::PlayerResources::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27e89c0: push   r15
    0x27e89c2: push   r14
    0x27e89c4: push   r12
    0x27e89c6: push   rbx
    0x27e89c7: sub    rsp,0xf8
    0x27e89ce: mov    r14,QWORD PTR [rip+0x132a363]        # 3b12d38 <GameCore::Cache::PlayerResources::EventStream::Manager::OnPlayerResourceChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x132a088>
    0x27e89d5: lea    r12,[rsp+0xe0]
    0x27e89dd: mov    rdi,r12
    0x27e89e0: mov    rsi,r14
    0x27e89e3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e89e8: mov    r15,QWORD PTR [rip+0x1336799]        # 3b1f188 <GameCore::Cache::PlayerResources::EventStream::Manager::OnPlayerResourceCacheUpdate(GameCore::Events::CacheEventData const&)+0x13364c8>
    0x27e89ef: lea    rbx,[rsp+0xc8]
    0x27e89f7: mov    rdi,rbx
    0x27e89fa: mov    rsi,r15
    0x27e89fd: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e8a02: mov    edi,0x1153df52
    0x27e8a07: mov    rsi,r12
    0x27e8a0a: mov    rdx,rbx
    0x27e8a0d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e8a12: lea    r12,[rsp+0xb0]
    0x27e8a1a: mov    rdi,r12
    0x27e8a1d: mov    rsi,r14
    0x27e8a20: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e8a25: lea    rbx,[rsp+0x98]
    0x27e8a2d: mov    rdi,rbx
    0x27e8a30: mov    rsi,r15
    0x27e8a33: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e8a38: mov    edi,0x3f5e7f8d
    0x27e8a3d: mov    rsi,r12
    0x27e8a40: mov    rdx,rbx
    0x27e8a43: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e8a48: mov    rsi,QWORD PTR [rip+0x1335dc1]        # 3b1e810 <GameCore::Cache::PlayerResources::EventStream::Manager::OnCityProductionChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1335b30>
    0x27e8a4f: lea    r12,[rsp+0x80]
    0x27e8a57: mov    rdi,r12
    0x27e8a5a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e8a5f: lea    rbx,[rsp+0x68]
    0x27e8a64: mov    rdi,rbx
    0x27e8a67: mov    rsi,r15
    0x27e8a6a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e8a6f: mov    edi,0x2842ce14
    0x27e8a74: mov    rsi,r12
    0x27e8a77: mov    rdx,rbx
    0x27e8a7a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e8a7f: mov    rsi,QWORD PTR [rip+0x1327daa]        # 3b10830 <GameCore::Cache::PlayerResources::EventStream::Manager::OnGreatPersonActivated(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1327b30>
    0x27e8a86: lea    r12,[rsp+0x50]
    0x27e8a8b: mov    rdi,r12
    0x27e8a8e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e8a93: lea    rbx,[rsp+0x38]
    0x27e8a98: mov    rdi,rbx
    0x27e8a9b: mov    rsi,r15
    0x27e8a9e: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e8aa3: mov    edi,0x379681d
    0x27e8aa8: mov    rsi,r12
    0x27e8aab: mov    rdx,rbx
    0x27e8aae: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e8ab3: lea    r12,[rsp+0x20]
    0x27e8ab8: mov    rdi,r12
    0x27e8abb: mov    rsi,r14
    0x27e8abe: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e8ac3: lea    rbx,[rsp+0x8]
    0x27e8ac8: mov    rdi,rbx
    0x27e8acb: mov    rsi,r15
    0x27e8ace: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e8ad3: mov    edi,0x2c333ac8
    0x27e8ad8: mov    rsi,r12
    0x27e8adb: mov    rdx,rbx
    0x27e8ade: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e8ae3: add    rsp,0xf8
    0x27e8aea: pop    rbx
    0x27e8aeb: pop    r12
    0x27e8aed: pop    r14
    0x27e8aef: pop    r15
    0x27e8af1: ret
    */
    throw "TODO: reconstruct 0x27e89c0";
}
// XP2 pending 0x27e8b10
void GameCore::Cache::PlayerResources::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27e8b10: ret
    */
    throw "TODO: reconstruct 0x27e8b10";
}
#endif // XP2 scaffold
