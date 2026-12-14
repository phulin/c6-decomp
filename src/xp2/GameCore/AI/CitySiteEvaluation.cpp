#include "xp2/GameCore/AI/CitySiteEvaluation.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2103770
CitySiteEvaluation::~CitySiteEvaluation() {
    /* XP2 assembly
    0x2103770: push   rbx
    0x2103771: mov    rbx,rdi
    0x2103774: lea    rdi,[rbx+0x70]
    0x2103778: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x210377d: lea    rdi,[rbx+0x58]
    0x2103781: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2103786: lea    rdi,[rbx+0x40]
    0x210378a: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x210378f: lea    rdi,[rbx+0x28]
    0x2103793: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2103798: add    rbx,0x10
    0x210379c: mov    rdi,rbx
    0x210379f: pop    rbx
    0x21037a0: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2103770);
}

// XP2 pending 0x2112ee0
GameCore::AI::CitySiteEvaluation & CitySiteEvaluation::operator=(const GameCore::AI::CitySiteEvaluation &) {
    /* XP2 assembly
    0x2112ee0: push   r14
    0x2112ee2: push   rbx
    0x2112ee3: push   rax
    0x2112ee4: mov    rbx,rsi
    0x2112ee7: mov    r14,rdi
    0x2112eea: mov    eax,DWORD PTR [rbx+0x8]
    0x2112eed: mov    DWORD PTR [r14+0x8],eax
    0x2112ef1: mov    rax,QWORD PTR [rbx]
    0x2112ef4: mov    QWORD PTR [r14],rax
    0x2112ef7: lea    rdi,[r14+0x10]
    0x2112efb: lea    rsi,[rbx+0x10]
    0x2112eff: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2112f04: lea    rdi,[r14+0x28]
    0x2112f08: lea    rsi,[rbx+0x28]
    0x2112f0c: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2112f11: lea    rdi,[r14+0x40]
    0x2112f15: lea    rsi,[rbx+0x40]
    0x2112f19: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2112f1e: lea    rdi,[r14+0x58]
    0x2112f22: lea    rsi,[rbx+0x58]
    0x2112f26: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2112f2b: lea    rdi,[r14+0x70]
    0x2112f2f: add    rbx,0x70
    0x2112f33: mov    rsi,rbx
    0x2112f36: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2112f3b: mov    rax,r14
    0x2112f3e: add    rsp,0x8
    0x2112f42: pop    rbx
    0x2112f43: pop    r14
    0x2112f45: ret
    */
    xp2::unimplemented(0x2112ee0);
}

// XP2 pending 0x21131d0
void CitySiteEvaluation::Initialize(int i) {
    /* XP2 assembly
    0x21131d0: mov    DWORD PTR [rdi],esi
    0x21131d2: ret
    */
    xp2::unimplemented(0x21131d0);
}

