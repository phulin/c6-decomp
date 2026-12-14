
#if 0 // XP2 scaffold
// GameCore::Cache::Map::Terrain::EventStream::Manager
// XP2 pending 0x2815c10
GameCore::Cache::Map::Terrain::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x2815c10: push   rbx
    0x2815c11: mov    rbx,rdi
    0x2815c14: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x2815c19: mov    rax,QWORD PTR [rip+0x12f32a0]        # 3b08ec0 <vtable for GameCore::Cache::Map::Terrain::EventStream::Manager+0x4fa50>
    0x2815c20: add    rax,0x10
    0x2815c24: mov    QWORD PTR [rbx],rax
    0x2815c27: pop    rbx
    0x2815c28: ret
    */
    throw "TODO: reconstruct 0x2815c10";
}
// XP2 pending 0x2815910
uint GameCore::Cache::Map::Terrain::EventStream::Manager::Add(GameCore::Cache::Map::Terrain::EventStream::Type eType, GameCore::Cache::Map::Terrain::EventStream::Command eCommand, const GameCore::Map::Plot::Instance * pkPlot, bool bChildObjects) {
    /* XP2 assembly
    0x2815910: push   r15
    0x2815912: push   r14
    0x2815914: push   rbx
    0x2815915: sub    rsp,0x60
    0x2815919: mov    r14,rdx
    0x281591c: mov    ebx,0xffffffff
    0x2815921: cmp    edi,0x8c98e5fd
    0x2815927: jne    2815983
    0x2815929: mov    DWORD PTR [rsp],esi
    0x281592c: cmp    esi,0x1
    0x281592f: jne    281593f
    0x2815931: mov    rdi,r14
    0x2815934: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2815939: mov    DWORD PTR [rsp+0x8],eax
    0x281593d: jmp    2815962
    0x281593f: call   1f458b0 <GameCore::Cache::Map::Terrain::Manager::Get()@plt>
    0x2815944: mov    r15,rax
    0x2815947: mov    rdi,r14
    0x281594a: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x281594f: lea    rdx,[rsp+0x4]
    0x2815954: mov    rdi,r15
    0x2815957: mov    esi,eax
    0x2815959: call   1e3edc0 <GameCore::Cache::Map::Terrain::Manager::FillCacheFromSource(int, GameCore::Map::Reflection::CoastalLowLand1*) const@plt>
    0x281595e: test   al,al
    0x2815960: je     2815983
    0x2815962: lea    rbx,[rsp+0x28]
    0x2815967: mov    rsi,rsp
    0x281596a: mov    rdi,rbx
    0x281596d: call   1e587c0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry const&)@plt>
    0x2815972: lea    rdi,[rip+0x13ee0d7]        # 3c03a50 <GameCore::Cache::Map::Terrain::EventStream::ms_aPlotEventInstances>
    0x2815979: mov    rsi,rbx
    0x281597c: call   1f7b190 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>&&)@plt>
    0x2815981: mov    ebx,eax
    0x2815983: mov    eax,ebx
    0x2815985: add    rsp,0x60
    0x2815989: pop    rbx
    0x281598a: pop    r14
    0x281598c: pop    r15
    0x281598e: ret
    */
    throw "TODO: reconstruct 0x2815910";
}
// XP2 pending 0x2815990
void GameCore::Cache::Map::Terrain::EventStream::Manager::Process(GameCore::Cache::Map::Terrain::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x2815990: push   rbp
    0x2815991: push   r14
    0x2815993: push   rbx
    0x2815994: mov    ebx,esi
    0x2815996: mov    ebp,edi
    0x2815998: cmp    ebp,0x8c98e5fd
    0x281599e: jne    28159f2
    0x28159a0: lea    rdi,[rip+0x13ee0a9]        # 3c03a50 <GameCore::Cache::Map::Terrain::EventStream::ms_aPlotEventInstances>
    0x28159a7: mov    esi,ebx
    0x28159a9: call   1e413d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::is_element_valid(unsigned int) const@plt>
    0x28159ae: test   al,al
    0x28159b0: je     28159f2
    0x28159b2: lea    rdi,[rip+0x13ee097]        # 3c03a50 <GameCore::Cache::Map::Terrain::EventStream::ms_aPlotEventInstances>
    0x28159b9: mov    esi,ebx
    0x28159bb: call   1ed96f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::operator[](unsigned int)@plt>
    0x28159c0: mov    r14,rax
    0x28159c3: mov    eax,DWORD PTR [r14]
    0x28159c6: test   eax,eax
    0x28159c8: je     28159f7
    0x28159ca: cmp    eax,0x1
    0x28159cd: je     2815a15
    0x28159cf: cmp    eax,0x2
    0x28159d2: jne    2815a2e
    0x28159d4: call   1ecbe60 <GameCore::Cache::Map::Terrain::Manager::Edit()@plt>
    0x28159d9: mov    rdi,rax
    0x28159dc: call   1f7aa40 <GameCore::Cache::Map::Terrain::Manager::EditCoastalLowlands()@plt>
    0x28159e1: add    r14,0x4
    0x28159e5: mov    rdi,rax
    0x28159e8: mov    rsi,r14
    0x28159eb: call   1e52760 <GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::Update(GameCore::Map::Terrain::CoastalLowland const&)@plt>
    0x28159f0: jmp    2815a2e
    0x28159f2: pop    rbx
    0x28159f3: pop    r14
    0x28159f5: pop    rbp
    0x28159f6: ret
    0x28159f7: call   1ecbe60 <GameCore::Cache::Map::Terrain::Manager::Edit()@plt>
    0x28159fc: mov    rdi,rax
    0x28159ff: call   1f7aa40 <GameCore::Cache::Map::Terrain::Manager::EditCoastalLowlands()@plt>
    0x2815a04: add    r14,0x4
    0x2815a08: mov    rdi,rax
    0x2815a0b: mov    rsi,r14
    0x2815a0e: call   1e51260 <GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::Add(GameCore::Map::Terrain::CoastalLowland const&)@plt>
    0x2815a13: jmp    2815a2e
    0x2815a15: call   1ecbe60 <GameCore::Cache::Map::Terrain::Manager::Edit()@plt>
    0x2815a1a: mov    rdi,rax
    0x2815a1d: call   1f7aa40 <GameCore::Cache::Map::Terrain::Manager::EditCoastalLowlands()@plt>
    0x2815a22: mov    esi,DWORD PTR [r14+0x8]
    0x2815a26: mov    rdi,rax
    0x2815a29: call   1e1b230 <GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::Remove(int)@plt>
    0x2815a2e: mov    edi,ebp
    0x2815a30: mov    esi,ebx
    0x2815a32: pop    rbx
    0x2815a33: pop    r14
    0x2815a35: pop    rbp
    0x2815a36: jmp    1f00d50 <GameCore::Cache::Map::Terrain::EventStream::Manager::Destroy(GameCore::Cache::Map::Terrain::EventStream::Type, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2815990";
}
// XP2 pending 0x2815a40
void GameCore::Cache::Map::Terrain::EventStream::Manager::Destroy(GameCore::Cache::Map::Terrain::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x2815a40: cmp    edi,0x8c98e5fd
    0x2815a46: jne    2815a54
    0x2815a48: lea    rdi,[rip+0x13ee001]        # 3c03a50 <GameCore::Cache::Map::Terrain::EventStream::ms_aPlotEventInstances>
    0x2815a4f: jmp    1eac120 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>&, unsigned int)@plt>
    0x2815a54: ret
    */
    throw "TODO: reconstruct 0x2815a40";
}
// XP2 pending 0x2815a60
void GameCore::Cache::Map::Terrain::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x2815a60: lea    rdi,[rip+0x13edfe9]        # 3c03a50 <GameCore::Cache::Map::Terrain::EventStream::ms_aPlotEventInstances>
    0x2815a67: jmp    1fa6660 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2815a60";
}
// XP2 pending 0x2815770
void GameCore::Cache::Map::Terrain::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x2815770: push   rbx
    0x2815771: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2815776: lea    rdx,[rip+0x701dca]        # 2f17547 <typeinfo name for GameCore::Map::River::IRiverDataModel+0x27>
    0x281577d: mov    edi,0x8
    0x2815782: mov    ecx,0x1d
    0x2815787: mov    r8d,0x33
    0x281578d: xor    r9d,r9d
    0x2815790: mov    esi,eax
    0x2815792: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2815797: mov    rbx,rax
    0x281579a: mov    rdi,rbx
    0x281579d: call   1e7ef20 <GameCore::Cache::Map::Terrain::EventStream::Manager::Manager()@plt>
    0x28157a2: mov    rdi,rbx
    0x28157a5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x28157aa: lea    rdi,[rip+0x701df9]        # 2f175aa <typeinfo name for GameCore::Map::River::IRiverDataModel+0x8a>
    0x28157b1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x28157b6: pop    rbx
    0x28157b7: jmp    1e33da0 <GameCore::Cache::Map::Terrain::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x2815770";
}
// XP2 pending 0x2815840
void GameCore::Cache::Map::Terrain::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x2815840: lea    rdi,[rip+0x13ee209]        # 3c03a50 <GameCore::Cache::Map::Terrain::EventStream::ms_aPlotEventInstances>
    0x2815847: jmp    1f6a0c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x2815840";
}
// XP2 pending 0x2815b10
void GameCore::Cache::Map::Terrain::EventStream::Manager::PublishMapPlotCacheUpdate(uint hEvent, GameCore::Cache::Map::Terrain::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2815b10: push   rbp
    0x2815b11: push   r15
    0x2815b13: push   r14
    0x2815b15: push   rbx
    0x2815b16: push   rax
    0x2815b17: mov    rbx,rdx
    0x2815b1a: mov    ebp,esi
    0x2815b1c: mov    r14d,edi
    0x2815b1f: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2815b24: mov    rcx,QWORD PTR [rax]
    0x2815b27: mov    rdi,rax
    0x2815b2a: mov    rsi,rbx
    0x2815b2d: call   QWORD PTR [rcx+0x78]
    0x2815b30: test   rax,rax
    0x2815b33: je     2815b7b
    0x2815b35: mov    edi,0x8c98e5fd
    0x2815b3a: xor    ecx,ecx
    0x2815b3c: mov    esi,ebp
    0x2815b3e: mov    rdx,rax
    0x2815b41: call   1ee9360 <GameCore::Cache::Map::Terrain::EventStream::Manager::Add(GameCore::Cache::Map::Terrain::EventStream::Type, GameCore::Cache::Map::Terrain::EventStream::Command, GameCore::Map::Plot::Instance const*, bool)@plt>
    0x2815b46: mov    ebp,eax
    0x2815b48: cmp    ebp,0xffffffff
    0x2815b4b: je     2815b7b
    0x2815b4d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2815b52: mov    rbx,rax
    0x2815b55: mov    rax,QWORD PTR [rbx]
    0x2815b58: mov    r15,QWORD PTR [rax+0xb8]
    0x2815b5f: mov    rdi,rsp
    0x2815b62: mov    esi,0x8c98e5fd
    0x2815b67: mov    edx,ebp
    0x2815b69: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x2815b6e: mov    rdx,QWORD PTR [rsp]
    0x2815b72: mov    rdi,rbx
    0x2815b75: mov    esi,r14d
    0x2815b78: call   r15
    0x2815b7b: add    rsp,0x8
    0x2815b7f: pop    rbx
    0x2815b80: pop    r14
    0x2815b82: pop    r15
    0x2815b84: pop    rbp
    0x2815b85: ret
    */
    throw "TODO: reconstruct 0x2815b10";
}
// XP2 pending 0x2815860
const char * GameCore::Cache::Map::Terrain::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x2815860: lea    rax,[rip+0x6ff67d]        # 2f14ee4 <typeinfo name for GameCore::Cache::PlayerCulture::EventStream::Manager+0xa4>
    0x2815867: ret
    */
    throw "TODO: reconstruct 0x2815860";
}
// XP2 pending 0x2815870
void GameCore::Cache::Map::Terrain::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2815870: push   rbp
    0x2815871: push   r14
    0x2815873: push   rbx
    0x2815874: sub    rsp,0x20
    0x2815878: mov    rbx,rsi
    0x281587b: lea    r14,[rsp+0x8]
    0x2815880: mov    rdi,r14
    0x2815883: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2815888: mov    rdi,rbx
    0x281588b: mov    rsi,r14
    0x281588e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2815893: mov    rdi,rbx
    0x2815896: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x281589b: mov    DWORD PTR [rax],0x8c98e5fd
    0x28158a1: lea    r14,[rip+0x13ee1a8]        # 3c03a50 <GameCore::Cache::Map::Terrain::EventStream::ms_aPlotEventInstances>
    0x28158a8: mov    rdi,r14
    0x28158ab: call   1f48f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::size() const@plt>
    0x28158b0: mov    ebp,eax
    0x28158b2: mov    rdi,rbx
    0x28158b5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x28158ba: mov    DWORD PTR [rax+0x4],ebp
    0x28158bd: mov    rdi,r14
    0x28158c0: call   1f2f750 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::capacity() const@plt>
    0x28158c5: mov    ebp,eax
    0x28158c7: mov    rdi,rbx
    0x28158ca: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x28158cf: mov    DWORD PTR [rax+0x8],ebp
    0x28158d2: mov    rdi,r14
    0x28158d5: call   1f471c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::entry_size() const@plt>
    0x28158da: mov    ebp,eax
    0x28158dc: mov    rdi,rbx
    0x28158df: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x28158e4: mov    DWORD PTR [rax+0x14],ebp
    0x28158e7: mov    rdi,r14
    0x28158ea: call   1f30480 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::max_allocated() const@plt>
    0x28158ef: mov    ebp,eax
    0x28158f1: mov    rdi,rbx
    0x28158f4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x28158f9: mov    DWORD PTR [rax+0xc],ebp
    0x28158fc: add    rsp,0x20
    0x2815900: pop    rbx
    0x2815901: pop    r14
    0x2815903: pop    rbp
    0x2815904: ret
    */
    throw "TODO: reconstruct 0x2815870";
}
// XP2 pending 0x28157c0
void GameCore::Cache::Map::Terrain::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x28157c0: push   r15
    0x28157c2: push   r14
    0x28157c4: push   rbx
    0x28157c5: sub    rsp,0x60
    0x28157c9: mov    rsi,QWORD PTR [rip+0x1308400]        # 3b1dbd0 <GameCore::Cache::Map::Terrain::EventStream::Manager::OnPlotTerrainSubTypeChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1308160>
    0x28157d0: lea    r15,[rsp+0x48]
    0x28157d5: mov    rdi,r15
    0x28157d8: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x28157dd: mov    r14,QWORD PTR [rip+0x1302774]        # 3b17f58 <GameCore::Cache::Map::Terrain::EventStream::Manager::OnMapPlotCacheUpdate(GameCore::Events::CacheEventData const&)+0x1302468>
    0x28157e4: lea    rbx,[rsp+0x30]
    0x28157e9: mov    rdi,rbx
    0x28157ec: mov    rsi,r14
    0x28157ef: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x28157f4: mov    edi,0xb3269430
    0x28157f9: mov    rsi,r15
    0x28157fc: mov    rdx,rbx
    0x28157ff: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2815804: mov    rsi,QWORD PTR [rip+0x12f93e5]        # 3b0ebf0 <GameCore::Cache::Map::Terrain::EventStream::Manager::OnPlotTerrainStateChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x12f90f0>
    0x281580b: lea    r15,[rsp+0x18]
    0x2815810: mov    rdi,r15
    0x2815813: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2815818: mov    rbx,rsp
    0x281581b: mov    rdi,rbx
    0x281581e: mov    rsi,r14
    0x2815821: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2815826: mov    edi,0xfc5eac6e
    0x281582b: mov    rsi,r15
    0x281582e: mov    rdx,rbx
    0x2815831: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2815836: add    rsp,0x60
    0x281583a: pop    rbx
    0x281583b: pop    r14
    0x281583d: pop    r15
    0x281583f: ret
    */
    throw "TODO: reconstruct 0x28157c0";
}
// XP2 pending 0x2815850
void GameCore::Cache::Map::Terrain::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x2815850: ret
    */
    throw "TODO: reconstruct 0x2815850";
}
// XP2 pending 0x2815a70
void GameCore::Cache::Map::Terrain::EventStream::Manager::OnPlotTerrainSubTypeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2815a70: push   rbp
    0x2815a71: push   r14
    0x2815a73: push   rbx
    0x2815a74: mov    rbp,rdx
    0x2815a77: mov    rbx,rsi
    0x2815a7a: mov    r14d,edi
    0x2815a7d: test   rbp,rbp
    0x2815a80: je     2815ae1
    0x2815a82: mov    rax,QWORD PTR [rbp+0x0]
    0x2815a86: mov    esi,0xbcf3a3cb
    0x2815a8b: mov    rdi,rbp
    0x2815a8e: call   QWORD PTR [rax+0x60]
    0x2815a91: test   rax,rax
    0x2815a94: je     2815aa7
    0x2815a96: mov    rdi,rax
    0x2815a99: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x2815a9e: mov    esi,0x1
    0x2815aa3: test   al,al
    0x2815aa5: jne    2815ace
    0x2815aa7: mov    rax,QWORD PTR [rbp+0x0]
    0x2815aab: mov    esi,0x6e05ff7
    0x2815ab0: mov    rdi,rbp
    0x2815ab3: call   QWORD PTR [rax+0x60]
    0x2815ab6: test   rax,rax
    0x2815ab9: je     2815ac9
    0x2815abb: mov    rdi,rax
    0x2815abe: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x2815ac3: xor    esi,esi
    0x2815ac5: test   al,al
    0x2815ac7: jne    2815ace
    0x2815ac9: mov    esi,0x2
    0x2815ace: add    rbx,0x48
    0x2815ad2: mov    edi,r14d
    0x2815ad5: mov    rdx,rbx
    0x2815ad8: pop    rbx
    0x2815ad9: pop    r14
    0x2815adb: pop    rbp
    0x2815adc: jmp    1e16620 <GameCore::Cache::Map::Terrain::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::Terrain::EventStream::Command, GameCore::PlotCoord const&)@plt>
    0x2815ae1: pop    rbx
    0x2815ae2: pop    r14
    0x2815ae4: pop    rbp
    0x2815ae5: ret
    */
    throw "TODO: reconstruct 0x2815a70";
}
// XP2 pending 0x2815b00
void GameCore::Cache::Map::Terrain::EventStream::Manager::OnPlotTerrainStateChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2815b00: lea    rdx,[rsi+0x48]
    0x2815b04: mov    esi,0x2
    0x2815b09: jmp    1e16620 <GameCore::Cache::Map::Terrain::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::Terrain::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x2815b00";
}
// XP2 pending 0x2815af0
void GameCore::Cache::Map::Terrain::EventStream::Manager::OnMapPlotCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2815af0: mov    eax,DWORD PTR [rdi+0x8]
    0x2815af3: mov    esi,DWORD PTR [rdi+0xc]
    0x2815af6: mov    edi,eax
    0x2815af8: jmp    1fa24c0 <GameCore::Cache::Map::Terrain::EventStream::Manager::Process(GameCore::Cache::Map::Terrain::EventStream::Type, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2815af0";
}
#endif // XP2 scaffold
