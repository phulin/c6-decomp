#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Objects/Congress.hpp"

#include <bit>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e99c0
Congress::Congress(Simulation::Modifiers::Events::Objects& objects) : ModifierObject(0), objects(objects) {}

// Linux XP2 RVA 0x23e9a20
Simulation::Modifiers::ObjectTypeId Congress::GetTypeId() const {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x41ea25c94cc798deULL, 0xf7dc5fc25faaad8aULL});
}

// Linux XP2 RVA 0x23e9d10
bool Congress::Equal(const ModifierObject& other) const { return other.GetTypeId() == GetTypeId(); }

// Linux XP2 RVA 0x23e9c90
bool Congress::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23e9d40
GameCore::Game::Instance* Congress::EditGame() { return GameCore::Context::Globals::EditGame(); }

Simulation::Initialization::Initializer* Congress::GetInitializer() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e9d60
const GameCore::Game::Instance* Congress::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x23e9ac0
Simulation::Modifiers::Events::ObjectInterface* Congress::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<GameEffects::IGameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23e9a40
std::string Congress::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_CONGRESS";
}

// Linux XP2 RVA 0x23e9a80
std::string Congress::GetName() const {
    return "World Congress";
}

// XP2 pending 0x23e9b50
std::string Congress::ToString() const {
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
    ::xp2::unimplemented(0x23e9b50);
}

// Linux XP2 RVA 0x23e9ca0
bool Congress::operator<(const GameEffects::IModifierObject& rhs) const {
    if (rhs.GetTypeId() != GetTypeId()) return rhs.GetTypeId() < GetTypeId();
    return false;
}

} // namespace GameEffects::Objects
