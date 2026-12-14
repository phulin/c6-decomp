#if 0 // XP2 scaffold
// GameEffects::ArgumentDefinition
// XP2 pending 0x2439be0
c6::modifiers::ArgumentDefinition::~ArgumentDefinition() {
    /* XP2 assembly
    0x2439be0: push   rbx
    0x2439be1: mov    rbx,rdi
    0x2439be4: lea    rdi,[rbx+0x60]
    0x2439be8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2439bed: lea    rdi,[rbx+0x48]
    0x2439bf1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2439bf6: lea    rdi,[rbx+0x30]
    0x2439bfa: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2439bff: lea    rdi,[rbx+0x18]
    0x2439c03: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2439c08: mov    rdi,rbx
    0x2439c0b: pop    rbx
    0x2439c0c: jmp    1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    */
    throw "TODO: reconstruct 0x2439be0";
}
// XP2 pending 0x2456060
GameEffects::ArgumentDefinition & c6::modifiers::ArgumentDefinition::operator=(GameEffects::ArgumentDefinition &&) {
    /* XP2 assembly
    0x2456060: push   r15
    0x2456062: push   r14
    0x2456064: push   rbx
    0x2456065: sub    rsp,0x10
    0x2456069: mov    r14,rsi
    0x245606c: mov    rbx,rdi
    0x245606f: test   BYTE PTR [rbx],0x1
    0x2456072: jne    245608c
    0x2456074: lea    rdi,[rbx+0x1]
    0x2456078: mov    BYTE PTR [rsp+0x6],0x0
    0x245607d: lea    rsi,[rsp+0x6]
    0x2456082: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2456087: mov    BYTE PTR [rbx],0x0
    0x245608a: jmp    24560a7
    0x245608c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2456090: mov    BYTE PTR [rsp+0x7],0x0
    0x2456095: lea    rsi,[rsp+0x7]
    0x245609a: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x245609f: mov    QWORD PTR [rbx+0x8],0x0
    0x24560a7: xor    esi,esi
    0x24560a9: mov    rdi,rbx
    0x24560ac: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x24560b1: mov    rax,QWORD PTR [r14+0x10]
    0x24560b5: mov    QWORD PTR [rbx+0x10],rax
    0x24560b9: movups xmm0,XMMWORD PTR [r14]
    0x24560bd: movups XMMWORD PTR [rbx],xmm0
    0x24560c0: xorps  xmm0,xmm0
    0x24560c3: movups XMMWORD PTR [r14],xmm0
    0x24560c7: mov    QWORD PTR [r14+0x10],0x0
    0x24560cf: lea    r15,[rbx+0x18]
    0x24560d3: test   BYTE PTR [rbx+0x18],0x1
    0x24560d7: jne    24560f2
    0x24560d9: lea    rdi,[r15+0x1]
    0x24560dd: mov    BYTE PTR [rsp+0x8],0x0
    0x24560e2: lea    rsi,[rsp+0x8]
    0x24560e7: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x24560ec: mov    BYTE PTR [r15],0x0
    0x24560f0: jmp    245610d
    0x24560f2: mov    rdi,QWORD PTR [rbx+0x28]
    0x24560f6: mov    BYTE PTR [rsp+0x9],0x0
    0x24560fb: lea    rsi,[rsp+0x9]
    0x2456100: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2456105: mov    QWORD PTR [rbx+0x20],0x0
    0x245610d: xor    esi,esi
    0x245610f: mov    rdi,r15
    0x2456112: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x2456117: lea    rax,[r14+0x18]
    0x245611b: mov    rcx,QWORD PTR [rax+0x10]
    0x245611f: mov    QWORD PTR [r15+0x10],rcx
    0x2456123: movups xmm0,XMMWORD PTR [rax]
    0x2456126: movups XMMWORD PTR [r15],xmm0
    0x245612a: xorps  xmm0,xmm0
    0x245612d: movups XMMWORD PTR [rax],xmm0
    0x2456130: mov    QWORD PTR [rax+0x10],0x0
    0x2456138: lea    r15,[rbx+0x30]
    0x245613c: test   BYTE PTR [rbx+0x30],0x1
    0x2456140: jne    245615b
    0x2456142: lea    rdi,[r15+0x1]
    0x2456146: mov    BYTE PTR [rsp+0xa],0x0
    0x245614b: lea    rsi,[rsp+0xa]
    0x2456150: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2456155: mov    BYTE PTR [r15],0x0
    0x2456159: jmp    2456176
    0x245615b: mov    rdi,QWORD PTR [rbx+0x40]
    0x245615f: mov    BYTE PTR [rsp+0xb],0x0
    0x2456164: lea    rsi,[rsp+0xb]
    0x2456169: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x245616e: mov    QWORD PTR [rbx+0x38],0x0
    0x2456176: xor    esi,esi
    0x2456178: mov    rdi,r15
    0x245617b: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x2456180: lea    rax,[r14+0x30]
    0x2456184: mov    rcx,QWORD PTR [rax+0x10]
    0x2456188: mov    QWORD PTR [r15+0x10],rcx
    0x245618c: movups xmm0,XMMWORD PTR [rax]
    0x245618f: movups XMMWORD PTR [r15],xmm0
    0x2456193: xorps  xmm0,xmm0
    0x2456196: movups XMMWORD PTR [rax],xmm0
    0x2456199: mov    QWORD PTR [rax+0x10],0x0
    0x24561a1: lea    r15,[rbx+0x48]
    0x24561a5: test   BYTE PTR [rbx+0x48],0x1
    0x24561a9: jne    24561c4
    0x24561ab: lea    rdi,[r15+0x1]
    0x24561af: mov    BYTE PTR [rsp+0xc],0x0
    0x24561b4: lea    rsi,[rsp+0xc]
    0x24561b9: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x24561be: mov    BYTE PTR [r15],0x0
    0x24561c2: jmp    24561df
    0x24561c4: mov    rdi,QWORD PTR [rbx+0x58]
    0x24561c8: mov    BYTE PTR [rsp+0xd],0x0
    0x24561cd: lea    rsi,[rsp+0xd]
    0x24561d2: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x24561d7: mov    QWORD PTR [rbx+0x50],0x0
    0x24561df: xor    esi,esi
    0x24561e1: mov    rdi,r15
    0x24561e4: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x24561e9: lea    rax,[r14+0x48]
    0x24561ed: mov    rcx,QWORD PTR [rax+0x10]
    0x24561f1: mov    QWORD PTR [r15+0x10],rcx
    0x24561f5: movups xmm0,XMMWORD PTR [rax]
    0x24561f8: movups XMMWORD PTR [r15],xmm0
    0x24561fc: xorps  xmm0,xmm0
    0x24561ff: movups XMMWORD PTR [rax],xmm0
    0x2456202: mov    QWORD PTR [rax+0x10],0x0
    0x245620a: lea    r15,[rbx+0x60]
    0x245620e: test   BYTE PTR [rbx+0x60],0x1
    0x2456212: jne    245622d
    0x2456214: lea    rdi,[r15+0x1]
    0x2456218: mov    BYTE PTR [rsp+0xe],0x0
    0x245621d: lea    rsi,[rsp+0xe]
    0x2456222: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2456227: mov    BYTE PTR [r15],0x0
    0x245622b: jmp    2456248
    0x245622d: mov    rdi,QWORD PTR [rbx+0x70]
    0x2456231: mov    BYTE PTR [rsp+0xf],0x0
    0x2456236: lea    rsi,[rsp+0xf]
    0x245623b: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2456240: mov    QWORD PTR [rbx+0x68],0x0
    0x2456248: xor    esi,esi
    0x245624a: mov    rdi,r15
    0x245624d: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x2456252: add    r14,0x60
    0x2456256: mov    rax,QWORD PTR [r14+0x10]
    0x245625a: mov    QWORD PTR [r15+0x10],rax
    0x245625e: movups xmm0,XMMWORD PTR [r14]
    0x2456262: movups XMMWORD PTR [r15],xmm0
    0x2456266: xorps  xmm0,xmm0
    0x2456269: movups XMMWORD PTR [r14],xmm0
    0x245626d: mov    QWORD PTR [r14+0x10],0x0
    0x2456275: mov    rax,rbx
    0x2456278: add    rsp,0x10
    0x245627c: pop    rbx
    0x245627d: pop    r14
    0x245627f: pop    r15
    0x2456281: ret
    0x2456282: mov    rdi,rax
    0x2456285: call   1fcd1f0 <__clang_call_terminate>
    0x245628a: mov    rdi,rax
    0x245628d: call   1fcd1f0 <__clang_call_terminate>
    0x2456292: mov    rdi,rax
    0x2456295: call   1fcd1f0 <__clang_call_terminate>
    0x245629a: mov    rdi,rax
    0x245629d: call   1fcd1f0 <__clang_call_terminate>
    0x24562a2: mov    rdi,rax
    0x24562a5: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2456060";
}
// XP2 pending 0x24d0f70
GameEffects::ArgumentDefinition & c6::modifiers::ArgumentDefinition::operator=(const GameEffects::ArgumentDefinition &) {
    /* XP2 assembly
    0x24d0f70: push   r14
    0x24d0f72: push   rbx
    0x24d0f73: push   rax
    0x24d0f74: mov    rbx,rsi
    0x24d0f77: mov    r14,rdi
    0x24d0f7a: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x24d0f7f: lea    rdi,[r14+0x18]
    0x24d0f83: lea    rsi,[rbx+0x18]
    0x24d0f87: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x24d0f8c: lea    rdi,[r14+0x30]
    0x24d0f90: lea    rsi,[rbx+0x30]
    0x24d0f94: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x24d0f99: lea    rdi,[r14+0x48]
    0x24d0f9d: lea    rsi,[rbx+0x48]
    0x24d0fa1: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x24d0fa6: lea    rdi,[r14+0x60]
    0x24d0faa: add    rbx,0x60
    0x24d0fae: mov    rsi,rbx
    0x24d0fb1: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x24d0fb6: mov    rax,r14
    0x24d0fb9: add    rsp,0x8
    0x24d0fbd: pop    rbx
    0x24d0fbe: pop    r14
    0x24d0fc0: ret
    */
    throw "TODO: reconstruct 0x24d0f70";
}
#endif // XP2 scaffold
