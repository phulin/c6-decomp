
#if 0 // XP2 scaffold
// GameCore::Cache::PlayerReligion::EventStream::Entry
// XP2 pending 0x27e6ae0
GameCore::Cache::PlayerReligion::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x27e6ae0: push   r15
    0x27e6ae2: push   r14
    0x27e6ae4: push   rbx
    0x27e6ae5: sub    rsp,0x10
    0x27e6ae9: mov    rbx,rdi
    0x27e6aec: lea    rdi,[rbx+0x8]
    0x27e6af0: call   1e56fb0 <GameCore::PlayerReligion::Reflection::Variants1::Variants1()@plt>
    0x27e6af5: add    rbx,0x38
    0x27e6af9: lea    r14,[rsp+0x8]
    0x27e6afe: xor    esi,esi
    0x27e6b00: mov    rdi,r14
    0x27e6b03: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27e6b08: mov    r15,rsp
    0x27e6b0b: xor    esi,esi
    0x27e6b0d: mov    rdi,r15
    0x27e6b10: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27e6b15: mov    esi,0x1
    0x27e6b1a: mov    rdi,rbx
    0x27e6b1d: mov    rdx,r14
    0x27e6b20: mov    rcx,r15
    0x27e6b23: call   1fa8c80 <GameAttribute::GameAttribute(bool, FixedPointT<8u>, FixedPointT<8u>)@plt>
    0x27e6b28: add    rsp,0x10
    0x27e6b2c: pop    rbx
    0x27e6b2d: pop    r14
    0x27e6b2f: pop    r15
    0x27e6b31: ret
    */
    throw "TODO: reconstruct 0x27e6ae0";
}
// XP2 pending 0x27e74f0
GameCore::Cache::PlayerReligion::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x27e74f0: add    rdi,0x38
    0x27e74f4: jmp    1e5eba0 <GameAttribute::~GameAttribute()@plt>
    */
    throw "TODO: reconstruct 0x27e74f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerReligion::EventStream::Manager
