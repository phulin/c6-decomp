
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerInfluenceMap::EventStream::Entry
// XP2 pending 0x27df2c0
GameCore::Cache::PlayerInfluenceMap::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27df2c0: add    rdi,0x8
    0x27df2c4: jmp    1ed74e0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x27df2c0";
}
// XP2 pending 0x27dfc80
GameCore::Cache::PlayerInfluenceMap::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27dfc80: add    rdi,0x8
    0x27dfc84: jmp    1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27dfc80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerInfluenceMap::EventStream::Manager
// XP2 pending 0x27ded30
GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27ded30: push   rbx
    0x27ded31: mov    rbx,rdi
    0x27ded34: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27ded39: mov    rax,QWORD PTR [rip+0x1334398]        # 3b130d8 <vtable for GameCore::Cache::PlayerInfluenceMap::EventStream::Manager+0x5af78>
    0x27ded40: add    rax,0x10
    0x27ded44: mov    QWORD PTR [rbx],rax
    0x27ded47: pop    rbx
    0x27ded48: ret
    */
    throw "TODO: reconstruct 0x27ded30";
}
// XP2 pending 0x27deb50
uint GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27deb50: push   rbp
    0x27deb51: push   r15
    0x27deb53: push   r14
    0x27deb55: push   rbx
    0x27deb56: push   rax
    0x27deb57: mov    rbx,rdi
    0x27deb5a: lea    r14,[rip+0x142485f]        # 3c033c0 <GameCore::Cache::PlayerInfluenceMap::EventStream::ms_aEventInstances>
    0x27deb61: mov    rdi,r14
    0x27deb64: call   1faa510 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::Alloc()@plt>
    0x27deb69: mov    r15d,eax
    0x27deb6c: mov    rdi,r14
    0x27deb6f: mov    esi,r15d
    0x27deb72: call   1ea6300 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::operator[](unsigned int)@plt>
    0x27deb77: mov    rbp,rax
    0x27deb7a: mov    rdi,rbx
    0x27deb7d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27deb82: mov    DWORD PTR [rbp+0x0],eax
    0x27deb85: mov    rdi,rbx
    0x27deb88: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x27deb8d: lea    rsi,[rbp+0x8]
    0x27deb91: mov    rdi,rax
    0x27deb94: call   1f22000 <GameCore::Cache::AI::InfluenceMap::Fill(GameCore::AI::InfluenceMap const*, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >*)@plt>
    0x27deb99: mov    eax,r15d
    0x27deb9c: add    rsp,0x8
    0x27deba0: pop    rbx
    0x27deba1: pop    r14
    0x27deba3: pop    r15
    0x27deba5: pop    rbp
    0x27deba6: ret
    */
    throw "TODO: reconstruct 0x27deb50";
}
// XP2 pending 0x27debb0
void GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27debb0: push   r14
    0x27debb2: push   rbx
    0x27debb3: push   rax
    0x27debb4: mov    ebx,edi
    0x27debb6: lea    rdi,[rip+0x1424803]        # 3c033c0 <GameCore::Cache::PlayerInfluenceMap::EventStream::ms_aEventInstances>
    0x27debbd: mov    esi,ebx
    0x27debbf: call   1e9ae70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27debc4: test   al,al
    0x27debc6: je     27dec03
    0x27debc8: lea    rdi,[rip+0x14247f1]        # 3c033c0 <GameCore::Cache::PlayerInfluenceMap::EventStream::ms_aEventInstances>
    0x27debcf: mov    esi,ebx
    0x27debd1: call   1ea6300 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::operator[](unsigned int)@plt>
    0x27debd6: mov    r14,rax
    0x27debd9: mov    edi,DWORD PTR [r14]
    0x27debdc: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27debe1: mov    rdi,rax
    0x27debe4: call   1f0d900 <GameCore::Cache::Player::Instance::EditInfluenceMap()@plt>
    0x27debe9: lea    rsi,[r14+0x8]
    0x27debed: mov    rdi,rax
    0x27debf0: call   1f9ea40 <GameCore::Cache::AI::InfluenceMap::Update(Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27debf5: mov    edi,ebx
    0x27debf7: add    rsp,0x8
    0x27debfb: pop    rbx
    0x27debfc: pop    r14
    0x27debfe: jmp    1e038e0 <GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27dec03: add    rsp,0x8
    0x27dec07: pop    rbx
    0x27dec08: pop    r14
    0x27dec0a: ret
    */
    throw "TODO: reconstruct 0x27debb0";
}
// XP2 pending 0x27dec10
void GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27dec10: mov    eax,edi
    0x27dec12: lea    rdi,[rip+0x14247a7]        # 3c033c0 <GameCore::Cache::PlayerInfluenceMap::EventStream::ms_aEventInstances>
    0x27dec19: mov    esi,eax
    0x27dec1b: jmp    1e68cc0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27dec10";
}
// XP2 pending 0x27dec20
void GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27dec20: lea    rdi,[rip+0x1424799]        # 3c033c0 <GameCore::Cache::PlayerInfluenceMap::EventStream::ms_aEventInstances>
    0x27dec27: jmp    1ea7f50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27dec20";
}
// XP2 pending 0x27de9e0
void GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27de9e0: push   rbx
    0x27de9e1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27de9e6: lea    rdx,[rip+0x7367ee]        # 2f151db <typeinfo name for GameCore::Cache::PlayerImprovements::EventStream::Manager+0x3b>
    0x27de9ed: mov    edi,0x8
    0x27de9f2: mov    ecx,0x1e
    0x27de9f7: mov    r8d,0x33
    0x27de9fd: xor    r9d,r9d
    0x27dea00: mov    esi,eax
    0x27dea02: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27dea07: mov    rbx,rax
    0x27dea0a: mov    rdi,rbx
    0x27dea0d: call   1f43d80 <GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Manager()@plt>
    0x27dea12: mov    rdi,rbx
    0x27dea15: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27dea1a: lea    rdi,[rip+0x73681a]        # 2f1523b <typeinfo name for GameCore::Cache::PlayerImprovements::EventStream::Manager+0x9b>
    0x27dea21: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27dea26: pop    rbx
    0x27dea27: jmp    1ef7a20 <GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27de9e0";
}
// XP2 pending 0x27dea80
void GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27dea80: lea    rdi,[rip+0x1424939]        # 3c033c0 <GameCore::Cache::PlayerInfluenceMap::EventStream::ms_aEventInstances>
    0x27dea87: jmp    1f46320 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27dea80";
}
// XP2 pending 0x27deaa0
const char * GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27deaa0: lea    rax,[rip+0x7367a9]        # 2f15250 <typeinfo name for GameCore::Cache::PlayerImprovements::EventStream::Manager+0xb0>
    0x27deaa7: ret
    */
    throw "TODO: reconstruct 0x27deaa0";
}
// XP2 pending 0x27deab0
void GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27deab0: push   rbp
    0x27deab1: push   r14
    0x27deab3: push   rbx
    0x27deab4: sub    rsp,0x20
    0x27deab8: mov    rbx,rsi
    0x27deabb: lea    r14,[rsp+0x8]
    0x27deac0: mov    rdi,r14
    0x27deac3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27deac8: mov    rdi,rbx
    0x27deacb: mov    rsi,r14
    0x27deace: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27dead3: mov    rdi,rbx
    0x27dead6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27deadb: mov    DWORD PTR [rax],0x914ba068
    0x27deae1: lea    r14,[rip+0x14248d8]        # 3c033c0 <GameCore::Cache::PlayerInfluenceMap::EventStream::ms_aEventInstances>
    0x27deae8: mov    rdi,r14
    0x27deaeb: call   1f13440 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::size() const@plt>
    0x27deaf0: mov    ebp,eax
    0x27deaf2: mov    rdi,rbx
    0x27deaf5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27deafa: mov    DWORD PTR [rax+0x4],ebp
    0x27deafd: mov    rdi,r14
    0x27deb00: call   1eca840 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::capacity() const@plt>
    0x27deb05: mov    ebp,eax
    0x27deb07: mov    rdi,rbx
    0x27deb0a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27deb0f: mov    DWORD PTR [rax+0x8],ebp
    0x27deb12: mov    rdi,r14
    0x27deb15: call   1f56370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::entry_size() const@plt>
    0x27deb1a: mov    ebp,eax
    0x27deb1c: mov    rdi,rbx
    0x27deb1f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27deb24: mov    DWORD PTR [rax+0x14],ebp
    0x27deb27: mov    rdi,r14
    0x27deb2a: call   1fab280 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::max_allocated() const@plt>
    0x27deb2f: mov    ebp,eax
    0x27deb31: mov    rdi,rbx
    0x27deb34: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27deb39: mov    DWORD PTR [rax+0xc],ebp
    0x27deb3c: add    rsp,0x20
    0x27deb40: pop    rbx
    0x27deb41: pop    r14
    0x27deb43: pop    rbp
    0x27deb44: ret
    */
    throw "TODO: reconstruct 0x27deab0";
}
// XP2 pending 0x27dea30
void GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27dea30: push   r14
    0x27dea32: push   rbx
    0x27dea33: sub    rsp,0x38
    0x27dea37: mov    rsi,QWORD PTR [rip+0x13301fa]        # 3b0ec38 <GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::OnPlayerTurnActivated(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1330008>
    0x27dea3e: lea    r14,[rsp+0x20]
    0x27dea43: mov    rdi,r14
    0x27dea46: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27dea4b: mov    rsi,QWORD PTR [rip+0x132db1e]        # 3b0c570 <GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::OnPlayerInfluenceMapCacheUpdate(GameCore::Events::CacheEventData const&)+0x132d8e0>
    0x27dea52: lea    rbx,[rsp+0x8]
    0x27dea57: mov    rdi,rbx
    0x27dea5a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27dea5f: mov    edi,0x8953f126
    0x27dea64: mov    rsi,r14
    0x27dea67: mov    rdx,rbx
    0x27dea6a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27dea6f: add    rsp,0x38
    0x27dea73: pop    rbx
    0x27dea74: pop    r14
    0x27dea76: ret
    */
    throw "TODO: reconstruct 0x27dea30";
}
// XP2 pending 0x27dea90
void GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27dea90: ret
    */
    throw "TODO: reconstruct 0x27dea90";
}
// XP2 pending 0x27dec30
void GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::OnPlayerTurnActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27dec30: push   rbp
    0x27dec31: push   r15
    0x27dec33: push   r14
    0x27dec35: push   rbx
    0x27dec36: push   rax
    0x27dec37: mov    r14d,edi
    0x27dec3a: mov    edi,DWORD PTR [rsi+0x50]
    0x27dec3d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27dec42: xor    esi,esi
    0x27dec44: mov    rdi,rax
    0x27dec47: call   1ea55f0 <GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27dec4c: mov    ebp,eax
    0x27dec4e: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27dec53: mov    rbx,rax
    0x27dec56: mov    rax,QWORD PTR [rbx]
    0x27dec59: mov    r15,QWORD PTR [rax+0xb8]
    0x27dec60: mov    rdi,rsp
    0x27dec63: mov    esi,0x914ba068
    0x27dec68: mov    edx,ebp
    0x27dec6a: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27dec6f: mov    rdx,QWORD PTR [rsp]
    0x27dec73: mov    rdi,rbx
    0x27dec76: mov    esi,r14d
    0x27dec79: call   r15
    0x27dec7c: add    rsp,0x8
    0x27dec80: pop    rbx
    0x27dec81: pop    r14
    0x27dec83: pop    r15
    0x27dec85: pop    rbp
    0x27dec86: ret
    */
    throw "TODO: reconstruct 0x27dec30";
}
// XP2 pending 0x27dec90
void GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::OnPlayerInfluenceMapCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27dec90: cmp    DWORD PTR [rdi+0x8],0x914ba068
    0x27dec97: jne    27deca1
    0x27dec99: mov    edi,DWORD PTR [rdi+0xc]
    0x27dec9c: jmp    1fad660 <GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::Process(unsigned int)@plt>
    0x27deca1: ret
    */
    throw "TODO: reconstruct 0x27dec90";
}
#endif // XP2 scaffold
