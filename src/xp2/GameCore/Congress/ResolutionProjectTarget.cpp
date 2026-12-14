#include "xp2/GameCore/Congress/ResolutionProjectTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c5b4e0
String::Basic ResolutionProjectTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5b4e0: push   r14
    0x2c5b4e2: push   rbx
    0x2c5b4e3: push   rax
    0x2c5b4e4: mov    rbx,rsi
    0x2c5b4e7: mov    r14,rdi
    0x2c5b4ea: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c5b4ef: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5b4f2: mov    rdi,rax
    0x2c5b4f5: call   1e7cb60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::Find(unsigned int) const@plt>
    0x2c5b4fa: test   rax,rax
    0x2c5b4fd: je     2c5b514
    0x2c5b4ff: mov    rdi,rax
    0x2c5b502: call   1f7f6a0 <GameCore::Definition::Project::GetName() const@plt>
    0x2c5b507: mov    rdi,r14
    0x2c5b50a: mov    rsi,rax
    0x2c5b50d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5b512: jmp    2c5b51c
    0x2c5b514: mov    rdi,r14
    0x2c5b517: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5b51c: mov    rax,r14
    0x2c5b51f: add    rsp,0x8
    0x2c5b523: pop    rbx
    0x2c5b524: pop    r14
    0x2c5b526: ret
    */
    xp2::unimplemented(0x2c5b4e0);
}

// XP2 pending 0x2c5b640
void ResolutionProjectTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5b640: push   rbp
    0x2c5b641: push   r15
    0x2c5b643: push   r14
    0x2c5b645: push   r13
    0x2c5b647: push   r12
    0x2c5b649: push   rbx
    0x2c5b64a: push   rax
    0x2c5b64b: mov    r14,rdx
    0x2c5b64e: mov    ebp,esi
    0x2c5b650: mov    rbx,rdi
    0x2c5b653: mov    rdi,r14
    0x2c5b656: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5b65b: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c5b660: mov    r15,rax
    0x2c5b663: add    rbx,0x110
    0x2c5b66a: movsxd rsi,ebp
    0x2c5b66d: mov    rdi,rbx
    0x2c5b670: call   1ec8b20 <Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b675: mov    rbp,rax
    0x2c5b678: mov    rdi,rbp
    0x2c5b67b: call   1e1ce00 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5b680: mov    rbx,rax
    0x2c5b683: mov    rdi,rbp
    0x2c5b686: call   1e9bfb0 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5b68b: mov    r12,rax
    0x2c5b68e: cmp    rbx,r12
    0x2c5b691: je     2c5b6de
    0x2c5b693: mov    r13,rsp
    0x2c5b696: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5b6a0: mov    esi,DWORD PTR [rbx]
    0x2c5b6a2: mov    rdi,r15
    0x2c5b6a5: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x2c5b6aa: test   rax,rax
    0x2c5b6ad: je     2c5b6d5
    0x2c5b6af: mov    rdi,rax
    0x2c5b6b2: call   1f2e640 <GameCore::Definition::Project::GetProjectType() const@plt>
    0x2c5b6b7: mov    rdi,r13
    0x2c5b6ba: mov    rsi,rax
    0x2c5b6bd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5b6c2: mov    rdi,r14
    0x2c5b6c5: mov    rsi,r13
    0x2c5b6c8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5b6cd: mov    rdi,r13
    0x2c5b6d0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b6d5: add    rbx,0x4
    0x2c5b6d9: cmp    r12,rbx
    0x2c5b6dc: jne    2c5b6a0
    0x2c5b6de: add    rsp,0x8
    0x2c5b6e2: pop    rbx
    0x2c5b6e3: pop    r12
    0x2c5b6e5: pop    r13
    0x2c5b6e7: pop    r14
    0x2c5b6e9: pop    r15
    0x2c5b6eb: pop    rbp
    0x2c5b6ec: ret
    0x2c5b6ed: mov    rbx,rax
    0x2c5b6f0: mov    rdi,rsp
    0x2c5b6f3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b6f8: mov    rdi,rbx
    0x2c5b6fb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5b640);
}

