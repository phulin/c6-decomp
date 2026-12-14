#include "c6/game_effects_objects_congress.hpp"

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x23e99c0
CongressObject::CongressObject(Objects& objects) : ModifierObject(0), objects(objects) {}

// Linux XP2 RVA 0x23e9a20
ObjectTypeId CongressObject::GetTypeId() const {
    return std::bit_cast<ObjectTypeId>(std::array{0x41ea25c94cc798deULL, 0xf7dc5fc25faaad8aULL});
}

// Linux XP2 RVA 0x23e9d10
bool CongressObject::Equal(const ModifierObject& other) const { return other.GetTypeId() == GetTypeId(); }

// Linux XP2 RVA 0x23e9c90
bool CongressObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23e9d40
Game* CongressObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e9d60
const Game* CongressObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e9ac0
ObjectInterface* CongressObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::Congress
// XP2 pending 0x23e9a00
GameEffects::Objects::Congress::~Congress() {
    /* XP2 assembly
    0x23e9a00: push   rbx
    0x23e9a01: mov    rbx,rdi
    0x23e9a04: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23e9a09: mov    rdi,rbx
    0x23e9a0c: pop    rbx
    0x23e9a0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23e9a00";
}
// XP2 pending 0x23e9b50
std::__1::string GameEffects::Objects::Congress::ToString() const {
    /* XP2 assembly
    0x23e9b50: push   r15
    0x23e9b52: push   r14
    0x23e9b54: push   r13
    0x23e9b56: push   r12
    0x23e9b58: push   rbx
    0x23e9b59: sub    rsp,0x120
    0x23e9b60: mov    r12,rdi
    0x23e9b63: lea    r14,[rsp+0x88]
    0x23e9b6b: mov    rbx,QWORD PTR [rip+0x1733746]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23e9b72: lea    r13,[rbx+0x40]
    0x23e9b76: mov    QWORD PTR [rsp+0x18],r13
    0x23e9b7b: lea    r15,[rsp+0x20]
    0x23e9b80: mov    rax,QWORD PTR [rip+0x172e6c1]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23e9b87: lea    rcx,[rax+0x18]
    0x23e9b8b: mov    QWORD PTR [rsp+0x8],rcx
    0x23e9b90: add    rax,0x40
    0x23e9b94: mov    QWORD PTR [rsp+0x88],rax
    0x23e9b9c: mov    QWORD PTR [rsp+0x10],0x0
    0x23e9ba5: mov    rdi,r14
    0x23e9ba8: mov    rsi,r15
    0x23e9bab: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23e9bb0: mov    QWORD PTR [rsp+0x110],0x0
    0x23e9bbc: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23e9bc1: mov    DWORD PTR [rsp+0x118],eax
    0x23e9bc8: lea    rax,[rbx+0x18]
    0x23e9bcc: mov    QWORD PTR [rsp+0x8],rax
    0x23e9bd1: add    rbx,0x68
    0x23e9bd5: mov    QWORD PTR [rsp+0x88],rbx
    0x23e9bdd: mov    QWORD PTR [rsp+0x18],r13
    0x23e9be2: mov    rdi,r15
    0x23e9be5: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23e9bea: mov    rax,QWORD PTR [rip+0x17230e7]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23e9bf1: add    rax,0x10
    0x23e9bf5: mov    QWORD PTR [rsp+0x20],rax
    0x23e9bfa: xorps  xmm0,xmm0
    0x23e9bfd: movups XMMWORD PTR [rsp+0x70],xmm0
    0x23e9c02: movups XMMWORD PTR [rsp+0x60],xmm0
    0x23e9c07: mov    DWORD PTR [rsp+0x80],0x18
    0x23e9c12: lea    rdi,[rsp+0x18]
    0x23e9c17: lea    rsi,[rip+0xabb429]        # 2ea5047 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf917>
    0x23e9c1e: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e9c23: mov    rdi,r12
    0x23e9c26: mov    rsi,r15
    0x23e9c29: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23e9c2e: lea    rdi,[rsp+0x8]
    0x23e9c33: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23e9c38: mov    rax,r12
    0x23e9c3b: add    rsp,0x120
    0x23e9c42: pop    rbx
    0x23e9c43: pop    r12
    0x23e9c45: pop    r13
    0x23e9c47: pop    r14
    0x23e9c49: pop    r15
    0x23e9c4b: ret
    0x23e9c4c: mov    rbx,rax
    0x23e9c4f: mov    rsi,QWORD PTR [rip+0x17253e2]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23e9c56: add    rsi,0x8
    0x23e9c5a: lea    rdi,[rsp+0x8]
    0x23e9c5f: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23e9c64: jmp    23e9c69
    0x23e9c66: mov    rbx,rax
    0x23e9c69: mov    rdi,r14
    0x23e9c6c: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23e9c71: mov    rdi,rbx
    0x23e9c74: call   1f76d40 <_Unwind_Resume@plt>
    0x23e9c79: mov    rbx,rax
    0x23e9c7c: lea    rdi,[rsp+0x8]
    0x23e9c81: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23e9c86: mov    rdi,rbx
    0x23e9c89: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23e9b50";
}
// XP2 pending 0x23e9a40
std::__1::string GameEffects::Objects::Congress::GetTypeName() const {
    /* XP2 assembly
    0x23e9a40: push   r14
    0x23e9a42: push   rbx
    0x23e9a43: push   rax
    0x23e9a44: mov    rbx,rdi
    0x23e9a47: xorps  xmm0,xmm0
    0x23e9a4a: movups XMMWORD PTR [rbx],xmm0
    0x23e9a4d: mov    QWORD PTR [rbx+0x10],0x0
    0x23e9a55: lea    r14,[rip+0xabb5ce]        # 2ea502a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8fa>
    0x23e9a5c: mov    rdi,r14
    0x23e9a5f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e9a64: mov    rdi,rbx
    0x23e9a67: mov    rsi,r14
    0x23e9a6a: mov    rdx,rax
    0x23e9a6d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e9a72: mov    rax,rbx
    0x23e9a75: add    rsp,0x8
    0x23e9a79: pop    rbx
    0x23e9a7a: pop    r14
    0x23e9a7c: ret
    */
    throw "TODO: reconstruct 0x23e9a40";
}
// XP2 pending 0x23e9a80
std::__1::string GameEffects::Objects::Congress::GetName() const {
    /* XP2 assembly
    0x23e9a80: push   r14
    0x23e9a82: push   rbx
    0x23e9a83: push   rax
    0x23e9a84: mov    rbx,rdi
    0x23e9a87: xorps  xmm0,xmm0
    0x23e9a8a: movups XMMWORD PTR [rbx],xmm0
    0x23e9a8d: mov    QWORD PTR [rbx+0x10],0x0
    0x23e9a95: lea    r14,[rip+0xabb5ab]        # 2ea5047 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf917>
    0x23e9a9c: mov    rdi,r14
    0x23e9a9f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e9aa4: mov    rdi,rbx
    0x23e9aa7: mov    rsi,r14
    0x23e9aaa: mov    rdx,rax
    0x23e9aad: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e9ab2: mov    rax,rbx
    0x23e9ab5: add    rsp,0x8
    0x23e9ab9: pop    rbx
    0x23e9aba: pop    r14
    0x23e9abc: ret
    */
    throw "TODO: reconstruct 0x23e9a80";
}
// XP2 pending 0x23e9ca0
bool GameEffects::Objects::Congress::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23e9ca0: push   r15
    0x23e9ca2: push   r14
    0x23e9ca4: push   rbx
    0x23e9ca5: mov    rbx,rsi
    0x23e9ca8: movabs r14,0xf7dc5fc25faaad8a
    0x23e9cb2: movabs r15,0x41ea25c94cc798de
    0x23e9cbc: mov    rax,QWORD PTR [rbx]
    0x23e9cbf: mov    rdi,rbx
    0x23e9cc2: call   QWORD PTR [rax+0x10]
    0x23e9cc5: mov    rdi,rax
    0x23e9cc8: mov    rsi,rdx
    0x23e9ccb: mov    rdx,r15
    0x23e9cce: mov    rcx,r14
    0x23e9cd1: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23e9cd6: test   al,al
    0x23e9cd8: je     23e9ce2
    0x23e9cda: xor    eax,eax
    0x23e9cdc: pop    rbx
    0x23e9cdd: pop    r14
    0x23e9cdf: pop    r15
    0x23e9ce1: ret
    0x23e9ce2: mov    rax,QWORD PTR [rbx]
    0x23e9ce5: mov    rdi,rbx
    0x23e9ce8: call   QWORD PTR [rax+0x10]
    0x23e9ceb: mov    rdi,rax
    0x23e9cee: mov    rsi,rdx
    0x23e9cf1: mov    rdx,r15
    0x23e9cf4: mov    rcx,r14
    0x23e9cf7: pop    rbx
    0x23e9cf8: pop    r14
    0x23e9cfa: pop    r15
    0x23e9cfc: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    */
    throw "TODO: reconstruct 0x23e9ca0";
}
#endif // XP2 scaffold
