
#if 0 // XP2 scaffold
// GameCore::Cache::AiGrandStrategic::EventStream::Entry
// XP2 pending 0x2707460
GameCore::Cache::AiGrandStrategic::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x2707460: add    rdi,0x8
    0x2707464: jmp    1ee21f0 <GameCore::Cache::AI::GrandStrategic::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2707460";
}
// XP2 pending 0x2707e20
GameCore::Cache::AiGrandStrategic::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x2707e20: add    rdi,0x8
    0x2707e24: jmp    1fa9ff0 <GameCore::Cache::AI::GrandStrategic::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2707e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::AiGrandStrategic::EventStream::Manager
// XP2 pending 0x2706d80
GameCore::Cache::AiGrandStrategic::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x2706d80: push   rbx
    0x2706d81: mov    rbx,rdi
    0x2706d84: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x2706d89: mov    rax,QWORD PTR [rip+0x141ae48]        # 3b21bd8 <vtable for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0x6d308>
    0x2706d90: add    rax,0x10
    0x2706d94: mov    QWORD PTR [rbx],rax
    0x2706d97: pop    rbx
    0x2706d98: ret
    */
    throw "TODO: reconstruct 0x2706d80";
}
// XP2 pending 0x2706b50
uint GameCore::Cache::AiGrandStrategic::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x2706b50: push   rbp
    0x2706b51: push   r15
    0x2706b53: push   r14
    0x2706b55: push   r13
    0x2706b57: push   r12
    0x2706b59: push   rbx
    0x2706b5a: push   rax
    0x2706b5b: mov    rbp,rdi
    0x2706b5e: lea    rbx,[rip+0x14faedb]        # 3c01a40 <GameCore::Cache::AiGrandStrategic::EventStream::ms_aEventInstances>
    0x2706b65: mov    rdi,rbx
    0x2706b68: call   1f17900 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::Alloc()@plt>
    0x2706b6d: mov    r14d,eax
    0x2706b70: mov    rdi,rbx
    0x2706b73: mov    esi,r14d
    0x2706b76: call   1f0db40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::operator[](unsigned int)@plt>
    0x2706b7b: mov    rbx,rax
    0x2706b7e: mov    rdi,rbp
    0x2706b81: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x2706b86: mov    r15,rax
    0x2706b89: mov    rdi,rbp
    0x2706b8c: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2706b91: mov    r12,rax
    0x2706b94: mov    rdi,rbp
    0x2706b97: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x2706b9c: mov    r13,rax
    0x2706b9f: mov    rdi,rbp
    0x2706ba2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2706ba7: mov    DWORD PTR [rbx],eax
    0x2706ba9: add    rbx,0x8
    0x2706bad: mov    rdi,r15
    0x2706bb0: mov    rsi,rbx
    0x2706bb3: call   1f9eae0 <GameCore::Cache::AI::GrandStrategic::Fill(GameCore::AI::CultureAi const*, GameCore::Cache::AI::GrandStrategic::Values&)@plt>
    0x2706bb8: mov    rdi,r12
    0x2706bbb: mov    rsi,rbx
    0x2706bbe: call   1f84200 <GameCore::Cache::AI::GrandStrategic::Fill(GameCore::AI::GrandStrategic const*, GameCore::Cache::AI::GrandStrategic::Values&)@plt>
    0x2706bc3: mov    rdi,r13
    0x2706bc6: mov    rsi,rbx
    0x2706bc9: call   1e8a000 <GameCore::Cache::AI::GrandStrategic::Fill(GameCore::AI::Research const*, GameCore::Cache::AI::GrandStrategic::Values&)@plt>
    0x2706bce: mov    eax,r14d
    0x2706bd1: add    rsp,0x8
    0x2706bd5: pop    rbx
    0x2706bd6: pop    r12
    0x2706bd8: pop    r13
    0x2706bda: pop    r14
    0x2706bdc: pop    r15
    0x2706bde: pop    rbp
    0x2706bdf: ret
    */
    throw "TODO: reconstruct 0x2706b50";
}
// XP2 pending 0x2706be0
void GameCore::Cache::AiGrandStrategic::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x2706be0: push   r14
    0x2706be2: push   rbx
    0x2706be3: push   rax
    0x2706be4: mov    ebx,edi
    0x2706be6: lea    rdi,[rip+0x14fae53]        # 3c01a40 <GameCore::Cache::AiGrandStrategic::EventStream::ms_aEventInstances>
    0x2706bed: mov    esi,ebx
    0x2706bef: call   1f0a6e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::is_element_valid(unsigned int) const@plt>
    0x2706bf4: test   al,al
    0x2706bf6: je     2706c37
    0x2706bf8: lea    rdi,[rip+0x14fae41]        # 3c01a40 <GameCore::Cache::AiGrandStrategic::EventStream::ms_aEventInstances>
    0x2706bff: mov    esi,ebx
    0x2706c01: call   1f0db40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::operator[](unsigned int)@plt>
    0x2706c06: mov    r14,rax
    0x2706c09: mov    edi,DWORD PTR [r14]
    0x2706c0c: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2706c11: mov    rdi,rax
    0x2706c14: call   1f7a9b0 <GameCore::Cache::Player::Instance::EditGrandStrategicAI()@plt>
    0x2706c19: mov    edx,0x1
    0x2706c1e: mov    rdi,rax
    0x2706c21: mov    rsi,r14
    0x2706c24: call   1f7a080 <GameCore::Cache::AI::GrandStrategic::Update(GameCore::Cache::AiGrandStrategic::EventStream::Entry const&, bool)@plt>
    0x2706c29: mov    edi,ebx
    0x2706c2b: add    rsp,0x8
    0x2706c2f: pop    rbx
    0x2706c30: pop    r14
    0x2706c32: jmp    1fab2d0 <GameCore::Cache::AiGrandStrategic::EventStream::Manager::Destroy(unsigned int)@plt>
    0x2706c37: add    rsp,0x8
    0x2706c3b: pop    rbx
    0x2706c3c: pop    r14
    0x2706c3e: ret
    */
    throw "TODO: reconstruct 0x2706be0";
}
// XP2 pending 0x2706c40
void GameCore::Cache::AiGrandStrategic::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x2706c40: mov    eax,edi
    0x2706c42: lea    rdi,[rip+0x14fadf7]        # 3c01a40 <GameCore::Cache::AiGrandStrategic::EventStream::ms_aEventInstances>
    0x2706c49: mov    esi,eax
    0x2706c4b: jmp    1f60f00 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2706c40";
}
// XP2 pending 0x2706c50
void GameCore::Cache::AiGrandStrategic::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x2706c50: lea    rdi,[rip+0x14fade9]        # 3c01a40 <GameCore::Cache::AiGrandStrategic::EventStream::ms_aEventInstances>
    0x2706c57: jmp    1e6bc60 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2706c50";
}
// XP2 pending 0x27069a0
void GameCore::Cache::AiGrandStrategic::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27069a0: push   rbx
    0x27069a1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27069a6: lea    rdx,[rip+0x801027]        # 2f079d4 <typeinfo name for GameCore::City::Commands::XP2::Purchase+0x334>
    0x27069ad: mov    edi,0x8
    0x27069b2: mov    ecx,0x22
    0x27069b7: mov    r8d,0x33
    0x27069bd: xor    r9d,r9d
    0x27069c0: mov    esi,eax
    0x27069c2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27069c7: mov    rbx,rax
    0x27069ca: mov    rdi,rbx
    0x27069cd: call   1f4d9b0 <GameCore::Cache::AiGrandStrategic::EventStream::Manager::Manager()@plt>
    0x27069d2: mov    rdi,rbx
    0x27069d5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27069da: lea    rdi,[rip+0x801051]        # 2f07a32 <typeinfo name for GameCore::City::Commands::XP2::Purchase+0x392>
    0x27069e1: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27069e6: pop    rbx
    0x27069e7: jmp    1e563f0 <GameCore::Cache::AiGrandStrategic::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27069a0";
}
// XP2 pending 0x2706a80
void GameCore::Cache::AiGrandStrategic::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x2706a80: lea    rdi,[rip+0x14fafb9]        # 3c01a40 <GameCore::Cache::AiGrandStrategic::EventStream::ms_aEventInstances>
    0x2706a87: jmp    1ecb2f0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x2706a80";
}
// XP2 pending 0x2706aa0
const char * GameCore::Cache::AiGrandStrategic::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x2706aa0: lea    rax,[rip+0x800f9e]        # 2f07a45 <typeinfo name for GameCore::City::Commands::XP2::Purchase+0x3a5>
    0x2706aa7: ret
    */
    throw "TODO: reconstruct 0x2706aa0";
}
// XP2 pending 0x2706ab0
void GameCore::Cache::AiGrandStrategic::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x2706ab0: push   rbp
    0x2706ab1: push   r14
    0x2706ab3: push   rbx
    0x2706ab4: sub    rsp,0x20
    0x2706ab8: mov    rbx,rsi
    0x2706abb: lea    r14,[rsp+0x8]
    0x2706ac0: mov    rdi,r14
    0x2706ac3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x2706ac8: mov    rdi,rbx
    0x2706acb: mov    rsi,r14
    0x2706ace: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x2706ad3: mov    rdi,rbx
    0x2706ad6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2706adb: mov    DWORD PTR [rax],0x873f4784
    0x2706ae1: lea    r14,[rip+0x14faf58]        # 3c01a40 <GameCore::Cache::AiGrandStrategic::EventStream::ms_aEventInstances>
    0x2706ae8: mov    rdi,r14
    0x2706aeb: call   1dffbe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::size() const@plt>
    0x2706af0: mov    ebp,eax
    0x2706af2: mov    rdi,rbx
    0x2706af5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2706afa: mov    DWORD PTR [rax+0x4],ebp
    0x2706afd: mov    rdi,r14
    0x2706b00: call   1e1fab0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::capacity() const@plt>
    0x2706b05: mov    ebp,eax
    0x2706b07: mov    rdi,rbx
    0x2706b0a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2706b0f: mov    DWORD PTR [rax+0x8],ebp
    0x2706b12: mov    rdi,r14
    0x2706b15: call   1f708b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::entry_size() const@plt>
    0x2706b1a: mov    ebp,eax
    0x2706b1c: mov    rdi,rbx
    0x2706b1f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2706b24: mov    DWORD PTR [rax+0x14],ebp
    0x2706b27: mov    rdi,r14
    0x2706b2a: call   1ef8180 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::max_allocated() const@plt>
    0x2706b2f: mov    ebp,eax
    0x2706b31: mov    rdi,rbx
    0x2706b34: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2706b39: mov    DWORD PTR [rax+0xc],ebp
    0x2706b3c: add    rsp,0x20
    0x2706b40: pop    rbx
    0x2706b41: pop    r14
    0x2706b43: pop    rbp
    0x2706b44: ret
    */
    throw "TODO: reconstruct 0x2706ab0";
}
// XP2 pending 0x2706c90
void GameCore::Cache::AiGrandStrategic::EventStream::Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2706c90: push   rbp
    0x2706c91: push   r15
    0x2706c93: push   r14
    0x2706c95: push   rbx
    0x2706c96: push   rax
    0x2706c97: mov    ebp,esi
    0x2706c99: mov    r14d,edi
    0x2706c9c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2706ca1: mov    rdi,rax
    0x2706ca4: mov    esi,ebp
    0x2706ca6: call   1f767c0 <GameCore::Player::Manager::EditValidPlayer(GameCore::PlayerTypes)@plt>
    0x2706cab: test   rax,rax
    0x2706cae: je     2706cef
    0x2706cb0: xor    esi,esi
    0x2706cb2: mov    rdi,rax
    0x2706cb5: call   1e853b0 <GameCore::Cache::AiGrandStrategic::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x2706cba: mov    ebp,eax
    0x2706cbc: cmp    ebp,0xffffffff
    0x2706cbf: je     2706cef
    0x2706cc1: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2706cc6: mov    rbx,rax
    0x2706cc9: mov    rax,QWORD PTR [rbx]
    0x2706ccc: mov    r15,QWORD PTR [rax+0xb8]
    0x2706cd3: mov    rdi,rsp
    0x2706cd6: mov    esi,0x873f4784
    0x2706cdb: mov    edx,ebp
    0x2706cdd: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x2706ce2: mov    rdx,QWORD PTR [rsp]
    0x2706ce6: mov    rdi,rbx
    0x2706ce9: mov    esi,r14d
    0x2706cec: call   r15
    0x2706cef: add    rsp,0x8
    0x2706cf3: pop    rbx
    0x2706cf4: pop    r14
    0x2706cf6: pop    r15
    0x2706cf8: pop    rbp
    0x2706cf9: ret
    */
    throw "TODO: reconstruct 0x2706c90";
}
// XP2 pending 0x27069f0
void GameCore::Cache::AiGrandStrategic::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27069f0: push   r15
    0x27069f2: push   r14
    0x27069f4: push   r12
    0x27069f6: push   rbx
    0x27069f7: sub    rsp,0x68
    0x27069fb: mov    r14,QWORD PTR [rip+0x140f446]        # 3b15e48 <GameCore::Cache::AiGrandStrategic::EventStream::Manager::OnAiUpdated(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x140f1e8>
    0x2706a02: lea    r12,[rsp+0x50]
    0x2706a07: mov    rdi,r12
    0x2706a0a: mov    rsi,r14
    0x2706a0d: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2706a12: mov    r15,QWORD PTR [rip+0x141081f]        # 3b17238 <GameCore::Cache::AiGrandStrategic::EventStream::Manager::OnPlayerCacheUpdate(GameCore::Events::CacheEventData const&)+0x14105c8>
    0x2706a19: lea    rbx,[rsp+0x38]
    0x2706a1e: mov    rdi,rbx
    0x2706a21: mov    rsi,r15
    0x2706a24: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2706a29: mov    edi,0x80f1366d
    0x2706a2e: mov    rsi,r12
    0x2706a31: mov    rdx,rbx
    0x2706a34: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2706a39: lea    r12,[rsp+0x20]
    0x2706a3e: mov    rdi,r12
    0x2706a41: mov    rsi,r14
    0x2706a44: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2706a49: lea    rbx,[rsp+0x8]
    0x2706a4e: mov    rdi,rbx
    0x2706a51: mov    rsi,r15
    0x2706a54: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2706a59: mov    edi,0x48062f97
    0x2706a5e: mov    rsi,r12
    0x2706a61: mov    rdx,rbx
    0x2706a64: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2706a69: add    rsp,0x68
    0x2706a6d: pop    rbx
    0x2706a6e: pop    r12
    0x2706a70: pop    r14
    0x2706a72: pop    r15
    0x2706a74: ret
    */
    throw "TODO: reconstruct 0x27069f0";
}
// XP2 pending 0x2706a90
void GameCore::Cache::AiGrandStrategic::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x2706a90: ret
    */
    throw "TODO: reconstruct 0x2706a90";
}
// XP2 pending 0x2706c60
void GameCore::Cache::AiGrandStrategic::EventStream::Manager::OnAiUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2706c60: mov    esi,DWORD PTR [rsi+0x50]
    0x2706c63: jmp    1e80890 <GameCore::Cache::AiGrandStrategic::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2706c60";
}
// XP2 pending 0x2706c70
void GameCore::Cache::AiGrandStrategic::EventStream::Manager::OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2706c70: cmp    DWORD PTR [rdi+0x8],0x873f4784
    0x2706c77: jne    2706c81
    0x2706c79: mov    edi,DWORD PTR [rdi+0xc]
    0x2706c7c: jmp    1fa5760 <GameCore::Cache::AiGrandStrategic::EventStream::Manager::Process(unsigned int)@plt>
    0x2706c81: ret
    */
    throw "TODO: reconstruct 0x2706c70";
}
#endif // XP2 scaffold
