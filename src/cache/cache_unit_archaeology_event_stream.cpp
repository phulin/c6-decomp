
#if 0 // XP2 scaffold
// GameCore::Cache::UnitArchaeology::EventStream::Manager
// XP2 pending 0x27fd200
GameCore::Cache::UnitArchaeology::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27fd200: push   rbx
    0x27fd201: mov    rbx,rdi
    0x27fd204: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27fd209: mov    rax,QWORD PTR [rip+0x1317a08]        # 3b14c18 <vtable for GameCore::Cache::UnitArchaeology::EventStream::Manager+0x5c5f8>
    0x27fd210: add    rax,0x10
    0x27fd214: mov    QWORD PTR [rbx],rax
    0x27fd217: pop    rbx
    0x27fd218: ret
    */
    throw "TODO: reconstruct 0x27fd200";
}
// XP2 pending 0x27fd000
uint GameCore::Cache::UnitArchaeology::EventStream::Manager::Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects) {
    /* XP2 assembly
    0x27fd000: push   rbp
    0x27fd001: push   r15
    0x27fd003: push   r14
    0x27fd005: push   rbx
    0x27fd006: push   rax
    0x27fd007: mov    rbx,rdi
    0x27fd00a: lea    r14,[rip+0x14067f7]        # 3c03808 <GameCore::Cache::UnitArchaeology::EventStream::ms_aEventInstances>
    0x27fd011: mov    rdi,r14
    0x27fd014: call   1e1a2f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::Alloc()@plt>
    0x27fd019: mov    r15d,eax
    0x27fd01c: mov    rdi,r14
    0x27fd01f: mov    esi,r15d
    0x27fd022: call   1ee7d20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::operator[](unsigned int)@plt>
    0x27fd027: mov    rbp,rax
    0x27fd02a: mov    rdi,rbx
    0x27fd02d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x27fd032: mov    DWORD PTR [rbp+0x0],eax
    0x27fd035: mov    rdi,rbx
    0x27fd038: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x27fd03d: mov    DWORD PTR [rbp+0x4],eax
    0x27fd040: mov    rdi,rbx
    0x27fd043: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x27fd048: lea    rsi,[rbp+0x8]
    0x27fd04c: mov    rdi,rax
    0x27fd04f: call   1f23a80 <GameCore::Cache::Unit::Archaeology::Fill(GameCore::Unit::Archaeology const*, GameCore::UnitArchaeology::Reflection::Variants1*)@plt>
    0x27fd054: mov    eax,r15d
    0x27fd057: add    rsp,0x8
    0x27fd05b: pop    rbx
    0x27fd05c: pop    r14
    0x27fd05e: pop    r15
    0x27fd060: pop    rbp
    0x27fd061: ret
    */
    throw "TODO: reconstruct 0x27fd000";
}
// XP2 pending 0x27fd070
void GameCore::Cache::UnitArchaeology::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27fd070: push   r14
    0x27fd072: push   rbx
    0x27fd073: push   rax
    0x27fd074: mov    ebx,edi
    0x27fd076: lea    rdi,[rip+0x140678b]        # 3c03808 <GameCore::Cache::UnitArchaeology::EventStream::ms_aEventInstances>
    0x27fd07d: mov    esi,ebx
    0x27fd07f: call   1fac7d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27fd084: test   al,al
    0x27fd086: je     27fd0c7
    0x27fd088: lea    rdi,[rip+0x1406779]        # 3c03808 <GameCore::Cache::UnitArchaeology::EventStream::ms_aEventInstances>
    0x27fd08f: mov    esi,ebx
    0x27fd091: call   1ee7d20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::operator[](unsigned int)@plt>
    0x27fd096: mov    r14,rax
    0x27fd099: mov    edi,DWORD PTR [r14]
    0x27fd09c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27fd0a1: mov    rdi,rax
    0x27fd0a4: call   1ead6d0 <GameCore::Cache::Player::Instance::EditUnits()@plt>
    0x27fd0a9: mov    edx,0x1
    0x27fd0ae: mov    rdi,rax
    0x27fd0b1: mov    rsi,r14
    0x27fd0b4: call   1e55570 <GameCore::Cache::Player::Units::Update(GameCore::Cache::UnitArchaeology::EventStream::Entry const&, bool)@plt>
    0x27fd0b9: mov    edi,ebx
    0x27fd0bb: add    rsp,0x8
    0x27fd0bf: pop    rbx
    0x27fd0c0: pop    r14
    0x27fd0c2: jmp    1e57be0 <GameCore::Cache::UnitArchaeology::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27fd0c7: add    rsp,0x8
    0x27fd0cb: pop    rbx
    0x27fd0cc: pop    r14
    0x27fd0ce: ret
    */
    throw "TODO: reconstruct 0x27fd070";
}
// XP2 pending 0x27fd0d0
void GameCore::Cache::UnitArchaeology::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27fd0d0: mov    eax,edi
    0x27fd0d2: lea    rdi,[rip+0x140672f]        # 3c03808 <GameCore::Cache::UnitArchaeology::EventStream::ms_aEventInstances>
    0x27fd0d9: mov    esi,eax
    0x27fd0db: jmp    1eac190 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27fd0d0";
}
// XP2 pending 0x27fd0e0
void GameCore::Cache::UnitArchaeology::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27fd0e0: lea    rdi,[rip+0x1406721]        # 3c03808 <GameCore::Cache::UnitArchaeology::EventStream::ms_aEventInstances>
    0x27fd0e7: jmp    1e03480 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27fd0e0";
}
// XP2 pending 0x27fce50
void GameCore::Cache::UnitArchaeology::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27fce50: push   rbx
    0x27fce51: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27fce56: lea    rdx,[rip+0x718cf7]        # 2f15b54 <typeinfo name for GameCore::Cache::UnitAbility::EventStream::Manager+0x34>
    0x27fce5d: mov    edi,0x8
    0x27fce62: mov    ecx,0x1e
    0x27fce67: mov    r8d,0x33
    0x27fce6d: xor    r9d,r9d
    0x27fce70: mov    esi,eax
    0x27fce72: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27fce77: mov    rbx,rax
    0x27fce7a: mov    rdi,rbx
    0x27fce7d: call   1fa4d90 <GameCore::Cache::UnitArchaeology::EventStream::Manager::Manager()@plt>
    0x27fce82: mov    rdi,rbx
    0x27fce85: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27fce8a: lea    rdi,[rip+0x718d20]        # 2f15bb1 <typeinfo name for GameCore::Cache::UnitAbility::EventStream::Manager+0x91>
    0x27fce91: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27fce96: pop    rbx
    0x27fce97: jmp    1e263f0 <GameCore::Cache::UnitArchaeology::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27fce50";
}
// XP2 pending 0x27fcf30
void GameCore::Cache::UnitArchaeology::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27fcf30: lea    rdi,[rip+0x14068d1]        # 3c03808 <GameCore::Cache::UnitArchaeology::EventStream::ms_aEventInstances>
    0x27fcf37: jmp    1f6c720 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27fcf30";
}
// XP2 pending 0x27fd0f0
void GameCore::Cache::UnitArchaeology::EventStream::Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x27fd0f0: push   rbp
    0x27fd0f1: push   r15
    0x27fd0f3: push   r14
    0x27fd0f5: push   rbx
    0x27fd0f6: push   rax
    0x27fd0f7: mov    r14d,edi
    0x27fd0fa: mov    rdi,rsi
    0x27fd0fd: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x27fd102: test   rax,rax
    0x27fd105: je     27fd141
    0x27fd107: xor    esi,esi
    0x27fd109: mov    rdi,rax
    0x27fd10c: call   1f93740 <GameCore::Cache::UnitArchaeology::EventStream::Manager::Add(GameCore::Unit::Instance const*, bool)@plt>
    0x27fd111: mov    ebp,eax
    0x27fd113: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27fd118: mov    rbx,rax
    0x27fd11b: mov    rax,QWORD PTR [rbx]
    0x27fd11e: mov    r15,QWORD PTR [rax+0xb8]
    0x27fd125: mov    rdi,rsp
    0x27fd128: mov    esi,0x397e135b
    0x27fd12d: mov    edx,ebp
    0x27fd12f: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27fd134: mov    rdx,QWORD PTR [rsp]
    0x27fd138: mov    rdi,rbx
    0x27fd13b: mov    esi,r14d
    0x27fd13e: call   r15
    0x27fd141: add    rsp,0x8
    0x27fd145: pop    rbx
    0x27fd146: pop    r14
    0x27fd148: pop    r15
    0x27fd14a: pop    rbp
    0x27fd14b: ret
    */
    throw "TODO: reconstruct 0x27fd0f0";
}
// XP2 pending 0x27fcf50
const char * GameCore::Cache::UnitArchaeology::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27fcf50: lea    rax,[rip+0x716a9f]        # 2f139f6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x446>
    0x27fcf57: ret
    */
    throw "TODO: reconstruct 0x27fcf50";
}
// XP2 pending 0x27fcf60
void GameCore::Cache::UnitArchaeology::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27fcf60: push   rbp
    0x27fcf61: push   r14
    0x27fcf63: push   rbx
    0x27fcf64: sub    rsp,0x20
    0x27fcf68: mov    rbx,rsi
    0x27fcf6b: lea    r14,[rsp+0x8]
    0x27fcf70: mov    rdi,r14
    0x27fcf73: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27fcf78: mov    rdi,rbx
    0x27fcf7b: mov    rsi,r14
    0x27fcf7e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27fcf83: mov    rdi,rbx
    0x27fcf86: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27fcf8b: mov    DWORD PTR [rax],0x397e135b
    0x27fcf91: lea    r14,[rip+0x1406870]        # 3c03808 <GameCore::Cache::UnitArchaeology::EventStream::ms_aEventInstances>
    0x27fcf98: mov    rdi,r14
    0x27fcf9b: call   1f9a8c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::size() const@plt>
    0x27fcfa0: mov    ebp,eax
    0x27fcfa2: mov    rdi,rbx
    0x27fcfa5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27fcfaa: mov    DWORD PTR [rax+0x4],ebp
    0x27fcfad: mov    rdi,r14
    0x27fcfb0: call   1f89620 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::capacity() const@plt>
    0x27fcfb5: mov    ebp,eax
    0x27fcfb7: mov    rdi,rbx
    0x27fcfba: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27fcfbf: mov    DWORD PTR [rax+0x8],ebp
    0x27fcfc2: mov    rdi,r14
    0x27fcfc5: call   1f4bc10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::entry_size() const@plt>
    0x27fcfca: mov    ebp,eax
    0x27fcfcc: mov    rdi,rbx
    0x27fcfcf: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27fcfd4: mov    DWORD PTR [rax+0x14],ebp
    0x27fcfd7: mov    rdi,r14
    0x27fcfda: call   1ef6450 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::max_allocated() const@plt>
    0x27fcfdf: mov    ebp,eax
    0x27fcfe1: mov    rdi,rbx
    0x27fcfe4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27fcfe9: mov    DWORD PTR [rax+0xc],ebp
    0x27fcfec: add    rsp,0x20
    0x27fcff0: pop    rbx
    0x27fcff1: pop    r14
    0x27fcff3: pop    rbp
    0x27fcff4: ret
    */
    throw "TODO: reconstruct 0x27fcf60";
}
// XP2 pending 0x27fcea0
void GameCore::Cache::UnitArchaeology::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27fcea0: push   r15
    0x27fcea2: push   r14
    0x27fcea4: push   r12
    0x27fcea6: push   rbx
    0x27fcea7: sub    rsp,0x68
    0x27fceab: mov    r14,QWORD PTR [rip+0x13134d6]        # 3b10388 <GameCore::Cache::UnitArchaeology::EventStream::Manager::OnUnitArchaeologyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1313238>
    0x27fceb2: lea    r12,[rsp+0x50]
    0x27fceb7: mov    rdi,r12
    0x27fceba: mov    rsi,r14
    0x27fcebd: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fcec2: mov    r15,QWORD PTR [rip+0x130942f]        # 3b062f8 <GameCore::Cache::UnitArchaeology::EventStream::Manager::OnUnitArchaeologyCacheUpdate(GameCore::Events::CacheEventData const&)+0x1309198>
    0x27fcec9: lea    rbx,[rsp+0x38]
    0x27fcece: mov    rdi,rbx
    0x27fced1: mov    rsi,r15
    0x27fced4: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fced9: mov    edi,0x981a9186
    0x27fcede: mov    rsi,r12
    0x27fcee1: mov    rdx,rbx
    0x27fcee4: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fcee9: lea    r12,[rsp+0x20]
    0x27fceee: mov    rdi,r12
    0x27fcef1: mov    rsi,r14
    0x27fcef4: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27fcef9: lea    rbx,[rsp+0x8]
    0x27fcefe: mov    rdi,rbx
    0x27fcf01: mov    rsi,r15
    0x27fcf04: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27fcf09: mov    edi,0x9d4424f5
    0x27fcf0e: mov    rsi,r12
    0x27fcf11: mov    rdx,rbx
    0x27fcf14: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27fcf19: add    rsp,0x68
    0x27fcf1d: pop    rbx
    0x27fcf1e: pop    r12
    0x27fcf20: pop    r14
    0x27fcf22: pop    r15
    0x27fcf24: ret
    */
    throw "TODO: reconstruct 0x27fcea0";
}
// XP2 pending 0x27fcf40
void GameCore::Cache::UnitArchaeology::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27fcf40: ret
    */
    throw "TODO: reconstruct 0x27fcf40";
}
// XP2 pending 0x27fd150
void GameCore::Cache::UnitArchaeology::EventStream::Manager::OnUnitArchaeologyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27fd150: add    rsi,0x8
    0x27fd154: jmp    1e8ef00 <GameCore::Cache::UnitArchaeology::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x27fd150";
}
// XP2 pending 0x27fd160
void GameCore::Cache::UnitArchaeology::EventStream::Manager::OnUnitArchaeologyCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27fd160: cmp    DWORD PTR [rdi+0x8],0x397e135b
    0x27fd167: jne    27fd171
    0x27fd169: mov    edi,DWORD PTR [rdi+0xc]
    0x27fd16c: jmp    1f0b150 <GameCore::Cache::UnitArchaeology::EventStream::Manager::Process(unsigned int)@plt>
    0x27fd171: ret
    */
    throw "TODO: reconstruct 0x27fd160";
}
#endif // XP2 scaffold
