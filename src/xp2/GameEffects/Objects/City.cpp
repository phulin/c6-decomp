#include "xp2/GameEffects/Objects/City.hpp"

namespace xp2::GameEffects::Objects {

// XP2 pending 0x23e8ea0
City::~City() {
    /* XP2 assembly
    0x23e8ea0: push   rbx
    0x23e8ea1: mov    rbx,rdi
    0x23e8ea4: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23e8ea9: mov    rdi,rbx
    0x23e8eac: pop    rbx
    0x23e8ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23e8ea0);
}

// XP2 pending 0x23e8f50
xp2::Type<"std::__1::string"> City::GetTypeName() const {
    /* XP2 assembly
    0x23e8f50: push   r14
    0x23e8f52: push   rbx
    0x23e8f53: push   rax
    0x23e8f54: mov    rbx,rdi
    0x23e8f57: xorps  xmm0,xmm0
    0x23e8f5a: movups XMMWORD PTR [rbx],xmm0
    0x23e8f5d: mov    QWORD PTR [rbx+0x10],0x0
    0x23e8f65: lea    r14,[rip+0xabc07e]        # 2ea4fea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8ba>
    0x23e8f6c: mov    rdi,r14
    0x23e8f6f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e8f74: mov    rdi,rbx
    0x23e8f77: mov    rsi,r14
    0x23e8f7a: mov    rdx,rax
    0x23e8f7d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e8f82: mov    rax,rbx
    0x23e8f85: add    rsp,0x8
    0x23e8f89: pop    rbx
    0x23e8f8a: pop    r14
    0x23e8f8c: ret
    */
    xp2::unimplemented(0x23e8f50);
}

// XP2 pending 0x23e8f90
xp2::Type<"std::__1::string"> City::GetName() const {
    /* XP2 assembly
    0x23e8f90: push   r14
    0x23e8f92: push   rbx
    0x23e8f93: push   rax
    0x23e8f94: mov    rbx,rdi
    0x23e8f97: mov    rdi,rsi
    0x23e8f9a: call   1e16bf0 <GameEffects::Objects::City::GetCity() const@plt>
    0x23e8f9f: test   rax,rax
    0x23e8fa2: je     23e8fb2
    0x23e8fa4: mov    rcx,QWORD PTR [rax]
    0x23e8fa7: mov    rdi,rax
    0x23e8faa: call   QWORD PTR [rcx+0x30]
    0x23e8fad: mov    r14,rax
    0x23e8fb0: jmp    23e8fb9
    0x23e8fb2: lea    r14,[rip+0xabc04a]        # 2ea5003 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8d3>
    0x23e8fb9: xorps  xmm0,xmm0
    0x23e8fbc: movups XMMWORD PTR [rbx],xmm0
    0x23e8fbf: mov    QWORD PTR [rbx+0x10],0x0
    0x23e8fc7: mov    rdi,r14
    0x23e8fca: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e8fcf: mov    rdi,rbx
    0x23e8fd2: mov    rsi,r14
    0x23e8fd5: mov    rdx,rax
    0x23e8fd8: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e8fdd: mov    rax,rbx
    0x23e8fe0: add    rsp,0x8
    0x23e8fe4: pop    rbx
    0x23e8fe5: pop    r14
    0x23e8fe7: ret
    */
    xp2::unimplemented(0x23e8f90);
}

// XP2 pending 0x23e9140
xp2::Type<"std::__1::string"> City::ToString() const {
    /* XP2 assembly
    0x23e9140: push   rbp
    0x23e9141: push   r15
    0x23e9143: push   r14
    0x23e9145: push   r13
    0x23e9147: push   r12
    0x23e9149: push   rbx
    0x23e914a: sub    rsp,0x118
    0x23e9151: mov    r13,rsi
    0x23e9154: mov    r15,rdi
    0x23e9157: lea    r12,[rsp+0x80]
    0x23e915f: mov    rbp,QWORD PTR [rip+0x1734152]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23e9166: lea    rbx,[rbp+0x40]
    0x23e916a: mov    QWORD PTR [rsp+0x10],rbx
    0x23e916f: lea    r14,[rsp+0x18]
    0x23e9174: mov    rax,QWORD PTR [rip+0x172f0cd]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23e917b: lea    rcx,[rax+0x18]
    0x23e917f: mov    QWORD PTR [rsp],rcx
    0x23e9183: add    rax,0x40
    0x23e9187: mov    QWORD PTR [rsp+0x80],rax
    0x23e918f: mov    QWORD PTR [rsp+0x8],0x0
    0x23e9198: mov    rdi,r12
    0x23e919b: mov    rsi,r14
    0x23e919e: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23e91a3: mov    QWORD PTR [rsp+0x108],0x0
    0x23e91af: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23e91b4: mov    DWORD PTR [rsp+0x110],eax
    0x23e91bb: lea    rax,[rbp+0x18]
    0x23e91bf: mov    QWORD PTR [rsp],rax
    0x23e91c3: add    rbp,0x68
    0x23e91c7: mov    QWORD PTR [rsp+0x80],rbp
    0x23e91cf: mov    QWORD PTR [rsp+0x10],rbx
    0x23e91d4: mov    rdi,r14
    0x23e91d7: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23e91dc: mov    rax,QWORD PTR [rip+0x1723af5]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23e91e3: add    rax,0x10
    0x23e91e7: mov    QWORD PTR [rsp+0x18],rax
    0x23e91ec: xorps  xmm0,xmm0
    0x23e91ef: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23e91f4: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23e91f9: mov    DWORD PTR [rsp+0x78],0x18
    0x23e9201: lea    r12,[rsp+0x10]
    0x23e9206: lea    rsi,[rip+0xabbe03]        # 2ea5010 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8e0>
    0x23e920d: mov    rdi,r12
    0x23e9210: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e9215: mov    rbp,rax
    0x23e9218: lea    rbx,[r13+0x120]
    0x23e921f: mov    rdi,rbx
    0x23e9222: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23e9227: mov    rdi,rbp
    0x23e922a: mov    esi,eax
    0x23e922c: call   1f89f30 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(unsigned int)@plt>
    0x23e9231: lea    rsi,[rip+0xa49d23]        # 2e32f5b <typeinfo name for GameCore::AI::UnitProduction+0x8db>
    0x23e9238: mov    rdi,rax
    0x23e923b: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e9240: lea    rsi,[rip+0xabbdd0]        # 2ea5017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8e7>
    0x23e9247: mov    rdi,rax
    0x23e924a: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e924f: mov    rbp,rax
    0x23e9252: mov    rdi,rbx
    0x23e9255: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x23e925a: mov    rdi,rbp
    0x23e925d: mov    esi,eax
    0x23e925f: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23e9264: mov    rdi,r13
    0x23e9267: call   1e16bf0 <GameEffects::Objects::City::GetCity() const@plt>
    0x23e926c: mov    rbx,rax
    0x23e926f: test   rbx,rbx
    0x23e9272: je     23e929a
    0x23e9274: lea    rsi,[rip+0xabbda6]        # 2ea5021 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8f1>
    0x23e927b: mov    rdi,r12
    0x23e927e: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e9283: mov    r12,rax
    0x23e9286: mov    rax,QWORD PTR [rbx]
    0x23e9289: mov    rdi,rbx
    0x23e928c: call   QWORD PTR [rax+0x30]
    0x23e928f: mov    rdi,r12
    0x23e9292: mov    rsi,rax
    0x23e9295: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e929a: mov    rdi,r15
    0x23e929d: mov    rsi,r14
    0x23e92a0: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23e92a5: mov    rdi,rsp
    0x23e92a8: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23e92ad: mov    rax,r15
    0x23e92b0: add    rsp,0x118
    0x23e92b7: pop    rbx
    0x23e92b8: pop    r12
    0x23e92ba: pop    r13
    0x23e92bc: pop    r14
    0x23e92be: pop    r15
    0x23e92c0: pop    rbp
    0x23e92c1: ret
    0x23e92c2: mov    rbx,rax
    0x23e92c5: mov    rsi,QWORD PTR [rip+0x1725d6c]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23e92cc: add    rsi,0x8
    0x23e92d0: mov    rdi,rsp
    0x23e92d3: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23e92d8: jmp    23e92dd
    0x23e92da: mov    rbx,rax
    0x23e92dd: mov    rdi,r12
    0x23e92e0: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23e92e5: mov    rdi,rbx
    0x23e92e8: call   1f76d40 <_Unwind_Resume@plt>
    0x23e92ed: jmp    23e92ef
    0x23e92ef: mov    rbx,rax
    0x23e92f2: mov    rdi,rsp
    0x23e92f5: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23e92fa: mov    rdi,rbx
    0x23e92fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23e9140);
}

// XP2 pending 0x23e9310
bool City::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23e9310: push   rbp
    0x23e9311: push   r15
    0x23e9313: push   r14
    0x23e9315: push   r12
    0x23e9317: push   rbx
    0x23e9318: mov    rbx,rsi
    0x23e931b: mov    r14,rdi
    0x23e931e: movabs r15,0x601797ef21c756a5
    0x23e9328: movabs rbp,0x4d5f3ad18f769784
    0x23e9332: mov    rax,QWORD PTR [rbx]
    0x23e9335: mov    rdi,rbx
    0x23e9338: call   QWORD PTR [rax+0x10]
    0x23e933b: mov    rdi,rax
    0x23e933e: mov    rsi,rdx
    0x23e9341: mov    rdx,rbp
    0x23e9344: mov    rcx,r15
    0x23e9347: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23e934c: test   al,al
    0x23e934e: je     23e9384
    0x23e9350: lea    r12,[r14+0x120]
    0x23e9357: lea    rbp,[rbx+0x120]
    0x23e935e: mov    rdi,r12
    0x23e9361: mov    rsi,rbp
    0x23e9364: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23e9369: mov    r15b,0x1
    0x23e936c: test   al,al
    0x23e936e: jne    23e93cc
    0x23e9370: mov    rdi,rbp
    0x23e9373: mov    rsi,r12
    0x23e9376: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23e937b: test   al,al
    0x23e937d: je     23e93a6
    0x23e937f: xor    r15d,r15d
    0x23e9382: jmp    23e93cc
    0x23e9384: mov    rax,QWORD PTR [rbx]
    0x23e9387: mov    rdi,rbx
    0x23e938a: call   QWORD PTR [rax+0x10]
    0x23e938d: mov    rdi,rax
    0x23e9390: mov    rsi,rdx
    0x23e9393: mov    rdx,rbp
    0x23e9396: mov    rcx,r15
    0x23e9399: pop    rbx
    0x23e939a: pop    r12
    0x23e939c: pop    r14
    0x23e939e: pop    r15
    0x23e93a0: pop    rbp
    0x23e93a1: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23e93a6: mov    eax,DWORD PTR [r14+0x128]
    0x23e93ad: mov    ecx,DWORD PTR [rbx+0x128]
    0x23e93b3: cmp    eax,ecx
    0x23e93b5: jl     23e93cc
    0x23e93b7: cmp    ecx,eax
    0x23e93b9: jl     23e937f
    0x23e93bb: mov    eax,DWORD PTR [r14+0x12c]
    0x23e93c2: cmp    eax,DWORD PTR [rbx+0x12c]
    0x23e93c8: setl   r15b
    0x23e93cc: mov    eax,r15d
    0x23e93cf: pop    rbx
    0x23e93d0: pop    r12
    0x23e93d2: pop    r14
    0x23e93d4: pop    r15
    0x23e93d6: pop    rbp
    0x23e93d7: ret
    */
    xp2::unimplemented(0x23e9310);
}

} // namespace xp2::GameEffects::Objects
