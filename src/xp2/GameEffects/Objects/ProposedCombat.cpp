#include "xp2/GameEffects/Objects/ProposedCombat.hpp"

namespace xp2::GameEffects::Objects {

// XP2 pending 0x23ef200
// XP2 pending 0x23ef250
ProposedCombat::~ProposedCombat() {
    /* XP2 assembly
    0x23ef200: push   rbx
    0x23ef201: mov    rbx,rdi
    0x23ef204: mov    rax,QWORD PTR [rip+0x17318dd]        # 3b20ae8 <vtable for GameEffects::Objects::ProposedCombat+0xe95b8>
    0x23ef20b: lea    rcx,[rax+0x10]
    0x23ef20f: mov    QWORD PTR [rbx],rcx
    0x23ef212: lea    rcx,[rax+0x130]
    0x23ef219: mov    QWORD PTR [rbx+0xf8],rcx
    0x23ef220: lea    rcx,[rax+0x150]
    0x23ef227: mov    QWORD PTR [rbx+0x100],rcx
    0x23ef22e: add    rax,0x170
    0x23ef234: mov    QWORD PTR [rbx+0x108],rax
    0x23ef23b: lea    rdi,[rbx+0x110]
    0x23ef242: call   1e2dd50 <GameEffects::ProposedCombat::~ProposedCombat()@plt>
    0x23ef247: mov    rdi,rbx
    0x23ef24a: pop    rbx
    0x23ef24b: jmp    1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    */
    /* XP2 assembly
    0x23ef250: push   rbx
    0x23ef251: mov    rbx,rdi
    0x23ef254: call   1e6ef40 <GameEffects::Objects::ProposedCombat::~ProposedCombat()@plt>
    0x23ef259: mov    rdi,rbx
    0x23ef25c: pop    rbx
    0x23ef25d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23ef200);
}

// XP2 pending 0x23ef400
xp2::Type<"std::__1::string"> ProposedCombat::ToString() const {
    /* XP2 assembly
    0x23ef400: push   r15
    0x23ef402: push   r14
    0x23ef404: push   r13
    0x23ef406: push   r12
    0x23ef408: push   rbx
    0x23ef409: sub    rsp,0x120
    0x23ef410: mov    r12,rdi
    0x23ef413: lea    r14,[rsp+0x88]
    0x23ef41b: mov    rbx,QWORD PTR [rip+0x172de96]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23ef422: lea    r13,[rbx+0x40]
    0x23ef426: mov    QWORD PTR [rsp+0x18],r13
    0x23ef42b: lea    r15,[rsp+0x20]
    0x23ef430: mov    rax,QWORD PTR [rip+0x1728e11]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23ef437: lea    rcx,[rax+0x18]
    0x23ef43b: mov    QWORD PTR [rsp+0x8],rcx
    0x23ef440: add    rax,0x40
    0x23ef444: mov    QWORD PTR [rsp+0x88],rax
    0x23ef44c: mov    QWORD PTR [rsp+0x10],0x0
    0x23ef455: mov    rdi,r14
    0x23ef458: mov    rsi,r15
    0x23ef45b: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23ef460: mov    QWORD PTR [rsp+0x110],0x0
    0x23ef46c: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23ef471: mov    DWORD PTR [rsp+0x118],eax
    0x23ef478: lea    rax,[rbx+0x18]
    0x23ef47c: mov    QWORD PTR [rsp+0x8],rax
    0x23ef481: add    rbx,0x68
    0x23ef485: mov    QWORD PTR [rsp+0x88],rbx
    0x23ef48d: mov    QWORD PTR [rsp+0x18],r13
    0x23ef492: mov    rdi,r15
    0x23ef495: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23ef49a: mov    rax,QWORD PTR [rip+0x171d837]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23ef4a1: add    rax,0x10
    0x23ef4a5: mov    QWORD PTR [rsp+0x20],rax
    0x23ef4aa: xorps  xmm0,xmm0
    0x23ef4ad: movups XMMWORD PTR [rsp+0x70],xmm0
    0x23ef4b2: movups XMMWORD PTR [rsp+0x60],xmm0
    0x23ef4b7: mov    DWORD PTR [rsp+0x80],0x18
    0x23ef4c2: lea    rdi,[rsp+0x18]
    0x23ef4c7: lea    rsi,[rip+0xab5da6]        # 2ea5274 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb44>
    0x23ef4ce: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ef4d3: mov    rdi,r12
    0x23ef4d6: mov    rsi,r15
    0x23ef4d9: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23ef4de: lea    rdi,[rsp+0x8]
    0x23ef4e3: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ef4e8: mov    rax,r12
    0x23ef4eb: add    rsp,0x120
    0x23ef4f2: pop    rbx
    0x23ef4f3: pop    r12
    0x23ef4f5: pop    r13
    0x23ef4f7: pop    r14
    0x23ef4f9: pop    r15
    0x23ef4fb: ret
    0x23ef4fc: mov    rbx,rax
    0x23ef4ff: mov    rsi,QWORD PTR [rip+0x171fb32]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23ef506: add    rsi,0x8
    0x23ef50a: lea    rdi,[rsp+0x8]
    0x23ef50f: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23ef514: jmp    23ef519
    0x23ef516: mov    rbx,rax
    0x23ef519: mov    rdi,r14
    0x23ef51c: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23ef521: mov    rdi,rbx
    0x23ef524: call   1f76d40 <_Unwind_Resume@plt>
    0x23ef529: mov    rbx,rax
    0x23ef52c: lea    rdi,[rsp+0x8]
    0x23ef531: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ef536: mov    rdi,rbx
    0x23ef539: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23ef400);
}

} // namespace xp2::GameEffects::Objects
