
#if 0 // XP2 scaffold
// GameCore::Cache::CityBuildings::EventStream::Entry
// XP2 pending 0x270f2d0
GameCore::Cache::CityBuildings::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x270f2d0: add    rdi,0x8
    0x270f2d4: jmp    1f125a0 <GameCore::Cache::City::Buildings::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x270f2d0";
}
// XP2 pending 0x270fc90
GameCore::Cache::CityBuildings::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x270fc90: add    rdi,0x8
    0x270fc94: jmp    1e115f0 <GameCore::Cache::City::Buildings::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x270fc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::CityBuildings::EventStream::Manager
// XP2 pending 0x270ed40
GameCore::Cache::CityBuildings::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x270ed40: push   rbx
    0x270ed41: mov    rbx,rdi
    0x270ed44: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x270ed49: mov    rax,QWORD PTR [rip+0x140e4d8]        # 3b1d228 <vtable for GameCore::Cache::CityBuildings::EventStream::Manager+0x68898>
    0x270ed50: add    rax,0x10
    0x270ed54: mov    QWORD PTR [rbx],rax
    0x270ed57: pop    rbx
    0x270ed58: ret
    */
    throw "TODO: reconstruct 0x270ed40";
}
// XP2 pending 0x270e800
uint GameCore::Cache::CityBuildings::EventStream::Manager::Add(const GameCore::City::Instance * pkCity, bool bChildObjects) {
    /* XP2 assembly
    0x270e800: push   rbp
    0x270e801: push   r15
    0x270e803: push   r14
    0x270e805: push   rbx
    0x270e806: push   rax
    0x270e807: mov    rbx,rdi
    0x270e80a: lea    r14,[rip+0x14f332f]        # 3c01b40 <GameCore::Cache::CityBuildings::EventStream::ms_aEventInstances>
    0x270e811: mov    rdi,r14
    0x270e814: call   1e5a420 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::Alloc()@plt>
    0x270e819: mov    r15d,eax
    0x270e81c: mov    rdi,r14
    0x270e81f: mov    esi,r15d
    0x270e822: call   1ecbcc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::operator[](unsigned int)@plt>
    0x270e827: mov    rbp,rax
    0x270e82a: mov    rdi,rbx
    0x270e82d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x270e832: mov    DWORD PTR [rbp+0x0],eax
    0x270e835: mov    rdi,rbx
    0x270e838: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x270e83d: mov    DWORD PTR [rbp+0x4],eax
    0x270e840: mov    rdi,rbx
    0x270e843: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x270e848: lea    rsi,[rbp+0x8]
    0x270e84c: mov    rdi,rax
    0x270e84f: call   1f03920 <GameCore::Cache::City::Buildings::Fill(GameCore::City::Buildings const*, GameCore::Cache::City::Buildings::Values&)@plt>
    0x270e854: mov    eax,r15d
    0x270e857: add    rsp,0x8
    0x270e85b: pop    rbx
    0x270e85c: pop    r14
    0x270e85e: pop    r15
    0x270e860: pop    rbp
    0x270e861: ret
    */
    throw "TODO: reconstruct 0x270e800";
}
// XP2 pending 0x270e870
void GameCore::Cache::CityBuildings::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x270e870: push   r14
    0x270e872: push   rbx
    0x270e873: push   rax
    0x270e874: mov    ebx,edi
    0x270e876: lea    rdi,[rip+0x14f32c3]        # 3c01b40 <GameCore::Cache::CityBuildings::EventStream::ms_aEventInstances>
    0x270e87d: mov    esi,ebx
    0x270e87f: call   1eb9cc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::is_element_valid(unsigned int) const@plt>
    0x270e884: test   al,al
    0x270e886: je     270e8c7
    0x270e888: lea    rdi,[rip+0x14f32b1]        # 3c01b40 <GameCore::Cache::CityBuildings::EventStream::ms_aEventInstances>
    0x270e88f: mov    esi,ebx
    0x270e891: call   1ecbcc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::operator[](unsigned int)@plt>
    0x270e896: mov    r14,rax
    0x270e899: mov    edi,DWORD PTR [r14]
    0x270e89c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x270e8a1: mov    rdi,rax
    0x270e8a4: call   1e3e210 <GameCore::Cache::Player::Instance::EditCities()@plt>
    0x270e8a9: mov    edx,0x1
    0x270e8ae: mov    rdi,rax
    0x270e8b1: mov    rsi,r14
    0x270e8b4: call   1ea2b10 <GameCore::Cache::Player::Cities::Update(GameCore::Cache::CityBuildings::EventStream::Entry const&, bool)@plt>
    0x270e8b9: mov    edi,ebx
    0x270e8bb: add    rsp,0x8
    0x270e8bf: pop    rbx
    0x270e8c0: pop    r14
    0x270e8c2: jmp    1faed00 <GameCore::Cache::CityBuildings::EventStream::Manager::Destroy(unsigned int)@plt>
    0x270e8c7: add    rsp,0x8
    0x270e8cb: pop    rbx
    0x270e8cc: pop    r14
    0x270e8ce: ret
    */
    throw "TODO: reconstruct 0x270e870";
}
// XP2 pending 0x270e8d0
void GameCore::Cache::CityBuildings::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x270e8d0: mov    eax,edi
    0x270e8d2: lea    rdi,[rip+0x14f3267]        # 3c01b40 <GameCore::Cache::CityBuildings::EventStream::ms_aEventInstances>
    0x270e8d9: mov    esi,eax
    0x270e8db: jmp    1f8cda0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x270e8d0";
}
// XP2 pending 0x270e8e0
void GameCore::Cache::CityBuildings::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x270e8e0: lea    rdi,[rip+0x14f3259]        # 3c01b40 <GameCore::Cache::CityBuildings::EventStream::ms_aEventInstances>
    0x270e8e7: jmp    1e687f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::clear()@plt>
    */
    throw "TODO: reconstruct 0x270e8e0";
}
// XP2 pending 0x270e570
void GameCore::Cache::CityBuildings::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x270e570: push   rbx
    0x270e571: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x270e576: lea    rdx,[rip+0x7f969a]        # 2f07c17 <typeinfo name for GameCore::Cache::CityBuildQueue::EventStream::Manager+0x57>
    0x270e57d: mov    edi,0x8
    0x270e582: mov    ecx,0x21
    0x270e587: mov    r8d,0x33
    0x270e58d: xor    r9d,r9d
    0x270e590: mov    esi,eax
    0x270e592: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x270e597: mov    rbx,rax
    0x270e59a: mov    rdi,rbx
    0x270e59d: call   1e256f0 <GameCore::Cache::CityBuildings::EventStream::Manager::Manager()@plt>
    0x270e5a2: mov    rdi,rbx
    0x270e5a5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x270e5aa: lea    rdi,[rip+0x7f96c1]        # 2f07c72 <typeinfo name for GameCore::Cache::CityBuildQueue::EventStream::Manager+0xb2>
    0x270e5b1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x270e5b6: pop    rbx
    0x270e5b7: jmp    1ec6d80 <GameCore::Cache::CityBuildings::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x270e570";
}
// XP2 pending 0x270e730
void GameCore::Cache::CityBuildings::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x270e730: lea    rdi,[rip+0x14f3409]        # 3c01b40 <GameCore::Cache::CityBuildings::EventStream::ms_aEventInstances>
    0x270e737: jmp    1f67090 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x270e730";
}
// XP2 pending 0x270e750
const char * GameCore::Cache::CityBuildings::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x270e750: lea    rax,[rip+0x7fb84c]        # 2f09fa3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x293>
    0x270e757: ret
    */
    throw "TODO: reconstruct 0x270e750";
}
// XP2 pending 0x270e760
void GameCore::Cache::CityBuildings::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x270e760: push   rbp
    0x270e761: push   r14
    0x270e763: push   rbx
    0x270e764: sub    rsp,0x20
    0x270e768: mov    rbx,rsi
    0x270e76b: lea    r14,[rsp+0x8]
    0x270e770: mov    rdi,r14
    0x270e773: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x270e778: mov    rdi,rbx
    0x270e77b: mov    rsi,r14
    0x270e77e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x270e783: mov    rdi,rbx
    0x270e786: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x270e78b: mov    DWORD PTR [rax],0x658f2ca0
    0x270e791: lea    r14,[rip+0x14f33a8]        # 3c01b40 <GameCore::Cache::CityBuildings::EventStream::ms_aEventInstances>
    0x270e798: mov    rdi,r14
    0x270e79b: call   1edab30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::size() const@plt>
    0x270e7a0: mov    ebp,eax
    0x270e7a2: mov    rdi,rbx
    0x270e7a5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x270e7aa: mov    DWORD PTR [rax+0x4],ebp
    0x270e7ad: mov    rdi,r14
    0x270e7b0: call   1eb4750 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::capacity() const@plt>
    0x270e7b5: mov    ebp,eax
    0x270e7b7: mov    rdi,rbx
    0x270e7ba: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x270e7bf: mov    DWORD PTR [rax+0x8],ebp
    0x270e7c2: mov    rdi,r14
    0x270e7c5: call   1e55af0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::entry_size() const@plt>
    0x270e7ca: mov    ebp,eax
    0x270e7cc: mov    rdi,rbx
    0x270e7cf: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x270e7d4: mov    DWORD PTR [rax+0x14],ebp
    0x270e7d7: mov    rdi,r14
    0x270e7da: call   1f45b40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::max_allocated() const@plt>
    0x270e7df: mov    ebp,eax
    0x270e7e1: mov    rdi,rbx
    0x270e7e4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x270e7e9: mov    DWORD PTR [rax+0xc],ebp
    0x270e7ec: add    rsp,0x20
    0x270e7f0: pop    rbx
    0x270e7f1: pop    r14
    0x270e7f3: pop    rbp
    0x270e7f4: ret
    */
    throw "TODO: reconstruct 0x270e760";
}
// XP2 pending 0x270e5c0
void GameCore::Cache::CityBuildings::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x270e5c0: push   r15
    0x270e5c2: push   r14
    0x270e5c4: push   r12
    0x270e5c6: push   rbx
    0x270e5c7: sub    rsp,0x128
    0x270e5ce: mov    rsi,QWORD PTR [rip+0x140b1db]        # 3b197b0 <GameCore::Cache::CityBuildings::EventStream::Manager::OnBuildingChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x140aec0>
    0x270e5d5: lea    r15,[rsp+0x110]
    0x270e5dd: mov    rdi,r15
    0x270e5e0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x270e5e5: mov    r14,QWORD PTR [rip+0x140fc54]        # 3b1e240 <GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate(GameCore::Events::CacheEventData const&)+0x140f8f0>
    0x270e5ec: lea    rbx,[rsp+0xf8]
    0x270e5f4: mov    rdi,rbx
    0x270e5f7: mov    rsi,r14
    0x270e5fa: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x270e5ff: mov    edi,0xe66012a7
    0x270e604: mov    rsi,r15
    0x270e607: mov    rdx,rbx
    0x270e60a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x270e60f: mov    rsi,QWORD PTR [rip+0x14070b2]        # 3b156c8 <GameCore::Cache::CityBuildings::EventStream::Manager::OnBuildingRemoved(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1406d58>
    0x270e616: lea    r15,[rsp+0xe0]
    0x270e61e: mov    rdi,r15
    0x270e621: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x270e626: lea    rbx,[rsp+0xc8]
    0x270e62e: mov    rdi,rbx
    0x270e631: mov    rsi,r14
    0x270e634: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x270e639: mov    edi,0xe074eef4
    0x270e63e: mov    rsi,r15
    0x270e641: mov    rdx,rbx
    0x270e644: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x270e649: mov    rsi,QWORD PTR [rip+0x1406368]        # 3b149b8 <GameCore::Cache::CityBuildings::EventStream::Manager::OnGreatPersonActivated(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1405fa8>
    0x270e650: lea    r15,[rsp+0xb0]
    0x270e658: mov    rdi,r15
    0x270e65b: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x270e660: lea    rbx,[rsp+0x98]
    0x270e668: mov    rdi,rbx
    0x270e66b: mov    rsi,r14
    0x270e66e: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x270e673: mov    edi,0x379681d
    0x270e678: mov    rsi,r15
    0x270e67b: mov    rdx,rbx
    0x270e67e: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x270e683: mov    rsi,QWORD PTR [rip+0x13fd886]        # 3b0bf10 <GameCore::Cache::CityBuildings::EventStream::Manager::OnCityTransfered(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13fd3e0>
    0x270e68a: lea    r15,[rsp+0x80]
    0x270e692: mov    rdi,r15
    0x270e695: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x270e69a: lea    rbx,[rsp+0x68]
    0x270e69f: mov    rdi,rbx
    0x270e6a2: mov    rsi,r14
    0x270e6a5: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x270e6aa: mov    edi,0xe05ec908
    0x270e6af: mov    rsi,r15
    0x270e6b2: mov    rdx,rbx
    0x270e6b5: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x270e6ba: mov    r15,QWORD PTR [rip+0x1412a47]        # 3b21108 <GameCore::Cache::CityBuildings::EventStream::Manager::OnPolicyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1412578>
    0x270e6c1: lea    r12,[rsp+0x50]
    0x270e6c6: mov    rdi,r12
    0x270e6c9: mov    rsi,r15
    0x270e6cc: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x270e6d1: lea    rbx,[rsp+0x38]
    0x270e6d6: mov    rdi,rbx
    0x270e6d9: mov    rsi,r14
    0x270e6dc: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x270e6e1: mov    edi,0x44855c91
    0x270e6e6: mov    rsi,r12
    0x270e6e9: mov    rdx,rbx
    0x270e6ec: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x270e6f1: lea    r12,[rsp+0x20]
    0x270e6f6: mov    rdi,r12
    0x270e6f9: mov    rsi,r15
    0x270e6fc: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x270e701: lea    rbx,[rsp+0x8]
    0x270e706: mov    rdi,rbx
    0x270e709: mov    rsi,r14
    0x270e70c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x270e711: mov    edi,0xd559f80d
    0x270e716: mov    rsi,r12
    0x270e719: mov    rdx,rbx
    0x270e71c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x270e721: add    rsp,0x128
    0x270e728: pop    rbx
    0x270e729: pop    r12
    0x270e72b: pop    r14
    0x270e72d: pop    r15
    0x270e72f: ret
    */
    throw "TODO: reconstruct 0x270e5c0";
}
// XP2 pending 0x270e740
void GameCore::Cache::CityBuildings::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x270e740: ret
    */
    throw "TODO: reconstruct 0x270e740";
}
// XP2 pending 0x270e8f0
void GameCore::Cache::CityBuildings::EventStream::Manager::OnBuildingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x270e8f0: push   rbp
    0x270e8f1: push   r15
    0x270e8f3: push   r14
    0x270e8f5: push   rbx
    0x270e8f6: push   rax
    0x270e8f7: mov    r14d,edi
    0x270e8fa: lea    rdi,[rsi+0x18]
    0x270e8fe: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270e903: xor    esi,esi
    0x270e905: mov    rdi,rax
    0x270e908: call   1f069f0 <GameCore::Cache::CityBuildings::EventStream::Manager::Add(GameCore::City::Instance const*, bool)@plt>
    0x270e90d: mov    ebp,eax
    0x270e90f: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270e914: mov    rbx,rax
    0x270e917: mov    rax,QWORD PTR [rbx]
    0x270e91a: mov    r15,QWORD PTR [rax+0xb8]
    0x270e921: mov    rdi,rsp
    0x270e924: mov    esi,0x658f2ca0
    0x270e929: mov    edx,ebp
    0x270e92b: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x270e930: mov    rdx,QWORD PTR [rsp]
    0x270e934: mov    rdi,rbx
    0x270e937: mov    esi,r14d
    0x270e93a: call   r15
    0x270e93d: add    rsp,0x8
    0x270e941: pop    rbx
    0x270e942: pop    r14
    0x270e944: pop    r15
    0x270e946: pop    rbp
    0x270e947: ret
    */
    throw "TODO: reconstruct 0x270e8f0";
}
// XP2 pending 0x270e970
void GameCore::Cache::CityBuildings::EventStream::Manager::OnBuildingRemoved(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x270e970: push   rbp
    0x270e971: push   r15
    0x270e973: push   r14
    0x270e975: push   rbx
    0x270e976: sub    rsp,0x18
    0x270e97a: mov    rbx,rsi
    0x270e97d: mov    ebp,edi
    0x270e97f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x270e984: test   rax,rax
    0x270e987: je     270ea02
    0x270e989: mov    rcx,QWORD PTR [rax]
    0x270e98c: add    rbx,0x48
    0x270e990: mov    rdi,rax
    0x270e993: mov    rsi,rbx
    0x270e996: call   QWORD PTR [rcx+0x78]
    0x270e999: test   rax,rax
    0x270e99c: je     270ea02
    0x270e99e: mov    rcx,QWORD PTR [rax]
    0x270e9a1: mov    rdi,rax
    0x270e9a4: call   QWORD PTR [rcx+0x38]
    0x270e9a7: lea    rbx,[rsp+0x10]
    0x270e9ac: mov    rdi,rbx
    0x270e9af: mov    rsi,rax
    0x270e9b2: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x270e9b7: mov    rdi,rbx
    0x270e9ba: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270e9bf: test   rax,rax
    0x270e9c2: je     270ea02
    0x270e9c4: xor    esi,esi
    0x270e9c6: mov    rdi,rax
    0x270e9c9: call   1f069f0 <GameCore::Cache::CityBuildings::EventStream::Manager::Add(GameCore::City::Instance const*, bool)@plt>
    0x270e9ce: mov    r14d,eax
    0x270e9d1: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270e9d6: mov    rbx,rax
    0x270e9d9: mov    rax,QWORD PTR [rbx]
    0x270e9dc: mov    r15,QWORD PTR [rax+0xb8]
    0x270e9e3: lea    rdi,[rsp+0x8]
    0x270e9e8: mov    esi,0x658f2ca0
    0x270e9ed: mov    edx,r14d
    0x270e9f0: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x270e9f5: mov    rdx,QWORD PTR [rsp+0x8]
    0x270e9fa: mov    rdi,rbx
    0x270e9fd: mov    esi,ebp
    0x270e9ff: call   r15
    0x270ea02: add    rsp,0x18
    0x270ea06: pop    rbx
    0x270ea07: pop    r14
    0x270ea09: pop    r15
    0x270ea0b: pop    rbp
    0x270ea0c: ret
    */
    throw "TODO: reconstruct 0x270e970";
}
// XP2 pending 0x270ea10
void GameCore::Cache::CityBuildings::EventStream::Manager::OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x270ea10: push   rbp
    0x270ea11: push   r15
    0x270ea13: push   r14
    0x270ea15: push   r13
    0x270ea17: push   r12
    0x270ea19: push   rbx
    0x270ea1a: sub    rsp,0x28
    0x270ea1e: mov    r14d,edi
    0x270ea21: add    rsi,0x8
    0x270ea25: lea    rbx,[rsp+0x20]
    0x270ea2a: mov    rdi,rbx
    0x270ea2d: call   1f2d3a0 <GameCore::Player::UnitID::UnitID(GameCore::Player::UnitID const&)@plt>
    0x270ea32: mov    rdi,rbx
    0x270ea35: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x270ea3a: mov    ebx,eax
    0x270ea3c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x270ea41: mov    rdi,rax
    0x270ea44: mov    esi,ebx
    0x270ea46: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x270ea4b: test   al,al
    0x270ea4d: je     270eb1f
    0x270ea53: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x270ea58: mov    rdi,rax
    0x270ea5b: mov    esi,ebx
    0x270ea5d: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x270ea62: mov    rdi,rax
    0x270ea65: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x270ea6a: mov    rbx,rax
    0x270ea6d: mov    rdi,rbx
    0x270ea70: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x270ea75: mov    QWORD PTR [rsp+0x8],rax
    0x270ea7a: mov    rdi,rbx
    0x270ea7d: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x270ea82: mov    QWORD PTR [rsp],rax
    0x270ea86: lea    rdi,[rsp+0x8]
    0x270ea8b: mov    rsi,rsp
    0x270ea8e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x270ea93: test   al,al
    0x270ea95: je     270eb1f
    0x270ea9b: lea    rbx,[rsp+0x8]
    0x270eaa0: lea    r13,[rsp+0x18]
    0x270eaa5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x270eab0: mov    rdi,rbx
    0x270eab3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x270eab8: mov    rdi,r13
    0x270eabb: mov    rsi,rax
    0x270eabe: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x270eac3: mov    rdi,r13
    0x270eac6: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270eacb: xor    esi,esi
    0x270eacd: mov    rdi,rax
    0x270ead0: call   1f069f0 <GameCore::Cache::CityBuildings::EventStream::Manager::Add(GameCore::City::Instance const*, bool)@plt>
    0x270ead5: mov    ebp,eax
    0x270ead7: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270eadc: mov    r15,rax
    0x270eadf: mov    rax,QWORD PTR [r15]
    0x270eae2: mov    r12,QWORD PTR [rax+0xb8]
    0x270eae9: mov    esi,0x658f2ca0
    0x270eaee: lea    rdi,[rsp+0x10]
    0x270eaf3: mov    edx,ebp
    0x270eaf5: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x270eafa: mov    rdx,QWORD PTR [rsp+0x10]
    0x270eaff: mov    rdi,r15
    0x270eb02: mov    esi,r14d
    0x270eb05: call   r12
    0x270eb08: mov    rdi,rbx
    0x270eb0b: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x270eb10: mov    rdi,rbx
    0x270eb13: mov    rsi,rsp
    0x270eb16: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x270eb1b: test   al,al
    0x270eb1d: jne    270eab0
    0x270eb1f: add    rsp,0x28
    0x270eb23: pop    rbx
    0x270eb24: pop    r12
    0x270eb26: pop    r13
    0x270eb28: pop    r14
    0x270eb2a: pop    r15
    0x270eb2c: pop    rbp
    0x270eb2d: ret
    */
    throw "TODO: reconstruct 0x270ea10";
}
// XP2 pending 0x270eb30
void GameCore::Cache::CityBuildings::EventStream::Manager::OnCityTransfered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x270eb30: push   rbp
    0x270eb31: push   r15
    0x270eb33: push   r14
    0x270eb35: push   rbx
    0x270eb36: push   rax
    0x270eb37: mov    r14d,edi
    0x270eb3a: lea    rdi,[rsi+0x18]
    0x270eb3e: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270eb43: xor    esi,esi
    0x270eb45: mov    rdi,rax
    0x270eb48: call   1f069f0 <GameCore::Cache::CityBuildings::EventStream::Manager::Add(GameCore::City::Instance const*, bool)@plt>
    0x270eb4d: mov    ebp,eax
    0x270eb4f: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270eb54: mov    rbx,rax
    0x270eb57: mov    rax,QWORD PTR [rbx]
    0x270eb5a: mov    r15,QWORD PTR [rax+0xb8]
    0x270eb61: mov    rdi,rsp
    0x270eb64: mov    esi,0x658f2ca0
    0x270eb69: mov    edx,ebp
    0x270eb6b: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x270eb70: mov    rdx,QWORD PTR [rsp]
    0x270eb74: mov    rdi,rbx
    0x270eb77: mov    esi,r14d
    0x270eb7a: call   r15
    0x270eb7d: add    rsp,0x8
    0x270eb81: pop    rbx
    0x270eb82: pop    r14
    0x270eb84: pop    r15
    0x270eb86: pop    rbp
    0x270eb87: ret
    */
    throw "TODO: reconstruct 0x270eb30";
}
// XP2 pending 0x270eb90
void GameCore::Cache::CityBuildings::EventStream::Manager::OnPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x270eb90: push   rbp
    0x270eb91: push   r15
    0x270eb93: push   r14
    0x270eb95: push   r13
    0x270eb97: push   r12
    0x270eb99: push   rbx
    0x270eb9a: sub    rsp,0x28
    0x270eb9e: mov    rbx,rsi
    0x270eba1: mov    r14d,edi
    0x270eba4: mov    edi,0xe05ec908
    0x270eba9: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x270ebae: test   al,al
    0x270ebb0: jne    270ecb1
    0x270ebb6: mov    edi,0xd559f80d
    0x270ebbb: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x270ebc0: test   al,al
    0x270ebc2: jne    270ecb1
    0x270ebc8: mov    ebx,DWORD PTR [rbx+0x50]
    0x270ebcb: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x270ebd0: mov    rdi,rax
    0x270ebd3: mov    esi,ebx
    0x270ebd5: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x270ebda: test   al,al
    0x270ebdc: je     270ecb1
    0x270ebe2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x270ebe7: mov    rdi,rax
    0x270ebea: mov    esi,ebx
    0x270ebec: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x270ebf1: mov    rdi,rax
    0x270ebf4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x270ebf9: mov    rbx,rax
    0x270ebfc: mov    rdi,rbx
    0x270ebff: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x270ec04: mov    QWORD PTR [rsp+0x10],rax
    0x270ec09: mov    rdi,rbx
    0x270ec0c: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x270ec11: mov    QWORD PTR [rsp+0x8],rax
    0x270ec16: lea    rdi,[rsp+0x10]
    0x270ec1b: lea    rsi,[rsp+0x8]
    0x270ec20: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x270ec25: test   al,al
    0x270ec27: je     270ecb1
    0x270ec2d: lea    rbx,[rsp+0x10]
    0x270ec32: lea    r13,[rsp+0x20]
    0x270ec37: nop    WORD PTR [rax+rax*1+0x0]
    0x270ec40: mov    rdi,rbx
    0x270ec43: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x270ec48: mov    rdi,r13
    0x270ec4b: mov    rsi,rax
    0x270ec4e: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x270ec53: mov    rdi,r13
    0x270ec56: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270ec5b: xor    esi,esi
    0x270ec5d: mov    rdi,rax
    0x270ec60: call   1f069f0 <GameCore::Cache::CityBuildings::EventStream::Manager::Add(GameCore::City::Instance const*, bool)@plt>
    0x270ec65: mov    ebp,eax
    0x270ec67: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270ec6c: mov    r15,rax
    0x270ec6f: mov    rax,QWORD PTR [r15]
    0x270ec72: mov    r12,QWORD PTR [rax+0xb8]
    0x270ec79: mov    esi,0x658f2ca0
    0x270ec7e: lea    rdi,[rsp+0x18]
    0x270ec83: mov    edx,ebp
    0x270ec85: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x270ec8a: mov    rdx,QWORD PTR [rsp+0x18]
    0x270ec8f: mov    rdi,r15
    0x270ec92: mov    esi,r14d
    0x270ec95: call   r12
    0x270ec98: mov    rdi,rbx
    0x270ec9b: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x270eca0: mov    rdi,rbx
    0x270eca3: lea    rsi,[rsp+0x8]
    0x270eca8: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x270ecad: test   al,al
    0x270ecaf: jne    270ec40
    0x270ecb1: add    rsp,0x28
    0x270ecb5: pop    rbx
    0x270ecb6: pop    r12
    0x270ecb8: pop    r13
    0x270ecba: pop    r14
    0x270ecbc: pop    r15
    0x270ecbe: pop    rbp
    0x270ecbf: ret
    */
    throw "TODO: reconstruct 0x270eb90";
}
// XP2 pending 0x270e950
void GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x270e950: cmp    DWORD PTR [rdi+0x8],0x658f2ca0
    0x270e957: jne    270e961
    0x270e959: mov    edi,DWORD PTR [rdi+0xc]
    0x270e95c: jmp    1e29d20 <GameCore::Cache::CityBuildings::EventStream::Manager::Process(unsigned int)@plt>
    0x270e961: ret
    */
    throw "TODO: reconstruct 0x270e950";
}
#endif // XP2 scaffold
