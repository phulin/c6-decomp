
#if 0 // XP2 scaffold
// GameCore::Cache::CityCitizens::EventStream::Entry
// XP2 pending 0x2711100
GameCore::Cache::CityCitizens::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x2711100: add    rdi,0x8
    0x2711104: jmp    1f9fe10 <GameCore::Cache::City::Citizens::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2711100";
}
// XP2 pending 0x2711ac0
GameCore::Cache::CityCitizens::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x2711ac0: add    rdi,0x8
    0x2711ac4: jmp    1ea05a0 <GameCore::Cache::City::Citizens::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2711ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::CityCitizens::EventStream::Manager
// XP2 pending 0x2710b70
GameCore::Cache::CityCitizens::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x2710b70: push   rbx
    0x2710b71: mov    rbx,rdi
    0x2710b74: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x2710b79: mov    rax,QWORD PTR [rip+0x13ffad0]        # 3b10650 <vtable for GameCore::Cache::CityCitizens::EventStream::Manager+0x5bc60>
    0x2710b80: add    rax,0x10
    0x2710b84: mov    QWORD PTR [rbx],rax
    0x2710b87: pop    rbx
    0x2710b88: ret
    */
    throw "TODO: reconstruct 0x2710b70";
}
// XP2 pending 0x2710920
uint GameCore::Cache::CityCitizens::EventStream::Manager::Add(const GameCore::City::Instance * pkCity, bool bChildObjects) {
    /* XP2 assembly
    0x2710920: push   rbp
    0x2710921: push   r15
    0x2710923: push   r14
    0x2710925: push   rbx
    0x2710926: push   rax
    0x2710927: mov    rbx,rdi
    0x271092a: lea    r14,[rip+0x14f125f]        # 3c01b90 <GameCore::Cache::CityCitizens::EventStream::ms_aEventInstances>
    0x2710931: mov    rdi,r14
    0x2710934: call   1e7ab20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::Alloc()@plt>
    0x2710939: mov    r15d,eax
    0x271093c: mov    rdi,r14
    0x271093f: mov    esi,r15d
    0x2710942: call   1f4f310 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::operator[](unsigned int)@plt>
    0x2710947: mov    rbp,rax
    0x271094a: mov    rdi,rbx
    0x271094d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2710952: mov    DWORD PTR [rbp+0x0],eax
    0x2710955: mov    rdi,rbx
    0x2710958: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x271095d: mov    DWORD PTR [rbp+0x4],eax
    0x2710960: mov    rdi,rbx
    0x2710963: call   1f30eb0 <GameCore::City::Instance::GetCitizens() const@plt>
    0x2710968: lea    rsi,[rbp+0x8]
    0x271096c: mov    rdi,rax
    0x271096f: call   1f87410 <GameCore::Cache::City::Citizens::Fill(GameCore::City::Citizens const*, GameCore::Cache::City::Citizens::Values&)@plt>
    0x2710974: mov    eax,r15d
    0x2710977: add    rsp,0x8
    0x271097b: pop    rbx
    0x271097c: pop    r14
    0x271097e: pop    r15
    0x2710980: pop    rbp
    0x2710981: ret
    */
    throw "TODO: reconstruct 0x2710920";
}
// XP2 pending 0x2710990
void GameCore::Cache::CityCitizens::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x2710990: push   r14
    0x2710992: push   rbx
    0x2710993: push   rax
    0x2710994: mov    ebx,edi
    0x2710996: lea    rdi,[rip+0x14f11f3]        # 3c01b90 <GameCore::Cache::CityCitizens::EventStream::ms_aEventInstances>
    0x271099d: mov    esi,ebx
    0x271099f: call   1e8bb60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::is_element_valid(unsigned int) const@plt>
    0x27109a4: test   al,al
    0x27109a6: je     27109e7
    0x27109a8: lea    rdi,[rip+0x14f11e1]        # 3c01b90 <GameCore::Cache::CityCitizens::EventStream::ms_aEventInstances>
    0x27109af: mov    esi,ebx
    0x27109b1: call   1f4f310 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::operator[](unsigned int)@plt>
    0x27109b6: mov    r14,rax
    0x27109b9: mov    edi,DWORD PTR [r14]
    0x27109bc: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27109c1: mov    rdi,rax
    0x27109c4: call   1e3e210 <GameCore::Cache::Player::Instance::EditCities()@plt>
    0x27109c9: mov    edx,0x1
    0x27109ce: mov    rdi,rax
    0x27109d1: mov    rsi,r14
    0x27109d4: call   1eb6760 <GameCore::Cache::Player::Cities::Update(GameCore::Cache::CityCitizens::EventStream::Entry const&, bool)@plt>
    0x27109d9: mov    edi,ebx
    0x27109db: add    rsp,0x8
    0x27109df: pop    rbx
    0x27109e0: pop    r14
    0x27109e2: jmp    1ec8e50 <GameCore::Cache::CityCitizens::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27109e7: add    rsp,0x8
    0x27109eb: pop    rbx
    0x27109ec: pop    r14
    0x27109ee: ret
    */
    throw "TODO: reconstruct 0x2710990";
}
// XP2 pending 0x27109f0
void GameCore::Cache::CityCitizens::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27109f0: mov    eax,edi
    0x27109f2: lea    rdi,[rip+0x14f1197]        # 3c01b90 <GameCore::Cache::CityCitizens::EventStream::ms_aEventInstances>
    0x27109f9: mov    esi,eax
    0x27109fb: jmp    1e4bc60 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27109f0";
}
// XP2 pending 0x2710a00
void GameCore::Cache::CityCitizens::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x2710a00: lea    rdi,[rip+0x14f1189]        # 3c01b90 <GameCore::Cache::CityCitizens::EventStream::ms_aEventInstances>
    0x2710a07: jmp    1ed5850 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2710a00";
}
// XP2 pending 0x2710a90
void GameCore::Cache::CityCitizens::EventStream::Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x2710a90: push   rbp
    0x2710a91: push   r15
    0x2710a93: push   r14
    0x2710a95: push   rbx
    0x2710a96: push   rax
    0x2710a97: mov    r14d,edi
    0x2710a9a: mov    rdi,rsi
    0x2710a9d: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2710aa2: test   rax,rax
    0x2710aa5: je     2710ae1
    0x2710aa7: xor    esi,esi
    0x2710aa9: mov    rdi,rax
    0x2710aac: call   1e0f330 <GameCore::Cache::CityCitizens::EventStream::Manager::Add(GameCore::City::Instance const*, bool)@plt>
    0x2710ab1: mov    ebp,eax
    0x2710ab3: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2710ab8: mov    rbx,rax
    0x2710abb: mov    rax,QWORD PTR [rbx]
    0x2710abe: mov    r15,QWORD PTR [rax+0xb8]
    0x2710ac5: mov    rdi,rsp
    0x2710ac8: mov    esi,0x878f03af
    0x2710acd: mov    edx,ebp
    0x2710acf: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x2710ad4: mov    rdx,QWORD PTR [rsp]
    0x2710ad8: mov    rdi,rbx
    0x2710adb: mov    esi,r14d
    0x2710ade: call   r15
    0x2710ae1: add    rsp,0x8
    0x2710ae5: pop    rbx
    0x2710ae6: pop    r14
    0x2710ae8: pop    r15
    0x2710aea: pop    rbp
    0x2710aeb: ret
    */
    throw "TODO: reconstruct 0x2710a90";
}
// XP2 pending 0x2710770
void GameCore::Cache::CityCitizens::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x2710770: push   rbx
    0x2710771: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2710776: lea    rdx,[rip+0x7f7549]        # 2f07cc6 <typeinfo name for GameCore::Cache::CityBuildings::EventStream::Manager+0x36>
    0x271077d: mov    edi,0x8
    0x2710782: mov    ecx,0x1e
    0x2710787: mov    r8d,0x33
    0x271078d: xor    r9d,r9d
    0x2710790: mov    esi,eax
    0x2710792: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2710797: mov    rbx,rax
    0x271079a: mov    rdi,rbx
    0x271079d: call   1f20210 <GameCore::Cache::CityCitizens::EventStream::Manager::Manager()@plt>
    0x27107a2: mov    rdi,rbx
    0x27107a5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27107aa: lea    rdi,[rip+0x7f756f]        # 2f07d20 <typeinfo name for GameCore::Cache::CityBuildings::EventStream::Manager+0x90>
    0x27107b1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27107b6: pop    rbx
    0x27107b7: jmp    1f75b90 <GameCore::Cache::CityCitizens::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x2710770";
}
// XP2 pending 0x2710850
void GameCore::Cache::CityCitizens::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x2710850: lea    rdi,[rip+0x14f1339]        # 3c01b90 <GameCore::Cache::CityCitizens::EventStream::ms_aEventInstances>
    0x2710857: jmp    1f81a30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x2710850";
}
// XP2 pending 0x2710870
const char * GameCore::Cache::CityCitizens::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x2710870: lea    rax,[rip+0x7f9753]        # 2f09fca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2ba>
    0x2710877: ret
    */
    throw "TODO: reconstruct 0x2710870";
}
// XP2 pending 0x2710880
void GameCore::Cache::CityCitizens::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2710880: push   rbp
    0x2710881: push   r14
    0x2710883: push   rbx
    0x2710884: sub    rsp,0x20
    0x2710888: mov    rbx,rsi
    0x271088b: lea    r14,[rsp+0x8]
    0x2710890: mov    rdi,r14
    0x2710893: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2710898: mov    rdi,rbx
    0x271089b: mov    rsi,r14
    0x271089e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27108a3: mov    rdi,rbx
    0x27108a6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27108ab: mov    DWORD PTR [rax],0x878f03af
    0x27108b1: lea    r14,[rip+0x14f12d8]        # 3c01b90 <GameCore::Cache::CityCitizens::EventStream::ms_aEventInstances>
    0x27108b8: mov    rdi,r14
    0x27108bb: call   1f76b10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::size() const@plt>
    0x27108c0: mov    ebp,eax
    0x27108c2: mov    rdi,rbx
    0x27108c5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27108ca: mov    DWORD PTR [rax+0x4],ebp
    0x27108cd: mov    rdi,r14
    0x27108d0: call   1e91640 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::capacity() const@plt>
    0x27108d5: mov    ebp,eax
    0x27108d7: mov    rdi,rbx
    0x27108da: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27108df: mov    DWORD PTR [rax+0x8],ebp
    0x27108e2: mov    rdi,r14
    0x27108e5: call   1f76730 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::entry_size() const@plt>
    0x27108ea: mov    ebp,eax
    0x27108ec: mov    rdi,rbx
    0x27108ef: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27108f4: mov    DWORD PTR [rax+0x14],ebp
    0x27108f7: mov    rdi,r14
    0x27108fa: call   1f9f870 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::max_allocated() const@plt>
    0x27108ff: mov    ebp,eax
    0x2710901: mov    rdi,rbx
    0x2710904: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2710909: mov    DWORD PTR [rax+0xc],ebp
    0x271090c: add    rsp,0x20
    0x2710910: pop    rbx
    0x2710911: pop    r14
    0x2710913: pop    rbp
    0x2710914: ret
    */
    throw "TODO: reconstruct 0x2710880";
}
// XP2 pending 0x27107c0
void GameCore::Cache::CityCitizens::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27107c0: push   r15
    0x27107c2: push   r14
    0x27107c4: push   r12
    0x27107c6: push   rbx
    0x27107c7: sub    rsp,0x68
    0x27107cb: mov    r14,QWORD PTR [rip+0x13f75c6]        # 3b07d98 <GameCore::Cache::CityCitizens::EventStream::Manager::OnFocusChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f7388>
    0x27107d2: lea    r12,[rsp+0x50]
    0x27107d7: mov    rdi,r12
    0x27107da: mov    rsi,r14
    0x27107dd: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27107e2: mov    r15,QWORD PTR [rip+0x13fa1c7]        # 3b0a9b0 <GameCore::Cache::CityCitizens::EventStream::Manager::OnCityCitizensCacheUpdate(GameCore::Events::CacheEventData const&)+0x13f9f40>
    0x27107e9: lea    rbx,[rsp+0x38]
    0x27107ee: mov    rdi,rbx
    0x27107f1: mov    rsi,r15
    0x27107f4: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27107f9: mov    edi,0xe808a01e
    0x27107fe: mov    rsi,r12
    0x2710801: mov    rdx,rbx
    0x2710804: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2710809: lea    r12,[rsp+0x20]
    0x271080e: mov    rdi,r12
    0x2710811: mov    rsi,r14
    0x2710814: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2710819: lea    rbx,[rsp+0x8]
    0x271081e: mov    rdi,rbx
    0x2710821: mov    rsi,r15
    0x2710824: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2710829: mov    edi,0x67001fe1
    0x271082e: mov    rsi,r12
    0x2710831: mov    rdx,rbx
    0x2710834: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2710839: add    rsp,0x68
    0x271083d: pop    rbx
    0x271083e: pop    r12
    0x2710840: pop    r14
    0x2710842: pop    r15
    0x2710844: ret
    */
    throw "TODO: reconstruct 0x27107c0";
}
// XP2 pending 0x2710860
void GameCore::Cache::CityCitizens::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x2710860: ret
    */
    throw "TODO: reconstruct 0x2710860";
}
// XP2 pending 0x2710a10
void GameCore::Cache::CityCitizens::EventStream::Manager::OnFocusChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2710a10: push   rbp
    0x2710a11: push   r15
    0x2710a13: push   r14
    0x2710a15: push   rbx
    0x2710a16: push   rax
    0x2710a17: mov    r14d,edi
    0x2710a1a: lea    rdi,[rsi+0x18]
    0x2710a1e: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2710a23: xor    esi,esi
    0x2710a25: mov    rdi,rax
    0x2710a28: call   1e0f330 <GameCore::Cache::CityCitizens::EventStream::Manager::Add(GameCore::City::Instance const*, bool)@plt>
    0x2710a2d: mov    ebp,eax
    0x2710a2f: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2710a34: mov    rbx,rax
    0x2710a37: mov    rax,QWORD PTR [rbx]
    0x2710a3a: mov    r15,QWORD PTR [rax+0xb8]
    0x2710a41: mov    rdi,rsp
    0x2710a44: mov    esi,0x878f03af
    0x2710a49: mov    edx,ebp
    0x2710a4b: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x2710a50: mov    rdx,QWORD PTR [rsp]
    0x2710a54: mov    rdi,rbx
    0x2710a57: mov    esi,r14d
    0x2710a5a: call   r15
    0x2710a5d: add    rsp,0x8
    0x2710a61: pop    rbx
    0x2710a62: pop    r14
    0x2710a64: pop    r15
    0x2710a66: pop    rbp
    0x2710a67: ret
    */
    throw "TODO: reconstruct 0x2710a10";
}
// XP2 pending 0x2710a70
void GameCore::Cache::CityCitizens::EventStream::Manager::OnCityCitizensCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2710a70: cmp    DWORD PTR [rdi+0x8],0x878f03af
    0x2710a77: jne    2710a81
    0x2710a79: mov    edi,DWORD PTR [rdi+0xc]
    0x2710a7c: jmp    1f08670 <GameCore::Cache::CityCitizens::EventStream::Manager::Process(unsigned int)@plt>
    0x2710a81: ret
    */
    throw "TODO: reconstruct 0x2710a70";
}
#endif // XP2 scaffold
