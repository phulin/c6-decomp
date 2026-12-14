
#if 0 // XP2 scaffold
// GameCore::Cache::UnitGreatPerson::EventStream::Entry
// XP2 pending 0x2803e60
GameCore::Cache::UnitGreatPerson::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x2803e60: add    rdi,0x8
    0x2803e64: jmp    1edd150 <GameCore::UnitGreatPerson::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2803e60";
}
// XP2 pending 0x2804820
GameCore::Cache::UnitGreatPerson::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x2804820: add    rdi,0x8
    0x2804824: jmp    1f51fb0 <GameCore::UnitGreatPerson::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2804820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::UnitGreatPerson::EventStream::Manager
// XP2 pending 0x28038d0
GameCore::Cache::UnitGreatPerson::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x28038d0: push   rbx
    0x28038d1: mov    rbx,rdi
    0x28038d4: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x28038d9: mov    rax,QWORD PTR [rip+0x1308d30]        # 3b0c610 <vtable for GameCore::Cache::UnitGreatPerson::EventStream::Manager+0x53ed0>
    0x28038e0: add    rax,0x10
    0x28038e4: mov    QWORD PTR [rbx],rax
    0x28038e7: pop    rbx
    0x28038e8: ret
    */
    throw "TODO: reconstruct 0x28038d0";
}
// XP2 pending 0x28036d0
uint GameCore::Cache::UnitGreatPerson::EventStream::Manager::Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects) {
    /* XP2 assembly
    0x28036d0: push   rbp
    0x28036d1: push   r15
    0x28036d3: push   r14
    0x28036d5: push   rbx
    0x28036d6: push   rax
    0x28036d7: mov    rbx,rdi
    0x28036da: lea    r14,[rip+0x1400217]        # 3c038f8 <GameCore::Cache::UnitGreatPerson::EventStream::ms_aEventInstances>
    0x28036e1: mov    rdi,r14
    0x28036e4: call   1e875b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::Alloc()@plt>
    0x28036e9: mov    r15d,eax
    0x28036ec: mov    rdi,r14
    0x28036ef: mov    esi,r15d
    0x28036f2: call   1eb5d90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::operator[](unsigned int)@plt>
    0x28036f7: mov    rbp,rax
    0x28036fa: mov    rdi,rbx
    0x28036fd: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2803702: mov    DWORD PTR [rbp+0x0],eax
    0x2803705: mov    rdi,rbx
    0x2803708: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x280370d: mov    DWORD PTR [rbp+0x4],eax
    0x2803710: mov    rdi,rbx
    0x2803713: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x2803718: lea    rsi,[rbp+0x8]
    0x280371c: mov    rdi,rax
    0x280371f: call   1f9dc20 <GameCore::Cache::Unit::GreatPerson::Fill(GameCore::Unit::GreatPerson const*, GameCore::UnitGreatPerson::Reflection::Variants1*)@plt>
    0x2803724: mov    eax,r15d
    0x2803727: add    rsp,0x8
    0x280372b: pop    rbx
    0x280372c: pop    r14
    0x280372e: pop    r15
    0x2803730: pop    rbp
    0x2803731: ret
    */
    throw "TODO: reconstruct 0x28036d0";
}
// XP2 pending 0x2803740
void GameCore::Cache::UnitGreatPerson::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x2803740: push   r14
    0x2803742: push   rbx
    0x2803743: push   rax
    0x2803744: mov    ebx,edi
    0x2803746: lea    rdi,[rip+0x14001ab]        # 3c038f8 <GameCore::Cache::UnitGreatPerson::EventStream::ms_aEventInstances>
    0x280374d: mov    esi,ebx
    0x280374f: call   1faf7c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::is_element_valid(unsigned int) const@plt>
    0x2803754: test   al,al
    0x2803756: je     2803797
    0x2803758: lea    rdi,[rip+0x1400199]        # 3c038f8 <GameCore::Cache::UnitGreatPerson::EventStream::ms_aEventInstances>
    0x280375f: mov    esi,ebx
    0x2803761: call   1eb5d90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::operator[](unsigned int)@plt>
    0x2803766: mov    r14,rax
    0x2803769: mov    edi,DWORD PTR [r14]
    0x280376c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2803771: mov    rdi,rax
    0x2803774: call   1ead6d0 <GameCore::Cache::Player::Instance::EditUnits()@plt>
    0x2803779: mov    edx,0x1
    0x280377e: mov    rdi,rax
    0x2803781: mov    rsi,r14
    0x2803784: call   1e51350 <GameCore::Cache::Player::Units::Update(GameCore::Cache::UnitGreatPerson::EventStream::Entry const&, bool)@plt>
    0x2803789: mov    edi,ebx
    0x280378b: add    rsp,0x8
    0x280378f: pop    rbx
    0x2803790: pop    r14
    0x2803792: jmp    1fa2100 <GameCore::Cache::UnitGreatPerson::EventStream::Manager::Destroy(unsigned int)@plt>
    0x2803797: add    rsp,0x8
    0x280379b: pop    rbx
    0x280379c: pop    r14
    0x280379e: ret
    */
    throw "TODO: reconstruct 0x2803740";
}
// XP2 pending 0x28037a0
void GameCore::Cache::UnitGreatPerson::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x28037a0: mov    eax,edi
    0x28037a2: lea    rdi,[rip+0x140014f]        # 3c038f8 <GameCore::Cache::UnitGreatPerson::EventStream::ms_aEventInstances>
    0x28037a9: mov    esi,eax
    0x28037ab: jmp    1e3aaa0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x28037a0";
}
// XP2 pending 0x28037b0
void GameCore::Cache::UnitGreatPerson::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x28037b0: lea    rdi,[rip+0x1400141]        # 3c038f8 <GameCore::Cache::UnitGreatPerson::EventStream::ms_aEventInstances>
    0x28037b7: jmp    1f0d950 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::clear()@plt>
    */
    throw "TODO: reconstruct 0x28037b0";
}
// XP2 pending 0x2803560
void GameCore::Cache::UnitGreatPerson::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x2803560: push   rbx
    0x2803561: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2803566: lea    rdx,[rip+0x7127ca]        # 2f15d37 <typeinfo name for GameCore::Cache::UnitExperience::EventStream::Manager+0x37>
    0x280356d: mov    edi,0x8
    0x2803572: mov    ecx,0x1e
    0x2803577: mov    r8d,0x33
    0x280357d: xor    r9d,r9d
    0x2803580: mov    esi,eax
    0x2803582: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2803587: mov    rbx,rax
    0x280358a: mov    rdi,rbx
    0x280358d: call   1ed5d10 <GameCore::Cache::UnitGreatPerson::EventStream::Manager::Manager()@plt>
    0x2803592: mov    rdi,rbx
    0x2803595: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x280359a: lea    rdi,[rip+0x635306]        # 2e388a7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2c87>
    0x28035a1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x28035a6: pop    rbx
    0x28035a7: jmp    1f61550 <GameCore::Cache::UnitGreatPerson::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x2803560";
}
// XP2 pending 0x2803600
void GameCore::Cache::UnitGreatPerson::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x2803600: lea    rdi,[rip+0x14002f1]        # 3c038f8 <GameCore::Cache::UnitGreatPerson::EventStream::ms_aEventInstances>
    0x2803607: jmp    1f9b830 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x2803600";
}
// XP2 pending 0x28037c0
void GameCore::Cache::UnitGreatPerson::EventStream::Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x28037c0: push   rbp
    0x28037c1: push   r15
    0x28037c3: push   r14
    0x28037c5: push   rbx
    0x28037c6: push   rax
    0x28037c7: mov    r14d,edi
    0x28037ca: mov    rdi,rsi
    0x28037cd: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x28037d2: xor    esi,esi
    0x28037d4: mov    rdi,rax
    0x28037d7: call   1e7a7c0 <GameCore::Cache::UnitGreatPerson::EventStream::Manager::Add(GameCore::Unit::Instance const*, bool)@plt>
    0x28037dc: mov    ebp,eax
    0x28037de: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x28037e3: mov    rbx,rax
    0x28037e6: mov    rax,QWORD PTR [rbx]
    0x28037e9: mov    r15,QWORD PTR [rax+0xb8]
    0x28037f0: mov    rdi,rsp
    0x28037f3: mov    esi,0x7f23f62e
    0x28037f8: mov    edx,ebp
    0x28037fa: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x28037ff: mov    rdx,QWORD PTR [rsp]
    0x2803803: mov    rdi,rbx
    0x2803806: mov    esi,r14d
    0x2803809: call   r15
    0x280380c: add    rsp,0x8
    0x2803810: pop    rbx
    0x2803811: pop    r14
    0x2803813: pop    r15
    0x2803815: pop    rbp
    0x2803816: ret
    */
    throw "TODO: reconstruct 0x28037c0";
}
// XP2 pending 0x2803620
const char * GameCore::Cache::UnitGreatPerson::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x2803620: lea    rax,[rip+0x710409]        # 2f13a30 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x480>
    0x2803627: ret
    */
    throw "TODO: reconstruct 0x2803620";
}
// XP2 pending 0x2803630
void GameCore::Cache::UnitGreatPerson::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2803630: push   rbp
    0x2803631: push   r14
    0x2803633: push   rbx
    0x2803634: sub    rsp,0x20
    0x2803638: mov    rbx,rsi
    0x280363b: lea    r14,[rsp+0x8]
    0x2803640: mov    rdi,r14
    0x2803643: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2803648: mov    rdi,rbx
    0x280364b: mov    rsi,r14
    0x280364e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2803653: mov    rdi,rbx
    0x2803656: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x280365b: mov    DWORD PTR [rax],0x7f23f62e
    0x2803661: lea    r14,[rip+0x1400290]        # 3c038f8 <GameCore::Cache::UnitGreatPerson::EventStream::ms_aEventInstances>
    0x2803668: mov    rdi,r14
    0x280366b: call   1f38a00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::size() const@plt>
    0x2803670: mov    ebp,eax
    0x2803672: mov    rdi,rbx
    0x2803675: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x280367a: mov    DWORD PTR [rax+0x4],ebp
    0x280367d: mov    rdi,r14
    0x2803680: call   1e3b040 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::capacity() const@plt>
    0x2803685: mov    ebp,eax
    0x2803687: mov    rdi,rbx
    0x280368a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x280368f: mov    DWORD PTR [rax+0x8],ebp
    0x2803692: mov    rdi,r14
    0x2803695: call   1e54b20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::entry_size() const@plt>
    0x280369a: mov    ebp,eax
    0x280369c: mov    rdi,rbx
    0x280369f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x28036a4: mov    DWORD PTR [rax+0x14],ebp
    0x28036a7: mov    rdi,r14
    0x28036aa: call   1f178b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::max_allocated() const@plt>
    0x28036af: mov    ebp,eax
    0x28036b1: mov    rdi,rbx
    0x28036b4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x28036b9: mov    DWORD PTR [rax+0xc],ebp
    0x28036bc: add    rsp,0x20
    0x28036c0: pop    rbx
    0x28036c1: pop    r14
    0x28036c3: pop    rbp
    0x28036c4: ret
    */
    throw "TODO: reconstruct 0x2803630";
}
// XP2 pending 0x28035b0
void GameCore::Cache::UnitGreatPerson::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x28035b0: push   r14
    0x28035b2: push   rbx
    0x28035b3: sub    rsp,0x38
    0x28035b7: mov    rsi,QWORD PTR [rip+0x1317b42]        # 3b1b100 <GameCore::Cache::UnitGreatPerson::EventStream::Manager::OnUnitGreatPersonChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13178e0>
    0x28035be: lea    r14,[rsp+0x20]
    0x28035c3: mov    rdi,r14
    0x28035c6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x28035cb: mov    rsi,QWORD PTR [rip+0x1317316]        # 3b1a8e8 <GameCore::Cache::UnitGreatPerson::EventStream::Manager::OnUnitGreatPersonCacheUpdate(GameCore::Events::CacheEventData const&)+0x13170b8>
    0x28035d2: lea    rbx,[rsp+0x8]
    0x28035d7: mov    rdi,rbx
    0x28035da: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x28035df: mov    edi,0x9c3482f5
    0x28035e4: mov    rsi,r14
    0x28035e7: mov    rdx,rbx
    0x28035ea: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x28035ef: add    rsp,0x38
    0x28035f3: pop    rbx
    0x28035f4: pop    r14
    0x28035f6: ret
    */
    throw "TODO: reconstruct 0x28035b0";
}
// XP2 pending 0x2803610
void GameCore::Cache::UnitGreatPerson::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x2803610: ret
    */
    throw "TODO: reconstruct 0x2803610";
}
// XP2 pending 0x2803820
void GameCore::Cache::UnitGreatPerson::EventStream::Manager::OnUnitGreatPersonChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2803820: add    rsi,0x8
    0x2803824: jmp    1fa88c0 <GameCore::Cache::UnitGreatPerson::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x2803820";
}
// XP2 pending 0x2803830
void GameCore::Cache::UnitGreatPerson::EventStream::Manager::OnUnitGreatPersonCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2803830: cmp    DWORD PTR [rdi+0x8],0x7f23f62e
    0x2803837: jne    2803841
    0x2803839: mov    edi,DWORD PTR [rdi+0xc]
    0x280383c: jmp    1e62010 <GameCore::Cache::UnitGreatPerson::EventStream::Manager::Process(unsigned int)@plt>
    0x2803841: ret
    */
    throw "TODO: reconstruct 0x2803830";
}
#endif // XP2 scaffold
