#include "xp2/GameEffects/Objects/Belief.hpp"

namespace xp2::GameEffects::Objects {

// XP2 pending 0x23e86b0
Belief::~Belief() {
    /* XP2 assembly
    0x23e86b0: push   rbx
    0x23e86b1: mov    rbx,rdi
    0x23e86b4: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23e86b9: mov    rdi,rbx
    0x23e86bc: pop    rbx
    0x23e86bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23e86b0);
}

// XP2 pending 0x23e86f0
xp2::Type<"std::__1::string"> Belief::GetTypeName() const {
    /* XP2 assembly
    0x23e86f0: push   r14
    0x23e86f2: push   rbx
    0x23e86f3: push   rax
    0x23e86f4: mov    rbx,rdi
    0x23e86f7: xorps  xmm0,xmm0
    0x23e86fa: movups XMMWORD PTR [rbx],xmm0
    0x23e86fd: mov    QWORD PTR [rbx+0x10],0x0
    0x23e8705: lea    r14,[rip+0xabc89e]        # 2ea4faa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf87a>
    0x23e870c: mov    rdi,r14
    0x23e870f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e8714: mov    rdi,rbx
    0x23e8717: mov    rsi,r14
    0x23e871a: mov    rdx,rax
    0x23e871d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e8722: mov    rax,rbx
    0x23e8725: add    rsp,0x8
    0x23e8729: pop    rbx
    0x23e872a: pop    r14
    0x23e872c: ret
    */
    xp2::unimplemented(0x23e86f0);
}

// XP2 pending 0x23e8730
xp2::Type<"std::__1::string"> Belief::GetName() const {
    /* XP2 assembly
    0x23e8730: push   r14
    0x23e8732: push   rbx
    0x23e8733: push   rax
    0x23e8734: mov    r14,rsi
    0x23e8737: mov    rbx,rdi
    0x23e873a: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x23e873f: mov    esi,DWORD PTR [r14+0x110]
    0x23e8746: mov    rdi,rax
    0x23e8749: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x23e874e: test   rax,rax
    0x23e8751: je     23e876e
    0x23e8753: mov    rdi,rax
    0x23e8756: call   1fb4ba0 <GameCore::Definition::Belief::GetName() const@plt>
    0x23e875b: mov    r14,rax
    0x23e875e: xorps  xmm0,xmm0
    0x23e8761: movups XMMWORD PTR [rbx],xmm0
    0x23e8764: mov    QWORD PTR [rbx+0x10],0x0
    0x23e876c: jmp    23e8783
    0x23e876e: xorps  xmm0,xmm0
    0x23e8771: movups XMMWORD PTR [rbx],xmm0
    0x23e8774: mov    QWORD PTR [rbx+0x10],0x0
    0x23e877c: lea    r14,[rip+0xabc842]        # 2ea4fc5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf895>
    0x23e8783: mov    rdi,r14
    0x23e8786: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e878b: mov    rdi,rbx
    0x23e878e: mov    rsi,r14
    0x23e8791: mov    rdx,rax
    0x23e8794: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e8799: mov    rax,rbx
    0x23e879c: add    rsp,0x8
    0x23e87a0: pop    rbx
    0x23e87a1: pop    r14
    0x23e87a3: ret
    */
    xp2::unimplemented(0x23e8730);
}

// XP2 pending 0x23e88a0
xp2::Type<"std::__1::string"> Belief::ToString() const {
    /* XP2 assembly
    0x23e88a0: push   rbp
    0x23e88a1: push   r15
    0x23e88a3: push   r14
    0x23e88a5: push   r13
    0x23e88a7: push   r12
    0x23e88a9: push   rbx
    0x23e88aa: sub    rsp,0x118
    0x23e88b1: mov    r12,rsi
    0x23e88b4: mov    r15,rdi
    0x23e88b7: mov    rbx,QWORD PTR [r12+0x114]
    0x23e88bf: lea    rdi,[rsp+0x80]
    0x23e88c7: mov    r13,QWORD PTR [rip+0x17349ea]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23e88ce: lea    rbp,[r13+0x40]
    0x23e88d2: mov    QWORD PTR [rsp+0x10],rbp
    0x23e88d7: lea    r14,[rsp+0x18]
    0x23e88dc: mov    rax,QWORD PTR [rip+0x172f965]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23e88e3: lea    rcx,[rax+0x18]
    0x23e88e7: mov    QWORD PTR [rsp],rcx
    0x23e88eb: add    rax,0x40
    0x23e88ef: mov    QWORD PTR [rsp+0x80],rax
    0x23e88f7: mov    QWORD PTR [rsp+0x8],0x0
    0x23e8900: mov    rsi,r14
    0x23e8903: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23e8908: mov    QWORD PTR [rsp+0x108],0x0
    0x23e8914: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23e8919: mov    DWORD PTR [rsp+0x110],eax
    0x23e8920: lea    rax,[r13+0x18]
    0x23e8924: mov    QWORD PTR [rsp],rax
    0x23e8928: add    r13,0x68
    0x23e892c: mov    QWORD PTR [rsp+0x80],r13
    0x23e8934: mov    QWORD PTR [rsp+0x10],rbp
    0x23e8939: mov    rdi,r14
    0x23e893c: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23e8941: mov    rax,QWORD PTR [rip+0x1724390]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23e8948: add    rax,0x10
    0x23e894c: mov    QWORD PTR [rsp+0x18],rax
    0x23e8951: xorps  xmm0,xmm0
    0x23e8954: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23e8959: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23e895e: mov    DWORD PTR [rsp+0x78],0x18
    0x23e8966: lea    rdi,[rsp+0x10]
    0x23e896b: lea    rsi,[rip+0xabc662]        # 2ea4fd4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8a4>
    0x23e8972: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e8977: mov    esi,DWORD PTR [r12+0x110]
    0x23e897f: mov    rdi,rax
    0x23e8982: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23e8987: lea    rsi,[rip+0xb6fe47]        # 2f587d5 <Serialization::CurrentVersion+0x879>
    0x23e898e: mov    rdi,rax
    0x23e8991: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e8996: mov    rdi,rax
    0x23e8999: mov    esi,ebx
    0x23e899b: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23e89a0: lea    rsi,[rip+0xabc636]        # 2ea4fdd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8ad>
    0x23e89a7: mov    rdi,rax
    0x23e89aa: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e89af: shr    rbx,0x20
    0x23e89b3: mov    rdi,rax
    0x23e89b6: mov    esi,ebx
    0x23e89b8: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23e89bd: mov    rdi,r15
    0x23e89c0: mov    rsi,r14
    0x23e89c3: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23e89c8: mov    rdi,rsp
    0x23e89cb: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23e89d0: mov    rax,r15
    0x23e89d3: add    rsp,0x118
    0x23e89da: pop    rbx
    0x23e89db: pop    r12
    0x23e89dd: pop    r13
    0x23e89df: pop    r14
    0x23e89e1: pop    r15
    0x23e89e3: pop    rbp
    0x23e89e4: ret
    0x23e89e5: mov    rbx,rax
    0x23e89e8: mov    rsi,QWORD PTR [rip+0x1726649]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23e89ef: add    rsi,0x8
    0x23e89f3: mov    rdi,rsp
    0x23e89f6: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23e89fb: jmp    23e8a00
    0x23e89fd: mov    rbx,rax
    0x23e8a00: lea    rdi,[rsp+0x80]
    0x23e8a08: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23e8a0d: mov    rdi,rbx
    0x23e8a10: call   1f76d40 <_Unwind_Resume@plt>
    0x23e8a15: mov    rbx,rax
    0x23e8a18: mov    rdi,rsp
    0x23e8a1b: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23e8a20: mov    rdi,rbx
    0x23e8a23: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23e88a0);
}

// XP2 pending 0x23e8a40
bool Belief::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23e8a40: push   r15
    0x23e8a42: push   r14
    0x23e8a44: push   r12
    0x23e8a46: push   rbx
    0x23e8a47: push   rax
    0x23e8a48: mov    rbx,rsi
    0x23e8a4b: mov    r14,rdi
    0x23e8a4e: movabs r15,0x97665b84749f5abf
    0x23e8a58: movabs r12,0x4345c3b50983574e
    0x23e8a62: mov    rax,QWORD PTR [rbx]
    0x23e8a65: mov    rdi,rbx
    0x23e8a68: call   QWORD PTR [rax+0x10]
    0x23e8a6b: mov    rdi,rax
    0x23e8a6e: mov    rsi,rdx
    0x23e8a71: mov    rdx,r12
    0x23e8a74: mov    rcx,r15
    0x23e8a77: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23e8a7c: test   al,al
    0x23e8a7e: je     23e8a9b
    0x23e8a80: mov    ecx,DWORD PTR [r14+0x110]
    0x23e8a87: mov    edx,DWORD PTR [rbx+0x110]
    0x23e8a8d: mov    al,0x1
    0x23e8a8f: cmp    ecx,edx
    0x23e8a91: jl     23e8ae5
    0x23e8a93: cmp    edx,ecx
    0x23e8a95: jge    23e8ac0
    0x23e8a97: xor    eax,eax
    0x23e8a99: jmp    23e8ae5
    0x23e8a9b: mov    rax,QWORD PTR [rbx]
    0x23e8a9e: mov    rdi,rbx
    0x23e8aa1: call   QWORD PTR [rax+0x10]
    0x23e8aa4: mov    rdi,rax
    0x23e8aa7: mov    rsi,rdx
    0x23e8aaa: mov    rdx,r12
    0x23e8aad: mov    rcx,r15
    0x23e8ab0: add    rsp,0x8
    0x23e8ab4: pop    rbx
    0x23e8ab5: pop    r12
    0x23e8ab7: pop    r14
    0x23e8ab9: pop    r15
    0x23e8abb: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23e8ac0: mov    ecx,DWORD PTR [r14+0x114]
    0x23e8ac7: mov    edx,DWORD PTR [rbx+0x114]
    0x23e8acd: cmp    ecx,edx
    0x23e8acf: jl     23e8ae5
    0x23e8ad1: cmp    edx,ecx
    0x23e8ad3: jl     23e8a97
    0x23e8ad5: mov    eax,DWORD PTR [r14+0x118]
    0x23e8adc: cmp    eax,DWORD PTR [rbx+0x118]
    0x23e8ae2: setl   al
    0x23e8ae5: add    rsp,0x8
    0x23e8ae9: pop    rbx
    0x23e8aea: pop    r12
    0x23e8aec: pop    r14
    0x23e8aee: pop    r15
    0x23e8af0: ret
    */
    xp2::unimplemented(0x23e8a40);
}

} // namespace xp2::GameEffects::Objects
