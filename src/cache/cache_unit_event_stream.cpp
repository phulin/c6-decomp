
#if 0 // XP2 scaffold
// GameCore::Cache::Unit::EventStream::Entry
// XP2 pending 0x27ffae0
GameCore::Cache::Unit::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27ffae0: push   r14
    0x27ffae2: push   rbx
    0x27ffae3: push   rax
    0x27ffae4: mov    rbx,rdi
    0x27ffae7: lea    r14,[rbx+0x10]
    0x27ffaeb: mov    rdi,r14
    0x27ffaee: call   1e1ed60 <GameCore::Unit::Reflection::Variants1::Variants1()@plt>
    0x27ffaf3: add    rbx,0xc8
    0x27ffafa: mov    rdi,rbx
    0x27ffafd: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27ffb02: add    rsp,0x8
    0x27ffb06: pop    rbx
    0x27ffb07: pop    r14
    0x27ffb09: ret
    0x27ffb0a: mov    rbx,rax
    0x27ffb0d: mov    rdi,r14
    0x27ffb10: call   1f9a620 <GameCore::Unit::Reflection::Variants1::~Variants1()@plt>
    0x27ffb15: mov    rdi,rbx
    0x27ffb18: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ffae0";
}
// XP2 pending 0x27ffb90
GameCore::Cache::Unit::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27ffb90: push   rbx
    0x27ffb91: mov    rbx,rdi
    0x27ffb94: lea    rdi,[rbx+0xc8]
    0x27ffb9b: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27ffba0: add    rbx,0x10
    0x27ffba4: mov    rdi,rbx
    0x27ffba7: pop    rbx
    0x27ffba8: jmp    1f9a620 <GameCore::Unit::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27ffb90";
}
// XP2 pending 0x2800130
GameCore::Cache::Unit::EventStream::Entry::Entry(GameCore::Cache::Unit::EventStream::Entry &&) {
    /* XP2 assembly
    0x2800130: push   r15
    0x2800132: push   r14
    0x2800134: push   rbx
    0x2800135: mov    r14,rsi
    0x2800138: mov    rbx,rdi
    0x280013b: movups xmm0,XMMWORD PTR [r14]
    0x280013f: movups XMMWORD PTR [rbx],xmm0
    0x2800142: lea    r15,[rbx+0x10]
    0x2800146: lea    rsi,[r14+0x10]
    0x280014a: mov    rdi,r15
    0x280014d: call   1e44d70 <GameCore::Unit::Reflection::Variants1::Variants1(GameCore::Unit::Reflection::Variants1&&)@plt>
    0x2800152: lea    rdi,[rbx+0xc8]
    0x2800159: lea    rsi,[r14+0xc8]
    0x2800160: call   1e5fb10 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantMap&&)@plt>
    0x2800165: mov    eax,DWORD PTR [r14+0x120]
    0x280016c: mov    DWORD PTR [rbx+0x120],eax
    0x2800172: pop    rbx
    0x2800173: pop    r14
    0x2800175: pop    r15
    0x2800177: ret
    0x2800178: mov    rbx,rax
    0x280017b: mov    rdi,r15
    0x280017e: call   1f9a620 <GameCore::Unit::Reflection::Variants1::~Variants1()@plt>
    0x2800183: mov    rdi,rbx
    0x2800186: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2800130";
}
// XP2 pending 0x2800830
GameCore::Cache::Unit::EventStream::Entry::Entry(const GameCore::Cache::Unit::EventStream::Entry &) {
    /* XP2 assembly
    0x2800830: push   r15
    0x2800832: push   r14
    0x2800834: push   rbx
    0x2800835: mov    r14,rsi
    0x2800838: mov    rbx,rdi
    0x280083b: movups xmm0,XMMWORD PTR [r14]
    0x280083f: movups XMMWORD PTR [rbx],xmm0
    0x2800842: lea    r15,[rbx+0x10]
    0x2800846: lea    rsi,[r14+0x10]
    0x280084a: mov    rdi,r15
    0x280084d: call   1f78830 <GameCore::Unit::Reflection::Variants1::Variants1(GameCore::Unit::Reflection::Variants1 const&)@plt>
    0x2800852: lea    rdi,[rbx+0xc8]
    0x2800859: lea    rsi,[r14+0xc8]
    0x2800860: call   1f01330 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantMap const&)@plt>
    0x2800865: mov    eax,DWORD PTR [r14+0x120]
    0x280086c: mov    DWORD PTR [rbx+0x120],eax
    0x2800872: pop    rbx
    0x2800873: pop    r14
    0x2800875: pop    r15
    0x2800877: ret
    0x2800878: mov    rbx,rax
    0x280087b: mov    rdi,r15
    0x280087e: call   1f9a620 <GameCore::Unit::Reflection::Variants1::~Variants1()@plt>
    0x2800883: mov    rdi,rbx
    0x2800886: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2800830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::EventStream::Manager
// XP2 pending 0x27ffa70
GameCore::Cache::Unit::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27ffa70: push   rbx
    0x27ffa71: mov    rbx,rdi
    0x27ffa74: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27ffa79: mov    rax,QWORD PTR [rip+0x130c2a0]        # 3b0bd20 <vtable for GameCore::Cache::Unit::EventStream::Manager+0x536a0>
    0x27ffa80: add    rax,0x10
    0x27ffa84: mov    QWORD PTR [rbx],rax
    0x27ffa87: pop    rbx
    0x27ffa88: ret
    */
    throw "TODO: reconstruct 0x27ffa70";
}
// XP2 pending 0x27ff2d0
uint GameCore::Cache::Unit::EventStream::Manager::Add(GameCore::Cache::Unit::EventStream::Command eCommand, const GameCore::Unit::Instance * pkUnit, uint uiMapLayer, bool bChildObjects) {
    /* XP2 assembly
    0x27ff2d0: push   rbp
    0x27ff2d1: push   r14
    0x27ff2d3: push   rbx
    0x27ff2d4: sub    rsp,0x260
    0x27ff2db: mov    r14d,edx
    0x27ff2de: mov    rbx,rsi
    0x27ff2e1: mov    ebp,edi
    0x27ff2e3: test   rbx,rbx
    0x27ff2e6: je     27ff374
    0x27ff2ec: mov    rdi,rsp
    0x27ff2ef: call   1ede620 <GameCore::Cache::Unit::EventStream::Entry::Entry()@plt>
    0x27ff2f4: lea    rsi,[rsp+0x4]
    0x27ff2f9: mov    rdi,rbx
    0x27ff2fc: call   1eab2d0 <GameCore::Cache::Unit::Instance::Fill(GameCore::Unit::Instance const*, GameCore::Unit::Reflection::Constants1*)@plt>
    0x27ff301: lea    rsi,[rsp+0x10]
    0x27ff306: xor    edx,edx
    0x27ff308: mov    rdi,rbx
    0x27ff30b: call   1f25530 <GameCore::Cache::Unit::Instance::Fill(GameCore::Unit::Instance const*, GameCore::Unit::Reflection::Variants1*, bool)@plt>
    0x27ff310: mov    rdi,rbx
    0x27ff313: call   1f16310 <GameCore::Unit::IInstance::GetDynamicProperties() const@plt>
    0x27ff318: lea    rdi,[rsp+0xc8]
    0x27ff320: xor    edx,edx
    0x27ff322: xor    ecx,ecx
    0x27ff324: mov    rsi,rax
    0x27ff327: call   1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x27ff32c: mov    DWORD PTR [rsp+0x120],r14d
    0x27ff334: mov    DWORD PTR [rsp],ebp
    0x27ff337: lea    rdi,[rsp+0x128]
    0x27ff33f: mov    rsi,rsp
    0x27ff342: call   1eedcc0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Unit::EventStream::Entry const&)@plt>
    0x27ff347: lea    rdi,[rip+0x140450a]        # 3c03858 <GameCore::Cache::Unit::EventStream::ms_aEventInstances>
    0x27ff34e: lea    rsi,[rsp+0x128]
    0x27ff356: call   1e2afc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>&&)@plt>
    0x27ff35b: mov    ebx,eax
    0x27ff35d: lea    rdi,[rsp+0x128]
    0x27ff365: call   1e1a490 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27ff36a: mov    rdi,rsp
    0x27ff36d: call   1e30f80 <GameCore::Cache::Unit::EventStream::Entry::~Entry()@plt>
    0x27ff372: jmp    27ff379
    0x27ff374: mov    ebx,0xffffffff
    0x27ff379: mov    eax,ebx
    0x27ff37b: add    rsp,0x260
    0x27ff382: pop    rbx
    0x27ff383: pop    r14
    0x27ff385: pop    rbp
    0x27ff386: ret
    0x27ff387: mov    rbx,rax
    0x27ff38a: lea    rdi,[rsp+0x128]
    0x27ff392: call   1e1a490 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27ff397: jmp    27ff39e
    0x27ff399: jmp    27ff39b
    0x27ff39b: mov    rbx,rax
    0x27ff39e: mov    rdi,rsp
    0x27ff3a1: call   1e30f80 <GameCore::Cache::Unit::EventStream::Entry::~Entry()@plt>
    0x27ff3a6: mov    rdi,rbx
    0x27ff3a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ff2d0";
}
// XP2 pending 0x27ff3b0
void GameCore::Cache::Unit::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27ff3b0: push   r14
    0x27ff3b2: push   rbx
    0x27ff3b3: push   rax
    0x27ff3b4: mov    ebx,edi
    0x27ff3b6: lea    rdi,[rip+0x140449b]        # 3c03858 <GameCore::Cache::Unit::EventStream::ms_aEventInstances>
    0x27ff3bd: mov    esi,ebx
    0x27ff3bf: call   1f42510 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::is_element_valid(unsigned int) const@plt>
    0x27ff3c4: test   al,al
    0x27ff3c6: je     27ff408
    0x27ff3c8: lea    rdi,[rip+0x1404489]        # 3c03858 <GameCore::Cache::Unit::EventStream::ms_aEventInstances>
    0x27ff3cf: mov    esi,ebx
    0x27ff3d1: call   1f38030 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::operator[](unsigned int)@plt>
    0x27ff3d6: mov    r14,rax
    0x27ff3d9: mov    edi,DWORD PTR [r14+0x1c]
    0x27ff3dd: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27ff3e2: mov    rdi,rax
    0x27ff3e5: call   1ead6d0 <GameCore::Cache::Player::Instance::EditUnits()@plt>
    0x27ff3ea: mov    edx,0x1
    0x27ff3ef: mov    rdi,rax
    0x27ff3f2: mov    rsi,r14
    0x27ff3f5: call   1f92900 <GameCore::Cache::Player::Units::Update(GameCore::Cache::Unit::EventStream::Entry const&, bool)@plt>
    0x27ff3fa: mov    edi,ebx
    0x27ff3fc: add    rsp,0x8
    0x27ff400: pop    rbx
    0x27ff401: pop    r14
    0x27ff403: jmp    1f9dd80 <GameCore::Cache::Unit::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27ff408: add    rsp,0x8
    0x27ff40c: pop    rbx
    0x27ff40d: pop    r14
    0x27ff40f: ret
    */
    throw "TODO: reconstruct 0x27ff3b0";
}
// XP2 pending 0x27ff410
void GameCore::Cache::Unit::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27ff410: mov    eax,edi
    0x27ff412: lea    rdi,[rip+0x140443f]        # 3c03858 <GameCore::Cache::Unit::EventStream::ms_aEventInstances>
    0x27ff419: mov    esi,eax
    0x27ff41b: jmp    1e244a0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27ff410";
}
// XP2 pending 0x27ff420
void GameCore::Cache::Unit::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27ff420: lea    rdi,[rip+0x1404431]        # 3c03858 <GameCore::Cache::Unit::EventStream::ms_aEventInstances>
    0x27ff427: jmp    1e214b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27ff420";
}
// XP2 pending 0x27fe7d0
void GameCore::Cache::Unit::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27fe7d0: push   rbx
    0x27fe7d1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27fe7d6: lea    rdx,[rip+0x71742b]        # 2f15c08 <typeinfo name for GameCore::Cache::UnitArchaeology::EventStream::Manager+0x38>
    0x27fe7dd: mov    edi,0x8
    0x27fe7e2: mov    ecx,0x28
    0x27fe7e7: mov    r8d,0x33
    0x27fe7ed: xor    r9d,r9d
    0x27fe7f0: mov    esi,eax
    0x27fe7f2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27fe7f7: mov    rbx,rax
    0x27fe7fa: mov    rdi,rbx
    0x27fe7fd: call   1e63770 <GameCore::Cache::Unit::EventStream::Manager::Manager()@plt>
    0x27fe802: mov    rdi,rbx
    0x27fe805: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27fe80a: lea    rdi,[rip+0x708b76]        # 2f07387 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x387>
    0x27fe811: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27fe816: pop    rbx
    0x27fe817: jmp    1ecde60 <GameCore::Cache::Unit::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27fe7d0";
}
// XP2 pending 0x27ff200
void GameCore::Cache::Unit::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27ff200: lea    rdi,[rip+0x1404651]        # 3c03858 <GameCore::Cache::Unit::EventStream::ms_aEventInstances>
    0x27ff207: jmp    1e21470 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27ff200";
}
// XP2 pending 0x27ff8e0
void GameCore::Cache::Unit::EventStream::Manager::PublishCreate(uint hEvent, const GameCore::Player::ComponentID & kID, uint uiMapLayer) {
    /* XP2 assembly
    0x27ff8e0: push   rbp
    0x27ff8e1: push   r15
    0x27ff8e3: push   r14
    0x27ff8e5: push   r12
    0x27ff8e7: push   rbx
    0x27ff8e8: sub    rsp,0x10
    0x27ff8ec: mov    ebp,edx
    0x27ff8ee: mov    rbx,rsi
    0x27ff8f1: mov    r14d,edi
    0x27ff8f4: mov    rdi,rbx
    0x27ff8f7: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x27ff8fc: xor    edi,edi
    0x27ff8fe: xor    ecx,ecx
    0x27ff900: mov    rsi,rax
    0x27ff903: mov    edx,ebp
    0x27ff905: call   1eed900 <GameCore::Cache::Unit::EventStream::Manager::Add(GameCore::Cache::Unit::EventStream::Command, GameCore::Unit::Instance const*, unsigned int, bool)@plt>
    0x27ff90a: mov    r15d,eax
    0x27ff90d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27ff912: mov    rbp,rax
    0x27ff915: mov    rax,QWORD PTR [rbp+0x0]
    0x27ff919: mov    r12,QWORD PTR [rax+0xb8]
    0x27ff920: lea    rdi,[rsp+0x8]
    0x27ff925: mov    esi,0x15d11e18
    0x27ff92a: mov    edx,r15d
    0x27ff92d: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27ff932: mov    rdx,QWORD PTR [rsp+0x8]
    0x27ff937: mov    rdi,rbp
    0x27ff93a: mov    esi,r14d
    0x27ff93d: call   r12
    0x27ff940: mov    edi,0xa479f83f
    0x27ff945: mov    rsi,rbx
    0x27ff948: call   1e133c0 <GameCore::Cache::UnitExperience::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x27ff94d: mov    edi,0x9c3482f5
    0x27ff952: mov    rsi,rbx
    0x27ff955: call   1fa88c0 <GameCore::Cache::UnitGreatPerson::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x27ff95a: mov    edi,0xf210a56c
    0x27ff95f: mov    rsi,rbx
    0x27ff962: call   1f4f300 <GameCore::Cache::UnitTrade::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x27ff967: mov    edi,0xe9615c9b
    0x27ff96c: mov    rsi,rbx
    0x27ff96f: call   1eeae60 <GameCore::Cache::UnitRockBand::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x27ff974: mov    edi,0xa96df790
    0x27ff979: mov    rsi,rbx
    0x27ff97c: call   1e35f40 <GameCore::Cache::UnitAbility::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x27ff981: add    rsp,0x10
    0x27ff985: pop    rbx
    0x27ff986: pop    r12
    0x27ff988: pop    r14
    0x27ff98a: pop    r15
    0x27ff98c: pop    rbp
    0x27ff98d: ret
    */
    throw "TODO: reconstruct 0x27ff8e0";
}
// XP2 pending 0x27ff860
void GameCore::Cache::Unit::EventStream::Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x27ff860: push   rbp
    0x27ff861: push   r15
    0x27ff863: push   r14
    0x27ff865: push   rbx
    0x27ff866: push   rax
    0x27ff867: mov    rbp,rsi
    0x27ff86a: mov    r14d,edi
    0x27ff86d: mov    rdi,rbp
    0x27ff870: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27ff875: test   al,al
    0x27ff877: je     27ff8c7
    0x27ff879: mov    rdi,rbp
    0x27ff87c: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x27ff881: mov    edi,0x2
    0x27ff886: xor    edx,edx
    0x27ff888: xor    ecx,ecx
    0x27ff88a: mov    rsi,rax
    0x27ff88d: call   1eed900 <GameCore::Cache::Unit::EventStream::Manager::Add(GameCore::Cache::Unit::EventStream::Command, GameCore::Unit::Instance const*, unsigned int, bool)@plt>
    0x27ff892: mov    ebp,eax
    0x27ff894: cmp    ebp,0xffffffff
    0x27ff897: je     27ff8c7
    0x27ff899: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27ff89e: mov    rbx,rax
    0x27ff8a1: mov    rax,QWORD PTR [rbx]
    0x27ff8a4: mov    r15,QWORD PTR [rax+0xb8]
    0x27ff8ab: mov    rdi,rsp
    0x27ff8ae: mov    esi,0x15d11e18
    0x27ff8b3: mov    edx,ebp
    0x27ff8b5: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27ff8ba: mov    rdx,QWORD PTR [rsp]
    0x27ff8be: mov    rdi,rbx
    0x27ff8c1: mov    esi,r14d
    0x27ff8c4: call   r15
    0x27ff8c7: add    rsp,0x8
    0x27ff8cb: pop    rbx
    0x27ff8cc: pop    r14
    0x27ff8ce: pop    r15
    0x27ff8d0: pop    rbp
    0x27ff8d1: ret
    */
    throw "TODO: reconstruct 0x27ff860";
}
// XP2 pending 0x27ff990
void GameCore::Cache::Unit::EventStream::Manager::PublishDestroy(uint hEvent, const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x27ff990: push   rbp
    0x27ff991: push   r15
    0x27ff993: push   r14
    0x27ff995: push   rbx
    0x27ff996: push   rax
    0x27ff997: mov    r14d,edi
    0x27ff99a: mov    rdi,rsi
    0x27ff99d: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x27ff9a2: mov    edi,0x1
    0x27ff9a7: xor    edx,edx
    0x27ff9a9: xor    ecx,ecx
    0x27ff9ab: mov    rsi,rax
    0x27ff9ae: call   1eed900 <GameCore::Cache::Unit::EventStream::Manager::Add(GameCore::Cache::Unit::EventStream::Command, GameCore::Unit::Instance const*, unsigned int, bool)@plt>
    0x27ff9b3: mov    ebp,eax
    0x27ff9b5: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27ff9ba: mov    rbx,rax
    0x27ff9bd: mov    rax,QWORD PTR [rbx]
    0x27ff9c0: mov    r15,QWORD PTR [rax+0xb8]
    0x27ff9c7: mov    rdi,rsp
    0x27ff9ca: mov    esi,0x15d11e18
    0x27ff9cf: mov    edx,ebp
    0x27ff9d1: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27ff9d6: mov    rdx,QWORD PTR [rsp]
    0x27ff9da: mov    rdi,rbx
    0x27ff9dd: mov    esi,r14d
    0x27ff9e0: call   r15
    0x27ff9e3: add    rsp,0x8
    0x27ff9e7: pop    rbx
    0x27ff9e8: pop    r14
    0x27ff9ea: pop    r15
    0x27ff9ec: pop    rbp
    0x27ff9ed: ret
    */
    throw "TODO: reconstruct 0x27ff990";
}
// XP2 pending 0x27ff220
const char * GameCore::Cache::Unit::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27ff220: lea    rax,[rip+0x771b50]        # 2f70d77 <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x47>
    0x27ff227: ret
    */
    throw "TODO: reconstruct 0x27ff220";
}
// XP2 pending 0x27ff230
void GameCore::Cache::Unit::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27ff230: push   rbp
    0x27ff231: push   r14
    0x27ff233: push   rbx
    0x27ff234: sub    rsp,0x20
    0x27ff238: mov    rbx,rsi
    0x27ff23b: lea    r14,[rsp+0x8]
    0x27ff240: mov    rdi,r14
    0x27ff243: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27ff248: mov    rdi,rbx
    0x27ff24b: mov    rsi,r14
    0x27ff24e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27ff253: mov    rdi,rbx
    0x27ff256: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ff25b: mov    DWORD PTR [rax],0x15d11e18
    0x27ff261: lea    r14,[rip+0x14045f0]        # 3c03858 <GameCore::Cache::Unit::EventStream::ms_aEventInstances>
    0x27ff268: mov    rdi,r14
    0x27ff26b: call   1e7fea0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::size() const@plt>
    0x27ff270: mov    ebp,eax
    0x27ff272: mov    rdi,rbx
    0x27ff275: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ff27a: mov    DWORD PTR [rax+0x4],ebp
    0x27ff27d: mov    rdi,r14
    0x27ff280: call   1f7c580 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::capacity() const@plt>
    0x27ff285: mov    ebp,eax
    0x27ff287: mov    rdi,rbx
    0x27ff28a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ff28f: mov    DWORD PTR [rax+0x8],ebp
    0x27ff292: mov    rdi,r14
    0x27ff295: call   1ef0070 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::entry_size() const@plt>
    0x27ff29a: mov    ebp,eax
    0x27ff29c: mov    rdi,rbx
    0x27ff29f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ff2a4: mov    DWORD PTR [rax+0x14],ebp
    0x27ff2a7: mov    rdi,r14
    0x27ff2aa: call   1e96bc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::max_allocated() const@plt>
    0x27ff2af: mov    ebp,eax
    0x27ff2b1: mov    rdi,rbx
    0x27ff2b4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27ff2b9: mov    DWORD PTR [rax+0xc],ebp
    0x27ff2bc: add    rsp,0x20
    0x27ff2c0: pop    rbx
    0x27ff2c1: pop    r14
    0x27ff2c3: pop    rbp
    0x27ff2c4: ret
    */
    throw "TODO: reconstruct 0x27ff230";
}
// XP2 pending 0x27fe820
void GameCore::Cache::Unit::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27fe820: push   r15
    0x27fe822: push   r14
    0x27fe824: push   r13
    0x27fe826: push   r12
    0x27fe828: push   rbx
    0x27fe829: sub    rsp,0x870
    0x27fe830: mov    r14,QWORD PTR [rip+0x131c6e9]        # 3b1af20 <GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x131baf0>
    0x27fe837: lea    r12,[rsp+0x858]
    0x27fe83f: mov    rdi,r12
    0x27fe842: mov    rsi,r14
    0x27fe845: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fe84a: mov    r15,QWORD PTR [rip+0x131dbf7]        # 3b1c448 <GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate(GameCore::Events::CacheEventData const&)+0x131d008>
    0x27fe851: lea    rbx,[rsp+0x840]
    0x27fe859: mov    rdi,rbx
    0x27fe85c: mov    rsi,r15
    0x27fe85f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fe864: mov    edi,0xbe121408
    0x27fe869: mov    rsi,r12
    0x27fe86c: mov    rdx,rbx
    0x27fe86f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fe874: lea    r12,[rsp+0x828]
    0x27fe87c: mov    rdi,r12
    0x27fe87f: mov    rsi,r14
    0x27fe882: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fe887: lea    rbx,[rsp+0x810]
    0x27fe88f: mov    rdi,rbx
    0x27fe892: mov    rsi,r15
    0x27fe895: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fe89a: mov    edi,0xcc6f2070
    0x27fe89f: mov    rsi,r12
    0x27fe8a2: mov    rdx,rbx
    0x27fe8a5: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fe8aa: lea    r12,[rsp+0x7f8]
    0x27fe8b2: mov    rdi,r12
    0x27fe8b5: mov    rsi,r14
    0x27fe8b8: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fe8bd: lea    rbx,[rsp+0x7e0]
    0x27fe8c5: mov    rdi,rbx
    0x27fe8c8: mov    rsi,r15
    0x27fe8cb: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fe8d0: mov    edi,0x9deb82e7
    0x27fe8d5: mov    rsi,r12
    0x27fe8d8: mov    rdx,rbx
    0x27fe8db: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fe8e0: lea    r12,[rsp+0x7c8]
    0x27fe8e8: mov    rdi,r12
    0x27fe8eb: mov    rsi,r14
    0x27fe8ee: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fe8f3: lea    rbx,[rsp+0x7b0]
    0x27fe8fb: mov    rdi,rbx
    0x27fe8fe: mov    rsi,r15
    0x27fe901: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fe906: mov    edi,0x3d4006f2
    0x27fe90b: mov    rsi,r12
    0x27fe90e: mov    rdx,rbx
    0x27fe911: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fe916: lea    r12,[rsp+0x798]
    0x27fe91e: mov    rdi,r12
    0x27fe921: mov    rsi,r14
    0x27fe924: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fe929: lea    rbx,[rsp+0x780]
    0x27fe931: mov    rdi,rbx
    0x27fe934: mov    rsi,r15
    0x27fe937: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fe93c: mov    edi,0x15c35863
    0x27fe941: mov    rsi,r12
    0x27fe944: mov    rdx,rbx
    0x27fe947: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fe94c: lea    r12,[rsp+0x768]
    0x27fe954: mov    rdi,r12
    0x27fe957: mov    rsi,r14
    0x27fe95a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fe95f: lea    rbx,[rsp+0x750]
    0x27fe967: mov    rdi,rbx
    0x27fe96a: mov    rsi,r15
    0x27fe96d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fe972: mov    edi,0x383669f1
    0x27fe977: mov    rsi,r12
    0x27fe97a: mov    rdx,rbx
    0x27fe97d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fe982: lea    r12,[rsp+0x738]
    0x27fe98a: mov    rdi,r12
    0x27fe98d: mov    rsi,r14
    0x27fe990: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fe995: lea    rbx,[rsp+0x720]
    0x27fe99d: mov    rdi,rbx
    0x27fe9a0: mov    rsi,r15
    0x27fe9a3: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fe9a8: mov    edi,0xcb0345f1
    0x27fe9ad: mov    rsi,r12
    0x27fe9b0: mov    rdx,rbx
    0x27fe9b3: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fe9b8: lea    r12,[rsp+0x708]
    0x27fe9c0: mov    rdi,r12
    0x27fe9c3: mov    rsi,r14
    0x27fe9c6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fe9cb: lea    rbx,[rsp+0x6f0]
    0x27fe9d3: mov    rdi,rbx
    0x27fe9d6: mov    rsi,r15
    0x27fe9d9: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fe9de: mov    edi,0xe23b112d
    0x27fe9e3: mov    rsi,r12
    0x27fe9e6: mov    rdx,rbx
    0x27fe9e9: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fe9ee: lea    r12,[rsp+0x6d8]
    0x27fe9f6: mov    rdi,r12
    0x27fe9f9: mov    rsi,r14
    0x27fe9fc: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fea01: lea    rbx,[rsp+0x6c0]
    0x27fea09: mov    rdi,rbx
    0x27fea0c: mov    rsi,r15
    0x27fea0f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fea14: mov    edi,0xfc7db95e
    0x27fea19: mov    rsi,r12
    0x27fea1c: mov    rdx,rbx
    0x27fea1f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fea24: lea    r12,[rsp+0x6a8]
    0x27fea2c: mov    rdi,r12
    0x27fea2f: mov    rsi,r14
    0x27fea32: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fea37: lea    rbx,[rsp+0x690]
    0x27fea3f: mov    rdi,rbx
    0x27fea42: mov    rsi,r15
    0x27fea45: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fea4a: mov    edi,0xd70ba51f
    0x27fea4f: mov    rsi,r12
    0x27fea52: mov    rdx,rbx
    0x27fea55: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fea5a: lea    r12,[rsp+0x678]
    0x27fea62: mov    rdi,r12
    0x27fea65: mov    rsi,r14
    0x27fea68: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fea6d: lea    rbx,[rsp+0x660]
    0x27fea75: mov    rdi,rbx
    0x27fea78: mov    rsi,r15
    0x27fea7b: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fea80: mov    edi,0xf8a5ab14
    0x27fea85: mov    rsi,r12
    0x27fea88: mov    rdx,rbx
    0x27fea8b: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fea90: lea    r12,[rsp+0x648]
    0x27fea98: mov    rdi,r12
    0x27fea9b: mov    rsi,r14
    0x27fea9e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27feaa3: lea    rbx,[rsp+0x630]
    0x27feaab: mov    rdi,rbx
    0x27feaae: mov    rsi,r15
    0x27feab1: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27feab6: mov    edi,0x9d4424f5
    0x27feabb: mov    rsi,r12
    0x27feabe: mov    rdx,rbx
    0x27feac1: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27feac6: lea    r12,[rsp+0x618]
    0x27feace: mov    rdi,r12
    0x27fead1: mov    rsi,r14
    0x27fead4: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fead9: lea    rbx,[rsp+0x600]
    0x27feae1: mov    rdi,rbx
    0x27feae4: mov    rsi,r15
    0x27feae7: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27feaec: mov    edi,0xc50d66d6
    0x27feaf1: mov    rsi,r12
    0x27feaf4: mov    rdx,rbx
    0x27feaf7: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27feafc: lea    r12,[rsp+0x5e8]
    0x27feb04: mov    rdi,r12
    0x27feb07: mov    rsi,r14
    0x27feb0a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27feb0f: lea    rbx,[rsp+0x5d0]
    0x27feb17: mov    rdi,rbx
    0x27feb1a: mov    rsi,r15
    0x27feb1d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27feb22: mov    edi,0x35597c21
    0x27feb27: mov    rsi,r12
    0x27feb2a: mov    rdx,rbx
    0x27feb2d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27feb32: lea    r12,[rsp+0x5b8]
    0x27feb3a: mov    rdi,r12
    0x27feb3d: mov    rsi,r14
    0x27feb40: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27feb45: lea    rbx,[rsp+0x5a0]
    0x27feb4d: mov    rdi,rbx
    0x27feb50: mov    rsi,r15
    0x27feb53: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27feb58: mov    edi,0xb2176dc4
    0x27feb5d: mov    rsi,r12
    0x27feb60: mov    rdx,rbx
    0x27feb63: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27feb68: lea    r12,[rsp+0x588]
    0x27feb70: mov    rdi,r12
    0x27feb73: mov    rsi,r14
    0x27feb76: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27feb7b: lea    rbx,[rsp+0x570]
    0x27feb83: mov    rdi,rbx
    0x27feb86: mov    rsi,r15
    0x27feb89: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27feb8e: mov    edi,0xf90fc0eb
    0x27feb93: mov    rsi,r12
    0x27feb96: mov    rdx,rbx
    0x27feb99: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27feb9e: lea    r12,[rsp+0x558]
    0x27feba6: mov    rdi,r12
    0x27feba9: mov    rsi,r14
    0x27febac: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27febb1: lea    rbx,[rsp+0x540]
    0x27febb9: mov    rdi,rbx
    0x27febbc: mov    rsi,r15
    0x27febbf: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27febc4: mov    edi,0x577efb25
    0x27febc9: mov    rsi,r12
    0x27febcc: mov    rdx,rbx
    0x27febcf: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27febd4: lea    r12,[rsp+0x528]
    0x27febdc: mov    rdi,r12
    0x27febdf: mov    rsi,r14
    0x27febe2: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27febe7: lea    rbx,[rsp+0x510]
    0x27febef: mov    rdi,rbx
    0x27febf2: mov    rsi,r15
    0x27febf5: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27febfa: mov    edi,0x1c3f4eb5
    0x27febff: mov    rsi,r12
    0x27fec02: mov    rdx,rbx
    0x27fec05: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fec0a: lea    r12,[rsp+0x4f8]
    0x27fec12: mov    rdi,r12
    0x27fec15: mov    rsi,r14
    0x27fec18: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fec1d: lea    rbx,[rsp+0x4e0]
    0x27fec25: mov    rdi,rbx
    0x27fec28: mov    rsi,r15
    0x27fec2b: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fec30: mov    edi,0x661109d9
    0x27fec35: mov    rsi,r12
    0x27fec38: mov    rdx,rbx
    0x27fec3b: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fec40: lea    r12,[rsp+0x4c8]
    0x27fec48: mov    rdi,r12
    0x27fec4b: mov    rsi,r14
    0x27fec4e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fec53: lea    rbx,[rsp+0x4b0]
    0x27fec5b: mov    rdi,rbx
    0x27fec5e: mov    rsi,r15
    0x27fec61: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fec66: mov    edi,0xa84839a6
    0x27fec6b: mov    rsi,r12
    0x27fec6e: mov    rdx,rbx
    0x27fec71: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fec76: lea    r12,[rsp+0x498]
    0x27fec7e: mov    rdi,r12
    0x27fec81: mov    rsi,r14
    0x27fec84: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fec89: lea    rbx,[rsp+0x480]
    0x27fec91: mov    rdi,rbx
    0x27fec94: mov    rsi,r15
    0x27fec97: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fec9c: mov    edi,0xe9615c9b
    0x27feca1: mov    rsi,r12
    0x27feca4: mov    rdx,rbx
    0x27feca7: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fecac: lea    r12,[rsp+0x468]
    0x27fecb4: mov    rdi,r12
    0x27fecb7: mov    rsi,r14
    0x27fecba: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fecbf: lea    rbx,[rsp+0x450]
    0x27fecc7: mov    rdi,rbx
    0x27fecca: mov    rsi,r15
    0x27feccd: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fecd2: mov    edi,0x90cac3df
    0x27fecd7: mov    rsi,r12
    0x27fecda: mov    rdx,rbx
    0x27fecdd: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fece2: lea    r12,[rsp+0x438]
    0x27fecea: mov    rdi,r12
    0x27feced: mov    rsi,r14
    0x27fecf0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fecf5: lea    rbx,[rsp+0x420]
    0x27fecfd: mov    rdi,rbx
    0x27fed00: mov    rsi,r15
    0x27fed03: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fed08: mov    edi,0x45b4e4f8
    0x27fed0d: mov    rsi,r12
    0x27fed10: mov    rdx,rbx
    0x27fed13: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fed18: mov    rsi,QWORD PTR [rip+0x1311ea9]        # 3b10bc8 <GameCore::Cache::Unit::EventStream::Manager::OnUnitCreateEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1311768>
    0x27fed1f: lea    r12,[rsp+0x408]
    0x27fed27: mov    rdi,r12
    0x27fed2a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fed2f: lea    rbx,[rsp+0x3f0]
    0x27fed37: mov    rdi,rbx
    0x27fed3a: mov    rsi,r15
    0x27fed3d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fed42: mov    edi,0xb8515a41
    0x27fed47: mov    rsi,r12
    0x27fed4a: mov    rdx,rbx
    0x27fed4d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fed52: mov    rsi,QWORD PTR [rip+0x1307e77]        # 3b06bd0 <GameCore::Cache::Unit::EventStream::Manager::OnUnitDestroyEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1307760>
    0x27fed59: lea    r12,[rsp+0x3d8]
    0x27fed61: mov    rdi,r12
    0x27fed64: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fed69: lea    rbx,[rsp+0x3c0]
    0x27fed71: mov    rdi,rbx
    0x27fed74: mov    rsi,r15
    0x27fed77: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fed7c: mov    edi,0xd8adfd71
    0x27fed81: mov    rsi,r12
    0x27fed84: mov    rdx,rbx
    0x27fed87: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fed8c: lea    r12,[rsp+0x3a8]
    0x27fed94: mov    rdi,r12
    0x27fed97: mov    rsi,r14
    0x27fed9a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fed9f: lea    rbx,[rsp+0x390]
    0x27feda7: mov    rdi,rbx
    0x27fedaa: mov    rsi,r15
    0x27fedad: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fedb2: mov    edi,0xcc1b6864
    0x27fedb7: mov    rsi,r12
    0x27fedba: mov    rdx,rbx
    0x27fedbd: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fedc2: lea    r12,[rsp+0x378]
    0x27fedca: mov    rdi,r12
    0x27fedcd: mov    rsi,r14
    0x27fedd0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fedd5: lea    rbx,[rsp+0x360]
    0x27feddd: mov    rdi,rbx
    0x27fede0: mov    rsi,r15
    0x27fede3: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fede8: mov    edi,0xbba42db5
    0x27feded: mov    rsi,r12
    0x27fedf0: mov    rdx,rbx
    0x27fedf3: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fedf8: lea    r12,[rsp+0x348]
    0x27fee00: mov    rdi,r12
    0x27fee03: mov    rsi,r14
    0x27fee06: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fee0b: lea    rbx,[rsp+0x330]
    0x27fee13: mov    rdi,rbx
    0x27fee16: mov    rsi,r15
    0x27fee19: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fee1e: mov    edi,0x84c1fdd6
    0x27fee23: mov    rsi,r12
    0x27fee26: mov    rdx,rbx
    0x27fee29: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fee2e: lea    r12,[rsp+0x318]
    0x27fee36: mov    rdi,r12
    0x27fee39: mov    rsi,r14
    0x27fee3c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fee41: lea    rbx,[rsp+0x300]
    0x27fee49: mov    rdi,rbx
    0x27fee4c: mov    rsi,r15
    0x27fee4f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fee54: mov    edi,0xb653d624
    0x27fee59: mov    rsi,r12
    0x27fee5c: mov    rdx,rbx
    0x27fee5f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fee64: mov    r12,QWORD PTR [rip+0x1313e45]        # 3b12cb0 <GameCore::Cache::Unit::EventStream::Manager::OnFormationUpdateEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1313830>
    0x27fee6b: lea    r13,[rsp+0x2e8]
    0x27fee73: mov    rdi,r13
    0x27fee76: mov    rsi,r12
    0x27fee79: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fee7e: lea    rbx,[rsp+0x2d0]
    0x27fee86: mov    rdi,rbx
    0x27fee89: mov    rsi,r15
    0x27fee8c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fee91: mov    edi,0x3d75b3ed
    0x27fee96: mov    rsi,r13
    0x27fee99: mov    rdx,rbx
    0x27fee9c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27feea1: lea    r13,[rsp+0x2b8]
    0x27feea9: mov    rdi,r13
    0x27feeac: mov    rsi,r12
    0x27feeaf: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27feeb4: lea    rbx,[rsp+0x2a0]
    0x27feebc: mov    rdi,rbx
    0x27feebf: mov    rsi,r15
    0x27feec2: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27feec7: mov    edi,0xc52231ab
    0x27feecc: mov    rsi,r13
    0x27feecf: mov    rdx,rbx
    0x27feed2: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27feed7: mov    rsi,QWORD PTR [rip+0x1313efa]        # 3b12dd8 <GameCore::Cache::Unit::EventStream::Manager::OnPlayerUnitsUpdateEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1313848>
    0x27feede: lea    r12,[rsp+0x288]
    0x27feee6: mov    rdi,r12
    0x27feee9: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27feeee: lea    rbx,[rsp+0x270]
    0x27feef6: mov    rdi,rbx
    0x27feef9: mov    rsi,r15
    0x27feefc: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fef01: mov    edi,0x6c4dc5c4
    0x27fef06: mov    rsi,r12
    0x27fef09: mov    rdx,rbx
    0x27fef0c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fef11: mov    rsi,QWORD PTR [rip+0x131a1e8]        # 3b19100 <GameCore::Cache::Unit::EventStream::Manager::OnLocalPlayerUnitsUpdateEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1319ab0>
    0x27fef18: lea    r12,[rsp+0x258]
    0x27fef20: mov    rdi,r12
    0x27fef23: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fef28: lea    rbx,[rsp+0x240]
    0x27fef30: mov    rdi,rbx
    0x27fef33: mov    rsi,r15
    0x27fef36: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fef3b: mov    edi,0x6e7ef927
    0x27fef40: mov    rsi,r12
    0x27fef43: mov    rdx,rbx
    0x27fef46: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fef4b: mov    r12,QWORD PTR [rip+0x1308bb6]        # 3b07b08 <GameCore::Cache::Unit::EventStream::Manager::OnGovernmentPolicyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13083d8>
    0x27fef52: lea    r13,[rsp+0x228]
    0x27fef5a: mov    rdi,r13
    0x27fef5d: mov    rsi,r12
    0x27fef60: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fef65: lea    rbx,[rsp+0x210]
    0x27fef6d: mov    rdi,rbx
    0x27fef70: mov    rsi,r15
    0x27fef73: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fef78: mov    edi,0x44855c91
    0x27fef7d: mov    rsi,r13
    0x27fef80: mov    rdx,rbx
    0x27fef83: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fef88: lea    r13,[rsp+0x1f8]
    0x27fef90: mov    rdi,r13
    0x27fef93: mov    rsi,r12
    0x27fef96: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fef9b: lea    rbx,[rsp+0x1e0]
    0x27fefa3: mov    rdi,rbx
    0x27fefa6: mov    rsi,r15
    0x27fefa9: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fefae: mov    edi,0xd559f80d
    0x27fefb3: mov    rsi,r13
    0x27fefb6: mov    rdx,rbx
    0x27fefb9: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fefbe: mov    rsi,QWORD PTR [rip+0x13176d3]        # 3b16698 <GameCore::Cache::Unit::EventStream::Manager::OnGovernmentPolicyObsoleted(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1316f38>
    0x27fefc5: lea    r12,[rsp+0x1c8]
    0x27fefcd: mov    rdi,r12
    0x27fefd0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fefd5: lea    rbx,[rsp+0x1b0]
    0x27fefdd: mov    rdi,rbx
    0x27fefe0: mov    rsi,r15
    0x27fefe3: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fefe8: mov    edi,0xd127ff37
    0x27fefed: mov    rsi,r12
    0x27feff0: mov    rdx,rbx
    0x27feff3: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27feff8: mov    rsi,QWORD PTR [rip+0x131e949]        # 3b1d948 <GameCore::Cache::Unit::EventStream::Manager::OnResearchCompleted(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x131e1b8>
    0x27fefff: lea    r12,[rsp+0x198]
    0x27ff007: mov    rdi,r12
    0x27ff00a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ff00f: lea    rbx,[rsp+0x180]
    0x27ff017: mov    rdi,rbx
    0x27ff01a: mov    rsi,r15
    0x27ff01d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ff022: mov    edi,0xf621c5ac
    0x27ff027: mov    rsi,r12
    0x27ff02a: mov    rdx,rbx
    0x27ff02d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ff032: mov    rsi,QWORD PTR [rip+0x132204f]        # 3b21088 <GameCore::Cache::Unit::EventStream::Manager::OnCivicCompleted(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13218e8>
    0x27ff039: lea    r12,[rsp+0x168]
    0x27ff041: mov    rdi,r12
    0x27ff044: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ff049: lea    rbx,[rsp+0x150]
    0x27ff051: mov    rdi,rbx
    0x27ff054: mov    rsi,r15
    0x27ff057: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ff05c: mov    edi,0x87667464
    0x27ff061: mov    rsi,r12
    0x27ff064: mov    rdx,rbx
    0x27ff067: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ff06c: mov    rsi,QWORD PTR [rip+0x130d705]        # 3b0c778 <GameCore::Cache::Unit::EventStream::Manager::OnPlayerAgeChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x130cfc8>
    0x27ff073: lea    r12,[rsp+0x138]
    0x27ff07b: mov    rdi,r12
    0x27ff07e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ff083: lea    rbx,[rsp+0x120]
    0x27ff08b: mov    rdi,rbx
    0x27ff08e: mov    rsi,r15
    0x27ff091: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ff096: mov    edi,0x2c333ac8
    0x27ff09b: mov    rsi,r12
    0x27ff09e: mov    rdx,rbx
    0x27ff0a1: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ff0a6: mov    rsi,QWORD PTR [rip+0x130fb33]        # 3b0ebe0 <GameCore::Cache::Unit::EventStream::Manager::OnPlayerDarkAgeChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x130f420>
    0x27ff0ad: lea    r12,[rsp+0x108]
    0x27ff0b5: mov    rdi,r12
    0x27ff0b8: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ff0bd: lea    rbx,[rsp+0xf0]
    0x27ff0c5: mov    rdi,rbx
    0x27ff0c8: mov    rsi,r15
    0x27ff0cb: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ff0d0: mov    edi,0xa7e78c7a
    0x27ff0d5: mov    rsi,r12
    0x27ff0d8: mov    rdx,rbx
    0x27ff0db: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ff0e0: mov    rsi,QWORD PTR [rip+0x130c1f1]        # 3b0b2d8 <GameCore::Cache::Unit::EventStream::Manager::OnGoodyHutReward(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x130bb08>
    0x27ff0e7: lea    r12,[rsp+0xd8]
    0x27ff0ef: mov    rdi,r12
    0x27ff0f2: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ff0f7: lea    rbx,[rsp+0xc0]
    0x27ff0ff: mov    rdi,rbx
    0x27ff102: mov    rsi,r15
    0x27ff105: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ff10a: mov    edi,0xc08fc0f9
    0x27ff10f: mov    rsi,r12
    0x27ff112: mov    rdx,rbx
    0x27ff115: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ff11a: mov    rsi,QWORD PTR [rip+0x130878f]        # 3b078b0 <GameCore::Cache::Unit::EventStream::Manager::OnBarbarianSpottedCity(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13080b0>
    0x27ff121: lea    r12,[rsp+0xa8]
    0x27ff129: mov    rdi,r12
    0x27ff12c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ff131: lea    rbx,[rsp+0x90]
    0x27ff139: mov    rdi,rbx
    0x27ff13c: mov    rsi,r15
    0x27ff13f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ff144: mov    edi,0xb19dd18b
    0x27ff149: mov    rsi,r12
    0x27ff14c: mov    rdx,rbx
    0x27ff14f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ff154: mov    r12,QWORD PTR [rip+0x1315b9d]        # 3b14cf8 <GameCore::Cache::Unit::EventStream::Manager::OnUnitAbilityChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13154c8>
    0x27ff15b: lea    r13,[rsp+0x78]
    0x27ff160: mov    rdi,r13
    0x27ff163: mov    rsi,r12
    0x27ff166: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ff16b: lea    rbx,[rsp+0x60]
    0x27ff170: mov    rdi,rbx
    0x27ff173: mov    rsi,r15
    0x27ff176: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ff17b: mov    edi,0xa96df790
    0x27ff180: mov    rsi,r13
    0x27ff183: mov    rdx,rbx
    0x27ff186: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ff18b: lea    r13,[rsp+0x48]
    0x27ff190: mov    rdi,r13
    0x27ff193: mov    rsi,r12
    0x27ff196: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ff19b: lea    rbx,[rsp+0x30]
    0x27ff1a0: mov    rdi,rbx
    0x27ff1a3: mov    rsi,r15
    0x27ff1a6: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ff1ab: mov    edi,0x7274f04b
    0x27ff1b0: mov    rsi,r13
    0x27ff1b3: mov    rdx,rbx
    0x27ff1b6: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ff1bb: lea    r12,[rsp+0x18]
    0x27ff1c0: mov    rdi,r12
    0x27ff1c3: mov    rsi,r14
    0x27ff1c6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27ff1cb: mov    rbx,rsp
    0x27ff1ce: mov    rdi,rbx
    0x27ff1d1: mov    rsi,r15
    0x27ff1d4: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27ff1d9: mov    edi,0x9b294d70
    0x27ff1de: mov    rsi,r12
    0x27ff1e1: mov    rdx,rbx
    0x27ff1e4: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27ff1e9: add    rsp,0x870
    0x27ff1f0: pop    rbx
    0x27ff1f1: pop    r12
    0x27ff1f3: pop    r13
    0x27ff1f5: pop    r14
    0x27ff1f7: pop    r15
    0x27ff1f9: ret
    */
    throw "TODO: reconstruct 0x27fe820";
}
// XP2 pending 0x27ff210
void GameCore::Cache::Unit::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27ff210: ret
    */
    throw "TODO: reconstruct 0x27ff210";
}
// XP2 pending 0x27ff460
void GameCore::Cache::Unit::EventStream::Manager::OnUnitCreateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff460: mov    edx,DWORD PTR [rsi+0x50]
    0x27ff463: add    rsi,0x8
    0x27ff467: jmp    1edcf70 <GameCore::Cache::Unit::EventStream::Manager::PublishCreate(unsigned int, GameCore::Player::ComponentID const&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27ff460";
}
// XP2 pending 0x27ff430
void GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff430: add    rsi,0x8
    0x27ff434: jmp    1f790d0 <GameCore::Cache::Unit::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x27ff430";
}
// XP2 pending 0x27ff470
void GameCore::Cache::Unit::EventStream::Manager::OnUnitDestroyEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff470: add    rsi,0x8
    0x27ff474: jmp    1f932c0 <GameCore::Cache::Unit::EventStream::Manager::PublishDestroy(unsigned int, GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x27ff470";
}
// XP2 pending 0x27ff480
void GameCore::Cache::Unit::EventStream::Manager::OnFormationUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff480: push   rbp
    0x27ff481: push   r15
    0x27ff483: push   r14
    0x27ff485: push   r12
    0x27ff487: push   rbx
    0x27ff488: sub    rsp,0x10
    0x27ff48c: mov    r14d,edi
    0x27ff48f: mov    rax,QWORD PTR [rdx]
    0x27ff492: mov    esi,0xb4f9542d
    0x27ff497: mov    rdi,rdx
    0x27ff49a: call   QWORD PTR [rax+0x70]
    0x27ff49d: mov    rdi,rax
    0x27ff4a0: call   1f59790 <GameCore::Player::ComponentID const* Data::TypedVariant::GetAs<GameCore::Player::ComponentID>() const@plt>
    0x27ff4a5: mov    rbx,rsp
    0x27ff4a8: mov    rdi,rbx
    0x27ff4ab: mov    rsi,rax
    0x27ff4ae: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27ff4b3: mov    rdi,rbx
    0x27ff4b6: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27ff4bb: test   al,al
    0x27ff4bd: je     27ff581
    0x27ff4c3: mov    rdi,rsp
    0x27ff4c6: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x27ff4cb: cmp    eax,0x2c
    0x27ff4ce: jne    27ff581
    0x27ff4d4: mov    rdi,rsp
    0x27ff4d7: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27ff4dc: mov    r15d,eax
    0x27ff4df: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27ff4e4: mov    rbx,rax
    0x27ff4e7: mov    rdi,rbx
    0x27ff4ea: mov    esi,r15d
    0x27ff4ed: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ff4f2: test   al,al
    0x27ff4f4: je     27ff581
    0x27ff4fa: mov    rdi,rbx
    0x27ff4fd: mov    esi,r15d
    0x27ff500: call   1f4dc30 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x27ff505: mov    rdi,rax
    0x27ff508: call   1e2d460 <GameCore::Player::Instance::GetFormations() const@plt>
    0x27ff50d: mov    rbx,rax
    0x27ff510: mov    rdi,rsp
    0x27ff513: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27ff518: mov    rdi,rbx
    0x27ff51b: mov    esi,eax
    0x27ff51d: call   1fb1c40 <GameCore::Player::Formations::Find(unsigned int) const@plt>
    0x27ff522: test   rax,rax
    0x27ff525: je     27ff581
    0x27ff527: mov    rdi,rax
    0x27ff52a: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x27ff52f: mov    rbp,rax
    0x27ff532: mov    rdi,rbp
    0x27ff535: call   1fb20f0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::begin() const@plt>
    0x27ff53a: mov    rbx,rax
    0x27ff53d: mov    rdi,rbp
    0x27ff540: call   1e4bad0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::end() const@plt>
    0x27ff545: mov    r12,rax
    0x27ff548: cmp    rbx,r12
    0x27ff54b: je     27ff581
    0x27ff54d: lea    rbp,[rsp+0x8]
    0x27ff552: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27ff560: mov    edx,DWORD PTR [rbx]
    0x27ff562: mov    rdi,rbp
    0x27ff565: mov    esi,r15d
    0x27ff568: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x27ff56d: mov    edi,r14d
    0x27ff570: mov    rsi,rbp
    0x27ff573: call   1f790d0 <GameCore::Cache::Unit::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x27ff578: add    rbx,0x4
    0x27ff57c: cmp    r12,rbx
    0x27ff57f: jne    27ff560
    0x27ff581: add    rsp,0x10
    0x27ff585: pop    rbx
    0x27ff586: pop    r12
    0x27ff588: pop    r14
    0x27ff58a: pop    r15
    0x27ff58c: pop    rbp
    0x27ff58d: ret
    */
    throw "TODO: reconstruct 0x27ff480";
}
// XP2 pending 0x27ff590
void GameCore::Cache::Unit::EventStream::Manager::OnPlayerUnitsUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff590: push   rbp
    0x27ff591: push   r15
    0x27ff593: push   r14
    0x27ff595: push   rbx
    0x27ff596: sub    rsp,0x18
    0x27ff59a: mov    r14d,edi
    0x27ff59d: mov    ebx,DWORD PTR [rsi+0x50]
    0x27ff5a0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27ff5a5: mov    rbp,rax
    0x27ff5a8: mov    rdi,rbp
    0x27ff5ab: mov    esi,ebx
    0x27ff5ad: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ff5b2: test   al,al
    0x27ff5b4: je     27ff645
    0x27ff5ba: mov    rdi,rbp
    0x27ff5bd: mov    esi,ebx
    0x27ff5bf: call   1f4dc30 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x27ff5c4: mov    rdi,rax
    0x27ff5c7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x27ff5cc: mov    rbx,rax
    0x27ff5cf: mov    rdi,rbx
    0x27ff5d2: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x27ff5d7: mov    QWORD PTR [rsp+0x8],rax
    0x27ff5dc: mov    rdi,rbx
    0x27ff5df: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x27ff5e4: mov    QWORD PTR [rsp],rax
    0x27ff5e8: lea    rdi,[rsp+0x8]
    0x27ff5ed: mov    rsi,rsp
    0x27ff5f0: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27ff5f5: test   al,al
    0x27ff5f7: je     27ff645
    0x27ff5f9: lea    rbx,[rsp+0x8]
    0x27ff5fe: lea    rbp,[rsp+0x10]
    0x27ff603: mov    r15,rsp
    0x27ff606: cs nop WORD PTR [rax+rax*1+0x0]
    0x27ff610: mov    rdi,rbx
    0x27ff613: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x27ff618: mov    rdi,rbp
    0x27ff61b: mov    rsi,rax
    0x27ff61e: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x27ff623: mov    edi,r14d
    0x27ff626: mov    rsi,rbp
    0x27ff629: call   1f790d0 <GameCore::Cache::Unit::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x27ff62e: mov    rdi,rbx
    0x27ff631: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x27ff636: mov    rdi,rbx
    0x27ff639: mov    rsi,r15
    0x27ff63c: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27ff641: test   al,al
    0x27ff643: jne    27ff610
    0x27ff645: add    rsp,0x18
    0x27ff649: pop    rbx
    0x27ff64a: pop    r14
    0x27ff64c: pop    r15
    0x27ff64e: pop    rbp
    0x27ff64f: ret
    */
    throw "TODO: reconstruct 0x27ff590";
}
// XP2 pending 0x27ff650
void GameCore::Cache::Unit::EventStream::Manager::OnLocalPlayerUnitsUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff650: push   rbp
    0x27ff651: push   r15
    0x27ff653: push   r14
    0x27ff655: push   rbx
    0x27ff656: sub    rsp,0x18
    0x27ff65a: mov    r14d,edi
    0x27ff65d: lea    rdi,[rsi+0x8]
    0x27ff661: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27ff666: mov    ebp,eax
    0x27ff668: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27ff66d: mov    rbx,rax
    0x27ff670: mov    rdi,rbx
    0x27ff673: mov    esi,ebp
    0x27ff675: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27ff67a: test   al,al
    0x27ff67c: je     27ff725
    0x27ff682: mov    rdi,rbx
    0x27ff685: call   1e11dd0 <GameCore::Player::Manager::GetLocalObserver() const@plt>
    0x27ff68a: cmp    ebp,eax
    0x27ff68c: jne    27ff725
    0x27ff692: mov    rdi,rbx
    0x27ff695: mov    esi,ebp
    0x27ff697: call   1f5cf20 <GameCore::Player::Manager::IsAI(GameCore::PlayerTypes) const@plt>
    0x27ff69c: test   al,al
    0x27ff69e: jne    27ff725
    0x27ff6a4: mov    rdi,rbx
    0x27ff6a7: mov    esi,ebp
    0x27ff6a9: call   1f4dc30 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x27ff6ae: mov    rdi,rax
    0x27ff6b1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x27ff6b6: mov    rbx,rax
    0x27ff6b9: mov    rdi,rbx
    0x27ff6bc: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x27ff6c1: mov    QWORD PTR [rsp+0x8],rax
    0x27ff6c6: mov    rdi,rbx
    0x27ff6c9: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x27ff6ce: mov    QWORD PTR [rsp],rax
    0x27ff6d2: lea    rdi,[rsp+0x8]
    0x27ff6d7: mov    rsi,rsp
    0x27ff6da: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27ff6df: test   al,al
    0x27ff6e1: je     27ff725
    0x27ff6e3: lea    rbx,[rsp+0x8]
    0x27ff6e8: lea    rbp,[rsp+0x10]
    0x27ff6ed: mov    r15,rsp
    0x27ff6f0: mov    rdi,rbx
    0x27ff6f3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x27ff6f8: mov    rdi,rbp
    0x27ff6fb: mov    rsi,rax
    0x27ff6fe: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x27ff703: mov    edi,r14d
    0x27ff706: mov    rsi,rbp
    0x27ff709: call   1f790d0 <GameCore::Cache::Unit::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x27ff70e: mov    rdi,rbx
    0x27ff711: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x27ff716: mov    rdi,rbx
    0x27ff719: mov    rsi,r15
    0x27ff71c: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27ff721: test   al,al
    0x27ff723: jne    27ff6f0
    0x27ff725: add    rsp,0x18
    0x27ff729: pop    rbx
    0x27ff72a: pop    r14
    0x27ff72c: pop    r15
    0x27ff72e: pop    rbp
    0x27ff72f: ret
    */
    throw "TODO: reconstruct 0x27ff650";
}
// XP2 pending 0x27ff7d0
void GameCore::Cache::Unit::EventStream::Manager::OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff7d0: push   rbp
    0x27ff7d1: push   rbx
    0x27ff7d2: push   rax
    0x27ff7d3: mov    rbx,rsi
    0x27ff7d6: mov    ebp,edi
    0x27ff7d8: add    rbx,0x8
    0x27ff7dc: mov    rdi,rbx
    0x27ff7df: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27ff7e4: test   al,al
    0x27ff7e6: je     27ff7f8
    0x27ff7e8: mov    edi,ebp
    0x27ff7ea: mov    rsi,rbx
    0x27ff7ed: add    rsp,0x8
    0x27ff7f1: pop    rbx
    0x27ff7f2: pop    rbp
    0x27ff7f3: jmp    1f790d0 <GameCore::Cache::Unit::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x27ff7f8: add    rsp,0x8
    0x27ff7fc: pop    rbx
    0x27ff7fd: pop    rbp
    0x27ff7fe: ret
    */
    throw "TODO: reconstruct 0x27ff7d0";
}
// XP2 pending 0x27ff800
void GameCore::Cache::Unit::EventStream::Manager::OnBarbarianSpottedCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff800: push   rbp
    0x27ff801: push   rbx
    0x27ff802: push   rax
    0x27ff803: mov    rbx,rsi
    0x27ff806: mov    ebp,edi
    0x27ff808: add    rbx,0x8
    0x27ff80c: mov    rdi,rbx
    0x27ff80f: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27ff814: test   al,al
    0x27ff816: je     27ff828
    0x27ff818: mov    edi,ebp
    0x27ff81a: mov    rsi,rbx
    0x27ff81d: add    rsp,0x8
    0x27ff821: pop    rbx
    0x27ff822: pop    rbp
    0x27ff823: jmp    1f790d0 <GameCore::Cache::Unit::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x27ff828: add    rsp,0x8
    0x27ff82c: pop    rbx
    0x27ff82d: pop    rbp
    0x27ff82e: ret
    */
    throw "TODO: reconstruct 0x27ff800";
}
// XP2 pending 0x27ff730
void GameCore::Cache::Unit::EventStream::Manager::OnGovernmentPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff730: push   rbp
    0x27ff731: push   rbx
    0x27ff732: push   rax
    0x27ff733: mov    rbx,rsi
    0x27ff736: mov    ebp,edi
    0x27ff738: mov    edi,0xd559f80d
    0x27ff73d: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27ff742: test   al,al
    0x27ff744: je     27ff74d
    0x27ff746: add    rsp,0x8
    0x27ff74a: pop    rbx
    0x27ff74b: pop    rbp
    0x27ff74c: ret
    0x27ff74d: mov    edi,ebp
    0x27ff74f: mov    rsi,rbx
    0x27ff752: add    rsp,0x8
    0x27ff756: pop    rbx
    0x27ff757: pop    rbp
    0x27ff758: jmp    1fb8f08 <GameCore::Cache::Unit::EventStream::Manager::OnPlayerUnitsUpdateEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)@plt>
    */
    throw "TODO: reconstruct 0x27ff730";
}
// XP2 pending 0x27ff760
void GameCore::Cache::Unit::EventStream::Manager::OnGovernmentPolicyObsoleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff760: push   rbp
    0x27ff761: push   rbx
    0x27ff762: push   rax
    0x27ff763: mov    rbx,rsi
    0x27ff766: mov    ebp,edi
    0x27ff768: mov    edi,0xd559f80d
    0x27ff76d: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27ff772: test   al,al
    0x27ff774: je     27ff77d
    0x27ff776: add    rsp,0x8
    0x27ff77a: pop    rbx
    0x27ff77b: pop    rbp
    0x27ff77c: ret
    0x27ff77d: mov    edi,ebp
    0x27ff77f: mov    rsi,rbx
    0x27ff782: add    rsp,0x8
    0x27ff786: pop    rbx
    0x27ff787: pop    rbp
    0x27ff788: jmp    1fb8f08 <GameCore::Cache::Unit::EventStream::Manager::OnPlayerUnitsUpdateEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)@plt>
    */
    throw "TODO: reconstruct 0x27ff760";
}
// XP2 pending 0x27ff790
void GameCore::Cache::Unit::EventStream::Manager::OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff790: jmp    1fb8f08 <GameCore::Cache::Unit::EventStream::Manager::OnPlayerUnitsUpdateEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)@plt>
    */
    throw "TODO: reconstruct 0x27ff790";
}
// XP2 pending 0x27ff7a0
void GameCore::Cache::Unit::EventStream::Manager::OnCivicCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff7a0: jmp    1fb8f08 <GameCore::Cache::Unit::EventStream::Manager::OnPlayerUnitsUpdateEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)@plt>
    */
    throw "TODO: reconstruct 0x27ff7a0";
}
// XP2 pending 0x27ff7b0
void GameCore::Cache::Unit::EventStream::Manager::OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff7b0: jmp    1fb8f08 <GameCore::Cache::Unit::EventStream::Manager::OnPlayerUnitsUpdateEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)@plt>
    */
    throw "TODO: reconstruct 0x27ff7b0";
}
// XP2 pending 0x27ff7c0
void GameCore::Cache::Unit::EventStream::Manager::OnPlayerDarkAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff7c0: jmp    1fb8f08 <GameCore::Cache::Unit::EventStream::Manager::OnPlayerUnitsUpdateEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)@plt>
    */
    throw "TODO: reconstruct 0x27ff7c0";
}
// XP2 pending 0x27ff830
void GameCore::Cache::Unit::EventStream::Manager::OnUnitAbilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27ff830: push   rbp
    0x27ff831: push   rbx
    0x27ff832: push   rax
    0x27ff833: mov    rbx,rsi
    0x27ff836: mov    ebp,edi
    0x27ff838: add    rbx,0x8
    0x27ff83c: mov    rdi,rbx
    0x27ff83f: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27ff844: test   al,al
    0x27ff846: je     27ff858
    0x27ff848: mov    edi,ebp
    0x27ff84a: mov    rsi,rbx
    0x27ff84d: add    rsp,0x8
    0x27ff851: pop    rbx
    0x27ff852: pop    rbp
    0x27ff853: jmp    1f790d0 <GameCore::Cache::Unit::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x27ff858: add    rsp,0x8
    0x27ff85c: pop    rbx
    0x27ff85d: pop    rbp
    0x27ff85e: ret
    */
    throw "TODO: reconstruct 0x27ff830";
}
// XP2 pending 0x27ff440
void GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27ff440: cmp    DWORD PTR [rdi+0x8],0x15d11e18
    0x27ff447: jne    27ff451
    0x27ff449: mov    edi,DWORD PTR [rdi+0xc]
    0x27ff44c: jmp    1e99b80 <GameCore::Cache::Unit::EventStream::Manager::Process(unsigned int)@plt>
    0x27ff451: ret
    */
    throw "TODO: reconstruct 0x27ff440";
}
#endif // XP2 scaffold
