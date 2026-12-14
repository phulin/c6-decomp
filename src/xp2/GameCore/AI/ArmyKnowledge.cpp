#include "xp2/GameCore/AI/ArmyKnowledge.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1ffd7c0
xp2::Type<"AutoVariableString"> ArmyKnowledge::toString() const {
    /* XP2 assembly
    0x1ffd7c0: push   rbp
    0x1ffd7c1: push   r15
    0x1ffd7c3: push   r14
    0x1ffd7c5: push   r13
    0x1ffd7c7: push   r12
    0x1ffd7c9: push   rbx
    0x1ffd7ca: sub    rsp,0x18
    0x1ffd7ce: mov    rbp,rsi
    0x1ffd7d1: mov    r13,rdi
    0x1ffd7d4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1ffd7d9: mov    rdi,rbp
    0x1ffd7dc: call   1e85270 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffd7e1: mov    r14,rax
    0x1ffd7e4: mov    rdi,rbp
    0x1ffd7e7: call   1e2cf50 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffd7ec: mov    QWORD PTR [rsp+0x10],rax
    0x1ffd7f1: cmp    r14,rax
    0x1ffd7f4: je     1ffd8ad
    0x1ffd7fa: lea    rbx,[rip+0xe004bb]        # 2dfdcbc <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x18c>
    0x1ffd801: xor    ebp,ebp
    0x1ffd803: mov    rdi,r14
    0x1ffd806: call   1f6db70 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1ffd80b: mov    ecx,eax
    0x1ffd80d: xor    eax,eax
    0x1ffd80f: mov    rdi,r13
    0x1ffd812: mov    rsi,rbx
    0x1ffd815: mov    edx,ebp
    0x1ffd817: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffd81c: mov    DWORD PTR [rsp+0xc],ebp
    0x1ffd820: mov    rdi,r14
    0x1ffd823: call   1e55300 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffd828: mov    r12,rax
    0x1ffd82b: mov    rdi,r14
    0x1ffd82e: call   1e047d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffd833: mov    r15,rax
    0x1ffd836: cmp    r12,r15
    0x1ffd839: jne    1ffd849
    0x1ffd83b: jmp    1ffd890
    0x1ffd83d: nop    DWORD PTR [rax]
    0x1ffd840: add    r12,0x20
    0x1ffd844: cmp    r12,r15
    0x1ffd847: je     1ffd890
    0x1ffd849: mov    ecx,DWORD PTR [r12+0xc]
    0x1ffd84e: mov    r8d,DWORD PTR [r12+0x10]
    0x1ffd853: mov    r9d,DWORD PTR [r12+0x14]
    0x1ffd858: mov    edx,DWORD PTR [r12]
    0x1ffd85c: mov    r10d,DWORD PTR [r12+0x4]
    0x1ffd861: mov    r11d,DWORD PTR [r12+0x8]
    0x1ffd866: mov    ebp,DWORD PTR [r12+0x1c]
    0x1ffd86b: mov    ebx,DWORD PTR [r12+0x18]
    0x1ffd870: mov    eax,0x0
    0x1ffd875: mov    rdi,r13
    0x1ffd878: lea    rsi,[rip+0xe0044c]        # 2dfdccb <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x19b>
    0x1ffd87f: push   rbx
    0x1ffd880: push   rbp
    0x1ffd881: push   r11
    0x1ffd883: push   r10
    0x1ffd885: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffd88a: add    rsp,0x20
    0x1ffd88e: jmp    1ffd840
    0x1ffd890: mov    ebp,DWORD PTR [rsp+0xc]
    0x1ffd894: add    ebp,0x1
    0x1ffd897: add    r14,0x18
    0x1ffd89b: cmp    r14,QWORD PTR [rsp+0x10]
    0x1ffd8a0: lea    rbx,[rip+0xe00415]        # 2dfdcbc <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x18c>
    0x1ffd8a7: jne    1ffd803
    0x1ffd8ad: mov    rax,r13
    0x1ffd8b0: add    rsp,0x18
    0x1ffd8b4: pop    rbx
    0x1ffd8b5: pop    r12
    0x1ffd8b7: pop    r13
    0x1ffd8b9: pop    r14
    0x1ffd8bb: pop    r15
    0x1ffd8bd: pop    rbp
    0x1ffd8be: ret
    0x1ffd8bf: jmp    1ffd8c1
    0x1ffd8c1: mov    rbp,rax
    0x1ffd8c4: mov    rdi,r13
    0x1ffd8c7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1ffd8cc: mov    rdi,rbp
    0x1ffd8cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffd7c0);
}

// XP2 pending 0x1ffec30
ArmyKnowledge::ArmyKnowledge() {
    /* XP2 assembly
    0x1ffec30: jmp    1fadb20 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x1ffec30);
}

// XP2 pending 0x1ffec40
ArmyKnowledge::~ArmyKnowledge() {
    /* XP2 assembly
    0x1ffec40: jmp    1ebade0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x1ffec40);
}

// XP2 pending 0x1ffec50
void ArmyKnowledge::Initialize() {
    /* XP2 assembly
    0x1ffec50: push   rbx
    0x1ffec51: mov    rbx,rdi
    0x1ffec54: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1ffec59: mov    rdi,rax
    0x1ffec5c: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x1ffec61: mov    esi,eax
    0x1ffec63: mov    rdi,rbx
    0x1ffec66: pop    rbx
    0x1ffec67: jmp    1efc960 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    */
    xp2::unimplemented(0x1ffec50);
}

