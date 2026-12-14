#include "xp2/GameCore/Cache/PlayerAi/EventStream/Manager.hpp"

namespace xp2::GameCore::Cache::PlayerAi::EventStream {

// XP2 pending 0x27c66a0
void Manager::Initialize() {
    /* XP2 assembly
    0x27c66a0: push   rbx
    0x27c66a1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27c66a6: lea    rdx,[rip+0x74e659]        # 2f14d06 <typeinfo name for GameCore::Cache::ObjectPairing::EventStream::Manager+0x36>
    0x27c66ad: mov    edi,0x8
    0x27c66b2: mov    ecx,0x23
    0x27c66b7: mov    r8d,0x33
    0x27c66bd: xor    r9d,r9d
    0x27c66c0: mov    esi,eax
    0x27c66c2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27c66c7: mov    rbx,rax
    0x27c66ca: mov    rdi,rbx
    0x27c66cd: call   1f5c770 <GameCore::Cache::PlayerAi::EventStream::Manager::Manager()@plt>
    0x27c66d2: mov    rdi,rbx
    0x27c66d5: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27c66da: lea    rdi,[rip+0x74e67b]        # 2f14d5c <typeinfo name for GameCore::Cache::ObjectPairing::EventStream::Manager+0x8c>
    0x27c66e1: pop    rbx
    0x27c66e2: jmp    1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    */
    xp2::unimplemented(0x27c66a0);
}

// XP2 pending 0x27c66f0
void Manager::RegisterEvents() {
    /* XP2 assembly
    0x27c66f0: ret
    */
    xp2::unimplemented(0x27c66f0);
}

// XP2 pending 0x27c6700
void Manager::Uninitialize() {
    /* XP2 assembly
    0x27c6700: lea    rdi,[rip+0x143c9e9]        # 3c030f0 <GameCore::Cache::PlayerAi::EventStream::ms_aEventInstances>
    0x27c6707: jmp    1f00330 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::destroy()@plt>
    */
    xp2::unimplemented(0x27c6700);
}

// XP2 pending 0x27c6710
void Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27c6710: ret
    */
    xp2::unimplemented(0x27c6710);
}

// XP2 pending 0x27c6720
const char * Manager::GetName() const {
    /* XP2 assembly
    0x27c6720: lea    rax,[rip+0x74e63f]        # 2f14d66 <typeinfo name for GameCore::Cache::ObjectPairing::EventStream::Manager+0x96>
    0x27c6727: ret
    */
    xp2::unimplemented(0x27c6720);
}

// XP2 pending 0x27c6730
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27c6730: push   rbp
    0x27c6731: push   r14
    0x27c6733: push   rbx
    0x27c6734: sub    rsp,0x20
    0x27c6738: mov    rbx,rsi
    0x27c673b: lea    r14,[rsp+0x8]
    0x27c6740: mov    rdi,r14
    0x27c6743: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27c6748: mov    rdi,rbx
    0x27c674b: mov    rsi,r14
    0x27c674e: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27c6753: mov    rdi,rbx
    0x27c6756: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27c675b: mov    DWORD PTR [rax],0xacfea49a
    0x27c6761: lea    r14,[rip+0x143c988]        # 3c030f0 <GameCore::Cache::PlayerAi::EventStream::ms_aEventInstances>
    0x27c6768: mov    rdi,r14
    0x27c676b: call   1e1ec40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::size() const@plt>
    0x27c6770: mov    ebp,eax
    0x27c6772: mov    rdi,rbx
    0x27c6775: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27c677a: mov    DWORD PTR [rax+0x4],ebp
    0x27c677d: mov    rdi,r14
    0x27c6780: call   1e70250 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::capacity() const@plt>
    0x27c6785: mov    ebp,eax
    0x27c6787: mov    rdi,rbx
    0x27c678a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27c678f: mov    DWORD PTR [rax+0x8],ebp
    0x27c6792: mov    rdi,r14
    0x27c6795: call   1f938d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::entry_size() const@plt>
    0x27c679a: mov    ebp,eax
    0x27c679c: mov    rdi,rbx
    0x27c679f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27c67a4: mov    DWORD PTR [rax+0x14],ebp
    0x27c67a7: mov    rdi,r14
    0x27c67aa: call   1f999c0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::max_allocated() const@plt>
    0x27c67af: mov    ebp,eax
    0x27c67b1: mov    rdi,rbx
    0x27c67b4: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27c67b9: mov    DWORD PTR [rax+0xc],ebp
    0x27c67bc: add    rsp,0x20
    0x27c67c0: pop    rbx
    0x27c67c1: pop    r14
    0x27c67c3: pop    rbp
    0x27c67c4: ret
    */
    xp2::unimplemented(0x27c6730);
}