// XP2 pending 0x27e6550
GameCore::Cache::PlayerReligion::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27e6550: push   rbx
    0x27e6551: mov    rbx,rdi
    0x27e6554: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27e6559: mov    rax,QWORD PTR [rip+0x1321400]        # 3b07960 <vtable for GameCore::Cache::PlayerReligion::EventStream::Manager+0x4f740>
    0x27e6560: add    rax,0x10
    0x27e6564: mov    QWORD PTR [rbx],rax
    0x27e6567: pop    rbx
    0x27e6568: ret
    */
    throw "TODO: reconstruct 0x27e6550";
}
// XP2 pending 0x27e61f0
uint GameCore::Cache::PlayerReligion::EventStream::Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27e61f0: push   rbp
    0x27e61f1: push   r15
    0x27e61f3: push   r14
    0x27e61f5: push   rbx
    0x27e61f6: sub    rsp,0x68
    0x27e61fa: mov    rbp,rdi
    0x27e61fd: lea    rbx,[rip+0x141d264]        # 3c03468 <GameCore::Cache::PlayerReligion::EventStream::ms_aEventInstances>
    0x27e6204: mov    rdi,rbx
    0x27e6207: call   1e275b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::Alloc()@plt>
    0x27e620c: mov    r14d,eax
    0x27e620f: mov    rdi,rbx
    0x27e6212: mov    esi,r14d
    0x27e6215: call   1e9a230 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::operator[](unsigned int)@plt>
    0x27e621a: mov    rbx,rax
    0x27e621d: mov    rdi,rbp
    0x27e6220: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x27e6225: mov    r15,rax
    0x27e6228: mov    rdi,rbp
    0x27e622b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27e6230: mov    DWORD PTR [rbx],eax
    0x27e6232: lea    rbp,[rsp+0x8]
    0x27e6237: mov    edx,0x1
    0x27e623c: mov    rdi,rbp
    0x27e623f: mov    rsi,r15
    0x27e6242: call   1e0cd50 <GameCore::Player::Religion::CalculateFaithYield(bool) const@plt>
    0x27e6247: lea    rdi,[rbx+0x38]
    0x27e624b: mov    rsi,rbp
    0x27e624e: call   1e98aa0 <GameAttribute::operator=(GameAttribute&&)@plt>
    0x27e6253: lea    rdi,[rsp+0x8]
    0x27e6258: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27e625d: add    rbx,0x8
    0x27e6261: mov    rdi,r15
    0x27e6264: mov    rsi,rbx
    0x27e6267: call   1e57030 <GameCore::Cache::Player::Religion::Fill(GameCore::Player::Religion const*, GameCore::PlayerReligion::Reflection::Variants1*)@plt>
    0x27e626c: mov    eax,r14d
    0x27e626f: add    rsp,0x68
    0x27e6273: pop    rbx
    0x27e6274: pop    r14
    0x27e6276: pop    r15
    0x27e6278: pop    rbp
    0x27e6279: ret
    0x27e627a: mov    rbx,rax
    0x27e627d: lea    rdi,[rsp+0x8]
    0x27e6282: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27e6287: mov    rdi,rbx
    0x27e628a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27e61f0";
}
// XP2 pending 0x27e6290
void GameCore::Cache::PlayerReligion::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x27e6290: push   r14
    0x27e6292: push   rbx
    0x27e6293: push   rax
    0x27e6294: mov    ebx,edi
    0x27e6296: lea    rdi,[rip+0x141d1cb]        # 3c03468 <GameCore::Cache::PlayerReligion::EventStream::ms_aEventInstances>
    0x27e629d: mov    esi,ebx
    0x27e629f: call   1e44030 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::is_element_valid(unsigned int) const@plt>
    0x27e62a4: test   al,al
    0x27e62a6: je     27e62e7
    0x27e62a8: lea    rdi,[rip+0x141d1b9]        # 3c03468 <GameCore::Cache::PlayerReligion::EventStream::ms_aEventInstances>
    0x27e62af: mov    esi,ebx
    0x27e62b1: call   1e9a230 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::operator[](unsigned int)@plt>
    0x27e62b6: mov    r14,rax
    0x27e62b9: mov    edi,DWORD PTR [r14]
    0x27e62bc: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27e62c1: mov    rdi,rax
    0x27e62c4: call   1f670a0 <GameCore::Cache::Player::Instance::EditReligion()@plt>
    0x27e62c9: mov    edx,0x1
    0x27e62ce: mov    rdi,rax
    0x27e62d1: mov    rsi,r14
    0x27e62d4: call   1e08a60 <GameCore::Cache::Player::Religion::Update(GameCore::Cache::PlayerReligion::EventStream::Entry const&, bool)@plt>
    0x27e62d9: mov    edi,ebx
    0x27e62db: add    rsp,0x8
    0x27e62df: pop    rbx
    0x27e62e0: pop    r14
    0x27e62e2: jmp    1eb8060 <GameCore::Cache::PlayerReligion::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27e62e7: add    rsp,0x8
    0x27e62eb: pop    rbx
    0x27e62ec: pop    r14
    0x27e62ee: ret
    */
    throw "TODO: reconstruct 0x27e6290";
}
// XP2 pending 0x27e62f0
void GameCore::Cache::PlayerReligion::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x27e62f0: mov    eax,edi
    0x27e62f2: lea    rdi,[rip+0x141d16f]        # 3c03468 <GameCore::Cache::PlayerReligion::EventStream::ms_aEventInstances>
    0x27e62f9: mov    esi,eax
    0x27e62fb: jmp    1ec1540 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27e62f0";
}
// XP2 pending 0x27e6300
void GameCore::Cache::PlayerReligion::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27e6300: lea    rdi,[rip+0x141d161]        # 3c03468 <GameCore::Cache::PlayerReligion::EventStream::ms_aEventInstances>
    0x27e6307: jmp    1ebc370 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27e6300";
}
// XP2 pending 0x27e5b20
void GameCore::Cache::PlayerReligion::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27e5b20: push   rbx
    0x27e5b21: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27e5b26: lea    rdx,[rip+0x72f8ca]        # 2f153f7 <typeinfo name for GameCore::Cache::PlayerInfluence::EventStream::Manager+0xd7>
    0x27e5b2d: mov    edi,0x8
    0x27e5b32: mov    ecx,0x20
    0x27e5b37: mov    r8d,0x33
    0x27e5b3d: xor    r9d,r9d
    0x27e5b40: mov    esi,eax
    0x27e5b42: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27e5b47: mov    rbx,rax
    0x27e5b4a: mov    rdi,rbx
    0x27e5b4d: call   1e1a910 <GameCore::Cache::PlayerReligion::EventStream::Manager::Manager()@plt>
    0x27e5b52: mov    rdi,rbx
    0x27e5b55: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27e5b5a: lea    rdi,[rip+0x72f8f2]        # 2f15453 <typeinfo name for GameCore::Cache::PlayerInfluence::EventStream::Manager+0x133>
    0x27e5b61: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27e5b66: pop    rbx
    0x27e5b67: jmp    1ee51d0 <GameCore::Cache::PlayerReligion::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27e5b20";
}
// XP2 pending 0x27e6120
void GameCore::Cache::PlayerReligion::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27e6120: lea    rdi,[rip+0x141d341]        # 3c03468 <GameCore::Cache::PlayerReligion::EventStream::ms_aEventInstances>
    0x27e6127: jmp    1e1df50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27e6120";
}
// XP2 pending 0x27e6460
void GameCore::Cache::PlayerReligion::EventStream::Manager::PublishReligionCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27e6460: push   rbp
    0x27e6461: push   r15
    0x27e6463: push   r14
    0x27e6465: push   rbx
    0x27e6466: push   rax
    0x27e6467: mov    ebp,esi
    0x27e6469: mov    r14d,edi
    0x27e646c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e6471: mov    rdi,rax
    0x27e6474: mov    esi,ebp
    0x27e6476: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e647b: test   al,al
    0x27e647d: je     27e64c0
    0x27e647f: mov    edi,ebp
    0x27e6481: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e6486: xor    esi,esi
    0x27e6488: mov    rdi,rax
    0x27e648b: call   1e18010 <GameCore::Cache::PlayerReligion::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27e6490: mov    ebp,eax
    0x27e6492: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27e6497: mov    rbx,rax
    0x27e649a: mov    rax,QWORD PTR [rbx]
    0x27e649d: mov    r15,QWORD PTR [rax+0xb8]
    0x27e64a4: mov    rdi,rsp
    0x27e64a7: mov    esi,0x8618ce6
    0x27e64ac: mov    edx,ebp
    0x27e64ae: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27e64b3: mov    rdx,QWORD PTR [rsp]
    0x27e64b7: mov    rdi,rbx
    0x27e64ba: mov    esi,r14d
    0x27e64bd: call   r15
    0x27e64c0: add    rsp,0x8
    0x27e64c4: pop    rbx
    0x27e64c5: pop    r14
    0x27e64c7: pop    r15
    0x27e64c9: pop    rbp
    0x27e64ca: ret
    */
    throw "TODO: reconstruct 0x27e6460";
}
// XP2 pending 0x27e6140
const char * GameCore::Cache::PlayerReligion::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27e6140: lea    rax,[rip+0x72a10e]        # 2f10255 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x295>
    0x27e6147: ret
    */
    throw "TODO: reconstruct 0x27e6140";
}
// XP2 pending 0x27e6150
void GameCore::Cache::PlayerReligion::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27e6150: push   rbp
    0x27e6151: push   r14
    0x27e6153: push   rbx
    0x27e6154: sub    rsp,0x20
    0x27e6158: mov    rbx,rsi
    0x27e615b: lea    r14,[rsp+0x8]
    0x27e6160: mov    rdi,r14
    0x27e6163: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27e6168: mov    rdi,rbx
    0x27e616b: mov    rsi,r14
    0x27e616e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27e6173: mov    rdi,rbx
    0x27e6176: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e617b: mov    DWORD PTR [rax],0x8618ce6
    0x27e6181: lea    r14,[rip+0x141d2e0]        # 3c03468 <GameCore::Cache::PlayerReligion::EventStream::ms_aEventInstances>
    0x27e6188: mov    rdi,r14
    0x27e618b: call   1e63480 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::size() const@plt>
    0x27e6190: mov    ebp,eax
    0x27e6192: mov    rdi,rbx
    0x27e6195: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e619a: mov    DWORD PTR [rax+0x4],ebp
    0x27e619d: mov    rdi,r14
    0x27e61a0: call   1ebf810 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::capacity() const@plt>
    0x27e61a5: mov    ebp,eax
    0x27e61a7: mov    rdi,rbx
    0x27e61aa: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e61af: mov    DWORD PTR [rax+0x8],ebp
    0x27e61b2: mov    rdi,r14
    0x27e61b5: call   1eb49b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::entry_size() const@plt>
    0x27e61ba: mov    ebp,eax
    0x27e61bc: mov    rdi,rbx
    0x27e61bf: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e61c4: mov    DWORD PTR [rax+0x14],ebp
    0x27e61c7: mov    rdi,r14
    0x27e61ca: call   1f64320 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::max_allocated() const@plt>
    0x27e61cf: mov    ebp,eax
    0x27e61d1: mov    rdi,rbx
    0x27e61d4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27e61d9: mov    DWORD PTR [rax+0xc],ebp
    0x27e61dc: add    rsp,0x20
    0x27e61e0: pop    rbx
    0x27e61e1: pop    r14
    0x27e61e3: pop    rbp
    0x27e61e4: ret
    */
    throw "TODO: reconstruct 0x27e6150";
}
// XP2 pending 0x27e5b70
void GameCore::Cache::PlayerReligion::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27e5b70: push   r15
    0x27e5b72: push   r14
    0x27e5b74: push   r13
    0x27e5b76: push   r12
    0x27e5b78: push   rbx
    0x27e5b79: sub    rsp,0x4e0
    0x27e5b80: mov    r14,QWORD PTR [rip+0x1329a19]        # 3b0f5a0 <GameCore::Cache::PlayerReligion::EventStream::Manager::OnFaithChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1329290>
    0x27e5b87: lea    r12,[rsp+0x4c8]
    0x27e5b8f: mov    rdi,r12
    0x27e5b92: mov    rsi,r14
    0x27e5b95: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5b9a: mov    r15,QWORD PTR [rip+0x132de77]        # 3b13a18 <GameCore::Cache::PlayerReligion::EventStream::Manager::OnPlayerReligionCacheUpdate(GameCore::Events::CacheEventData const&)+0x132d6c8>
    0x27e5ba1: lea    rbx,[rsp+0x4b0]
    0x27e5ba9: mov    rdi,rbx
    0x27e5bac: mov    rsi,r15
    0x27e5baf: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5bb4: mov    edi,0xb3495127
    0x27e5bb9: mov    rsi,r12
    0x27e5bbc: mov    rdx,rbx
    0x27e5bbf: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5bc4: lea    r12,[rsp+0x498]
    0x27e5bcc: mov    rdi,r12
    0x27e5bcf: mov    rsi,r14
    0x27e5bd2: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5bd7: lea    rbx,[rsp+0x480]
    0x27e5bdf: mov    rdi,rbx
    0x27e5be2: mov    rsi,r15
    0x27e5be5: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5bea: mov    edi,0x565abe26
    0x27e5bef: mov    rsi,r12
    0x27e5bf2: mov    rdx,rbx
    0x27e5bf5: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5bfa: lea    r12,[rsp+0x468]
    0x27e5c02: mov    rdi,r12
    0x27e5c05: mov    rsi,r14
    0x27e5c08: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5c0d: lea    rbx,[rsp+0x450]
    0x27e5c15: mov    rdi,rbx
    0x27e5c18: mov    rsi,r15
    0x27e5c1b: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5c20: mov    edi,0x314df199
    0x27e5c25: mov    rsi,r12
    0x27e5c28: mov    rdx,rbx
    0x27e5c2b: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5c30: lea    r12,[rsp+0x438]
    0x27e5c38: mov    rdi,r12
    0x27e5c3b: mov    rsi,r14
    0x27e5c3e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5c43: lea    rbx,[rsp+0x420]
    0x27e5c4b: mov    rdi,rbx
    0x27e5c4e: mov    rsi,r15
    0x27e5c51: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5c56: mov    edi,0x486d648e
    0x27e5c5b: mov    rsi,r12
    0x27e5c5e: mov    rdx,rbx
    0x27e5c61: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5c66: lea    r12,[rsp+0x408]
    0x27e5c6e: mov    rdi,r12
    0x27e5c71: mov    rsi,r14
    0x27e5c74: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5c79: lea    rbx,[rsp+0x3f0]
    0x27e5c81: mov    rdi,rbx
    0x27e5c84: mov    rsi,r15
    0x27e5c87: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5c8c: mov    edi,0x90fb33e4
    0x27e5c91: mov    rsi,r12
    0x27e5c94: mov    rdx,rbx
    0x27e5c97: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5c9c: lea    r12,[rsp+0x3d8]
    0x27e5ca4: mov    rdi,r12
    0x27e5ca7: mov    rsi,r14
    0x27e5caa: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5caf: lea    rbx,[rsp+0x3c0]
    0x27e5cb7: mov    rdi,rbx
    0x27e5cba: mov    rsi,r15
    0x27e5cbd: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5cc2: mov    edi,0x862d3681
    0x27e5cc7: mov    rsi,r12
    0x27e5cca: mov    rdx,rbx
    0x27e5ccd: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5cd2: lea    r12,[rsp+0x3a8]
    0x27e5cda: mov    rdi,r12
    0x27e5cdd: mov    rsi,r14
    0x27e5ce0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5ce5: lea    rbx,[rsp+0x390]
    0x27e5ced: mov    rdi,rbx
    0x27e5cf0: mov    rsi,r15
    0x27e5cf3: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5cf8: mov    edi,0x77838837
    0x27e5cfd: mov    rsi,r12
    0x27e5d00: mov    rdx,rbx
    0x27e5d03: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5d08: lea    r12,[rsp+0x378]
    0x27e5d10: mov    rdi,r12
    0x27e5d13: mov    rsi,r14
    0x27e5d16: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5d1b: lea    rbx,[rsp+0x360]
    0x27e5d23: mov    rdi,rbx
    0x27e5d26: mov    rsi,r15
    0x27e5d29: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5d2e: mov    edi,0x44855c91
    0x27e5d33: mov    rsi,r12
    0x27e5d36: mov    rdx,rbx
    0x27e5d39: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5d3e: lea    r12,[rsp+0x348]
    0x27e5d46: mov    rdi,r12
    0x27e5d49: mov    rsi,r14
    0x27e5d4c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5d51: lea    rbx,[rsp+0x330]
    0x27e5d59: mov    rdi,rbx
    0x27e5d5c: mov    rsi,r15
    0x27e5d5f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5d64: mov    edi,0xd127ff37
    0x27e5d69: mov    rsi,r12
    0x27e5d6c: mov    rdx,rbx
    0x27e5d6f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5d74: lea    r12,[rsp+0x318]
    0x27e5d7c: mov    rdi,r12
    0x27e5d7f: mov    rsi,r14
    0x27e5d82: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5d87: lea    rbx,[rsp+0x300]
    0x27e5d8f: mov    rdi,rbx
    0x27e5d92: mov    rsi,r15
    0x27e5d95: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5d9a: mov    edi,0xd559f80d
    0x27e5d9f: mov    rsi,r12
    0x27e5da2: mov    rdx,rbx
    0x27e5da5: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5daa: mov    rsi,QWORD PTR [rip+0x1338ecf]        # 3b1ec80 <GameCore::Cache::PlayerReligion::EventStream::Manager::OnDistrictChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1338910>
    0x27e5db1: lea    r12,[rsp+0x2e8]
    0x27e5db9: mov    rdi,r12
    0x27e5dbc: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5dc1: lea    rbx,[rsp+0x2d0]
    0x27e5dc9: mov    rdi,rbx
    0x27e5dcc: mov    rsi,r15
    0x27e5dcf: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5dd4: mov    edi,0xc3183902
    0x27e5dd9: mov    rsi,r12
    0x27e5ddc: mov    rdx,rbx
    0x27e5ddf: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5de4: mov    rsi,QWORD PTR [rip+0x133adcd]        # 3b20bb8 <GameCore::Cache::PlayerReligion::EventStream::Manager::OnFaithChangedByUnit(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x133a828>
    0x27e5deb: lea    r12,[rsp+0x2b8]
    0x27e5df3: mov    rdi,r12
    0x27e5df6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5dfb: lea    rbx,[rsp+0x2a0]
    0x27e5e03: mov    rdi,rbx
    0x27e5e06: mov    rsi,r15
    0x27e5e09: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5e0e: mov    edi,0x981a9186
    0x27e5e13: mov    rsi,r12
    0x27e5e16: mov    rdx,rbx
    0x27e5e19: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5e1e: mov    r12,QWORD PTR [rip+0x132f813]        # 3b15638 <GameCore::Cache::PlayerReligion::EventStream::Manager::OnFaithChangedByCity(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x132f268>
    0x27e5e25: lea    r13,[rsp+0x288]
    0x27e5e2d: mov    rdi,r13
    0x27e5e30: mov    rsi,r12
    0x27e5e33: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5e38: lea    rbx,[rsp+0x270]
    0x27e5e40: mov    rdi,rbx
    0x27e5e43: mov    rsi,r15
    0x27e5e46: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5e4b: mov    edi,0x2b1ba0f8
    0x27e5e50: mov    rsi,r13
    0x27e5e53: mov    rdx,rbx
    0x27e5e56: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5e5b: lea    r13,[rsp+0x258]
    0x27e5e63: mov    rdi,r13
    0x27e5e66: mov    rsi,r12
    0x27e5e69: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5e6e: lea    rbx,[rsp+0x240]
    0x27e5e76: mov    rdi,rbx
    0x27e5e79: mov    rsi,r15
    0x27e5e7c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5e81: mov    edi,0x53f22816
    0x27e5e86: mov    rsi,r13
    0x27e5e89: mov    rdx,rbx
    0x27e5e8c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5e91: lea    r13,[rsp+0x228]
    0x27e5e99: mov    rdi,r13
    0x27e5e9c: mov    rsi,r12
    0x27e5e9f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5ea4: lea    rbx,[rsp+0x210]
    0x27e5eac: mov    rdi,rbx
    0x27e5eaf: mov    rsi,r15
    0x27e5eb2: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5eb7: mov    edi,0x10419f1f
    0x27e5ebc: mov    rsi,r13
    0x27e5ebf: mov    rdx,rbx
    0x27e5ec2: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5ec7: lea    r13,[rsp+0x1f8]
    0x27e5ecf: mov    rdi,r13
    0x27e5ed2: mov    rsi,r12
    0x27e5ed5: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5eda: lea    rbx,[rsp+0x1e0]
    0x27e5ee2: mov    rdi,rbx
    0x27e5ee5: mov    rsi,r15
    0x27e5ee8: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5eed: mov    edi,0xe808a01e
    0x27e5ef2: mov    rsi,r13
    0x27e5ef5: mov    rdx,rbx
    0x27e5ef8: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5efd: lea    r13,[rsp+0x1c8]
    0x27e5f05: mov    rdi,r13
    0x27e5f08: mov    rsi,r12
    0x27e5f0b: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5f10: lea    rbx,[rsp+0x1b0]
    0x27e5f18: mov    rdi,rbx
    0x27e5f1b: mov    rsi,r15
    0x27e5f1e: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5f23: mov    edi,0xc2f385c0
    0x27e5f28: mov    rsi,r13
    0x27e5f2b: mov    rdx,rbx
    0x27e5f2e: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5f33: lea    r13,[rsp+0x198]
    0x27e5f3b: mov    rdi,r13
    0x27e5f3e: mov    rsi,r12
    0x27e5f41: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5f46: lea    rbx,[rsp+0x180]
    0x27e5f4e: mov    rdi,rbx
    0x27e5f51: mov    rsi,r15
    0x27e5f54: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5f59: mov    edi,0x418bc436
    0x27e5f5e: mov    rsi,r13
    0x27e5f61: mov    rdx,rbx
    0x27e5f64: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5f69: lea    r13,[rsp+0x168]
    0x27e5f71: mov    rdi,r13
    0x27e5f74: mov    rsi,r12
    0x27e5f77: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5f7c: lea    rbx,[rsp+0x150]
    0x27e5f84: mov    rdi,rbx
    0x27e5f87: mov    rsi,r15
    0x27e5f8a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5f8f: mov    edi,0xef1e2348
    0x27e5f94: mov    rsi,r13
    0x27e5f97: mov    rdx,rbx
    0x27e5f9a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5f9f: lea    r13,[rsp+0x138]
    0x27e5fa7: mov    rdi,r13
    0x27e5faa: mov    rsi,r12
    0x27e5fad: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5fb2: lea    rbx,[rsp+0x120]
    0x27e5fba: mov    rdi,rbx
    0x27e5fbd: mov    rsi,r15
    0x27e5fc0: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5fc5: mov    edi,0xe05ec908
    0x27e5fca: mov    rsi,r13
    0x27e5fcd: mov    rdx,rbx
    0x27e5fd0: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e5fd5: lea    r13,[rsp+0x108]
    0x27e5fdd: mov    rdi,r13
    0x27e5fe0: mov    rsi,r12
    0x27e5fe3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e5fe8: lea    rbx,[rsp+0xf0]
    0x27e5ff0: mov    rdi,rbx
    0x27e5ff3: mov    rsi,r15
    0x27e5ff6: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e5ffb: mov    edi,0xe66012a7
    0x27e6000: mov    rsi,r13
    0x27e6003: mov    rdx,rbx
    0x27e6006: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e600b: mov    rsi,QWORD PTR [rip+0x133567e]        # 3b1b690 <GameCore::Cache::PlayerReligion::EventStream::Manager::OnGoodyHutReward(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1335270>
    0x27e6012: lea    r12,[rsp+0xd8]
    0x27e601a: mov    rdi,r12
    0x27e601d: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e6022: lea    rbx,[rsp+0xc0]
    0x27e602a: mov    rdi,rbx
    0x27e602d: mov    rsi,r15
    0x27e6030: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e6035: mov    edi,0xc08fc0f9
    0x27e603a: mov    rsi,r12
    0x27e603d: mov    rdx,rbx
    0x27e6040: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e6045: lea    r12,[rsp+0xa8]
    0x27e604d: mov    rdi,r12
    0x27e6050: mov    rsi,r14
    0x27e6053: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e6058: lea    rbx,[rsp+0x90]
    0x27e6060: mov    rdi,rbx
    0x27e6063: mov    rsi,r15
    0x27e6066: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e606b: mov    edi,0xd35e571d
    0x27e6070: mov    rsi,r12
    0x27e6073: mov    rdx,rbx
    0x27e6076: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e607b: lea    r12,[rsp+0x78]
    0x27e6080: mov    rdi,r12
    0x27e6083: mov    rsi,r14
    0x27e6086: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e608b: lea    rbx,[rsp+0x60]
    0x27e6090: mov    rdi,rbx
    0x27e6093: mov    rsi,r15
    0x27e6096: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e609b: mov    edi,0x6e63a083
    0x27e60a0: mov    rsi,r12
    0x27e60a3: mov    rdx,rbx
    0x27e60a6: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e60ab: lea    r12,[rsp+0x48]
    0x27e60b0: mov    rdi,r12
    0x27e60b3: mov    rsi,r14
    0x27e60b6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e60bb: lea    rbx,[rsp+0x30]
    0x27e60c0: mov    rdi,rbx
    0x27e60c3: mov    rsi,r15
    0x27e60c6: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e60cb: mov    edi,0xf16721cf
    0x27e60d0: mov    rsi,r12
    0x27e60d3: mov    rdx,rbx
    0x27e60d6: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e60db: lea    r12,[rsp+0x18]
    0x27e60e0: mov    rdi,r12
    0x27e60e3: mov    rsi,r14
    0x27e60e6: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27e60eb: mov    rbx,rsp
    0x27e60ee: mov    rdi,rbx
    0x27e60f1: mov    rsi,r15
    0x27e60f4: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27e60f9: mov    edi,0x8953f126
    0x27e60fe: mov    rsi,r12
    0x27e6101: mov    rdx,rbx
    0x27e6104: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27e6109: add    rsp,0x4e0
    0x27e6110: pop    rbx
    0x27e6111: pop    r12
    0x27e6113: pop    r13
    0x27e6115: pop    r14
    0x27e6117: pop    r15
    0x27e6119: ret
    */
    throw "TODO: reconstruct 0x27e5b70";
}
// XP2 pending 0x27e6130
void GameCore::Cache::PlayerReligion::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27e6130: ret
    */
    throw "TODO: reconstruct 0x27e6130";
}
// XP2 pending 0x27e6310
void GameCore::Cache::PlayerReligion::EventStream::Manager::OnFaithChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27e6310: push   r14
    0x27e6312: push   rbx
    0x27e6313: push   rax
    0x27e6314: mov    r14,rsi
    0x27e6317: mov    ebx,edi
    0x27e6319: mov    edi,0xe05ec908
    0x27e631e: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27e6323: test   al,al
    0x27e6325: jne    27e6335
    0x27e6327: mov    edi,0xd559f80d
    0x27e632c: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27e6331: test   al,al
    0x27e6333: je     27e633d
    0x27e6335: add    rsp,0x8
    0x27e6339: pop    rbx
    0x27e633a: pop    r14
    0x27e633c: ret
    0x27e633d: mov    esi,DWORD PTR [r14+0x50]
    0x27e6341: mov    edi,ebx
    0x27e6343: add    rsp,0x8
    0x27e6347: pop    rbx
    0x27e6348: pop    r14
    0x27e634a: jmp    1fb0d30 <GameCore::Cache::PlayerReligion::EventStream::Manager::PublishReligionCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27e6310";
}
// XP2 pending 0x27e63d0
void GameCore::Cache::PlayerReligion::EventStream::Manager::OnFaithChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27e63d0: push   rbp
    0x27e63d1: push   rbx
    0x27e63d2: push   rax
    0x27e63d3: mov    rbx,rsi
    0x27e63d6: mov    ebp,edi
    0x27e63d8: mov    edi,0xe05ec908
    0x27e63dd: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27e63e2: test   al,al
    0x27e63e4: jne    27e63f4
    0x27e63e6: mov    edi,0xd559f80d
    0x27e63eb: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27e63f0: test   al,al
    0x27e63f2: je     27e63fb
    0x27e63f4: add    rsp,0x8
    0x27e63f8: pop    rbx
    0x27e63f9: pop    rbp
    0x27e63fa: ret
    0x27e63fb: add    rbx,0x18
    0x27e63ff: mov    rdi,rbx
    0x27e6402: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27e6407: mov    edi,ebp
    0x27e6409: mov    esi,eax
    0x27e640b: add    rsp,0x8
    0x27e640f: pop    rbx
    0x27e6410: pop    rbp
    0x27e6411: jmp    1fb0d30 <GameCore::Cache::PlayerReligion::EventStream::Manager::PublishReligionCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27e63d0";
}
// XP2 pending 0x27e6390
void GameCore::Cache::PlayerReligion::EventStream::Manager::OnFaithChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27e6390: push   rbp
    0x27e6391: push   rbx
    0x27e6392: push   rax
    0x27e6393: mov    rbx,rsi
    0x27e6396: mov    ebp,edi
    0x27e6398: mov    edi,0xe05ec908
    0x27e639d: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27e63a2: test   al,al
    0x27e63a4: je     27e63ad
    0x27e63a6: add    rsp,0x8
    0x27e63aa: pop    rbx
    0x27e63ab: pop    rbp
    0x27e63ac: ret
    0x27e63ad: add    rbx,0x8
    0x27e63b1: mov    rdi,rbx
    0x27e63b4: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27e63b9: mov    edi,ebp
    0x27e63bb: mov    esi,eax
    0x27e63bd: add    rsp,0x8
    0x27e63c1: pop    rbx
    0x27e63c2: pop    rbp
    0x27e63c3: jmp    1fb0d30 <GameCore::Cache::PlayerReligion::EventStream::Manager::PublishReligionCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27e6390";
}
// XP2 pending 0x27e6420
void GameCore::Cache::PlayerReligion::EventStream::Manager::OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27e6420: push   rbp
    0x27e6421: push   rbx
    0x27e6422: push   rax
    0x27e6423: mov    rbx,rsi
    0x27e6426: mov    ebp,edi
    0x27e6428: lea    rdi,[rbx+0x8]
    0x27e642c: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27e6431: cmp    eax,0xffffffff
    0x27e6434: jne    27e6447
    0x27e6436: add    rbx,0x18
    0x27e643a: mov    rdi,rbx
    0x27e643d: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27e6442: cmp    eax,0xffffffff
    0x27e6445: je     27e6456
    0x27e6447: mov    edi,ebp
    0x27e6449: mov    esi,eax
    0x27e644b: add    rsp,0x8
    0x27e644f: pop    rbx
    0x27e6450: pop    rbp
    0x27e6451: jmp    1fb0d30 <GameCore::Cache::PlayerReligion::EventStream::Manager::PublishReligionCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x27e6456: add    rsp,0x8
    0x27e645a: pop    rbx
    0x27e645b: pop    rbp
    0x27e645c: ret
    */
    throw "TODO: reconstruct 0x27e6420";
}
// XP2 pending 0x27e6370
void GameCore::Cache::PlayerReligion::EventStream::Manager::OnDistrictChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27e6370: push   rbx
    0x27e6371: mov    ebx,edi
    0x27e6373: lea    rdi,[rsi+0x28]
    0x27e6377: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x27e637c: mov    edi,ebx
    0x27e637e: mov    esi,eax
    0x27e6380: pop    rbx
    0x27e6381: jmp    1fb0d30 <GameCore::Cache::PlayerReligion::EventStream::Manager::PublishReligionCacheUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27e6370";
}
// XP2 pending 0x27e6350
void GameCore::Cache::PlayerReligion::EventStream::Manager::OnPlayerReligionCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27e6350: cmp    DWORD PTR [rdi+0x8],0x8618ce6
    0x27e6357: jne    27e6361
    0x27e6359: mov    edi,DWORD PTR [rdi+0xc]
    0x27e635c: jmp    1e6e670 <GameCore::Cache::PlayerReligion::EventStream::Manager::Process(unsigned int)@plt>
    0x27e6361: ret
    */
    throw "TODO: reconstruct 0x27e6350";
}
#endif // XP2 scaffold
