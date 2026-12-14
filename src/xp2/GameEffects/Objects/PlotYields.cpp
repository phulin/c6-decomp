#include "xp2/GameEffects/Objects/PlotYields.hpp"

namespace xp2::GameEffects::Objects {

// XP2 pending 0x23ede20
GameEffects::ModifierObjectTypeId PlotYields::GetTypeId() const {
    /* XP2 assembly
    0x23ede20: movabs rax,0x4003d094d30ce7a4
    0x23ede2a: movabs rdx,0xf7ff8c89c67b0fa9
    0x23ede34: ret
    */
    xp2::unimplemented(0x23ede20);
}

// XP2 pending 0x23ede40
xp2::Type<"std::__1::string"> PlotYields::GetTypeName() const {
    /* XP2 assembly
    0x23ede40: push   r14
    0x23ede42: push   rbx
    0x23ede43: push   rax
    0x23ede44: mov    rbx,rdi
    0x23ede47: xorps  xmm0,xmm0
    0x23ede4a: movups XMMWORD PTR [rbx],xmm0
    0x23ede4d: mov    QWORD PTR [rbx+0x10],0x0
    0x23ede55: lea    r14,[rip+0xab7357]        # 2ea51b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa83>
    0x23ede5c: mov    rdi,r14
    0x23ede5f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ede64: mov    rdi,rbx
    0x23ede67: mov    rsi,r14
    0x23ede6a: mov    rdx,rax
    0x23ede6d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ede72: mov    rax,rbx
    0x23ede75: add    rsp,0x8
    0x23ede79: pop    rbx
    0x23ede7a: pop    r14
    0x23ede7c: ret
    */
    xp2::unimplemented(0x23ede40);
}

// XP2 pending 0x23ede80
xp2::Type<"std::__1::string"> PlotYields::GetName() const {
    /* XP2 assembly
    0x23ede80: push   r14
    0x23ede82: push   rbx
    0x23ede83: push   rax
    0x23ede84: mov    rbx,rdi
    0x23ede87: xorps  xmm0,xmm0
    0x23ede8a: movups XMMWORD PTR [rbx],xmm0
    0x23ede8d: mov    QWORD PTR [rbx+0x10],0x0
    0x23ede95: lea    r14,[rip+0xaa8d73]        # 2e96c0f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x14df>
    0x23ede9c: mov    rdi,r14
    0x23ede9f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23edea4: mov    rdi,rbx
    0x23edea7: mov    rsi,r14
    0x23edeaa: mov    rdx,rax
    0x23edead: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23edeb2: mov    rax,rbx
    0x23edeb5: add    rsp,0x8
    0x23edeb9: pop    rbx
    0x23edeba: pop    r14
    0x23edebc: ret
    */
    xp2::unimplemented(0x23ede80);
}

// XP2 pending 0x23ee010
xp2::Type<"std::__1::string"> PlotYields::ToString() const {
    /* XP2 assembly
    0x23ee010: push   r15
    0x23ee012: push   r14
    0x23ee014: push   r13
    0x23ee016: push   r12
    0x23ee018: push   rbx
    0x23ee019: sub    rsp,0x120
    0x23ee020: mov    r12,rdi
    0x23ee023: lea    r14,[rsp+0x88]
    0x23ee02b: mov    rbx,QWORD PTR [rip+0x172f286]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23ee032: lea    r13,[rbx+0x40]
    0x23ee036: mov    QWORD PTR [rsp+0x18],r13
    0x23ee03b: lea    r15,[rsp+0x20]
    0x23ee040: mov    rax,QWORD PTR [rip+0x172a201]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23ee047: lea    rcx,[rax+0x18]
    0x23ee04b: mov    QWORD PTR [rsp+0x8],rcx
    0x23ee050: add    rax,0x40
    0x23ee054: mov    QWORD PTR [rsp+0x88],rax
    0x23ee05c: mov    QWORD PTR [rsp+0x10],0x0
    0x23ee065: mov    rdi,r14
    0x23ee068: mov    rsi,r15
    0x23ee06b: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23ee070: mov    QWORD PTR [rsp+0x110],0x0
    0x23ee07c: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23ee081: mov    DWORD PTR [rsp+0x118],eax
    0x23ee088: lea    rax,[rbx+0x18]
    0x23ee08c: mov    QWORD PTR [rsp+0x8],rax
    0x23ee091: add    rbx,0x68
    0x23ee095: mov    QWORD PTR [rsp+0x88],rbx
    0x23ee09d: mov    QWORD PTR [rsp+0x18],r13
    0x23ee0a2: mov    rdi,r15
    0x23ee0a5: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23ee0aa: mov    rax,QWORD PTR [rip+0x171ec27]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23ee0b1: add    rax,0x10
    0x23ee0b5: mov    QWORD PTR [rsp+0x20],rax
    0x23ee0ba: xorps  xmm0,xmm0
    0x23ee0bd: movups XMMWORD PTR [rsp+0x70],xmm0
    0x23ee0c2: movups XMMWORD PTR [rsp+0x60],xmm0
    0x23ee0c7: mov    DWORD PTR [rsp+0x80],0x18
    0x23ee0d2: lea    rdi,[rsp+0x18]
    0x23ee0d7: lea    rsi,[rip+0xaa8b31]        # 2e96c0f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x14df>
    0x23ee0de: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ee0e3: mov    rdi,r12
    0x23ee0e6: mov    rsi,r15
    0x23ee0e9: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23ee0ee: lea    rdi,[rsp+0x8]
    0x23ee0f3: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ee0f8: mov    rax,r12
    0x23ee0fb: add    rsp,0x120
    0x23ee102: pop    rbx
    0x23ee103: pop    r12
    0x23ee105: pop    r13
    0x23ee107: pop    r14
    0x23ee109: pop    r15
    0x23ee10b: ret
    0x23ee10c: mov    rbx,rax
    0x23ee10f: mov    rsi,QWORD PTR [rip+0x1720f22]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23ee116: add    rsi,0x8
    0x23ee11a: lea    rdi,[rsp+0x8]
    0x23ee11f: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23ee124: jmp    23ee129
    0x23ee126: mov    rbx,rax
    0x23ee129: mov    rdi,r14
    0x23ee12c: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23ee131: mov    rdi,rbx
    0x23ee134: call   1f76d40 <_Unwind_Resume@plt>
    0x23ee139: mov    rbx,rax
    0x23ee13c: lea    rdi,[rsp+0x8]
    0x23ee141: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ee146: mov    rdi,rbx
    0x23ee149: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23ee010);
}

// XP2 pending 0x23ee150
bool PlotYields::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23ee150: push   rbp
    0x23ee151: push   r15
    0x23ee153: push   r14
    0x23ee155: push   r12
    0x23ee157: push   rbx
    0x23ee158: mov    rbx,rsi
    0x23ee15b: mov    r12,rdi
    0x23ee15e: movabs r14,0xf7ff8c89c67b0fa9
    0x23ee168: movabs r15,0x4003d094d30ce7a4
    0x23ee172: mov    rax,QWORD PTR [rbx]
    0x23ee175: mov    rdi,rbx
    0x23ee178: call   QWORD PTR [rax+0x10]
    0x23ee17b: mov    rdi,rax
    0x23ee17e: mov    rsi,rdx
    0x23ee181: mov    rdx,r15
    0x23ee184: mov    rcx,r14
    0x23ee187: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23ee18c: test   al,al
    0x23ee18e: je     23ee1b1
    0x23ee190: mov    rdi,r12
    0x23ee193: call   1f56b20 <GameEffects::Objects::ModifierObject::GetInstanceId() const@plt>
    0x23ee198: mov    ebp,eax
    0x23ee19a: mov    rax,QWORD PTR [rbx]
    0x23ee19d: mov    rdi,rbx
    0x23ee1a0: call   QWORD PTR [rax+0x28]
    0x23ee1a3: cmp    ebp,eax
    0x23ee1a5: setl   al
    0x23ee1a8: pop    rbx
    0x23ee1a9: pop    r12
    0x23ee1ab: pop    r14
    0x23ee1ad: pop    r15
    0x23ee1af: pop    rbp
    0x23ee1b0: ret
    0x23ee1b1: mov    rax,QWORD PTR [rbx]
    0x23ee1b4: mov    rdi,rbx
    0x23ee1b7: call   QWORD PTR [rax+0x10]
    0x23ee1ba: mov    rdi,rax
    0x23ee1bd: mov    rsi,rdx
    0x23ee1c0: mov    rdx,r15
    0x23ee1c3: mov    rcx,r14
    0x23ee1c6: pop    rbx
    0x23ee1c7: pop    r12
    0x23ee1c9: pop    r14
    0x23ee1cb: pop    r15
    0x23ee1cd: pop    rbp
    0x23ee1ce: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    */
    xp2::unimplemented(0x23ee150);
}

// XP2 pending 0x2438c80
// XP2 pending 0x2438d00
PlotYields::~PlotYields() {
    /* XP2 assembly
    0x2438c80: push   rbx
    0x2438c81: mov    rbx,rdi
    0x2438c84: mov    rax,QWORD PTR [rip+0x16d7e75]        # 3b10b00 <vtable for GameEffects::Objects::PlotYields+0xd99b0>
    0x2438c8b: lea    rcx,[rax+0x10]
    0x2438c8f: mov    QWORD PTR [rbx],rcx
    0x2438c92: lea    rcx,[rax+0x170]
    0x2438c99: mov    QWORD PTR [rbx+0xf8],rcx
    0x2438ca0: lea    rcx,[rax+0x198]
    0x2438ca7: mov    QWORD PTR [rbx+0x100],rcx
    0x2438cae: lea    rcx,[rax+0x1b8]
    0x2438cb5: mov    QWORD PTR [rbx+0x108],rcx
    0x2438cbc: lea    rcx,[rax+0x1e0]
    0x2438cc3: mov    QWORD PTR [rbx+0x110],rcx
    0x2438cca: lea    rcx,[rax+0x210]
    0x2438cd1: mov    QWORD PTR [rbx+0x118],rcx
    0x2438cd8: add    rax,0x230
    0x2438cde: mov    QWORD PTR [rbx+0x120],rax
    0x2438ce5: lea    rdi,[rbx+0x128]
    0x2438cec: call   1e6e290 <GameEffects::PlotYieldData::~PlotYieldData()@plt>
    0x2438cf1: mov    rdi,rbx
    0x2438cf4: pop    rbx
    0x2438cf5: jmp    1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    */
    /* XP2 assembly
    0x2438d00: push   rbx
    0x2438d01: mov    rbx,rdi
    0x2438d04: call   1e3f320 <GameEffects::Objects::PlotYields::~PlotYields()@plt>
    0x2438d09: mov    rdi,rbx
    0x2438d0c: pop    rbx
    0x2438d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438c80);
}

} // namespace xp2::GameEffects::Objects