// XP2 pending 0x1ffec70
void ArmyKnowledge::Uninitialize() {
    /* XP2 assembly
    0x1ffec70: jmp    1f01a30 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::deallocate()@plt>
    */
    xp2::unimplemented(0x1ffec70);
}

// XP2 pending 0x1ffec80
void ArmyKnowledge::IncrementTurn() {
    /* XP2 assembly
    0x1ffec80: push   r15
    0x1ffec82: push   r14
    0x1ffec84: push   rbx
    0x1ffec85: mov    rbx,rdi
    0x1ffec88: call   1e160e0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1ffec8d: mov    r15,rax
    0x1ffec90: mov    rdi,rbx
    0x1ffec93: call   1f9e3a0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1ffec98: mov    r14,rax
    0x1ffec9b: cmp    r15,r14
    0x1ffec9e: jne    1ffecb9
    0x1ffeca0: jmp    1ffed06
    0x1ffeca2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1ffecb0: add    r15,0x18
    0x1ffecb4: cmp    r15,r14
    0x1ffecb7: je     1ffed06
    0x1ffecb9: mov    rdi,r15
    0x1ffecbc: call   1ee0a30 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1ffecc1: jmp    1ffecdb
    0x1ffecc3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1ffecd0: mov    rdi,r15
    0x1ffecd3: mov    rsi,rbx
    0x1ffecd6: call   1e1b890 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::UnitInfo*)@plt>
    0x1ffecdb: mov    rbx,rax
    0x1ffecde: jmp    1ffece4
    0x1ffece0: add    rbx,0x20
    0x1ffece4: mov    rdi,r15
    0x1ffece7: call   1f91ff0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1ffecec: cmp    rbx,rax
    0x1ffecef: je     1ffecb0
    0x1ffecf1: test   rbx,rbx
    0x1ffecf4: je     1ffece0
    0x1ffecf6: mov    eax,DWORD PTR [rbx+0xc]
    0x1ffecf9: lea    ecx,[rax+0x1]
    0x1ffecfc: mov    DWORD PTR [rbx+0xc],ecx
    0x1ffecff: cmp    eax,0x15
    0x1ffed02: jae    1ffecd0
    0x1ffed04: jmp    1ffece0
    0x1ffed06: pop    rbx
    0x1ffed07: pop    r14
    0x1ffed09: pop    r15
    0x1ffed0b: ret
    */
    xp2::unimplemented(0x1ffec80);
}

