#include "xp2/GameEffects/LexicalConversion/functions.hpp"

namespace xp2::GameEffects::LexicalConversion {

// XP2 pending 0x233d410
bool Convert(const xp2::Type<"std::__1::string"> & from, int & to) {
    /* XP2 assembly
    0x233d410: push   rbx
    0x233d411: mov    rbx,rsi
    0x233d414: xor    esi,esi
    0x233d416: mov    edx,0xa
    0x233d41b: call   1e899a0 <std::__1::stoi(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, unsigned long*, int)@plt>
    0x233d420: mov    DWORD PTR [rbx],eax
    0x233d422: mov    al,0x1
    0x233d424: pop    rbx
    0x233d425: ret
    */
    xp2::unimplemented(0x233d410);
}

// XP2 pending 0x233d430
bool Convert(int from, xp2::Type<"std::__1::string"> & to) {
    /* XP2 assembly
    0x233d430: push   rbx
    0x233d431: sub    rsp,0x30
    0x233d435: mov    rbx,rsi
    0x233d438: mov    eax,edi
    0x233d43a: lea    rdi,[rsp+0x10]
    0x233d43f: mov    esi,eax
    0x233d441: call   1e974c0 <std::__1::to_string(int)@plt>
    0x233d446: test   BYTE PTR [rbx],0x1
    0x233d449: jne    233d463
    0x233d44b: lea    rdi,[rbx+0x1]
    0x233d44f: mov    BYTE PTR [rsp+0xf],0x0
    0x233d454: lea    rsi,[rsp+0xf]
    0x233d459: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233d45e: mov    BYTE PTR [rbx],0x0
    0x233d461: jmp    233d47e
    0x233d463: mov    rdi,QWORD PTR [rbx+0x10]
    0x233d467: mov    BYTE PTR [rsp+0xf],0x0
    0x233d46c: lea    rsi,[rsp+0xf]
    0x233d471: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233d476: mov    QWORD PTR [rbx+0x8],0x0
    0x233d47e: xor    esi,esi
    0x233d480: mov    rdi,rbx
    0x233d483: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x233d488: mov    rax,QWORD PTR [rsp+0x20]
    0x233d48d: mov    QWORD PTR [rbx+0x10],rax
    0x233d491: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x233d496: movups XMMWORD PTR [rbx],xmm0
    0x233d499: xorps  xmm0,xmm0
    0x233d49c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233d4a1: mov    QWORD PTR [rsp+0x20],0x0
    0x233d4aa: lea    rdi,[rsp+0x10]
    0x233d4af: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233d4b4: mov    al,0x1
    0x233d4b6: add    rsp,0x30
    0x233d4ba: pop    rbx
    0x233d4bb: ret
    0x233d4bc: mov    rdi,rax
    0x233d4bf: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x233d430);
}

// XP2 pending 0x233d4d0
bool Convert(float from, xp2::Type<"std::__1::string"> & to) {
    /* XP2 assembly
    0x233d4d0: push   rbx
    0x233d4d1: sub    rsp,0x30
    0x233d4d5: mov    rbx,rdi
    0x233d4d8: lea    rdi,[rsp+0x10]
    0x233d4dd: call   1f9e030 <std::__1::to_string(float)@plt>
    0x233d4e2: test   BYTE PTR [rbx],0x1
    0x233d4e5: jne    233d4ff
    0x233d4e7: lea    rdi,[rbx+0x1]
    0x233d4eb: mov    BYTE PTR [rsp+0xf],0x0
    0x233d4f0: lea    rsi,[rsp+0xf]
    0x233d4f5: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233d4fa: mov    BYTE PTR [rbx],0x0
    0x233d4fd: jmp    233d51a
    0x233d4ff: mov    rdi,QWORD PTR [rbx+0x10]
    0x233d503: mov    BYTE PTR [rsp+0xf],0x0
    0x233d508: lea    rsi,[rsp+0xf]
    0x233d50d: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233d512: mov    QWORD PTR [rbx+0x8],0x0
    0x233d51a: xor    esi,esi
    0x233d51c: mov    rdi,rbx
    0x233d51f: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x233d524: mov    rax,QWORD PTR [rsp+0x20]
    0x233d529: mov    QWORD PTR [rbx+0x10],rax
    0x233d52d: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x233d532: movups XMMWORD PTR [rbx],xmm0
    0x233d535: xorps  xmm0,xmm0
    0x233d538: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233d53d: mov    QWORD PTR [rsp+0x20],0x0
    0x233d546: lea    rdi,[rsp+0x10]
    0x233d54b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233d550: mov    al,0x1
    0x233d552: add    rsp,0x30
    0x233d556: pop    rbx
    0x233d557: ret
    0x233d558: mov    rdi,rax
    0x233d55b: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x233d4d0);
}

} // namespace xp2::GameEffects::LexicalConversion