// XP2 pending 0x27c67d0
unsigned int Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    /* XP2 assembly
    0x27c67d0: push   rbp
    0x27c67d1: push   r15
    0x27c67d3: push   r14
    0x27c67d5: push   r13
    0x27c67d7: push   r12
    0x27c67d9: push   rbx
    0x27c67da: sub    rsp,0x1b8
    0x27c67e1: mov    rbx,rdi
    0x27c67e4: lea    rdi,[rsp+0x18]
    0x27c67e9: call   1e25ed0 <GameCore::Cache::PlayerAi::EventStream::Entry::Entry()@plt>
    0x27c67ee: mov    rdi,rbx
    0x27c67f1: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x27c67f6: mov    rdi,rax
    0x27c67f9: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x27c67fe: lea    r15,[rsp+0xc8]
    0x27c6806: mov    esi,eax
    0x27c6808: mov    rdi,r15
    0x27c680b: call   1ec5220 <Types::Vector<GameCore::Cache::AI::CityBuild::Values, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x27c6810: mov    rdi,rbx
    0x27c6813: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x27c6818: mov    rdi,rax
    0x27c681b: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x27c6820: lea    r14,[rsp+0xb0]
    0x27c6828: mov    esi,eax
    0x27c682a: mov    rdi,r14
    0x27c682d: call   1e239d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x27c6832: mov    rdi,rbx
    0x27c6835: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27c683a: mov    DWORD PTR [rsp+0x18],eax
    0x27c683e: mov    rdi,rbx
    0x27c6841: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x27c6846: mov    rbx,rax
    0x27c6849: mov    rdi,rbx
    0x27c684c: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x27c6851: mov    QWORD PTR [rsp+0xe0],rax
    0x27c6859: mov    rdi,rbx
    0x27c685c: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x27c6861: mov    QWORD PTR [rsp+0x10],rax
    0x27c6866: lea    rdi,[rsp+0xe0]
    0x27c686e: lea    rsi,[rsp+0x10]
    0x27c6873: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c6878: test   al,al
    0x27c687a: je     27c68fb
    0x27c687c: lea    rbx,[rsp+0xe0]
    0x27c6884: lea    r12,[rsp+0xc]
    0x27c6889: lea    r13,[rsp+0x10]
    0x27c688e: xchg   ax,ax
    0x27c6890: mov    rdi,rbx
    0x27c6893: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x27c6898: mov    rbp,rax
    0x27c689b: mov    rdi,r15
    0x27c689e: call   1f604d0 <Types::Vector<GameCore::Cache::AI::CityBuild::Values, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x27c68a3: mov    rdi,rbp
    0x27c68a6: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x27c68ab: mov    DWORD PTR [rsp+0xc],eax
    0x27c68af: mov    rdi,r14
    0x27c68b2: mov    rsi,r12
    0x27c68b5: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x27c68ba: mov    rdi,rbp
    0x27c68bd: call   1e4fe50 <GameCore::City::Instance::HasCityBuildAI() const@plt>
    0x27c68c2: test   al,al
    0x27c68c4: je     27c68e4
    0x27c68c6: mov    rdi,rbp
    0x27c68c9: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x27c68ce: mov    rbp,rax
    0x27c68d1: mov    rdi,r15
    0x27c68d4: call   1ed69b0 <Types::Vector<GameCore::Cache::AI::CityBuild::Values, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x27c68d9: mov    rdi,rbp
    0x27c68dc: mov    rsi,rax
    0x27c68df: call   1ee6f50 <GameCore::Cache::AI::CityBuild::Fill(GameCore::AI::CityBuild const*, GameCore::Cache::AI::CityBuild::Values&)@plt>
    0x27c68e4: mov    rdi,rbx
    0x27c68e7: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x27c68ec: mov    rdi,rbx
    0x27c68ef: mov    rsi,r13
    0x27c68f2: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27c68f7: test   al,al
    0x27c68f9: jne    27c6890
    0x27c68fb: lea    rdi,[rsp+0xe0]
    0x27c6903: lea    rsi,[rsp+0x18]
    0x27c6908: call   1e72680 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerAi::EventStream::Entry const&)@plt>
    0x27c690d: lea    rdi,[rip+0x143c7dc]        # 3c030f0 <GameCore::Cache::PlayerAi::EventStream::ms_aEventInstances>
    0x27c6914: lea    rsi,[rsp+0xe0]
    0x27c691c: call   1f51a50 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>&&)@plt>
    0x27c6921: mov    ebx,eax
    0x27c6923: lea    rdi,[rsp+0xe0]
    0x27c692b: call   1ec1cf0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27c6930: lea    rdi,[rsp+0x18]
    0x27c6935: call   1f38e10 <GameCore::Cache::PlayerAi::EventStream::Entry::~Entry()@plt>
    0x27c693a: mov    eax,ebx
    0x27c693c: add    rsp,0x1b8
    0x27c6943: pop    rbx
    0x27c6944: pop    r12
    0x27c6946: pop    r13
    0x27c6948: pop    r14
    0x27c694a: pop    r15
    0x27c694c: pop    rbp
    0x27c694d: ret
    0x27c694e: mov    rbx,rax
    0x27c6951: lea    rdi,[rsp+0xe0]
    0x27c6959: call   1ec1cf0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27c695e: jmp    27c696d
    0x27c6960: jmp    27c696a
    0x27c6962: jmp    27c696a
    0x27c6964: jmp    27c696a
    0x27c6966: jmp    27c696a
    0x27c6968: jmp    27c696a
    0x27c696a: mov    rbx,rax
    0x27c696d: lea    rdi,[rsp+0x18]
    0x27c6972: call   1f38e10 <GameCore::Cache::PlayerAi::EventStream::Entry::~Entry()@plt>
    0x27c6977: mov    rdi,rbx
    0x27c697a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27c67d0);
}

// XP2 pending 0x27c6980
void Manager::Process(unsigned int uiID) {
    /* XP2 assembly
    0x27c6980: push   rbp
    0x27c6981: push   r14
    0x27c6983: push   rbx
    0x27c6984: sub    rsp,0x10
    0x27c6988: mov    r14d,edi
    0x27c698b: lea    rdi,[rip+0x143c75e]        # 3c030f0 <GameCore::Cache::PlayerAi::EventStream::ms_aEventInstances>
    0x27c6992: mov    esi,r14d
    0x27c6995: call   1fa4140 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::is_element_valid(unsigned int) const@plt>
    0x27c699a: test   al,al
    0x27c699c: je     27c6a27
    0x27c69a2: lea    rdi,[rip+0x143c747]        # 3c030f0 <GameCore::Cache::PlayerAi::EventStream::ms_aEventInstances>
    0x27c69a9: mov    esi,r14d
    0x27c69ac: call   1e11d90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::operator[](unsigned int)@plt>
    0x27c69b1: mov    edi,DWORD PTR [rax]
    0x27c69b3: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27c69b8: mov    rdi,rax
    0x27c69bb: call   1e3e210 <GameCore::Cache::Player::Instance::EditCities()@plt>
    0x27c69c0: mov    rbx,rax
    0x27c69c3: mov    rdi,rbx
    0x27c69c6: call   1e003d0 <GameCore::Cache::Player::Cities::begin()@plt>
    0x27c69cb: mov    QWORD PTR [rsp+0x8],rax
    0x27c69d0: mov    rdi,rbx
    0x27c69d3: call   1f8d6b0 <GameCore::Cache::Player::Cities::end()@plt>
    0x27c69d8: mov    QWORD PTR [rsp],rax
    0x27c69dc: lea    rdi,[rsp+0x8]
    0x27c69e1: mov    rsi,rsp
    0x27c69e4: call   1fb4e70 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::iterator::operator!=(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x27c69e9: test   al,al
    0x27c69eb: je     27c6a1f
    0x27c69ed: lea    rbx,[rsp+0x8]
    0x27c69f2: mov    rbp,rsp
    0x27c69f5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c6a00: mov    rdi,rbx
    0x27c6a03: call   1e11590 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x27c6a08: mov    rdi,rbx
    0x27c6a0b: call   1ef0090 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x27c6a10: mov    rdi,rbx
    0x27c6a13: mov    rsi,rbp
    0x27c6a16: call   1fb4e70 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::iterator::operator!=(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x27c6a1b: test   al,al
    0x27c6a1d: jne    27c6a00
    0x27c6a1f: mov    edi,r14d
    0x27c6a22: call   1e1ca50 <GameCore::Cache::PlayerAi::EventStream::Manager::Destroy(unsigned int)@plt>
    0x27c6a27: add    rsp,0x10
    0x27c6a2b: pop    rbx
    0x27c6a2c: pop    r14
    0x27c6a2e: pop    rbp
    0x27c6a2f: ret
    */
    xp2::unimplemented(0x27c6980);
}