// XP2 pending 0x1ffed10
void ArmyKnowledge::AddUnit(GameCore::UnitTypes unit, const GameCore::PlotCoord & location, unsigned int damage, GameCore::MilitaryFormationTypes formation, GameCore::IDType unitId) {
    /* XP2 assembly
    0x1ffed10: push   rbp
    0x1ffed11: push   r15
    0x1ffed13: push   r14
    0x1ffed15: push   r13
    0x1ffed17: push   r12
    0x1ffed19: push   rbx
    0x1ffed1a: sub    rsp,0x18
    0x1ffed1e: mov    ebp,r9d
    0x1ffed21: mov    r15d,r8d
    0x1ffed24: mov    r12d,ecx
    0x1ffed27: mov    rbx,rdx
    0x1ffed2a: mov    r13d,esi
    0x1ffed2d: mov    r14,rdi
    0x1ffed30: call   1f8aaa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1ffed35: cmp    eax,r13d
    0x1ffed38: jle    1ffeecf
    0x1ffed3e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1ffed43: mov    rcx,QWORD PTR [rax]
    0x1ffed46: mov    rdi,rax
    0x1ffed49: mov    QWORD PTR [rsp+0x10],rbx
    0x1ffed4e: mov    rsi,rbx
    0x1ffed51: call   QWORD PTR [rcx+0x78]
    0x1ffed54: mov    rbx,rax
    0x1ffed57: mov    rdi,rbx
    0x1ffed5a: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x1ffed5f: mov    rdi,rax
    0x1ffed62: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x1ffed67: mov    DWORD PTR [rsp+0x8],eax
    0x1ffed6b: mov    rdi,rbx
    0x1ffed6e: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x1ffed73: test   rax,rax
    0x1ffed76: mov    DWORD PTR [rsp+0xc],r12d
    0x1ffed7b: mov    r12d,r15d
    0x1ffed7e: je     1ffed96
    0x1ffed80: mov    rdi,rbx
    0x1ffed83: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x1ffed88: mov    rdi,rax
    0x1ffed8b: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x1ffed90: mov    DWORD PTR [rsp+0x4],eax
    0x1ffed94: jmp    1ffed9e
    0x1ffed96: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x1ffed9e: movsxd r13,r13d
    0x1ffeda1: mov    rdi,r14
    0x1ffeda4: mov    rsi,r13
    0x1ffeda7: call   1f09aa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffedac: mov    r15,rax
    0x1ffedaf: mov    rdi,r15
    0x1ffedb2: call   1ee0a30 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1ffedb7: mov    rbx,rax
    0x1ffedba: mov    rdi,r15
    0x1ffedbd: call   1f91ff0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1ffedc2: cmp    rbx,rax
    0x1ffedc5: mov    r15d,r12d
    0x1ffedc8: mov    r12d,DWORD PTR [rsp+0xc]
    0x1ffedcd: je     1ffede1
    0x1ffedcf: nop
    0x1ffedd0: cmp    DWORD PTR [rbx],ebp
    0x1ffedd2: je     1ffeea6
    0x1ffedd8: add    rbx,0x20
    0x1ffeddc: cmp    rax,rbx
    0x1ffeddf: jne    1ffedd0
    0x1ffede1: mov    rdi,r14
    0x1ffede4: mov    rsi,r13
    0x1ffede7: call   1f09aa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffedec: mov    rdi,rax
    0x1ffedef: call   1ec1c60 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x1ffedf4: mov    rdi,r14
    0x1ffedf7: mov    rsi,r13
    0x1ffedfa: call   1f09aa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffedff: mov    rdi,rax
    0x1ffee02: call   1f8a4b0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1ffee07: mov    DWORD PTR [rax],ebp
    0x1ffee09: mov    rdi,r14
    0x1ffee0c: mov    rsi,r13
    0x1ffee0f: call   1f09aa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffee14: mov    rdi,rax
    0x1ffee17: call   1f8a4b0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1ffee1c: mov    rcx,QWORD PTR [rsp+0x10]
    0x1ffee21: mov    rcx,QWORD PTR [rcx]
    0x1ffee24: mov    QWORD PTR [rax+0x10],rcx
    0x1ffee28: mov    rdi,r14
    0x1ffee2b: mov    rsi,r13
    0x1ffee2e: call   1f09aa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffee33: mov    rdi,rax
    0x1ffee36: call   1f8a4b0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1ffee3b: mov    ecx,DWORD PTR [rsp+0x8]
    0x1ffee3f: mov    DWORD PTR [rax+0x18],ecx
    0x1ffee42: mov    rdi,r14
    0x1ffee45: mov    rsi,r13
    0x1ffee48: call   1f09aa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffee4d: mov    rdi,rax
    0x1ffee50: call   1f8a4b0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1ffee55: mov    ecx,DWORD PTR [rsp+0x4]
    0x1ffee59: mov    DWORD PTR [rax+0x1c],ecx
    0x1ffee5c: mov    rdi,r14
    0x1ffee5f: mov    rsi,r13
    0x1ffee62: call   1f09aa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffee67: mov    rdi,rax
    0x1ffee6a: call   1f8a4b0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1ffee6f: mov    DWORD PTR [rax+0x4],r12d
    0x1ffee73: mov    rdi,r14
    0x1ffee76: mov    rsi,r13
    0x1ffee79: call   1f09aa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffee7e: mov    rdi,rax
    0x1ffee81: call   1f8a4b0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1ffee86: mov    DWORD PTR [rax+0x8],r15d
    0x1ffee8a: mov    rdi,r14
    0x1ffee8d: mov    rsi,r13
    0x1ffee90: call   1f09aa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffee95: mov    rdi,rax
    0x1ffee98: call   1f8a4b0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1ffee9d: mov    DWORD PTR [rax+0xc],0x0
    0x1ffeea4: jmp    1ffeecf
    0x1ffeea6: mov    DWORD PTR [rbx+0xc],0x0
    0x1ffeead: mov    rax,QWORD PTR [rsp+0x10]
    0x1ffeeb2: mov    rax,QWORD PTR [rax]
    0x1ffeeb5: mov    QWORD PTR [rbx+0x10],rax
    0x1ffeeb9: mov    eax,DWORD PTR [rsp+0x8]
    0x1ffeebd: mov    DWORD PTR [rbx+0x18],eax
    0x1ffeec0: mov    eax,DWORD PTR [rsp+0x4]
    0x1ffeec4: mov    DWORD PTR [rbx+0x1c],eax
    0x1ffeec7: mov    DWORD PTR [rbx+0x4],r12d
    0x1ffeecb: mov    DWORD PTR [rbx+0x8],r15d
    0x1ffeecf: add    rsp,0x18
    0x1ffeed3: pop    rbx
    0x1ffeed4: pop    r12
    0x1ffeed6: pop    r13
    0x1ffeed8: pop    r14
    0x1ffeeda: pop    r15
    0x1ffeedc: pop    rbp
    0x1ffeedd: ret
    */
    xp2::unimplemented(0x1ffed10);
}

