
#if 0 // XP2 scaffold
// GameCore::Cache::GameReligion::EventStream::Entry
// XP2 pending 0x2768e20
GameCore::Cache::GameReligion::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x2768e20: jmp    1f89e20 <GameCore::Cache::Game::Religion::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2768e20";
}
// XP2 pending 0x27697e0
GameCore::Cache::GameReligion::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27697e0: jmp    1fb5850 <GameCore::Cache::Game::Religion::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27697e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameReligion::EventStream::Manager
// XP2 pending 0x2768880
GameCore::Cache::GameReligion::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x2768880: push   rbx
    0x2768881: mov    rbx,rdi
    0x2768884: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x2768889: mov    rax,QWORD PTR [rip+0x13a0ea8]        # 3b09738 <vtable for GameCore::Cache::GameReligion::EventStream::Manager+0x53998>
    0x2768890: add    rax,0x10
    0x2768894: mov    QWORD PTR [rbx],rax
    0x2768897: pop    rbx
    0x2768898: ret
    */
    throw "TODO: reconstruct 0x2768880";
}
// XP2 pending 0x27686c0
uint GameCore::Cache::GameReligion::EventStream::Manager::Add(const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    /* XP2 assembly
    0x27686c0: push   rbp
    0x27686c1: push   rbx
    0x27686c2: push   rax
    0x27686c3: lea    rbx,[rip+0x149a136]        # 3c02800 <GameCore::Cache::GameReligion::EventStream::ms_aEventInstances>
    0x27686ca: mov    rdi,rbx
    0x27686cd: call   1e072e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::Alloc()@plt>
    0x27686d2: mov    ebp,eax
    0x27686d4: mov    rdi,rbx
    0x27686d7: mov    esi,ebp
    0x27686d9: call   1fa8bd0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::operator[](unsigned int)@plt>
    0x27686de: mov    rbx,rax
    0x27686e1: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x27686e6: mov    edx,0x1
    0x27686eb: mov    rdi,rax
    0x27686ee: mov    rsi,rbx
    0x27686f1: call   1eb42e0 <GameCore::Cache::Game::Religion::Fill(GameCore::Game::Religion const*, GameCore::Cache::Game::Religion::Values&, bool)@plt>
    0x27686f6: mov    eax,ebp
    0x27686f8: add    rsp,0x8
    0x27686fc: pop    rbx
    0x27686fd: pop    rbp
    0x27686fe: ret
    */
    throw "TODO: reconstruct 0x27686c0";
}
// XP2 pending 0x2768700
void GameCore::Cache::GameReligion::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x2768700: push   r14
    0x2768702: push   rbx
    0x2768703: push   rax
    0x2768704: mov    ebx,edi
    0x2768706: lea    rdi,[rip+0x149a0f3]        # 3c02800 <GameCore::Cache::GameReligion::EventStream::ms_aEventInstances>
    0x276870d: mov    esi,ebx
    0x276870f: call   1f6ef30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x2768714: test   al,al
    0x2768716: je     276874f
    0x2768718: lea    rdi,[rip+0x149a0e1]        # 3c02800 <GameCore::Cache::GameReligion::EventStream::ms_aEventInstances>
    0x276871f: mov    esi,ebx
    0x2768721: call   1fa8bd0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::operator[](unsigned int)@plt>
    0x2768726: mov    r14,rax
    0x2768729: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x276872e: mov    rdi,rax
    0x2768731: call   1e380a0 <GameCore::Cache::Game::Instance::EditReligion()@plt>
    0x2768736: mov    rdi,rax
    0x2768739: mov    rsi,r14
    0x276873c: call   1e284d0 <GameCore::Cache::Game::Religion::Update(eastl::vector<GameCore::GameReligion::Reflection::ReligionEntry1, eastl::allocator> const&)@plt>
    0x2768741: mov    edi,ebx
    0x2768743: add    rsp,0x8
    0x2768747: pop    rbx
    0x2768748: pop    r14
    0x276874a: jmp    1e44c20 <GameCore::Cache::GameReligion::EventStream::Manager::Destroy(unsigned int)@plt>
    0x276874f: add    rsp,0x8
    0x2768753: pop    rbx
    0x2768754: pop    r14
    0x2768756: ret
    */
    throw "TODO: reconstruct 0x2768700";
}
// XP2 pending 0x2768760
void GameCore::Cache::GameReligion::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x2768760: mov    eax,edi
    0x2768762: lea    rdi,[rip+0x149a097]        # 3c02800 <GameCore::Cache::GameReligion::EventStream::ms_aEventInstances>
    0x2768769: mov    esi,eax
    0x276876b: jmp    1e2fcb0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2768760";
}
// XP2 pending 0x2768770
void GameCore::Cache::GameReligion::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x2768770: lea    rdi,[rip+0x149a089]        # 3c02800 <GameCore::Cache::GameReligion::EventStream::ms_aEventInstances>
    0x2768777: jmp    1ecf380 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2768770";
}
// XP2 pending 0x27684e0
void GameCore::Cache::GameReligion::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27684e0: push   rbx
    0x27684e1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27684e6: lea    rdx,[rip+0x7a0b5d]        # 2f0904a <typeinfo name for GameCore::Cache::GameNationalParks::EventStream::Manager+0x3a>
    0x27684ed: mov    edi,0x8
    0x27684f2: mov    ecx,0x1e
    0x27684f7: mov    r8d,0x33
    0x27684fd: xor    r9d,r9d
    0x2768500: mov    esi,eax
    0x2768502: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2768507: mov    rbx,rax
    0x276850a: mov    rdi,rbx
    0x276850d: call   1f0ced0 <GameCore::Cache::GameReligion::EventStream::Manager::Manager()@plt>
    0x2768512: mov    rdi,rbx
    0x2768515: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x276851a: lea    rdi,[rip+0x7a0b83]        # 2f090a4 <typeinfo name for GameCore::Cache::GameNationalParks::EventStream::Manager+0x94>
    0x2768521: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x2768526: pop    rbx
    0x2768527: jmp    1e18910 <GameCore::Cache::GameReligion::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27684e0";
}
// XP2 pending 0x27685f0
void GameCore::Cache::GameReligion::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27685f0: lea    rdi,[rip+0x149a209]        # 3c02800 <GameCore::Cache::GameReligion::EventStream::ms_aEventInstances>
    0x27685f7: jmp    1f9aec0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27685f0";
}
// XP2 pending 0x2768610
const char * GameCore::Cache::GameReligion::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x2768610: lea    rax,[rip+0x7a4d4b]        # 2f0d362 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x512>
    0x2768617: ret
    */
    throw "TODO: reconstruct 0x2768610";
}
// XP2 pending 0x2768620
void GameCore::Cache::GameReligion::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2768620: push   rbp
    0x2768621: push   r14
    0x2768623: push   rbx
    0x2768624: sub    rsp,0x20
    0x2768628: mov    rbx,rsi
    0x276862b: lea    r14,[rsp+0x8]
    0x2768630: mov    rdi,r14
    0x2768633: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2768638: mov    rdi,rbx
    0x276863b: mov    rsi,r14
    0x276863e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2768643: mov    rdi,rbx
    0x2768646: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x276864b: mov    DWORD PTR [rax],0xe0537466
    0x2768651: lea    r14,[rip+0x149a1a8]        # 3c02800 <GameCore::Cache::GameReligion::EventStream::ms_aEventInstances>
    0x2768658: mov    rdi,r14
    0x276865b: call   1f924c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::size() const@plt>
    0x2768660: mov    ebp,eax
    0x2768662: mov    rdi,rbx
    0x2768665: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x276866a: mov    DWORD PTR [rax+0x4],ebp
    0x276866d: mov    rdi,r14
    0x2768670: call   1e99850 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::capacity() const@plt>
    0x2768675: mov    ebp,eax
    0x2768677: mov    rdi,rbx
    0x276867a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x276867f: mov    DWORD PTR [rax+0x8],ebp
    0x2768682: mov    rdi,r14
    0x2768685: call   1e05350 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::entry_size() const@plt>
    0x276868a: mov    ebp,eax
    0x276868c: mov    rdi,rbx
    0x276868f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2768694: mov    DWORD PTR [rax+0x14],ebp
    0x2768697: mov    rdi,r14
    0x276869a: call   1f21b80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::max_allocated() const@plt>
    0x276869f: mov    ebp,eax
    0x27686a1: mov    rdi,rbx
    0x27686a4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27686a9: mov    DWORD PTR [rax+0xc],ebp
    0x27686ac: add    rsp,0x20
    0x27686b0: pop    rbx
    0x27686b1: pop    r14
    0x27686b3: pop    rbp
    0x27686b4: ret
    */
    throw "TODO: reconstruct 0x2768620";
}
// XP2 pending 0x2768530
void GameCore::Cache::GameReligion::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x2768530: push   r15
    0x2768532: push   r14
    0x2768534: push   r12
    0x2768536: push   rbx
    0x2768537: sub    rsp,0x98
    0x276853e: mov    r14,QWORD PTR [rip+0x13b69c3]        # 3b1ef08 <GameCore::Cache::GameReligion::EventStream::Manager::OnReligionChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13b6788>
    0x2768545: lea    r12,[rsp+0x80]
    0x276854d: mov    rdi,r12
    0x2768550: mov    rsi,r14
    0x2768553: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2768558: mov    r15,QWORD PTR [rip+0x13b30b1]        # 3b1b610 <GameCore::Cache::GameReligion::EventStream::Manager::OnGameReligionCacheUpdate(GameCore::Events::CacheEventData const&)+0x13b2e30>
    0x276855f: lea    rbx,[rsp+0x68]
    0x2768564: mov    rdi,rbx
    0x2768567: mov    rsi,r15
    0x276856a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x276856f: mov    edi,0x565abe26
    0x2768574: mov    rsi,r12
    0x2768577: mov    rdx,rbx
    0x276857a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x276857f: lea    r12,[rsp+0x50]
    0x2768584: mov    rdi,r12
    0x2768587: mov    rsi,r14
    0x276858a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x276858f: lea    rbx,[rsp+0x38]
    0x2768594: mov    rdi,rbx
    0x2768597: mov    rsi,r15
    0x276859a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x276859f: mov    edi,0x314df199
    0x27685a4: mov    rsi,r12
    0x27685a7: mov    rdx,rbx
    0x27685aa: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27685af: lea    r12,[rsp+0x20]
    0x27685b4: mov    rdi,r12
    0x27685b7: mov    rsi,r14
    0x27685ba: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27685bf: lea    rbx,[rsp+0x8]
    0x27685c4: mov    rdi,rbx
    0x27685c7: mov    rsi,r15
    0x27685ca: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27685cf: mov    edi,0x486d648e
    0x27685d4: mov    rsi,r12
    0x27685d7: mov    rdx,rbx
    0x27685da: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27685df: add    rsp,0x98
    0x27685e6: pop    rbx
    0x27685e7: pop    r12
    0x27685e9: pop    r14
    0x27685eb: pop    r15
    0x27685ed: ret
    */
    throw "TODO: reconstruct 0x2768530";
}
// XP2 pending 0x2768600
void GameCore::Cache::GameReligion::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x2768600: ret
    */
    throw "TODO: reconstruct 0x2768600";
}
// XP2 pending 0x2768780
void GameCore::Cache::GameReligion::EventStream::Manager::OnReligionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2768780: push   rbp
    0x2768781: push   r15
    0x2768783: push   r14
    0x2768785: push   rbx
    0x2768786: push   rax
    0x2768787: mov    r14d,edi
    0x276878a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x276878f: xor    esi,esi
    0x2768791: call   1e04da0 <GameCore::Cache::GameReligion::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x2768796: mov    ebp,eax
    0x2768798: cmp    ebp,0xffffffff
    0x276879b: je     27687cb
    0x276879d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27687a2: mov    rbx,rax
    0x27687a5: mov    rax,QWORD PTR [rbx]
    0x27687a8: mov    r15,QWORD PTR [rax+0xb8]
    0x27687af: mov    rdi,rsp
    0x27687b2: mov    esi,0xe0537466
    0x27687b7: mov    edx,ebp
    0x27687b9: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27687be: mov    rdx,QWORD PTR [rsp]
    0x27687c2: mov    rdi,rbx
    0x27687c5: mov    esi,r14d
    0x27687c8: call   r15
    0x27687cb: add    rsp,0x8
    0x27687cf: pop    rbx
    0x27687d0: pop    r14
    0x27687d2: pop    r15
    0x27687d4: pop    rbp
    0x27687d5: ret
    */
    throw "TODO: reconstruct 0x2768780";
}
// XP2 pending 0x27687e0
void GameCore::Cache::GameReligion::EventStream::Manager::OnGameReligionCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27687e0: cmp    DWORD PTR [rdi+0x8],0xe0537466
    0x27687e7: jne    27687f1
    0x27687e9: mov    edi,DWORD PTR [rdi+0xc]
    0x27687ec: jmp    1e605f0 <GameCore::Cache::GameReligion::EventStream::Manager::Process(unsigned int)@plt>
    0x27687f1: ret
    */
    throw "TODO: reconstruct 0x27687e0";
}
#endif // XP2 scaffold