// XP2 pending 0x27c6a30
void Manager::Destroy(unsigned int uiID) {
    /* XP2 assembly
    0x27c6a30: mov    eax,edi
    0x27c6a32: lea    rdi,[rip+0x143c6b7]        # 3c030f0 <GameCore::Cache::PlayerAi::EventStream::ms_aEventInstances>
    0x27c6a39: mov    esi,eax
    0x27c6a3b: jmp    1f3cb70 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>&, unsigned int)@plt>
    */
    xp2::unimplemented(0x27c6a30);
}

// XP2 pending 0x27c6a40
void Manager::Clear() {
    /* XP2 assembly
    0x27c6a40: lea    rdi,[rip+0x143c6a9]        # 3c030f0 <GameCore::Cache::PlayerAi::EventStream::ms_aEventInstances>
    0x27c6a47: jmp    1f90fc0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::clear()@plt>
    */
    xp2::unimplemented(0x27c6a40);
}

// XP2 pending 0x27c6a50
void Manager::PublishUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27c6a50: push   rbp
    0x27c6a51: push   r15
    0x27c6a53: push   r14
    0x27c6a55: push   rbx
    0x27c6a56: push   rax
    0x27c6a57: mov    ebp,esi
    0x27c6a59: mov    r14d,edi
    0x27c6a5c: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27c6a61: mov    rdi,rax
    0x27c6a64: mov    esi,ebp
    0x27c6a66: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27c6a6b: test   al,al
    0x27c6a6d: je     27c6ab5
    0x27c6a6f: mov    edi,ebp
    0x27c6a71: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27c6a76: xor    esi,esi
    0x27c6a78: mov    rdi,rax
    0x27c6a7b: call   1f95f00 <GameCore::Cache::PlayerAi::EventStream::Manager::Add(GameCore::Player::Instance const*, bool)@plt>
    0x27c6a80: mov    ebp,eax
    0x27c6a82: cmp    ebp,0xffffffff
    0x27c6a85: je     27c6ab5
    0x27c6a87: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27c6a8c: mov    rbx,rax
    0x27c6a8f: mov    rax,QWORD PTR [rbx]
    0x27c6a92: mov    r15,QWORD PTR [rax+0xb8]
    0x27c6a99: mov    rdi,rsp
    0x27c6a9c: mov    esi,0xacfea49a
    0x27c6aa1: mov    edx,ebp
    0x27c6aa3: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27c6aa8: mov    rdx,QWORD PTR [rsp]
    0x27c6aac: mov    rdi,rbx
    0x27c6aaf: mov    esi,r14d
    0x27c6ab2: call   r15
    0x27c6ab5: add    rsp,0x8
    0x27c6ab9: pop    rbx
    0x27c6aba: pop    r14
    0x27c6abc: pop    r15
    0x27c6abe: pop    rbp
    0x27c6abf: ret
    */
    xp2::unimplemented(0x27c6a50);
}

