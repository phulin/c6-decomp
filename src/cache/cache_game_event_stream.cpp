
#if 0 // XP2 scaffold
// GameCore::Cache::Game::EventStream::GameEntry
// XP2 pending 0x274fdf0
GameCore::Cache::Game::EventStream::GameEntry::GameEntry() {
    /* XP2 assembly
    0x274fdf0: add    rdi,0x10
    0x274fdf4: jmp    1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    */
    throw "TODO: reconstruct 0x274fdf0";
}
// XP2 pending 0x2751150
GameCore::Cache::Game::EventStream::GameEntry::~GameEntry() {
    /* XP2 assembly
    0x2751150: add    rdi,0x10
    0x2751154: jmp    1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    */
    throw "TODO: reconstruct 0x2751150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::EventStream::Manager
// XP2 pending 0x274f4e0
GameCore::Cache::Game::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x274f4e0: push   rbx
    0x274f4e1: mov    rbx,rdi
    0x274f4e4: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x274f4e9: mov    rax,QWORD PTR [rip+0x13b8748]        # 3b07c38 <vtable for GameCore::Cache::Game::EventStream::Manager+0x52198>
    0x274f4f0: add    rax,0x10
    0x274f4f4: mov    QWORD PTR [rbx],rax
    0x274f4f7: pop    rbx
    0x274f4f8: ret
    */
    throw "TODO: reconstruct 0x274f4e0";
}
// XP2 pending 0x274f100
uint GameCore::Cache::Game::EventStream::Manager::Add(const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    /* XP2 assembly
    0x274f100: push   rbp
    0x274f101: push   r15
    0x274f103: push   r14
    0x274f105: push   rbx
    0x274f106: push   rax
    0x274f107: mov    rbx,rdi
    0x274f10a: lea    r14,[rip+0x14b31df]        # 3c022f0 <GameCore::Cache::Game::EventStream::ms_aGameEventInstances>
    0x274f111: mov    rdi,r14
    0x274f114: call   1e00050 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::Alloc()@plt>
    0x274f119: mov    r15d,eax
    0x274f11c: mov    rdi,r14
    0x274f11f: mov    esi,r15d
    0x274f122: call   1f1d750 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::operator[](unsigned int)@plt>
    0x274f127: mov    rbp,rax
    0x274f12a: mov    rdi,rbx
    0x274f12d: mov    rsi,rbp
    0x274f130: call   1e26690 <GameCore::Cache::Game::Instance::Fill(GameCore::Game::Instance const*, GameCore::Game::Reflection::Constants1*)@plt>
    0x274f135: lea    rsi,[rbp+0xc]
    0x274f139: xor    edx,edx
    0x274f13b: mov    rdi,rbx
    0x274f13e: call   1f4b090 <GameCore::Cache::Game::Instance::Fill(GameCore::Game::Instance const*, GameCore::Game::Reflection::Variants1*, bool)@plt>
    0x274f143: lea    rbp,[rbp+0x10]
    0x274f147: mov    rdi,rbx
    0x274f14a: call   1efa8c0 <GameCore::Game::Instance::GetDynamicProperties() const@plt>
    0x274f14f: xor    edx,edx
    0x274f151: xor    ecx,ecx
    0x274f153: mov    rdi,rbp
    0x274f156: mov    rsi,rax
    0x274f159: call   1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x274f15e: mov    eax,r15d
    0x274f161: add    rsp,0x8
    0x274f165: pop    rbx
    0x274f166: pop    r14
    0x274f168: pop    r15
    0x274f16a: pop    rbp
    0x274f16b: ret
    */
    throw "TODO: reconstruct 0x274f100";
}
// XP2 pending 0x274f170
uint GameCore::Cache::Game::EventStream::Manager::AddPause(const GameCore::Game::Instance * pkGame, bool bState, bool bChildObjects) {
    /* XP2 assembly
    0x274f170: push   rbp
    0x274f171: push   r14
    0x274f173: push   rbx
    0x274f174: mov    ebx,esi
    0x274f176: lea    r14,[rip+0x14b31c3]        # 3c02340 <GameCore::Cache::Game::EventStream::ms_aGamePauseEventInstances>
    0x274f17d: mov    rdi,r14
    0x274f180: call   1f85730 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::Alloc()@plt>
    0x274f185: mov    ebp,eax
    0x274f187: mov    rdi,r14
    0x274f18a: mov    esi,ebp
    0x274f18c: call   1f7cc10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::operator[](unsigned int)@plt>
    0x274f191: mov    BYTE PTR [rax],bl
    0x274f193: mov    eax,ebp
    0x274f195: pop    rbx
    0x274f196: pop    r14
    0x274f198: pop    rbp
    0x274f199: ret
    */
    throw "TODO: reconstruct 0x274f170";
}
// XP2 pending 0x274f1a0
void GameCore::Cache::Game::EventStream::Manager::Process(GameCore::Cache::Game::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x274f1a0: push   rbp
    0x274f1a1: push   r14
    0x274f1a3: push   rbx
    0x274f1a4: mov    ebx,esi
    0x274f1a6: mov    ebp,edi
    0x274f1a8: cmp    ebp,0x7bf49c41
    0x274f1ae: je     274f1c0
    0x274f1b0: cmp    ebp,0x16650c94
    0x274f1b6: je     274f1f5
    0x274f1b8: cmp    ebp,0xea4123c7
    0x274f1be: jne    274f235
    0x274f1c0: lea    rdi,[rip+0x14b3129]        # 3c022f0 <GameCore::Cache::Game::EventStream::ms_aGameEventInstances>
    0x274f1c7: mov    esi,ebx
    0x274f1c9: call   1eee7c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::is_element_valid(unsigned int) const@plt>
    0x274f1ce: test   al,al
    0x274f1d0: je     274f235
    0x274f1d2: lea    rdi,[rip+0x14b3117]        # 3c022f0 <GameCore::Cache::Game::EventStream::ms_aGameEventInstances>
    0x274f1d9: mov    esi,ebx
    0x274f1db: call   1f1d750 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::operator[](unsigned int)@plt>
    0x274f1e0: mov    r14,rax
    0x274f1e3: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x274f1e8: mov    rdi,rax
    0x274f1eb: mov    rsi,r14
    0x274f1ee: call   1e85a80 <GameCore::Cache::Game::Instance::Update(GameCore::Cache::Game::EventStream::GameEntry const&)@plt>
    0x274f1f3: jmp    274f228
    0x274f1f5: lea    rdi,[rip+0x14b3144]        # 3c02340 <GameCore::Cache::Game::EventStream::ms_aGamePauseEventInstances>
    0x274f1fc: mov    esi,ebx
    0x274f1fe: call   1f312f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::is_element_valid(unsigned int) const@plt>
    0x274f203: test   al,al
    0x274f205: je     274f235
    0x274f207: lea    rdi,[rip+0x14b3132]        # 3c02340 <GameCore::Cache::Game::EventStream::ms_aGamePauseEventInstances>
    0x274f20e: mov    esi,ebx
    0x274f210: call   1f7cc10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::operator[](unsigned int)@plt>
    0x274f215: mov    r14,rax
    0x274f218: call   1ef1c50 <GameCore::Cache::Context::EditGame()@plt>
    0x274f21d: mov    rdi,rax
    0x274f220: mov    rsi,r14
    0x274f223: call   1f9bbb0 <GameCore::Cache::Game::Instance::Update(GameCore::Cache::Game::EventStream::GamePauseEntry const&)@plt>
    0x274f228: mov    edi,ebp
    0x274f22a: mov    esi,ebx
    0x274f22c: pop    rbx
    0x274f22d: pop    r14
    0x274f22f: pop    rbp
    0x274f230: jmp    1f01bc0 <GameCore::Cache::Game::EventStream::Manager::Destroy(GameCore::Cache::Game::EventStream::Type, unsigned int)@plt>
    0x274f235: pop    rbx
    0x274f236: pop    r14
    0x274f238: pop    rbp
    0x274f239: ret
    */
    throw "TODO: reconstruct 0x274f1a0";
}
// XP2 pending 0x274f240
void GameCore::Cache::Game::EventStream::Manager::Destroy(GameCore::Cache::Game::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x274f240: cmp    edi,0x7bf49c41
    0x274f246: je     274f258
    0x274f248: cmp    edi,0x16650c94
    0x274f24e: je     274f264
    0x274f250: cmp    edi,0xea4123c7
    0x274f256: jne    274f270
    0x274f258: lea    rdi,[rip+0x14b3091]        # 3c022f0 <GameCore::Cache::Game::EventStream::ms_aGameEventInstances>
    0x274f25f: jmp    1f4d610 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>&, unsigned int)@plt>
    0x274f264: lea    rdi,[rip+0x14b30d5]        # 3c02340 <GameCore::Cache::Game::EventStream::ms_aGamePauseEventInstances>
    0x274f26b: jmp    1e28360 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>&, unsigned int)@plt>
    0x274f270: ret
    */
    throw "TODO: reconstruct 0x274f240";
}
// XP2 pending 0x274f280
void GameCore::Cache::Game::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x274f280: push   rax
    0x274f281: lea    rdi,[rip+0x14b3068]        # 3c022f0 <GameCore::Cache::Game::EventStream::ms_aGameEventInstances>
    0x274f288: call   1ef93b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::clear()@plt>
    0x274f28d: lea    rdi,[rip+0x14b30ac]        # 3c02340 <GameCore::Cache::Game::EventStream::ms_aGamePauseEventInstances>
    0x274f294: pop    rax
    0x274f295: jmp    1ed3340 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::clear()@plt>
    */
    throw "TODO: reconstruct 0x274f280";
}
// XP2 pending 0x274ed50
void GameCore::Cache::Game::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x274ed50: push   rbx
    0x274ed51: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x274ed56: lea    rdx,[rip+0x7b9d03]        # 2f08a60 <typeinfo name for GameCore::Cache::GameEras::EventStream::Manager+0x30>
    0x274ed5d: mov    edi,0x8
    0x274ed62: mov    ecx,0x22
    0x274ed67: mov    r8d,0x33
    0x274ed6d: xor    r9d,r9d
    0x274ed70: mov    esi,eax
    0x274ed72: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x274ed77: mov    rbx,rax
    0x274ed7a: mov    rdi,rbx
    0x274ed7d: call   1f75c80 <GameCore::Cache::Game::EventStream::Manager::Manager()@plt>
    0x274ed82: mov    rdi,rbx
    0x274ed85: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x274ed8a: lea    rdi,[rip+0x7d6ac8]        # 2f25859 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xd69>
    0x274ed91: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x274ed96: lea    rdi,[rip+0x7b9d14]        # 2f08ab1 <typeinfo name for GameCore::Cache::GameEras::EventStream::Manager+0x81>
    0x274ed9d: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x274eda2: lea    rdi,[rip+0x6c495d]        # 2e13706 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c56>
    0x274eda9: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x274edae: pop    rbx
    0x274edaf: jmp    1e30e50 <GameCore::Cache::Game::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x274ed50";
}
// XP2 pending 0x274efa0
void GameCore::Cache::Game::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x274efa0: push   rax
    0x274efa1: lea    rdi,[rip+0x14b3348]        # 3c022f0 <GameCore::Cache::Game::EventStream::ms_aGameEventInstances>
    0x274efa8: call   1e8b160 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::destroy()@plt>
    0x274efad: lea    rdi,[rip+0x14b338c]        # 3c02340 <GameCore::Cache::Game::EventStream::ms_aGamePauseEventInstances>
    0x274efb4: pop    rax
    0x274efb5: jmp    1ee6470 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x274efa0";
}
// XP2 pending 0x274efd0
const char * GameCore::Cache::Game::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x274efd0: lea    rax,[rip+0x81afa9]        # 2f69f80 <RecycledIDContainerVersion_Current+0x36c>
    0x274efd7: ret
    */
    throw "TODO: reconstruct 0x274efd0";
}
// XP2 pending 0x274efe0
void GameCore::Cache::Game::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x274efe0: push   rbp
    0x274efe1: push   r14
    0x274efe3: push   rbx
    0x274efe4: sub    rsp,0x20
    0x274efe8: mov    rbx,rsi
    0x274efeb: lea    r14,[rsp+0x8]
    0x274eff0: mov    rdi,r14
    0x274eff3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x274eff8: mov    rdi,rbx
    0x274effb: mov    rsi,r14
    0x274effe: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x274f003: mov    rdi,rbx
    0x274f006: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274f00b: mov    DWORD PTR [rax],0xea4123c7
    0x274f011: lea    r14,[rip+0x14b32d8]        # 3c022f0 <GameCore::Cache::Game::EventStream::ms_aGameEventInstances>
    0x274f018: mov    rdi,r14
    0x274f01b: call   1ee0d20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::size() const@plt>
    0x274f020: mov    ebp,eax
    0x274f022: mov    rdi,rbx
    0x274f025: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274f02a: mov    DWORD PTR [rax+0x4],ebp
    0x274f02d: mov    rdi,r14
    0x274f030: call   1e5c370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::capacity() const@plt>
    0x274f035: mov    ebp,eax
    0x274f037: mov    rdi,rbx
    0x274f03a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274f03f: mov    DWORD PTR [rax+0x8],ebp
    0x274f042: mov    rdi,r14
    0x274f045: call   1f92120 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::entry_size() const@plt>
    0x274f04a: mov    ebp,eax
    0x274f04c: mov    rdi,rbx
    0x274f04f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274f054: mov    DWORD PTR [rax+0x14],ebp
    0x274f057: mov    rdi,r14
    0x274f05a: call   1f80cc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::max_allocated() const@plt>
    0x274f05f: mov    ebp,eax
    0x274f061: mov    rdi,rbx
    0x274f064: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274f069: mov    DWORD PTR [rax+0xc],ebp
    0x274f06c: lea    rbp,[rsp+0x8]
    0x274f071: mov    rdi,rbp
    0x274f074: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x274f079: mov    rdi,rbx
    0x274f07c: mov    rsi,rbp
    0x274f07f: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x274f084: mov    rdi,rbx
    0x274f087: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274f08c: mov    DWORD PTR [rax],0x16650c94
    0x274f092: lea    r14,[rip+0x14b32a7]        # 3c02340 <GameCore::Cache::Game::EventStream::ms_aGamePauseEventInstances>
    0x274f099: mov    rdi,r14
    0x274f09c: call   1e002b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::size() const@plt>
    0x274f0a1: mov    ebp,eax
    0x274f0a3: mov    rdi,rbx
    0x274f0a6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274f0ab: mov    DWORD PTR [rax+0x4],ebp
    0x274f0ae: mov    rdi,r14
    0x274f0b1: call   1e72610 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::capacity() const@plt>
    0x274f0b6: mov    ebp,eax
    0x274f0b8: mov    rdi,rbx
    0x274f0bb: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274f0c0: mov    DWORD PTR [rax+0x8],ebp
    0x274f0c3: mov    rdi,r14
    0x274f0c6: call   1ebb090 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::entry_size() const@plt>
    0x274f0cb: mov    ebp,eax
    0x274f0cd: mov    rdi,rbx
    0x274f0d0: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274f0d5: mov    DWORD PTR [rax+0x14],ebp
    0x274f0d8: mov    rdi,r14
    0x274f0db: call   1f9c680 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::max_allocated() const@plt>
    0x274f0e0: mov    ebp,eax
    0x274f0e2: mov    rdi,rbx
    0x274f0e5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x274f0ea: mov    DWORD PTR [rax+0xc],ebp
    0x274f0ed: add    rsp,0x20
    0x274f0f1: pop    rbx
    0x274f0f2: pop    r14
    0x274f0f4: pop    rbp
    0x274f0f5: ret
    */
    throw "TODO: reconstruct 0x274efe0";
}
// XP2 pending 0x274edc0
void GameCore::Cache::Game::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x274edc0: push   r15
    0x274edc2: push   r14
    0x274edc4: push   r12
    0x274edc6: push   rbx
    0x274edc7: sub    rsp,0x188
    0x274edce: mov    r15,QWORD PTR [rip+0x13ca6b3]        # 3b19488 <GameCore::Cache::Game::EventStream::Manager::OnTurnChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13ca1e8>
    0x274edd5: lea    r12,[rsp+0x170]
    0x274eddd: mov    rdi,r12
    0x274ede0: mov    rsi,r15
    0x274ede3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274ede8: mov    r14,QWORD PTR [rip+0x13c0f89]        # 3b0fd78 <GameCore::Cache::Game::EventStream::Manager::OnGameCacheUpdate(GameCore::Events::CacheEventData const&)+0x13c0a78>
    0x274edef: lea    rbx,[rsp+0x158]
    0x274edf7: mov    rdi,rbx
    0x274edfa: mov    rsi,r14
    0x274edfd: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274ee02: mov    edi,0x21535587
    0x274ee07: mov    rsi,r12
    0x274ee0a: mov    rdx,rbx
    0x274ee0d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274ee12: lea    r12,[rsp+0x140]
    0x274ee1a: mov    rdi,r12
    0x274ee1d: mov    rsi,r15
    0x274ee20: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274ee25: lea    rbx,[rsp+0x128]
    0x274ee2d: mov    rdi,rbx
    0x274ee30: mov    rsi,r14
    0x274ee33: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274ee38: mov    edi,0x11c07b90
    0x274ee3d: mov    rsi,r12
    0x274ee40: mov    rdx,rbx
    0x274ee43: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274ee48: lea    r12,[rsp+0x110]
    0x274ee50: mov    rdi,r12
    0x274ee53: mov    rsi,r15
    0x274ee56: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274ee5b: lea    rbx,[rsp+0xf8]
    0x274ee63: mov    rdi,rbx
    0x274ee66: mov    rsi,r14
    0x274ee69: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274ee6e: mov    edi,0x6e63a083
    0x274ee73: mov    rsi,r12
    0x274ee76: mov    rdx,rbx
    0x274ee79: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274ee7e: lea    r12,[rsp+0xe0]
    0x274ee86: mov    rdi,r12
    0x274ee89: mov    rsi,r15
    0x274ee8c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274ee91: lea    rbx,[rsp+0xc8]
    0x274ee99: mov    rdi,rbx
    0x274ee9c: mov    rsi,r14
    0x274ee9f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274eea4: mov    edi,0xd7b3572b
    0x274eea9: mov    rsi,r12
    0x274eeac: mov    rdx,rbx
    0x274eeaf: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274eeb4: lea    r12,[rsp+0xb0]
    0x274eebc: mov    rdi,r12
    0x274eebf: mov    rsi,r15
    0x274eec2: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274eec7: lea    rbx,[rsp+0x98]
    0x274eecf: mov    rdi,rbx
    0x274eed2: mov    rsi,r14
    0x274eed5: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274eeda: mov    edi,0xf16721cf
    0x274eedf: mov    rsi,r12
    0x274eee2: mov    rdx,rbx
    0x274eee5: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274eeea: lea    r12,[rsp+0x80]
    0x274eef2: mov    rdi,r12
    0x274eef5: mov    rsi,r15
    0x274eef8: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274eefd: lea    rbx,[rsp+0x68]
    0x274ef02: mov    rdi,rbx
    0x274ef05: mov    rsi,r14
    0x274ef08: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274ef0d: mov    edi,0xc0372152
    0x274ef12: mov    rsi,r12
    0x274ef15: mov    rdx,rbx
    0x274ef18: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274ef1d: mov    rsi,QWORD PTR [rip+0x13c2c4c]        # 3b11b70 <GameCore::Cache::Game::EventStream::Manager::OnGamePauseChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13c2860>
    0x274ef24: lea    r15,[rsp+0x50]
    0x274ef29: mov    rdi,r15
    0x274ef2c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274ef31: lea    rbx,[rsp+0x38]
    0x274ef36: mov    rdi,rbx
    0x274ef39: mov    rsi,r14
    0x274ef3c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274ef41: mov    edi,0x562fd140
    0x274ef46: mov    rsi,r15
    0x274ef49: mov    rdx,rbx
    0x274ef4c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274ef51: mov    rsi,QWORD PTR [rip+0x13ce628]        # 3b1d580 <GameCore::Cache::Game::EventStream::Manager::OnGamePropertyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13ce200>
    0x274ef58: lea    r15,[rsp+0x20]
    0x274ef5d: mov    rdi,r15
    0x274ef60: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x274ef65: lea    rbx,[rsp+0x8]
    0x274ef6a: mov    rdi,rbx
    0x274ef6d: mov    rsi,r14
    0x274ef70: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x274ef75: mov    edi,0x4082a91e
    0x274ef7a: mov    rsi,r15
    0x274ef7d: mov    rdx,rbx
    0x274ef80: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x274ef85: add    rsp,0x188
    0x274ef8c: pop    rbx
    0x274ef8d: pop    r12
    0x274ef8f: pop    r14
    0x274ef91: pop    r15
    0x274ef93: ret
    */
    throw "TODO: reconstruct 0x274edc0";
}
// XP2 pending 0x274efc0
void GameCore::Cache::Game::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x274efc0: ret
    */
    throw "TODO: reconstruct 0x274efc0";
}
// XP2 pending 0x274f2a0
void GameCore::Cache::Game::EventStream::Manager::OnTurnChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x274f2a0: push   rbp
    0x274f2a1: push   r15
    0x274f2a3: push   r14
    0x274f2a5: push   rbx
    0x274f2a6: push   rax
    0x274f2a7: mov    r14d,edi
    0x274f2aa: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x274f2af: xor    esi,esi
    0x274f2b1: mov    rdi,rax
    0x274f2b4: call   1ef7260 <GameCore::Cache::Game::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x274f2b9: mov    ebp,eax
    0x274f2bb: cmp    ebp,0xffffffff
    0x274f2be: je     274f2ee
    0x274f2c0: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x274f2c5: mov    rbx,rax
    0x274f2c8: mov    rax,QWORD PTR [rbx]
    0x274f2cb: mov    r15,QWORD PTR [rax+0xb8]
    0x274f2d2: mov    rdi,rsp
    0x274f2d5: mov    esi,0xea4123c7
    0x274f2da: mov    edx,ebp
    0x274f2dc: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x274f2e1: mov    rdx,QWORD PTR [rsp]
    0x274f2e5: mov    rdi,rbx
    0x274f2e8: mov    esi,r14d
    0x274f2eb: call   r15
    0x274f2ee: add    rsp,0x8
    0x274f2f2: pop    rbx
    0x274f2f3: pop    r14
    0x274f2f5: pop    r15
    0x274f2f7: pop    rbp
    0x274f2f8: ret
    */
    throw "TODO: reconstruct 0x274f2a0";
}
// XP2 pending 0x274f310
void GameCore::Cache::Game::EventStream::Manager::OnGamePauseChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x274f310: push   rbp
    0x274f311: push   r15
    0x274f313: push   r14
    0x274f315: push   rbx
    0x274f316: push   rax
    0x274f317: mov    rbp,rsi
    0x274f31a: mov    r14d,edi
    0x274f31d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x274f322: xor    esi,esi
    0x274f324: cmp    DWORD PTR [rbp+0x50],0x0
    0x274f328: setne  sil
    0x274f32c: xor    edx,edx
    0x274f32e: call   1f09130 <GameCore::Cache::Game::EventStream::Manager::AddPause(GameCore::Game::Instance const*, bool, bool)@plt>
    0x274f333: mov    ebp,eax
    0x274f335: cmp    ebp,0xffffffff
    0x274f338: je     274f368
    0x274f33a: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x274f33f: mov    rbx,rax
    0x274f342: mov    rax,QWORD PTR [rbx]
    0x274f345: mov    r15,QWORD PTR [rax+0xb8]
    0x274f34c: mov    rdi,rsp
    0x274f34f: mov    esi,0x16650c94
    0x274f354: mov    edx,ebp
    0x274f356: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x274f35b: mov    rdx,QWORD PTR [rsp]
    0x274f35f: mov    rdi,rbx
    0x274f362: mov    esi,r14d
    0x274f365: call   r15
    0x274f368: add    rsp,0x8
    0x274f36c: pop    rbx
    0x274f36d: pop    r14
    0x274f36f: pop    r15
    0x274f371: pop    rbp
    0x274f372: ret
    */
    throw "TODO: reconstruct 0x274f310";
}
// XP2 pending 0x274f380
void GameCore::Cache::Game::EventStream::Manager::OnGamePropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x274f380: push   rbp
    0x274f381: push   r15
    0x274f383: push   r14
    0x274f385: push   rbx
    0x274f386: push   rax
    0x274f387: mov    r14d,edi
    0x274f38a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x274f38f: xor    esi,esi
    0x274f391: mov    rdi,rax
    0x274f394: call   1ef7260 <GameCore::Cache::Game::EventStream::Manager::Add(GameCore::Game::Instance const*, bool)@plt>
    0x274f399: mov    ebp,eax
    0x274f39b: cmp    ebp,0xffffffff
    0x274f39e: je     274f3ce
    0x274f3a0: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x274f3a5: mov    rbx,rax
    0x274f3a8: mov    rax,QWORD PTR [rbx]
    0x274f3ab: mov    r15,QWORD PTR [rax+0xb8]
    0x274f3b2: mov    rdi,rsp
    0x274f3b5: mov    esi,0x7bf49c41
    0x274f3ba: mov    edx,ebp
    0x274f3bc: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x274f3c1: mov    rdx,QWORD PTR [rsp]
    0x274f3c5: mov    rdi,rbx
    0x274f3c8: mov    esi,r14d
    0x274f3cb: call   r15
    0x274f3ce: add    rsp,0x8
    0x274f3d2: pop    rbx
    0x274f3d3: pop    r14
    0x274f3d5: pop    r15
    0x274f3d7: pop    rbp
    0x274f3d8: ret
    */
    throw "TODO: reconstruct 0x274f380";
}
// XP2 pending 0x274f300
void GameCore::Cache::Game::EventStream::Manager::OnGameCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x274f300: mov    eax,DWORD PTR [rdi+0x8]
    0x274f303: mov    esi,DWORD PTR [rdi+0xc]
    0x274f306: mov    edi,eax
    0x274f308: jmp    1f51760 <GameCore::Cache::Game::EventStream::Manager::Process(GameCore::Cache::Game::EventStream::Type, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x274f300";
}
#endif // XP2 scaffold
