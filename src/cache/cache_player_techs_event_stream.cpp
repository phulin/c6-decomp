
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerTechs::EventStream::Entry
// XP2 pending 0x27edcc0
GameCore::Cache::PlayerTechs::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27edcc0: push   rbx
    0x27edcc1: mov    rbx,rdi
    0x27edcc4: lea    rdi,[rbx+0x8]
    0x27edcc8: call   1e60e10 <GameCore::Cache::Player::Techs::Values::Values()@plt>
    0x27edccd: xorps  xmm0,xmm0
    0x27edcd0: movups XMMWORD PTR [rbx+0x100],xmm0
    0x27edcd7: mov    QWORD PTR [rbx+0x110],0x0
    0x27edce2: pop    rbx
    0x27edce3: ret
    */
    throw "TODO: reconstruct 0x27edcc0";
}
// XP2 pending 0x27ee6a0
GameCore::Cache::PlayerTechs::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27ee6a0: push   rbx
    0x27ee6a1: mov    rbx,rdi
    0x27ee6a4: lea    rdi,[rbx+0x100]
    0x27ee6ab: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x27ee6b0: add    rbx,0x8
    0x27ee6b4: mov    rdi,rbx
    0x27ee6b7: pop    rbx
    0x27ee6b8: jmp    1f17be0 <GameCore::Cache::Player::Techs::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27ee6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerTechs::EventStream::Manager
