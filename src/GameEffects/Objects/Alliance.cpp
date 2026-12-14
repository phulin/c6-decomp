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
Simulation::Modifiers::Events::Game* Alliance::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e84a0
const Simulation::Modifiers::Events::Game* Alliance::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e8460
Simulation::Modifiers::Collections::AllianceReference Alliance::GetAlliance() const { return key; }

// Linux XP2 RVA 0x23e80e0
Simulation::Modifiers::Events::ObjectInterface* Alliance::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::IAllianceInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::AllianceInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// XP2 pending 0x23e7f00
void Alliance::Destruct() {
    /* XP2 assembly
    0x23e7f00: push   rbx
    0x23e7f01: mov    rbx,rdi
    0x23e7f04: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23e7f09: mov    rdi,rbx
    0x23e7f0c: pop    rbx
    0x23e7f0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23e7f00);
}

// XP2 pending 0x23e7f40
std::string Alliance::GetTypeName() const {
    /* XP2 assembly
    0x23e7f40: push   r14
    0x23e7f42: push   rbx
    0x23e7f43: push   rax
    0x23e7f44: mov    rbx,rdi
    0x23e7f47: xorps  xmm0,xmm0
    0x23e7f4a: movups XMMWORD PTR [rbx],xmm0
    0x23e7f4d: mov    QWORD PTR [rbx+0x10],0x0
    0x23e7f55: lea    r14,[rip+0xabd007]        # 2ea4f63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf833>
    0x23e7f5c: mov    rdi,r14
    0x23e7f5f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e7f64: mov    rdi,rbx
    0x23e7f67: mov    rsi,r14
    0x23e7f6a: mov    rdx,rax
    0x23e7f6d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e7f72: mov    rax,rbx
    0x23e7f75: add    rsp,0x8
    0x23e7f79: pop    rbx
    0x23e7f7a: pop    r14
    0x23e7f7c: ret
    */
    ::xp2::unimplemented(0x23e7f40);
}

