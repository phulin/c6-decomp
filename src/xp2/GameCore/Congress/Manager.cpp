#include "xp2/GameCore/Congress/Manager.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c49d80
GameCore::Congress::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2c49d80: push   rbp
    0x2c49d81: push   r14
    0x2c49d83: push   rbx
    0x2c49d84: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2c49d89: mov    ebp,eax
    0x2c49d8b: lea    rdx,[rip+0x329df9]        # 2f73b8b <typeinfo name for GameCore::Congress::Manager::Initialize(GameCore::Game::IInstance*)::$_2+0x6b>
    0x2c49d92: mov    edi,0x3f8
    0x2c49d97: mov    ecx,0xcd
    0x2c49d9c: mov    r8d,0x33
    0x2c49da2: xor    r9d,r9d
    0x2c49da5: mov    esi,ebp
    0x2c49da7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2c49dac: mov    rbx,rax
    0x2c49daf: mov    rdi,rbx
    0x2c49db2: call   1e9cd70 <GameCore::Congress::Manager::Manager()@plt>
    0x2c49db7: mov    rax,rbx
    0x2c49dba: pop    rbx
    0x2c49dbb: pop    r14
    0x2c49dbd: pop    rbp
    0x2c49dbe: ret
    0x2c49dbf: mov    r14,rax
    0x2c49dc2: lea    rdx,[rip+0x329dc2]        # 2f73b8b <typeinfo name for GameCore::Congress::Manager::Initialize(GameCore::Game::IInstance*)::$_2+0x6b>
    0x2c49dc9: mov    ecx,0xcd
    0x2c49dce: mov    r8d,0x33
    0x2c49dd4: xor    r9d,r9d
    0x2c49dd7: mov    rdi,rbx
    0x2c49dda: mov    esi,ebp
    0x2c49ddc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2c49de1: mov    rdi,r14
    0x2c49de4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c49d80);
}

// XP2 pending 0x2c4a260
// XP2 pending 0x2c4a310
Manager::~Manager() {
    /* XP2 assembly
    0x2c4a260: push   rbx
    0x2c4a261: mov    rbx,rdi
    0x2c4a264: mov    rax,QWORD PTR [rip+0xecd2b5]        # 3b17520 <vtable for GameCore::Congress::Manager+0x2ff30>
    0x2c4a26b: add    rax,0x10
    0x2c4a26f: mov    QWORD PTR [rbx],rax
    0x2c4a272: lea    rdi,[rbx+0x3e8]
    0x2c4a279: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c4a27e: lea    rdi,[rbx+0x3d8]
    0x2c4a285: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c4a28a: lea    rdi,[rbx+0x3c8]
    0x2c4a291: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c4a296: lea    rdi,[rbx+0x188]
    0x2c4a29d: call   1ed4f20 <FAutoVariable<GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void>, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2a2: lea    rdi,[rbx+0x160]
    0x2c4a2a9: call   1ef4b00 <FAutoVariable<Types::Vector<GameCore::Congress::Discussion, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2ae: lea    rdi,[rbx+0x138]
    0x2c4a2b5: call   1e6c3c0 <FAutoVariable<Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2ba: lea    rdi,[rbx+0x110]
    0x2c4a2c1: call   1e6c3c0 <FAutoVariable<Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2c6: lea    rdi,[rbx+0xf8]
    0x2c4a2cd: call   1f5ae30 <FAutoVariable<int, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2d2: lea    rdi,[rbx+0xe0]
    0x2c4a2d9: call   1f5ae30 <FAutoVariable<int, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2de: lea    rdi,[rbx+0xc8]
    0x2c4a2e5: call   1f5ae30 <FAutoVariable<int, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2ea: lea    rdi,[rbx+0xb0]
    0x2c4a2f1: call   1f5ae30 <FAutoVariable<int, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2f6: lea    rdi,[rbx+0x18]
    0x2c4a2fa: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2c4a2ff: mov    rdi,rbx
    0x2c4a302: pop    rbx
    0x2c4a303: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2c4a310: push   rbx
    0x2c4a311: mov    rbx,rdi
    0x2c4a314: call   1e69f40 <GameCore::Congress::Manager::~Manager()@plt>
    0x2c4a319: mov    rdi,rbx
    0x2c4a31c: pop    rbx
    0x2c4a31d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c4a260);
}

// XP2 pending 0x2c4d580
void Manager::GetPossibleResolutionTargets(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output, xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII>">) const {
    /* XP2 assembly
    0x2c4d580: push   rbp
    0x2c4d581: push   r15
    0x2c4d583: push   r14
    0x2c4d585: push   r13
    0x2c4d587: push   r12
    0x2c4d589: push   rbx
    0x2c4d58a: push   rax
    0x2c4d58b: mov    r14,rcx
    0x2c4d58e: mov    r15d,esi
    0x2c4d591: mov    r12,rdi
    0x2c4d594: mov    edi,edx
    0x2c4d596: call   1f00a60 <GameCore::Types::GetIndex(GameCore::ResolutionTypes)@plt>
    0x2c4d59b: mov    r13d,eax
    0x2c4d59e: add    r12,0x120
    0x2c4d5a5: mov    rdi,r12
    0x2c4d5a8: call   1f526f0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c4d5ad: mov    rbp,rax
    0x2c4d5b0: mov    rdi,r12
    0x2c4d5b3: call   1ebeed0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c4d5b8: mov    rbx,rax
    0x2c4d5bb: mov    DWORD PTR [rsp],r13d
    0x2c4d5bf: cmp    rbp,rbx
    0x2c4d5c2: je     2c4d5eb
    0x2c4d5c4: mov    r13,rsp
    0x2c4d5c7: nop    WORD PTR [rax+rax*1+0x0]
    0x2c4d5d0: mov    rdi,r13
    0x2c4d5d3: mov    rsi,rbp
    0x2c4d5d6: call   2c4e860 <GameCore::Congress::Manager::GetPossibleResolutionTargets<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&) const::$_4::operator()(GameCore::Congress::Resolution const&) const>
    0x2c4d5db: test   al,al
    0x2c4d5dd: jne    2c4d5eb
    0x2c4d5df: add    rbp,0x218
    0x2c4d5e6: cmp    rbx,rbp
    0x2c4d5e9: jne    2c4d5d0
    0x2c4d5eb: mov    rdi,r12
    0x2c4d5ee: call   1ebeed0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c4d5f3: test   rbp,rbp
    0x2c4d5f6: je     2c4d619
    0x2c4d5f8: cmp    rbp,rax
    0x2c4d5fb: je     2c4d619
    0x2c4d5fd: mov    rdi,rbp
    0x2c4d600: mov    esi,r15d
    0x2c4d603: mov    rdx,r14
    0x2c4d606: add    rsp,0x8
    0x2c4d60a: pop    rbx
    0x2c4d60b: pop    r12
    0x2c4d60d: pop    r13
    0x2c4d60f: pop    r14
    0x2c4d611: pop    r15
    0x2c4d613: pop    rbp
    0x2c4d614: jmp    1e97990 <void GameCore::Congress::Resolution::GetResolutionTargets<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(GameCore::PlayerTypes, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2c4d619: add    rsp,0x8
    0x2c4d61d: pop    rbx
    0x2c4d61e: pop    r12
    0x2c4d620: pop    r13
    0x2c4d622: pop    r14
    0x2c4d624: pop    r15
    0x2c4d626: pop    rbp
    0x2c4d627: ret
    */
    xp2::unimplemented(0x2c4d580);
}

