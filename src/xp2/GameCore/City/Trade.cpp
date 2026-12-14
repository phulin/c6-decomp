#include "xp2/GameCore/City/Trade.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x20e0370
Trade::Trade(const GameCore::City::Trade &) {
    /* XP2 assembly
    0x20e0370: push   rbp
    0x20e0371: push   r15
    0x20e0373: push   r14
    0x20e0375: push   r13
    0x20e0377: push   r12
    0x20e0379: push   rbx
    0x20e037a: sub    rsp,0x58
    0x20e037e: mov    r12,rsi
    0x20e0381: mov    rbx,rdi
    0x20e0384: call   1e82dd0 <GameCore::ParentPtr<GameCore::City::Instance>::ParentPtr(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x20e0389: lea    r15,[rbx+0x8]
    0x20e038d: lea    rsi,[r12+0x8]
    0x20e0392: mov    rdi,r15
    0x20e0395: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e039a: lea    rbp,[rbx+0x28]
    0x20e039e: lea    rsi,[r12+0x28]
    0x20e03a3: mov    rdi,rbp
    0x20e03a6: mov    QWORD PTR [rsp+0x50],r15
    0x20e03ab: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e03b0: lea    r13,[rbx+0x48]
    0x20e03b4: lea    rsi,[r12+0x48]
    0x20e03b9: mov    rdi,r13
    0x20e03bc: mov    QWORD PTR [rsp+0x48],rbp
    0x20e03c1: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e03c6: lea    r14,[rbx+0x68]
    0x20e03ca: lea    rsi,[r12+0x68]
    0x20e03cf: mov    rdi,r14
    0x20e03d2: mov    QWORD PTR [rsp+0x40],r13
    0x20e03d7: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e03dc: lea    rdi,[rbx+0x88]
    0x20e03e3: lea    rsi,[r12+0x88]
    0x20e03eb: mov    QWORD PTR [rsp+0x30],rdi
    0x20e03f0: mov    QWORD PTR [rsp+0x38],r14
    0x20e03f5: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e03fa: lea    rdi,[rbx+0xa8]
    0x20e0401: lea    rsi,[r12+0xa8]
    0x20e0409: mov    QWORD PTR [rsp+0x28],rdi
    0x20e040e: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e0413: lea    rdi,[rbx+0xc8]
    0x20e041a: lea    rsi,[r12+0xc8]
    0x20e0422: mov    QWORD PTR [rsp+0x20],rdi
    0x20e0427: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e042c: lea    rdi,[rbx+0xe8]
    0x20e0433: lea    rsi,[r12+0xe8]
    0x20e043b: mov    QWORD PTR [rsp+0x18],rdi
    0x20e0440: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e0445: lea    rdi,[rbx+0x108]
    0x20e044c: lea    rsi,[r12+0x108]
    0x20e0454: mov    QWORD PTR [rsp+0x10],rdi
    0x20e0459: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e045e: lea    rbp,[rbx+0x128]
    0x20e0465: lea    rsi,[r12+0x128]
    0x20e046d: mov    rdi,rbp
    0x20e0470: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e0475: mov    QWORD PTR [rsp+0x8],rbp
    0x20e047a: lea    rbp,[rbx+0x148]
    0x20e0481: lea    rsi,[r12+0x148]
    0x20e0489: mov    rdi,rbp
    0x20e048c: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e0491: lea    r13,[rbx+0x168]
    0x20e0498: lea    rsi,[r12+0x168]
    0x20e04a0: mov    rdi,r13
    0x20e04a3: mov    QWORD PTR [rsp],rbp
    0x20e04a7: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e04ac: lea    rbp,[rbx+0x188]
    0x20e04b3: lea    rsi,[r12+0x188]
    0x20e04bb: mov    rdi,rbp
    0x20e04be: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e04c3: lea    r14,[rbx+0x1a8]
    0x20e04ca: lea    rsi,[r12+0x1a8]
    0x20e04d2: mov    rdi,r14
    0x20e04d5: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e04da: lea    rdi,[rbx+0x1c8]
    0x20e04e1: lea    rsi,[r12+0x1c8]
    0x20e04e9: call   1e83490 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > const&)@plt>
    0x20e04ee: mov    eax,DWORD PTR [r12+0x230]
    0x20e04f6: mov    DWORD PTR [rbx+0x230],eax
    0x20e04fc: add    rsp,0x58
    0x20e0500: pop    rbx
    0x20e0501: pop    r12
    0x20e0503: pop    r13
    0x20e0505: pop    r14
    0x20e0507: pop    r15
    0x20e0509: pop    rbp
    0x20e050a: ret
    0x20e050b: mov    r12,rax
    0x20e050e: mov    rdi,r14
    0x20e0511: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0516: jmp    20e051b
    0x20e0518: mov    r12,rax
    0x20e051b: mov    rdi,rbp
    0x20e051e: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0523: jmp    20e0528
    0x20e0525: mov    r12,rax
    0x20e0528: mov    rdi,r13
    0x20e052b: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0530: jmp    20e0535
    0x20e0532: mov    r12,rax
    0x20e0535: mov    rdi,QWORD PTR [rsp]
    0x20e0539: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e053e: jmp    20e0543
    0x20e0540: mov    r12,rax
    0x20e0543: mov    rdi,QWORD PTR [rsp+0x8]
    0x20e0548: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e054d: mov    rdi,QWORD PTR [rsp+0x10]
    0x20e0552: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0557: mov    rdi,QWORD PTR [rsp+0x18]
    0x20e055c: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0561: mov    rdi,QWORD PTR [rsp+0x20]
    0x20e0566: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e056b: mov    rdi,QWORD PTR [rsp+0x28]
    0x20e0570: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0575: mov    rdi,QWORD PTR [rsp+0x30]
    0x20e057a: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e057f: mov    rdi,QWORD PTR [rsp+0x38]
    0x20e0584: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0589: mov    rdi,QWORD PTR [rsp+0x40]
    0x20e058e: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0593: mov    rdi,QWORD PTR [rsp+0x48]
    0x20e0598: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e059d: mov    rdi,QWORD PTR [rsp+0x50]
    0x20e05a2: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e05a7: mov    rdi,rbx
    0x20e05aa: call   1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x20e05af: mov    rdi,r12
    0x20e05b2: call   1f76d40 <_Unwind_Resume@plt>
    0x20e05b7: mov    r12,rax
    0x20e05ba: jmp    20e054d
    0x20e05bc: mov    r12,rax
    0x20e05bf: jmp    20e0557
    0x20e05c1: mov    r12,rax
    0x20e05c4: jmp    20e0561
    0x20e05c6: mov    r12,rax
    0x20e05c9: jmp    20e056b
    0x20e05cb: mov    r12,rax
    0x20e05ce: jmp    20e0575
    0x20e05d0: mov    r12,rax
    0x20e05d3: jmp    20e057f
    0x20e05d5: mov    r12,rax
    0x20e05d8: jmp    20e0589
    0x20e05da: mov    r12,rax
    0x20e05dd: jmp    20e0593
    0x20e05df: mov    r12,rax
    0x20e05e2: jmp    20e059d
    0x20e05e4: mov    r12,rax
    0x20e05e7: jmp    20e05a7
    */
    xp2::unimplemented(0x20e0370);
}

