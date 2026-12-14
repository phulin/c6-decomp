
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerTreasury::EventStream::Entry
// XP2 pending 0x27f2090
GameCore::Cache::PlayerTreasury::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27f2090: push   r15
    0x27f2092: push   r14
    0x27f2094: push   r12
    0x27f2096: push   rbx
    0x27f2097: sub    rsp,0x28
    0x27f209b: mov    rbx,rdi
    0x27f209e: lea    rdi,[rbx+0x4]
    0x27f20a2: call   1ed1970 <GameCore::PlayerTreasury::Reflection::Variants1::Variants1()@plt>
    0x27f20a7: lea    r14,[rbx+0x20]
    0x27f20ab: lea    r15,[rsp+0x20]
    0x27f20b0: xor    esi,esi
    0x27f20b2: mov    rdi,r15
    0x27f20b5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27f20ba: lea    r12,[rsp+0x18]
    0x27f20bf: xor    esi,esi
    0x27f20c1: mov    rdi,r12
    0x27f20c4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27f20c9: mov    esi,0x1
    0x27f20ce: mov    rdi,r14
    0x27f20d1: mov    rdx,r15
    0x27f20d4: mov    rcx,r12
    0x27f20d7: call   1fa8c80 <GameAttribute::GameAttribute(bool, FixedPointT<8u>, FixedPointT<8u>)@plt>
    0x27f20dc: lea    rdi,[rsp+0x10]
    0x27f20e1: xor    esi,esi
    0x27f20e3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27f20e8: lea    rdi,[rsp+0x8]
    0x27f20ed: xor    esi,esi
    0x27f20ef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27f20f4: sub    rbx,0xffffffffffffff80
    0x27f20f8: lea    rdx,[rsp+0x10]
    0x27f20fd: lea    rcx,[rsp+0x8]
    0x27f2102: mov    esi,0x1
    0x27f2107: mov    rdi,rbx
    0x27f210a: call   1fa8c80 <GameAttribute::GameAttribute(bool, FixedPointT<8u>, FixedPointT<8u>)@plt>
    0x27f210f: add    rsp,0x28
    0x27f2113: pop    rbx
    0x27f2114: pop    r12
    0x27f2116: pop    r14
    0x27f2118: pop    r15
    0x27f211a: ret
    0x27f211b: mov    rbx,rax
    0x27f211e: mov    rdi,r14
    0x27f2121: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f2126: mov    rdi,rbx
    0x27f2129: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27f2090";
}
// XP2 pending 0x27f2ae0
GameCore::Cache::PlayerTreasury::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27f2ae0: push   rbx
    0x27f2ae1: mov    rbx,rdi
    0x27f2ae4: sub    rdi,0xffffffffffffff80
    0x27f2ae8: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f2aed: add    rbx,0x20
    0x27f2af1: mov    rdi,rbx
    0x27f2af4: pop    rbx
    0x27f2af5: jmp    1e5eba0 <GameAttribute::~GameAttribute()@plt>
    */
    throw "TODO: reconstruct 0x27f2ae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerTreasury::EventStream::Manager
