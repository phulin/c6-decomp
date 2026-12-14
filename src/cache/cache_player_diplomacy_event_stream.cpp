
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerDiplomacy::EventStream::Entry
// XP2 pending 0x27cfb90
GameCore::Cache::PlayerDiplomacy::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27cfb90: add    rdi,0x8
    0x27cfb94: jmp    1e5cec0 <GameCore::PlayerDiplomacy::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27cfb90";
}
// XP2 pending 0x27cfc10
GameCore::Cache::PlayerDiplomacy::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27cfc10: add    rdi,0x8
    0x27cfc14: jmp    1f5d340 <GameCore::PlayerDiplomacy::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27cfc10";
}
// XP2 pending 0x27d0130
GameCore::Cache::PlayerDiplomacy::EventStream::Entry::Entry(GameCore::Cache::PlayerDiplomacy::EventStream::Entry &&) {
    /* XP2 assembly
    0x27d0130: push   r14
    0x27d0132: push   rbx
    0x27d0133: push   rax
    0x27d0134: mov    r14,rsi
    0x27d0137: mov    rbx,rdi
    0x27d013a: mov    eax,DWORD PTR [r14]
    0x27d013d: mov    DWORD PTR [rbx],eax
    0x27d013f: lea    rdi,[rbx+0x8]
    0x27d0143: lea    rsi,[r14+0x8]
    0x27d0147: call   1fb78e0 <GameCore::PlayerDiplomacy::Reflection::Variants1::Variants1(GameCore::PlayerDiplomacy::Reflection::Variants1&&)@plt>
    0x27d014c: add    rbx,0xd50
    0x27d0153: add    r14,0xd50
    0x27d015a: mov    edx,0x400
    0x27d015f: mov    rdi,rbx
    0x27d0162: mov    rsi,r14
    0x27d0165: add    rsp,0x8
    0x27d0169: pop    rbx
    0x27d016a: pop    r14
    0x27d016c: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x27d0130";
}
// XP2 pending 0x27d0800
GameCore::Cache::PlayerDiplomacy::EventStream::Entry::Entry(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry &) {
    /* XP2 assembly
    0x27d0800: push   r14
    0x27d0802: push   rbx
    0x27d0803: push   rax
    0x27d0804: mov    r14,rsi
    0x27d0807: mov    rbx,rdi
    0x27d080a: mov    eax,DWORD PTR [r14]
    0x27d080d: mov    DWORD PTR [rbx],eax
    0x27d080f: lea    rdi,[rbx+0x8]
    0x27d0813: lea    rsi,[r14+0x8]
    0x27d0817: call   1e40220 <GameCore::PlayerDiplomacy::Reflection::Variants1::Variants1(GameCore::PlayerDiplomacy::Reflection::Variants1 const&)@plt>
    0x27d081c: add    rbx,0xd50
    0x27d0823: add    r14,0xd50
    0x27d082a: mov    edx,0x400
    0x27d082f: mov    rdi,rbx
    0x27d0832: mov    rsi,r14
    0x27d0835: add    rsp,0x8
    0x27d0839: pop    rbx
    0x27d083a: pop    r14
    0x27d083c: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x27d0800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerDiplomacy::EventStream::Manager
// XP2 pending 0x27cfb20
GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27cfb20: push   rbx
    0x27cfb21: mov    rbx,rdi
    0x27cfb24: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27cfb29: mov    rax,QWORD PTR [rip+0x1340178]        # 3b0fca8 <vtable for GameCore::Cache::PlayerDiplomacy::EventStream::Manager+0x57d28>
    0x27cfb30: add    rax,0x10
    0x27cfb34: mov    QWORD PTR [rbx],rax
    0x27cfb37: pop    rbx
    0x27cfb38: ret
    */
    throw "TODO: reconstruct 0x27cfb20";
}
// XP2 pending 0x27cf7a0
uint GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27cf7a0: push   rbx
    0x27cf7a1: sub    rsp,0x22b0
    0x27cf7a8: mov    rbx,rdi
    0x27cf7ab: mov    rdi,rsp
    0x27cf7ae: call   1eef480 <GameCore::Cache::PlayerDiplomacy::EventStream::Entry::Entry()@plt>
    0x27cf7b3: mov    rdi,rbx
    0x27cf7b6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27cf7bb: mov    DWORD PTR [rsp],eax
    0x27cf7be: mov    rdi,rbx
    0x27cf7c1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27cf7c6: lea    rsi,[rsp+0x8]
    0x27cf7cb: mov    rdi,rax
    0x27cf7ce: call   1ef50f0 <GameCore::Cache::Player::Diplomacy::Fill(GameCore::Player::Diplomacy const*, GameCore::PlayerDiplomacy::Reflection::Variants1&)@plt>
    0x27cf7d3: mov    rdi,rbx
    0x27cf7d6: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x27cf7db: lea    rsi,[rsp+0xd50]
    0x27cf7e3: mov    rdi,rax
    0x27cf7e6: call   1e0bd40 <GameCore::Cache::AI::Diplomatic::Fill(GameCore::AI::Diplomatic const*, GameCore::Cache::AI::Diplomatic::Values&)@plt>
    0x27cf7eb: lea    rdi,[rsp+0x1150]
    0x27cf7f3: mov    rsi,rsp
    0x27cf7f6: call   1fb0070 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerDiplomacy::EventStream::Entry const&)@plt>
    0x27cf7fb: lea    rdi,[rip+0x143398e]        # 3c03190 <GameCore::Cache::PlayerDiplomacy::EventStream::ms_aEventInstances>
    0x27cf802: lea    rsi,[rsp+0x1150]
    0x27cf80a: call   1f5af90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>&&)@plt>
    0x27cf80f: mov    ebx,eax
    0x27cf811: lea    rdi,[rsp+0x1150]
    0x27cf819: call   1e252c0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27cf81e: mov    rdi,rsp
    0x27cf821: call   1f4a8c0 <GameCore::Cache::PlayerDiplomacy::EventStream::Entry::~Entry()@plt>
    0x27cf826: mov    eax,ebx
    0x27cf828: add    rsp,0x22b0
    0x27cf82f: pop    rbx
    0x27cf830: ret
    0x27cf831: mov    rbx,rax
    0x27cf834: lea    rdi,[rsp+0x1150]
    0x27cf83c: call   1e252c0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27cf841: jmp    27cf848
    0x27cf843: jmp    27cf845
    0x27cf845: mov    rbx,rax
    0x27cf848: mov    rdi,rsp
    0x27cf84b: call   1f4a8c0 <GameCore::Cache::PlayerDiplomacy::EventStream::Entry::~Entry()@plt>
    0x27cf850: mov    rdi,rbx
    0x27cf853: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27cf7a0";
}
// XP2 pending 0x27cf860
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27cf860: push   r15
    0x27cf862: push   r14
    0x27cf864: push   rbx
    0x27cf865: mov    ebx,edi
    0x27cf867: lea    rdi,[rip+0x1433922]        # 3c03190 <GameCore::Cache::PlayerDiplomacy::EventStream::ms_aEventInstances>
    0x27cf86e: mov    esi,ebx
    0x27cf870: call   1f02dc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::is_element_valid(unsigned int) const@plt>
    0x27cf875: test   al,al
    0x27cf877: je     27cf8d1
    0x27cf879: lea    rdi,[rip+0x1433910]        # 3c03190 <GameCore::Cache::PlayerDiplomacy::EventStream::ms_aEventInstances>
    0x27cf880: mov    esi,ebx
    0x27cf882: call   1f194a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::operator[](unsigned int)@plt>
    0x27cf887: mov    r14,rax
    0x27cf88a: mov    edi,DWORD PTR [r14]
    0x27cf88d: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27cf892: mov    r15,rax
    0x27cf895: mov    rdi,r15
    0x27cf898: call   1e24ec0 <GameCore::Cache::Player::Instance::EditDiplomacy()@plt>
    0x27cf89d: mov    edx,0x1
    0x27cf8a2: mov    rdi,rax
    0x27cf8a5: mov    rsi,r14
    0x27cf8a8: call   1e16780 <GameCore::Cache::Player::Diplomacy::Update(GameCore::Cache::PlayerDiplomacy::EventStream::Entry const&, bool)@plt>
    0x27cf8ad: mov    rdi,r15
    0x27cf8b0: call   1f4c200 <GameCore::Cache::Player::Instance::EditDiplomaticAI()@plt>
    0x27cf8b5: mov    edx,0x1
    0x27cf8ba: mov    rdi,rax
    0x27cf8bd: mov    rsi,r14
    0x27cf8c0: call   1f36bb0 <GameCore::Cache::AI::Diplomatic::Update(GameCore::Cache::PlayerDiplomacy::EventStream::Entry const&, bool)@plt>
    0x27cf8c5: mov    edi,ebx
    0x27cf8c7: pop    rbx
    0x27cf8c8: pop    r14
    0x27cf8ca: pop    r15
    0x27cf8cc: jmp    1ee1a00 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27cf8d1: pop    rbx
    0x27cf8d2: pop    r14
    0x27cf8d4: pop    r15
    0x27cf8d6: ret
    */
    throw "TODO: reconstruct 0x27cf860";
}
// XP2 pending 0x27cf8e0
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27cf8e0: mov    eax,edi
    0x27cf8e2: lea    rdi,[rip+0x14338a7]        # 3c03190 <GameCore::Cache::PlayerDiplomacy::EventStream::ms_aEventInstances>
    0x27cf8e9: mov    esi,eax
    0x27cf8eb: jmp    1ef5460 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27cf8e0";
}
// XP2 pending 0x27cf8f0
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27cf8f0: lea    rdi,[rip+0x1433899]        # 3c03190 <GameCore::Cache::PlayerDiplomacy::EventStream::ms_aEventInstances>
    0x27cf8f7: jmp    1e9dc30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27cf8f0";
}
// XP2 pending 0x27cf400
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27cf400: push   rbx
    0x27cf401: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27cf406: lea    rdx,[rip+0x745a69]        # 2f14e76 <typeinfo name for GameCore::Cache::PlayerCulture::EventStream::Manager+0x36>
    0x27cf40d: mov    edi,0x8
    0x27cf412: mov    ecx,0x22
    0x27cf417: mov    r8d,0x33
    0x27cf41d: xor    r9d,r9d
    0x27cf420: mov    esi,eax
    0x27cf422: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27cf427: mov    rbx,rax
    0x27cf42a: mov    rdi,rbx
    0x27cf42d: call   1e884e0 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Manager()@plt>
    0x27cf432: mov    rdi,rbx
    0x27cf435: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27cf43a: lea    rdi,[rip+0x745a92]        # 2f14ed3 <typeinfo name for GameCore::Cache::PlayerCulture::EventStream::Manager+0x93>
    0x27cf441: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27cf446: pop    rbx
    0x27cf447: jmp    1e4a240 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27cf400";
}
// XP2 pending 0x27cf6d0
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27cf6d0: lea    rdi,[rip+0x1433ab9]        # 3c03190 <GameCore::Cache::PlayerDiplomacy::EventStream::ms_aEventInstances>
    0x27cf6d7: jmp    1f15e80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27cf6d0";
}
// XP2 pending 0x27cf9c0
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27cf9c0: push   rbp
    0x27cf9c1: push   r15
    0x27cf9c3: push   r14
    0x27cf9c5: push   rbx
    0x27cf9c6: push   rax
    0x27cf9c7: mov    ebp,esi
    0x27cf9c9: mov    ebx,edi
    0x27cf9cb: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27cf9d0: mov    rdi,rax
    0x27cf9d3: mov    esi,ebp
    0x27cf9d5: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27cf9da: test   al,al
    0x27cf9dc: je     27cfa3e
    0x27cf9de: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27cf9e3: mov    rdi,rax
    0x27cf9e6: mov    esi,ebp
    0x27cf9e8: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27cf9ed: test   al,al
    0x27cf9ef: je     27cfa3e
    0x27cf9f1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27cf9f6: mov    rdi,rax
    0x27cf9f9: mov    esi,ebp
    0x27cf9fb: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cfa00: xor    esi,esi
    0x27cfa02: mov    rdi,rax
    0x27cfa05: call   1e806c0 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27cfa0a: mov    ebp,eax
    0x27cfa0c: cmp    ebp,0xffffffff
    0x27cfa0f: je     27cfa3e
    0x27cfa11: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27cfa16: mov    r14,rax
    0x27cfa19: mov    rax,QWORD PTR [r14]
    0x27cfa1c: mov    r15,QWORD PTR [rax+0xb8]
    0x27cfa23: mov    rdi,rsp
    0x27cfa26: mov    esi,0x233209fd
    0x27cfa2b: mov    edx,ebp
    0x27cfa2d: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27cfa32: mov    rdx,QWORD PTR [rsp]
    0x27cfa36: mov    rdi,r14
    0x27cfa39: mov    esi,ebx
    0x27cfa3b: call   r15
    0x27cfa3e: add    rsp,0x8
    0x27cfa42: pop    rbx
    0x27cfa43: pop    r14
    0x27cfa45: pop    r15
    0x27cfa47: pop    rbp
    0x27cfa48: ret
    */
    throw "TODO: reconstruct 0x27cf9c0";
}
// XP2 pending 0x27cf6f0
const char * GameCore::Cache::PlayerDiplomacy::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27cf6f0: lea    rax,[rip+0x7457ed]        # 2f14ee4 <typeinfo name for GameCore::Cache::PlayerCulture::EventStream::Manager+0xa4>
    0x27cf6f7: ret
    */
    throw "TODO: reconstruct 0x27cf6f0";
}
// XP2 pending 0x27cf700
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27cf700: push   rbp
    0x27cf701: push   r14
    0x27cf703: push   rbx
    0x27cf704: sub    rsp,0x20
    0x27cf708: mov    rbx,rsi
    0x27cf70b: lea    r14,[rsp+0x8]
    0x27cf710: mov    rdi,r14
    0x27cf713: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27cf718: mov    rdi,rbx
    0x27cf71b: mov    rsi,r14
    0x27cf71e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27cf723: mov    rdi,rbx
    0x27cf726: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27cf72b: mov    DWORD PTR [rax],0x233209fd
    0x27cf731: lea    r14,[rip+0x1433a58]        # 3c03190 <GameCore::Cache::PlayerDiplomacy::EventStream::ms_aEventInstances>
    0x27cf738: mov    rdi,r14
    0x27cf73b: call   1efb380 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::size() const@plt>
    0x27cf740: mov    ebp,eax
    0x27cf742: mov    rdi,rbx
    0x27cf745: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27cf74a: mov    DWORD PTR [rax+0x4],ebp
    0x27cf74d: mov    rdi,r14
    0x27cf750: call   1ed1f60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::capacity() const@plt>
    0x27cf755: mov    ebp,eax
    0x27cf757: mov    rdi,rbx
    0x27cf75a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27cf75f: mov    DWORD PTR [rax+0x8],ebp
    0x27cf762: mov    rdi,r14
    0x27cf765: call   1e86b60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::entry_size() const@plt>
    0x27cf76a: mov    ebp,eax
    0x27cf76c: mov    rdi,rbx
    0x27cf76f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27cf774: mov    DWORD PTR [rax+0x14],ebp
    0x27cf777: mov    rdi,r14
    0x27cf77a: call   1f44da0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::max_allocated() const@plt>
    0x27cf77f: mov    ebp,eax
    0x27cf781: mov    rdi,rbx
    0x27cf784: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27cf789: mov    DWORD PTR [rax+0xc],ebp
    0x27cf78c: add    rsp,0x20
    0x27cf790: pop    rbx
    0x27cf791: pop    r14
    0x27cf793: pop    rbp
    0x27cf794: ret
    */
    throw "TODO: reconstruct 0x27cf700";
}
// XP2 pending 0x27cf450
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27cf450: push   r15
    0x27cf452: push   r14
    0x27cf454: push   r13
    0x27cf456: push   r12
    0x27cf458: push   rbx
    0x27cf459: sub    rsp,0x210
    0x27cf460: mov    rsi,QWORD PTR [rip+0x13417b1]        # 3b10c18 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnTurnBegin(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1341318>
    0x27cf467: lea    r14,[rsp+0x1f8]
    0x27cf46f: mov    rdi,r14
    0x27cf472: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cf477: mov    r12,QWORD PTR [rip+0x133814a]        # 3b075c8 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate(GameCore::Events::CacheEventData const&)+0x1337cb8>
    0x27cf47e: lea    rbx,[rsp+0x1e0]
    0x27cf486: mov    rdi,rbx
    0x27cf489: mov    rsi,r12
    0x27cf48c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cf491: mov    edi,0x21535587
    0x27cf496: mov    rsi,r14
    0x27cf499: mov    rdx,rbx
    0x27cf49c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cf4a1: mov    r14,QWORD PTR [rip+0x134e638]        # 3b1dae0 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyPairUpdated(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x134e1b0>
    0x27cf4a8: lea    r15,[rsp+0x1c8]
    0x27cf4b0: mov    rdi,r15
    0x27cf4b3: mov    rsi,r14
    0x27cf4b6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cf4bb: lea    rbx,[rsp+0x1b0]
    0x27cf4c3: mov    rdi,rbx
    0x27cf4c6: mov    rsi,r12
    0x27cf4c9: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cf4ce: mov    edi,0x133d411c
    0x27cf4d3: mov    rsi,r15
    0x27cf4d6: mov    rdx,rbx
    0x27cf4d9: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cf4de: lea    r15,[rsp+0x198]
    0x27cf4e6: mov    rdi,r15
    0x27cf4e9: mov    rsi,r14
    0x27cf4ec: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cf4f1: lea    rbx,[rsp+0x180]
    0x27cf4f9: mov    rdi,rbx
    0x27cf4fc: mov    rsi,r12
    0x27cf4ff: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cf504: mov    edi,0x9a285e8
    0x27cf509: mov    rsi,r15
    0x27cf50c: mov    rdx,rbx
    0x27cf50f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cf514: lea    r15,[rsp+0x168]
    0x27cf51c: mov    rdi,r15
    0x27cf51f: mov    rsi,r14
    0x27cf522: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cf527: lea    rbx,[rsp+0x150]
    0x27cf52f: mov    rdi,rbx
    0x27cf532: mov    rsi,r12
    0x27cf535: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cf53a: mov    edi,0x7dddaff1
    0x27cf53f: mov    rsi,r15
    0x27cf542: mov    rdx,rbx
    0x27cf545: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cf54a: lea    r15,[rsp+0x138]
    0x27cf552: mov    rdi,r15
    0x27cf555: mov    rsi,r14
    0x27cf558: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cf55d: lea    rbx,[rsp+0x120]
    0x27cf565: mov    rdi,rbx
    0x27cf568: mov    rsi,r12
    0x27cf56b: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cf570: mov    edi,0x41d2c9c0
    0x27cf575: mov    rsi,r15
    0x27cf578: mov    rdx,rbx
    0x27cf57b: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cf580: lea    r15,[rsp+0x108]
    0x27cf588: mov    rdi,r15
    0x27cf58b: mov    rsi,r14
    0x27cf58e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cf593: lea    rbx,[rsp+0xf0]
    0x27cf59b: mov    rdi,rbx
    0x27cf59e: mov    rsi,r12
    0x27cf5a1: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cf5a6: mov    edi,0x14410052
    0x27cf5ab: mov    rsi,r15
    0x27cf5ae: mov    rdx,rbx
    0x27cf5b1: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cf5b6: lea    r15,[rsp+0xd8]
    0x27cf5be: mov    rdi,r15
    0x27cf5c1: mov    rsi,r14
    0x27cf5c4: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cf5c9: lea    rbx,[rsp+0xc0]
    0x27cf5d1: mov    rdi,rbx
    0x27cf5d4: mov    rsi,r12
    0x27cf5d7: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cf5dc: mov    edi,0xeaa9d373
    0x27cf5e1: mov    rsi,r15
    0x27cf5e4: mov    rdx,rbx
    0x27cf5e7: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cf5ec: mov    r15,QWORD PTR [rip+0x133da9d]        # 3b0d090 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x133d740>
    0x27cf5f3: lea    r13,[rsp+0xa8]
    0x27cf5fb: mov    rdi,r13
    0x27cf5fe: mov    rsi,r15
    0x27cf601: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cf606: lea    rbx,[rsp+0x90]
    0x27cf60e: mov    rdi,rbx
    0x27cf611: mov    rsi,r12
    0x27cf614: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cf619: mov    edi,0x3b09d4be
    0x27cf61e: mov    rsi,r13
    0x27cf621: mov    rdx,rbx
    0x27cf624: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cf629: mov    rsi,QWORD PTR [rip+0x1349600]        # 3b18c30 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnAllPlayerDiplomacyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13492d0>
    0x27cf630: lea    r13,[rsp+0x78]
    0x27cf635: mov    rdi,r13
    0x27cf638: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cf63d: lea    rbx,[rsp+0x60]
    0x27cf642: mov    rdi,rbx
    0x27cf645: mov    rsi,r12
    0x27cf648: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cf64d: mov    edi,0x52e2805c
    0x27cf652: mov    rsi,r13
    0x27cf655: mov    rdx,rbx
    0x27cf658: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cf65d: lea    r13,[rsp+0x48]
    0x27cf662: mov    rdi,r13
    0x27cf665: mov    rsi,r15
    0x27cf668: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cf66d: lea    rbx,[rsp+0x30]
    0x27cf672: mov    rdi,rbx
    0x27cf675: mov    rsi,r12
    0x27cf678: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cf67d: mov    edi,0x8953f126
    0x27cf682: mov    rsi,r13
    0x27cf685: mov    rdx,rbx
    0x27cf688: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cf68d: lea    r15,[rsp+0x18]
    0x27cf692: mov    rdi,r15
    0x27cf695: mov    rsi,r14
    0x27cf698: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27cf69d: mov    rbx,rsp
    0x27cf6a0: mov    rdi,rbx
    0x27cf6a3: mov    rsi,r12
    0x27cf6a6: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27cf6ab: mov    edi,0x7989583f
    0x27cf6b0: mov    rsi,r15
    0x27cf6b3: mov    rdx,rbx
    0x27cf6b6: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27cf6bb: add    rsp,0x210
    0x27cf6c2: pop    rbx
    0x27cf6c3: pop    r12
    0x27cf6c5: pop    r13
    0x27cf6c7: pop    r14
    0x27cf6c9: pop    r15
    0x27cf6cb: ret
    */
    throw "TODO: reconstruct 0x27cf450";
}
// XP2 pending 0x27cf6e0
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27cf6e0: ret
    */
    throw "TODO: reconstruct 0x27cf6e0";
}
// XP2 pending 0x27cf900
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27cf900: jmp    1fb9290 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnAllPlayerDiplomacyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)@plt>
    */
    throw "TODO: reconstruct 0x27cf900";
}
// XP2 pending 0x27cf930
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyPairUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27cf930: push   rbp
    0x27cf931: push   rbx
    0x27cf932: push   rax
    0x27cf933: mov    rbx,rsi
    0x27cf936: mov    ebp,edi
    0x27cf938: mov    esi,DWORD PTR [rbx+0x50]
    0x27cf93b: call   1f4f410 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27cf940: mov    esi,DWORD PTR [rbx+0x54]
    0x27cf943: mov    edi,ebp
    0x27cf945: add    rsp,0x8
    0x27cf949: pop    rbx
    0x27cf94a: pop    rbp
    0x27cf94b: jmp    1f4f410 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27cf930";
}
// XP2 pending 0x27cf960
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnAllPlayerDiplomacyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27cf960: push   rbp
    0x27cf961: push   r14
    0x27cf963: push   rbx
    0x27cf964: mov    r14d,edi
    0x27cf967: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27cf96c: mov    rdi,rax
    0x27cf96f: call   1f63650 <GameCore::Cache::Player::Manager::GetAliveIDs() const@plt>
    0x27cf974: mov    rbp,rax
    0x27cf977: mov    rdi,rbp
    0x27cf97a: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27cf97f: mov    rbx,rax
    0x27cf982: mov    rdi,rbp
    0x27cf985: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27cf98a: mov    rbp,rax
    0x27cf98d: cmp    rbx,rbp
    0x27cf990: je     27cf9b3
    0x27cf992: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27cf9a0: mov    esi,DWORD PTR [rbx]
    0x27cf9a2: mov    edi,r14d
    0x27cf9a5: call   1f4f410 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27cf9aa: add    rbx,0x4
    0x27cf9ae: cmp    rbp,rbx
    0x27cf9b1: jne    27cf9a0
    0x27cf9b3: pop    rbx
    0x27cf9b4: pop    r14
    0x27cf9b6: pop    rbp
    0x27cf9b7: ret
    */
    throw "TODO: reconstruct 0x27cf960";
}
// XP2 pending 0x27cfa50
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacySessionUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27cfa50: push   rbp
    0x27cfa51: push   rbx
    0x27cfa52: push   rax
    0x27cfa53: mov    ebp,edi
    0x27cfa55: mov    edi,DWORD PTR [rsi+0x50]
    0x27cfa58: call   1f3c830 <GameCore::Cache::Diplomacy::Manager::FindClosedSession(unsigned int)@plt>
    0x27cfa5d: mov    rbx,rax
    0x27cfa60: test   rbx,rbx
    0x27cfa63: je     27cfa8d
    0x27cfa65: mov    rdi,rbx
    0x27cfa68: call   1f72a00 <GameCore::Diplomacy::Session::Instance::GetFromPlayer() const@plt>
    0x27cfa6d: mov    edi,ebp
    0x27cfa6f: mov    esi,eax
    0x27cfa71: call   1f4f410 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27cfa76: mov    rdi,rbx
    0x27cfa79: call   1e6f920 <GameCore::Diplomacy::Session::Instance::GetToPlayer() const@plt>
    0x27cfa7e: mov    edi,ebp
    0x27cfa80: mov    esi,eax
    0x27cfa82: add    rsp,0x8
    0x27cfa86: pop    rbx
    0x27cfa87: pop    rbp
    0x27cfa88: jmp    1f4f410 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27cfa8d: add    rsp,0x8
    0x27cfa91: pop    rbx
    0x27cfa92: pop    rbp
    0x27cfa93: ret
    */
    throw "TODO: reconstruct 0x27cfa50";
}
// XP2 pending 0x27cf950
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27cf950: mov    esi,DWORD PTR [rsi+0x50]
    0x27cf953: jmp    1f4f410 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27cf950";
}
// XP2 pending 0x27cf910
void GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27cf910: cmp    DWORD PTR [rdi+0x8],0x233209fd
    0x27cf917: jne    27cf921
    0x27cf919: mov    edi,DWORD PTR [rdi+0xc]
    0x27cf91c: jmp    1ee1c80 <GameCore::Cache::PlayerDiplomacy::EventStream::Manager::Process(unsigned int)@plt>
    0x27cf921: ret
    */
    throw "TODO: reconstruct 0x27cf910";
}
#endif // XP2 scaffold