// XP2 pending 0x1ffeee0
int ArmyKnowledge::operator[](unsigned int index) const {
    /* XP2 assembly
    0x1ffeee0: push   rbp
    0x1ffeee1: push   rbx
    0x1ffeee2: push   rax
    0x1ffeee3: mov    ebp,esi
    0x1ffeee5: mov    rbx,rdi
    0x1ffeee8: call   1f8aaa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1ffeeed: cmp    eax,ebp
    0x1ffeeef: jbe    1ffef09
    0x1ffeef1: mov    esi,ebp
    0x1ffeef3: mov    rdi,rbx
    0x1ffeef6: call   1e1d9d0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffeefb: mov    rdi,rax
    0x1ffeefe: add    rsp,0x8
    0x1ffef02: pop    rbx
    0x1ffef03: pop    rbp
    0x1ffef04: jmp    1f6db70 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1ffef09: xor    eax,eax
    0x1ffef0b: add    rsp,0x8
    0x1ffef0f: pop    rbx
    0x1ffef10: pop    rbp
    0x1ffef11: ret
    */
    xp2::unimplemented(0x1ffeee0);
}

// XP2 pending 0x1ffef20
GameCore::IDType ArmyKnowledge::GetUnit(unsigned int unitType, unsigned int index) const {
    /* XP2 assembly
    0x1ffef20: push   rbp
    0x1ffef21: push   r15
    0x1ffef23: push   r14
    0x1ffef25: push   r12
    0x1ffef27: push   rbx
    0x1ffef28: mov    r14d,edx
    0x1ffef2b: mov    ebp,esi
    0x1ffef2d: mov    rbx,rdi
    0x1ffef30: call   1f8aaa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1ffef35: mov    r12d,0xffffffff
    0x1ffef3b: cmp    eax,ebp
    0x1ffef3d: jbe    1ffef73
    0x1ffef3f: mov    r15d,ebp
    0x1ffef42: mov    rdi,rbx
    0x1ffef45: mov    rsi,r15
    0x1ffef48: call   1e1d9d0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffef4d: mov    rdi,rax
    0x1ffef50: call   1f6db70 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1ffef55: cmp    eax,r14d
    0x1ffef58: jbe    1ffef73
    0x1ffef5a: mov    rdi,rbx
    0x1ffef5d: mov    rsi,r15
    0x1ffef60: call   1e1d9d0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffef65: mov    esi,r14d
    0x1ffef68: mov    rdi,rax
    0x1ffef6b: call   1f6cfb0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffef70: mov    r12d,DWORD PTR [rax]
    0x1ffef73: mov    eax,r12d
    0x1ffef76: pop    rbx
    0x1ffef77: pop    r12
    0x1ffef79: pop    r14
    0x1ffef7b: pop    r15
    0x1ffef7d: pop    rbp
    0x1ffef7e: ret
    */
    xp2::unimplemented(0x1ffef20);
}

