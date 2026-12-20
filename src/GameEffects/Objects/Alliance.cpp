#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Objects/Alliance.hpp"

#include <bit>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e7e50
Alliance::Alliance(Simulation::Modifiers::Events::Objects& objects, Simulation::Modifiers::Collections::AllianceReference key)
    : ModifierObject(0), objects(objects), key(key) {
    if (key.first > key.second) std::swap(this->key.first, this->key.second);
}

// Linux XP2 RVA 0x23e7f20
Simulation::Modifiers::ObjectTypeId Alliance::GetTypeId() const {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4bd97c56691227abULL, 0x9d66752b9d720ab1ULL});
}

// Linux XP2 RVA 0x23e83e0
bool Alliance::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const Alliance*>(&other);
    return rhs && key == rhs->key;
}

// Linux XP2 RVA 0x23e8310
bool Alliance::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23e8480
GameCore::Game::Instance* Alliance::EditGame() { return GameCore::Context::Globals::EditGame(); }

Simulation::Initialization::Initializer* Alliance::GetInitializer() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e84a0
const GameCore::Game::Instance* Alliance::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x23e8460
const GameEffects::AllianceReference Alliance::GetAlliance() const {
    return {GameCore::PlayerTypes(key.first), GameCore::PlayerTypes(key.second), GameCore::AllianceTypes(key.type)};
}

// Linux XP2 RVA 0x23e80e0
Simulation::Modifiers::Events::ObjectInterface* Alliance::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::IAllianceInterface::GetInterfaceTypeId()) return static_cast<GameEffects::IAllianceInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<GameEffects::IGameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23e7f40
std::string Alliance::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_ALLIANCE";
}

// Linux XP2 RVA 0x23e7f80
std::string Alliance::GetName() const {
    const auto* first = objects.FindPlayer(key.first);
    const auto* second = objects.FindPlayer(key.second);
    if (!first || !second) return "Unknown Alliance";
    std::string name = first->GetName();
    name += ", ";
    return name + second->GetName();
}

// XP2 pending 0x23e81a0
std::string Alliance::ToString() const {
    /* XP2 assembly
    0x23e81a0: push   rbp
    0x23e81a1: push   r15
    0x23e81a3: push   r14
    0x23e81a5: push   r13
    0x23e81a7: push   r12
    0x23e81a9: push   rbx
    0x23e81aa: sub    rsp,0x118
    0x23e81b1: mov    r13,rsi
    0x23e81b4: mov    r15,rdi
    0x23e81b7: lea    r12,[rsp+0x80]
    0x23e81bf: mov    rbp,QWORD PTR [rip+0x17350f2]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23e81c6: lea    rbx,[rbp+0x40]
    0x23e81ca: mov    QWORD PTR [rsp+0x10],rbx
    0x23e81cf: lea    r14,[rsp+0x18]
    0x23e81d4: mov    rax,QWORD PTR [rip+0x173006d]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23e81db: lea    rcx,[rax+0x18]
    0x23e81df: mov    QWORD PTR [rsp],rcx
    0x23e81e3: add    rax,0x40
    0x23e81e7: mov    QWORD PTR [rsp+0x80],rax
    0x23e81ef: mov    QWORD PTR [rsp+0x8],0x0
    0x23e81f8: mov    rdi,r12
    0x23e81fb: mov    rsi,r14
    0x23e81fe: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23e8203: mov    QWORD PTR [rsp+0x108],0x0
    0x23e820f: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23e8214: mov    DWORD PTR [rsp+0x110],eax
    0x23e821b: lea    rax,[rbp+0x18]
    0x23e821f: mov    QWORD PTR [rsp],rax
    0x23e8223: add    rbp,0x68
    0x23e8227: mov    QWORD PTR [rsp+0x80],rbp
    0x23e822f: mov    QWORD PTR [rsp+0x10],rbx
    0x23e8234: mov    rdi,r14
    0x23e8237: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23e823c: mov    rax,QWORD PTR [rip+0x1724a95]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23e8243: add    rax,0x10
    0x23e8247: mov    QWORD PTR [rsp+0x18],rax
    0x23e824c: xorps  xmm0,xmm0
    0x23e824f: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23e8254: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23e8259: mov    DWORD PTR [rsp+0x78],0x18
    0x23e8261: lea    rdi,[rsp+0x10]
    0x23e8266: lea    rsi,[rip+0xabcd24]        # 2ea4f91 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf861>
    0x23e826d: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e8272: mov    esi,DWORD PTR [r13+0x108]
    0x23e8279: mov    rdi,rax
    0x23e827c: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23e8281: lea    rsi,[rip+0xabcd1c]        # 2ea4fa4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf874>
    0x23e8288: mov    rdi,rax
    0x23e828b: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e8290: mov    esi,DWORD PTR [r13+0x10c]
    0x23e8297: mov    rdi,rax
    0x23e829a: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23e829f: mov    rdi,r15
    0x23e82a2: mov    rsi,r14
    0x23e82a5: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23e82aa: mov    rdi,rsp
    0x23e82ad: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23e82b2: mov    rax,r15
    0x23e82b5: add    rsp,0x118
    0x23e82bc: pop    rbx
    0x23e82bd: pop    r12
    0x23e82bf: pop    r13
    0x23e82c1: pop    r14
    0x23e82c3: pop    r15
    0x23e82c5: pop    rbp
    0x23e82c6: ret
    0x23e82c7: mov    rbx,rax
    0x23e82ca: mov    rsi,QWORD PTR [rip+0x1726d67]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23e82d1: add    rsi,0x8
    0x23e82d5: mov    rdi,rsp
    0x23e82d8: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23e82dd: jmp    23e82e2
    0x23e82df: mov    rbx,rax
    0x23e82e2: mov    rdi,r12
    0x23e82e5: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23e82ea: mov    rdi,rbx
    0x23e82ed: call   1f76d40 <_Unwind_Resume@plt>
    0x23e82f2: mov    rbx,rax
    0x23e82f5: mov    rdi,rsp
    0x23e82f8: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23e82fd: mov    rdi,rbx
    0x23e8300: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23e81a0);
}

// Linux XP2 RVA 0x23e8320
bool Alliance::operator<(const GameEffects::IModifierObject& rhs) const {
    if (rhs.GetTypeId() != GetTypeId()) return rhs.GetTypeId() < GetTypeId();
    const auto& other = static_cast<const Alliance&>(rhs);
    return std::tie(key.first, key.second, key.type) <
           std::tie(other.key.first, other.key.second, other.key.type);
}

} // namespace GameEffects::Objects