// XP2 pending 0x2c4d630
void Manager::GetPossibleResolutionTargetsForUI(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output, xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII>">) const {
    /* XP2 assembly
    0x2c4d630: push   rbp
    0x2c4d631: push   r15
    0x2c4d633: push   r14
    0x2c4d635: push   r13
    0x2c4d637: push   r12
    0x2c4d639: push   rbx
    0x2c4d63a: push   rax
    0x2c4d63b: mov    r14,rcx
    0x2c4d63e: mov    r15d,esi
    0x2c4d641: mov    r12,rdi
    0x2c4d644: mov    edi,edx
    0x2c4d646: call   1f00a60 <GameCore::Types::GetIndex(GameCore::ResolutionTypes)@plt>
    0x2c4d64b: mov    r13d,eax
    0x2c4d64e: add    r12,0x120
    0x2c4d655: mov    rdi,r12
    0x2c4d658: call   1f526f0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c4d65d: mov    rbp,rax
    0x2c4d660: mov    rdi,r12
    0x2c4d663: call   1ebeed0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c4d668: mov    rbx,rax
    0x2c4d66b: mov    DWORD PTR [rsp],r13d
    0x2c4d66f: cmp    rbp,rbx
    0x2c4d672: je     2c4d69b
    0x2c4d674: mov    r13,rsp
    0x2c4d677: nop    WORD PTR [rax+rax*1+0x0]
    0x2c4d680: mov    rdi,r13
    0x2c4d683: mov    rsi,rbp
    0x2c4d686: call   2c4e880 <GameCore::Congress::Manager::GetPossibleResolutionTargetsForUI<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&) const::$_5::operator()(GameCore::Congress::Resolution const&) const>
    0x2c4d68b: test   al,al
    0x2c4d68d: jne    2c4d69b
    0x2c4d68f: add    rbp,0x218
    0x2c4d696: cmp    rbx,rbp
    0x2c4d699: jne    2c4d680
    0x2c4d69b: mov    rdi,r12
    0x2c4d69e: call   1ebeed0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c4d6a3: test   rbp,rbp
    0x2c4d6a6: je     2c4d6c9
    0x2c4d6a8: cmp    rbp,rax
    0x2c4d6ab: je     2c4d6c9
    0x2c4d6ad: mov    rdi,rbp
    0x2c4d6b0: mov    esi,r15d
    0x2c4d6b3: mov    rdx,r14
    0x2c4d6b6: add    rsp,0x8
    0x2c4d6ba: pop    rbx
    0x2c4d6bb: pop    r12
    0x2c4d6bd: pop    r13
    0x2c4d6bf: pop    r14
    0x2c4d6c1: pop    r15
    0x2c4d6c3: pop    rbp
    0x2c4d6c4: jmp    1e5a200 <GameCore::Congress::Resolution::GetResolutionTargetsForUI(GameCore::PlayerTypes, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2c4d6c9: add    rsp,0x8
    0x2c4d6cd: pop    rbx
    0x2c4d6ce: pop    r12
    0x2c4d6d0: pop    r13
    0x2c4d6d2: pop    r14
    0x2c4d6d4: pop    r15
    0x2c4d6d6: pop    rbp
    0x2c4d6d7: ret
    */
    xp2::unimplemented(0x2c4d630);
}

} // namespace xp2::GameCore::Congress
