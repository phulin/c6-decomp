#include "xp2/GameEffects/Objects/Team.hpp"

namespace xp2::GameEffects::Objects {

// XP2 pending 0x23ef800
Team::~Team() {
    /* XP2 assembly
    0x23ef800: push   rbx
    0x23ef801: mov    rbx,rdi
    0x23ef804: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23ef809: mov    rdi,rbx
    0x23ef80c: pop    rbx
    0x23ef80d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23ef800);
}

// XP2 pending 0x23ef840
xp2::Type<"std::__1::string"> Team::GetTypeName() const {
    /* XP2 assembly
    0x23ef840: push   r14
    0x23ef842: push   rbx
    0x23ef843: push   rax
    0x23ef844: mov    rbx,rdi
    0x23ef847: xorps  xmm0,xmm0
    0x23ef84a: movups XMMWORD PTR [rbx],xmm0
    0x23ef84d: mov    QWORD PTR [rbx+0x10],0x0
    0x23ef855: lea    r14,[rip+0xab5a27]        # 2ea5283 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb53>
    0x23ef85c: mov    rdi,r14
    0x23ef85f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ef864: mov    rdi,rbx
    0x23ef867: mov    rsi,r14
    0x23ef86a: mov    rdx,rax
    0x23ef86d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ef872: mov    rax,rbx
    0x23ef875: add    rsp,0x8
    0x23ef879: pop    rbx
    0x23ef87a: pop    r14
    0x23ef87c: ret
    */
    xp2::unimplemented(0x23ef840);
}

// XP2 pending 0x23ef880
xp2::Type<"std::__1::string"> Team::GetName() const {
    /* XP2 assembly
    0x23ef880: push   r14
    0x23ef882: push   rbx
    0x23ef883: sub    rsp,0x88
    0x23ef88a: mov    rbx,rsi
    0x23ef88d: mov    r14,rdi
    0x23ef890: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x23ef895: mov    edx,DWORD PTR [rbx+0x110]
    0x23ef89b: lea    rbx,[rsp+0x8]
    0x23ef8a0: mov    rdi,rbx
    0x23ef8a3: mov    rsi,rax
    0x23ef8a6: call   1efdcb0 <GameCore::Configuration::Game::Instance::GetTeamName(GameCore::TeamTypes) const@plt>
    0x23ef8ab: mov    rdi,rbx
    0x23ef8ae: call   1e68110 <Localization::String::toUTF8()@plt>
    0x23ef8b3: mov    rbx,rax
    0x23ef8b6: xorps  xmm0,xmm0
    0x23ef8b9: movups XMMWORD PTR [r14],xmm0
    0x23ef8bd: mov    QWORD PTR [r14+0x10],0x0
    0x23ef8c5: mov    rdi,rbx
    0x23ef8c8: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ef8cd: mov    rdi,r14
    0x23ef8d0: mov    rsi,rbx
    0x23ef8d3: mov    rdx,rax
    0x23ef8d6: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ef8db: lea    rdi,[rsp+0x8]
    0x23ef8e0: call   1e2f960 <Localization::String::~String()@plt>
    0x23ef8e5: mov    rax,r14
    0x23ef8e8: add    rsp,0x88
    0x23ef8ef: pop    rbx
    0x23ef8f0: pop    r14
    0x23ef8f2: ret
    0x23ef8f3: mov    rbx,rax
    0x23ef8f6: lea    rdi,[rsp+0x8]
    0x23ef8fb: call   1e2f960 <Localization::String::~String()@plt>
    0x23ef900: mov    rdi,rbx
    0x23ef903: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23ef880);
}

// XP2 pending 0x23efa00
bool Team::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23efa00: push   r15
    0x23efa02: push   r14
    0x23efa04: push   r12
    0x23efa06: push   rbx
    0x23efa07: push   rax
    0x23efa08: mov    rbx,rsi
    0x23efa0b: mov    r14,rdi
    0x23efa0e: mov    rax,QWORD PTR [rbx]
    0x23efa11: mov    rdi,rbx
    0x23efa14: call   QWORD PTR [rax+0x10]
    0x23efa17: mov    r15,rax
    0x23efa1a: mov    r12,rdx
    0x23efa1d: mov    rax,QWORD PTR [r14]
    0x23efa20: mov    rdi,r14
    0x23efa23: call   QWORD PTR [rax+0x10]
    0x23efa26: mov    rcx,rdx
    0x23efa29: mov    rdi,r15
    0x23efa2c: mov    rsi,r12
    0x23efa2f: mov    rdx,rax
    0x23efa32: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23efa37: test   al,al
    0x23efa39: je     23efa57
    0x23efa3b: mov    eax,DWORD PTR [r14+0x110]
    0x23efa42: cmp    eax,DWORD PTR [rbx+0x110]
    0x23efa48: setl   al
    0x23efa4b: add    rsp,0x8
    0x23efa4f: pop    rbx
    0x23efa50: pop    r12
    0x23efa52: pop    r14
    0x23efa54: pop    r15
    0x23efa56: ret
    0x23efa57: mov    rax,QWORD PTR [rbx]
    0x23efa5a: mov    rdi,rbx
    0x23efa5d: call   QWORD PTR [rax+0x10]
    0x23efa60: mov    rbx,rax
    0x23efa63: mov    r15,rdx
    0x23efa66: mov    rax,QWORD PTR [r14]
    0x23efa69: mov    rdi,r14
    0x23efa6c: call   QWORD PTR [rax+0x10]
    0x23efa6f: mov    rcx,rdx
    0x23efa72: mov    rdi,rbx
    0x23efa75: mov    rsi,r15
    0x23efa78: mov    rdx,rax
    0x23efa7b: add    rsp,0x8
    0x23efa7f: pop    rbx
    0x23efa80: pop    r12
    0x23efa82: pop    r14
    0x23efa84: pop    r15
    0x23efa86: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    */
    xp2::unimplemented(0x23efa00);
}

// XP2 pending 0x23efaf0
xp2::Type<"std::__1::string"> Team::ToString() const {
    /* XP2 assembly
    0x23efaf0: push   rbp
    0x23efaf1: push   r15
    0x23efaf3: push   r14
    0x23efaf5: push   r13
    0x23efaf7: push   r12
    0x23efaf9: push   rbx
    0x23efafa: sub    rsp,0x118
    0x23efb01: mov    r15,rsi
    0x23efb04: mov    r13,rdi
    0x23efb07: lea    r12,[rsp+0x80]
    0x23efb0f: mov    rbp,QWORD PTR [rip+0x172d7a2]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23efb16: lea    rbx,[rbp+0x40]
    0x23efb1a: mov    QWORD PTR [rsp+0x10],rbx
    0x23efb1f: lea    r14,[rsp+0x18]
    0x23efb24: mov    rax,QWORD PTR [rip+0x172871d]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23efb2b: lea    rcx,[rax+0x18]
    0x23efb2f: mov    QWORD PTR [rsp],rcx
    0x23efb33: add    rax,0x40
    0x23efb37: mov    QWORD PTR [rsp+0x80],rax
    0x23efb3f: mov    QWORD PTR [rsp+0x8],0x0
    0x23efb48: mov    rdi,r12
    0x23efb4b: mov    rsi,r14
    0x23efb4e: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23efb53: mov    QWORD PTR [rsp+0x108],0x0
    0x23efb5f: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23efb64: mov    DWORD PTR [rsp+0x110],eax
    0x23efb6b: lea    rax,[rbp+0x18]
    0x23efb6f: mov    QWORD PTR [rsp],rax
    0x23efb73: add    rbp,0x68
    0x23efb77: mov    QWORD PTR [rsp+0x80],rbp
    0x23efb7f: mov    QWORD PTR [rsp+0x10],rbx
    0x23efb84: mov    rdi,r14
    0x23efb87: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23efb8c: mov    rax,QWORD PTR [rip+0x171d145]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23efb93: add    rax,0x10
    0x23efb97: mov    QWORD PTR [rsp+0x18],rax
    0x23efb9c: xorps  xmm0,xmm0
    0x23efb9f: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23efba4: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23efba9: mov    DWORD PTR [rsp+0x78],0x18
    0x23efbb1: lea    rdi,[rsp+0x10]
    0x23efbb6: lea    rsi,[rip+0xab56df]        # 2ea529c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb6c>
    0x23efbbd: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23efbc2: mov    esi,DWORD PTR [r15+0x110]
    0x23efbc9: mov    rdi,rax
    0x23efbcc: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23efbd1: mov    rdi,r13
    0x23efbd4: mov    rsi,r14
    0x23efbd7: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23efbdc: mov    rdi,rsp
    0x23efbdf: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23efbe4: mov    rax,r13
    0x23efbe7: add    rsp,0x118
    0x23efbee: pop    rbx
    0x23efbef: pop    r12
    0x23efbf1: pop    r13
    0x23efbf3: pop    r14
    0x23efbf5: pop    r15
    0x23efbf7: pop    rbp
    0x23efbf8: ret
    0x23efbf9: mov    rbx,rax
    0x23efbfc: mov    rsi,QWORD PTR [rip+0x171f435]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23efc03: add    rsi,0x8
    0x23efc07: mov    rdi,rsp
    0x23efc0a: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23efc0f: jmp    23efc14
    0x23efc11: mov    rbx,rax
    0x23efc14: mov    rdi,r12
    0x23efc17: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23efc1c: mov    rdi,rbx
    0x23efc1f: call   1f76d40 <_Unwind_Resume@plt>
    0x23efc24: mov    rbx,rax
    0x23efc27: mov    rdi,rsp
    0x23efc2a: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23efc2f: mov    rdi,rbx
    0x23efc32: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23efaf0);
}

} // namespace xp2::GameEffects::Objects