// XP2 pending 0x23e7f80
std::string Alliance::GetName() const {
    /* XP2 assembly
    0x23e7f80: push   r15
    0x23e7f82: push   r14
    0x23e7f84: push   r12
    0x23e7f86: push   rbx
    0x23e7f87: sub    rsp,0x38
    0x23e7f8b: mov    rbx,rsi
    0x23e7f8e: mov    r14,rdi
    0x23e7f91: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x23e7f96: mov    esi,DWORD PTR [rbx+0x108]
    0x23e7f9c: mov    rdi,rax
    0x23e7f9f: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x23e7fa4: mov    r12,rax
    0x23e7fa7: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x23e7fac: mov    esi,DWORD PTR [rbx+0x10c]
    0x23e7fb2: mov    rdi,rax
    0x23e7fb5: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x23e7fba: mov    r15,rax
    0x23e7fbd: test   r12,r12
    0x23e7fc0: je     23e8077
    0x23e7fc6: test   r15,r15
    0x23e7fc9: je     23e8077
    0x23e7fcf: mov    rdi,r12
    0x23e7fd2: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x23e7fd7: mov    rbx,rax
    0x23e7fda: xorps  xmm0,xmm0
    0x23e7fdd: movaps XMMWORD PTR [rsp],xmm0
    0x23e7fe1: mov    QWORD PTR [rsp+0x10],0x0
    0x23e7fea: mov    rdi,rbx
    0x23e7fed: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e7ff2: mov    r12,rsp
    0x23e7ff5: mov    rdi,r12
    0x23e7ff8: mov    rsi,rbx
    0x23e7ffb: mov    rdx,rax
    0x23e7ffe: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e8003: lea    rsi,[rip+0xa4475a]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x23e800a: mov    rdi,r12
    0x23e800d: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x23e8012: mov    rcx,QWORD PTR [rax+0x10]
    0x23e8016: mov    QWORD PTR [rsp+0x30],rcx
    0x23e801b: movups xmm0,XMMWORD PTR [rax]
    0x23e801e: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23e8023: xorps  xmm0,xmm0
    0x23e8026: movups XMMWORD PTR [rax],xmm0
    0x23e8029: mov    QWORD PTR [rax+0x10],0x0
    0x23e8031: mov    rdi,r15
    0x23e8034: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x23e8039: lea    rdi,[rsp+0x20]
    0x23e803e: mov    rsi,rax
    0x23e8041: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x23e8046: mov    rcx,QWORD PTR [rax+0x10]
    0x23e804a: mov    QWORD PTR [r14+0x10],rcx
    0x23e804e: movups xmm0,XMMWORD PTR [rax]
    0x23e8051: movups XMMWORD PTR [r14],xmm0
    0x23e8055: xorps  xmm0,xmm0
    0x23e8058: movups XMMWORD PTR [rax],xmm0
    0x23e805b: mov    QWORD PTR [rax+0x10],0x0
    0x23e8063: lea    rdi,[rsp+0x20]
    0x23e8068: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23e806d: mov    rdi,rsp
    0x23e8070: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23e8075: jmp    23e80a3
    0x23e8077: xorps  xmm0,xmm0
    0x23e807a: movups XMMWORD PTR [r14],xmm0
    0x23e807e: mov    QWORD PTR [r14+0x10],0x0
    0x23e8086: lea    rbx,[rip+0xabcef3]        # 2ea4f80 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf850>
    0x23e808d: mov    rdi,rbx
    0x23e8090: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e8095: mov    rdi,r14
    0x23e8098: mov    rsi,rbx
    0x23e809b: mov    rdx,rax
    0x23e809e: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e80a3: mov    rax,r14
    0x23e80a6: add    rsp,0x38
    0x23e80aa: pop    rbx
    0x23e80ab: pop    r12
    0x23e80ad: pop    r14
    0x23e80af: pop    r15
    0x23e80b1: ret
    0x23e80b2: mov    rbx,rax
    0x23e80b5: jmp    23e80c4
    0x23e80b7: mov    rbx,rax
    0x23e80ba: lea    rdi,[rsp+0x20]
    0x23e80bf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23e80c4: mov    rdi,rsp
    0x23e80c7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23e80cc: mov    rdi,rbx
    0x23e80cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23e7f80);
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

// XP2 pending 0x23e8320
bool Alliance::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23e8320: push   r15
    0x23e8322: push   r14
    0x23e8324: push   r12
    0x23e8326: push   rbx
    0x23e8327: push   rax
    0x23e8328: mov    rbx,rsi
    0x23e832b: mov    r14,rdi
    0x23e832e: movabs r15,0x9d66752b9d720ab1
    0x23e8338: movabs r12,0x4bd97c56691227ab
    0x23e8342: mov    rax,QWORD PTR [rbx]
    0x23e8345: mov    rdi,rbx
    0x23e8348: call   QWORD PTR [rax+0x10]
    0x23e834b: mov    rdi,rax
    0x23e834e: mov    rsi,rdx
    0x23e8351: mov    rdx,r12
    0x23e8354: mov    rcx,r15
    0x23e8357: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23e835c: test   al,al
    0x23e835e: je     23e837b
    0x23e8360: mov    ecx,DWORD PTR [r14+0x108]
    0x23e8367: mov    edx,DWORD PTR [rbx+0x108]
    0x23e836d: mov    al,0x1
    0x23e836f: cmp    ecx,edx
    0x23e8371: jl     23e83c5
    0x23e8373: cmp    edx,ecx
    0x23e8375: jge    23e83a0
    0x23e8377: xor    eax,eax
    0x23e8379: jmp    23e83c5
    0x23e837b: mov    rax,QWORD PTR [rbx]
    0x23e837e: mov    rdi,rbx
    0x23e8381: call   QWORD PTR [rax+0x10]
    0x23e8384: mov    rdi,rax
    0x23e8387: mov    rsi,rdx
    0x23e838a: mov    rdx,r12
    0x23e838d: mov    rcx,r15
    0x23e8390: add    rsp,0x8
    0x23e8394: pop    rbx
    0x23e8395: pop    r12
    0x23e8397: pop    r14
    0x23e8399: pop    r15
    0x23e839b: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23e83a0: mov    ecx,DWORD PTR [r14+0x10c]
    0x23e83a7: mov    edx,DWORD PTR [rbx+0x10c]
    0x23e83ad: cmp    ecx,edx
    0x23e83af: jl     23e83c5
    0x23e83b1: cmp    edx,ecx
    0x23e83b3: jl     23e8377
    0x23e83b5: mov    eax,DWORD PTR [r14+0x110]
    0x23e83bc: cmp    eax,DWORD PTR [rbx+0x110]
    0x23e83c2: setl   al
    0x23e83c5: add    rsp,0x8
    0x23e83c9: pop    rbx
    0x23e83ca: pop    r12
    0x23e83cc: pop    r14
    0x23e83ce: pop    r15
    0x23e83d0: ret
    */
    ::xp2::unimplemented(0x23e8320);
}

} // namespace GameEffects::Objects
