
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerInfluence::EventStream::Entry
// XP2 pending 0x27e09c0
GameCore::Cache::PlayerInfluence::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27e09c0: add    rdi,0x4
    0x27e09c4: jmp    1f53de0 <GameCore::PlayerInfluence::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27e09c0";
}
// XP2 pending 0x27e0f40
GameCore::Cache::PlayerInfluence::EventStream::Entry::Entry(GameCore::Cache::PlayerInfluence::EventStream::Entry &&) {
    /* XP2 assembly
    0x27e0f40: mov    eax,DWORD PTR [rsi]
    0x27e0f42: mov    DWORD PTR [rdi],eax
    0x27e0f44: add    rdi,0x4
    0x27e0f48: add    rsi,0x4
    0x27e0f4c: jmp    1e023b0 <GameCore::PlayerInfluence::Reflection::Variants1::Variants1(GameCore::PlayerInfluence::Reflection::Variants1&&)@plt>
    */
    throw "TODO: reconstruct 0x27e0f40";
}
// XP2 pending 0x27e1570
GameCore::Cache::PlayerInfluence::EventStream::Entry::Entry(const GameCore::Cache::PlayerInfluence::EventStream::Entry &) {
    /* XP2 assembly
    0x27e1570: mov    eax,DWORD PTR [rsi]
    0x27e1572: mov    DWORD PTR [rdi],eax
    0x27e1574: add    rdi,0x4
    0x27e1578: add    rsi,0x4
    0x27e157c: jmp    1e467f0 <GameCore::PlayerInfluence::Reflection::Variants1::Variants1(GameCore::PlayerInfluence::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27e1570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerInfluence::EventStream::Manager
// XP2 pending 0x27e0950
GameCore::Cache::PlayerInfluence::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27e0950: push   rbx
    0x27e0951: mov    rbx,rdi
    0x27e0954: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27e0959: mov    rax,QWORD PTR [rip+0x13396d0]        # 3b1a030 <vtable for GameCore::Cache::PlayerInfluence::EventStream::Manager+0x61e70>
    0x27e0960: add    rax,0x10
    0x27e0964: mov    QWORD PTR [rbx],rax
    0x27e0967: pop    rbx
    0x27e0968: ret
    */
    throw "TODO: reconstruct 0x27e0950";
}
// XP2 pending 0x27e06e0
uint GameCore::Cache::PlayerInfluence::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27e06e0: push   r14
    0x27e06e2: push   rbx
    0x27e06e3: sub    rsp,0x2f8
    0x27e06ea: mov    rbx,rdi
    0x27e06ed: lea    r14,[rsp+0x8]
    0x27e06f2: mov    rdi,r14
    0x27e06f5: call   1f1ddf0 <GameCore::Cache::PlayerInfluence::EventStream::Entry::Entry()@plt>
    0x27e06fa: mov    rdi,rbx
    0x27e06fd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27e0702: mov    DWORD PTR [rsp+0x8],eax
    0x27e0706: mov    rdi,rbx
    0x27e0709: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x27e070e: lea    rsi,[rsp+0xc]
    0x27e0713: mov    rdi,rax
    0x27e0716: call   1e5b170 <GameCore::Cache::Player::Influence::Fill(GameCore::Player::Influence const*, GameCore::PlayerInfluence::Reflection::Variants1*)@plt>
    0x27e071b: lea    rbx,[rsp+0x178]
    0x27e0723: mov    rdi,rbx
    0x27e0726: mov    rsi,r14
    0x27e0729: call   1f586a0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerInfluence::EventStream::Entry const&)@plt>
    0x27e072e: lea    rdi,[rip+0x1422cdb]        # 3c03410 <GameCore::Cache::PlayerInfluence::EventStream::ms_aEventInstances>
    0x27e0735: mov    rsi,rbx
    0x27e0738: call   1eeb760 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>&&)@plt>
    0x27e073d: add    rsp,0x2f8
    0x27e0744: pop    rbx
    0x27e0745: pop    r14
    0x27e0747: ret
    */
    throw "TODO: reconstruct 0x27e06e0";
}
// XP2 pending 0x27e0750
void GameCore::Cache::PlayerInfluence::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27e0750: push   r14
    0x27e0752: push   rbx
    0x27e0753: push   rax
    0x27e0754: mov    ebx,edi
    0x27e0756: lea    rdi,[rip+0x1422cb3]        # 3c03410 <GameCore::Cache::PlayerInfluence::EventStream::ms_aEventInstances>
    0x27e075d: mov    esi,ebx
    0x27e075f: call   1ed2650 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::is_element_valid(unsigned int) const@plt>
    0x27e0764: test   al,al
    0x27e0766: je     27e07a7
    0x27e0768: lea    rdi,[rip+0x1422ca1]        # 3c03410 <GameCore::Cache::PlayerInfluence::EventStream::ms_aEventInstances>
    0x27e076f: mov    esi,ebx
    0x27e0771: call   1f5fae0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::operator[](unsigned int)@plt>
    0x27e0776: mov    r14,rax
    0x27e0779: mov    edi,DWORD PTR [r14]
    0x27e077c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27e0781: mov    rdi,rax
    0x27e0784: call   1f4dad0 <GameCore::Cache::Player::Instance::EditInfluence()@plt>
    0x27e0789: mov    edx,0x1
    0x27e078e: mov    rdi,rax
    0x27e0791: mov    rsi,r14
    0x27e0794: call   1f97810 <GameCore::Cache::Player::Influence::Update(GameCore::Cache::PlayerInfluence::EventStream::Entry const&, bool)@plt>
    0x27e0799: mov    edi,ebx
    0x27e079b: add    rsp,0x8
    0x27e079f: pop    rbx
    0x27e07a0: pop    r14
    0x27e07a2: jmp    1ed2510 <GameCore::Cache::PlayerInfluence::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27e07a7: add    rsp,0x8
    0x27e07ab: pop    rbx
    0x27e07ac: pop    r14
    0x27e07ae: ret
    */
    throw "TODO: reconstruct 0x27e0750";
}
// XP2 pending 0x27e07b0
void GameCore::Cache::PlayerInfluence::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27e07b0: mov    eax,edi
    0x27e07b2: lea    rdi,[rip+0x1422c57]        # 3c03410 <GameCore::Cache::PlayerInfluence::EventStream::ms_aEventInstances>
    0x27e07b9: mov    esi,eax
    0x27e07bb: jmp    1dfea50 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27e07b0";
}
// XP2 pending 0x27e07c0
void GameCore::Cache::PlayerInfluence::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27e07c0: lea    rdi,[rip+0x1422c49]        # 3c03410 <GameCore::Cache::PlayerInfluence::EventStream::ms_aEventInstances>
    0x27e07c7: jmp    1f93b30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27e07c0";
}
// XP2 pending 0x27e0370
void GameCore::Cache::PlayerInfluence::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27e0370: push   rbx
    0x27e0371: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27e0376: lea    rdx,[rip+0x734f2e]        # 2f152ab <typeinfo name for GameCore::Cache::PlayerInfluenceMap::EventStream::Manager+0x3b>
    0x27e037d: mov    edi,0x8
    0x27e0382: mov    ecx,0x1e
    0x27e0387: mov    r8d,0x33
    0x27e038d: xor    r9d,r9d
    0x27e0390: mov    esi,eax
    0x27e0392: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27e0397: mov    rbx,rax
    0x27e039a: mov    rdi,rbx
    0x27e039d: call   1f17db0 <GameCore::Cache::PlayerInfluence::EventStream::Manager::Manager()@plt>
    0x27e03a2: mov    rdi,rbx
    0x27e03a5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27e03aa: lea    rdi,[rip+0x734f57]        # 2f15308 <typeinfo name for GameCore::Cache::PlayerInfluenceMap::EventStream::Manager+0x98>
    0x27e03b1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27e03b6: pop    rbx
    0x27e03b7: jmp    1f19320 <GameCore::Cache::PlayerInfluence::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27e0370";
}
// XP2 pending 0x27e0610
void GameCore::Cache::PlayerInfluence::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27e0610: lea    rdi,[rip+0x1422df9]        # 3c03410 <GameCore::Cache::PlayerInfluence::EventStream::ms_aEventInstances>
    0x27e0617: jmp    1f54bf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27e0610";
}
// XP2 pending 0x27e0870
void GameCore::Cache::PlayerInfluence::EventStream::Manager::PublishInfluenceCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27e0870: push   rbp
    0x27e0871: push   r15
    0x27e0873: push   r14
    0x27e0875: push   rbx
    0x27e0876: push   rax
    0x27e0877: mov    r14d,edi
    0x27e087a: mov    edi,esi
    0x27e087c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e0881: xor    esi,esi
    0x27e0883: mov    rdi,rax
    0x27e0886: call   1f25950 <GameCore::Cache::PlayerInfluence::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27e088b: mov    ebp,eax
    0x27e088d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27e0892: mov    rbx,rax
    0x27e0895: mov    rax,QWORD PTR [rbx]
    0x27e0898: mov    r15,QWORD PTR [rax+0xb8]
    0x27e089f: mov    rdi,rsp
    0x27e08a2: mov    esi,0x2c0ff2f9
    0x27e08a7: mov    edx,ebp
    0x27e08a9: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27e08ae: mov    rdx,QWORD PTR [rsp]
    0x27e08b2: mov    rdi,rbx
    0x27e08b5: mov    esi,r14d
    0x27e08b8: call   r15
    0x27e08bb: add    rsp,0x8
    0x27e08bf: pop    rbx
    0x27e08c0: pop    r14
    0x27e08c2: pop    r15
    0x27e08c4: pop    rbp
    0x27e08c5: ret
    */
    throw "TODO: reconstruct 0x27e0870";
}
// XP2 pending 0x27e0630
const char * GameCore::Cache::PlayerInfluence::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27e0630: lea    rax,[rip+0x72fc9b]        # 2f102d2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x312>
    0x27e0637: ret
    */
    throw "TODO: reconstruct 0x27e0630";
}
// XP2 pending 0x27e0640
void GameCore::Cache::PlayerInfluence::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27e0640: push   rbp
    0x27e0641: push   r14
    0x27e0643: push   rbx
    0x27e0644: sub    rsp,0x20
    0x27e0648: mov    rbx,rsi
    0x27e064b: lea    r14,[rsp+0x8]
    0x27e0650: mov    rdi,r14
    0x27e0653: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27e0658: mov    rdi,rbx
    0x27e065b: mov    rsi,r14
    0x27e065e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27e0663: mov    rdi,rbx
    0x27e0666: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e066b: mov    DWORD PTR [rax],0x2c0ff2f9
    0x27e0671: lea    r14,[rip+0x1422d98]        # 3c03410 <GameCore::Cache::PlayerInfluence::EventStream::ms_aEventInstances>
    0x27e0678: mov    rdi,r14
    0x27e067b: call   1f547b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::size() const@plt>
    0x27e0680: mov    ebp,eax
    0x27e0682: mov    rdi,rbx
    0x27e0685: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e068a: mov    DWORD PTR [rax+0x4],ebp
    0x27e068d: mov    rdi,r14
    0x27e0690: call   1f5d0d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::capacity() const@plt>
    0x27e0695: mov    ebp,eax
    0x27e0697: mov    rdi,rbx
    0x27e069a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e069f: mov    DWORD PTR [rax+0x8],ebp
    0x27e06a2: mov    rdi,r14
    0x27e06a5: call   1e25580 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::entry_size() const@plt>
    0x27e06aa: mov    ebp,eax
    0x27e06ac: mov    rdi,rbx
    0x27e06af: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e06b4: mov    DWORD PTR [rax+0x14],ebp
    0x27e06b7: mov    rdi,r14
    0x27e06ba: call   1ec5780 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::max_allocated() const@plt>
    0x27e06bf: mov    ebp,eax
    0x27e06c1: mov    rdi,rbx
    0x27e06c4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e06c9: mov    DWORD PTR [rax+0xc],ebp
    0x27e06cc: add    rsp,0x20
    0x27e06d0: pop    rbx
    0x27e06d1: pop    r14
    0x27e06d3: pop    rbp
    0x27e06d4: ret
    */
    throw "TODO: reconstruct 0x27e0640";
}
// XP2 pending 0x27e03c0
void GameCore::Cache::PlayerInfluence::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27e03c0: push   r15
    0x27e03c2: push   r14
    0x27e03c4: push   r12
    0x27e03c6: push   rbx
    0x27e03c7: sub    rsp,0x1e8
    0x27e03ce: mov    r15,QWORD PTR [rip+0x133093b]        # 3b10d10 <GameCore::Cache::PlayerInfluence::EventStream::Manager::OnInfluenceChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1330540>
    0x27e03d5: lea    r12,[rsp+0x1d0]
    0x27e03dd: mov    rdi,r12
    0x27e03e0: mov    rsi,r15
    0x27e03e3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e03e8: mov    r14,QWORD PTR [rip+0x132e949]        # 3b0ed38 <GameCore::Cache::PlayerInfluence::EventStream::Manager::OnPlayerInfluenceCacheUpdate(GameCore::Events::CacheEventData const&)+0x132e558>
    0x27e03ef: lea    rbx,[rsp+0x1b8]
    0x27e03f7: mov    rdi,rbx
    0x27e03fa: mov    rsi,r14
    0x27e03fd: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e0402: mov    edi,0xd35e571d
    0x27e0407: mov    rsi,r12
    0x27e040a: mov    rdx,rbx
    0x27e040d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e0412: lea    r12,[rsp+0x1a0]
    0x27e041a: mov    rdi,r12
    0x27e041d: mov    rsi,r15
    0x27e0420: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e0425: lea    rbx,[rsp+0x188]
    0x27e042d: mov    rdi,rbx
    0x27e0430: mov    rsi,r14
    0x27e0433: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e0438: mov    edi,0x65c1d0a2
    0x27e043d: mov    rsi,r12
    0x27e0440: mov    rdx,rbx
    0x27e0443: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e0448: mov    rsi,QWORD PTR [rip+0x1327199]        # 3b075e8 <GameCore::Cache::PlayerInfluence::EventStream::Manager::OnLevyCounterChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1326de8>
    0x27e044f: lea    r15,[rsp+0x170]
    0x27e0457: mov    rdi,r15
    0x27e045a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e045f: lea    rbx,[rsp+0x158]
    0x27e0467: mov    rdi,rbx
    0x27e046a: mov    rsi,r14
    0x27e046d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e0472: mov    edi,0xf2f69b23
    0x27e0477: mov    rsi,r15
    0x27e047a: mov    rdx,rbx
    0x27e047d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e0482: mov    r15,QWORD PTR [rip+0x132f2b7]        # 3b0f740 <GameCore::Cache::PlayerInfluence::EventStream::Manager::OnDiplomacyPairUpdated(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x132ef30>
    0x27e0489: lea    r12,[rsp+0x140]
    0x27e0491: mov    rdi,r12
    0x27e0494: mov    rsi,r15
    0x27e0497: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e049c: lea    rbx,[rsp+0x128]
    0x27e04a4: mov    rdi,rbx
    0x27e04a7: mov    rsi,r14
    0x27e04aa: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e04af: mov    edi,0x133d411c
    0x27e04b4: mov    rsi,r12
    0x27e04b7: mov    rdx,rbx
    0x27e04ba: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e04bf: lea    r12,[rsp+0x110]
    0x27e04c7: mov    rdi,r12
    0x27e04ca: mov    rsi,r15
    0x27e04cd: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e04d2: lea    rbx,[rsp+0xf8]
    0x27e04da: mov    rdi,rbx
    0x27e04dd: mov    rsi,r14
    0x27e04e0: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e04e5: mov    edi,0x8b3bf96
    0x27e04ea: mov    rsi,r12
    0x27e04ed: mov    rdx,rbx
    0x27e04f0: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e04f5: lea    r12,[rsp+0xe0]
    0x27e04fd: mov    rdi,r12
    0x27e0500: mov    rsi,r15
    0x27e0503: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e0508: lea    rbx,[rsp+0xc8]
    0x27e0510: mov    rdi,rbx
    0x27e0513: mov    rsi,r14
    0x27e0516: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e051b: mov    edi,0x892f171c
    0x27e0520: mov    rsi,r12
    0x27e0523: mov    rdx,rbx
    0x27e0526: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e052b: lea    r12,[rsp+0xb0]
    0x27e0533: mov    rdi,r12
    0x27e0536: mov    rsi,r15
    0x27e0539: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e053e: lea    rbx,[rsp+0x98]
    0x27e0546: mov    rdi,rbx
    0x27e0549: mov    rsi,r14
    0x27e054c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e0551: mov    edi,0x7dddaff1
    0x27e0556: mov    rsi,r12
    0x27e0559: mov    rdx,rbx
    0x27e055c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e0561: lea    r12,[rsp+0x80]
    0x27e0569: mov    rdi,r12
    0x27e056c: mov    rsi,r15
    0x27e056f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e0574: lea    rbx,[rsp+0x68]
    0x27e0579: mov    rdi,rbx
    0x27e057c: mov    rsi,r14
    0x27e057f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e0584: mov    edi,0x41d2c9c0
    0x27e0589: mov    rsi,r12
    0x27e058c: mov    rdx,rbx
    0x27e058f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e0594: mov    r15,QWORD PTR [rip+0x133550d]        # 3b15aa8 <GameCore::Cache::PlayerInfluence::EventStream::Manager::OnInfluenceChangedByCity(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1335278>
    0x27e059b: lea    r12,[rsp+0x50]
    0x27e05a0: mov    rdi,r12
    0x27e05a3: mov    rsi,r15
    0x27e05a6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e05ab: lea    rbx,[rsp+0x38]
    0x27e05b0: mov    rdi,rbx
    0x27e05b3: mov    rsi,r14
    0x27e05b6: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e05bb: mov    edi,0x2b1ba0f8
    0x27e05c0: mov    rsi,r12
    0x27e05c3: mov    rdx,rbx
    0x27e05c6: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e05cb: lea    r12,[rsp+0x20]
    0x27e05d0: mov    rdi,r12
    0x27e05d3: mov    rsi,r15
    0x27e05d6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e05db: lea    rbx,[rsp+0x8]
    0x27e05e0: mov    rdi,rbx
    0x27e05e3: mov    rsi,r14
    0x27e05e6: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e05eb: mov    edi,0x29115d4a
    0x27e05f0: mov    rsi,r12
    0x27e05f3: mov    rdx,rbx
    0x27e05f6: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e05fb: add    rsp,0x1e8
    0x27e0602: pop    rbx
    0x27e0603: pop    r12
    0x27e0605: pop    r14
    0x27e0607: pop    r15
    0x27e0609: ret
    */
    throw "TODO: reconstruct 0x27e03c0";
}
// XP2 pending 0x27e0620
void GameCore::Cache::PlayerInfluence::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27e0620: ret
    */
    throw "TODO: reconstruct 0x27e0620";
}
// XP2 pending 0x27e07d0
void GameCore::Cache::PlayerInfluence::EventStream::Manager::OnInfluenceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27e07d0: mov    esi,DWORD PTR [rsi+0x50]
    0x27e07d3: jmp    1f180b0 <GameCore::Cache::PlayerInfluence::EventStream::Manager::PublishInfluenceCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27e07d0";
}
// XP2 pending 0x27e0810
void GameCore::Cache::PlayerInfluence::EventStream::Manager::OnDiplomacyPairUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27e0810: push   rbp
    0x27e0811: push   rbx
    0x27e0812: push   rax
    0x27e0813: mov    rbx,rsi
    0x27e0816: mov    ebp,edi
    0x27e0818: mov    esi,DWORD PTR [rbx+0x50]
    0x27e081b: call   1f180b0 <GameCore::Cache::PlayerInfluence::EventStream::Manager::PublishInfluenceCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27e0820: mov    esi,DWORD PTR [rbx+0x54]
    0x27e0823: mov    edi,ebp
    0x27e0825: add    rsp,0x8
    0x27e0829: pop    rbx
    0x27e082a: pop    rbp
    0x27e082b: jmp    1f180b0 <GameCore::Cache::PlayerInfluence::EventStream::Manager::PublishInfluenceCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27e0810";
}
// XP2 pending 0x27e0800
void GameCore::Cache::PlayerInfluence::EventStream::Manager::OnLevyCounterChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27e0800: mov    esi,DWORD PTR [rsi+0x50]
    0x27e0803: jmp    1f180b0 <GameCore::Cache::PlayerInfluence::EventStream::Manager::PublishInfluenceCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27e0800";
}
// XP2 pending 0x27e0830
void GameCore::Cache::PlayerInfluence::EventStream::Manager::OnInfluenceChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27e0830: push   rbp
    0x27e0831: push   rbx
    0x27e0832: push   rax
    0x27e0833: mov    rbx,rsi
    0x27e0836: mov    ebp,edi
    0x27e0838: add    rbx,0x18
    0x27e083c: mov    rdi,rbx
    0x27e083f: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27e0844: test   al,al
    0x27e0846: je     27e085f
    0x27e0848: mov    rdi,rbx
    0x27e084b: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27e0850: mov    edi,ebp
    0x27e0852: mov    esi,eax
    0x27e0854: add    rsp,0x8
    0x27e0858: pop    rbx
    0x27e0859: pop    rbp
    0x27e085a: jmp    1f180b0 <GameCore::Cache::PlayerInfluence::EventStream::Manager::PublishInfluenceCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27e085f: add    rsp,0x8
    0x27e0863: pop    rbx
    0x27e0864: pop    rbp
    0x27e0865: ret
    */
    throw "TODO: reconstruct 0x27e0830";
}
// XP2 pending 0x27e07e0
void GameCore::Cache::PlayerInfluence::EventStream::Manager::OnPlayerInfluenceCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27e07e0: cmp    DWORD PTR [rdi+0x8],0x2c0ff2f9
    0x27e07e7: jne    27e07f1
    0x27e07e9: mov    edi,DWORD PTR [rdi+0xc]
    0x27e07ec: jmp    1f9dbb0 <GameCore::Cache::PlayerInfluence::EventStream::Manager::Process(unsigned int)@plt>
    0x27e07f1: ret
    */
    throw "TODO: reconstruct 0x27e07e0";
}
#endif // XP2 scaffold
