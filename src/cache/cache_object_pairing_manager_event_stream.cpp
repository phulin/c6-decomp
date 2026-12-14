
#if 0 // XP2 scaffold
// GameCore::Cache::ObjectPairing::EventStream::Entry
// XP2 pending 0x27c5050
GameCore::Cache::ObjectPairing::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27c5050: push   rbx
    0x27c5051: mov    rbx,rdi
    0x27c5054: lea    rdi,[rbx+0x8]
    0x27c5058: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x27c505d: add    rbx,0x10
    0x27c5061: mov    rdi,rbx
    0x27c5064: pop    rbx
    0x27c5065: jmp    1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    */
    throw "TODO: reconstruct 0x27c5050";
}
// XP2 pending 0x27c55e0
GameCore::Cache::ObjectPairing::EventStream::Entry::Entry(GameCore::Cache::ObjectPairing::EventStream::Entry &&) {
    /* XP2 assembly
    0x27c55e0: push   r14
    0x27c55e2: push   rbx
    0x27c55e3: push   rax
    0x27c55e4: mov    r14,rsi
    0x27c55e7: mov    rbx,rdi
    0x27c55ea: mov    eax,DWORD PTR [r14]
    0x27c55ed: mov    DWORD PTR [rbx],eax
    0x27c55ef: lea    rdi,[rbx+0x8]
    0x27c55f3: lea    rsi,[r14+0x8]
    0x27c55f7: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27c55fc: add    rbx,0x10
    0x27c5600: add    r14,0x10
    0x27c5604: mov    rdi,rbx
    0x27c5607: mov    rsi,r14
    0x27c560a: add    rsp,0x8
    0x27c560e: pop    rbx
    0x27c560f: pop    r14
    0x27c5611: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x27c55e0";
}
// XP2 pending 0x27c5be0
GameCore::Cache::ObjectPairing::EventStream::Entry::Entry(const GameCore::Cache::ObjectPairing::EventStream::Entry &) {
    /* XP2 assembly
    0x27c5be0: push   r14
    0x27c5be2: push   rbx
    0x27c5be3: push   rax
    0x27c5be4: mov    r14,rsi
    0x27c5be7: mov    rbx,rdi
    0x27c5bea: mov    eax,DWORD PTR [r14]
    0x27c5bed: mov    DWORD PTR [rbx],eax
    0x27c5bef: lea    rdi,[rbx+0x8]
    0x27c5bf3: lea    rsi,[r14+0x8]
    0x27c5bf7: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27c5bfc: add    rbx,0x10
    0x27c5c00: add    r14,0x10
    0x27c5c04: mov    rdi,rbx
    0x27c5c07: mov    rsi,r14
    0x27c5c0a: add    rsp,0x8
    0x27c5c0e: pop    rbx
    0x27c5c0f: pop    r14
    0x27c5c11: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x27c5be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::ObjectPairing::EventStream::Manager
// XP2 pending 0x27c4fe0
GameCore::Cache::ObjectPairing::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27c4fe0: push   rbx
    0x27c4fe1: mov    rbx,rdi
    0x27c4fe4: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27c4fe9: mov    rax,QWORD PTR [rip+0x1348918]        # 3b0d908 <vtable for GameCore::Cache::ObjectPairing::EventStream::Manager+0x55aa8>
    0x27c4ff0: add    rax,0x10
    0x27c4ff4: mov    QWORD PTR [rbx],rax
    0x27c4ff7: pop    rbx
    0x27c4ff8: ret
    */
    throw "TODO: reconstruct 0x27c4fe0";
}
// XP2 pending 0x27c4d30
uint GameCore::Cache::ObjectPairing::EventStream::Manager::Add(uint eType, const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild) {
    /* XP2 assembly
    0x27c4d30: push   rbp
    0x27c4d31: push   r15
    0x27c4d33: push   r14
    0x27c4d35: push   rbx
    0x27c4d36: sub    rsp,0x48
    0x27c4d3a: mov    r14,rdx
    0x27c4d3d: mov    rbx,rsi
    0x27c4d40: mov    ebp,edi
    0x27c4d42: lea    r15,[rsp+0x8]
    0x27c4d47: mov    rdi,r15
    0x27c4d4a: call   1f3f1e0 <GameCore::Cache::ObjectPairing::EventStream::Entry::Entry()@plt>
    0x27c4d4f: mov    DWORD PTR [rsp+0x8],ebp
    0x27c4d53: lea    rdi,[rsp+0x10]
    0x27c4d58: mov    rsi,rbx
    0x27c4d5b: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x27c4d60: lea    rdi,[rsp+0x18]
    0x27c4d65: mov    rsi,r14
    0x27c4d68: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x27c4d6d: lea    rbx,[rsp+0x20]
    0x27c4d72: mov    rdi,rbx
    0x27c4d75: mov    rsi,r15
    0x27c4d78: call   1f31960 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::ObjectPairing::EventStream::Entry const&)@plt>
    0x27c4d7d: lea    rdi,[rip+0x143e2bc]        # 3c03040 <GameCore::Cache::ObjectPairing::EventStream::ms_aEventInstances>
    0x27c4d84: mov    rsi,rbx
    0x27c4d87: call   1e647e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>&&)@plt>
    0x27c4d8c: add    rsp,0x48
    0x27c4d90: pop    rbx
    0x27c4d91: pop    r14
    0x27c4d93: pop    r15
    0x27c4d95: pop    rbp
    0x27c4d96: ret
    */
    throw "TODO: reconstruct 0x27c4d30";
}
// XP2 pending 0x27c4da0
void GameCore::Cache::ObjectPairing::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27c4da0: push   r14
    0x27c4da2: push   rbx
    0x27c4da3: push   rax
    0x27c4da4: mov    ebx,edi
    0x27c4da6: lea    rdi,[rip+0x143e293]        # 3c03040 <GameCore::Cache::ObjectPairing::EventStream::ms_aEventInstances>
    0x27c4dad: mov    esi,ebx
    0x27c4daf: call   1e5bbd0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::is_element_valid(unsigned int) const@plt>
    0x27c4db4: test   al,al
    0x27c4db6: je     27c4df4
    0x27c4db8: lea    rdi,[rip+0x143e281]        # 3c03040 <GameCore::Cache::ObjectPairing::EventStream::ms_aEventInstances>
    0x27c4dbf: mov    esi,ebx
    0x27c4dc1: call   1e45c00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::operator[](unsigned int)@plt>
    0x27c4dc6: mov    r14,rax
    0x27c4dc9: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x27c4dce: mov    rdi,rax
    0x27c4dd1: call   1f59180 <GameCore::Cache::Game::Instance::EditObjectPairingManager()@plt>
    0x27c4dd6: mov    edx,0x1
    0x27c4ddb: mov    rdi,rax
    0x27c4dde: mov    rsi,r14
    0x27c4de1: call   1e05210 <GameCore::Cache::ObjectPairing::Manager::Update(GameCore::Cache::ObjectPairing::EventStream::Entry const&, bool)@plt>
    0x27c4de6: mov    edi,ebx
    0x27c4de8: add    rsp,0x8
    0x27c4dec: pop    rbx
    0x27c4ded: pop    r14
    0x27c4def: jmp    1ed5c90 <GameCore::Cache::ObjectPairing::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27c4df4: add    rsp,0x8
    0x27c4df8: pop    rbx
    0x27c4df9: pop    r14
    0x27c4dfb: ret
    */
    throw "TODO: reconstruct 0x27c4da0";
}
// XP2 pending 0x27c4e00
void GameCore::Cache::ObjectPairing::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27c4e00: mov    eax,edi
    0x27c4e02: lea    rdi,[rip+0x143e237]        # 3c03040 <GameCore::Cache::ObjectPairing::EventStream::ms_aEventInstances>
    0x27c4e09: mov    esi,eax
    0x27c4e0b: jmp    1e0f0b0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27c4e00";
}
// XP2 pending 0x27c4e10
void GameCore::Cache::ObjectPairing::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27c4e10: lea    rdi,[rip+0x143e229]        # 3c03040 <GameCore::Cache::ObjectPairing::EventStream::ms_aEventInstances>
    0x27c4e17: jmp    1f18080 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27c4e10";
}
// XP2 pending 0x27c4bc0
void GameCore::Cache::ObjectPairing::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27c4bc0: push   rbx
    0x27c4bc1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27c4bc6: lea    rdx,[rip+0x750082]        # 2f14c4f <typeinfo name for GameCore::Cache::Map::Instance+0x1f>
    0x27c4bcd: mov    edi,0x8
    0x27c4bd2: mov    ecx,0x1c
    0x27c4bd7: mov    r8d,0x33
    0x27c4bdd: xor    r9d,r9d
    0x27c4be0: mov    esi,eax
    0x27c4be2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27c4be7: mov    rbx,rax
    0x27c4bea: mov    rdi,rbx
    0x27c4bed: call   1f08050 <GameCore::Cache::ObjectPairing::EventStream::Manager::Manager()@plt>
    0x27c4bf2: mov    rdi,rbx
    0x27c4bf5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27c4bfa: lea    rdi,[rip+0x7500af]        # 2f14cb0 <typeinfo name for GameCore::Cache::Map::Instance+0x80>
    0x27c4c01: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27c4c06: pop    rbx
    0x27c4c07: jmp    1f78680 <GameCore::Cache::ObjectPairing::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27c4bc0";
}
// XP2 pending 0x27c4c60
void GameCore::Cache::ObjectPairing::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27c4c60: lea    rdi,[rip+0x143e3d9]        # 3c03040 <GameCore::Cache::ObjectPairing::EventStream::ms_aEventInstances>
    0x27c4c67: jmp    1ed7d60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27c4c60";
}
// XP2 pending 0x27c4c80
const char * GameCore::Cache::ObjectPairing::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27c4c80: lea    rax,[rip+0x750038]        # 2f14cbf <typeinfo name for GameCore::Cache::Map::Instance+0x8f>
    0x27c4c87: ret
    */
    throw "TODO: reconstruct 0x27c4c80";
}
// XP2 pending 0x27c4c90
void GameCore::Cache::ObjectPairing::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27c4c90: push   rbp
    0x27c4c91: push   r14
    0x27c4c93: push   rbx
    0x27c4c94: sub    rsp,0x20
    0x27c4c98: mov    rbx,rsi
    0x27c4c9b: lea    r14,[rsp+0x8]
    0x27c4ca0: mov    rdi,r14
    0x27c4ca3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27c4ca8: mov    rdi,rbx
    0x27c4cab: mov    rsi,r14
    0x27c4cae: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27c4cb3: mov    rdi,rbx
    0x27c4cb6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27c4cbb: mov    DWORD PTR [rax],0x65f98bc8
    0x27c4cc1: lea    r14,[rip+0x143e378]        # 3c03040 <GameCore::Cache::ObjectPairing::EventStream::ms_aEventInstances>
    0x27c4cc8: mov    rdi,r14
    0x27c4ccb: call   1ebb720 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::size() const@plt>
    0x27c4cd0: mov    ebp,eax
    0x27c4cd2: mov    rdi,rbx
    0x27c4cd5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27c4cda: mov    DWORD PTR [rax+0x4],ebp
    0x27c4cdd: mov    rdi,r14
    0x27c4ce0: call   1e5ca70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::capacity() const@plt>
    0x27c4ce5: mov    ebp,eax
    0x27c4ce7: mov    rdi,rbx
    0x27c4cea: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27c4cef: mov    DWORD PTR [rax+0x8],ebp
    0x27c4cf2: mov    rdi,r14
    0x27c4cf5: call   1e57800 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::entry_size() const@plt>
    0x27c4cfa: mov    ebp,eax
    0x27c4cfc: mov    rdi,rbx
    0x27c4cff: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27c4d04: mov    DWORD PTR [rax+0x14],ebp
    0x27c4d07: mov    rdi,r14
    0x27c4d0a: call   1f7a1f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::max_allocated() const@plt>
    0x27c4d0f: mov    ebp,eax
    0x27c4d11: mov    rdi,rbx
    0x27c4d14: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27c4d19: mov    DWORD PTR [rax+0xc],ebp
    0x27c4d1c: add    rsp,0x20
    0x27c4d20: pop    rbx
    0x27c4d21: pop    r14
    0x27c4d23: pop    rbp
    0x27c4d24: ret
    */
    throw "TODO: reconstruct 0x27c4c90";
}
// XP2 pending 0x27c4c10
void GameCore::Cache::ObjectPairing::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27c4c10: push   r14
    0x27c4c12: push   rbx
    0x27c4c13: sub    rsp,0x38
    0x27c4c17: mov    rsi,QWORD PTR [rip+0x1350bba]        # 3b157d8 <GameCore::Cache::ObjectPairing::EventStream::Manager::OnObjectPairingEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13509b8>
    0x27c4c1e: lea    r14,[rsp+0x20]
    0x27c4c23: mov    rdi,r14
    0x27c4c26: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27c4c2b: mov    rsi,QWORD PTR [rip+0x13565be]        # 3b1b1f0 <GameCore::Cache::ObjectPairing::EventStream::Manager::OnCacheUpdate(GameCore::Events::CacheEventData const&)+0x1356320>
    0x27c4c32: lea    rbx,[rsp+0x8]
    0x27c4c37: mov    rdi,rbx
    0x27c4c3a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27c4c3f: mov    edi,0x65f98bc8
    0x27c4c44: mov    rsi,r14
    0x27c4c47: mov    rdx,rbx
    0x27c4c4a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27c4c4f: add    rsp,0x38
    0x27c4c53: pop    rbx
    0x27c4c54: pop    r14
    0x27c4c56: ret
    */
    throw "TODO: reconstruct 0x27c4c10";
}
// XP2 pending 0x27c4c70
void GameCore::Cache::ObjectPairing::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27c4c70: ret
    */
    throw "TODO: reconstruct 0x27c4c70";
}
// XP2 pending 0x27c4ef0
void GameCore::Cache::ObjectPairing::EventStream::Manager::Publish(uint hEvent, uint eType, const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild) {
    /* XP2 assembly
    0x27c4ef0: push   rbp
    0x27c4ef1: push   r15
    0x27c4ef3: push   r14
    0x27c4ef5: push   rbx
    0x27c4ef6: push   rax
    0x27c4ef7: mov    rbp,rcx
    0x27c4efa: mov    r15,rdx
    0x27c4efd: mov    ebx,esi
    0x27c4eff: mov    r14d,edi
    0x27c4f02: mov    rdi,rbp
    0x27c4f05: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27c4f0a: test   al,al
    0x27c4f0c: je     27c4f50
    0x27c4f0e: mov    edi,ebx
    0x27c4f10: mov    rsi,r15
    0x27c4f13: mov    rdx,rbp
    0x27c4f16: call   1f03180 <GameCore::Cache::ObjectPairing::EventStream::Manager::Add(unsigned int, GameCore::Player::ComponentID const&, GameCore::Player::ComponentID const&)@plt>
    0x27c4f1b: mov    ebp,eax
    0x27c4f1d: cmp    ebp,0xffffffff
    0x27c4f20: je     27c4f50
    0x27c4f22: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27c4f27: mov    rbx,rax
    0x27c4f2a: mov    rax,QWORD PTR [rbx]
    0x27c4f2d: mov    r15,QWORD PTR [rax+0xb8]
    0x27c4f34: mov    rdi,rsp
    0x27c4f37: mov    esi,0x65f98bc8
    0x27c4f3c: mov    edx,ebp
    0x27c4f3e: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27c4f43: mov    rdx,QWORD PTR [rsp]
    0x27c4f47: mov    rdi,rbx
    0x27c4f4a: mov    esi,r14d
    0x27c4f4d: call   r15
    0x27c4f50: add    rsp,0x8
    0x27c4f54: pop    rbx
    0x27c4f55: pop    r14
    0x27c4f57: pop    r15
    0x27c4f59: pop    rbp
    0x27c4f5a: ret
    */
    throw "TODO: reconstruct 0x27c4ef0";
}
// XP2 pending 0x27c4e20
void GameCore::Cache::ObjectPairing::EventStream::Manager::OnObjectPairingEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27c4e20: push   rbp
    0x27c4e21: push   r14
    0x27c4e23: push   rbx
    0x27c4e24: sub    rsp,0x10
    0x27c4e28: mov    rbx,rsi
    0x27c4e2b: mov    r14d,edi
    0x27c4e2e: lea    rdi,[rsp+0x8]
    0x27c4e33: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x27c4e38: mov    rdi,rsp
    0x27c4e3b: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x27c4e40: mov    ebp,DWORD PTR [rbx+0x4]
    0x27c4e43: mov    eax,DWORD PTR [rbx+0x50]
    0x27c4e46: cmp    eax,0x46
    0x27c4e49: je     27c4e7c
    0x27c4e4b: cmp    eax,0x3
    0x27c4e4e: je     27c4e76
    0x27c4e50: cmp    eax,0x1
    0x27c4e53: jne    27c4eb2
    0x27c4e55: lea    rsi,[rbx+0x8]
    0x27c4e59: lea    rdi,[rsp+0x8]
    0x27c4e5e: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x27c4e63: mov    eax,DWORD PTR [rbx+0x54]
    0x27c4e66: cmp    eax,0x3
    0x27c4e69: je     27c4ea3
    0x27c4e6b: cmp    eax,0x1
    0x27c4e6e: jne    27c4eb2
    0x27c4e70: add    rbx,0x10
    0x27c4e74: jmp    27c4ea7
    0x27c4e76: lea    rsi,[rbx+0x28]
    0x27c4e7a: jmp    27c4e80
    0x27c4e7c: lea    rsi,[rbx+0x38]
    0x27c4e80: lea    rdi,[rsp+0x8]
    0x27c4e85: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x27c4e8a: mov    eax,DWORD PTR [rbx+0x54]
    0x27c4e8d: cmp    eax,0x3
    0x27c4e90: je     27c4e9d
    0x27c4e92: cmp    eax,0x1
    0x27c4e95: jne    27c4eb2
    0x27c4e97: add    rbx,0x8
    0x27c4e9b: jmp    27c4ea7
    0x27c4e9d: add    rbx,0x30
    0x27c4ea1: jmp    27c4ea7
    0x27c4ea3: add    rbx,0x28
    0x27c4ea7: mov    rdi,rsp
    0x27c4eaa: mov    rsi,rbx
    0x27c4ead: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x27c4eb2: lea    rdx,[rsp+0x8]
    0x27c4eb7: mov    rcx,rsp
    0x27c4eba: mov    edi,r14d
    0x27c4ebd: mov    esi,ebp
    0x27c4ebf: call   1e52730 <GameCore::Cache::ObjectPairing::EventStream::Manager::Publish(unsigned int, unsigned int, GameCore::Player::ComponentID const&, GameCore::Player::ComponentID const&)@plt>
    0x27c4ec4: add    rsp,0x10
    0x27c4ec8: pop    rbx
    0x27c4ec9: pop    r14
    0x27c4ecb: pop    rbp
    0x27c4ecc: ret
    */
    throw "TODO: reconstruct 0x27c4e20";
}
// XP2 pending 0x27c4ed0
void GameCore::Cache::ObjectPairing::EventStream::Manager::OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27c4ed0: cmp    DWORD PTR [rdi+0x8],0x65f98bc8
    0x27c4ed7: jne    27c4ee1
    0x27c4ed9: mov    edi,DWORD PTR [rdi+0xc]
    0x27c4edc: jmp    1e00af0 <GameCore::Cache::ObjectPairing::EventStream::Manager::Process(unsigned int)@plt>
    0x27c4ee1: ret
    */
    throw "TODO: reconstruct 0x27c4ed0";
}
#endif // XP2 scaffold
