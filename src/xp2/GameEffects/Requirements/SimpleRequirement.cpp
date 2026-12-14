#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x233abb0
SimpleRequirement::~SimpleRequirement() {
    /* XP2 assembly
    0x233abb0: ud2
    */
    xp2::unimplemented(0x233abb0);
}

// XP2 pending 0x233ae30
const xp2::Type<"std::__1::string"> & SimpleRequirement::ToString() const {
    /* XP2 assembly
    0x233ae30: push   rbp
    0x233ae31: push   r15
    0x233ae33: push   r14
    0x233ae35: push   r13
    0x233ae37: push   r12
    0x233ae39: push   rbx
    0x233ae3a: sub    rsp,0x148
    0x233ae41: mov    rbx,rdi
    0x233ae44: mov    al,BYTE PTR [rbx+0x70]
    0x233ae47: test   al,0x1
    0x233ae49: jne    233ae52
    0x233ae4b: shr    al,1
    0x233ae4d: movzx  eax,al
    0x233ae50: jmp    233ae56
    0x233ae52: mov    rax,QWORD PTR [rbx+0x78]
    0x233ae56: lea    r14,[rbx+0x70]
    0x233ae5a: test   rax,rax
    0x233ae5d: jne    233afe6
    0x233ae63: lea    r12,[rsp+0xb0]
    0x233ae6b: mov    rbp,QWORD PTR [rip+0x17e2446]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x233ae72: lea    r13,[rbp+0x40]
    0x233ae76: mov    QWORD PTR [rsp+0x40],r13
    0x233ae7b: lea    r15,[rsp+0x48]
    0x233ae80: mov    rax,QWORD PTR [rip+0x17dd3c1]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x233ae87: lea    rcx,[rax+0x18]
    0x233ae8b: mov    QWORD PTR [rsp+0x30],rcx
    0x233ae90: add    rax,0x40
    0x233ae94: mov    QWORD PTR [rsp+0xb0],rax
    0x233ae9c: mov    QWORD PTR [rsp+0x38],0x0
    0x233aea5: mov    rdi,r12
    0x233aea8: mov    rsi,r15
    0x233aeab: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x233aeb0: mov    QWORD PTR [rsp+0x138],0x0
    0x233aebc: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x233aec1: mov    DWORD PTR [rsp+0x140],eax
    0x233aec8: lea    rax,[rbp+0x18]
    0x233aecc: mov    QWORD PTR [rsp+0x30],rax
    0x233aed1: add    rbp,0x68
    0x233aed5: mov    QWORD PTR [rsp+0xb0],rbp
    0x233aedd: mov    QWORD PTR [rsp+0x40],r13
    0x233aee2: mov    rdi,r15
    0x233aee5: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x233aeea: mov    rax,QWORD PTR [rip+0x17d1de7]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x233aef1: add    rax,0x10
    0x233aef5: mov    QWORD PTR [rsp+0x48],rax
    0x233aefa: xorps  xmm0,xmm0
    0x233aefd: movups XMMWORD PTR [rsp+0x98],xmm0
    0x233af05: movups XMMWORD PTR [rsp+0x88],xmm0
    0x233af0d: mov    DWORD PTR [rsp+0xa8],0x18
    0x233af18: mov    rax,QWORD PTR [rbx]
    0x233af1b: mov    rdi,rbx
    0x233af1e: call   QWORD PTR [rax+0x18]
    0x233af21: lea    rdi,[rsp+0x40]
    0x233af26: mov    esi,eax
    0x233af28: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x233af2d: lea    rsi,[rip+0xc16cca]        # 2f51bfe <typeinfo name for CoreComponentContainer<GameCore::Game::Component::IInstance>+0x63e>
    0x233af34: mov    rdi,rax
    0x233af37: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x233af3c: mov    r12,rax
    0x233af3f: mov    rdi,rbx
    0x233af42: call   1e229c0 <GameEffects::Requirements::SimpleRequirement::GetDefinition() const@plt>
    0x233af47: mov    rdi,QWORD PTR [rax]
    0x233af4a: mov    rax,QWORD PTR [rdi]
    0x233af4d: call   QWORD PTR [rax+0x10]
    0x233af50: mov    rdi,r12
    0x233af53: mov    rsi,rax
    0x233af56: call   1f2c200 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <char, std::__1::char_traits<char>, std::__1::allocator<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233af5b: lea    rdi,[rsp+0x10]
    0x233af60: mov    rsi,r15
    0x233af63: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x233af68: test   BYTE PTR [r14],0x1
    0x233af6c: jne    233af87
    0x233af6e: lea    rdi,[r14+0x1]
    0x233af72: mov    BYTE PTR [rsp+0xf],0x0
    0x233af77: lea    rsi,[rsp+0xf]
    0x233af7c: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233af81: mov    BYTE PTR [r14],0x0
    0x233af85: jmp    233afa5
    0x233af87: mov    rdi,QWORD PTR [rbx+0x80]
    0x233af8e: mov    BYTE PTR [rsp+0xf],0x0
    0x233af93: lea    rsi,[rsp+0xf]
    0x233af98: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233af9d: mov    QWORD PTR [rbx+0x78],0x0
    0x233afa5: xor    esi,esi
    0x233afa7: mov    rdi,r14
    0x233afaa: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x233afaf: mov    rax,QWORD PTR [rsp+0x20]
    0x233afb4: mov    QWORD PTR [r14+0x10],rax
    0x233afb8: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x233afbd: movups XMMWORD PTR [r14],xmm0
    0x233afc1: xorps  xmm0,xmm0
    0x233afc4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233afc9: mov    QWORD PTR [rsp+0x20],0x0
    0x233afd2: lea    rdi,[rsp+0x10]
    0x233afd7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233afdc: lea    rdi,[rsp+0x30]
    0x233afe1: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x233afe6: mov    rax,r14
    0x233afe9: add    rsp,0x148
    0x233aff0: pop    rbx
    0x233aff1: pop    r12
    0x233aff3: pop    r13
    0x233aff5: pop    r14
    0x233aff7: pop    r15
    0x233aff9: pop    rbp
    0x233affa: ret
    0x233affb: mov    rdi,rax
    0x233affe: call   1fcd1f0 <__clang_call_terminate>
    0x233b003: jmp    233b032
    0x233b005: mov    rbx,rax
    0x233b008: mov    rsi,QWORD PTR [rip+0x17d4029]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x233b00f: add    rsi,0x8
    0x233b013: lea    rdi,[rsp+0x30]
    0x233b018: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x233b01d: jmp    233b022
    0x233b01f: mov    rbx,rax
    0x233b022: mov    rdi,r12
    0x233b025: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x233b02a: mov    rdi,rbx
    0x233b02d: call   1f76d40 <_Unwind_Resume@plt>
    0x233b032: mov    rbx,rax
    0x233b035: lea    rdi,[rsp+0x30]
    0x233b03a: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x233b03f: mov    rdi,rbx
    0x233b042: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x233ae30);
}

// XP2 pending 0x233b050
void SimpleRequirement::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x233b050: ret
    */
    xp2::unimplemented(0x233b050);
}

} // namespace xp2::GameEffects::Requirements
