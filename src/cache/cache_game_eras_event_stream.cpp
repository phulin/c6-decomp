
#if 0 // XP2 scaffold
// GameCore::Cache::GameEras::EventStream::Entry
// XP2 pending 0x274dca0
GameCore::Cache::GameEras::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x274dca0: jmp    1fa7a30 <GameCore::Cache::Game::Eras::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x274dca0";
}
// XP2 pending 0x274e660
GameCore::Cache::GameEras::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x274e660: jmp    1f3b3e0 <GameCore::Cache::Game::Eras::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x274e660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameEras::EventStream::Manager
// XP2 pending 0x274d700
GameCore::Cache::GameEras::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x274d700: push   rbx
    0x274d701: mov    rbx,rdi
    0x274d704: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x274d709: mov    rax,QWORD PTR [rip+0x13bb9f8]        # 3b09108 <vtable for GameCore::Cache::GameEras::EventStream::Manager+0x536c8>
    0x274d710: add    rax,0x10
    0x274d714: mov    QWORD PTR [rbx],rax
    0x274d717: pop    rbx
    0x274d718: ret
    */
    throw "TODO: reconstruct 0x274d700";
}
// XP2 pending 0x274d360
uint GameCore::Cache::GameEras::EventStream::Manager::Add(const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    /* XP2 assembly
    0x274d360: push   rbp
    0x274d361: push   rbx
    0x274d362: push   rax
    0x274d363: lea    rbx,[rip+0x14b4ed6]        # 3c02240 <GameCore::Cache::GameEras::EventStream::ms_aEventInstances>
    0x274d36a: mov    rdi,rbx
    0x274d36d: call   1f5b8c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::Alloc()@plt>
    0x274d372: mov    ebp,eax
    0x274d374: mov    rdi,rbx
    0x274d377: mov    esi,ebp
    0x274d379: call   1e4a4b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::operator[](unsigned int)@plt>
    0x274d37e: mov    rbx,rax
    0x274d381: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x274d386: mov    edx,0x1
    0x274d38b: mov    rdi,rax
    0x274d38e: mov    rsi,rbx
    0x274d391: call   1fa7a20 <GameCore::Cache::Game::Eras::Fill(GameCore::Game::Eras const*, GameCore::Cache::Game::Eras::Values&, bool)@plt>
    0x274d396: mov    eax,ebp
    0x274d398: add    rsp,0x8
    0x274d39c: pop    rbx
    0x274d39d: pop    rbp
    0x274d39e: ret
    */
    throw "TODO: reconstruct 0x274d360";
}
// XP2 pending 0x274d3a0
void GameCore::Cache::GameEras::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x274d3a0: push   r14
    0x274d3a2: push   rbx
    0x274d3a3: push   rax
    0x274d3a4: mov    ebx,edi
    0x274d3a6: lea    rdi,[rip+0x14b4e93]        # 3c02240 <GameCore::Cache::GameEras::EventStream::ms_aEventInstances>
    0x274d3ad: mov    esi,ebx
    0x274d3af: call   1e3cba0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::is_element_valid(unsigned int) const@plt>
    0x274d3b4: test   al,al
    0x274d3b6: je     274d3ef
    0x274d3b8: lea    rdi,[rip+0x14b4e81]        # 3c02240 <GameCore::Cache::GameEras::EventStream::ms_aEventInstances>
    0x274d3bf: mov    esi,ebx
    0x274d3c1: call   1e4a4b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::operator[](unsigned int)@plt>
    0x274d3c6: mov    r14,rax
    0x274d3c9: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x274d3ce: mov    rdi,rax
    0x274d3d1: call   1ec74b0 <GameCore::Cache::Game::Instance::EditEras()@plt>
    0x274d3d6: mov    rdi,rax
    0x274d3d9: mov    rsi,r14
    0x274d3dc: call   1ede480 <GameCore::Cache::Game::Eras::Update(GameCore::Cache::GameEras::EventStream::Entry const&)@plt>
    0x274d3e1: mov    edi,ebx
    0x274d3e3: add    rsp,0x8
    0x274d3e7: pop    rbx
    0x274d3e8: pop    r14
    0x274d3ea: jmp    1ef6640 <GameCore::Cache::GameEras::EventStream::Manager::Destroy(unsigned int)@plt>
    0x274d3ef: add    rsp,0x8
    0x274d3f3: pop    rbx
    0x274d3f4: pop    r14
    0x274d3f6: ret
    */
    throw "TODO: reconstruct 0x274d3a0";
}
// XP2 pending 0x274d400
void GameCore::Cache::GameEras::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x274d400: mov    eax,edi
    0x274d402: lea    rdi,[rip+0x14b4e37]        # 3c02240 <GameCore::Cache::GameEras::EventStream::ms_aEventInstances>
    0x274d409: mov    esi,eax
    0x274d40b: jmp    1e42b40 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x274d400";
}
// XP2 pending 0x274d410
void GameCore::Cache::GameEras::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x274d410: lea    rdi,[rip+0x14b4e29]        # 3c02240 <GameCore::Cache::GameEras::EventStream::ms_aEventInstances>
    0x274d417: jmp    1e89770 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::clear()@plt>
    */
    throw "TODO: reconstruct 0x274d410";
}
// XP2 pending 0x274d0d0
void GameCore::Cache::GameEras::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x274d0d0: push   rbx
    0x274d0d1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x274d0d6: lea    rdx,[rip+0x7bb8e8]        # 2f089c5 <typeinfo name for GameCore::Cache::Game::Economic::EventStream::Manager+0x35>
    0x274d0dd: mov    edi,0x8
    0x274d0e2: mov    ecx,0x1e
    0x274d0e7: mov    r8d,0x33
    0x274d0ed: xor    r9d,r9d
    0x274d0f0: mov    esi,eax
    0x274d0f2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x274d0f7: mov    rbx,rax
    0x274d0fa: mov    rdi,rbx
    0x274d0fd: call   1edc900 <GameCore::Cache::GameEras::EventStream::Manager::Manager()@plt>
    0x274d102: mov    rdi,rbx
    0x274d105: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x274d10a: lea    rdi,[rip+0x7bb90a]        # 2f08a1b <typeinfo name for GameCore::Cache::Game::Economic::EventStream::Manager+0x8b>
    0x274d111: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x274d116: pop    rbx
    0x274d117: jmp    1f6ef50 <GameCore::Cache::GameEras::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x274d0d0";
}
// XP2 pending 0x274d290
void GameCore::Cache::GameEras::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x274d290: lea    rdi,[rip+0x14b4fa9]        # 3c02240 <GameCore::Cache::GameEras::EventStream::ms_aEventInstances>
    0x274d297: jmp    1e01660 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x274d290";
}
// XP2 pending 0x274d2b0
const char * GameCore::Cache::GameEras::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x274d2b0: lea    rax,[rip+0x7c10d4]        # 2f0e38b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xb6b>
    0x274d2b7: ret
    */
    throw "TODO: reconstruct 0x274d2b0";
}
// XP2 pending 0x274d2c0
void GameCore::Cache::GameEras::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x274d2c0: push   rbp
    0x274d2c1: push   r14
    0x274d2c3: push   rbx
    0x274d2c4: sub    rsp,0x20
    0x274d2c8: mov    rbx,rsi
    0x274d2cb: lea    r14,[rsp+0x8]
    0x274d2d0: mov    rdi,r14
    0x274d2d3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x274d2d8: mov    rdi,rbx
    0x274d2db: mov    rsi,r14
    0x274d2de: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x274d2e3: mov    rdi,rbx
    0x274d2e6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274d2eb: mov    DWORD PTR [rax],0x5ecabc4b
    0x274d2f1: lea    r14,[rip+0x14b4f48]        # 3c02240 <GameCore::Cache::GameEras::EventStream::ms_aEventInstances>
    0x274d2f8: mov    rdi,r14
    0x274d2fb: call   1f3f490 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::size() const@plt>
    0x274d300: mov    ebp,eax
    0x274d302: mov    rdi,rbx
    0x274d305: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274d30a: mov    DWORD PTR [rax+0x4],ebp
    0x274d30d: mov    rdi,r14
    0x274d310: call   1e869d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::capacity() const@plt>
    0x274d315: mov    ebp,eax
    0x274d317: mov    rdi,rbx
    0x274d31a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274d31f: mov    DWORD PTR [rax+0x8],ebp
    0x274d322: mov    rdi,r14
    0x274d325: call   1e778b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::entry_size() const@plt>
    0x274d32a: mov    ebp,eax
    0x274d32c: mov    rdi,rbx
    0x274d32f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274d334: mov    DWORD PTR [rax+0x14],ebp
    0x274d337: mov    rdi,r14
    0x274d33a: call   1e55370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::max_allocated() const@plt>
    0x274d33f: mov    ebp,eax
    0x274d341: mov    rdi,rbx
    0x274d344: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274d349: mov    DWORD PTR [rax+0xc],ebp
    0x274d34c: add    rsp,0x20
    0x274d350: pop    rbx
    0x274d351: pop    r14
    0x274d353: pop    rbp
    0x274d354: ret
    */
    throw "TODO: reconstruct 0x274d2c0";
}
// XP2 pending 0x274d120
void GameCore::Cache::GameEras::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x274d120: push   r15
    0x274d122: push   r14
    0x274d124: push   r12
    0x274d126: push   rbx
    0x274d127: sub    rsp,0x128
    0x274d12e: mov    rsi,QWORD PTR [rip+0x13d1683]        # 3b1e7b8 <GameCore::Cache::GameEras::EventStream::Manager::OnGameEraChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13d1398>
    0x274d135: lea    r15,[rsp+0x110]
    0x274d13d: mov    rdi,r15
    0x274d140: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274d145: mov    r14,QWORD PTR [rip+0x13c7454]        # 3b145a0 <GameCore::Cache::GameEras::EventStream::Manager::OnGameErasCacheUpdate(GameCore::Events::CacheEventData const&)+0x13c7120>
    0x274d14c: lea    rbx,[rsp+0xf8]
    0x274d154: mov    rdi,rbx
    0x274d157: mov    rsi,r14
    0x274d15a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274d15f: mov    edi,0xf50673b7
    0x274d164: mov    rsi,r15
    0x274d167: mov    rdx,rbx
    0x274d16a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274d16f: mov    r15,QWORD PTR [rip+0x13c6c72]        # 3b13de8 <GameCore::Cache::GameEras::EventStream::Manager::OnPlayerAgeChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13c6948>
    0x274d176: lea    r12,[rsp+0xe0]
    0x274d17e: mov    rdi,r12
    0x274d181: mov    rsi,r15
    0x274d184: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274d189: lea    rbx,[rsp+0xc8]
    0x274d191: mov    rdi,rbx
    0x274d194: mov    rsi,r14
    0x274d197: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274d19c: mov    edi,0x2c333ac8
    0x274d1a1: mov    rsi,r12
    0x274d1a4: mov    rdx,rbx
    0x274d1a7: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274d1ac: lea    r12,[rsp+0xb0]
    0x274d1b4: mov    rdi,r12
    0x274d1b7: mov    rsi,r15
    0x274d1ba: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274d1bf: lea    rbx,[rsp+0x98]
    0x274d1c7: mov    rdi,rbx
    0x274d1ca: mov    rsi,r14
    0x274d1cd: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274d1d2: mov    edi,0xa7e78c7a
    0x274d1d7: mov    rsi,r12
    0x274d1da: mov    rdx,rbx
    0x274d1dd: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274d1e2: mov    rsi,QWORD PTR [rip+0x13c0137]        # 3b0d320 <GameCore::Cache::GameEras::EventStream::Manager::OnPlayerEraScoreChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13bfe20>
    0x274d1e9: lea    r15,[rsp+0x80]
    0x274d1f1: mov    rdi,r15
    0x274d1f4: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274d1f9: lea    rbx,[rsp+0x68]
    0x274d1fe: mov    rdi,rbx
    0x274d201: mov    rsi,r14
    0x274d204: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274d209: mov    edi,0x788b7534
    0x274d20e: mov    rsi,r15
    0x274d211: mov    rdx,rbx
    0x274d214: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274d219: mov    rsi,QWORD PTR [rip+0x13bc0a0]        # 3b092c0 <GameCore::Cache::GameEras::EventStream::Manager::PlayerEraTransitionBegins(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13bbd60>
    0x274d220: lea    r15,[rsp+0x50]
    0x274d225: mov    rdi,r15
    0x274d228: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274d22d: lea    rbx,[rsp+0x38]
    0x274d232: mov    rdi,rbx
    0x274d235: mov    rsi,r14
    0x274d238: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274d23d: mov    edi,0xa47d34e3
    0x274d242: mov    rsi,r15
    0x274d245: mov    rdx,rbx
    0x274d248: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274d24d: mov    rsi,QWORD PTR [rip+0x13c92f4]        # 3b16548 <GameCore::Cache::GameEras::EventStream::Manager::OnTurnBegin(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13c8f88>
    0x274d254: lea    r15,[rsp+0x20]
    0x274d259: mov    rdi,r15
    0x274d25c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274d261: lea    rbx,[rsp+0x8]
    0x274d266: mov    rdi,rbx
    0x274d269: mov    rsi,r14
    0x274d26c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274d271: mov    edi,0x21535587
    0x274d276: mov    rsi,r15
    0x274d279: mov    rdx,rbx
    0x274d27c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274d281: add    rsp,0x128
    0x274d288: pop    rbx
    0x274d289: pop    r12
    0x274d28b: pop    r14
    0x274d28d: pop    r15
    0x274d28f: ret
    */
    throw "TODO: reconstruct 0x274d120";
}
// XP2 pending 0x274d2a0
void GameCore::Cache::GameEras::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x274d2a0: ret
    */
    throw "TODO: reconstruct 0x274d2a0";
}
// XP2 pending 0x274d420
void GameCore::Cache::GameEras::EventStream::Manager::OnGameEraChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x274d420: push   rbp
    0x274d421: push   r15
    0x274d423: push   r14
    0x274d425: push   rbx
    0x274d426: push   rax
    0x274d427: mov    r14d,edi
    0x274d42a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x274d42f: xor    esi,esi
    0x274d431: call   1f23460 <GameCore::Cache::GameEras::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x274d436: mov    ebp,eax
    0x274d438: cmp    ebp,0xffffffff
    0x274d43b: je     274d46b
    0x274d43d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x274d442: mov    rbx,rax
    0x274d445: mov    rax,QWORD PTR [rbx]
    0x274d448: mov    r15,QWORD PTR [rax+0xb8]
    0x274d44f: mov    rdi,rsp
    0x274d452: mov    esi,0x5ecabc4b
    0x274d457: mov    edx,ebp
    0x274d459: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x274d45e: mov    rdx,QWORD PTR [rsp]
    0x274d462: mov    rdi,rbx
    0x274d465: mov    esi,r14d
    0x274d468: call   r15
    0x274d46b: add    rsp,0x8
    0x274d46f: pop    rbx
    0x274d470: pop    r14
    0x274d472: pop    r15
    0x274d474: pop    rbp
    0x274d475: ret
    */
    throw "TODO: reconstruct 0x274d420";
}
// XP2 pending 0x274d4a0
void GameCore::Cache::GameEras::EventStream::Manager::OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x274d4a0: push   rbp
    0x274d4a1: push   r15
    0x274d4a3: push   r14
    0x274d4a5: push   rbx
    0x274d4a6: push   rax
    0x274d4a7: mov    r14d,edi
    0x274d4aa: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x274d4af: xor    esi,esi
    0x274d4b1: call   1f23460 <GameCore::Cache::GameEras::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x274d4b6: mov    ebp,eax
    0x274d4b8: cmp    ebp,0xffffffff
    0x274d4bb: je     274d4eb
    0x274d4bd: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x274d4c2: mov    rbx,rax
    0x274d4c5: mov    rax,QWORD PTR [rbx]
    0x274d4c8: mov    r15,QWORD PTR [rax+0xb8]
    0x274d4cf: mov    rdi,rsp
    0x274d4d2: mov    esi,0x5ecabc4b
    0x274d4d7: mov    edx,ebp
    0x274d4d9: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x274d4de: mov    rdx,QWORD PTR [rsp]
    0x274d4e2: mov    rdi,rbx
    0x274d4e5: mov    esi,r14d
    0x274d4e8: call   r15
    0x274d4eb: add    rsp,0x8
    0x274d4ef: pop    rbx
    0x274d4f0: pop    r14
    0x274d4f2: pop    r15
    0x274d4f4: pop    rbp
    0x274d4f5: ret
    */
    throw "TODO: reconstruct 0x274d4a0";
}
// XP2 pending 0x274d620
void GameCore::Cache::GameEras::EventStream::Manager::OnPlayerDarkAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x274d620: push   rbp
    0x274d621: push   r15
    0x274d623: push   r14
    0x274d625: push   rbx
    0x274d626: push   rax
    0x274d627: mov    r14d,edi
    0x274d62a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x274d62f: xor    esi,esi
    0x274d631: call   1f23460 <GameCore::Cache::GameEras::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x274d636: mov    ebp,eax
    0x274d638: cmp    ebp,0xffffffff
    0x274d63b: je     274d66b
    0x274d63d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x274d642: mov    rbx,rax
    0x274d645: mov    rax,QWORD PTR [rbx]
    0x274d648: mov    r15,QWORD PTR [rax+0xb8]
    0x274d64f: mov    rdi,rsp
    0x274d652: mov    esi,0x5ecabc4b
    0x274d657: mov    edx,ebp
    0x274d659: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x274d65e: mov    rdx,QWORD PTR [rsp]
    0x274d662: mov    rdi,rbx
    0x274d665: mov    esi,r14d
    0x274d668: call   r15
    0x274d66b: add    rsp,0x8
    0x274d66f: pop    rbx
    0x274d670: pop    r14
    0x274d672: pop    r15
    0x274d674: pop    rbp
    0x274d675: ret
    */
    throw "TODO: reconstruct 0x274d620";
}
// XP2 pending 0x274d500
void GameCore::Cache::GameEras::EventStream::Manager::OnPlayerEraScoreChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x274d500: push   rbp
    0x274d501: push   r15
    0x274d503: push   r14
    0x274d505: push   rbx
    0x274d506: push   rax
    0x274d507: mov    r14d,edi
    0x274d50a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x274d50f: xor    esi,esi
    0x274d511: call   1f23460 <GameCore::Cache::GameEras::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x274d516: mov    ebp,eax
    0x274d518: cmp    ebp,0xffffffff
    0x274d51b: je     274d54b
    0x274d51d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x274d522: mov    rbx,rax
    0x274d525: mov    rax,QWORD PTR [rbx]
    0x274d528: mov    r15,QWORD PTR [rax+0xb8]
    0x274d52f: mov    rdi,rsp
    0x274d532: mov    esi,0x5ecabc4b
    0x274d537: mov    edx,ebp
    0x274d539: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x274d53e: mov    rdx,QWORD PTR [rsp]
    0x274d542: mov    rdi,rbx
    0x274d545: mov    esi,r14d
    0x274d548: call   r15
    0x274d54b: add    rsp,0x8
    0x274d54f: pop    rbx
    0x274d550: pop    r14
    0x274d552: pop    r15
    0x274d554: pop    rbp
    0x274d555: ret
    */
    throw "TODO: reconstruct 0x274d500";
}
// XP2 pending 0x274d560
void GameCore::Cache::GameEras::EventStream::Manager::PlayerEraTransitionBegins(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x274d560: push   rbp
    0x274d561: push   r15
    0x274d563: push   r14
    0x274d565: push   rbx
    0x274d566: push   rax
    0x274d567: mov    r14d,edi
    0x274d56a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x274d56f: xor    esi,esi
    0x274d571: call   1f23460 <GameCore::Cache::GameEras::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x274d576: mov    ebp,eax
    0x274d578: cmp    ebp,0xffffffff
    0x274d57b: je     274d5ab
    0x274d57d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x274d582: mov    rbx,rax
    0x274d585: mov    rax,QWORD PTR [rbx]
    0x274d588: mov    r15,QWORD PTR [rax+0xb8]
    0x274d58f: mov    rdi,rsp
    0x274d592: mov    esi,0x5ecabc4b
    0x274d597: mov    edx,ebp
    0x274d599: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x274d59e: mov    rdx,QWORD PTR [rsp]
    0x274d5a2: mov    rdi,rbx
    0x274d5a5: mov    esi,r14d
    0x274d5a8: call   r15
    0x274d5ab: add    rsp,0x8
    0x274d5af: pop    rbx
    0x274d5b0: pop    r14
    0x274d5b2: pop    r15
    0x274d5b4: pop    rbp
    0x274d5b5: ret
    */
    throw "TODO: reconstruct 0x274d560";
}
// XP2 pending 0x274d5c0
void GameCore::Cache::GameEras::EventStream::Manager::OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x274d5c0: push   rbp
    0x274d5c1: push   r15
    0x274d5c3: push   r14
    0x274d5c5: push   rbx
    0x274d5c6: push   rax
    0x274d5c7: mov    r14d,edi
    0x274d5ca: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x274d5cf: xor    esi,esi
    0x274d5d1: call   1f23460 <GameCore::Cache::GameEras::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x274d5d6: mov    ebp,eax
    0x274d5d8: cmp    ebp,0xffffffff
    0x274d5db: je     274d60b
    0x274d5dd: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x274d5e2: mov    rbx,rax
    0x274d5e5: mov    rax,QWORD PTR [rbx]
    0x274d5e8: mov    r15,QWORD PTR [rax+0xb8]
    0x274d5ef: mov    rdi,rsp
    0x274d5f2: mov    esi,0x5ecabc4b
    0x274d5f7: mov    edx,ebp
    0x274d5f9: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x274d5fe: mov    rdx,QWORD PTR [rsp]
    0x274d602: mov    rdi,rbx
    0x274d605: mov    esi,r14d
    0x274d608: call   r15
    0x274d60b: add    rsp,0x8
    0x274d60f: pop    rbx
    0x274d610: pop    r14
    0x274d612: pop    r15
    0x274d614: pop    rbp
    0x274d615: ret
    */
    throw "TODO: reconstruct 0x274d5c0";
}
// XP2 pending 0x274d480
void GameCore::Cache::GameEras::EventStream::Manager::OnGameErasCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x274d480: cmp    DWORD PTR [rdi+0x8],0x5ecabc4b
    0x274d487: jne    274d491
    0x274d489: mov    edi,DWORD PTR [rdi+0xc]
    0x274d48c: jmp    1fb8070 <GameCore::Cache::GameEras::EventStream::Manager::Process(unsigned int)@plt>
    0x274d491: ret
    */
    throw "TODO: reconstruct 0x274d480";
}
#endif // XP2 scaffold
