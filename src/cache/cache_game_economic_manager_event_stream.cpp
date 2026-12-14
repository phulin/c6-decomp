
#if 0 // XP2 scaffold
// GameCore::Cache::Game::Economic::EventStream::Manager
// XP2 pending 0x2748c10
GameCore::Cache::Game::Economic::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x2748c10: push   rbx
    0x2748c11: mov    rbx,rdi
    0x2748c14: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x2748c19: mov    rax,QWORD PTR [rip+0x13d5a38]        # 3b1e658 <vtable for GameCore::Cache::Game::Economic::EventStream::Manager+0x68c78>
    0x2748c20: add    rax,0x10
    0x2748c24: mov    QWORD PTR [rbx],rax
    0x2748c27: pop    rbx
    0x2748c28: ret
    */
    throw "TODO: reconstruct 0x2748c10";
}
// XP2 pending 0x27489d0
uint GameCore::Cache::Game::Economic::EventStream::Manager::Add(int iPlotID, GameCore::ImprovementTypes eImprovement) {
    /* XP2 assembly
    0x27489d0: push   rbp
    0x27489d1: push   r15
    0x27489d3: push   r14
    0x27489d5: push   rbx
    0x27489d6: push   rax
    0x27489d7: mov    r15d,esi
    0x27489da: mov    ebp,edi
    0x27489dc: lea    r14,[rip+0x14b97ad]        # 3c02190 <GameCore::Cache::Game::Economic::EventStream::ms_aEventInstances>
    0x27489e3: mov    rdi,r14
    0x27489e6: call   1e03330 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::Alloc()@plt>
    0x27489eb: mov    ebx,eax
    0x27489ed: mov    rdi,r14
    0x27489f0: mov    esi,ebx
    0x27489f2: call   1f3ab90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::operator[](unsigned int)@plt>
    0x27489f7: mov    DWORD PTR [rax],ebp
    0x27489f9: mov    DWORD PTR [rax+0x4],r15d
    0x27489fd: mov    eax,ebx
    0x27489ff: add    rsp,0x8
    0x2748a03: pop    rbx
    0x2748a04: pop    r14
    0x2748a06: pop    r15
    0x2748a08: pop    rbp
    0x2748a09: ret
    */
    throw "TODO: reconstruct 0x27489d0";
}
// XP2 pending 0x2748a10
void GameCore::Cache::Game::Economic::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x2748a10: push   r14
    0x2748a12: push   rbx
    0x2748a13: push   rax
    0x2748a14: mov    ebx,edi
    0x2748a16: lea    rdi,[rip+0x14b9773]        # 3c02190 <GameCore::Cache::Game::Economic::EventStream::ms_aEventInstances>
    0x2748a1d: mov    esi,ebx
    0x2748a1f: call   1f7b4e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::is_element_valid(unsigned int) const@plt>
    0x2748a24: test   al,al
    0x2748a26: je     2748a5f
    0x2748a28: lea    rdi,[rip+0x14b9761]        # 3c02190 <GameCore::Cache::Game::Economic::EventStream::ms_aEventInstances>
    0x2748a2f: mov    esi,ebx
    0x2748a31: call   1f3ab90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::operator[](unsigned int)@plt>
    0x2748a36: mov    r14,rax
    0x2748a39: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x2748a3e: mov    rdi,rax
    0x2748a41: call   1f97760 <GameCore::Cache::Game::Instance::EditEconomicManager()@plt>
    0x2748a46: mov    rdi,rax
    0x2748a49: mov    rsi,r14
    0x2748a4c: call   1f78010 <GameCore::Cache::Game::Economic::Manager::Update(GameCore::Cache::Game::Economic::EventStream::Entry const&)@plt>
    0x2748a51: mov    edi,ebx
    0x2748a53: add    rsp,0x8
    0x2748a57: pop    rbx
    0x2748a58: pop    r14
    0x2748a5a: jmp    1f36ac0 <GameCore::Cache::Game::Economic::EventStream::Manager::Destroy(unsigned int)@plt>
    0x2748a5f: add    rsp,0x8
    0x2748a63: pop    rbx
    0x2748a64: pop    r14
    0x2748a66: ret
    */
    throw "TODO: reconstruct 0x2748a10";
}
// XP2 pending 0x2748a70
void GameCore::Cache::Game::Economic::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x2748a70: mov    eax,edi
    0x2748a72: lea    rdi,[rip+0x14b9717]        # 3c02190 <GameCore::Cache::Game::Economic::EventStream::ms_aEventInstances>
    0x2748a79: mov    esi,eax
    0x2748a7b: jmp    1e3dc50 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2748a70";
}
// XP2 pending 0x2748a80
void GameCore::Cache::Game::Economic::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x2748a80: lea    rdi,[rip+0x14b9709]        # 3c02190 <GameCore::Cache::Game::Economic::EventStream::ms_aEventInstances>
    0x2748a87: jmp    1dffde0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2748a80";
}
// XP2 pending 0x2748b40
void GameCore::Cache::Game::Economic::EventStream::Manager::PublishUpdate(uint hEvent, int iPlotID, GameCore::ImprovementTypes eImprovement) {
    /* XP2 assembly
    0x2748b40: push   rbp
    0x2748b41: push   r15
    0x2748b43: push   r14
    0x2748b45: push   rbx
    0x2748b46: push   rax
    0x2748b47: mov    r14d,edi
    0x2748b4a: mov    edi,esi
    0x2748b4c: mov    esi,edx
    0x2748b4e: call   1edb8f0 <GameCore::Cache::Game::Economic::EventStream::Manager::Add(int, GameCore::ImprovementTypes)@plt>
    0x2748b53: mov    ebp,eax
    0x2748b55: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2748b5a: mov    rbx,rax
    0x2748b5d: mov    rax,QWORD PTR [rbx]
    0x2748b60: mov    r15,QWORD PTR [rax+0xb8]
    0x2748b67: mov    rdi,rsp
    0x2748b6a: mov    esi,0xad4a6c3
    0x2748b6f: mov    edx,ebp
    0x2748b71: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x2748b76: mov    rdx,QWORD PTR [rsp]
    0x2748b7a: mov    rdi,rbx
    0x2748b7d: mov    esi,r14d
    0x2748b80: call   r15
    0x2748b83: add    rsp,0x8
    0x2748b87: pop    rbx
    0x2748b88: pop    r14
    0x2748b8a: pop    r15
    0x2748b8c: pop    rbp
    0x2748b8d: ret
    */
    throw "TODO: reconstruct 0x2748b40";
}
// XP2 pending 0x2748770
void GameCore::Cache::Game::Economic::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x2748770: push   rbx
    0x2748771: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2748776: lea    rdx,[rip+0x7c0197]        # 2f08914 <typeinfo name for GameCore::Cache::Game::Climate::EventStream::Manager+0x34>
    0x274877d: mov    edi,0x8
    0x2748782: mov    ecx,0x1c
    0x2748787: mov    r8d,0x33
    0x274878d: xor    r9d,r9d
    0x2748790: mov    esi,eax
    0x2748792: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2748797: mov    rbx,rax
    0x274879a: mov    rdi,rbx
    0x274879d: call   1fa4e60 <GameCore::Cache::Game::Economic::EventStream::Manager::Manager()@plt>
    0x27487a2: mov    rdi,rbx
    0x27487a5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27487aa: lea    rdi,[rip+0x7c01c5]        # 2f08976 <typeinfo name for GameCore::Cache::Game::Climate::EventStream::Manager+0x96>
    0x27487b1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27487b6: pop    rbx
    0x27487b7: jmp    1e3fe50 <GameCore::Cache::Game::Economic::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x2748770";
}
// XP2 pending 0x2748900
void GameCore::Cache::Game::Economic::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x2748900: lea    rdi,[rip+0x14b9889]        # 3c02190 <GameCore::Cache::Game::Economic::EventStream::ms_aEventInstances>
    0x2748907: jmp    1ea0ac0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x2748900";
}
// XP2 pending 0x2748920
const char * GameCore::Cache::Game::Economic::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x2748920: lea    rax,[rip+0x7c4a0f]        # 2f0d336 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x4e6>
    0x2748927: ret
    */
    throw "TODO: reconstruct 0x2748920";
}
// XP2 pending 0x2748930
void GameCore::Cache::Game::Economic::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2748930: push   rbp
    0x2748931: push   r14
    0x2748933: push   rbx
    0x2748934: sub    rsp,0x20
    0x2748938: mov    rbx,rsi
    0x274893b: lea    r14,[rsp+0x8]
    0x2748940: mov    rdi,r14
    0x2748943: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2748948: mov    rdi,rbx
    0x274894b: mov    rsi,r14
    0x274894e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2748953: mov    rdi,rbx
    0x2748956: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274895b: mov    DWORD PTR [rax],0xad4a6c3
    0x2748961: lea    r14,[rip+0x14b9828]        # 3c02190 <GameCore::Cache::Game::Economic::EventStream::ms_aEventInstances>
    0x2748968: mov    rdi,r14
    0x274896b: call   1dffd90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::size() const@plt>
    0x2748970: mov    ebp,eax
    0x2748972: mov    rdi,rbx
    0x2748975: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274897a: mov    DWORD PTR [rax+0x4],ebp
    0x274897d: mov    rdi,r14
    0x2748980: call   1edad20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::capacity() const@plt>
    0x2748985: mov    ebp,eax
    0x2748987: mov    rdi,rbx
    0x274898a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274898f: mov    DWORD PTR [rax+0x8],ebp
    0x2748992: mov    rdi,r14
    0x2748995: call   1e97bd0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::entry_size() const@plt>
    0x274899a: mov    ebp,eax
    0x274899c: mov    rdi,rbx
    0x274899f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27489a4: mov    DWORD PTR [rax+0x14],ebp
    0x27489a7: mov    rdi,r14
    0x27489aa: call   1f9dbf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::max_allocated() const@plt>
    0x27489af: mov    ebp,eax
    0x27489b1: mov    rdi,rbx
    0x27489b4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27489b9: mov    DWORD PTR [rax+0xc],ebp
    0x27489bc: add    rsp,0x20
    0x27489c0: pop    rbx
    0x27489c1: pop    r14
    0x27489c3: pop    rbp
    0x27489c4: ret
    */
    throw "TODO: reconstruct 0x2748930";
}
// XP2 pending 0x27487c0
void GameCore::Cache::Game::Economic::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27487c0: push   r15
    0x27487c2: push   r14
    0x27487c4: push   r12
    0x27487c6: push   rbx
    0x27487c7: sub    rsp,0xf8
    0x27487ce: mov    r15,QWORD PTR [rip+0x13c4b7b]        # 3b0d350 <GameCore::Cache::Game::Economic::EventStream::Manager::OnImprovementChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13c48c0>
    0x27487d5: lea    r12,[rsp+0xe0]
    0x27487dd: mov    rdi,r12
    0x27487e0: mov    rsi,r15
    0x27487e3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27487e8: mov    r14,QWORD PTR [rip+0x13c1769]        # 3b09f58 <GameCore::Cache::Game::Economic::EventStream::Manager::OnEconomicManagerCacheUpdate(GameCore::Events::CacheEventData const&)+0x13c1498>
    0x27487ef: lea    rbx,[rsp+0xc8]
    0x27487f7: mov    rdi,rbx
    0x27487fa: mov    rsi,r14
    0x27487fd: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2748802: mov    edi,0xe5b20b82
    0x2748807: mov    rsi,r12
    0x274880a: mov    rdx,rbx
    0x274880d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2748812: lea    r12,[rsp+0xb0]
    0x274881a: mov    rdi,r12
    0x274881d: mov    rsi,r15
    0x2748820: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2748825: lea    rbx,[rsp+0x98]
    0x274882d: mov    rdi,rbx
    0x2748830: mov    rsi,r14
    0x2748833: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2748838: mov    edi,0xb1a27578
    0x274883d: mov    rsi,r12
    0x2748840: mov    rdx,rbx
    0x2748843: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2748848: lea    r12,[rsp+0x80]
    0x2748850: mov    rdi,r12
    0x2748853: mov    rsi,r15
    0x2748856: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274885b: lea    rbx,[rsp+0x68]
    0x2748860: mov    rdi,rbx
    0x2748863: mov    rsi,r14
    0x2748866: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274886b: mov    edi,0xa625c726
    0x2748870: mov    rsi,r12
    0x2748873: mov    rdx,rbx
    0x2748876: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274887b: mov    rsi,QWORD PTR [rip+0x13c673e]        # 3b0efc0 <GameCore::Cache::Game::Economic::EventStream::Manager::OnImprovementVisibilityChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13c64e0>
    0x2748882: lea    r15,[rsp+0x50]
    0x2748887: mov    rdi,r15
    0x274888a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274888f: lea    rbx,[rsp+0x38]
    0x2748894: mov    rdi,rbx
    0x2748897: mov    rsi,r14
    0x274889a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274889f: mov    edi,0xf391d7b3
    0x27488a4: mov    rsi,r15
    0x27488a7: mov    rdx,rbx
    0x27488aa: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27488af: mov    rsi,QWORD PTR [rip+0x13d528a]        # 3b1db40 <GameCore::Cache::Game::Economic::EventStream::Manager::OnCorporationNameChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13d5030>
    0x27488b6: lea    r15,[rsp+0x20]
    0x27488bb: mov    rdi,r15
    0x27488be: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27488c3: lea    rbx,[rsp+0x8]
    0x27488c8: mov    rdi,rbx
    0x27488cb: mov    rsi,r14
    0x27488ce: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27488d3: mov    edi,0xd924d25e
    0x27488d8: mov    rsi,r15
    0x27488db: mov    rdx,rbx
    0x27488de: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27488e3: add    rsp,0xf8
    0x27488ea: pop    rbx
    0x27488eb: pop    r12
    0x27488ed: pop    r14
    0x27488ef: pop    r15
    0x27488f1: ret
    */
    throw "TODO: reconstruct 0x27487c0";
}
// XP2 pending 0x2748910
void GameCore::Cache::Game::Economic::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x2748910: ret
    */
    throw "TODO: reconstruct 0x2748910";
}
// XP2 pending 0x2748a90
void GameCore::Cache::Game::Economic::EventStream::Manager::OnImprovementChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2748a90: push   rbp
    0x2748a91: push   rbx
    0x2748a92: push   rax
    0x2748a93: mov    rbx,rsi
    0x2748a96: mov    ebp,edi
    0x2748a98: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2748a9d: lea    rsi,[rbx+0x48]
    0x2748aa1: mov    rdi,rax
    0x2748aa4: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2748aa9: mov    edx,DWORD PTR [rbx+0x50]
    0x2748aac: mov    edi,ebp
    0x2748aae: mov    esi,eax
    0x2748ab0: add    rsp,0x8
    0x2748ab4: pop    rbx
    0x2748ab5: pop    rbp
    0x2748ab6: jmp    1f7a3a0 <GameCore::Cache::Game::Economic::EventStream::Manager::PublishUpdate(unsigned int, int, GameCore::ImprovementTypes)@plt>
    */
    throw "TODO: reconstruct 0x2748a90";
}
// XP2 pending 0x2748ae0
void GameCore::Cache::Game::Economic::EventStream::Manager::OnImprovementVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2748ae0: push   rbp
    0x2748ae1: push   rbx
    0x2748ae2: push   rax
    0x2748ae3: mov    rbx,rsi
    0x2748ae6: mov    ebp,edi
    0x2748ae8: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2748aed: lea    rsi,[rbx+0x48]
    0x2748af1: mov    rdi,rax
    0x2748af4: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2748af9: mov    edx,DWORD PTR [rbx+0x50]
    0x2748afc: mov    edi,ebp
    0x2748afe: mov    esi,eax
    0x2748b00: add    rsp,0x8
    0x2748b04: pop    rbx
    0x2748b05: pop    rbp
    0x2748b06: jmp    1f7a3a0 <GameCore::Cache::Game::Economic::EventStream::Manager::PublishUpdate(unsigned int, int, GameCore::ImprovementTypes)@plt>
    */
    throw "TODO: reconstruct 0x2748ae0";
}
// XP2 pending 0x2748b10
void GameCore::Cache::Game::Economic::EventStream::Manager::OnCorporationNameChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2748b10: push   rbp
    0x2748b11: push   rbx
    0x2748b12: push   rax
    0x2748b13: mov    rbx,rsi
    0x2748b16: mov    ebp,edi
    0x2748b18: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2748b1d: lea    rsi,[rbx+0x48]
    0x2748b21: mov    rdi,rax
    0x2748b24: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2748b29: mov    edx,DWORD PTR [rbx+0x50]
    0x2748b2c: mov    edi,ebp
    0x2748b2e: mov    esi,eax
    0x2748b30: add    rsp,0x8
    0x2748b34: pop    rbx
    0x2748b35: pop    rbp
    0x2748b36: jmp    1f7a3a0 <GameCore::Cache::Game::Economic::EventStream::Manager::PublishUpdate(unsigned int, int, GameCore::ImprovementTypes)@plt>
    */
    throw "TODO: reconstruct 0x2748b10";
}
// XP2 pending 0x2748ac0
void GameCore::Cache::Game::Economic::EventStream::Manager::OnEconomicManagerCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2748ac0: cmp    DWORD PTR [rdi+0x8],0xad4a6c3
    0x2748ac7: jne    2748ad1
    0x2748ac9: mov    edi,DWORD PTR [rdi+0xc]
    0x2748acc: jmp    1edd7d0 <GameCore::Cache::Game::Economic::EventStream::Manager::Process(unsigned int)@plt>
    0x2748ad1: ret
    */
    throw "TODO: reconstruct 0x2748ac0";
}
#endif // XP2 scaffold
