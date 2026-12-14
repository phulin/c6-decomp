#include "xp2/GameEffects/Objects/Unit.hpp"

namespace xp2::GameEffects::Objects {

// XP2 pending 0x23f0cc0
Unit::~Unit() {
    /* XP2 assembly
    0x23f0cc0: push   rbx
    0x23f0cc1: mov    rbx,rdi
    0x23f0cc4: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23f0cc9: mov    rdi,rbx
    0x23f0ccc: pop    rbx
    0x23f0ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23f0cc0);
}

// XP2 pending 0x23f0d30
xp2::Type<"std::__1::string"> Unit::GetTypeName() const {
    /* XP2 assembly
    0x23f0d30: push   r14
    0x23f0d32: push   rbx
    0x23f0d33: push   rax
    0x23f0d34: mov    rbx,rdi
    0x23f0d37: xorps  xmm0,xmm0
    0x23f0d3a: movups XMMWORD PTR [rbx],xmm0
    0x23f0d3d: mov    QWORD PTR [rbx+0x10],0x0
    0x23f0d45: lea    r14,[rip+0xab458a]        # 2ea52d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfba6>
    0x23f0d4c: mov    rdi,r14
    0x23f0d4f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23f0d54: mov    rdi,rbx
    0x23f0d57: mov    rsi,r14
    0x23f0d5a: mov    rdx,rax
    0x23f0d5d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23f0d62: mov    rax,rbx
    0x23f0d65: add    rsp,0x8
    0x23f0d69: pop    rbx
    0x23f0d6a: pop    r14
    0x23f0d6c: ret
    */
    xp2::unimplemented(0x23f0d30);
}

// XP2 pending 0x23f0d70
xp2::Type<"std::__1::string"> Unit::GetName() const {
    /* XP2 assembly
    0x23f0d70: push   r14
    0x23f0d72: push   rbx
    0x23f0d73: push   rax
    0x23f0d74: mov    rbx,rdi
    0x23f0d77: mov    rdi,rsi
    0x23f0d7a: call   1f083c0 <GameEffects::Objects::Unit::GetUnit() const@plt>
    0x23f0d7f: test   rax,rax
    0x23f0d82: je     23f0d92
    0x23f0d84: mov    rcx,QWORD PTR [rax]
    0x23f0d87: mov    rdi,rax
    0x23f0d8a: call   QWORD PTR [rcx+0x30]
    0x23f0d8d: mov    r14,rax
    0x23f0d90: jmp    23f0d99
    0x23f0d92: lea    r14,[rip+0xab4556]        # 2ea52ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbbf>
    0x23f0d99: xorps  xmm0,xmm0
    0x23f0d9c: movups XMMWORD PTR [rbx],xmm0
    0x23f0d9f: mov    QWORD PTR [rbx+0x10],0x0
    0x23f0da7: mov    rdi,r14
    0x23f0daa: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23f0daf: mov    rdi,rbx
    0x23f0db2: mov    rsi,r14
    0x23f0db5: mov    rdx,rax
    0x23f0db8: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23f0dbd: mov    rax,rbx
    0x23f0dc0: add    rsp,0x8
    0x23f0dc4: pop    rbx
    0x23f0dc5: pop    r14
    0x23f0dc7: ret
    */
    xp2::unimplemented(0x23f0d70);
}

// XP2 pending 0x23f0f20
xp2::Type<"std::__1::string"> Unit::ToString() const {
    /* XP2 assembly
    0x23f0f20: push   rbp
    0x23f0f21: push   r15
    0x23f0f23: push   r14
    0x23f0f25: push   r13
    0x23f0f27: push   r12
    0x23f0f29: push   rbx
    0x23f0f2a: sub    rsp,0x118
    0x23f0f31: mov    r13,rsi
    0x23f0f34: mov    r15,rdi
    0x23f0f37: lea    r12,[rsp+0x80]
    0x23f0f3f: mov    rbp,QWORD PTR [rip+0x172c372]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23f0f46: lea    rbx,[rbp+0x40]
    0x23f0f4a: mov    QWORD PTR [rsp+0x10],rbx
    0x23f0f4f: lea    r14,[rsp+0x18]
    0x23f0f54: mov    rax,QWORD PTR [rip+0x17272ed]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23f0f5b: lea    rcx,[rax+0x18]
    0x23f0f5f: mov    QWORD PTR [rsp],rcx
    0x23f0f63: add    rax,0x40
    0x23f0f67: mov    QWORD PTR [rsp+0x80],rax
    0x23f0f6f: mov    QWORD PTR [rsp+0x8],0x0
    0x23f0f78: mov    rdi,r12
    0x23f0f7b: mov    rsi,r14
    0x23f0f7e: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23f0f83: mov    QWORD PTR [rsp+0x108],0x0
    0x23f0f8f: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23f0f94: mov    DWORD PTR [rsp+0x110],eax
    0x23f0f9b: lea    rax,[rbp+0x18]
    0x23f0f9f: mov    QWORD PTR [rsp],rax
    0x23f0fa3: add    rbp,0x68
    0x23f0fa7: mov    QWORD PTR [rsp+0x80],rbp
    0x23f0faf: mov    QWORD PTR [rsp+0x10],rbx
    0x23f0fb4: mov    rdi,r14
    0x23f0fb7: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23f0fbc: mov    rax,QWORD PTR [rip+0x171bd15]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23f0fc3: add    rax,0x10
    0x23f0fc7: mov    QWORD PTR [rsp+0x18],rax
    0x23f0fcc: xorps  xmm0,xmm0
    0x23f0fcf: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23f0fd4: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23f0fd9: mov    DWORD PTR [rsp+0x78],0x18
    0x23f0fe1: lea    r12,[rsp+0x10]
    0x23f0fe6: lea    rsi,[rip+0xab430f]        # 2ea52fc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbcc>
    0x23f0fed: mov    rdi,r12
    0x23f0ff0: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f0ff5: mov    rbp,rax
    0x23f0ff8: lea    rbx,[r13+0x120]
    0x23f0fff: mov    rdi,rbx
    0x23f1002: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23f1007: mov    rdi,rbp
    0x23f100a: mov    esi,eax
    0x23f100c: call   1f89f30 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(unsigned int)@plt>
    0x23f1011: lea    rsi,[rip+0xab3fff]        # 2ea5017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8e7>
    0x23f1018: mov    rdi,rax
    0x23f101b: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f1020: mov    rbp,rax
    0x23f1023: mov    rdi,rbx
    0x23f1026: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x23f102b: mov    rdi,rbp
    0x23f102e: mov    esi,eax
    0x23f1030: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23f1035: lea    rsi,[rip+0xab4048]        # 2ea5084 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf954>
    0x23f103c: mov    rdi,rax
    0x23f103f: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f1044: mov    esi,DWORD PTR [r13+0x128]
    0x23f104b: mov    rdi,rax
    0x23f104e: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23f1053: lea    rsi,[rip+0xab4036]        # 2ea5090 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf960>
    0x23f105a: mov    rdi,rax
    0x23f105d: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f1062: mov    esi,DWORD PTR [r13+0x12c]
    0x23f1069: mov    rdi,rax
    0x23f106c: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23f1071: mov    rdi,r13
    0x23f1074: call   1f083c0 <GameEffects::Objects::Unit::GetUnit() const@plt>
    0x23f1079: mov    rbx,rax
    0x23f107c: test   rbx,rbx
    0x23f107f: je     23f10ed
    0x23f1081: lea    rsi,[rip+0xab427b]        # 2ea5303 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbd3>
    0x23f1088: mov    rdi,r12
    0x23f108b: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f1090: mov    r12,rax
    0x23f1093: mov    rdi,rbx
    0x23f1096: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x23f109b: mov    rdi,r12
    0x23f109e: mov    esi,eax
    0x23f10a0: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23f10a5: lea    rsi,[rip+0xab4260]        # 2ea530c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbdc>
    0x23f10ac: mov    rdi,rax
    0x23f10af: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f10b4: mov    rbp,rax
    0x23f10b7: mov    rdi,rbx
    0x23f10ba: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x23f10bf: mov    rdi,rbp
    0x23f10c2: mov    esi,eax
    0x23f10c4: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23f10c9: lea    rsi,[rip+0xb656fa]        # 2f567ca <Serialization::CurrentVersion+0x6a>
    0x23f10d0: mov    rdi,rax
    0x23f10d3: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f10d8: mov    rbp,rax
    0x23f10db: mov    rdi,rbx
    0x23f10de: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x23f10e3: mov    rdi,rbp
    0x23f10e6: mov    esi,eax
    0x23f10e8: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23f10ed: mov    rdi,r15
    0x23f10f0: mov    rsi,r14
    0x23f10f3: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23f10f8: mov    rdi,rsp
    0x23f10fb: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23f1100: mov    rax,r15
    0x23f1103: add    rsp,0x118
    0x23f110a: pop    rbx
    0x23f110b: pop    r12
    0x23f110d: pop    r13
    0x23f110f: pop    r14
    0x23f1111: pop    r15
    0x23f1113: pop    rbp
    0x23f1114: ret
    0x23f1115: mov    rbx,rax
    0x23f1118: mov    rsi,QWORD PTR [rip+0x171df19]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23f111f: add    rsi,0x8
    0x23f1123: mov    rdi,rsp
    0x23f1126: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23f112b: jmp    23f1130
    0x23f112d: mov    rbx,rax
    0x23f1130: mov    rdi,r12
    0x23f1133: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23f1138: mov    rdi,rbx
    0x23f113b: call   1f76d40 <_Unwind_Resume@plt>
    0x23f1140: jmp    23f1142
    0x23f1142: mov    rbx,rax
    0x23f1145: mov    rdi,rsp
    0x23f1148: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23f114d: mov    rdi,rbx
    0x23f1150: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23f0f20);
}

// XP2 pending 0x23f1160
bool Unit::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23f1160: push   rbp
    0x23f1161: push   r15
    0x23f1163: push   r14
    0x23f1165: push   r12
    0x23f1167: push   rbx
    0x23f1168: mov    rbx,rsi
    0x23f116b: mov    r14,rdi
    0x23f116e: movabs r15,0x67ad3324b6431193
    0x23f1178: movabs rbp,0x4735e437a06020a3
    0x23f1182: mov    rax,QWORD PTR [rbx]
    0x23f1185: mov    rdi,rbx
    0x23f1188: call   QWORD PTR [rax+0x10]
    0x23f118b: mov    rdi,rax
    0x23f118e: mov    rsi,rdx
    0x23f1191: mov    rdx,rbp
    0x23f1194: mov    rcx,r15
    0x23f1197: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f119c: test   al,al
    0x23f119e: je     23f11d4
    0x23f11a0: lea    r12,[r14+0x120]
    0x23f11a7: lea    rbp,[rbx+0x120]
    0x23f11ae: mov    rdi,r12
    0x23f11b1: mov    rsi,rbp
    0x23f11b4: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23f11b9: mov    r15b,0x1
    0x23f11bc: test   al,al
    0x23f11be: jne    23f121c
    0x23f11c0: mov    rdi,rbp
    0x23f11c3: mov    rsi,r12
    0x23f11c6: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23f11cb: test   al,al
    0x23f11cd: je     23f11f6
    0x23f11cf: xor    r15d,r15d
    0x23f11d2: jmp    23f121c
    0x23f11d4: mov    rax,QWORD PTR [rbx]
    0x23f11d7: mov    rdi,rbx
    0x23f11da: call   QWORD PTR [rax+0x10]
    0x23f11dd: mov    rdi,rax
    0x23f11e0: mov    rsi,rdx
    0x23f11e3: mov    rdx,rbp
    0x23f11e6: mov    rcx,r15
    0x23f11e9: pop    rbx
    0x23f11ea: pop    r12
    0x23f11ec: pop    r14
    0x23f11ee: pop    r15
    0x23f11f0: pop    rbp
    0x23f11f1: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23f11f6: mov    eax,DWORD PTR [r14+0x128]
    0x23f11fd: mov    ecx,DWORD PTR [rbx+0x128]
    0x23f1203: cmp    eax,ecx
    0x23f1205: jl     23f121c
    0x23f1207: cmp    ecx,eax
    0x23f1209: jl     23f11cf
    0x23f120b: mov    eax,DWORD PTR [r14+0x12c]
    0x23f1212: cmp    eax,DWORD PTR [rbx+0x12c]
    0x23f1218: setl   r15b
    0x23f121c: mov    eax,r15d
    0x23f121f: pop    rbx
    0x23f1220: pop    r12
    0x23f1222: pop    r14
    0x23f1224: pop    r15
    0x23f1226: pop    rbp
    0x23f1227: ret
    */
    xp2::unimplemented(0x23f1160);
}

} // namespace xp2::GameEffects::Objects