// XP2 pending 0x1ffef80
int ArmyKnowledge::At(unsigned int index, const GameCore::PlotCoord & loc, unsigned int range, unsigned int numTurns) const {
    /* XP2 assembly
    0x1ffef80: push   rbp
    0x1ffef81: push   r15
    0x1ffef83: push   r14
    0x1ffef85: push   r13
    0x1ffef87: push   r12
    0x1ffef89: push   rbx
    0x1ffef8a: push   rax
    0x1ffef8b: mov    r13d,r8d
    0x1ffef8e: mov    r12d,ecx
    0x1ffef91: mov    r15,rdx
    0x1ffef94: mov    ebx,esi
    0x1ffef96: mov    r14,rdi
    0x1ffef99: call   1f8aaa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1ffef9e: xor    ebp,ebp
    0x1ffefa0: cmp    eax,ebx
    0x1ffefa2: jbe    1fff019
    0x1ffefa4: mov    QWORD PTR [rsp],r15
    0x1ffefa8: mov    r15d,r12d
    0x1ffefab: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1ffefb0: mov    r12,rax
    0x1ffefb3: mov    esi,ebx
    0x1ffefb5: mov    rdi,r14
    0x1ffefb8: call   1e1d9d0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffefbd: mov    r14,rax
    0x1ffefc0: mov    rdi,r14
    0x1ffefc3: call   1e55300 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffefc8: mov    rbx,rax
    0x1ffefcb: mov    rdi,r14
    0x1ffefce: call   1e047d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffefd3: mov    r14,rax
    0x1ffefd6: cmp    rbx,r14
    0x1ffefd9: je     1fff019
    0x1ffefdb: sub    r14,rbx
    0x1ffefde: add    rbx,0x10
    0x1ffefe2: xor    ebp,ebp
    0x1ffefe4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1ffeff0: cmp    DWORD PTR [rbx-0x4],r13d
    0x1ffeff4: ja     1fff00f
    0x1ffeff6: mov    rdi,r12
    0x1ffeff9: mov    rsi,QWORD PTR [rsp]
    0x1ffeffd: mov    rdx,rbx
    0x1fff000: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x1fff005: xor    ecx,ecx
    0x1fff007: cmp    eax,r15d
    0x1fff00a: setbe  cl
    0x1fff00d: add    ebp,ecx
    0x1fff00f: add    rbx,0x20
    0x1fff013: add    r14,0xffffffffffffffe0
    0x1fff017: jne    1ffeff0
    0x1fff019: mov    eax,ebp
    0x1fff01b: add    rsp,0x8
    0x1fff01f: pop    rbx
    0x1fff020: pop    r12
    0x1fff022: pop    r13
    0x1fff024: pop    r14
    0x1fff026: pop    r15
    0x1fff028: pop    rbp
    0x1fff029: ret
    */
    xp2::unimplemented(0x1ffef80);
}

// XP2 pending 0x1fff030
int ArmyKnowledge::UnitsAt(unsigned int index, const GameCore::PlotCoord & loc, unsigned int range, xp2::Type<"GameCore::AI::ArmyKnowledge::UnitInfoList"> & info, unsigned int numTurns) const {
    /* XP2 assembly
    0x1fff030: push   rbp
    0x1fff031: push   r15
    0x1fff033: push   r14
    0x1fff035: push   r13
    0x1fff037: push   r12
    0x1fff039: push   rbx
    0x1fff03a: push   rax
    0x1fff03b: mov    ebp,r9d
    0x1fff03e: mov    r13,r8
    0x1fff041: mov    r15d,ecx
    0x1fff044: mov    r12,rdx
    0x1fff047: mov    ebx,esi
    0x1fff049: mov    r14,rdi
    0x1fff04c: call   1f8aaa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fff051: cmp    eax,ebx
    0x1fff053: jbe    1fff0e9
    0x1fff059: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1fff05e: mov    rdi,r13
    0x1fff061: mov    r13,rax
    0x1fff064: mov    QWORD PTR [rsp],rdi
    0x1fff068: call   1f478e0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fff06d: mov    esi,ebx
    0x1fff06f: mov    rdi,r14
    0x1fff072: call   1e1d9d0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fff077: mov    r14,rax
    0x1fff07a: mov    rdi,r14
    0x1fff07d: call   1e55300 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fff082: mov    rbx,rax
    0x1fff085: mov    rdi,r14
    0x1fff088: call   1e047d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fff08d: mov    r14,rax
    0x1fff090: cmp    rbx,r14
    0x1fff093: je     1fff0d2
    0x1fff095: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fff0a0: test   ebp,ebp
    0x1fff0a2: js     1fff0a9
    0x1fff0a4: cmp    DWORD PTR [rbx+0xc],ebp
    0x1fff0a7: ja     1fff0c9
    0x1fff0a9: lea    rdx,[rbx+0x10]
    0x1fff0ad: mov    rdi,r13
    0x1fff0b0: mov    rsi,r12
    0x1fff0b3: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x1fff0b8: cmp    eax,r15d
    0x1fff0bb: ja     1fff0c9
    0x1fff0bd: mov    rdi,QWORD PTR [rsp]
    0x1fff0c1: mov    rsi,rbx
    0x1fff0c4: call   1f53690 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::UnitInfo const&)@plt>
    0x1fff0c9: add    rbx,0x20
    0x1fff0cd: cmp    r14,rbx
    0x1fff0d0: jne    1fff0a0
    0x1fff0d2: mov    rdi,QWORD PTR [rsp]
    0x1fff0d6: add    rsp,0x8
    0x1fff0da: pop    rbx
    0x1fff0db: pop    r12
    0x1fff0dd: pop    r13
    0x1fff0df: pop    r14
    0x1fff0e1: pop    r15
    0x1fff0e3: pop    rbp
    0x1fff0e4: jmp    1f6db70 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fff0e9: xor    eax,eax
    0x1fff0eb: add    rsp,0x8
    0x1fff0ef: pop    rbx
    0x1fff0f0: pop    r12
    0x1fff0f2: pop    r13
    0x1fff0f4: pop    r14
    0x1fff0f6: pop    r15
    0x1fff0f8: pop    rbp
    0x1fff0f9: ret
    */
    xp2::unimplemented(0x1fff030);
}

