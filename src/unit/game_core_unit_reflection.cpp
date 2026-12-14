
#if 0 // XP2 scaffold
// GameCore::Unit::Reflection::Variants1
// XP2 pending 0x27f45f0
GameCore::Unit::Reflection::Variants1::~Variants1() {
    /* XP2 assembly
    0x27f45f0: add    rdi,0x10
    0x27f45f4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x27f45f0";
}
// XP2 pending 0x27ffdf0
GameCore::Unit::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x27ffdf0: push   rbx
    0x27ffdf1: mov    rbx,rdi
    0x27ffdf4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27ffdf9: lea    rdi,[rbx+0x10]
    0x27ffdfd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x27ffe02: lea    rdi,[rbx+0x50]
    0x27ffe06: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27ffe0b: lea    rdi,[rbx+0x54]
    0x27ffe0f: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27ffe14: add    rbx,0x58
    0x27ffe18: mov    rdi,rbx
    0x27ffe1b: pop    rbx
    0x27ffe1c: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x27ffdf0";
}
// XP2 pending 0x2800190
GameCore::Unit::Reflection::Variants1::Variants1(GameCore::Unit::Reflection::Variants1 &&) {
    /* XP2 assembly
    0x2800190: push   r15
    0x2800192: push   r14
    0x2800194: push   rbx
    0x2800195: mov    rbx,rsi
    0x2800198: mov    r14,rdi
    0x280019b: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x28001a0: mov    rax,QWORD PTR [rbx+0x8]
    0x28001a4: mov    QWORD PTR [r14+0x8],rax
    0x28001a8: lea    r15,[r14+0x10]
    0x28001ac: lea    rsi,[rbx+0x10]
    0x28001b0: mov    rdi,r15
    0x28001b3: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x28001b8: mov    rax,QWORD PTR [rbx+0x48]
    0x28001bc: mov    QWORD PTR [r14+0x48],rax
    0x28001c0: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x28001c4: movups xmm1,XMMWORD PTR [rbx+0x28]
    0x28001c8: movups xmm2,XMMWORD PTR [rbx+0x38]
    0x28001cc: movups XMMWORD PTR [r14+0x38],xmm2
    0x28001d1: movups XMMWORD PTR [r14+0x28],xmm1
    0x28001d6: movups XMMWORD PTR [r14+0x18],xmm0
    0x28001db: lea    rdi,[r14+0x50]
    0x28001df: lea    rsi,[rbx+0x50]
    0x28001e3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28001e8: lea    rdi,[r14+0x54]
    0x28001ec: lea    rsi,[rbx+0x54]
    0x28001f0: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28001f5: lea    rdi,[r14+0x58]
    0x28001f9: lea    rsi,[rbx+0x58]
    0x28001fd: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2800202: movups xmm0,XMMWORD PTR [rbx+0xa6]
    0x2800209: movups XMMWORD PTR [r14+0xa6],xmm0
    0x2800211: movups xmm0,XMMWORD PTR [rbx+0x9c]
    0x2800218: movups XMMWORD PTR [r14+0x9c],xmm0
    0x2800220: movups xmm0,XMMWORD PTR [rbx+0x5c]
    0x2800224: movups xmm1,XMMWORD PTR [rbx+0x6c]
    0x2800228: movups xmm2,XMMWORD PTR [rbx+0x7c]
    0x280022c: movups xmm3,XMMWORD PTR [rbx+0x8c]
    0x2800233: movups XMMWORD PTR [r14+0x8c],xmm3
    0x280023b: movups XMMWORD PTR [r14+0x7c],xmm2
    0x2800240: movups XMMWORD PTR [r14+0x6c],xmm1
    0x2800245: movups XMMWORD PTR [r14+0x5c],xmm0
    0x280024a: pop    rbx
    0x280024b: pop    r14
    0x280024d: pop    r15
    0x280024f: ret
    0x2800250: mov    rbx,rax
    0x2800253: mov    rdi,r15
    0x2800256: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280025b: mov    rdi,rbx
    0x280025e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2800190";
}
// XP2 pending 0x2800890
GameCore::Unit::Reflection::Variants1::Variants1(const GameCore::Unit::Reflection::Variants1 &) {
    /* XP2 assembly
    0x2800890: push   r15
    0x2800892: push   r14
    0x2800894: push   rbx
    0x2800895: mov    rbx,rsi
    0x2800898: mov    r14,rdi
    0x280089b: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x28008a0: mov    rax,QWORD PTR [rbx+0x8]
    0x28008a4: mov    QWORD PTR [r14+0x8],rax
    0x28008a8: lea    r15,[r14+0x10]
    0x28008ac: lea    rsi,[rbx+0x10]
    0x28008b0: mov    rdi,r15
    0x28008b3: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x28008b8: mov    rax,QWORD PTR [rbx+0x48]
    0x28008bc: mov    QWORD PTR [r14+0x48],rax
    0x28008c0: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x28008c4: movups xmm1,XMMWORD PTR [rbx+0x28]
    0x28008c8: movups xmm2,XMMWORD PTR [rbx+0x38]
    0x28008cc: movups XMMWORD PTR [r14+0x38],xmm2
    0x28008d1: movups XMMWORD PTR [r14+0x28],xmm1
    0x28008d6: movups XMMWORD PTR [r14+0x18],xmm0
    0x28008db: lea    rdi,[r14+0x50]
    0x28008df: lea    rsi,[rbx+0x50]
    0x28008e3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28008e8: lea    rdi,[r14+0x54]
    0x28008ec: lea    rsi,[rbx+0x54]
    0x28008f0: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28008f5: lea    rdi,[r14+0x58]
    0x28008f9: lea    rsi,[rbx+0x58]
    0x28008fd: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2800902: movups xmm0,XMMWORD PTR [rbx+0xa6]
    0x2800909: movups XMMWORD PTR [r14+0xa6],xmm0
    0x2800911: movups xmm0,XMMWORD PTR [rbx+0x9c]
    0x2800918: movups XMMWORD PTR [r14+0x9c],xmm0
    0x2800920: movups xmm0,XMMWORD PTR [rbx+0x5c]
    0x2800924: movups xmm1,XMMWORD PTR [rbx+0x6c]
    0x2800928: movups xmm2,XMMWORD PTR [rbx+0x7c]
    0x280092c: movups xmm3,XMMWORD PTR [rbx+0x8c]
    0x2800933: movups XMMWORD PTR [r14+0x8c],xmm3
    0x280093b: movups XMMWORD PTR [r14+0x7c],xmm2
    0x2800940: movups XMMWORD PTR [r14+0x6c],xmm1
    0x2800945: movups XMMWORD PTR [r14+0x5c],xmm0
    0x280094a: pop    rbx
    0x280094b: pop    r14
    0x280094d: pop    r15
    0x280094f: ret
    0x2800950: mov    rbx,rax
    0x2800953: mov    rdi,r15
    0x2800956: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280095b: mov    rdi,rbx
    0x280095e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2800890";
}
// XP2 pending 0x2805ad0
GameCore::Unit::Reflection::Variants1 & GameCore::Unit::Reflection::Variants1::operator=(const GameCore::Unit::Reflection::Variants1 &) {
    /* XP2 assembly
    0x2805ad0: push   r14
    0x2805ad2: push   rbx
    0x2805ad3: push   rax
    0x2805ad4: mov    r14,rsi
    0x2805ad7: mov    rbx,rdi
    0x2805ada: movups xmm0,XMMWORD PTR [r14]
    0x2805ade: movups XMMWORD PTR [rbx],xmm0
    0x2805ae1: lea    rdi,[rbx+0x10]
    0x2805ae5: lea    rsi,[r14+0x10]
    0x2805ae9: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2805aee: movups xmm0,XMMWORD PTR [r14+0x18]
    0x2805af3: movups xmm1,XMMWORD PTR [r14+0x28]
    0x2805af8: movups xmm2,XMMWORD PTR [r14+0x38]
    0x2805afd: movups XMMWORD PTR [rbx+0x18],xmm0
    0x2805b01: movups XMMWORD PTR [rbx+0x28],xmm1
    0x2805b05: movups XMMWORD PTR [rbx+0x38],xmm2
    0x2805b09: mov    rax,QWORD PTR [r14+0x48]
    0x2805b0d: mov    QWORD PTR [rbx+0x48],rax
    0x2805b11: lea    rdi,[rbx+0x50]
    0x2805b15: lea    rsi,[r14+0x50]
    0x2805b19: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2805b1e: lea    rdi,[rbx+0x54]
    0x2805b22: lea    rsi,[r14+0x54]
    0x2805b26: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2805b2b: lea    rdi,[rbx+0x58]
    0x2805b2f: lea    rsi,[r14+0x58]
    0x2805b33: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2805b38: movups xmm0,XMMWORD PTR [r14+0x5c]
    0x2805b3d: movups xmm1,XMMWORD PTR [r14+0x6c]
    0x2805b42: movups xmm2,XMMWORD PTR [r14+0x7c]
    0x2805b47: movups xmm3,XMMWORD PTR [r14+0x8c]
    0x2805b4f: movups XMMWORD PTR [rbx+0x5c],xmm0
    0x2805b53: movups XMMWORD PTR [rbx+0x6c],xmm1
    0x2805b57: movups XMMWORD PTR [rbx+0x7c],xmm2
    0x2805b5b: movups XMMWORD PTR [rbx+0x8c],xmm3
    0x2805b62: movups xmm0,XMMWORD PTR [r14+0x9c]
    0x2805b6a: movups XMMWORD PTR [rbx+0x9c],xmm0
    0x2805b71: movups xmm0,XMMWORD PTR [r14+0xa6]
    0x2805b79: movups XMMWORD PTR [rbx+0xa6],xmm0
    0x2805b80: mov    rax,rbx
    0x2805b83: add    rsp,0x8
    0x2805b87: pop    rbx
    0x2805b88: pop    r14
    0x2805b8a: ret
    */
    throw "TODO: reconstruct 0x2805ad0";
}
#endif // XP2 scaffold