// XP2 pending 0x2c5b700
void ResolutionProjectTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c5b700: push   rbp
    0x2c5b701: push   r15
    0x2c5b703: push   r14
    0x2c5b705: push   r13
    0x2c5b707: push   r12
    0x2c5b709: push   rbx
    0x2c5b70a: push   rax
    0x2c5b70b: mov    r14,rdx
    0x2c5b70e: mov    ebp,esi
    0x2c5b710: mov    rbx,rdi
    0x2c5b713: mov    rdi,r14
    0x2c5b716: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5b71b: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c5b720: mov    r15,rax
    0x2c5b723: add    rbx,0x110
    0x2c5b72a: movsxd rsi,ebp
    0x2c5b72d: mov    rdi,rbx
    0x2c5b730: call   1ec8b20 <Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b735: mov    rbp,rax
    0x2c5b738: mov    rdi,rbp
    0x2c5b73b: call   1e1ce00 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5b740: mov    rbx,rax
    0x2c5b743: mov    rdi,rbp
    0x2c5b746: call   1e9bfb0 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5b74b: mov    r12,rax
    0x2c5b74e: cmp    rbx,r12
    0x2c5b751: je     2c5b79e
    0x2c5b753: mov    r13,rsp
    0x2c5b756: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5b760: mov    esi,DWORD PTR [rbx]
    0x2c5b762: mov    rdi,r15
    0x2c5b765: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x2c5b76a: test   rax,rax
    0x2c5b76d: je     2c5b795
    0x2c5b76f: mov    rdi,rax
    0x2c5b772: call   1f7f6a0 <GameCore::Definition::Project::GetName() const@plt>
    0x2c5b777: mov    rdi,r13
    0x2c5b77a: mov    rsi,rax
    0x2c5b77d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5b782: mov    rdi,r14
    0x2c5b785: mov    rsi,r13
    0x2c5b788: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5b78d: mov    rdi,r13
    0x2c5b790: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b795: add    rbx,0x4
    0x2c5b799: cmp    r12,rbx
    0x2c5b79c: jne    2c5b760
    0x2c5b79e: add    rsp,0x8
    0x2c5b7a2: pop    rbx
    0x2c5b7a3: pop    r12
    0x2c5b7a5: pop    r13
    0x2c5b7a7: pop    r14
    0x2c5b7a9: pop    r15
    0x2c5b7ab: pop    rbp
    0x2c5b7ac: ret
    0x2c5b7ad: mov    rbx,rax
    0x2c5b7b0: mov    rdi,rsp
    0x2c5b7b3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b7b8: mov    rdi,rbx
    0x2c5b7bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c5b700);
}

// XP2 pending 0x2c5b970
void ResolutionProjectTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c5b970: push   r15
    0x2c5b972: push   r14
    0x2c5b974: push   r13
    0x2c5b976: push   r12
    0x2c5b978: push   rbx
    0x2c5b979: mov    r14,rsi
    0x2c5b97c: mov    r12,rdi
    0x2c5b97f: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c5b984: mov    r15,rax
    0x2c5b987: add    r12,0xc
    0x2c5b98b: mov    rdi,r12
    0x2c5b98e: call   1fa72d0 <Types::StaticArray<GameCore::ProjectTypes, 64ul>::size() const@plt>
    0x2c5b993: test   eax,eax
    0x2c5b995: je     2c5ba16
    0x2c5b997: xor    ebx,ebx
    0x2c5b999: nop    DWORD PTR [rax+0x0]
    0x2c5b9a0: mov    rdi,r12
    0x2c5b9a3: mov    rsi,rbx
    0x2c5b9a6: call   1e004a0 <Types::StaticArray<GameCore::ProjectTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b9ab: cmp    DWORD PTR [rax],0xffffffff
    0x2c5b9ae: je     2c5b9f0
    0x2c5b9b0: mov    rdi,r12
    0x2c5b9b3: mov    rsi,rbx
    0x2c5b9b6: call   1e004a0 <Types::StaticArray<GameCore::ProjectTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b9bb: mov    esi,DWORD PTR [rax]
    0x2c5b9bd: mov    rdi,r15
    0x2c5b9c0: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x2c5b9c5: test   rax,rax
    0x2c5b9c8: je     2c5b9f0
    0x2c5b9ca: mov    rdi,rax
    0x2c5b9cd: call   1f7f6a0 <GameCore::Definition::Project::GetName() const@plt>
    0x2c5b9d2: mov    r13,rax
    0x2c5b9d5: mov    rdi,r14
    0x2c5b9d8: mov    rsi,rbx
    0x2c5b9db: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5b9e0: mov    rdi,rax
    0x2c5b9e3: mov    rsi,r13
    0x2c5b9e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5b9eb: jmp    2c5ba03
    0x2c5b9ed: nop    DWORD PTR [rax]
    0x2c5b9f0: mov    rdi,r14
    0x2c5b9f3: mov    rsi,rbx
    0x2c5b9f6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5b9fb: mov    rdi,rax
    0x2c5b9fe: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5ba03: add    rbx,0x1
    0x2c5ba07: mov    rdi,r12
    0x2c5ba0a: call   1fa72d0 <Types::StaticArray<GameCore::ProjectTypes, 64ul>::size() const@plt>
    0x2c5ba0f: mov    eax,eax
    0x2c5ba11: cmp    rbx,rax
    0x2c5ba14: jb     2c5b9a0
    0x2c5ba16: pop    rbx
    0x2c5ba17: pop    r12
    0x2c5ba19: pop    r13
    0x2c5ba1b: pop    r14
    0x2c5ba1d: pop    r15
    0x2c5ba1f: ret
    */
    xp2::unimplemented(0x2c5b970);
}

