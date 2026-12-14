
#if 0 // XP2 scaffold
// GameCore::Cache::UnitAbility::EventStream::Entry
// XP2 pending 0x27fbbb0
GameCore::Cache::UnitAbility::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27fbbb0: add    rdi,0x8
    0x27fbbb4: jmp    1e863a0 <GameCore::UnitAbility::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27fbbb0";
}
// XP2 pending 0x27fc570
GameCore::Cache::UnitAbility::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27fc570: add    rdi,0x8
    0x27fc574: jmp    1edff90 <GameCore::UnitAbility::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27fc570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::UnitAbility::EventStream::Manager
// XP2 pending 0x27fb620
GameCore::Cache::UnitAbility::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27fb620: push   rbx
    0x27fb621: mov    rbx,rdi
    0x27fb624: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27fb629: mov    rax,QWORD PTR [rip+0x130d150]        # 3b08780 <vtable for GameCore::Cache::UnitAbility::EventStream::Manager+0x501c0>
    0x27fb630: add    rax,0x10
    0x27fb634: mov    QWORD PTR [rbx],rax
    0x27fb637: pop    rbx
    0x27fb638: ret
    */
    throw "TODO: reconstruct 0x27fb620";
}
// XP2 pending 0x27fb430
uint GameCore::Cache::UnitAbility::EventStream::Manager::Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects) {
    /* XP2 assembly
    0x27fb430: push   rbp
    0x27fb431: push   r15
    0x27fb433: push   r14
    0x27fb435: push   rbx
    0x27fb436: push   rax
    0x27fb437: mov    rbx,rdi
    0x27fb43a: lea    r14,[rip+0x1408377]        # 3c037b8 <GameCore::Cache::UnitAbility::EventStream::ms_aEventInstances>
    0x27fb441: mov    rdi,r14
    0x27fb444: call   1e4db80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::Alloc()@plt>
    0x27fb449: mov    r15d,eax
    0x27fb44c: mov    rdi,r14
    0x27fb44f: mov    esi,r15d
    0x27fb452: call   1f72930 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::operator[](unsigned int)@plt>
    0x27fb457: mov    rbp,rax
    0x27fb45a: mov    rdi,rbx
    0x27fb45d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x27fb462: mov    DWORD PTR [rbp+0x0],eax
    0x27fb465: mov    rdi,rbx
    0x27fb468: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x27fb46d: mov    DWORD PTR [rbp+0x4],eax
    0x27fb470: lea    rsi,[rbp+0x8]
    0x27fb474: mov    rdi,rbx
    0x27fb477: call   1ee0fe0 <GameCore::Cache::Unit::Ability::Fill(GameCore::Unit::Instance const*, GameCore::UnitAbility::Reflection::Variants1*)@plt>
    0x27fb47c: mov    eax,r15d
    0x27fb47f: add    rsp,0x8
    0x27fb483: pop    rbx
    0x27fb484: pop    r14
    0x27fb486: pop    r15
    0x27fb488: pop    rbp
    0x27fb489: ret
    */
    throw "TODO: reconstruct 0x27fb430";
}
// XP2 pending 0x27fb490
void GameCore::Cache::UnitAbility::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27fb490: push   r14
    0x27fb492: push   rbx
    0x27fb493: push   rax
    0x27fb494: mov    ebx,edi
    0x27fb496: lea    rdi,[rip+0x140831b]        # 3c037b8 <GameCore::Cache::UnitAbility::EventStream::ms_aEventInstances>
    0x27fb49d: mov    esi,ebx
    0x27fb49f: call   1ea2230 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27fb4a4: test   al,al
    0x27fb4a6: je     27fb4e7
    0x27fb4a8: lea    rdi,[rip+0x1408309]        # 3c037b8 <GameCore::Cache::UnitAbility::EventStream::ms_aEventInstances>
    0x27fb4af: mov    esi,ebx
    0x27fb4b1: call   1f72930 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::operator[](unsigned int)@plt>
    0x27fb4b6: mov    r14,rax
    0x27fb4b9: mov    edi,DWORD PTR [r14]
    0x27fb4bc: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27fb4c1: mov    rdi,rax
    0x27fb4c4: call   1ead6d0 <GameCore::Cache::Player::Instance::EditUnits()@plt>
    0x27fb4c9: mov    edx,0x1
    0x27fb4ce: mov    rdi,rax
    0x27fb4d1: mov    rsi,r14
    0x27fb4d4: call   1e651c0 <GameCore::Cache::Player::Units::Update(GameCore::Cache::UnitAbility::EventStream::Entry const&, bool)@plt>
    0x27fb4d9: mov    edi,ebx
    0x27fb4db: add    rsp,0x8
    0x27fb4df: pop    rbx
    0x27fb4e0: pop    r14
    0x27fb4e2: jmp    1f16f10 <GameCore::Cache::UnitAbility::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27fb4e7: add    rsp,0x8
    0x27fb4eb: pop    rbx
    0x27fb4ec: pop    r14
    0x27fb4ee: ret
    */
    throw "TODO: reconstruct 0x27fb490";
}
// XP2 pending 0x27fb4f0
void GameCore::Cache::UnitAbility::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27fb4f0: mov    eax,edi
    0x27fb4f2: lea    rdi,[rip+0x14082bf]        # 3c037b8 <GameCore::Cache::UnitAbility::EventStream::ms_aEventInstances>
    0x27fb4f9: mov    esi,eax
    0x27fb4fb: jmp    1f1b3e0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27fb4f0";
}
// XP2 pending 0x27fb500
void GameCore::Cache::UnitAbility::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27fb500: lea    rdi,[rip+0x14082b1]        # 3c037b8 <GameCore::Cache::UnitAbility::EventStream::ms_aEventInstances>
    0x27fb507: jmp    1fa07e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27fb500";
}
// XP2 pending 0x27fb280
void GameCore::Cache::UnitAbility::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27fb280: push   rbx
    0x27fb281: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27fb286: lea    rdx,[rip+0x71a82c]        # 2f15ab9 <typeinfo name for GameCore::Cache::System::EventStream::IComponentManager+0x39>
    0x27fb28d: mov    edi,0x8
    0x27fb292: mov    ecx,0x1e
    0x27fb297: mov    r8d,0x33
    0x27fb29d: xor    r9d,r9d
    0x27fb2a0: mov    esi,eax
    0x27fb2a2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27fb2a7: mov    rbx,rax
    0x27fb2aa: mov    rdi,rbx
    0x27fb2ad: call   1f06f90 <GameCore::Cache::UnitAbility::EventStream::Manager::Manager()@plt>
    0x27fb2b2: mov    rdi,rbx
    0x27fb2b5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27fb2ba: lea    rdi,[rip+0x71a851]        # 2f15b12 <typeinfo name for GameCore::Cache::System::EventStream::IComponentManager+0x92>
    0x27fb2c1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27fb2c6: pop    rbx
    0x27fb2c7: jmp    1f6aca0 <GameCore::Cache::UnitAbility::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27fb280";
}
// XP2 pending 0x27fb360
void GameCore::Cache::UnitAbility::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27fb360: lea    rdi,[rip+0x1408451]        # 3c037b8 <GameCore::Cache::UnitAbility::EventStream::ms_aEventInstances>
    0x27fb367: jmp    1e74a80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27fb360";
}
// XP2 pending 0x27fb510
void GameCore::Cache::UnitAbility::EventStream::Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x27fb510: push   rbp
    0x27fb511: push   r15
    0x27fb513: push   r14
    0x27fb515: push   rbx
    0x27fb516: push   rax
    0x27fb517: mov    r14d,edi
    0x27fb51a: mov    rdi,rsi
    0x27fb51d: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x27fb522: test   rax,rax
    0x27fb525: je     27fb561
    0x27fb527: xor    esi,esi
    0x27fb529: mov    rdi,rax
    0x27fb52c: call   1e01980 <GameCore::Cache::UnitAbility::EventStream::Manager::Add(GameCore::Unit::Instance const*, bool)@plt>
    0x27fb531: mov    ebp,eax
    0x27fb533: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27fb538: mov    rbx,rax
    0x27fb53b: mov    rax,QWORD PTR [rbx]
    0x27fb53e: mov    r15,QWORD PTR [rax+0xb8]
    0x27fb545: mov    rdi,rsp
    0x27fb548: mov    esi,0xf23d3447
    0x27fb54d: mov    edx,ebp
    0x27fb54f: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27fb554: mov    rdx,QWORD PTR [rsp]
    0x27fb558: mov    rdi,rbx
    0x27fb55b: mov    esi,r14d
    0x27fb55e: call   r15
    0x27fb561: add    rsp,0x8
    0x27fb565: pop    rbx
    0x27fb566: pop    r14
    0x27fb568: pop    r15
    0x27fb56a: pop    rbp
    0x27fb56b: ret
    */
    throw "TODO: reconstruct 0x27fb510";
}
// XP2 pending 0x27fb380
const char * GameCore::Cache::UnitAbility::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27fb380: lea    rax,[rip+0x718698]        # 2f13a1f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x46f>
    0x27fb387: ret
    */
    throw "TODO: reconstruct 0x27fb380";
}
// XP2 pending 0x27fb390
void GameCore::Cache::UnitAbility::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27fb390: push   rbp
    0x27fb391: push   r14
    0x27fb393: push   rbx
    0x27fb394: sub    rsp,0x20
    0x27fb398: mov    rbx,rsi
    0x27fb39b: lea    r14,[rsp+0x8]
    0x27fb3a0: mov    rdi,r14
    0x27fb3a3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27fb3a8: mov    rdi,rbx
    0x27fb3ab: mov    rsi,r14
    0x27fb3ae: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27fb3b3: mov    rdi,rbx
    0x27fb3b6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27fb3bb: mov    DWORD PTR [rax],0xf23d3447
    0x27fb3c1: lea    r14,[rip+0x14083f0]        # 3c037b8 <GameCore::Cache::UnitAbility::EventStream::ms_aEventInstances>
    0x27fb3c8: mov    rdi,r14
    0x27fb3cb: call   1eee1e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::size() const@plt>
    0x27fb3d0: mov    ebp,eax
    0x27fb3d2: mov    rdi,rbx
    0x27fb3d5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27fb3da: mov    DWORD PTR [rax+0x4],ebp
    0x27fb3dd: mov    rdi,r14
    0x27fb3e0: call   1fae7c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::capacity() const@plt>
    0x27fb3e5: mov    ebp,eax
    0x27fb3e7: mov    rdi,rbx
    0x27fb3ea: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27fb3ef: mov    DWORD PTR [rax+0x8],ebp
    0x27fb3f2: mov    rdi,r14
    0x27fb3f5: call   1f07420 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::entry_size() const@plt>
    0x27fb3fa: mov    ebp,eax
    0x27fb3fc: mov    rdi,rbx
    0x27fb3ff: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27fb404: mov    DWORD PTR [rax+0x14],ebp
    0x27fb407: mov    rdi,r14
    0x27fb40a: call   1f0d1a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::max_allocated() const@plt>
    0x27fb40f: mov    ebp,eax
    0x27fb411: mov    rdi,rbx
    0x27fb414: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27fb419: mov    DWORD PTR [rax+0xc],ebp
    0x27fb41c: add    rsp,0x20
    0x27fb420: pop    rbx
    0x27fb421: pop    r14
    0x27fb423: pop    rbp
    0x27fb424: ret
    */
    throw "TODO: reconstruct 0x27fb390";
}
// XP2 pending 0x27fb2d0
void GameCore::Cache::UnitAbility::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27fb2d0: push   r15
    0x27fb2d2: push   r14
    0x27fb2d4: push   r12
    0x27fb2d6: push   rbx
    0x27fb2d7: sub    rsp,0x68
    0x27fb2db: mov    r14,QWORD PTR [rip+0x1312fc6]        # 3b0e2a8 <GameCore::Cache::UnitAbility::EventStream::Manager::OnUnitAbilityChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1312d38>
    0x27fb2e2: lea    r12,[rsp+0x50]
    0x27fb2e7: mov    rdi,r12
    0x27fb2ea: mov    rsi,r14
    0x27fb2ed: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fb2f2: mov    r15,QWORD PTR [rip+0x132266f]        # 3b1d968 <GameCore::Cache::UnitAbility::EventStream::Manager::OnUnitAbilityCacheUpdate(GameCore::Events::CacheEventData const&)+0x13223e8>
    0x27fb2f9: lea    rbx,[rsp+0x38]
    0x27fb2fe: mov    rdi,rbx
    0x27fb301: mov    rsi,r15
    0x27fb304: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fb309: mov    edi,0xa96df790
    0x27fb30e: mov    rsi,r12
    0x27fb311: mov    rdx,rbx
    0x27fb314: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fb319: lea    r12,[rsp+0x20]
    0x27fb31e: mov    rdi,r12
    0x27fb321: mov    rsi,r14
    0x27fb324: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fb329: lea    rbx,[rsp+0x8]
    0x27fb32e: mov    rdi,rbx
    0x27fb331: mov    rsi,r15
    0x27fb334: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fb339: mov    edi,0x7274f04b
    0x27fb33e: mov    rsi,r12
    0x27fb341: mov    rdx,rbx
    0x27fb344: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fb349: add    rsp,0x68
    0x27fb34d: pop    rbx
    0x27fb34e: pop    r12
    0x27fb350: pop    r14
    0x27fb352: pop    r15
    0x27fb354: ret
    */
    throw "TODO: reconstruct 0x27fb2d0";
}
// XP2 pending 0x27fb370
void GameCore::Cache::UnitAbility::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27fb370: ret
    */
    throw "TODO: reconstruct 0x27fb370";
}
// XP2 pending 0x27fb570
void GameCore::Cache::UnitAbility::EventStream::Manager::OnUnitAbilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27fb570: add    rsi,0x8
    0x27fb574: jmp    1e35f40 <GameCore::Cache::UnitAbility::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x27fb570";
}
// XP2 pending 0x27fb580
void GameCore::Cache::UnitAbility::EventStream::Manager::OnUnitAbilityCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27fb580: cmp    DWORD PTR [rdi+0x8],0xf23d3447
    0x27fb587: jne    27fb591
    0x27fb589: mov    edi,DWORD PTR [rdi+0xc]
    0x27fb58c: jmp    1f8ea70 <GameCore::Cache::UnitAbility::EventStream::Manager::Process(unsigned int)@plt>
    0x27fb591: ret
    */
    throw "TODO: reconstruct 0x27fb580";
}
#endif // XP2 scaffold
