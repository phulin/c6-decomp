
#if 0 // XP2 scaffold
// GameCore::GameGreatPeople::Reflection::TimelineEntry1
// XP2 pending 0x27581e0
GameCore::GameGreatPeople::Reflection::TimelineEntry1::TimelineEntry1() {
    /* XP2 assembly
    0x27581e0: push   rbp
    0x27581e1: push   r15
    0x27581e3: push   r14
    0x27581e5: push   r13
    0x27581e7: push   r12
    0x27581e9: push   rbx
    0x27581ea: push   rax
    0x27581eb: mov    rbx,rdi
    0x27581ee: lea    r14,[rbx+0x18]
    0x27581f2: mov    rdi,r14
    0x27581f5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x27581fa: lea    r15,[rbx+0x20]
    0x27581fe: mov    rdi,r15
    0x2758201: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2758206: lea    r13,[rbx+0x28]
    0x275820a: mov    rdi,r13
    0x275820d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2758212: lea    rbp,[rbx+0x30]
    0x2758216: mov    rdi,rbp
    0x2758219: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x275821e: add    rbx,0x38
    0x2758222: mov    rdi,rbx
    0x2758225: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x275822a: add    rsp,0x8
    0x275822e: pop    rbx
    0x275822f: pop    r12
    0x2758231: pop    r13
    0x2758233: pop    r14
    0x2758235: pop    r15
    0x2758237: pop    rbp
    0x2758238: ret
    0x2758239: mov    r12,rax
    0x275823c: mov    rdi,rbp
    0x275823f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2758244: jmp    2758249
    0x2758246: mov    r12,rax
    0x2758249: mov    rdi,r13
    0x275824c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2758251: jmp    2758256
    0x2758253: mov    r12,rax
    0x2758256: mov    rdi,r15
    0x2758259: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x275825e: jmp    2758263
    0x2758260: mov    r12,rax
    0x2758263: mov    rdi,r14
    0x2758266: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x275826b: mov    rdi,r12
    0x275826e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27581e0";
}
// XP2 pending 0x27582b0
GameCore::GameGreatPeople::Reflection::TimelineEntry1::~TimelineEntry1() {
    /* XP2 assembly
    0x27582b0: push   rbx
    0x27582b1: mov    rbx,rdi
    0x27582b4: lea    rdi,[rbx+0x38]
    0x27582b8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27582bd: lea    rdi,[rbx+0x30]
    0x27582c1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27582c6: lea    rdi,[rbx+0x28]
    0x27582ca: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27582cf: lea    rdi,[rbx+0x20]
    0x27582d3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27582d8: add    rbx,0x18
    0x27582dc: mov    rdi,rbx
    0x27582df: pop    rbx
    0x27582e0: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x27582b0";
}
// XP2 pending 0x2758650
GameCore::GameGreatPeople::Reflection::TimelineEntry1::TimelineEntry1(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 &) {
    /* XP2 assembly
    0x2758650: push   rbp
    0x2758651: push   r15
    0x2758653: push   r14
    0x2758655: push   r13
    0x2758657: push   r12
    0x2758659: push   rbx
    0x275865a: push   rax
    0x275865b: mov    r13,rsi
    0x275865e: mov    rbx,rdi
    0x2758661: mov    rax,QWORD PTR [r13+0x10]
    0x2758665: mov    QWORD PTR [rbx+0x10],rax
    0x2758669: movups xmm0,XMMWORD PTR [r13+0x0]
    0x275866e: movups XMMWORD PTR [rbx],xmm0
    0x2758671: lea    r14,[rbx+0x18]
    0x2758675: lea    rsi,[r13+0x18]
    0x2758679: mov    rdi,r14
    0x275867c: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2758681: lea    r15,[rbx+0x20]
    0x2758685: lea    rsi,[r13+0x20]
    0x2758689: mov    rdi,r15
    0x275868c: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2758691: lea    r12,[rbx+0x28]
    0x2758695: lea    rsi,[r13+0x28]
    0x2758699: mov    rdi,r12
    0x275869c: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27586a1: lea    rbp,[rbx+0x30]
    0x27586a5: lea    rsi,[r13+0x30]
    0x27586a9: mov    rdi,rbp
    0x27586ac: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27586b1: add    rbx,0x38
    0x27586b5: add    r13,0x38
    0x27586b9: mov    rdi,rbx
    0x27586bc: mov    rsi,r13
    0x27586bf: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27586c4: add    rsp,0x8
    0x27586c8: pop    rbx
    0x27586c9: pop    r12
    0x27586cb: pop    r13
    0x27586cd: pop    r14
    0x27586cf: pop    r15
    0x27586d1: pop    rbp
    0x27586d2: ret
    0x27586d3: mov    rbx,rax
    0x27586d6: mov    rdi,rbp
    0x27586d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27586de: jmp    27586e3
    0x27586e0: mov    rbx,rax
    0x27586e3: mov    rdi,r12
    0x27586e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27586eb: jmp    27586f0
    0x27586ed: mov    rbx,rax
    0x27586f0: mov    rdi,r15
    0x27586f3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27586f8: jmp    27586fd
    0x27586fa: mov    rbx,rax
    0x27586fd: mov    rdi,r14
    0x2758700: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2758705: mov    rdi,rbx
    0x2758708: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2758650";
}
// XP2 pending 0x2758820
GameCore::GameGreatPeople::Reflection::TimelineEntry1::TimelineEntry1(GameCore::GameGreatPeople::Reflection::TimelineEntry1 &&) {
    /* XP2 assembly
    0x2758820: push   rbp
    0x2758821: push   r15
    0x2758823: push   r14
    0x2758825: push   r13
    0x2758827: push   r12
    0x2758829: push   rbx
    0x275882a: push   rax
    0x275882b: mov    r13,rsi
    0x275882e: mov    rbx,rdi
    0x2758831: mov    rax,QWORD PTR [r13+0x10]
    0x2758835: mov    QWORD PTR [rbx+0x10],rax
    0x2758839: movups xmm0,XMMWORD PTR [r13+0x0]
    0x275883e: movups XMMWORD PTR [rbx],xmm0
    0x2758841: lea    r14,[rbx+0x18]
    0x2758845: lea    rsi,[r13+0x18]
    0x2758849: mov    rdi,r14
    0x275884c: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2758851: lea    r15,[rbx+0x20]
    0x2758855: lea    rsi,[r13+0x20]
    0x2758859: mov    rdi,r15
    0x275885c: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2758861: lea    r12,[rbx+0x28]
    0x2758865: lea    rsi,[r13+0x28]
    0x2758869: mov    rdi,r12
    0x275886c: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2758871: lea    rbp,[rbx+0x30]
    0x2758875: lea    rsi,[r13+0x30]
    0x2758879: mov    rdi,rbp
    0x275887c: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2758881: add    rbx,0x38
    0x2758885: add    r13,0x38
    0x2758889: mov    rdi,rbx
    0x275888c: mov    rsi,r13
    0x275888f: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2758894: add    rsp,0x8
    0x2758898: pop    rbx
    0x2758899: pop    r12
    0x275889b: pop    r13
    0x275889d: pop    r14
    0x275889f: pop    r15
    0x27588a1: pop    rbp
    0x27588a2: ret
    0x27588a3: mov    rbx,rax
    0x27588a6: mov    rdi,rbp
    0x27588a9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27588ae: jmp    27588b3
    0x27588b0: mov    rbx,rax
    0x27588b3: mov    rdi,r12
    0x27588b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27588bb: jmp    27588c0
    0x27588bd: mov    rbx,rax
    0x27588c0: mov    rdi,r15
    0x27588c3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27588c8: jmp    27588cd
    0x27588ca: mov    rbx,rax
    0x27588cd: mov    rdi,r14
    0x27588d0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27588d5: mov    rdi,rbx
    0x27588d8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2758820";
}
// XP2 pending 0x27588f0
GameCore::GameGreatPeople::Reflection::TimelineEntry1 & GameCore::GameGreatPeople::Reflection::TimelineEntry1::operator=(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 &) {
    /* XP2 assembly
    0x27588f0: push   r14
    0x27588f2: push   rbx
    0x27588f3: push   rax
    0x27588f4: mov    rbx,rsi
    0x27588f7: mov    r14,rdi
    0x27588fa: mov    rax,QWORD PTR [rbx+0x10]
    0x27588fe: mov    QWORD PTR [r14+0x10],rax
    0x2758902: movups xmm0,XMMWORD PTR [rbx]
    0x2758905: movups XMMWORD PTR [r14],xmm0
    0x2758909: lea    rdi,[r14+0x18]
    0x275890d: lea    rsi,[rbx+0x18]
    0x2758911: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2758916: lea    rdi,[r14+0x20]
    0x275891a: lea    rsi,[rbx+0x20]
    0x275891e: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2758923: lea    rdi,[r14+0x28]
    0x2758927: lea    rsi,[rbx+0x28]
    0x275892b: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2758930: lea    rdi,[r14+0x30]
    0x2758934: lea    rsi,[rbx+0x30]
    0x2758938: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x275893d: lea    rdi,[r14+0x38]
    0x2758941: add    rbx,0x38
    0x2758945: mov    rsi,rbx
    0x2758948: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x275894d: mov    rax,r14
    0x2758950: add    rsp,0x8
    0x2758954: pop    rbx
    0x2758955: pop    r14
    0x2758957: ret
    */
    throw "TODO: reconstruct 0x27588f0";
}
// XP2 pending 0x2758aa0
GameCore::GameGreatPeople::Reflection::TimelineEntry1 & GameCore::GameGreatPeople::Reflection::TimelineEntry1::operator=(GameCore::GameGreatPeople::Reflection::TimelineEntry1 &&) {
    /* XP2 assembly
    0x2758aa0: push   r14
    0x2758aa2: push   rbx
    0x2758aa3: push   rax
    0x2758aa4: mov    rbx,rsi
    0x2758aa7: mov    r14,rdi
    0x2758aaa: mov    rax,QWORD PTR [rbx+0x10]
    0x2758aae: mov    QWORD PTR [r14+0x10],rax
    0x2758ab2: movups xmm0,XMMWORD PTR [rbx]
    0x2758ab5: movups XMMWORD PTR [r14],xmm0
    0x2758ab9: lea    rdi,[r14+0x18]
    0x2758abd: lea    rsi,[rbx+0x18]
    0x2758ac1: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2758ac6: lea    rdi,[r14+0x20]
    0x2758aca: lea    rsi,[rbx+0x20]
    0x2758ace: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2758ad3: lea    rdi,[r14+0x28]
    0x2758ad7: lea    rsi,[rbx+0x28]
    0x2758adb: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2758ae0: lea    rdi,[r14+0x30]
    0x2758ae4: lea    rsi,[rbx+0x30]
    0x2758ae8: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2758aed: lea    rdi,[r14+0x38]
    0x2758af1: add    rbx,0x38
    0x2758af5: mov    rsi,rbx
    0x2758af8: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2758afd: mov    rax,r14
    0x2758b00: add    rsp,0x8
    0x2758b04: pop    rbx
    0x2758b05: pop    r14
    0x2758b07: ret
    */
    throw "TODO: reconstruct 0x2758aa0";
}
// XP2 pending 0x27585a0
bool GameCore::GameGreatPeople::Reflection::TimelineEntry1::operator==(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 & rhs) const {
    /* XP2 assembly
    0x27585a0: push   r14
    0x27585a2: push   rbx
    0x27585a3: push   rax
    0x27585a4: mov    r14,rsi
    0x27585a7: mov    rbx,rdi
    0x27585aa: mov    eax,DWORD PTR [rbx]
    0x27585ac: cmp    eax,DWORD PTR [r14]
    0x27585af: jne    2758644
    0x27585b5: mov    eax,DWORD PTR [rbx+0x4]
    0x27585b8: cmp    eax,DWORD PTR [r14+0x4]
    0x27585bc: jne    2758644
    0x27585c2: mov    eax,DWORD PTR [rbx+0x8]
    0x27585c5: cmp    eax,DWORD PTR [r14+0x8]
    0x27585c9: jne    2758644
    0x27585cb: mov    eax,DWORD PTR [rbx+0xc]
    0x27585ce: cmp    eax,DWORD PTR [r14+0xc]
    0x27585d2: jne    2758644
    0x27585d4: mov    eax,DWORD PTR [rbx+0x10]
    0x27585d7: cmp    eax,DWORD PTR [r14+0x10]
    0x27585db: jne    2758644
    0x27585dd: mov    eax,DWORD PTR [rbx+0x14]
    0x27585e0: cmp    eax,DWORD PTR [r14+0x14]
    0x27585e4: jne    2758644
    0x27585e6: lea    rdi,[rbx+0x18]
    0x27585ea: lea    rsi,[r14+0x18]
    0x27585ee: call   1f4ec60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x27585f3: test   al,al
    0x27585f5: je     2758644
    0x27585f7: lea    rdi,[rbx+0x20]
    0x27585fb: lea    rsi,[r14+0x20]
    0x27585ff: call   1f4ec60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x2758604: test   al,al
    0x2758606: je     2758644
    0x2758608: lea    rdi,[rbx+0x28]
    0x275860c: lea    rsi,[r14+0x28]
    0x2758610: call   1f4ec60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x2758615: test   al,al
    0x2758617: je     2758644
    0x2758619: lea    rdi,[rbx+0x30]
    0x275861d: lea    rsi,[r14+0x30]
    0x2758621: call   1f4ec60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x2758626: test   al,al
    0x2758628: je     2758644
    0x275862a: add    rbx,0x38
    0x275862e: add    r14,0x38
    0x2758632: mov    rdi,rbx
    0x2758635: mov    rsi,r14
    0x2758638: add    rsp,0x8
    0x275863c: pop    rbx
    0x275863d: pop    r14
    0x275863f: jmp    1f4ec60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x2758644: xor    eax,eax
    0x2758646: add    rsp,0x8
    0x275864a: pop    rbx
    0x275864b: pop    r14
    0x275864d: ret
    */
    throw "TODO: reconstruct 0x27585a0";
}
// XP2 pending 0x27583f0
bool GameCore::GameGreatPeople::Reflection::TimelineEntry1::operator!=(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 & rhs) const {
    /* XP2 assembly
    0x27583f0: push   rax
    0x27583f1: call   1ea4820 <GameCore::GameGreatPeople::Reflection::TimelineEntry1::operator==(GameCore::GameGreatPeople::Reflection::TimelineEntry1 const&) const@plt>
    0x27583f6: xor    al,0x1
    0x27583f8: pop    rcx
    0x27583f9: ret
    */
    throw "TODO: reconstruct 0x27583f0";
}
#endif // XP2 scaffold