// XP2 pending 0x27c6ac0
void Manager::OnAiAdvisorUpdated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap) {
    /* XP2 assembly
    0x27c6ac0: mov    esi,DWORD PTR [rsi+0x50]
    0x27c6ac3: jmp    1ec2640 <GameCore::Cache::PlayerAi::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x27c6ac0);
}

// XP2 pending 0x27c6ad0
void Manager::OnAiAdvisorCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27c6ad0: cmp    DWORD PTR [rdi+0x8],0xacfea49a
    0x27c6ad7: jne    27c6ae1
    0x27c6ad9: mov    edi,DWORD PTR [rdi+0xc]
    0x27c6adc: jmp    1e7fc50 <GameCore::Cache::PlayerAi::EventStream::Manager::Process(unsigned int)@plt>
    0x27c6ae1: ret
    */
    xp2::unimplemented(0x27c6ad0);
}

// XP2 pending 0x27c6b70
Manager::Manager() {
    /* XP2 assembly
    0x27c6b70: push   rbx
    0x27c6b71: mov    rbx,rdi
    0x27c6b74: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27c6b79: mov    rax,QWORD PTR [rip+0x134c120]        # 3b12ca0 <vtable for GameCore::Cache::PlayerAi::EventStream::Manager+0x5ade0>
    0x27c6b80: add    rax,0x10
    0x27c6b84: mov    QWORD PTR [rbx],rax
    0x27c6b87: pop    rbx
    0x27c6b88: ret
    */
    xp2::unimplemented(0x27c6b70);
}

} // namespace xp2::GameCore::Cache::PlayerAi::EventStream