// XP2 pending 0x1fff100
int ArmyKnowledge::UnitsIn(unsigned int index, GameCore::IDType area, GameCore::IDType region, xp2::Type<"GameCore::AI::ArmyKnowledge::UnitInfoList"> & info) const {
    /* XP2 assembly
    0x1fff100: push   rbp
    0x1fff101: push   r15
    0x1fff103: push   r14
    0x1fff105: push   r12
    0x1fff107: push   rbx
    0x1fff108: mov    r15,r8
    0x1fff10b: mov    r14d,ecx
    0x1fff10e: mov    r12d,edx
    0x1fff111: mov    ebp,esi
    0x1fff113: mov    rbx,rdi
    0x1fff116: call   1f8aaa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fff11b: cmp    eax,ebp
    0x1fff11d: jbe    1fff190
    0x1fff11f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1fff124: mov    rdi,r15
    0x1fff127: call   1f478e0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fff12c: mov    esi,ebp
    0x1fff12e: mov    rdi,rbx
    0x1fff131: call   1e1d9d0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fff136: mov    rbp,rax
    0x1fff139: mov    rdi,rbp
    0x1fff13c: call   1e55300 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fff141: mov    rbx,rax
    0x1fff144: mov    rdi,rbp
    0x1fff147: call   1e047d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fff14c: mov    rbp,rax
    0x1fff14f: cmp    rbx,rbp
    0x1fff152: je     1fff180
    0x1fff154: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fff160: cmp    DWORD PTR [rbx+0x18],r12d
    0x1fff164: je     1fff16c
    0x1fff166: cmp    DWORD PTR [rbx+0x1c],r14d
    0x1fff16a: jne    1fff177
    0x1fff16c: mov    rdi,r15
    0x1fff16f: mov    rsi,rbx
    0x1fff172: call   1f53690 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::UnitInfo const&)@plt>
    0x1fff177: add    rbx,0x20
    0x1fff17b: cmp    rbp,rbx
    0x1fff17e: jne    1fff160
    0x1fff180: mov    rdi,r15
    0x1fff183: pop    rbx
    0x1fff184: pop    r12
    0x1fff186: pop    r14
    0x1fff188: pop    r15
    0x1fff18a: pop    rbp
    0x1fff18b: jmp    1f6db70 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fff190: xor    eax,eax
    0x1fff192: pop    rbx
    0x1fff193: pop    r12
    0x1fff195: pop    r14
    0x1fff197: pop    r15
    0x1fff199: pop    rbp
    0x1fff19a: ret
    */
    xp2::unimplemented(0x1fff100);
}

// XP2 pending 0x1fff1a0
int ArmyKnowledge::Units(unsigned int index, xp2::Type<"GameCore::AI::ArmyKnowledge::UnitInfoList"> & info) const {
    /* XP2 assembly
    0x1fff1a0: push   rbp
    0x1fff1a1: push   r15
    0x1fff1a3: push   r14
    0x1fff1a5: push   rbx
    0x1fff1a6: push   rax
    0x1fff1a7: mov    r14,rdx
    0x1fff1aa: mov    ebp,esi
    0x1fff1ac: mov    rbx,rdi
    0x1fff1af: call   1f8aaa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fff1b4: cmp    eax,ebp
    0x1fff1b6: jbe    1fff216
    0x1fff1b8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1fff1bd: mov    rdi,r14
    0x1fff1c0: call   1f478e0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fff1c5: mov    esi,ebp
    0x1fff1c7: mov    rdi,rbx
    0x1fff1ca: call   1e1d9d0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fff1cf: mov    rbp,rax
    0x1fff1d2: mov    rdi,rbp
    0x1fff1d5: call   1e55300 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fff1da: mov    rbx,rax
    0x1fff1dd: mov    rdi,rbp
    0x1fff1e0: call   1e047d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fff1e5: mov    r15,rax
    0x1fff1e8: cmp    rbx,r15
    0x1fff1eb: je     1fff204
    0x1fff1ed: nop    DWORD PTR [rax]
    0x1fff1f0: mov    rdi,r14
    0x1fff1f3: mov    rsi,rbx
    0x1fff1f6: call   1f53690 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::UnitInfo const&)@plt>
    0x1fff1fb: add    rbx,0x20
    0x1fff1ff: cmp    r15,rbx
    0x1fff202: jne    1fff1f0
    0x1fff204: mov    rdi,r14
    0x1fff207: add    rsp,0x8
    0x1fff20b: pop    rbx
    0x1fff20c: pop    r14
    0x1fff20e: pop    r15
    0x1fff210: pop    rbp
    0x1fff211: jmp    1f6db70 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fff216: xor    eax,eax
    0x1fff218: add    rsp,0x8
    0x1fff21c: pop    rbx
    0x1fff21d: pop    r14
    0x1fff21f: pop    r15
    0x1fff221: pop    rbp
    0x1fff222: ret
    */
    xp2::unimplemented(0x1fff1a0);
}

