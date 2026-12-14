
#if 0 // XP2 scaffold
// GameCore::Cache::UnitExperience::EventStream::Entry
// XP2 pending 0x2802050
GameCore::Cache::UnitExperience::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x2802050: add    rdi,0x8
    0x2802054: jmp    1e99110 <GameCore::Cache::Unit::Experience::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2802050";
}
// XP2 pending 0x2802a10
GameCore::Cache::UnitExperience::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x2802a10: add    rdi,0x8
    0x2802a14: jmp    1e16c60 <GameCore::Cache::Unit::Experience::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2802a10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::UnitExperience::EventStream::Manager
// XP2 pending 0x2801ac0
GameCore::Cache::UnitExperience::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x2801ac0: push   rbx
    0x2801ac1: mov    rbx,rdi
    0x2801ac4: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x2801ac9: mov    rax,QWORD PTR [rip+0x13049d0]        # 3b064a0 <vtable for GameCore::Cache::UnitExperience::EventStream::Manager+0x4ddc0>
    0x2801ad0: add    rax,0x10
    0x2801ad4: mov    QWORD PTR [rbx],rax
    0x2801ad7: pop    rbx
    0x2801ad8: ret
    */
    throw "TODO: reconstruct 0x2801ac0";
}
// XP2 pending 0x28018c0
uint GameCore::Cache::UnitExperience::EventStream::Manager::Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects) {
    /* XP2 assembly
    0x28018c0: push   rbp
    0x28018c1: push   r15
    0x28018c3: push   r14
    0x28018c5: push   rbx
    0x28018c6: push   rax
    0x28018c7: mov    rbx,rdi
    0x28018ca: lea    r14,[rip+0x1401fd7]        # 3c038a8 <GameCore::Cache::UnitExperience::EventStream::ms_aEventInstances>
    0x28018d1: mov    rdi,r14
    0x28018d4: call   1f7f480 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::Alloc()@plt>
    0x28018d9: mov    r15d,eax
    0x28018dc: mov    rdi,r14
    0x28018df: mov    esi,r15d
    0x28018e2: call   1e945c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::operator[](unsigned int)@plt>
    0x28018e7: mov    rbp,rax
    0x28018ea: mov    rdi,rbx
    0x28018ed: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28018f2: mov    DWORD PTR [rbp+0x0],eax
    0x28018f5: mov    rdi,rbx
    0x28018f8: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x28018fd: mov    DWORD PTR [rbp+0x4],eax
    0x2801900: mov    rdi,rbx
    0x2801903: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2801908: lea    rsi,[rbp+0x8]
    0x280190c: mov    rdi,rax
    0x280190f: call   1e40570 <GameCore::Cache::Unit::Experience::Fill(GameCore::Unit::Experience const*, GameCore::Cache::Unit::Experience::Values&)@plt>
    0x2801914: mov    eax,r15d
    0x2801917: add    rsp,0x8
    0x280191b: pop    rbx
    0x280191c: pop    r14
    0x280191e: pop    r15
    0x2801920: pop    rbp
    0x2801921: ret
    */
    throw "TODO: reconstruct 0x28018c0";
}
// XP2 pending 0x2801930
void GameCore::Cache::UnitExperience::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x2801930: push   r14
    0x2801932: push   rbx
    0x2801933: push   rax
    0x2801934: mov    ebx,edi
    0x2801936: lea    rdi,[rip+0x1401f6b]        # 3c038a8 <GameCore::Cache::UnitExperience::EventStream::ms_aEventInstances>
    0x280193d: mov    esi,ebx
    0x280193f: call   1f628b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::is_element_valid(unsigned int) const@plt>
    0x2801944: test   al,al
    0x2801946: je     2801987
    0x2801948: lea    rdi,[rip+0x1401f59]        # 3c038a8 <GameCore::Cache::UnitExperience::EventStream::ms_aEventInstances>
    0x280194f: mov    esi,ebx
    0x2801951: call   1e945c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::operator[](unsigned int)@plt>
    0x2801956: mov    r14,rax
    0x2801959: mov    edi,DWORD PTR [r14]
    0x280195c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2801961: mov    rdi,rax
    0x2801964: call   1ead6d0 <GameCore::Cache::Player::Instance::EditUnits()@plt>
    0x2801969: mov    edx,0x1
    0x280196e: mov    rdi,rax
    0x2801971: mov    rsi,r14
    0x2801974: call   1ed1880 <GameCore::Cache::Player::Units::Update(GameCore::Cache::UnitExperience::EventStream::Entry const&, bool)@plt>
    0x2801979: mov    edi,ebx
    0x280197b: add    rsp,0x8
    0x280197f: pop    rbx
    0x2801980: pop    r14
    0x2801982: jmp    1e6bfd0 <GameCore::Cache::UnitExperience::EventStream::Manager::Destroy(unsigned int)@plt>
    0x2801987: add    rsp,0x8
    0x280198b: pop    rbx
    0x280198c: pop    r14
    0x280198e: ret
    */
    throw "TODO: reconstruct 0x2801930";
}
// XP2 pending 0x2801990
void GameCore::Cache::UnitExperience::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x2801990: mov    eax,edi
    0x2801992: lea    rdi,[rip+0x1401f0f]        # 3c038a8 <GameCore::Cache::UnitExperience::EventStream::ms_aEventInstances>
    0x2801999: mov    esi,eax
    0x280199b: jmp    1f45310 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2801990";
}
// XP2 pending 0x28019a0
void GameCore::Cache::UnitExperience::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x28019a0: lea    rdi,[rip+0x1401f01]        # 3c038a8 <GameCore::Cache::UnitExperience::EventStream::ms_aEventInstances>
    0x28019a7: jmp    1ed1c80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::clear()@plt>
    */
    throw "TODO: reconstruct 0x28019a0";
}
// XP2 pending 0x28016e0
void GameCore::Cache::UnitExperience::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x28016e0: push   rbx
    0x28016e1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28016e6: lea    rdx,[rip+0x71459f]        # 2f15c8c <typeinfo name for GameCore::Cache::Unit::EventStream::Manager+0x2c>
    0x28016ed: mov    edi,0x8
    0x28016f2: mov    ecx,0x1e
    0x28016f7: mov    r8d,0x33
    0x28016fd: xor    r9d,r9d
    0x2801700: mov    esi,eax
    0x2801702: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2801707: mov    rbx,rax
    0x280170a: mov    rdi,rbx
    0x280170d: call   1f7c480 <GameCore::Cache::UnitExperience::EventStream::Manager::Manager()@plt>
    0x2801712: mov    rdi,rbx
    0x2801715: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x280171a: lea    rdi,[rip+0x7145c7]        # 2f15ce8 <typeinfo name for GameCore::Cache::Unit::EventStream::Manager+0x88>
    0x2801721: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x2801726: pop    rbx
    0x2801727: jmp    1f9f0b0 <GameCore::Cache::UnitExperience::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x28016e0";
}
// XP2 pending 0x28017f0
void GameCore::Cache::UnitExperience::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x28017f0: lea    rdi,[rip+0x14020b1]        # 3c038a8 <GameCore::Cache::UnitExperience::EventStream::ms_aEventInstances>
    0x28017f7: jmp    1e17820 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x28017f0";
}
// XP2 pending 0x28019b0
void GameCore::Cache::UnitExperience::EventStream::Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x28019b0: push   rbp
    0x28019b1: push   r15
    0x28019b3: push   r14
    0x28019b5: push   rbx
    0x28019b6: push   rax
    0x28019b7: mov    r14d,edi
    0x28019ba: mov    rdi,rsi
    0x28019bd: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x28019c2: test   rax,rax
    0x28019c5: je     2801a01
    0x28019c7: xor    esi,esi
    0x28019c9: mov    rdi,rax
    0x28019cc: call   1e3e790 <GameCore::Cache::UnitExperience::EventStream::Manager::Add(GameCore::Unit::Instance const*, bool)@plt>
    0x28019d1: mov    ebp,eax
    0x28019d3: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x28019d8: mov    rbx,rax
    0x28019db: mov    rax,QWORD PTR [rbx]
    0x28019de: mov    r15,QWORD PTR [rax+0xb8]
    0x28019e5: mov    rdi,rsp
    0x28019e8: mov    esi,0x1cb66348
    0x28019ed: mov    edx,ebp
    0x28019ef: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x28019f4: mov    rdx,QWORD PTR [rsp]
    0x28019f8: mov    rdi,rbx
    0x28019fb: mov    esi,r14d
    0x28019fe: call   r15
    0x2801a01: add    rsp,0x8
    0x2801a05: pop    rbx
    0x2801a06: pop    r14
    0x2801a08: pop    r15
    0x2801a0a: pop    rbp
    0x2801a0b: ret
    */
    throw "TODO: reconstruct 0x28019b0";
}
// XP2 pending 0x2801810
const char * GameCore::Cache::UnitExperience::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x2801810: lea    rax,[rip+0x7121f4]        # 2f13a0b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x45b>
    0x2801817: ret
    */
    throw "TODO: reconstruct 0x2801810";
}
// XP2 pending 0x2801820
void GameCore::Cache::UnitExperience::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2801820: push   rbp
    0x2801821: push   r14
    0x2801823: push   rbx
    0x2801824: sub    rsp,0x20
    0x2801828: mov    rbx,rsi
    0x280182b: lea    r14,[rsp+0x8]
    0x2801830: mov    rdi,r14
    0x2801833: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2801838: mov    rdi,rbx
    0x280183b: mov    rsi,r14
    0x280183e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2801843: mov    rdi,rbx
    0x2801846: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x280184b: mov    DWORD PTR [rax],0x1cb66348
    0x2801851: lea    r14,[rip+0x1402050]        # 3c038a8 <GameCore::Cache::UnitExperience::EventStream::ms_aEventInstances>
    0x2801858: mov    rdi,r14
    0x280185b: call   1f781b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::size() const@plt>
    0x2801860: mov    ebp,eax
    0x2801862: mov    rdi,rbx
    0x2801865: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x280186a: mov    DWORD PTR [rax+0x4],ebp
    0x280186d: mov    rdi,r14
    0x2801870: call   1ee3930 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::capacity() const@plt>
    0x2801875: mov    ebp,eax
    0x2801877: mov    rdi,rbx
    0x280187a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x280187f: mov    DWORD PTR [rax+0x8],ebp
    0x2801882: mov    rdi,r14
    0x2801885: call   1fa1d60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::entry_size() const@plt>
    0x280188a: mov    ebp,eax
    0x280188c: mov    rdi,rbx
    0x280188f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2801894: mov    DWORD PTR [rax+0x14],ebp
    0x2801897: mov    rdi,r14
    0x280189a: call   1e9bd70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::max_allocated() const@plt>
    0x280189f: mov    ebp,eax
    0x28018a1: mov    rdi,rbx
    0x28018a4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x28018a9: mov    DWORD PTR [rax+0xc],ebp
    0x28018ac: add    rsp,0x20
    0x28018b0: pop    rbx
    0x28018b1: pop    r14
    0x28018b3: pop    rbp
    0x28018b4: ret
    */
    throw "TODO: reconstruct 0x2801820";
}
// XP2 pending 0x2801730
void GameCore::Cache::UnitExperience::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x2801730: push   r15
    0x2801732: push   r14
    0x2801734: push   r12
    0x2801736: push   rbx
    0x2801737: sub    rsp,0x98
    0x280173e: mov    r14,QWORD PTR [rip+0x131bf5b]        # 3b1d6a0 <GameCore::Cache::UnitExperience::EventStream::Manager::OnUnitExperienceChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x131bc90>
    0x2801745: lea    r12,[rsp+0x80]
    0x280174d: mov    rdi,r12
    0x2801750: mov    rsi,r14
    0x2801753: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2801758: mov    r15,QWORD PTR [rip+0x1308271]        # 3b099d0 <GameCore::Cache::UnitExperience::EventStream::Manager::OnUnitExperienceCacheUpdate(GameCore::Events::CacheEventData const&)+0x1307fb0>
    0x280175f: lea    rbx,[rsp+0x68]
    0x2801764: mov    rdi,rbx
    0x2801767: mov    rsi,r15
    0x280176a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x280176f: mov    edi,0xa479f83f
    0x2801774: mov    rsi,r12
    0x2801777: mov    rdx,rbx
    0x280177a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x280177f: lea    r12,[rsp+0x50]
    0x2801784: mov    rdi,r12
    0x2801787: mov    rsi,r14
    0x280178a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x280178f: lea    rbx,[rsp+0x38]
    0x2801794: mov    rdi,rbx
    0x2801797: mov    rsi,r15
    0x280179a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x280179f: mov    edi,0xa038d885
    0x28017a4: mov    rsi,r12
    0x28017a7: mov    rdx,rbx
    0x28017aa: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x28017af: lea    r12,[rsp+0x20]
    0x28017b4: mov    rdi,r12
    0x28017b7: mov    rsi,r14
    0x28017ba: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x28017bf: lea    rbx,[rsp+0x8]
    0x28017c4: mov    rdi,rbx
    0x28017c7: mov    rsi,r15
    0x28017ca: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x28017cf: mov    edi,0x661109d9
    0x28017d4: mov    rsi,r12
    0x28017d7: mov    rdx,rbx
    0x28017da: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x28017df: add    rsp,0x98
    0x28017e6: pop    rbx
    0x28017e7: pop    r12
    0x28017e9: pop    r14
    0x28017eb: pop    r15
    0x28017ed: ret
    */
    throw "TODO: reconstruct 0x2801730";
}
// XP2 pending 0x2801800
void GameCore::Cache::UnitExperience::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x2801800: ret
    */
    throw "TODO: reconstruct 0x2801800";
}
// XP2 pending 0x2801a10
void GameCore::Cache::UnitExperience::EventStream::Manager::OnUnitExperienceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2801a10: add    rsi,0x8
    0x2801a14: jmp    1e133c0 <GameCore::Cache::UnitExperience::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x2801a10";
}
// XP2 pending 0x2801a20
void GameCore::Cache::UnitExperience::EventStream::Manager::OnUnitExperienceCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2801a20: cmp    DWORD PTR [rdi+0x8],0x1cb66348
    0x2801a27: jne    2801a31
    0x2801a29: mov    edi,DWORD PTR [rdi+0xc]
    0x2801a2c: jmp    1e56440 <GameCore::Cache::UnitExperience::EventStream::Manager::Process(unsigned int)@plt>
    0x2801a31: ret
    */
    throw "TODO: reconstruct 0x2801a20";
}
#endif // XP2 scaffold
