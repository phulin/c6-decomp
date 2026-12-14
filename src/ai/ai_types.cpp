
#if 0 // XP2 scaffold
// GameCore::AI::SettleScoreInformation
// XP2 pending 0x2128200
GameCore::AI::SettleScoreInformation::SettleScoreInformation() {
    /* XP2 assembly
    0x2128200: push   r15
    0x2128202: push   r14
    0x2128204: push   rbx
    0x2128205: mov    rbx,rdi
    0x2128208: lea    rdi,[rbx+0x4]
    0x212820c: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2128211: lea    r14,[rbx+0x8]
    0x2128215: mov    rdi,r14
    0x2128218: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x212821d: lea    r15,[rbx+0x20]
    0x2128221: mov    rdi,r15
    0x2128224: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2128229: add    rbx,0x38
    0x212822d: mov    rdi,rbx
    0x2128230: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2128235: pop    rbx
    0x2128236: pop    r14
    0x2128238: pop    r15
    0x212823a: ret
    0x212823b: mov    rbx,rax
    0x212823e: mov    rdi,r15
    0x2128241: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2128246: jmp    212824b
    0x2128248: mov    rbx,rax
    0x212824b: mov    rdi,r14
    0x212824e: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2128253: mov    rdi,rbx
    0x2128256: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2128200";
}
// XP2 pending 0x21282c0
GameCore::AI::SettleScoreInformation::~SettleScoreInformation() {
    /* XP2 assembly
    0x21282c0: push   rbx
    0x21282c1: mov    rbx,rdi
    0x21282c4: lea    rdi,[rbx+0x38]
    0x21282c8: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21282cd: lea    rdi,[rbx+0x20]
    0x21282d1: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21282d6: add    rbx,0x8
    0x21282da: mov    rdi,rbx
    0x21282dd: pop    rbx
    0x21282de: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x21282c0";
}
// XP2 pending 0x2132510
GameCore::AI::SettleScoreInformation::SettleScoreInformation(const GameCore::AI::SettleScoreInformation &) {
    /* XP2 assembly
    0x2132510: push   r15
    0x2132512: push   r14
    0x2132514: push   r12
    0x2132516: push   rbx
    0x2132517: push   rax
    0x2132518: mov    r15,rsi
    0x213251b: mov    rbx,rdi
    0x213251e: mov    eax,DWORD PTR [r15]
    0x2132521: mov    DWORD PTR [rbx],eax
    0x2132523: lea    rdi,[rbx+0x4]
    0x2132527: lea    rsi,[r15+0x4]
    0x213252b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2132530: lea    r14,[rbx+0x8]
    0x2132534: lea    rsi,[r15+0x8]
    0x2132538: mov    rdi,r14
    0x213253b: call   1f1a6b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2132540: lea    r12,[rbx+0x20]
    0x2132544: lea    rsi,[r15+0x20]
    0x2132548: mov    rdi,r12
    0x213254b: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2132550: add    rbx,0x38
    0x2132554: add    r15,0x38
    0x2132558: mov    rdi,rbx
    0x213255b: mov    rsi,r15
    0x213255e: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2132563: add    rsp,0x8
    0x2132567: pop    rbx
    0x2132568: pop    r12
    0x213256a: pop    r14
    0x213256c: pop    r15
    0x213256e: ret
    0x213256f: mov    rbx,rax
    0x2132572: mov    rdi,r12
    0x2132575: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x213257a: jmp    213257f
    0x213257c: mov    rbx,rax
    0x213257f: mov    rdi,r14
    0x2132582: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2132587: mov    rdi,rbx
    0x213258a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2132510";
}
// XP2 pending 0x2132610
GameCore::AI::SettleScoreInformation::SettleScoreInformation(GameCore::AI::SettleScoreInformation &&) {
    /* XP2 assembly
    0x2132610: push   r15
    0x2132612: push   r14
    0x2132614: push   r12
    0x2132616: push   rbx
    0x2132617: push   rax
    0x2132618: mov    r15,rsi
    0x213261b: mov    rbx,rdi
    0x213261e: mov    eax,DWORD PTR [r15]
    0x2132621: mov    DWORD PTR [rbx],eax
    0x2132623: lea    rdi,[rbx+0x4]
    0x2132627: lea    rsi,[r15+0x4]
    0x213262b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2132630: lea    r14,[rbx+0x8]
    0x2132634: lea    rsi,[r15+0x8]
    0x2132638: mov    rdi,r14
    0x213263b: call   1fb1700 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2132640: lea    r12,[rbx+0x20]
    0x2132644: lea    rsi,[r15+0x20]
    0x2132648: mov    rdi,r12
    0x213264b: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2132650: add    rbx,0x38
    0x2132654: add    r15,0x38
    0x2132658: mov    rdi,rbx
    0x213265b: mov    rsi,r15
    0x213265e: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2132663: add    rsp,0x8
    0x2132667: pop    rbx
    0x2132668: pop    r12
    0x213266a: pop    r14
    0x213266c: pop    r15
    0x213266e: ret
    0x213266f: mov    rbx,rax
    0x2132672: mov    rdi,r12
    0x2132675: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x213267a: jmp    213267f
    0x213267c: mov    rbx,rax
    0x213267f: mov    rdi,r14
    0x2132682: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2132687: mov    rdi,rbx
    0x213268a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2132610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TriggeredTreeInfo
// XP2 pending 0x2103710
GameCore::AI::TriggeredTreeInfo::~TriggeredTreeInfo() {
    /* XP2 assembly
    0x2103710: push   rbx
    0x2103711: mov    rbx,rdi
    0x2103714: lea    rdi,[rbx+0x8]
    0x2103718: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x210371d: mov    rdi,rbx
    0x2103720: pop    rbx
    0x2103721: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2103710";
}
// XP2 pending 0x2112060
GameCore::AI::TriggeredTreeInfo & GameCore::AI::TriggeredTreeInfo::operator=(const GameCore::AI::TriggeredTreeInfo &) {
    /* XP2 assembly
    0x2112060: push   r14
    0x2112062: push   rbx
    0x2112063: push   rax
    0x2112064: mov    r14,rsi
    0x2112067: mov    rbx,rdi
    0x211206a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x211206f: lea    rdi,[rbx+0x8]
    0x2112073: lea    rsi,[r14+0x8]
    0x2112077: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x211207c: mov    eax,DWORD PTR [r14+0x10]
    0x2112080: mov    DWORD PTR [rbx+0x10],eax
    0x2112083: mov    rax,rbx
    0x2112086: add    rsp,0x8
    0x211208a: pop    rbx
    0x211208b: pop    r14
    0x211208d: ret
    */
    throw "TODO: reconstruct 0x2112060";
}
// XP2 pending 0x26e8bd0
GameCore::AI::TriggeredTreeInfo::TriggeredTreeInfo(const GameCore::AI::TriggeredTreeInfo &) {
    /* XP2 assembly
    0x26e8bd0: push   r14
    0x26e8bd2: push   rbx
    0x26e8bd3: push   rax
    0x26e8bd4: mov    rbx,rsi
    0x26e8bd7: mov    r14,rdi
    0x26e8bda: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e8bdf: lea    rdi,[r14+0x8]
    0x26e8be3: lea    rsi,[rbx+0x8]
    0x26e8be7: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e8bec: mov    eax,DWORD PTR [rbx+0x10]
    0x26e8bef: mov    DWORD PTR [r14+0x10],eax
    0x26e8bf3: add    rsp,0x8
    0x26e8bf7: pop    rbx
    0x26e8bf8: pop    r14
    0x26e8bfa: ret
    0x26e8bfb: mov    rbx,rax
    0x26e8bfe: mov    rdi,r14
    0x26e8c01: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e8c06: mov    rdi,rbx
    0x26e8c09: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e8bd0";
}
// XP2 pending 0x26e8c90
GameCore::AI::TriggeredTreeInfo::TriggeredTreeInfo(GameCore::AI::TriggeredTreeInfo &&) {
    /* XP2 assembly
    0x26e8c90: push   r14
    0x26e8c92: push   rbx
    0x26e8c93: push   rax
    0x26e8c94: mov    rbx,rsi
    0x26e8c97: mov    r14,rdi
    0x26e8c9a: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x26e8c9f: lea    rdi,[r14+0x8]
    0x26e8ca3: lea    rsi,[rbx+0x8]
    0x26e8ca7: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x26e8cac: mov    eax,DWORD PTR [rbx+0x10]
    0x26e8caf: mov    DWORD PTR [r14+0x10],eax
    0x26e8cb3: add    rsp,0x8
    0x26e8cb7: pop    rbx
    0x26e8cb8: pop    r14
    0x26e8cba: ret
    0x26e8cbb: mov    rbx,rax
    0x26e8cbe: mov    rdi,r14
    0x26e8cc1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e8cc6: mov    rdi,rbx
    0x26e8cc9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e8c90";
}
// XP2 pending 0x21036b0
GameCore::AI::TriggeredTreeInfo::TriggeredTreeInfo() {
    /* XP2 assembly
    0x21036b0: push   r14
    0x21036b2: push   rbx
    0x21036b3: push   rax
    0x21036b4: mov    rbx,rdi
    0x21036b7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21036bc: lea    rdi,[rbx+0x8]
    0x21036c0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21036c5: mov    DWORD PTR [rbx+0x10],0x3
    0x21036cc: add    rsp,0x8
    0x21036d0: pop    rbx
    0x21036d1: pop    r14
    0x21036d3: ret
    0x21036d4: mov    r14,rax
    0x21036d7: mov    rdi,rbx
    0x21036da: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21036df: mov    rdi,r14
    0x21036e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21036b0";
}
#endif // XP2 scaffold
