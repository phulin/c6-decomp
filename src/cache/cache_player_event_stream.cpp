
#if 0 // XP2 scaffold
// GameCore::Cache::Player::EventStream::Manager
// XP2 pending 0x27d2d30
GameCore::Cache::Player::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27d2d30: push   rbx
    0x27d2d31: mov    rbx,rdi
    0x27d2d34: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27d2d39: mov    rax,QWORD PTR [rip+0x134e0a0]        # 3b20de0 <vtable for GameCore::Cache::Player::EventStream::Manager+0x68e00>
    0x27d2d40: add    rax,0x10
    0x27d2d44: mov    QWORD PTR [rbx],rax
    0x27d2d47: pop    rbx
    0x27d2d48: ret
    */
    throw "TODO: reconstruct 0x27d2d30";
}
// XP2 pending 0x27d2520
uint GameCore::Cache::Player::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27d2520: push   rbx
    0x27d2521: sub    rsp,0x160
    0x27d2528: mov    rbx,rdi
    0x27d252b: mov    rdi,rsp
    0x27d252e: call   1eeeb00 <GameCore::Cache::Player::EventStream::PlayerEntry::PlayerEntry()@plt>
    0x27d2533: mov    rdi,rbx
    0x27d2536: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27d253b: mov    DWORD PTR [rsp],eax
    0x27d253e: lea    rsi,[rsp+0x8]
    0x27d2543: xor    edx,edx
    0x27d2545: mov    rdi,rbx
    0x27d2548: call   1f0ffa0 <GameCore::Cache::Player::Instance::Fill(GameCore::Player::Instance const*, GameCore::Player::Reflection::Variants1*, bool)@plt>
    0x27d254d: mov    rdi,rbx
    0x27d2550: call   1f53670 <GameCore::Player::Instance::GetDynamicProperties() const@plt>
    0x27d2555: lea    rdi,[rsp+0x50]
    0x27d255a: xor    edx,edx
    0x27d255c: xor    ecx,ecx
    0x27d255e: mov    rsi,rax
    0x27d2561: call   1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x27d2566: lea    rdi,[rsp+0xa8]
    0x27d256e: mov    rsi,rsp
    0x27d2571: call   1f077f0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Player::EventStream::PlayerEntry const&)@plt>
    0x27d2576: lea    rdi,[rip+0x1430c63]        # 3c031e0 <GameCore::Cache::Player::EventStream::ms_aPlayerEventInstances>
    0x27d257d: lea    rsi,[rsp+0xa8]
    0x27d2585: call   1e5bba0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>&&)@plt>
    0x27d258a: mov    ebx,eax
    0x27d258c: lea    rdi,[rsp+0xa8]
    0x27d2594: call   1fab330 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27d2599: mov    rdi,rsp
    0x27d259c: call   1e25b00 <GameCore::Cache::Player::EventStream::PlayerEntry::~PlayerEntry()@plt>
    0x27d25a1: mov    eax,ebx
    0x27d25a3: add    rsp,0x160
    0x27d25aa: pop    rbx
    0x27d25ab: ret
    0x27d25ac: mov    rbx,rax
    0x27d25af: lea    rdi,[rsp+0xa8]
    0x27d25b7: call   1fab330 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27d25bc: jmp    27d25c3
    0x27d25be: jmp    27d25c0
    0x27d25c0: mov    rbx,rax
    0x27d25c3: mov    rdi,rsp
    0x27d25c6: call   1e25b00 <GameCore::Cache::Player::EventStream::PlayerEntry::~PlayerEntry()@plt>
    0x27d25cb: mov    rdi,rbx
    0x27d25ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27d2520";
}
// XP2 pending 0x27d25e0
uint GameCore::Cache::Player::EventStream::Manager::AddManager(bool bChildObjects) {
    /* XP2 assembly
    0x27d25e0: push   rbx
    0x27d25e1: sub    rsp,0x20
    0x27d25e5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27d25ea: mov    rbx,rax
    0x27d25ed: mov    rdi,rbx
    0x27d25f0: call   1f38290 <GameCore::Player::Manager::GetLocalPlayer() const@plt>
    0x27d25f5: mov    DWORD PTR [rsp],eax
    0x27d25f8: mov    rdi,rbx
    0x27d25fb: call   1e11dd0 <GameCore::Player::Manager::GetLocalObserver() const@plt>
    0x27d2600: mov    DWORD PTR [rsp+0x4],eax
    0x27d2604: lea    rbx,[rsp+0x8]
    0x27d2609: mov    rsi,rsp
    0x27d260c: mov    rdi,rbx
    0x27d260f: call   1e8e230 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Player::EventStream::PlayerManagerEntry const&)@plt>
    0x27d2614: lea    rdi,[rip+0x1430c15]        # 3c03230 <GameCore::Cache::Player::EventStream::ms_aPlayerManagerEventInstances>
    0x27d261b: mov    rsi,rbx
    0x27d261e: call   1e3d9a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>&&)@plt>
    0x27d2623: add    rsp,0x20
    0x27d2627: pop    rbx
    0x27d2628: ret
    */
    throw "TODO: reconstruct 0x27d25e0";
}
// XP2 pending 0x27d2630
uint GameCore::Cache::Player::EventStream::Manager::AddInitialization(GameCore::PlayerTypes ePlayer, bool bState, bool bChildObjects) {
    /* XP2 assembly
    0x27d2630: push   rbx
    0x27d2631: sub    rsp,0x20
    0x27d2635: mov    DWORD PTR [rsp],edi
    0x27d2638: mov    BYTE PTR [rsp+0x4],sil
    0x27d263d: lea    rbx,[rsp+0x8]
    0x27d2642: mov    rsi,rsp
    0x27d2645: mov    rdi,rbx
    0x27d2648: call   1edcfb0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Player::EventStream::PlayerInitializationEntry const&)@plt>
    0x27d264d: lea    rdi,[rip+0x1430c2c]        # 3c03280 <GameCore::Cache::Player::EventStream::ms_aPlayerInitializationEventInstances>
    0x27d2654: mov    rsi,rbx
    0x27d2657: call   1edc180 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>&&)@plt>
    0x27d265c: add    rsp,0x20
    0x27d2660: pop    rbx
    0x27d2661: ret
    */
    throw "TODO: reconstruct 0x27d2630";
}
// XP2 pending 0x27d2670
void GameCore::Cache::Player::EventStream::Manager::Process(GameCore::Cache::Player::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x27d2670: push   rbp
    0x27d2671: push   r14
    0x27d2673: push   rbx
    0x27d2674: mov    ebx,esi
    0x27d2676: mov    ebp,edi
    0x27d2678: cmp    ebp,0x76713d68
    0x27d267e: je     27d26e6
    0x27d2680: cmp    ebp,0xf11ec265
    0x27d2686: je     27d2720
    0x27d268c: cmp    ebp,0x971e421c
    0x27d2692: jne    27d2765
    0x27d2698: lea    rdi,[rip+0x1430b41]        # 3c031e0 <GameCore::Cache::Player::EventStream::ms_aPlayerEventInstances>
    0x27d269f: mov    esi,ebx
    0x27d26a1: call   1ef5470 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::is_element_valid(unsigned int) const@plt>
    0x27d26a6: test   al,al
    0x27d26a8: je     27d2765
    0x27d26ae: lea    rdi,[rip+0x1430b2b]        # 3c031e0 <GameCore::Cache::Player::EventStream::ms_aPlayerEventInstances>
    0x27d26b5: mov    esi,ebx
    0x27d26b7: call   1f78950 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::operator[](unsigned int)@plt>
    0x27d26bc: mov    r14,rax
    0x27d26bf: mov    edi,DWORD PTR [r14]
    0x27d26c2: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27d26c7: mov    edx,0x1
    0x27d26cc: mov    rdi,rax
    0x27d26cf: mov    rsi,r14
    0x27d26d2: call   1e264a0 <GameCore::Cache::Player::Instance::Update(GameCore::Cache::Player::EventStream::PlayerEntry const&, bool)@plt>
    0x27d26d7: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27d26dc: mov    rdi,rax
    0x27d26df: call   1e72d20 <GameCore::Cache::Player::Manager::InitializeLists()@plt>
    0x27d26e4: jmp    27d2758
    0x27d26e6: lea    rdi,[rip+0x1430b43]        # 3c03230 <GameCore::Cache::Player::EventStream::ms_aPlayerManagerEventInstances>
    0x27d26ed: mov    esi,ebx
    0x27d26ef: call   1efe2f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::is_element_valid(unsigned int) const@plt>
    0x27d26f4: test   al,al
    0x27d26f6: je     27d2765
    0x27d26f8: lea    rdi,[rip+0x1430b31]        # 3c03230 <GameCore::Cache::Player::EventStream::ms_aPlayerManagerEventInstances>
    0x27d26ff: mov    esi,ebx
    0x27d2701: call   1f62180 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::operator[](unsigned int)@plt>
    0x27d2706: mov    r14,rax
    0x27d2709: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27d270e: mov    edx,0x1
    0x27d2713: mov    rdi,rax
    0x27d2716: mov    rsi,r14
    0x27d2719: call   1e24fc0 <GameCore::Cache::Player::Manager::Update(GameCore::Cache::Player::EventStream::PlayerManagerEntry const&, bool)@plt>
    0x27d271e: jmp    27d2758
    0x27d2720: lea    rdi,[rip+0x1430b59]        # 3c03280 <GameCore::Cache::Player::EventStream::ms_aPlayerInitializationEventInstances>
    0x27d2727: mov    esi,ebx
    0x27d2729: call   1e4ca10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::is_element_valid(unsigned int) const@plt>
    0x27d272e: test   al,al
    0x27d2730: je     27d2765
    0x27d2732: lea    rdi,[rip+0x1430b47]        # 3c03280 <GameCore::Cache::Player::EventStream::ms_aPlayerInitializationEventInstances>
    0x27d2739: mov    esi,ebx
    0x27d273b: call   1f8d600 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::operator[](unsigned int)@plt>
    0x27d2740: mov    r14,rax
    0x27d2743: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27d2748: mov    edx,0x1
    0x27d274d: mov    rdi,rax
    0x27d2750: mov    rsi,r14
    0x27d2753: call   1e73d90 <GameCore::Cache::Player::Manager::Update(GameCore::Cache::Player::EventStream::PlayerInitializationEntry const&, bool)@plt>
    0x27d2758: mov    edi,ebp
    0x27d275a: mov    esi,ebx
    0x27d275c: pop    rbx
    0x27d275d: pop    r14
    0x27d275f: pop    rbp
    0x27d2760: jmp    1f91b60 <GameCore::Cache::Player::EventStream::Manager::Destroy(GameCore::Cache::Player::EventStream::Type, unsigned int)@plt>
    0x27d2765: pop    rbx
    0x27d2766: pop    r14
    0x27d2768: pop    rbp
    0x27d2769: ret
    */
    throw "TODO: reconstruct 0x27d2670";
}
// XP2 pending 0x27d2770
void GameCore::Cache::Player::EventStream::Manager::Destroy(GameCore::Cache::Player::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x27d2770: cmp    edi,0x76713d68
    0x27d2776: je     27d2794
    0x27d2778: cmp    edi,0xf11ec265
    0x27d277e: je     27d27a0
    0x27d2780: cmp    edi,0x971e421c
    0x27d2786: jne    27d27ac
    0x27d2788: lea    rdi,[rip+0x1430a51]        # 3c031e0 <GameCore::Cache::Player::EventStream::ms_aPlayerEventInstances>
    0x27d278f: jmp    1f148e0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>&, unsigned int)@plt>
    0x27d2794: lea    rdi,[rip+0x1430a95]        # 3c03230 <GameCore::Cache::Player::EventStream::ms_aPlayerManagerEventInstances>
    0x27d279b: jmp    1f5c300 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>&, unsigned int)@plt>
    0x27d27a0: lea    rdi,[rip+0x1430ad9]        # 3c03280 <GameCore::Cache::Player::EventStream::ms_aPlayerInitializationEventInstances>
    0x27d27a7: jmp    1f64630 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>&, unsigned int)@plt>
    0x27d27ac: ret
    */
    throw "TODO: reconstruct 0x27d2770";
}
// XP2 pending 0x27d27b0
void GameCore::Cache::Player::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27d27b0: push   rax
    0x27d27b1: lea    rdi,[rip+0x1430a28]        # 3c031e0 <GameCore::Cache::Player::EventStream::ms_aPlayerEventInstances>
    0x27d27b8: call   1ebfc70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::clear()@plt>
    0x27d27bd: lea    rdi,[rip+0x1430a6c]        # 3c03230 <GameCore::Cache::Player::EventStream::ms_aPlayerManagerEventInstances>
    0x27d27c4: call   1ec2130 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::clear()@plt>
    0x27d27c9: lea    rdi,[rip+0x1430ab0]        # 3c03280 <GameCore::Cache::Player::EventStream::ms_aPlayerInitializationEventInstances>
    0x27d27d0: pop    rax
    0x27d27d1: jmp    1ea6570 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27d27b0";
}
// XP2 pending 0x27d1e90
void GameCore::Cache::Player::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27d1e90: push   rbx
    0x27d1e91: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27d1e96: lea    rdx,[rip+0x74309b]        # 2f14f38 <typeinfo name for GameCore::Cache::PlayerDiplomacy::EventStream::Manager+0x38>
    0x27d1e9d: mov    edi,0x8
    0x27d1ea2: mov    ecx,0x2e
    0x27d1ea7: mov    r8d,0x33
    0x27d1ead: xor    r9d,r9d
    0x27d1eb0: mov    esi,eax
    0x27d1eb2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27d1eb7: mov    rbx,rax
    0x27d1eba: mov    rdi,rbx
    0x27d1ebd: call   1e35ce0 <GameCore::Cache::Player::EventStream::Manager::Manager()@plt>
    0x27d1ec2: mov    rdi,rbx
    0x27d1ec5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27d1eca: lea    rdi,[rip+0x6ca032]        # 2e9bf03 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x67d3>
    0x27d1ed1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27d1ed6: lea    rdi,[rip+0x7430ae]        # 2f14f8b <typeinfo name for GameCore::Cache::PlayerDiplomacy::EventStream::Manager+0x8b>
    0x27d1edd: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27d1ee2: lea    rdi,[rip+0x7430b1]        # 2f14f9a <typeinfo name for GameCore::Cache::PlayerDiplomacy::EventStream::Manager+0x9a>
    0x27d1ee9: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27d1eee: pop    rbx
    0x27d1eef: jmp    1e0a9c0 <GameCore::Cache::Player::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27d1e90";
}
// XP2 pending 0x27d2330
void GameCore::Cache::Player::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27d2330: push   rax
    0x27d2331: lea    rdi,[rip+0x1430ea8]        # 3c031e0 <GameCore::Cache::Player::EventStream::ms_aPlayerEventInstances>
    0x27d2338: call   1ec1de0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::destroy()@plt>
    0x27d233d: lea    rdi,[rip+0x1430eec]        # 3c03230 <GameCore::Cache::Player::EventStream::ms_aPlayerManagerEventInstances>
    0x27d2344: call   1f51610 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::destroy()@plt>
    0x27d2349: lea    rdi,[rip+0x1430f30]        # 3c03280 <GameCore::Cache::Player::EventStream::ms_aPlayerInitializationEventInstances>
    0x27d2350: pop    rax
    0x27d2351: jmp    1f80270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27d2330";
}
// XP2 pending 0x27d2a90
void GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27d2a90: push   rbp
    0x27d2a91: push   r15
    0x27d2a93: push   r14
    0x27d2a95: push   rbx
    0x27d2a96: push   rax
    0x27d2a97: mov    ebp,esi
    0x27d2a99: mov    r14d,edi
    0x27d2a9c: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x27d2aa1: mov    rdi,rax
    0x27d2aa4: mov    esi,ebp
    0x27d2aa6: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27d2aab: test   al,al
    0x27d2aad: je     27d2af0
    0x27d2aaf: mov    edi,ebp
    0x27d2ab1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27d2ab6: xor    esi,esi
    0x27d2ab8: mov    rdi,rax
    0x27d2abb: call   1e32c20 <GameCore::Cache::Player::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27d2ac0: mov    ebp,eax
    0x27d2ac2: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d2ac7: mov    rbx,rax
    0x27d2aca: mov    rax,QWORD PTR [rbx]
    0x27d2acd: mov    r15,QWORD PTR [rax+0xb8]
    0x27d2ad4: mov    rdi,rsp
    0x27d2ad7: mov    esi,0x971e421c
    0x27d2adc: mov    edx,ebp
    0x27d2ade: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27d2ae3: mov    rdx,QWORD PTR [rsp]
    0x27d2ae7: mov    rdi,rbx
    0x27d2aea: mov    esi,r14d
    0x27d2aed: call   r15
    0x27d2af0: add    rsp,0x8
    0x27d2af4: pop    rbx
    0x27d2af5: pop    r14
    0x27d2af7: pop    r15
    0x27d2af9: pop    rbp
    0x27d2afa: ret
    */
    throw "TODO: reconstruct 0x27d2a90";
}
// XP2 pending 0x27d2b00
void GameCore::Cache::Player::EventStream::Manager::PublishManagerCacheUpdate(uint hEvent) {
    /* XP2 assembly
    0x27d2b00: push   rbp
    0x27d2b01: push   r15
    0x27d2b03: push   r14
    0x27d2b05: push   rbx
    0x27d2b06: push   rax
    0x27d2b07: mov    r14d,edi
    0x27d2b0a: xor    edi,edi
    0x27d2b0c: call   1ef0fd0 <GameCore::Cache::Player::EventStream::Manager::AddManager(bool)@plt>
    0x27d2b11: mov    ebp,eax
    0x27d2b13: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d2b18: mov    rbx,rax
    0x27d2b1b: mov    rax,QWORD PTR [rbx]
    0x27d2b1e: mov    r15,QWORD PTR [rax+0xb8]
    0x27d2b25: mov    rdi,rsp
    0x27d2b28: mov    esi,0x76713d68
    0x27d2b2d: mov    edx,ebp
    0x27d2b2f: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27d2b34: mov    rdx,QWORD PTR [rsp]
    0x27d2b38: mov    rdi,rbx
    0x27d2b3b: mov    esi,r14d
    0x27d2b3e: call   r15
    0x27d2b41: add    rsp,0x8
    0x27d2b45: pop    rbx
    0x27d2b46: pop    r14
    0x27d2b48: pop    r15
    0x27d2b4a: pop    rbp
    0x27d2b4b: ret
    */
    throw "TODO: reconstruct 0x27d2b00";
}
// XP2 pending 0x27d2b50
void GameCore::Cache::Player::EventStream::Manager::PublishInitializationCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer, bool bState) {
    /* XP2 assembly
    0x27d2b50: push   rbp
    0x27d2b51: push   r15
    0x27d2b53: push   r14
    0x27d2b55: push   rbx
    0x27d2b56: push   rax
    0x27d2b57: mov    eax,edx
    0x27d2b59: mov    r14d,edi
    0x27d2b5c: xor    edx,edx
    0x27d2b5e: mov    edi,esi
    0x27d2b60: mov    esi,eax
    0x27d2b62: call   1f19d70 <GameCore::Cache::Player::EventStream::Manager::AddInitialization(GameCore::PlayerTypes, bool, bool)@plt>
    0x27d2b67: mov    ebp,eax
    0x27d2b69: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d2b6e: mov    rbx,rax
    0x27d2b71: mov    rax,QWORD PTR [rbx]
    0x27d2b74: mov    r15,QWORD PTR [rax+0xb8]
    0x27d2b7b: mov    rdi,rsp
    0x27d2b7e: mov    esi,0xf11ec265
    0x27d2b83: mov    edx,ebp
    0x27d2b85: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27d2b8a: mov    rdx,QWORD PTR [rsp]
    0x27d2b8e: mov    rdi,rbx
    0x27d2b91: mov    esi,r14d
    0x27d2b94: call   r15
    0x27d2b97: add    rsp,0x8
    0x27d2b9b: pop    rbx
    0x27d2b9c: pop    r14
    0x27d2b9e: pop    r15
    0x27d2ba0: pop    rbp
    0x27d2ba1: ret
    */
    throw "TODO: reconstruct 0x27d2b50";
}
// XP2 pending 0x27d2370
const char * GameCore::Cache::Player::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27d2370: lea    rax,[rip+0x71d8b4]        # 2eefc2b <typeinfo name for GameCore::Game::Economic::Manager+0x10b>
    0x27d2377: ret
    */
    throw "TODO: reconstruct 0x27d2370";
}
// XP2 pending 0x27d2380
void GameCore::Cache::Player::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27d2380: push   rbp
    0x27d2381: push   r14
    0x27d2383: push   rbx
    0x27d2384: sub    rsp,0x20
    0x27d2388: mov    rbx,rsi
    0x27d238b: lea    r14,[rsp+0x8]
    0x27d2390: mov    rdi,r14
    0x27d2393: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27d2398: mov    rdi,rbx
    0x27d239b: mov    rsi,r14
    0x27d239e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27d23a3: mov    rdi,rbx
    0x27d23a6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d23ab: mov    DWORD PTR [rax],0x971e421c
    0x27d23b1: lea    r14,[rip+0x1430e28]        # 3c031e0 <GameCore::Cache::Player::EventStream::ms_aPlayerEventInstances>
    0x27d23b8: mov    rdi,r14
    0x27d23bb: call   1e4eac0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::size() const@plt>
    0x27d23c0: mov    ebp,eax
    0x27d23c2: mov    rdi,rbx
    0x27d23c5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d23ca: mov    DWORD PTR [rax+0x4],ebp
    0x27d23cd: mov    rdi,r14
    0x27d23d0: call   1ea8560 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::capacity() const@plt>
    0x27d23d5: mov    ebp,eax
    0x27d23d7: mov    rdi,rbx
    0x27d23da: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d23df: mov    DWORD PTR [rax+0x8],ebp
    0x27d23e2: mov    rdi,r14
    0x27d23e5: call   1ec66a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::entry_size() const@plt>
    0x27d23ea: mov    ebp,eax
    0x27d23ec: mov    rdi,rbx
    0x27d23ef: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d23f4: mov    DWORD PTR [rax+0x14],ebp
    0x27d23f7: mov    rdi,r14
    0x27d23fa: call   1e3ac20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::max_allocated() const@plt>
    0x27d23ff: mov    ebp,eax
    0x27d2401: mov    rdi,rbx
    0x27d2404: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d2409: mov    DWORD PTR [rax+0xc],ebp
    0x27d240c: lea    rbp,[rsp+0x8]
    0x27d2411: mov    rdi,rbp
    0x27d2414: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27d2419: mov    rdi,rbx
    0x27d241c: mov    rsi,rbp
    0x27d241f: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27d2424: mov    rdi,rbx
    0x27d2427: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d242c: mov    DWORD PTR [rax],0x76713d68
    0x27d2432: lea    r14,[rip+0x1430df7]        # 3c03230 <GameCore::Cache::Player::EventStream::ms_aPlayerManagerEventInstances>
    0x27d2439: mov    rdi,r14
    0x27d243c: call   1eb2270 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::size() const@plt>
    0x27d2441: mov    ebp,eax
    0x27d2443: mov    rdi,rbx
    0x27d2446: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d244b: mov    DWORD PTR [rax+0x4],ebp
    0x27d244e: mov    rdi,r14
    0x27d2451: call   1e34340 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::capacity() const@plt>
    0x27d2456: mov    ebp,eax
    0x27d2458: mov    rdi,rbx
    0x27d245b: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d2460: mov    DWORD PTR [rax+0x8],ebp
    0x27d2463: mov    rdi,r14
    0x27d2466: call   1eec570 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::entry_size() const@plt>
    0x27d246b: mov    ebp,eax
    0x27d246d: mov    rdi,rbx
    0x27d2470: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d2475: mov    DWORD PTR [rax+0x14],ebp
    0x27d2478: mov    rdi,r14
    0x27d247b: call   1f003c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::max_allocated() const@plt>
    0x27d2480: mov    ebp,eax
    0x27d2482: mov    rdi,rbx
    0x27d2485: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d248a: mov    DWORD PTR [rax+0xc],ebp
    0x27d248d: lea    rbp,[rsp+0x8]
    0x27d2492: mov    rdi,rbp
    0x27d2495: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27d249a: mov    rdi,rbx
    0x27d249d: mov    rsi,rbp
    0x27d24a0: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27d24a5: mov    rdi,rbx
    0x27d24a8: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d24ad: mov    DWORD PTR [rax],0xf11ec265
    0x27d24b3: lea    r14,[rip+0x1430dc6]        # 3c03280 <GameCore::Cache::Player::EventStream::ms_aPlayerInitializationEventInstances>
    0x27d24ba: mov    rdi,r14
    0x27d24bd: call   1e78a80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::size() const@plt>
    0x27d24c2: mov    ebp,eax
    0x27d24c4: mov    rdi,rbx
    0x27d24c7: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d24cc: mov    DWORD PTR [rax+0x4],ebp
    0x27d24cf: mov    rdi,r14
    0x27d24d2: call   1f87b30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::capacity() const@plt>
    0x27d24d7: mov    ebp,eax
    0x27d24d9: mov    rdi,rbx
    0x27d24dc: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d24e1: mov    DWORD PTR [rax+0x8],ebp
    0x27d24e4: mov    rdi,r14
    0x27d24e7: call   1efa940 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::entry_size() const@plt>
    0x27d24ec: mov    ebp,eax
    0x27d24ee: mov    rdi,rbx
    0x27d24f1: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d24f6: mov    DWORD PTR [rax+0x14],ebp
    0x27d24f9: mov    rdi,r14
    0x27d24fc: call   1efa420 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::max_allocated() const@plt>
    0x27d2501: mov    ebp,eax
    0x27d2503: mov    rdi,rbx
    0x27d2506: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27d250b: mov    DWORD PTR [rax+0xc],ebp
    0x27d250e: add    rsp,0x20
    0x27d2512: pop    rbx
    0x27d2513: pop    r14
    0x27d2515: pop    rbp
    0x27d2516: ret
    */
    throw "TODO: reconstruct 0x27d2380";
}
// XP2 pending 0x27d1f00
void GameCore::Cache::Player::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27d1f00: push   r15
    0x27d1f02: push   r14
    0x27d1f04: push   r12
    0x27d1f06: push   rbx
    0x27d1f07: sub    rsp,0x368
    0x27d1f0e: mov    rsi,QWORD PTR [rip+0x1335233]        # 3b07148 <GameCore::Cache::Player::EventStream::Manager::OnTurnBegin(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1334968>
    0x27d1f15: lea    r15,[rsp+0x350]
    0x27d1f1d: mov    rdi,r15
    0x27d1f20: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d1f25: mov    r14,QWORD PTR [rip+0x1336d3c]        # 3b08c68 <GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate(GameCore::Events::CacheEventData const&)+0x1336428>
    0x27d1f2c: lea    rbx,[rsp+0x338]
    0x27d1f34: mov    rdi,rbx
    0x27d1f37: mov    rsi,r14
    0x27d1f3a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d1f3f: mov    edi,0x21535587
    0x27d1f44: mov    rsi,r15
    0x27d1f47: mov    rdx,rbx
    0x27d1f4a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d1f4f: mov    rsi,QWORD PTR [rip+0x133fa92]        # 3b119e8 <GameCore::Cache::Player::EventStream::Manager::OnLocalPlayerTurnBegin(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x133f198>
    0x27d1f56: lea    r15,[rsp+0x320]
    0x27d1f5e: mov    rdi,r15
    0x27d1f61: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d1f66: lea    rbx,[rsp+0x308]
    0x27d1f6e: mov    rdi,rbx
    0x27d1f71: mov    rsi,r14
    0x27d1f74: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d1f79: mov    edi,0x11c07b90
    0x27d1f7e: mov    rsi,r15
    0x27d1f81: mov    rdx,rbx
    0x27d1f84: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d1f89: mov    rsi,QWORD PTR [rip+0x1345f98]        # 3b17f28 <GameCore::Cache::Player::EventStream::Manager::OnLocalPlayerTurnEnd(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13456b8>
    0x27d1f90: lea    r15,[rsp+0x2f0]
    0x27d1f98: mov    rdi,r15
    0x27d1f9b: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d1fa0: lea    rbx,[rsp+0x2d8]
    0x27d1fa8: mov    rdi,rbx
    0x27d1fab: mov    rsi,r14
    0x27d1fae: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d1fb3: mov    edi,0x6e63a083
    0x27d1fb8: mov    rsi,r15
    0x27d1fbb: mov    rdx,rbx
    0x27d1fbe: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d1fc3: mov    rsi,QWORD PTR [rip+0x134a546]        # 3b1c510 <GameCore::Cache::Player::EventStream::Manager::OnRemotePlayerTurnBegin(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1349c80>
    0x27d1fca: lea    r15,[rsp+0x2c0]
    0x27d1fd2: mov    rdi,r15
    0x27d1fd5: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d1fda: lea    rbx,[rsp+0x2a8]
    0x27d1fe2: mov    rdi,rbx
    0x27d1fe5: mov    rsi,r14
    0x27d1fe8: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d1fed: mov    edi,0xd7b3572b
    0x27d1ff2: mov    rsi,r15
    0x27d1ff5: mov    rdx,rbx
    0x27d1ff8: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d1ffd: mov    rsi,QWORD PTR [rip+0x1338b24]        # 3b0ab28 <GameCore::Cache::Player::EventStream::Manager::OnRemotePlayerTurnEnd(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1338288>
    0x27d2004: lea    r15,[rsp+0x290]
    0x27d200c: mov    rdi,r15
    0x27d200f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d2014: lea    rbx,[rsp+0x278]
    0x27d201c: mov    rdi,rbx
    0x27d201f: mov    rsi,r14
    0x27d2022: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d2027: mov    edi,0xf16721cf
    0x27d202c: mov    rsi,r15
    0x27d202f: mov    rdx,rbx
    0x27d2032: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d2037: mov    rsi,QWORD PTR [rip+0x134fdc2]        # 3b21e00 <GameCore::Cache::Player::EventStream::Manager::OnLocalEndTurnBlockingChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x134f550>
    0x27d203e: lea    r15,[rsp+0x260]
    0x27d2046: mov    rdi,r15
    0x27d2049: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d204e: lea    rbx,[rsp+0x248]
    0x27d2056: mov    rdi,rbx
    0x27d2059: mov    rsi,r14
    0x27d205c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d2061: mov    edi,0x55f15a7b
    0x27d2066: mov    rsi,r15
    0x27d2069: mov    rdx,rbx
    0x27d206c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d2071: mov    rsi,QWORD PTR [rip+0x13366c8]        # 3b08740 <GameCore::Cache::Player::EventStream::Manager::OnLocalPlayerChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1335e70>
    0x27d2078: lea    r15,[rsp+0x230]
    0x27d2080: mov    rdi,r15
    0x27d2083: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d2088: lea    rbx,[rsp+0x218]
    0x27d2090: mov    rdi,rbx
    0x27d2093: mov    rsi,r14
    0x27d2096: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d209b: mov    edi,0xc0372152
    0x27d20a0: mov    rsi,r15
    0x27d20a3: mov    rdx,rbx
    0x27d20a6: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d20ab: mov    r15,QWORD PTR [rip+0x13347c6]        # 3b06878 <GameCore::Cache::Player::EventStream::Manager::OnPlayerConnectionChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1333f98>
    0x27d20b2: lea    r12,[rsp+0x200]
    0x27d20ba: mov    rdi,r12
    0x27d20bd: mov    rsi,r15
    0x27d20c0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d20c5: lea    rbx,[rsp+0x1e8]
    0x27d20cd: mov    rdi,rbx
    0x27d20d0: mov    rsi,r14
    0x27d20d3: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d20d8: mov    edi,0x7ecbee7d
    0x27d20dd: mov    rsi,r12
    0x27d20e0: mov    rdx,rbx
    0x27d20e3: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d20e8: lea    r12,[rsp+0x1d0]
    0x27d20f0: mov    rdi,r12
    0x27d20f3: mov    rsi,r15
    0x27d20f6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d20fb: lea    rbx,[rsp+0x1b8]
    0x27d2103: mov    rdi,rbx
    0x27d2106: mov    rsi,r14
    0x27d2109: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d210e: mov    edi,0x77d72c0d
    0x27d2113: mov    rsi,r12
    0x27d2116: mov    rdx,rbx
    0x27d2119: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d211e: mov    rsi,QWORD PTR [rip+0x133adbb]        # 3b0cee0 <GameCore::Cache::Player::EventStream::Manager::OnPlayerInitialized(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x133a5f0>
    0x27d2125: lea    r15,[rsp+0x1a0]
    0x27d212d: mov    rdi,r15
    0x27d2130: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d2135: lea    rbx,[rsp+0x188]
    0x27d213d: mov    rdi,rbx
    0x27d2140: mov    rsi,r14
    0x27d2143: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d2148: mov    edi,0x237ddda8
    0x27d214d: mov    rsi,r15
    0x27d2150: mov    rdx,rbx
    0x27d2153: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d2158: mov    rsi,QWORD PTR [rip+0x133e161]        # 3b102c0 <GameCore::Cache::Player::EventStream::Manager::OnPlayerUninitialized(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x133d990>
    0x27d215f: lea    r15,[rsp+0x170]
    0x27d2167: mov    rdi,r15
    0x27d216a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d216f: lea    rbx,[rsp+0x158]
    0x27d2177: mov    rdi,rbx
    0x27d217a: mov    rsi,r14
    0x27d217d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d2182: mov    edi,0x45cc4a59
    0x27d2187: mov    rsi,r15
    0x27d218a: mov    rdx,rbx
    0x27d218d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d2192: mov    rsi,QWORD PTR [rip+0x134e8ef]        # 3b20a88 <GameCore::Cache::Player::EventStream::Manager::OnPlayerDefeated(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x134e148>
    0x27d2199: lea    r15,[rsp+0x140]
    0x27d21a1: mov    rdi,r15
    0x27d21a4: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d21a9: lea    rbx,[rsp+0x128]
    0x27d21b1: mov    rdi,rbx
    0x27d21b4: mov    rsi,r14
    0x27d21b7: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d21bc: mov    edi,0x81a4085d
    0x27d21c1: mov    rsi,r15
    0x27d21c4: mov    rdx,rbx
    0x27d21c7: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d21cc: mov    rsi,QWORD PTR [rip+0x134e11d]        # 3b202f0 <GameCore::Cache::Player::EventStream::Manager::OnPlayerAliveChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x134d990>
    0x27d21d3: lea    r15,[rsp+0x110]
    0x27d21db: mov    rdi,r15
    0x27d21de: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d21e3: lea    rbx,[rsp+0xf8]
    0x27d21eb: mov    rdi,rbx
    0x27d21ee: mov    rsi,r14
    0x27d21f1: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d21f6: mov    edi,0xa0a8f479
    0x27d21fb: mov    rsi,r15
    0x27d21fe: mov    rdx,rbx
    0x27d2201: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d2206: mov    rsi,QWORD PTR [rip+0x1335ca3]        # 3b07eb0 <GameCore::Cache::Player::EventStream::Manager::OnPlayerTurnActivated(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1335500>
    0x27d220d: lea    r15,[rsp+0xe0]
    0x27d2215: mov    rdi,r15
    0x27d2218: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d221d: lea    rbx,[rsp+0xc8]
    0x27d2225: mov    rdi,rbx
    0x27d2228: mov    rsi,r14
    0x27d222b: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d2230: mov    edi,0x8953f126
    0x27d2235: mov    rsi,r15
    0x27d2238: mov    rdx,rbx
    0x27d223b: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d2240: mov    rsi,QWORD PTR [rip+0x13390f1]        # 3b0b338 <GameCore::Cache::Player::EventStream::Manager::OnPlayerEraChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1338978>
    0x27d2247: lea    r15,[rsp+0xb0]
    0x27d224f: mov    rdi,r15
    0x27d2252: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d2257: lea    rbx,[rsp+0x98]
    0x27d225f: mov    rdi,rbx
    0x27d2262: mov    rsi,r14
    0x27d2265: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d226a: mov    edi,0x8152ea
    0x27d226f: mov    rsi,r15
    0x27d2272: mov    rdx,rbx
    0x27d2275: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d227a: mov    rsi,QWORD PTR [rip+0x1345ae7]        # 3b17d68 <GameCore::Cache::Player::EventStream::Manager::OnPlayerPropertyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1345398>
    0x27d2281: lea    r15,[rsp+0x80]
    0x27d2289: mov    rdi,r15
    0x27d228c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d2291: lea    rbx,[rsp+0x68]
    0x27d2296: mov    rdi,rbx
    0x27d2299: mov    rsi,r14
    0x27d229c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d22a1: mov    edi,0x153e72c2
    0x27d22a6: mov    rsi,r15
    0x27d22a9: mov    rdx,rbx
    0x27d22ac: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d22b1: mov    rsi,QWORD PTR [rip+0x1344e98]        # 3b17150 <GameCore::Cache::Player::EventStream::Manager::OnPlayerAgendaAdded(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1344750>
    0x27d22b8: lea    r15,[rsp+0x50]
    0x27d22bd: mov    rdi,r15
    0x27d22c0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d22c5: lea    rbx,[rsp+0x38]
    0x27d22ca: mov    rdi,rbx
    0x27d22cd: mov    rsi,r14
    0x27d22d0: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d22d5: mov    edi,0x7124e66b
    0x27d22da: mov    rsi,r15
    0x27d22dd: mov    rdx,rbx
    0x27d22e0: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d22e5: mov    rsi,QWORD PTR [rip+0x1336064]        # 3b08350 <GameCore::Cache::Player::EventStream::Manager::OnTeamVictorious(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1335940>
    0x27d22ec: lea    r15,[rsp+0x20]
    0x27d22f1: mov    rdi,r15
    0x27d22f4: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27d22f9: lea    rbx,[rsp+0x8]
    0x27d22fe: mov    rdi,rbx
    0x27d2301: mov    rsi,r14
    0x27d2304: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27d2309: mov    edi,0x1c79a5d4
    0x27d230e: mov    rsi,r15
    0x27d2311: mov    rdx,rbx
    0x27d2314: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27d2319: add    rsp,0x368
    0x27d2320: pop    rbx
    0x27d2321: pop    r12
    0x27d2323: pop    r14
    0x27d2325: pop    r15
    0x27d2327: ret
    */
    throw "TODO: reconstruct 0x27d1f00";
}
// XP2 pending 0x27d2360
void GameCore::Cache::Player::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27d2360: ret
    */
    throw "TODO: reconstruct 0x27d2360";
}
// XP2 pending 0x27d27e0
void GameCore::Cache::Player::EventStream::Manager::OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d27e0: push   rbp
    0x27d27e1: push   r14
    0x27d27e3: push   rbx
    0x27d27e4: mov    r14d,edi
    0x27d27e7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27d27ec: mov    rdi,rax
    0x27d27ef: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x27d27f4: mov    rbp,rax
    0x27d27f7: mov    rdi,rbp
    0x27d27fa: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27d27ff: mov    rbx,rax
    0x27d2802: mov    rdi,rbp
    0x27d2805: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27d280a: mov    rbp,rax
    0x27d280d: cmp    rbx,rbp
    0x27d2810: je     27d2833
    0x27d2812: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27d2820: mov    esi,DWORD PTR [rbx]
    0x27d2822: mov    edi,r14d
    0x27d2825: call   1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27d282a: add    rbx,0x4
    0x27d282e: cmp    rbp,rbx
    0x27d2831: jne    27d2820
    0x27d2833: pop    rbx
    0x27d2834: pop    r14
    0x27d2836: pop    rbp
    0x27d2837: ret
    */
    throw "TODO: reconstruct 0x27d27e0";
}
// XP2 pending 0x27d2850
void GameCore::Cache::Player::EventStream::Manager::OnLocalPlayerTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d2850: push   rbx
    0x27d2851: mov    ebx,edi
    0x27d2853: call   1e2cd20 <GameCore::Context::Globals::GetLocalPlayer()@plt>
    0x27d2858: mov    edi,ebx
    0x27d285a: mov    esi,eax
    0x27d285c: pop    rbx
    0x27d285d: jmp    1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d2850";
}
// XP2 pending 0x27d2870
void GameCore::Cache::Player::EventStream::Manager::OnLocalPlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d2870: push   rbx
    0x27d2871: mov    ebx,edi
    0x27d2873: call   1e2cd20 <GameCore::Context::Globals::GetLocalPlayer()@plt>
    0x27d2878: mov    edi,ebx
    0x27d287a: mov    esi,eax
    0x27d287c: pop    rbx
    0x27d287d: jmp    1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d2870";
}
// XP2 pending 0x27d2890
void GameCore::Cache::Player::EventStream::Manager::OnRemotePlayerTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d2890: mov    esi,DWORD PTR [rsi+0x50]
    0x27d2893: jmp    1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d2890";
}
// XP2 pending 0x27d28a0
void GameCore::Cache::Player::EventStream::Manager::OnRemotePlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d28a0: mov    esi,DWORD PTR [rsi+0x50]
    0x27d28a3: jmp    1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d28a0";
}
// XP2 pending 0x27d28b0
void GameCore::Cache::Player::EventStream::Manager::OnLocalEndTurnBlockingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d28b0: push   rbx
    0x27d28b1: mov    ebx,edi
    0x27d28b3: call   1e2cd20 <GameCore::Context::Globals::GetLocalPlayer()@plt>
    0x27d28b8: mov    edi,ebx
    0x27d28ba: mov    esi,eax
    0x27d28bc: pop    rbx
    0x27d28bd: jmp    1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d28b0";
}
// XP2 pending 0x27d28d0
void GameCore::Cache::Player::EventStream::Manager::OnLocalPlayerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d28d0: jmp    1f2b7c0 <GameCore::Cache::Player::EventStream::Manager::PublishManagerCacheUpdate(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27d28d0";
}
// XP2 pending 0x27d28e0
void GameCore::Cache::Player::EventStream::Manager::OnPlayerConnectionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d28e0: mov    esi,DWORD PTR [rsi+0x50]
    0x27d28e3: jmp    1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d28e0";
}
// XP2 pending 0x27d28f0
void GameCore::Cache::Player::EventStream::Manager::OnPlayerInitialized(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d28f0: push   rbp
    0x27d28f1: push   rbx
    0x27d28f2: push   rax
    0x27d28f3: mov    rbx,rsi
    0x27d28f6: mov    ebp,edi
    0x27d28f8: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27d28fd: mov    rdi,rax
    0x27d2900: call   1efcbc0 <GameCore::Cache::Player::Manager::IsInitialized() const@plt>
    0x27d2905: test   al,al
    0x27d2907: je     27d291e
    0x27d2909: mov    esi,DWORD PTR [rbx+0x50]
    0x27d290c: mov    edx,0x1
    0x27d2911: mov    edi,ebp
    0x27d2913: add    rsp,0x8
    0x27d2917: pop    rbx
    0x27d2918: pop    rbp
    0x27d2919: jmp    1e3bd30 <GameCore::Cache::Player::EventStream::Manager::PublishInitializationCacheUpdate(unsigned int, GameCore::PlayerTypes, bool)@plt>
    0x27d291e: add    rsp,0x8
    0x27d2922: pop    rbx
    0x27d2923: pop    rbp
    0x27d2924: ret
    */
    throw "TODO: reconstruct 0x27d28f0";
}
// XP2 pending 0x27d2930
void GameCore::Cache::Player::EventStream::Manager::OnPlayerUninitialized(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d2930: mov    esi,DWORD PTR [rsi+0x50]
    0x27d2933: xor    edx,edx
    0x27d2935: jmp    1e3bd30 <GameCore::Cache::Player::EventStream::Manager::PublishInitializationCacheUpdate(unsigned int, GameCore::PlayerTypes, bool)@plt>
    */
    throw "TODO: reconstruct 0x27d2930";
}
// XP2 pending 0x27d2940
void GameCore::Cache::Player::EventStream::Manager::OnPlayerDefeated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d2940: push   rbx
    0x27d2941: mov    ebx,edi
    0x27d2943: mov    esi,DWORD PTR [rsi+0x50]
    0x27d2946: call   1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27d294b: mov    edi,ebx
    0x27d294d: pop    rbx
    0x27d294e: jmp    1f2b7c0 <GameCore::Cache::Player::EventStream::Manager::PublishManagerCacheUpdate(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27d2940";
}
// XP2 pending 0x27d2960
void GameCore::Cache::Player::EventStream::Manager::OnPlayerAliveChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d2960: push   rbp
    0x27d2961: push   rbx
    0x27d2962: push   rax
    0x27d2963: mov    ebx,edi
    0x27d2965: test   rdx,rdx
    0x27d2968: je     27d29a9
    0x27d296a: mov    rax,QWORD PTR [rdx]
    0x27d296d: mov    esi,0xf06a2af2
    0x27d2972: mov    rdi,rdx
    0x27d2975: call   QWORD PTR [rax+0x70]
    0x27d2978: mov    rdi,rax
    0x27d297b: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x27d2980: mov    ebp,eax
    0x27d2982: mov    edi,ebx
    0x27d2984: mov    esi,ebp
    0x27d2986: call   1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27d298b: mov    edi,0x3b09d4be
    0x27d2990: mov    esi,ebp
    0x27d2992: call   1f4f410 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27d2997: mov    edi,0x8953f126
    0x27d299c: mov    esi,ebp
    0x27d299e: add    rsp,0x8
    0x27d29a2: pop    rbx
    0x27d29a3: pop    rbp
    0x27d29a4: jmp    1f0de10 <GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27d29a9: add    rsp,0x8
    0x27d29ad: pop    rbx
    0x27d29ae: pop    rbp
    0x27d29af: ret
    */
    throw "TODO: reconstruct 0x27d2960";
}
// XP2 pending 0x27d29b0
void GameCore::Cache::Player::EventStream::Manager::OnPlayerTurnActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d29b0: mov    esi,DWORD PTR [rsi+0x50]
    0x27d29b3: jmp    1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d29b0";
}
// XP2 pending 0x27d29c0
void GameCore::Cache::Player::EventStream::Manager::OnPlayerEraChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d29c0: mov    esi,DWORD PTR [rsi+0x50]
    0x27d29c3: jmp    1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d29c0";
}
// XP2 pending 0x27d29d0
void GameCore::Cache::Player::EventStream::Manager::OnPlayerPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d29d0: push   rbx
    0x27d29d1: mov    ebx,edi
    0x27d29d3: test   rdx,rdx
    0x27d29d6: je     27d29f8
    0x27d29d8: mov    rax,QWORD PTR [rdx]
    0x27d29db: mov    esi,0xf06a2af2
    0x27d29e0: mov    rdi,rdx
    0x27d29e3: call   QWORD PTR [rax+0x70]
    0x27d29e6: mov    rdi,rax
    0x27d29e9: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x27d29ee: mov    edi,ebx
    0x27d29f0: mov    esi,eax
    0x27d29f2: pop    rbx
    0x27d29f3: jmp    1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27d29f8: pop    rbx
    0x27d29f9: ret
    */
    throw "TODO: reconstruct 0x27d29d0";
}
// XP2 pending 0x27d2a00
void GameCore::Cache::Player::EventStream::Manager::OnPlayerAgendaAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d2a00: mov    esi,DWORD PTR [rsi+0x50]
    0x27d2a03: jmp    1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27d2a00";
}
// XP2 pending 0x27d2a10
void GameCore::Cache::Player::EventStream::Manager::OnTeamVictorious(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27d2a10: push   rbp
    0x27d2a11: push   r15
    0x27d2a13: push   r14
    0x27d2a15: push   rbx
    0x27d2a16: push   rax
    0x27d2a17: mov    r14d,edi
    0x27d2a1a: mov    r15d,DWORD PTR [rsi+0x50]
    0x27d2a1e: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x27d2a23: mov    rdi,rax
    0x27d2a26: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x27d2a2b: mov    rbp,rax
    0x27d2a2e: mov    rdi,rbp
    0x27d2a31: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27d2a36: mov    rbx,rax
    0x27d2a39: mov    rdi,rbp
    0x27d2a3c: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27d2a41: mov    rbp,rax
    0x27d2a44: cmp    rbx,rbp
    0x27d2a47: je     27d2a78
    0x27d2a49: nop    DWORD PTR [rax+0x0]
    0x27d2a50: mov    rdi,QWORD PTR [rbx]
    0x27d2a53: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x27d2a58: cmp    eax,r15d
    0x27d2a5b: jne    27d2a6f
    0x27d2a5d: mov    rdi,QWORD PTR [rbx]
    0x27d2a60: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27d2a65: mov    edi,r14d
    0x27d2a68: mov    esi,eax
    0x27d2a6a: call   1e56a30 <GameCore::Cache::Player::EventStream::Manager::PublishCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27d2a6f: add    rbx,0x8
    0x27d2a73: cmp    rbp,rbx
    0x27d2a76: jne    27d2a50
    0x27d2a78: add    rsp,0x8
    0x27d2a7c: pop    rbx
    0x27d2a7d: pop    r14
    0x27d2a7f: pop    r15
    0x27d2a81: pop    rbp
    0x27d2a82: ret
    */
    throw "TODO: reconstruct 0x27d2a10";
}
// XP2 pending 0x27d2840
void GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27d2840: mov    eax,DWORD PTR [rdi+0x8]
    0x27d2843: mov    esi,DWORD PTR [rdi+0xc]
    0x27d2846: mov    edi,eax
    0x27d2848: jmp    1ec4210 <GameCore::Cache::Player::EventStream::Manager::Process(GameCore::Cache::Player::EventStream::Type, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27d2840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::EventStream::PlayerEntry
// XP2 pending 0x27d2e40
GameCore::Cache::Player::EventStream::PlayerEntry::PlayerEntry() {
    /* XP2 assembly
    0x27d2e40: push   r14
    0x27d2e42: push   rbx
    0x27d2e43: push   rax
    0x27d2e44: mov    rbx,rdi
    0x27d2e47: lea    r14,[rbx+0x8]
    0x27d2e4b: mov    rdi,r14
    0x27d2e4e: call   1e6c480 <GameCore::Player::Reflection::Variants1::Variants1()@plt>
    0x27d2e53: add    rbx,0x50
    0x27d2e57: mov    rdi,rbx
    0x27d2e5a: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27d2e5f: add    rsp,0x8
    0x27d2e63: pop    rbx
    0x27d2e64: pop    r14
    0x27d2e66: ret
    0x27d2e67: mov    rbx,rax
    0x27d2e6a: mov    rdi,r14
    0x27d2e6d: call   1e582d0 <GameCore::Player::Reflection::Variants1::~Variants1()@plt>
    0x27d2e72: mov    rdi,rbx
    0x27d2e75: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27d2e40";
}
// XP2 pending 0x27d2ef0
GameCore::Cache::Player::EventStream::PlayerEntry::~PlayerEntry() {
    /* XP2 assembly
    0x27d2ef0: push   rbx
    0x27d2ef1: mov    rbx,rdi
    0x27d2ef4: lea    rdi,[rbx+0x50]
    0x27d2ef8: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27d2efd: add    rbx,0x8
    0x27d2f01: mov    rdi,rbx
    0x27d2f04: pop    rbx
    0x27d2f05: jmp    1e582d0 <GameCore::Player::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27d2ef0";
}
// XP2 pending 0x27d3c30
GameCore::Cache::Player::EventStream::PlayerEntry::PlayerEntry(GameCore::Cache::Player::EventStream::PlayerEntry &&) {
    /* XP2 assembly
    0x27d3c30: push   r15
    0x27d3c32: push   r14
    0x27d3c34: push   rbx
    0x27d3c35: mov    r15,rsi
    0x27d3c38: mov    rbx,rdi
    0x27d3c3b: mov    eax,DWORD PTR [r15]
    0x27d3c3e: mov    DWORD PTR [rbx],eax
    0x27d3c40: lea    r14,[rbx+0x8]
    0x27d3c44: lea    rsi,[r15+0x8]
    0x27d3c48: mov    rdi,r14
    0x27d3c4b: call   1e3f730 <GameCore::Player::Reflection::Variants1::Variants1(GameCore::Player::Reflection::Variants1&&)@plt>
    0x27d3c50: add    rbx,0x50
    0x27d3c54: add    r15,0x50
    0x27d3c58: mov    rdi,rbx
    0x27d3c5b: mov    rsi,r15
    0x27d3c5e: call   1e5fb10 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantMap&&)@plt>
    0x27d3c63: pop    rbx
    0x27d3c64: pop    r14
    0x27d3c66: pop    r15
    0x27d3c68: ret
    0x27d3c69: mov    rbx,rax
    0x27d3c6c: mov    rdi,r14
    0x27d3c6f: call   1e582d0 <GameCore::Player::Reflection::Variants1::~Variants1()@plt>
    0x27d3c74: mov    rdi,rbx
    0x27d3c77: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27d3c30";
}
// XP2 pending 0x27d4770
GameCore::Cache::Player::EventStream::PlayerEntry::PlayerEntry(const GameCore::Cache::Player::EventStream::PlayerEntry &) {
    /* XP2 assembly
    0x27d4770: push   r15
    0x27d4772: push   r14
    0x27d4774: push   rbx
    0x27d4775: mov    r15,rsi
    0x27d4778: mov    rbx,rdi
    0x27d477b: mov    eax,DWORD PTR [r15]
    0x27d477e: mov    DWORD PTR [rbx],eax
    0x27d4780: lea    r14,[rbx+0x8]
    0x27d4784: lea    rsi,[r15+0x8]
    0x27d4788: mov    rdi,r14
    0x27d478b: call   1ea1960 <GameCore::Player::Reflection::Variants1::Variants1(GameCore::Player::Reflection::Variants1 const&)@plt>
    0x27d4790: add    rbx,0x50
    0x27d4794: add    r15,0x50
    0x27d4798: mov    rdi,rbx
    0x27d479b: mov    rsi,r15
    0x27d479e: call   1f01330 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantMap const&)@plt>
    0x27d47a3: pop    rbx
    0x27d47a4: pop    r14
    0x27d47a6: pop    r15
    0x27d47a8: ret
    0x27d47a9: mov    rbx,rax
    0x27d47ac: mov    rdi,r14
    0x27d47af: call   1e582d0 <GameCore::Player::Reflection::Variants1::~Variants1()@plt>
    0x27d47b4: mov    rdi,rbx
    0x27d47b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27d4770";
}
#endif // XP2 scaffold