// XP2 pending 0x2c5ba90
Serialization::OStream & ResolutionProjectTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5ba90: push   rbp
    0x2c5ba91: push   r14
    0x2c5ba93: push   rbx
    0x2c5ba94: sub    rsp,0x10
    0x2c5ba98: mov    rbx,rsi
    0x2c5ba9b: mov    r14,rdi
    0x2c5ba9e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5baa6: lea    rsi,[rsp+0xc]
    0x2c5baab: mov    rdi,rbx
    0x2c5baae: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5bab3: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5bab7: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c5babc: mov    rdi,rbx
    0x2c5babf: mov    esi,ebp
    0x2c5bac1: mov    rdx,rax
    0x2c5bac4: call   1e3ec00 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x2c5bac9: lea    rsi,[r14+0x110]
    0x2c5bad0: mov    rdi,rbx
    0x2c5bad3: call   1e2bfc0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5bad8: lea    rsi,[r14+0xc]
    0x2c5badc: mov    rdi,rbx
    0x2c5badf: call   1f37b50 <Serialization::OStream& Serialization::operator<< <GameCore::ProjectTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::ProjectTypes, 64ul> const&)@plt>
    0x2c5bae4: mov    rax,rbx
    0x2c5bae7: add    rsp,0x10
    0x2c5baeb: pop    rbx
    0x2c5baec: pop    r14
    0x2c5baee: pop    rbp
    0x2c5baef: ret
    */
    xp2::unimplemented(0x2c5ba90);
}

// XP2 pending 0x2c5baf0
Serialization::IStream & ResolutionProjectTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5baf0: push   r14
    0x2c5baf2: push   rbx
    0x2c5baf3: sub    rsp,0x18
    0x2c5baf7: mov    r14,rsi
    0x2c5bafa: mov    rbx,rdi
    0x2c5bafd: lea    rsi,[rsp+0xc]
    0x2c5bb02: mov    rdi,r14
    0x2c5bb05: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5bb0a: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c5bb0f: mov    rdi,r14
    0x2c5bb12: mov    rsi,rax
    0x2c5bb15: call   1e028b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x2c5bb1a: mov    DWORD PTR [rbx+0x8],eax
    0x2c5bb1d: lea    rsi,[rbx+0x110]
    0x2c5bb24: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5bb28: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5bb30: lea    rcx,[rsp+0x14]
    0x2c5bb35: mov    rdi,r14
    0x2c5bb38: mov    r8,rsi
    0x2c5bb3b: call   1f4e6e0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5bb40: add    rbx,0xc
    0x2c5bb44: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5bb48: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5bb50: lea    rcx,[rsp+0x10]
    0x2c5bb55: mov    rdi,r14
    0x2c5bb58: mov    rsi,rbx
    0x2c5bb5b: mov    r8,rbx
    0x2c5bb5e: call   1e82cf0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::ProjectTypes, 64ul>, Types::StaticArray<GameCore::ProjectTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::ProjectTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::ProjectTypes, 64ul>&)@plt>
    0x2c5bb63: mov    rax,r14
    0x2c5bb66: add    rsp,0x18
    0x2c5bb6a: pop    rbx
    0x2c5bb6b: pop    r14
    0x2c5bb6d: ret
    */
    xp2::unimplemented(0x2c5baf0);
}

// XP2 pending 0x2c5f440
ResolutionProjectTarget::ResolutionProjectTarget() {
    /* XP2 assembly
    0x2c5f440: push   rbx
    0x2c5f441: mov    rbx,rdi
    0x2c5f444: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f449: mov    rax,QWORD PTR [rip+0xeba5d0]        # 3b19a20 <vtable for GameCore::Congress::ResolutionProjectTarget+0x31238>
    0x2c5f450: add    rax,0x10
    0x2c5f454: mov    QWORD PTR [rbx],rax
    0x2c5f457: add    rbx,0x110
    0x2c5f45e: mov    rdi,rbx
    0x2c5f461: pop    rbx
    0x2c5f462: jmp    1efaad0 <Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f440);
}

// XP2 pending 0x2c63320
ResolutionProjectTarget::~ResolutionProjectTarget() {
    /* XP2 assembly
    0x2c63320: mov    rax,QWORD PTR [rip+0xeb66f9]        # 3b19a20 <vtable for GameCore::Congress::ResolutionProjectTarget+0x31238>
    0x2c63327: add    rax,0x10
    0x2c6332b: mov    QWORD PTR [rdi],rax
    0x2c6332e: add    rdi,0x110
    0x2c63335: jmp    1e6a6e0 <Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c63320);
}

} // namespace xp2::GameCore::Congress