// XP2 pending 0x28b3840
GameCore::City::Trade & Trade::operator=(const GameCore::City::Trade &) {
    /* XP2 assembly
    0x28b3840: push   r14
    0x28b3842: push   rbx
    0x28b3843: push   rax
    0x28b3844: mov    r14,rsi
    0x28b3847: mov    rbx,rdi
    0x28b384a: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28b384f: lea    rdi,[rbx+0x8]
    0x28b3853: lea    rsi,[r14+0x8]
    0x28b3857: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b385c: lea    rdi,[rbx+0x28]
    0x28b3860: lea    rsi,[r14+0x28]
    0x28b3864: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b3869: lea    rdi,[rbx+0x48]
    0x28b386d: lea    rsi,[r14+0x48]
    0x28b3871: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b3876: lea    rdi,[rbx+0x68]
    0x28b387a: lea    rsi,[r14+0x68]
    0x28b387e: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b3883: lea    rdi,[rbx+0x88]
    0x28b388a: lea    rsi,[r14+0x88]
    0x28b3891: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b3896: lea    rdi,[rbx+0xa8]
    0x28b389d: lea    rsi,[r14+0xa8]
    0x28b38a4: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b38a9: lea    rdi,[rbx+0xc8]
    0x28b38b0: lea    rsi,[r14+0xc8]
    0x28b38b7: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b38bc: lea    rdi,[rbx+0xe8]
    0x28b38c3: lea    rsi,[r14+0xe8]
    0x28b38ca: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b38cf: lea    rdi,[rbx+0x108]
    0x28b38d6: lea    rsi,[r14+0x108]
    0x28b38dd: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b38e2: lea    rdi,[rbx+0x128]
    0x28b38e9: lea    rsi,[r14+0x128]
    0x28b38f0: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b38f5: lea    rdi,[rbx+0x148]
    0x28b38fc: lea    rsi,[r14+0x148]
    0x28b3903: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b3908: lea    rdi,[rbx+0x168]
    0x28b390f: lea    rsi,[r14+0x168]
    0x28b3916: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b391b: lea    rdi,[rbx+0x188]
    0x28b3922: lea    rsi,[r14+0x188]
    0x28b3929: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b392e: lea    rdi,[rbx+0x1a8]
    0x28b3935: lea    rsi,[r14+0x1a8]
    0x28b393c: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b3941: lea    rdi,[rbx+0x1c8]
    0x28b3948: lea    rsi,[r14+0x1c8]
    0x28b394f: call   1f223e0 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > const&)@plt>
    0x28b3954: mov    eax,DWORD PTR [r14+0x230]
    0x28b395b: mov    DWORD PTR [rbx+0x230],eax
    0x28b3961: mov    rax,rbx
    0x28b3964: add    rsp,0x8
    0x28b3968: pop    rbx
    0x28b3969: pop    r14
    0x28b396b: ret
    */
    xp2::unimplemented(0x28b3840);
}