// XP2 pending 0x2129e00
CitySiteEvaluation::CitySiteEvaluation(GameCore::AI::CitySiteEvaluation &&) {
    /* XP2 assembly
    0x2129e00: push   rbp
    0x2129e01: push   r15
    0x2129e03: push   r14
    0x2129e05: push   r13
    0x2129e07: push   r12
    0x2129e09: push   rbx
    0x2129e0a: push   rax
    0x2129e0b: mov    r13,rsi
    0x2129e0e: mov    rbx,rdi
    0x2129e11: mov    eax,DWORD PTR [r13+0x8]
    0x2129e15: mov    DWORD PTR [rbx+0x8],eax
    0x2129e18: mov    rax,QWORD PTR [r13+0x0]
    0x2129e1c: mov    QWORD PTR [rbx],rax
    0x2129e1f: lea    r14,[rbx+0x10]
    0x2129e23: lea    rsi,[r13+0x10]
    0x2129e27: mov    rdi,r14
    0x2129e2a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2129e2f: lea    r15,[rbx+0x28]
    0x2129e33: lea    rsi,[r13+0x28]
    0x2129e37: mov    rdi,r15
    0x2129e3a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2129e3f: lea    r12,[rbx+0x40]
    0x2129e43: lea    rsi,[r13+0x40]
    0x2129e47: mov    rdi,r12
    0x2129e4a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2129e4f: lea    rbp,[rbx+0x58]
    0x2129e53: lea    rsi,[r13+0x58]
    0x2129e57: mov    rdi,rbp
    0x2129e5a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2129e5f: add    rbx,0x70
    0x2129e63: add    r13,0x70
    0x2129e67: mov    rdi,rbx
    0x2129e6a: mov    rsi,r13
    0x2129e6d: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2129e72: add    rsp,0x8
    0x2129e76: pop    rbx
    0x2129e77: pop    r12
    0x2129e79: pop    r13
    0x2129e7b: pop    r14
    0x2129e7d: pop    r15
    0x2129e7f: pop    rbp
    0x2129e80: ret
    0x2129e81: mov    rbx,rax
    0x2129e84: mov    rdi,rbp
    0x2129e87: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2129e8c: jmp    2129e91
    0x2129e8e: mov    rbx,rax
    0x2129e91: mov    rdi,r12
    0x2129e94: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2129e99: jmp    2129e9e
    0x2129e9b: mov    rbx,rax
    0x2129e9e: mov    rdi,r15
    0x2129ea1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2129ea6: jmp    2129eab
    0x2129ea8: mov    rbx,rax
    0x2129eab: mov    rdi,r14
    0x2129eae: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2129eb3: mov    rdi,rbx
    0x2129eb6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2129e00);
}

// XP2 pending 0x212a010
CitySiteEvaluation::CitySiteEvaluation(const GameCore::AI::CitySiteEvaluation &) {
    /* XP2 assembly
    0x212a010: push   rbp
    0x212a011: push   r15
    0x212a013: push   r14
    0x212a015: push   r13
    0x212a017: push   r12
    0x212a019: push   rbx
    0x212a01a: push   rax
    0x212a01b: mov    r13,rsi
    0x212a01e: mov    rbx,rdi
    0x212a021: mov    eax,DWORD PTR [r13+0x8]
    0x212a025: mov    DWORD PTR [rbx+0x8],eax
    0x212a028: mov    rax,QWORD PTR [r13+0x0]
    0x212a02c: mov    QWORD PTR [rbx],rax
    0x212a02f: lea    r14,[rbx+0x10]
    0x212a033: lea    rsi,[r13+0x10]
    0x212a037: mov    rdi,r14
    0x212a03a: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212a03f: lea    r15,[rbx+0x28]
    0x212a043: lea    rsi,[r13+0x28]
    0x212a047: mov    rdi,r15
    0x212a04a: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212a04f: lea    r12,[rbx+0x40]
    0x212a053: lea    rsi,[r13+0x40]
    0x212a057: mov    rdi,r12
    0x212a05a: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212a05f: lea    rbp,[rbx+0x58]
    0x212a063: lea    rsi,[r13+0x58]
    0x212a067: mov    rdi,rbp
    0x212a06a: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212a06f: add    rbx,0x70
    0x212a073: add    r13,0x70
    0x212a077: mov    rdi,rbx
    0x212a07a: mov    rsi,r13
    0x212a07d: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x212a082: add    rsp,0x8
    0x212a086: pop    rbx
    0x212a087: pop    r12
    0x212a089: pop    r13
    0x212a08b: pop    r14
    0x212a08d: pop    r15
    0x212a08f: pop    rbp
    0x212a090: ret
    0x212a091: mov    rbx,rax
    0x212a094: mov    rdi,rbp
    0x212a097: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212a09c: jmp    212a0a1
    0x212a09e: mov    rbx,rax
    0x212a0a1: mov    rdi,r12
    0x212a0a4: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212a0a9: jmp    212a0ae
    0x212a0ab: mov    rbx,rax
    0x212a0ae: mov    rdi,r15
    0x212a0b1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212a0b6: jmp    212a0bb
    0x212a0b8: mov    rbx,rax
    0x212a0bb: mov    rdi,r14
    0x212a0be: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212a0c3: mov    rdi,rbx
    0x212a0c6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x212a010);
}

// XP2 pending 0x2191fa0
xp2::Type<"AutoVariableString"> CitySiteEvaluation::toString() const {
    /* XP2 assembly
    0x2191fa0: push   r14
    0x2191fa2: push   rbx
    0x2191fa3: push   rax
    0x2191fa4: mov    r14,rsi
    0x2191fa7: mov    rbx,rdi
    0x2191faa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2191faf: mov    esi,0x40
    0x2191fb4: mov    rdi,rbx
    0x2191fb7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2191fbc: mov    edx,DWORD PTR [r14]
    0x2191fbf: mov    ecx,DWORD PTR [r14+0x4]
    0x2191fc3: mov    r8d,DWORD PTR [r14+0x8]
    0x2191fc7: lea    rsi,[rip+0xc9d7f1]        # 2e2f7bf <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x12f>
    0x2191fce: xor    eax,eax
    0x2191fd0: mov    rdi,rbx
    0x2191fd3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2191fd8: lea    rsi,[r14+0x10]
    0x2191fdc: mov    rdi,rbx
    0x2191fdf: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2191fe4: lea    rsi,[rip+0xc9d803]        # 2e2f7ee <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x15e>
    0x2191feb: mov    rdi,rbx
    0x2191fee: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2191ff3: lea    rsi,[r14+0x28]
    0x2191ff7: mov    rdi,rbx
    0x2191ffa: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2191fff: lea    rsi,[rip+0xc9d7f4]        # 2e2f7fa <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x16a>
    0x2192006: mov    rdi,rbx
    0x2192009: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x219200e: lea    rsi,[r14+0x40]
    0x2192012: mov    rdi,rbx
    0x2192015: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x219201a: lea    rsi,[rip+0xc9d7e4]        # 2e2f805 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x175>
    0x2192021: mov    rdi,rbx
    0x2192024: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2192029: add    r14,0x58
    0x219202d: mov    rdi,rbx
    0x2192030: mov    rsi,r14
    0x2192033: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2192038: mov    rax,rbx
    0x219203b: add    rsp,0x8
    0x219203f: pop    rbx
    0x2192040: pop    r14
    0x2192042: ret
    0x2192043: mov    r14,rax
    0x2192046: mov    rdi,rbx
    0x2192049: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x219204e: mov    rdi,r14
    0x2192051: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2191fa0);
}

// XP2 pending 0x2192520
CitySiteEvaluation::CitySiteEvaluation() {
    /* XP2 assembly
    0x2192520: push   rbp
    0x2192521: push   r15
    0x2192523: push   r14
    0x2192525: push   r13
    0x2192527: push   r12
    0x2192529: push   rbx
    0x219252a: push   rax
    0x219252b: mov    rbx,rdi
    0x219252e: mov    QWORD PTR [rbx+0x4],0x0
    0x2192536: lea    r14,[rbx+0x10]
    0x219253a: mov    rdi,r14
    0x219253d: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2192542: lea    r15,[rbx+0x28]
    0x2192546: mov    rdi,r15
    0x2192549: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x219254e: lea    r12,[rbx+0x40]
    0x2192552: mov    rdi,r12
    0x2192555: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x219255a: lea    r13,[rbx+0x58]
    0x219255e: mov    rdi,r13
    0x2192561: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2192566: add    rbx,0x70
    0x219256a: mov    rdi,rbx
    0x219256d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2192572: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2192577: mov    rdi,rax
    0x219257a: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x219257f: mov    DWORD PTR [rsp+0x4],0x0
    0x2192587: lea    rdx,[rsp+0x4]
    0x219258c: mov    rdi,r15
    0x219258f: mov    esi,eax
    0x2192591: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2192596: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x219259b: mov    rdi,rax
    0x219259e: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x21925a3: mov    DWORD PTR [rsp+0x4],0x0
    0x21925ab: lea    rdx,[rsp+0x4]
    0x21925b0: mov    rdi,r12
    0x21925b3: mov    esi,eax
    0x21925b5: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21925ba: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21925bf: mov    rdi,rax
    0x21925c2: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x21925c7: mov    DWORD PTR [rsp+0x4],0x0
    0x21925cf: lea    rdx,[rsp+0x4]
    0x21925d4: mov    rdi,r14
    0x21925d7: mov    esi,eax
    0x21925d9: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21925de: mov    DWORD PTR [rsp+0x4],0x0
    0x21925e6: lea    rdx,[rsp+0x4]
    0x21925eb: mov    esi,0x3
    0x21925f0: mov    rdi,r13
    0x21925f3: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21925f8: add    rsp,0x8
    0x21925fc: pop    rbx
    0x21925fd: pop    r12
    0x21925ff: pop    r13
    0x2192601: pop    r14
    0x2192603: pop    r15
    0x2192605: pop    rbp
    0x2192606: ret
    0x2192607: jmp    2192623
    0x2192609: jmp    2192623
    0x219260b: jmp    2192623
    0x219260d: jmp    2192623
    0x219260f: mov    rbp,rax
    0x2192612: jmp    219262e
    0x2192614: mov    rbp,rax
    0x2192617: jmp    2192636
    0x2192619: mov    rbp,rax
    0x219261c: jmp    219263e
    0x219261e: mov    rbp,rax
    0x2192621: jmp    2192646
    0x2192623: mov    rbp,rax
    0x2192626: mov    rdi,rbx
    0x2192629: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x219262e: mov    rdi,r13
    0x2192631: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2192636: mov    rdi,r12
    0x2192639: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x219263e: mov    rdi,r15
    0x2192641: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2192646: mov    rdi,r14
    0x2192649: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x219264e: mov    rdi,rbp
    0x2192651: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2192520);
}

// XP2 pending 0x2192660
void CitySiteEvaluation::AddSubValue(int value, const String::Basic & subType) {
    /* XP2 assembly
    0x2192660: push   rbp
    0x2192661: push   r15
    0x2192663: push   r14
    0x2192665: push   r13
    0x2192667: push   r12
    0x2192669: push   rbx
    0x219266a: push   rax
    0x219266b: mov    rbp,rdx
    0x219266e: mov    r14d,esi
    0x2192671: mov    r13,rdi
    0x2192674: mov    eax,DWORD PTR [r13+0x0]
    0x2192678: mov    rcx,QWORD PTR [rip+0x197ccc1]        # 3b0f340 <GameCore::AI::YIELD_TOTAL-0xf1478>
    0x219267f: cmp    eax,DWORD PTR [rcx]
    0x2192681: je     21926d2
    0x2192683: mov    rcx,QWORD PTR [rip+0x197e39e]        # 3b10a28 <GameCore::AI::YIELD_INNER-0xefd8c>
    0x219268a: cmp    eax,DWORD PTR [rcx]
    0x219268c: je     21926d2
    0x219268e: mov    rcx,QWORD PTR [rip+0x19830b3]        # 3b15748 <GameCore::AI::SPECIFIC_RESOURCE-0xeb07c>
    0x2192695: cmp    eax,DWORD PTR [rcx]
    0x2192697: jne    2192721
    0x219269d: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21926a2: mov    rbx,rax
    0x21926a5: mov    rdi,rbp
    0x21926a8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21926ad: mov    rdi,rax
    0x21926b0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21926b5: mov    rdi,rbx
    0x21926b8: mov    esi,eax
    0x21926ba: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x21926bf: test   rax,rax
    0x21926c2: je     2192712
    0x21926c4: add    r13,0x28
    0x21926c8: mov    rdi,rax
    0x21926cb: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21926d0: jmp    2192705
    0x21926d2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21926d7: mov    rbx,rax
    0x21926da: mov    rdi,rbp
    0x21926dd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21926e2: mov    rdi,rax
    0x21926e5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21926ea: mov    rdi,rbx
    0x21926ed: mov    esi,eax
    0x21926ef: call   1ecb780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::Find(unsigned int) const@plt>
    0x21926f4: test   rax,rax
    0x21926f7: je     2192712
    0x21926f9: add    r13,0x10
    0x21926fd: mov    rdi,rax
    0x2192700: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x2192705: mov    esi,eax
    0x2192707: mov    rdi,r13
    0x219270a: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x219270f: add    DWORD PTR [rax],r14d
    0x2192712: add    rsp,0x8
    0x2192716: pop    rbx
    0x2192717: pop    r12
    0x2192719: pop    r13
    0x219271b: pop    r14
    0x219271d: pop    r15
    0x219271f: pop    rbp
    0x2192720: ret
    0x2192721: mov    rcx,QWORD PTR [rip+0x198d4e8]        # 3b1fc10 <GameCore::AI::SPECIFIC_FEATURE-0xe0bb8>
    0x2192728: cmp    eax,DWORD PTR [rcx]
    0x219272a: jne    21927d0
    0x2192730: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2192735: mov    rbx,rax
    0x2192738: mov    rdi,rbp
    0x219273b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2192740: mov    rdi,rax
    0x2192743: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2192748: mov    rdi,rbx
    0x219274b: mov    esi,eax
    0x219274d: call   1e6f930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::Find(unsigned int) const@plt>
    0x2192752: mov    r15,rax
    0x2192755: test   r15,r15
    0x2192758: je     2192712
    0x219275a: mov    rdi,r15
    0x219275d: call   1f6e5e0 <GameCore::Definition::Feature::IsNaturalWonder() const@plt>
    0x2192762: test   al,al
    0x2192764: je     219280c
    0x219276a: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x219276f: mov    rbx,rax
    0x2192772: mov    rdi,rbx
    0x2192775: call   1ecbf10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin() const@plt>
    0x219277a: mov    rbp,rax
    0x219277d: mov    rdi,rbx
    0x2192780: call   1e48860 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end() const@plt>
    0x2192785: mov    r12,rax
    0x2192788: cmp    rbp,r12
    0x219278b: je     2192712
    0x219278d: add    r13,0x40
    0x2192791: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21927a0: mov    rdi,QWORD PTR [rbp+0x0]
    0x21927a4: call   1f6e5e0 <GameCore::Definition::Feature::IsNaturalWonder() const@plt>
    0x21927a9: test   al,al
    0x21927ab: je     21927c2
    0x21927ad: mov    rdi,r15
    0x21927b0: call   1f6d570 <GameCore::Definition::Feature::GetCollectionIndex() const@plt>
    0x21927b5: mov    esi,eax
    0x21927b7: mov    rdi,r13
    0x21927ba: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21927bf: add    DWORD PTR [rax],r14d
    0x21927c2: add    rbp,0x8
    0x21927c6: cmp    r12,rbp
    0x21927c9: jne    21927a0
    0x21927cb: jmp    2192712
    0x21927d0: mov    rcx,QWORD PTR [rip+0x1983c11]        # 3b163e8 <GameCore::AI::RESOURCE_CLASS-0xea3e4>
    0x21927d7: cmp    eax,DWORD PTR [rcx]
    0x21927d9: jne    2192712
    0x21927df: mov    rdi,rbp
    0x21927e2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21927e7: mov    rdi,rax
    0x21927ea: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21927ef: mov    ebp,eax
    0x21927f1: lea    rdi,[rip+0xc95a05]        # 2e281fd <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x3bd>
    0x21927f8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21927fd: cmp    ebp,eax
    0x21927ff: jne    219281d
    0x2192801: add    r13,0x58
    0x2192805: xor    esi,esi
    0x2192807: jmp    2192707
    0x219280c: add    r13,0x40
    0x2192810: mov    rdi,r15
    0x2192813: call   1f6d570 <GameCore::Definition::Feature::GetCollectionIndex() const@plt>
    0x2192818: jmp    2192705
    0x219281d: lea    rdi,[rip+0xc75f84]        # 2e087a8 <typeinfo name for GameCore::AI::StateVector+0x8f8>
    0x2192824: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2192829: cmp    ebp,eax
    0x219282b: jne    219283b
    0x219282d: add    r13,0x58
    0x2192831: mov    esi,0x1
    0x2192836: jmp    2192707
    0x219283b: lea    rdi,[rip+0xc78773]        # 2e0afb5 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x215>
    0x2192842: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2192847: cmp    ebp,eax
    0x2192849: jne    2192712
    0x219284f: add    r13,0x58
    0x2192853: mov    esi,0x2
    0x2192858: jmp    2192707
    */
    xp2::unimplemented(0x2192660);
}

} // namespace xp2::GameCore::AI
