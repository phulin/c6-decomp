
#if 0 // XP2 scaffold
// GameCore::Cache::District::EventStream::Entry
// XP2 pending 0x27264b0
GameCore::Cache::District::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27264b0: push   rbx
    0x27264b1: mov    rbx,rdi
    0x27264b4: lea    rdi,[rbx+0x4]
    0x27264b8: call   1f82180 <GameCore::District::Reflection::Constants1::Constants1()@plt>
    0x27264bd: add    rbx,0x18
    0x27264c1: mov    rdi,rbx
    0x27264c4: pop    rbx
    0x27264c5: jmp    1ebcaa0 <GameCore::District::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27264b0";
}
// XP2 pending 0x2726540
GameCore::Cache::District::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x2726540: add    rdi,0x18
    0x2726544: jmp    1e644d0 <GameCore::District::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2726540";
}
// XP2 pending 0x2726b20
GameCore::Cache::District::EventStream::Entry::Entry(GameCore::Cache::District::EventStream::Entry &&) {
    /* XP2 assembly
    0x2726b20: push   r14
    0x2726b22: push   rbx
    0x2726b23: push   rax
    0x2726b24: mov    r14,rsi
    0x2726b27: mov    rbx,rdi
    0x2726b2a: mov    eax,DWORD PTR [r14]
    0x2726b2d: mov    DWORD PTR [rbx],eax
    0x2726b2f: lea    rdi,[rbx+0x4]
    0x2726b33: lea    rsi,[r14+0x4]
    0x2726b37: call   1f04db0 <GameCore::District::Reflection::Constants1::Constants1(GameCore::District::Reflection::Constants1&&)@plt>
    0x2726b3c: add    rbx,0x18
    0x2726b40: add    r14,0x18
    0x2726b44: mov    rdi,rbx
    0x2726b47: mov    rsi,r14
    0x2726b4a: add    rsp,0x8
    0x2726b4e: pop    rbx
    0x2726b4f: pop    r14
    0x2726b51: jmp    1e48490 <GameCore::District::Reflection::Variants1::Variants1(GameCore::District::Reflection::Variants1&&)@plt>
    */
    throw "TODO: reconstruct 0x2726b20";
}
// XP2 pending 0x27274b0
GameCore::Cache::District::EventStream::Entry::Entry(const GameCore::Cache::District::EventStream::Entry &) {
    /* XP2 assembly
    0x27274b0: push   r14
    0x27274b2: push   rbx
    0x27274b3: push   rax
    0x27274b4: mov    r14,rsi
    0x27274b7: mov    rbx,rdi
    0x27274ba: mov    eax,DWORD PTR [r14]
    0x27274bd: mov    DWORD PTR [rbx],eax
    0x27274bf: lea    rdi,[rbx+0x4]
    0x27274c3: lea    rsi,[r14+0x4]
    0x27274c7: call   1efbb70 <GameCore::District::Reflection::Constants1::Constants1(GameCore::District::Reflection::Constants1 const&)@plt>
    0x27274cc: add    rbx,0x18
    0x27274d0: add    r14,0x18
    0x27274d4: mov    rdi,rbx
    0x27274d7: mov    rsi,r14
    0x27274da: add    rsp,0x8
    0x27274de: pop    rbx
    0x27274df: pop    r14
    0x27274e1: jmp    1e92da0 <GameCore::District::Reflection::Variants1::Variants1(GameCore::District::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27274b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::District::EventStream::Manager
// XP2 pending 0x2726440
GameCore::Cache::District::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x2726440: push   rbx
    0x2726441: mov    rbx,rdi
    0x2726444: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x2726449: mov    rax,QWORD PTR [rip+0x13f8bf0]        # 3b1f040 <vtable for GameCore::Cache::District::EventStream::Manager+0x6a3a0>
    0x2726450: add    rax,0x10
    0x2726454: mov    QWORD PTR [rbx],rax
    0x2726457: pop    rbx
    0x2726458: ret
    */
    throw "TODO: reconstruct 0x2726440";
}
// XP2 pending 0x2725f90
uint GameCore::Cache::District::EventStream::Manager::Add(GameCore::Cache::District::EventStream::Command eCommand, const GameCore::District::Instance * pkDistrict, bool bChildObjects) {
    /* XP2 assembly
    0x2725f90: push   rbp
    0x2725f91: push   rbx
    0x2725f92: sub    rsp,0xc8
    0x2725f99: mov    rbx,rsi
    0x2725f9c: mov    ebp,edi
    0x2725f9e: test   rbx,rbx
    0x2725fa1: je     2726005
    0x2725fa3: lea    rdi,[rsp+0x8]
    0x2725fa8: call   1f9e450 <GameCore::Cache::District::EventStream::Entry::Entry()@plt>
    0x2725fad: lea    rsi,[rsp+0xc]
    0x2725fb2: mov    rdi,rbx
    0x2725fb5: call   1ec8490 <GameCore::Cache::District::Instance::Fill(GameCore::District::Instance const*, GameCore::District::Reflection::Constants1*)@plt>
    0x2725fba: lea    rsi,[rsp+0x20]
    0x2725fbf: xor    edx,edx
    0x2725fc1: mov    rdi,rbx
    0x2725fc4: call   1fb4a80 <GameCore::Cache::District::Instance::Fill(GameCore::District::Instance const*, GameCore::District::Reflection::Variants1*, bool)@plt>
    0x2725fc9: mov    DWORD PTR [rsp+0x8],ebp
    0x2725fcd: lea    rdi,[rsp+0x60]
    0x2725fd2: lea    rsi,[rsp+0x8]
    0x2725fd7: call   1e4c980 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::District::EventStream::Entry const&)@plt>
    0x2725fdc: lea    rdi,[rip+0x14dbda5]        # 3c01d88 <GameCore::Cache::District::EventStream::ms_aEventInstances>
    0x2725fe3: lea    rsi,[rsp+0x60]
    0x2725fe8: call   1e0a3b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>&&)@plt>
    0x2725fed: mov    ebx,eax
    0x2725fef: lea    rdi,[rsp+0x60]
    0x2725ff4: call   1f44ba0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x2725ff9: lea    rdi,[rsp+0x8]
    0x2725ffe: call   1efc0a0 <GameCore::Cache::District::EventStream::Entry::~Entry()@plt>
    0x2726003: jmp    272600a
    0x2726005: mov    ebx,0xffffffff
    0x272600a: mov    eax,ebx
    0x272600c: add    rsp,0xc8
    0x2726013: pop    rbx
    0x2726014: pop    rbp
    0x2726015: ret
    0x2726016: mov    rbx,rax
    0x2726019: lea    rdi,[rsp+0x60]
    0x272601e: call   1f44ba0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x2726023: jmp    272602a
    0x2726025: jmp    2726027
    0x2726027: mov    rbx,rax
    0x272602a: lea    rdi,[rsp+0x8]
    0x272602f: call   1efc0a0 <GameCore::Cache::District::EventStream::Entry::~Entry()@plt>
    0x2726034: mov    rdi,rbx
    0x2726037: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2725f90";
}
// XP2 pending 0x2726040
void GameCore::Cache::District::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x2726040: push   rbp
    0x2726041: push   r14
    0x2726043: push   rbx
    0x2726044: mov    ebp,edi
    0x2726046: lea    rdi,[rip+0x14dbd3b]        # 3c01d88 <GameCore::Cache::District::EventStream::ms_aEventInstances>
    0x272604d: mov    esi,ebp
    0x272604f: call   1f17270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::is_element_valid(unsigned int) const@plt>
    0x2726054: test   al,al
    0x2726056: je     27260c9
    0x2726058: lea    rdi,[rip+0x14dbd29]        # 3c01d88 <GameCore::Cache::District::EventStream::ms_aEventInstances>
    0x272605f: mov    esi,ebp
    0x2726061: call   1ee58e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::operator[](unsigned int)@plt>
    0x2726066: mov    r14,rax
    0x2726069: mov    edi,DWORD PTR [r14+0x18]
    0x272606d: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2726072: mov    rbx,rax
    0x2726075: mov    rdi,rbx
    0x2726078: call   1e02bd0 <GameCore::Cache::Player::Instance::EditDistricts()@plt>
    0x272607d: mov    edx,0x1
    0x2726082: mov    rdi,rax
    0x2726085: mov    rsi,r14
    0x2726088: call   1f66ad0 <GameCore::Cache::Player::Districts::Update(GameCore::Cache::District::EventStream::Entry const&, bool)@plt>
    0x272608d: mov    rdi,rbx
    0x2726090: call   1e3e210 <GameCore::Cache::Player::Instance::EditCities()@plt>
    0x2726095: mov    esi,DWORD PTR [r14+0x1c]
    0x2726099: mov    rdi,rax
    0x272609c: call   1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x27260a1: test   rax,rax
    0x27260a4: je     27260be
    0x27260a6: mov    rdi,rax
    0x27260a9: call   1fa7590 <GameCore::Cache::City::Instance::EditDistricts()@plt>
    0x27260ae: mov    edx,0x1
    0x27260b3: mov    rdi,rax
    0x27260b6: mov    rsi,r14
    0x27260b9: call   1fa51e0 <GameCore::Cache::City::Districts::Update(GameCore::Cache::District::EventStream::Entry const&, bool)@plt>
    0x27260be: mov    edi,ebp
    0x27260c0: pop    rbx
    0x27260c1: pop    r14
    0x27260c3: pop    rbp
    0x27260c4: jmp    1e222b0 <GameCore::Cache::District::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27260c9: pop    rbx
    0x27260ca: pop    r14
    0x27260cc: pop    rbp
    0x27260cd: ret
    */
    throw "TODO: reconstruct 0x2726040";
}
// XP2 pending 0x27260d0
void GameCore::Cache::District::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27260d0: mov    eax,edi
    0x27260d2: lea    rdi,[rip+0x14dbcaf]        # 3c01d88 <GameCore::Cache::District::EventStream::ms_aEventInstances>
    0x27260d9: mov    esi,eax
    0x27260db: jmp    1e8ca50 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27260d0";
}
// XP2 pending 0x27260e0
void GameCore::Cache::District::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27260e0: lea    rdi,[rip+0x14dbca1]        # 3c01d88 <GameCore::Cache::District::EventStream::ms_aEventInstances>
    0x27260e7: jmp    1f031e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27260e0";
}
// XP2 pending 0x2725cc0
void GameCore::Cache::District::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x2725cc0: push   rbx
    0x2725cc1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2725cc6: lea    rdx,[rip+0x7e23cf]        # 2f0809c <typeinfo name for GameCore::Cache::Context::Instance+0x7c>
    0x2725ccd: mov    edi,0x8
    0x2725cd2: mov    ecx,0x21
    0x2725cd7: mov    r8d,0x33
    0x2725cdd: xor    r9d,r9d
    0x2725ce0: mov    esi,eax
    0x2725ce2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2725ce7: mov    rbx,rax
    0x2725cea: mov    rdi,rbx
    0x2725ced: call   1e01190 <GameCore::Cache::District::EventStream::Manager::Manager()@plt>
    0x2725cf2: mov    rdi,rbx
    0x2725cf5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x2725cfa: lea    rdi,[rip+0x856292]        # 2f7bf93 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x723>
    0x2725d01: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x2725d06: pop    rbx
    0x2725d07: jmp    1e07610 <GameCore::Cache::District::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x2725cc0";
}
// XP2 pending 0x2725ec0
void GameCore::Cache::District::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x2725ec0: lea    rdi,[rip+0x14dbec1]        # 3c01d88 <GameCore::Cache::District::EventStream::ms_aEventInstances>
    0x2725ec7: jmp    1f16bb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x2725ec0";
}
// XP2 pending 0x2725ee0
const char * GameCore::Cache::District::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x2725ee0: lea    rax,[rip+0x6d4a33]        # 2dfa91a <_fini+0x946>
    0x2725ee7: ret
    */
    throw "TODO: reconstruct 0x2725ee0";
}
// XP2 pending 0x2725ef0
void GameCore::Cache::District::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2725ef0: push   rbp
    0x2725ef1: push   r14
    0x2725ef3: push   rbx
    0x2725ef4: sub    rsp,0x20
    0x2725ef8: mov    rbx,rsi
    0x2725efb: lea    r14,[rsp+0x8]
    0x2725f00: mov    rdi,r14
    0x2725f03: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2725f08: mov    rdi,rbx
    0x2725f0b: mov    rsi,r14
    0x2725f0e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2725f13: mov    rdi,rbx
    0x2725f16: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2725f1b: mov    DWORD PTR [rax],0x80d3734
    0x2725f21: lea    r14,[rip+0x14dbe60]        # 3c01d88 <GameCore::Cache::District::EventStream::ms_aEventInstances>
    0x2725f28: mov    rdi,r14
    0x2725f2b: call   1e6db80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::size() const@plt>
    0x2725f30: mov    ebp,eax
    0x2725f32: mov    rdi,rbx
    0x2725f35: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2725f3a: mov    DWORD PTR [rax+0x4],ebp
    0x2725f3d: mov    rdi,r14
    0x2725f40: call   1eeb770 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::capacity() const@plt>
    0x2725f45: mov    ebp,eax
    0x2725f47: mov    rdi,rbx
    0x2725f4a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2725f4f: mov    DWORD PTR [rax+0x8],ebp
    0x2725f52: mov    rdi,r14
    0x2725f55: call   1f151e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::entry_size() const@plt>
    0x2725f5a: mov    ebp,eax
    0x2725f5c: mov    rdi,rbx
    0x2725f5f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2725f64: mov    DWORD PTR [rax+0x14],ebp
    0x2725f67: mov    rdi,r14
    0x2725f6a: call   1e42580 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::max_allocated() const@plt>
    0x2725f6f: mov    ebp,eax
    0x2725f71: mov    rdi,rbx
    0x2725f74: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2725f79: mov    DWORD PTR [rax+0xc],ebp
    0x2725f7c: add    rsp,0x20
    0x2725f80: pop    rbx
    0x2725f81: pop    r14
    0x2725f83: pop    rbp
    0x2725f84: ret
    */
    throw "TODO: reconstruct 0x2725ef0";
}
// XP2 pending 0x2725d10
void GameCore::Cache::District::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x2725d10: push   r15
    0x2725d12: push   r14
    0x2725d14: push   rbx
    0x2725d15: sub    rsp,0x150
    0x2725d1c: mov    rsi,QWORD PTR [rip+0x13eeac5]        # 3b147e8 <GameCore::Cache::District::EventStream::Manager::OnDistrictAddedToMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13ee6f8>
    0x2725d23: lea    r15,[rsp+0x138]
    0x2725d2b: mov    rdi,r15
    0x2725d2e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2725d33: mov    r14,QWORD PTR [rip+0x13e9a4e]        # 3b0f788 <GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate(GameCore::Events::CacheEventData const&)+0x13e9668>
    0x2725d3a: lea    rbx,[rsp+0x120]
    0x2725d42: mov    rdi,rbx
    0x2725d45: mov    rsi,r14
    0x2725d48: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2725d4d: mov    edi,0xc3183902
    0x2725d52: mov    rsi,r15
    0x2725d55: mov    rdx,rbx
    0x2725d58: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2725d5d: mov    rsi,QWORD PTR [rip+0x13e2634]        # 3b08398 <GameCore::Cache::District::EventStream::Manager::OnDistrictRemovedFromMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13e2258>
    0x2725d64: lea    r15,[rsp+0x108]
    0x2725d6c: mov    rdi,r15
    0x2725d6f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2725d74: lea    rbx,[rsp+0xf0]
    0x2725d7c: mov    rdi,rbx
    0x2725d7f: mov    rsi,r14
    0x2725d82: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2725d87: mov    edi,0xfdf12323
    0x2725d8c: mov    rsi,r15
    0x2725d8f: mov    rdx,rbx
    0x2725d92: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2725d97: mov    rsi,QWORD PTR [rip+0x13e9a42]        # 3b0f7e0 <GameCore::Cache::District::EventStream::Manager::OnDistrictChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13e9670>
    0x2725d9e: lea    r15,[rsp+0xd8]
    0x2725da6: mov    rdi,r15
    0x2725da9: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2725dae: lea    rbx,[rsp+0xc0]
    0x2725db6: mov    rdi,rbx
    0x2725db9: mov    rsi,r14
    0x2725dbc: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2725dc1: mov    edi,0x6d7163b0
    0x2725dc6: mov    rsi,r15
    0x2725dc9: mov    rdx,rbx
    0x2725dcc: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2725dd1: mov    rsi,QWORD PTR [rip+0x13f7c90]        # 3b1da68 <GameCore::Cache::District::EventStream::Manager::OnDistrictDamageChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f78c8>
    0x2725dd8: lea    r15,[rsp+0xa8]
    0x2725de0: mov    rdi,r15
    0x2725de3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2725de8: lea    rbx,[rsp+0x90]
    0x2725df0: mov    rdi,rbx
    0x2725df3: mov    rsi,r14
    0x2725df6: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2725dfb: mov    edi,0xf74afc79
    0x2725e00: mov    rsi,r15
    0x2725e03: mov    rdx,rbx
    0x2725e06: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2725e0b: mov    rsi,QWORD PTR [rip+0x13e41e6]        # 3b09ff8 <GameCore::Cache::District::EventStream::Manager::OnDistrictCombatChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13e3e28>
    0x2725e12: lea    r15,[rsp+0x78]
    0x2725e17: mov    rdi,r15
    0x2725e1a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2725e1f: lea    rbx,[rsp+0x60]
    0x2725e24: mov    rdi,rbx
    0x2725e27: mov    rsi,r14
    0x2725e2a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2725e2f: mov    edi,0x47261a7d
    0x2725e34: mov    rsi,r15
    0x2725e37: mov    rdx,rbx
    0x2725e3a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2725e3f: mov    rsi,QWORD PTR [rip+0x13f09ca]        # 3b16810 <GameCore::Cache::District::EventStream::Manager::OnSiegeStatusChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f0610>
    0x2725e46: lea    r15,[rsp+0x48]
    0x2725e4b: mov    rdi,r15
    0x2725e4e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2725e53: lea    rbx,[rsp+0x30]
    0x2725e58: mov    rdi,rbx
    0x2725e5b: mov    rsi,r14
    0x2725e5e: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2725e63: mov    edi,0xfbada2c8
    0x2725e68: mov    rsi,r15
    0x2725e6b: mov    rdx,rbx
    0x2725e6e: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2725e73: mov    rsi,QWORD PTR [rip+0x13e6e36]        # 3b0ccb0 <GameCore::Cache::District::EventStream::Manager::OnObjectPairingChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13e6a50>
    0x2725e7a: lea    r15,[rsp+0x18]
    0x2725e7f: mov    rdi,r15
    0x2725e82: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2725e87: mov    rbx,rsp
    0x2725e8a: mov    rdi,rbx
    0x2725e8d: mov    rsi,r14
    0x2725e90: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2725e95: mov    edi,0x65f98bc8
    0x2725e9a: mov    rsi,r15
    0x2725e9d: mov    rdx,rbx
    0x2725ea0: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2725ea5: add    rsp,0x150
    0x2725eac: pop    rbx
    0x2725ead: pop    r14
    0x2725eaf: pop    r15
    0x2725eb1: ret
    */
    throw "TODO: reconstruct 0x2725d10";
}
// XP2 pending 0x2725ed0
void GameCore::Cache::District::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x2725ed0: ret
    */
    throw "TODO: reconstruct 0x2725ed0";
}
// XP2 pending 0x27260f0
void GameCore::Cache::District::EventStream::Manager::OnDistrictAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27260f0: push   r14
    0x27260f2: push   rbx
    0x27260f3: push   rax
    0x27260f4: mov    ebx,edi
    0x27260f6: add    rsi,0x28
    0x27260fa: mov    r14,rsp
    0x27260fd: mov    rdi,r14
    0x2726100: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2726105: xor    edx,edx
    0x2726107: mov    edi,ebx
    0x2726109: mov    rsi,r14
    0x272610c: call   2726290 <GameCore::Cache::District::EventStream::PublishDistrictCacheUpdate(unsigned int, GameCore::Player::ComponentID, GameCore::Cache::District::EventStream::Command)>
    0x2726111: add    rsp,0x8
    0x2726115: pop    rbx
    0x2726116: pop    r14
    0x2726118: ret
    */
    throw "TODO: reconstruct 0x27260f0";
}
// XP2 pending 0x2726140
void GameCore::Cache::District::EventStream::Manager::OnDistrictRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2726140: push   r14
    0x2726142: push   rbx
    0x2726143: push   rax
    0x2726144: mov    ebx,edi
    0x2726146: add    rsi,0x28
    0x272614a: mov    r14,rsp
    0x272614d: mov    rdi,r14
    0x2726150: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2726155: mov    edx,0x1
    0x272615a: mov    edi,ebx
    0x272615c: mov    rsi,r14
    0x272615f: call   2726290 <GameCore::Cache::District::EventStream::PublishDistrictCacheUpdate(unsigned int, GameCore::Player::ComponentID, GameCore::Cache::District::EventStream::Command)>
    0x2726164: add    rsp,0x8
    0x2726168: pop    rbx
    0x2726169: pop    r14
    0x272616b: ret
    */
    throw "TODO: reconstruct 0x2726140";
}
// XP2 pending 0x2726170
void GameCore::Cache::District::EventStream::Manager::OnDistrictChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2726170: push   r14
    0x2726172: push   rbx
    0x2726173: push   rax
    0x2726174: mov    ebx,edi
    0x2726176: add    rsi,0x28
    0x272617a: mov    r14,rsp
    0x272617d: mov    rdi,r14
    0x2726180: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2726185: mov    edx,0x2
    0x272618a: mov    edi,ebx
    0x272618c: mov    rsi,r14
    0x272618f: call   2726290 <GameCore::Cache::District::EventStream::PublishDistrictCacheUpdate(unsigned int, GameCore::Player::ComponentID, GameCore::Cache::District::EventStream::Command)>
    0x2726194: add    rsp,0x8
    0x2726198: pop    rbx
    0x2726199: pop    r14
    0x272619b: ret
    */
    throw "TODO: reconstruct 0x2726170";
}
// XP2 pending 0x27261a0
void GameCore::Cache::District::EventStream::Manager::OnDistrictDamageChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27261a0: push   r14
    0x27261a2: push   rbx
    0x27261a3: push   rax
    0x27261a4: mov    ebx,edi
    0x27261a6: add    rsi,0x28
    0x27261aa: mov    r14,rsp
    0x27261ad: mov    rdi,r14
    0x27261b0: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27261b5: mov    edx,0x2
    0x27261ba: mov    edi,ebx
    0x27261bc: mov    rsi,r14
    0x27261bf: call   2726290 <GameCore::Cache::District::EventStream::PublishDistrictCacheUpdate(unsigned int, GameCore::Player::ComponentID, GameCore::Cache::District::EventStream::Command)>
    0x27261c4: add    rsp,0x8
    0x27261c8: pop    rbx
    0x27261c9: pop    r14
    0x27261cb: ret
    */
    throw "TODO: reconstruct 0x27261a0";
}
// XP2 pending 0x27261d0
void GameCore::Cache::District::EventStream::Manager::OnDistrictCombatChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27261d0: push   r14
    0x27261d2: push   rbx
    0x27261d3: push   rax
    0x27261d4: mov    ebx,edi
    0x27261d6: add    rsi,0x28
    0x27261da: mov    r14,rsp
    0x27261dd: mov    rdi,r14
    0x27261e0: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27261e5: mov    edx,0x2
    0x27261ea: mov    edi,ebx
    0x27261ec: mov    rsi,r14
    0x27261ef: call   2726290 <GameCore::Cache::District::EventStream::PublishDistrictCacheUpdate(unsigned int, GameCore::Player::ComponentID, GameCore::Cache::District::EventStream::Command)>
    0x27261f4: add    rsp,0x8
    0x27261f8: pop    rbx
    0x27261f9: pop    r14
    0x27261fb: ret
    */
    throw "TODO: reconstruct 0x27261d0";
}
// XP2 pending 0x2726200
void GameCore::Cache::District::EventStream::Manager::OnSiegeStatusChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2726200: push   rbp
    0x2726201: push   r14
    0x2726203: push   rbx
    0x2726204: sub    rsp,0x10
    0x2726208: mov    r14d,edi
    0x272620b: lea    rdi,[rsi+0x18]
    0x272620f: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2726214: test   rax,rax
    0x2726217: je     272624f
    0x2726219: mov    rdi,rax
    0x272621c: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x2726221: mov    rbx,rsp
    0x2726224: mov    rdi,rbx
    0x2726227: mov    rsi,rax
    0x272622a: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x272622f: lea    rbp,[rsp+0x8]
    0x2726234: mov    rdi,rbp
    0x2726237: mov    rsi,rbx
    0x272623a: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x272623f: mov    edx,0x2
    0x2726244: mov    edi,r14d
    0x2726247: mov    rsi,rbp
    0x272624a: call   2726290 <GameCore::Cache::District::EventStream::PublishDistrictCacheUpdate(unsigned int, GameCore::Player::ComponentID, GameCore::Cache::District::EventStream::Command)>
    0x272624f: add    rsp,0x10
    0x2726253: pop    rbx
    0x2726254: pop    r14
    0x2726256: pop    rbp
    0x2726257: ret
    */
    throw "TODO: reconstruct 0x2726200";
}
// XP2 pending 0x2726260
void GameCore::Cache::District::EventStream::Manager::OnObjectPairingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2726260: push   r14
    0x2726262: push   rbx
    0x2726263: push   rax
    0x2726264: mov    ebx,edi
    0x2726266: add    rsi,0x28
    0x272626a: mov    r14,rsp
    0x272626d: mov    rdi,r14
    0x2726270: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2726275: mov    edx,0x2
    0x272627a: mov    edi,ebx
    0x272627c: mov    rsi,r14
    0x272627f: call   2726290 <GameCore::Cache::District::EventStream::PublishDistrictCacheUpdate(unsigned int, GameCore::Player::ComponentID, GameCore::Cache::District::EventStream::Command)>
    0x2726284: add    rsp,0x8
    0x2726288: pop    rbx
    0x2726289: pop    r14
    0x272628b: ret
    */
    throw "TODO: reconstruct 0x2726260";
}
// XP2 pending 0x2726120
void GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2726120: cmp    DWORD PTR [rdi+0x8],0x80d3734
    0x2726127: jne    2726131
    0x2726129: mov    edi,DWORD PTR [rdi+0xc]
    0x272612c: jmp    1f7cbc0 <GameCore::Cache::District::EventStream::Manager::Process(unsigned int)@plt>
    0x2726131: ret
    */
    throw "TODO: reconstruct 0x2726120";
}
#endif // XP2 scaffold
