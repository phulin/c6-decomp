
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerCulture::EventStream::Entry
// XP2 pending 0x27ccd60
GameCore::Cache::PlayerCulture::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27ccd60: push   rbx
    0x27ccd61: mov    rbx,rdi
    0x27ccd64: lea    rdi,[rbx+0x8]
    0x27ccd68: call   1f36e40 <GameCore::Cache::Player::Culture::Values::Values()@plt>
    0x27ccd6d: xorps  xmm0,xmm0
    0x27ccd70: movups XMMWORD PTR [rbx+0x148],xmm0
    0x27ccd77: mov    QWORD PTR [rbx+0x158],0x0
    0x27ccd82: pop    rbx
    0x27ccd83: ret
    */
    throw "TODO: reconstruct 0x27ccd60";
}
// XP2 pending 0x27cd740
GameCore::Cache::PlayerCulture::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27cd740: push   rbx
    0x27cd741: mov    rbx,rdi
    0x27cd744: lea    rdi,[rbx+0x148]
    0x27cd74b: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x27cd750: add    rbx,0x8
    0x27cd754: mov    rdi,rbx
    0x27cd757: pop    rbx
    0x27cd758: jmp    1e6a9e0 <GameCore::Cache::Player::Culture::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27cd740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerCulture::EventStream::Manager
