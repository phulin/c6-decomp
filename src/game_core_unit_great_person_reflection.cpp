
#if 0 // XP2 scaffold
// GameCore::UnitGreatPerson::Reflection::Variants1
// XP2 pending 0x27f4640
GameCore::UnitGreatPerson::Reflection::Variants1::~Variants1() {
    /* XP2 assembly
    0x27f4640: push   rbx
    0x27f4641: mov    rbx,rdi
    0x27f4644: lea    rdi,[rbx+0x18]
    0x27f4648: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27f464d: add    rbx,0x10
    0x27f4651: mov    rdi,rbx
    0x27f4654: pop    rbx
    0x27f4655: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x27f4640";
}
// XP2 pending 0x28034b0
GameCore::UnitGreatPerson::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x28034b0: push   r14
    0x28034b2: push   rbx
    0x28034b3: push   rax
    0x28034b4: mov    rbx,rdi
    0x28034b7: lea    r14,[rbx+0x10]
    0x28034bb: mov    rdi,r14
    0x28034be: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x28034c3: add    rbx,0x18
    0x28034c7: mov    rdi,rbx
    0x28034ca: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x28034cf: add    rsp,0x8
    0x28034d3: pop    rbx
    0x28034d4: pop    r14
    0x28034d6: ret
    0x28034d7: mov    rbx,rax
    0x28034da: mov    rdi,r14
    0x28034dd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x28034e2: mov    rdi,rbx
    0x28034e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28034b0";
}
// XP2 pending 0x28034f0
GameCore::UnitGreatPerson::Reflection::Variants1 & GameCore::UnitGreatPerson::Reflection::Variants1::operator=(const GameCore::UnitGreatPerson::Reflection::Variants1 &) {
    /* XP2 assembly
    0x28034f0: push   r14
    0x28034f2: push   rbx
    0x28034f3: push   rax
    0x28034f4: mov    rbx,rsi
    0x28034f7: mov    r14,rdi
    0x28034fa: mov    rax,QWORD PTR [rbx]
    0x28034fd: mov    rcx,QWORD PTR [rbx+0x5]
    0x2803501: mov    QWORD PTR [r14+0x5],rcx
    0x2803505: mov    QWORD PTR [r14],rax
    0x2803508: lea    rdi,[r14+0x10]
    0x280350c: lea    rsi,[rbx+0x10]
    0x2803510: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2803515: lea    rdi,[r14+0x18]
    0x2803519: add    rbx,0x18
    0x280351d: mov    rsi,rbx
    0x2803520: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2803525: mov    rax,r14
    0x2803528: add    rsp,0x8
    0x280352c: pop    rbx
    0x280352d: pop    r14
    0x280352f: ret
    */
    throw "TODO: reconstruct 0x28034f0";
}
#endif // XP2 scaffold
