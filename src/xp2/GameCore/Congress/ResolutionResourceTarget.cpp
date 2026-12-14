#include "xp2/GameCore/Congress/ResolutionResourceTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c59250
String::Basic ResolutionResourceTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c59250: push   r14
    0x2c59252: push   rbx
    0x2c59253: push   rax
    0x2c59254: mov    rbx,rsi
    0x2c59257: mov    r14,rdi
    0x2c5925a: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c5925f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c59262: mov    rdi,rax
    0x2c59265: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x2c5926a: test   rax,rax
    0x2c5926d: je     2c59284
    0x2c5926f: mov    rdi,rax
    0x2c59272: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2c59277: mov    rdi,r14
    0x2c5927a: mov    rsi,rax
    0x2c5927d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c59282: jmp    2c5928c
    0x2c59284: mov    rdi,r14
    0x2c59287: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5928c: mov    rax,r14
    0x2c5928f: add    rsp,0x8
    0x2c59293: pop    rbx
    0x2c59294: pop    r14
    0x2c59296: ret
    */
    xp2::unimplemented(0x2c59250);
}

// XP2 pending 0x2c593b0
void ResolutionResourceTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c593b0: push   rbp
    0x2c593b1: push   r15
    0x2c593b3: push   r14
    0x2c593b5: push   r13
    0x2c593b7: push   r12
    0x2c593b9: push   rbx
    0x2c593ba: push   rax
    0x2c593bb: mov    r14,rdx
    0x2c593be: mov    ebp,esi
    0x2c593c0: mov    rbx,rdi
    0x2c593c3: mov    rdi,r14
    0x2c593c6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c593cb: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c593d0: mov    r15,rax
    0x2c593d3: add    rbx,0x110
    0x2c593da: movsxd rsi,ebp
    0x2c593dd: mov    rdi,rbx
    0x2c593e0: call   1f13a10 <Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c593e5: mov    rbp,rax
    0x2c593e8: mov    rdi,rbp
    0x2c593eb: call   1eb7d80 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c593f0: mov    rbx,rax
    0x2c593f3: mov    rdi,rbp
    0x2c593f6: call   1f174f0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c593fb: mov    r12,rax
    0x2c593fe: cmp    rbx,r12
    0x2c59401: je     2c5944e
    0x2c59403: mov    r13,rsp
    0x2c59406: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c59410: mov    esi,DWORD PTR [rbx]
    0x2c59412: mov    rdi,r15
    0x2c59415: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2c5941a: test   rax,rax
    0x2c5941d: je     2c59445
    0x2c5941f: mov    rdi,rax
    0x2c59422: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2c59427: mov    rdi,r13
    0x2c5942a: mov    rsi,rax
    0x2c5942d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c59432: mov    rdi,r14
    0x2c59435: mov    rsi,r13
    0x2c59438: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5943d: mov    rdi,r13
    0x2c59440: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59445: add    rbx,0x4
    0x2c59449: cmp    r12,rbx
    0x2c5944c: jne    2c59410
    0x2c5944e: add    rsp,0x8
    0x2c59452: pop    rbx
    0x2c59453: pop    r12
    0x2c59455: pop    r13
    0x2c59457: pop    r14
    0x2c59459: pop    r15
    0x2c5945b: pop    rbp
    0x2c5945c: ret
    0x2c5945d: mov    rbx,rax
    0x2c59460: mov    rdi,rsp
    0x2c59463: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59468: mov    rdi,rbx
    0x2c5946b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c593b0);
}

