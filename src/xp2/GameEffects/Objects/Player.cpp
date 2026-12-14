#include "xp2/GameEffects/Objects/Player.hpp"

namespace xp2::GameEffects::Objects {

// XP2 pending 0x23ed590
Player::~Player() {
    /* XP2 assembly
    0x23ed590: push   rbx
    0x23ed591: mov    rbx,rdi
    0x23ed594: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23ed599: mov    rdi,rbx
    0x23ed59c: pop    rbx
    0x23ed59d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23ed590);
}

// XP2 pending 0x23ed5f0
xp2::Type<"std::__1::string"> Player::GetTypeName() const {
    /* XP2 assembly
    0x23ed5f0: push   r14
    0x23ed5f2: push   rbx
    0x23ed5f3: push   rax
    0x23ed5f4: mov    rbx,rdi
    0x23ed5f7: xorps  xmm0,xmm0
    0x23ed5fa: movups XMMWORD PTR [rbx],xmm0
    0x23ed5fd: mov    QWORD PTR [rbx+0x10],0x0
    0x23ed605: lea    r14,[rip+0xab7b7d]        # 2ea5189 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa59>
    0x23ed60c: mov    rdi,r14
    0x23ed60f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ed614: mov    rdi,rbx
    0x23ed617: mov    rsi,r14
    0x23ed61a: mov    rdx,rax
    0x23ed61d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ed622: mov    rax,rbx
    0x23ed625: add    rsp,0x8
    0x23ed629: pop    rbx
    0x23ed62a: pop    r14
    0x23ed62c: ret
    */
    xp2::unimplemented(0x23ed5f0);
}

// XP2 pending 0x23ed630
xp2::Type<"std::__1::string"> Player::GetName() const {
    /* XP2 assembly
    0x23ed630: push   r14
    0x23ed632: push   rbx
    0x23ed633: push   rax
    0x23ed634: mov    rbx,rdi
    0x23ed637: mov    rax,QWORD PTR [rsi]
    0x23ed63a: mov    rdi,rsi
    0x23ed63d: call   QWORD PTR [rax+0xf8]
    0x23ed643: test   rax,rax
    0x23ed646: je     23ed655
    0x23ed648: mov    rdi,rax
    0x23ed64b: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x23ed650: mov    r14,rax
    0x23ed653: jmp    23ed65c
    0x23ed655: lea    r14,[rip+0xab7b48]        # 2ea51a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa74>
    0x23ed65c: xorps  xmm0,xmm0
    0x23ed65f: movups XMMWORD PTR [rbx],xmm0
    0x23ed662: mov    QWORD PTR [rbx+0x10],0x0
    0x23ed66a: mov    rdi,r14
    0x23ed66d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ed672: mov    rdi,rbx
    0x23ed675: mov    rsi,r14
    0x23ed678: mov    rdx,rax
    0x23ed67b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ed680: mov    rax,rbx
    0x23ed683: add    rsp,0x8
    0x23ed687: pop    rbx
    0x23ed688: pop    r14
    0x23ed68a: ret
    */
    xp2::unimplemented(0x23ed630);
}

// XP2 pending 0x23ed780
bool Player::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23ed780: push   r15
    0x23ed782: push   r14
    0x23ed784: push   r12
    0x23ed786: push   rbx
    0x23ed787: push   rax
    0x23ed788: mov    rbx,rsi
    0x23ed78b: mov    r14,rdi
    0x23ed78e: mov    rax,QWORD PTR [rbx]
    0x23ed791: mov    rdi,rbx
    0x23ed794: call   QWORD PTR [rax+0x10]
    0x23ed797: mov    r15,rax
    0x23ed79a: mov    r12,rdx
    0x23ed79d: mov    rax,QWORD PTR [r14]
    0x23ed7a0: mov    rdi,r14
    0x23ed7a3: call   QWORD PTR [rax+0x10]
    0x23ed7a6: mov    rcx,rdx
    0x23ed7a9: mov    rdi,r15
    0x23ed7ac: mov    rsi,r12
    0x23ed7af: mov    rdx,rax
    0x23ed7b2: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23ed7b7: test   al,al
    0x23ed7b9: je     23ed7d6
    0x23ed7bb: mov    ecx,DWORD PTR [r14+0x110]
    0x23ed7c2: mov    edx,DWORD PTR [rbx+0x110]
    0x23ed7c8: mov    al,0x1
    0x23ed7ca: cmp    ecx,edx
    0x23ed7cc: jl     23ed82f
    0x23ed7ce: cmp    edx,ecx
    0x23ed7d0: jge    23ed80a
    0x23ed7d2: xor    eax,eax
    0x23ed7d4: jmp    23ed82f
    0x23ed7d6: mov    rax,QWORD PTR [rbx]
    0x23ed7d9: mov    rdi,rbx
    0x23ed7dc: call   QWORD PTR [rax+0x10]
    0x23ed7df: mov    rbx,rax
    0x23ed7e2: mov    r15,rdx
    0x23ed7e5: mov    rax,QWORD PTR [r14]
    0x23ed7e8: mov    rdi,r14
    0x23ed7eb: call   QWORD PTR [rax+0x10]
    0x23ed7ee: mov    rcx,rdx
    0x23ed7f1: mov    rdi,rbx
    0x23ed7f4: mov    rsi,r15
    0x23ed7f7: mov    rdx,rax
    0x23ed7fa: add    rsp,0x8
    0x23ed7fe: pop    rbx
    0x23ed7ff: pop    r12
    0x23ed801: pop    r14
    0x23ed803: pop    r15
    0x23ed805: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23ed80a: mov    ecx,DWORD PTR [r14+0x114]
    0x23ed811: mov    edx,DWORD PTR [rbx+0x114]
    0x23ed817: cmp    ecx,edx
    0x23ed819: jl     23ed82f
    0x23ed81b: cmp    edx,ecx
    0x23ed81d: jl     23ed7d2
    0x23ed81f: mov    eax,DWORD PTR [r14+0x118]
    0x23ed826: cmp    eax,DWORD PTR [rbx+0x118]
    0x23ed82c: setl   al
    0x23ed82f: add    rsp,0x8
    0x23ed833: pop    rbx
    0x23ed834: pop    r12
    0x23ed836: pop    r14
    0x23ed838: pop    r15
    0x23ed83a: ret
    */
    xp2::unimplemented(0x23ed780);
}