// XP2 pending 0x27f1b00
GameCore::Cache::PlayerTreasury::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27f1b00: push   rbx
    0x27f1b01: mov    rbx,rdi
    0x27f1b04: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27f1b09: mov    rax,QWORD PTR [rip+0x1322698]        # 3b141a8 <vtable for GameCore::Cache::PlayerTreasury::EventStream::Manager+0x5bda8>
    0x27f1b10: add    rax,0x10
    0x27f1b14: mov    QWORD PTR [rbx],rax
    0x27f1b17: pop    rbx
    0x27f1b18: ret
    */
    throw "TODO: reconstruct 0x27f1b00";
}
// XP2 pending 0x27f1780
uint GameCore::Cache::PlayerTreasury::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27f1780: push   rbp
    0x27f1781: push   r15
    0x27f1783: push   r14
    0x27f1785: push   rbx
    0x27f1786: sub    rsp,0x68
    0x27f178a: mov    rbp,rdi
    0x27f178d: lea    rbx,[rip+0x1411ecc]        # 3c03660 <GameCore::Cache::PlayerTreasury::EventStream::ms_aEventInstances>
    0x27f1794: mov    rdi,rbx
    0x27f1797: call   1efd8a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::Alloc()@plt>
    0x27f179c: mov    r14d,eax
    0x27f179f: mov    rdi,rbx
    0x27f17a2: mov    esi,r14d
    0x27f17a5: call   1f6e940 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::operator[](unsigned int)@plt>
    0x27f17aa: mov    rbx,rax
    0x27f17ad: mov    rdi,rbp
    0x27f17b0: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x27f17b5: mov    r15,rax
    0x27f17b8: mov    rdi,rbp
    0x27f17bb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27f17c0: mov    DWORD PTR [rbx],eax
    0x27f17c2: lea    rbp,[rsp+0x8]
    0x27f17c7: mov    edx,0x1
    0x27f17cc: mov    rdi,rbp
    0x27f17cf: mov    rsi,r15
    0x27f17d2: call   1e14de0 <GameCore::Player::Treasury::CalculateGoldYield(bool) const@plt>
    0x27f17d7: lea    rdi,[rbx+0x20]
    0x27f17db: mov    rsi,rbp
    0x27f17de: call   1e98aa0 <GameAttribute::operator=(GameAttribute&&)@plt>
    0x27f17e3: lea    rdi,[rsp+0x8]
    0x27f17e8: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f17ed: lea    rbp,[rsp+0x8]
    0x27f17f2: mov    edx,0x1
    0x27f17f7: mov    rdi,rbp
    0x27f17fa: mov    rsi,r15
    0x27f17fd: call   1f04650 <GameCore::Player::Treasury::CalculateTotalMaintenance(bool) const@plt>
    0x27f1802: mov    rdi,rbx
    0x27f1805: sub    rdi,0xffffffffffffff80
    0x27f1809: mov    rsi,rbp
    0x27f180c: call   1e98aa0 <GameAttribute::operator=(GameAttribute&&)@plt>
    0x27f1811: lea    rdi,[rsp+0x8]
    0x27f1816: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f181b: add    rbx,0x4
    0x27f181f: mov    rdi,r15
    0x27f1822: mov    rsi,rbx
    0x27f1825: call   1f45f80 <GameCore::Cache::Player::Treasury::Fill(GameCore::Player::Treasury const*, GameCore::PlayerTreasury::Reflection::Variants1*)@plt>
    0x27f182a: mov    eax,r14d
    0x27f182d: add    rsp,0x68
    0x27f1831: pop    rbx
    0x27f1832: pop    r14
    0x27f1834: pop    r15
    0x27f1836: pop    rbp
    0x27f1837: ret
    0x27f1838: jmp    27f183a
    0x27f183a: mov    rbx,rax
    0x27f183d: lea    rdi,[rsp+0x8]
    0x27f1842: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f1847: mov    rdi,rbx
    0x27f184a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27f1780";
}
// XP2 pending 0x27f1850
void GameCore::Cache::PlayerTreasury::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27f1850: push   r14
    0x27f1852: push   rbx
    0x27f1853: push   rax
    0x27f1854: mov    ebx,edi
    0x27f1856: lea    rdi,[rip+0x1411e03]        # 3c03660 <GameCore::Cache::PlayerTreasury::EventStream::ms_aEventInstances>
    0x27f185d: mov    esi,ebx
    0x27f185f: call   1f7b650 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::is_element_valid(unsigned int) const@plt>
    0x27f1864: test   al,al
    0x27f1866: je     27f18a7
    0x27f1868: lea    rdi,[rip+0x1411df1]        # 3c03660 <GameCore::Cache::PlayerTreasury::EventStream::ms_aEventInstances>
    0x27f186f: mov    esi,ebx
    0x27f1871: call   1f6e940 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::operator[](unsigned int)@plt>
    0x27f1876: mov    r14,rax
    0x27f1879: mov    edi,DWORD PTR [r14]
    0x27f187c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27f1881: mov    rdi,rax
    0x27f1884: call   1fa5f30 <GameCore::Cache::Player::Instance::EditTreasury()@plt>
    0x27f1889: mov    edx,0x1
    0x27f188e: mov    rdi,rax
    0x27f1891: mov    rsi,r14
    0x27f1894: call   1eb8db0 <GameCore::Cache::Player::Treasury::Update(GameCore::Cache::PlayerTreasury::EventStream::Entry const&, bool)@plt>
    0x27f1899: mov    edi,ebx
    0x27f189b: add    rsp,0x8
    0x27f189f: pop    rbx
    0x27f18a0: pop    r14
    0x27f18a2: jmp    1e2bc60 <GameCore::Cache::PlayerTreasury::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27f18a7: add    rsp,0x8
    0x27f18ab: pop    rbx
    0x27f18ac: pop    r14
    0x27f18ae: ret
    */
    throw "TODO: reconstruct 0x27f1850";
}
// XP2 pending 0x27f18b0
void GameCore::Cache::PlayerTreasury::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27f18b0: mov    eax,edi
    0x27f18b2: lea    rdi,[rip+0x1411da7]        # 3c03660 <GameCore::Cache::PlayerTreasury::EventStream::ms_aEventInstances>
    0x27f18b9: mov    esi,eax
    0x27f18bb: jmp    1e9c230 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27f18b0";
}
// XP2 pending 0x27f18c0
void GameCore::Cache::PlayerTreasury::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27f18c0: lea    rdi,[rip+0x1411d99]        # 3c03660 <GameCore::Cache::PlayerTreasury::EventStream::ms_aEventInstances>
    0x27f18c7: jmp    1e29720 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27f18c0";
}
// XP2 pending 0x27f10e0
void GameCore::Cache::PlayerTreasury::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27f10e0: push   rbx
    0x27f10e1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27f10e6: lea    rdx,[rip+0x724647]        # 2f15734 <typeinfo name for GameCore::Cache::PlayerTrade::EventStream::Manager+0x34>
    0x27f10ed: mov    edi,0x8
    0x27f10f2: mov    ecx,0x20
    0x27f10f7: mov    r8d,0x33
    0x27f10fd: xor    r9d,r9d
    0x27f1100: mov    esi,eax
    0x27f1102: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27f1107: mov    rbx,rax
    0x27f110a: mov    rdi,rbx
    0x27f110d: call   1f22330 <GameCore::Cache::PlayerTreasury::EventStream::Manager::Manager()@plt>
    0x27f1112: mov    rdi,rbx
    0x27f1115: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27f111a: lea    rdi,[rip+0x72466f]        # 2f15790 <typeinfo name for GameCore::Cache::PlayerTrade::EventStream::Manager+0x90>
    0x27f1121: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27f1126: pop    rbx
    0x27f1127: jmp    1e9f340 <GameCore::Cache::PlayerTreasury::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27f10e0";
}
// XP2 pending 0x27f16b0
void GameCore::Cache::PlayerTreasury::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27f16b0: lea    rdi,[rip+0x1411fa9]        # 3c03660 <GameCore::Cache::PlayerTreasury::EventStream::ms_aEventInstances>
    0x27f16b7: jmp    1e91ca0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27f16b0";
}
// XP2 pending 0x27f1a20
void GameCore::Cache::PlayerTreasury::EventStream::Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27f1a20: push   rbp
    0x27f1a21: push   r15
    0x27f1a23: push   r14
    0x27f1a25: push   rbx
    0x27f1a26: push   rax
    0x27f1a27: mov    r14d,edi
    0x27f1a2a: mov    edi,esi
    0x27f1a2c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27f1a31: xor    esi,esi
    0x27f1a33: mov    rdi,rax
    0x27f1a36: call   1ec79a0 <GameCore::Cache::PlayerTreasury::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27f1a3b: mov    ebp,eax
    0x27f1a3d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27f1a42: mov    rbx,rax
    0x27f1a45: mov    rax,QWORD PTR [rbx]
    0x27f1a48: mov    r15,QWORD PTR [rax+0xb8]
    0x27f1a4f: mov    rdi,rsp
    0x27f1a52: mov    esi,0xcdf04e2f
    0x27f1a57: mov    edx,ebp
    0x27f1a59: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27f1a5e: mov    rdx,QWORD PTR [rsp]
    0x27f1a62: mov    rdi,rbx
    0x27f1a65: mov    esi,r14d
    0x27f1a68: call   r15
    0x27f1a6b: add    rsp,0x8
    0x27f1a6f: pop    rbx
    0x27f1a70: pop    r14
    0x27f1a72: pop    r15
    0x27f1a74: pop    rbp
    0x27f1a75: ret
    */
    throw "TODO: reconstruct 0x27f1a20";
}
// XP2 pending 0x27f16d0
const char * GameCore::Cache::PlayerTreasury::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27f16d0: lea    rax,[rip+0x71eba3]        # 2f1027a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2ba>
    0x27f16d7: ret
    */
    throw "TODO: reconstruct 0x27f16d0";
}
// XP2 pending 0x27f16e0
void GameCore::Cache::PlayerTreasury::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27f16e0: push   rbp
    0x27f16e1: push   r14
    0x27f16e3: push   rbx
    0x27f16e4: sub    rsp,0x20
    0x27f16e8: mov    rbx,rsi
    0x27f16eb: lea    r14,[rsp+0x8]
    0x27f16f0: mov    rdi,r14
    0x27f16f3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27f16f8: mov    rdi,rbx
    0x27f16fb: mov    rsi,r14
    0x27f16fe: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27f1703: mov    rdi,rbx
    0x27f1706: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27f170b: mov    DWORD PTR [rax],0xcdf04e2f
    0x27f1711: lea    r14,[rip+0x1411f48]        # 3c03660 <GameCore::Cache::PlayerTreasury::EventStream::ms_aEventInstances>
    0x27f1718: mov    rdi,r14
    0x27f171b: call   1f22b90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::size() const@plt>
    0x27f1720: mov    ebp,eax
    0x27f1722: mov    rdi,rbx
    0x27f1725: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27f172a: mov    DWORD PTR [rax+0x4],ebp
    0x27f172d: mov    rdi,r14
    0x27f1730: call   1eeb860 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::capacity() const@plt>
    0x27f1735: mov    ebp,eax
    0x27f1737: mov    rdi,rbx
    0x27f173a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27f173f: mov    DWORD PTR [rax+0x8],ebp
    0x27f1742: mov    rdi,r14
    0x27f1745: call   1e24530 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::entry_size() const@plt>
    0x27f174a: mov    ebp,eax
    0x27f174c: mov    rdi,rbx
    0x27f174f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27f1754: mov    DWORD PTR [rax+0x14],ebp
    0x27f1757: mov    rdi,r14
    0x27f175a: call   1f13260 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::max_allocated() const@plt>
    0x27f175f: mov    ebp,eax
    0x27f1761: mov    rdi,rbx
    0x27f1764: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27f1769: mov    DWORD PTR [rax+0xc],ebp
    0x27f176c: add    rsp,0x20
    0x27f1770: pop    rbx
    0x27f1771: pop    r14
    0x27f1773: pop    rbp
    0x27f1774: ret
    */
    throw "TODO: reconstruct 0x27f16e0";
}
// XP2 pending 0x27f1130
void GameCore::Cache::PlayerTreasury::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27f1130: push   r15
    0x27f1132: push   r14
    0x27f1134: push   r13
    0x27f1136: push   r12
    0x27f1138: push   rbx
    0x27f1139: sub    rsp,0x4b0
    0x27f1140: mov    r14,QWORD PTR [rip+0x1323001]        # 3b14148 <GameCore::Cache::PlayerTreasury::EventStream::Manager::OnTreasuryChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1322878>
    0x27f1147: lea    r12,[rsp+0x498]
    0x27f114f: mov    rdi,r12
    0x27f1152: mov    rsi,r14
    0x27f1155: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f115a: mov    r15,QWORD PTR [rip+0x1329d8f]        # 3b1aef0 <GameCore::Cache::PlayerTreasury::EventStream::Manager::OnPlayerTreasuryCacheUpdate(GameCore::Events::CacheEventData const&)+0x13295e0>
    0x27f1161: lea    rbx,[rsp+0x480]
    0x27f1169: mov    rdi,rbx
    0x27f116c: mov    rsi,r15
    0x27f116f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f1174: mov    edi,0x20f2116e
    0x27f1179: mov    rsi,r12
    0x27f117c: mov    rdx,rbx
    0x27f117f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f1184: lea    r12,[rsp+0x468]
    0x27f118c: mov    rdi,r12
    0x27f118f: mov    rsi,r14
    0x27f1192: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1197: lea    rbx,[rsp+0x450]
    0x27f119f: mov    rdi,rbx
    0x27f11a2: mov    rsi,r15
    0x27f11a5: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f11aa: mov    edi,0x90fb33e4
    0x27f11af: mov    rsi,r12
    0x27f11b2: mov    rdx,rbx
    0x27f11b5: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f11ba: lea    r12,[rsp+0x438]
    0x27f11c2: mov    rdi,r12
    0x27f11c5: mov    rsi,r14
    0x27f11c8: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f11cd: lea    rbx,[rsp+0x420]
    0x27f11d5: mov    rdi,rbx
    0x27f11d8: mov    rsi,r15
    0x27f11db: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f11e0: mov    edi,0x862d3681
    0x27f11e5: mov    rsi,r12
    0x27f11e8: mov    rdx,rbx
    0x27f11eb: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f11f0: lea    r12,[rsp+0x408]
    0x27f11f8: mov    rdi,r12
    0x27f11fb: mov    rsi,r14
    0x27f11fe: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1203: lea    rbx,[rsp+0x3f0]
    0x27f120b: mov    rdi,rbx
    0x27f120e: mov    rsi,r15
    0x27f1211: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f1216: mov    edi,0x77838837
    0x27f121b: mov    rsi,r12
    0x27f121e: mov    rdx,rbx
    0x27f1221: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f1226: lea    r12,[rsp+0x3d8]
    0x27f122e: mov    rdi,r12
    0x27f1231: mov    rsi,r14
    0x27f1234: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1239: lea    rbx,[rsp+0x3c0]
    0x27f1241: mov    rdi,rbx
    0x27f1244: mov    rsi,r15
    0x27f1247: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f124c: mov    edi,0x44855c91
    0x27f1251: mov    rsi,r12
    0x27f1254: mov    rdx,rbx
    0x27f1257: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f125c: lea    r12,[rsp+0x3a8]
    0x27f1264: mov    rdi,r12
    0x27f1267: mov    rsi,r14
    0x27f126a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f126f: lea    rbx,[rsp+0x390]
    0x27f1277: mov    rdi,rbx
    0x27f127a: mov    rsi,r15
    0x27f127d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f1282: mov    edi,0xd127ff37
    0x27f1287: mov    rsi,r12
    0x27f128a: mov    rdx,rbx
    0x27f128d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f1292: lea    r12,[rsp+0x378]
    0x27f129a: mov    rdi,r12
    0x27f129d: mov    rsi,r14
    0x27f12a0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f12a5: lea    rbx,[rsp+0x360]
    0x27f12ad: mov    rdi,rbx
    0x27f12b0: mov    rsi,r15
    0x27f12b3: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f12b8: mov    edi,0xd559f80d
    0x27f12bd: mov    rsi,r12
    0x27f12c0: mov    rdx,rbx
    0x27f12c3: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f12c8: mov    r12,QWORD PTR [rip+0x132fc81]        # 3b20f50 <GameCore::Cache::PlayerTreasury::EventStream::Manager::OnTreasuryChangedByUnit(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x132f620>
    0x27f12cf: lea    r13,[rsp+0x348]
    0x27f12d7: mov    rdi,r13
    0x27f12da: mov    rsi,r12
    0x27f12dd: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f12e2: lea    rbx,[rsp+0x330]
    0x27f12ea: mov    rdi,rbx
    0x27f12ed: mov    rsi,r15
    0x27f12f0: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f12f5: mov    edi,0xb8515a41
    0x27f12fa: mov    rsi,r13
    0x27f12fd: mov    rdx,rbx
    0x27f1300: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f1305: lea    r13,[rsp+0x318]
    0x27f130d: mov    rdi,r13
    0x27f1310: mov    rsi,r12
    0x27f1313: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1318: lea    rbx,[rsp+0x300]
    0x27f1320: mov    rdi,rbx
    0x27f1323: mov    rsi,r15
    0x27f1326: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f132b: mov    edi,0x754cbd1b
    0x27f1330: mov    rsi,r13
    0x27f1333: mov    rdx,rbx
    0x27f1336: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f133b: mov    rsi,QWORD PTR [rip+0x132bc4e]        # 3b1cf90 <GameCore::Cache::PlayerTreasury::EventStream::Manager::OnTreasuryChangedByWMD(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x132b620>
    0x27f1342: lea    r13,[rsp+0x2e8]
    0x27f134a: mov    rdi,r13
    0x27f134d: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1352: lea    rbx,[rsp+0x2d0]
    0x27f135a: mov    rdi,rbx
    0x27f135d: mov    rsi,r15
    0x27f1360: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f1365: mov    edi,0x23f12549
    0x27f136a: mov    rsi,r13
    0x27f136d: mov    rdx,rbx
    0x27f1370: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f1375: lea    r13,[rsp+0x2b8]
    0x27f137d: mov    rdi,r13
    0x27f1380: mov    rsi,r12
    0x27f1383: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1388: lea    rbx,[rsp+0x2a0]
    0x27f1390: mov    rdi,rbx
    0x27f1393: mov    rsi,r15
    0x27f1396: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f139b: mov    edi,0xd8adfd71
    0x27f13a0: mov    rsi,r13
    0x27f13a3: mov    rdx,rbx
    0x27f13a6: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f13ab: mov    r12,QWORD PTR [rip+0x132c4ee]        # 3b1d8a0 <GameCore::Cache::PlayerTreasury::EventStream::Manager::OnTreasuryChangedByCity(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x132bf20>
    0x27f13b2: lea    r13,[rsp+0x288]
    0x27f13ba: mov    rdi,r13
    0x27f13bd: mov    rsi,r12
    0x27f13c0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f13c5: lea    rbx,[rsp+0x270]
    0x27f13cd: mov    rdi,rbx
    0x27f13d0: mov    rsi,r15
    0x27f13d3: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f13d8: mov    edi,0xfa5b1159
    0x27f13dd: mov    rsi,r13
    0x27f13e0: mov    rdx,rbx
    0x27f13e3: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f13e8: lea    r13,[rsp+0x258]
    0x27f13f0: mov    rdi,r13
    0x27f13f3: mov    rsi,r12
    0x27f13f6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f13fb: lea    rbx,[rsp+0x240]
    0x27f1403: mov    rdi,rbx
    0x27f1406: mov    rsi,r15
    0x27f1409: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f140e: mov    edi,0x53f22816
    0x27f1413: mov    rsi,r13
    0x27f1416: mov    rdx,rbx
    0x27f1419: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f141e: lea    r13,[rsp+0x228]
    0x27f1426: mov    rdi,r13
    0x27f1429: mov    rsi,r12
    0x27f142c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1431: lea    rbx,[rsp+0x210]
    0x27f1439: mov    rdi,rbx
    0x27f143c: mov    rsi,r15
    0x27f143f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f1444: mov    edi,0x10419f1f
    0x27f1449: mov    rsi,r13
    0x27f144c: mov    rdx,rbx
    0x27f144f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f1454: lea    r13,[rsp+0x1f8]
    0x27f145c: mov    rdi,r13
    0x27f145f: mov    rsi,r12
    0x27f1462: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1467: lea    rbx,[rsp+0x1e0]
    0x27f146f: mov    rdi,rbx
    0x27f1472: mov    rsi,r15
    0x27f1475: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f147a: mov    edi,0xe808a01e
    0x27f147f: mov    rsi,r13
    0x27f1482: mov    rdx,rbx
    0x27f1485: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f148a: lea    r13,[rsp+0x1c8]
    0x27f1492: mov    rdi,r13
    0x27f1495: mov    rsi,r12
    0x27f1498: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f149d: lea    rbx,[rsp+0x1b0]
    0x27f14a5: mov    rdi,rbx
    0x27f14a8: mov    rsi,r15
    0x27f14ab: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f14b0: mov    edi,0xc2f385c0
    0x27f14b5: mov    rsi,r13
    0x27f14b8: mov    rdx,rbx
    0x27f14bb: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f14c0: lea    r13,[rsp+0x198]
    0x27f14c8: mov    rdi,r13
    0x27f14cb: mov    rsi,r12
    0x27f14ce: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f14d3: lea    rbx,[rsp+0x180]
    0x27f14db: mov    rdi,rbx
    0x27f14de: mov    rsi,r15
    0x27f14e1: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f14e6: mov    edi,0x418bc436
    0x27f14eb: mov    rsi,r13
    0x27f14ee: mov    rdx,rbx
    0x27f14f1: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f14f6: lea    r13,[rsp+0x168]
    0x27f14fe: mov    rdi,r13
    0x27f1501: mov    rsi,r12
    0x27f1504: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1509: lea    rbx,[rsp+0x150]
    0x27f1511: mov    rdi,rbx
    0x27f1514: mov    rsi,r15
    0x27f1517: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f151c: mov    edi,0xef1e2348
    0x27f1521: mov    rsi,r13
    0x27f1524: mov    rdx,rbx
    0x27f1527: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f152c: lea    r13,[rsp+0x138]
    0x27f1534: mov    rdi,r13
    0x27f1537: mov    rsi,r12
    0x27f153a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f153f: lea    rbx,[rsp+0x120]
    0x27f1547: mov    rdi,rbx
    0x27f154a: mov    rsi,r15
    0x27f154d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f1552: mov    edi,0xe66012a7
    0x27f1557: mov    rsi,r13
    0x27f155a: mov    rdx,rbx
    0x27f155d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f1562: lea    r12,[rsp+0x108]
    0x27f156a: mov    rdi,r12
    0x27f156d: mov    rsi,r14
    0x27f1570: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1575: lea    rbx,[rsp+0xf0]
    0x27f157d: mov    rdi,rbx
    0x27f1580: mov    rsi,r15
    0x27f1583: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f1588: mov    edi,0x6e63a083
    0x27f158d: mov    rsi,r12
    0x27f1590: mov    rdx,rbx
    0x27f1593: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f1598: lea    r12,[rsp+0xd8]
    0x27f15a0: mov    rdi,r12
    0x27f15a3: mov    rsi,r14
    0x27f15a6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f15ab: lea    rbx,[rsp+0xc0]
    0x27f15b3: mov    rdi,rbx
    0x27f15b6: mov    rsi,r15
    0x27f15b9: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f15be: mov    edi,0xf16721cf
    0x27f15c3: mov    rsi,r12
    0x27f15c6: mov    rdx,rbx
    0x27f15c9: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f15ce: lea    r12,[rsp+0xa8]
    0x27f15d6: mov    rdi,r12
    0x27f15d9: mov    rsi,r14
    0x27f15dc: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f15e1: lea    rbx,[rsp+0x90]
    0x27f15e9: mov    rdi,rbx
    0x27f15ec: mov    rsi,r15
    0x27f15ef: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f15f4: mov    edi,0xd35e571d
    0x27f15f9: mov    rsi,r12
    0x27f15fc: mov    rdx,rbx
    0x27f15ff: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f1604: lea    r12,[rsp+0x78]
    0x27f1609: mov    rdi,r12
    0x27f160c: mov    rsi,r14
    0x27f160f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1614: lea    rbx,[rsp+0x60]
    0x27f1619: mov    rdi,rbx
    0x27f161c: mov    rsi,r15
    0x27f161f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f1624: mov    edi,0x8953f126
    0x27f1629: mov    rsi,r12
    0x27f162c: mov    rdx,rbx
    0x27f162f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f1634: mov    rsi,QWORD PTR [rip+0x1317315]        # 3b08950 <GameCore::Cache::PlayerTreasury::EventStream::Manager::OnGoodyHutReward(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1316f70>
    0x27f163b: lea    r12,[rsp+0x48]
    0x27f1640: mov    rdi,r12
    0x27f1643: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1648: lea    rbx,[rsp+0x30]
    0x27f164d: mov    rdi,rbx
    0x27f1650: mov    rsi,r15
    0x27f1653: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f1658: mov    edi,0xc08fc0f9
    0x27f165d: mov    rsi,r12
    0x27f1660: mov    rdx,rbx
    0x27f1663: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f1668: lea    r12,[rsp+0x18]
    0x27f166d: mov    rdi,r12
    0x27f1670: mov    rsi,r14
    0x27f1673: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27f1678: mov    rbx,rsp
    0x27f167b: mov    rdi,rbx
    0x27f167e: mov    rsi,r15
    0x27f1681: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27f1686: mov    edi,0x486d648e
    0x27f168b: mov    rsi,r12
    0x27f168e: mov    rdx,rbx
    0x27f1691: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27f1696: add    rsp,0x4b0
    0x27f169d: pop    rbx
    0x27f169e: pop    r12
    0x27f16a0: pop    r13
    0x27f16a2: pop    r14
    0x27f16a4: pop    r15
    0x27f16a6: ret
    */
    throw "TODO: reconstruct 0x27f1130";
}
// XP2 pending 0x27f16c0
void GameCore::Cache::PlayerTreasury::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27f16c0: ret
    */
    throw "TODO: reconstruct 0x27f16c0";
}
// XP2 pending 0x27f18d0
void GameCore::Cache::PlayerTreasury::EventStream::Manager::OnTreasuryChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27f18d0: push   r14
    0x27f18d2: push   rbx
    0x27f18d3: push   rax
    0x27f18d4: mov    r14,rsi
    0x27f18d7: mov    ebx,edi
    0x27f18d9: mov    edi,0xe05ec908
    0x27f18de: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27f18e3: test   al,al
    0x27f18e5: jne    27f18f5
    0x27f18e7: mov    edi,0xd559f80d
    0x27f18ec: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27f18f1: test   al,al
    0x27f18f3: je     27f18fd
    0x27f18f5: add    rsp,0x8
    0x27f18f9: pop    rbx
    0x27f18fa: pop    r14
    0x27f18fc: ret
    0x27f18fd: mov    esi,DWORD PTR [r14+0x50]
    0x27f1901: mov    edi,ebx
    0x27f1903: add    rsp,0x8
    0x27f1907: pop    rbx
    0x27f1908: pop    r14
    0x27f190a: jmp    1f91bd0 <GameCore::Cache::PlayerTreasury::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27f18d0";
}
// XP2 pending 0x27f1910
void GameCore::Cache::PlayerTreasury::EventStream::Manager::OnPlayerTreasuryCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27f1910: cmp    DWORD PTR [rdi+0x8],0xcdf04e2f
    0x27f1917: jne    27f1921
    0x27f1919: mov    edi,DWORD PTR [rdi+0xc]
    0x27f191c: jmp    1f41790 <GameCore::Cache::PlayerTreasury::EventStream::Manager::Process(unsigned int)@plt>
    0x27f1921: ret
    */
    throw "TODO: reconstruct 0x27f1910";
}
// XP2 pending 0x27f1930
void GameCore::Cache::PlayerTreasury::EventStream::Manager::OnTreasuryChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27f1930: push   rbp
    0x27f1931: push   rbx
    0x27f1932: push   rax
    0x27f1933: mov    rbx,rsi
    0x27f1936: mov    ebp,edi
    0x27f1938: add    rbx,0x8
    0x27f193c: mov    rdi,rbx
    0x27f193f: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27f1944: test   al,al
    0x27f1946: je     27f195f
    0x27f1948: mov    rdi,rbx
    0x27f194b: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27f1950: mov    edi,ebp
    0x27f1952: mov    esi,eax
    0x27f1954: add    rsp,0x8
    0x27f1958: pop    rbx
    0x27f1959: pop    rbp
    0x27f195a: jmp    1f91bd0 <GameCore::Cache::PlayerTreasury::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27f195f: add    rsp,0x8
    0x27f1963: pop    rbx
    0x27f1964: pop    rbp
    0x27f1965: ret
    */
    throw "TODO: reconstruct 0x27f1930";
}
// XP2 pending 0x27f1980
void GameCore::Cache::PlayerTreasury::EventStream::Manager::OnTreasuryChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27f1980: push   rbp
    0x27f1981: push   rbx
    0x27f1982: push   rax
    0x27f1983: mov    rbx,rsi
    0x27f1986: mov    ebp,edi
    0x27f1988: mov    edi,0xe05ec908
    0x27f198d: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27f1992: test   al,al
    0x27f1994: jne    27f19cb
    0x27f1996: mov    edi,0xd559f80d
    0x27f199b: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27f19a0: test   al,al
    0x27f19a2: jne    27f19cb
    0x27f19a4: add    rbx,0x18
    0x27f19a8: mov    rdi,rbx
    0x27f19ab: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27f19b0: test   al,al
    0x27f19b2: je     27f19cb
    0x27f19b4: mov    rdi,rbx
    0x27f19b7: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27f19bc: mov    edi,ebp
    0x27f19be: mov    esi,eax
    0x27f19c0: add    rsp,0x8
    0x27f19c4: pop    rbx
    0x27f19c5: pop    rbp
    0x27f19c6: jmp    1f91bd0 <GameCore::Cache::PlayerTreasury::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27f19cb: add    rsp,0x8
    0x27f19cf: pop    rbx
    0x27f19d0: pop    rbp
    0x27f19d1: ret
    */
    throw "TODO: reconstruct 0x27f1980";
}
// XP2 pending 0x27f1970
void GameCore::Cache::PlayerTreasury::EventStream::Manager::OnTreasuryChangedByWMD(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27f1970: mov    esi,DWORD PTR [rsi+0x50]
    0x27f1973: cmp    esi,0xffffffff
    0x27f1976: je     27f197d
    0x27f1978: jmp    1f91bd0 <GameCore::Cache::PlayerTreasury::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27f197d: ret
    */
    throw "TODO: reconstruct 0x27f1970";
}
// XP2 pending 0x27f19e0
void GameCore::Cache::PlayerTreasury::EventStream::Manager::OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27f19e0: push   rbp
    0x27f19e1: push   rbx
    0x27f19e2: push   rax
    0x27f19e3: mov    rbx,rsi
    0x27f19e6: mov    ebp,edi
    0x27f19e8: lea    rdi,[rbx+0x8]
    0x27f19ec: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27f19f1: cmp    eax,0xffffffff
    0x27f19f4: jne    27f1a07
    0x27f19f6: add    rbx,0x18
    0x27f19fa: mov    rdi,rbx
    0x27f19fd: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27f1a02: cmp    eax,0xffffffff
    0x27f1a05: je     27f1a16
    0x27f1a07: mov    edi,ebp
    0x27f1a09: mov    esi,eax
    0x27f1a0b: add    rsp,0x8
    0x27f1a0f: pop    rbx
    0x27f1a10: pop    rbp
    0x27f1a11: jmp    1f91bd0 <GameCore::Cache::PlayerTreasury::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27f1a16: add    rsp,0x8
    0x27f1a1a: pop    rbx
    0x27f1a1b: pop    rbp
    0x27f1a1c: ret
    */
    throw "TODO: reconstruct 0x27f19e0";
}
#endif // XP2 scaffold