// XP2 pending 0x2c59470
void ResolutionResourceTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c59470: push   rbp
    0x2c59471: push   r15
    0x2c59473: push   r14
    0x2c59475: push   r13
    0x2c59477: push   r12
    0x2c59479: push   rbx
    0x2c5947a: push   rax
    0x2c5947b: mov    r14,rdx
    0x2c5947e: mov    ebp,esi
    0x2c59480: mov    rbx,rdi
    0x2c59483: mov    rdi,r14
    0x2c59486: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5948b: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c59490: mov    r15,rax
    0x2c59493: add    rbx,0x110
    0x2c5949a: movsxd rsi,ebp
    0x2c5949d: mov    rdi,rbx
    0x2c594a0: call   1f13a10 <Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c594a5: mov    rbp,rax
    0x2c594a8: mov    rdi,rbp
    0x2c594ab: call   1eb7d80 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c594b0: mov    rbx,rax
    0x2c594b3: mov    rdi,rbp
    0x2c594b6: call   1f174f0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c594bb: mov    r12,rax
    0x2c594be: cmp    rbx,r12
    0x2c594c1: je     2c5950e
    0x2c594c3: mov    r13,rsp
    0x2c594c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c594d0: mov    esi,DWORD PTR [rbx]
    0x2c594d2: mov    rdi,r15
    0x2c594d5: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2c594da: test   rax,rax
    0x2c594dd: je     2c59505
    0x2c594df: mov    rdi,rax
    0x2c594e2: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2c594e7: mov    rdi,r13
    0x2c594ea: mov    rsi,rax
    0x2c594ed: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c594f2: mov    rdi,r14
    0x2c594f5: mov    rsi,r13
    0x2c594f8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c594fd: mov    rdi,r13
    0x2c59500: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59505: add    rbx,0x4
    0x2c59509: cmp    r12,rbx
    0x2c5950c: jne    2c594d0
    0x2c5950e: add    rsp,0x8
    0x2c59512: pop    rbx
    0x2c59513: pop    r12
    0x2c59515: pop    r13
    0x2c59517: pop    r14
    0x2c59519: pop    r15
    0x2c5951b: pop    rbp
    0x2c5951c: ret
    0x2c5951d: mov    rbx,rax
    0x2c59520: mov    rdi,rsp
    0x2c59523: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59528: mov    rdi,rbx
    0x2c5952b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c59470);
}

// XP2 pending 0x2c596e0
void ResolutionResourceTarget::GetChosenTargetNames(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c596e0: push   r15
    0x2c596e2: push   r14
    0x2c596e4: push   r13
    0x2c596e6: push   r12
    0x2c596e8: push   rbx
    0x2c596e9: mov    r14,rsi
    0x2c596ec: mov    r12,rdi
    0x2c596ef: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c596f4: mov    r15,rax
    0x2c596f7: add    r12,0xc
    0x2c596fb: mov    rdi,r12
    0x2c596fe: call   1ea44a0 <Types::StaticArray<GameCore::ResourceTypes, 64ul>::size() const@plt>
    0x2c59703: test   eax,eax
    0x2c59705: je     2c59786
    0x2c59707: xor    ebx,ebx
    0x2c59709: nop    DWORD PTR [rax+0x0]
    0x2c59710: mov    rdi,r12
    0x2c59713: mov    rsi,rbx
    0x2c59716: call   1fb5790 <Types::StaticArray<GameCore::ResourceTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5971b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5971e: je     2c59760
    0x2c59720: mov    rdi,r12
    0x2c59723: mov    rsi,rbx
    0x2c59726: call   1fb5790 <Types::StaticArray<GameCore::ResourceTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5972b: mov    esi,DWORD PTR [rax]
    0x2c5972d: mov    rdi,r15
    0x2c59730: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2c59735: test   rax,rax
    0x2c59738: je     2c59760
    0x2c5973a: mov    rdi,rax
    0x2c5973d: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2c59742: mov    r13,rax
    0x2c59745: mov    rdi,r14
    0x2c59748: mov    rsi,rbx
    0x2c5974b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c59750: mov    rdi,rax
    0x2c59753: mov    rsi,r13
    0x2c59756: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5975b: jmp    2c59773
    0x2c5975d: nop    DWORD PTR [rax]
    0x2c59760: mov    rdi,r14
    0x2c59763: mov    rsi,rbx
    0x2c59766: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5976b: mov    rdi,rax
    0x2c5976e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c59773: add    rbx,0x1
    0x2c59777: mov    rdi,r12
    0x2c5977a: call   1ea44a0 <Types::StaticArray<GameCore::ResourceTypes, 64ul>::size() const@plt>
    0x2c5977f: mov    eax,eax
    0x2c59781: cmp    rbx,rax
    0x2c59784: jb     2c59710
    0x2c59786: pop    rbx
    0x2c59787: pop    r12
    0x2c59789: pop    r13
    0x2c5978b: pop    r14
    0x2c5978d: pop    r15
    0x2c5978f: ret
    */
    xp2::unimplemented(0x2c596e0);
}

