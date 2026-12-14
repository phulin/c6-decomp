
#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> >
// XP2 pending 0x2274fe0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> & referencedDefinitions) {
    /* XP2 assembly
    0x2274fe0: push   rbp
    0x2274fe1: push   r15
    0x2274fe3: push   r14
    0x2274fe5: push   r13
    0x2274fe7: push   r12
    0x2274fe9: push   rbx
    0x2274fea: sub    rsp,0x18
    0x2274fee: mov    r14,rdx
    0x2274ff1: mov    r12,rsi
    0x2274ff4: mov    rbx,rdi
    0x2274ff7: mov    rax,QWORD PTR [rbx]
    0x2274ffa: mov    r15,QWORD PTR [rax+0x18]
    0x2274ffe: call   1e74bb0 <GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2275003: mov    edx,0xffffffff
    0x2275008: mov    rdi,rbx
    0x227500b: mov    rsi,rax
    0x227500e: call   r15
    0x2275011: mov    rbx,rax
    0x2275014: test   rbx,rbx
    0x2275017: je     22750d8
    0x227501d: mov    rdi,r12
    0x2275020: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2275025: mov    r15,rax
    0x2275028: mov    rdi,r12
    0x227502b: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x2275030: mov    r12,rax
    0x2275033: cmp    r15,r12
    0x2275036: je     22750d0
    0x227503c: mov    r13,rsp
    0x227503f: mov    rdi,r13
    0x2275042: call   1f308b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::DefinitionReferenceCollection()@plt>
    0x2275047: mov    rax,QWORD PTR [rbx]
    0x227504a: mov    rbp,QWORD PTR [rax+0x68]
    0x227504e: mov    rdi,QWORD PTR [r15]
    0x2275051: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x2275056: mov    esi,0x1
    0x227505b: mov    rdi,rbx
    0x227505e: mov    edx,eax
    0x2275060: call   rbp
    0x2275062: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2275070: mov    rax,QWORD PTR [rbx]
    0x2275073: mov    rdi,rbx
    0x2275076: call   QWORD PTR [rax+0x20]
    0x2275079: test   al,al
    0x227507b: je     22750a7
    0x227507d: mov    rax,QWORD PTR [rbx]
    0x2275080: xor    esi,esi
    0x2275082: mov    rdi,rbx
    0x2275085: call   QWORD PTR [rax+0xf8]
    0x227508b: mov    rdi,r14
    0x227508e: mov    esi,eax
    0x2275090: call   1f169c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::AtRow(int) const@plt>
    0x2275095: test   rax,rax
    0x2275098: je     2275070
    0x227509a: mov    rdi,r13
    0x227509d: mov    rsi,rax
    0x22750a0: call   1f74730 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::push_back(GameCore::Definition::UnitUpgrade const*)@plt>
    0x22750a5: jmp    2275070
    0x22750a7: mov    rdi,QWORD PTR [r15]
    0x22750aa: mov    rsi,r13
    0x22750ad: call   1faa230 <GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>&&)@plt>
    0x22750b2: mov    rax,QWORD PTR [rbx]
    0x22750b5: mov    rdi,rbx
    0x22750b8: call   QWORD PTR [rax+0x38]
    0x22750bb: mov    rdi,r13
    0x22750be: call   1ea0240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::~DefinitionReferenceCollection()@plt>
    0x22750c3: add    r15,0x8
    0x22750c7: cmp    r15,r12
    0x22750ca: jne    227503f
    0x22750d0: mov    rdi,rbx
    0x22750d3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22750d8: add    rsp,0x18
    0x22750dc: pop    rbx
    0x22750dd: pop    r12
    0x22750df: pop    r13
    0x22750e1: pop    r14
    0x22750e3: pop    r15
    0x22750e5: pop    rbp
    0x22750e6: ret
    0x22750e7: jmp    22750ed
    0x22750e9: jmp    22750ed
    0x22750eb: jmp    22750ed
    0x22750ed: mov    r14,rax
    0x22750f0: mov    rdi,rsp
    0x22750f3: call   1ea0240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::~DefinitionReferenceCollection()@plt>
    0x22750f8: mov    rdi,rbx
    0x22750fb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2275100: mov    rdi,r14
    0x2275103: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274fe0";
}
#endif // XP2 scaffold
