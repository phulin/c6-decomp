#include "xp2/GameEffects/Objects/Governor.hpp"

namespace xp2::GameEffects::Objects {

// XP2 pending 0x23ebc00
Governor::~Governor() {
    /* XP2 assembly
    0x23ebc00: push   rbx
    0x23ebc01: mov    rbx,rdi
    0x23ebc04: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23ebc09: mov    rdi,rbx
    0x23ebc0c: pop    rbx
    0x23ebc0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23ebc00);
}

// XP2 pending 0x23ebc40
xp2::Type<"std::__1::string"> Governor::GetTypeName() const {
    /* XP2 assembly
    0x23ebc40: push   r14
    0x23ebc42: push   rbx
    0x23ebc43: push   rax
    0x23ebc44: mov    rbx,rdi
    0x23ebc47: xorps  xmm0,xmm0
    0x23ebc4a: movups XMMWORD PTR [rbx],xmm0
    0x23ebc4d: mov    QWORD PTR [rbx+0x10],0x0
    0x23ebc55: lea    r14,[rip+0xab94b2]        # 2ea510e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf9de>
    0x23ebc5c: mov    rdi,r14
    0x23ebc5f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ebc64: mov    rdi,rbx
    0x23ebc67: mov    rsi,r14
    0x23ebc6a: mov    rdx,rax
    0x23ebc6d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ebc72: mov    rax,rbx
    0x23ebc75: add    rsp,0x8
    0x23ebc79: pop    rbx
    0x23ebc7a: pop    r14
    0x23ebc7c: ret
    */
    xp2::unimplemented(0x23ebc40);
}

// XP2 pending 0x23ebc80
xp2::Type<"std::__1::string"> Governor::GetName() const {
    /* XP2 assembly
    0x23ebc80: push   r14
    0x23ebc82: push   rbx
    0x23ebc83: push   rax
    0x23ebc84: mov    rbx,rdi
    0x23ebc87: mov    rdi,rsi
    0x23ebc8a: call   1e47150 <GameEffects::Objects::Governor::GetCity() const@plt>
    0x23ebc8f: test   rax,rax
    0x23ebc92: je     23ebca2
    0x23ebc94: mov    rcx,QWORD PTR [rax]
    0x23ebc97: mov    rdi,rax
    0x23ebc9a: call   QWORD PTR [rcx+0x30]
    0x23ebc9d: mov    r14,rax
    0x23ebca0: jmp    23ebca9
    0x23ebca2: lea    r14,[rip+0xab9482]        # 2ea512b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf9fb>
    0x23ebca9: xorps  xmm0,xmm0
    0x23ebcac: movups XMMWORD PTR [rbx],xmm0
    0x23ebcaf: mov    QWORD PTR [rbx+0x10],0x0
    0x23ebcb7: mov    rdi,r14
    0x23ebcba: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ebcbf: mov    rdi,rbx
    0x23ebcc2: mov    rsi,r14
    0x23ebcc5: mov    rdx,rax
    0x23ebcc8: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ebccd: mov    rax,rbx
    0x23ebcd0: add    rsp,0x8
    0x23ebcd4: pop    rbx
    0x23ebcd5: pop    r14
    0x23ebcd7: ret
    */
    xp2::unimplemented(0x23ebc80);
}

// XP2 pending 0x23ebeb0
xp2::Type<"std::__1::string"> Governor::ToString() const {
    /* XP2 assembly
    0x23ebeb0: push   rbp
    0x23ebeb1: push   r15
    0x23ebeb3: push   r14
    0x23ebeb5: push   r13
    0x23ebeb7: push   r12
    0x23ebeb9: push   rbx
    0x23ebeba: sub    rsp,0x128
    0x23ebec1: mov    r13,rsi
    0x23ebec4: mov    r15,rdi
    0x23ebec7: lea    r12,[rsp+0x90]
    0x23ebecf: mov    rbp,QWORD PTR [rip+0x17313e2]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23ebed6: lea    rbx,[rbp+0x40]
    0x23ebeda: mov    QWORD PTR [rsp+0x20],rbx
    0x23ebedf: lea    r14,[rsp+0x28]
    0x23ebee4: mov    rax,QWORD PTR [rip+0x172c35d]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23ebeeb: lea    rcx,[rax+0x18]
    0x23ebeef: mov    QWORD PTR [rsp+0x10],rcx
    0x23ebef4: add    rax,0x40
    0x23ebef8: mov    QWORD PTR [rsp+0x90],rax
    0x23ebf00: mov    QWORD PTR [rsp+0x18],0x0
    0x23ebf09: mov    rdi,r12
    0x23ebf0c: mov    rsi,r14
    0x23ebf0f: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23ebf14: mov    QWORD PTR [rsp+0x118],0x0
    0x23ebf20: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23ebf25: mov    DWORD PTR [rsp+0x120],eax
    0x23ebf2c: lea    rax,[rbp+0x18]
    0x23ebf30: mov    QWORD PTR [rsp+0x10],rax
    0x23ebf35: add    rbp,0x68
    0x23ebf39: mov    QWORD PTR [rsp+0x90],rbp
    0x23ebf41: mov    QWORD PTR [rsp+0x20],rbx
    0x23ebf46: mov    rdi,r14
    0x23ebf49: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23ebf4e: mov    rax,QWORD PTR [rip+0x1720d83]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23ebf55: add    rax,0x10
    0x23ebf59: mov    QWORD PTR [rsp+0x28],rax
    0x23ebf5e: xorps  xmm0,xmm0
    0x23ebf61: movups XMMWORD PTR [rsp+0x78],xmm0
    0x23ebf66: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23ebf6b: mov    DWORD PTR [rsp+0x88],0x18
    0x23ebf76: lea    r12,[rsp+0x20]
    0x23ebf7b: lea    rsi,[rip+0xab91ba]        # 2ea513c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa0c>
    0x23ebf82: mov    rdi,r12
    0x23ebf85: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ebf8a: mov    rbp,rax
    0x23ebf8d: lea    rbx,[r13+0x128]
    0x23ebf94: mov    rdi,rbx
    0x23ebf97: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23ebf9c: mov    rdi,rbp
    0x23ebf9f: mov    esi,eax
    0x23ebfa1: call   1f89f30 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(unsigned int)@plt>
    0x23ebfa6: lea    rsi,[rip+0xa46fae]        # 2e32f5b <typeinfo name for GameCore::AI::UnitProduction+0x8db>
    0x23ebfad: mov    rdi,rax
    0x23ebfb0: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ebfb5: lea    rsi,[rip+0xab905b]        # 2ea5017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8e7>
    0x23ebfbc: mov    rdi,rax
    0x23ebfbf: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ebfc4: mov    rbp,rax
    0x23ebfc7: mov    rdi,rbx
    0x23ebfca: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x23ebfcf: mov    rdi,rbp
    0x23ebfd2: mov    esi,eax
    0x23ebfd4: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ebfd9: mov    rdi,r13
    0x23ebfdc: call   1f1f640 <GameEffects::Objects::Governor::GetGovernor() const@plt>
    0x23ebfe1: mov    rbx,rax
    0x23ebfe4: test   rbx,rbx
    0x23ebfe7: je     23ec027
    0x23ebfe9: lea    rsi,[rip+0xab9031]        # 2ea5021 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8f1>
    0x23ebff0: mov    rdi,r12
    0x23ebff3: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ebff8: mov    r12,rax
    0x23ebffb: lea    rdi,[rsp+0x8]
    0x23ec000: mov    rsi,rbx
    0x23ec003: call   1f3e150 <GameCore::Governor::Instance::GetName() const@plt>
    0x23ec008: lea    rdi,[rsp+0x8]
    0x23ec00d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x23ec012: mov    rdi,r12
    0x23ec015: mov    rsi,rax
    0x23ec018: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ec01d: lea    rdi,[rsp+0x8]
    0x23ec022: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x23ec027: mov    rdi,r15
    0x23ec02a: mov    rsi,r14
    0x23ec02d: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23ec032: lea    rdi,[rsp+0x10]
    0x23ec037: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ec03c: mov    rax,r15
    0x23ec03f: add    rsp,0x128
    0x23ec046: pop    rbx
    0x23ec047: pop    r12
    0x23ec049: pop    r13
    0x23ec04b: pop    r14
    0x23ec04d: pop    r15
    0x23ec04f: pop    rbp
    0x23ec050: ret
    0x23ec051: jmp    23ec091
    0x23ec053: mov    rbx,rax
    0x23ec056: mov    rsi,QWORD PTR [rip+0x1722fdb]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23ec05d: add    rsi,0x8
    0x23ec061: lea    rdi,[rsp+0x10]
    0x23ec066: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23ec06b: jmp    23ec070
    0x23ec06d: mov    rbx,rax
    0x23ec070: mov    rdi,r12
    0x23ec073: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23ec078: mov    rdi,rbx
    0x23ec07b: call   1f76d40 <_Unwind_Resume@plt>
    0x23ec080: mov    rbx,rax
    0x23ec083: lea    rdi,[rsp+0x8]
    0x23ec088: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x23ec08d: jmp    23ec094
    0x23ec08f: jmp    23ec091
    0x23ec091: mov    rbx,rax
    0x23ec094: lea    rdi,[rsp+0x10]
    0x23ec099: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ec09e: mov    rdi,rbx
    0x23ec0a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23ebeb0);
}

} // namespace xp2::GameEffects::Objects
