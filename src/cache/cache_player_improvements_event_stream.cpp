
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerImprovements::EventStream::Entry
// XP2 pending 0x27dcf40
GameCore::Cache::PlayerImprovements::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27dcf40: add    rdi,0x8
    0x27dcf44: jmp    1f78220 <GameCore::Cache::Player::Improvements::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27dcf40";
}
// XP2 pending 0x27dcfc0
GameCore::Cache::PlayerImprovements::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27dcfc0: add    rdi,0x8
    0x27dcfc4: jmp    1f33920 <GameCore::Cache::Player::Improvements::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27dcfc0";
}
// XP2 pending 0x27dd4d0
GameCore::Cache::PlayerImprovements::EventStream::Entry::Entry(GameCore::Cache::PlayerImprovements::EventStream::Entry &&) {
    /* XP2 assembly
    0x27dd4d0: mov    eax,DWORD PTR [rsi]
    0x27dd4d2: mov    DWORD PTR [rdi],eax
    0x27dd4d4: add    rdi,0x8
    0x27dd4d8: add    rsi,0x8
    0x27dd4dc: jmp    1e880c0 <GameCore::Cache::Player::Improvements::Values::Values(GameCore::Cache::Player::Improvements::Values&&)@plt>
    */
    throw "TODO: reconstruct 0x27dd4d0";
}
// XP2 pending 0x27ddac0
GameCore::Cache::PlayerImprovements::EventStream::Entry::Entry(const GameCore::Cache::PlayerImprovements::EventStream::Entry &) {
    /* XP2 assembly
    0x27ddac0: mov    eax,DWORD PTR [rsi]
    0x27ddac2: mov    DWORD PTR [rdi],eax
    0x27ddac4: add    rdi,0x8
    0x27ddac8: add    rsi,0x8
    0x27ddacc: jmp    1e30000 <GameCore::Cache::Player::Improvements::Values::Values(GameCore::Cache::Player::Improvements::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x27ddac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerImprovements::EventStream::Manager
// XP2 pending 0x27dced0
GameCore::Cache::PlayerImprovements::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27dced0: push   rbx
    0x27dced1: mov    rbx,rdi
    0x27dced4: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27dced9: mov    rax,QWORD PTR [rip+0x132a6d0]        # 3b075b0 <vtable for GameCore::Cache::PlayerImprovements::EventStream::Manager+0x4f4b0>
    0x27dcee0: add    rax,0x10
    0x27dcee4: mov    QWORD PTR [rbx],rax
    0x27dcee7: pop    rbx
    0x27dcee8: ret
    */
    throw "TODO: reconstruct 0x27dced0";
}
// XP2 pending 0x27dcca0
uint GameCore::Cache::PlayerImprovements::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27dcca0: push   rbx
    0x27dcca1: sub    rsp,0x50
    0x27dcca5: mov    rbx,rdi
    0x27dcca8: mov    rdi,rsp
    0x27dccab: call   1f4dd70 <GameCore::Cache::PlayerImprovements::EventStream::Entry::Entry()@plt>
    0x27dccb0: mov    rdi,rbx
    0x27dccb3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27dccb8: mov    DWORD PTR [rsp],eax
    0x27dccbb: mov    rdi,rbx
    0x27dccbe: call   1e3c3a0 <GameCore::Player::Instance::GetImprovements() const@plt>
    0x27dccc3: lea    rsi,[rsp+0x8]
    0x27dccc8: mov    rdi,rax
    0x27dcccb: call   1f5f9b0 <GameCore::Cache::Player::Improvements::Fill(GameCore::Player::Improvements const*, GameCore::Cache::Player::Improvements::Values&)@plt>
    0x27dccd0: lea    rdi,[rsp+0x20]
    0x27dccd5: mov    rsi,rsp
    0x27dccd8: call   1e35dd0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerImprovements::EventStream::Entry const&)@plt>
    0x27dccdd: lea    rdi,[rip+0x142668c]        # 3c03370 <GameCore::Cache::PlayerImprovements::EventStream::ms_aEventInstances>
    0x27dcce4: lea    rsi,[rsp+0x20]
    0x27dcce9: call   1f9b900 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>&&)@plt>
    0x27dccee: mov    ebx,eax
    0x27dccf0: lea    rdi,[rsp+0x20]
    0x27dccf5: call   1f462e0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27dccfa: mov    rdi,rsp
    0x27dccfd: call   1ec9230 <GameCore::Cache::PlayerImprovements::EventStream::Entry::~Entry()@plt>
    0x27dcd02: mov    eax,ebx
    0x27dcd04: add    rsp,0x50
    0x27dcd08: pop    rbx
    0x27dcd09: ret
    0x27dcd0a: mov    rbx,rax
    0x27dcd0d: lea    rdi,[rsp+0x20]
    0x27dcd12: call   1f462e0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27dcd17: jmp    27dcd1e
    0x27dcd19: jmp    27dcd1b
    0x27dcd1b: mov    rbx,rax
    0x27dcd1e: mov    rdi,rsp
    0x27dcd21: call   1ec9230 <GameCore::Cache::PlayerImprovements::EventStream::Entry::~Entry()@plt>
    0x27dcd26: mov    rdi,rbx
    0x27dcd29: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27dcca0";
}
// XP2 pending 0x27dcd30
void GameCore::Cache::PlayerImprovements::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27dcd30: push   r14
    0x27dcd32: push   rbx
    0x27dcd33: push   rax
    0x27dcd34: mov    ebx,edi
    0x27dcd36: lea    rdi,[rip+0x1426633]        # 3c03370 <GameCore::Cache::PlayerImprovements::EventStream::ms_aEventInstances>
    0x27dcd3d: mov    esi,ebx
    0x27dcd3f: call   1faaa90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27dcd44: test   al,al
    0x27dcd46: je     27dcd82
    0x27dcd48: lea    rdi,[rip+0x1426621]        # 3c03370 <GameCore::Cache::PlayerImprovements::EventStream::ms_aEventInstances>
    0x27dcd4f: mov    esi,ebx
    0x27dcd51: call   1ee0240 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::operator[](unsigned int)@plt>
    0x27dcd56: mov    r14,rax
    0x27dcd59: mov    edi,DWORD PTR [r14]
    0x27dcd5c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27dcd61: mov    rdi,rax
    0x27dcd64: call   1f5a790 <GameCore::Cache::Player::Instance::EditImprovements()@plt>
    0x27dcd69: mov    rdi,rax
    0x27dcd6c: mov    rsi,r14
    0x27dcd6f: call   1ecbc20 <GameCore::Cache::Player::Improvements::Update(GameCore::Cache::PlayerImprovements::EventStream::Entry const&)@plt>
    0x27dcd74: mov    edi,ebx
    0x27dcd76: add    rsp,0x8
    0x27dcd7a: pop    rbx
    0x27dcd7b: pop    r14
    0x27dcd7d: jmp    1ea6a60 <GameCore::Cache::PlayerImprovements::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27dcd82: add    rsp,0x8
    0x27dcd86: pop    rbx
    0x27dcd87: pop    r14
    0x27dcd89: ret
    */
    throw "TODO: reconstruct 0x27dcd30";
}
// XP2 pending 0x27dcd90
void GameCore::Cache::PlayerImprovements::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27dcd90: mov    eax,edi
    0x27dcd92: lea    rdi,[rip+0x14265d7]        # 3c03370 <GameCore::Cache::PlayerImprovements::EventStream::ms_aEventInstances>
    0x27dcd99: mov    esi,eax
    0x27dcd9b: jmp    1fa2b10 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27dcd90";
}
// XP2 pending 0x27dcda0
void GameCore::Cache::PlayerImprovements::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27dcda0: lea    rdi,[rip+0x14265c9]        # 3c03370 <GameCore::Cache::PlayerImprovements::EventStream::ms_aEventInstances>
    0x27dcda7: jmp    1f80e60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27dcda0";
}
// XP2 pending 0x27dcb00
void GameCore::Cache::PlayerImprovements::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27dcb00: push   rbx
    0x27dcb01: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27dcb06: lea    rdx,[rip+0x738633]        # 2f15140 <typeinfo name for GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager+0x40>
    0x27dcb0d: mov    edi,0x8
    0x27dcb12: mov    ecx,0x1e
    0x27dcb17: mov    r8d,0x33
    0x27dcb1d: xor    r9d,r9d
    0x27dcb20: mov    esi,eax
    0x27dcb22: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27dcb27: mov    rbx,rax
    0x27dcb2a: mov    rdi,rbx
    0x27dcb2d: call   1f6d730 <GameCore::Cache::PlayerImprovements::EventStream::Manager::Manager()@plt>
    0x27dcb32: mov    rdi,rbx
    0x27dcb35: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27dcb3a: lea    rdi,[rip+0x6ba437]        # 2e96f78 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1848>
    0x27dcb41: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27dcb46: pop    rbx
    0x27dcb47: jmp    1e43080 <GameCore::Cache::PlayerImprovements::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27dcb00";
}
// XP2 pending 0x27dcbd0
void GameCore::Cache::PlayerImprovements::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27dcbd0: lea    rdi,[rip+0x1426799]        # 3c03370 <GameCore::Cache::PlayerImprovements::EventStream::ms_aEventInstances>
    0x27dcbd7: jmp    1e6eca0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27dcbd0";
}
// XP2 pending 0x27dcdf0
void GameCore::Cache::PlayerImprovements::EventStream::Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27dcdf0: push   rbp
    0x27dcdf1: push   r15
    0x27dcdf3: push   r14
    0x27dcdf5: push   rbx
    0x27dcdf6: push   rax
    0x27dcdf7: mov    r14d,edi
    0x27dcdfa: cmp    esi,0xffffffff
    0x27dcdfd: je     27dce3e
    0x27dcdff: mov    edi,esi
    0x27dce01: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27dce06: mov    rdi,rax
    0x27dce09: call   1f71fd0 <GameCore::Cache::PlayerImprovements::EventStream::Manager::Add(GameCore::Player::Instance const*)@plt>
    0x27dce0e: mov    ebp,eax
    0x27dce10: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27dce15: mov    rbx,rax
    0x27dce18: mov    rax,QWORD PTR [rbx]
    0x27dce1b: mov    r15,QWORD PTR [rax+0xb8]
    0x27dce22: mov    rdi,rsp
    0x27dce25: mov    esi,0xe37b0556
    0x27dce2a: mov    edx,ebp
    0x27dce2c: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27dce31: mov    rdx,QWORD PTR [rsp]
    0x27dce35: mov    rdi,rbx
    0x27dce38: mov    esi,r14d
    0x27dce3b: call   r15
    0x27dce3e: add    rsp,0x8
    0x27dce42: pop    rbx
    0x27dce43: pop    r14
    0x27dce45: pop    r15
    0x27dce47: pop    rbp
    0x27dce48: ret
    */
    throw "TODO: reconstruct 0x27dcdf0";
}
// XP2 pending 0x27dcbf0
const char * GameCore::Cache::PlayerImprovements::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27dcbf0: lea    rax,[rip+0x733711]        # 2f10308 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x348>
    0x27dcbf7: ret
    */
    throw "TODO: reconstruct 0x27dcbf0";
}
// XP2 pending 0x27dcc00
void GameCore::Cache::PlayerImprovements::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27dcc00: push   rbp
    0x27dcc01: push   r14
    0x27dcc03: push   rbx
    0x27dcc04: sub    rsp,0x20
    0x27dcc08: mov    rbx,rsi
    0x27dcc0b: lea    r14,[rsp+0x8]
    0x27dcc10: mov    rdi,r14
    0x27dcc13: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27dcc18: mov    rdi,rbx
    0x27dcc1b: mov    rsi,r14
    0x27dcc1e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27dcc23: mov    rdi,rbx
    0x27dcc26: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27dcc2b: mov    DWORD PTR [rax],0xe37b0556
    0x27dcc31: lea    r14,[rip+0x1426738]        # 3c03370 <GameCore::Cache::PlayerImprovements::EventStream::ms_aEventInstances>
    0x27dcc38: mov    rdi,r14
    0x27dcc3b: call   1e272f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::size() const@plt>
    0x27dcc40: mov    ebp,eax
    0x27dcc42: mov    rdi,rbx
    0x27dcc45: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27dcc4a: mov    DWORD PTR [rax+0x4],ebp
    0x27dcc4d: mov    rdi,r14
    0x27dcc50: call   1eac1a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::capacity() const@plt>
    0x27dcc55: mov    ebp,eax
    0x27dcc57: mov    rdi,rbx
    0x27dcc5a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27dcc5f: mov    DWORD PTR [rax+0x8],ebp
    0x27dcc62: mov    rdi,r14
    0x27dcc65: call   1e933f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::entry_size() const@plt>
    0x27dcc6a: mov    ebp,eax
    0x27dcc6c: mov    rdi,rbx
    0x27dcc6f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27dcc74: mov    DWORD PTR [rax+0x14],ebp
    0x27dcc77: mov    rdi,r14
    0x27dcc7a: call   1e79320 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::max_allocated() const@plt>
    0x27dcc7f: mov    ebp,eax
    0x27dcc81: mov    rdi,rbx
    0x27dcc84: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27dcc89: mov    DWORD PTR [rax+0xc],ebp
    0x27dcc8c: add    rsp,0x20
    0x27dcc90: pop    rbx
    0x27dcc91: pop    r14
    0x27dcc93: pop    rbp
    0x27dcc94: ret
    */
    throw "TODO: reconstruct 0x27dcc00";
}
// XP2 pending 0x27dcb50
void GameCore::Cache::PlayerImprovements::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27dcb50: push   r15
    0x27dcb52: push   r14
    0x27dcb54: push   rbx
    0x27dcb55: sub    rsp,0x60
    0x27dcb59: mov    rsi,QWORD PTR [rip+0x1341470]        # 3b1dfd0 <GameCore::Cache::PlayerImprovements::EventStream::Manager::OnImprovementOwnershipChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1341220>
    0x27dcb60: lea    r15,[rsp+0x48]
    0x27dcb65: mov    rdi,r15
    0x27dcb68: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27dcb6d: mov    r14,QWORD PTR [rip+0x133a334]        # 3b16ea8 <GameCore::Cache::PlayerImprovements::EventStream::Manager::OnCacheUpdate(GameCore::Events::CacheEventData const&)+0x133a0e8>
    0x27dcb74: lea    rbx,[rsp+0x30]
    0x27dcb79: mov    rdi,rbx
    0x27dcb7c: mov    rsi,r14
    0x27dcb7f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27dcb84: mov    edi,0xa625c726
    0x27dcb89: mov    rsi,r15
    0x27dcb8c: mov    rdx,rbx
    0x27dcb8f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27dcb94: mov    rsi,QWORD PTR [rip+0x132e7e5]        # 3b0b380 <GameCore::Cache::PlayerImprovements::EventStream::Manager::OnImprovementAddedToMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x132e5a0>
    0x27dcb9b: lea    r15,[rsp+0x18]
    0x27dcba0: mov    rdi,r15
    0x27dcba3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27dcba8: mov    rbx,rsp
    0x27dcbab: mov    rdi,rbx
    0x27dcbae: mov    rsi,r14
    0x27dcbb1: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27dcbb6: mov    edi,0xe5b20b82
    0x27dcbbb: mov    rsi,r15
    0x27dcbbe: mov    rdx,rbx
    0x27dcbc1: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27dcbc6: add    rsp,0x60
    0x27dcbca: pop    rbx
    0x27dcbcb: pop    r14
    0x27dcbcd: pop    r15
    0x27dcbcf: ret
    */
    throw "TODO: reconstruct 0x27dcb50";
}
// XP2 pending 0x27dcbe0
void GameCore::Cache::PlayerImprovements::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27dcbe0: ret
    */
    throw "TODO: reconstruct 0x27dcbe0";
}
// XP2 pending 0x27dcdb0
void GameCore::Cache::PlayerImprovements::EventStream::Manager::OnImprovementOwnershipChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27dcdb0: mov    esi,DWORD PTR [rsi+0x50]
    0x27dcdb3: jmp    1e3b390 <GameCore::Cache::PlayerImprovements::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27dcdb0";
}
// XP2 pending 0x27dcde0
void GameCore::Cache::PlayerImprovements::EventStream::Manager::OnImprovementAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27dcde0: mov    esi,DWORD PTR [rsi+0x50]
    0x27dcde3: jmp    1e3b390 <GameCore::Cache::PlayerImprovements::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27dcde0";
}
// XP2 pending 0x27dcdc0
void GameCore::Cache::PlayerImprovements::EventStream::Manager::OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27dcdc0: cmp    DWORD PTR [rdi+0x8],0xe37b0556
    0x27dcdc7: jne    27dcdd1
    0x27dcdc9: mov    edi,DWORD PTR [rdi+0xc]
    0x27dcdcc: jmp    1f0ee90 <GameCore::Cache::PlayerImprovements::EventStream::Manager::Process(unsigned int)@plt>
    0x27dcdd1: ret
    */
    throw "TODO: reconstruct 0x27dcdc0";
}
#endif // XP2 scaffold
