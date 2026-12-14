
#if 0 // XP2 scaffold
// GameCore::Cache::GameGreatPeople::EventStream::Entry
// XP2 pending 0x2759a00
GameCore::Cache::GameGreatPeople::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x2759a00: jmp    1e22f40 <GameCore::Cache::Game::GreatPeople::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2759a00";
}
// XP2 pending 0x275a3c0
GameCore::Cache::GameGreatPeople::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x275a3c0: jmp    1e8d0a0 <GameCore::Cache::Game::GreatPeople::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x275a3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameGreatPeople::EventStream::Manager
// XP2 pending 0x2759460
GameCore::Cache::GameGreatPeople::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x2759460: push   rbx
    0x2759461: mov    rbx,rdi
    0x2759464: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x2759469: mov    rax,QWORD PTR [rip+0x13b0ec8]        # 3b0a338 <vtable for GameCore::Cache::GameGreatPeople::EventStream::Manager+0x54788>
    0x2759470: add    rax,0x10
    0x2759474: mov    QWORD PTR [rbx],rax
    0x2759477: pop    rbx
    0x2759478: ret
    */
    throw "TODO: reconstruct 0x2759460";
}
// XP2 pending 0x27592a0
uint GameCore::Cache::GameGreatPeople::EventStream::Manager::Add(const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    /* XP2 assembly
    0x27592a0: push   rbp
    0x27592a1: push   rbx
    0x27592a2: push   rax
    0x27592a3: lea    rbx,[rip+0x14a9246]        # 3c024f0 <GameCore::Cache::GameGreatPeople::EventStream::ms_aEventInstances>
    0x27592aa: mov    rdi,rbx
    0x27592ad: call   1fa31b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::Alloc()@plt>
    0x27592b2: mov    ebp,eax
    0x27592b4: mov    rdi,rbx
    0x27592b7: mov    esi,ebp
    0x27592b9: call   1eccf00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::operator[](unsigned int)@plt>
    0x27592be: mov    rbx,rax
    0x27592c1: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x27592c6: mov    edx,0x1
    0x27592cb: mov    rdi,rax
    0x27592ce: mov    rsi,rbx
    0x27592d1: call   1e80f70 <GameCore::Cache::Game::GreatPeople::Fill(GameCore::Game::GreatPeople const*, GameCore::Cache::Game::GreatPeople::Values&, bool)@plt>
    0x27592d6: mov    eax,ebp
    0x27592d8: add    rsp,0x8
    0x27592dc: pop    rbx
    0x27592dd: pop    rbp
    0x27592de: ret
    */
    throw "TODO: reconstruct 0x27592a0";
}
// XP2 pending 0x27592e0
void GameCore::Cache::GameGreatPeople::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27592e0: push   r14
    0x27592e2: push   rbx
    0x27592e3: push   rax
    0x27592e4: mov    ebx,edi
    0x27592e6: lea    rdi,[rip+0x14a9203]        # 3c024f0 <GameCore::Cache::GameGreatPeople::EventStream::ms_aEventInstances>
    0x27592ed: mov    esi,ebx
    0x27592ef: call   1f391f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::is_element_valid(unsigned int) const@plt>
    0x27592f4: test   al,al
    0x27592f6: je     2759333
    0x27592f8: lea    rdi,[rip+0x14a91f1]        # 3c024f0 <GameCore::Cache::GameGreatPeople::EventStream::ms_aEventInstances>
    0x27592ff: mov    esi,ebx
    0x2759301: call   1eccf00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::operator[](unsigned int)@plt>
    0x2759306: mov    r14,rax
    0x2759309: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x275930e: mov    rdi,rax
    0x2759311: call   1e9ee70 <GameCore::Cache::Game::Instance::EditGreatPeople()@plt>
    0x2759316: lea    rdx,[r14+0x20]
    0x275931a: mov    rdi,rax
    0x275931d: mov    rsi,r14
    0x2759320: call   1e75a20 <GameCore::Cache::Game::GreatPeople::Update(eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator> const&, eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator> const&)@plt>
    0x2759325: mov    edi,ebx
    0x2759327: add    rsp,0x8
    0x275932b: pop    rbx
    0x275932c: pop    r14
    0x275932e: jmp    1f55160 <GameCore::Cache::GameGreatPeople::EventStream::Manager::Destroy(unsigned int)@plt>
    0x2759333: add    rsp,0x8
    0x2759337: pop    rbx
    0x2759338: pop    r14
    0x275933a: ret
    */
    throw "TODO: reconstruct 0x27592e0";
}
// XP2 pending 0x2759340
void GameCore::Cache::GameGreatPeople::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x2759340: mov    eax,edi
    0x2759342: lea    rdi,[rip+0x14a91a7]        # 3c024f0 <GameCore::Cache::GameGreatPeople::EventStream::ms_aEventInstances>
    0x2759349: mov    esi,eax
    0x275934b: jmp    1ee4950 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2759340";
}
// XP2 pending 0x2759350
void GameCore::Cache::GameGreatPeople::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x2759350: lea    rdi,[rip+0x14a9199]        # 3c024f0 <GameCore::Cache::GameGreatPeople::EventStream::ms_aEventInstances>
    0x2759357: jmp    1f45760 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2759350";
}
// XP2 pending 0x2759130
void GameCore::Cache::GameGreatPeople::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x2759130: push   rbx
    0x2759131: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2759136: lea    rdx,[rip+0x7afba5]        # 2f08ce2 <typeinfo name for std::__1::default_delete<GameCore::Game::Gossip::TurnVisibility>+0x42>
    0x275913d: mov    edi,0x8
    0x2759142: mov    ecx,0x1e
    0x2759147: mov    r8d,0x33
    0x275914d: xor    r9d,r9d
    0x2759150: mov    esi,eax
    0x2759152: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2759157: mov    rbx,rax
    0x275915a: mov    rdi,rbx
    0x275915d: call   1f8a770 <GameCore::Cache::GameGreatPeople::EventStream::Manager::Manager()@plt>
    0x2759162: mov    rdi,rbx
    0x2759165: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x275916a: lea    rdi,[rip+0x7afbce]        # 2f08d3f <typeinfo name for std::__1::default_delete<GameCore::Game::Gossip::TurnVisibility>+0x9f>
    0x2759171: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x2759176: pop    rbx
    0x2759177: jmp    1f5bdd0 <GameCore::Cache::GameGreatPeople::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x2759130";
}
// XP2 pending 0x27591d0
void GameCore::Cache::GameGreatPeople::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27591d0: lea    rdi,[rip+0x14a9319]        # 3c024f0 <GameCore::Cache::GameGreatPeople::EventStream::ms_aEventInstances>
    0x27591d7: jmp    1e421e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27591d0";
}
// XP2 pending 0x27591f0
const char * GameCore::Cache::GameGreatPeople::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27591f0: lea    rax,[rip+0x7b40e5]        # 2f0d2dc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x48c>
    0x27591f7: ret
    */
    throw "TODO: reconstruct 0x27591f0";
}
// XP2 pending 0x2759200
void GameCore::Cache::GameGreatPeople::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2759200: push   rbp
    0x2759201: push   r14
    0x2759203: push   rbx
    0x2759204: sub    rsp,0x20
    0x2759208: mov    rbx,rsi
    0x275920b: lea    r14,[rsp+0x8]
    0x2759210: mov    rdi,r14
    0x2759213: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2759218: mov    rdi,rbx
    0x275921b: mov    rsi,r14
    0x275921e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2759223: mov    rdi,rbx
    0x2759226: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275922b: mov    DWORD PTR [rax],0xae498b64
    0x2759231: lea    r14,[rip+0x14a92b8]        # 3c024f0 <GameCore::Cache::GameGreatPeople::EventStream::ms_aEventInstances>
    0x2759238: mov    rdi,r14
    0x275923b: call   1e6f490 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::size() const@plt>
    0x2759240: mov    ebp,eax
    0x2759242: mov    rdi,rbx
    0x2759245: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275924a: mov    DWORD PTR [rax+0x4],ebp
    0x275924d: mov    rdi,r14
    0x2759250: call   1f13370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::capacity() const@plt>
    0x2759255: mov    ebp,eax
    0x2759257: mov    rdi,rbx
    0x275925a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x275925f: mov    DWORD PTR [rax+0x8],ebp
    0x2759262: mov    rdi,r14
    0x2759265: call   1f9d950 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::entry_size() const@plt>
    0x275926a: mov    ebp,eax
    0x275926c: mov    rdi,rbx
    0x275926f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2759274: mov    DWORD PTR [rax+0x14],ebp
    0x2759277: mov    rdi,r14
    0x275927a: call   1f9e000 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::max_allocated() const@plt>
    0x275927f: mov    ebp,eax
    0x2759281: mov    rdi,rbx
    0x2759284: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2759289: mov    DWORD PTR [rax+0xc],ebp
    0x275928c: add    rsp,0x20
    0x2759290: pop    rbx
    0x2759291: pop    r14
    0x2759293: pop    rbp
    0x2759294: ret
    */
    throw "TODO: reconstruct 0x2759200";
}
// XP2 pending 0x2759180
void GameCore::Cache::GameGreatPeople::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x2759180: push   r14
    0x2759182: push   rbx
    0x2759183: sub    rsp,0x38
    0x2759187: mov    rsi,QWORD PTR [rip+0x13b76ea]        # 3b10878 <GameCore::Cache::GameGreatPeople::EventStream::Manager::OnGreatPeopleTimelineChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13b7518>
    0x275918e: lea    r14,[rsp+0x20]
    0x2759193: mov    rdi,r14
    0x2759196: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x275919b: mov    rsi,QWORD PTR [rip+0x13b061e]        # 3b097c0 <GameCore::Cache::GameGreatPeople::EventStream::Manager::OnGameGreatPeopleCacheUpdate(GameCore::Events::CacheEventData const&)+0x13b0400>
    0x27591a2: lea    rbx,[rsp+0x8]
    0x27591a7: mov    rdi,rbx
    0x27591aa: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27591af: mov    edi,0x49ebbfc5
    0x27591b4: mov    rsi,r14
    0x27591b7: mov    rdx,rbx
    0x27591ba: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27591bf: add    rsp,0x38
    0x27591c3: pop    rbx
    0x27591c4: pop    r14
    0x27591c6: ret
    */
    throw "TODO: reconstruct 0x2759180";
}
// XP2 pending 0x27591e0
void GameCore::Cache::GameGreatPeople::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27591e0: ret
    */
    throw "TODO: reconstruct 0x27591e0";
}
// XP2 pending 0x2759360
void GameCore::Cache::GameGreatPeople::EventStream::Manager::OnGreatPeopleTimelineChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2759360: push   rbp
    0x2759361: push   r15
    0x2759363: push   r14
    0x2759365: push   rbx
    0x2759366: push   rax
    0x2759367: mov    r14d,edi
    0x275936a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x275936f: xor    esi,esi
    0x2759371: call   1e3c770 <GameCore::Cache::GameGreatPeople::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x2759376: mov    ebp,eax
    0x2759378: cmp    ebp,0xffffffff
    0x275937b: je     27593ab
    0x275937d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2759382: mov    rbx,rax
    0x2759385: mov    rax,QWORD PTR [rbx]
    0x2759388: mov    r15,QWORD PTR [rax+0xb8]
    0x275938f: mov    rdi,rsp
    0x2759392: mov    esi,0xae498b64
    0x2759397: mov    edx,ebp
    0x2759399: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x275939e: mov    rdx,QWORD PTR [rsp]
    0x27593a2: mov    rdi,rbx
    0x27593a5: mov    esi,r14d
    0x27593a8: call   r15
    0x27593ab: add    rsp,0x8
    0x27593af: pop    rbx
    0x27593b0: pop    r14
    0x27593b2: pop    r15
    0x27593b4: pop    rbp
    0x27593b5: ret
    */
    throw "TODO: reconstruct 0x2759360";
}
// XP2 pending 0x27593c0
void GameCore::Cache::GameGreatPeople::EventStream::Manager::OnGameGreatPeopleCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27593c0: cmp    DWORD PTR [rdi+0x8],0xae498b64
    0x27593c7: jne    27593d1
    0x27593c9: mov    edi,DWORD PTR [rdi+0xc]
    0x27593cc: jmp    1f8f880 <GameCore::Cache::GameGreatPeople::EventStream::Manager::Process(unsigned int)@plt>
    0x27593d1: ret
    */
    throw "TODO: reconstruct 0x27593c0";
}
#endif // XP2 scaffold
