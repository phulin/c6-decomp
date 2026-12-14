
#if 0 // XP2 scaffold
// GameCore::Cache::UnitRockBand::EventStream::Entry
// XP2 pending 0x2808b30
GameCore::Cache::UnitRockBand::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x2808b30: add    rdi,0x8
    0x2808b34: jmp    1f64c50 <GameCore::UnitRockBand::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2808b30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::UnitRockBand::EventStream::Manager
// XP2 pending 0x28085a0
GameCore::Cache::UnitRockBand::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x28085a0: push   rbx
    0x28085a1: mov    rbx,rdi
    0x28085a4: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x28085a9: mov    rax,QWORD PTR [rip+0x1318af0]        # 3b210a0 <vtable for GameCore::Cache::UnitRockBand::EventStream::Manager+0x68900>
    0x28085b0: add    rax,0x10
    0x28085b4: mov    QWORD PTR [rbx],rax
    0x28085b7: pop    rbx
    0x28085b8: ret
    */
    throw "TODO: reconstruct 0x28085a0";
}
// XP2 pending 0x28083a0
uint GameCore::Cache::UnitRockBand::EventStream::Manager::Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects) {
    /* XP2 assembly
    0x28083a0: push   rbp
    0x28083a1: push   r15
    0x28083a3: push   r14
    0x28083a5: push   rbx
    0x28083a6: push   rax
    0x28083a7: mov    rbx,rdi
    0x28083aa: lea    r14,[rip+0x13fb597]        # 3c03948 <GameCore::Cache::UnitRockBand::EventStream::ms_aEventInstances>
    0x28083b1: mov    rdi,r14
    0x28083b4: call   1f2c8f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::Alloc()@plt>
    0x28083b9: mov    r15d,eax
    0x28083bc: mov    rdi,r14
    0x28083bf: mov    esi,r15d
    0x28083c2: call   1f94e20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::operator[](unsigned int)@plt>
    0x28083c7: mov    rbp,rax
    0x28083ca: mov    rdi,rbx
    0x28083cd: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28083d2: mov    DWORD PTR [rbp+0x0],eax
    0x28083d5: mov    rdi,rbx
    0x28083d8: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x28083dd: mov    DWORD PTR [rbp+0x4],eax
    0x28083e0: mov    rdi,rbx
    0x28083e3: call   1f2e760 <GameCore::Unit::Instance::GetRockBand() const@plt>
    0x28083e8: lea    rsi,[rbp+0x8]
    0x28083ec: mov    rdi,rax
    0x28083ef: call   1e2f770 <GameCore::Cache::Unit::RockBand::Fill(GameCore::Unit::RockBand const*, GameCore::UnitRockBand::Reflection::Variants1*)@plt>
    0x28083f4: mov    eax,r15d
    0x28083f7: add    rsp,0x8
    0x28083fb: pop    rbx
    0x28083fc: pop    r14
    0x28083fe: pop    r15
    0x2808400: pop    rbp
    0x2808401: ret
    */
    throw "TODO: reconstruct 0x28083a0";
}
// XP2 pending 0x2808410
void GameCore::Cache::UnitRockBand::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x2808410: push   r14
    0x2808412: push   rbx
    0x2808413: push   rax
    0x2808414: mov    ebx,edi
    0x2808416: lea    rdi,[rip+0x13fb52b]        # 3c03948 <GameCore::Cache::UnitRockBand::EventStream::ms_aEventInstances>
    0x280841d: mov    esi,ebx
    0x280841f: call   1ea5120 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::is_element_valid(unsigned int) const@plt>
    0x2808424: test   al,al
    0x2808426: je     2808467
    0x2808428: lea    rdi,[rip+0x13fb519]        # 3c03948 <GameCore::Cache::UnitRockBand::EventStream::ms_aEventInstances>
    0x280842f: mov    esi,ebx
    0x2808431: call   1f94e20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::operator[](unsigned int)@plt>
    0x2808436: mov    r14,rax
    0x2808439: mov    edi,DWORD PTR [r14]
    0x280843c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2808441: mov    rdi,rax
    0x2808444: call   1ead6d0 <GameCore::Cache::Player::Instance::EditUnits()@plt>
    0x2808449: mov    edx,0x1
    0x280844e: mov    rdi,rax
    0x2808451: mov    rsi,r14
    0x2808454: call   1e80cc0 <GameCore::Cache::Player::Units::Update(GameCore::Cache::UnitRockBand::EventStream::Entry const&, bool)@plt>
    0x2808459: mov    edi,ebx
    0x280845b: add    rsp,0x8
    0x280845f: pop    rbx
    0x2808460: pop    r14
    0x2808462: jmp    1ece210 <GameCore::Cache::UnitRockBand::EventStream::Manager::Destroy(unsigned int)@plt>
    0x2808467: add    rsp,0x8
    0x280846b: pop    rbx
    0x280846c: pop    r14
    0x280846e: ret
    */
    throw "TODO: reconstruct 0x2808410";
}
// XP2 pending 0x2808470
void GameCore::Cache::UnitRockBand::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x2808470: mov    eax,edi
    0x2808472: lea    rdi,[rip+0x13fb4cf]        # 3c03948 <GameCore::Cache::UnitRockBand::EventStream::ms_aEventInstances>
    0x2808479: mov    esi,eax
    0x280847b: jmp    1e47380 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2808470";
}
// XP2 pending 0x2808480
void GameCore::Cache::UnitRockBand::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x2808480: lea    rdi,[rip+0x13fb4c1]        # 3c03948 <GameCore::Cache::UnitRockBand::EventStream::ms_aEventInstances>
    0x2808487: jmp    1f3f600 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2808480";
}
// XP2 pending 0x28081c0
void GameCore::Cache::UnitRockBand::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x28081c0: push   rbx
    0x28081c1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28081c6: lea    rdx,[rip+0x70dc0b]        # 2f15dd8 <typeinfo name for GameCore::Cache::UnitGreatPerson::EventStream::Manager+0x38>
    0x28081cd: mov    edi,0x8
    0x28081d2: mov    ecx,0x1e
    0x28081d7: mov    r8d,0x33
    0x28081dd: xor    r9d,r9d
    0x28081e0: mov    esi,eax
    0x28081e2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28081e7: mov    rbx,rax
    0x28081ea: mov    rdi,rbx
    0x28081ed: call   1eb3e20 <GameCore::Cache::UnitRockBand::EventStream::Manager::Manager()@plt>
    0x28081f2: mov    rdi,rbx
    0x28081f5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x28081fa: lea    rdi,[rip+0x70dc31]        # 2f15e32 <typeinfo name for GameCore::Cache::UnitGreatPerson::EventStream::Manager+0x92>
    0x2808201: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x2808206: pop    rbx
    0x2808207: jmp    1f445f0 <GameCore::Cache::UnitRockBand::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x28081c0";
}
// XP2 pending 0x28082d0
void GameCore::Cache::UnitRockBand::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x28082d0: lea    rdi,[rip+0x13fb671]        # 3c03948 <GameCore::Cache::UnitRockBand::EventStream::ms_aEventInstances>
    0x28082d7: jmp    1e35d10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x28082d0";
}
// XP2 pending 0x2808490
void GameCore::Cache::UnitRockBand::EventStream::Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x2808490: push   rbp
    0x2808491: push   r15
    0x2808493: push   r14
    0x2808495: push   rbx
    0x2808496: push   rax
    0x2808497: mov    r14d,edi
    0x280849a: mov    rdi,rsi
    0x280849d: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x28084a2: test   rax,rax
    0x28084a5: je     28084e1
    0x28084a7: xor    esi,esi
    0x28084a9: mov    rdi,rax
    0x28084ac: call   1e41ec0 <GameCore::Cache::UnitRockBand::EventStream::Manager::Add(GameCore::Unit::Instance const*, bool)@plt>
    0x28084b1: mov    ebp,eax
    0x28084b3: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x28084b8: mov    rbx,rax
    0x28084bb: mov    rax,QWORD PTR [rbx]
    0x28084be: mov    r15,QWORD PTR [rax+0xb8]
    0x28084c5: mov    rdi,rsp
    0x28084c8: mov    esi,0xd1cca6fc
    0x28084cd: mov    edx,ebp
    0x28084cf: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x28084d4: mov    rdx,QWORD PTR [rsp]
    0x28084d8: mov    rdi,rbx
    0x28084db: mov    esi,r14d
    0x28084de: call   r15
    0x28084e1: add    rsp,0x8
    0x28084e5: pop    rbx
    0x28084e6: pop    r14
    0x28084e8: pop    r15
    0x28084ea: pop    rbp
    0x28084eb: ret
    */
    throw "TODO: reconstruct 0x2808490";
}
// XP2 pending 0x28082f0
const char * GameCore::Cache::UnitRockBand::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x28082f0: lea    rax,[rip+0x70c25b]        # 2f14552 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x92>
    0x28082f7: ret
    */
    throw "TODO: reconstruct 0x28082f0";
}
// XP2 pending 0x2808300
void GameCore::Cache::UnitRockBand::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2808300: push   rbp
    0x2808301: push   r14
    0x2808303: push   rbx
    0x2808304: sub    rsp,0x20
    0x2808308: mov    rbx,rsi
    0x280830b: lea    r14,[rsp+0x8]
    0x2808310: mov    rdi,r14
    0x2808313: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2808318: mov    rdi,rbx
    0x280831b: mov    rsi,r14
    0x280831e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2808323: mov    rdi,rbx
    0x2808326: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x280832b: mov    DWORD PTR [rax],0xd1cca6fc
    0x2808331: lea    r14,[rip+0x13fb610]        # 3c03948 <GameCore::Cache::UnitRockBand::EventStream::ms_aEventInstances>
    0x2808338: mov    rdi,r14
    0x280833b: call   1e94a00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::size() const@plt>
    0x2808340: mov    ebp,eax
    0x2808342: mov    rdi,rbx
    0x2808345: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x280834a: mov    DWORD PTR [rax+0x4],ebp
    0x280834d: mov    rdi,r14
    0x2808350: call   1f8e4b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::capacity() const@plt>
    0x2808355: mov    ebp,eax
    0x2808357: mov    rdi,rbx
    0x280835a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x280835f: mov    DWORD PTR [rax+0x8],ebp
    0x2808362: mov    rdi,r14
    0x2808365: call   1f56f90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::entry_size() const@plt>
    0x280836a: mov    ebp,eax
    0x280836c: mov    rdi,rbx
    0x280836f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2808374: mov    DWORD PTR [rax+0x14],ebp
    0x2808377: mov    rdi,r14
    0x280837a: call   1f114c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::max_allocated() const@plt>
    0x280837f: mov    ebp,eax
    0x2808381: mov    rdi,rbx
    0x2808384: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2808389: mov    DWORD PTR [rax+0xc],ebp
    0x280838c: add    rsp,0x20
    0x2808390: pop    rbx
    0x2808391: pop    r14
    0x2808393: pop    rbp
    0x2808394: ret
    */
    throw "TODO: reconstruct 0x2808300";
}
// XP2 pending 0x2808210
void GameCore::Cache::UnitRockBand::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x2808210: push   r15
    0x2808212: push   r14
    0x2808214: push   r12
    0x2808216: push   rbx
    0x2808217: sub    rsp,0x98
    0x280821e: mov    r14,QWORD PTR [rip+0x1312173]        # 3b1a398 <GameCore::Cache::UnitRockBand::EventStream::Manager::OnUnitRockBandChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1311ea8>
    0x2808225: lea    r12,[rsp+0x80]
    0x280822d: mov    rdi,r12
    0x2808230: mov    rsi,r14
    0x2808233: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2808238: mov    r15,QWORD PTR [rip+0x1308679]        # 3b108b8 <GameCore::Cache::UnitRockBand::EventStream::Manager::OnUnitRockBandCacheUpdate(GameCore::Events::CacheEventData const&)+0x13083b8>
    0x280823f: lea    rbx,[rsp+0x68]
    0x2808244: mov    rdi,rbx
    0x2808247: mov    rsi,r15
    0x280824a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x280824f: mov    edi,0x981a9186
    0x2808254: mov    rsi,r12
    0x2808257: mov    rdx,rbx
    0x280825a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x280825f: lea    r12,[rsp+0x50]
    0x2808264: mov    rdi,r12
    0x2808267: mov    rsi,r14
    0x280826a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x280826f: lea    rbx,[rsp+0x38]
    0x2808274: mov    rdi,rbx
    0x2808277: mov    rsi,r15
    0x280827a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x280827f: mov    edi,0xe9615c9b
    0x2808284: mov    rsi,r12
    0x2808287: mov    rdx,rbx
    0x280828a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x280828f: lea    r12,[rsp+0x20]
    0x2808294: mov    rdi,r12
    0x2808297: mov    rsi,r14
    0x280829a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x280829f: lea    rbx,[rsp+0x8]
    0x28082a4: mov    rdi,rbx
    0x28082a7: mov    rsi,r15
    0x28082aa: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x28082af: mov    edi,0x90cac3df
    0x28082b4: mov    rsi,r12
    0x28082b7: mov    rdx,rbx
    0x28082ba: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x28082bf: add    rsp,0x98
    0x28082c6: pop    rbx
    0x28082c7: pop    r12
    0x28082c9: pop    r14
    0x28082cb: pop    r15
    0x28082cd: ret
    */
    throw "TODO: reconstruct 0x2808210";
}
// XP2 pending 0x28082e0
void GameCore::Cache::UnitRockBand::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x28082e0: ret
    */
    throw "TODO: reconstruct 0x28082e0";
}
// XP2 pending 0x28084f0
void GameCore::Cache::UnitRockBand::EventStream::Manager::OnUnitRockBandChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x28084f0: add    rsi,0x8
    0x28084f4: jmp    1eeae60 <GameCore::Cache::UnitRockBand::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x28084f0";
}
// XP2 pending 0x2808500
void GameCore::Cache::UnitRockBand::EventStream::Manager::OnUnitRockBandCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2808500: cmp    DWORD PTR [rdi+0x8],0xd1cca6fc
    0x2808507: jne    2808511
    0x2808509: mov    edi,DWORD PTR [rdi+0xc]
    0x280850c: jmp    1e54c40 <GameCore::Cache::UnitRockBand::EventStream::Manager::Process(unsigned int)@plt>
    0x2808511: ret
    */
    throw "TODO: reconstruct 0x2808500";
}
#endif // XP2 scaffold
