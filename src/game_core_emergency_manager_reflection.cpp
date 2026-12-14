
#if 0 // XP2 scaffold
// GameCore::Emergency::Reflection::Constants1
// XP2 pending 0x27297e0
GameCore::Emergency::Reflection::Constants1::~Constants1() {
    /* XP2 assembly
    0x27297e0: push   rbx
    0x27297e1: mov    rbx,rdi
    0x27297e4: lea    rdi,[rbx+0x108]
    0x27297eb: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27297f0: lea    rdi,[rbx+0x100]
    0x27297f7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27297fc: lea    rdi,[rbx+0xf8]
    0x2729803: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2729808: lea    rdi,[rbx+0xf0]
    0x272980f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2729814: lea    rdi,[rbx+0xe8]
    0x272981b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2729820: lea    rdi,[rbx+0xe0]
    0x2729827: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272982c: lea    rdi,[rbx+0xd8]
    0x2729833: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2729838: lea    rdi,[rbx+0xd0]
    0x272983f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2729844: lea    rdi,[rbx+0xc8]
    0x272984b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2729850: lea    rdi,[rbx+0xc0]
    0x2729857: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272985c: lea    rdi,[rbx+0xb8]
    0x2729863: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2729868: lea    rdi,[rbx+0xa0]
    0x272986f: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2729874: lea    rdi,[rbx+0x98]
    0x272987b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2729880: mov    rdi,rbx
    0x2729883: sub    rdi,0xffffffffffffff80
    0x2729887: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272988c: lea    rdi,[rbx+0x68]
    0x2729890: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2729895: lea    rdi,[rbx+0x50]
    0x2729899: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272989e: lea    rdi,[rbx+0x38]
    0x27298a2: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27298a7: lea    rdi,[rbx+0x20]
    0x27298ab: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27298b0: add    rbx,0x8
    0x27298b4: mov    rdi,rbx
    0x27298b7: pop    rbx
    0x27298b8: jmp    1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27297e0";
}
// XP2 pending 0x272a820
GameCore::Emergency::Reflection::Constants1::Constants1(GameCore::Emergency::Reflection::Constants1 &&) {
    /* XP2 assembly
    0x272a820: push   rbp
    0x272a821: push   r15
    0x272a823: push   r14
    0x272a825: push   r13
    0x272a827: push   r12
    0x272a829: push   rbx
    0x272a82a: sub    rsp,0x78
    0x272a82e: mov    rbx,rsi
    0x272a831: mov    r14,rdi
    0x272a834: mov    rax,QWORD PTR [rbx]
    0x272a837: mov    QWORD PTR [r14],rax
    0x272a83a: lea    rdi,[r14+0x8]
    0x272a83e: lea    rsi,[rbx+0x8]
    0x272a842: mov    QWORD PTR [rsp+0x70],rdi
    0x272a847: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272a84c: lea    r15,[r14+0x20]
    0x272a850: lea    rsi,[rbx+0x20]
    0x272a854: mov    rdi,r15
    0x272a857: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272a85c: lea    rbp,[r14+0x38]
    0x272a860: lea    rsi,[rbx+0x38]
    0x272a864: mov    rdi,rbp
    0x272a867: mov    QWORD PTR [rsp+0x68],r15
    0x272a86c: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272a871: lea    r12,[r14+0x50]
    0x272a875: lea    rsi,[rbx+0x50]
    0x272a879: mov    rdi,r12
    0x272a87c: mov    QWORD PTR [rsp+0x60],rbp
    0x272a881: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272a886: lea    r13,[r14+0x68]
    0x272a88a: lea    rsi,[rbx+0x68]
    0x272a88e: mov    rdi,r13
    0x272a891: mov    QWORD PTR [rsp+0x58],r12
    0x272a896: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272a89b: mov    r15,r14
    0x272a89e: sub    r15,0xffffffffffffff80
    0x272a8a2: mov    rsi,rbx
    0x272a8a5: sub    rsi,0xffffffffffffff80
    0x272a8a9: mov    rdi,r15
    0x272a8ac: mov    QWORD PTR [rsp+0x50],r13
    0x272a8b1: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272a8b6: lea    rdi,[r14+0x98]
    0x272a8bd: lea    rsi,[rbx+0x98]
    0x272a8c4: mov    QWORD PTR [rsp+0x40],rdi
    0x272a8c9: mov    QWORD PTR [rsp+0x48],r15
    0x272a8ce: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272a8d3: lea    rdi,[r14+0xa0]
    0x272a8da: lea    rsi,[rbx+0xa0]
    0x272a8e1: mov    QWORD PTR [rsp+0x38],rdi
    0x272a8e6: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272a8eb: lea    rdi,[r14+0xb8]
    0x272a8f2: lea    rsi,[rbx+0xb8]
    0x272a8f9: mov    QWORD PTR [rsp+0x30],rdi
    0x272a8fe: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272a903: lea    rdi,[r14+0xc0]
    0x272a90a: lea    rsi,[rbx+0xc0]
    0x272a911: mov    QWORD PTR [rsp+0x28],rdi
    0x272a916: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272a91b: lea    rdi,[r14+0xc8]
    0x272a922: lea    rsi,[rbx+0xc8]
    0x272a929: mov    QWORD PTR [rsp+0x20],rdi
    0x272a92e: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272a933: lea    rdi,[r14+0xd0]
    0x272a93a: lea    rsi,[rbx+0xd0]
    0x272a941: mov    QWORD PTR [rsp+0x18],rdi
    0x272a946: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272a94b: lea    rdi,[r14+0xd8]
    0x272a952: lea    rsi,[rbx+0xd8]
    0x272a959: mov    QWORD PTR [rsp+0x10],rdi
    0x272a95e: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272a963: lea    rbp,[r14+0xe0]
    0x272a96a: lea    rsi,[rbx+0xe0]
    0x272a971: mov    rdi,rbp
    0x272a974: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272a979: mov    QWORD PTR [rsp+0x8],rbp
    0x272a97e: lea    r12,[r14+0xe8]
    0x272a985: lea    rsi,[rbx+0xe8]
    0x272a98c: mov    rdi,r12
    0x272a98f: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272a994: lea    r13,[r14+0xf0]
    0x272a99b: lea    rsi,[rbx+0xf0]
    0x272a9a2: mov    rdi,r13
    0x272a9a5: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272a9aa: lea    rbp,[r14+0xf8]
    0x272a9b1: lea    rsi,[rbx+0xf8]
    0x272a9b8: mov    rdi,rbp
    0x272a9bb: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272a9c0: lea    r15,[r14+0x100]
    0x272a9c7: lea    rsi,[rbx+0x100]
    0x272a9ce: mov    rdi,r15
    0x272a9d1: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x272a9d6: add    r14,0x108
    0x272a9dd: add    rbx,0x108
    0x272a9e4: mov    rdi,r14
    0x272a9e7: mov    rsi,rbx
    0x272a9ea: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272a9ef: add    rsp,0x78
    0x272a9f3: pop    rbx
    0x272a9f4: pop    r12
    0x272a9f6: pop    r13
    0x272a9f8: pop    r14
    0x272a9fa: pop    r15
    0x272a9fc: pop    rbp
    0x272a9fd: ret
    0x272a9fe: mov    rbx,rax
    0x272aa01: mov    rdi,r15
    0x272aa04: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272aa09: jmp    272aa0e
    0x272aa0b: mov    rbx,rax
    0x272aa0e: mov    rdi,rbp
    0x272aa11: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272aa16: jmp    272aa1b
    0x272aa18: mov    rbx,rax
    0x272aa1b: mov    rdi,r13
    0x272aa1e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272aa23: jmp    272aa28
    0x272aa25: mov    rbx,rax
    0x272aa28: mov    rdi,r12
    0x272aa2b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272aa30: jmp    272aa35
    0x272aa32: mov    rbx,rax
    0x272aa35: mov    rdi,QWORD PTR [rsp+0x8]
    0x272aa3a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272aa3f: mov    rdi,QWORD PTR [rsp+0x10]
    0x272aa44: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272aa49: mov    rdi,QWORD PTR [rsp+0x18]
    0x272aa4e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272aa53: mov    rdi,QWORD PTR [rsp+0x20]
    0x272aa58: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272aa5d: mov    rdi,QWORD PTR [rsp+0x28]
    0x272aa62: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272aa67: mov    rdi,QWORD PTR [rsp+0x30]
    0x272aa6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272aa71: mov    rdi,QWORD PTR [rsp+0x38]
    0x272aa76: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272aa7b: mov    rdi,QWORD PTR [rsp+0x40]
    0x272aa80: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272aa85: mov    rdi,QWORD PTR [rsp+0x48]
    0x272aa8a: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272aa8f: mov    rdi,QWORD PTR [rsp+0x50]
    0x272aa94: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272aa99: mov    rdi,QWORD PTR [rsp+0x58]
    0x272aa9e: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272aaa3: mov    rdi,QWORD PTR [rsp+0x60]
    0x272aaa8: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272aaad: mov    rdi,QWORD PTR [rsp+0x68]
    0x272aab2: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272aab7: mov    rdi,QWORD PTR [rsp+0x70]
    0x272aabc: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272aac1: mov    rdi,rbx
    0x272aac4: call   1f76d40 <_Unwind_Resume@plt>
    0x272aac9: mov    rbx,rax
    0x272aacc: jmp    272aa3f
    0x272aad1: mov    rbx,rax
    0x272aad4: jmp    272aa49
    0x272aad9: mov    rbx,rax
    0x272aadc: jmp    272aa53
    0x272aae1: mov    rbx,rax
    0x272aae4: jmp    272aa5d
    0x272aae9: mov    rbx,rax
    0x272aaec: jmp    272aa67
    0x272aaf1: mov    rbx,rax
    0x272aaf4: jmp    272aa71
    0x272aaf9: mov    rbx,rax
    0x272aafc: jmp    272aa7b
    0x272ab01: mov    rbx,rax
    0x272ab04: jmp    272aa85
    0x272ab09: mov    rbx,rax
    0x272ab0c: jmp    272aa8f
    0x272ab0e: mov    rbx,rax
    0x272ab11: jmp    272aa99
    0x272ab13: mov    rbx,rax
    0x272ab16: jmp    272aaa3
    0x272ab18: mov    rbx,rax
    0x272ab1b: jmp    272aaad
    0x272ab1d: mov    rbx,rax
    0x272ab20: jmp    272aab7
    */
    throw "TODO: reconstruct 0x272a820";
}
// XP2 pending 0x272b380
GameCore::Emergency::Reflection::Constants1::Constants1(const GameCore::Emergency::Reflection::Constants1 &) {
    /* XP2 assembly
    0x272b380: push   rbp
    0x272b381: push   r15
    0x272b383: push   r14
    0x272b385: push   r13
    0x272b387: push   r12
    0x272b389: push   rbx
    0x272b38a: sub    rsp,0x78
    0x272b38e: mov    rbx,rsi
    0x272b391: mov    r14,rdi
    0x272b394: mov    rax,QWORD PTR [rbx]
    0x272b397: mov    QWORD PTR [r14],rax
    0x272b39a: lea    rdi,[r14+0x8]
    0x272b39e: lea    rsi,[rbx+0x8]
    0x272b3a2: mov    QWORD PTR [rsp+0x70],rdi
    0x272b3a7: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b3ac: lea    r15,[r14+0x20]
    0x272b3b0: lea    rsi,[rbx+0x20]
    0x272b3b4: mov    rdi,r15
    0x272b3b7: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b3bc: lea    rbp,[r14+0x38]
    0x272b3c0: lea    rsi,[rbx+0x38]
    0x272b3c4: mov    rdi,rbp
    0x272b3c7: mov    QWORD PTR [rsp+0x68],r15
    0x272b3cc: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b3d1: lea    r12,[r14+0x50]
    0x272b3d5: lea    rsi,[rbx+0x50]
    0x272b3d9: mov    rdi,r12
    0x272b3dc: mov    QWORD PTR [rsp+0x60],rbp
    0x272b3e1: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b3e6: lea    r13,[r14+0x68]
    0x272b3ea: lea    rsi,[rbx+0x68]
    0x272b3ee: mov    rdi,r13
    0x272b3f1: mov    QWORD PTR [rsp+0x58],r12
    0x272b3f6: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b3fb: mov    r15,r14
    0x272b3fe: sub    r15,0xffffffffffffff80
    0x272b402: mov    rsi,rbx
    0x272b405: sub    rsi,0xffffffffffffff80
    0x272b409: mov    rdi,r15
    0x272b40c: mov    QWORD PTR [rsp+0x50],r13
    0x272b411: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b416: lea    rdi,[r14+0x98]
    0x272b41d: lea    rsi,[rbx+0x98]
    0x272b424: mov    QWORD PTR [rsp+0x40],rdi
    0x272b429: mov    QWORD PTR [rsp+0x48],r15
    0x272b42e: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x272b433: lea    rdi,[r14+0xa0]
    0x272b43a: lea    rsi,[rbx+0xa0]
    0x272b441: mov    QWORD PTR [rsp+0x38],rdi
    0x272b446: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b44b: lea    rdi,[r14+0xb8]
    0x272b452: lea    rsi,[rbx+0xb8]
    0x272b459: mov    QWORD PTR [rsp+0x30],rdi
    0x272b45e: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x272b463: lea    rdi,[r14+0xc0]
    0x272b46a: lea    rsi,[rbx+0xc0]
    0x272b471: mov    QWORD PTR [rsp+0x28],rdi
    0x272b476: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x272b47b: lea    rdi,[r14+0xc8]
    0x272b482: lea    rsi,[rbx+0xc8]
    0x272b489: mov    QWORD PTR [rsp+0x20],rdi
    0x272b48e: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x272b493: lea    rdi,[r14+0xd0]
    0x272b49a: lea    rsi,[rbx+0xd0]
    0x272b4a1: mov    QWORD PTR [rsp+0x18],rdi
    0x272b4a6: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x272b4ab: lea    rdi,[r14+0xd8]
    0x272b4b2: lea    rsi,[rbx+0xd8]
    0x272b4b9: mov    QWORD PTR [rsp+0x10],rdi
    0x272b4be: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x272b4c3: lea    rbp,[r14+0xe0]
    0x272b4ca: lea    rsi,[rbx+0xe0]
    0x272b4d1: mov    rdi,rbp
    0x272b4d4: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x272b4d9: mov    QWORD PTR [rsp+0x8],rbp
    0x272b4de: lea    r12,[r14+0xe8]
    0x272b4e5: lea    rsi,[rbx+0xe8]
    0x272b4ec: mov    rdi,r12
    0x272b4ef: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x272b4f4: lea    r13,[r14+0xf0]
    0x272b4fb: lea    rsi,[rbx+0xf0]
    0x272b502: mov    rdi,r13
    0x272b505: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x272b50a: lea    rbp,[r14+0xf8]
    0x272b511: lea    rsi,[rbx+0xf8]
    0x272b518: mov    rdi,rbp
    0x272b51b: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x272b520: lea    r15,[r14+0x100]
    0x272b527: lea    rsi,[rbx+0x100]
    0x272b52e: mov    rdi,r15
    0x272b531: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x272b536: add    r14,0x108
    0x272b53d: add    rbx,0x108
    0x272b544: mov    rdi,r14
    0x272b547: mov    rsi,rbx
    0x272b54a: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b54f: add    rsp,0x78
    0x272b553: pop    rbx
    0x272b554: pop    r12
    0x272b556: pop    r13
    0x272b558: pop    r14
    0x272b55a: pop    r15
    0x272b55c: pop    rbp
    0x272b55d: ret
    0x272b55e: mov    rbx,rax
    0x272b561: mov    rdi,r15
    0x272b564: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272b569: jmp    272b56e
    0x272b56b: mov    rbx,rax
    0x272b56e: mov    rdi,rbp
    0x272b571: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272b576: jmp    272b57b
    0x272b578: mov    rbx,rax
    0x272b57b: mov    rdi,r13
    0x272b57e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272b583: jmp    272b588
    0x272b585: mov    rbx,rax
    0x272b588: mov    rdi,r12
    0x272b58b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272b590: jmp    272b595
    0x272b592: mov    rbx,rax
    0x272b595: mov    rdi,QWORD PTR [rsp+0x8]
    0x272b59a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272b59f: mov    rdi,QWORD PTR [rsp+0x10]
    0x272b5a4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272b5a9: mov    rdi,QWORD PTR [rsp+0x18]
    0x272b5ae: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272b5b3: mov    rdi,QWORD PTR [rsp+0x20]
    0x272b5b8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272b5bd: mov    rdi,QWORD PTR [rsp+0x28]
    0x272b5c2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272b5c7: mov    rdi,QWORD PTR [rsp+0x30]
    0x272b5cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272b5d1: mov    rdi,QWORD PTR [rsp+0x38]
    0x272b5d6: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b5db: mov    rdi,QWORD PTR [rsp+0x40]
    0x272b5e0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272b5e5: mov    rdi,QWORD PTR [rsp+0x48]
    0x272b5ea: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b5ef: mov    rdi,QWORD PTR [rsp+0x50]
    0x272b5f4: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b5f9: mov    rdi,QWORD PTR [rsp+0x58]
    0x272b5fe: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b603: mov    rdi,QWORD PTR [rsp+0x60]
    0x272b608: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b60d: mov    rdi,QWORD PTR [rsp+0x68]
    0x272b612: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b617: mov    rdi,QWORD PTR [rsp+0x70]
    0x272b61c: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b621: mov    rdi,rbx
    0x272b624: call   1f76d40 <_Unwind_Resume@plt>
    0x272b629: mov    rbx,rax
    0x272b62c: jmp    272b59f
    0x272b631: mov    rbx,rax
    0x272b634: jmp    272b5a9
    0x272b639: mov    rbx,rax
    0x272b63c: jmp    272b5b3
    0x272b641: mov    rbx,rax
    0x272b644: jmp    272b5bd
    0x272b649: mov    rbx,rax
    0x272b64c: jmp    272b5c7
    0x272b651: mov    rbx,rax
    0x272b654: jmp    272b5d1
    0x272b659: mov    rbx,rax
    0x272b65c: jmp    272b5db
    0x272b661: mov    rbx,rax
    0x272b664: jmp    272b5e5
    0x272b669: mov    rbx,rax
    0x272b66c: jmp    272b5ef
    0x272b66e: mov    rbx,rax
    0x272b671: jmp    272b5f9
    0x272b673: mov    rbx,rax
    0x272b676: jmp    272b603
    0x272b678: mov    rbx,rax
    0x272b67b: jmp    272b60d
    0x272b67d: mov    rbx,rax
    0x272b680: jmp    272b617
    */
    throw "TODO: reconstruct 0x272b380";
}
// XP2 pending 0x272ede0
GameCore::Emergency::Reflection::Constants1::Constants1() {
    /* XP2 assembly
    0x272ede0: push   rbp
    0x272ede1: push   r15
    0x272ede3: push   r14
    0x272ede5: push   r13
    0x272ede7: push   r12
    0x272ede9: push   rbx
    0x272edea: sub    rsp,0x78
    0x272edee: mov    r14,rdi
    0x272edf1: lea    rdi,[r14+0x8]
    0x272edf5: mov    QWORD PTR [rsp+0x70],rdi
    0x272edfa: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272edff: lea    r15,[r14+0x20]
    0x272ee03: mov    rdi,r15
    0x272ee06: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272ee0b: lea    r12,[r14+0x38]
    0x272ee0f: mov    rdi,r12
    0x272ee12: mov    QWORD PTR [rsp+0x68],r15
    0x272ee17: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272ee1c: lea    r13,[r14+0x50]
    0x272ee20: mov    rdi,r13
    0x272ee23: mov    QWORD PTR [rsp+0x60],r12
    0x272ee28: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272ee2d: lea    rbp,[r14+0x68]
    0x272ee31: mov    rdi,rbp
    0x272ee34: mov    QWORD PTR [rsp+0x58],r13
    0x272ee39: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272ee3e: mov    rbx,r14
    0x272ee41: sub    rbx,0xffffffffffffff80
    0x272ee45: mov    rdi,rbx
    0x272ee48: mov    QWORD PTR [rsp+0x50],rbp
    0x272ee4d: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272ee52: lea    rdi,[r14+0x98]
    0x272ee59: mov    QWORD PTR [rsp+0x40],rdi
    0x272ee5e: mov    QWORD PTR [rsp+0x48],rbx
    0x272ee63: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x272ee68: lea    rdi,[r14+0xa0]
    0x272ee6f: mov    QWORD PTR [rsp+0x38],rdi
    0x272ee74: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272ee79: lea    rdi,[r14+0xb8]
    0x272ee80: mov    QWORD PTR [rsp+0x30],rdi
    0x272ee85: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x272ee8a: lea    rdi,[r14+0xc0]
    0x272ee91: mov    QWORD PTR [rsp+0x28],rdi
    0x272ee96: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x272ee9b: lea    rdi,[r14+0xc8]
    0x272eea2: mov    QWORD PTR [rsp+0x20],rdi
    0x272eea7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x272eeac: lea    rdi,[r14+0xd0]
    0x272eeb3: mov    QWORD PTR [rsp+0x18],rdi
    0x272eeb8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x272eebd: lea    rbx,[r14+0xd8]
    0x272eec4: mov    rdi,rbx
    0x272eec7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x272eecc: mov    QWORD PTR [rsp+0x10],rbx
    0x272eed1: lea    rbx,[r14+0xe0]
    0x272eed8: mov    rdi,rbx
    0x272eedb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x272eee0: mov    QWORD PTR [rsp+0x8],rbx
    0x272eee5: lea    rbx,[r14+0xe8]
    0x272eeec: mov    rdi,rbx
    0x272eeef: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x272eef4: lea    r15,[r14+0xf0]
    0x272eefb: mov    rdi,r15
    0x272eefe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x272ef03: lea    r12,[r14+0xf8]
    0x272ef0a: mov    rdi,r12
    0x272ef0d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x272ef12: lea    rbp,[r14+0x100]
    0x272ef19: mov    rdi,rbp
    0x272ef1c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x272ef21: add    r14,0x108
    0x272ef28: mov    rdi,r14
    0x272ef2b: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272ef30: add    rsp,0x78
    0x272ef34: pop    rbx
    0x272ef35: pop    r12
    0x272ef37: pop    r13
    0x272ef39: pop    r14
    0x272ef3b: pop    r15
    0x272ef3d: pop    rbp
    0x272ef3e: ret
    0x272ef3f: mov    r14,rax
    0x272ef42: mov    rdi,rbp
    0x272ef45: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272ef4a: jmp    272ef4f
    0x272ef4c: mov    r14,rax
    0x272ef4f: mov    rdi,r12
    0x272ef52: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272ef57: jmp    272ef5c
    0x272ef59: mov    r14,rax
    0x272ef5c: mov    rdi,r15
    0x272ef5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272ef64: jmp    272ef69
    0x272ef66: mov    r14,rax
    0x272ef69: mov    rdi,rbx
    0x272ef6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272ef71: jmp    272ef76
    0x272ef73: mov    r14,rax
    0x272ef76: mov    rdi,QWORD PTR [rsp+0x8]
    0x272ef7b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272ef80: mov    rdi,QWORD PTR [rsp+0x10]
    0x272ef85: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272ef8a: mov    rdi,QWORD PTR [rsp+0x18]
    0x272ef8f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272ef94: mov    rdi,QWORD PTR [rsp+0x20]
    0x272ef99: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272ef9e: mov    rdi,QWORD PTR [rsp+0x28]
    0x272efa3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272efa8: mov    rdi,QWORD PTR [rsp+0x30]
    0x272efad: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272efb2: mov    rdi,QWORD PTR [rsp+0x38]
    0x272efb7: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272efbc: mov    rdi,QWORD PTR [rsp+0x40]
    0x272efc1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x272efc6: mov    rdi,QWORD PTR [rsp+0x48]
    0x272efcb: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272efd0: mov    rdi,QWORD PTR [rsp+0x50]
    0x272efd5: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272efda: mov    rdi,QWORD PTR [rsp+0x58]
    0x272efdf: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272efe4: mov    rdi,QWORD PTR [rsp+0x60]
    0x272efe9: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272efee: mov    rdi,QWORD PTR [rsp+0x68]
    0x272eff3: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272eff8: mov    rdi,QWORD PTR [rsp+0x70]
    0x272effd: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272f002: mov    rdi,r14
    0x272f005: call   1f76d40 <_Unwind_Resume@plt>
    0x272f00a: mov    r14,rax
    0x272f00d: jmp    272ef80
    0x272f012: mov    r14,rax
    0x272f015: jmp    272ef8a
    0x272f01a: mov    r14,rax
    0x272f01d: jmp    272ef94
    0x272f022: mov    r14,rax
    0x272f025: jmp    272ef9e
    0x272f02a: mov    r14,rax
    0x272f02d: jmp    272efa8
    0x272f032: mov    r14,rax
    0x272f035: jmp    272efb2
    0x272f03a: mov    r14,rax
    0x272f03d: jmp    272efbc
    0x272f042: mov    r14,rax
    0x272f045: jmp    272efc6
    0x272f04a: mov    r14,rax
    0x272f04d: jmp    272efd0
    0x272f04f: mov    r14,rax
    0x272f052: jmp    272efda
    0x272f054: mov    r14,rax
    0x272f057: jmp    272efe4
    0x272f059: mov    r14,rax
    0x272f05c: jmp    272efee
    0x272f05e: mov    r14,rax
    0x272f061: jmp    272eff8
    */
    throw "TODO: reconstruct 0x272ede0";
}
// XP2 pending 0x2785f90
GameCore::Emergency::Reflection::Constants1 & GameCore::Emergency::Reflection::Constants1::operator=(const GameCore::Emergency::Reflection::Constants1 &) {
    /* XP2 assembly
    0x2785f90: push   r14
    0x2785f92: push   rbx
    0x2785f93: push   rax
    0x2785f94: mov    rbx,rsi
    0x2785f97: mov    r14,rdi
    0x2785f9a: mov    rax,QWORD PTR [rbx]
    0x2785f9d: mov    QWORD PTR [r14],rax
    0x2785fa0: lea    rdi,[r14+0x8]
    0x2785fa4: lea    rsi,[rbx+0x8]
    0x2785fa8: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2785fad: lea    rdi,[r14+0x20]
    0x2785fb1: lea    rsi,[rbx+0x20]
    0x2785fb5: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2785fba: lea    rdi,[r14+0x38]
    0x2785fbe: lea    rsi,[rbx+0x38]
    0x2785fc2: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2785fc7: lea    rdi,[r14+0x50]
    0x2785fcb: lea    rsi,[rbx+0x50]
    0x2785fcf: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2785fd4: lea    rdi,[r14+0x68]
    0x2785fd8: lea    rsi,[rbx+0x68]
    0x2785fdc: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2785fe1: mov    rdi,r14
    0x2785fe4: sub    rdi,0xffffffffffffff80
    0x2785fe8: mov    rsi,rbx
    0x2785feb: sub    rsi,0xffffffffffffff80
    0x2785fef: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2785ff4: lea    rdi,[r14+0x98]
    0x2785ffb: lea    rsi,[rbx+0x98]
    0x2786002: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2786007: lea    rdi,[r14+0xa0]
    0x278600e: lea    rsi,[rbx+0xa0]
    0x2786015: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x278601a: lea    rdi,[r14+0xb8]
    0x2786021: lea    rsi,[rbx+0xb8]
    0x2786028: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x278602d: lea    rdi,[r14+0xc0]
    0x2786034: lea    rsi,[rbx+0xc0]
    0x278603b: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2786040: lea    rdi,[r14+0xc8]
    0x2786047: lea    rsi,[rbx+0xc8]
    0x278604e: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2786053: lea    rdi,[r14+0xd0]
    0x278605a: lea    rsi,[rbx+0xd0]
    0x2786061: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2786066: lea    rdi,[r14+0xd8]
    0x278606d: lea    rsi,[rbx+0xd8]
    0x2786074: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2786079: lea    rdi,[r14+0xe0]
    0x2786080: lea    rsi,[rbx+0xe0]
    0x2786087: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x278608c: lea    rdi,[r14+0xe8]
    0x2786093: lea    rsi,[rbx+0xe8]
    0x278609a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x278609f: lea    rdi,[r14+0xf0]
    0x27860a6: lea    rsi,[rbx+0xf0]
    0x27860ad: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27860b2: lea    rdi,[r14+0xf8]
    0x27860b9: lea    rsi,[rbx+0xf8]
    0x27860c0: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27860c5: lea    rdi,[r14+0x100]
    0x27860cc: lea    rsi,[rbx+0x100]
    0x27860d3: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27860d8: lea    rdi,[r14+0x108]
    0x27860df: add    rbx,0x108
    0x27860e6: mov    rsi,rbx
    0x27860e9: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27860ee: mov    rax,r14
    0x27860f1: add    rsp,0x8
    0x27860f5: pop    rbx
    0x27860f6: pop    r14
    0x27860f8: ret
    */
    throw "TODO: reconstruct 0x2785f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Emergency::Reflection::DynamicData1
// XP2 pending 0x27297b0
GameCore::Emergency::Reflection::DynamicData1::~DynamicData1() {
    /* XP2 assembly
    0x27297b0: push   rbx
    0x27297b1: mov    rbx,rdi
    0x27297b4: lea    rdi,[rbx+0x48]
    0x27297b8: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27297bd: lea    rdi,[rbx+0x30]
    0x27297c1: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27297c6: lea    rdi,[rbx+0x18]
    0x27297ca: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27297cf: mov    rdi,rbx
    0x27297d2: pop    rbx
    0x27297d3: jmp    1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27297b0";
}
// XP2 pending 0x272ab30
GameCore::Emergency::Reflection::DynamicData1::DynamicData1(GameCore::Emergency::Reflection::DynamicData1 &&) {
    /* XP2 assembly
    0x272ab30: push   r15
    0x272ab32: push   r14
    0x272ab34: push   r12
    0x272ab36: push   rbx
    0x272ab37: push   rax
    0x272ab38: mov    rbx,rsi
    0x272ab3b: mov    r15,rdi
    0x272ab3e: call   1f56ea0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272ab43: lea    r14,[r15+0x18]
    0x272ab47: lea    rsi,[rbx+0x18]
    0x272ab4b: mov    rdi,r14
    0x272ab4e: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272ab53: lea    r12,[r15+0x30]
    0x272ab57: lea    rsi,[rbx+0x30]
    0x272ab5b: mov    rdi,r12
    0x272ab5e: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272ab63: lea    rdi,[r15+0x48]
    0x272ab67: lea    rsi,[rbx+0x48]
    0x272ab6b: call   1f56ea0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272ab70: mov    al,BYTE PTR [rbx+0x60]
    0x272ab73: mov    BYTE PTR [r15+0x60],al
    0x272ab77: add    rsp,0x8
    0x272ab7b: pop    rbx
    0x272ab7c: pop    r12
    0x272ab7e: pop    r14
    0x272ab80: pop    r15
    0x272ab82: ret
    0x272ab83: mov    rbx,rax
    0x272ab86: mov    rdi,r12
    0x272ab89: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272ab8e: jmp    272ab93
    0x272ab90: mov    rbx,rax
    0x272ab93: mov    rdi,r14
    0x272ab96: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272ab9b: jmp    272aba0
    0x272ab9d: mov    rbx,rax
    0x272aba0: mov    rdi,r15
    0x272aba3: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272aba8: mov    rdi,rbx
    0x272abab: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272ab30";
}
// XP2 pending 0x272b690
GameCore::Emergency::Reflection::DynamicData1::DynamicData1(const GameCore::Emergency::Reflection::DynamicData1 &) {
    /* XP2 assembly
    0x272b690: push   r15
    0x272b692: push   r14
    0x272b694: push   r12
    0x272b696: push   rbx
    0x272b697: push   rax
    0x272b698: mov    rbx,rsi
    0x272b69b: mov    r15,rdi
    0x272b69e: call   1fb6890 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b6a3: lea    r14,[r15+0x18]
    0x272b6a7: lea    rsi,[rbx+0x18]
    0x272b6ab: mov    rdi,r14
    0x272b6ae: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b6b3: lea    r12,[r15+0x30]
    0x272b6b7: lea    rsi,[rbx+0x30]
    0x272b6bb: mov    rdi,r12
    0x272b6be: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b6c3: lea    rdi,[r15+0x48]
    0x272b6c7: lea    rsi,[rbx+0x48]
    0x272b6cb: call   1fb6890 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b6d0: mov    al,BYTE PTR [rbx+0x60]
    0x272b6d3: mov    BYTE PTR [r15+0x60],al
    0x272b6d7: add    rsp,0x8
    0x272b6db: pop    rbx
    0x272b6dc: pop    r12
    0x272b6de: pop    r14
    0x272b6e0: pop    r15
    0x272b6e2: ret
    0x272b6e3: mov    rbx,rax
    0x272b6e6: mov    rdi,r12
    0x272b6e9: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b6ee: jmp    272b6f3
    0x272b6f0: mov    rbx,rax
    0x272b6f3: mov    rdi,r14
    0x272b6f6: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b6fb: jmp    272b700
    0x272b6fd: mov    rbx,rax
    0x272b700: mov    rdi,r15
    0x272b703: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b708: mov    rdi,rbx
    0x272b70b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272b690";
}
// XP2 pending 0x272f070
GameCore::Emergency::Reflection::DynamicData1::DynamicData1() {
    /* XP2 assembly
    0x272f070: push   r15
    0x272f072: push   r14
    0x272f074: push   r12
    0x272f076: push   rbx
    0x272f077: push   rax
    0x272f078: mov    rbx,rdi
    0x272f07b: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f080: lea    r14,[rbx+0x18]
    0x272f084: mov    rdi,r14
    0x272f087: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f08c: lea    r12,[rbx+0x30]
    0x272f090: mov    rdi,r12
    0x272f093: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f098: lea    rdi,[rbx+0x48]
    0x272f09c: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f0a1: add    rsp,0x8
    0x272f0a5: pop    rbx
    0x272f0a6: pop    r12
    0x272f0a8: pop    r14
    0x272f0aa: pop    r15
    0x272f0ac: ret
    0x272f0ad: mov    r15,rax
    0x272f0b0: mov    rdi,r12
    0x272f0b3: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272f0b8: jmp    272f0bd
    0x272f0ba: mov    r15,rax
    0x272f0bd: mov    rdi,r14
    0x272f0c0: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272f0c5: jmp    272f0ca
    0x272f0c7: mov    r15,rax
    0x272f0ca: mov    rdi,rbx
    0x272f0cd: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272f0d2: mov    rdi,r15
    0x272f0d5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272f070";
}
// XP2 pending 0x2786100
GameCore::Emergency::Reflection::DynamicData1 & GameCore::Emergency::Reflection::DynamicData1::operator=(const GameCore::Emergency::Reflection::DynamicData1 &) {
    /* XP2 assembly
    0x2786100: push   r14
    0x2786102: push   rbx
    0x2786103: push   rax
    0x2786104: mov    r14,rsi
    0x2786107: mov    rbx,rdi
    0x278610a: call   1e228d0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x278610f: lea    rdi,[rbx+0x18]
    0x2786113: lea    rsi,[r14+0x18]
    0x2786117: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x278611c: lea    rdi,[rbx+0x30]
    0x2786120: lea    rsi,[r14+0x30]
    0x2786124: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2786129: lea    rdi,[rbx+0x48]
    0x278612d: lea    rsi,[r14+0x48]
    0x2786131: call   1e228d0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2786136: mov    al,BYTE PTR [r14+0x60]
    0x278613a: mov    BYTE PTR [rbx+0x60],al
    0x278613d: mov    rax,rbx
    0x2786140: add    rsp,0x8
    0x2786144: pop    rbx
    0x2786145: pop    r14
    0x2786147: ret
    */
    throw "TODO: reconstruct 0x2786100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Emergency::Reflection::Status1
// XP2 pending 0x2729790
GameCore::Emergency::Reflection::Status1::~Status1() {
    /* XP2 assembly
    0x2729790: push   rbx
    0x2729791: mov    rbx,rdi
    0x2729794: lea    rdi,[rbx+0x30]
    0x2729798: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272979d: lea    rdi,[rbx+0x18]
    0x27297a1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27297a6: mov    rdi,rbx
    0x27297a9: pop    rbx
    0x27297aa: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2729790";
}
// XP2 pending 0x272abb0
GameCore::Emergency::Reflection::Status1::Status1(GameCore::Emergency::Reflection::Status1 &&) {
    /* XP2 assembly
    0x272abb0: push   r15
    0x272abb2: push   r14
    0x272abb4: push   rbx
    0x272abb5: mov    rbx,rsi
    0x272abb8: mov    r14,rdi
    0x272abbb: call   1fb1700 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272abc0: lea    r15,[r14+0x18]
    0x272abc4: lea    rsi,[rbx+0x18]
    0x272abc8: mov    rdi,r15
    0x272abcb: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272abd0: lea    rdi,[r14+0x30]
    0x272abd4: lea    rsi,[rbx+0x30]
    0x272abd8: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272abdd: mov    rax,QWORD PTR [rbx+0x48]
    0x272abe1: mov    QWORD PTR [r14+0x48],rax
    0x272abe5: pop    rbx
    0x272abe6: pop    r14
    0x272abe8: pop    r15
    0x272abea: ret
    0x272abeb: mov    rbx,rax
    0x272abee: mov    rdi,r15
    0x272abf1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272abf6: jmp    272abfb
    0x272abf8: mov    rbx,rax
    0x272abfb: mov    rdi,r14
    0x272abfe: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272ac03: mov    rdi,rbx
    0x272ac06: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272abb0";
}
// XP2 pending 0x272b710
GameCore::Emergency::Reflection::Status1::Status1(const GameCore::Emergency::Reflection::Status1 &) {
    /* XP2 assembly
    0x272b710: push   r15
    0x272b712: push   r14
    0x272b714: push   rbx
    0x272b715: mov    rbx,rsi
    0x272b718: mov    r14,rdi
    0x272b71b: call   1f1a6b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b720: lea    r15,[r14+0x18]
    0x272b724: lea    rsi,[rbx+0x18]
    0x272b728: mov    rdi,r15
    0x272b72b: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b730: lea    rdi,[r14+0x30]
    0x272b734: lea    rsi,[rbx+0x30]
    0x272b738: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b73d: mov    rax,QWORD PTR [rbx+0x48]
    0x272b741: mov    QWORD PTR [r14+0x48],rax
    0x272b745: pop    rbx
    0x272b746: pop    r14
    0x272b748: pop    r15
    0x272b74a: ret
    0x272b74b: mov    rbx,rax
    0x272b74e: mov    rdi,r15
    0x272b751: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b756: jmp    272b75b
    0x272b758: mov    rbx,rax
    0x272b75b: mov    rdi,r14
    0x272b75e: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b763: mov    rdi,rbx
    0x272b766: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272b710";
}
// XP2 pending 0x272f0e0
GameCore::Emergency::Reflection::Status1::Status1() {
    /* XP2 assembly
    0x272f0e0: push   r15
    0x272f0e2: push   r14
    0x272f0e4: push   rbx
    0x272f0e5: mov    rbx,rdi
    0x272f0e8: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f0ed: lea    r14,[rbx+0x18]
    0x272f0f1: mov    rdi,r14
    0x272f0f4: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f0f9: lea    rdi,[rbx+0x30]
    0x272f0fd: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f102: pop    rbx
    0x272f103: pop    r14
    0x272f105: pop    r15
    0x272f107: ret
    0x272f108: mov    r15,rax
    0x272f10b: mov    rdi,r14
    0x272f10e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272f113: jmp    272f118
    0x272f115: mov    r15,rax
    0x272f118: mov    rdi,rbx
    0x272f11b: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272f120: mov    rdi,r15
    0x272f123: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272f0e0";
}
// XP2 pending 0x2786150
GameCore::Emergency::Reflection::Status1 & GameCore::Emergency::Reflection::Status1::operator=(const GameCore::Emergency::Reflection::Status1 &) {
    /* XP2 assembly
    0x2786150: push   r14
    0x2786152: push   rbx
    0x2786153: push   rax
    0x2786154: mov    r14,rsi
    0x2786157: mov    rbx,rdi
    0x278615a: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x278615f: lea    rdi,[rbx+0x18]
    0x2786163: lea    rsi,[r14+0x18]
    0x2786167: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x278616c: lea    rdi,[rbx+0x30]
    0x2786170: lea    rsi,[r14+0x30]
    0x2786174: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2786179: mov    rax,QWORD PTR [r14+0x48]
    0x278617d: mov    QWORD PTR [rbx+0x48],rax
    0x2786181: mov    rax,rbx
    0x2786184: add    rsp,0x8
    0x2786188: pop    rbx
    0x2786189: pop    r14
    0x278618b: ret
    */
    throw "TODO: reconstruct 0x2786150";
}
#endif // XP2 scaffold
