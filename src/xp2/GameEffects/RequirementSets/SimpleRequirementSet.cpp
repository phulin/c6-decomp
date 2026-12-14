#include "xp2/GameEffects/RequirementSets/SimpleRequirementSet.hpp"

namespace xp2::GameEffects::RequirementSets {

// XP2 pending 0x2336710
SimpleRequirementSet::~SimpleRequirementSet() {
    /* XP2 assembly
    0x2336710: ud2
    */
    xp2::unimplemented(0x2336710);
}

// XP2 pending 0x23372b0
const xp2::Type<"std::__1::string"> & SimpleRequirementSet::ToString() const {
    /* XP2 assembly
    0x23372b0: push   rbp
    0x23372b1: push   r15
    0x23372b3: push   r14
    0x23372b5: push   r13
    0x23372b7: push   r12
    0x23372b9: push   rbx
    0x23372ba: sub    rsp,0x148
    0x23372c1: mov    rbx,rdi
    0x23372c4: mov    al,BYTE PTR [rbx+0xa0]
    0x23372ca: test   al,0x1
    0x23372cc: jne    23372d5
    0x23372ce: shr    al,1
    0x23372d0: movzx  eax,al
    0x23372d3: jmp    23372dc
    0x23372d5: mov    rax,QWORD PTR [rbx+0xa8]
    0x23372dc: lea    r14,[rbx+0xa0]
    0x23372e3: test   rax,rax
    0x23372e6: jne    2337472
    0x23372ec: lea    r12,[rsp+0xb0]
    0x23372f4: mov    rbp,QWORD PTR [rip+0x17e5fbd]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23372fb: lea    r13,[rbp+0x40]
    0x23372ff: mov    QWORD PTR [rsp+0x40],r13
    0x2337304: lea    r15,[rsp+0x48]
    0x2337309: mov    rax,QWORD PTR [rip+0x17e0f38]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x2337310: lea    rcx,[rax+0x18]
    0x2337314: mov    QWORD PTR [rsp+0x30],rcx
    0x2337319: add    rax,0x40
    0x233731d: mov    QWORD PTR [rsp+0xb0],rax
    0x2337325: mov    QWORD PTR [rsp+0x38],0x0
    0x233732e: mov    rdi,r12
    0x2337331: mov    rsi,r15
    0x2337334: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x2337339: mov    QWORD PTR [rsp+0x138],0x0
    0x2337345: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x233734a: mov    DWORD PTR [rsp+0x140],eax
    0x2337351: lea    rax,[rbp+0x18]
    0x2337355: mov    QWORD PTR [rsp+0x30],rax
    0x233735a: add    rbp,0x68
    0x233735e: mov    QWORD PTR [rsp+0xb0],rbp
    0x2337366: mov    QWORD PTR [rsp+0x40],r13
    0x233736b: mov    rdi,r15
    0x233736e: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x2337373: mov    rax,QWORD PTR [rip+0x17d595e]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x233737a: add    rax,0x10
    0x233737e: mov    QWORD PTR [rsp+0x48],rax
    0x2337383: xorps  xmm0,xmm0
    0x2337386: movups XMMWORD PTR [rsp+0x98],xmm0
    0x233738e: movups XMMWORD PTR [rsp+0x88],xmm0
    0x2337396: mov    DWORD PTR [rsp+0xa8],0x18
    0x23373a1: mov    rax,QWORD PTR [rbx]
    0x23373a4: mov    rdi,rbx
    0x23373a7: call   QWORD PTR [rax+0x28]
    0x23373aa: lea    rdi,[rsp+0x40]
    0x23373af: mov    esi,eax
    0x23373b1: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23373b6: lea    rsi,[rip+0xc1a841]        # 2f51bfe <typeinfo name for CoreComponentContainer<GameCore::Game::Component::IInstance>+0x63e>
    0x23373bd: mov    rdi,rax
    0x23373c0: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23373c5: mov    r12,rax
    0x23373c8: mov    rdi,rbx
    0x23373cb: call   1e27760 <GameEffects::RequirementSets::SimpleRequirementSet::GetDefinition() const@plt>
    0x23373d0: mov    rdi,QWORD PTR [rax]
    0x23373d3: mov    rax,QWORD PTR [rdi]
    0x23373d6: call   QWORD PTR [rax+0x10]
    0x23373d9: mov    rdi,r12
    0x23373dc: mov    rsi,rax
    0x23373df: call   1f2c200 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <char, std::__1::char_traits<char>, std::__1::allocator<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x23373e4: lea    rdi,[rsp+0x10]
    0x23373e9: mov    rsi,r15
    0x23373ec: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23373f1: test   BYTE PTR [r14],0x1
    0x23373f5: jne    2337410
    0x23373f7: lea    rdi,[r14+0x1]
    0x23373fb: mov    BYTE PTR [rsp+0xf],0x0
    0x2337400: lea    rsi,[rsp+0xf]
    0x2337405: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233740a: mov    BYTE PTR [r14],0x0
    0x233740e: jmp    2337431
    0x2337410: mov    rdi,QWORD PTR [rbx+0xb0]
    0x2337417: mov    BYTE PTR [rsp+0xf],0x0
    0x233741c: lea    rsi,[rsp+0xf]
    0x2337421: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2337426: mov    QWORD PTR [rbx+0xa8],0x0
    0x2337431: xor    esi,esi
    0x2337433: mov    rdi,r14
    0x2337436: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x233743b: mov    rax,QWORD PTR [rsp+0x20]
    0x2337440: mov    QWORD PTR [r14+0x10],rax
    0x2337444: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x2337449: movups XMMWORD PTR [r14],xmm0
    0x233744d: xorps  xmm0,xmm0
    0x2337450: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2337455: mov    QWORD PTR [rsp+0x20],0x0
    0x233745e: lea    rdi,[rsp+0x10]
    0x2337463: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2337468: lea    rdi,[rsp+0x30]
    0x233746d: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x2337472: mov    rax,r14
    0x2337475: add    rsp,0x148
    0x233747c: pop    rbx
    0x233747d: pop    r12
    0x233747f: pop    r13
    0x2337481: pop    r14
    0x2337483: pop    r15
    0x2337485: pop    rbp
    0x2337486: ret
    0x2337487: mov    rdi,rax
    0x233748a: call   1fcd1f0 <__clang_call_terminate>
    0x233748f: jmp    23374be
    0x2337491: mov    rbx,rax
    0x2337494: mov    rsi,QWORD PTR [rip+0x17d7b9d]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x233749b: add    rsi,0x8
    0x233749f: lea    rdi,[rsp+0x30]
    0x23374a4: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23374a9: jmp    23374ae
    0x23374ab: mov    rbx,rax
    0x23374ae: mov    rdi,r12
    0x23374b1: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23374b6: mov    rdi,rbx
    0x23374b9: call   1f76d40 <_Unwind_Resume@plt>
    0x23374be: mov    rbx,rax
    0x23374c1: lea    rdi,[rsp+0x30]
    0x23374c6: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23374cb: mov    rdi,rbx
    0x23374ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23372b0);
}

// XP2 pending 0x23374e0
void SimpleRequirementSet::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23374e0: ret
    */
    xp2::unimplemented(0x23374e0);
}

} // namespace xp2::GameEffects::RequirementSets