// XP2 pending 0x23ed8c0
xp2::Type<"std::__1::string"> Player::ToString() const {
    /* XP2 assembly
    0x23ed8c0: push   rbp
    0x23ed8c1: push   r15
    0x23ed8c3: push   r14
    0x23ed8c5: push   r13
    0x23ed8c7: push   r12
    0x23ed8c9: push   rbx
    0x23ed8ca: sub    rsp,0x118
    0x23ed8d1: mov    r15,rsi
    0x23ed8d4: mov    r13,rdi
    0x23ed8d7: lea    r12,[rsp+0x80]
    0x23ed8df: mov    rbp,QWORD PTR [rip+0x172f9d2]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23ed8e6: lea    rbx,[rbp+0x40]
    0x23ed8ea: mov    QWORD PTR [rsp+0x10],rbx
    0x23ed8ef: lea    r14,[rsp+0x18]
    0x23ed8f4: mov    rax,QWORD PTR [rip+0x172a94d]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23ed8fb: lea    rcx,[rax+0x18]
    0x23ed8ff: mov    QWORD PTR [rsp],rcx
    0x23ed903: add    rax,0x40
    0x23ed907: mov    QWORD PTR [rsp+0x80],rax
    0x23ed90f: mov    QWORD PTR [rsp+0x8],0x0
    0x23ed918: mov    rdi,r12
    0x23ed91b: mov    rsi,r14
    0x23ed91e: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23ed923: mov    QWORD PTR [rsp+0x108],0x0
    0x23ed92f: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23ed934: mov    DWORD PTR [rsp+0x110],eax
    0x23ed93b: lea    rax,[rbp+0x18]
    0x23ed93f: mov    QWORD PTR [rsp],rax
    0x23ed943: add    rbp,0x68
    0x23ed947: mov    QWORD PTR [rsp+0x80],rbp
    0x23ed94f: mov    QWORD PTR [rsp+0x10],rbx
    0x23ed954: mov    rdi,r14
    0x23ed957: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23ed95c: mov    rax,QWORD PTR [rip+0x171f375]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23ed963: add    rax,0x10
    0x23ed967: mov    QWORD PTR [rsp+0x18],rax
    0x23ed96c: xorps  xmm0,xmm0
    0x23ed96f: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23ed974: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23ed979: mov    DWORD PTR [rsp+0x78],0x18
    0x23ed981: lea    rdi,[rsp+0x10]
    0x23ed986: lea    rsi,[rip+0xb6ae4a]        # 2f587d7 <Serialization::CurrentVersion+0x87b>
    0x23ed98d: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ed992: mov    esi,DWORD PTR [r15+0x110]
    0x23ed999: mov    rdi,rax
    0x23ed99c: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ed9a1: mov    rdi,r13
    0x23ed9a4: mov    rsi,r14
    0x23ed9a7: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23ed9ac: mov    rdi,rsp
    0x23ed9af: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ed9b4: mov    rax,r13
    0x23ed9b7: add    rsp,0x118
    0x23ed9be: pop    rbx
    0x23ed9bf: pop    r12
    0x23ed9c1: pop    r13
    0x23ed9c3: pop    r14
    0x23ed9c5: pop    r15
    0x23ed9c7: pop    rbp
    0x23ed9c8: ret
    0x23ed9c9: mov    rbx,rax
    0x23ed9cc: mov    rsi,QWORD PTR [rip+0x1721665]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23ed9d3: add    rsi,0x8
    0x23ed9d7: mov    rdi,rsp
    0x23ed9da: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23ed9df: jmp    23ed9e4
    0x23ed9e1: mov    rbx,rax
    0x23ed9e4: mov    rdi,r12
    0x23ed9e7: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23ed9ec: mov    rdi,rbx
    0x23ed9ef: call   1f76d40 <_Unwind_Resume@plt>
    0x23ed9f4: mov    rbx,rax
    0x23ed9f7: mov    rdi,rsp
    0x23ed9fa: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ed9ff: mov    rdi,rbx
    0x23eda02: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23ed8c0);
}

} // namespace xp2::GameEffects::Objects