// XP2 pending 0x27ed730
GameCore::Cache::PlayerTechs::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27ed730: push   rbx
    0x27ed731: mov    rbx,rdi
    0x27ed734: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27ed739: mov    rax,QWORD PTR [rip+0x1333068]        # 3b207a8 <vtable for GameCore::Cache::PlayerTechs::EventStream::Manager+0x68468>
    0x27ed740: add    rax,0x10
    0x27ed744: mov    QWORD PTR [rbx],rax
    0x27ed747: pop    rbx
    0x27ed748: ret
    */
    throw "TODO: reconstruct 0x27ed730";
}
// XP2 pending 0x27ed410
uint GameCore::Cache::PlayerTechs::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27ed410: push   rbp
    0x27ed411: push   r15
    0x27ed413: push   r14
    0x27ed415: push   rbx
    0x27ed416: push   rax
    0x27ed417: mov    rbx,rdi
    0x27ed41a: lea    rbp,[rip+0x141619f]        # 3c035c0 <GameCore::Cache::PlayerTechs::EventStream::ms_aEventInstances>
    0x27ed421: mov    rdi,rbp
    0x27ed424: call   1ec3710 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::Alloc()@plt>
    0x27ed429: mov    r14d,eax
    0x27ed42c: mov    rdi,rbp
    0x27ed42f: mov    esi,r14d
    0x27ed432: call   1fb4630 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::operator[](unsigned int)@plt>
    0x27ed437: mov    rbp,rax
    0x27ed43a: mov    rdi,rbx
    0x27ed43d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27ed442: mov    DWORD PTR [rbp+0x0],eax
    0x27ed445: mov    rdi,rbx
    0x27ed448: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x27ed44d: mov    rbx,rax
    0x27ed450: lea    rsi,[rbp+0x8]
    0x27ed454: mov    edx,0x1
    0x27ed459: mov    rdi,rbx
    0x27ed45c: call   1e81d80 <GameCore::Cache::Player::Techs::Fill(GameCore::Player::Techs const*, GameCore::Cache::Player::Techs::Values&, bool)@plt>
    0x27ed461: lea    r15,[rbp+0x100]
    0x27ed468: lea    rsi,[rbp+0x98]
    0x27ed46f: mov    rbp,rsp
    0x27ed472: mov    rdi,rbp
    0x27ed475: call   1f54110 <GameAttribute::Value() const@plt>
    0x27ed47a: mov    rdi,rbx
    0x27ed47d: mov    rsi,r15
    0x27ed480: mov    rdx,rbp
    0x27ed483: call   1f004e0 <GameCore::Cache::Player::Techs::GetTurnsLeftForTechs(GameCore::Player::Techs const*, std::__1::vector<int, std::__1::allocator<int> >&, FixedPointT<8u>)@plt>
    0x27ed488: mov    eax,r14d
    0x27ed48b: add    rsp,0x8
    0x27ed48f: pop    rbx
    0x27ed490: pop    r14
    0x27ed492: pop    r15
    0x27ed494: pop    rbp
    0x27ed495: ret
    */
    throw "TODO: reconstruct 0x27ed410";
}
// XP2 pending 0x27ed4a0
void GameCore::Cache::PlayerTechs::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27ed4a0: push   r14
    0x27ed4a2: push   rbx
    0x27ed4a3: push   rax
    0x27ed4a4: mov    ebx,edi
    0x27ed4a6: lea    rdi,[rip+0x1416113]        # 3c035c0 <GameCore::Cache::PlayerTechs::EventStream::ms_aEventInstances>
    0x27ed4ad: mov    esi,ebx
    0x27ed4af: call   1f98990 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::is_element_valid(unsigned int) const@plt>
    0x27ed4b4: test   al,al
    0x27ed4b6: je     27ed4f7
    0x27ed4b8: lea    rdi,[rip+0x1416101]        # 3c035c0 <GameCore::Cache::PlayerTechs::EventStream::ms_aEventInstances>
    0x27ed4bf: mov    esi,ebx
    0x27ed4c1: call   1fb4630 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::operator[](unsigned int)@plt>
    0x27ed4c6: mov    r14,rax
    0x27ed4c9: mov    edi,DWORD PTR [r14]
    0x27ed4cc: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27ed4d1: mov    rdi,rax
    0x27ed4d4: call   1ee0940 <GameCore::Cache::Player::Instance::EditTechs()@plt>
    0x27ed4d9: mov    edx,0x1
    0x27ed4de: mov    rdi,rax
    0x27ed4e1: mov    rsi,r14
    0x27ed4e4: call   1e96f40 <GameCore::Cache::Player::Techs::Update(GameCore::Cache::PlayerTechs::EventStream::Entry const&, bool)@plt>
    0x27ed4e9: mov    edi,ebx
    0x27ed4eb: add    rsp,0x8
    0x27ed4ef: pop    rbx
    0x27ed4f0: pop    r14
    0x27ed4f2: jmp    1fa8fe0 <GameCore::Cache::PlayerTechs::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27ed4f7: add    rsp,0x8
    0x27ed4fb: pop    rbx
    0x27ed4fc: pop    r14
    0x27ed4fe: ret
    */
    throw "TODO: reconstruct 0x27ed4a0";
}
// XP2 pending 0x27ed500
void GameCore::Cache::PlayerTechs::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27ed500: mov    eax,edi
    0x27ed502: lea    rdi,[rip+0x14160b7]        # 3c035c0 <GameCore::Cache::PlayerTechs::EventStream::ms_aEventInstances>
    0x27ed509: mov    esi,eax
    0x27ed50b: jmp    1ed5be0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27ed500";
}
// XP2 pending 0x27ed510
void GameCore::Cache::PlayerTechs::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27ed510: lea    rdi,[rip+0x14160a9]        # 3c035c0 <GameCore::Cache::PlayerTechs::EventStream::ms_aEventInstances>
    0x27ed517: jmp    1f00940 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27ed510";
}
// XP2 pending 0x27ecd90
void GameCore::Cache::PlayerTechs::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27ecd90: push   rbx
    0x27ecd91: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27ecd96: lea    rdx,[rip+0x728857]        # 2f155f4 <typeinfo name for GameCore::Cache::PlayerStats::EventStream::Manager+0x34>
    0x27ecd9d: mov    edi,0x8
    0x27ecda2: mov    ecx,0x1f
    0x27ecda7: mov    r8d,0x33
    0x27ecdad: xor    r9d,r9d
    0x27ecdb0: mov    esi,eax
    0x27ecdb2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27ecdb7: mov    rbx,rax
    0x27ecdba: mov    rdi,rbx
    0x27ecdbd: call   1f76930 <GameCore::Cache::PlayerTechs::EventStream::Manager::Manager()@plt>
    0x27ecdc2: mov    rdi,rbx
    0x27ecdc5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27ecdca: lea    rdi,[rip+0x72887c]        # 2f1564d <typeinfo name for GameCore::Cache::PlayerStats::EventStream::Manager+0x8d>
    0x27ecdd1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27ecdd6: pop    rbx
    0x27ecdd7: jmp    1f3ed00 <GameCore::Cache::PlayerTechs::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27ecd90";
}
// XP2 pending 0x27ed340
void GameCore::Cache::PlayerTechs::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27ed340: lea    rdi,[rip+0x1416279]        # 3c035c0 <GameCore::Cache::PlayerTechs::EventStream::ms_aEventInstances>
    0x27ed347: jmp    1e1a2b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27ed340";
}
// XP2 pending 0x27ed650
void GameCore::Cache::PlayerTechs::EventStream::Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27ed650: push   rbp
    0x27ed651: push   r15
    0x27ed653: push   r14
    0x27ed655: push   rbx
    0x27ed656: push   rax
    0x27ed657: mov    r14d,edi
    0x27ed65a: mov    edi,esi
    0x27ed65c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ed661: xor    esi,esi
    0x27ed663: mov    rdi,rax
    0x27ed666: call   1f44b40 <GameCore::Cache::PlayerTechs::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27ed66b: mov    ebp,eax
    0x27ed66d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27ed672: mov    rbx,rax
    0x27ed675: mov    rax,QWORD PTR [rbx]
    0x27ed678: mov    r15,QWORD PTR [rax+0xb8]
    0x27ed67f: mov    rdi,rsp
    0x27ed682: mov    esi,0x3a22caec
    0x27ed687: mov    edx,ebp
    0x27ed689: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27ed68e: mov    rdx,QWORD PTR [rsp]
    0x27ed692: mov    rdi,rbx
    0x27ed695: mov    esi,r14d
    0x27ed698: call   r15
    0x27ed69b: add    rsp,0x8
    0x27ed69f: pop    rbx
    0x27ed6a0: pop    r14
    0x27ed6a2: pop    r15
    0x27ed6a4: pop    rbp
    0x27ed6a5: ret
    */
    throw "TODO: reconstruct 0x27ed650";
}
// XP2 pending 0x27ed360
const char * GameCore::Cache::PlayerTechs::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27ed360: lea    rax,[rip+0x722ea2]        # 2f10209 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x249>
    0x27ed367: ret
    */
    throw "TODO: reconstruct 0x27ed360";
}
// XP2 pending 0x27ed370
void GameCore::Cache::PlayerTechs::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27ed370: push   rbp
    0x27ed371: push   r14
    0x27ed373: push   rbx
    0x27ed374: sub    rsp,0x20
    0x27ed378: mov    rbx,rsi
    0x27ed37b: lea    r14,[rsp+0x8]
    0x27ed380: mov    rdi,r14
    0x27ed383: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27ed388: mov    rdi,rbx
    0x27ed38b: mov    rsi,r14
    0x27ed38e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27ed393: mov    rdi,rbx
    0x27ed396: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ed39b: mov    DWORD PTR [rax],0x3a22caec
    0x27ed3a1: lea    r14,[rip+0x1416218]        # 3c035c0 <GameCore::Cache::PlayerTechs::EventStream::ms_aEventInstances>
    0x27ed3a8: mov    rdi,r14
    0x27ed3ab: call   1e4e4c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::size() const@plt>
    0x27ed3b0: mov    ebp,eax
    0x27ed3b2: mov    rdi,rbx
    0x27ed3b5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ed3ba: mov    DWORD PTR [rax+0x4],ebp
    0x27ed3bd: mov    rdi,r14
    0x27ed3c0: call   1e11240 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::capacity() const@plt>
    0x27ed3c5: mov    ebp,eax
    0x27ed3c7: mov    rdi,rbx
    0x27ed3ca: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ed3cf: mov    DWORD PTR [rax+0x8],ebp
    0x27ed3d2: mov    rdi,r14
    0x27ed3d5: call   1eb12d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::entry_size() const@plt>
    0x27ed3da: mov    ebp,eax
    0x27ed3dc: mov    rdi,rbx
    0x27ed3df: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ed3e4: mov    DWORD PTR [rax+0x14],ebp
    0x27ed3e7: mov    rdi,r14
    0x27ed3ea: call   1ec8da0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::max_allocated() const@plt>
    0x27ed3ef: mov    ebp,eax
    0x27ed3f1: mov    rdi,rbx
    0x27ed3f4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ed3f9: mov    DWORD PTR [rax+0xc],ebp
    0x27ed3fc: add    rsp,0x20
    0x27ed400: pop    rbx
    0x27ed401: pop    r14
    0x27ed403: pop    rbp
    0x27ed404: ret
    */
    throw "TODO: reconstruct 0x27ed370";
}
// XP2 pending 0x27ecde0
void GameCore::Cache::PlayerTechs::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27ecde0: push   rbp
    0x27ecde1: push   r15
    0x27ecde3: push   r14
    0x27ecde5: push   r13
    0x27ecde7: push   r12
    0x27ecde9: push   rbx
    0x27ecdea: sub    rsp,0x488
    0x27ecdf1: mov    r15,QWORD PTR [rip+0x132d678]        # 3b1a470 <GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x132cf50>
    0x27ecdf8: lea    r14,[rsp+0x470]
    0x27ece00: mov    rdi,r14
    0x27ece03: mov    rsi,r15
    0x27ece06: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ece0b: mov    r12,QWORD PTR [rip+0x1325296]        # 3b120a8 <GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate(GameCore::Events::CacheEventData const&)+0x1324b78>
    0x27ece12: lea    rbx,[rsp+0x458]
    0x27ece1a: mov    rdi,rbx
    0x27ece1d: mov    rsi,r12
    0x27ece20: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ece25: mov    edi,0xdca96e74
    0x27ece2a: mov    rsi,r14
    0x27ece2d: mov    rdx,rbx
    0x27ece30: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ece35: mov    r14,QWORD PTR [rip+0x132502c]        # 3b11e68 <GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1324918>
    0x27ece3c: lea    r13,[rsp+0x440]
    0x27ece44: mov    rdi,r13
    0x27ece47: mov    rsi,r14
    0x27ece4a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ece4f: lea    rbx,[rsp+0x428]
    0x27ece57: mov    rdi,rbx
    0x27ece5a: mov    rsi,r12
    0x27ece5d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ece62: mov    edi,0x48062f97
    0x27ece67: mov    rsi,r13
    0x27ece6a: mov    rdx,rbx
    0x27ece6d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ece72: mov    rsi,QWORD PTR [rip+0x132d257]        # 3b1a0d0 <GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchQueueChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x132cb70>
    0x27ece79: lea    r13,[rsp+0x410]
    0x27ece81: mov    rdi,r13
    0x27ece84: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ece89: lea    rbx,[rsp+0x3f8]
    0x27ece91: mov    rdi,rbx
    0x27ece94: mov    rsi,r12
    0x27ece97: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ece9c: mov    edi,0x4378a305
    0x27ecea1: mov    rsi,r13
    0x27ecea4: mov    rdx,rbx
    0x27ecea7: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27eceac: mov    rsi,QWORD PTR [rip+0x13292ad]        # 3b16160 <GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchCompleted(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1328bf0>
    0x27eceb3: lea    r13,[rsp+0x3e0]
    0x27ecebb: mov    rdi,r13
    0x27ecebe: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ecec3: lea    rbx,[rsp+0x3c8]
    0x27ececb: mov    rdi,rbx
    0x27ecece: mov    rsi,r12
    0x27eced1: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27eced6: mov    edi,0xf621c5ac
    0x27ecedb: mov    rsi,r13
    0x27ecede: mov    rdx,rbx
    0x27ecee1: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ecee6: mov    r13,QWORD PTR [rip+0x1326c73]        # 3b13b60 <GameCore::Cache::PlayerTechs::EventStream::Manager::OnGovernmentChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13265e0>
    0x27eceed: lea    rbx,[rsp+0x3b0]
    0x27ecef5: mov    rdi,rbx
    0x27ecef8: mov    rsi,r13
    0x27ecefb: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ecf00: lea    rbp,[rsp+0x398]
    0x27ecf08: mov    rdi,rbp
    0x27ecf0b: mov    rsi,r12
    0x27ecf0e: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ecf13: mov    edi,0x90fb33e4
    0x27ecf18: mov    rsi,rbx
    0x27ecf1b: mov    rdx,rbp
    0x27ecf1e: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ecf23: lea    rbx,[rsp+0x380]
    0x27ecf2b: mov    rdi,rbx
    0x27ecf2e: mov    rsi,r13
    0x27ecf31: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ecf36: lea    rbp,[rsp+0x368]
    0x27ecf3e: mov    rdi,rbp
    0x27ecf41: mov    rsi,r12
    0x27ecf44: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ecf49: mov    edi,0x862d3681
    0x27ecf4e: mov    rsi,rbx
    0x27ecf51: mov    rdx,rbp
    0x27ecf54: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ecf59: lea    rbx,[rsp+0x350]
    0x27ecf61: mov    rdi,rbx
    0x27ecf64: mov    rsi,r13
    0x27ecf67: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ecf6c: lea    rbp,[rsp+0x338]
    0x27ecf74: mov    rdi,rbp
    0x27ecf77: mov    rsi,r12
    0x27ecf7a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ecf7f: mov    edi,0x77838837
    0x27ecf84: mov    rsi,rbx
    0x27ecf87: mov    rdx,rbp
    0x27ecf8a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ecf8f: lea    rbx,[rsp+0x320]
    0x27ecf97: mov    rdi,rbx
    0x27ecf9a: mov    rsi,r13
    0x27ecf9d: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ecfa2: lea    rbp,[rsp+0x308]
    0x27ecfaa: mov    rdi,rbp
    0x27ecfad: mov    rsi,r12
    0x27ecfb0: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ecfb5: mov    edi,0x44855c91
    0x27ecfba: mov    rsi,rbx
    0x27ecfbd: mov    rdx,rbp
    0x27ecfc0: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ecfc5: lea    rbx,[rsp+0x2f0]
    0x27ecfcd: mov    rdi,rbx
    0x27ecfd0: mov    rsi,r13
    0x27ecfd3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ecfd8: lea    rbp,[rsp+0x2d8]
    0x27ecfe0: mov    rdi,rbp
    0x27ecfe3: mov    rsi,r12
    0x27ecfe6: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ecfeb: mov    edi,0xd127ff37
    0x27ecff0: mov    rsi,rbx
    0x27ecff3: mov    rdx,rbp
    0x27ecff6: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ecffb: lea    rbx,[rsp+0x2c0]
    0x27ed003: mov    rdi,rbx
    0x27ed006: mov    rsi,r13
    0x27ed009: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed00e: lea    rbp,[rsp+0x2a8]
    0x27ed016: mov    rdi,rbp
    0x27ed019: mov    rsi,r12
    0x27ed01c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed021: mov    edi,0xd559f80d
    0x27ed026: mov    rsi,rbx
    0x27ed029: mov    rdx,rbp
    0x27ed02c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed031: mov    r13,QWORD PTR [rip+0x131b1c8]        # 3b08200 <GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChangedByCity(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x131ac40>
    0x27ed038: lea    rbp,[rsp+0x290]
    0x27ed040: mov    rdi,rbp
    0x27ed043: mov    rsi,r13
    0x27ed046: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed04b: lea    rbx,[rsp+0x278]
    0x27ed053: mov    rdi,rbx
    0x27ed056: mov    rsi,r12
    0x27ed059: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed05e: mov    edi,0x2b1ba0f8
    0x27ed063: mov    rsi,rbp
    0x27ed066: mov    rdx,rbx
    0x27ed069: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed06e: lea    rbx,[rsp+0x260]
    0x27ed076: mov    rdi,rbx
    0x27ed079: mov    rsi,r13
    0x27ed07c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed081: lea    rbp,[rsp+0x248]
    0x27ed089: mov    rdi,rbp
    0x27ed08c: mov    rsi,r12
    0x27ed08f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed094: mov    edi,0x53f22816
    0x27ed099: mov    rsi,rbx
    0x27ed09c: mov    rdx,rbp
    0x27ed09f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed0a4: lea    rbx,[rsp+0x230]
    0x27ed0ac: mov    rdi,rbx
    0x27ed0af: mov    rsi,r13
    0x27ed0b2: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed0b7: lea    rbp,[rsp+0x218]
    0x27ed0bf: mov    rdi,rbp
    0x27ed0c2: mov    rsi,r12
    0x27ed0c5: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed0ca: mov    edi,0x10419f1f
    0x27ed0cf: mov    rsi,rbx
    0x27ed0d2: mov    rdx,rbp
    0x27ed0d5: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed0da: lea    rbx,[rsp+0x200]
    0x27ed0e2: mov    rdi,rbx
    0x27ed0e5: mov    rsi,r13
    0x27ed0e8: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed0ed: lea    rbp,[rsp+0x1e8]
    0x27ed0f5: mov    rdi,rbp
    0x27ed0f8: mov    rsi,r12
    0x27ed0fb: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed100: mov    edi,0xe66012a7
    0x27ed105: mov    rsi,rbx
    0x27ed108: mov    rdx,rbp
    0x27ed10b: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed110: lea    rbx,[rsp+0x1d0]
    0x27ed118: mov    rdi,rbx
    0x27ed11b: mov    rsi,r13
    0x27ed11e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed123: lea    rbp,[rsp+0x1b8]
    0x27ed12b: mov    rdi,rbp
    0x27ed12e: mov    rsi,r12
    0x27ed131: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed136: mov    edi,0xe808a01e
    0x27ed13b: mov    rsi,rbx
    0x27ed13e: mov    rdx,rbp
    0x27ed141: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed146: lea    rbx,[rsp+0x1a0]
    0x27ed14e: mov    rdi,rbx
    0x27ed151: mov    rsi,r13
    0x27ed154: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed159: lea    rbp,[rsp+0x188]
    0x27ed161: mov    rdi,rbp
    0x27ed164: mov    rsi,r12
    0x27ed167: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed16c: mov    edi,0xc2f385c0
    0x27ed171: mov    rsi,rbx
    0x27ed174: mov    rdx,rbp
    0x27ed177: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed17c: lea    rbx,[rsp+0x170]
    0x27ed184: mov    rdi,rbx
    0x27ed187: mov    rsi,r13
    0x27ed18a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed18f: lea    rbp,[rsp+0x158]
    0x27ed197: mov    rdi,rbp
    0x27ed19a: mov    rsi,r12
    0x27ed19d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed1a2: mov    edi,0x418bc436
    0x27ed1a7: mov    rsi,rbx
    0x27ed1aa: mov    rdx,rbp
    0x27ed1ad: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed1b2: lea    rbx,[rsp+0x140]
    0x27ed1ba: mov    rdi,rbx
    0x27ed1bd: mov    rsi,r13
    0x27ed1c0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed1c5: lea    rbp,[rsp+0x128]
    0x27ed1cd: mov    rdi,rbp
    0x27ed1d0: mov    rsi,r12
    0x27ed1d3: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed1d8: mov    edi,0xef1e2348
    0x27ed1dd: mov    rsi,rbx
    0x27ed1e0: mov    rdx,rbp
    0x27ed1e3: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed1e8: lea    rbx,[rsp+0x110]
    0x27ed1f0: mov    rdi,rbx
    0x27ed1f3: mov    rsi,r15
    0x27ed1f6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed1fb: lea    rbp,[rsp+0xf8]
    0x27ed203: mov    rdi,rbp
    0x27ed206: mov    rsi,r12
    0x27ed209: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed20e: mov    edi,0xd35e571d
    0x27ed213: mov    rsi,rbx
    0x27ed216: mov    rdx,rbp
    0x27ed219: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed21e: mov    rsi,QWORD PTR [rip+0x1331473]        # 3b1e698 <GameCore::Cache::PlayerTechs::EventStream::Manager::OnGoodyHutReward(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1331088>
    0x27ed225: lea    rbx,[rsp+0xe0]
    0x27ed22d: mov    rdi,rbx
    0x27ed230: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed235: lea    rbp,[rsp+0xc8]
    0x27ed23d: mov    rdi,rbp
    0x27ed240: mov    rsi,r12
    0x27ed243: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed248: mov    edi,0xc08fc0f9
    0x27ed24d: mov    rsi,rbx
    0x27ed250: mov    rdx,rbp
    0x27ed253: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed258: lea    rbx,[rsp+0xb0]
    0x27ed260: mov    rdi,rbx
    0x27ed263: mov    rsi,r14
    0x27ed266: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed26b: lea    rbp,[rsp+0x98]
    0x27ed273: mov    rdi,rbp
    0x27ed276: mov    rsi,r12
    0x27ed279: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed27e: mov    edi,0x486d648e
    0x27ed283: mov    rsi,rbx
    0x27ed286: mov    rdx,rbp
    0x27ed289: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed28e: lea    rbx,[rsp+0x80]
    0x27ed296: mov    rdi,rbx
    0x27ed299: mov    rsi,r14
    0x27ed29c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed2a1: lea    rbp,[rsp+0x68]
    0x27ed2a6: mov    rdi,rbp
    0x27ed2a9: mov    rsi,r12
    0x27ed2ac: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed2b1: mov    edi,0x6e63a083
    0x27ed2b6: mov    rsi,rbx
    0x27ed2b9: mov    rdx,rbp
    0x27ed2bc: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed2c1: lea    rbx,[rsp+0x50]
    0x27ed2c6: mov    rdi,rbx
    0x27ed2c9: mov    rsi,r14
    0x27ed2cc: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed2d1: lea    rbp,[rsp+0x38]
    0x27ed2d6: mov    rdi,rbp
    0x27ed2d9: mov    rsi,r12
    0x27ed2dc: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed2e1: mov    edi,0xf16721cf
    0x27ed2e6: mov    rsi,rbx
    0x27ed2e9: mov    rdx,rbp
    0x27ed2ec: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed2f1: lea    rbx,[rsp+0x20]
    0x27ed2f6: mov    rdi,rbx
    0x27ed2f9: mov    rsi,r14
    0x27ed2fc: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ed301: lea    rbp,[rsp+0x8]
    0x27ed306: mov    rdi,rbp
    0x27ed309: mov    rsi,r12
    0x27ed30c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ed311: mov    edi,0x8953f126
    0x27ed316: mov    rsi,rbx
    0x27ed319: mov    rdx,rbp
    0x27ed31c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ed321: add    rsp,0x488
    0x27ed328: pop    rbx
    0x27ed329: pop    r12
    0x27ed32b: pop    r13
    0x27ed32d: pop    r14
    0x27ed32f: pop    r15
    0x27ed331: pop    rbp
    0x27ed332: ret
    */
    throw "TODO: reconstruct 0x27ecde0";
}
// XP2 pending 0x27ed350
void GameCore::Cache::PlayerTechs::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27ed350: ret
    */
    throw "TODO: reconstruct 0x27ed350";
}
// XP2 pending 0x27ed520
void GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ed520: mov    esi,DWORD PTR [rsi+0x50]
    0x27ed523: jmp    1e5f7e0 <GameCore::Cache::PlayerTechs::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27ed520";
}
// XP2 pending 0x27ed550
void GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ed550: mov    esi,DWORD PTR [rsi+0x50]
    0x27ed553: jmp    1e5f7e0 <GameCore::Cache::PlayerTechs::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27ed550";
}
// XP2 pending 0x27ed560
void GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchQueueChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ed560: mov    esi,DWORD PTR [rsi+0x50]
    0x27ed563: jmp    1e5f7e0 <GameCore::Cache::PlayerTechs::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27ed560";
}
// XP2 pending 0x27ed570
void GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ed570: mov    esi,DWORD PTR [rsi+0x50]
    0x27ed573: jmp    1e5f7e0 <GameCore::Cache::PlayerTechs::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27ed570";
}
// XP2 pending 0x27ed580
void GameCore::Cache::PlayerTechs::EventStream::Manager::OnGovernmentChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ed580: push   r14
    0x27ed582: push   rbx
    0x27ed583: push   rax
    0x27ed584: mov    r14,rsi
    0x27ed587: mov    ebx,edi
    0x27ed589: mov    edi,0xe05ec908
    0x27ed58e: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27ed593: test   al,al
    0x27ed595: jne    27ed5a5
    0x27ed597: mov    edi,0xd559f80d
    0x27ed59c: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27ed5a1: test   al,al
    0x27ed5a3: je     27ed5ad
    0x27ed5a5: add    rsp,0x8
    0x27ed5a9: pop    rbx
    0x27ed5aa: pop    r14
    0x27ed5ac: ret
    0x27ed5ad: mov    esi,DWORD PTR [r14+0x50]
    0x27ed5b1: mov    edi,ebx
    0x27ed5b3: add    rsp,0x8
    0x27ed5b7: pop    rbx
    0x27ed5b8: pop    r14
    0x27ed5ba: jmp    1e5f7e0 <GameCore::Cache::PlayerTechs::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27ed580";
}
// XP2 pending 0x27ed5c0
void GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ed5c0: push   rbp
    0x27ed5c1: push   rbx
    0x27ed5c2: push   rax
    0x27ed5c3: mov    rbx,rsi
    0x27ed5c6: mov    ebp,edi
    0x27ed5c8: mov    edi,0xe05ec908
    0x27ed5cd: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27ed5d2: test   al,al
    0x27ed5d4: jne    27ed5e4
    0x27ed5d6: mov    edi,0xd559f80d
    0x27ed5db: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27ed5e0: test   al,al
    0x27ed5e2: je     27ed5eb
    0x27ed5e4: add    rsp,0x8
    0x27ed5e8: pop    rbx
    0x27ed5e9: pop    rbp
    0x27ed5ea: ret
    0x27ed5eb: add    rbx,0x18
    0x27ed5ef: mov    rdi,rbx
    0x27ed5f2: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27ed5f7: mov    edi,ebp
    0x27ed5f9: mov    esi,eax
    0x27ed5fb: add    rsp,0x8
    0x27ed5ff: pop    rbx
    0x27ed600: pop    rbp
    0x27ed601: jmp    1e5f7e0 <GameCore::Cache::PlayerTechs::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27ed5c0";
}
// XP2 pending 0x27ed610
void GameCore::Cache::PlayerTechs::EventStream::Manager::OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ed610: push   rbp
    0x27ed611: push   rbx
    0x27ed612: push   rax
    0x27ed613: mov    rbx,rsi
    0x27ed616: mov    ebp,edi
    0x27ed618: lea    rdi,[rbx+0x8]
    0x27ed61c: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27ed621: cmp    eax,0xffffffff
    0x27ed624: jne    27ed637
    0x27ed626: add    rbx,0x18
    0x27ed62a: mov    rdi,rbx
    0x27ed62d: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27ed632: cmp    eax,0xffffffff
    0x27ed635: je     27ed646
    0x27ed637: mov    edi,ebp
    0x27ed639: mov    esi,eax
    0x27ed63b: add    rsp,0x8
    0x27ed63f: pop    rbx
    0x27ed640: pop    rbp
    0x27ed641: jmp    1e5f7e0 <GameCore::Cache::PlayerTechs::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27ed646: add    rsp,0x8
    0x27ed64a: pop    rbx
    0x27ed64b: pop    rbp
    0x27ed64c: ret
    */
    throw "TODO: reconstruct 0x27ed610";
}
// XP2 pending 0x27ed530
void GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27ed530: cmp    DWORD PTR [rdi+0x8],0x3a22caec
    0x27ed537: jne    27ed541
    0x27ed539: mov    edi,DWORD PTR [rdi+0xc]
    0x27ed53c: jmp    1e0dfe0 <GameCore::Cache::PlayerTechs::EventStream::Manager::Process(unsigned int)@plt>
    0x27ed541: ret
    */
    throw "TODO: reconstruct 0x27ed530";
}
#endif // XP2 scaffold
