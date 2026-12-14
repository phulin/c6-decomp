#include "xp2/GameEffects/Objects/District.hpp"

namespace xp2::GameEffects::Objects {

// XP2 pending 0x23e9f80
District::~District() {
    /* XP2 assembly
    0x23e9f80: push   rbx
    0x23e9f81: mov    rbx,rdi
    0x23e9f84: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23e9f89: mov    rdi,rbx
    0x23e9f8c: pop    rbx
    0x23e9f8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23e9f80);
}

// XP2 pending 0x23ea030
xp2::Type<"std::__1::string"> District::GetTypeName() const {
    /* XP2 assembly
    0x23ea030: push   r14
    0x23ea032: push   rbx
    0x23ea033: push   rax
    0x23ea034: mov    rbx,rdi
    0x23ea037: xorps  xmm0,xmm0
    0x23ea03a: movups XMMWORD PTR [rbx],xmm0
    0x23ea03d: mov    QWORD PTR [rbx+0x10],0x0
    0x23ea045: lea    r14,[rip+0xabb00a]        # 2ea5056 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf926>
    0x23ea04c: mov    rdi,r14
    0x23ea04f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ea054: mov    rdi,rbx
    0x23ea057: mov    rsi,r14
    0x23ea05a: mov    rdx,rax
    0x23ea05d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ea062: mov    rax,rbx
    0x23ea065: add    rsp,0x8
    0x23ea069: pop    rbx
    0x23ea06a: pop    r14
    0x23ea06c: ret
    */
    xp2::unimplemented(0x23ea030);
}

// XP2 pending 0x23ea070
xp2::Type<"std::__1::string"> District::GetName() const {
    /* XP2 assembly
    0x23ea070: push   r14
    0x23ea072: push   rbx
    0x23ea073: push   rax
    0x23ea074: mov    rbx,rdi
    0x23ea077: mov    rdi,rsi
    0x23ea07a: call   1f81420 <GameEffects::Objects::District::GetDistrict() const@plt>
    0x23ea07f: test   rax,rax
    0x23ea082: je     23ea091
    0x23ea084: mov    rdi,rax
    0x23ea087: call   1f72f70 <GameCore::District::Instance::GetName() const@plt>
    0x23ea08c: mov    r14,rax
    0x23ea08f: jmp    23ea098
    0x23ea091: lea    r14,[rip+0xabafdb]        # 2ea5073 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf943>
    0x23ea098: xorps  xmm0,xmm0
    0x23ea09b: movups XMMWORD PTR [rbx],xmm0
    0x23ea09e: mov    QWORD PTR [rbx+0x10],0x0
    0x23ea0a6: mov    rdi,r14
    0x23ea0a9: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ea0ae: mov    rdi,rbx
    0x23ea0b1: mov    rsi,r14
    0x23ea0b4: mov    rdx,rax
    0x23ea0b7: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ea0bc: mov    rax,rbx
    0x23ea0bf: add    rsp,0x8
    0x23ea0c3: pop    rbx
    0x23ea0c4: pop    r14
    0x23ea0c6: ret
    */
    xp2::unimplemented(0x23ea070);
}

// XP2 pending 0x23ea250
xp2::Type<"std::__1::string"> District::ToString() const {
    /* XP2 assembly
    0x23ea250: push   rbp
    0x23ea251: push   r15
    0x23ea253: push   r14
    0x23ea255: push   r13
    0x23ea257: push   r12
    0x23ea259: push   rbx
    0x23ea25a: sub    rsp,0x118
    0x23ea261: mov    r13,rsi
    0x23ea264: mov    r12,rdi
    0x23ea267: lea    r15,[rsp+0x80]
    0x23ea26f: mov    rbp,QWORD PTR [rip+0x1733042]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23ea276: lea    rbx,[rbp+0x40]
    0x23ea27a: mov    QWORD PTR [rsp+0x10],rbx
    0x23ea27f: lea    r14,[rsp+0x18]
    0x23ea284: mov    rax,QWORD PTR [rip+0x172dfbd]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23ea28b: lea    rcx,[rax+0x18]
    0x23ea28f: mov    QWORD PTR [rsp],rcx
    0x23ea293: add    rax,0x40
    0x23ea297: mov    QWORD PTR [rsp+0x80],rax
    0x23ea29f: mov    QWORD PTR [rsp+0x8],0x0
    0x23ea2a8: mov    rdi,r15
    0x23ea2ab: mov    rsi,r14
    0x23ea2ae: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23ea2b3: mov    QWORD PTR [rsp+0x108],0x0
    0x23ea2bf: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23ea2c4: mov    DWORD PTR [rsp+0x110],eax
    0x23ea2cb: lea    rax,[rbp+0x18]
    0x23ea2cf: mov    QWORD PTR [rsp],rax
    0x23ea2d3: add    rbp,0x68
    0x23ea2d7: mov    QWORD PTR [rsp+0x80],rbp
    0x23ea2df: mov    QWORD PTR [rsp+0x10],rbx
    0x23ea2e4: mov    rdi,r14
    0x23ea2e7: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23ea2ec: mov    rax,QWORD PTR [rip+0x17229e5]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23ea2f3: add    rax,0x10
    0x23ea2f7: mov    QWORD PTR [rsp+0x18],rax
    0x23ea2fc: xorps  xmm0,xmm0
    0x23ea2ff: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23ea304: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23ea309: mov    DWORD PTR [rsp+0x78],0x18
    0x23ea311: lea    r15,[rsp+0x10]
    0x23ea316: lea    rsi,[rip+0xb1a8fd]        # 2f04c1a <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x6da>
    0x23ea31d: mov    rdi,r15
    0x23ea320: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ea325: mov    rbp,rax
    0x23ea328: lea    rbx,[r13+0x128]
    0x23ea32f: mov    rdi,rbx
    0x23ea332: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23ea337: mov    rdi,rbp
    0x23ea33a: mov    esi,eax
    0x23ea33c: call   1f89f30 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(unsigned int)@plt>
    0x23ea341: lea    rsi,[rip+0xabaccf]        # 2ea5017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8e7>
    0x23ea348: mov    rdi,rax
    0x23ea34b: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ea350: mov    rbp,rax
    0x23ea353: mov    rdi,rbx
    0x23ea356: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x23ea35b: mov    rdi,rbp
    0x23ea35e: mov    esi,eax
    0x23ea360: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ea365: lea    rsi,[rip+0xabad18]        # 2ea5084 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf954>
    0x23ea36c: mov    rdi,rax
    0x23ea36f: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ea374: mov    esi,DWORD PTR [r13+0x130]
    0x23ea37b: mov    rdi,rax
    0x23ea37e: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ea383: lea    rsi,[rip+0xabad06]        # 2ea5090 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf960>
    0x23ea38a: mov    rdi,rax
    0x23ea38d: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ea392: mov    esi,DWORD PTR [r13+0x134]
    0x23ea399: mov    rdi,rax
    0x23ea39c: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ea3a1: mov    rdi,r13
    0x23ea3a4: call   1f81420 <GameEffects::Objects::District::GetDistrict() const@plt>
    0x23ea3a9: test   rax,rax
    0x23ea3ac: je     23ea3f0
    0x23ea3ae: mov    rdi,rax
    0x23ea3b1: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x23ea3b6: mov    rbx,rax
    0x23ea3b9: lea    rsi,[rip+0xabacdd]        # 2ea509d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf96d>
    0x23ea3c0: mov    rdi,r15
    0x23ea3c3: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ea3c8: test   rbx,rbx
    0x23ea3cb: je     23ea3e1
    0x23ea3cd: mov    rdi,rbx
    0x23ea3d0: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x23ea3d5: mov    rdi,r15
    0x23ea3d8: mov    esi,eax
    0x23ea3da: call   1f89f30 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(unsigned int)@plt>
    0x23ea3df: jmp    23ea3f0
    0x23ea3e1: lea    rsi,[rip+0xaac376]        # 2e9675e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x102e>
    0x23ea3e8: mov    rdi,r15
    0x23ea3eb: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ea3f0: mov    rdi,r12
    0x23ea3f3: mov    rsi,r14
    0x23ea3f6: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23ea3fb: mov    rdi,rsp
    0x23ea3fe: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ea403: mov    rax,r12
    0x23ea406: add    rsp,0x118
    0x23ea40d: pop    rbx
    0x23ea40e: pop    r12
    0x23ea410: pop    r13
    0x23ea412: pop    r14
    0x23ea414: pop    r15
    0x23ea416: pop    rbp
    0x23ea417: ret
    0x23ea418: mov    rbx,rax
    0x23ea41b: mov    rsi,QWORD PTR [rip+0x1724c16]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23ea422: add    rsi,0x8
    0x23ea426: mov    rdi,rsp
    0x23ea429: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23ea42e: jmp    23ea433
    0x23ea430: mov    rbx,rax
    0x23ea433: mov    rdi,r15
    0x23ea436: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23ea43b: mov    rdi,rbx
    0x23ea43e: call   1f76d40 <_Unwind_Resume@plt>
    0x23ea443: jmp    23ea447
    0x23ea445: jmp    23ea447
    0x23ea447: mov    rbx,rax
    0x23ea44a: mov    rdi,rsp
    0x23ea44d: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ea452: mov    rdi,rbx
    0x23ea455: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23ea250);
}

// XP2 pending 0x23ea460
bool District::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23ea460: push   rbp
    0x23ea461: push   r15
    0x23ea463: push   r14
    0x23ea465: push   r12
    0x23ea467: push   rbx
    0x23ea468: mov    rbx,rsi
    0x23ea46b: mov    r14,rdi
    0x23ea46e: movabs r15,0xc2d31d316f46c2ab
    0x23ea478: movabs rbp,0x44146d4f8e47cb11
    0x23ea482: mov    rax,QWORD PTR [rbx]
    0x23ea485: mov    rdi,rbx
    0x23ea488: call   QWORD PTR [rax+0x10]
    0x23ea48b: mov    rdi,rax
    0x23ea48e: mov    rsi,rdx
    0x23ea491: mov    rdx,rbp
    0x23ea494: mov    rcx,r15
    0x23ea497: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23ea49c: test   al,al
    0x23ea49e: je     23ea4d4
    0x23ea4a0: lea    r12,[r14+0x128]
    0x23ea4a7: lea    rbp,[rbx+0x128]
    0x23ea4ae: mov    rdi,r12
    0x23ea4b1: mov    rsi,rbp
    0x23ea4b4: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23ea4b9: mov    r15b,0x1
    0x23ea4bc: test   al,al
    0x23ea4be: jne    23ea51c
    0x23ea4c0: mov    rdi,rbp
    0x23ea4c3: mov    rsi,r12
    0x23ea4c6: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23ea4cb: test   al,al
    0x23ea4cd: je     23ea4f6
    0x23ea4cf: xor    r15d,r15d
    0x23ea4d2: jmp    23ea51c
    0x23ea4d4: mov    rax,QWORD PTR [rbx]
    0x23ea4d7: mov    rdi,rbx
    0x23ea4da: call   QWORD PTR [rax+0x10]
    0x23ea4dd: mov    rdi,rax
    0x23ea4e0: mov    rsi,rdx
    0x23ea4e3: mov    rdx,rbp
    0x23ea4e6: mov    rcx,r15
    0x23ea4e9: pop    rbx
    0x23ea4ea: pop    r12
    0x23ea4ec: pop    r14
    0x23ea4ee: pop    r15
    0x23ea4f0: pop    rbp
    0x23ea4f1: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23ea4f6: mov    eax,DWORD PTR [r14+0x130]
    0x23ea4fd: mov    ecx,DWORD PTR [rbx+0x130]
    0x23ea503: cmp    eax,ecx
    0x23ea505: jl     23ea51c
    0x23ea507: cmp    ecx,eax
    0x23ea509: jl     23ea4cf
    0x23ea50b: mov    eax,DWORD PTR [r14+0x134]
    0x23ea512: cmp    eax,DWORD PTR [rbx+0x134]
    0x23ea518: setl   r15b
    0x23ea51c: mov    eax,r15d
    0x23ea51f: pop    rbx
    0x23ea520: pop    r12
    0x23ea522: pop    r14
    0x23ea524: pop    r15
    0x23ea526: pop    rbp
    0x23ea527: ret
    */
    xp2::unimplemented(0x23ea460);
}

} // namespace xp2::GameEffects::Objects