// XP2 pending 0x2c59800
Serialization::OStream & ResolutionResourceTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c59800: push   r14
    0x2c59802: push   rbx
    0x2c59803: push   rax
    0x2c59804: mov    rbx,rsi
    0x2c59807: mov    r14,rdi
    0x2c5980a: mov    DWORD PTR [rsp+0x4],0x2
    0x2c59812: lea    rsi,[rsp+0x4]
    0x2c59817: mov    rdi,rbx
    0x2c5981a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5981f: lea    rsi,[r14+0x8]
    0x2c59823: mov    rdi,rbx
    0x2c59826: call   1fa0880 <Serialization::operator<<(Serialization::OStream&, GameCore::ResourceTypes const&)@plt>
    0x2c5982b: lea    rsi,[r14+0x110]
    0x2c59832: mov    rdi,rbx
    0x2c59835: call   1f43ba0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5983a: lea    rsi,[r14+0xc]
    0x2c5983e: mov    rdi,rbx
    0x2c59841: call   1ed87d0 <Serialization::OStream& Serialization::operator<< <GameCore::ResourceTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::ResourceTypes, 64ul> const&)@plt>
    0x2c59846: mov    rax,rbx
    0x2c59849: add    rsp,0x8
    0x2c5984d: pop    rbx
    0x2c5984e: pop    r14
    0x2c59850: ret
    */
    xp2::unimplemented(0x2c59800);
}

// XP2 pending 0x2c59860
Serialization::IStream & ResolutionResourceTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c59860: push   r14
    0x2c59862: push   rbx
    0x2c59863: push   rax
    0x2c59864: mov    r14,rsi
    0x2c59867: mov    rbx,rdi
    0x2c5986a: lea    rsi,[rsp+0x4]
    0x2c5986f: mov    rdi,r14
    0x2c59872: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c59877: lea    rsi,[rbx+0x8]
    0x2c5987b: mov    rdi,r14
    0x2c5987e: call   1f57f90 <Serialization::operator>>(Serialization::IStream&, GameCore::ResourceTypes&)@plt>
    0x2c59883: lea    rsi,[rbx+0x110]
    0x2c5988a: mov    rdi,r14
    0x2c5988d: call   1e43f40 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c59892: add    rbx,0xc
    0x2c59896: mov    edx,DWORD PTR [rsp+0x4]
    0x2c5989a: mov    DWORD PTR [rsp],0x2
    0x2c598a1: mov    rcx,rsp
    0x2c598a4: mov    rdi,r14
    0x2c598a7: mov    rsi,rbx
    0x2c598aa: mov    r8,rbx
    0x2c598ad: call   1f09040 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::ResourceTypes, 64ul>, Types::StaticArray<GameCore::ResourceTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::ResourceTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::ResourceTypes, 64ul>&)@plt>
    0x2c598b2: mov    rax,r14
    0x2c598b5: add    rsp,0x8
    0x2c598b9: pop    rbx
    0x2c598ba: pop    r14
    0x2c598bc: ret
    */
    xp2::unimplemented(0x2c59860);
}

// XP2 pending 0x2c5f350
ResolutionResourceTarget::ResolutionResourceTarget() {
    /* XP2 assembly
    0x2c5f350: push   rbx
    0x2c5f351: mov    rbx,rdi
    0x2c5f354: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f359: mov    rax,QWORD PTR [rip+0xeaec40]        # 3b0dfa0 <vtable for GameCore::Congress::ResolutionResourceTarget+0x25fd8>
    0x2c5f360: add    rax,0x10
    0x2c5f364: mov    QWORD PTR [rbx],rax
    0x2c5f367: add    rbx,0x110
    0x2c5f36e: mov    rdi,rbx
    0x2c5f371: pop    rbx
    0x2c5f372: jmp    1ef5670 <Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    xp2::unimplemented(0x2c5f350);
}

// XP2 pending 0x2c62ce0
ResolutionResourceTarget::~ResolutionResourceTarget() {
    /* XP2 assembly
    0x2c62ce0: mov    rax,QWORD PTR [rip+0xeab2b9]        # 3b0dfa0 <vtable for GameCore::Congress::ResolutionResourceTarget+0x25fd8>
    0x2c62ce7: add    rax,0x10
    0x2c62ceb: mov    QWORD PTR [rdi],rax
    0x2c62cee: add    rdi,0x110
    0x2c62cf5: jmp    1e64680 <Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x2c62ce0);
}

} // namespace xp2::GameCore::Congress