// XP2 pending 0x27cc7d0
GameCore::Cache::PlayerCulture::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27cc7d0: push   rbx
    0x27cc7d1: mov    rbx,rdi
    0x27cc7d4: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27cc7d9: mov    rax,QWORD PTR [rip+0x1345698]        # 3b11e78 <vtable for GameCore::Cache::PlayerCulture::EventStream::Manager+0x59f58>
    0x27cc7e0: add    rax,0x10
    0x27cc7e4: mov    QWORD PTR [rbx],rax
    0x27cc7e7: pop    rbx
    0x27cc7e8: ret
    */
    throw "TODO: reconstruct 0x27cc7d0";
}
// XP2 pending 0x27cc4a0
uint GameCore::Cache::PlayerCulture::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27cc4a0: push   rbp
    0x27cc4a1: push   r15
    0x27cc4a3: push   r14
    0x27cc4a5: push   r12
    0x27cc4a7: push   rbx
    0x27cc4a8: sub    rsp,0x10
    0x27cc4ac: mov    rbx,rdi
    0x27cc4af: lea    rbp,[rip+0x1436c8a]        # 3c03140 <GameCore::Cache::PlayerCulture::EventStream::ms_aEventInstances>
    0x27cc4b6: mov    rdi,rbp
    0x27cc4b9: call   1e21c60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::Alloc()@plt>
    0x27cc4be: mov    r14d,eax
    0x27cc4c1: mov    rdi,rbp
    0x27cc4c4: mov    esi,r14d
    0x27cc4c7: call   1f86a00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::operator[](unsigned int)@plt>
    0x27cc4cc: mov    rbp,rax
    0x27cc4cf: mov    rdi,rbx
    0x27cc4d2: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27cc4d7: mov    r15,rax
    0x27cc4da: mov    rdi,rbx
    0x27cc4dd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27cc4e2: mov    DWORD PTR [rbp+0x0],eax
    0x27cc4e5: lea    rsi,[rbp+0x8]
    0x27cc4e9: mov    rdi,r15
    0x27cc4ec: call   1e85fc0 <GameCore::Cache::Player::Culture::Fill(GameCore::Player::Culture const*, GameCore::Cache::Player::Culture::Values&)@plt>
    0x27cc4f1: lea    rbx,[rbp+0x148]
    0x27cc4f8: sub    rbp,0xffffffffffffff80
    0x27cc4fc: lea    r12,[rsp+0x8]
    0x27cc501: mov    rdi,r12
    0x27cc504: mov    rsi,rbp
    0x27cc507: call   1f54110 <GameAttribute::Value() const@plt>
    0x27cc50c: mov    rdi,r15
    0x27cc50f: mov    rsi,rbx
    0x27cc512: mov    rdx,r12
    0x27cc515: call   1f134c0 <GameCore::Cache::Player::Culture::GetTurnsLeftForCivics(GameCore::Player::Culture const*, std::__1::vector<int, std::__1::allocator<int> >&, FixedPointT<8u>)@plt>
    0x27cc51a: mov    eax,r14d
    0x27cc51d: add    rsp,0x10
    0x27cc521: pop    rbx
    0x27cc522: pop    r12
    0x27cc524: pop    r14
    0x27cc526: pop    r15
    0x27cc528: pop    rbp
    0x27cc529: ret
    */
    throw "TODO: reconstruct 0x27cc4a0";
}
// XP2 pending 0x27cc530
void GameCore::Cache::PlayerCulture::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27cc530: push   r14
    0x27cc532: push   rbx
    0x27cc533: push   rax
    0x27cc534: mov    ebx,edi
    0x27cc536: lea    rdi,[rip+0x1436c03]        # 3c03140 <GameCore::Cache::PlayerCulture::EventStream::ms_aEventInstances>
    0x27cc53d: mov    esi,ebx
    0x27cc53f: call   1e09b50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::is_element_valid(unsigned int) const@plt>
    0x27cc544: test   al,al
    0x27cc546: je     27cc587
    0x27cc548: lea    rdi,[rip+0x1436bf1]        # 3c03140 <GameCore::Cache::PlayerCulture::EventStream::ms_aEventInstances>
    0x27cc54f: mov    esi,ebx
    0x27cc551: call   1f86a00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::operator[](unsigned int)@plt>
    0x27cc556: mov    r14,rax
    0x27cc559: mov    edi,DWORD PTR [r14]
    0x27cc55c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27cc561: mov    rdi,rax
    0x27cc564: call   1f557d0 <GameCore::Cache::Player::Instance::EditCulture()@plt>
    0x27cc569: mov    edx,0x1
    0x27cc56e: mov    rdi,rax
    0x27cc571: mov    rsi,r14
    0x27cc574: call   1f1a060 <GameCore::Cache::Player::Culture::Update(GameCore::Cache::PlayerCulture::EventStream::Entry const&, bool)@plt>
    0x27cc579: mov    edi,ebx
    0x27cc57b: add    rsp,0x8
    0x27cc57f: pop    rbx
    0x27cc580: pop    r14
    0x27cc582: jmp    1f84300 <GameCore::Cache::PlayerCulture::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27cc587: add    rsp,0x8
    0x27cc58b: pop    rbx
    0x27cc58c: pop    r14
    0x27cc58e: ret
    */
    throw "TODO: reconstruct 0x27cc530";
}
// XP2 pending 0x27cc590
void GameCore::Cache::PlayerCulture::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27cc590: mov    eax,edi
    0x27cc592: lea    rdi,[rip+0x1436ba7]        # 3c03140 <GameCore::Cache::PlayerCulture::EventStream::ms_aEventInstances>
    0x27cc599: mov    esi,eax
    0x27cc59b: jmp    1e75210 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27cc590";
}
// XP2 pending 0x27cc5a0
void GameCore::Cache::PlayerCulture::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27cc5a0: lea    rdi,[rip+0x1436b99]        # 3c03140 <GameCore::Cache::PlayerCulture::EventStream::ms_aEventInstances>
    0x27cc5a7: jmp    1f6e590 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27cc5a0";
}
// XP2 pending 0x27cbd50
void GameCore::Cache::PlayerCulture::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27cbd50: push   rbx
    0x27cbd51: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27cbd56: lea    rdx,[rip+0x74907f]        # 2f14ddc <typeinfo name for GameCore::Cache::PlayerAi::EventStream::Manager+0x6c>
    0x27cbd5d: mov    edi,0x8
    0x27cbd62: mov    ecx,0x20
    0x27cbd67: mov    r8d,0x33
    0x27cbd6d: xor    r9d,r9d
    0x27cbd70: mov    esi,eax
    0x27cbd72: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27cbd77: mov    rbx,rax
    0x27cbd7a: mov    rdi,rbx
    0x27cbd7d: call   1f3d690 <GameCore::Cache::PlayerCulture::EventStream::Manager::Manager()@plt>
    0x27cbd82: mov    rdi,rbx
    0x27cbd85: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27cbd8a: lea    rdi,[rip+0x7885c2]        # 2f54353 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x93>
    0x27cbd91: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27cbd96: pop    rbx
    0x27cbd97: jmp    1f20160 <GameCore::Cache::PlayerCulture::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27cbd50";
}
// XP2 pending 0x27cc3d0
void GameCore::Cache::PlayerCulture::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27cc3d0: lea    rdi,[rip+0x1436d69]        # 3c03140 <GameCore::Cache::PlayerCulture::EventStream::ms_aEventInstances>
    0x27cc3d7: jmp    1f77b40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27cc3d0";
}
// XP2 pending 0x27cc6e0
void GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27cc6e0: push   rbp
    0x27cc6e1: push   r15
    0x27cc6e3: push   r14
    0x27cc6e5: push   rbx
    0x27cc6e6: push   rax
    0x27cc6e7: mov    ebp,esi
    0x27cc6e9: mov    r14d,edi
    0x27cc6ec: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27cc6f1: mov    rdi,rax
    0x27cc6f4: mov    esi,ebp
    0x27cc6f6: call   1f767c0 <GameCore::Player::Manager::EditValidPlayer(GameCore::PlayerTypes)@plt>
    0x27cc6fb: test   rax,rax
    0x27cc6fe: je     27cc73f
    0x27cc700: xor    esi,esi
    0x27cc702: mov    rdi,rax
    0x27cc705: call   1e083e0 <GameCore::Cache::PlayerCulture::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27cc70a: mov    ebp,eax
    0x27cc70c: cmp    ebp,0xffffffff
    0x27cc70f: je     27cc73f
    0x27cc711: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27cc716: mov    rbx,rax
    0x27cc719: mov    rax,QWORD PTR [rbx]
    0x27cc71c: mov    r15,QWORD PTR [rax+0xb8]
    0x27cc723: mov    rdi,rsp
    0x27cc726: mov    esi,0x3afc843a
    0x27cc72b: mov    edx,ebp
    0x27cc72d: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27cc732: mov    rdx,QWORD PTR [rsp]
    0x27cc736: mov    rdi,rbx
    0x27cc739: mov    esi,r14d
    0x27cc73c: call   r15
    0x27cc73f: add    rsp,0x8
    0x27cc743: pop    rbx
    0x27cc744: pop    r14
    0x27cc746: pop    r15
    0x27cc748: pop    rbp
    0x27cc749: ret
    */
    throw "TODO: reconstruct 0x27cc6e0";
}
// XP2 pending 0x27cc3f0
const char * GameCore::Cache::PlayerCulture::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27cc3f0: lea    rax,[rip+0x743e38]        # 2f1022f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x26f>
    0x27cc3f7: ret
    */
    throw "TODO: reconstruct 0x27cc3f0";
}
// XP2 pending 0x27cc400
void GameCore::Cache::PlayerCulture::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27cc400: push   rbp
    0x27cc401: push   r14
    0x27cc403: push   rbx
    0x27cc404: sub    rsp,0x20
    0x27cc408: mov    rbx,rsi
    0x27cc40b: lea    r14,[rsp+0x8]
    0x27cc410: mov    rdi,r14
    0x27cc413: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27cc418: mov    rdi,rbx
    0x27cc41b: mov    rsi,r14
    0x27cc41e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27cc423: mov    rdi,rbx
    0x27cc426: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27cc42b: mov    DWORD PTR [rax],0x3afc843a
    0x27cc431: lea    r14,[rip+0x1436d08]        # 3c03140 <GameCore::Cache::PlayerCulture::EventStream::ms_aEventInstances>
    0x27cc438: mov    rdi,r14
    0x27cc43b: call   1f1c950 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::size() const@plt>
    0x27cc440: mov    ebp,eax
    0x27cc442: mov    rdi,rbx
    0x27cc445: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27cc44a: mov    DWORD PTR [rax+0x4],ebp
    0x27cc44d: mov    rdi,r14
    0x27cc450: call   1e067f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::capacity() const@plt>
    0x27cc455: mov    ebp,eax
    0x27cc457: mov    rdi,rbx
    0x27cc45a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27cc45f: mov    DWORD PTR [rax+0x8],ebp
    0x27cc462: mov    rdi,r14
    0x27cc465: call   1f345c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::entry_size() const@plt>
    0x27cc46a: mov    ebp,eax
    0x27cc46c: mov    rdi,rbx
    0x27cc46f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27cc474: mov    DWORD PTR [rax+0x14],ebp
    0x27cc477: mov    rdi,r14
    0x27cc47a: call   1e98cd0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::max_allocated() const@plt>
    0x27cc47f: mov    ebp,eax
    0x27cc481: mov    rdi,rbx
    0x27cc484: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27cc489: mov    DWORD PTR [rax+0xc],ebp
    0x27cc48c: add    rsp,0x20
    0x27cc490: pop    rbx
    0x27cc491: pop    r14
    0x27cc493: pop    rbp
    0x27cc494: ret
    */
    throw "TODO: reconstruct 0x27cc400";
}
// XP2 pending 0x27cbda0
void GameCore::Cache::PlayerCulture::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27cbda0: push   rbp
    0x27cbda1: push   r15
    0x27cbda3: push   r14
    0x27cbda5: push   r13
    0x27cbda7: push   r12
    0x27cbda9: push   rbx
    0x27cbdaa: sub    rsp,0x548
    0x27cbdb1: mov    r14,QWORD PTR [rip+0x1354b10]        # 3b208c8 <GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureYieldChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1354318>
    0x27cbdb8: lea    r15,[rsp+0x530]
    0x27cbdc0: mov    rdi,r15
    0x27cbdc3: mov    rsi,r14
    0x27cbdc6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cbdcb: mov    r12,QWORD PTR [rip+0x135608e]        # 3b21e60 <GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate(GameCore::Events::CacheEventData const&)+0x13558a0>
    0x27cbdd2: lea    rbx,[rsp+0x518]
    0x27cbdda: mov    rdi,rbx
    0x27cbddd: mov    rsi,r12
    0x27cbde0: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cbde5: mov    edi,0x8aba2360
    0x27cbdea: mov    rsi,r15
    0x27cbded: mov    rdx,rbx
    0x27cbdf0: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cbdf5: mov    r15,QWORD PTR [rip+0x134ceec]        # 3b18ce8 <GameCore::Cache::PlayerCulture::EventStream::Manager::OnGovernmentChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x134c708>
    0x27cbdfc: lea    r13,[rsp+0x500]
    0x27cbe04: mov    rdi,r13
    0x27cbe07: mov    rsi,r15
    0x27cbe0a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cbe0f: lea    rbx,[rsp+0x4e8]
    0x27cbe17: mov    rdi,rbx
    0x27cbe1a: mov    rsi,r12
    0x27cbe1d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cbe22: mov    edi,0x90fb33e4
    0x27cbe27: mov    rsi,r13
    0x27cbe2a: mov    rdx,rbx
    0x27cbe2d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cbe32: lea    r13,[rsp+0x4d0]
    0x27cbe3a: mov    rdi,r13
    0x27cbe3d: mov    rsi,r15
    0x27cbe40: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cbe45: lea    rbx,[rsp+0x4b8]
    0x27cbe4d: mov    rdi,rbx
    0x27cbe50: mov    rsi,r12
    0x27cbe53: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cbe58: mov    edi,0x862d3681
    0x27cbe5d: mov    rsi,r13
    0x27cbe60: mov    rdx,rbx
    0x27cbe63: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cbe68: lea    r13,[rsp+0x4a0]
    0x27cbe70: mov    rdi,r13
    0x27cbe73: mov    rsi,r15
    0x27cbe76: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cbe7b: lea    rbx,[rsp+0x488]
    0x27cbe83: mov    rdi,rbx
    0x27cbe86: mov    rsi,r12
    0x27cbe89: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cbe8e: mov    edi,0x77838837
    0x27cbe93: mov    rsi,r13
    0x27cbe96: mov    rdx,rbx
    0x27cbe99: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cbe9e: mov    r15,QWORD PTR [rip+0x133ed53]        # 3b0abf8 <GameCore::Cache::PlayerCulture::EventStream::Manager::OnGovernmentPolicyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x133e608>
    0x27cbea5: lea    r13,[rsp+0x470]
    0x27cbead: mov    rdi,r13
    0x27cbeb0: mov    rsi,r15
    0x27cbeb3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cbeb8: lea    rbx,[rsp+0x458]
    0x27cbec0: mov    rdi,rbx
    0x27cbec3: mov    rsi,r12
    0x27cbec6: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cbecb: mov    edi,0x44855c91
    0x27cbed0: mov    rsi,r13
    0x27cbed3: mov    rdx,rbx
    0x27cbed6: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cbedb: mov    rsi,QWORD PTR [rip+0x1343f76]        # 3b0fe58 <GameCore::Cache::PlayerCulture::EventStream::Manager::OnGovernmentPolicyObsoleted(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1343828>
    0x27cbee2: lea    r13,[rsp+0x440]
    0x27cbeea: mov    rdi,r13
    0x27cbeed: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cbef2: lea    rbx,[rsp+0x428]
    0x27cbefa: mov    rdi,rbx
    0x27cbefd: mov    rsi,r12
    0x27cbf00: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cbf05: mov    edi,0xd127ff37
    0x27cbf0a: mov    rsi,r13
    0x27cbf0d: mov    rdx,rbx
    0x27cbf10: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cbf15: lea    r13,[rsp+0x410]
    0x27cbf1d: mov    rdi,r13
    0x27cbf20: mov    rsi,r15
    0x27cbf23: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cbf28: lea    rbx,[rsp+0x3f8]
    0x27cbf30: mov    rdi,rbx
    0x27cbf33: mov    rsi,r12
    0x27cbf36: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cbf3b: mov    edi,0xd559f80d
    0x27cbf40: mov    rsi,r13
    0x27cbf43: mov    rdx,rbx
    0x27cbf46: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cbf4b: mov    rsi,QWORD PTR [rip+0x135568e]        # 3b215e0 <GameCore::Cache::PlayerCulture::EventStream::Manager::OnCivicsUnlocked(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1354f70>
    0x27cbf52: lea    r15,[rsp+0x3e0]
    0x27cbf5a: mov    rdi,r15
    0x27cbf5d: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cbf62: lea    rbx,[rsp+0x3c8]
    0x27cbf6a: mov    rdi,rbx
    0x27cbf6d: mov    rsi,r12
    0x27cbf70: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cbf75: mov    edi,0xa981150
    0x27cbf7a: mov    rsi,r15
    0x27cbf7d: mov    rdx,rbx
    0x27cbf80: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cbf85: mov    r15,QWORD PTR [rip+0x135556c]        # 3b214f8 <GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureUpdated(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1354e78>
    0x27cbf8c: lea    r13,[rsp+0x3b0]
    0x27cbf94: mov    rdi,r13
    0x27cbf97: mov    rsi,r15
    0x27cbf9a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cbf9f: lea    rbx,[rsp+0x398]
    0x27cbfa7: mov    rdi,rbx
    0x27cbfaa: mov    rsi,r12
    0x27cbfad: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cbfb2: mov    edi,0x80f1366d
    0x27cbfb7: mov    rsi,r13
    0x27cbfba: mov    rdx,rbx
    0x27cbfbd: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cbfc2: lea    r13,[rsp+0x380]
    0x27cbfca: mov    rdi,r13
    0x27cbfcd: mov    rsi,r15
    0x27cbfd0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cbfd5: lea    rbx,[rsp+0x368]
    0x27cbfdd: mov    rdi,rbx
    0x27cbfe0: mov    rsi,r12
    0x27cbfe3: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cbfe8: mov    edi,0x6e63a083
    0x27cbfed: mov    rsi,r13
    0x27cbff0: mov    rdx,rbx
    0x27cbff3: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cbff8: lea    r13,[rsp+0x350]
    0x27cc000: mov    rdi,r13
    0x27cc003: mov    rsi,r15
    0x27cc006: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc00b: lea    rbx,[rsp+0x338]
    0x27cc013: mov    rdi,rbx
    0x27cc016: mov    rsi,r12
    0x27cc019: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc01e: mov    edi,0xf16721cf
    0x27cc023: mov    rsi,r13
    0x27cc026: mov    rdx,rbx
    0x27cc029: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc02e: lea    r13,[rsp+0x320]
    0x27cc036: mov    rdi,r13
    0x27cc039: mov    rsi,r15
    0x27cc03c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc041: lea    rbx,[rsp+0x308]
    0x27cc049: mov    rdi,rbx
    0x27cc04c: mov    rsi,r12
    0x27cc04f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc054: mov    edi,0x3feaad02
    0x27cc059: mov    rsi,r13
    0x27cc05c: mov    rdx,rbx
    0x27cc05f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc064: lea    r13,[rsp+0x2f0]
    0x27cc06c: mov    rdi,r13
    0x27cc06f: mov    rsi,r15
    0x27cc072: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc077: lea    rbx,[rsp+0x2d8]
    0x27cc07f: mov    rdi,rbx
    0x27cc082: mov    rsi,r12
    0x27cc085: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc08a: mov    edi,0x87667464
    0x27cc08f: mov    rsi,r13
    0x27cc092: mov    rdx,rbx
    0x27cc095: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc09a: lea    r13,[rsp+0x2c0]
    0x27cc0a2: mov    rdi,r13
    0x27cc0a5: mov    rsi,r15
    0x27cc0a8: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc0ad: lea    rbx,[rsp+0x2a8]
    0x27cc0b5: mov    rdi,rbx
    0x27cc0b8: mov    rsi,r12
    0x27cc0bb: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc0c0: mov    edi,0xc5613042
    0x27cc0c5: mov    rsi,r13
    0x27cc0c8: mov    rdx,rbx
    0x27cc0cb: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc0d0: lea    r13,[rsp+0x290]
    0x27cc0d8: mov    rdi,r13
    0x27cc0db: mov    rsi,r15
    0x27cc0de: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc0e3: lea    rbx,[rsp+0x278]
    0x27cc0eb: mov    rdi,rbx
    0x27cc0ee: mov    rsi,r12
    0x27cc0f1: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc0f6: mov    edi,0xac2769a3
    0x27cc0fb: mov    rsi,r13
    0x27cc0fe: mov    rdx,rbx
    0x27cc101: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc106: lea    r13,[rsp+0x260]
    0x27cc10e: mov    rdi,r13
    0x27cc111: mov    rsi,r15
    0x27cc114: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc119: lea    rbx,[rsp+0x248]
    0x27cc121: mov    rdi,rbx
    0x27cc124: mov    rsi,r12
    0x27cc127: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc12c: mov    edi,0x486d648e
    0x27cc131: mov    rsi,r13
    0x27cc134: mov    rdx,rbx
    0x27cc137: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc13c: mov    r13,QWORD PTR [rip+0x13554dd]        # 3b21620 <GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureChangedByCity(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1354f90>
    0x27cc143: lea    rbx,[rsp+0x230]
    0x27cc14b: mov    rdi,rbx
    0x27cc14e: mov    rsi,r13
    0x27cc151: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc156: lea    rbp,[rsp+0x218]
    0x27cc15e: mov    rdi,rbp
    0x27cc161: mov    rsi,r12
    0x27cc164: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc169: mov    edi,0x2b1ba0f8
    0x27cc16e: mov    rsi,rbx
    0x27cc171: mov    rdx,rbp
    0x27cc174: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc179: lea    rbx,[rsp+0x200]
    0x27cc181: mov    rdi,rbx
    0x27cc184: mov    rsi,r13
    0x27cc187: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc18c: lea    rbp,[rsp+0x1e8]
    0x27cc194: mov    rdi,rbp
    0x27cc197: mov    rsi,r12
    0x27cc19a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc19f: mov    edi,0x53f22816
    0x27cc1a4: mov    rsi,rbx
    0x27cc1a7: mov    rdx,rbp
    0x27cc1aa: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc1af: lea    rbx,[rsp+0x1d0]
    0x27cc1b7: mov    rdi,rbx
    0x27cc1ba: mov    rsi,r13
    0x27cc1bd: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc1c2: lea    rbp,[rsp+0x1b8]
    0x27cc1ca: mov    rdi,rbp
    0x27cc1cd: mov    rsi,r12
    0x27cc1d0: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc1d5: mov    edi,0x10419f1f
    0x27cc1da: mov    rsi,rbx
    0x27cc1dd: mov    rdx,rbp
    0x27cc1e0: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc1e5: lea    rbx,[rsp+0x1a0]
    0x27cc1ed: mov    rdi,rbx
    0x27cc1f0: mov    rsi,r13
    0x27cc1f3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc1f8: lea    rbp,[rsp+0x188]
    0x27cc200: mov    rdi,rbp
    0x27cc203: mov    rsi,r12
    0x27cc206: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc20b: mov    edi,0xe808a01e
    0x27cc210: mov    rsi,rbx
    0x27cc213: mov    rdx,rbp
    0x27cc216: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc21b: lea    rbx,[rsp+0x170]
    0x27cc223: mov    rdi,rbx
    0x27cc226: mov    rsi,r13
    0x27cc229: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc22e: lea    rbp,[rsp+0x158]
    0x27cc236: mov    rdi,rbp
    0x27cc239: mov    rsi,r12
    0x27cc23c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc241: mov    edi,0xc2f385c0
    0x27cc246: mov    rsi,rbx
    0x27cc249: mov    rdx,rbp
    0x27cc24c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc251: lea    rbx,[rsp+0x140]
    0x27cc259: mov    rdi,rbx
    0x27cc25c: mov    rsi,r13
    0x27cc25f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc264: lea    rbp,[rsp+0x128]
    0x27cc26c: mov    rdi,rbp
    0x27cc26f: mov    rsi,r12
    0x27cc272: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc277: mov    edi,0xe66012a7
    0x27cc27c: mov    rsi,rbx
    0x27cc27f: mov    rdx,rbp
    0x27cc282: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc287: lea    rbx,[rsp+0x110]
    0x27cc28f: mov    rdi,rbx
    0x27cc292: mov    rsi,r13
    0x27cc295: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc29a: lea    rbp,[rsp+0xf8]
    0x27cc2a2: mov    rdi,rbp
    0x27cc2a5: mov    rsi,r12
    0x27cc2a8: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc2ad: mov    edi,0x418bc436
    0x27cc2b2: mov    rsi,rbx
    0x27cc2b5: mov    rdx,rbp
    0x27cc2b8: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc2bd: lea    rbx,[rsp+0xe0]
    0x27cc2c5: mov    rdi,rbx
    0x27cc2c8: mov    rsi,r13
    0x27cc2cb: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc2d0: lea    rbp,[rsp+0xc8]
    0x27cc2d8: mov    rdi,rbp
    0x27cc2db: mov    rsi,r12
    0x27cc2de: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc2e3: mov    edi,0xef1e2348
    0x27cc2e8: mov    rsi,rbx
    0x27cc2eb: mov    rdx,rbp
    0x27cc2ee: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc2f3: lea    rbx,[rsp+0xb0]
    0x27cc2fb: mov    rdi,rbx
    0x27cc2fe: mov    rsi,r13
    0x27cc301: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc306: lea    rbp,[rsp+0x98]
    0x27cc30e: mov    rdi,rbp
    0x27cc311: mov    rsi,r12
    0x27cc314: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc319: mov    edi,0xe05ec908
    0x27cc31e: mov    rsi,rbx
    0x27cc321: mov    rdx,rbp
    0x27cc324: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc329: lea    rbx,[rsp+0x80]
    0x27cc331: mov    rdi,rbx
    0x27cc334: mov    rsi,r14
    0x27cc337: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc33c: lea    rbp,[rsp+0x68]
    0x27cc341: mov    rdi,rbp
    0x27cc344: mov    rsi,r12
    0x27cc347: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc34c: mov    edi,0xd35e571d
    0x27cc351: mov    rsi,rbx
    0x27cc354: mov    rdx,rbp
    0x27cc357: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc35c: lea    rbx,[rsp+0x50]
    0x27cc361: mov    rdi,rbx
    0x27cc364: mov    rsi,r14
    0x27cc367: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc36c: lea    rbp,[rsp+0x38]
    0x27cc371: mov    rdi,rbp
    0x27cc374: mov    rsi,r12
    0x27cc377: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc37c: mov    edi,0x8953f126
    0x27cc381: mov    rsi,rbx
    0x27cc384: mov    rdx,rbp
    0x27cc387: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc38c: lea    rbx,[rsp+0x20]
    0x27cc391: mov    rdi,rbx
    0x27cc394: mov    rsi,r15
    0x27cc397: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cc39c: lea    rbp,[rsp+0x8]
    0x27cc3a1: mov    rdi,rbp
    0x27cc3a4: mov    rsi,r12
    0x27cc3a7: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cc3ac: mov    edi,0xe5999d60
    0x27cc3b1: mov    rsi,rbx
    0x27cc3b4: mov    rdx,rbp
    0x27cc3b7: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cc3bc: add    rsp,0x548
    0x27cc3c3: pop    rbx
    0x27cc3c4: pop    r12
    0x27cc3c6: pop    r13
    0x27cc3c8: pop    r14
    0x27cc3ca: pop    r15
    0x27cc3cc: pop    rbp
    0x27cc3cd: ret
    */
    throw "TODO: reconstruct 0x27cbda0";
}
// XP2 pending 0x27cc3e0
void GameCore::Cache::PlayerCulture::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27cc3e0: ret
    */
    throw "TODO: reconstruct 0x27cc3e0";
}
// XP2 pending 0x27cc5b0
void GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureYieldChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27cc5b0: mov    esi,DWORD PTR [rsi+0x50]
    0x27cc5b3: jmp    1f0de10 <GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27cc5b0";
}
// XP2 pending 0x27cc5e0
void GameCore::Cache::PlayerCulture::EventStream::Manager::OnGovernmentChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27cc5e0: mov    esi,DWORD PTR [rsi+0x50]
    0x27cc5e3: jmp    1f0de10 <GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27cc5e0";
}
// XP2 pending 0x27cc5f0
void GameCore::Cache::PlayerCulture::EventStream::Manager::OnGovernmentPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27cc5f0: push   r14
    0x27cc5f2: push   rbx
    0x27cc5f3: push   rax
    0x27cc5f4: mov    r14,rsi
    0x27cc5f7: mov    ebx,edi
    0x27cc5f9: mov    edi,0xe05ec908
    0x27cc5fe: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27cc603: test   al,al
    0x27cc605: jne    27cc615
    0x27cc607: mov    edi,0xd559f80d
    0x27cc60c: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27cc611: test   al,al
    0x27cc613: je     27cc61d
    0x27cc615: add    rsp,0x8
    0x27cc619: pop    rbx
    0x27cc61a: pop    r14
    0x27cc61c: ret
    0x27cc61d: mov    esi,DWORD PTR [r14+0x50]
    0x27cc621: mov    edi,ebx
    0x27cc623: add    rsp,0x8
    0x27cc627: pop    rbx
    0x27cc628: pop    r14
    0x27cc62a: jmp    1f0de10 <GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27cc5f0";
}
// XP2 pending 0x27cc630
void GameCore::Cache::PlayerCulture::EventStream::Manager::OnGovernmentPolicyObsoleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27cc630: push   r14
    0x27cc632: push   rbx
    0x27cc633: push   rax
    0x27cc634: mov    r14,rsi
    0x27cc637: mov    ebx,edi
    0x27cc639: mov    edi,0xe05ec908
    0x27cc63e: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27cc643: test   al,al
    0x27cc645: jne    27cc655
    0x27cc647: mov    edi,0xd559f80d
    0x27cc64c: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27cc651: test   al,al
    0x27cc653: je     27cc65d
    0x27cc655: add    rsp,0x8
    0x27cc659: pop    rbx
    0x27cc65a: pop    r14
    0x27cc65c: ret
    0x27cc65d: mov    esi,DWORD PTR [r14+0x50]
    0x27cc661: mov    edi,ebx
    0x27cc663: add    rsp,0x8
    0x27cc667: pop    rbx
    0x27cc668: pop    r14
    0x27cc66a: jmp    1f0de10 <GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27cc630";
}
// XP2 pending 0x27cc670
void GameCore::Cache::PlayerCulture::EventStream::Manager::OnCivicsUnlocked(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27cc670: mov    esi,DWORD PTR [rsi+0x50]
    0x27cc673: jmp    1f0de10 <GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27cc670";
}
// XP2 pending 0x27cc680
void GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27cc680: mov    esi,DWORD PTR [rsi+0x50]
    0x27cc683: jmp    1f0de10 <GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27cc680";
}
// XP2 pending 0x27cc690
void GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27cc690: push   rbp
    0x27cc691: push   rbx
    0x27cc692: push   rax
    0x27cc693: mov    rbx,rsi
    0x27cc696: mov    ebp,edi
    0x27cc698: mov    edi,0xe05ec908
    0x27cc69d: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27cc6a2: test   al,al
    0x27cc6a4: jne    27cc6b4
    0x27cc6a6: mov    edi,0xd559f80d
    0x27cc6ab: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27cc6b0: test   al,al
    0x27cc6b2: je     27cc6bb
    0x27cc6b4: add    rsp,0x8
    0x27cc6b8: pop    rbx
    0x27cc6b9: pop    rbp
    0x27cc6ba: ret
    0x27cc6bb: add    rbx,0x18
    0x27cc6bf: mov    rdi,rbx
    0x27cc6c2: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27cc6c7: mov    edi,ebp
    0x27cc6c9: mov    esi,eax
    0x27cc6cb: add    rsp,0x8
    0x27cc6cf: pop    rbx
    0x27cc6d0: pop    rbp
    0x27cc6d1: jmp    1f0de10 <GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27cc690";
}
// XP2 pending 0x27cc5c0
void GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27cc5c0: cmp    DWORD PTR [rdi+0x8],0x3afc843a
    0x27cc5c7: jne    27cc5d1
    0x27cc5c9: mov    edi,DWORD PTR [rdi+0xc]
    0x27cc5cc: jmp    1ebc830 <GameCore::Cache::PlayerCulture::EventStream::Manager::Process(unsigned int)@plt>
    0x27cc5d1: ret
    */
    throw "TODO: reconstruct 0x27cc5c0";
}
#endif // XP2 scaffold
