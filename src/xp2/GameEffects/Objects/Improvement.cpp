#include "xp2/GameEffects/Objects/Improvement.hpp"

namespace xp2::GameEffects::Objects {

// XP2 pending 0x23ec980
Improvement::~Improvement() {
    /* XP2 assembly
    0x23ec980: push   rbx
    0x23ec981: mov    rbx,rdi
    0x23ec984: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23ec989: mov    rdi,rbx
    0x23ec98c: pop    rbx
    0x23ec98d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23ec980);
}

// XP2 pending 0x23ec9c0
xp2::Type<"std::__1::string"> Improvement::GetTypeName() const {
    /* XP2 assembly
    0x23ec9c0: push   r14
    0x23ec9c2: push   rbx
    0x23ec9c3: push   rax
    0x23ec9c4: mov    rbx,rdi
    0x23ec9c7: xorps  xmm0,xmm0
    0x23ec9ca: movups XMMWORD PTR [rbx],xmm0
    0x23ec9cd: mov    QWORD PTR [rbx+0x10],0x0
    0x23ec9d5: lea    r14,[rip+0xab876b]        # 2ea5147 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa17>
    0x23ec9dc: mov    rdi,r14
    0x23ec9df: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ec9e4: mov    rdi,rbx
    0x23ec9e7: mov    rsi,r14
    0x23ec9ea: mov    rdx,rax
    0x23ec9ed: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ec9f2: mov    rax,rbx
    0x23ec9f5: add    rsp,0x8
    0x23ec9f9: pop    rbx
    0x23ec9fa: pop    r14
    0x23ec9fc: ret
    */
    xp2::unimplemented(0x23ec9c0);
}

// XP2 pending 0x23eca00
xp2::Type<"std::__1::string"> Improvement::GetName() const {
    /* XP2 assembly
    0x23eca00: push   r14
    0x23eca02: push   rbx
    0x23eca03: push   rax
    0x23eca04: mov    r14,rsi
    0x23eca07: mov    rbx,rdi
    0x23eca0a: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x23eca0f: mov    esi,DWORD PTR [r14+0x134]
    0x23eca16: mov    rdi,rax
    0x23eca19: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x23eca1e: test   rax,rax
    0x23eca21: je     23eca3e
    0x23eca23: mov    rdi,rax
    0x23eca26: call   1e28a90 <GameCore::Definition::Improvement::GetName() const@plt>
    0x23eca2b: mov    r14,rax
    0x23eca2e: xorps  xmm0,xmm0
    0x23eca31: movups XMMWORD PTR [rbx],xmm0
    0x23eca34: mov    QWORD PTR [rbx+0x10],0x0
    0x23eca3c: jmp    23eca53
    0x23eca3e: xorps  xmm0,xmm0
    0x23eca41: movups XMMWORD PTR [rbx],xmm0
    0x23eca44: mov    QWORD PTR [rbx+0x10],0x0
    0x23eca4c: lea    r14,[rip+0xab8714]        # 2ea5167 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa37>
    0x23eca53: mov    rdi,r14
    0x23eca56: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23eca5b: mov    rdi,rbx
    0x23eca5e: mov    rsi,r14
    0x23eca61: mov    rdx,rax
    0x23eca64: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23eca69: mov    rax,rbx
    0x23eca6c: add    rsp,0x8
    0x23eca70: pop    rbx
    0x23eca71: pop    r14
    0x23eca73: ret
    */
    xp2::unimplemented(0x23eca00);
}

// XP2 pending 0x23ecc60
xp2::Type<"std::__1::string"> Improvement::ToString() const {
    /* XP2 assembly
    0x23ecc60: push   rbp
    0x23ecc61: push   r15
    0x23ecc63: push   r14
    0x23ecc65: push   r13
    0x23ecc67: push   r12
    0x23ecc69: push   rbx
    0x23ecc6a: sub    rsp,0x118
    0x23ecc71: mov    r13,rsi
    0x23ecc74: mov    r15,rdi
    0x23ecc77: lea    r12,[rsp+0x80]
    0x23ecc7f: mov    rbp,QWORD PTR [rip+0x1730632]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23ecc86: lea    rbx,[rbp+0x40]
    0x23ecc8a: mov    QWORD PTR [rsp+0x10],rbx
    0x23ecc8f: lea    r14,[rsp+0x18]
    0x23ecc94: mov    rax,QWORD PTR [rip+0x172b5ad]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23ecc9b: lea    rcx,[rax+0x18]
    0x23ecc9f: mov    QWORD PTR [rsp],rcx
    0x23ecca3: add    rax,0x40
    0x23ecca7: mov    QWORD PTR [rsp+0x80],rax
    0x23eccaf: mov    QWORD PTR [rsp+0x8],0x0
    0x23eccb8: mov    rdi,r12
    0x23eccbb: mov    rsi,r14
    0x23eccbe: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23eccc3: mov    QWORD PTR [rsp+0x108],0x0
    0x23ecccf: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23eccd4: mov    DWORD PTR [rsp+0x110],eax
    0x23eccdb: lea    rax,[rbp+0x18]
    0x23eccdf: mov    QWORD PTR [rsp],rax
    0x23ecce3: add    rbp,0x68
    0x23ecce7: mov    QWORD PTR [rsp+0x80],rbp
    0x23eccef: mov    QWORD PTR [rsp+0x10],rbx
    0x23eccf4: mov    rdi,r14
    0x23eccf7: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23eccfc: mov    rax,QWORD PTR [rip+0x171ffd5]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23ecd03: add    rax,0x10
    0x23ecd07: mov    QWORD PTR [rsp+0x18],rax
    0x23ecd0c: xorps  xmm0,xmm0
    0x23ecd0f: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23ecd14: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23ecd19: mov    DWORD PTR [rsp+0x78],0x18
    0x23ecd21: lea    rdi,[rsp+0x10]
    0x23ecd26: lea    rsi,[rip+0xb17e29]        # 2f04b56 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x616>
    0x23ecd2d: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ecd32: mov    esi,DWORD PTR [r13+0x134]
    0x23ecd39: mov    rdi,rax
    0x23ecd3c: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ecd41: lea    rsi,[rip+0xab8433]        # 2ea517b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa4b>
    0x23ecd48: mov    rdi,rax
    0x23ecd4b: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ecd50: mov    esi,DWORD PTR [r13+0x130]
    0x23ecd57: mov    rdi,rax
    0x23ecd5a: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ecd5f: lea    rsi,[rip+0xab82b1]        # 2ea5017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8e7>
    0x23ecd66: mov    rdi,rax
    0x23ecd69: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ecd6e: mov    esi,DWORD PTR [r13+0x138]
    0x23ecd75: mov    rdi,rax
    0x23ecd78: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ecd7d: mov    rdi,r15
    0x23ecd80: mov    rsi,r14
    0x23ecd83: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23ecd88: mov    rdi,rsp
    0x23ecd8b: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ecd90: mov    rax,r15
    0x23ecd93: add    rsp,0x118
    0x23ecd9a: pop    rbx
    0x23ecd9b: pop    r12
    0x23ecd9d: pop    r13
    0x23ecd9f: pop    r14
    0x23ecda1: pop    r15
    0x23ecda3: pop    rbp
    0x23ecda4: ret
    0x23ecda5: mov    rbx,rax
    0x23ecda8: mov    rsi,QWORD PTR [rip+0x1722289]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23ecdaf: add    rsi,0x8
    0x23ecdb3: mov    rdi,rsp
    0x23ecdb6: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23ecdbb: jmp    23ecdc0
    0x23ecdbd: mov    rbx,rax
    0x23ecdc0: mov    rdi,r12
    0x23ecdc3: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23ecdc8: mov    rdi,rbx
    0x23ecdcb: call   1f76d40 <_Unwind_Resume@plt>
    0x23ecdd0: mov    rbx,rax
    0x23ecdd3: mov    rdi,rsp
    0x23ecdd6: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ecddb: mov    rdi,rbx
    0x23ecdde: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23ecc60);
}

// XP2 pending 0x23ece00
bool Improvement::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23ece00: push   r15
    0x23ece02: push   r14
    0x23ece04: push   r12
    0x23ece06: push   rbx
    0x23ece07: push   rax
    0x23ece08: mov    rbx,rsi
    0x23ece0b: mov    r12,rdi
    0x23ece0e: movabs r14,0x451ad7781fac5e3a
    0x23ece18: movabs r15,0x190e6e0cea11a2a7
    0x23ece22: mov    rax,QWORD PTR [rbx]
    0x23ece25: mov    rdi,rbx
    0x23ece28: call   QWORD PTR [rax+0x10]
    0x23ece2b: mov    rdi,rax
    0x23ece2e: mov    rsi,rdx
    0x23ece31: mov    rdx,r14
    0x23ece34: mov    rcx,r15
    0x23ece37: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23ece3c: test   al,al
    0x23ece3e: je     23ece64
    0x23ece40: add    r12,0x128
    0x23ece47: add    rbx,0x128
    0x23ece4e: mov    rdi,r12
    0x23ece51: mov    rsi,rbx
    0x23ece54: add    rsp,0x8
    0x23ece58: pop    rbx
    0x23ece59: pop    r12
    0x23ece5b: pop    r14
    0x23ece5d: pop    r15
    0x23ece5f: jmp    1f3c530 <GameEffects::ImprovementReference::operator<(GameEffects::ImprovementReference const&) const@plt>
    0x23ece64: mov    rax,QWORD PTR [rbx]
    0x23ece67: mov    rdi,rbx
    0x23ece6a: call   QWORD PTR [rax+0x10]
    0x23ece6d: mov    rdi,rax
    0x23ece70: mov    rsi,rdx
    0x23ece73: mov    rdx,r14
    0x23ece76: mov    rcx,r15
    0x23ece79: add    rsp,0x8
    0x23ece7d: pop    rbx
    0x23ece7e: pop    r12
    0x23ece80: pop    r14
    0x23ece82: pop    r15
    0x23ece84: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    */
    xp2::unimplemented(0x23ece00);
}

} // namespace xp2::GameEffects::Objects
