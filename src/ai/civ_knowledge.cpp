
#if 0 // XP2 scaffold
// GameCore::AI::ArmyKnowledge
// XP2 pending 0x21b1010
GameCore::AI::ArmyKnowledge & GameCore::AI::ArmyKnowledge::operator=(const GameCore::AI::ArmyKnowledge &) {
    /* XP2 assembly
    0x21b1010: push   rbx
    0x21b1011: mov    rbx,rdi
    0x21b1014: call   1fa06a0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b1019: mov    rax,rbx
    0x21b101c: pop    rbx
    0x21b101d: ret
    */
    throw "TODO: reconstruct 0x21b1010";
}
// XP2 pending 0x1ffec30
GameCore::AI::ArmyKnowledge::ArmyKnowledge() {
    /* XP2 assembly
    0x1ffec30: jmp    1fadb20 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x1ffec30";
}
// XP2 pending 0x1ffec40
GameCore::AI::ArmyKnowledge::~ArmyKnowledge() {
    /* XP2 assembly
    0x1ffec40: jmp    1ebade0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x1ffec40";
}
// XP2 pending 0x1ffec50
void GameCore::AI::ArmyKnowledge::Initialize() {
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
    throw "TODO: reconstruct 0x1ffec50";
}
// XP2 pending 0x1ffec70
void GameCore::AI::ArmyKnowledge::Uninitialize() {
    /* XP2 assembly
    0x1ffec70: jmp    1f01a30 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::deallocate()@plt>
    */
    throw "TODO: reconstruct 0x1ffec70";
}
// XP2 pending 0x1ffec80
void GameCore::AI::ArmyKnowledge::IncrementTurn() {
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
    throw "TODO: reconstruct 0x1ffec80";
}
// XP2 pending 0x1ffed10
void GameCore::AI::ArmyKnowledge::AddUnit(GameCore::UnitTypes unit, const GameCore::PlotCoord & location, uint damage, GameCore::MilitaryFormationTypes formation, GameCore::IDType unitId) {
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
    throw "TODO: reconstruct 0x1ffed10";
}
// XP2 pending 0x1ffeee0
int GameCore::AI::ArmyKnowledge::operator[](uint index) const {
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
    throw "TODO: reconstruct 0x1ffeee0";
}
// XP2 pending 0x1ffef20
GameCore::IDType GameCore::AI::ArmyKnowledge::GetUnit(uint unitType, uint index) const {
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
    throw "TODO: reconstruct 0x1ffef20";
}
// XP2 pending 0x1ffef80
int GameCore::AI::ArmyKnowledge::At(uint index, const GameCore::PlotCoord & loc, uint range, uint numTurns) const {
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
    throw "TODO: reconstruct 0x1ffef80";
}
// XP2 pending 0x1fff030
int GameCore::AI::ArmyKnowledge::UnitsAt(uint index, const GameCore::PlotCoord & loc, uint range, GameCore::AI::ArmyKnowledge::UnitInfoList & info, uint numTurns) const {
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
    throw "TODO: reconstruct 0x1fff030";
}
// XP2 pending 0x1fff100
int GameCore::AI::ArmyKnowledge::UnitsIn(uint index, GameCore::IDType area, GameCore::IDType region, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const {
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
    throw "TODO: reconstruct 0x1fff100";
}
// XP2 pending 0x1fff1a0
int GameCore::AI::ArmyKnowledge::Units(uint index, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const {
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
    throw "TODO: reconstruct 0x1fff1a0";
}
// XP2 pending 0x1fff230
void GameCore::AI::ArmyKnowledge::Reset() {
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
    throw "TODO: reconstruct 0x1fff230";
}
// XP2 pending 0x20f3390
GameCore::AI::ArmyKnowledge::const_iterator GameCore::AI::ArmyKnowledge::begin() const {
    /* XP2 assembly
    0x20f3390: jmp    1e85270 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    throw "TODO: reconstruct 0x20f3390";
}
// XP2 pending 0x20f33a0
GameCore::AI::ArmyKnowledge::const_iterator GameCore::AI::ArmyKnowledge::end() const {
    /* XP2 assembly
    0x20f33a0: jmp    1e2cf50 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    throw "TODO: reconstruct 0x20f33a0";
}
// XP2 pending 0x20bcfb0
uint GameCore::AI::ArmyKnowledge::size() const {
    /* XP2 assembly
    0x20bcfb0: jmp    1f8aaa0 <Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x20bcfb0";
}
// XP2 pending 0x1ffd7c0
AutoVariableString GameCore::AI::ArmyKnowledge::toString() const {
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
    throw "TODO: reconstruct 0x1ffd7c0";
}
// XP2 pending 0x1fff270
void GameCore::AI::ArmyKnowledge::LogArmyKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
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
    throw "TODO: reconstruct 0x1fff270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BarbarianKnowledge
// XP2 pending 0x2008550
GameCore::AI::BarbarianKnowledge::BarbarianKnowledge(const GameCore::AI::BarbarianKnowledge &) {
    /* XP2 assembly
    0x2008550: push   r14
    0x2008552: push   rbx
    0x2008553: push   rax
    0x2008554: mov    rbx,rsi
    0x2008557: mov    r14,rdi
    0x200855a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x200855f: mov    rax,QWORD PTR [rbx+0x8]
    0x2008563: mov    QWORD PTR [r14+0x8],rax
    0x2008567: add    rsp,0x8
    0x200856b: pop    rbx
    0x200856c: pop    r14
    0x200856e: ret
    */
    throw "TODO: reconstruct 0x2008550";
}
// XP2 pending 0x1fff470
GameCore::AI::BarbarianKnowledge::BarbarianKnowledge() {
    /* XP2 assembly
    0x1fff470: push   rbx
    0x1fff471: mov    rbx,rdi
    0x1fff474: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fff479: movabs rax,0xffffffff00000000
    0x1fff483: mov    QWORD PTR [rbx+0x8],rax
    0x1fff487: pop    rbx
    0x1fff488: ret
    */
    throw "TODO: reconstruct 0x1fff470";
}
// XP2 pending 0x1fff490
GameCore::AI::BarbarianKnowledge::BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot) {
    /* XP2 assembly
    0x1fff490: push   rbx
    0x1fff491: mov    rbx,rdi
    0x1fff494: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x1fff499: movabs rax,0xffffffff00000000
    0x1fff4a3: mov    QWORD PTR [rbx+0x8],rax
    0x1fff4a7: pop    rbx
    0x1fff4a8: ret
    */
    throw "TODO: reconstruct 0x1fff490";
}
// XP2 pending 0x20043a0
GameCore::AI::BarbarianKnowledge::~BarbarianKnowledge() {
    /* XP2 assembly
    0x20043a0: ret
    */
    throw "TODO: reconstruct 0x20043a0";
}
// XP2 pending 0x1fff4b0
void GameCore::AI::BarbarianKnowledge::IncrementTurn() {
    /* XP2 assembly
    0x1fff4b0: add    DWORD PTR [rdi+0x8],0x1
    0x1fff4b4: ret
    */
    throw "TODO: reconstruct 0x1fff4b0";
}
// XP2 pending 0x1fff4c0
void GameCore::AI::BarbarianKnowledge::UpdateCamp(const GameCore::Map::Plot::Instance & plot) {
    /* XP2 assembly
    0x1fff4c0: push   rbp
    0x1fff4c1: push   r14
    0x1fff4c3: push   rbx
    0x1fff4c4: sub    rsp,0x10
    0x1fff4c8: mov    rbx,rdi
    0x1fff4cb: mov    DWORD PTR [rbx+0x8],0x0
    0x1fff4d2: lea    r14,[rsp+0x8]
    0x1fff4d7: mov    rdi,r14
    0x1fff4da: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x1fff4df: mov    ebp,0xffffffff
    0x1fff4e4: mov    esi,0xffffffff
    0x1fff4e9: mov    edx,0xffffffff
    0x1fff4ee: xor    ecx,ecx
    0x1fff4f0: mov    r8d,0x1
    0x1fff4f6: mov    rdi,r14
    0x1fff4f9: call   1ee2ad0 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x1fff4fe: test   rax,rax
    0x1fff501: je     1fff50d
    0x1fff503: mov    rdi,rax
    0x1fff506: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x1fff50b: mov    ebp,eax
    0x1fff50d: mov    DWORD PTR [rbx+0xc],ebp
    0x1fff510: add    rsp,0x10
    0x1fff514: pop    rbx
    0x1fff515: pop    r14
    0x1fff517: pop    rbp
    0x1fff518: ret
    */
    throw "TODO: reconstruct 0x1fff4c0";
}
// XP2 pending 0x2167540
const GameCore::PlotCoord & GameCore::AI::BarbarianKnowledge::GetLocation() const {
    /* XP2 assembly
    0x2167540: mov    rax,rdi
    0x2167543: ret
    */
    throw "TODO: reconstruct 0x2167540";
}
// XP2 pending 0x1ffd930
AutoVariableString GameCore::AI::BarbarianKnowledge::toString() const {
    /* XP2 assembly
    0x1ffd930: push   r14
    0x1ffd932: push   rbx
    0x1ffd933: push   rax
    0x1ffd934: mov    rbx,rsi
    0x1ffd937: mov    r14,rdi
    0x1ffd93a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1ffd93f: mov    edx,DWORD PTR [rbx]
    0x1ffd941: mov    ecx,DWORD PTR [rbx+0x4]
    0x1ffd944: mov    r8d,DWORD PTR [rbx+0x8]
    0x1ffd948: mov    r9d,DWORD PTR [rbx+0xc]
    0x1ffd94c: lea    rsi,[rip+0xe003e5]        # 2dfdd38 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x208>
    0x1ffd953: xor    eax,eax
    0x1ffd955: mov    rdi,r14
    0x1ffd958: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x1ffd95d: mov    rax,r14
    0x1ffd960: add    rsp,0x8
    0x1ffd964: pop    rbx
    0x1ffd965: pop    r14
    0x1ffd967: ret
    0x1ffd968: mov    rbx,rax
    0x1ffd96b: mov    rdi,r14
    0x1ffd96e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1ffd973: mov    rdi,rbx
    0x1ffd976: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1ffd930";
}
// XP2 pending 0x1fff520
void GameCore::AI::BarbarianKnowledge::LogBarbarianKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    /* XP2 assembly
    0x1fff520: push   rax
    0x1fff521: mov    r10d,edx
    0x1fff524: mov    edx,esi
    0x1fff526: test   rcx,rcx
    0x1fff529: je     1fff54e
    0x1fff52b: mov    r11,QWORD PTR [rcx]
    0x1fff52e: mov    r8d,DWORD PTR [rdi]
    0x1fff531: mov    r9d,DWORD PTR [rdi+0x4]
    0x1fff535: mov    eax,DWORD PTR [rdi+0xc]
    0x1fff538: mov    DWORD PTR [rsp],eax
    0x1fff53b: lea    rsi,[rip+0xdfe818]        # 2dfdd5a <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x22a>
    0x1fff542: xor    eax,eax
    0x1fff544: mov    rdi,rcx
    0x1fff547: mov    ecx,r10d
    0x1fff54a: call   QWORD PTR [r11+0x10]
    0x1fff54e: pop    rax
    0x1fff54f: ret
    */
    throw "TODO: reconstruct 0x1fff520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityKnowledge
// XP2 pending 0x20042e0
GameCore::AI::CityKnowledge::~CityKnowledge() {
    /* XP2 assembly
    0x20042e0: push   rbx
    0x20042e1: mov    rbx,rdi
    0x20042e4: lea    rdi,[rbx+0xc0]
    0x20042eb: call   1e350e0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::~IndexList()@plt>
    0x20042f0: lea    rdi,[rbx+0xa8]
    0x20042f7: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20042fc: lea    rdi,[rbx+0x90]
    0x2004303: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2004308: lea    rdi,[rbx+0x78]
    0x200430c: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2004311: lea    rdi,[rbx+0x60]
    0x2004315: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200431a: lea    rdi,[rbx+0x48]
    0x200431e: call   1ec6a40 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2004323: add    rbx,0x30
    0x2004327: mov    rdi,rbx
    0x200432a: pop    rbx
    0x200432b: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x20042e0";
}
// XP2 pending 0x20079d0
GameCore::AI::CityKnowledge::CityKnowledge(GameCore::AI::CityKnowledge &&) {
    /* XP2 assembly
    0x20079d0: push   rbp
    0x20079d1: push   r15
    0x20079d3: push   r14
    0x20079d5: push   r13
    0x20079d7: push   r12
    0x20079d9: push   rbx
    0x20079da: sub    rsp,0x18
    0x20079de: mov    r13,rsi
    0x20079e1: mov    rbx,rdi
    0x20079e4: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x20079e9: lea    rdi,[rbx+0x8]
    0x20079ed: lea    rsi,[r13+0x8]
    0x20079f1: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20079f6: movups xmm0,XMMWORD PTR [r13+0x10]
    0x20079fb: movups XMMWORD PTR [rbx+0x10],xmm0
    0x20079ff: lea    rdi,[rbx+0x20]
    0x2007a03: lea    rsi,[r13+0x20]
    0x2007a07: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2007a0c: lea    rdi,[rbx+0x24]
    0x2007a10: lea    rsi,[r13+0x24]
    0x2007a14: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2007a19: mov    rax,QWORD PTR [r13+0x28]
    0x2007a1d: mov    QWORD PTR [rbx+0x28],rax
    0x2007a21: lea    rdi,[rbx+0x30]
    0x2007a25: lea    rsi,[r13+0x30]
    0x2007a29: mov    QWORD PTR [rsp+0x10],rdi
    0x2007a2e: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007a33: lea    rbp,[rbx+0x48]
    0x2007a37: lea    rsi,[r13+0x48]
    0x2007a3b: mov    rdi,rbp
    0x2007a3e: call   1e9a6d0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007a43: lea    r12,[rbx+0x60]
    0x2007a47: lea    rsi,[r13+0x60]
    0x2007a4b: mov    rdi,r12
    0x2007a4e: mov    QWORD PTR [rsp+0x8],rbp
    0x2007a53: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007a58: lea    rbp,[rbx+0x78]
    0x2007a5c: lea    rsi,[r13+0x78]
    0x2007a60: mov    rdi,rbp
    0x2007a63: call   1fb1700 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007a68: lea    r14,[rbx+0x90]
    0x2007a6f: lea    rsi,[r13+0x90]
    0x2007a76: mov    rdi,r14
    0x2007a79: call   1fb1700 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007a7e: lea    r15,[rbx+0xa8]
    0x2007a85: lea    rsi,[r13+0xa8]
    0x2007a8c: mov    rdi,r15
    0x2007a8f: call   1f8b2d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007a94: add    rbx,0xc0
    0x2007a9b: add    r13,0xc0
    0x2007aa2: mov    rdi,rbx
    0x2007aa5: mov    rsi,r13
    0x2007aa8: call   1e76300 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>&&)@plt>
    0x2007aad: add    rsp,0x18
    0x2007ab1: pop    rbx
    0x2007ab2: pop    r12
    0x2007ab4: pop    r13
    0x2007ab6: pop    r14
    0x2007ab8: pop    r15
    0x2007aba: pop    rbp
    0x2007abb: ret
    0x2007abc: mov    rbx,rax
    0x2007abf: mov    rdi,r15
    0x2007ac2: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2007ac7: jmp    2007acc
    0x2007ac9: mov    rbx,rax
    0x2007acc: mov    rdi,r14
    0x2007acf: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2007ad4: jmp    2007ad9
    0x2007ad6: mov    rbx,rax
    0x2007ad9: mov    rdi,rbp
    0x2007adc: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2007ae1: jmp    2007ae6
    0x2007ae3: mov    rbx,rax
    0x2007ae6: mov    rdi,r12
    0x2007ae9: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2007aee: jmp    2007af3
    0x2007af0: mov    rbx,rax
    0x2007af3: mov    rdi,QWORD PTR [rsp+0x8]
    0x2007af8: call   1ec6a40 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2007afd: mov    rdi,QWORD PTR [rsp+0x10]
    0x2007b02: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2007b07: mov    rdi,rbx
    0x2007b0a: call   1f76d40 <_Unwind_Resume@plt>
    0x2007b0f: mov    rbx,rax
    0x2007b12: jmp    2007afd
    */
    throw "TODO: reconstruct 0x20079d0";
}
// XP2 pending 0x2008390
GameCore::AI::CityKnowledge & GameCore::AI::CityKnowledge::operator=(GameCore::AI::CityKnowledge &&) {
    /* XP2 assembly
    0x2008390: push   r14
    0x2008392: push   rbx
    0x2008393: push   rax
    0x2008394: mov    rbx,rsi
    0x2008397: mov    r14,rdi
    0x200839a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x200839f: mov    rax,QWORD PTR [rbx+0x8]
    0x20083a3: mov    QWORD PTR [r14+0x8],rax
    0x20083a7: movups xmm0,XMMWORD PTR [rbx+0x10]
    0x20083ab: movups XMMWORD PTR [r14+0x10],xmm0
    0x20083b0: lea    rdi,[r14+0x20]
    0x20083b4: lea    rsi,[rbx+0x20]
    0x20083b8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20083bd: lea    rdi,[r14+0x24]
    0x20083c1: lea    rsi,[rbx+0x24]
    0x20083c5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20083ca: mov    rax,QWORD PTR [rbx+0x28]
    0x20083ce: mov    QWORD PTR [r14+0x28],rax
    0x20083d2: lea    rdi,[r14+0x30]
    0x20083d6: lea    rsi,[rbx+0x30]
    0x20083da: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x20083df: lea    rdi,[r14+0x48]
    0x20083e3: lea    rsi,[rbx+0x48]
    0x20083e7: call   1fb1820 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x20083ec: lea    rdi,[r14+0x60]
    0x20083f0: lea    rsi,[rbx+0x60]
    0x20083f4: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x20083f9: lea    rdi,[r14+0x78]
    0x20083fd: lea    rsi,[rbx+0x78]
    0x2008401: call   1e14480 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2008406: lea    rdi,[r14+0x90]
    0x200840d: lea    rsi,[rbx+0x90]
    0x2008414: call   1e14480 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2008419: lea    rdi,[r14+0xa8]
    0x2008420: lea    rsi,[rbx+0xa8]
    0x2008427: call   1eae720 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x200842c: lea    rdi,[r14+0xc0]
    0x2008433: add    rbx,0xc0
    0x200843a: mov    rsi,rbx
    0x200843d: call   1f5d580 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>&&)@plt>
    0x2008442: mov    rax,r14
    0x2008445: add    rsp,0x8
    0x2008449: pop    rbx
    0x200844a: pop    r14
    0x200844c: ret
    */
    throw "TODO: reconstruct 0x2008390";
}
// XP2 pending 0x216f8e0
GameCore::AI::CityKnowledge::CityKnowledge(const GameCore::AI::CityKnowledge &) {
    /* XP2 assembly
    0x216f8e0: push   rbp
    0x216f8e1: push   r15
    0x216f8e3: push   r14
    0x216f8e5: push   r13
    0x216f8e7: push   r12
    0x216f8e9: push   rbx
    0x216f8ea: sub    rsp,0x18
    0x216f8ee: mov    r13,rsi
    0x216f8f1: mov    rbx,rdi
    0x216f8f4: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x216f8f9: lea    rdi,[rbx+0x8]
    0x216f8fd: lea    rsi,[r13+0x8]
    0x216f901: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x216f906: movups xmm0,XMMWORD PTR [r13+0x10]
    0x216f90b: movups XMMWORD PTR [rbx+0x10],xmm0
    0x216f90f: lea    rdi,[rbx+0x20]
    0x216f913: lea    rsi,[r13+0x20]
    0x216f917: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x216f91c: lea    rdi,[rbx+0x24]
    0x216f920: lea    rsi,[r13+0x24]
    0x216f924: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x216f929: mov    rax,QWORD PTR [r13+0x28]
    0x216f92d: mov    QWORD PTR [rbx+0x28],rax
    0x216f931: lea    rdi,[rbx+0x30]
    0x216f935: lea    rsi,[r13+0x30]
    0x216f939: mov    QWORD PTR [rsp+0x10],rdi
    0x216f93e: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216f943: lea    rbp,[rbx+0x48]
    0x216f947: lea    rsi,[r13+0x48]
    0x216f94b: mov    rdi,rbp
    0x216f94e: call   1f6c1f0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216f953: lea    r12,[rbx+0x60]
    0x216f957: lea    rsi,[r13+0x60]
    0x216f95b: mov    rdi,r12
    0x216f95e: mov    QWORD PTR [rsp+0x8],rbp
    0x216f963: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216f968: lea    rbp,[rbx+0x78]
    0x216f96c: lea    rsi,[r13+0x78]
    0x216f970: mov    rdi,rbp
    0x216f973: call   1f1a6b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216f978: lea    r14,[rbx+0x90]
    0x216f97f: lea    rsi,[r13+0x90]
    0x216f986: mov    rdi,r14
    0x216f989: call   1f1a6b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216f98e: lea    r15,[rbx+0xa8]
    0x216f995: lea    rsi,[r13+0xa8]
    0x216f99c: mov    rdi,r15
    0x216f99f: call   1f6e9d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216f9a4: add    rbx,0xc0
    0x216f9ab: add    r13,0xc0
    0x216f9b2: mov    rdi,rbx
    0x216f9b5: mov    rsi,r13
    0x216f9b8: call   1f90ca0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> const&)@plt>
    0x216f9bd: add    rsp,0x18
    0x216f9c1: pop    rbx
    0x216f9c2: pop    r12
    0x216f9c4: pop    r13
    0x216f9c6: pop    r14
    0x216f9c8: pop    r15
    0x216f9ca: pop    rbp
    0x216f9cb: ret
    0x216f9cc: mov    rbx,rax
    0x216f9cf: mov    rdi,r15
    0x216f9d2: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216f9d7: jmp    216f9dc
    0x216f9d9: mov    rbx,rax
    0x216f9dc: mov    rdi,r14
    0x216f9df: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216f9e4: jmp    216f9e9
    0x216f9e6: mov    rbx,rax
    0x216f9e9: mov    rdi,rbp
    0x216f9ec: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216f9f1: jmp    216f9f6
    0x216f9f3: mov    rbx,rax
    0x216f9f6: mov    rdi,r12
    0x216f9f9: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216f9fe: jmp    216fa03
    0x216fa00: mov    rbx,rax
    0x216fa03: mov    rdi,QWORD PTR [rsp+0x8]
    0x216fa08: call   1ec6a40 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216fa0d: mov    rdi,QWORD PTR [rsp+0x10]
    0x216fa12: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216fa17: mov    rdi,rbx
    0x216fa1a: call   1f76d40 <_Unwind_Resume@plt>
    0x216fa1f: mov    rbx,rax
    0x216fa22: jmp    216fa0d
    */
    throw "TODO: reconstruct 0x216f8e0";
}
// XP2 pending 0x1ffdeb0
GameCore::AI::CityKnowledge::CityKnowledge() {
    /* XP2 assembly
    0x1ffdeb0: push   rbp
    0x1ffdeb1: push   r15
    0x1ffdeb3: push   r14
    0x1ffdeb5: push   r13
    0x1ffdeb7: push   r12
    0x1ffdeb9: push   rbx
    0x1ffdeba: sub    rsp,0x38
    0x1ffdebe: mov    rbx,rdi
    0x1ffdec1: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x1ffdec6: lea    rdi,[rbx+0x8]
    0x1ffdeca: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1ffdecf: mov    QWORD PTR [rbx+0x18],0x0
    0x1ffded7: lea    rdi,[rbx+0x20]
    0x1ffdedb: xor    esi,esi
    0x1ffdedd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffdee2: lea    rdi,[rbx+0x24]
    0x1ffdee6: xor    esi,esi
    0x1ffdee8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffdeed: mov    DWORD PTR [rbx+0x28],0xffffffff
    0x1ffdef4: lea    rdi,[rbx+0x30]
    0x1ffdef8: mov    QWORD PTR [rsp+0x28],rdi
    0x1ffdefd: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffdf02: lea    rbp,[rbx+0x48]
    0x1ffdf06: mov    rdi,rbp
    0x1ffdf09: call   1f38cb0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffdf0e: lea    rdi,[rbx+0x60]
    0x1ffdf12: mov    QWORD PTR [rsp+0x20],rdi
    0x1ffdf17: mov    QWORD PTR [rsp+0x30],rbp
    0x1ffdf1c: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffdf21: lea    rdi,[rbx+0x78]
    0x1ffdf25: mov    QWORD PTR [rsp+0x18],rdi
    0x1ffdf2a: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffdf2f: lea    rbp,[rbx+0x90]
    0x1ffdf36: mov    rdi,rbp
    0x1ffdf39: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffdf3e: lea    r14,[rbx+0xa8]
    0x1ffdf45: mov    rdi,r14
    0x1ffdf48: call   1e92f20 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffdf4d: add    rbx,0xc0
    0x1ffdf54: mov    rdi,rbx
    0x1ffdf57: call   1efc2c0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::IndexList()@plt>
    0x1ffdf5c: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffdf61: mov    rdi,rax
    0x1ffdf64: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1ffdf69: mov    r15d,eax
    0x1ffdf6c: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1ffdf71: mov    rdi,rax
    0x1ffdf74: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x1ffdf79: mov    r12d,eax
    0x1ffdf7c: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffdf81: mov    rdi,rax
    0x1ffdf84: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ffdf89: mov    r13d,eax
    0x1ffdf8c: mov    BYTE PTR [rsp+0xb],0x0
    0x1ffdf91: lea    rdx,[rsp+0xb]
    0x1ffdf96: mov    rdi,QWORD PTR [rsp+0x18]
    0x1ffdf9b: mov    esi,r15d
    0x1ffdf9e: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x1ffdfa3: mov    BYTE PTR [rsp+0xa],0x0
    0x1ffdfa8: lea    rdx,[rsp+0xa]
    0x1ffdfad: mov    rdi,rbp
    0x1ffdfb0: mov    esi,r15d
    0x1ffdfb3: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x1ffdfb8: mov    DWORD PTR [rsp+0x14],0x0
    0x1ffdfc0: lea    rdx,[rsp+0x14]
    0x1ffdfc5: mov    rdi,QWORD PTR [rsp+0x20]
    0x1ffdfca: mov    esi,r12d
    0x1ffdfcd: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x1ffdfd2: mov    DWORD PTR [rsp+0x10],0x0
    0x1ffdfda: lea    rdx,[rsp+0x10]
    0x1ffdfdf: mov    rdi,QWORD PTR [rsp+0x28]
    0x1ffdfe4: mov    esi,r13d
    0x1ffdfe7: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x1ffdfec: mov    rdi,r14
    0x1ffdfef: call   1ea47d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1ffdff4: mov    DWORD PTR [rsp+0xc],0x0
    0x1ffdffc: lea    rsi,[rsp+0xc]
    0x1ffe001: mov    rdi,rbx
    0x1ffe004: call   1f39eb0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::Reset(int const&)@plt>
    0x1ffe009: add    rsp,0x38
    0x1ffe00d: pop    rbx
    0x1ffe00e: pop    r12
    0x1ffe010: pop    r13
    0x1ffe012: pop    r14
    0x1ffe014: pop    r15
    0x1ffe016: pop    rbp
    0x1ffe017: ret
    0x1ffe018: jmp    1ffe044
    0x1ffe01a: jmp    1ffe044
    0x1ffe01c: jmp    1ffe044
    0x1ffe01e: jmp    1ffe044
    0x1ffe020: jmp    1ffe044
    0x1ffe022: mov    r15,rax
    0x1ffe025: jmp    1ffe04f
    0x1ffe027: mov    r15,rax
    0x1ffe02a: jmp    1ffe057
    0x1ffe02c: mov    r15,rax
    0x1ffe02f: jmp    1ffe05f
    0x1ffe031: mov    r15,rax
    0x1ffe034: jmp    1ffe069
    0x1ffe036: mov    r15,rax
    0x1ffe039: jmp    1ffe073
    0x1ffe03b: mov    r15,rax
    0x1ffe03e: jmp    1ffe07d
    0x1ffe040: jmp    1ffe044
    0x1ffe042: jmp    1ffe044
    0x1ffe044: mov    r15,rax
    0x1ffe047: mov    rdi,rbx
    0x1ffe04a: call   1e350e0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::~IndexList()@plt>
    0x1ffe04f: mov    rdi,r14
    0x1ffe052: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe057: mov    rdi,rbp
    0x1ffe05a: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe05f: mov    rdi,QWORD PTR [rsp+0x18]
    0x1ffe064: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe069: mov    rdi,QWORD PTR [rsp+0x20]
    0x1ffe06e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe073: mov    rdi,QWORD PTR [rsp+0x30]
    0x1ffe078: call   1ec6a40 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe07d: mov    rdi,QWORD PTR [rsp+0x28]
    0x1ffe082: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe087: mov    rdi,r15
    0x1ffe08a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1ffdeb0";
}
// XP2 pending 0x1ffe090
GameCore::AI::CityKnowledge::CityKnowledge(const GameCore::Player::CityID & id) {
    /* XP2 assembly
    0x1ffe090: push   rbp
    0x1ffe091: push   r15
    0x1ffe093: push   r14
    0x1ffe095: push   r13
    0x1ffe097: push   r12
    0x1ffe099: push   rbx
    0x1ffe09a: sub    rsp,0x38
    0x1ffe09e: mov    rbx,rdi
    0x1ffe0a1: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x1ffe0a6: lea    rdi,[rbx+0x8]
    0x1ffe0aa: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1ffe0af: mov    eax,0xffffffff
    0x1ffe0b4: mov    QWORD PTR [rbx+0x18],rax
    0x1ffe0b8: lea    rdi,[rbx+0x20]
    0x1ffe0bc: xor    esi,esi
    0x1ffe0be: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffe0c3: lea    rdi,[rbx+0x24]
    0x1ffe0c7: xor    esi,esi
    0x1ffe0c9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffe0ce: mov    DWORD PTR [rbx+0x28],0xffffffff
    0x1ffe0d5: lea    rdi,[rbx+0x30]
    0x1ffe0d9: mov    QWORD PTR [rsp+0x28],rdi
    0x1ffe0de: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe0e3: lea    rbp,[rbx+0x48]
    0x1ffe0e7: mov    rdi,rbp
    0x1ffe0ea: call   1f38cb0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe0ef: lea    rdi,[rbx+0x60]
    0x1ffe0f3: mov    QWORD PTR [rsp+0x20],rdi
    0x1ffe0f8: mov    QWORD PTR [rsp+0x30],rbp
    0x1ffe0fd: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe102: lea    rdi,[rbx+0x78]
    0x1ffe106: mov    QWORD PTR [rsp+0x18],rdi
    0x1ffe10b: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe110: lea    rbp,[rbx+0x90]
    0x1ffe117: mov    rdi,rbp
    0x1ffe11a: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe11f: lea    r14,[rbx+0xa8]
    0x1ffe126: mov    rdi,r14
    0x1ffe129: call   1e92f20 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe12e: add    rbx,0xc0
    0x1ffe135: mov    rdi,rbx
    0x1ffe138: call   1efc2c0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::IndexList()@plt>
    0x1ffe13d: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffe142: mov    rdi,rax
    0x1ffe145: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1ffe14a: mov    r15d,eax
    0x1ffe14d: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1ffe152: mov    rdi,rax
    0x1ffe155: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x1ffe15a: mov    r12d,eax
    0x1ffe15d: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffe162: mov    rdi,rax
    0x1ffe165: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ffe16a: mov    r13d,eax
    0x1ffe16d: mov    BYTE PTR [rsp+0xb],0x0
    0x1ffe172: lea    rdx,[rsp+0xb]
    0x1ffe177: mov    rdi,QWORD PTR [rsp+0x18]
    0x1ffe17c: mov    esi,r15d
    0x1ffe17f: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x1ffe184: mov    BYTE PTR [rsp+0xa],0x0
    0x1ffe189: lea    rdx,[rsp+0xa]
    0x1ffe18e: mov    rdi,rbp
    0x1ffe191: mov    esi,r15d
    0x1ffe194: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x1ffe199: mov    DWORD PTR [rsp+0x14],0x0
    0x1ffe1a1: lea    rdx,[rsp+0x14]
    0x1ffe1a6: mov    rdi,QWORD PTR [rsp+0x20]
    0x1ffe1ab: mov    esi,r12d
    0x1ffe1ae: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x1ffe1b3: mov    DWORD PTR [rsp+0x10],0x0
    0x1ffe1bb: lea    rdx,[rsp+0x10]
    0x1ffe1c0: mov    rdi,QWORD PTR [rsp+0x28]
    0x1ffe1c5: mov    esi,r13d
    0x1ffe1c8: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x1ffe1cd: mov    rdi,r14
    0x1ffe1d0: call   1ea47d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1ffe1d5: mov    DWORD PTR [rsp+0xc],0x0
    0x1ffe1dd: lea    rsi,[rsp+0xc]
    0x1ffe1e2: mov    rdi,rbx
    0x1ffe1e5: call   1f39eb0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::Reset(int const&)@plt>
    0x1ffe1ea: add    rsp,0x38
    0x1ffe1ee: pop    rbx
    0x1ffe1ef: pop    r12
    0x1ffe1f1: pop    r13
    0x1ffe1f3: pop    r14
    0x1ffe1f5: pop    r15
    0x1ffe1f7: pop    rbp
    0x1ffe1f8: ret
    0x1ffe1f9: jmp    1ffe225
    0x1ffe1fb: jmp    1ffe225
    0x1ffe1fd: jmp    1ffe225
    0x1ffe1ff: jmp    1ffe225
    0x1ffe201: jmp    1ffe225
    0x1ffe203: mov    r15,rax
    0x1ffe206: jmp    1ffe230
    0x1ffe208: mov    r15,rax
    0x1ffe20b: jmp    1ffe238
    0x1ffe20d: mov    r15,rax
    0x1ffe210: jmp    1ffe240
    0x1ffe212: mov    r15,rax
    0x1ffe215: jmp    1ffe24a
    0x1ffe217: mov    r15,rax
    0x1ffe21a: jmp    1ffe254
    0x1ffe21c: mov    r15,rax
    0x1ffe21f: jmp    1ffe25e
    0x1ffe221: jmp    1ffe225
    0x1ffe223: jmp    1ffe225
    0x1ffe225: mov    r15,rax
    0x1ffe228: mov    rdi,rbx
    0x1ffe22b: call   1e350e0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::~IndexList()@plt>
    0x1ffe230: mov    rdi,r14
    0x1ffe233: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe238: mov    rdi,rbp
    0x1ffe23b: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe240: mov    rdi,QWORD PTR [rsp+0x18]
    0x1ffe245: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe24a: mov    rdi,QWORD PTR [rsp+0x20]
    0x1ffe24f: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe254: mov    rdi,QWORD PTR [rsp+0x30]
    0x1ffe259: call   1ec6a40 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe25e: mov    rdi,QWORD PTR [rsp+0x28]
    0x1ffe263: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe268: mov    rdi,r15
    0x1ffe26b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1ffe090";
}
// XP2 pending 0x1ffe270
void GameCore::AI::CityKnowledge::IncrementTurn() {
    /* XP2 assembly
    0x1ffe270: add    DWORD PTR [rdi+0x18],0x1
    0x1ffe274: ret
    */
    throw "TODO: reconstruct 0x1ffe270";
}
// XP2 pending 0x1ffe3f0
void GameCore::AI::CityKnowledge::Update(const GameCore::District::Instance & district) {
    /* XP2 assembly
    0x1ffe3f0: push   rbp
    0x1ffe3f1: push   r15
    0x1ffe3f3: push   r14
    0x1ffe3f5: push   r13
    0x1ffe3f7: push   r12
    0x1ffe3f9: push   rbx
    0x1ffe3fa: sub    rsp,0x38
    0x1ffe3fe: mov    r13,rsi
    0x1ffe401: mov    r15,rdi
    0x1ffe404: mov    rdi,r13
    0x1ffe407: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x1ffe40c: mov    r12,rax
    0x1ffe40f: test   r12,r12
    0x1ffe412: je     1ffe6cb
    0x1ffe418: cmp    DWORD PTR [r15+0x18],0x0
    0x1ffe41d: je     1ffe42a
    0x1ffe41f: mov    rdi,r15
    0x1ffe422: mov    rsi,r12
    0x1ffe425: call   1f5c2c0 <GameCore::AI::CityKnowledge::Update(GameCore::City::Instance const&)@plt>
    0x1ffe42a: lea    rbx,[r15+0x60]
    0x1ffe42e: mov    rdi,r13
    0x1ffe431: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x1ffe436: movsxd rsi,eax
    0x1ffe439: mov    rdi,rbx
    0x1ffe43c: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffe441: mov    DWORD PTR [rax],0x1
    0x1ffe447: lea    rdi,[rsp+0x20]
    0x1ffe44c: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffe451: mov    rdi,r12
    0x1ffe454: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x1ffe459: mov    rbx,rax
    0x1ffe45c: mov    rdi,r13
    0x1ffe45f: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x1ffe464: mov    rdi,rax
    0x1ffe467: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x1ffe46c: lea    rdx,[rsp+0x20]
    0x1ffe471: mov    rdi,rbx
    0x1ffe474: mov    esi,eax
    0x1ffe476: call   1ec94d0 <GameCore::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x1ffe47b: lea    rbp,[rsp+0x20]
    0x1ffe480: mov    rdi,rbp
    0x1ffe483: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1ffe488: mov    rbx,rax
    0x1ffe48b: mov    rdi,rbp
    0x1ffe48e: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1ffe493: mov    r14,rax
    0x1ffe496: cmp    rbx,r14
    0x1ffe499: je     1ffe4b7
    0x1ffe49b: lea    rbp,[r15+0x78]
    0x1ffe49f: nop
    0x1ffe4a0: movsxd rsi,DWORD PTR [rbx]
    0x1ffe4a3: mov    rdi,rbp
    0x1ffe4a6: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffe4ab: mov    BYTE PTR [rax],0x1
    0x1ffe4ae: add    rbx,0x4
    0x1ffe4b2: cmp    r14,rbx
    0x1ffe4b5: jne    1ffe4a0
    0x1ffe4b7: mov    QWORD PTR [rsp+0x10],r13
    0x1ffe4bc: lea    r13,[r15+0xa8]
    0x1ffe4c3: mov    rdi,r13
    0x1ffe4c6: call   1ea47d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1ffe4cb: mov    rdi,r12
    0x1ffe4ce: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x1ffe4d3: mov    rbx,rax
    0x1ffe4d6: mov    esi,0xffffffff
    0x1ffe4db: mov    rdi,rbx
    0x1ffe4de: call   1ea78c0 <GameCore::City::Buildings::GetNumGreatWorks(GameCore::GreatWorkObjectTypes) const@plt>
    0x1ffe4e3: test   eax,eax
    0x1ffe4e5: jle    1ffe566
    0x1ffe4e7: mov    rdi,rbx
    0x1ffe4ea: call   1f4b490 <GameCore::City::Buildings::GetGreatWorkBuildings() const@plt>
    0x1ffe4ef: mov    rbp,rax
    0x1ffe4f2: mov    rdi,rbp
    0x1ffe4f5: call   1f5e8f0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffe4fa: mov    rbx,rax
    0x1ffe4fd: mov    rdi,rbp
    0x1ffe500: call   1f81130 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffe505: mov    QWORD PTR [rsp+0x18],rax
    0x1ffe50a: cmp    rbx,rax
    0x1ffe50d: je     1ffe566
    0x1ffe50f: lea    rbp,[rbx+0x8]
    0x1ffe513: mov    rdi,rbp
    0x1ffe516: call   1e65700 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffe51b: mov    r14,rax
    0x1ffe51e: mov    rdi,rbp
    0x1ffe521: call   1e87de0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffe526: mov    rbp,rax
    0x1ffe529: cmp    r14,rbp
    0x1ffe52c: je     1ffe55b
    0x1ffe52e: sub    rbp,r14
    0x1ffe531: add    r14,0x4
    0x1ffe535: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1ffe540: cmp    DWORD PTR [r14],0xffffffff
    0x1ffe544: je     1ffe551
    0x1ffe546: mov    rdi,r13
    0x1ffe549: mov    rsi,r14
    0x1ffe54c: call   1f1b900 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatWorkListIndex const&)@plt>
    0x1ffe551: add    r14,0x8
    0x1ffe555: add    rbp,0xfffffffffffffff8
    0x1ffe559: jne    1ffe540
    0x1ffe55b: add    rbx,0x20
    0x1ffe55f: cmp    rbx,QWORD PTR [rsp+0x18]
    0x1ffe564: jne    1ffe50f
    0x1ffe566: mov    rdi,r12
    0x1ffe569: call   1f3fc80 <GameCore::City::Instance::GetResources() const@plt>
    0x1ffe56e: mov    rbx,rax
    0x1ffe571: lea    rdi,[r15+0xc0]
    0x1ffe578: call   1f785e0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::edit()@plt>
    0x1ffe57d: mov    edx,0x1
    0x1ffe582: mov    rdi,rbx
    0x1ffe585: mov    rsi,rax
    0x1ffe588: call   1f67ba0 <GameCore::City::Resources::GetLocalResourceTypes(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, bool) const@plt>
    0x1ffe58d: mov    esi,0x5e97d629
    0x1ffe592: mov    rdi,QWORD PTR [rsp+0x10]
    0x1ffe597: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x1ffe59c: test   eax,eax
    0x1ffe59e: jle    1ffe6c1
    0x1ffe5a4: add    r15,0x48
    0x1ffe5a8: mov    rdi,r15
    0x1ffe5ab: call   1e3db70 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1ffe5b0: mov    rbx,rax
    0x1ffe5b3: mov    rdi,r15
    0x1ffe5b6: call   1dff0b0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1ffe5bb: mov    rbp,rax
    0x1ffe5be: mov    r12,QWORD PTR [rsp+0x10]
    0x1ffe5c3: mov    QWORD PTR [rsp+0x8],r12
    0x1ffe5c8: cmp    rbx,rbp
    0x1ffe5cb: je     1ffe5f8
    0x1ffe5cd: lea    r14,[rsp+0x8]
    0x1ffe5d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1ffe5e0: mov    rdi,r14
    0x1ffe5e3: mov    rsi,rbx
    0x1ffe5e6: call   2002380 <GameCore::AI::CityKnowledge::Update(GameCore::District::Instance const&)::$_1::operator()(GameCore::AI::DistrictDefenses const&) const>
    0x1ffe5eb: test   al,al
    0x1ffe5ed: jne    1ffe5f8
    0x1ffe5ef: add    rbx,0x20
    0x1ffe5f3: cmp    rbp,rbx
    0x1ffe5f6: jne    1ffe5e0
    0x1ffe5f8: mov    rdi,r15
    0x1ffe5fb: call   1dff0b0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1ffe600: cmp    rbx,rax
    0x1ffe603: jne    1ffe63d
    0x1ffe605: mov    rdi,r15
    0x1ffe608: call   1e58f10 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x1ffe60d: mov    rdi,r15
    0x1ffe610: call   1f155a0 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1ffe615: mov    rbx,rax
    0x1ffe618: lea    rdi,[rsp+0x8]
    0x1ffe61d: mov    rsi,r12
    0x1ffe620: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x1ffe625: lea    rsi,[rsp+0x8]
    0x1ffe62a: mov    rdi,rbx
    0x1ffe62d: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x1ffe632: mov    rdi,r12
    0x1ffe635: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x1ffe63a: mov    DWORD PTR [rbx+0x8],eax
    0x1ffe63d: mov    rdi,r12
    0x1ffe640: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x1ffe645: mov    rax,QWORD PTR [rax]
    0x1ffe648: mov    QWORD PTR [rbx+0xc],rax
    0x1ffe64c: lea    rdi,[rsp+0x8]
    0x1ffe651: xor    edx,edx
    0x1ffe653: mov    rsi,r12
    0x1ffe656: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x1ffe65b: lea    rbp,[rbx+0x14]
    0x1ffe65f: lea    rsi,[rsp+0x8]
    0x1ffe664: mov    rdi,rbp
    0x1ffe667: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ffe66c: mov    rdi,r12
    0x1ffe66f: call   1f4cc70 <GameCore::District::Instance::HasWalls() const@plt>
    0x1ffe674: test   al,al
    0x1ffe676: je     1ffe687
    0x1ffe678: lea    rdi,[rsp+0x8]
    0x1ffe67d: mov    rsi,rbp
    0x1ffe680: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1ffe685: jmp    1ffe693
    0x1ffe687: lea    rdi,[rsp+0x8]
    0x1ffe68c: xor    esi,esi
    0x1ffe68e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffe693: lea    rdi,[rbx+0x18]
    0x1ffe697: lea    rsi,[rsp+0x8]
    0x1ffe69c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ffe6a1: lea    rdi,[rsp+0x8]
    0x1ffe6a6: xor    edx,edx
    0x1ffe6a8: mov    rsi,r12
    0x1ffe6ab: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x1ffe6b0: add    rbx,0x1c
    0x1ffe6b4: lea    rsi,[rsp+0x8]
    0x1ffe6b9: mov    rdi,rbx
    0x1ffe6bc: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ffe6c1: lea    rdi,[rsp+0x20]
    0x1ffe6c6: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe6cb: add    rsp,0x38
    0x1ffe6cf: pop    rbx
    0x1ffe6d0: pop    r12
    0x1ffe6d2: pop    r13
    0x1ffe6d4: pop    r14
    0x1ffe6d6: pop    r15
    0x1ffe6d8: pop    rbp
    0x1ffe6d9: ret
    0x1ffe6da: jmp    1ffe6f0
    0x1ffe6dc: jmp    1ffe6f0
    0x1ffe6de: jmp    1ffe6f0
    0x1ffe6e0: jmp    1ffe6f0
    0x1ffe6e2: jmp    1ffe6f0
    0x1ffe6e4: jmp    1ffe6f0
    0x1ffe6e6: jmp    1ffe6f0
    0x1ffe6e8: jmp    1ffe6f0
    0x1ffe6ea: jmp    1ffe6f0
    0x1ffe6ec: jmp    1ffe6f0
    0x1ffe6ee: jmp    1ffe6f0
    0x1ffe6f0: mov    rbx,rax
    0x1ffe6f3: lea    rdi,[rsp+0x20]
    0x1ffe6f8: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffe6fd: mov    rdi,rbx
    0x1ffe700: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1ffe3f0";
}
// XP2 pending 0x1ffe710
void GameCore::AI::CityKnowledge::Update(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location) {
    /* XP2 assembly
    0x1ffe710: push   rbp
    0x1ffe711: push   r15
    0x1ffe713: push   r14
    0x1ffe715: push   rbx
    0x1ffe716: push   rax
    0x1ffe717: mov    rbp,rdx
    0x1ffe71a: mov    r14d,esi
    0x1ffe71d: mov    r15,rdi
    0x1ffe720: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x1ffe725: mov    rcx,QWORD PTR [rax]
    0x1ffe728: mov    rdi,rax
    0x1ffe72b: mov    rsi,rbp
    0x1ffe72e: call   QWORD PTR [rcx+0x78]
    0x1ffe731: mov    rbp,rax
    0x1ffe734: test   rbp,rbp
    0x1ffe737: je     1ffe7af
    0x1ffe739: mov    rax,QWORD PTR [rbp+0x0]
    0x1ffe73d: mov    rdi,rbp
    0x1ffe740: call   QWORD PTR [rax+0x38]
    0x1ffe743: mov    rbx,rsp
    0x1ffe746: mov    rdi,rbx
    0x1ffe749: mov    rsi,rax
    0x1ffe74c: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x1ffe751: mov    rdi,rbx
    0x1ffe754: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x1ffe759: test   rax,rax
    0x1ffe75c: je     1ffe7af
    0x1ffe75e: cmp    DWORD PTR [r15+0x18],0x0
    0x1ffe763: je     1ffe770
    0x1ffe765: mov    rdi,r15
    0x1ffe768: mov    rsi,rax
    0x1ffe76b: call   1f5c2c0 <GameCore::AI::CityKnowledge::Update(GameCore::City::Instance const&)@plt>
    0x1ffe770: mov    rax,QWORD PTR [rbp+0x0]
    0x1ffe774: mov    rdi,rbp
    0x1ffe777: call   QWORD PTR [rax+0x38]
    0x1ffe77a: mov    rdi,rax
    0x1ffe77d: call   1f19bc0 <GameCore::Map::Plot::CityAttributes::IsWonderComplete() const@plt>
    0x1ffe782: mov    ebx,eax
    0x1ffe784: lea    rdi,[r15+0x90]
    0x1ffe78b: movsxd rbp,r14d
    0x1ffe78e: mov    rsi,rbp
    0x1ffe791: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffe796: test   bl,bl
    0x1ffe798: je     1ffe7ac
    0x1ffe79a: mov    BYTE PTR [rax],0x0
    0x1ffe79d: add    r15,0x78
    0x1ffe7a1: mov    rdi,r15
    0x1ffe7a4: mov    rsi,rbp
    0x1ffe7a7: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffe7ac: mov    BYTE PTR [rax],0x1
    0x1ffe7af: add    rsp,0x8
    0x1ffe7b3: pop    rbx
    0x1ffe7b4: pop    r14
    0x1ffe7b6: pop    r15
    0x1ffe7b8: pop    rbp
    0x1ffe7b9: ret
    */
    throw "TODO: reconstruct 0x1ffe710";
}
// XP2 pending 0x2003a00
GameCore::Player::CityID GameCore::AI::CityKnowledge::GetId() const {
    /* XP2 assembly
    0x2003a00: push   rbx
    0x2003a01: mov    rbx,rdi
    0x2003a04: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2003a09: mov    rax,rbx
    0x2003a0c: pop    rbx
    0x2003a0d: ret
    */
    throw "TODO: reconstruct 0x2003a00";
}
// XP2 pending 0x2003a10
GameCore::PlayerTypes GameCore::AI::CityKnowledge::GetOwner() const {
    /* XP2 assembly
    0x2003a10: jmp    1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    */
    throw "TODO: reconstruct 0x2003a10";
}
// XP2 pending 0x2004110
bool GameCore::AI::CityKnowledge::OwnedBy(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2004110: push   rbx
    0x2004111: mov    ebx,esi
    0x2004113: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2004118: cmp    eax,ebx
    0x200411a: sete   al
    0x200411d: pop    rbx
    0x200411e: ret
    */
    throw "TODO: reconstruct 0x2004110";
}
// XP2 pending 0x21d6670
bool GameCore::AI::CityKnowledge::IsOriginalCapitalCity() const {
    /* XP2 assembly
    0x21d6670: mov    al,BYTE PTR [rdi+0x14]
    0x21d6673: ret
    */
    throw "TODO: reconstruct 0x21d6670";
}
// XP2 pending 0x21d6680
bool GameCore::AI::CityKnowledge::IsCapitalCity() const {
    /* XP2 assembly
    0x21d6680: mov    al,BYTE PTR [rdi+0x15]
    0x21d6683: ret
    */
    throw "TODO: reconstruct 0x21d6680";
}
// XP2 pending 0x206f300
bool GameCore::AI::CityKnowledge::IsOccupied() const {
    /* XP2 assembly
    0x206f300: mov    al,BYTE PTR [rdi+0x16]
    0x206f303: ret
    */
    throw "TODO: reconstruct 0x206f300";
}
// XP2 pending 0x20def20
int GameCore::AI::CityKnowledge::TimeSinceSeen() const {
    /* XP2 assembly
    0x20def20: mov    eax,DWORD PTR [rdi+0x18]
    0x20def23: ret
    */
    throw "TODO: reconstruct 0x20def20";
}
// XP2 pending 0x21d6690
int GameCore::AI::CityKnowledge::GetExpectedYield(GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x21d6690: push   rax
    0x21d6691: add    rdi,0x30
    0x21d6695: movsxd rsi,esi
    0x21d6698: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d669d: mov    eax,DWORD PTR [rax]
    0x21d669f: pop    rcx
    0x21d66a0: ret
    */
    throw "TODO: reconstruct 0x21d6690";
}
// XP2 pending 0x2004100
const GameCore::PlotCoord & GameCore::AI::CityKnowledge::GetLocation() const {
    /* XP2 assembly
    0x2004100: lea    rax,[rdi+0x8]
    0x2004104: ret
    */
    throw "TODO: reconstruct 0x2004100";
}
// XP2 pending 0x21b6ec0
int GameCore::AI::CityKnowledge::GetPopulation() const {
    /* XP2 assembly
    0x21b6ec0: mov    eax,DWORD PTR [rdi+0x1c]
    0x21b6ec3: ret
    */
    throw "TODO: reconstruct 0x21b6ec0";
}
// XP2 pending 0x20def30
GameCore::ReligionTypes GameCore::AI::CityKnowledge::GetReligion() const {
    /* XP2 assembly
    0x20def30: mov    eax,DWORD PTR [rdi+0x2c]
    0x20def33: ret
    */
    throw "TODO: reconstruct 0x20def30";
}
// XP2 pending 0x1ffe870
int GameCore::AI::CityKnowledge::GetNumDistricts() const {
    /* XP2 assembly
    0x1ffe870: push   r14
    0x1ffe872: push   rbx
    0x1ffe873: push   rax
    0x1ffe874: mov    r14,rdi
    0x1ffe877: add    r14,0x60
    0x1ffe87b: mov    rdi,r14
    0x1ffe87e: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffe883: mov    rbx,rax
    0x1ffe886: mov    rdi,r14
    0x1ffe889: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffe88e: mov    rcx,rax
    0x1ffe891: xor    eax,eax
    0x1ffe893: cmp    rbx,rcx
    0x1ffe896: je     1ffe8b4
    0x1ffe898: nop    DWORD PTR [rax+rax*1+0x0]
    0x1ffe8a0: xor    edx,edx
    0x1ffe8a2: cmp    DWORD PTR [rbx],0x1
    0x1ffe8a5: sete   dl
    0x1ffe8a8: add    rax,rdx
    0x1ffe8ab: add    rbx,0x4
    0x1ffe8af: cmp    rcx,rbx
    0x1ffe8b2: jne    1ffe8a0
    0x1ffe8b4: add    rsp,0x8
    0x1ffe8b8: pop    rbx
    0x1ffe8b9: pop    r14
    0x1ffe8bb: ret
    */
    throw "TODO: reconstruct 0x1ffe870";
}
// XP2 pending 0x1ffe8c0
int GameCore::AI::CityKnowledge::GetNumWonders() const {
    /* XP2 assembly
    0x1ffe8c0: push   rbp
    0x1ffe8c1: push   r15
    0x1ffe8c3: push   r14
    0x1ffe8c5: push   rbx
    0x1ffe8c6: push   rax
    0x1ffe8c7: mov    r14,rdi
    0x1ffe8ca: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffe8cf: mov    rdi,rax
    0x1ffe8d2: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1ffe8d7: test   eax,eax
    0x1ffe8d9: je     1ffe946
    0x1ffe8db: lea    r15,[r14+0x78]
    0x1ffe8df: add    r14,0x90
    0x1ffe8e6: xor    ebx,ebx
    0x1ffe8e8: xor    ebp,ebp
    0x1ffe8ea: nop    WORD PTR [rax+rax*1+0x0]
    0x1ffe8f0: mov    rdi,r15
    0x1ffe8f3: mov    rsi,rbx
    0x1ffe8f6: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffe8fb: cmp    BYTE PTR [rax],0x0
    0x1ffe8fe: jne    1ffe910
    0x1ffe900: mov    rdi,r14
    0x1ffe903: mov    rsi,rbx
    0x1ffe906: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffe90b: cmp    BYTE PTR [rax],0x0
    0x1ffe90e: je     1ffe92c
    0x1ffe910: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffe915: mov    rdi,rax
    0x1ffe918: mov    esi,ebx
    0x1ffe91a: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x1ffe91f: mov    rdi,rax
    0x1ffe922: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x1ffe927: movzx  eax,al
    0x1ffe92a: add    ebp,eax
    0x1ffe92c: add    rbx,0x1
    0x1ffe930: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffe935: mov    rdi,rax
    0x1ffe938: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x1ffe93d: mov    eax,eax
    0x1ffe93f: cmp    rbx,rax
    0x1ffe942: jb     1ffe8f0
    0x1ffe944: jmp    1ffe948
    0x1ffe946: xor    ebp,ebp
    0x1ffe948: mov    eax,ebp
    0x1ffe94a: add    rsp,0x8
    0x1ffe94e: pop    rbx
    0x1ffe94f: pop    r14
    0x1ffe951: pop    r15
    0x1ffe953: pop    rbp
    0x1ffe954: ret
    */
    throw "TODO: reconstruct 0x1ffe8c0";
}
// XP2 pending 0x20b3e70
GameCore::FixedPoint GameCore::AI::CityKnowledge::GetLoyalty() const {
    /* XP2 assembly
    0x20b3e70: push   rbx
    0x20b3e71: mov    rbx,rdi
    0x20b3e74: add    rsi,0x20
    0x20b3e78: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b3e7d: mov    rax,rbx
    0x20b3e80: pop    rbx
    0x20b3e81: ret
    */
    throw "TODO: reconstruct 0x20b3e70";
}
// XP2 pending 0x20b3e40
GameCore::FixedPoint GameCore::AI::CityKnowledge::GetLoyaltyChange() const {
    /* XP2 assembly
    0x20b3e40: push   rbx
    0x20b3e41: mov    rbx,rdi
    0x20b3e44: add    rsi,0x24
    0x20b3e48: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b3e4d: mov    rax,rbx
    0x20b3e50: pop    rbx
    0x20b3e51: ret
    */
    throw "TODO: reconstruct 0x20b3e40";
}
// XP2 pending 0x20b3e60
GameCore::PlayerTypes GameCore::AI::CityKnowledge::GetNextHighestIdentity() const {
    /* XP2 assembly
    0x20b3e60: mov    eax,DWORD PTR [rdi+0x28]
    0x20b3e63: ret
    */
    throw "TODO: reconstruct 0x20b3e60";
}
// XP2 pending 0x21d66c0
const Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CityKnowledge::GetCityGreatWorks() const {
    /* XP2 assembly
    0x21d66c0: lea    rax,[rdi+0xa8]
    0x21d66c7: ret
    */
    throw "TODO: reconstruct 0x21d66c0";
}
// XP2 pending 0x21d66d0
const GameCore::AI::CityKnowledge::ResourceIndexList<int> & GameCore::AI::CityKnowledge::GetOwnedResources() const {
    /* XP2 assembly
    0x21d66d0: lea    rax,[rdi+0xc0]
    0x21d66d7: ret
    */
    throw "TODO: reconstruct 0x21d66d0";
}
// XP2 pending 0x2002e00
int GameCore::AI::CityKnowledge::GetNumDefensiveDistricts() const {
    /* XP2 assembly
    0x2002e00: add    rdi,0x48
    0x2002e04: jmp    1f1d060 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2002e00";
}
// XP2 pending 0x1ffe7c0
int GameCore::AI::CityKnowledge::GetNumDefenses() const {
    /* XP2 assembly
    0x1ffe7c0: push   rbp
    0x1ffe7c1: push   r15
    0x1ffe7c3: push   r14
    0x1ffe7c5: push   r13
    0x1ffe7c7: push   r12
    0x1ffe7c9: push   rbx
    0x1ffe7ca: sub    rsp,0x18
    0x1ffe7ce: mov    rbp,rdi
    0x1ffe7d1: add    rbp,0x48
    0x1ffe7d5: mov    rdi,rbp
    0x1ffe7d8: call   1e0b140 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffe7dd: mov    r13,rax
    0x1ffe7e0: mov    rdi,rbp
    0x1ffe7e3: call   1f6e240 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffe7e8: mov    r14,rax
    0x1ffe7eb: cmp    r13,r14
    0x1ffe7ee: je     1ffe854
    0x1ffe7f0: sub    r14,r13
    0x1ffe7f3: add    r13,0x14
    0x1ffe7f7: xor    ebp,ebp
    0x1ffe7f9: lea    r15,[rsp+0x10]
    0x1ffe7fe: lea    r12,[rsp+0x8]
    0x1ffe803: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1ffe810: xor    esi,esi
    0x1ffe812: mov    rdi,r15
    0x1ffe815: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffe81a: mov    rdi,r13
    0x1ffe81d: mov    rsi,r15
    0x1ffe820: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1ffe825: movzx  ebx,al
    0x1ffe828: add    ebx,ebp
    0x1ffe82a: lea    rbp,[r13+0x4]
    0x1ffe82e: xor    esi,esi
    0x1ffe830: mov    rdi,r12
    0x1ffe833: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffe838: mov    rdi,rbp
    0x1ffe83b: mov    rsi,r12
    0x1ffe83e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1ffe843: movzx  ebp,al
    0x1ffe846: add    ebp,ebx
    0x1ffe848: add    r13,0x20
    0x1ffe84c: add    r14,0xffffffffffffffe0
    0x1ffe850: jne    1ffe810
    0x1ffe852: jmp    1ffe856
    0x1ffe854: xor    ebp,ebp
    0x1ffe856: mov    eax,ebp
    0x1ffe858: add    rsp,0x18
    0x1ffe85c: pop    rbx
    0x1ffe85d: pop    r12
    0x1ffe85f: pop    r13
    0x1ffe861: pop    r14
    0x1ffe863: pop    r15
    0x1ffe865: pop    rbp
    0x1ffe866: ret
    */
    throw "TODO: reconstruct 0x1ffe7c0";
}
// XP2 pending 0x1ffe960
int GameCore::AI::CityKnowledge::GetDefense(bool fullValue) const {
    /* XP2 assembly
    0x1ffe960: push   rbp
    0x1ffe961: push   r15
    0x1ffe963: push   r14
    0x1ffe965: push   r13
    0x1ffe967: push   r12
    0x1ffe969: push   rbx
    0x1ffe96a: sub    rsp,0x18
    0x1ffe96e: mov    r15d,esi
    0x1ffe971: mov    r14,rdi
    0x1ffe974: add    r14,0x48
    0x1ffe978: mov    rdi,r14
    0x1ffe97b: call   1e0b140 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffe980: mov    rbp,rax
    0x1ffe983: mov    rdi,r14
    0x1ffe986: call   1f6e240 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffe98b: mov    r13,rax
    0x1ffe98e: cmp    rbp,r13
    0x1ffe991: je     1ffe9ef
    0x1ffe993: sub    r13,rbp
    0x1ffe996: add    rbp,0x14
    0x1ffe99a: xor    r12d,r12d
    0x1ffe99d: nop    DWORD PTR [rax]
    0x1ffe9a0: mov    rdi,rbp
    0x1ffe9a3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffe9a8: add    eax,0xfffffff6
    0x1ffe9ab: cmp    r12d,eax
    0x1ffe9ae: jg     1ffe9bf
    0x1ffe9b0: mov    rdi,rbp
    0x1ffe9b3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffe9b8: mov    r12d,eax
    0x1ffe9bb: add    r12d,0xfffffff6
    0x1ffe9bf: lea    rbx,[rbp+0x4]
    0x1ffe9c3: mov    rdi,rbx
    0x1ffe9c6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffe9cb: cmp    r12d,eax
    0x1ffe9ce: jg     1ffe9db
    0x1ffe9d0: mov    rdi,rbx
    0x1ffe9d3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffe9d8: mov    r12d,eax
    0x1ffe9db: add    rbp,0x20
    0x1ffe9df: add    r13,0xffffffffffffffe0
    0x1ffe9e3: jne    1ffe9a0
    0x1ffe9e5: test   r15b,r15b
    0x1ffe9e8: jne    1ffe9fb
    0x1ffe9ea: jmp    1ffea91
    0x1ffe9ef: xor    r12d,r12d
    0x1ffe9f2: test   r15b,r15b
    0x1ffe9f5: je     1ffea91
    0x1ffe9fb: mov    rdi,rsp
    0x1ffe9fe: xor    esi,esi
    0x1ffea00: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffea05: mov    rdi,r14
    0x1ffea08: call   1e0b140 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffea0d: mov    rbx,rax
    0x1ffea10: mov    rdi,r14
    0x1ffea13: call   1f6e240 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffea18: mov    rbp,rax
    0x1ffea1b: cmp    rbx,rbp
    0x1ffea1e: je     1ffea86
    0x1ffea20: add    r12d,0xa
    0x1ffea24: sub    rbp,rbx
    0x1ffea27: add    rbx,0x18
    0x1ffea2b: lea    r14,[rsp+0x10]
    0x1ffea30: lea    r15,[rsp+0x8]
    0x1ffea35: mov    r13,rsp
    0x1ffea38: nop    DWORD PTR [rax+rax*1+0x0]
    0x1ffea40: xor    esi,esi
    0x1ffea42: mov    rdi,r14
    0x1ffea45: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffea4a: mov    rdi,rbx
    0x1ffea4d: mov    rsi,r14
    0x1ffea50: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1ffea55: test   al,al
    0x1ffea57: je     1ffea70
    0x1ffea59: mov    rdi,r15
    0x1ffea5c: mov    esi,r12d
    0x1ffea5f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffea64: mov    rdi,r13
    0x1ffea67: mov    rsi,r15
    0x1ffea6a: jmp    1ffea77
    0x1ffea6c: nop    DWORD PTR [rax+0x0]
    0x1ffea70: lea    rsi,[rbx-0x4]
    0x1ffea74: mov    rdi,r13
    0x1ffea77: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1ffea7c: add    rbx,0x20
    0x1ffea80: add    rbp,0xffffffffffffffe0
    0x1ffea84: jne    1ffea40
    0x1ffea86: mov    rdi,rsp
    0x1ffea89: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffea8e: mov    r12d,eax
    0x1ffea91: mov    eax,r12d
    0x1ffea94: add    rsp,0x18
    0x1ffea98: pop    rbx
    0x1ffea99: pop    r12
    0x1ffea9b: pop    r13
    0x1ffea9d: pop    r14
    0x1ffea9f: pop    r15
    0x1ffeaa1: pop    rbp
    0x1ffeaa2: ret
    */
    throw "TODO: reconstruct 0x1ffe960";
}
// XP2 pending 0x1ffd9d0
AutoVariableString GameCore::AI::CityKnowledge::toString() const {
    /* XP2 assembly
    0x1ffd9d0: push   rbp
    0x1ffd9d1: push   r15
    0x1ffd9d3: push   r14
    0x1ffd9d5: push   r13
    0x1ffd9d7: push   r12
    0x1ffd9d9: push   rbx
    0x1ffd9da: sub    rsp,0x18
    0x1ffd9de: mov    r15,rsi
    0x1ffd9e1: mov    r14,rdi
    0x1ffd9e4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1ffd9e9: mov    rdi,r15
    0x1ffd9ec: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x1ffd9f1: mov    r12d,eax
    0x1ffd9f4: mov    rdi,r15
    0x1ffd9f7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x1ffd9fc: mov    ecx,eax
    0x1ffd9fe: mov    r8d,DWORD PTR [r15+0x8]
    0x1ffda02: mov    r9d,DWORD PTR [r15+0xc]
    0x1ffda06: cmp    BYTE PTR [r15+0x15],0x0
    0x1ffda0b: lea    rax,[rip+0xe001d1]        # 2dfdbe3 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb3>
    0x1ffda12: lea    rbp,[rip+0xe001c7]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x1ffda19: cmove  rbp,rax
    0x1ffda1d: mov    r10d,DWORD PTR [r15+0x10]
    0x1ffda21: mov    r11d,DWORD PTR [r15+0x1c]
    0x1ffda25: mov    r13d,DWORD PTR [r15+0x18]
    0x1ffda29: mov    ebx,DWORD PTR [r15+0x2c]
    0x1ffda2d: sub    rsp,0x8
    0x1ffda31: lea    rsi,[rip+0xe00150]        # 2dfdb88 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x58>
    0x1ffda38: mov    eax,0x0
    0x1ffda3d: mov    rdi,r14
    0x1ffda40: mov    edx,r12d
    0x1ffda43: push   rbx
    0x1ffda44: push   r13
    0x1ffda46: push   r11
    0x1ffda48: push   rbp
    0x1ffda49: push   r10
    0x1ffda4b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x1ffda50: add    rsp,0x30
    0x1ffda54: lea    rsi,[r15+0x30]
    0x1ffda58: mov    rdi,r14
    0x1ffda5b: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffda60: lea    rsi,[rip+0xe00183]        # 2dfdbea <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xba>
    0x1ffda67: mov    rdi,r14
    0x1ffda6a: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x1ffda6f: lea    rsi,[r15+0x78]
    0x1ffda73: mov    rdi,r14
    0x1ffda76: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffda7b: lea    rsi,[r15+0x90]
    0x1ffda82: mov    rdi,r14
    0x1ffda85: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffda8a: lea    rsi,[rip+0xe00161]        # 2dfdbf2 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xc2>
    0x1ffda91: mov    rdi,r14
    0x1ffda94: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x1ffda99: lea    rsi,[r15+0x60]
    0x1ffda9d: mov    rdi,r14
    0x1ffdaa0: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffdaa5: mov    edx,DWORD PTR [r15+0x2c]
    0x1ffdaa9: lea    rsi,[rip+0xe0014e]        # 2dfdbfe <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xce>
    0x1ffdab0: xor    eax,eax
    0x1ffdab2: mov    rdi,r14
    0x1ffdab5: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffdaba: add    r15,0x48
    0x1ffdabe: mov    rdi,r15
    0x1ffdac1: call   1e0b140 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffdac6: mov    rbx,rax
    0x1ffdac9: mov    rdi,r15
    0x1ffdacc: call   1f6e240 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffdad1: mov    r15,rax
    0x1ffdad4: cmp    rbx,r15
    0x1ffdad7: jne    1ffdae9
    0x1ffdad9: jmp    1ffdb65
    0x1ffdade: xchg   ax,ax
    0x1ffdae0: add    rbx,0x4
    0x1ffdae4: cmp    rbx,r15
    0x1ffdae7: je     1ffdb65
    0x1ffdae9: mov    rdi,rbx
    0x1ffdaec: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x1ffdaf1: mov    r13d,eax
    0x1ffdaf4: mov    rdi,rbx
    0x1ffdaf7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x1ffdafc: mov    ebp,eax
    0x1ffdafe: mov    r12d,DWORD PTR [rbx+0x8]
    0x1ffdb02: lea    rdi,[rbx+0x14]
    0x1ffdb06: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffdb0b: cvtss2sd xmm0,xmm0
    0x1ffdb0f: movsd  QWORD PTR [rsp+0x10],xmm0
    0x1ffdb15: lea    rdi,[rbx+0x18]
    0x1ffdb19: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffdb1e: cvtss2sd xmm0,xmm0
    0x1ffdb22: movsd  QWORD PTR [rsp+0x8],xmm0
    0x1ffdb28: add    rbx,0x1c
    0x1ffdb2c: mov    rdi,rbx
    0x1ffdb2f: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffdb34: xorps  xmm2,xmm2
    0x1ffdb37: cvtss2sd xmm2,xmm0
    0x1ffdb3b: mov    al,0x3
    0x1ffdb3d: mov    rdi,r14
    0x1ffdb40: mov    r8d,r12d
    0x1ffdb43: lea    rsi,[rip+0xe000cc]        # 2dfdc16 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xe6>
    0x1ffdb4a: mov    edx,r13d
    0x1ffdb4d: mov    ecx,ebp
    0x1ffdb4f: movsd  xmm0,QWORD PTR [rsp+0x10]
    0x1ffdb55: movsd  xmm1,QWORD PTR [rsp+0x8]
    0x1ffdb5b: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffdb60: jmp    1ffdae0
    0x1ffdb65: mov    rax,r14
    0x1ffdb68: add    rsp,0x18
    0x1ffdb6c: pop    rbx
    0x1ffdb6d: pop    r12
    0x1ffdb6f: pop    r13
    0x1ffdb71: pop    r14
    0x1ffdb73: pop    r15
    0x1ffdb75: pop    rbp
    0x1ffdb76: ret
    0x1ffdb77: jmp    1ffdb79
    0x1ffdb79: mov    rbx,rax
    0x1ffdb7c: mov    rdi,r14
    0x1ffdb7f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1ffdb84: mov    rdi,rbx
    0x1ffdb87: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1ffd9d0";
}
// XP2 pending 0x1ffeab0
void GameCore::AI::CityKnowledge::LogCityKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    /* XP2 assembly
    0x1ffeab0: push   rbp
    0x1ffeab1: push   r15
    0x1ffeab3: push   r14
    0x1ffeab5: push   r13
    0x1ffeab7: push   r12
    0x1ffeab9: push   rbx
    0x1ffeaba: sub    rsp,0x48
    0x1ffeabe: mov    r13,rcx
    0x1ffeac1: mov    rbp,rdi
    0x1ffeac4: test   r13,r13
    0x1ffeac7: je     1ffec20
    0x1ffeacd: mov    DWORD PTR [rsp+0x10],esi
    0x1ffead1: mov    DWORD PTR [rsp+0x14],edx
    0x1ffead5: lea    r14,[rbp+0x30]
    0x1ffead9: mov    rdi,r14
    0x1ffeadc: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1ffeae1: mov    rbx,rax
    0x1ffeae4: mov    rdi,r14
    0x1ffeae7: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1ffeaec: xor    r12d,r12d
    0x1ffeaef: mov    r15d,0x0
    0x1ffeaf5: cmp    rbx,rax
    0x1ffeaf8: je     1ffeb0c
    0x1ffeafa: xor    r15d,r15d
    0x1ffeafd: nop    DWORD PTR [rax]
    0x1ffeb00: add    r15d,DWORD PTR [rbx]
    0x1ffeb03: add    rbx,0x4
    0x1ffeb07: cmp    rax,rbx
    0x1ffeb0a: jne    1ffeb00
    0x1ffeb0c: lea    r14,[rbp+0xc0]
    0x1ffeb13: mov    rdi,r14
    0x1ffeb16: call   1ea9760 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::begin() const@plt>
    0x1ffeb1b: mov    rbx,rax
    0x1ffeb1e: mov    rdi,r14
    0x1ffeb21: call   1f49b90 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::end() const@plt>
    0x1ffeb26: cmp    rbx,rax
    0x1ffeb29: je     1ffeb3c
    0x1ffeb2b: xor    r12d,r12d
    0x1ffeb2e: xchg   ax,ax
    0x1ffeb30: add    r12d,DWORD PTR [rbx]
    0x1ffeb33: add    rbx,0x4
    0x1ffeb37: cmp    rax,rbx
    0x1ffeb3a: jne    1ffeb30
    0x1ffeb3c: mov    rax,QWORD PTR [r13+0x0]
    0x1ffeb40: mov    rax,QWORD PTR [rax+0x10]
    0x1ffeb44: mov    QWORD PTR [rsp+0x40],rax
    0x1ffeb49: mov    eax,DWORD PTR [rbp+0x8]
    0x1ffeb4c: mov    DWORD PTR [rsp+0xc],eax
    0x1ffeb50: mov    eax,DWORD PTR [rbp+0xc]
    0x1ffeb53: mov    DWORD PTR [rsp+0x8],eax
    0x1ffeb57: mov    eax,DWORD PTR [rbp+0x18]
    0x1ffeb5a: mov    QWORD PTR [rsp+0x38],rax
    0x1ffeb5f: mov    eax,DWORD PTR [rbp+0x1c]
    0x1ffeb62: mov    QWORD PTR [rsp+0x30],rax
    0x1ffeb67: lea    rdi,[rbp+0x20]
    0x1ffeb6b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffeb70: mov    QWORD PTR [rsp+0x28],rax
    0x1ffeb75: lea    rdi,[rbp+0x24]
    0x1ffeb79: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffeb7e: cvtss2sd xmm0,xmm0
    0x1ffeb82: movsd  QWORD PTR [rsp+0x18],xmm0
    0x1ffeb88: mov    rdi,rbp
    0x1ffeb8b: call   1e834b0 <GameCore::AI::CityKnowledge::GetNumDefensiveDistricts() const@plt>
    0x1ffeb90: mov    QWORD PTR [rsp+0x20],rax
    0x1ffeb95: mov    rdi,rbp
    0x1ffeb98: call   1e75fb0 <GameCore::AI::CityKnowledge::GetNumDefenses() const@plt>
    0x1ffeb9d: mov    r14d,eax
    0x1ffeba0: xor    esi,esi
    0x1ffeba2: mov    rdi,rbp
    0x1ffeba5: call   1ebd8b0 <GameCore::AI::CityKnowledge::GetDefense(bool) const@plt>
    0x1ffebaa: mov    r10d,eax
    0x1ffebad: cmp    BYTE PTR [rbp+0x14],0x0
    0x1ffebb1: lea    rax,[rip+0xdff100]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x1ffebb8: lea    rbx,[rip+0xdff021]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x1ffebbf: mov    r11,rbx
    0x1ffebc2: cmove  r11,rax
    0x1ffebc6: cmp    BYTE PTR [rbp+0x15],0x0
    0x1ffebca: cmove  rbx,rax
    0x1ffebce: lea    rsi,[rip+0xdff087]        # 2dfdc5c <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x12c>
    0x1ffebd5: mov    al,0x1
    0x1ffebd7: mov    rdi,r13
    0x1ffebda: mov    edx,DWORD PTR [rsp+0x10]
    0x1ffebde: mov    ecx,DWORD PTR [rsp+0x14]
    0x1ffebe2: mov    r8d,DWORD PTR [rsp+0xc]
    0x1ffebe7: mov    r9d,DWORD PTR [rsp+0x8]
    0x1ffebec: movsd  xmm0,QWORD PTR [rsp+0x18]
    0x1ffebf2: push   rbx
    0x1ffebf3: push   r11
    0x1ffebf5: push   r12
    0x1ffebf7: push   r15
    0x1ffebf9: push   r10
    0x1ffebfb: push   r14
    0x1ffebfd: push   QWORD PTR [rsp+0x50]
    0x1ffec01: push   QWORD PTR [rsp+0x60]
    0x1ffec05: push   QWORD PTR [rsp+0x70]
    0x1ffec09: push   QWORD PTR [rsp+0x80]
    0x1ffec10: call   QWORD PTR [rsp+0x90]
    0x1ffec17: add    rsp,0x98
    0x1ffec1e: jmp    1ffec24
    0x1ffec20: add    rsp,0x48
    0x1ffec24: pop    rbx
    0x1ffec25: pop    r12
    0x1ffec27: pop    r13
    0x1ffec29: pop    r14
    0x1ffec2b: pop    r15
    0x1ffec2d: pop    rbp
    0x1ffec2e: ret
    */
    throw "TODO: reconstruct 0x1ffeab0";
}
// XP2 pending 0x1ffe280
void GameCore::AI::CityKnowledge::Update(const GameCore::City::Instance & city) {
    /* XP2 assembly
    0x1ffe280: push   rbp
    0x1ffe281: push   r15
    0x1ffe283: push   r14
    0x1ffe285: push   r13
    0x1ffe287: push   r12
    0x1ffe289: push   rbx
    0x1ffe28a: sub    rsp,0x18
    0x1ffe28e: mov    r14,rsi
    0x1ffe291: mov    r12,rdi
    0x1ffe294: mov    DWORD PTR [r12+0x18],0x0
    0x1ffe29d: mov    rdi,r14
    0x1ffe2a0: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x1ffe2a5: mov    r15,rax
    0x1ffe2a8: mov    rdi,r14
    0x1ffe2ab: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x1ffe2b0: mov    DWORD PTR [r12+0x1c],eax
    0x1ffe2b5: mov    rdi,r14
    0x1ffe2b8: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x1ffe2bd: mov    rax,QWORD PTR [rax]
    0x1ffe2c0: mov    QWORD PTR [r12+0x8],rax
    0x1ffe2c5: mov    rdi,r14
    0x1ffe2c8: call   1f0a7c0 <GameCore::City::Instance::IsOriginalCapital() const@plt>
    0x1ffe2cd: mov    BYTE PTR [r12+0x14],al
    0x1ffe2d2: mov    rdi,r14
    0x1ffe2d5: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x1ffe2da: mov    BYTE PTR [r12+0x15],al
    0x1ffe2df: mov    esi,0x1
    0x1ffe2e4: mov    rdi,r14
    0x1ffe2e7: call   1e0fb90 <GameCore::City::Instance::IsOccupied(bool) const@plt>
    0x1ffe2ec: mov    BYTE PTR [r12+0x16],al
    0x1ffe2f1: mov    rdi,r15
    0x1ffe2f4: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x1ffe2f9: test   rax,rax
    0x1ffe2fc: je     1ffe310
    0x1ffe2fe: mov    rdi,r15
    0x1ffe301: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x1ffe306: mov    rdi,rax
    0x1ffe309: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x1ffe30e: jmp    1ffe315
    0x1ffe310: mov    eax,0xffffffff
    0x1ffe315: mov    DWORD PTR [r12+0x10],eax
    0x1ffe31a: mov    rdi,r14
    0x1ffe31d: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x1ffe322: mov    rdi,rax
    0x1ffe325: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x1ffe32a: mov    DWORD PTR [r12+0x2c],eax
    0x1ffe32f: mov    rdi,r14
    0x1ffe332: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x1ffe337: lea    rbx,[rsp+0x10]
    0x1ffe33c: mov    rdi,rbx
    0x1ffe33f: mov    rsi,rax
    0x1ffe342: call   1ec7fe0 <GameCore::City::CulturalIdentity::GetLoyalty() const@plt>
    0x1ffe347: lea    rdi,[r12+0x20]
    0x1ffe34c: mov    rsi,rbx
    0x1ffe34f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ffe354: mov    rdi,r14
    0x1ffe357: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x1ffe35c: lea    rbx,[rsp+0x8]
    0x1ffe361: mov    rdi,rbx
    0x1ffe364: mov    rsi,rax
    0x1ffe367: call   1e9ee30 <GameCore::City::CulturalIdentity::GetLastLoyaltyChnage() const@plt>
    0x1ffe36c: lea    rdi,[r12+0x24]
    0x1ffe371: mov    rsi,rbx
    0x1ffe374: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ffe379: mov    rdi,r14
    0x1ffe37c: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x1ffe381: mov    rdi,rax
    0x1ffe384: call   1eba910 <GameCore::City::CulturalIdentity::GetPotentialTransferPlayer() const@plt>
    0x1ffe389: mov    DWORD PTR [r12+0x28],eax
    0x1ffe38e: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffe393: mov    rdi,rax
    0x1ffe396: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ffe39b: test   eax,eax
    0x1ffe39d: je     1ffe3dd
    0x1ffe39f: add    r12,0x30
    0x1ffe3a3: mov    r13d,eax
    0x1ffe3a6: xor    ebx,ebx
    0x1ffe3a8: mov    r15,rsp
    0x1ffe3ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x1ffe3b0: mov    rdi,r15
    0x1ffe3b3: mov    rsi,r14
    0x1ffe3b6: mov    edx,ebx
    0x1ffe3b8: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x1ffe3bd: mov    rdi,r15
    0x1ffe3c0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1ffe3c5: mov    ebp,eax
    0x1ffe3c7: mov    rdi,r12
    0x1ffe3ca: mov    rsi,rbx
    0x1ffe3cd: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1ffe3d2: mov    DWORD PTR [rax],ebp
    0x1ffe3d4: add    rbx,0x1
    0x1ffe3d8: cmp    r13,rbx
    0x1ffe3db: jne    1ffe3b0
    0x1ffe3dd: add    rsp,0x18
    0x1ffe3e1: pop    rbx
    0x1ffe3e2: pop    r12
    0x1ffe3e4: pop    r13
    0x1ffe3e6: pop    r14
    0x1ffe3e8: pop    r15
    0x1ffe3ea: pop    rbp
    0x1ffe3eb: ret
    */
    throw "TODO: reconstruct 0x1ffe280";
}
// XP2 pending 0x1ffc990
void GameCore::AI::CityKnowledge::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x1ffc990: push   rbp
    0x1ffc991: push   r15
    0x1ffc993: push   r14
    0x1ffc995: push   r12
    0x1ffc997: push   rbx
    0x1ffc998: sub    rsp,0x20
    0x1ffc99c: mov    r14,rsi
    0x1ffc99f: mov    rbx,rdi
    0x1ffc9a2: lea    rsi,[rsp+0xc]
    0x1ffc9a7: mov    rdi,r14
    0x1ffc9aa: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x1ffc9af: lea    rsi,[rsp+0x1c]
    0x1ffc9b4: mov    rdi,r14
    0x1ffc9b7: call   1e592e0 <void Serialization::EnumFromStream<GameCore::PlayerTypes>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x1ffc9bc: lea    rsi,[rsp+0x18]
    0x1ffc9c1: mov    rdi,r14
    0x1ffc9c4: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x1ffc9c9: mov    esi,DWORD PTR [rsp+0x1c]
    0x1ffc9cd: mov    edx,DWORD PTR [rsp+0x18]
    0x1ffc9d1: lea    r15,[rsp+0x10]
    0x1ffc9d6: mov    rdi,r15
    0x1ffc9d9: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x1ffc9de: mov    rdi,rbx
    0x1ffc9e1: mov    rsi,r15
    0x1ffc9e4: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x1ffc9e9: lea    rsi,[rbx+0x18]
    0x1ffc9ed: mov    rdi,r14
    0x1ffc9f0: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x1ffc9f5: lea    rsi,[rbx+0x1c]
    0x1ffc9f9: mov    rdi,r14
    0x1ffc9fc: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x1ffca01: lea    rsi,[rbx+0x8]
    0x1ffca05: mov    rdi,r14
    0x1ffca08: call   1f8f620 <Serialization::operator>>(Serialization::IStream&, GameCore::PlotCoord&)@plt>
    0x1ffca0d: lea    rsi,[rbx+0x10]
    0x1ffca11: mov    rdi,r14
    0x1ffca14: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x1ffca19: lea    rsi,[rbx+0x14]
    0x1ffca1d: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffca21: mov    DWORD PTR [rsp+0x10],0x5
    0x1ffca29: mov    BYTE PTR [rsp+0x8],0x0
    0x1ffca2e: lea    rcx,[rsp+0x10]
    0x1ffca33: lea    r8,[rsp+0x8]
    0x1ffca38: mov    rdi,r14
    0x1ffca3b: call   1e5ab10 <Serialization::IStream& Serialization::ReadVersioned<bool, bool>(Serialization::IStream&, bool&, int, int&&, bool&&)@plt>
    0x1ffca40: lea    rsi,[rbx+0x15]
    0x1ffca44: mov    rdi,r14
    0x1ffca47: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x1ffca4c: lea    rsi,[rbx+0x16]
    0x1ffca50: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffca54: mov    DWORD PTR [rsp+0x10],0x4
    0x1ffca5c: mov    BYTE PTR [rsp+0x8],0x0
    0x1ffca61: lea    rcx,[rsp+0x10]
    0x1ffca66: lea    r8,[rsp+0x8]
    0x1ffca6b: mov    rdi,r14
    0x1ffca6e: call   1e5ab10 <Serialization::IStream& Serialization::ReadVersioned<bool, bool>(Serialization::IStream&, bool&, int, int&&, bool&&)@plt>
    0x1ffca73: lea    rsi,[rbx+0x2c]
    0x1ffca77: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffca7b: mov    DWORD PTR [rsp+0x10],0x2
    0x1ffca83: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x1ffca8b: lea    rcx,[rsp+0x10]
    0x1ffca90: lea    r8,[rsp+0x8]
    0x1ffca95: mov    rdi,r14
    0x1ffca98: call   1ebbfc0 <Serialization::IStream& Serialization::ReadVersioned<GameCore::ReligionTypes, GameCore::ReligionTypes>(Serialization::IStream&, GameCore::ReligionTypes&, int, int&&, GameCore::ReligionTypes&&)@plt>
    0x1ffca9d: lea    r15,[rbx+0x20]
    0x1ffcaa1: mov    ebp,DWORD PTR [rsp+0xc]
    0x1ffcaa5: mov    DWORD PTR [rsp+0x10],0x6
    0x1ffcaad: lea    r12,[rsp+0x8]
    0x1ffcab2: mov    esi,0x64
    0x1ffcab7: mov    rdi,r12
    0x1ffcaba: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffcabf: lea    rcx,[rsp+0x10]
    0x1ffcac4: mov    rdi,r14
    0x1ffcac7: mov    rsi,r15
    0x1ffcaca: mov    edx,ebp
    0x1ffcacc: mov    r8,r12
    0x1ffcacf: call   1e19e40 <Serialization::IStream& Serialization::ReadVersioned<FixedPointT<8u>, FixedPointT<8u> >(Serialization::IStream&, FixedPointT<8u>&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1ffcad4: lea    rbp,[rbx+0x24]
    0x1ffcad8: mov    r15d,DWORD PTR [rsp+0xc]
    0x1ffcadd: mov    DWORD PTR [rsp+0x10],0x6
    0x1ffcae5: lea    r12,[rsp+0x8]
    0x1ffcaea: xor    esi,esi
    0x1ffcaec: mov    rdi,r12
    0x1ffcaef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffcaf4: lea    rcx,[rsp+0x10]
    0x1ffcaf9: mov    rdi,r14
    0x1ffcafc: mov    rsi,rbp
    0x1ffcaff: mov    edx,r15d
    0x1ffcb02: mov    r8,r12
    0x1ffcb05: call   1e19e40 <Serialization::IStream& Serialization::ReadVersioned<FixedPointT<8u>, FixedPointT<8u> >(Serialization::IStream&, FixedPointT<8u>&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1ffcb0a: lea    rsi,[rbx+0x28]
    0x1ffcb0e: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffcb12: mov    DWORD PTR [rsp+0x10],0x6
    0x1ffcb1a: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x1ffcb22: lea    rcx,[rsp+0x10]
    0x1ffcb27: lea    r8,[rsp+0x8]
    0x1ffcb2c: mov    rdi,r14
    0x1ffcb2f: call   1ebf120 <Serialization::IStream& Serialization::ReadVersioned<GameCore::PlayerTypes, GameCore::PlayerTypes>(Serialization::IStream&, GameCore::PlayerTypes&, int, int&&, GameCore::PlayerTypes&&)@plt>
    0x1ffcb34: lea    rsi,[rbx+0x48]
    0x1ffcb38: mov    rdi,r14
    0x1ffcb3b: call   1f05cf0 <Serialization::IStream& Serialization::operator>><GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1ffcb40: lea    rdi,[rbx+0x30]
    0x1ffcb44: call   1ee0900 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x1ffcb49: mov    rbp,rax
    0x1ffcb4c: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffcb51: mov    rdi,r14
    0x1ffcb54: mov    rsi,rbp
    0x1ffcb57: mov    rdx,rax
    0x1ffcb5a: call   1ec8b80 <bool Serialization::ReadIndexHashArray<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, int*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x1ffcb5f: lea    rdi,[rbx+0x78]
    0x1ffcb63: call   1ea6220 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x1ffcb68: mov    rbp,rax
    0x1ffcb6b: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffcb70: mov    rdi,r14
    0x1ffcb73: mov    rsi,rbp
    0x1ffcb76: mov    rdx,rax
    0x1ffcb79: call   1eb5e90 <bool Serialization::ReadIndexHashArray<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::IStream&, bool*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x1ffcb7e: lea    rdi,[rbx+0x90]
    0x1ffcb85: call   1ea6220 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x1ffcb8a: mov    rbp,rax
    0x1ffcb8d: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffcb92: mov    rdi,r14
    0x1ffcb95: mov    rsi,rbp
    0x1ffcb98: mov    rdx,rax
    0x1ffcb9b: call   1eb5e90 <bool Serialization::ReadIndexHashArray<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::IStream&, bool*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x1ffcba0: lea    rdi,[rbx+0x60]
    0x1ffcba4: call   1ee0900 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x1ffcba9: mov    rbp,rax
    0x1ffcbac: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1ffcbb1: mov    ecx,DWORD PTR [rsp+0xc]
    0x1ffcbb5: mov    DWORD PTR [rsp+0x10],0x3
    0x1ffcbbd: mov    DWORD PTR [rsp+0x8],0x0
    0x1ffcbc5: lea    r8,[rsp+0x10]
    0x1ffcbca: lea    r9,[rsp+0x8]
    0x1ffcbcf: mov    rdi,r14
    0x1ffcbd2: mov    rsi,rbp
    0x1ffcbd5: mov    rdx,rax
    0x1ffcbd8: call   1e0f820 <bool Serialization::ReadIndexHashArrayVersioned<int, int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::IStream&, int*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, int, int&&, int&&)@plt>
    0x1ffcbdd: lea    rsi,[rbx+0xa8]
    0x1ffcbe4: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffcbe8: mov    DWORD PTR [rsp+0x10],0x7
    0x1ffcbf0: lea    rcx,[rsp+0x10]
    0x1ffcbf5: mov    rdi,r14
    0x1ffcbf8: mov    r8,rsi
    0x1ffcbfb: call   1f08490 <Serialization::IStream& Serialization::ReadVersioned<Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&>(Serialization::IStream&, Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&, int, int&&, Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1ffcc00: add    rbx,0xc0
    0x1ffcc07: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffcc0b: mov    DWORD PTR [rsp+0x10],0x7
    0x1ffcc13: lea    rcx,[rsp+0x10]
    0x1ffcc18: mov    rdi,r14
    0x1ffcc1b: mov    rsi,rbx
    0x1ffcc1e: mov    r8,rbx
    0x1ffcc21: call   1f72760 <Serialization::IStream& Serialization::ReadVersioned<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>&>(Serialization::IStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>&, int, int&&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>&)@plt>
    0x1ffcc26: add    rsp,0x20
    0x1ffcc2a: pop    rbx
    0x1ffcc2b: pop    r12
    0x1ffcc2d: pop    r14
    0x1ffcc2f: pop    r15
    0x1ffcc31: pop    rbp
    0x1ffcc32: ret
    */
    throw "TODO: reconstruct 0x1ffc990";
}
// XP2 pending 0x1ffc7e0
void GameCore::AI::CityKnowledge::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x1ffc7e0: push   r15
    0x1ffc7e2: push   r14
    0x1ffc7e4: push   rbx
    0x1ffc7e5: sub    rsp,0x10
    0x1ffc7e9: mov    rbx,rsi
    0x1ffc7ec: mov    r14,rdi
    0x1ffc7ef: mov    DWORD PTR [rsp+0xc],0x7
    0x1ffc7f7: lea    rsi,[rsp+0xc]
    0x1ffc7fc: mov    rdi,rbx
    0x1ffc7ff: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x1ffc804: mov    rdi,r14
    0x1ffc807: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x1ffc80c: mov    DWORD PTR [rsp+0x8],eax
    0x1ffc810: lea    rsi,[rsp+0x8]
    0x1ffc815: mov    rdi,rbx
    0x1ffc818: call   1ea9310 <void Serialization::EnumToStream<GameCore::PlayerTypes>(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x1ffc81d: mov    rdi,r14
    0x1ffc820: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x1ffc825: mov    DWORD PTR [rsp+0x4],eax
    0x1ffc829: lea    rsi,[rsp+0x4]
    0x1ffc82e: mov    rdi,rbx
    0x1ffc831: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x1ffc836: lea    rsi,[r14+0x18]
    0x1ffc83a: mov    rdi,rbx
    0x1ffc83d: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x1ffc842: lea    rsi,[r14+0x1c]
    0x1ffc846: mov    rdi,rbx
    0x1ffc849: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x1ffc84e: lea    rsi,[r14+0x8]
    0x1ffc852: mov    rdi,rbx
    0x1ffc855: call   1f1db30 <Serialization::operator<<(Serialization::OStream&, GameCore::PlotCoord const&)@plt>
    0x1ffc85a: lea    rsi,[r14+0x10]
    0x1ffc85e: mov    rdi,rbx
    0x1ffc861: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x1ffc866: lea    rsi,[r14+0x14]
    0x1ffc86a: mov    rdi,rbx
    0x1ffc86d: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x1ffc872: lea    rsi,[r14+0x15]
    0x1ffc876: mov    rdi,rbx
    0x1ffc879: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x1ffc87e: lea    rsi,[r14+0x16]
    0x1ffc882: mov    rdi,rbx
    0x1ffc885: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x1ffc88a: lea    rsi,[r14+0x2c]
    0x1ffc88e: mov    rdi,rbx
    0x1ffc891: call   1eabb60 <Serialization::operator<<(Serialization::OStream&, GameCore::ReligionTypes const&)@plt>
    0x1ffc896: lea    rsi,[r14+0x20]
    0x1ffc89a: mov    rdi,rbx
    0x1ffc89d: call   1f90de0 <Serialization::operator<<(Serialization::OStream&, FixedPointT<8u> const&)@plt>
    0x1ffc8a2: lea    rsi,[r14+0x24]
    0x1ffc8a6: mov    rdi,rbx
    0x1ffc8a9: call   1f90de0 <Serialization::operator<<(Serialization::OStream&, FixedPointT<8u> const&)@plt>
    0x1ffc8ae: lea    rsi,[r14+0x28]
    0x1ffc8b2: mov    rdi,rbx
    0x1ffc8b5: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x1ffc8ba: lea    rsi,[r14+0x48]
    0x1ffc8be: mov    rdi,rbx
    0x1ffc8c1: call   1facea0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffc8c6: lea    rdi,[r14+0x30]
    0x1ffc8ca: call   1f94420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x1ffc8cf: mov    r15,rax
    0x1ffc8d2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffc8d7: mov    rdi,rbx
    0x1ffc8da: mov    rsi,r15
    0x1ffc8dd: mov    rdx,rax
    0x1ffc8e0: call   1f26860 <bool Serialization::WriteIndexHashArray<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::OStream&, int const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x1ffc8e5: lea    rdi,[r14+0x78]
    0x1ffc8e9: call   1ed1890 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x1ffc8ee: mov    r15,rax
    0x1ffc8f1: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffc8f6: mov    rdi,rbx
    0x1ffc8f9: mov    rsi,r15
    0x1ffc8fc: mov    rdx,rax
    0x1ffc8ff: call   1e4f9e0 <bool Serialization::WriteIndexHashArray<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::OStream&, bool const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x1ffc904: lea    rdi,[r14+0x90]
    0x1ffc90b: call   1ed1890 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x1ffc910: mov    r15,rax
    0x1ffc913: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1ffc918: mov    rdi,rbx
    0x1ffc91b: mov    rsi,r15
    0x1ffc91e: mov    rdx,rax
    0x1ffc921: call   1e4f9e0 <bool Serialization::WriteIndexHashArray<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::OStream&, bool const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x1ffc926: lea    rdi,[r14+0x60]
    0x1ffc92a: call   1f94420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x1ffc92f: mov    r15,rax
    0x1ffc932: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1ffc937: mov    rdi,rbx
    0x1ffc93a: mov    rsi,r15
    0x1ffc93d: mov    rdx,rax
    0x1ffc940: call   1e7e440 <bool Serialization::WriteIndexHashArray<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::OStream&, int const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x1ffc945: lea    rsi,[r14+0xa8]
    0x1ffc94c: mov    rdi,rbx
    0x1ffc94f: call   1f52010 <Serialization::OStream& Serialization::operator<< <GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffc954: lea    rsi,[r14+0xc0]
    0x1ffc95b: mov    rdi,rbx
    0x1ffc95e: call   1e9dec0 <Serialization::OStream& Serialization::operator<< <int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions>(Serialization::OStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> const&)@plt>
    0x1ffc963: add    rsp,0x10
    0x1ffc967: pop    rbx
    0x1ffc968: pop    r14
    0x1ffc96a: pop    r15
    0x1ffc96c: ret
    */
    throw "TODO: reconstruct 0x1ffc7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityTradeInfo
// XP2 pending 0x2003920
GameCore::AI::CityTradeInfo::~CityTradeInfo() {
    /* XP2 assembly
    0x2003920: push   rbx
    0x2003921: mov    rbx,rdi
    0x2003924: lea    rdi,[rbx+0x30]
    0x2003928: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x200392d: add    rbx,0x10
    0x2003931: mov    rdi,rbx
    0x2003934: pop    rbx
    0x2003935: jmp    1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2003920";
}
// XP2 pending 0x2003a70
GameCore::AI::CityTradeInfo & GameCore::AI::CityTradeInfo::operator=(GameCore::AI::CityTradeInfo &&) {
    /* XP2 assembly
    0x2003a70: push   r14
    0x2003a72: push   rbx
    0x2003a73: push   rax
    0x2003a74: mov    rbx,rsi
    0x2003a77: mov    r14,rdi
    0x2003a7a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2003a7f: lea    rdi,[r14+0x8]
    0x2003a83: lea    rsi,[rbx+0x8]
    0x2003a87: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2003a8c: lea    rdi,[r14+0x10]
    0x2003a90: lea    rsi,[rbx+0x10]
    0x2003a94: call   1f8e360 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    0x2003a99: lea    rdi,[r14+0x30]
    0x2003a9d: lea    rsi,[rbx+0x30]
    0x2003aa1: call   1f8e360 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    0x2003aa6: mov    rax,QWORD PTR [rbx+0x50]
    0x2003aaa: mov    QWORD PTR [r14+0x50],rax
    0x2003aae: lea    rdi,[r14+0x58]
    0x2003ab2: add    rbx,0x58
    0x2003ab6: mov    rsi,rbx
    0x2003ab9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2003abe: mov    rax,r14
    0x2003ac1: add    rsp,0x8
    0x2003ac5: pop    rbx
    0x2003ac6: pop    r14
    0x2003ac8: ret
    */
    throw "TODO: reconstruct 0x2003a70";
}
// XP2 pending 0x21b1330
GameCore::AI::CityTradeInfo & GameCore::AI::CityTradeInfo::operator=(const GameCore::AI::CityTradeInfo &) {
    /* XP2 assembly
    0x21b1330: push   r14
    0x21b1332: push   rbx
    0x21b1333: push   rax
    0x21b1334: mov    rbx,rsi
    0x21b1337: mov    r14,rdi
    0x21b133a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x21b133f: lea    rdi,[r14+0x8]
    0x21b1343: lea    rsi,[rbx+0x8]
    0x21b1347: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x21b134c: lea    rdi,[r14+0x10]
    0x21b1350: lea    rsi,[rbx+0x10]
    0x21b1354: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x21b1359: lea    rdi,[r14+0x30]
    0x21b135d: lea    rsi,[rbx+0x30]
    0x21b1361: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x21b1366: mov    rax,QWORD PTR [rbx+0x50]
    0x21b136a: mov    QWORD PTR [r14+0x50],rax
    0x21b136e: lea    rdi,[r14+0x58]
    0x21b1372: add    rbx,0x58
    0x21b1376: mov    rsi,rbx
    0x21b1379: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21b137e: mov    rax,r14
    0x21b1381: add    rsp,0x8
    0x21b1385: pop    rbx
    0x21b1386: pop    r14
    0x21b1388: ret
    */
    throw "TODO: reconstruct 0x21b1330";
}
// XP2 pending 0x20038b0
GameCore::AI::CityTradeInfo::CityTradeInfo() {
    /* XP2 assembly
    0x20038b0: push   r15
    0x20038b2: push   r14
    0x20038b4: push   rbx
    0x20038b5: mov    rbx,rdi
    0x20038b8: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x20038bd: lea    rdi,[rbx+0x8]
    0x20038c1: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x20038c6: lea    r14,[rbx+0x10]
    0x20038ca: mov    rdi,r14
    0x20038cd: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x20038d2: lea    r15,[rbx+0x30]
    0x20038d6: mov    rdi,r15
    0x20038d9: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x20038de: lea    rdi,[rbx+0x58]
    0x20038e2: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x20038e7: mov    rdi,rbx
    0x20038ea: call   1f3d860 <GameCore::AI::CityTradeInfo::Clear()@plt>
    0x20038ef: pop    rbx
    0x20038f0: pop    r14
    0x20038f2: pop    r15
    0x20038f4: ret
    0x20038f5: mov    rbx,rax
    0x20038f8: mov    rdi,r15
    0x20038fb: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2003900: jmp    2003905
    0x2003902: mov    rbx,rax
    0x2003905: mov    rdi,r14
    0x2003908: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x200390d: mov    rdi,rbx
    0x2003910: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20038b0";
}
// XP2 pending 0x1fffbe0
void GameCore::AI::CityTradeInfo::Clear() {
    /* XP2 assembly
    0x1fffbe0: push   rbp
    0x1fffbe1: push   r15
    0x1fffbe3: push   r14
    0x1fffbe5: push   rbx
    0x1fffbe6: sub    rsp,0x18
    0x1fffbea: mov    rbx,rdi
    0x1fffbed: call   1ec5f80 <GameCore::Player::ComponentID::Reset()@plt>
    0x1fffbf2: lea    rdi,[rbx+0x8]
    0x1fffbf6: call   1ec5f80 <GameCore::Player::ComponentID::Reset()@plt>
    0x1fffbfb: lea    r14,[rbx+0x10]
    0x1fffbff: mov    rdi,r14
    0x1fffc02: call   1ec34f0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::clear()@plt>
    0x1fffc07: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1fffc0c: mov    rdi,rax
    0x1fffc0f: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1fffc14: mov    ebp,eax
    0x1fffc16: lea    r15,[rsp+0x10]
    0x1fffc1b: xor    esi,esi
    0x1fffc1d: mov    rdi,r15
    0x1fffc20: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffc25: mov    rdi,r14
    0x1fffc28: mov    esi,ebp
    0x1fffc2a: mov    rdx,r15
    0x1fffc2d: call   1e699c0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::resize(unsigned int, FixedPointT<8u> const&)@plt>
    0x1fffc32: lea    rbp,[rbx+0x30]
    0x1fffc36: mov    rdi,rbp
    0x1fffc39: call   1ec34f0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::clear()@plt>
    0x1fffc3e: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1fffc43: mov    rdi,rax
    0x1fffc46: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1fffc4b: mov    r14d,eax
    0x1fffc4e: lea    r15,[rsp+0x8]
    0x1fffc53: xor    esi,esi
    0x1fffc55: mov    rdi,r15
    0x1fffc58: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffc5d: mov    rdi,rbp
    0x1fffc60: mov    esi,r14d
    0x1fffc63: mov    rdx,r15
    0x1fffc66: call   1e699c0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::resize(unsigned int, FixedPointT<8u> const&)@plt>
    0x1fffc6b: mov    QWORD PTR [rbx+0x50],0xffffffffffffffff
    0x1fffc73: add    rbx,0x58
    0x1fffc77: xor    esi,esi
    0x1fffc79: mov    rdi,rbx
    0x1fffc7c: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x1fffc81: add    rsp,0x18
    0x1fffc85: pop    rbx
    0x1fffc86: pop    r14
    0x1fffc88: pop    r15
    0x1fffc8a: pop    rbp
    0x1fffc8b: ret
    */
    throw "TODO: reconstruct 0x1fffbe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CivKnowledge
// XP2 pending 0x21b0ed0
GameCore::AI::CivKnowledge & GameCore::AI::CivKnowledge::operator=(const GameCore::AI::CivKnowledge &) {
    /* XP2 assembly
    0x21b0ed0: push   r15
    0x21b0ed2: push   r14
    0x21b0ed4: push   r13
    0x21b0ed6: push   r12
    0x21b0ed8: push   rbx
    0x21b0ed9: mov    r15,rsi
    0x21b0edc: mov    r14,rdi
    0x21b0edf: call   1eafe20 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b0ee4: lea    r12,[r14+0x18]
    0x21b0ee8: lea    rbx,[r15+0x18]
    0x21b0eec: mov    r13d,0x40
    0x21b0ef2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b0f00: mov    rdi,r12
    0x21b0f03: mov    rsi,rbx
    0x21b0f06: call   1ea12c0 <GameCore::AI::ArmyKnowledge::operator=(GameCore::AI::ArmyKnowledge const&)@plt>
    0x21b0f0b: add    r12,0x18
    0x21b0f0f: add    rbx,0x18
    0x21b0f13: add    r13,0xffffffffffffffff
    0x21b0f17: jne    21b0f00
    0x21b0f19: lea    rdi,[r14+0x618]
    0x21b0f20: lea    rsi,[r15+0x618]
    0x21b0f27: call   1f61190 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> const&)@plt>
    0x21b0f2c: lea    rdi,[r14+0x638]
    0x21b0f33: lea    rsi,[r15+0x638]
    0x21b0f3a: call   1e7d6b0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b0f3f: lea    rdi,[r14+0x650]
    0x21b0f46: lea    rsi,[r15+0x650]
    0x21b0f4d: call   1e3f120 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b0f52: lea    rdi,[r14+0x668]
    0x21b0f59: lea    rsi,[r15+0x668]
    0x21b0f60: call   1e2ffa0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b0f65: lea    rdi,[r14+0x680]
    0x21b0f6c: lea    rsi,[r15+0x680]
    0x21b0f73: call   1ed9710 <GameCore::AI::TradeKnowledge::operator=(GameCore::AI::TradeKnowledge const&)@plt>
    0x21b0f78: mov    eax,DWORD PTR [r15+0x6e8]
    0x21b0f7f: mov    DWORD PTR [r14+0x6e8],eax
    0x21b0f86: lea    rdi,[r14+0x6f0]
    0x21b0f8d: lea    rsi,[r15+0x6f0]
    0x21b0f94: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b0f99: lea    rdi,[r14+0x708]
    0x21b0fa0: add    r15,0x708
    0x21b0fa7: mov    rsi,r15
    0x21b0faa: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21b0faf: mov    rax,r14
    0x21b0fb2: pop    rbx
    0x21b0fb3: pop    r12
    0x21b0fb5: pop    r13
    0x21b0fb7: pop    r14
    0x21b0fb9: pop    r15
    0x21b0fbb: ret
    */
    throw "TODO: reconstruct 0x21b0ed0";
}
// XP2 pending 0x2000370
GameCore::AI::CivKnowledge::CivKnowledge() {
    /* XP2 assembly
    0x2000370: push   rbp
    0x2000371: push   r15
    0x2000373: push   r14
    0x2000375: push   r13
    0x2000377: push   r12
    0x2000379: push   rbx
    0x200037a: sub    rsp,0x18
    0x200037e: mov    rbx,rdi
    0x2000381: call   1f58310 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2000386: lea    r14,[rbx+0x18]
    0x200038a: xor    ebp,ebp
    0x200038c: nop    DWORD PTR [rax+0x0]
    0x2000390: lea    rdi,[r14+rbp*1]
    0x2000394: call   1f8f1f0 <GameCore::AI::ArmyKnowledge::ArmyKnowledge()@plt>
    0x2000399: add    rbp,0x18
    0x200039d: cmp    rbp,0x600
    0x20003a4: jne    2000390
    0x20003a6: lea    r15,[rbx+0x618]
    0x20003ad: mov    rdi,r15
    0x20003b0: call   1fb8420 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::IndexList()@plt>
    0x20003b5: lea    r14,[rbx+0x638]
    0x20003bc: mov    rdi,r14
    0x20003bf: call   1f1ab70 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20003c4: lea    rbp,[rbx+0x650]
    0x20003cb: mov    rdi,rbp
    0x20003ce: mov    QWORD PTR [rsp+0x10],r14
    0x20003d3: call   1eac740 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20003d8: lea    r13,[rbx+0x668]
    0x20003df: mov    rdi,r13
    0x20003e2: mov    QWORD PTR [rsp+0x8],rbp
    0x20003e7: call   1e5c260 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20003ec: lea    r14,[rbx+0x680]
    0x20003f3: mov    rdi,r14
    0x20003f6: call   1fa5800 <GameCore::AI::TradeKnowledge::TradeKnowledge()@plt>
    0x20003fb: mov    DWORD PTR [rbx+0x6e8],0xffffffff
    0x2000405: lea    r12,[rbx+0x6f0]
    0x200040c: mov    rdi,r12
    0x200040f: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2000414: lea    rdi,[rbx+0x708]
    0x200041b: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2000420: add    rsp,0x18
    0x2000424: pop    rbx
    0x2000425: pop    r12
    0x2000427: pop    r13
    0x2000429: pop    r14
    0x200042b: pop    r15
    0x200042d: pop    rbp
    0x200042e: ret
    0x200042f: mov    QWORD PTR [rsp],r15
    0x2000433: mov    r15,rax
    0x2000436: mov    rdi,r12
    0x2000439: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200043e: jmp    2000447
    0x2000440: mov    QWORD PTR [rsp],r15
    0x2000444: mov    r15,rax
    0x2000447: mov    rdi,r14
    0x200044a: call   1f30b00 <GameCore::AI::TradeKnowledge::~TradeKnowledge()@plt>
    0x200044f: jmp    2000458
    0x2000451: mov    QWORD PTR [rsp],r15
    0x2000455: mov    r15,rax
    0x2000458: mov    rdi,r13
    0x200045b: call   1f857b0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000460: jmp    2000469
    0x2000462: mov    QWORD PTR [rsp],r15
    0x2000466: mov    r15,rax
    0x2000469: mov    rdi,QWORD PTR [rsp+0x8]
    0x200046e: call   1e1a6d0 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000473: jmp    200047c
    0x2000475: mov    QWORD PTR [rsp],r15
    0x2000479: mov    r15,rax
    0x200047c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2000481: call   1e15db0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000486: mov    rdi,QWORD PTR [rsp]
    0x200048a: call   1eb5ab0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::~IndexList()@plt>
    0x200048f: mov    ebp,0x600
    0x2000494: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20004a0: lea    rdi,[rbx+rbp*1]
    0x20004a4: call   1f7c330 <GameCore::AI::ArmyKnowledge::~ArmyKnowledge()@plt>
    0x20004a9: add    rbp,0xffffffffffffffe8
    0x20004ad: jne    20004a0
    0x20004af: jmp    20004df
    0x20004b1: mov    QWORD PTR [rsp],r15
    0x20004b5: mov    r15,rax
    0x20004b8: jmp    2000486
    0x20004ba: mov    r15,rax
    0x20004bd: jmp    200048f
    0x20004bf: mov    r15,rax
    0x20004c2: test   rbp,rbp
    0x20004c5: je     20004df
    0x20004c7: nop    WORD PTR [rax+rax*1+0x0]
    0x20004d0: lea    rdi,[rbx+rbp*1]
    0x20004d4: call   1f7c330 <GameCore::AI::ArmyKnowledge::~ArmyKnowledge()@plt>
    0x20004d9: add    rbp,0xffffffffffffffe8
    0x20004dd: jne    20004d0
    0x20004df: mov    rdi,rbx
    0x20004e2: call   1e9e480 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20004e7: mov    rdi,r15
    0x20004ea: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2000370";
}
// XP2 pending 0x20004f0
GameCore::AI::CivKnowledge::~CivKnowledge() {
    /* XP2 assembly
    0x20004f0: push   r15
    0x20004f2: push   r14
    0x20004f4: push   rbx
    0x20004f5: mov    r15,rdi
    0x20004f8: call   1fa4a00 <GameCore::AI::CivKnowledge::Uninitialize()@plt>
    0x20004fd: lea    rdi,[r15+0x708]
    0x2000504: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000509: lea    rdi,[r15+0x6f0]
    0x2000510: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000515: lea    rdi,[r15+0x680]
    0x200051c: call   1f30b00 <GameCore::AI::TradeKnowledge::~TradeKnowledge()@plt>
    0x2000521: lea    rdi,[r15+0x668]
    0x2000528: call   1f857b0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200052d: lea    rdi,[r15+0x650]
    0x2000534: call   1e1a6d0 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000539: lea    rdi,[r15+0x638]
    0x2000540: call   1e15db0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000545: lea    rdi,[r15+0x618]
    0x200054c: call   1eb5ab0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::~IndexList()@plt>
    0x2000551: mov    r14d,0x600
    0x2000557: nop    WORD PTR [rax+rax*1+0x0]
    0x2000560: lea    rdi,[r15+r14*1]
    0x2000564: call   1f7c330 <GameCore::AI::ArmyKnowledge::~ArmyKnowledge()@plt>
    0x2000569: add    r14,0xffffffffffffffe8
    0x200056d: jne    2000560
    0x200056f: mov    rdi,r15
    0x2000572: pop    rbx
    0x2000573: pop    r14
    0x2000575: pop    r15
    0x2000577: jmp    1e9e480 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200057c: mov    r14,rax
    0x200057f: lea    rdi,[r15+0x708]
    0x2000586: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200058b: lea    rdi,[r15+0x6f0]
    0x2000592: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2000597: lea    rdi,[r15+0x680]
    0x200059e: call   1f30b00 <GameCore::AI::TradeKnowledge::~TradeKnowledge()@plt>
    0x20005a3: lea    rdi,[r15+0x668]
    0x20005aa: call   1f857b0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20005af: lea    rdi,[r15+0x650]
    0x20005b6: call   1e1a6d0 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20005bb: lea    rdi,[r15+0x638]
    0x20005c2: call   1e15db0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20005c7: lea    rdi,[r15+0x618]
    0x20005ce: call   1eb5ab0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::~IndexList()@plt>
    0x20005d3: mov    ebx,0x600
    0x20005d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20005e0: lea    rdi,[r15+rbx*1]
    0x20005e4: call   1f7c330 <GameCore::AI::ArmyKnowledge::~ArmyKnowledge()@plt>
    0x20005e9: add    rbx,0xffffffffffffffe8
    0x20005ed: jne    20005e0
    0x20005ef: mov    rdi,r15
    0x20005f2: call   1e9e480 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20005f7: mov    rdi,r14
    0x20005fa: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x20004f0";
}
// XP2 pending 0x20006c0
void GameCore::AI::CivKnowledge::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x20006c0: push   rbp
    0x20006c1: push   r15
    0x20006c3: push   r14
    0x20006c5: push   rbx
    0x20006c6: sub    rsp,0x18
    0x20006ca: mov    rbx,rsi
    0x20006cd: mov    r14,rdi
    0x20006d0: mov    rdi,rbx
    0x20006d3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20006d8: mov    DWORD PTR [r14+0x6e8],eax
    0x20006df: mov    rdi,rbx
    0x20006e2: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x20006e7: test   al,al
    0x20006e9: je     200082d
    0x20006ef: mov    esi,0x14
    0x20006f4: mov    rdi,r14
    0x20006f7: call   1ed5330 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20006fc: lea    rbx,[r14+0x650]
    0x2000703: mov    esi,0x40
    0x2000708: mov    rdi,rbx
    0x200070b: call   1f79a10 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2000710: lea    rdi,[r14+0x668]
    0x2000717: mov    esi,0x40
    0x200071c: call   1fb4a70 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2000721: movsxd rsi,DWORD PTR [r14+0x6e8]
    0x2000728: mov    rdi,rbx
    0x200072b: call   1fa9130 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000730: mov    esi,DWORD PTR [r14+0x6e8]
    0x2000737: mov    rdi,rax
    0x200073a: call   1fa4d00 <GameCore::AI::PlayerKnowledge::Initialize(GameCore::PlayerTypes)@plt>
    0x200073f: lea    rdi,[r14+0x680]
    0x2000746: mov    esi,DWORD PTR [r14+0x6e8]
    0x200074d: call   1efb6c0 <GameCore::AI::TradeKnowledge::Initialize(GameCore::PlayerTypes)@plt>
    0x2000752: lea    rdi,[r14+0x618]
    0x2000759: mov    DWORD PTR [rsp+0x4],0x0
    0x2000761: lea    rsi,[rsp+0x4]
    0x2000766: call   1f7abe0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::Reset(int const&)@plt>
    0x200076b: lea    rbx,[r14+0x6f0]
    0x2000772: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2000777: mov    rdi,rax
    0x200077a: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x200077f: mov    ebp,eax
    0x2000781: lea    r15,[rsp+0x10]
    0x2000786: xor    esi,esi
    0x2000788: mov    rdi,r15
    0x200078b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000790: mov    rdi,rbx
    0x2000793: mov    esi,ebp
    0x2000795: mov    rdx,r15
    0x2000798: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x200079d: lea    rbx,[r14+0x708]
    0x20007a4: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20007a9: mov    rdi,rax
    0x20007ac: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x20007b1: mov    ebp,eax
    0x20007b3: lea    r15,[rsp+0x8]
    0x20007b8: xor    esi,esi
    0x20007ba: mov    rdi,r15
    0x20007bd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20007c2: mov    rdi,rbx
    0x20007c5: mov    esi,ebp
    0x20007c7: mov    rdx,r15
    0x20007ca: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x20007cf: call   1e54210 <GameCore::AI::CivKnowledge::InitLogging()@plt>
    0x20007d4: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x20007d9: test   rax,rax
    0x20007dc: je     200082d
    0x20007de: mov    rdi,rax
    0x20007e1: call   1f4f660 <GameCore::Configuration::Game::Instance::GetParticipantsIDs() const@plt>
    0x20007e6: mov    rbp,rax
    0x20007e9: mov    rdi,rbp
    0x20007ec: call   1ed57f0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20007f1: mov    rbx,rax
    0x20007f4: mov    rdi,rbp
    0x20007f7: call   1f6e4f0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20007fc: mov    r15,rax
    0x20007ff: cmp    rbx,r15
    0x2000802: je     200082d
    0x2000804: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000810: movsxd rax,DWORD PTR [rbx]
    0x2000813: lea    rax,[rax+rax*2]
    0x2000817: lea    rdi,[r14+rax*8]
    0x200081b: add    rdi,0x18
    0x200081f: call   1f0f860 <GameCore::AI::ArmyKnowledge::Initialize()@plt>
    0x2000824: add    rbx,0x4
    0x2000828: cmp    r15,rbx
    0x200082b: jne    2000810
    0x200082d: add    rsp,0x18
    0x2000831: pop    rbx
    0x2000832: pop    r14
    0x2000834: pop    r15
    0x2000836: pop    rbp
    0x2000837: ret
    */
    throw "TODO: reconstruct 0x20006c0";
}
// XP2 pending 0x2000600
void GameCore::AI::CivKnowledge::Uninitialize() {
    /* XP2 assembly
    0x2000600: push   r15
    0x2000602: push   r14
    0x2000604: push   rbx
    0x2000605: mov    r14,rdi
    0x2000608: mov    DWORD PTR [r14+0x6e8],0xffffffff
    0x2000613: call   1e81690 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::deallocate()@plt>
    0x2000618: lea    rdi,[r14+0x6f0]
    0x200061f: call   1f3be70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::deallocate()@plt>
    0x2000624: lea    rdi,[r14+0x708]
    0x200062b: call   1f3be70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::deallocate()@plt>
    0x2000630: lea    rdi,[r14+0x638]
    0x2000637: call   1e43900 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::deallocate()@plt>
    0x200063c: lea    rdi,[r14+0x650]
    0x2000643: call   1eadb60 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2000648: lea    rdi,[r14+0x668]
    0x200064f: call   1f848f0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2000654: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2000659: test   rax,rax
    0x200065c: je     20006ad
    0x200065e: mov    rdi,rax
    0x2000661: call   1f4f660 <GameCore::Configuration::Game::Instance::GetParticipantsIDs() const@plt>
    0x2000666: mov    r15,rax
    0x2000669: mov    rdi,r15
    0x200066c: call   1ed57f0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2000671: mov    rbx,rax
    0x2000674: mov    rdi,r15
    0x2000677: call   1f6e4f0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x200067c: mov    r15,rax
    0x200067f: cmp    rbx,r15
    0x2000682: je     20006ad
    0x2000684: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000690: movsxd rax,DWORD PTR [rbx]
    0x2000693: lea    rax,[rax+rax*2]
    0x2000697: lea    rdi,[r14+rax*8]
    0x200069b: add    rdi,0x18
    0x200069f: call   1e1bab0 <GameCore::AI::ArmyKnowledge::Uninitialize()@plt>
    0x20006a4: add    rbx,0x4
    0x20006a8: cmp    r15,rbx
    0x20006ab: jne    2000690
    0x20006ad: pop    rbx
    0x20006ae: pop    r14
    0x20006b0: pop    r15
    0x20006b2: ret
    */
    throw "TODO: reconstruct 0x2000600";
}
// XP2 pending 0x2000840
void GameCore::AI::CivKnowledge::InitLogging() {
    /* XP2 assembly
    0x2000840: push   r14
    0x2000842: push   rbx
    0x2000843: push   rax
    0x2000844: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2000849: mov    rbx,QWORD PTR [rax]
    0x200084c: lea    rdx,[rip+0xdfd655]        # 2dfdea8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x378>
    0x2000853: lea    r8,[rip+0xdfd564]        # 2dfddbe <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x28e>
    0x200085a: mov    esi,0x17115e42
    0x200085f: xor    ecx,ecx
    0x2000861: mov    rdi,rax
    0x2000864: call   QWORD PTR [rbx+0x40]
    0x2000867: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200086c: mov    rbx,rax
    0x200086f: mov    rax,QWORD PTR [rbx]
    0x2000872: mov    r14,QWORD PTR [rax+0x28]
    0x2000876: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200087b: mov    rcx,QWORD PTR [rax]
    0x200087e: mov    esi,0x10b39140
    0x2000883: mov    rdi,rax
    0x2000886: call   QWORD PTR [rcx+0x20]
    0x2000889: movzx  edx,al
    0x200088c: mov    esi,0x17115e42
    0x2000891: mov    rdi,rbx
    0x2000894: mov    rax,r14
    0x2000897: add    rsp,0x8
    0x200089b: pop    rbx
    0x200089c: pop    r14
    0x200089e: jmp    rax
    */
    throw "TODO: reconstruct 0x2000840";
}
// XP2 pending 0x1fe5710
uint GameCore::AI::CivKnowledge::NumKnownCities() const {
    /* XP2 assembly
    0x1fe5710: jmp    1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x1fe5710";
}
// XP2 pending 0x2167550
const GameCore::AI::CityKnowledge & GameCore::AI::CivKnowledge::GetKnownCity(uint i) const {
    /* XP2 assembly
    0x2167550: mov    esi,esi
    0x2167552: jmp    1f725a0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    */
    throw "TODO: reconstruct 0x2167550";
}
// XP2 pending 0x20008a0
const GameCore::AI::CityKnowledge * GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID id) const {
    /* XP2 assembly
    0x20008a0: push   r15
    0x20008a2: push   r14
    0x20008a4: push   r12
    0x20008a6: push   rbx
    0x20008a7: push   rax
    0x20008a8: mov    r12,rsi
    0x20008ab: mov    r14,rdi
    0x20008ae: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20008b3: mov    rbx,rax
    0x20008b6: mov    rdi,r14
    0x20008b9: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20008be: mov    r15,rax
    0x20008c1: mov    rdi,rsp
    0x20008c4: mov    rsi,r12
    0x20008c7: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x20008cc: cmp    rbx,r15
    0x20008cf: je     20008fb
    0x20008d1: mov    r12,rsp
    0x20008d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20008e0: mov    rdi,r12
    0x20008e3: mov    rsi,rbx
    0x20008e6: call   20023b0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const::$_2::operator()(GameCore::AI::CityKnowledge const&) const>
    0x20008eb: test   al,al
    0x20008ed: jne    20008fb
    0x20008ef: add    rbx,0xe0
    0x20008f6: cmp    r15,rbx
    0x20008f9: jne    20008e0
    0x20008fb: mov    rdi,r14
    0x20008fe: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2000903: xor    ecx,ecx
    0x2000905: cmp    rbx,rax
    0x2000908: cmovne rcx,rbx
    0x200090c: mov    rax,rcx
    0x200090f: add    rsp,0x8
    0x2000913: pop    rbx
    0x2000914: pop    r12
    0x2000916: pop    r14
    0x2000918: pop    r15
    0x200091a: ret
    */
    throw "TODO: reconstruct 0x20008a0";
}
// XP2 pending 0x20039c0
const GameCore::AI::CivKnowledge::CityKnowledgeList & GameCore::AI::CivKnowledge::GetKnownCities() const {
    /* XP2 assembly
    0x20039c0: mov    rax,rdi
    0x20039c3: ret
    */
    throw "TODO: reconstruct 0x20039c0";
}
// XP2 pending 0x2000920
void GameCore::AI::CivKnowledge::IncrementTurn() {
    /* XP2 assembly
    0x2000920: push   rbp
    0x2000921: push   r15
    0x2000923: push   r14
    0x2000925: push   r13
    0x2000927: push   r12
    0x2000929: push   rbx
    0x200092a: sub    rsp,0x68
    0x200092e: mov    r13,rdi
    0x2000931: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000936: mov    rbx,rax
    0x2000939: jmp    200094f
    0x200093b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2000940: mov    rdi,rbx
    0x2000943: call   1e35da0 <GameCore::AI::CityKnowledge::IncrementTurn()@plt>
    0x2000948: add    rbx,0xe0
    0x200094f: mov    rdi,r13
    0x2000952: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000957: cmp    rbx,rax
    0x200095a: jne    2000940
    0x200095c: lea    rbx,[r13+0x18]
    0x2000960: mov    ebp,0x600
    0x2000965: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000970: mov    rdi,rbx
    0x2000973: call   1f05c60 <GameCore::AI::ArmyKnowledge::IncrementTurn()@plt>
    0x2000978: add    rbx,0x18
    0x200097c: add    rbp,0xffffffffffffffe8
    0x2000980: jne    2000970
    0x2000982: lea    rbp,[r13+0x650]
    0x2000989: mov    rdi,rbp
    0x200098c: call   1f29d00 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000991: mov    rbx,rax
    0x2000994: mov    rdi,rbp
    0x2000997: call   1e48d40 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x200099c: mov    rbp,rax
    0x200099f: cmp    rbx,rbp
    0x20009a2: je     20009c1
    0x20009a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20009b0: mov    rdi,rbx
    0x20009b3: call   1f63150 <GameCore::AI::PlayerKnowledge::Update()@plt>
    0x20009b8: add    rbx,0x8
    0x20009bc: cmp    rbp,rbx
    0x20009bf: jne    20009b0
    0x20009c1: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x20009c6: mov    r14,rax
    0x20009c9: lea    rbx,[r13+0x668]
    0x20009d0: mov    rdi,rbx
    0x20009d3: call   1f4d120 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20009d8: mov    rbp,rax
    0x20009db: mov    rdi,rbx
    0x20009de: call   1ec0dc0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20009e3: mov    r15,rax
    0x20009e6: cmp    rbp,r15
    0x20009e9: je     2000a2d
    0x20009eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20009f0: mov    rdi,rbp
    0x20009f3: call   1e00b60 <GameCore::AI::WarKnowledge::Opponent() const@plt>
    0x20009f8: cmp    eax,0xffffffff
    0x20009fb: je     2000a24
    0x20009fd: mov    ebx,DWORD PTR [r13+0x6e8]
    0x2000a04: mov    rdi,rbp
    0x2000a07: call   1e00b60 <GameCore::AI::WarKnowledge::Opponent() const@plt>
    0x2000a0c: mov    rdi,r14
    0x2000a0f: mov    esi,ebx
    0x2000a11: mov    edx,eax
    0x2000a13: call   1e886d0 <GameCore::Game::DiplomaticRelations::IsAtWar(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2000a18: test   al,al
    0x2000a1a: jne    2000a24
    0x2000a1c: mov    rdi,rbp
    0x2000a1f: call   1f84930 <GameCore::AI::WarKnowledge::DecayScore()@plt>
    0x2000a24: add    rbp,0x10
    0x2000a28: cmp    r15,rbp
    0x2000a2b: jne    20009f0
    0x2000a2d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2000a32: mov    rdi,rax
    0x2000a35: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x2000a3a: mov    r14,rax
    0x2000a3d: mov    edi,DWORD PTR [r13+0x6e8]
    0x2000a44: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2000a49: mov    r15,rax
    0x2000a4c: lea    r12,[r13+0x638]
    0x2000a53: mov    rdi,r12
    0x2000a56: call   1f66730 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000a5b: mov    rbp,rax
    0x2000a5e: jmp    2000a64
    0x2000a60: add    rbp,0x10
    0x2000a64: mov    rdi,r12
    0x2000a67: call   1e068e0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000a6c: cmp    rbp,rax
    0x2000a6f: je     2000acf
    0x2000a71: mov    rdi,r15
    0x2000a74: mov    rsi,rbp
    0x2000a77: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2000a7c: test   al,al
    0x2000a7e: jne    2000a8f
    0x2000a80: mov    rdi,r15
    0x2000a83: mov    rsi,rbp
    0x2000a86: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2000a8b: test   al,al
    0x2000a8d: je     2000a60
    0x2000a8f: mov    rax,QWORD PTR [r14]
    0x2000a92: mov    rdi,r14
    0x2000a95: mov    rsi,rbp
    0x2000a98: call   QWORD PTR [rax+0x78]
    0x2000a9b: test   rax,rax
    0x2000a9e: je     2000abe
    0x2000aa0: mov    rdi,rax
    0x2000aa3: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2000aa8: mov    ebx,eax
    0x2000aaa: mov    rdi,r14
    0x2000aad: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x2000ab2: mov    rdi,rax
    0x2000ab5: call   1e0c1c0 <GameCore::Map::Improvement::Builder::GetBarbarianCampImprovement() const@plt>
    0x2000aba: cmp    ebx,eax
    0x2000abc: je     2000a60
    0x2000abe: mov    rsi,rbp
    0x2000ac1: lea    rbp,[rbp-0x10]
    0x2000ac5: mov    rdi,r12
    0x2000ac8: call   1efc6d0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::BarbarianKnowledge*)@plt>
    0x2000acd: jmp    2000a60
    0x2000acf: mov    rdi,r13
    0x2000ad2: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000ad7: mov    rbp,rax
    0x2000ada: jmp    2000ae7
    0x2000adc: nop    DWORD PTR [rax+0x0]
    0x2000ae0: add    rbp,0xe0
    0x2000ae7: mov    rdi,r13
    0x2000aea: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000aef: cmp    rbp,rax
    0x2000af2: je     2000b6f
    0x2000af4: mov    rdi,rbp
    0x2000af7: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2000afc: mov    rdi,r15
    0x2000aff: mov    rsi,rax
    0x2000b02: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2000b07: test   al,al
    0x2000b09: jne    2000b22
    0x2000b0b: mov    rdi,rbp
    0x2000b0e: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2000b13: mov    rdi,r15
    0x2000b16: mov    rsi,rax
    0x2000b19: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2000b1e: test   al,al
    0x2000b20: je     2000ae0
    0x2000b22: mov    rax,QWORD PTR [r14]
    0x2000b25: mov    rbx,QWORD PTR [rax+0x78]
    0x2000b29: mov    rdi,rbp
    0x2000b2c: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2000b31: mov    rdi,r14
    0x2000b34: mov    rsi,rax
    0x2000b37: call   rbx
    0x2000b39: mov    rcx,QWORD PTR [rax]
    0x2000b3c: mov    rdi,rax
    0x2000b3f: call   QWORD PTR [rcx+0x38]
    0x2000b42: mov    rdi,rax
    0x2000b45: call   1ebcee0 <GameCore::Map::Plot::CityAttributes::GetPlayer() const@plt>
    0x2000b4a: mov    rdi,rbp
    0x2000b4d: mov    esi,eax
    0x2000b4f: call   1f6eb40 <GameCore::AI::CityKnowledge::OwnedBy(GameCore::PlayerTypes) const@plt>
    0x2000b54: test   al,al
    0x2000b56: jne    2000ae0
    0x2000b58: mov    rsi,rbp
    0x2000b5b: lea    rbp,[rbp-0xe0]
    0x2000b62: mov    rdi,r13
    0x2000b65: call   1ea8780 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::CityKnowledge*)@plt>
    0x2000b6a: jmp    2000ae0
    0x2000b6f: lea    r14,[r13+0x708]
    0x2000b76: mov    rdi,r14
    0x2000b79: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2000b7e: lea    rbp,[r13+0x6f0]
    0x2000b85: mov    rdi,rbp
    0x2000b88: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2000b8d: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2000b92: mov    rdi,rax
    0x2000b95: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2000b9a: mov    ebx,eax
    0x2000b9c: lea    r15,[rsp+0x8]
    0x2000ba1: xor    esi,esi
    0x2000ba3: mov    rdi,r15
    0x2000ba6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000bab: mov    rdi,rbp
    0x2000bae: mov    esi,ebx
    0x2000bb0: mov    rdx,r15
    0x2000bb3: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2000bb8: lea    r15,[rsp+0x8]
    0x2000bbd: xor    esi,esi
    0x2000bbf: mov    rdi,r15
    0x2000bc2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000bc7: mov    rdi,r14
    0x2000bca: mov    esi,ebx
    0x2000bcc: mov    rdx,r15
    0x2000bcf: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2000bd4: mov    rdi,r13
    0x2000bd7: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2000bdc: cmp    eax,0x1
    0x2000bdf: jbe    2000e6b
    0x2000be5: mov    DWORD PTR [rsp],eax
    0x2000be8: mov    DWORD PTR [rsp+0x4],ebx
    0x2000bec: mov    QWORD PTR [rsp+0x40],rbp
    0x2000bf1: mov    QWORD PTR [rsp+0x38],r14
    0x2000bf6: mov    rdi,r13
    0x2000bf9: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000bfe: mov    rbx,rax
    0x2000c01: mov    QWORD PTR [rsp+0x18],r13
    0x2000c06: mov    rdi,r13
    0x2000c09: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000c0e: mov    QWORD PTR [rsp+0x10],rbx
    0x2000c13: cmp    rbx,rax
    0x2000c16: je     2000cc8
    0x2000c1c: mov    eax,DWORD PTR [rsp+0x4]
    0x2000c20: mov    QWORD PTR [rsp+0x28],rax
    0x2000c25: mov    r12,QWORD PTR [rsp+0x28]
    0x2000c2a: nop    WORD PTR [rax+rax*1+0x0]
    0x2000c30: cmp    DWORD PTR [rsp+0x4],0x0
    0x2000c35: lea    rbp,[rsp+0x30]
    0x2000c3a: lea    r14,[rsp+0x8]
    0x2000c3f: je     2000ca4
    0x2000c41: mov    rax,QWORD PTR [rsp+0x10]
    0x2000c46: lea    r15,[rax+0x30]
    0x2000c4a: xor    ebx,ebx
    0x2000c4c: nop    DWORD PTR [rax+0x0]
    0x2000c50: mov    rdi,r15
    0x2000c53: mov    rsi,rbx
    0x2000c56: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000c5b: mov    esi,DWORD PTR [rax]
    0x2000c5d: lea    r13,[rsp+0x60]
    0x2000c62: mov    rdi,r13
    0x2000c65: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000c6a: mov    rdi,rbp
    0x2000c6d: mov    esi,DWORD PTR [rsp]
    0x2000c70: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000c75: mov    rdi,r14
    0x2000c78: mov    rsi,r13
    0x2000c7b: mov    rdx,rbp
    0x2000c7e: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2000c83: mov    rdi,QWORD PTR [rsp+0x40]
    0x2000c88: mov    rsi,rbx
    0x2000c8b: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000c90: mov    rdi,rax
    0x2000c93: mov    rsi,r14
    0x2000c96: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2000c9b: add    rbx,0x1
    0x2000c9f: cmp    r12,rbx
    0x2000ca2: jne    2000c50
    0x2000ca4: mov    rbx,QWORD PTR [rsp+0x10]
    0x2000ca9: add    rbx,0xe0
    0x2000cb0: mov    rdi,QWORD PTR [rsp+0x18]
    0x2000cb5: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000cba: mov    QWORD PTR [rsp+0x10],rbx
    0x2000cbf: cmp    rbx,rax
    0x2000cc2: jne    2000c30
    0x2000cc8: mov    rbx,QWORD PTR [rsp+0x18]
    0x2000ccd: mov    rdi,rbx
    0x2000cd0: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000cd5: mov    rbp,rax
    0x2000cd8: mov    rdi,rbx
    0x2000cdb: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000ce0: mov    QWORD PTR [rsp+0x20],rbp
    0x2000ce5: cmp    rbp,rax
    0x2000ce8: mov    eax,DWORD PTR [rsp+0x4]
    0x2000cec: je     2000df6
    0x2000cf2: add    DWORD PTR [rsp],0xffffffff
    0x2000cf6: mov    ecx,eax
    0x2000cf8: mov    QWORD PTR [rsp+0x28],rcx
    0x2000cfd: lea    r15,[rsp+0x8]
    0x2000d02: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000d10: test   eax,eax
    0x2000d12: lea    rbp,[rsp+0x50]
    0x2000d17: lea    rbx,[rsp+0x48]
    0x2000d1c: lea    r13,[rsp+0x30]
    0x2000d21: je     2000dce
    0x2000d27: mov    rax,QWORD PTR [rsp+0x20]
    0x2000d2c: lea    rax,[rax+0x30]
    0x2000d30: mov    QWORD PTR [rsp+0x10],rax
    0x2000d35: xor    r12d,r12d
    0x2000d38: nop    DWORD PTR [rax+rax*1+0x0]
    0x2000d40: mov    rdi,QWORD PTR [rsp+0x10]
    0x2000d45: mov    rsi,r12
    0x2000d48: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000d4d: mov    esi,DWORD PTR [rax]
    0x2000d4f: mov    r14,r13
    0x2000d52: lea    r13,[rsp+0x58]
    0x2000d57: mov    rdi,r13
    0x2000d5a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000d5f: mov    rdi,QWORD PTR [rsp+0x40]
    0x2000d64: mov    rsi,r12
    0x2000d67: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000d6c: mov    rdi,r15
    0x2000d6f: mov    rsi,r13
    0x2000d72: mov    r13,r14
    0x2000d75: mov    rdx,rax
    0x2000d78: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2000d7d: mov    rdi,rbp
    0x2000d80: mov    rsi,r15
    0x2000d83: mov    rdx,r15
    0x2000d86: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2000d8b: mov    rdi,rbx
    0x2000d8e: mov    esi,DWORD PTR [rsp]
    0x2000d91: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2000d96: mov    rdi,r13
    0x2000d99: mov    rsi,rbp
    0x2000d9c: mov    rdx,rbx
    0x2000d9f: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2000da4: mov    rdi,QWORD PTR [rsp+0x38]
    0x2000da9: mov    rsi,r12
    0x2000dac: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000db1: mov    rdi,rax
    0x2000db4: mov    rsi,r13
    0x2000db7: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2000dbc: mov    rcx,QWORD PTR [rsp+0x28]
    0x2000dc1: add    r12,0x1
    0x2000dc5: cmp    rcx,r12
    0x2000dc8: jne    2000d40
    0x2000dce: mov    rbx,QWORD PTR [rsp+0x20]
    0x2000dd3: add    rbx,0xe0
    0x2000dda: mov    rdi,QWORD PTR [rsp+0x18]
    0x2000ddf: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000de4: mov    QWORD PTR [rsp+0x20],rbx
    0x2000de9: cmp    rbx,rax
    0x2000dec: mov    eax,DWORD PTR [rsp+0x4]
    0x2000df0: jne    2000d10
    0x2000df6: test   eax,eax
    0x2000df8: mov    r13,QWORD PTR [rsp+0x18]
    0x2000dfd: mov    rbp,QWORD PTR [rsp+0x38]
    0x2000e02: je     2000e6b
    0x2000e04: mov    r14d,eax
    0x2000e07: xor    ebx,ebx
    0x2000e09: nop    DWORD PTR [rax+0x0]
    0x2000e10: mov    rdi,rbp
    0x2000e13: mov    rsi,rbx
    0x2000e16: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000e1b: mov    rdi,rax
    0x2000e1e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2000e23: ucomiss xmm0,DWORD PTR [rip+0xdfcd56]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x2000e2a: jb     2000e40
    0x2000e2c: sqrtss xmm0,xmm0
    0x2000e30: jmp    2000e45
    0x2000e32: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000e40: call   1e66db0 <sqrtf@plt>
    0x2000e45: movss  DWORD PTR [rsp],xmm0
    0x2000e4a: mov    rdi,rbp
    0x2000e4d: mov    rsi,rbx
    0x2000e50: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2000e55: mov    rdi,rax
    0x2000e58: movss  xmm0,DWORD PTR [rsp]
    0x2000e5d: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x2000e62: add    rbx,0x1
    0x2000e66: cmp    r14,rbx
    0x2000e69: jne    2000e10
    0x2000e6b: lea    rdi,[r13+0x680]
    0x2000e72: call   1e045e0 <GameCore::AI::TradeKnowledge::IncrementTurn()@plt>
    0x2000e77: mov    rdi,r13
    0x2000e7a: call   1e66500 <GameCore::AI::CivKnowledge::GenerateCalculatedValues()@plt>
    0x2000e7f: add    rsp,0x68
    0x2000e83: pop    rbx
    0x2000e84: pop    r12
    0x2000e86: pop    r13
    0x2000e88: pop    r14
    0x2000e8a: pop    r15
    0x2000e8c: pop    rbp
    0x2000e8d: ret
    */
    throw "TODO: reconstruct 0x2000920";
}
// XP2 pending 0x2000fb0
void GameCore::AI::CivKnowledge::DestroyCity(const GameCore::Player::ComponentID & id) {
    /* XP2 assembly
    0x2000fb0: push   r15
    0x2000fb2: push   r14
    0x2000fb4: push   r12
    0x2000fb6: push   rbx
    0x2000fb7: push   rax
    0x2000fb8: mov    r12,rsi
    0x2000fbb: mov    r14,rdi
    0x2000fbe: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2000fc3: mov    rbx,rax
    0x2000fc6: mov    rdi,r14
    0x2000fc9: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2000fce: mov    r15,rax
    0x2000fd1: mov    QWORD PTR [rsp],r12
    0x2000fd5: cmp    rbx,r15
    0x2000fd8: je     2000ffb
    0x2000fda: mov    r12,rsp
    0x2000fdd: nop    DWORD PTR [rax]
    0x2000fe0: mov    rdi,r12
    0x2000fe3: mov    rsi,rbx
    0x2000fe6: call   20023e0 <GameCore::AI::CivKnowledge::DestroyCity(GameCore::Player::ComponentID const&)::$_3::operator()(GameCore::AI::CityKnowledge const&) const>
    0x2000feb: test   al,al
    0x2000fed: jne    2000ffb
    0x2000fef: add    rbx,0xe0
    0x2000ff6: cmp    r15,rbx
    0x2000ff9: jne    2000fe0
    0x2000ffb: mov    rdi,r14
    0x2000ffe: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001003: cmp    rbx,rax
    0x2001006: je     200101e
    0x2001008: mov    rdi,r14
    0x200100b: mov    rsi,rbx
    0x200100e: add    rsp,0x8
    0x2001012: pop    rbx
    0x2001013: pop    r12
    0x2001015: pop    r14
    0x2001017: pop    r15
    0x2001019: jmp    1ea8780 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::CityKnowledge*)@plt>
    0x200101e: add    rsp,0x8
    0x2001022: pop    rbx
    0x2001023: pop    r12
    0x2001025: pop    r14
    0x2001027: pop    r15
    0x2001029: ret
    */
    throw "TODO: reconstruct 0x2000fb0";
}
// XP2 pending 0x2001030
void GameCore::AI::CivKnowledge::UpdateCity(const GameCore::Player::ComponentID & id) {
    /* XP2 assembly
    0x2001030: push   r15
    0x2001032: push   r14
    0x2001034: push   r13
    0x2001036: push   r12
    0x2001038: push   rbx
    0x2001039: sub    rsp,0xf0
    0x2001040: mov    r15,rdi
    0x2001043: mov    rdi,rsi
    0x2001046: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x200104b: mov    r14,rax
    0x200104e: test   r14,r14
    0x2001051: je     2001107
    0x2001057: mov    rdi,r14
    0x200105a: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x200105f: lea    r13,[rsp+0x8]
    0x2001064: mov    rdi,r13
    0x2001067: mov    rsi,rax
    0x200106a: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x200106f: mov    rdi,r15
    0x2001072: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2001077: mov    rbx,rax
    0x200107a: mov    rdi,r15
    0x200107d: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001082: mov    r12,rax
    0x2001085: mov    QWORD PTR [rsp+0x10],r13
    0x200108a: cmp    rbx,r12
    0x200108d: je     20010bb
    0x200108f: lea    r13,[rsp+0x10]
    0x2001094: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20010a0: mov    rdi,r13
    0x20010a3: mov    rsi,rbx
    0x20010a6: call   20023f0 <GameCore::AI::CivKnowledge::UpdateCity(GameCore::Player::ComponentID const&)::$_4::operator()(GameCore::AI::CityKnowledge const&) const>
    0x20010ab: test   al,al
    0x20010ad: jne    20010bb
    0x20010af: add    rbx,0xe0
    0x20010b6: cmp    r12,rbx
    0x20010b9: jne    20010a0
    0x20010bb: mov    rdi,r15
    0x20010be: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20010c3: cmp    rbx,rax
    0x20010c6: jne    20010fc
    0x20010c8: lea    rbx,[rsp+0x10]
    0x20010cd: lea    rsi,[rsp+0x8]
    0x20010d2: mov    rdi,rbx
    0x20010d5: call   1f401d0 <GameCore::AI::CityKnowledge::CityKnowledge(GameCore::Player::CityID const&)@plt>
    0x20010da: mov    rdi,r15
    0x20010dd: mov    rsi,rbx
    0x20010e0: call   1ecd6e0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CityKnowledge&&)@plt>
    0x20010e5: mov    rdi,r15
    0x20010e8: mov    esi,eax
    0x20010ea: call   1ea0a20 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::get_iterator(unsigned int) const@plt>
    0x20010ef: mov    rbx,rax
    0x20010f2: lea    rdi,[rsp+0x10]
    0x20010f7: call   1f97970 <GameCore::AI::CityKnowledge::~CityKnowledge()@plt>
    0x20010fc: mov    rdi,rbx
    0x20010ff: mov    rsi,r14
    0x2001102: call   1e27af0 <GameCore::AI::CityKnowledge::Update(GameCore::District::Instance const&)@plt>
    0x2001107: add    rsp,0xf0
    0x200110e: pop    rbx
    0x200110f: pop    r12
    0x2001111: pop    r13
    0x2001113: pop    r14
    0x2001115: pop    r15
    0x2001117: ret
    0x2001118: mov    rbx,rax
    0x200111b: lea    rdi,[rsp+0x10]
    0x2001120: call   1f97970 <GameCore::AI::CityKnowledge::~CityKnowledge()@plt>
    0x2001125: mov    rdi,rbx
    0x2001128: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2001030";
}
// XP2 pending 0x2001130
void GameCore::AI::CivKnowledge::UpdateWonder(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location) {
    /* XP2 assembly
    0x2001130: push   rbp
    0x2001131: push   r15
    0x2001133: push   r14
    0x2001135: push   r13
    0x2001137: push   r12
    0x2001139: push   rbx
    0x200113a: sub    rsp,0xe8
    0x2001141: mov    r15,rdx
    0x2001144: mov    r14d,esi
    0x2001147: mov    r12,rdi
    0x200114a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x200114f: mov    rcx,QWORD PTR [rax]
    0x2001152: mov    rdi,rax
    0x2001155: mov    rsi,r15
    0x2001158: call   QWORD PTR [rcx+0x78]
    0x200115b: mov    rcx,QWORD PTR [rax]
    0x200115e: mov    rdi,rax
    0x2001161: call   QWORD PTR [rcx+0x38]
    0x2001164: mov    r13,rsp
    0x2001167: mov    rdi,r13
    0x200116a: mov    rsi,rax
    0x200116d: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2001172: mov    rdi,r12
    0x2001175: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x200117a: mov    rbx,rax
    0x200117d: mov    rdi,r12
    0x2001180: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001185: mov    rbp,rax
    0x2001188: mov    QWORD PTR [rsp+0x8],r13
    0x200118d: cmp    rbx,rbp
    0x2001190: je     20011bb
    0x2001192: lea    r13,[rsp+0x8]
    0x2001197: nop    WORD PTR [rax+rax*1+0x0]
    0x20011a0: mov    rdi,r13
    0x20011a3: mov    rsi,rbx
    0x20011a6: call   2002400 <GameCore::AI::CivKnowledge::UpdateWonder(GameCore::BuildingTypes, GameCore::PlotCoord const&)::$_5::operator()(GameCore::AI::CityKnowledge const&) const>
    0x20011ab: test   al,al
    0x20011ad: jne    20011bb
    0x20011af: add    rbx,0xe0
    0x20011b6: cmp    rbp,rbx
    0x20011b9: jne    20011a0
    0x20011bb: mov    rdi,r12
    0x20011be: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20011c3: cmp    rbx,rax
    0x20011c6: jne    20011fa
    0x20011c8: lea    rbx,[rsp+0x8]
    0x20011cd: mov    rsi,rsp
    0x20011d0: mov    rdi,rbx
    0x20011d3: call   1f401d0 <GameCore::AI::CityKnowledge::CityKnowledge(GameCore::Player::CityID const&)@plt>
    0x20011d8: mov    rdi,r12
    0x20011db: mov    rsi,rbx
    0x20011de: call   1ecd6e0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CityKnowledge&&)@plt>
    0x20011e3: mov    rdi,r12
    0x20011e6: mov    esi,eax
    0x20011e8: call   1ea0a20 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::get_iterator(unsigned int) const@plt>
    0x20011ed: mov    rbx,rax
    0x20011f0: lea    rdi,[rsp+0x8]
    0x20011f5: call   1f97970 <GameCore::AI::CityKnowledge::~CityKnowledge()@plt>
    0x20011fa: mov    rdi,rbx
    0x20011fd: mov    esi,r14d
    0x2001200: mov    rdx,r15
    0x2001203: call   1f28d80 <GameCore::AI::CityKnowledge::Update(GameCore::BuildingTypes, GameCore::PlotCoord const&)@plt>
    0x2001208: add    rsp,0xe8
    0x200120f: pop    rbx
    0x2001210: pop    r12
    0x2001212: pop    r13
    0x2001214: pop    r14
    0x2001216: pop    r15
    0x2001218: pop    rbp
    0x2001219: ret
    0x200121a: mov    rbx,rax
    0x200121d: lea    rdi,[rsp+0x8]
    0x2001222: call   1f97970 <GameCore::AI::CityKnowledge::~CityKnowledge()@plt>
    0x2001227: mov    rdi,rbx
    0x200122a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2001130";
}
// XP2 pending 0x2001230
void GameCore::AI::CivKnowledge::UpdateUnit(GameCore::PlayerTypes owner, GameCore::UnitTypes unit, const GameCore::PlotCoord & location, uint damage, GameCore::MilitaryFormationTypes formation, GameCore::IDType unitId) {
    /* XP2 assembly
    0x2001230: push   rbp
    0x2001231: push   r15
    0x2001233: push   r14
    0x2001235: push   r13
    0x2001237: push   r12
    0x2001239: push   rbx
    0x200123a: push   rax
    0x200123b: mov    DWORD PTR [rsp+0x4],r9d
    0x2001240: mov    r15d,r8d
    0x2001243: mov    rbx,rcx
    0x2001246: mov    r13d,edx
    0x2001249: mov    r14d,esi
    0x200124c: mov    rbp,rdi
    0x200124f: mov    r12d,DWORD PTR [rsp+0x40]
    0x2001254: mov    rdi,rbx
    0x2001257: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x200125c: test   al,al
    0x200125e: je     2001296
    0x2001260: movsxd rax,r14d
    0x2001263: lea    rax,[rax+rax*2]
    0x2001267: lea    rdi,[rax*8+0x18]
    0x200126f: add    rdi,rbp
    0x2001272: mov    esi,r13d
    0x2001275: mov    rdx,rbx
    0x2001278: mov    ecx,r15d
    0x200127b: mov    r8d,DWORD PTR [rsp+0x4]
    0x2001280: mov    r9d,r12d
    0x2001283: add    rsp,0x8
    0x2001287: pop    rbx
    0x2001288: pop    r12
    0x200128a: pop    r13
    0x200128c: pop    r14
    0x200128e: pop    r15
    0x2001290: pop    rbp
    0x2001291: jmp    1f53560 <GameCore::AI::ArmyKnowledge::AddUnit(GameCore::UnitTypes, GameCore::PlotCoord const&, unsigned int, GameCore::MilitaryFormationTypes, unsigned int)@plt>
    0x2001296: add    rsp,0x8
    0x200129a: pop    rbx
    0x200129b: pop    r12
    0x200129d: pop    r13
    0x200129f: pop    r14
    0x20012a1: pop    r15
    0x20012a3: pop    rbp
    0x20012a4: ret
    */
    throw "TODO: reconstruct 0x2001230";
}
// XP2 pending 0x20012b0
void GameCore::AI::CivKnowledge::UpdateBarbarianCamp(const GameCore::Map::Plot::Instance & plot) {
    /* XP2 assembly
    0x20012b0: push   r15
    0x20012b2: push   r14
    0x20012b4: push   r13
    0x20012b6: push   r12
    0x20012b8: push   rbx
    0x20012b9: sub    rsp,0x10
    0x20012bd: mov    r14,rsi
    0x20012c0: mov    r15,rdi
    0x20012c3: add    r15,0x638
    0x20012ca: mov    rdi,r15
    0x20012cd: call   1f66730 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20012d2: mov    rbx,rax
    0x20012d5: mov    rdi,r15
    0x20012d8: call   1e068e0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20012dd: mov    r12,rax
    0x20012e0: mov    QWORD PTR [rsp],r14
    0x20012e4: cmp    rbx,r12
    0x20012e7: je     2001308
    0x20012e9: mov    r13,rsp
    0x20012ec: nop    DWORD PTR [rax+0x0]
    0x20012f0: mov    rdi,r13
    0x20012f3: mov    rsi,rbx
    0x20012f6: call   2002410 <GameCore::AI::CivKnowledge::UpdateBarbarianCamp(GameCore::Map::Plot::Instance const&)::$_6::operator()(GameCore::AI::BarbarianKnowledge const&) const>
    0x20012fb: test   al,al
    0x20012fd: jne    2001308
    0x20012ff: add    rbx,0x10
    0x2001303: cmp    r12,rbx
    0x2001306: jne    20012f0
    0x2001308: mov    rdi,r15
    0x200130b: call   1e068e0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001310: cmp    rbx,rax
    0x2001313: jne    2001343
    0x2001315: mov    rbx,rsp
    0x2001318: mov    rdi,rbx
    0x200131b: mov    rsi,r14
    0x200131e: call   1e49c50 <GameCore::AI::BarbarianKnowledge::BarbarianKnowledge(GameCore::Map::Plot::Instance const&)@plt>
    0x2001323: mov    rdi,r15
    0x2001326: mov    rsi,rbx
    0x2001329: call   1f89ea0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BarbarianKnowledge&&)@plt>
    0x200132e: mov    rdi,r15
    0x2001331: mov    esi,eax
    0x2001333: call   1e30090 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::get_iterator(unsigned int) const@plt>
    0x2001338: mov    rbx,rax
    0x200133b: mov    rdi,rsp
    0x200133e: call   1e51a80 <GameCore::AI::BarbarianKnowledge::~BarbarianKnowledge()@plt>
    0x2001343: mov    rdi,rbx
    0x2001346: mov    rsi,r14
    0x2001349: call   1e52c90 <GameCore::AI::BarbarianKnowledge::UpdateCamp(GameCore::Map::Plot::Instance const&)@plt>
    0x200134e: add    rsp,0x10
    0x2001352: pop    rbx
    0x2001353: pop    r12
    0x2001355: pop    r13
    0x2001357: pop    r14
    0x2001359: pop    r15
    0x200135b: ret
    0x200135c: mov    rbx,rax
    0x200135f: mov    rdi,rsp
    0x2001362: call   1e51a80 <GameCore::AI::BarbarianKnowledge::~BarbarianKnowledge()@plt>
    0x2001367: mov    rdi,rbx
    0x200136a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20012b0";
}
// XP2 pending 0x2001370
void GameCore::AI::CivKnowledge::IntroducePlayer(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2001370: push   rbx
    0x2001371: cmp    esi,0xffffffff
    0x2001374: je     2001396
    0x2001376: movsxd rax,esi
    0x2001379: lea    rax,[rax+rax*2]
    0x200137d: lea    rbx,[rdi+rax*8]
    0x2001381: add    rbx,0x18
    0x2001385: mov    rdi,rbx
    0x2001388: call   1f0f860 <GameCore::AI::ArmyKnowledge::Initialize()@plt>
    0x200138d: mov    rdi,rbx
    0x2001390: pop    rbx
    0x2001391: jmp    1f778a0 <GameCore::AI::ArmyKnowledge::Reset()@plt>
    0x2001396: pop    rbx
    0x2001397: ret
    */
    throw "TODO: reconstruct 0x2001370";
}
// XP2 pending 0x20013a0
void GameCore::AI::CivKnowledge::RemovePlayer(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x20013a0: push   r15
    0x20013a2: push   r14
    0x20013a4: push   rbx
    0x20013a5: mov    rbx,rdi
    0x20013a8: movsxd r14,esi
    0x20013ab: lea    rax,[r14+r14*2]
    0x20013af: lea    rdi,[rbx+rax*8]
    0x20013b3: add    rdi,0x18
    0x20013b7: call   1f778a0 <GameCore::AI::ArmyKnowledge::Reset()@plt>
    0x20013bc: mov    rdi,rbx
    0x20013bf: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20013c4: mov    r15,rax
    0x20013c7: mov    rdi,rbx
    0x20013ca: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20013cf: mov    rdi,r15
    0x20013d2: mov    rsi,rax
    0x20013d5: mov    edx,r14d
    0x20013d8: call   2001400 <GameCore::AI::CityKnowledge* std::__1::remove_if<GameCore::AI::CityKnowledge*, GameCore::AI::CivKnowledge::RemovePlayer(GameCore::PlayerTypes)::$_7>(GameCore::AI::CityKnowledge*, GameCore::AI::CityKnowledge*, GameCore::AI::CivKnowledge::RemovePlayer(GameCore::PlayerTypes)::$_7)>
    0x20013dd: mov    r14,rax
    0x20013e0: mov    rdi,rbx
    0x20013e3: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20013e8: mov    rdi,rbx
    0x20013eb: mov    rsi,r14
    0x20013ee: mov    rdx,rax
    0x20013f1: pop    rbx
    0x20013f2: pop    r14
    0x20013f4: pop    r15
    0x20013f6: jmp    1f40840 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::CityKnowledge*, GameCore::AI::CityKnowledge*)@plt>
    */
    throw "TODO: reconstruct 0x20013a0";
}
// XP2 pending 0x1fe5730
GameCore::FixedPoint GameCore::AI::CivKnowledge::GetAverageYield(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x1fe5730: push   rbx
    0x1fe5731: mov    rbx,rdi
    0x1fe5734: lea    rdi,[rsi+0x6f0]
    0x1fe573b: movsxd rsi,edx
    0x1fe573e: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fe5743: mov    rdi,rbx
    0x1fe5746: mov    rsi,rax
    0x1fe5749: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe574e: mov    rax,rbx
    0x1fe5751: pop    rbx
    0x1fe5752: ret
    */
    throw "TODO: reconstruct 0x1fe5730";
}
// XP2 pending 0x1fe5760
GameCore::FixedPoint GameCore::AI::CivKnowledge::GetYieldError(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x1fe5760: push   rbx
    0x1fe5761: mov    rbx,rdi
    0x1fe5764: lea    rdi,[rsi+0x708]
    0x1fe576b: movsxd rsi,edx
    0x1fe576e: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fe5773: mov    rdi,rbx
    0x1fe5776: mov    rsi,rax
    0x1fe5779: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fe577e: mov    rax,rbx
    0x1fe5781: pop    rbx
    0x1fe5782: ret
    */
    throw "TODO: reconstruct 0x1fe5760";
}
// XP2 pending 0x2001490
bool GameCore::AI::CivKnowledge::IsAnyoneBuilding(GameCore::BuildingTypes building, bool onlyConsiderOthers) const {
    /* XP2 assembly
    0x2001490: push   rbp
    0x2001491: push   r15
    0x2001493: push   r14
    0x2001495: push   r12
    0x2001497: push   rbx
    0x2001498: mov    r14d,edx
    0x200149b: mov    ebx,esi
    0x200149d: mov    r12,rdi
    0x20014a0: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20014a5: mov    rbp,rax
    0x20014a8: mov    rdi,r12
    0x20014ab: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20014b0: cmp    rbp,rax
    0x20014b3: je     2001512
    0x20014b5: movsxd r15,ebx
    0x20014b8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20014c0: lea    rdi,[rbp+0x90]
    0x20014c7: mov    rsi,r15
    0x20014ca: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20014cf: cmp    BYTE PTR [rax],0x0
    0x20014d2: jne    20014e5
    0x20014d4: lea    rdi,[rbp+0x78]
    0x20014d8: mov    rsi,r15
    0x20014db: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20014e0: cmp    BYTE PTR [rax],0x0
    0x20014e3: je     20014fe
    0x20014e5: mov    bl,0x1
    0x20014e7: test   r14b,r14b
    0x20014ea: je     2001514
    0x20014ec: mov    rdi,rbp
    0x20014ef: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x20014f4: cmp    eax,DWORD PTR [r12+0x6e8]
    0x20014fc: jne    2001514
    0x20014fe: add    rbp,0xe0
    0x2001505: mov    rdi,r12
    0x2001508: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x200150d: cmp    rbp,rax
    0x2001510: jne    20014c0
    0x2001512: xor    ebx,ebx
    0x2001514: mov    eax,ebx
    0x2001516: pop    rbx
    0x2001517: pop    r12
    0x2001519: pop    r14
    0x200151b: pop    r15
    0x200151d: pop    rbp
    0x200151e: ret
    */
    throw "TODO: reconstruct 0x2001490";
}
// XP2 pending 0x2001520
int GameCore::AI::CivKnowledge::GetNumKnownUnits(GameCore::PlayerTypes player, GameCore::UnitTypes unit) const {
    /* XP2 assembly
    0x2001520: movsxd rax,esi
    0x2001523: lea    rax,[rax+rax*2]
    0x2001527: lea    rdi,[rdi+rax*8]
    0x200152b: add    rdi,0x18
    0x200152f: mov    esi,edx
    0x2001531: jmp    1e99970 <GameCore::AI::ArmyKnowledge::operator[](unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2001520";
}
// XP2 pending 0x2001540
int GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location, uint range, GameCore::AI::CivKnowledge::ArmyInfo & info, int referenceStrength, uint turnsSinceSeen, bool includeCityAttacks) const {
    /* XP2 assembly
    0x2001540: push   rbp
    0x2001541: push   r15
    0x2001543: push   r14
    0x2001545: push   r13
    0x2001547: push   r12
    0x2001549: push   rbx
    0x200154a: sub    rsp,0x78
    0x200154e: mov    DWORD PTR [rsp+0x28],r9d
    0x2001553: mov    r13d,ecx
    0x2001556: mov    QWORD PTR [rsp+0x38],rdx
    0x200155b: mov    r14d,esi
    0x200155e: mov    rbp,rdi
    0x2001561: mov    QWORD PTR [rsp+0x40],r8
    0x2001566: mov    rdi,r8
    0x2001569: call   1fa4120 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x200156e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001573: mov    rdi,rax
    0x2001576: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x200157b: mov    r15d,eax
    0x200157e: lea    rdi,[rsp+0x50]
    0x2001583: call   1f893f0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2001588: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x200158d: mov    rdi,rax
    0x2001590: call   1e1baf0 <GameCore::Game::GlobalParameters::COMBAT_WOUNDED_DAMAGE_MULTIPLIER() const@plt>
    0x2001595: mov    DWORD PTR [rsp+0x24],eax
    0x2001599: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x200159e: mov    rdi,rax
    0x20015a1: mov    esi,r14d
    0x20015a4: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20015a9: mov    rdi,rax
    0x20015ac: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20015b1: mov    esi,0x1
    0x20015b6: mov    edx,0x1
    0x20015bb: mov    rdi,rax
    0x20015be: call   1e019e0 <GameCore::Player::Units::GetModifiedArmyCorpsStrength(bool, bool) const@plt>
    0x20015c3: mov    DWORD PTR [rsp+0x18],eax
    0x20015c7: mov    QWORD PTR [rsp+0x30],rbp
    0x20015cc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20015d1: mov    rdi,rax
    0x20015d4: mov    esi,r14d
    0x20015d7: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20015dc: mov    rdi,rax
    0x20015df: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20015e4: xor    ebp,ebp
    0x20015e6: mov    esi,0x1
    0x20015eb: xor    edx,edx
    0x20015ed: mov    rdi,rax
    0x20015f0: call   1e019e0 <GameCore::Player::Units::GetModifiedArmyCorpsStrength(bool, bool) const@plt>
    0x20015f5: mov    DWORD PTR [rsp+0x2c],eax
    0x20015f9: mov    DWORD PTR [rsp+0xc],r14d
    0x20015fe: test   r15d,r15d
    0x2001601: mov    DWORD PTR [rsp+0x14],r13d
    0x2001606: je     2001773
    0x200160c: movsxd rax,DWORD PTR [rsp+0xc]
    0x2001611: lea    rax,[rax+rax*2]
    0x2001615: mov    rcx,QWORD PTR [rsp+0x30]
    0x200161a: lea    rax,[rcx+rax*8]
    0x200161e: add    rax,0x18
    0x2001622: mov    QWORD PTR [rsp+0x48],rax
    0x2001627: xor    ebp,ebp
    0x2001629: xor    r14d,r14d
    0x200162c: mov    DWORD PTR [rsp+0x10],r15d
    0x2001631: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2001640: mov    rdi,QWORD PTR [rsp+0x48]
    0x2001645: mov    esi,r14d
    0x2001648: mov    rdx,QWORD PTR [rsp+0x38]
    0x200164d: mov    ecx,r13d
    0x2001650: lea    r8,[rsp+0x50]
    0x2001655: mov    r9d,DWORD PTR [rsp+0xb0]
    0x200165d: call   1e0b980 <GameCore::AI::ArmyKnowledge::UnitsAt(unsigned int, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, unsigned int) const@plt>
    0x2001662: mov    r12d,eax
    0x2001665: test   r12d,r12d
    0x2001668: jle    2001766
    0x200166e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001673: mov    rdi,rax
    0x2001676: mov    esi,r14d
    0x2001679: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200167e: mov    r15,rax
    0x2001681: mov    rdi,r15
    0x2001684: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x2001689: mov    ebx,eax
    0x200168b: mov    rdi,r15
    0x200168e: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x2001693: cmp    ebx,eax
    0x2001695: cmovl  ebx,eax
    0x2001698: cmp    ebx,DWORD PTR [rsp+0x28]
    0x200169c: jge    20016b0
    0x200169e: mov    r15d,DWORD PTR [rsp+0x10]
    0x20016a3: jmp    2001766
    0x20016a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20016b0: imul   ebx,r12d
    0x20016b4: add    ebp,ebx
    0x20016b6: lea    rbx,[rsp+0x50]
    0x20016bb: mov    rdi,rbx
    0x20016be: call   1ee0a30 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20016c3: mov    r13,rax
    0x20016c6: mov    rdi,rbx
    0x20016c9: call   1f91ff0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20016ce: mov    r15,rax
    0x20016d1: cmp    r13,r15
    0x20016d4: mov    ebx,DWORD PTR [rsp+0x24]
    0x20016d8: je     200173c
    0x20016da: nop    WORD PTR [rax+rax*1+0x0]
    0x20016e0: mov    eax,DWORD PTR [r13+0x4]
    0x20016e4: imul   eax,ebx
    0x20016e7: xorps  xmm0,xmm0
    0x20016ea: cvtsi2ss xmm0,eax
    0x20016ee: mulss  xmm0,DWORD PTR [rip+0xdfc48e]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20016f6: cvttss2si eax,xmm0
    0x20016fa: sub    ebp,eax
    0x20016fc: mov    eax,DWORD PTR [r13+0x8]
    0x2001700: cmp    eax,0x2
    0x2001703: je     2001720
    0x2001705: cmp    eax,0x1
    0x2001708: jne    2001733
    0x200170a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x200170f: mov    rdi,rax
    0x2001712: call   1e221b0 <GameCore::Game::GlobalParameters::COMBAT_CORPS_STRENGTH_MODIFIER() const@plt>
    0x2001717: add    ebp,DWORD PTR [rsp+0x18]
    0x200171b: jmp    2001731
    0x200171d: nop    DWORD PTR [rax]
    0x2001720: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2001725: mov    rdi,rax
    0x2001728: call   1e61310 <GameCore::Game::GlobalParameters::COMBAT_ARMY_STRENGTH_MODIFIER() const@plt>
    0x200172d: add    ebp,DWORD PTR [rsp+0x2c]
    0x2001731: add    ebp,eax
    0x2001733: add    r13,0x20
    0x2001737: cmp    r15,r13
    0x200173a: jne    20016e0
    0x200173c: lea    rbx,[rsp+0x68]
    0x2001741: mov    rdi,rbx
    0x2001744: mov    esi,r14d
    0x2001747: mov    edx,r12d
    0x200174a: call   1eba1d0 <GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes, unsigned int)@plt>
    0x200174f: mov    r13d,DWORD PTR [rsp+0x14]
    0x2001754: mov    r15d,DWORD PTR [rsp+0x10]
    0x2001759: mov    rdi,QWORD PTR [rsp+0x40]
    0x200175e: mov    rsi,rbx
    0x2001761: call   1f233a0 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CivKnowledge::ArmyUnitInfo&&)@plt>
    0x2001766: add    r14d,0x1
    0x200176a: cmp    r14d,r15d
    0x200176d: jb     2001640
    0x2001773: mov    al,BYTE PTR [rsp+0xb8]
    0x200177a: test   al,al
    0x200177c: je     2001852
    0x2001782: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2001787: mov    r14,rax
    0x200178a: mov    rbx,QWORD PTR [rsp+0x30]
    0x200178f: mov    rdi,rbx
    0x2001792: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2001797: mov    r13,rax
    0x200179a: mov    rdi,rbx
    0x200179d: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20017a2: mov    QWORD PTR [rsp+0x18],rax
    0x20017a7: cmp    r13,rax
    0x20017aa: je     2001852
    0x20017b0: lea    r12,[rsp+0x68]
    0x20017b5: mov    rdi,r13
    0x20017b8: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x20017bd: cmp    eax,DWORD PTR [rsp+0xc]
    0x20017c1: jne    2001840
    0x20017c3: lea    r15,[r13+0x48]
    0x20017c7: mov    rdi,r15
    0x20017ca: call   1e0b140 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20017cf: mov    rbx,rax
    0x20017d2: mov    rdi,r15
    0x20017d5: call   1f6e240 <Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20017da: mov    r15,rax
    0x20017dd: cmp    rbx,r15
    0x20017e0: je     2001840
    0x20017e2: sub    r15,rbx
    0x20017e5: add    rbx,0x1c
    0x20017e9: nop    DWORD PTR [rax+0x0]
    0x20017f0: xor    esi,esi
    0x20017f2: mov    rdi,r12
    0x20017f5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20017fa: mov    rdi,rbx
    0x20017fd: mov    rsi,r12
    0x2001800: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2001805: test   al,al
    0x2001807: je     200182a
    0x2001809: lea    rsi,[rbx-0x10]
    0x200180d: mov    rdi,r14
    0x2001810: mov    rdx,QWORD PTR [rsp+0x38]
    0x2001815: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x200181a: cmp    eax,DWORD PTR [rsp+0x14]
    0x200181e: ja     200182a
    0x2001820: mov    rdi,rbx
    0x2001823: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2001828: add    ebp,eax
    0x200182a: add    rbx,0x20
    0x200182e: add    r15,0xffffffffffffffe0
    0x2001832: jne    20017f0
    0x2001834: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2001840: add    r13,0xe0
    0x2001847: cmp    r13,QWORD PTR [rsp+0x18]
    0x200184c: jne    20017b5
    0x2001852: lea    rdi,[rsp+0x50]
    0x2001857: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200185c: mov    eax,ebp
    0x200185e: add    rsp,0x78
    0x2001862: pop    rbx
    0x2001863: pop    r12
    0x2001865: pop    r13
    0x2001867: pop    r14
    0x2001869: pop    r15
    0x200186b: pop    rbp
    0x200186c: ret
    0x200186d: jmp    200187b
    0x200186f: jmp    200187b
    0x2001871: jmp    200187b
    0x2001873: jmp    200187b
    0x2001875: jmp    200187b
    0x2001877: jmp    200187b
    0x2001879: jmp    200187b
    0x200187b: mov    rbx,rax
    0x200187e: lea    rdi,[rsp+0x50]
    0x2001883: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001888: mov    rdi,rbx
    0x200188b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2001540";
}
// XP2 pending 0x2001890
bool GameCore::AI::CivKnowledge::GetFullArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location, uint range, GameCore::AI::CivKnowledge::ArmyInfo & info, uint turnsSinceSeen) const {
    /* XP2 assembly
    0x2001890: push   rbp
    0x2001891: push   r15
    0x2001893: push   r14
    0x2001895: push   r13
    0x2001897: push   r12
    0x2001899: push   rbx
    0x200189a: sub    rsp,0x68
    0x200189e: mov    r13d,r9d
    0x20018a1: mov    r12d,ecx
    0x20018a4: mov    r15,rdx
    0x20018a7: mov    ebp,esi
    0x20018a9: mov    r14,rdi
    0x20018ac: mov    QWORD PTR [rsp+0x8],r8
    0x20018b1: mov    rdi,r8
    0x20018b4: call   1fa4120 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20018b9: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20018be: mov    rdi,rax
    0x20018c1: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x20018c6: mov    ebx,eax
    0x20018c8: lea    rdi,[rsp+0x20]
    0x20018cd: call   1f893f0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20018d2: mov    DWORD PTR [rsp+0x4],ebx
    0x20018d6: test   ebx,ebx
    0x20018d8: je     200199c
    0x20018de: movsxd rax,ebp
    0x20018e1: lea    rax,[rax+rax*2]
    0x20018e5: lea    rbp,[r14+rax*8]
    0x20018e9: add    rbp,0x18
    0x20018ed: xor    r14d,r14d
    0x20018f0: lea    rbx,[rsp+0x20]
    0x20018f5: mov    QWORD PTR [rsp+0x18],rbp
    0x20018fa: mov    QWORD PTR [rsp+0x10],r15
    0x20018ff: mov    DWORD PTR [rsp],r12d
    0x2001903: mov    r9d,0xffffffff
    0x2001909: mov    rdi,rbp
    0x200190c: mov    esi,r14d
    0x200190f: mov    rdx,r15
    0x2001912: mov    ecx,r12d
    0x2001915: mov    r8,rbx
    0x2001918: call   1e0b980 <GameCore::AI::ArmyKnowledge::UnitsAt(unsigned int, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, unsigned int) const@plt>
    0x200191d: mov    rdi,rbx
    0x2001920: call   1ee0a30 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2001925: mov    rdi,rbx
    0x2001928: mov    r15,rax
    0x200192b: call   1f91ff0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001930: mov    r12,rax
    0x2001933: cmp    r15,r12
    0x2001936: je     200197f
    0x2001938: nop    DWORD PTR [rax+rax*1+0x0]
    0x2001940: lea    rdi,[rsp+0x38]
    0x2001945: mov    rsi,r15
    0x2001948: call   1e781d0 <GameCore::AI::UnitInfo::UnitInfo(GameCore::AI::UnitInfo const&)@plt>
    0x200194d: cmp    DWORD PTR [rsp+0x44],r13d
    0x2001952: ja     2001976
    0x2001954: lea    rbp,[rsp+0x58]
    0x2001959: mov    rdi,rbp
    0x200195c: mov    esi,r14d
    0x200195f: lea    rdx,[rsp+0x48]
    0x2001964: call   1f967d0 <GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes, GameCore::PlotCoord const&)@plt>
    0x2001969: mov    rdi,QWORD PTR [rsp+0x8]
    0x200196e: mov    rsi,rbp
    0x2001971: call   1f233a0 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CivKnowledge::ArmyUnitInfo&&)@plt>
    0x2001976: add    r15,0x20
    0x200197a: cmp    r12,r15
    0x200197d: jne    2001940
    0x200197f: add    r14d,0x1
    0x2001983: cmp    r14d,DWORD PTR [rsp+0x4]
    0x2001988: mov    r12d,DWORD PTR [rsp]
    0x200198c: mov    r15,QWORD PTR [rsp+0x10]
    0x2001991: mov    rbp,QWORD PTR [rsp+0x18]
    0x2001996: jb     2001903
    0x200199c: mov    rdi,QWORD PTR [rsp+0x8]
    0x20019a1: call   1eb6390 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20019a6: test   eax,eax
    0x20019a8: setne  bl
    0x20019ab: lea    rdi,[rsp+0x20]
    0x20019b0: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20019b5: mov    eax,ebx
    0x20019b7: add    rsp,0x68
    0x20019bb: pop    rbx
    0x20019bc: pop    r12
    0x20019be: pop    r13
    0x20019c0: pop    r14
    0x20019c2: pop    r15
    0x20019c4: pop    rbp
    0x20019c5: ret
    0x20019c6: jmp    20019ca
    0x20019c8: jmp    20019ca
    0x20019ca: mov    rbx,rax
    0x20019cd: lea    rdi,[rsp+0x20]
    0x20019d2: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20019d7: mov    rdi,rbx
    0x20019da: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2001890";
}
// XP2 pending 0x20019e0
bool GameCore::AI::CivKnowledge::GetFullArmyIn(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area, const GameCore::Map::Region::Instance * region, GameCore::AI::CivKnowledge::ArmyInfo & info, uint turnsSinceSeen) const {
    /* XP2 assembly
    0x20019e0: push   rbp
    0x20019e1: push   r15
    0x20019e3: push   r14
    0x20019e5: push   r13
    0x20019e7: push   r12
    0x20019e9: push   rbx
    0x20019ea: sub    rsp,0x68
    0x20019ee: mov    r15d,r9d
    0x20019f1: mov    r12,rcx
    0x20019f4: mov    rbx,rdx
    0x20019f7: mov    ebp,esi
    0x20019f9: mov    r14,rdi
    0x20019fc: mov    QWORD PTR [rsp+0x10],r8
    0x2001a01: mov    rdi,r8
    0x2001a04: call   1fa4120 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2001a09: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001a0e: mov    rdi,rax
    0x2001a11: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2001a16: mov    r13d,eax
    0x2001a19: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x2001a21: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2001a29: test   rbx,rbx
    0x2001a2c: je     2001a3a
    0x2001a2e: mov    rdi,rbx
    0x2001a31: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x2001a36: mov    DWORD PTR [rsp+0x4],eax
    0x2001a3a: test   r12,r12
    0x2001a3d: je     2001a4b
    0x2001a3f: mov    rdi,r12
    0x2001a42: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x2001a47: mov    DWORD PTR [rsp+0x8],eax
    0x2001a4b: lea    rdi,[rsp+0x20]
    0x2001a50: call   1f893f0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2001a55: mov    DWORD PTR [rsp+0xc],r13d
    0x2001a5a: test   r13d,r13d
    0x2001a5d: je     2001b16
    0x2001a63: movsxd rax,ebp
    0x2001a66: lea    rax,[rax+rax*2]
    0x2001a6a: lea    rbx,[r14+rax*8]
    0x2001a6e: add    rbx,0x18
    0x2001a72: xor    r13d,r13d
    0x2001a75: lea    rbp,[rsp+0x20]
    0x2001a7a: lea    r12,[rsp+0x58]
    0x2001a7f: mov    QWORD PTR [rsp+0x18],rbx
    0x2001a84: mov    rdi,rbx
    0x2001a87: mov    esi,r13d
    0x2001a8a: mov    edx,DWORD PTR [rsp+0x4]
    0x2001a8e: mov    ecx,DWORD PTR [rsp+0x8]
    0x2001a92: mov    r8,rbp
    0x2001a95: call   1fb4230 <GameCore::AI::ArmyKnowledge::UnitsIn(unsigned int, unsigned int, unsigned int, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2001a9a: mov    rdi,rbp
    0x2001a9d: call   1ee0a30 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2001aa2: mov    r14,rax
    0x2001aa5: mov    rdi,rbp
    0x2001aa8: call   1f91ff0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001aad: mov    rbx,rax
    0x2001ab0: cmp    r14,rbx
    0x2001ab3: je     2001afd
    0x2001ab5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2001ac0: lea    rdi,[rsp+0x38]
    0x2001ac5: mov    rsi,r14
    0x2001ac8: call   1e781d0 <GameCore::AI::UnitInfo::UnitInfo(GameCore::AI::UnitInfo const&)@plt>
    0x2001acd: cmp    DWORD PTR [rsp+0x44],r15d
    0x2001ad2: ja     2001af4
    0x2001ad4: mov    rbp,r12
    0x2001ad7: mov    rdi,rbp
    0x2001ada: mov    esi,r13d
    0x2001add: lea    rdx,[rsp+0x48]
    0x2001ae2: call   1f967d0 <GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes, GameCore::PlotCoord const&)@plt>
    0x2001ae7: mov    rdi,QWORD PTR [rsp+0x10]
    0x2001aec: mov    rsi,rbp
    0x2001aef: call   1f233a0 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CivKnowledge::ArmyUnitInfo&&)@plt>
    0x2001af4: add    r14,0x20
    0x2001af8: cmp    rbx,r14
    0x2001afb: jne    2001ac0
    0x2001afd: add    r13d,0x1
    0x2001b01: cmp    r13d,DWORD PTR [rsp+0xc]
    0x2001b06: mov    rbx,QWORD PTR [rsp+0x18]
    0x2001b0b: lea    rbp,[rsp+0x20]
    0x2001b10: jb     2001a84
    0x2001b16: mov    rdi,QWORD PTR [rsp+0x10]
    0x2001b1b: call   1eb6390 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2001b20: test   eax,eax
    0x2001b22: setne  bl
    0x2001b25: lea    rdi,[rsp+0x20]
    0x2001b2a: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001b2f: mov    eax,ebx
    0x2001b31: add    rsp,0x68
    0x2001b35: pop    rbx
    0x2001b36: pop    r12
    0x2001b38: pop    r13
    0x2001b3a: pop    r14
    0x2001b3c: pop    r15
    0x2001b3e: pop    rbp
    0x2001b3f: ret
    0x2001b40: jmp    2001b44
    0x2001b42: jmp    2001b44
    0x2001b44: mov    rbx,rax
    0x2001b47: lea    rdi,[rsp+0x20]
    0x2001b4c: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001b51: mov    rdi,rbx
    0x2001b54: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20019e0";
}
// XP2 pending 0x2001b60
int GameCore::AI::CivKnowledge::GetArmyStrength(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area, const GameCore::Map::Region::Instance * region, uint turnsSinceSeen) const {
    /* XP2 assembly
    0x2001b60: push   rbp
    0x2001b61: push   r15
    0x2001b63: push   r14
    0x2001b65: push   r13
    0x2001b67: push   r12
    0x2001b69: push   rbx
    0x2001b6a: sub    rsp,0x58
    0x2001b6e: mov    DWORD PTR [rsp+0xc],r8d
    0x2001b73: mov    r12,rcx
    0x2001b76: mov    rbp,rdx
    0x2001b79: mov    r15d,esi
    0x2001b7c: mov    r14,rdi
    0x2001b7f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001b84: mov    rdi,rax
    0x2001b87: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2001b8c: mov    DWORD PTR [rsp+0x8],eax
    0x2001b90: mov    r13d,0xffffffff
    0x2001b96: mov    ebx,0xffffffff
    0x2001b9b: test   rbp,rbp
    0x2001b9e: je     2001baa
    0x2001ba0: mov    rdi,rbp
    0x2001ba3: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x2001ba8: mov    ebx,eax
    0x2001baa: test   r12,r12
    0x2001bad: je     2001bba
    0x2001baf: mov    rdi,r12
    0x2001bb2: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x2001bb7: mov    r13d,eax
    0x2001bba: lea    rdi,[rsp+0x20]
    0x2001bbf: call   1f893f0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2001bc4: cmp    DWORD PTR [rsp+0x8],0x0
    0x2001bc9: je     2001cdd
    0x2001bcf: movsxd rax,r15d
    0x2001bd2: lea    rax,[rax+rax*2]
    0x2001bd6: lea    rax,[r14+rax*8]
    0x2001bda: add    rax,0x18
    0x2001bde: mov    QWORD PTR [rsp+0x18],rax
    0x2001be3: xor    ebp,ebp
    0x2001be5: xor    r14d,r14d
    0x2001be8: mov    DWORD PTR [rsp+0x14],r13d
    0x2001bed: mov    DWORD PTR [rsp+0x10],ebx
    0x2001bf1: mov    rdi,QWORD PTR [rsp+0x18]
    0x2001bf6: mov    esi,r14d
    0x2001bf9: mov    edx,ebx
    0x2001bfb: mov    ecx,r13d
    0x2001bfe: lea    r8,[rsp+0x20]
    0x2001c03: call   1fb4230 <GameCore::AI::ArmyKnowledge::UnitsIn(unsigned int, unsigned int, unsigned int, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2001c08: test   eax,eax
    0x2001c0a: jle    2001cc3
    0x2001c10: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001c15: mov    rdi,rax
    0x2001c18: mov    esi,r14d
    0x2001c1b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2001c20: mov    rdi,rax
    0x2001c23: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x2001c28: mov    ebx,eax
    0x2001c2a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001c2f: mov    rdi,rax
    0x2001c32: mov    esi,r14d
    0x2001c35: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2001c3a: mov    rdi,rax
    0x2001c3d: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x2001c42: cmp    ebx,eax
    0x2001c44: jle    2001c60
    0x2001c46: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001c4b: mov    rdi,rax
    0x2001c4e: mov    esi,r14d
    0x2001c51: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2001c56: mov    rdi,rax
    0x2001c59: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x2001c5e: jmp    2001c78
    0x2001c60: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001c65: mov    rdi,rax
    0x2001c68: mov    esi,r14d
    0x2001c6b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2001c70: mov    rdi,rax
    0x2001c73: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x2001c78: mov    r15d,eax
    0x2001c7b: lea    rbx,[rsp+0x20]
    0x2001c80: mov    rdi,rbx
    0x2001c83: call   1ee0a30 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2001c88: mov    r12,rax
    0x2001c8b: mov    rdi,rbx
    0x2001c8e: call   1f91ff0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001c93: mov    r13,rax
    0x2001c96: cmp    r12,r13
    0x2001c99: mov    ebx,DWORD PTR [rsp+0xc]
    0x2001c9d: je     2001cc3
    0x2001c9f: nop
    0x2001ca0: lea    rdi,[rsp+0x38]
    0x2001ca5: mov    rsi,r12
    0x2001ca8: call   1e781d0 <GameCore::AI::UnitInfo::UnitInfo(GameCore::AI::UnitInfo const&)@plt>
    0x2001cad: xor    eax,eax
    0x2001caf: cmp    DWORD PTR [rsp+0x44],ebx
    0x2001cb3: ja     2001cb8
    0x2001cb5: mov    eax,r15d
    0x2001cb8: add    ebp,eax
    0x2001cba: add    r12,0x20
    0x2001cbe: cmp    r13,r12
    0x2001cc1: jne    2001ca0
    0x2001cc3: add    r14d,0x1
    0x2001cc7: cmp    r14d,DWORD PTR [rsp+0x8]
    0x2001ccc: mov    r13d,DWORD PTR [rsp+0x14]
    0x2001cd1: mov    ebx,DWORD PTR [rsp+0x10]
    0x2001cd5: jb     2001bf1
    0x2001cdb: jmp    2001cdf
    0x2001cdd: xor    ebp,ebp
    0x2001cdf: lea    rdi,[rsp+0x20]
    0x2001ce4: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001ce9: mov    eax,ebp
    0x2001ceb: add    rsp,0x58
    0x2001cef: pop    rbx
    0x2001cf0: pop    r12
    0x2001cf2: pop    r13
    0x2001cf4: pop    r14
    0x2001cf6: pop    r15
    0x2001cf8: pop    rbp
    0x2001cf9: ret
    0x2001cfa: jmp    2001cfe
    0x2001cfc: jmp    2001cfe
    0x2001cfe: mov    rbx,rax
    0x2001d01: lea    rdi,[rsp+0x20]
    0x2001d06: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001d0b: mov    rdi,rbx
    0x2001d0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2001b60";
}
// XP2 pending 0x2001d20
void GameCore::AI::CivKnowledge::GetUnseenUnits(GameCore::PlayerTypes playerId, GameCore::AI::CivKnowledge::ArmyInfo & info, int turnsSinceSeen, int allowedRange) const {
    /* XP2 assembly
    0x2001d20: push   rbp
    0x2001d21: push   r15
    0x2001d23: push   r14
    0x2001d25: push   r13
    0x2001d27: push   r12
    0x2001d29: push   rbx
    0x2001d2a: sub    rsp,0x58
    0x2001d2e: mov    DWORD PTR [rsp+0xc],r8d
    0x2001d33: mov    r14d,ecx
    0x2001d36: mov    r15d,esi
    0x2001d39: mov    rbp,rdi
    0x2001d3c: mov    QWORD PTR [rsp+0x10],rdx
    0x2001d41: mov    rdi,rdx
    0x2001d44: call   1fa4120 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2001d49: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2001d4e: mov    rdi,rax
    0x2001d51: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2001d56: mov    ebx,eax
    0x2001d58: mov    edi,r15d
    0x2001d5b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2001d60: mov    QWORD PTR [rsp+0x18],rax
    0x2001d65: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2001d6a: mov    QWORD PTR [rsp+0x28],rax
    0x2001d6f: lea    rdi,[rsp+0x30]
    0x2001d74: call   1f893f0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2001d79: mov    DWORD PTR [rsp+0x8],ebx
    0x2001d7d: test   ebx,ebx
    0x2001d7f: je     2001e99
    0x2001d85: movsxd rax,r15d
    0x2001d88: lea    rax,[rax+rax*2]
    0x2001d8c: lea    r15,[rax*8+0x18]
    0x2001d94: add    r15,rbp
    0x2001d97: xor    ebx,ebx
    0x2001d99: lea    rbp,[rsp+0x30]
    0x2001d9e: mov    QWORD PTR [rsp+0x20],r15
    0x2001da3: mov    rdi,r15
    0x2001da6: mov    esi,ebx
    0x2001da8: mov    rdx,rbp
    0x2001dab: call   1ef5230 <GameCore::AI::ArmyKnowledge::Units(unsigned int, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2001db0: mov    DWORD PTR [rsp+0x4],ebx
    0x2001db4: mov    rdi,rbp
    0x2001db7: call   1ee0a30 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2001dbc: mov    r15,rax
    0x2001dbf: mov    rdi,rbp
    0x2001dc2: call   1f91ff0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2001dc7: mov    r13,rax
    0x2001dca: cmp    r15,r13
    0x2001dcd: mov    rbx,QWORD PTR [rsp+0x18]
    0x2001dd2: je     2001e7e
    0x2001dd8: sub    r13,r15
    0x2001ddb: add    r15,0x10
    0x2001ddf: nop
    0x2001de0: cmp    DWORD PTR [r15-0x4],r14d
    0x2001de4: jne    2001e70
    0x2001dea: mov    rdi,rbx
    0x2001ded: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2001df2: mov    esi,DWORD PTR [r15-0x10]
    0x2001df6: mov    rdi,rax
    0x2001df9: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2001dfe: mov    r12,rax
    0x2001e01: test   r12,r12
    0x2001e04: je     2001e70
    0x2001e06: mov    rdi,r12
    0x2001e09: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2001e0e: test   al,al
    0x2001e10: jne    2001e70
    0x2001e12: mov    rdi,r12
    0x2001e15: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2001e1a: mov    rdi,QWORD PTR [rsp+0x28]
    0x2001e1f: mov    rsi,rax
    0x2001e22: mov    rdx,r15
    0x2001e25: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2001e2a: cmp    eax,DWORD PTR [rsp+0xc]
    0x2001e2e: jg     2001e70
    0x2001e30: mov    rdi,r12
    0x2001e33: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2001e38: mov    esi,DWORD PTR [rsp+0x4]
    0x2001e3c: lea    rdi,[rsp+0x48]
    0x2001e41: mov    rdx,rax
    0x2001e44: call   1f967d0 <GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes, GameCore::PlotCoord const&)@plt>
    0x2001e49: mov    rdi,QWORD PTR [rsp+0x10]
    0x2001e4e: lea    rsi,[rsp+0x48]
    0x2001e53: call   1f233a0 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CivKnowledge::ArmyUnitInfo&&)@plt>
    0x2001e58: mov    ebx,DWORD PTR [r15-0x10]
    0x2001e5c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2001e61: call   1f59410 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2001e66: mov    DWORD PTR [rax+0x4],ebx
    0x2001e69: mov    rbx,QWORD PTR [rsp+0x18]
    0x2001e6e: xchg   ax,ax
    0x2001e70: add    r15,0x20
    0x2001e74: add    r13,0xffffffffffffffe0
    0x2001e78: jne    2001de0
    0x2001e7e: mov    ebx,DWORD PTR [rsp+0x4]
    0x2001e82: add    ebx,0x1
    0x2001e85: cmp    ebx,DWORD PTR [rsp+0x8]
    0x2001e89: mov    r15,QWORD PTR [rsp+0x20]
    0x2001e8e: lea    rbp,[rsp+0x30]
    0x2001e93: jb     2001da3
    0x2001e99: lea    rdi,[rsp+0x30]
    0x2001e9e: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001ea3: add    rsp,0x58
    0x2001ea7: pop    rbx
    0x2001ea8: pop    r12
    0x2001eaa: pop    r13
    0x2001eac: pop    r14
    0x2001eae: pop    r15
    0x2001eb0: pop    rbp
    0x2001eb1: ret
    0x2001eb2: jmp    2001eb6
    0x2001eb4: jmp    2001eb6
    0x2001eb6: mov    rbx,rax
    0x2001eb9: lea    rdi,[rsp+0x30]
    0x2001ebe: call   1e061d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2001ec3: mov    rdi,rbx
    0x2001ec6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2001d20";
}
// XP2 pending 0x2004220
const GameCore::AI::ArmyKnowledge & GameCore::AI::CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2004220: movsxd rax,esi
    0x2004223: lea    rax,[rax+rax*2]
    0x2004227: lea    rax,[rdi+rax*8]
    0x200422b: add    rax,0x18
    0x200422f: ret
    */
    throw "TODO: reconstruct 0x2004220";
}
// XP2 pending 0x20bd100
int GameCore::AI::CivKnowledge::GetTotalHostileArmiesOfType(GameCore::UnitTypes eUnitType) const {
    /* XP2 assembly
    0x20bd100: push   rax
    0x20bd101: add    rdi,0x618
    0x20bd108: call   1e24c30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::operator[](int) const@plt>
    0x20bd10d: mov    eax,DWORD PTR [rax]
    0x20bd10f: pop    rcx
    0x20bd110: ret
    */
    throw "TODO: reconstruct 0x20bd100";
}
// XP2 pending 0x2001ed0
void GameCore::AI::CivKnowledge::StartWar(GameCore::PlayerTypes opponent, GameCore::WarTypes warType, GameCore::FixedPoint goalScore) {
    /* XP2 assembly
    0x2001ed0: push   r15
    0x2001ed2: push   r14
    0x2001ed4: push   r12
    0x2001ed6: push   rbx
    0x2001ed7: push   rax
    0x2001ed8: mov    r14,rcx
    0x2001edb: add    rdi,0x668
    0x2001ee2: movsxd rbx,esi
    0x2001ee5: mov    rsi,rbx
    0x2001ee8: call   1ee63a0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2001eed: mov    r15,rax
    0x2001ef0: mov    r12,rsp
    0x2001ef3: mov    rdi,r12
    0x2001ef6: mov    rsi,r14
    0x2001ef9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2001efe: mov    rdi,r15
    0x2001f01: mov    esi,ebx
    0x2001f03: mov    rcx,r12
    0x2001f06: call   1e0c9b0 <GameCore::AI::WarKnowledge::Initialize(GameCore::PlayerTypes, GameCore::WarTypes, FixedPointT<8u>)@plt>
    0x2001f0b: add    rsp,0x8
    0x2001f0f: pop    rbx
    0x2001f10: pop    r12
    0x2001f12: pop    r14
    0x2001f14: pop    r15
    0x2001f16: ret
    */
    throw "TODO: reconstruct 0x2001ed0";
}
// XP2 pending 0x2001f20
void GameCore::AI::CivKnowledge::UnitKilledBy(const GameCore::Unit::Instance * unit, GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2001f20: push   rbp
    0x2001f21: push   r15
    0x2001f23: push   r14
    0x2001f25: push   rbx
    0x2001f26: push   rax
    0x2001f27: mov    r14d,edx
    0x2001f2a: mov    rbx,rsi
    0x2001f2d: mov    rbp,rdi
    0x2001f30: test   rbx,rbx
    0x2001f33: je     2001f72
    0x2001f35: cmp    r14d,0xffffffff
    0x2001f39: je     2001f72
    0x2001f3b: mov    rdi,rbx
    0x2001f3e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2001f43: lea    r15,[rbp+0x668]
    0x2001f4a: cmp    eax,DWORD PTR [rbp+0x6e8]
    0x2001f50: jne    2001f7d
    0x2001f52: movsxd rsi,r14d
    0x2001f55: mov    rdi,r15
    0x2001f58: call   1ee63a0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2001f5d: mov    rdi,rax
    0x2001f60: mov    rsi,rbx
    0x2001f63: add    rsp,0x8
    0x2001f67: pop    rbx
    0x2001f68: pop    r14
    0x2001f6a: pop    r15
    0x2001f6c: pop    rbp
    0x2001f6d: jmp    1e40670 <GameCore::AI::WarKnowledge::EnemyKilledMyUnit(GameCore::Unit::Instance const*)@plt>
    0x2001f72: add    rsp,0x8
    0x2001f76: pop    rbx
    0x2001f77: pop    r14
    0x2001f79: pop    r15
    0x2001f7b: pop    rbp
    0x2001f7c: ret
    0x2001f7d: mov    rdi,rbx
    0x2001f80: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2001f85: movsxd rsi,eax
    0x2001f88: mov    rdi,r15
    0x2001f8b: call   1ee63a0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2001f90: mov    rdi,rax
    0x2001f93: mov    rsi,rbx
    0x2001f96: add    rsp,0x8
    0x2001f9a: pop    rbx
    0x2001f9b: pop    r14
    0x2001f9d: pop    r15
    0x2001f9f: pop    rbp
    0x2001fa0: jmp    1f996c0 <GameCore::AI::WarKnowledge::KilledEnemyUnit(GameCore::Unit::Instance const*)@plt>
    */
    throw "TODO: reconstruct 0x2001f20";
}
// XP2 pending 0x206dfa0
const GameCore::AI::WarKnowledge & GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x206dfa0: add    rdi,0x668
    0x206dfa7: movsxd rsi,esi
    0x206dfaa: jmp    1e8dfb0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    */
    throw "TODO: reconstruct 0x206dfa0";
}
// XP2 pending 0x21aca50
GameCore::AI::WarKnowledge & GameCore::AI::CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes opponent) {
    /* XP2 assembly
    0x21aca50: add    rdi,0x668
    0x21aca57: movsxd rsi,esi
    0x21aca5a: jmp    1ee63a0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x21aca50";
}
// XP2 pending 0x2001fb0
void GameCore::AI::CivKnowledge::InitializePlayer(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2001fb0: push   rbp
    0x2001fb1: push   r15
    0x2001fb3: push   r14
    0x2001fb5: push   rbx
    0x2001fb6: push   rax
    0x2001fb7: mov    r14d,esi
    0x2001fba: mov    r15,rdi
    0x2001fbd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2001fc2: mov    rdi,rax
    0x2001fc5: call   1f71270 <GameCore::Player::Manager::GetPlayerToIndex() const@plt>
    0x2001fca: movsxd rcx,r14d
    0x2001fcd: movsxd rbp,DWORD PTR [rax+rcx*4]
    0x2001fd1: lea    rbx,[r15+0x650]
    0x2001fd8: mov    rdi,rbx
    0x2001fdb: call   1f3cd40 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2001fe0: cmp    ebp,eax
    0x2001fe2: jge    2002016
    0x2001fe4: mov    rdi,rbx
    0x2001fe7: mov    rsi,rbp
    0x2001fea: call   1fa9130 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2001fef: mov    rdi,rax
    0x2001ff2: mov    esi,r14d
    0x2001ff5: call   1fa4d00 <GameCore::AI::PlayerKnowledge::Initialize(GameCore::PlayerTypes)@plt>
    0x2001ffa: add    r15,0x680
    0x2002001: mov    rdi,r15
    0x2002004: mov    esi,r14d
    0x2002007: add    rsp,0x8
    0x200200b: pop    rbx
    0x200200c: pop    r14
    0x200200e: pop    r15
    0x2002010: pop    rbp
    0x2002011: jmp    1efb6c0 <GameCore::AI::TradeKnowledge::Initialize(GameCore::PlayerTypes)@plt>
    0x2002016: add    rsp,0x8
    0x200201a: pop    rbx
    0x200201b: pop    r14
    0x200201d: pop    r15
    0x200201f: pop    rbp
    0x2002020: ret
    */
    throw "TODO: reconstruct 0x2001fb0";
}
// XP2 pending 0x2002030
const GameCore::AI::PlayerKnowledge & GameCore::AI::CivKnowledge::GetPlayerKnowledge(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2002030: push   rbp
    0x2002031: push   rbx
    0x2002032: push   rax
    0x2002033: mov    ebp,esi
    0x2002035: mov    rbx,rdi
    0x2002038: add    rbx,0x650
    0x200203f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2002044: mov    rdi,rax
    0x2002047: call   1f71270 <GameCore::Player::Manager::GetPlayerToIndex() const@plt>
    0x200204c: movsxd rcx,ebp
    0x200204f: movsxd rsi,DWORD PTR [rax+rcx*4]
    0x2002053: mov    rdi,rbx
    0x2002056: call   1f4b4e0 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x200205b: add    rsp,0x8
    0x200205f: pop    rbx
    0x2002060: pop    rbp
    0x2002061: ret
    */
    throw "TODO: reconstruct 0x2002030";
}
// XP2 pending 0x1fcd160
uint GameCore::AI::CivKnowledge::NumKnownCamps() const {
    /* XP2 assembly
    0x1fcd160: add    rdi,0x638
    0x1fcd167: jmp    1e01d10 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x1fcd160";
}
// XP2 pending 0x2167530
const GameCore::AI::CivKnowledge::BarbarianKnowledgeList & GameCore::AI::CivKnowledge::GetKnownBarbCamps() const {
    /* XP2 assembly
    0x2167530: lea    rax,[rdi+0x638]
    0x2167537: ret
    */
    throw "TODO: reconstruct 0x2167530";
}
// XP2 pending 0x21d6870
const GameCore::AI::TradeKnowledge & GameCore::AI::CivKnowledge::GetTradeKnowledge() const {
    /* XP2 assembly
    0x21d6870: lea    rax,[rdi+0x680]
    0x21d6877: ret
    */
    throw "TODO: reconstruct 0x21d6870";
}
// XP2 pending 0x1ffdbe0
AutoVariableString GameCore::AI::CivKnowledge::toString() const {
    /* XP2 assembly
    0x1ffdbe0: push   rbp
    0x1ffdbe1: push   r15
    0x1ffdbe3: push   r14
    0x1ffdbe5: push   r13
    0x1ffdbe7: push   r12
    0x1ffdbe9: push   rbx
    0x1ffdbea: sub    rsp,0x38
    0x1ffdbee: mov    r14,rsi
    0x1ffdbf1: mov    r15,rdi
    0x1ffdbf4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1ffdbf9: mov    edx,DWORD PTR [r14+0x6e8]
    0x1ffdc00: lea    rsi,[rip+0xe001e9]        # 2dfddf0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x2c0>
    0x1ffdc07: xor    eax,eax
    0x1ffdc09: mov    rdi,r15
    0x1ffdc0c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x1ffdc11: mov    rdi,r15
    0x1ffdc14: mov    rsi,r14
    0x1ffdc17: call   1f6b230 <AutoVariableString& operator<< <GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffdc1c: lea    rbp,[r14+0x18]
    0x1ffdc20: lea    r12,[rip+0xe001dd]        # 2dfde04 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x2d4>
    0x1ffdc27: xor    ebx,ebx
    0x1ffdc29: nop    DWORD PTR [rax+0x0]
    0x1ffdc30: xor    eax,eax
    0x1ffdc32: mov    rdi,r15
    0x1ffdc35: mov    rsi,r12
    0x1ffdc38: mov    edx,ebx
    0x1ffdc3a: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffdc3f: mov    rdi,r15
    0x1ffdc42: mov    rsi,rbp
    0x1ffdc45: call   1e50750 <operator<<(AutoVariableString&, GameCore::AI::ArmyKnowledge const&)@plt>
    0x1ffdc4a: add    rbx,0x1
    0x1ffdc4e: add    rbp,0x18
    0x1ffdc52: cmp    rbx,0x40
    0x1ffdc56: jb     1ffdc30
    0x1ffdc58: lea    rax,[r14+0x650]
    0x1ffdc5f: mov    QWORD PTR [rsp+0x28],rax
    0x1ffdc64: mov    QWORD PTR [rsp+0x20],r14
    0x1ffdc69: lea    rbx,[r14+0x668]
    0x1ffdc70: xor    r13d,r13d
    0x1ffdc73: lea    rbp,[rsp+0x18]
    0x1ffdc78: lea    r12,[rsp+0x30]
    0x1ffdc7d: mov    rdi,QWORD PTR [rsp+0x28]
    0x1ffdc82: mov    rsi,r13
    0x1ffdc85: call   1f4b4e0 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffdc8a: mov    rdi,rbp
    0x1ffdc8d: mov    rsi,rax
    0x1ffdc90: call   1e3fbc0 <GameCore::AI::PlayerKnowledge::VictoryProgress() const@plt>
    0x1ffdc95: mov    rdi,rbp
    0x1ffdc98: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffdc9d: cvtss2sd xmm0,xmm0
    0x1ffdca1: mov    al,0x1
    0x1ffdca3: mov    rdi,r15
    0x1ffdca6: lea    rsi,[rip+0xe00161]        # 2dfde0e <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x2de>
    0x1ffdcad: mov    edx,r13d
    0x1ffdcb0: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffdcb5: mov    rdi,rbx
    0x1ffdcb8: mov    rsi,r13
    0x1ffdcbb: call   1e8dfb0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffdcc0: mov    r14,r12
    0x1ffdcc3: mov    rdi,rax
    0x1ffdcc6: call   1e00b60 <GameCore::AI::WarKnowledge::Opponent() const@plt>
    0x1ffdccb: mov    ebp,eax
    0x1ffdccd: mov    rdi,rbx
    0x1ffdcd0: mov    rsi,r13
    0x1ffdcd3: call   1e8dfb0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffdcd8: mov    rdi,r14
    0x1ffdcdb: mov    rsi,rax
    0x1ffdcde: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x1ffdce3: mov    r12,r14
    0x1ffdce6: mov    rdi,r14
    0x1ffdce9: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffdcee: movss  DWORD PTR [rsp+0x8],xmm0
    0x1ffdcf4: mov    r14,rbx
    0x1ffdcf7: mov    rdi,rbx
    0x1ffdcfa: mov    rsi,r13
    0x1ffdcfd: call   1e8dfb0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1ffdd02: lea    rdi,[rsp+0x10]
    0x1ffdd07: mov    rsi,rax
    0x1ffdd0a: call   1e7c010 <GameCore::AI::WarKnowledge::Goal() const@plt>
    0x1ffdd0f: movss  xmm0,DWORD PTR [rsp+0x8]
    0x1ffdd15: cvtss2sd xmm0,xmm0
    0x1ffdd19: movsd  QWORD PTR [rsp+0x8],xmm0
    0x1ffdd1f: lea    rdi,[rsp+0x10]
    0x1ffdd24: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffdd29: cvtss2sd xmm1,xmm0
    0x1ffdd2d: mov    al,0x2
    0x1ffdd2f: mov    rdi,r15
    0x1ffdd32: lea    rsi,[rip+0xe000f0]        # 2dfde29 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x2f9>
    0x1ffdd39: mov    edx,ebp
    0x1ffdd3b: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x1ffdd41: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x1ffdd46: add    r13,0x1
    0x1ffdd4a: cmp    r13,0x40
    0x1ffdd4e: lea    rbp,[rsp+0x18]
    0x1ffdd53: mov    rbx,r14
    0x1ffdd56: jb     1ffdc7d
    0x1ffdd5c: lea    rsi,[rip+0xe000dd]        # 2dfde40 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x310>
    0x1ffdd63: mov    rdi,r15
    0x1ffdd66: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x1ffdd6b: mov    rbx,QWORD PTR [rsp+0x20]
    0x1ffdd70: lea    rsi,[rbx+0x638]
    0x1ffdd77: mov    rdi,r15
    0x1ffdd7a: call   1f40df0 <AutoVariableString& operator<< <GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffdd7f: lea    rsi,[rip+0xe000c3]        # 2dfde49 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x319>
    0x1ffdd86: mov    rdi,r15
    0x1ffdd89: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x1ffdd8e: lea    rsi,[rbx+0x6f0]
    0x1ffdd95: mov    rdi,r15
    0x1ffdd98: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffdd9d: add    rbx,0x708
    0x1ffdda4: mov    rdi,r15
    0x1ffdda7: mov    rsi,rbx
    0x1ffddaa: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffddaf: mov    rax,r15
    0x1ffddb2: add    rsp,0x38
    0x1ffddb6: pop    rbx
    0x1ffddb7: pop    r12
    0x1ffddb9: pop    r13
    0x1ffddbb: pop    r14
    0x1ffddbd: pop    r15
    0x1ffddbf: pop    rbp
    0x1ffddc0: ret
    0x1ffddc1: jmp    1ffddcb
    0x1ffddc3: jmp    1ffddcb
    0x1ffddc5: jmp    1ffddcb
    0x1ffddc7: jmp    1ffddcb
    0x1ffddc9: jmp    1ffddcb
    0x1ffddcb: mov    rbx,rax
    0x1ffddce: mov    rdi,r15
    0x1ffddd1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1ffddd6: mov    rdi,rbx
    0x1ffddd9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1ffdbe0";
}
// XP2 pending 0x2002070
void GameCore::AI::CivKnowledge::LogCivKnowledge() const {
    /* XP2 assembly
    0x2002070: push   rbp
    0x2002071: push   r15
    0x2002073: push   r14
    0x2002075: push   r13
    0x2002077: push   r12
    0x2002079: push   rbx
    0x200207a: sub    rsp,0x28
    0x200207e: mov    rbx,rdi
    0x2002081: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2002086: mov    rcx,QWORD PTR [rax]
    0x2002089: mov    esi,0x17115e42
    0x200208e: mov    rdi,rax
    0x2002091: call   QWORD PTR [rcx+0x48]
    0x2002094: mov    r12,rax
    0x2002097: test   r12,r12
    0x200209a: je     2002331
    0x20020a0: mov    rax,QWORD PTR [r12]
    0x20020a4: mov    rdi,r12
    0x20020a7: call   QWORD PTR [rax+0x38]
    0x20020aa: test   al,al
    0x20020ac: je     2002331
    0x20020b2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20020b7: mov    rdi,rax
    0x20020ba: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20020bf: mov    DWORD PTR [rsp+0x1c],eax
    0x20020c3: lea    rsi,[rip+0xdfac88]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x20020ca: mov    rdi,rsp
    0x20020cd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x20020d2: lea    rdi,[rsp+0x10]
    0x20020d7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20020dc: lea    r13,[rbx+0x6f0]
    0x20020e3: mov    QWORD PTR [rsp+0x20],rbx
    0x20020e8: lea    rbx,[rbx+0x708]
    0x20020ef: xor    ebp,ebp
    0x20020f1: lea    r15,[rsp+0x10]
    0x20020f6: jmp    2002104
    0x20020f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2002100: add    rbp,0x1
    0x2002104: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2002109: mov    rdi,rax
    0x200210c: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2002111: mov    eax,eax
    0x2002113: cmp    rbp,rax
    0x2002116: jae    2002193
    0x2002118: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x200211d: mov    rdi,rax
    0x2002120: mov    esi,ebp
    0x2002122: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2002127: mov    rdi,rax
    0x200212a: call   1e0fa60 <GameCore::Definition::Yield::GetYieldType() const@plt>
    0x200212f: mov    r14,rax
    0x2002132: mov    rdi,r13
    0x2002135: mov    rsi,rbp
    0x2002138: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x200213d: mov    rdi,rax
    0x2002140: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2002145: cvtss2sd xmm0,xmm0
    0x2002149: movsd  QWORD PTR [rsp+0x8],xmm0
    0x200214f: mov    rdi,rbx
    0x2002152: mov    rsi,rbp
    0x2002155: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x200215a: mov    rdi,rax
    0x200215d: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2002162: xorps  xmm1,xmm1
    0x2002165: cvtss2sd xmm1,xmm0
    0x2002169: mov    al,0x2
    0x200216b: mov    rdi,r15
    0x200216e: lea    rsi,[rip+0xdfbce6]        # 2dfde5b <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x32b>
    0x2002175: mov    rdx,r14
    0x2002178: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x200217e: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2002183: mov    rdi,rsp
    0x2002186: mov    rsi,r15
    0x2002189: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x200218e: jmp    2002100
    0x2002193: mov    rax,QWORD PTR [r12]
    0x2002197: mov    r13,QWORD PTR [rax+0x10]
    0x200219b: mov    rbp,QWORD PTR [rsp+0x20]
    0x20021a0: mov    r15d,DWORD PTR [rbp+0x6e8]
    0x20021a7: mov    rdi,rsp
    0x20021aa: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20021af: mov    rbx,rax
    0x20021b2: mov    r14d,DWORD PTR [rsp+0x1c]
    0x20021b7: lea    rsi,[rip+0xdfbcb1]        # 2dfde6f <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x33f>
    0x20021be: xor    eax,eax
    0x20021c0: mov    rdi,r12
    0x20021c3: mov    edx,r14d
    0x20021c6: mov    ecx,r15d
    0x20021c9: mov    r8,rbx
    0x20021cc: call   r13
    0x20021cf: lea    rdi,[rbp+0x680]
    0x20021d6: call   1f9e520 <GameCore::AI::TradeKnowledge::GetBestTradeCity() const@plt>
    0x20021db: mov    rbx,rax
    0x20021de: mov    rax,QWORD PTR [r12]
    0x20021e2: mov    rax,QWORD PTR [rax+0x10]
    0x20021e6: mov    QWORD PTR [rsp+0x8],rax
    0x20021eb: mov    r15d,DWORD PTR [rbp+0x6e8]
    0x20021f2: lea    rdi,[rbx+0x8]
    0x20021f6: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x20021fb: mov    r13d,eax
    0x20021fe: lea    rdi,[rbx+0x58]
    0x2002202: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2002207: cvtss2sd xmm0,xmm0
    0x200220b: lea    rsi,[rip+0xdfbc75]        # 2dfde87 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x357>
    0x2002212: mov    al,0x1
    0x2002214: mov    rdi,r12
    0x2002217: mov    r8d,r13d
    0x200221a: mov    edx,r14d
    0x200221d: mov    ecx,r15d
    0x2002220: call   QWORD PTR [rsp+0x8]
    0x2002224: mov    r15d,r14d
    0x2002227: mov    rdi,rbp
    0x200222a: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x200222f: mov    rbx,rax
    0x2002232: mov    r14,rbp
    0x2002235: mov    rdi,r14
    0x2002238: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x200223d: mov    rbp,rax
    0x2002240: cmp    rbx,rbp
    0x2002243: je     2002271
    0x2002245: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2002250: mov    edx,DWORD PTR [r14+0x6e8]
    0x2002257: mov    rdi,rbx
    0x200225a: mov    esi,r15d
    0x200225d: mov    rcx,r12
    0x2002260: call   1e67bc0 <GameCore::AI::CityKnowledge::LogCityKnowledge(int, GameCore::PlayerTypes, GameCore::Interfaces::ILogFile1*) const@plt>
    0x2002265: add    rbx,0xe0
    0x200226c: cmp    rbp,rbx
    0x200226f: jne    2002250
    0x2002271: lea    rbx,[r14+0x18]
    0x2002275: mov    ebp,0x600
    0x200227a: nop    WORD PTR [rax+rax*1+0x0]
    0x2002280: mov    edx,DWORD PTR [r14+0x6e8]
    0x2002287: mov    rdi,rbx
    0x200228a: mov    esi,r15d
    0x200228d: mov    rcx,r12
    0x2002290: call   1eb9bd0 <GameCore::AI::ArmyKnowledge::LogArmyKnowledge(int, GameCore::PlayerTypes, GameCore::Interfaces::ILogFile1*) const@plt>
    0x2002295: add    rbx,0x18
    0x2002299: add    rbp,0xffffffffffffffe8
    0x200229d: jne    2002280
    0x200229f: lea    rbp,[r14+0x638]
    0x20022a6: mov    rdi,rbp
    0x20022a9: call   1f9bba0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20022ae: mov    rbx,rax
    0x20022b1: mov    rdi,rbp
    0x20022b4: call   1f75e40 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20022b9: mov    rbp,rax
    0x20022bc: cmp    rbx,rbp
    0x20022bf: je     20022df
    0x20022c1: mov    edx,DWORD PTR [r14+0x6e8]
    0x20022c8: mov    rdi,rbx
    0x20022cb: mov    esi,r15d
    0x20022ce: mov    rcx,r12
    0x20022d1: call   1f08d70 <GameCore::AI::BarbarianKnowledge::LogBarbarianKnowledge(int, GameCore::PlayerTypes, GameCore::Interfaces::ILogFile1*) const@plt>
    0x20022d6: add    rbx,0x10
    0x20022da: cmp    rbp,rbx
    0x20022dd: jne    20022c1
    0x20022df: lea    rbp,[r14+0x668]
    0x20022e6: mov    rdi,rbp
    0x20022e9: call   1e01760 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20022ee: mov    rbx,rax
    0x20022f1: mov    rdi,rbp
    0x20022f4: call   1f9f6d0 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20022f9: mov    rbp,rax
    0x20022fc: cmp    rbx,rbp
    0x20022ff: je     200231f
    0x2002301: mov    edx,DWORD PTR [r14+0x6e8]
    0x2002308: mov    rdi,rbx
    0x200230b: mov    esi,r15d
    0x200230e: mov    rcx,r12
    0x2002311: call   1e2a1d0 <GameCore::AI::WarKnowledge::LogWarKnowledge(int, GameCore::PlayerTypes, GameCore::Interfaces::ILogFile1*) const@plt>
    0x2002316: add    rbx,0x10
    0x200231a: cmp    rbp,rbx
    0x200231d: jne    2002301
    0x200231f: lea    rdi,[rsp+0x10]
    0x2002324: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2002329: mov    rdi,rsp
    0x200232c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2002331: add    rsp,0x28
    0x2002335: pop    rbx
    0x2002336: pop    r12
    0x2002338: pop    r13
    0x200233a: pop    r14
    0x200233c: pop    r15
    0x200233e: pop    rbp
    0x200233f: ret
    0x2002340: jmp    2002353
    0x2002342: jmp    2002353
    0x2002344: jmp    2002353
    0x2002346: mov    rbx,rax
    0x2002349: jmp    2002360
    0x200234b: jmp    2002353
    0x200234d: jmp    2002353
    0x200234f: jmp    2002353
    0x2002351: jmp    2002353
    0x2002353: mov    rbx,rax
    0x2002356: lea    rdi,[rsp+0x10]
    0x200235b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2002360: mov    rdi,rsp
    0x2002363: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2002368: mov    rdi,rbx
    0x200236b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2002070";
}
// XP2 pending 0x1ffd430
void GameCore::AI::CivKnowledge::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x1ffd430: push   rbp
    0x1ffd431: push   r15
    0x1ffd433: push   r14
    0x1ffd435: push   r13
    0x1ffd437: push   r12
    0x1ffd439: push   rbx
    0x1ffd43a: sub    rsp,0x38
    0x1ffd43e: mov    r14,rsi
    0x1ffd441: mov    r12,rdi
    0x1ffd444: lea    rsi,[rsp+0xc]
    0x1ffd449: mov    rdi,r14
    0x1ffd44c: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x1ffd451: lea    rsi,[rsp+0x34]
    0x1ffd456: mov    rdi,r14
    0x1ffd459: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x1ffd45e: mov    eax,DWORD PTR [rsp+0x34]
    0x1ffd462: mov    DWORD PTR [r12+0x6e8],eax
    0x1ffd46a: mov    rdi,r14
    0x1ffd46d: mov    rsi,r12
    0x1ffd470: call   1efa540 <Serialization::IStream& Serialization::operator>><GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1ffd475: lea    rsi,[r12+0x638]
    0x1ffd47d: mov    rdi,r14
    0x1ffd480: call   1f9d370 <Serialization::IStream& Serialization::operator>><GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1ffd485: lea    r15,[r12+0x650]
    0x1ffd48d: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffd491: mov    DWORD PTR [rsp+0x18],0x3
    0x1ffd499: lea    rcx,[rsp+0x18]
    0x1ffd49e: mov    rdi,r14
    0x1ffd4a1: mov    rsi,r15
    0x1ffd4a4: mov    r8,r15
    0x1ffd4a7: call   1f68710 <Serialization::IStream& Serialization::ReadVersioned<Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >&>(Serialization::IStream&, Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >&, int, int&&, Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1ffd4ac: lea    rbx,[r12+0x618]
    0x1ffd4b4: mov    DWORD PTR [rsp+0x18],0x0
    0x1ffd4bc: lea    rsi,[rsp+0x18]
    0x1ffd4c1: mov    rdi,rbx
    0x1ffd4c4: call   1f7abe0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::Reset(int const&)@plt>
    0x1ffd4c9: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffd4cd: mov    DWORD PTR [rsp+0x18],0x7
    0x1ffd4d5: lea    rcx,[rsp+0x18]
    0x1ffd4da: mov    rdi,r14
    0x1ffd4dd: mov    rsi,rbx
    0x1ffd4e0: mov    r8,rbx
    0x1ffd4e3: call   1e28ce0 <Serialization::IStream& Serialization::ReadVersioned<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>&>(Serialization::IStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>&, int, int&&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>&)@plt>
    0x1ffd4e8: lea    rbx,[r12+0x668]
    0x1ffd4f0: mov    edx,DWORD PTR [rsp+0xc]
    0x1ffd4f4: mov    DWORD PTR [rsp+0x18],0x4
    0x1ffd4fc: lea    rcx,[rsp+0x18]
    0x1ffd501: mov    rdi,r14
    0x1ffd504: mov    rsi,rbx
    0x1ffd507: mov    r8,rbx
    0x1ffd50a: call   1e18b10 <Serialization::IStream& Serialization::ReadVersioned<Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >&>(Serialization::IStream&, Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >&, int, int&&, Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1ffd50f: lea    rsi,[r12+0x18]
    0x1ffd514: mov    edx,0x40
    0x1ffd519: mov    rdi,r14
    0x1ffd51c: call   1f7bdf0 <int Serialization::ReadArray<GameCore::AI::ArmyKnowledge>(Serialization::IStream&, GameCore::AI::ArmyKnowledge*, unsigned long)@plt>
    0x1ffd521: lea    rax,[r12+0x680]
    0x1ffd529: cmp    DWORD PTR [rsp+0xc],0x6
    0x1ffd52e: jb     1ffd53d
    0x1ffd530: mov    rdi,r14
    0x1ffd533: mov    rsi,rax
    0x1ffd536: call   1f5c380 <Serialization::operator>>(Serialization::IStream&, GameCore::AI::TradeKnowledge&)@plt>
    0x1ffd53b: jmp    1ffd54d
    0x1ffd53d: mov    esi,DWORD PTR [r12+0x6e8]
    0x1ffd545: mov    rdi,rax
    0x1ffd548: call   1efb6c0 <GameCore::AI::TradeKnowledge::Initialize(GameCore::PlayerTypes)@plt>
    0x1ffd54d: lea    r13,[rsp+0x18]
    0x1ffd552: mov    rdi,r13
    0x1ffd555: call   1e60120 <GameCore::AI::PlayerKnowledge::PlayerKnowledge()@plt>
    0x1ffd55a: mov    esi,0x40
    0x1ffd55f: mov    rdi,r15
    0x1ffd562: mov    rdx,r13
    0x1ffd565: call   1e2e810 <Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, GameCore::AI::PlayerKnowledge const&)@plt>
    0x1ffd56a: lea    r15,[rsp+0x18]
    0x1ffd56f: mov    rdi,r15
    0x1ffd572: call   1ec6d60 <GameCore::AI::WarKnowledge::WarKnowledge()@plt>
    0x1ffd577: mov    esi,0x40
    0x1ffd57c: mov    rdi,rbx
    0x1ffd57f: mov    rdx,r15
    0x1ffd582: call   1e8b930 <Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, GameCore::AI::WarKnowledge const&)@plt>
    0x1ffd587: lea    r15,[r12+0x6f0]
    0x1ffd58f: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd594: mov    rdi,rax
    0x1ffd597: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ffd59c: mov    ebx,eax
    0x1ffd59e: lea    r13,[rsp+0x18]
    0x1ffd5a3: xor    esi,esi
    0x1ffd5a5: mov    rdi,r13
    0x1ffd5a8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffd5ad: mov    rdi,r15
    0x1ffd5b0: mov    esi,ebx
    0x1ffd5b2: mov    rdx,r13
    0x1ffd5b5: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1ffd5ba: add    r12,0x708
    0x1ffd5c1: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd5c6: mov    rdi,rax
    0x1ffd5c9: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ffd5ce: mov    ebx,eax
    0x1ffd5d0: lea    r13,[rsp+0x18]
    0x1ffd5d5: xor    esi,esi
    0x1ffd5d7: mov    rdi,r13
    0x1ffd5da: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffd5df: mov    rdi,r12
    0x1ffd5e2: mov    esi,ebx
    0x1ffd5e4: mov    rdx,r13
    0x1ffd5e7: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1ffd5ec: cmp    DWORD PTR [rsp+0xc],0x4
    0x1ffd5f1: ja     1ffd6ad
    0x1ffd5f7: lea    rdi,[rsp+0x18]
    0x1ffd5fc: call   1e9e2d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ffd601: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd606: mov    rdi,rax
    0x1ffd609: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ffd60e: mov    DWORD PTR [rsp+0x10],0x0
    0x1ffd616: lea    rdi,[rsp+0x18]
    0x1ffd61b: lea    rdx,[rsp+0x10]
    0x1ffd620: mov    esi,eax
    0x1ffd622: call   1e35830 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, float const&)@plt>
    0x1ffd627: lea    rdi,[rsp+0x18]
    0x1ffd62c: call   1ef03e0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1ffd631: mov    rbx,rax
    0x1ffd634: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd639: mov    ecx,DWORD PTR [rsp+0xc]
    0x1ffd63d: mov    DWORD PTR [rsp+0x10],0x2
    0x1ffd645: mov    DWORD PTR [rsp+0x14],0x0
    0x1ffd64d: lea    r8,[rsp+0x10]
    0x1ffd652: lea    r9,[rsp+0x14]
    0x1ffd657: mov    rdi,r14
    0x1ffd65a: mov    rsi,rbx
    0x1ffd65d: mov    rdx,rax
    0x1ffd660: call   1ef40e0 <bool Serialization::ReadIndexHashArrayVersioned<float, float, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, float*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, int, int&&, float&&)@plt>
    0x1ffd665: lea    rdi,[rsp+0x18]
    0x1ffd66a: call   1ef03e0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1ffd66f: mov    rbx,rax
    0x1ffd672: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd677: mov    ecx,DWORD PTR [rsp+0xc]
    0x1ffd67b: mov    DWORD PTR [rsp+0x10],0x2
    0x1ffd683: mov    DWORD PTR [rsp+0x14],0x0
    0x1ffd68b: lea    r8,[rsp+0x10]
    0x1ffd690: lea    r9,[rsp+0x14]
    0x1ffd695: mov    rdi,r14
    0x1ffd698: mov    rsi,rbx
    0x1ffd69b: mov    rdx,rax
    0x1ffd69e: call   1ef40e0 <bool Serialization::ReadIndexHashArrayVersioned<float, float, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, float*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, int, int&&, float&&)@plt>
    0x1ffd6a3: lea    rdi,[rsp+0x18]
    0x1ffd6a8: call   1e8b8d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffd6ad: mov    rdi,r15
    0x1ffd6b0: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1ffd6b5: mov    r15,rax
    0x1ffd6b8: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd6bd: mov    rbx,rax
    0x1ffd6c0: mov    ebp,DWORD PTR [rsp+0xc]
    0x1ffd6c4: mov    DWORD PTR [rsp+0x18],0x5
    0x1ffd6cc: lea    r13,[rsp+0x10]
    0x1ffd6d1: xor    esi,esi
    0x1ffd6d3: mov    rdi,r13
    0x1ffd6d6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffd6db: lea    r8,[rsp+0x18]
    0x1ffd6e0: mov    rdi,r14
    0x1ffd6e3: mov    rsi,r15
    0x1ffd6e6: mov    rdx,rbx
    0x1ffd6e9: mov    ecx,ebp
    0x1ffd6eb: mov    r9,r13
    0x1ffd6ee: call   1f68520 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1ffd6f3: mov    rdi,r12
    0x1ffd6f6: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x1ffd6fb: mov    r15,rax
    0x1ffd6fe: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd703: mov    rbp,rax
    0x1ffd706: mov    ebx,DWORD PTR [rsp+0xc]
    0x1ffd70a: mov    DWORD PTR [rsp+0x18],0x5
    0x1ffd712: lea    r12,[rsp+0x10]
    0x1ffd717: xor    esi,esi
    0x1ffd719: mov    rdi,r12
    0x1ffd71c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ffd721: lea    r8,[rsp+0x18]
    0x1ffd726: mov    rdi,r14
    0x1ffd729: mov    rsi,r15
    0x1ffd72c: mov    rdx,rbp
    0x1ffd72f: mov    ecx,ebx
    0x1ffd731: mov    r9,r12
    0x1ffd734: call   1f68520 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x1ffd739: add    rsp,0x38
    0x1ffd73d: pop    rbx
    0x1ffd73e: pop    r12
    0x1ffd740: pop    r13
    0x1ffd742: pop    r14
    0x1ffd744: pop    r15
    0x1ffd746: pop    rbp
    0x1ffd747: ret
    0x1ffd748: jmp    1ffd74e
    0x1ffd74a: jmp    1ffd74e
    0x1ffd74c: jmp    1ffd74e
    0x1ffd74e: mov    rbx,rax
    0x1ffd751: lea    rdi,[rsp+0x18]
    0x1ffd756: call   1e8b8d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1ffd75b: mov    rdi,rbx
    0x1ffd75e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1ffd430";
}
// XP2 pending 0x1ffd320
void GameCore::AI::CivKnowledge::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x1ffd320: push   r15
    0x1ffd322: push   r14
    0x1ffd324: push   rbx
    0x1ffd325: sub    rsp,0x10
    0x1ffd329: mov    r14,rsi
    0x1ffd32c: mov    rbx,rdi
    0x1ffd32f: mov    DWORD PTR [rsp+0xc],0x7
    0x1ffd337: lea    rsi,[rsp+0xc]
    0x1ffd33c: mov    rdi,r14
    0x1ffd33f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x1ffd344: lea    rsi,[rbx+0x6e8]
    0x1ffd34b: mov    rdi,r14
    0x1ffd34e: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x1ffd353: mov    rdi,r14
    0x1ffd356: mov    rsi,rbx
    0x1ffd359: call   1f92dc0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffd35e: lea    rsi,[rbx+0x638]
    0x1ffd365: mov    rdi,r14
    0x1ffd368: call   1f4a9c0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffd36d: lea    rsi,[rbx+0x650]
    0x1ffd374: mov    rdi,r14
    0x1ffd377: call   1f7aaa0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffd37c: lea    rsi,[rbx+0x618]
    0x1ffd383: mov    rdi,r14
    0x1ffd386: call   1ebf8d0 <Serialization::OStream& Serialization::operator<< <int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions>(Serialization::OStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> const&)@plt>
    0x1ffd38b: lea    rsi,[rbx+0x668]
    0x1ffd392: mov    rdi,r14
    0x1ffd395: call   1e461f0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffd39a: lea    rsi,[rbx+0x18]
    0x1ffd39e: mov    edx,0x40
    0x1ffd3a3: mov    rdi,r14
    0x1ffd3a6: call   1f21d20 <bool Serialization::WriteArray<GameCore::AI::ArmyKnowledge>(Serialization::OStream&, GameCore::AI::ArmyKnowledge const*, unsigned long)@plt>
    0x1ffd3ab: lea    rsi,[rbx+0x680]
    0x1ffd3b2: mov    rdi,r14
    0x1ffd3b5: call   1ea2c70 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::TradeKnowledge const&)@plt>
    0x1ffd3ba: lea    rdi,[rbx+0x6f0]
    0x1ffd3c1: call   1e01130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x1ffd3c6: mov    r15,rax
    0x1ffd3c9: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd3ce: mov    rdi,r14
    0x1ffd3d1: mov    rsi,r15
    0x1ffd3d4: mov    rdx,rax
    0x1ffd3d7: call   1f98670 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x1ffd3dc: add    rbx,0x708
    0x1ffd3e3: mov    rdi,rbx
    0x1ffd3e6: call   1e01130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x1ffd3eb: mov    rbx,rax
    0x1ffd3ee: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffd3f3: mov    rdi,r14
    0x1ffd3f6: mov    rsi,rbx
    0x1ffd3f9: mov    rdx,rax
    0x1ffd3fc: call   1f98670 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x1ffd401: add    rsp,0x10
    0x1ffd405: pop    rbx
    0x1ffd406: pop    r14
    0x1ffd408: pop    r15
    0x1ffd40a: ret
    */
    throw "TODO: reconstruct 0x1ffd320";
}
// XP2 pending 0x2000e90
void GameCore::AI::CivKnowledge::GenerateCalculatedValues() {
    /* XP2 assembly
    0x2000e90: push   rbp
    0x2000e91: push   r15
    0x2000e93: push   r14
    0x2000e95: push   r13
    0x2000e97: push   r12
    0x2000e99: push   rbx
    0x2000e9a: sub    rsp,0x18
    0x2000e9e: mov    r13,rdi
    0x2000ea1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2000ea6: mov    esi,DWORD PTR [r13+0x6e8]
    0x2000ead: mov    rdi,rax
    0x2000eb0: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2000eb5: mov    rdi,rax
    0x2000eb8: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2000ebd: mov    QWORD PTR [rsp+0x10],rax
    0x2000ec2: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2000ec7: mov    rdi,rax
    0x2000eca: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2000ecf: test   eax,eax
    0x2000ed1: jle    2000f9a
    0x2000ed7: lea    rax,[r13+0x618]
    0x2000ede: mov    QWORD PTR [rsp+0x8],rax
    0x2000ee3: xor    r12d,r12d
    0x2000ee6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2000ef0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2000ef5: mov    rdi,rax
    0x2000ef8: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2000efd: mov    rbx,rax
    0x2000f00: mov    rdi,rbx
    0x2000f03: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2000f08: mov    rbp,rax
    0x2000f0b: mov    rdi,rbx
    0x2000f0e: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2000f13: mov    rbx,rax
    0x2000f16: mov    r14d,0x0
    0x2000f1c: cmp    rbp,rbx
    0x2000f1f: je     2000f70
    0x2000f21: xor    r14d,r14d
    0x2000f24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000f30: mov    r15d,DWORD PTR [rbp+0x0]
    0x2000f34: cmp    r15d,DWORD PTR [r13+0x6e8]
    0x2000f3b: je     2000f67
    0x2000f3d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2000f42: mov    esi,r15d
    0x2000f45: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2000f4a: test   al,al
    0x2000f4c: je     2000f67
    0x2000f4e: mov    rdi,r13
    0x2000f51: mov    esi,r15d
    0x2000f54: call   1e32040 <GameCore::AI::CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes) const@plt>
    0x2000f59: mov    rdi,rax
    0x2000f5c: mov    esi,r12d
    0x2000f5f: call   1e99970 <GameCore::AI::ArmyKnowledge::operator[](unsigned int) const@plt>
    0x2000f64: add    r14d,eax
    0x2000f67: add    rbp,0x4
    0x2000f6b: cmp    rbx,rbp
    0x2000f6e: jne    2000f30
    0x2000f70: mov    rdi,QWORD PTR [rsp+0x8]
    0x2000f75: mov    esi,r12d
    0x2000f78: call   1ee9300 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::operator[](int)@plt>
    0x2000f7d: mov    DWORD PTR [rax],r14d
    0x2000f80: add    r12d,0x1
    0x2000f84: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2000f89: mov    rdi,rax
    0x2000f8c: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2000f91: cmp    r12d,eax
    0x2000f94: jl     2000ef0
    0x2000f9a: add    rsp,0x18
    0x2000f9e: pop    rbx
    0x2000f9f: pop    r12
    0x2000fa1: pop    r13
    0x2000fa3: pop    r14
    0x2000fa5: pop    r15
    0x2000fa7: pop    rbp
    0x2000fa8: ret
    */
    throw "TODO: reconstruct 0x2000e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CivKnowledge::ArmyUnitInfo
// XP2 pending 0x20086c0
GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::AI::CivKnowledge::ArmyUnitInfo &&) {
    /* XP2 assembly
    0x20086c0: mov    rax,QWORD PTR [rsi]
    0x20086c3: mov    QWORD PTR [rdi],rax
    0x20086c6: add    rdi,0x8
    0x20086ca: add    rsi,0x8
    0x20086ce: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x20086c0";
}
// XP2 pending 0x216fc90
GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(const GameCore::AI::CivKnowledge::ArmyUnitInfo &) {
    /* XP2 assembly
    0x216fc90: mov    rax,QWORD PTR [rsi]
    0x216fc93: mov    QWORD PTR [rdi],rax
    0x216fc96: add    rdi,0x8
    0x216fc9a: add    rsi,0x8
    0x216fc9e: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x216fc90";
}
// XP2 pending 0x2004570
GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, uint num) {
    /* XP2 assembly
    0x2004570: mov    DWORD PTR [rdi],esi
    0x2004572: mov    DWORD PTR [rdi+0x4],edx
    0x2004575: add    rdi,0x8
    0x2004579: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    throw "TODO: reconstruct 0x2004570";
}
// XP2 pending 0x20045e0
GameCore::AI::CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, const GameCore::PlotCoord & location) {
    /* XP2 assembly
    0x20045e0: mov    DWORD PTR [rdi],esi
    0x20045e2: mov    DWORD PTR [rdi+0x4],0x1
    0x20045e9: add    rdi,0x8
    0x20045ed: mov    rsi,rdx
    0x20045f0: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x20045e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DistrictDefenses
// XP2 pending 0x2006820
GameCore::AI::DistrictDefenses::DistrictDefenses() {
    /* XP2 assembly
    0x2006820: push   rbx
    0x2006821: mov    rbx,rdi
    0x2006824: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2006829: lea    rdi,[rbx+0xc]
    0x200682d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2006832: lea    rdi,[rbx+0x14]
    0x2006836: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x200683b: lea    rdi,[rbx+0x18]
    0x200683f: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2006844: add    rbx,0x1c
    0x2006848: mov    rdi,rbx
    0x200684b: pop    rbx
    0x200684c: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x2006820";
}
// XP2 pending 0x20068e0
GameCore::AI::DistrictDefenses::DistrictDefenses(GameCore::AI::DistrictDefenses &&) {
    /* XP2 assembly
    0x20068e0: push   r14
    0x20068e2: push   rbx
    0x20068e3: push   rax
    0x20068e4: mov    r14,rsi
    0x20068e7: mov    rbx,rdi
    0x20068ea: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x20068ef: mov    eax,DWORD PTR [r14+0x8]
    0x20068f3: mov    DWORD PTR [rbx+0x8],eax
    0x20068f6: lea    rdi,[rbx+0xc]
    0x20068fa: lea    rsi,[r14+0xc]
    0x20068fe: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2006903: lea    rdi,[rbx+0x14]
    0x2006907: lea    rsi,[r14+0x14]
    0x200690b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2006910: lea    rdi,[rbx+0x18]
    0x2006914: lea    rsi,[r14+0x18]
    0x2006918: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x200691d: add    rbx,0x1c
    0x2006921: add    r14,0x1c
    0x2006925: mov    rdi,rbx
    0x2006928: mov    rsi,r14
    0x200692b: add    rsp,0x8
    0x200692f: pop    rbx
    0x2006930: pop    r14
    0x2006932: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x20068e0";
}
// XP2 pending 0x216fb20
GameCore::AI::DistrictDefenses::DistrictDefenses(const GameCore::AI::DistrictDefenses &) {
    /* XP2 assembly
    0x216fb20: push   r14
    0x216fb22: push   rbx
    0x216fb23: push   rax
    0x216fb24: mov    r14,rsi
    0x216fb27: mov    rbx,rdi
    0x216fb2a: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x216fb2f: mov    eax,DWORD PTR [r14+0x8]
    0x216fb33: mov    DWORD PTR [rbx+0x8],eax
    0x216fb36: lea    rdi,[rbx+0xc]
    0x216fb3a: lea    rsi,[r14+0xc]
    0x216fb3e: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x216fb43: lea    rdi,[rbx+0x14]
    0x216fb47: lea    rsi,[r14+0x14]
    0x216fb4b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x216fb50: lea    rdi,[rbx+0x18]
    0x216fb54: lea    rsi,[r14+0x18]
    0x216fb58: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x216fb5d: add    rbx,0x1c
    0x216fb61: add    r14,0x1c
    0x216fb65: mov    rdi,rbx
    0x216fb68: mov    rsi,r14
    0x216fb6b: add    rsp,0x8
    0x216fb6f: pop    rbx
    0x216fb70: pop    r14
    0x216fb72: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x216fb20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerKnowledge
// XP2 pending 0x20081e0
GameCore::AI::PlayerKnowledge::PlayerKnowledge(GameCore::AI::PlayerKnowledge &&) {
    /* XP2 assembly
    0x20081e0: mov    eax,DWORD PTR [rsi]
    0x20081e2: mov    DWORD PTR [rdi],eax
    0x20081e4: add    rdi,0x4
    0x20081e8: add    rsi,0x4
    0x20081ec: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x20081e0";
}
// XP2 pending 0x2008c40
GameCore::AI::PlayerKnowledge::PlayerKnowledge(const GameCore::AI::PlayerKnowledge &) {
    /* XP2 assembly
    0x2008c40: mov    eax,DWORD PTR [rsi]
    0x2008c42: mov    DWORD PTR [rdi],eax
    0x2008c44: add    rdi,0x4
    0x2008c48: add    rsi,0x4
    0x2008c4c: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x2008c40";
}
// XP2 pending 0x1fffab0
GameCore::AI::PlayerKnowledge::PlayerKnowledge() {
    /* XP2 assembly
    0x1fffab0: mov    DWORD PTR [rdi],0xffffffff
    0x1fffab6: add    rdi,0x4
    0x1fffaba: xor    esi,esi
    0x1fffabc: jmp    1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    */
    throw "TODO: reconstruct 0x1fffab0";
}
// XP2 pending 0x2003e10
void GameCore::AI::PlayerKnowledge::Initialize(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2003e10: mov    DWORD PTR [rdi],esi
    0x2003e12: ret
    */
    throw "TODO: reconstruct 0x2003e10";
}
// XP2 pending 0x1fffad0
void GameCore::AI::PlayerKnowledge::Update() {
    /* XP2 assembly
    0x1fffad0: push   rbp
    0x1fffad1: push   r15
    0x1fffad3: push   r14
    0x1fffad5: push   r13
    0x1fffad7: push   r12
    0x1fffad9: push   rbx
    0x1fffada: sub    rsp,0x28
    0x1fffade: mov    rbx,rdi
    0x1fffae1: cmp    DWORD PTR [rbx],0xffffffff
    0x1fffae4: je     1fffbcd
    0x1fffaea: lea    rdi,[rbx+0x4]
    0x1fffaee: xor    esi,esi
    0x1fffaf0: mov    QWORD PTR [rsp+0x8],rdi
    0x1fffaf5: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x1fffafa: mov    edi,DWORD PTR [rbx]
    0x1fffafc: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fffb01: mov    rbx,rax
    0x1fffb04: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fffb09: mov    rdi,rax
    0x1fffb0c: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x1fffb11: mov    rdi,rax
    0x1fffb14: call   1eb20f0 <GameCore::Game::VictoryManager::GetVictoryRequirements() const@plt>
    0x1fffb19: mov    r13,QWORD PTR [rax]
    0x1fffb1c: mov    r12,QWORD PTR [rax+0x8]
    0x1fffb20: cmp    r13,r12
    0x1fffb23: je     1fffbcd
    0x1fffb29: nop    DWORD PTR [rax+0x0]
    0x1fffb30: mov    ebp,DWORD PTR [r13+0x0]
    0x1fffb34: mov    rdi,rbx
    0x1fffb37: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x1fffb3c: cmp    ebp,eax
    0x1fffb3e: jne    1fffbc0
    0x1fffb44: mov    rdi,QWORD PTR [r13+0x10]
    0x1fffb48: test   rdi,rdi
    0x1fffb4b: je     1fffbc0
    0x1fffb4d: mov    rax,QWORD PTR [rdi]
    0x1fffb50: lea    rsi,[rsp+0x4]
    0x1fffb55: mov    rdx,rsp
    0x1fffb58: call   QWORD PTR [rax+0x60]
    0x1fffb5b: test   al,al
    0x1fffb5d: je     1fffbc0
    0x1fffb5f: mov    eax,DWORD PTR [rsp]
    0x1fffb62: test   eax,eax
    0x1fffb64: jle    1fffbc0
    0x1fffb66: mov    esi,DWORD PTR [rsp+0x4]
    0x1fffb6a: lea    rbp,[rsp+0x18]
    0x1fffb6f: mov    rdi,rbp
    0x1fffb72: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffb77: mov    esi,DWORD PTR [rsp]
    0x1fffb7a: lea    r15,[rsp+0x10]
    0x1fffb7f: mov    rdi,r15
    0x1fffb82: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffb87: lea    r14,[rsp+0x20]
    0x1fffb8c: mov    rdi,r14
    0x1fffb8f: mov    rsi,rbp
    0x1fffb92: mov    rdx,r15
    0x1fffb95: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x1fffb9a: mov    rbp,QWORD PTR [rsp+0x8]
    0x1fffb9f: mov    rdi,rbp
    0x1fffba2: mov    rsi,r14
    0x1fffba5: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x1fffbaa: test   al,al
    0x1fffbac: mov    rsi,rbp
    0x1fffbaf: cmovne rsi,r14
    0x1fffbb3: mov    rdi,rbp
    0x1fffbb6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fffbbb: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fffbc0: add    r13,0x30
    0x1fffbc4: cmp    r12,r13
    0x1fffbc7: jne    1fffb30
    0x1fffbcd: add    rsp,0x28
    0x1fffbd1: pop    rbx
    0x1fffbd2: pop    r12
    0x1fffbd4: pop    r13
    0x1fffbd6: pop    r14
    0x1fffbd8: pop    r15
    0x1fffbda: pop    rbp
    0x1fffbdb: ret
    */
    throw "TODO: reconstruct 0x1fffad0";
}
// XP2 pending 0x20046c0
GameCore::FixedPoint GameCore::AI::PlayerKnowledge::VictoryProgress() const {
    /* XP2 assembly
    0x20046c0: push   rbx
    0x20046c1: mov    rbx,rdi
    0x20046c4: add    rsi,0x4
    0x20046c8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20046cd: mov    rax,rbx
    0x20046d0: pop    rbx
    0x20046d1: ret
    */
    throw "TODO: reconstruct 0x20046c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TradeKnowledge
// XP2 pending 0x21b1070
GameCore::AI::TradeKnowledge & GameCore::AI::TradeKnowledge::operator=(const GameCore::AI::TradeKnowledge &) {
    /* XP2 assembly
    0x21b1070: push   r14
    0x21b1072: push   rbx
    0x21b1073: push   rax
    0x21b1074: mov    r14,rsi
    0x21b1077: mov    rbx,rdi
    0x21b107a: call   1f4d8a0 <GameCore::AI::CityTradeInfo::operator=(GameCore::AI::CityTradeInfo const&)@plt>
    0x21b107f: mov    eax,DWORD PTR [r14+0x60]
    0x21b1083: mov    DWORD PTR [rbx+0x60],eax
    0x21b1086: mov    rax,rbx
    0x21b1089: add    rsp,0x8
    0x21b108d: pop    rbx
    0x21b108e: pop    r14
    0x21b1090: ret
    */
    throw "TODO: reconstruct 0x21b1070";
}
// XP2 pending 0x1fffc90
GameCore::AI::TradeKnowledge::TradeKnowledge() {
    /* XP2 assembly
    0x1fffc90: push   rbx
    0x1fffc91: mov    rbx,rdi
    0x1fffc94: call   1fb7e90 <GameCore::AI::CityTradeInfo::CityTradeInfo()@plt>
    0x1fffc99: mov    DWORD PTR [rbx+0x60],0xffffffff
    0x1fffca0: pop    rbx
    0x1fffca1: ret
    */
    throw "TODO: reconstruct 0x1fffc90";
}
// XP2 pending 0x1fffcb0
GameCore::AI::TradeKnowledge::~TradeKnowledge() {
    /* XP2 assembly
    0x1fffcb0: jmp    1ec65e0 <GameCore::AI::CityTradeInfo::~CityTradeInfo()@plt>
    */
    throw "TODO: reconstruct 0x1fffcb0";
}
// XP2 pending 0x1fffcc0
void GameCore::AI::TradeKnowledge::Initialize(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x1fffcc0: mov    DWORD PTR [rdi+0x60],esi
    0x1fffcc3: ret
    */
    throw "TODO: reconstruct 0x1fffcc0";
}
// XP2 pending 0x1fffcd0
void GameCore::AI::TradeKnowledge::Uninitialize() {
    /* XP2 assembly
    0x1fffcd0: mov    DWORD PTR [rdi+0x60],0xffffffff
    0x1fffcd7: ret
    */
    throw "TODO: reconstruct 0x1fffcd0";
}
// XP2 pending 0x1fffce0
void GameCore::AI::TradeKnowledge::IncrementTurn() {
    /* XP2 assembly
    0x1fffce0: jmp    1f68bd0 <GameCore::AI::TradeKnowledge::CalculateBestTradeRouteValue()@plt>
    */
    throw "TODO: reconstruct 0x1fffce0";
}
// XP2 pending 0x2000340
void GameCore::AI::TradeKnowledge::DoTurnActivate() {
    /* XP2 assembly
    0x2000340: jmp    1f68bd0 <GameCore::AI::TradeKnowledge::CalculateBestTradeRouteValue()@plt>
    */
    throw "TODO: reconstruct 0x2000340";
}
// XP2 pending 0x2000350
void GameCore::AI::TradeKnowledge::Reset() {
    /* XP2 assembly
    0x2000350: jmp    1f3d860 <GameCore::AI::CityTradeInfo::Clear()@plt>
    */
    throw "TODO: reconstruct 0x2000350";
}
// XP2 pending 0x2004750
const GameCore::AI::CityTradeInfo & GameCore::AI::TradeKnowledge::GetBestTradeCity() const {
    /* XP2 assembly
    0x2004750: mov    rax,rdi
    0x2004753: ret
    */
    throw "TODO: reconstruct 0x2004750";
}
// XP2 pending 0x2000360
AutoVariableString GameCore::AI::TradeKnowledge::toString() const {
    /* XP2 assembly
    0x2000360: push   rbx
    0x2000361: mov    rbx,rdi
    0x2000364: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2000369: mov    rax,rbx
    0x200036c: pop    rbx
    0x200036d: ret
    */
    throw "TODO: reconstruct 0x2000360";
}
// XP2 pending 0x1fffcf0
void GameCore::AI::TradeKnowledge::CalculateBestTradeRouteValue() {
    /* XP2 assembly
    0x1fffcf0: push   rbp
    0x1fffcf1: mov    rbp,rsp
    0x1fffcf4: push   r15
    0x1fffcf6: push   r14
    0x1fffcf8: push   r13
    0x1fffcfa: push   r12
    0x1fffcfc: push   rbx
    0x1fffcfd: sub    rsp,0x178
    0x1fffd04: mov    r12,rdi
    0x1fffd07: call   1f3d860 <GameCore::AI::CityTradeInfo::Clear()@plt>
    0x1fffd0c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fffd11: mov    esi,DWORD PTR [r12+0x60]
    0x1fffd16: mov    rdi,rax
    0x1fffd19: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x1fffd1e: mov    r13,rax
    0x1fffd21: test   r13,r13
    0x1fffd24: je     20002da
    0x1fffd2a: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1fffd2f: mov    rdi,rax
    0x1fffd32: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1fffd37: mov    r14d,eax
    0x1fffd3a: lea    rax,[r14*4+0xf]
    0x1fffd42: movabs rbx,0x7fffffff0
    0x1fffd4c: and    rbx,rax
    0x1fffd4f: mov    rsi,rsp
    0x1fffd52: sub    rsi,rbx
    0x1fffd55: mov    rsp,rsi
    0x1fffd58: lea    rdi,[rbp-0x110]
    0x1fffd5f: mov    rdx,r14
    0x1fffd62: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x1fffd67: mov    rsi,rsp
    0x1fffd6a: sub    rsi,rbx
    0x1fffd6d: mov    rsp,rsi
    0x1fffd70: lea    rdi,[rbp-0x198]
    0x1fffd77: mov    rdx,r14
    0x1fffd7a: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x1fffd7f: lea    rdi,[rbp-0x170]
    0x1fffd86: call   1fb7e90 <GameCore::AI::CityTradeInfo::CityTradeInfo()@plt>
    0x1fffd8b: mov    rdi,r13
    0x1fffd8e: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fffd93: mov    rdi,rax
    0x1fffd96: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x1fffd9b: mov    rbx,rax
    0x1fffd9e: mov    rdi,rbx
    0x1fffda1: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x1fffda6: mov    QWORD PTR [rbp-0x60],rax
    0x1fffdaa: mov    rdi,rbx
    0x1fffdad: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x1fffdb2: mov    QWORD PTR [rbp-0x68],rax
    0x1fffdb6: lea    rdi,[rbp-0x60]
    0x1fffdba: lea    rsi,[rbp-0x68]
    0x1fffdbe: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fffdc3: test   al,al
    0x1fffdc5: je     20002b6
    0x1fffdcb: lea    rax,[r12+0x58]
    0x1fffdd0: mov    QWORD PTR [rbp-0x88],rax
    0x1fffdd7: lea    rbx,[rbp-0x60]
    0x1fffddb: lea    r15,[rbp-0xd8]
    0x1fffde2: mov    rdi,rbx
    0x1fffde5: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x1fffdea: mov    QWORD PTR [rbp-0x58],rax
    0x1fffdee: mov    rdi,rax
    0x1fffdf1: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x1fffdf6: mov    rdi,rax
    0x1fffdf9: call   1eb2170 <GameCore::AI::CityBuild::GetTrade() const@plt>
    0x1fffdfe: mov    QWORD PTR [rbp-0x98],rax
    0x1fffe05: mov    rdi,r13
    0x1fffe08: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x1fffe0d: mov    rdi,rax
    0x1fffe10: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x1fffe15: mov    r14,r12
    0x1fffe18: mov    r12,r13
    0x1fffe1b: mov    r13,r15
    0x1fffe1e: mov    rdi,rax
    0x1fffe21: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x1fffe26: mov    rbx,rax
    0x1fffe29: mov    rdi,rbx
    0x1fffe2c: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fffe31: mov    r15,rax
    0x1fffe34: mov    rdi,rbx
    0x1fffe37: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fffe3c: mov    QWORD PTR [rbp-0x90],rax
    0x1fffe43: cmp    r15,rax
    0x1fffe46: mov    rbx,r15
    0x1fffe49: mov    r15,r13
    0x1fffe4c: mov    r13,r12
    0x1fffe4f: mov    r12,r14
    0x1fffe52: lea    r14,[rbp-0x40]
    0x1fffe56: je     2000296
    0x1fffe5c: mov    QWORD PTR [rbp-0x80],r12
    0x1fffe60: mov    rdi,r14
    0x1fffe63: mov    rsi,rbx
    0x1fffe66: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x1fffe6b: mov    rdi,QWORD PTR [rbp-0x98]
    0x1fffe72: mov    rsi,r14
    0x1fffe75: call   1e7e9a0 <GameCore::AI::Trade::City::HasTradePathTo(GameCore::Player::CityID const&) const@plt>
    0x1fffe7a: test   al,al
    0x1fffe7c: je     2000282
    0x1fffe82: lea    rdi,[rbp-0x170]
    0x1fffe89: call   1f3d860 <GameCore::AI::CityTradeInfo::Clear()@plt>
    0x1fffe8e: xor    esi,esi
    0x1fffe90: mov    rdi,r14
    0x1fffe93: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffe98: xor    esi,esi
    0x1fffe9a: lea    rdi,[rbp-0x30]
    0x1fffe9e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffea3: mov    QWORD PTR [rbp-0x38],rbx
    0x1fffea7: xor    esi,esi
    0x1fffea9: lea    rdi,[rbp-0x48]
    0x1fffead: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffeb2: mov    rdi,QWORD PTR [rbp-0x38]
    0x1fffeb6: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x1fffebb: mov    ebx,eax
    0x1fffebd: mov    rdi,r13
    0x1fffec0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x1fffec5: cmp    ebx,eax
    0x1fffec7: je     1fffee4
    0x1fffec9: mov    rdi,QWORD PTR [rbp-0x38]
    0x1fffecd: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x1fffed2: mov    rdi,r13
    0x1fffed5: mov    esi,eax
    0x1fffed7: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x1fffedc: test   al,al
    0x1fffede: je     2000122
    0x1fffee4: mov    rdi,QWORD PTR [rbp-0x38]
    0x1fffee8: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x1fffeed: mov    ebx,eax
    0x1fffeef: mov    rdi,r13
    0x1fffef2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x1fffef7: cmp    ebx,eax
    0x1fffef9: jne    2000250
    0x1fffeff: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x1ffff04: mov    rbx,rax
    0x1ffff07: lea    rdi,[rbp-0xc8]
    0x1ffff0e: mov    rsi,QWORD PTR [rbp-0x58]
    0x1ffff12: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x1ffff17: lea    rdi,[rbp-0xc0]
    0x1ffff1e: mov    rsi,QWORD PTR [rbp-0x38]
    0x1ffff22: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x1ffff27: mov    r8d,0xffffffff
    0x1ffff2d: mov    r9d,0x1
    0x1ffff33: mov    rdi,rbx
    0x1ffff36: lea    rsi,[rbp-0xc8]
    0x1ffff3d: lea    rdx,[rbp-0xc0]
    0x1ffff44: lea    rcx,[rbp-0x110]
    0x1ffff4b: call   1f19950 <GameCore::Rules::Economic::Instance::CalculateTradeRouteOriginYields(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool)@plt>
    0x1ffff50: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x1ffff55: mov    rbx,rax
    0x1ffff58: lea    rdi,[rbp-0xb8]
    0x1ffff5f: mov    rsi,QWORD PTR [rbp-0x58]
    0x1ffff63: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x1ffff68: lea    rdi,[rbp-0xb0]
    0x1ffff6f: mov    rsi,QWORD PTR [rbp-0x38]
    0x1ffff73: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x1ffff78: mov    r8d,0xffffffff
    0x1ffff7e: mov    r9d,0x1
    0x1ffff84: mov    rdi,rbx
    0x1ffff87: lea    rsi,[rbp-0xb8]
    0x1ffff8e: lea    rdx,[rbp-0xb0]
    0x1ffff95: lea    rcx,[rbp-0x198]
    0x1ffff9c: call   1ecb220 <GameCore::Rules::Economic::Instance::CalculateTradeRouteDestinationYields(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool)@plt>
    0x1ffffa1: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffffa6: mov    r14,rax
    0x1ffffa9: mov    rdi,r14
    0x1ffffac: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x1ffffb1: mov    rbx,rax
    0x1ffffb4: mov    rdi,r14
    0x1ffffb7: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x1ffffbc: mov    QWORD PTR [rbp-0x70],rax
    0x1ffffc0: cmp    rbx,rax
    0x1ffffc3: mov    QWORD PTR [rbp-0x78],r13
    0x1ffffc7: je     2000250
    0x1ffffcd: nop    DWORD PTR [rax]
    0x1ffffd0: mov    QWORD PTR [rbp-0x50],rbx
    0x1ffffd4: mov    rdi,QWORD PTR [rbx]
    0x1ffffd7: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x1ffffdc: mov    r14d,eax
    0x1ffffdf: movsxd rbx,r14d
    0x1ffffe2: lea    rdi,[rbp-0x110]
    0x1ffffe9: mov    rsi,rbx
    0x1ffffec: call   1fa8b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::operator[](unsigned long)@plt>
    0x1fffff1: mov    r12,r15
    0x1fffff4: mov    r15,r13
    0x1fffff7: lea    r13,[rbp-0xa8]
    0x1fffffe: mov    rdi,r13
    0x2000001: mov    rsi,rax
    0x2000004: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2000009: mov    rdi,r12
    0x200000c: mov    rsi,r13
    0x200000f: mov    edx,r14d
    0x2000012: mov    rcx,r15
    0x2000015: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x200001a: lea    r13,[rbp-0x40]
    0x200001e: mov    rdi,r13
    0x2000021: mov    rsi,r12
    0x2000024: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2000029: lea    rdi,[rbp-0x160]
    0x2000030: mov    esi,r14d
    0x2000033: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x2000038: mov    rdi,rax
    0x200003b: mov    rsi,r13
    0x200003e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2000043: lea    rdi,[rbp-0x118]
    0x200004a: mov    rsi,r13
    0x200004d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2000052: mov    rdi,r13
    0x2000055: lea    rsi,[rbp-0x30]
    0x2000059: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x200005e: test   al,al
    0x2000060: mov    r15,r12
    0x2000063: je     2000079
    0x2000065: lea    rdi,[rbp-0x30]
    0x2000069: lea    rsi,[rbp-0x40]
    0x200006d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2000072: mov    DWORD PTR [rbp-0x120],r14d
    0x2000079: lea    rdi,[rbp-0x198]
    0x2000080: mov    rsi,rbx
    0x2000083: call   1fa8b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::operator[](unsigned long)@plt>
    0x2000088: lea    rbx,[rbp-0xa0]
    0x200008f: mov    rdi,rbx
    0x2000092: mov    rsi,rax
    0x2000095: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x200009a: mov    r13,QWORD PTR [rbp-0x78]
    0x200009e: mov    rdi,r15
    0x20000a1: mov    rsi,rbx
    0x20000a4: mov    edx,r14d
    0x20000a7: mov    rcx,r13
    0x20000aa: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20000af: lea    rbx,[rbp-0x40]
    0x20000b3: mov    rdi,rbx
    0x20000b6: mov    rsi,r15
    0x20000b9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20000be: lea    rdi,[rbp-0x140]
    0x20000c5: mov    esi,r14d
    0x20000c8: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x20000cd: mov    rdi,rax
    0x20000d0: mov    rsi,rbx
    0x20000d3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20000d8: lea    rdi,[rbp-0x118]
    0x20000df: mov    rsi,rbx
    0x20000e2: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20000e7: mov    rdi,rbx
    0x20000ea: lea    rsi,[rbp-0x48]
    0x20000ee: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x20000f3: test   al,al
    0x20000f5: je     200010b
    0x20000f7: lea    rdi,[rbp-0x48]
    0x20000fb: lea    rsi,[rbp-0x40]
    0x20000ff: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2000104: mov    DWORD PTR [rbp-0x11c],r14d
    0x200010b: mov    rbx,QWORD PTR [rbp-0x50]
    0x200010f: add    rbx,0x8
    0x2000113: cmp    QWORD PTR [rbp-0x70],rbx
    0x2000117: jne    1ffffd0
    0x200011d: jmp    2000250
    0x2000122: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2000127: mov    rbx,rax
    0x200012a: lea    rdi,[rbp-0xe8]
    0x2000131: mov    rsi,QWORD PTR [rbp-0x58]
    0x2000135: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x200013a: lea    rdi,[rbp-0xe0]
    0x2000141: mov    rsi,QWORD PTR [rbp-0x38]
    0x2000145: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x200014a: mov    r8d,0xffffffff
    0x2000150: mov    r9d,0x1
    0x2000156: mov    rdi,rbx
    0x2000159: lea    rsi,[rbp-0xe8]
    0x2000160: lea    rdx,[rbp-0xe0]
    0x2000167: lea    rcx,[rbp-0x110]
    0x200016e: call   1f19950 <GameCore::Rules::Economic::Instance::CalculateTradeRouteOriginYields(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool)@plt>
    0x2000173: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2000178: mov    rbx,rax
    0x200017b: mov    rdi,rbx
    0x200017e: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x2000183: mov    r12,rax
    0x2000186: mov    rdi,rbx
    0x2000189: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x200018e: mov    QWORD PTR [rbp-0x50],rax
    0x2000192: cmp    r12,rax
    0x2000195: je     2000250
    0x200019b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20001a0: mov    rdi,QWORD PTR [r12]
    0x20001a4: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x20001a9: mov    ebx,eax
    0x20001ab: movsxd rsi,ebx
    0x20001ae: lea    rdi,[rbp-0x110]
    0x20001b5: call   1fa8b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::operator[](unsigned long)@plt>
    0x20001ba: lea    r14,[rbp-0xd0]
    0x20001c1: mov    rdi,r14
    0x20001c4: mov    rsi,rax
    0x20001c7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20001cc: mov    rdi,r15
    0x20001cf: mov    rsi,r14
    0x20001d2: mov    edx,ebx
    0x20001d4: mov    rcx,r13
    0x20001d7: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20001dc: lea    r14,[rbp-0x40]
    0x20001e0: mov    rdi,r14
    0x20001e3: mov    rsi,r15
    0x20001e6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20001eb: lea    rdi,[rbp-0x160]
    0x20001f2: mov    esi,ebx
    0x20001f4: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x20001f9: mov    rdi,rax
    0x20001fc: mov    rsi,r14
    0x20001ff: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2000204: lea    rdi,[rbp-0x118]
    0x200020b: mov    rsi,r14
    0x200020e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2000213: mov    rdi,r14
    0x2000216: lea    rsi,[rbp-0x30]
    0x200021a: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x200021f: test   al,al
    0x2000221: je     2000236
    0x2000223: lea    rdi,[rbp-0x30]
    0x2000227: lea    rsi,[rbp-0x40]
    0x200022b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2000230: mov    DWORD PTR [rbp-0x120],ebx
    0x2000236: add    r12,0x8
    0x200023a: cmp    QWORD PTR [rbp-0x50],r12
    0x200023e: jne    20001a0
    0x2000244: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000250: mov    rdi,QWORD PTR [rbp-0x88]
    0x2000257: lea    rsi,[rbp-0x118]
    0x200025e: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2000263: test   al,al
    0x2000265: mov    r12,QWORD PTR [rbp-0x80]
    0x2000269: lea    r14,[rbp-0x40]
    0x200026d: je     200027e
    0x200026f: mov    rdi,r12
    0x2000272: lea    rsi,[rbp-0x170]
    0x2000279: call   1f55bb0 <GameCore::AI::CityTradeInfo::operator=(GameCore::AI::CityTradeInfo&&)@plt>
    0x200027e: mov    rbx,QWORD PTR [rbp-0x38]
    0x2000282: add    rbx,0xe0
    0x2000289: cmp    rbx,QWORD PTR [rbp-0x90]
    0x2000290: jne    1fffe60
    0x2000296: lea    rbx,[rbp-0x60]
    0x200029a: mov    rdi,rbx
    0x200029d: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20002a2: mov    rdi,rbx
    0x20002a5: lea    rsi,[rbp-0x68]
    0x20002a9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20002ae: test   al,al
    0x20002b0: jne    1fffde2
    0x20002b6: lea    rdi,[rbp-0x170]
    0x20002bd: call   1ec65e0 <GameCore::AI::CityTradeInfo::~CityTradeInfo()@plt>
    0x20002c2: lea    rdi,[rbp-0x198]
    0x20002c9: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x20002ce: lea    rdi,[rbp-0x110]
    0x20002d5: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x20002da: lea    rsp,[rbp-0x28]
    0x20002de: pop    rbx
    0x20002df: pop    r12
    0x20002e1: pop    r13
    0x20002e3: pop    r14
    0x20002e5: pop    r15
    0x20002e7: pop    rbp
    0x20002e8: ret
    0x20002e9: jmp    200030f
    0x20002eb: jmp    200030f
    0x20002ed: mov    rbx,rax
    0x20002f0: jmp    200031e
    0x20002f2: mov    rbx,rax
    0x20002f5: jmp    200032a
    0x20002f7: jmp    200030f
    0x20002f9: jmp    200030f
    0x20002fb: jmp    200030f
    0x20002fd: jmp    200030f
    0x20002ff: jmp    200030f
    0x2000301: jmp    200030f
    0x2000303: jmp    200030f
    0x2000305: jmp    200030f
    0x2000307: jmp    200030f
    0x2000309: jmp    200030f
    0x200030b: jmp    200030f
    0x200030d: jmp    200030f
    0x200030f: mov    rbx,rax
    0x2000312: lea    rdi,[rbp-0x170]
    0x2000319: call   1ec65e0 <GameCore::AI::CityTradeInfo::~CityTradeInfo()@plt>
    0x200031e: lea    rdi,[rbp-0x198]
    0x2000325: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x200032a: lea    rdi,[rbp-0x110]
    0x2000331: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2000336: mov    rdi,rbx
    0x2000339: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1fffcf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitInfo
// XP2 pending 0x20045b0
GameCore::AI::UnitInfo::UnitInfo(const GameCore::AI::UnitInfo &) {
    /* XP2 assembly
    0x20045b0: push   r14
    0x20045b2: push   rbx
    0x20045b3: push   rax
    0x20045b4: mov    rbx,rsi
    0x20045b7: mov    r14,rdi
    0x20045ba: movups xmm0,XMMWORD PTR [rbx]
    0x20045bd: movups XMMWORD PTR [r14],xmm0
    0x20045c1: lea    rdi,[r14+0x10]
    0x20045c5: lea    rsi,[rbx+0x10]
    0x20045c9: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20045ce: mov    rax,QWORD PTR [rbx+0x18]
    0x20045d2: mov    QWORD PTR [r14+0x18],rax
    0x20045d6: add    rsp,0x8
    0x20045da: pop    rbx
    0x20045db: pop    r14
    0x20045dd: ret
    */
    throw "TODO: reconstruct 0x20045b0";
}
// XP2 pending 0x2005c20
GameCore::AI::UnitInfo::UnitInfo(GameCore::AI::UnitInfo &&) {
    /* XP2 assembly
    0x2005c20: push   r14
    0x2005c22: push   rbx
    0x2005c23: push   rax
    0x2005c24: mov    rbx,rsi
    0x2005c27: mov    r14,rdi
    0x2005c2a: movups xmm0,XMMWORD PTR [rbx]
    0x2005c2d: movups XMMWORD PTR [r14],xmm0
    0x2005c31: lea    rdi,[r14+0x10]
    0x2005c35: lea    rsi,[rbx+0x10]
    0x2005c39: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2005c3e: mov    rax,QWORD PTR [rbx+0x18]
    0x2005c42: mov    QWORD PTR [r14+0x18],rax
    0x2005c46: add    rsp,0x8
    0x2005c4a: pop    rbx
    0x2005c4b: pop    r14
    0x2005c4d: ret
    */
    throw "TODO: reconstruct 0x2005c20";
}
// XP2 pending 0x2007160
GameCore::AI::UnitInfo::UnitInfo() {
    /* XP2 assembly
    0x2007160: add    rdi,0x10
    0x2007164: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    throw "TODO: reconstruct 0x2007160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::WarKnowledge
// XP2 pending 0x2008350
GameCore::AI::WarKnowledge::WarKnowledge(GameCore::AI::WarKnowledge &&) {
    /* XP2 assembly
    0x2008350: push   r14
    0x2008352: push   rbx
    0x2008353: push   rax
    0x2008354: mov    r14,rsi
    0x2008357: mov    rbx,rdi
    0x200835a: mov    al,BYTE PTR [r14+0x4]
    0x200835e: mov    BYTE PTR [rbx+0x4],al
    0x2008361: mov    eax,DWORD PTR [r14]
    0x2008364: mov    DWORD PTR [rbx],eax
    0x2008366: lea    rdi,[rbx+0x8]
    0x200836a: lea    rsi,[r14+0x8]
    0x200836e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2008373: add    rbx,0xc
    0x2008377: add    r14,0xc
    0x200837b: mov    rdi,rbx
    0x200837e: mov    rsi,r14
    0x2008381: add    rsp,0x8
    0x2008385: pop    rbx
    0x2008386: pop    r14
    0x2008388: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x2008350";
}
// XP2 pending 0x2008fc0
GameCore::AI::WarKnowledge::WarKnowledge(const GameCore::AI::WarKnowledge &) {
    /* XP2 assembly
    0x2008fc0: push   r14
    0x2008fc2: push   rbx
    0x2008fc3: push   rax
    0x2008fc4: mov    r14,rsi
    0x2008fc7: mov    rbx,rdi
    0x2008fca: mov    al,BYTE PTR [r14+0x4]
    0x2008fce: mov    BYTE PTR [rbx+0x4],al
    0x2008fd1: mov    eax,DWORD PTR [r14]
    0x2008fd4: mov    DWORD PTR [rbx],eax
    0x2008fd6: lea    rdi,[rbx+0x8]
    0x2008fda: lea    rsi,[r14+0x8]
    0x2008fde: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2008fe3: add    rbx,0xc
    0x2008fe7: add    r14,0xc
    0x2008feb: mov    rdi,rbx
    0x2008fee: mov    rsi,r14
    0x2008ff1: add    rsp,0x8
    0x2008ff5: pop    rbx
    0x2008ff6: pop    r14
    0x2008ff8: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x2008fc0";
}
// XP2 pending 0x1fff550
GameCore::AI::WarKnowledge::WarKnowledge() {
    /* XP2 assembly
    0x1fff550: push   rbx
    0x1fff551: mov    rbx,rdi
    0x1fff554: mov    DWORD PTR [rbx],0xffffffff
    0x1fff55a: mov    BYTE PTR [rbx+0x4],0x0
    0x1fff55e: lea    rdi,[rbx+0x8]
    0x1fff562: xor    esi,esi
    0x1fff564: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff569: add    rbx,0xc
    0x1fff56d: xor    esi,esi
    0x1fff56f: mov    rdi,rbx
    0x1fff572: pop    rbx
    0x1fff573: jmp    1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    */
    throw "TODO: reconstruct 0x1fff550";
}
// XP2 pending 0x1fff580
void GameCore::AI::WarKnowledge::Initialize(GameCore::PlayerTypes opponent, GameCore::WarTypes warType, GameCore::FixedPoint goalScore) {
    /* XP2 assembly
    0x1fff580: push   rbx
    0x1fff581: mov    rbx,rdi
    0x1fff584: mov    DWORD PTR [rbx],esi
    0x1fff586: lea    rdi,[rbx+0x8]
    0x1fff58a: mov    rsi,rcx
    0x1fff58d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fff592: lea    rdi,[rbx+0xc]
    0x1fff596: xor    esi,esi
    0x1fff598: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x1fff59d: mov    BYTE PTR [rbx+0x4],0x1
    0x1fff5a1: pop    rbx
    0x1fff5a2: ret
    */
    throw "TODO: reconstruct 0x1fff580";
}
// XP2 pending 0x1fff5b0
void GameCore::AI::WarKnowledge::DecayScore() {
    /* XP2 assembly
    0x1fff5b0: push   rbp
    0x1fff5b1: push   r15
    0x1fff5b3: push   r14
    0x1fff5b5: push   rbx
    0x1fff5b6: sub    rsp,0x28
    0x1fff5ba: mov    r14,rdi
    0x1fff5bd: add    r14,0xc
    0x1fff5c1: lea    rbp,[rsp+0x20]
    0x1fff5c6: mov    rdi,rbp
    0x1fff5c9: mov    rsi,r14
    0x1fff5cc: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x1fff5d1: lea    rbx,[rsp+0x18]
    0x1fff5d6: mov    esi,0x3e8
    0x1fff5db: mov    rdi,rbx
    0x1fff5de: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff5e3: mov    rdi,rbp
    0x1fff5e6: mov    rsi,rbx
    0x1fff5e9: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x1fff5ee: test   al,al
    0x1fff5f0: mov    eax,0x64
    0x1fff5f5: mov    ebp,0xa
    0x1fff5fa: cmovne ebp,eax
    0x1fff5fd: mov    rdi,r14
    0x1fff600: call   1e1f440 <FixedPointT<8u>::IsPositive() const@plt>
    0x1fff605: lea    r15,[rsp+0x10]
    0x1fff60a: mov    rdi,r15
    0x1fff60d: mov    esi,ebp
    0x1fff60f: test   al,al
    0x1fff611: je     1fff63d
    0x1fff613: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff618: mov    rdi,rbx
    0x1fff61b: mov    rsi,r14
    0x1fff61e: mov    rdx,r15
    0x1fff621: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x1fff626: lea    rbp,[rsp+0x8]
    0x1fff62b: xor    esi,esi
    0x1fff62d: mov    rdi,rbp
    0x1fff630: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff635: mov    rdi,rbx
    0x1fff638: mov    rsi,rbp
    0x1fff63b: jmp    1fff665
    0x1fff63d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff642: mov    rdi,rbx
    0x1fff645: mov    rsi,r14
    0x1fff648: mov    rdx,r15
    0x1fff64b: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x1fff650: lea    rbp,[rsp+0x8]
    0x1fff655: xor    esi,esi
    0x1fff657: mov    rdi,rbp
    0x1fff65a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff65f: mov    rdi,rbp
    0x1fff662: mov    rsi,rbx
    0x1fff665: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x1fff66a: test   al,al
    0x1fff66c: cmovne rbx,rbp
    0x1fff670: mov    rdi,r14
    0x1fff673: mov    rsi,rbx
    0x1fff676: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fff67b: add    rsp,0x28
    0x1fff67f: pop    rbx
    0x1fff680: pop    r14
    0x1fff682: pop    r15
    0x1fff684: pop    rbp
    0x1fff685: ret
    */
    throw "TODO: reconstruct 0x1fff5b0";
}
// XP2 pending 0x1fff690
void GameCore::AI::WarKnowledge::CaptureUnit(GameCore::UnitTypes capturedUnit, GameCore::FixedPoint unitValue) {
    /* XP2 assembly
    0x1fff690: add    rdi,0xc
    0x1fff694: mov    rsi,rdx
    0x1fff697: jmp    1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x1fff690";
}
// XP2 pending 0x1fff6a0
void GameCore::AI::WarKnowledge::CaptureCity(GameCore::Player::CityID city) {
    /* XP2 assembly
    0x1fff6a0: ret
    */
    throw "TODO: reconstruct 0x1fff6a0";
}
// XP2 pending 0x1fff6b0
void GameCore::AI::WarKnowledge::EnemyKilledMyUnit(const GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x1fff6b0: push   rbp
    0x1fff6b1: push   r15
    0x1fff6b3: push   r14
    0x1fff6b5: push   rbx
    0x1fff6b6: push   rax
    0x1fff6b7: mov    r15,rsi
    0x1fff6ba: mov    r14,rdi
    0x1fff6bd: mov    rdi,r15
    0x1fff6c0: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x1fff6c5: mov    rdi,rax
    0x1fff6c8: call   1f58450 <GameCore::Definition::Unit::GetCost() const@plt>
    0x1fff6cd: mov    ebp,eax
    0x1fff6cf: mov    ebx,ebp
    0x1fff6d1: sar    ebx,0x2
    0x1fff6d4: sar    ebp,0x4
    0x1fff6d7: mov    rdi,r15
    0x1fff6da: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x1fff6df: mov    rdi,rax
    0x1fff6e2: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x1fff6e7: lea    esi,[rax-0x1]
    0x1fff6ea: imul   esi,ebp
    0x1fff6ed: add    esi,ebx
    0x1fff6ef: mov    rbx,rsp
    0x1fff6f2: mov    rdi,rbx
    0x1fff6f5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff6fa: add    r14,0xc
    0x1fff6fe: mov    rdi,r14
    0x1fff701: mov    rsi,rbx
    0x1fff704: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x1fff709: add    rsp,0x8
    0x1fff70d: pop    rbx
    0x1fff70e: pop    r14
    0x1fff710: pop    r15
    0x1fff712: pop    rbp
    0x1fff713: ret
    */
    throw "TODO: reconstruct 0x1fff6b0";
}
// XP2 pending 0x1fff720
void GameCore::AI::WarKnowledge::KilledEnemyUnit(const GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x1fff720: push   rbp
    0x1fff721: push   r15
    0x1fff723: push   r14
    0x1fff725: push   rbx
    0x1fff726: push   rax
    0x1fff727: mov    r15,rsi
    0x1fff72a: mov    r14,rdi
    0x1fff72d: mov    rdi,r15
    0x1fff730: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x1fff735: mov    rdi,rax
    0x1fff738: call   1f58450 <GameCore::Definition::Unit::GetCost() const@plt>
    0x1fff73d: mov    ebp,eax
    0x1fff73f: mov    ebx,ebp
    0x1fff741: sar    ebx,0x2
    0x1fff744: sar    ebp,0x4
    0x1fff747: mov    rdi,r15
    0x1fff74a: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x1fff74f: mov    rdi,rax
    0x1fff752: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x1fff757: lea    esi,[rax-0x1]
    0x1fff75a: imul   esi,ebp
    0x1fff75d: add    esi,ebx
    0x1fff75f: mov    rbx,rsp
    0x1fff762: mov    rdi,rbx
    0x1fff765: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff76a: add    r14,0xc
    0x1fff76e: mov    rdi,r14
    0x1fff771: mov    rsi,rbx
    0x1fff774: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fff779: add    rsp,0x8
    0x1fff77d: pop    rbx
    0x1fff77e: pop    r14
    0x1fff780: pop    r15
    0x1fff782: pop    rbp
    0x1fff783: ret
    */
    throw "TODO: reconstruct 0x1fff720";
}
// XP2 pending 0x1fff790
void GameCore::AI::WarKnowledge::ImprovementPillaged(GameCore::ImprovementTypes improvement, bool mine) {
    /* XP2 assembly
    0x1fff790: push   r14
    0x1fff792: push   rbx
    0x1fff793: push   rax
    0x1fff794: mov    rbx,rdi
    0x1fff797: test   edx,edx
    0x1fff799: mov    eax,0xffffffe2
    0x1fff79e: mov    esi,0x1e
    0x1fff7a3: cmovne esi,eax
    0x1fff7a6: mov    r14,rsp
    0x1fff7a9: mov    rdi,r14
    0x1fff7ac: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff7b1: add    rbx,0xc
    0x1fff7b5: mov    rdi,rbx
    0x1fff7b8: mov    rsi,r14
    0x1fff7bb: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fff7c0: add    rsp,0x8
    0x1fff7c4: pop    rbx
    0x1fff7c5: pop    r14
    0x1fff7c7: ret
    */
    throw "TODO: reconstruct 0x1fff790";
}
// XP2 pending 0x1fff7d0
void GameCore::AI::WarKnowledge::BuildingPillaged(GameCore::BuildingTypes building, bool mine) {
    /* XP2 assembly
    0x1fff7d0: push   rbp
    0x1fff7d1: push   r14
    0x1fff7d3: push   rbx
    0x1fff7d4: sub    rsp,0x10
    0x1fff7d8: mov    ebp,edx
    0x1fff7da: mov    r14d,esi
    0x1fff7dd: mov    rbx,rdi
    0x1fff7e0: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x1fff7e5: mov    rdi,rax
    0x1fff7e8: mov    esi,r14d
    0x1fff7eb: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x1fff7f0: mov    rdi,rax
    0x1fff7f3: call   1e94130 <GameCore::Definition::Building::GetCost() const@plt>
    0x1fff7f8: xor    bpl,0x1
    0x1fff7fc: movzx  ecx,bpl
    0x1fff800: lea    esi,[rcx+rcx*1]
    0x1fff803: add    esi,0xffffffff
    0x1fff806: sar    eax,0x2
    0x1fff809: imul   esi,eax
    0x1fff80c: lea    rbp,[rsp+0x8]
    0x1fff811: mov    rdi,rbp
    0x1fff814: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff819: add    rbx,0xc
    0x1fff81d: mov    rdi,rbx
    0x1fff820: mov    rsi,rbp
    0x1fff823: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fff828: add    rsp,0x10
    0x1fff82c: pop    rbx
    0x1fff82d: pop    r14
    0x1fff82f: pop    rbp
    0x1fff830: ret
    */
    throw "TODO: reconstruct 0x1fff7d0";
}
// XP2 pending 0x1fff840
void GameCore::AI::WarKnowledge::DistrictPillaged(GameCore::DistrictTypes district, bool mine) {
    /* XP2 assembly
    0x1fff840: push   rbp
    0x1fff841: push   r14
    0x1fff843: push   rbx
    0x1fff844: sub    rsp,0x10
    0x1fff848: mov    ebp,edx
    0x1fff84a: mov    r14d,esi
    0x1fff84d: mov    rbx,rdi
    0x1fff850: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x1fff855: mov    rdi,rax
    0x1fff858: mov    esi,r14d
    0x1fff85b: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x1fff860: mov    rdi,rax
    0x1fff863: call   1f61390 <GameCore::Definition::District::GetCost() const@plt>
    0x1fff868: xor    bpl,0x1
    0x1fff86c: movzx  ecx,bpl
    0x1fff870: lea    esi,[rcx+rcx*1]
    0x1fff873: add    esi,0xffffffff
    0x1fff876: sar    eax,0x2
    0x1fff879: imul   esi,eax
    0x1fff87c: lea    rbp,[rsp+0x8]
    0x1fff881: mov    rdi,rbp
    0x1fff884: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff889: add    rbx,0xc
    0x1fff88d: mov    rdi,rbx
    0x1fff890: mov    rsi,rbp
    0x1fff893: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fff898: add    rsp,0x10
    0x1fff89c: pop    rbx
    0x1fff89d: pop    r14
    0x1fff89f: pop    rbp
    0x1fff8a0: ret
    */
    throw "TODO: reconstruct 0x1fff840";
}
// XP2 pending 0x1fff8b0
void GameCore::AI::WarKnowledge::CityAttacked(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool mine) {
    /* XP2 assembly
    0x1fff8b0: push   rbp
    0x1fff8b1: push   r15
    0x1fff8b3: push   r14
    0x1fff8b5: push   rbx
    0x1fff8b6: sub    rsp,0x28
    0x1fff8ba: mov    ebp,ecx
    0x1fff8bc: mov    rax,rdx
    0x1fff8bf: mov    rbx,rdi
    0x1fff8c2: lea    r14,[rsp+0x20]
    0x1fff8c7: xor    edx,edx
    0x1fff8c9: mov    rdi,r14
    0x1fff8cc: mov    rsi,rax
    0x1fff8cf: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x1fff8d4: xor    bpl,0x1
    0x1fff8d8: movzx  eax,bpl
    0x1fff8dc: lea    esi,[rax+rax*1]
    0x1fff8df: add    esi,0xffffffff
    0x1fff8e2: lea    rbp,[rsp+0x10]
    0x1fff8e7: mov    rdi,rbp
    0x1fff8ea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff8ef: lea    r15,[rsp+0x8]
    0x1fff8f4: mov    rdi,r15
    0x1fff8f7: mov    rsi,r14
    0x1fff8fa: mov    rdx,rbp
    0x1fff8fd: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fff902: mov    rbp,rsp
    0x1fff905: movss  xmm0,DWORD PTR [rip+0xdfe26b]        # 2dfdb78 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x48>
    0x1fff90d: mov    rdi,rbp
    0x1fff910: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x1fff915: lea    r14,[rsp+0x18]
    0x1fff91a: mov    rdi,r14
    0x1fff91d: mov    rsi,r15
    0x1fff920: mov    rdx,rbp
    0x1fff923: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fff928: add    rbx,0xc
    0x1fff92c: mov    rdi,rbx
    0x1fff92f: mov    rsi,r14
    0x1fff932: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fff937: add    rsp,0x28
    0x1fff93b: pop    rbx
    0x1fff93c: pop    r14
    0x1fff93e: pop    r15
    0x1fff940: pop    rbp
    0x1fff941: ret
    */
    throw "TODO: reconstruct 0x1fff8b0";
}
// XP2 pending 0x1fff950
void GameCore::AI::WarKnowledge::LoseCity(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool isMyCity) {
    /* XP2 assembly
    0x1fff950: push   rbp
    0x1fff951: push   r15
    0x1fff953: push   r14
    0x1fff955: push   r12
    0x1fff957: push   rbx
    0x1fff958: sub    rsp,0x30
    0x1fff95c: mov    ebp,ecx
    0x1fff95e: mov    rax,rdx
    0x1fff961: mov    rbx,rdi
    0x1fff964: lea    r14,[rsp+0x28]
    0x1fff969: xor    edx,edx
    0x1fff96b: mov    rdi,r14
    0x1fff96e: mov    rsi,rax
    0x1fff971: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x1fff976: lea    r15,[rsp+0x18]
    0x1fff97b: movss  xmm0,DWORD PTR [rip+0xdfe1f9]        # 2dfdb7c <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4c>
    0x1fff983: mov    rdi,r15
    0x1fff986: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x1fff98b: lea    r12,[rsp+0x10]
    0x1fff990: mov    rdi,r12
    0x1fff993: mov    rsi,r14
    0x1fff996: mov    rdx,r15
    0x1fff999: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fff99e: xor    bpl,0x1
    0x1fff9a2: movzx  eax,bpl
    0x1fff9a6: lea    esi,[rax+rax*1]
    0x1fff9a9: add    esi,0xffffffff
    0x1fff9ac: lea    rbp,[rsp+0x8]
    0x1fff9b1: mov    rdi,rbp
    0x1fff9b4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fff9b9: lea    r14,[rsp+0x20]
    0x1fff9be: mov    rdi,r14
    0x1fff9c1: mov    rsi,r12
    0x1fff9c4: mov    rdx,rbp
    0x1fff9c7: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x1fff9cc: add    rbx,0xc
    0x1fff9d0: mov    rdi,rbx
    0x1fff9d3: mov    rsi,r14
    0x1fff9d6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x1fff9db: add    rsp,0x30
    0x1fff9df: pop    rbx
    0x1fff9e0: pop    r12
    0x1fff9e2: pop    r14
    0x1fff9e4: pop    r15
    0x1fff9e6: pop    rbp
    0x1fff9e7: ret
    */
    throw "TODO: reconstruct 0x1fff950";
}
// XP2 pending 0x2003ff0
GameCore::PlayerTypes GameCore::AI::WarKnowledge::Opponent() const {
    /* XP2 assembly
    0x2003ff0: mov    eax,DWORD PTR [rdi]
    0x2003ff2: ret
    */
    throw "TODO: reconstruct 0x2003ff0";
}
// XP2 pending 0x2004700
GameCore::FixedPoint GameCore::AI::WarKnowledge::CurrentWarScore() const {
    /* XP2 assembly
    0x2004700: push   rbx
    0x2004701: mov    rbx,rdi
    0x2004704: add    rsi,0xc
    0x2004708: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x200470d: mov    rax,rbx
    0x2004710: pop    rbx
    0x2004711: ret
    */
    throw "TODO: reconstruct 0x2004700";
}
// XP2 pending 0x2004720
GameCore::FixedPoint GameCore::AI::WarKnowledge::Goal() const {
    /* XP2 assembly
    0x2004720: push   rbx
    0x2004721: mov    rbx,rdi
    0x2004724: add    rsi,0x8
    0x2004728: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x200472d: mov    rax,rbx
    0x2004730: pop    rbx
    0x2004731: ret
    */
    throw "TODO: reconstruct 0x2004720";
}
// XP2 pending 0x1ffde30
AutoVariableString GameCore::AI::WarKnowledge::toString() const {
    /* XP2 assembly
    0x1ffde30: push   rbp
    0x1ffde31: push   r14
    0x1ffde33: push   rbx
    0x1ffde34: sub    rsp,0x10
    0x1ffde38: mov    rbx,rsi
    0x1ffde3b: mov    r14,rdi
    0x1ffde3e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1ffde43: mov    esi,0x40
    0x1ffde48: mov    rdi,r14
    0x1ffde4b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x1ffde50: mov    ebp,DWORD PTR [rbx]
    0x1ffde52: lea    rdi,[rbx+0xc]
    0x1ffde56: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffde5b: cvtss2sd xmm0,xmm0
    0x1ffde5f: movsd  QWORD PTR [rsp+0x8],xmm0
    0x1ffde65: add    rbx,0x8
    0x1ffde69: mov    rdi,rbx
    0x1ffde6c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffde71: cvtss2sd xmm1,xmm0
    0x1ffde75: lea    rsi,[rip+0xdffef6]        # 2dfdd72 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x242>
    0x1ffde7c: mov    al,0x2
    0x1ffde7e: mov    rdi,r14
    0x1ffde81: mov    edx,ebp
    0x1ffde83: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x1ffde89: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x1ffde8e: mov    rax,r14
    0x1ffde91: add    rsp,0x10
    0x1ffde95: pop    rbx
    0x1ffde96: pop    r14
    0x1ffde98: pop    rbp
    0x1ffde99: ret
    0x1ffde9a: mov    rbx,rax
    0x1ffde9d: mov    rdi,r14
    0x1ffdea0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1ffdea5: mov    rdi,rbx
    0x1ffdea8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1ffde30";
}
// XP2 pending 0x1fff9f0
void GameCore::AI::WarKnowledge::LogWarKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    /* XP2 assembly
    0x1fff9f0: push   rbp
    0x1fff9f1: push   r15
    0x1fff9f3: push   r14
    0x1fff9f5: push   r13
    0x1fff9f7: push   r12
    0x1fff9f9: push   rbx
    0x1fff9fa: sub    rsp,0x18
    0x1fff9fe: mov    rbx,rcx
    0x1fffa01: mov    r14d,edx
    0x1fffa04: mov    r15d,esi
    0x1fffa07: mov    rbp,rdi
    0x1fffa0a: test   rbx,rbx
    0x1fffa0d: je     1fffa96
    0x1fffa13: mov    r12d,DWORD PTR [rbp+0x0]
    0x1fffa17: cmp    r12d,0xffffffff
    0x1fffa1b: je     1fffa96
    0x1fffa1d: mov    rax,QWORD PTR [rbx]
    0x1fffa20: mov    rax,QWORD PTR [rax+0x10]
    0x1fffa24: mov    QWORD PTR [rsp+0x10],rax
    0x1fffa29: cmp    BYTE PTR [rbp+0x4],0x0
    0x1fffa2d: lea    rax,[rip+0xdfe284]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x1fffa34: lea    r13,[rip+0xdfe1a5]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x1fffa3b: cmove  r13,rax
    0x1fffa3f: lea    rdi,[rbp+0xc]
    0x1fffa43: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fffa48: cvtss2sd xmm0,xmm0
    0x1fffa4c: movsd  QWORD PTR [rsp+0x8],xmm0
    0x1fffa52: add    rbp,0x8
    0x1fffa56: mov    rdi,rbp
    0x1fffa59: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fffa5e: cvtss2sd xmm1,xmm0
    0x1fffa62: lea    rsi,[rip+0xdfe32b]        # 2dfdd94 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x264>
    0x1fffa69: mov    al,0x2
    0x1fffa6b: mov    rdi,rbx
    0x1fffa6e: mov    edx,r15d
    0x1fffa71: mov    ecx,r14d
    0x1fffa74: mov    r8d,r12d
    0x1fffa77: mov    r9,r13
    0x1fffa7a: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x1fffa80: mov    r11,QWORD PTR [rsp+0x10]
    0x1fffa85: add    rsp,0x18
    0x1fffa89: pop    rbx
    0x1fffa8a: pop    r12
    0x1fffa8c: pop    r13
    0x1fffa8e: pop    r14
    0x1fffa90: pop    r15
    0x1fffa92: pop    rbp
    0x1fffa93: jmp    r11
    0x1fffa96: add    rsp,0x18
    0x1fffa9a: pop    rbx
    0x1fffa9b: pop    r12
    0x1fffa9d: pop    r13
    0x1fffa9f: pop    r14
    0x1fffaa1: pop    r15
    0x1fffaa3: pop    rbp
    0x1fffaa4: ret
    */
    throw "TODO: reconstruct 0x1fff9f0";
}
#endif // XP2 scaffold