// XP2 pending 0x1fff230
void ArmyKnowledge::Reset() {
    /* XP2 assembly
    0x1fff230: push   r14
    0x1fff232: push   rbx
    0x1fff233: push   rax
    0x1fff234: mov    r14,rdi
    0x1fff237: call   1e160e0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fff23c: mov    rbx,rax
    0x1fff23f: mov    rdi,r14
    0x1fff242: call   1f9e3a0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fff247: mov    r14,rax
    0x1fff24a: cmp    rbx,r14
    0x1fff24d: je     1fff261
    0x1fff24f: nop
    0x1fff250: mov    rdi,rbx
    0x1fff253: call   1f478e0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fff258: add    rbx,0x18
    0x1fff25c: cmp    r14,rbx
    0x1fff25f: jne    1fff250
    0x1fff261: add    rsp,0x8
    0x1fff265: pop    rbx
    0x1fff266: pop    r14
    0x1fff268: ret
    */
    xp2::unimplemented(0x1fff230);
}

// XP2 pending 0x1fff270
void ArmyKnowledge::LogArmyKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    /* XP2 assembly
    0x1fff270: push   rbp
    0x1fff271: push   r15
    0x1fff273: push   r14
    0x1fff275: push   r13
    0x1fff277: push   r12
    0x1fff279: push   rbx
    0x1fff27a: sub    rsp,0x28
    0x1fff27e: mov    rbp,rcx
    0x1fff281: mov    r14d,edx
    0x1fff284: mov    ebx,esi
    0x1fff286: mov    r13,rdi
    0x1fff289: test   rbp,rbp
    0x1fff28c: je     1fff431
    0x1fff292: mov    rdi,r13
    0x1fff295: call   1f8aaa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fff29a: test   eax,eax
    0x1fff29c: je     1fff431
    0x1fff2a2: mov    DWORD PTR [rsp+0x10],ebx
    0x1fff2a6: mov    QWORD PTR [rsp+0x20],rbp
    0x1fff2ab: mov    DWORD PTR [rsp+0x14],r14d
    0x1fff2b0: lea    rsi,[rip+0xdfda9b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x1fff2b7: lea    rdi,[rsp+0x8]
    0x1fff2bc: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x1fff2c1: mov    rdi,rsp
    0x1fff2c4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x1fff2c9: xor    r15d,r15d
    0x1fff2cc: mov    QWORD PTR [rsp+0x18],r13
    0x1fff2d1: jmp    1fff2e4
    0x1fff2d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fff2e0: add    r15,0x1
    0x1fff2e4: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fff2e9: mov    rdi,rax
    0x1fff2ec: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x1fff2f1: mov    eax,eax
    0x1fff2f3: cmp    r15,rax
    0x1fff2f6: jae    1fff3ec
    0x1fff2fc: mov    rdi,r13
    0x1fff2ff: mov    rsi,r15
    0x1fff302: call   1f01720 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x1fff307: mov    r14,rax
    0x1fff30a: mov    rdi,r14
    0x1fff30d: call   1f6db70 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fff312: test   eax,eax
    0x1fff314: je     1fff2e0
    0x1fff316: mov    rdi,r14
    0x1fff319: call   1e55300 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fff31e: mov    rbx,rax
    0x1fff321: mov    rdi,r14
    0x1fff324: call   1e047d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fff329: mov    r12,rax
    0x1fff32c: cmp    rbx,r12
    0x1fff32f: je     1fff370
    0x1fff331: mov    rbp,rbx
    0x1fff334: add    rbp,0x20
    0x1fff338: cmp    rbp,r12
    0x1fff33b: je     1fff370
    0x1fff33d: nop    DWORD PTR [rax]
    0x1fff340: mov    rdi,rbx
    0x1fff343: mov    rsi,rbp
    0x1fff346: call   2002370 <GameCore::AI::ArmyKnowledge::LogArmyKnowledge(int, GameCore::PlayerTypes, GameCore::Interfaces::ILogFile1*) const::$_0::operator()(GameCore::AI::UnitInfo const&, GameCore::AI::UnitInfo const&) const>
    0x1fff34b: mov    r13,rbp
    0x1fff34e: test   al,al
    0x1fff350: jne    1fff355
    0x1fff352: mov    r13,rbx
    0x1fff355: add    rbp,0x20
    0x1fff359: mov    rbx,r13
    0x1fff35c: cmp    r12,rbp
    0x1fff35f: jne    1fff340
    0x1fff361: jmp    1fff373
    0x1fff363: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fff370: mov    r13,rbx
    0x1fff373: mov    rdi,r14
    0x1fff376: call   1e047d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fff37b: cmp    r13,rax
    0x1fff37e: je     1fff390
    0x1fff380: mov    r12d,DWORD PTR [r13+0xc]
    0x1fff384: jmp    1fff396
    0x1fff386: cs nop WORD PTR [rax+rax*1+0x0]
    0x1fff390: mov    r12d,0xffffffff
    0x1fff396: mov    r13,QWORD PTR [rsp+0x18]
    0x1fff39b: mov    rbp,rsp
    0x1fff39e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fff3a3: mov    rdi,rax
    0x1fff3a6: mov    esi,r15d
    0x1fff3a9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x1fff3ae: mov    rdi,rax
    0x1fff3b1: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x1fff3b6: mov    rbx,rax
    0x1fff3b9: mov    rdi,r14
    0x1fff3bc: call   1f6db70 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fff3c1: mov    ecx,eax
    0x1fff3c3: xor    eax,eax
    0x1fff3c5: mov    rdi,rbp
    0x1fff3c8: lea    rsi,[rip+0xdfe94d]        # 2dfdd1c <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x1ec>
    0x1fff3cf: mov    rdx,rbx
    0x1fff3d2: mov    r8d,r12d
    0x1fff3d5: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x1fff3da: lea    rdi,[rsp+0x8]
    0x1fff3df: mov    rsi,rbp
    0x1fff3e2: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fff3e7: jmp    1fff2e0
    0x1fff3ec: mov    rbx,QWORD PTR [rsp+0x20]
    0x1fff3f1: mov    rax,QWORD PTR [rbx]
    0x1fff3f4: mov    r14,QWORD PTR [rax+0x10]
    0x1fff3f8: lea    rdi,[rsp+0x8]
    0x1fff3fd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fff402: mov    rbp,rax
    0x1fff405: lea    rsi,[rip+0xdfe91a]        # 2dfdd26 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x1f6>
    0x1fff40c: xor    eax,eax
    0x1fff40e: mov    rdi,rbx
    0x1fff411: mov    edx,DWORD PTR [rsp+0x10]
    0x1fff415: mov    ecx,DWORD PTR [rsp+0x14]
    0x1fff419: mov    r8,rbp
    0x1fff41c: call   r14
    0x1fff41f: mov    rdi,rsp
    0x1fff422: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fff427: lea    rdi,[rsp+0x8]
    0x1fff42c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fff431: add    rsp,0x28
    0x1fff435: pop    rbx
    0x1fff436: pop    r12
    0x1fff438: pop    r13
    0x1fff43a: pop    r14
    0x1fff43c: pop    r15
    0x1fff43e: pop    rbp
    0x1fff43f: ret
    0x1fff440: jmp    1fff449
    0x1fff442: mov    rbx,rax
    0x1fff445: jmp    1fff454
    0x1fff447: jmp    1fff449
    0x1fff449: mov    rbx,rax
    0x1fff44c: mov    rdi,rsp
    0x1fff44f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fff454: lea    rdi,[rsp+0x8]
    0x1fff459: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fff45e: mov    rdi,rbx
    0x1fff461: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fff270);
}

// XP2 pending 0x20bcfb0
unsigned int ArmyKnowledge::size() const {
    /* XP2 assembly
    0x20bcfb0: jmp    1f8aaa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x20bcfb0);
}

// XP2 pending 0x20f3390
xp2::Type<"GameCore::AI::ArmyKnowledge::const_iterator"> ArmyKnowledge::begin() const {
    /* XP2 assembly
    0x20f3390: jmp    1e85270 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x20f3390);
}

// XP2 pending 0x20f33a0
xp2::Type<"GameCore::AI::ArmyKnowledge::const_iterator"> ArmyKnowledge::end() const {
    /* XP2 assembly
    0x20f33a0: jmp    1e2cf50 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x20f33a0);
}

// XP2 pending 0x21b1010
GameCore::AI::ArmyKnowledge & ArmyKnowledge::operator=(const GameCore::AI::ArmyKnowledge &) {
    /* XP2 assembly
    0x21b1010: push   rbx
    0x21b1011: mov    rbx,rdi
    0x21b1014: call   1fa06a0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b1019: mov    rax,rbx
    0x21b101c: pop    rbx
    0x21b101d: ret
    */
    xp2::unimplemented(0x21b1010);
}

} // namespace xp2::GameCore::AI