// XP2 pending 0x28c7c20
Trade::~Trade() {
    /* XP2 assembly
    0x28c7c20: push   rbx
    0x28c7c21: mov    rbx,rdi
    0x28c7c24: lea    rdi,[rbx+0x1c8]
    0x28c7c2b: call   1f38830 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >::~Vector()@plt>
    0x28c7c30: lea    rdi,[rbx+0x1a8]
    0x28c7c37: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c3c: lea    rdi,[rbx+0x188]
    0x28c7c43: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c48: lea    rdi,[rbx+0x168]
    0x28c7c4f: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c54: lea    rdi,[rbx+0x148]
    0x28c7c5b: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c60: lea    rdi,[rbx+0x128]
    0x28c7c67: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c6c: lea    rdi,[rbx+0x108]
    0x28c7c73: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c78: lea    rdi,[rbx+0xe8]
    0x28c7c7f: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c84: lea    rdi,[rbx+0xc8]
    0x28c7c8b: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c90: lea    rdi,[rbx+0xa8]
    0x28c7c97: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c9c: lea    rdi,[rbx+0x88]
    0x28c7ca3: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7ca8: lea    rdi,[rbx+0x68]
    0x28c7cac: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7cb1: lea    rdi,[rbx+0x48]
    0x28c7cb5: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7cba: lea    rdi,[rbx+0x28]
    0x28c7cbe: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7cc3: lea    rdi,[rbx+0x8]
    0x28c7cc7: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7ccc: mov    rdi,rbx
    0x28c7ccf: pop    rbx
    0x28c7cd0: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    */
    xp2::unimplemented(0x28c7c20);
}

// XP2 pending 0x28c8850
xp2::Type<"AutoVariableString"> Trade::toString() const {
    /* XP2 assembly
    0x28c8850: push   r14
    0x28c8852: push   rbx
    0x28c8853: push   rax
    0x28c8854: mov    r14,rsi
    0x28c8857: mov    rbx,rdi
    0x28c885a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c885f: mov    esi,0x200
    0x28c8864: mov    rdi,rbx
    0x28c8867: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c886c: mov    edx,DWORD PTR [r14+0x230]
    0x28c8873: lea    rsi,[rip+0x65c152]        # 2f249cc <Serialization::CurrentVersion+0x4>
    0x28c887a: xor    eax,eax
    0x28c887c: mov    rdi,rbx
    0x28c887f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c8884: add    r14,0x1c8
    0x28c888b: mov    rdi,rbx
    0x28c888e: mov    rsi,r14
    0x28c8891: call   1f4b440 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > const&)@plt>
    0x28c8896: mov    rax,rbx
    0x28c8899: add    rsp,0x8
    0x28c889d: pop    rbx
    0x28c889e: pop    r14
    0x28c88a0: ret
    0x28c88a1: mov    r14,rax
    0x28c88a4: mov    rdi,rbx
    0x28c88a7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c88ac: mov    rdi,r14
    0x28c88af: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28c8850);
}

} // namespace xp2::GameCore::City
