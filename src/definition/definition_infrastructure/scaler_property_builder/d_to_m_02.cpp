
#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x222f460
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x222f460: push   r15
    0x222f462: push   r14
    0x222f464: push   r13
    0x222f466: push   r12
    0x222f468: push   rbx
    0x222f469: mov    r14,rdx
    0x222f46c: mov    r12,rsi
    0x222f46f: mov    rbx,rdi
    0x222f472: mov    rax,QWORD PTR [rbx]
    0x222f475: mov    r15,QWORD PTR [rax+0x18]
    0x222f479: call   1ea9970 <GameCore::Definition::DistrictPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x222f47e: mov    edx,0xffffffff
    0x222f483: mov    rdi,rbx
    0x222f486: mov    rsi,rax
    0x222f489: call   r15
    0x222f48c: mov    r15,rax
    0x222f48f: test   r15,r15
    0x222f492: je     222f534
    0x222f498: mov    rdi,r12
    0x222f49b: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222f4a0: mov    rbx,rax
    0x222f4a3: mov    rdi,r12
    0x222f4a6: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222f4ab: mov    r12,rax
    0x222f4ae: cmp    rbx,r12
    0x222f4b1: je     222f523
    0x222f4b3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222f4c0: mov    rax,QWORD PTR [r15]
    0x222f4c3: mov    r13,QWORD PTR [rax+0x68]
    0x222f4c7: mov    rdi,QWORD PTR [rbx]
    0x222f4ca: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222f4cf: mov    esi,0x1
    0x222f4d4: mov    rdi,r15
    0x222f4d7: mov    edx,eax
    0x222f4d9: call   r13
    0x222f4dc: mov    rax,QWORD PTR [r15]
    0x222f4df: mov    rdi,r15
    0x222f4e2: call   QWORD PTR [rax+0x20]
    0x222f4e5: test   al,al
    0x222f4e7: je     222f511
    0x222f4e9: mov    rax,QWORD PTR [r15]
    0x222f4ec: xor    esi,esi
    0x222f4ee: mov    rdi,r15
    0x222f4f1: call   QWORD PTR [rax+0xf8]
    0x222f4f7: mov    rdi,r14
    0x222f4fa: mov    esi,eax
    0x222f4fc: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x222f501: test   rax,rax
    0x222f504: je     222f511
    0x222f506: mov    rdi,QWORD PTR [rbx]
    0x222f509: mov    rsi,rax
    0x222f50c: call   1e65840 <GameCore::Definition::DistrictPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::Civic const*)@plt>
    0x222f511: mov    rax,QWORD PTR [r15]
    0x222f514: mov    rdi,r15
    0x222f517: call   QWORD PTR [rax+0x38]
    0x222f51a: add    rbx,0x8
    0x222f51e: cmp    r12,rbx
    0x222f521: jne    222f4c0
    0x222f523: mov    rdi,r15
    0x222f526: pop    rbx
    0x222f527: pop    r12
    0x222f529: pop    r13
    0x222f52b: pop    r14
    0x222f52d: pop    r15
    0x222f52f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f534: pop    rbx
    0x222f535: pop    r12
    0x222f537: pop    r13
    0x222f539: pop    r14
    0x222f53b: pop    r15
    0x222f53d: ret
    0x222f53e: jmp    222f542
    0x222f540: jmp    222f542
    0x222f542: mov    rbx,rax
    0x222f545: mov    rdi,r15
    0x222f548: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f54d: mov    rdi,rbx
    0x222f550: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222f460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictPrereqTechReferencePropertyBuilder>
// XP2 pending 0x222f560
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x222f560: push   r15
    0x222f562: push   r14
    0x222f564: push   r13
    0x222f566: push   r12
    0x222f568: push   rbx
    0x222f569: mov    r14,rdx
    0x222f56c: mov    r12,rsi
    0x222f56f: mov    rbx,rdi
    0x222f572: mov    rax,QWORD PTR [rbx]
    0x222f575: mov    r15,QWORD PTR [rax+0x18]
    0x222f579: call   1e20b70 <GameCore::Definition::DistrictPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x222f57e: mov    edx,0xffffffff
    0x222f583: mov    rdi,rbx
    0x222f586: mov    rsi,rax
    0x222f589: call   r15
    0x222f58c: mov    r15,rax
    0x222f58f: test   r15,r15
    0x222f592: je     222f634
    0x222f598: mov    rdi,r12
    0x222f59b: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222f5a0: mov    rbx,rax
    0x222f5a3: mov    rdi,r12
    0x222f5a6: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222f5ab: mov    r12,rax
    0x222f5ae: cmp    rbx,r12
    0x222f5b1: je     222f623
    0x222f5b3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222f5c0: mov    rax,QWORD PTR [r15]
    0x222f5c3: mov    r13,QWORD PTR [rax+0x68]
    0x222f5c7: mov    rdi,QWORD PTR [rbx]
    0x222f5ca: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222f5cf: mov    esi,0x1
    0x222f5d4: mov    rdi,r15
    0x222f5d7: mov    edx,eax
    0x222f5d9: call   r13
    0x222f5dc: mov    rax,QWORD PTR [r15]
    0x222f5df: mov    rdi,r15
    0x222f5e2: call   QWORD PTR [rax+0x20]
    0x222f5e5: test   al,al
    0x222f5e7: je     222f611
    0x222f5e9: mov    rax,QWORD PTR [r15]
    0x222f5ec: xor    esi,esi
    0x222f5ee: mov    rdi,r15
    0x222f5f1: call   QWORD PTR [rax+0xf8]
    0x222f5f7: mov    rdi,r14
    0x222f5fa: mov    esi,eax
    0x222f5fc: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x222f601: test   rax,rax
    0x222f604: je     222f611
    0x222f606: mov    rdi,QWORD PTR [rbx]
    0x222f609: mov    rsi,rax
    0x222f60c: call   1ec9d00 <GameCore::Definition::DistrictPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::Technology const*)@plt>
    0x222f611: mov    rax,QWORD PTR [r15]
    0x222f614: mov    rdi,r15
    0x222f617: call   QWORD PTR [rax+0x38]
    0x222f61a: add    rbx,0x8
    0x222f61e: cmp    r12,rbx
    0x222f621: jne    222f5c0
    0x222f623: mov    rdi,r15
    0x222f626: pop    rbx
    0x222f627: pop    r12
    0x222f629: pop    r13
    0x222f62b: pop    r14
    0x222f62d: pop    r15
    0x222f62f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f634: pop    rbx
    0x222f635: pop    r12
    0x222f637: pop    r13
    0x222f639: pop    r14
    0x222f63b: pop    r15
    0x222f63d: ret
    0x222f63e: jmp    222f642
    0x222f640: jmp    222f642
    0x222f642: mov    rbx,rax
    0x222f645: mov    rdi,r15
    0x222f648: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f64d: mov    rdi,rbx
    0x222f650: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222f560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictReplaceBaseDistrictReferencePropertyBuilder>
// XP2 pending 0x2230020
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictReplaceBaseDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2230020: push   r15
    0x2230022: push   r14
    0x2230024: push   r13
    0x2230026: push   r12
    0x2230028: push   rbx
    0x2230029: mov    r14,rdx
    0x223002c: mov    r12,rsi
    0x223002f: mov    rbx,rdi
    0x2230032: mov    rax,QWORD PTR [rbx]
    0x2230035: mov    r15,QWORD PTR [rax+0x18]
    0x2230039: call   1f7cd20 <GameCore::Definition::DistrictReplaceBaseDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x223003e: mov    edx,0xffffffff
    0x2230043: mov    rdi,rbx
    0x2230046: mov    rsi,rax
    0x2230049: call   r15
    0x223004c: mov    r15,rax
    0x223004f: test   r15,r15
    0x2230052: je     22300f4
    0x2230058: mov    rdi,r12
    0x223005b: call   1f49d50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::begin()@plt>
    0x2230060: mov    rbx,rax
    0x2230063: mov    rdi,r12
    0x2230066: call   1f92bc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::end()@plt>
    0x223006b: mov    r12,rax
    0x223006e: cmp    rbx,r12
    0x2230071: je     22300e3
    0x2230073: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2230080: mov    rax,QWORD PTR [r15]
    0x2230083: mov    r13,QWORD PTR [rax+0x68]
    0x2230087: mov    rdi,QWORD PTR [rbx]
    0x223008a: call   1e6aee0 <GameCore::Definition::DistrictReplace::GetDatabaseRowId() const@plt>
    0x223008f: mov    esi,0x1
    0x2230094: mov    rdi,r15
    0x2230097: mov    edx,eax
    0x2230099: call   r13
    0x223009c: mov    rax,QWORD PTR [r15]
    0x223009f: mov    rdi,r15
    0x22300a2: call   QWORD PTR [rax+0x20]
    0x22300a5: test   al,al
    0x22300a7: je     22300d1
    0x22300a9: mov    rax,QWORD PTR [r15]
    0x22300ac: xor    esi,esi
    0x22300ae: mov    rdi,r15
    0x22300b1: call   QWORD PTR [rax+0xf8]
    0x22300b7: mov    rdi,r14
    0x22300ba: mov    esi,eax
    0x22300bc: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x22300c1: test   rax,rax
    0x22300c4: je     22300d1
    0x22300c6: mov    rdi,QWORD PTR [rbx]
    0x22300c9: mov    rsi,rax
    0x22300cc: call   1e26de0 <GameCore::Definition::DistrictReplaceBaseDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::DistrictReplace*, GameCore::Definition::District const*)@plt>
    0x22300d1: mov    rax,QWORD PTR [r15]
    0x22300d4: mov    rdi,r15
    0x22300d7: call   QWORD PTR [rax+0x38]
    0x22300da: add    rbx,0x8
    0x22300de: cmp    r12,rbx
    0x22300e1: jne    2230080
    0x22300e3: mov    rdi,r15
    0x22300e6: pop    rbx
    0x22300e7: pop    r12
    0x22300e9: pop    r13
    0x22300eb: pop    r14
    0x22300ed: pop    r15
    0x22300ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22300f4: pop    rbx
    0x22300f5: pop    r12
    0x22300f7: pop    r13
    0x22300f9: pop    r14
    0x22300fb: pop    r15
    0x22300fd: ret
    0x22300fe: jmp    2230102
    0x2230100: jmp    2230102
    0x2230102: mov    rbx,rax
    0x2230105: mov    rdi,r15
    0x2230108: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223010d: mov    rdi,rbx
    0x2230110: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictReplaceReplacementDistrictReferencePropertyBuilder>
// XP2 pending 0x2230120
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictReplaceReplacementDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2230120: push   r15
    0x2230122: push   r14
    0x2230124: push   r13
    0x2230126: push   r12
    0x2230128: push   rbx
    0x2230129: mov    r14,rdx
    0x223012c: mov    r12,rsi
    0x223012f: mov    rbx,rdi
    0x2230132: mov    rax,QWORD PTR [rbx]
    0x2230135: mov    r15,QWORD PTR [rax+0x18]
    0x2230139: call   1ea95f0 <GameCore::Definition::DistrictReplaceReplacementDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x223013e: mov    edx,0xffffffff
    0x2230143: mov    rdi,rbx
    0x2230146: mov    rsi,rax
    0x2230149: call   r15
    0x223014c: mov    r15,rax
    0x223014f: test   r15,r15
    0x2230152: je     22301f4
    0x2230158: mov    rdi,r12
    0x223015b: call   1f49d50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::begin()@plt>
    0x2230160: mov    rbx,rax
    0x2230163: mov    rdi,r12
    0x2230166: call   1f92bc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::end()@plt>
    0x223016b: mov    r12,rax
    0x223016e: cmp    rbx,r12
    0x2230171: je     22301e3
    0x2230173: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2230180: mov    rax,QWORD PTR [r15]
    0x2230183: mov    r13,QWORD PTR [rax+0x68]
    0x2230187: mov    rdi,QWORD PTR [rbx]
    0x223018a: call   1e6aee0 <GameCore::Definition::DistrictReplace::GetDatabaseRowId() const@plt>
    0x223018f: mov    esi,0x1
    0x2230194: mov    rdi,r15
    0x2230197: mov    edx,eax
    0x2230199: call   r13
    0x223019c: mov    rax,QWORD PTR [r15]
    0x223019f: mov    rdi,r15
    0x22301a2: call   QWORD PTR [rax+0x20]
    0x22301a5: test   al,al
    0x22301a7: je     22301d1
    0x22301a9: mov    rax,QWORD PTR [r15]
    0x22301ac: xor    esi,esi
    0x22301ae: mov    rdi,r15
    0x22301b1: call   QWORD PTR [rax+0xf8]
    0x22301b7: mov    rdi,r14
    0x22301ba: mov    esi,eax
    0x22301bc: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x22301c1: test   rax,rax
    0x22301c4: je     22301d1
    0x22301c6: mov    rdi,QWORD PTR [rbx]
    0x22301c9: mov    rsi,rax
    0x22301cc: call   1eafa30 <GameCore::Definition::DistrictReplaceReplacementDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::DistrictReplace*, GameCore::Definition::District const*)@plt>
    0x22301d1: mov    rax,QWORD PTR [r15]
    0x22301d4: mov    rdi,r15
    0x22301d7: call   QWORD PTR [rax+0x38]
    0x22301da: add    rbx,0x8
    0x22301de: cmp    r12,rbx
    0x22301e1: jne    2230180
    0x22301e3: mov    rdi,r15
    0x22301e6: pop    rbx
    0x22301e7: pop    r12
    0x22301e9: pop    r13
    0x22301eb: pop    r14
    0x22301ed: pop    r15
    0x22301ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22301f4: pop    rbx
    0x22301f5: pop    r12
    0x22301f7: pop    r13
    0x22301f9: pop    r14
    0x22301fb: pop    r15
    0x22301fd: ret
    0x22301fe: jmp    2230202
    0x2230200: jmp    2230202
    0x2230202: mov    rbx,rax
    0x2230205: mov    rdi,r15
    0x2230208: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223020d: mov    rdi,rbx
    0x2230210: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictTraitReferencePropertyBuilder>
// XP2 pending 0x222fd80
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictTraitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions) {
    /* XP2 assembly
    0x222fd80: push   r15
    0x222fd82: push   r14
    0x222fd84: push   r13
    0x222fd86: push   r12
    0x222fd88: push   rbx
    0x222fd89: mov    r14,rdx
    0x222fd8c: mov    r12,rsi
    0x222fd8f: mov    rbx,rdi
    0x222fd92: mov    rax,QWORD PTR [rbx]
    0x222fd95: mov    r15,QWORD PTR [rax+0x18]
    0x222fd99: call   1ec5e30 <GameCore::Definition::DistrictTraitReferencePropertyBuilder::GetPropertySql()@plt>
    0x222fd9e: mov    edx,0xffffffff
    0x222fda3: mov    rdi,rbx
    0x222fda6: mov    rsi,rax
    0x222fda9: call   r15
    0x222fdac: mov    r15,rax
    0x222fdaf: test   r15,r15
    0x222fdb2: je     222fe54
    0x222fdb8: mov    rdi,r12
    0x222fdbb: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222fdc0: mov    rbx,rax
    0x222fdc3: mov    rdi,r12
    0x222fdc6: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222fdcb: mov    r12,rax
    0x222fdce: cmp    rbx,r12
    0x222fdd1: je     222fe43
    0x222fdd3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222fde0: mov    rax,QWORD PTR [r15]
    0x222fde3: mov    r13,QWORD PTR [rax+0x68]
    0x222fde7: mov    rdi,QWORD PTR [rbx]
    0x222fdea: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222fdef: mov    esi,0x1
    0x222fdf4: mov    rdi,r15
    0x222fdf7: mov    edx,eax
    0x222fdf9: call   r13
    0x222fdfc: mov    rax,QWORD PTR [r15]
    0x222fdff: mov    rdi,r15
    0x222fe02: call   QWORD PTR [rax+0x20]
    0x222fe05: test   al,al
    0x222fe07: je     222fe31
    0x222fe09: mov    rax,QWORD PTR [r15]
    0x222fe0c: xor    esi,esi
    0x222fe0e: mov    rdi,r15
    0x222fe11: call   QWORD PTR [rax+0xf8]
    0x222fe17: mov    rdi,r14
    0x222fe1a: mov    esi,eax
    0x222fe1c: call   1f5d680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int) const@plt>
    0x222fe21: test   rax,rax
    0x222fe24: je     222fe31
    0x222fe26: mov    rdi,QWORD PTR [rbx]
    0x222fe29: mov    rsi,rax
    0x222fe2c: call   1e544f0 <GameCore::Definition::DistrictTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::Trait const*)@plt>
    0x222fe31: mov    rax,QWORD PTR [r15]
    0x222fe34: mov    rdi,r15
    0x222fe37: call   QWORD PTR [rax+0x38]
    0x222fe3a: add    rbx,0x8
    0x222fe3e: cmp    r12,rbx
    0x222fe41: jne    222fde0
    0x222fe43: mov    rdi,r15
    0x222fe46: pop    rbx
    0x222fe47: pop    r12
    0x222fe49: pop    r13
    0x222fe4b: pop    r14
    0x222fe4d: pop    r15
    0x222fe4f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222fe54: pop    rbx
    0x222fe55: pop    r12
    0x222fe57: pop    r13
    0x222fe59: pop    r14
    0x222fe5b: pop    r15
    0x222fe5d: ret
    0x222fe5e: jmp    222fe62
    0x222fe60: jmp    222fe62
    0x222fe62: mov    rbx,rax
    0x222fe65: mov    rdi,r15
    0x222fe68: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222fe6d: mov    rdi,rbx
    0x222fe70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222fd80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_AdjacencyYieldChangeReferencePropertyBuilder>
// XP2 pending 0x2230290
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_AdjacencyYieldChangeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x2230290: push   r15
    0x2230292: push   r14
    0x2230294: push   r13
    0x2230296: push   r12
    0x2230298: push   rbx
    0x2230299: mov    r14,rdx
    0x223029c: mov    r12,rsi
    0x223029f: mov    rbx,rdi
    0x22302a2: mov    rax,QWORD PTR [rbx]
    0x22302a5: mov    r15,QWORD PTR [rax+0x18]
    0x22302a9: call   1f9b840 <GameCore::Definition::District_AdjacencyYieldChangeReferencePropertyBuilder::GetPropertySql()@plt>
    0x22302ae: mov    edx,0xffffffff
    0x22302b3: mov    rdi,rbx
    0x22302b6: mov    rsi,rax
    0x22302b9: call   r15
    0x22302bc: mov    r15,rax
    0x22302bf: test   r15,r15
    0x22302c2: je     2230364
    0x22302c8: mov    rdi,r12
    0x22302cb: call   1f774d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>::begin()@plt>
    0x22302d0: mov    rbx,rax
    0x22302d3: mov    rdi,r12
    0x22302d6: call   1f02460 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>::end()@plt>
    0x22302db: mov    r12,rax
    0x22302de: cmp    rbx,r12
    0x22302e1: je     2230353
    0x22302e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22302f0: mov    rax,QWORD PTR [r15]
    0x22302f3: mov    r13,QWORD PTR [rax+0x68]
    0x22302f7: mov    rdi,QWORD PTR [rbx]
    0x22302fa: call   1f47d00 <GameCore::Definition::District_Adjacency::GetDatabaseRowId() const@plt>
    0x22302ff: mov    esi,0x1
    0x2230304: mov    rdi,r15
    0x2230307: mov    edx,eax
    0x2230309: call   r13
    0x223030c: mov    rax,QWORD PTR [r15]
    0x223030f: mov    rdi,r15
    0x2230312: call   QWORD PTR [rax+0x20]
    0x2230315: test   al,al
    0x2230317: je     2230341
    0x2230319: mov    rax,QWORD PTR [r15]
    0x223031c: xor    esi,esi
    0x223031e: mov    rdi,r15
    0x2230321: call   QWORD PTR [rax+0xf8]
    0x2230327: mov    rdi,r14
    0x223032a: mov    esi,eax
    0x223032c: call   1f3cef0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::AtRow(int) const@plt>
    0x2230331: test   rax,rax
    0x2230334: je     2230341
    0x2230336: mov    rdi,QWORD PTR [rbx]
    0x2230339: mov    rsi,rax
    0x223033c: call   1fa04d0 <GameCore::Definition::District_AdjacencyYieldChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_Adjacency*, GameCore::Definition::Adjacency_YieldChange const*)@plt>
    0x2230341: mov    rax,QWORD PTR [r15]
    0x2230344: mov    rdi,r15
    0x2230347: call   QWORD PTR [rax+0x38]
    0x223034a: add    rbx,0x8
    0x223034e: cmp    r12,rbx
    0x2230351: jne    22302f0
    0x2230353: mov    rdi,r15
    0x2230356: pop    rbx
    0x2230357: pop    r12
    0x2230359: pop    r13
    0x223035b: pop    r14
    0x223035d: pop    r15
    0x223035f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2230364: pop    rbx
    0x2230365: pop    r12
    0x2230367: pop    r13
    0x2230369: pop    r14
    0x223036b: pop    r15
    0x223036d: ret
    0x223036e: jmp    2230372
    0x2230370: jmp    2230372
    0x2230372: mov    rbx,rax
    0x2230375: mov    rdi,r15
    0x2230378: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223037d: mov    rdi,rbx
    0x2230380: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenGreatPersonPointDistrictReferencePropertyBuilder>
// XP2 pending 0x2230490
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenGreatPersonPointDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2230490: push   r15
    0x2230492: push   r14
    0x2230494: push   r13
    0x2230496: push   r12
    0x2230498: push   rbx
    0x2230499: mov    r14,rdx
    0x223049c: mov    r12,rsi
    0x223049f: mov    rbx,rdi
    0x22304a2: mov    rax,QWORD PTR [rbx]
    0x22304a5: mov    r15,QWORD PTR [rax+0x18]
    0x22304a9: call   1e92f00 <GameCore::Definition::District_CitizenGreatPersonPointDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x22304ae: mov    edx,0xffffffff
    0x22304b3: mov    rdi,rbx
    0x22304b6: mov    rsi,rax
    0x22304b9: call   r15
    0x22304bc: mov    r15,rax
    0x22304bf: test   r15,r15
    0x22304c2: je     2230564
    0x22304c8: mov    rdi,r12
    0x22304cb: call   1efd780 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::begin()@plt>
    0x22304d0: mov    rbx,rax
    0x22304d3: mov    rdi,r12
    0x22304d6: call   1e85950 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::end()@plt>
    0x22304db: mov    r12,rax
    0x22304de: cmp    rbx,r12
    0x22304e1: je     2230553
    0x22304e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22304f0: mov    rax,QWORD PTR [r15]
    0x22304f3: mov    r13,QWORD PTR [rax+0x68]
    0x22304f7: mov    rdi,QWORD PTR [rbx]
    0x22304fa: call   1f55dc0 <GameCore::Definition::District_CitizenGreatPersonPoint::GetDatabaseRowId() const@plt>
    0x22304ff: mov    esi,0x1
    0x2230504: mov    rdi,r15
    0x2230507: mov    edx,eax
    0x2230509: call   r13
    0x223050c: mov    rax,QWORD PTR [r15]
    0x223050f: mov    rdi,r15
    0x2230512: call   QWORD PTR [rax+0x20]
    0x2230515: test   al,al
    0x2230517: je     2230541
    0x2230519: mov    rax,QWORD PTR [r15]
    0x223051c: xor    esi,esi
    0x223051e: mov    rdi,r15
    0x2230521: call   QWORD PTR [rax+0xf8]
    0x2230527: mov    rdi,r14
    0x223052a: mov    esi,eax
    0x223052c: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x2230531: test   rax,rax
    0x2230534: je     2230541
    0x2230536: mov    rdi,QWORD PTR [rbx]
    0x2230539: mov    rsi,rax
    0x223053c: call   1e3a3b0 <GameCore::Definition::District_CitizenGreatPersonPointDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint*, GameCore::Definition::District const*)@plt>
    0x2230541: mov    rax,QWORD PTR [r15]
    0x2230544: mov    rdi,r15
    0x2230547: call   QWORD PTR [rax+0x38]
    0x223054a: add    rbx,0x8
    0x223054e: cmp    r12,rbx
    0x2230551: jne    22304f0
    0x2230553: mov    rdi,r15
    0x2230556: pop    rbx
    0x2230557: pop    r12
    0x2230559: pop    r13
    0x223055b: pop    r14
    0x223055d: pop    r15
    0x223055f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2230564: pop    rbx
    0x2230565: pop    r12
    0x2230567: pop    r13
    0x2230569: pop    r14
    0x223056b: pop    r15
    0x223056d: ret
    0x223056e: jmp    2230572
    0x2230570: jmp    2230572
    0x2230572: mov    rbx,rax
    0x2230575: mov    rdi,r15
    0x2230578: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223057d: mov    rdi,rbx
    0x2230580: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder>
// XP2 pending 0x2230590
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & referencedDefinitions) {
    /* XP2 assembly
    0x2230590: push   r15
    0x2230592: push   r14
    0x2230594: push   r13
    0x2230596: push   r12
    0x2230598: push   rbx
    0x2230599: mov    r14,rdx
    0x223059c: mov    r12,rsi
    0x223059f: mov    rbx,rdi
    0x22305a2: mov    rax,QWORD PTR [rbx]
    0x22305a5: mov    r15,QWORD PTR [rax+0x18]
    0x22305a9: call   1f779f0 <GameCore::Definition::District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql()@plt>
    0x22305ae: mov    edx,0xffffffff
    0x22305b3: mov    rdi,rbx
    0x22305b6: mov    rsi,rax
    0x22305b9: call   r15
    0x22305bc: mov    r15,rax
    0x22305bf: test   r15,r15
    0x22305c2: je     2230664
    0x22305c8: mov    rdi,r12
    0x22305cb: call   1efd780 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::begin()@plt>
    0x22305d0: mov    rbx,rax
    0x22305d3: mov    rdi,r12
    0x22305d6: call   1e85950 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::end()@plt>
    0x22305db: mov    r12,rax
    0x22305de: cmp    rbx,r12
    0x22305e1: je     2230653
    0x22305e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22305f0: mov    rax,QWORD PTR [r15]
    0x22305f3: mov    r13,QWORD PTR [rax+0x68]
    0x22305f7: mov    rdi,QWORD PTR [rbx]
    0x22305fa: call   1f55dc0 <GameCore::Definition::District_CitizenGreatPersonPoint::GetDatabaseRowId() const@plt>
    0x22305ff: mov    esi,0x1
    0x2230604: mov    rdi,r15
    0x2230607: mov    edx,eax
    0x2230609: call   r13
    0x223060c: mov    rax,QWORD PTR [r15]
    0x223060f: mov    rdi,r15
    0x2230612: call   QWORD PTR [rax+0x20]
    0x2230615: test   al,al
    0x2230617: je     2230641
    0x2230619: mov    rax,QWORD PTR [r15]
    0x223061c: xor    esi,esi
    0x223061e: mov    rdi,r15
    0x2230621: call   QWORD PTR [rax+0xf8]
    0x2230627: mov    rdi,r14
    0x223062a: mov    esi,eax
    0x223062c: call   1f99be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::AtRow(int) const@plt>
    0x2230631: test   rax,rax
    0x2230634: je     2230641
    0x2230636: mov    rdi,QWORD PTR [rbx]
    0x2230639: mov    rsi,rax
    0x223063c: call   1f01770 <GameCore::Definition::District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint*, GameCore::Definition::GreatPersonClass const*)@plt>
    0x2230641: mov    rax,QWORD PTR [r15]
    0x2230644: mov    rdi,r15
    0x2230647: call   QWORD PTR [rax+0x38]
    0x223064a: add    rbx,0x8
    0x223064e: cmp    r12,rbx
    0x2230651: jne    22305f0
    0x2230653: mov    rdi,r15
    0x2230656: pop    rbx
    0x2230657: pop    r12
    0x2230659: pop    r13
    0x223065b: pop    r14
    0x223065d: pop    r15
    0x223065f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2230664: pop    rbx
    0x2230665: pop    r12
    0x2230667: pop    r13
    0x2230669: pop    r14
    0x223066b: pop    r15
    0x223066d: ret
    0x223066e: jmp    2230672
    0x2230670: jmp    2230672
    0x2230672: mov    rbx,rax
    0x2230675: mov    rdi,r15
    0x2230678: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223067d: mov    rdi,rbx
    0x2230680: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenYieldChangeDistrictReferencePropertyBuilder>
// XP2 pending 0x2230710
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenYieldChangeDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2230710: push   r15
    0x2230712: push   r14
    0x2230714: push   r13
    0x2230716: push   r12
    0x2230718: push   rbx
    0x2230719: mov    r14,rdx
    0x223071c: mov    r12,rsi
    0x223071f: mov    rbx,rdi
    0x2230722: mov    rax,QWORD PTR [rbx]
    0x2230725: mov    r15,QWORD PTR [rax+0x18]
    0x2230729: call   1e17730 <GameCore::Definition::District_CitizenYieldChangeDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x223072e: mov    edx,0xffffffff
    0x2230733: mov    rdi,rbx
    0x2230736: mov    rsi,rax
    0x2230739: call   r15
    0x223073c: mov    r15,rax
    0x223073f: test   r15,r15
    0x2230742: je     22307e4
    0x2230748: mov    rdi,r12
    0x223074b: call   1ec08a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::begin()@plt>
    0x2230750: mov    rbx,rax
    0x2230753: mov    rdi,r12
    0x2230756: call   1f8d1f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::end()@plt>
    0x223075b: mov    r12,rax
    0x223075e: cmp    rbx,r12
    0x2230761: je     22307d3
    0x2230763: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2230770: mov    rax,QWORD PTR [r15]
    0x2230773: mov    r13,QWORD PTR [rax+0x68]
    0x2230777: mov    rdi,QWORD PTR [rbx]
    0x223077a: call   1f21330 <GameCore::Definition::District_CitizenYieldChange::GetDatabaseRowId() const@plt>
    0x223077f: mov    esi,0x1
    0x2230784: mov    rdi,r15
    0x2230787: mov    edx,eax
    0x2230789: call   r13
    0x223078c: mov    rax,QWORD PTR [r15]
    0x223078f: mov    rdi,r15
    0x2230792: call   QWORD PTR [rax+0x20]
    0x2230795: test   al,al
    0x2230797: je     22307c1
    0x2230799: mov    rax,QWORD PTR [r15]
    0x223079c: xor    esi,esi
    0x223079e: mov    rdi,r15
    0x22307a1: call   QWORD PTR [rax+0xf8]
    0x22307a7: mov    rdi,r14
    0x22307aa: mov    esi,eax
    0x22307ac: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x22307b1: test   rax,rax
    0x22307b4: je     22307c1
    0x22307b6: mov    rdi,QWORD PTR [rbx]
    0x22307b9: mov    rsi,rax
    0x22307bc: call   1f53050 <GameCore::Definition::District_CitizenYieldChangeDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenYieldChange*, GameCore::Definition::District const*)@plt>
    0x22307c1: mov    rax,QWORD PTR [r15]
    0x22307c4: mov    rdi,r15
    0x22307c7: call   QWORD PTR [rax+0x38]
    0x22307ca: add    rbx,0x8
    0x22307ce: cmp    r12,rbx
    0x22307d1: jne    2230770
    0x22307d3: mov    rdi,r15
    0x22307d6: pop    rbx
    0x22307d7: pop    r12
    0x22307d9: pop    r13
    0x22307db: pop    r14
    0x22307dd: pop    r15
    0x22307df: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22307e4: pop    rbx
    0x22307e5: pop    r12
    0x22307e7: pop    r13
    0x22307e9: pop    r14
    0x22307eb: pop    r15
    0x22307ed: ret
    0x22307ee: jmp    22307f2
    0x22307f0: jmp    22307f2
    0x22307f2: mov    rbx,rax
    0x22307f5: mov    rdi,r15
    0x22307f8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22307fd: mov    rdi,rbx
    0x2230800: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenYieldChangeYieldReferencePropertyBuilder>
// XP2 pending 0x2230810
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenYieldChangeYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2230810: push   r15
    0x2230812: push   r14
    0x2230814: push   r13
    0x2230816: push   r12
    0x2230818: push   rbx
    0x2230819: mov    r14,rdx
    0x223081c: mov    r12,rsi
    0x223081f: mov    rbx,rdi
    0x2230822: mov    rax,QWORD PTR [rbx]
    0x2230825: mov    r15,QWORD PTR [rax+0x18]
    0x2230829: call   1f13dd0 <GameCore::Definition::District_CitizenYieldChangeYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x223082e: mov    edx,0xffffffff
    0x2230833: mov    rdi,rbx
    0x2230836: mov    rsi,rax
    0x2230839: call   r15
    0x223083c: mov    r15,rax
    0x223083f: test   r15,r15
    0x2230842: je     22308e4
    0x2230848: mov    rdi,r12
    0x223084b: call   1ec08a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::begin()@plt>
    0x2230850: mov    rbx,rax
    0x2230853: mov    rdi,r12
    0x2230856: call   1f8d1f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::end()@plt>
    0x223085b: mov    r12,rax
    0x223085e: cmp    rbx,r12
    0x2230861: je     22308d3
    0x2230863: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2230870: mov    rax,QWORD PTR [r15]
    0x2230873: mov    r13,QWORD PTR [rax+0x68]
    0x2230877: mov    rdi,QWORD PTR [rbx]
    0x223087a: call   1f21330 <GameCore::Definition::District_CitizenYieldChange::GetDatabaseRowId() const@plt>
    0x223087f: mov    esi,0x1
    0x2230884: mov    rdi,r15
    0x2230887: mov    edx,eax
    0x2230889: call   r13
    0x223088c: mov    rax,QWORD PTR [r15]
    0x223088f: mov    rdi,r15
    0x2230892: call   QWORD PTR [rax+0x20]
    0x2230895: test   al,al
    0x2230897: je     22308c1
    0x2230899: mov    rax,QWORD PTR [r15]
    0x223089c: xor    esi,esi
    0x223089e: mov    rdi,r15
    0x22308a1: call   QWORD PTR [rax+0xf8]
    0x22308a7: mov    rdi,r14
    0x22308aa: mov    esi,eax
    0x22308ac: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x22308b1: test   rax,rax
    0x22308b4: je     22308c1
    0x22308b6: mov    rdi,QWORD PTR [rbx]
    0x22308b9: mov    rsi,rax
    0x22308bc: call   1e87f50 <GameCore::Definition::District_CitizenYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenYieldChange*, GameCore::Definition::Yield const*)@plt>
    0x22308c1: mov    rax,QWORD PTR [r15]
    0x22308c4: mov    rdi,r15
    0x22308c7: call   QWORD PTR [rax+0x38]
    0x22308ca: add    rbx,0x8
    0x22308ce: cmp    r12,rbx
    0x22308d1: jne    2230870
    0x22308d3: mov    rdi,r15
    0x22308d6: pop    rbx
    0x22308d7: pop    r12
    0x22308d9: pop    r13
    0x22308db: pop    r14
    0x22308dd: pop    r15
    0x22308df: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22308e4: pop    rbx
    0x22308e5: pop    r12
    0x22308e7: pop    r13
    0x22308e9: pop    r14
    0x22308eb: pop    r15
    0x22308ed: ret
    0x22308ee: jmp    22308f2
    0x22308f0: jmp    22308f2
    0x22308f2: mov    rbx,rax
    0x22308f5: mov    rdi,r15
    0x22308f8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22308fd: mov    rdi,rbx
    0x2230900: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_GreatPersonPointDistrictReferencePropertyBuilder>
// XP2 pending 0x2230990
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_GreatPersonPointDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2230990: push   r15
    0x2230992: push   r14
    0x2230994: push   r13
    0x2230996: push   r12
    0x2230998: push   rbx
    0x2230999: mov    r14,rdx
    0x223099c: mov    r12,rsi
    0x223099f: mov    rbx,rdi
    0x22309a2: mov    rax,QWORD PTR [rbx]
    0x22309a5: mov    r15,QWORD PTR [rax+0x18]
    0x22309a9: call   1f2c640 <GameCore::Definition::District_GreatPersonPointDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x22309ae: mov    edx,0xffffffff
    0x22309b3: mov    rdi,rbx
    0x22309b6: mov    rsi,rax
    0x22309b9: call   r15
    0x22309bc: mov    r15,rax
    0x22309bf: test   r15,r15
    0x22309c2: je     2230a64
    0x22309c8: mov    rdi,r12
    0x22309cb: call   1f2a330 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::begin()@plt>
    0x22309d0: mov    rbx,rax
    0x22309d3: mov    rdi,r12
    0x22309d6: call   1f1af80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::end()@plt>
    0x22309db: mov    r12,rax
    0x22309de: cmp    rbx,r12
    0x22309e1: je     2230a53
    0x22309e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22309f0: mov    rax,QWORD PTR [r15]
    0x22309f3: mov    r13,QWORD PTR [rax+0x68]
    0x22309f7: mov    rdi,QWORD PTR [rbx]
    0x22309fa: call   1e15620 <GameCore::Definition::District_GreatPersonPoint::GetDatabaseRowId() const@plt>
    0x22309ff: mov    esi,0x1
    0x2230a04: mov    rdi,r15
    0x2230a07: mov    edx,eax
    0x2230a09: call   r13
    0x2230a0c: mov    rax,QWORD PTR [r15]
    0x2230a0f: mov    rdi,r15
    0x2230a12: call   QWORD PTR [rax+0x20]
    0x2230a15: test   al,al
    0x2230a17: je     2230a41
    0x2230a19: mov    rax,QWORD PTR [r15]
    0x2230a1c: xor    esi,esi
    0x2230a1e: mov    rdi,r15
    0x2230a21: call   QWORD PTR [rax+0xf8]
    0x2230a27: mov    rdi,r14
    0x2230a2a: mov    esi,eax
    0x2230a2c: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x2230a31: test   rax,rax
    0x2230a34: je     2230a41
    0x2230a36: mov    rdi,QWORD PTR [rbx]
    0x2230a39: mov    rsi,rax
    0x2230a3c: call   1ec93d0 <GameCore::Definition::District_GreatPersonPointDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_GreatPersonPoint*, GameCore::Definition::District const*)@plt>
    0x2230a41: mov    rax,QWORD PTR [r15]
    0x2230a44: mov    rdi,r15
    0x2230a47: call   QWORD PTR [rax+0x38]
    0x2230a4a: add    rbx,0x8
    0x2230a4e: cmp    r12,rbx
    0x2230a51: jne    22309f0
    0x2230a53: mov    rdi,r15
    0x2230a56: pop    rbx
    0x2230a57: pop    r12
    0x2230a59: pop    r13
    0x2230a5b: pop    r14
    0x2230a5d: pop    r15
    0x2230a5f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2230a64: pop    rbx
    0x2230a65: pop    r12
    0x2230a67: pop    r13
    0x2230a69: pop    r14
    0x2230a6b: pop    r15
    0x2230a6d: ret
    0x2230a6e: jmp    2230a72
    0x2230a70: jmp    2230a72
    0x2230a72: mov    rbx,rax
    0x2230a75: mov    rdi,r15
    0x2230a78: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2230a7d: mov    rdi,rbx
    0x2230a80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_GreatPersonPointGreatPersonClassReferencePropertyBuilder>
// XP2 pending 0x2230a90
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_GreatPersonPointGreatPersonClassReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & referencedDefinitions) {
    /* XP2 assembly
    0x2230a90: push   r15
    0x2230a92: push   r14
    0x2230a94: push   r13
    0x2230a96: push   r12
    0x2230a98: push   rbx
    0x2230a99: mov    r14,rdx
    0x2230a9c: mov    r12,rsi
    0x2230a9f: mov    rbx,rdi
    0x2230aa2: mov    rax,QWORD PTR [rbx]
    0x2230aa5: mov    r15,QWORD PTR [rax+0x18]
    0x2230aa9: call   1e1e1f0 <GameCore::Definition::District_GreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql()@plt>
    0x2230aae: mov    edx,0xffffffff
    0x2230ab3: mov    rdi,rbx
    0x2230ab6: mov    rsi,rax
    0x2230ab9: call   r15
    0x2230abc: mov    r15,rax
    0x2230abf: test   r15,r15
    0x2230ac2: je     2230b64
    0x2230ac8: mov    rdi,r12
    0x2230acb: call   1f2a330 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::begin()@plt>
    0x2230ad0: mov    rbx,rax
    0x2230ad3: mov    rdi,r12
    0x2230ad6: call   1f1af80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::end()@plt>
    0x2230adb: mov    r12,rax
    0x2230ade: cmp    rbx,r12
    0x2230ae1: je     2230b53
    0x2230ae3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2230af0: mov    rax,QWORD PTR [r15]
    0x2230af3: mov    r13,QWORD PTR [rax+0x68]
    0x2230af7: mov    rdi,QWORD PTR [rbx]
    0x2230afa: call   1e15620 <GameCore::Definition::District_GreatPersonPoint::GetDatabaseRowId() const@plt>
    0x2230aff: mov    esi,0x1
    0x2230b04: mov    rdi,r15
    0x2230b07: mov    edx,eax
    0x2230b09: call   r13
    0x2230b0c: mov    rax,QWORD PTR [r15]
    0x2230b0f: mov    rdi,r15
    0x2230b12: call   QWORD PTR [rax+0x20]
    0x2230b15: test   al,al
    0x2230b17: je     2230b41
    0x2230b19: mov    rax,QWORD PTR [r15]
    0x2230b1c: xor    esi,esi
    0x2230b1e: mov    rdi,r15
    0x2230b21: call   QWORD PTR [rax+0xf8]
    0x2230b27: mov    rdi,r14
    0x2230b2a: mov    esi,eax
    0x2230b2c: call   1f99be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::AtRow(int) const@plt>
    0x2230b31: test   rax,rax
    0x2230b34: je     2230b41
    0x2230b36: mov    rdi,QWORD PTR [rbx]
    0x2230b39: mov    rsi,rax
    0x2230b3c: call   1f83700 <GameCore::Definition::District_GreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_GreatPersonPoint*, GameCore::Definition::GreatPersonClass const*)@plt>
    0x2230b41: mov    rax,QWORD PTR [r15]
    0x2230b44: mov    rdi,r15
    0x2230b47: call   QWORD PTR [rax+0x38]
    0x2230b4a: add    rbx,0x8
    0x2230b4e: cmp    r12,rbx
    0x2230b51: jne    2230af0
    0x2230b53: mov    rdi,r15
    0x2230b56: pop    rbx
    0x2230b57: pop    r12
    0x2230b59: pop    r13
    0x2230b5b: pop    r14
    0x2230b5d: pop    r15
    0x2230b5f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2230b64: pop    rbx
    0x2230b65: pop    r12
    0x2230b67: pop    r13
    0x2230b69: pop    r14
    0x2230b6b: pop    r15
    0x2230b6d: ret
    0x2230b6e: jmp    2230b72
    0x2230b70: jmp    2230b72
    0x2230b72: mov    rbx,rax
    0x2230b75: mov    rdi,r15
    0x2230b78: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2230b7d: mov    rdi,rbx
    0x2230b80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_TradeRouteYieldDistrictReferencePropertyBuilder>
// XP2 pending 0x2230c30
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_TradeRouteYieldDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2230c30: push   r15
    0x2230c32: push   r14
    0x2230c34: push   r13
    0x2230c36: push   r12
    0x2230c38: push   rbx
    0x2230c39: mov    r14,rdx
    0x2230c3c: mov    r12,rsi
    0x2230c3f: mov    rbx,rdi
    0x2230c42: mov    rax,QWORD PTR [rbx]
    0x2230c45: mov    r15,QWORD PTR [rax+0x18]
    0x2230c49: call   1f6fe00 <GameCore::Definition::District_TradeRouteYieldDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x2230c4e: mov    edx,0xffffffff
    0x2230c53: mov    rdi,rbx
    0x2230c56: mov    rsi,rax
    0x2230c59: call   r15
    0x2230c5c: mov    r15,rax
    0x2230c5f: test   r15,r15
    0x2230c62: je     2230d04
    0x2230c68: mov    rdi,r12
    0x2230c6b: call   1f2a390 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::begin()@plt>
    0x2230c70: mov    rbx,rax
    0x2230c73: mov    rdi,r12
    0x2230c76: call   1ecc7b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::end()@plt>
    0x2230c7b: mov    r12,rax
    0x2230c7e: cmp    rbx,r12
    0x2230c81: je     2230cf3
    0x2230c83: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2230c90: mov    rax,QWORD PTR [r15]
    0x2230c93: mov    r13,QWORD PTR [rax+0x68]
    0x2230c97: mov    rdi,QWORD PTR [rbx]
    0x2230c9a: call   1f5d010 <GameCore::Definition::District_TradeRouteYield::GetDatabaseRowId() const@plt>
    0x2230c9f: mov    esi,0x1
    0x2230ca4: mov    rdi,r15
    0x2230ca7: mov    edx,eax
    0x2230ca9: call   r13
    0x2230cac: mov    rax,QWORD PTR [r15]
    0x2230caf: mov    rdi,r15
    0x2230cb2: call   QWORD PTR [rax+0x20]
    0x2230cb5: test   al,al
    0x2230cb7: je     2230ce1
    0x2230cb9: mov    rax,QWORD PTR [r15]
    0x2230cbc: xor    esi,esi
    0x2230cbe: mov    rdi,r15
    0x2230cc1: call   QWORD PTR [rax+0xf8]
    0x2230cc7: mov    rdi,r14
    0x2230cca: mov    esi,eax
    0x2230ccc: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x2230cd1: test   rax,rax
    0x2230cd4: je     2230ce1
    0x2230cd6: mov    rdi,QWORD PTR [rbx]
    0x2230cd9: mov    rsi,rax
    0x2230cdc: call   1eb9d30 <GameCore::Definition::District_TradeRouteYieldDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_TradeRouteYield*, GameCore::Definition::District const*)@plt>
    0x2230ce1: mov    rax,QWORD PTR [r15]
    0x2230ce4: mov    rdi,r15
    0x2230ce7: call   QWORD PTR [rax+0x38]
    0x2230cea: add    rbx,0x8
    0x2230cee: cmp    r12,rbx
    0x2230cf1: jne    2230c90
    0x2230cf3: mov    rdi,r15
    0x2230cf6: pop    rbx
    0x2230cf7: pop    r12
    0x2230cf9: pop    r13
    0x2230cfb: pop    r14
    0x2230cfd: pop    r15
    0x2230cff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2230d04: pop    rbx
    0x2230d05: pop    r12
    0x2230d07: pop    r13
    0x2230d09: pop    r14
    0x2230d0b: pop    r15
    0x2230d0d: ret
    0x2230d0e: jmp    2230d12
    0x2230d10: jmp    2230d12
    0x2230d12: mov    rbx,rax
    0x2230d15: mov    rdi,r15
    0x2230d18: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2230d1d: mov    rdi,rbx
    0x2230d20: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_TradeRouteYieldYieldReferencePropertyBuilder>
// XP2 pending 0x2230d30
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_TradeRouteYieldYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2230d30: push   r15
    0x2230d32: push   r14
    0x2230d34: push   r13
    0x2230d36: push   r12
    0x2230d38: push   rbx
    0x2230d39: mov    r14,rdx
    0x2230d3c: mov    r12,rsi
    0x2230d3f: mov    rbx,rdi
    0x2230d42: mov    rax,QWORD PTR [rbx]
    0x2230d45: mov    r15,QWORD PTR [rax+0x18]
    0x2230d49: call   1e2f540 <GameCore::Definition::District_TradeRouteYieldYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x2230d4e: mov    edx,0xffffffff
    0x2230d53: mov    rdi,rbx
    0x2230d56: mov    rsi,rax
    0x2230d59: call   r15
    0x2230d5c: mov    r15,rax
    0x2230d5f: test   r15,r15
    0x2230d62: je     2230e04
    0x2230d68: mov    rdi,r12
    0x2230d6b: call   1f2a390 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::begin()@plt>
    0x2230d70: mov    rbx,rax
    0x2230d73: mov    rdi,r12
    0x2230d76: call   1ecc7b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::end()@plt>
    0x2230d7b: mov    r12,rax
    0x2230d7e: cmp    rbx,r12
    0x2230d81: je     2230df3
    0x2230d83: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2230d90: mov    rax,QWORD PTR [r15]
    0x2230d93: mov    r13,QWORD PTR [rax+0x68]
    0x2230d97: mov    rdi,QWORD PTR [rbx]
    0x2230d9a: call   1f5d010 <GameCore::Definition::District_TradeRouteYield::GetDatabaseRowId() const@plt>
    0x2230d9f: mov    esi,0x1
    0x2230da4: mov    rdi,r15
    0x2230da7: mov    edx,eax
    0x2230da9: call   r13
    0x2230dac: mov    rax,QWORD PTR [r15]
    0x2230daf: mov    rdi,r15
    0x2230db2: call   QWORD PTR [rax+0x20]
    0x2230db5: test   al,al
    0x2230db7: je     2230de1
    0x2230db9: mov    rax,QWORD PTR [r15]
    0x2230dbc: xor    esi,esi
    0x2230dbe: mov    rdi,r15
    0x2230dc1: call   QWORD PTR [rax+0xf8]
    0x2230dc7: mov    rdi,r14
    0x2230dca: mov    esi,eax
    0x2230dcc: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2230dd1: test   rax,rax
    0x2230dd4: je     2230de1
    0x2230dd6: mov    rdi,QWORD PTR [rbx]
    0x2230dd9: mov    rsi,rax
    0x2230ddc: call   1f0afc0 <GameCore::Definition::District_TradeRouteYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_TradeRouteYield*, GameCore::Definition::Yield const*)@plt>
    0x2230de1: mov    rax,QWORD PTR [r15]
    0x2230de4: mov    rdi,r15
    0x2230de7: call   QWORD PTR [rax+0x38]
    0x2230dea: add    rbx,0x8
    0x2230dee: cmp    r12,rbx
    0x2230df1: jne    2230d90
    0x2230df3: mov    rdi,r15
    0x2230df6: pop    rbx
    0x2230df7: pop    r12
    0x2230df9: pop    r13
    0x2230dfb: pop    r14
    0x2230dfd: pop    r15
    0x2230dff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2230e04: pop    rbx
    0x2230e05: pop    r12
    0x2230e07: pop    r13
    0x2230e09: pop    r14
    0x2230e0b: pop    r15
    0x2230e0d: ret
    0x2230e0e: jmp    2230e12
    0x2230e10: jmp    2230e12
    0x2230e12: mov    rbx,rax
    0x2230e15: mov    rdi,r15
    0x2230e18: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2230e1d: mov    rdi,rbx
    0x2230e20: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230d30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAllianceEmergencyTextBlockPropertyBuilder>
// XP2 pending 0x2231220
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAllianceEmergencyTextBlockPropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> & referencedDefinitions) {
    /* XP2 assembly
    0x2231220: push   r15
    0x2231222: push   r14
    0x2231224: push   r13
    0x2231226: push   r12
    0x2231228: push   rbx
    0x2231229: mov    r14,rdx
    0x223122c: mov    r12,rsi
    0x223122f: mov    rbx,rdi
    0x2231232: mov    rax,QWORD PTR [rbx]
    0x2231235: mov    r15,QWORD PTR [rax+0x18]
    0x2231239: call   1f1eb90 <GameCore::Definition::EmergencyAllianceEmergencyTextBlockPropertyBuilder::GetPropertySql()@plt>
    0x223123e: mov    edx,0xffffffff
    0x2231243: mov    rdi,rbx
    0x2231246: mov    rsi,rax
    0x2231249: call   r15
    0x223124c: mov    r15,rax
    0x223124f: test   r15,r15
    0x2231252: je     22312f4
    0x2231258: mov    rdi,r12
    0x223125b: call   1f56a80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::begin()@plt>
    0x2231260: mov    rbx,rax
    0x2231263: mov    rdi,r12
    0x2231266: call   1f3bc40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::end()@plt>
    0x223126b: mov    r12,rax
    0x223126e: cmp    rbx,r12
    0x2231271: je     22312e3
    0x2231273: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2231280: mov    rax,QWORD PTR [r15]
    0x2231283: mov    r13,QWORD PTR [rax+0x68]
    0x2231287: mov    rdi,QWORD PTR [rbx]
    0x223128a: call   1f1bff0 <GameCore::Definition::EmergencyAlliance::GetDatabaseRowId() const@plt>
    0x223128f: mov    esi,0x1
    0x2231294: mov    rdi,r15
    0x2231297: mov    edx,eax
    0x2231299: call   r13
    0x223129c: mov    rax,QWORD PTR [r15]
    0x223129f: mov    rdi,r15
    0x22312a2: call   QWORD PTR [rax+0x20]
    0x22312a5: test   al,al
    0x22312a7: je     22312d1
    0x22312a9: mov    rax,QWORD PTR [r15]
    0x22312ac: xor    esi,esi
    0x22312ae: mov    rdi,r15
    0x22312b1: call   QWORD PTR [rax+0xf8]
    0x22312b7: mov    rdi,r14
    0x22312ba: mov    esi,eax
    0x22312bc: call   1e1d7a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::AtRow(int) const@plt>
    0x22312c1: test   rax,rax
    0x22312c4: je     22312d1
    0x22312c6: mov    rdi,QWORD PTR [rbx]
    0x22312c9: mov    rsi,rax
    0x22312cc: call   1edf130 <GameCore::Definition::EmergencyAllianceEmergencyTextBlockPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance*, GameCore::Definition::EmergencyText const*)@plt>
    0x22312d1: mov    rax,QWORD PTR [r15]
    0x22312d4: mov    rdi,r15
    0x22312d7: call   QWORD PTR [rax+0x38]
    0x22312da: add    rbx,0x8
    0x22312de: cmp    r12,rbx
    0x22312e1: jne    2231280
    0x22312e3: mov    rdi,r15
    0x22312e6: pop    rbx
    0x22312e7: pop    r12
    0x22312e9: pop    r13
    0x22312eb: pop    r14
    0x22312ed: pop    r15
    0x22312ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22312f4: pop    rbx
    0x22312f5: pop    r12
    0x22312f7: pop    r13
    0x22312f9: pop    r14
    0x22312fb: pop    r15
    0x22312fd: ret
    0x22312fe: jmp    2231302
    0x2231300: jmp    2231302
    0x2231302: mov    rbx,rax
    0x2231305: mov    rdi,r15
    0x2231308: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223130d: mov    rdi,rbx
    0x2231310: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2231220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAllianceGoalTextBlockPropertyBuilder>
// XP2 pending 0x2231320
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAllianceGoalTextBlockPropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> & referencedDefinitions) {
    /* XP2 assembly
    0x2231320: push   r15
    0x2231322: push   r14
    0x2231324: push   r13
    0x2231326: push   r12
    0x2231328: push   rbx
    0x2231329: mov    r14,rdx
    0x223132c: mov    r12,rsi
    0x223132f: mov    rbx,rdi
    0x2231332: mov    rax,QWORD PTR [rbx]
    0x2231335: mov    r15,QWORD PTR [rax+0x18]
    0x2231339: call   1ed4950 <GameCore::Definition::EmergencyAllianceGoalTextBlockPropertyBuilder::GetPropertySql()@plt>
    0x223133e: mov    edx,0xffffffff
    0x2231343: mov    rdi,rbx
    0x2231346: mov    rsi,rax
    0x2231349: call   r15
    0x223134c: mov    r15,rax
    0x223134f: test   r15,r15
    0x2231352: je     22313f4
    0x2231358: mov    rdi,r12
    0x223135b: call   1f56a80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::begin()@plt>
    0x2231360: mov    rbx,rax
    0x2231363: mov    rdi,r12
    0x2231366: call   1f3bc40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::end()@plt>
    0x223136b: mov    r12,rax
    0x223136e: cmp    rbx,r12
    0x2231371: je     22313e3
    0x2231373: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2231380: mov    rax,QWORD PTR [r15]
    0x2231383: mov    r13,QWORD PTR [rax+0x68]
    0x2231387: mov    rdi,QWORD PTR [rbx]
    0x223138a: call   1f1bff0 <GameCore::Definition::EmergencyAlliance::GetDatabaseRowId() const@plt>
    0x223138f: mov    esi,0x1
    0x2231394: mov    rdi,r15
    0x2231397: mov    edx,eax
    0x2231399: call   r13
    0x223139c: mov    rax,QWORD PTR [r15]
    0x223139f: mov    rdi,r15
    0x22313a2: call   QWORD PTR [rax+0x20]
    0x22313a5: test   al,al
    0x22313a7: je     22313d1
    0x22313a9: mov    rax,QWORD PTR [r15]
    0x22313ac: xor    esi,esi
    0x22313ae: mov    rdi,r15
    0x22313b1: call   QWORD PTR [rax+0xf8]
    0x22313b7: mov    rdi,r14
    0x22313ba: mov    esi,eax
    0x22313bc: call   1f9ef40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::AtRow(int) const@plt>
    0x22313c1: test   rax,rax
    0x22313c4: je     22313d1
    0x22313c6: mov    rdi,QWORD PTR [rbx]
    0x22313c9: mov    rsi,rax
    0x22313cc: call   1e59df0 <GameCore::Definition::EmergencyAllianceGoalTextBlockPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance*, GameCore::Definition::EmergencyGoalText const*)@plt>
    0x22313d1: mov    rax,QWORD PTR [r15]
    0x22313d4: mov    rdi,r15
    0x22313d7: call   QWORD PTR [rax+0x38]
    0x22313da: add    rbx,0x8
    0x22313de: cmp    r12,rbx
    0x22313e1: jne    2231380
    0x22313e3: mov    rdi,r15
    0x22313e6: pop    rbx
    0x22313e7: pop    r12
    0x22313e9: pop    r13
    0x22313eb: pop    r14
    0x22313ed: pop    r15
    0x22313ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22313f4: pop    rbx
    0x22313f5: pop    r12
    0x22313f7: pop    r13
    0x22313f9: pop    r14
    0x22313fb: pop    r15
    0x22313fd: ret
    0x22313fe: jmp    2231402
    0x2231400: jmp    2231402
    0x2231402: mov    rbx,rax
    0x2231405: mov    rdi,r15
    0x2231408: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223140d: mov    rdi,rbx
    0x2231410: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2231320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2EmergencyReferencePropertyBuilder>
// XP2 pending 0x2231750
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2EmergencyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & referencedDefinitions) {
    /* XP2 assembly
    0x2231750: push   r15
    0x2231752: push   r14
    0x2231754: push   r13
    0x2231756: push   r12
    0x2231758: push   rbx
    0x2231759: mov    r14,rdx
    0x223175c: mov    r12,rsi
    0x223175f: mov    rbx,rdi
    0x2231762: mov    rax,QWORD PTR [rbx]
    0x2231765: mov    r15,QWORD PTR [rax+0x18]
    0x2231769: call   1f14fe0 <GameCore::Definition::EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::GetPropertySql()@plt>
    0x223176e: mov    edx,0xffffffff
    0x2231773: mov    rdi,rbx
    0x2231776: mov    rsi,rax
    0x2231779: call   r15
    0x223177c: mov    r15,rax
    0x223177f: test   r15,r15
    0x2231782: je     2231824
    0x2231788: mov    rdi,r12
    0x223178b: call   1e39460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::begin()@plt>
    0x2231790: mov    rbx,rax
    0x2231793: mov    rdi,r12
    0x2231796: call   1f06080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::end()@plt>
    0x223179b: mov    r12,rax
    0x223179e: cmp    rbx,r12
    0x22317a1: je     2231813
    0x22317a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22317b0: mov    rax,QWORD PTR [r15]
    0x22317b3: mov    r13,QWORD PTR [rax+0x68]
    0x22317b7: mov    rdi,QWORD PTR [rbx]
    0x22317ba: call   1ed38b0 <GameCore::Definition::EmergencyAlliance_XP2::GetDatabaseRowId() const@plt>
    0x22317bf: mov    esi,0x1
    0x22317c4: mov    rdi,r15
    0x22317c7: mov    edx,eax
    0x22317c9: call   r13
    0x22317cc: mov    rax,QWORD PTR [r15]
    0x22317cf: mov    rdi,r15
    0x22317d2: call   QWORD PTR [rax+0x20]
    0x22317d5: test   al,al
    0x22317d7: je     2231801
    0x22317d9: mov    rax,QWORD PTR [r15]
    0x22317dc: xor    esi,esi
    0x22317de: mov    rdi,r15
    0x22317e1: call   QWORD PTR [rax+0xf8]
    0x22317e7: mov    rdi,r14
    0x22317ea: mov    esi,eax
    0x22317ec: call   1f5e410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::AtRow(int) const@plt>
    0x22317f1: test   rax,rax
    0x22317f4: je     2231801
    0x22317f6: mov    rdi,QWORD PTR [rbx]
    0x22317f9: mov    rsi,rax
    0x22317fc: call   1e3cb20 <GameCore::Definition::EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance_XP2*, GameCore::Definition::EmergencyAlliance const*)@plt>
    0x2231801: mov    rax,QWORD PTR [r15]
    0x2231804: mov    rdi,r15
    0x2231807: call   QWORD PTR [rax+0x38]
    0x223180a: add    rbx,0x8
    0x223180e: cmp    r12,rbx
    0x2231811: jne    22317b0
    0x2231813: mov    rdi,r15
    0x2231816: pop    rbx
    0x2231817: pop    r12
    0x2231819: pop    r13
    0x223181b: pop    r14
    0x223181d: pop    r15
    0x223181f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2231824: pop    rbx
    0x2231825: pop    r12
    0x2231827: pop    r13
    0x2231829: pop    r14
    0x223182b: pop    r15
    0x223182d: ret
    0x223182e: jmp    2231832
    0x2231830: jmp    2231832
    0x2231832: mov    rbx,rax
    0x2231835: mov    rdi,r15
    0x2231838: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223183d: mov    rdi,rbx
    0x2231840: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2231750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyBuffEmergencyRefPropertyBuilder>
// XP2 pending 0x2231a10
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyBuffEmergencyRefPropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & referencedDefinitions) {
    /* XP2 assembly
    0x2231a10: push   r15
    0x2231a12: push   r14
    0x2231a14: push   r13
    0x2231a16: push   r12
    0x2231a18: push   rbx
    0x2231a19: mov    r14,rdx
    0x2231a1c: mov    r12,rsi
    0x2231a1f: mov    rbx,rdi
    0x2231a22: mov    rax,QWORD PTR [rbx]
    0x2231a25: mov    r15,QWORD PTR [rax+0x18]
    0x2231a29: call   1f4f6b0 <GameCore::Definition::EmergencyBuffEmergencyRefPropertyBuilder::GetPropertySql()@plt>
    0x2231a2e: mov    edx,0xffffffff
    0x2231a33: mov    rdi,rbx
    0x2231a36: mov    rsi,rax
    0x2231a39: call   r15
    0x2231a3c: mov    r15,rax
    0x2231a3f: test   r15,r15
    0x2231a42: je     2231ae4
    0x2231a48: mov    rdi,r12
    0x2231a4b: call   1f8c420 <GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>::begin()@plt>
    0x2231a50: mov    rbx,rax
    0x2231a53: mov    rdi,r12
    0x2231a56: call   1e8e4d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>::end()@plt>
    0x2231a5b: mov    r12,rax
    0x2231a5e: cmp    rbx,r12
    0x2231a61: je     2231ad3
    0x2231a63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2231a70: mov    rax,QWORD PTR [r15]
    0x2231a73: mov    r13,QWORD PTR [rax+0x68]
    0x2231a77: mov    rdi,QWORD PTR [rbx]
    0x2231a7a: call   1f723e0 <GameCore::Definition::EmergencyBuff::GetDatabaseRowId() const@plt>
    0x2231a7f: mov    esi,0x1
    0x2231a84: mov    rdi,r15
    0x2231a87: mov    edx,eax
    0x2231a89: call   r13
    0x2231a8c: mov    rax,QWORD PTR [r15]
    0x2231a8f: mov    rdi,r15
    0x2231a92: call   QWORD PTR [rax+0x20]
    0x2231a95: test   al,al
    0x2231a97: je     2231ac1
    0x2231a99: mov    rax,QWORD PTR [r15]
    0x2231a9c: xor    esi,esi
    0x2231a9e: mov    rdi,r15
    0x2231aa1: call   QWORD PTR [rax+0xf8]
    0x2231aa7: mov    rdi,r14
    0x2231aaa: mov    esi,eax
    0x2231aac: call   1f5e410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::AtRow(int) const@plt>
    0x2231ab1: test   rax,rax
    0x2231ab4: je     2231ac1
    0x2231ab6: mov    rdi,QWORD PTR [rbx]
    0x2231ab9: mov    rsi,rax
    0x2231abc: call   1ebec60 <GameCore::Definition::EmergencyBuffEmergencyRefPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyBuff*, GameCore::Definition::EmergencyAlliance const*)@plt>
    0x2231ac1: mov    rax,QWORD PTR [r15]
    0x2231ac4: mov    rdi,r15
    0x2231ac7: call   QWORD PTR [rax+0x38]
    0x2231aca: add    rbx,0x8
    0x2231ace: cmp    r12,rbx
    0x2231ad1: jne    2231a70
    0x2231ad3: mov    rdi,r15
    0x2231ad6: pop    rbx
    0x2231ad7: pop    r12
    0x2231ad9: pop    r13
    0x2231adb: pop    r14
    0x2231add: pop    r15
    0x2231adf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2231ae4: pop    rbx
    0x2231ae5: pop    r12
    0x2231ae7: pop    r13
    0x2231ae9: pop    r14
    0x2231aeb: pop    r15
    0x2231aed: ret
    0x2231aee: jmp    2231af2
    0x2231af0: jmp    2231af2
    0x2231af2: mov    rbx,rax
    0x2231af5: mov    rdi,r15
    0x2231af8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2231afd: mov    rdi,rbx
    0x2231b00: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2231a10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedAdjacencyTraitReferencePropertyBuilder>
// XP2 pending 0x2233020
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedAdjacencyTraitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions) {
    /* XP2 assembly
    0x2233020: push   r15
    0x2233022: push   r14
    0x2233024: push   r13
    0x2233026: push   r12
    0x2233028: push   rbx
    0x2233029: mov    r14,rdx
    0x223302c: mov    r12,rsi
    0x223302f: mov    rbx,rdi
    0x2233032: mov    rax,QWORD PTR [rbx]
    0x2233035: mov    r15,QWORD PTR [rax+0x18]
    0x2233039: call   1e535f0 <GameCore::Definition::ExcludedAdjacencyTraitReferencePropertyBuilder::GetPropertySql()@plt>
    0x223303e: mov    edx,0xffffffff
    0x2233043: mov    rdi,rbx
    0x2233046: mov    rsi,rax
    0x2233049: call   r15
    0x223304c: mov    r15,rax
    0x223304f: test   r15,r15
    0x2233052: je     22330f4
    0x2233058: mov    rdi,r12
    0x223305b: call   1ecc400 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::begin()@plt>
    0x2233060: mov    rbx,rax
    0x2233063: mov    rdi,r12
    0x2233066: call   1f0ada0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::end()@plt>
    0x223306b: mov    r12,rax
    0x223306e: cmp    rbx,r12
    0x2233071: je     22330e3
    0x2233073: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2233080: mov    rax,QWORD PTR [r15]
    0x2233083: mov    r13,QWORD PTR [rax+0x68]
    0x2233087: mov    rdi,QWORD PTR [rbx]
    0x223308a: call   1eb8890 <GameCore::Definition::ExcludedAdjacency::GetDatabaseRowId() const@plt>
    0x223308f: mov    esi,0x1
    0x2233094: mov    rdi,r15
    0x2233097: mov    edx,eax
    0x2233099: call   r13
    0x223309c: mov    rax,QWORD PTR [r15]
    0x223309f: mov    rdi,r15
    0x22330a2: call   QWORD PTR [rax+0x20]
    0x22330a5: test   al,al
    0x22330a7: je     22330d1
    0x22330a9: mov    rax,QWORD PTR [r15]
    0x22330ac: xor    esi,esi
    0x22330ae: mov    rdi,r15
    0x22330b1: call   QWORD PTR [rax+0xf8]
    0x22330b7: mov    rdi,r14
    0x22330ba: mov    esi,eax
    0x22330bc: call   1f5d680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int) const@plt>
    0x22330c1: test   rax,rax
    0x22330c4: je     22330d1
    0x22330c6: mov    rdi,QWORD PTR [rbx]
    0x22330c9: mov    rsi,rax
    0x22330cc: call   1f8e440 <GameCore::Definition::ExcludedAdjacencyTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedAdjacency*, GameCore::Definition::Trait const*)@plt>
    0x22330d1: mov    rax,QWORD PTR [r15]
    0x22330d4: mov    rdi,r15
    0x22330d7: call   QWORD PTR [rax+0x38]
    0x22330da: add    rbx,0x8
    0x22330de: cmp    r12,rbx
    0x22330e1: jne    2233080
    0x22330e3: mov    rdi,r15
    0x22330e6: pop    rbx
    0x22330e7: pop    r12
    0x22330e9: pop    r13
    0x22330eb: pop    r14
    0x22330ed: pop    r15
    0x22330ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22330f4: pop    rbx
    0x22330f5: pop    r12
    0x22330f7: pop    r13
    0x22330f9: pop    r14
    0x22330fb: pop    r15
    0x22330fd: ret
    0x22330fe: jmp    2233102
    0x2233100: jmp    2233102
    0x2233102: mov    rbx,rax
    0x2233105: mov    rdi,r15
    0x2233108: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223310d: mov    rdi,rbx
    0x2233110: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedDistrictTraitReferencePropertyBuilder>
// XP2 pending 0x2233190
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedDistrictTraitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions) {
    /* XP2 assembly
    0x2233190: push   r15
    0x2233192: push   r14
    0x2233194: push   r13
    0x2233196: push   r12
    0x2233198: push   rbx
    0x2233199: mov    r14,rdx
    0x223319c: mov    r12,rsi
    0x223319f: mov    rbx,rdi
    0x22331a2: mov    rax,QWORD PTR [rbx]
    0x22331a5: mov    r15,QWORD PTR [rax+0x18]
    0x22331a9: call   1f120f0 <GameCore::Definition::ExcludedDistrictTraitReferencePropertyBuilder::GetPropertySql()@plt>
    0x22331ae: mov    edx,0xffffffff
    0x22331b3: mov    rdi,rbx
    0x22331b6: mov    rsi,rax
    0x22331b9: call   r15
    0x22331bc: mov    r15,rax
    0x22331bf: test   r15,r15
    0x22331c2: je     2233264
    0x22331c8: mov    rdi,r12
    0x22331cb: call   1e7ccb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>::begin()@plt>
    0x22331d0: mov    rbx,rax
    0x22331d3: mov    rdi,r12
    0x22331d6: call   1f46690 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>::end()@plt>
    0x22331db: mov    r12,rax
    0x22331de: cmp    rbx,r12
    0x22331e1: je     2233253
    0x22331e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22331f0: mov    rax,QWORD PTR [r15]
    0x22331f3: mov    r13,QWORD PTR [rax+0x68]
    0x22331f7: mov    rdi,QWORD PTR [rbx]
    0x22331fa: call   1f3a540 <GameCore::Definition::ExcludedDistrict::GetDatabaseRowId() const@plt>
    0x22331ff: mov    esi,0x1
    0x2233204: mov    rdi,r15
    0x2233207: mov    edx,eax
    0x2233209: call   r13
    0x223320c: mov    rax,QWORD PTR [r15]
    0x223320f: mov    rdi,r15
    0x2233212: call   QWORD PTR [rax+0x20]
    0x2233215: test   al,al
    0x2233217: je     2233241
    0x2233219: mov    rax,QWORD PTR [r15]
    0x223321c: xor    esi,esi
    0x223321e: mov    rdi,r15
    0x2233221: call   QWORD PTR [rax+0xf8]
    0x2233227: mov    rdi,r14
    0x223322a: mov    esi,eax
    0x223322c: call   1f5d680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int) const@plt>
    0x2233231: test   rax,rax
    0x2233234: je     2233241
    0x2233236: mov    rdi,QWORD PTR [rbx]
    0x2233239: mov    rsi,rax
    0x223323c: call   1faa8f0 <GameCore::Definition::ExcludedDistrictTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedDistrict*, GameCore::Definition::Trait const*)@plt>
    0x2233241: mov    rax,QWORD PTR [r15]
    0x2233244: mov    rdi,r15
    0x2233247: call   QWORD PTR [rax+0x38]
    0x223324a: add    rbx,0x8
    0x223324e: cmp    r12,rbx
    0x2233251: jne    22331f0
    0x2233253: mov    rdi,r15
    0x2233256: pop    rbx
    0x2233257: pop    r12
    0x2233259: pop    r13
    0x223325b: pop    r14
    0x223325d: pop    r15
    0x223325f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2233264: pop    rbx
    0x2233265: pop    r12
    0x2233267: pop    r13
    0x2233269: pop    r14
    0x223326b: pop    r15
    0x223326d: ret
    0x223326e: jmp    2233272
    0x2233270: jmp    2233272
    0x2233272: mov    rbx,rax
    0x2233275: mov    rdi,r15
    0x2233278: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223327d: mov    rdi,rbx
    0x2233280: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder>
// XP2 pending 0x2233300
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions) {
    /* XP2 assembly
    0x2233300: push   r15
    0x2233302: push   r14
    0x2233304: push   r13
    0x2233306: push   r12
    0x2233308: push   rbx
    0x2233309: mov    r14,rdx
    0x223330c: mov    r12,rsi
    0x223330f: mov    rbx,rdi
    0x2233312: mov    rax,QWORD PTR [rbx]
    0x2233315: mov    r15,QWORD PTR [rax+0x18]
    0x2233319: call   1e17aa0 <GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder::GetPropertySql()@plt>
    0x223331e: mov    edx,0xffffffff
    0x2233323: mov    rdi,rbx
    0x2233326: mov    rsi,rax
    0x2233329: call   r15
    0x223332c: mov    r15,rax
    0x223332f: test   r15,r15
    0x2233332: je     22333d4
    0x2233338: mov    rdi,r12
    0x223333b: call   1e6e8a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>::begin()@plt>
    0x2233340: mov    rbx,rax
    0x2233343: mov    rdi,r12
    0x2233346: call   1e37100 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>::end()@plt>
    0x223334b: mov    r12,rax
    0x223334e: cmp    rbx,r12
    0x2233351: je     22333c3
    0x2233353: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2233360: mov    rax,QWORD PTR [r15]
    0x2233363: mov    r13,QWORD PTR [rax+0x68]
    0x2233367: mov    rdi,QWORD PTR [rbx]
    0x223336a: call   1f91000 <GameCore::Definition::ExcludedGreatPersonClass::GetDatabaseRowId() const@plt>
    0x223336f: mov    esi,0x1
    0x2233374: mov    rdi,r15
    0x2233377: mov    edx,eax
    0x2233379: call   r13
    0x223337c: mov    rax,QWORD PTR [r15]
    0x223337f: mov    rdi,r15
    0x2233382: call   QWORD PTR [rax+0x20]
    0x2233385: test   al,al
    0x2233387: je     22333b1
    0x2233389: mov    rax,QWORD PTR [r15]
    0x223338c: xor    esi,esi
    0x223338e: mov    rdi,r15
    0x2233391: call   QWORD PTR [rax+0xf8]
    0x2233397: mov    rdi,r14
    0x223339a: mov    esi,eax
    0x223339c: call   1f5d680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int) const@plt>
    0x22333a1: test   rax,rax
    0x22333a4: je     22333b1
    0x22333a6: mov    rdi,QWORD PTR [rbx]
    0x22333a9: mov    rsi,rax
    0x22333ac: call   1f8ff70 <GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedGreatPersonClass*, GameCore::Definition::Trait const*)@plt>
    0x22333b1: mov    rax,QWORD PTR [r15]
    0x22333b4: mov    rdi,r15
    0x22333b7: call   QWORD PTR [rax+0x38]
    0x22333ba: add    rbx,0x8
    0x22333be: cmp    r12,rbx
    0x22333c1: jne    2233360
    0x22333c3: mov    rdi,r15
    0x22333c6: pop    rbx
    0x22333c7: pop    r12
    0x22333c9: pop    r13
    0x22333cb: pop    r14
    0x22333cd: pop    r15
    0x22333cf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22333d4: pop    rbx
    0x22333d5: pop    r12
    0x22333d7: pop    r13
    0x22333d9: pop    r14
    0x22333db: pop    r15
    0x22333dd: ret
    0x22333de: jmp    22333e2
    0x22333e0: jmp    22333e2
    0x22333e2: mov    rbx,rax
    0x22333e5: mov    rdi,r15
    0x22333e8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22333ed: mov    rdi,rbx
    0x22333f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExclusiveAgendaAgendaOneReferencePropertyBuilder>
// XP2 pending 0x2233470
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExclusiveAgendaAgendaOneReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & referencedDefinitions) {
    /* XP2 assembly
    0x2233470: push   r15
    0x2233472: push   r14
    0x2233474: push   r13
    0x2233476: push   r12
    0x2233478: push   rbx
    0x2233479: mov    r14,rdx
    0x223347c: mov    r12,rsi
    0x223347f: mov    rbx,rdi
    0x2233482: mov    rax,QWORD PTR [rbx]
    0x2233485: mov    r15,QWORD PTR [rax+0x18]
    0x2233489: call   1f72630 <GameCore::Definition::ExclusiveAgendaAgendaOneReferencePropertyBuilder::GetPropertySql()@plt>
    0x223348e: mov    edx,0xffffffff
    0x2233493: mov    rdi,rbx
    0x2233496: mov    rsi,rax
    0x2233499: call   r15
    0x223349c: mov    r15,rax
    0x223349f: test   r15,r15
    0x22334a2: je     2233544
    0x22334a8: mov    rdi,r12
    0x22334ab: call   1e14eb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::begin()@plt>
    0x22334b0: mov    rbx,rax
    0x22334b3: mov    rdi,r12
    0x22334b6: call   1f92460 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::end()@plt>
    0x22334bb: mov    r12,rax
    0x22334be: cmp    rbx,r12
    0x22334c1: je     2233533
    0x22334c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22334d0: mov    rax,QWORD PTR [r15]
    0x22334d3: mov    r13,QWORD PTR [rax+0x68]
    0x22334d7: mov    rdi,QWORD PTR [rbx]
    0x22334da: call   1f59720 <GameCore::Definition::ExclusiveAgenda::GetDatabaseRowId() const@plt>
    0x22334df: mov    esi,0x1
    0x22334e4: mov    rdi,r15
    0x22334e7: mov    edx,eax
    0x22334e9: call   r13
    0x22334ec: mov    rax,QWORD PTR [r15]
    0x22334ef: mov    rdi,r15
    0x22334f2: call   QWORD PTR [rax+0x20]
    0x22334f5: test   al,al
    0x22334f7: je     2233521
    0x22334f9: mov    rax,QWORD PTR [r15]
    0x22334fc: xor    esi,esi
    0x22334fe: mov    rdi,r15
    0x2233501: call   QWORD PTR [rax+0xf8]
    0x2233507: mov    rdi,r14
    0x223350a: mov    esi,eax
    0x223350c: call   1ecbf80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::AtRow(int) const@plt>
    0x2233511: test   rax,rax
    0x2233514: je     2233521
    0x2233516: mov    rdi,QWORD PTR [rbx]
    0x2233519: mov    rsi,rax
    0x223351c: call   1faaa00 <GameCore::Definition::ExclusiveAgendaAgendaOneReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExclusiveAgenda*, GameCore::Definition::Agenda const*)@plt>
    0x2233521: mov    rax,QWORD PTR [r15]
    0x2233524: mov    rdi,r15
    0x2233527: call   QWORD PTR [rax+0x38]
    0x223352a: add    rbx,0x8
    0x223352e: cmp    r12,rbx
    0x2233531: jne    22334d0
    0x2233533: mov    rdi,r15
    0x2233536: pop    rbx
    0x2233537: pop    r12
    0x2233539: pop    r13
    0x223353b: pop    r14
    0x223353d: pop    r15
    0x223353f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2233544: pop    rbx
    0x2233545: pop    r12
    0x2233547: pop    r13
    0x2233549: pop    r14
    0x223354b: pop    r15
    0x223354d: ret
    0x223354e: jmp    2233552
    0x2233550: jmp    2233552
    0x2233552: mov    rbx,rax
    0x2233555: mov    rdi,r15
    0x2233558: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223355d: mov    rdi,rbx
    0x2233560: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExclusiveAgendaAgendaTwoReferencePropertyBuilder>
// XP2 pending 0x2233570
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExclusiveAgendaAgendaTwoReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & referencedDefinitions) {
    /* XP2 assembly
    0x2233570: push   r15
    0x2233572: push   r14
    0x2233574: push   r13
    0x2233576: push   r12
    0x2233578: push   rbx
    0x2233579: mov    r14,rdx
    0x223357c: mov    r12,rsi
    0x223357f: mov    rbx,rdi
    0x2233582: mov    rax,QWORD PTR [rbx]
    0x2233585: mov    r15,QWORD PTR [rax+0x18]
    0x2233589: call   1ecf7a0 <GameCore::Definition::ExclusiveAgendaAgendaTwoReferencePropertyBuilder::GetPropertySql()@plt>
    0x223358e: mov    edx,0xffffffff
    0x2233593: mov    rdi,rbx
    0x2233596: mov    rsi,rax
    0x2233599: call   r15
    0x223359c: mov    r15,rax
    0x223359f: test   r15,r15
    0x22335a2: je     2233644
    0x22335a8: mov    rdi,r12
    0x22335ab: call   1e14eb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::begin()@plt>
    0x22335b0: mov    rbx,rax
    0x22335b3: mov    rdi,r12
    0x22335b6: call   1f92460 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::end()@plt>
    0x22335bb: mov    r12,rax
    0x22335be: cmp    rbx,r12
    0x22335c1: je     2233633
    0x22335c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22335d0: mov    rax,QWORD PTR [r15]
    0x22335d3: mov    r13,QWORD PTR [rax+0x68]
    0x22335d7: mov    rdi,QWORD PTR [rbx]
    0x22335da: call   1f59720 <GameCore::Definition::ExclusiveAgenda::GetDatabaseRowId() const@plt>
    0x22335df: mov    esi,0x1
    0x22335e4: mov    rdi,r15
    0x22335e7: mov    edx,eax
    0x22335e9: call   r13
    0x22335ec: mov    rax,QWORD PTR [r15]
    0x22335ef: mov    rdi,r15
    0x22335f2: call   QWORD PTR [rax+0x20]
    0x22335f5: test   al,al
    0x22335f7: je     2233621
    0x22335f9: mov    rax,QWORD PTR [r15]
    0x22335fc: xor    esi,esi
    0x22335fe: mov    rdi,r15
    0x2233601: call   QWORD PTR [rax+0xf8]
    0x2233607: mov    rdi,r14
    0x223360a: mov    esi,eax
    0x223360c: call   1ecbf80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::AtRow(int) const@plt>
    0x2233611: test   rax,rax
    0x2233614: je     2233621
    0x2233616: mov    rdi,QWORD PTR [rbx]
    0x2233619: mov    rsi,rax
    0x223361c: call   1ef1d40 <GameCore::Definition::ExclusiveAgendaAgendaTwoReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExclusiveAgenda*, GameCore::Definition::Agenda const*)@plt>
    0x2233621: mov    rax,QWORD PTR [r15]
    0x2233624: mov    rdi,r15
    0x2233627: call   QWORD PTR [rax+0x38]
    0x223362a: add    rbx,0x8
    0x223362e: cmp    r12,rbx
    0x2233631: jne    22335d0
    0x2233633: mov    rdi,r15
    0x2233636: pop    rbx
    0x2233637: pop    r12
    0x2233639: pop    r13
    0x223363b: pop    r14
    0x223363d: pop    r15
    0x223363f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2233644: pop    rbx
    0x2233645: pop    r12
    0x2233647: pop    r13
    0x2233649: pop    r14
    0x223364b: pop    r15
    0x223364d: ret
    0x223364e: jmp    2233652
    0x2233650: jmp    2233652
    0x2233652: mov    rbx,rax
    0x2233655: mov    rdi,r15
    0x2233658: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223365d: mov    rdi,rbx
    0x2233660: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::FeatureAddCivicReferencePropertyBuilder>
// XP2 pending 0x2233b90
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::FeatureAddCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x2233b90: push   r15
    0x2233b92: push   r14
    0x2233b94: push   r13
    0x2233b96: push   r12
    0x2233b98: push   rbx
    0x2233b99: mov    r14,rdx
    0x2233b9c: mov    r12,rsi
    0x2233b9f: mov    rbx,rdi
    0x2233ba2: mov    rax,QWORD PTR [rbx]
    0x2233ba5: mov    r15,QWORD PTR [rax+0x18]
    0x2233ba9: call   1f7daf0 <GameCore::Definition::FeatureAddCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x2233bae: mov    edx,0xffffffff
    0x2233bb3: mov    rdi,rbx
    0x2233bb6: mov    rsi,rax
    0x2233bb9: call   r15
    0x2233bbc: mov    r15,rax
    0x2233bbf: test   r15,r15
    0x2233bc2: je     2233c64
    0x2233bc8: mov    rdi,r12
    0x2233bcb: call   1e672a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin()@plt>
    0x2233bd0: mov    rbx,rax
    0x2233bd3: mov    rdi,r12
    0x2233bd6: call   1e4faa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end()@plt>
    0x2233bdb: mov    r12,rax
    0x2233bde: cmp    rbx,r12
    0x2233be1: je     2233c53
    0x2233be3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2233bf0: mov    rax,QWORD PTR [r15]
    0x2233bf3: mov    r13,QWORD PTR [rax+0x68]
    0x2233bf7: mov    rdi,QWORD PTR [rbx]
    0x2233bfa: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x2233bff: mov    esi,0x1
    0x2233c04: mov    rdi,r15
    0x2233c07: mov    edx,eax
    0x2233c09: call   r13
    0x2233c0c: mov    rax,QWORD PTR [r15]
    0x2233c0f: mov    rdi,r15
    0x2233c12: call   QWORD PTR [rax+0x20]
    0x2233c15: test   al,al
    0x2233c17: je     2233c41
    0x2233c19: mov    rax,QWORD PTR [r15]
    0x2233c1c: xor    esi,esi
    0x2233c1e: mov    rdi,r15
    0x2233c21: call   QWORD PTR [rax+0xf8]
    0x2233c27: mov    rdi,r14
    0x2233c2a: mov    esi,eax
    0x2233c2c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2233c31: test   rax,rax
    0x2233c34: je     2233c41
    0x2233c36: mov    rdi,QWORD PTR [rbx]
    0x2233c39: mov    rsi,rax
    0x2233c3c: call   1e56e80 <GameCore::Definition::FeatureAddCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature*, GameCore::Definition::Civic const*)@plt>
    0x2233c41: mov    rax,QWORD PTR [r15]
    0x2233c44: mov    rdi,r15
    0x2233c47: call   QWORD PTR [rax+0x38]
    0x2233c4a: add    rbx,0x8
    0x2233c4e: cmp    r12,rbx
    0x2233c51: jne    2233bf0
    0x2233c53: mov    rdi,r15
    0x2233c56: pop    rbx
    0x2233c57: pop    r12
    0x2233c59: pop    r13
    0x2233c5b: pop    r14
    0x2233c5d: pop    r15
    0x2233c5f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2233c64: pop    rbx
    0x2233c65: pop    r12
    0x2233c67: pop    r13
    0x2233c69: pop    r14
    0x2233c6b: pop    r15
    0x2233c6d: ret
    0x2233c6e: jmp    2233c72
    0x2233c70: jmp    2233c72
    0x2233c72: mov    rbx,rax
    0x2233c75: mov    rdi,r15
    0x2233c78: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2233c7d: mov    rdi,rbx
    0x2233c80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233b90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::FeatureRemoveTechReferencePropertyBuilder>
// XP2 pending 0x22343b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::FeatureRemoveTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x22343b0: push   r15
    0x22343b2: push   r14
    0x22343b4: push   r13
    0x22343b6: push   r12
    0x22343b8: push   rbx
    0x22343b9: mov    r14,rdx
    0x22343bc: mov    r12,rsi
    0x22343bf: mov    rbx,rdi
    0x22343c2: mov    rax,QWORD PTR [rbx]
    0x22343c5: mov    r15,QWORD PTR [rax+0x18]
    0x22343c9: call   1f06f70 <GameCore::Definition::FeatureRemoveTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x22343ce: mov    edx,0xffffffff
    0x22343d3: mov    rdi,rbx
    0x22343d6: mov    rsi,rax
    0x22343d9: call   r15
    0x22343dc: mov    r15,rax
    0x22343df: test   r15,r15
    0x22343e2: je     2234484
    0x22343e8: mov    rdi,r12
    0x22343eb: call   1e672a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin()@plt>
    0x22343f0: mov    rbx,rax
    0x22343f3: mov    rdi,r12
    0x22343f6: call   1e4faa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end()@plt>
    0x22343fb: mov    r12,rax
    0x22343fe: cmp    rbx,r12
    0x2234401: je     2234473
    0x2234403: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2234410: mov    rax,QWORD PTR [r15]
    0x2234413: mov    r13,QWORD PTR [rax+0x68]
    0x2234417: mov    rdi,QWORD PTR [rbx]
    0x223441a: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x223441f: mov    esi,0x1
    0x2234424: mov    rdi,r15
    0x2234427: mov    edx,eax
    0x2234429: call   r13
    0x223442c: mov    rax,QWORD PTR [r15]
    0x223442f: mov    rdi,r15
    0x2234432: call   QWORD PTR [rax+0x20]
    0x2234435: test   al,al
    0x2234437: je     2234461
    0x2234439: mov    rax,QWORD PTR [r15]
    0x223443c: xor    esi,esi
    0x223443e: mov    rdi,r15
    0x2234441: call   QWORD PTR [rax+0xf8]
    0x2234447: mov    rdi,r14
    0x223444a: mov    esi,eax
    0x223444c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2234451: test   rax,rax
    0x2234454: je     2234461
    0x2234456: mov    rdi,QWORD PTR [rbx]
    0x2234459: mov    rsi,rax
    0x223445c: call   1eb9a70 <GameCore::Definition::FeatureRemoveTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature*, GameCore::Definition::Technology const*)@plt>
    0x2234461: mov    rax,QWORD PTR [r15]
    0x2234464: mov    rdi,r15
    0x2234467: call   QWORD PTR [rax+0x38]
    0x223446a: add    rbx,0x8
    0x223446e: cmp    r12,rbx
    0x2234471: jne    2234410
    0x2234473: mov    rdi,r15
    0x2234476: pop    rbx
    0x2234477: pop    r12
    0x2234479: pop    r13
    0x223447b: pop    r14
    0x223447d: pop    r15
    0x223447f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234484: pop    rbx
    0x2234485: pop    r12
    0x2234487: pop    r13
    0x2234489: pop    r14
    0x223448b: pop    r15
    0x223448d: ret
    0x223448e: jmp    2234492
    0x2234490: jmp    2234492
    0x2234492: mov    rbx,rax
    0x2234495: mov    rdi,r15
    0x2234498: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223449d: mov    rdi,rbx
    0x22344a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22343b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_AdjacentYieldYieldReferencePropertyBuilder>
// XP2 pending 0x22349f0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_AdjacentYieldYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x22349f0: push   r15
    0x22349f2: push   r14
    0x22349f4: push   r13
    0x22349f6: push   r12
    0x22349f8: push   rbx
    0x22349f9: mov    r14,rdx
    0x22349fc: mov    r12,rsi
    0x22349ff: mov    rbx,rdi
    0x2234a02: mov    rax,QWORD PTR [rbx]
    0x2234a05: mov    r15,QWORD PTR [rax+0x18]
    0x2234a09: call   1f67bc0 <GameCore::Definition::Feature_AdjacentYieldYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x2234a0e: mov    edx,0xffffffff
    0x2234a13: mov    rdi,rbx
    0x2234a16: mov    rsi,rax
    0x2234a19: call   r15
    0x2234a1c: mov    r15,rax
    0x2234a1f: test   r15,r15
    0x2234a22: je     2234ac4
    0x2234a28: mov    rdi,r12
    0x2234a2b: call   1f46f50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>::begin()@plt>
    0x2234a30: mov    rbx,rax
    0x2234a33: mov    rdi,r12
    0x2234a36: call   1f340d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>::end()@plt>
    0x2234a3b: mov    r12,rax
    0x2234a3e: cmp    rbx,r12
    0x2234a41: je     2234ab3
    0x2234a43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2234a50: mov    rax,QWORD PTR [r15]
    0x2234a53: mov    r13,QWORD PTR [rax+0x68]
    0x2234a57: mov    rdi,QWORD PTR [rbx]
    0x2234a5a: call   1f4dbc0 <GameCore::Definition::Feature_AdjacentYield::GetDatabaseRowId() const@plt>
    0x2234a5f: mov    esi,0x1
    0x2234a64: mov    rdi,r15
    0x2234a67: mov    edx,eax
    0x2234a69: call   r13
    0x2234a6c: mov    rax,QWORD PTR [r15]
    0x2234a6f: mov    rdi,r15
    0x2234a72: call   QWORD PTR [rax+0x20]
    0x2234a75: test   al,al
    0x2234a77: je     2234aa1
    0x2234a79: mov    rax,QWORD PTR [r15]
    0x2234a7c: xor    esi,esi
    0x2234a7e: mov    rdi,r15
    0x2234a81: call   QWORD PTR [rax+0xf8]
    0x2234a87: mov    rdi,r14
    0x2234a8a: mov    esi,eax
    0x2234a8c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2234a91: test   rax,rax
    0x2234a94: je     2234aa1
    0x2234a96: mov    rdi,QWORD PTR [rbx]
    0x2234a99: mov    rsi,rax
    0x2234a9c: call   1f443b0 <GameCore::Definition::Feature_AdjacentYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_AdjacentYield*, GameCore::Definition::Yield const*)@plt>
    0x2234aa1: mov    rax,QWORD PTR [r15]
    0x2234aa4: mov    rdi,r15
    0x2234aa7: call   QWORD PTR [rax+0x38]
    0x2234aaa: add    rbx,0x8
    0x2234aae: cmp    r12,rbx
    0x2234ab1: jne    2234a50
    0x2234ab3: mov    rdi,r15
    0x2234ab6: pop    rbx
    0x2234ab7: pop    r12
    0x2234ab9: pop    r13
    0x2234abb: pop    r14
    0x2234abd: pop    r15
    0x2234abf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234ac4: pop    rbx
    0x2234ac5: pop    r12
    0x2234ac7: pop    r13
    0x2234ac9: pop    r14
    0x2234acb: pop    r15
    0x2234acd: ret
    0x2234ace: jmp    2234ad2
    0x2234ad0: jmp    2234ad2
    0x2234ad2: mov    rbx,rax
    0x2234ad5: mov    rdi,r15
    0x2234ad8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234add: mov    rdi,rbx
    0x2234ae0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22349f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_RemoveFeatureReferencePropertyBuilder>
// XP2 pending 0x2234bc0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_RemoveFeatureReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x2234bc0: push   r15
    0x2234bc2: push   r14
    0x2234bc4: push   r13
    0x2234bc6: push   r12
    0x2234bc8: push   rbx
    0x2234bc9: mov    r14,rdx
    0x2234bcc: mov    r12,rsi
    0x2234bcf: mov    rbx,rdi
    0x2234bd2: mov    rax,QWORD PTR [rbx]
    0x2234bd5: mov    r15,QWORD PTR [rax+0x18]
    0x2234bd9: call   1ed8fb0 <GameCore::Definition::Feature_RemoveFeatureReferencePropertyBuilder::GetPropertySql()@plt>
    0x2234bde: mov    edx,0xffffffff
    0x2234be3: mov    rdi,rbx
    0x2234be6: mov    rsi,rax
    0x2234be9: call   r15
    0x2234bec: mov    r15,rax
    0x2234bef: test   r15,r15
    0x2234bf2: je     2234c94
    0x2234bf8: mov    rdi,r12
    0x2234bfb: call   1e01ea0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::begin()@plt>
    0x2234c00: mov    rbx,rax
    0x2234c03: mov    rdi,r12
    0x2234c06: call   1f40150 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::end()@plt>
    0x2234c0b: mov    r12,rax
    0x2234c0e: cmp    rbx,r12
    0x2234c11: je     2234c83
    0x2234c13: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2234c20: mov    rax,QWORD PTR [r15]
    0x2234c23: mov    r13,QWORD PTR [rax+0x68]
    0x2234c27: mov    rdi,QWORD PTR [rbx]
    0x2234c2a: call   1eddf40 <GameCore::Definition::Feature_Remove::GetDatabaseRowId() const@plt>
    0x2234c2f: mov    esi,0x1
    0x2234c34: mov    rdi,r15
    0x2234c37: mov    edx,eax
    0x2234c39: call   r13
    0x2234c3c: mov    rax,QWORD PTR [r15]
    0x2234c3f: mov    rdi,r15
    0x2234c42: call   QWORD PTR [rax+0x20]
    0x2234c45: test   al,al
    0x2234c47: je     2234c71
    0x2234c49: mov    rax,QWORD PTR [r15]
    0x2234c4c: xor    esi,esi
    0x2234c4e: mov    rdi,r15
    0x2234c51: call   QWORD PTR [rax+0xf8]
    0x2234c57: mov    rdi,r14
    0x2234c5a: mov    esi,eax
    0x2234c5c: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x2234c61: test   rax,rax
    0x2234c64: je     2234c71
    0x2234c66: mov    rdi,QWORD PTR [rbx]
    0x2234c69: mov    rsi,rax
    0x2234c6c: call   1ea2bb0 <GameCore::Definition::Feature_RemoveFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_Remove*, GameCore::Definition::Feature const*)@plt>
    0x2234c71: mov    rax,QWORD PTR [r15]
    0x2234c74: mov    rdi,r15
    0x2234c77: call   QWORD PTR [rax+0x38]
    0x2234c7a: add    rbx,0x8
    0x2234c7e: cmp    r12,rbx
    0x2234c81: jne    2234c20
    0x2234c83: mov    rdi,r15
    0x2234c86: pop    rbx
    0x2234c87: pop    r12
    0x2234c89: pop    r13
    0x2234c8b: pop    r14
    0x2234c8d: pop    r15
    0x2234c8f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234c94: pop    rbx
    0x2234c95: pop    r12
    0x2234c97: pop    r13
    0x2234c99: pop    r14
    0x2234c9b: pop    r15
    0x2234c9d: ret
    0x2234c9e: jmp    2234ca2
    0x2234ca0: jmp    2234ca2
    0x2234ca2: mov    rbx,rax
    0x2234ca5: mov    rdi,r15
    0x2234ca8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234cad: mov    rdi,rbx
    0x2234cb0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_RemoveYieldReferencePropertyBuilder>
// XP2 pending 0x2234cc0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_RemoveYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2234cc0: push   r15
    0x2234cc2: push   r14
    0x2234cc4: push   r13
    0x2234cc6: push   r12
    0x2234cc8: push   rbx
    0x2234cc9: mov    r14,rdx
    0x2234ccc: mov    r12,rsi
    0x2234ccf: mov    rbx,rdi
    0x2234cd2: mov    rax,QWORD PTR [rbx]
    0x2234cd5: mov    r15,QWORD PTR [rax+0x18]
    0x2234cd9: call   1f32290 <GameCore::Definition::Feature_RemoveYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x2234cde: mov    edx,0xffffffff
    0x2234ce3: mov    rdi,rbx
    0x2234ce6: mov    rsi,rax
    0x2234ce9: call   r15
    0x2234cec: mov    r15,rax
    0x2234cef: test   r15,r15
    0x2234cf2: je     2234d94
    0x2234cf8: mov    rdi,r12
    0x2234cfb: call   1e01ea0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::begin()@plt>
    0x2234d00: mov    rbx,rax
    0x2234d03: mov    rdi,r12
    0x2234d06: call   1f40150 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::end()@plt>
    0x2234d0b: mov    r12,rax
    0x2234d0e: cmp    rbx,r12
    0x2234d11: je     2234d83
    0x2234d13: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2234d20: mov    rax,QWORD PTR [r15]
    0x2234d23: mov    r13,QWORD PTR [rax+0x68]
    0x2234d27: mov    rdi,QWORD PTR [rbx]
    0x2234d2a: call   1eddf40 <GameCore::Definition::Feature_Remove::GetDatabaseRowId() const@plt>
    0x2234d2f: mov    esi,0x1
    0x2234d34: mov    rdi,r15
    0x2234d37: mov    edx,eax
    0x2234d39: call   r13
    0x2234d3c: mov    rax,QWORD PTR [r15]
    0x2234d3f: mov    rdi,r15
    0x2234d42: call   QWORD PTR [rax+0x20]
    0x2234d45: test   al,al
    0x2234d47: je     2234d71
    0x2234d49: mov    rax,QWORD PTR [r15]
    0x2234d4c: xor    esi,esi
    0x2234d4e: mov    rdi,r15
    0x2234d51: call   QWORD PTR [rax+0xf8]
    0x2234d57: mov    rdi,r14
    0x2234d5a: mov    esi,eax
    0x2234d5c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2234d61: test   rax,rax
    0x2234d64: je     2234d71
    0x2234d66: mov    rdi,QWORD PTR [rbx]
    0x2234d69: mov    rsi,rax
    0x2234d6c: call   1f60550 <GameCore::Definition::Feature_RemoveYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_Remove*, GameCore::Definition::Yield const*)@plt>
    0x2234d71: mov    rax,QWORD PTR [r15]
    0x2234d74: mov    rdi,r15
    0x2234d77: call   QWORD PTR [rax+0x38]
    0x2234d7a: add    rbx,0x8
    0x2234d7e: cmp    r12,rbx
    0x2234d81: jne    2234d20
    0x2234d83: mov    rdi,r15
    0x2234d86: pop    rbx
    0x2234d87: pop    r12
    0x2234d89: pop    r13
    0x2234d8b: pop    r14
    0x2234d8d: pop    r15
    0x2234d8f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234d94: pop    rbx
    0x2234d95: pop    r12
    0x2234d97: pop    r13
    0x2234d99: pop    r14
    0x2234d9b: pop    r15
    0x2234d9d: ret
    0x2234d9e: jmp    2234da2
    0x2234da0: jmp    2234da2
    0x2234da2: mov    rbx,rax
    0x2234da5: mov    rdi,r15
    0x2234da8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234dad: mov    rdi,rbx
    0x2234db0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_YieldChangeYieldReferencePropertyBuilder>
// XP2 pending 0x2234f50
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_YieldChangeYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2234f50: push   r15
    0x2234f52: push   r14
    0x2234f54: push   r13
    0x2234f56: push   r12
    0x2234f58: push   rbx
    0x2234f59: mov    r14,rdx
    0x2234f5c: mov    r12,rsi
    0x2234f5f: mov    rbx,rdi
    0x2234f62: mov    rax,QWORD PTR [rbx]
    0x2234f65: mov    r15,QWORD PTR [rax+0x18]
    0x2234f69: call   1ef8070 <GameCore::Definition::Feature_YieldChangeYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x2234f6e: mov    edx,0xffffffff
    0x2234f73: mov    rdi,rbx
    0x2234f76: mov    rsi,rax
    0x2234f79: call   r15
    0x2234f7c: mov    r15,rax
    0x2234f7f: test   r15,r15
    0x2234f82: je     2235024
    0x2234f88: mov    rdi,r12
    0x2234f8b: call   1f5fd20 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::begin()@plt>
    0x2234f90: mov    rbx,rax
    0x2234f93: mov    rdi,r12
    0x2234f96: call   1e8c310 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::end()@plt>
    0x2234f9b: mov    r12,rax
    0x2234f9e: cmp    rbx,r12
    0x2234fa1: je     2235013
    0x2234fa3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2234fb0: mov    rax,QWORD PTR [r15]
    0x2234fb3: mov    r13,QWORD PTR [rax+0x68]
    0x2234fb7: mov    rdi,QWORD PTR [rbx]
    0x2234fba: call   1ee7050 <GameCore::Definition::Feature_YieldChange::GetDatabaseRowId() const@plt>
    0x2234fbf: mov    esi,0x1
    0x2234fc4: mov    rdi,r15
    0x2234fc7: mov    edx,eax
    0x2234fc9: call   r13
    0x2234fcc: mov    rax,QWORD PTR [r15]
    0x2234fcf: mov    rdi,r15
    0x2234fd2: call   QWORD PTR [rax+0x20]
    0x2234fd5: test   al,al
    0x2234fd7: je     2235001
    0x2234fd9: mov    rax,QWORD PTR [r15]
    0x2234fdc: xor    esi,esi
    0x2234fde: mov    rdi,r15
    0x2234fe1: call   QWORD PTR [rax+0xf8]
    0x2234fe7: mov    rdi,r14
    0x2234fea: mov    esi,eax
    0x2234fec: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2234ff1: test   rax,rax
    0x2234ff4: je     2235001
    0x2234ff6: mov    rdi,QWORD PTR [rbx]
    0x2234ff9: mov    rsi,rax
    0x2234ffc: call   1e004c0 <GameCore::Definition::Feature_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_YieldChange*, GameCore::Definition::Yield const*)@plt>
    0x2235001: mov    rax,QWORD PTR [r15]
    0x2235004: mov    rdi,r15
    0x2235007: call   QWORD PTR [rax+0x38]
    0x223500a: add    rbx,0x8
    0x223500e: cmp    r12,rbx
    0x2235011: jne    2234fb0
    0x2235013: mov    rdi,r15
    0x2235016: pop    rbx
    0x2235017: pop    r12
    0x2235019: pop    r13
    0x223501b: pop    r14
    0x223501d: pop    r15
    0x223501f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2235024: pop    rbx
    0x2235025: pop    r12
    0x2235027: pop    r13
    0x2235029: pop    r14
    0x223502b: pop    r15
    0x223502d: ret
    0x223502e: jmp    2235032
    0x2235030: jmp    2235032
    0x2235032: mov    rbx,rax
    0x2235035: mov    rdi,r15
    0x2235038: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223503d: mov    rdi,rbx
    0x2235040: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GameSpeed_TurnGameSpeedReferencePropertyBuilder>
// XP2 pending 0x22356a0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GameSpeed_TurnGameSpeedReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> & referencedDefinitions) {
    /* XP2 assembly
    0x22356a0: push   r15
    0x22356a2: push   r14
    0x22356a4: push   r13
    0x22356a6: push   r12
    0x22356a8: push   rbx
    0x22356a9: mov    r14,rdx
    0x22356ac: mov    r12,rsi
    0x22356af: mov    rbx,rdi
    0x22356b2: mov    rax,QWORD PTR [rbx]
    0x22356b5: mov    r15,QWORD PTR [rax+0x18]
    0x22356b9: call   1f7c880 <GameCore::Definition::GameSpeed_TurnGameSpeedReferencePropertyBuilder::GetPropertySql()@plt>
    0x22356be: mov    edx,0xffffffff
    0x22356c3: mov    rdi,rbx
    0x22356c6: mov    rsi,rax
    0x22356c9: call   r15
    0x22356cc: mov    r15,rax
    0x22356cf: test   r15,r15
    0x22356d2: je     2235774
    0x22356d8: mov    rdi,r12
    0x22356db: call   1f394c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>::begin()@plt>
    0x22356e0: mov    rbx,rax
    0x22356e3: mov    rdi,r12
    0x22356e6: call   1e76f00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>::end()@plt>
    0x22356eb: mov    r12,rax
    0x22356ee: cmp    rbx,r12
    0x22356f1: je     2235763
    0x22356f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2235700: mov    rax,QWORD PTR [r15]
    0x2235703: mov    r13,QWORD PTR [rax+0x68]
    0x2235707: mov    rdi,QWORD PTR [rbx]
    0x223570a: call   1e1f890 <GameCore::Definition::GameSpeed_Turn::GetDatabaseRowId() const@plt>
    0x223570f: mov    esi,0x1
    0x2235714: mov    rdi,r15
    0x2235717: mov    edx,eax
    0x2235719: call   r13
    0x223571c: mov    rax,QWORD PTR [r15]
    0x223571f: mov    rdi,r15
    0x2235722: call   QWORD PTR [rax+0x20]
    0x2235725: test   al,al
    0x2235727: je     2235751
    0x2235729: mov    rax,QWORD PTR [r15]
    0x223572c: xor    esi,esi
    0x223572e: mov    rdi,r15
    0x2235731: call   QWORD PTR [rax+0xf8]
    0x2235737: mov    rdi,r14
    0x223573a: mov    esi,eax
    0x223573c: call   1e7e0d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::AtRow(int) const@plt>
    0x2235741: test   rax,rax
    0x2235744: je     2235751
    0x2235746: mov    rdi,QWORD PTR [rbx]
    0x2235749: mov    rsi,rax
    0x223574c: call   1e29cb0 <GameCore::Definition::GameSpeed_TurnGameSpeedReferencePropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed_Turn*, GameCore::Definition::GameSpeed const*)@plt>
    0x2235751: mov    rax,QWORD PTR [r15]
    0x2235754: mov    rdi,r15
    0x2235757: call   QWORD PTR [rax+0x38]
    0x223575a: add    rbx,0x8
    0x223575e: cmp    r12,rbx
    0x2235761: jne    2235700
    0x2235763: mov    rdi,r15
    0x2235766: pop    rbx
    0x2235767: pop    r12
    0x2235769: pop    r13
    0x223576b: pop    r14
    0x223576d: pop    r15
    0x223576f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2235774: pop    rbx
    0x2235775: pop    r12
    0x2235777: pop    r13
    0x2235779: pop    r14
    0x223577b: pop    r15
    0x223577d: ret
    0x223577e: jmp    2235782
    0x2235780: jmp    2235782
    0x2235782: mov    rbx,rax
    0x2235785: mov    rdi,r15
    0x2235788: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223578d: mov    rdi,rbx
    0x2235790: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22356a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder>
// XP2 pending 0x2235840
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x2235840: push   r15
    0x2235842: push   r14
    0x2235844: push   r13
    0x2235846: push   r12
    0x2235848: push   rbx
    0x2235849: mov    r14,rdx
    0x223584c: mov    r12,rsi
    0x223584f: mov    rbx,rdi
    0x2235852: mov    rax,QWORD PTR [rbx]
    0x2235855: mov    r15,QWORD PTR [rax+0x18]
    0x2235859: call   1eb4670 <GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder::GetPropertySql()@plt>
    0x223585e: mov    edx,0xffffffff
    0x2235863: mov    rdi,rbx
    0x2235866: mov    rsi,rax
    0x2235869: call   r15
    0x223586c: mov    r15,rax
    0x223586f: test   r15,r15
    0x2235872: je     2235914
    0x2235878: mov    rdi,r12
    0x223587b: call   1e35540 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::begin()@plt>
    0x2235880: mov    rbx,rax
    0x2235883: mov    rdi,r12
    0x2235886: call   1ef81c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::end()@plt>
    0x223588b: mov    r12,rax
    0x223588e: cmp    rbx,r12
    0x2235891: je     2235903
    0x2235893: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22358a0: mov    rax,QWORD PTR [r15]
    0x22358a3: mov    r13,QWORD PTR [rax+0x68]
    0x22358a7: mov    rdi,QWORD PTR [rbx]
    0x22358aa: call   1ee4710 <GameCore::Definition::GoodyHut::GetDatabaseRowId() const@plt>
    0x22358af: mov    esi,0x1
    0x22358b4: mov    rdi,r15
    0x22358b7: mov    edx,eax
    0x22358b9: call   r13
    0x22358bc: mov    rax,QWORD PTR [r15]
    0x22358bf: mov    rdi,r15
    0x22358c2: call   QWORD PTR [rax+0x20]
    0x22358c5: test   al,al
    0x22358c7: je     22358f1
    0x22358c9: mov    rax,QWORD PTR [r15]
    0x22358cc: xor    esi,esi
    0x22358ce: mov    rdi,r15
    0x22358d1: call   QWORD PTR [rax+0xf8]
    0x22358d7: mov    rdi,r14
    0x22358da: mov    esi,eax
    0x22358dc: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x22358e1: test   rax,rax
    0x22358e4: je     22358f1
    0x22358e6: mov    rdi,QWORD PTR [rbx]
    0x22358e9: mov    rsi,rax
    0x22358ec: call   1ef5ec0 <GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::GoodyHut*, GameCore::Definition::Improvement const*)@plt>
    0x22358f1: mov    rax,QWORD PTR [r15]
    0x22358f4: mov    rdi,r15
    0x22358f7: call   QWORD PTR [rax+0x38]
    0x22358fa: add    rbx,0x8
    0x22358fe: cmp    r12,rbx
    0x2235901: jne    22358a0
    0x2235903: mov    rdi,r15
    0x2235906: pop    rbx
    0x2235907: pop    r12
    0x2235909: pop    r13
    0x223590b: pop    r14
    0x223590d: pop    r15
    0x223590f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2235914: pop    rbx
    0x2235915: pop    r12
    0x2235917: pop    r13
    0x2235919: pop    r14
    0x223591b: pop    r15
    0x223591d: ret
    0x223591e: jmp    2235922
    0x2235920: jmp    2235922
    0x2235922: mov    rbx,rax
    0x2235925: mov    rdi,r15
    0x2235928: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223592d: mov    rdi,rbx
    0x2235930: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2235840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder>
// XP2 pending 0x2235fd0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & referencedDefinitions) {
    /* XP2 assembly
    0x2235fd0: push   r15
    0x2235fd2: push   r14
    0x2235fd4: push   r13
    0x2235fd6: push   r12
    0x2235fd8: push   rbx
    0x2235fd9: mov    r14,rdx
    0x2235fdc: mov    r12,rsi
    0x2235fdf: mov    rbx,rdi
    0x2235fe2: mov    rax,QWORD PTR [rbx]
    0x2235fe5: mov    r15,QWORD PTR [rax+0x18]
    0x2235fe9: call   1e2c1d0 <GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder::GetPropertySql()@plt>
    0x2235fee: mov    edx,0xffffffff
    0x2235ff3: mov    rdi,rbx
    0x2235ff6: mov    rsi,rax
    0x2235ff9: call   r15
    0x2235ffc: mov    r15,rax
    0x2235fff: test   r15,r15
    0x2236002: je     22360a4
    0x2236008: mov    rdi,r12
    0x223600b: call   1f31c90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::begin()@plt>
    0x2236010: mov    rbx,rax
    0x2236013: mov    rdi,r12
    0x2236016: call   1eb9a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::end()@plt>
    0x223601b: mov    r12,rax
    0x223601e: cmp    rbx,r12
    0x2236021: je     2236093
    0x2236023: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2236030: mov    rax,QWORD PTR [r15]
    0x2236033: mov    r13,QWORD PTR [rax+0x68]
    0x2236037: mov    rdi,QWORD PTR [rbx]
    0x223603a: call   1e9ae20 <GameCore::Definition::Government::GetDatabaseRowId() const@plt>
    0x223603f: mov    esi,0x1
    0x2236044: mov    rdi,r15
    0x2236047: mov    edx,eax
    0x2236049: call   r13
    0x223604c: mov    rax,QWORD PTR [r15]
    0x223604f: mov    rdi,r15
    0x2236052: call   QWORD PTR [rax+0x20]
    0x2236055: test   al,al
    0x2236057: je     2236081
    0x2236059: mov    rax,QWORD PTR [r15]
    0x223605c: xor    esi,esi
    0x223605e: mov    rdi,r15
    0x2236061: call   QWORD PTR [rax+0xf8]
    0x2236067: mov    rdi,r14
    0x223606a: mov    esi,eax
    0x223606c: call   1f34410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::AtRow(int) const@plt>
    0x2236071: test   rax,rax
    0x2236074: je     2236081
    0x2236076: mov    rdi,QWORD PTR [rbx]
    0x2236079: mov    rsi,rax
    0x223607c: call   1e5c510 <GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government*, GameCore::Definition::Policy const*)@plt>
    0x2236081: mov    rax,QWORD PTR [r15]
    0x2236084: mov    rdi,r15
    0x2236087: call   QWORD PTR [rax+0x38]
    0x223608a: add    rbx,0x8
    0x223608e: cmp    r12,rbx
    0x2236091: jne    2236030
    0x2236093: mov    rdi,r15
    0x2236096: pop    rbx
    0x2236097: pop    r12
    0x2236099: pop    r13
    0x223609b: pop    r14
    0x223609d: pop    r15
    0x223609f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22360a4: pop    rbx
    0x22360a5: pop    r12
    0x22360a7: pop    r13
    0x22360a9: pop    r14
    0x22360ab: pop    r15
    0x22360ad: ret
    0x22360ae: jmp    22360b2
    0x22360b0: jmp    22360b2
    0x22360b2: mov    rbx,rax
    0x22360b5: mov    rdi,r15
    0x22360b8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22360bd: mov    rdi,rbx
    0x22360c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2235fd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernmentPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x22360d0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernmentPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x22360d0: push   r15
    0x22360d2: push   r14
    0x22360d4: push   r13
    0x22360d6: push   r12
    0x22360d8: push   rbx
    0x22360d9: mov    r14,rdx
    0x22360dc: mov    r12,rsi
    0x22360df: mov    rbx,rdi
    0x22360e2: mov    rax,QWORD PTR [rbx]
    0x22360e5: mov    r15,QWORD PTR [rax+0x18]
    0x22360e9: call   1ef4aa0 <GameCore::Definition::GovernmentPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x22360ee: mov    edx,0xffffffff
    0x22360f3: mov    rdi,rbx
    0x22360f6: mov    rsi,rax
    0x22360f9: call   r15
    0x22360fc: mov    r15,rax
    0x22360ff: test   r15,r15
    0x2236102: je     22361a4
    0x2236108: mov    rdi,r12
    0x223610b: call   1f31c90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::begin()@plt>
    0x2236110: mov    rbx,rax
    0x2236113: mov    rdi,r12
    0x2236116: call   1eb9a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::end()@plt>
    0x223611b: mov    r12,rax
    0x223611e: cmp    rbx,r12
    0x2236121: je     2236193
    0x2236123: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2236130: mov    rax,QWORD PTR [r15]
    0x2236133: mov    r13,QWORD PTR [rax+0x68]
    0x2236137: mov    rdi,QWORD PTR [rbx]
    0x223613a: call   1e9ae20 <GameCore::Definition::Government::GetDatabaseRowId() const@plt>
    0x223613f: mov    esi,0x1
    0x2236144: mov    rdi,r15
    0x2236147: mov    edx,eax
    0x2236149: call   r13
    0x223614c: mov    rax,QWORD PTR [r15]
    0x223614f: mov    rdi,r15
    0x2236152: call   QWORD PTR [rax+0x20]
    0x2236155: test   al,al
    0x2236157: je     2236181
    0x2236159: mov    rax,QWORD PTR [r15]
    0x223615c: xor    esi,esi
    0x223615e: mov    rdi,r15
    0x2236161: call   QWORD PTR [rax+0xf8]
    0x2236167: mov    rdi,r14
    0x223616a: mov    esi,eax
    0x223616c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2236171: test   rax,rax
    0x2236174: je     2236181
    0x2236176: mov    rdi,QWORD PTR [rbx]
    0x2236179: mov    rsi,rax
    0x223617c: call   1e9e300 <GameCore::Definition::GovernmentPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government*, GameCore::Definition::Civic const*)@plt>
    0x2236181: mov    rax,QWORD PTR [r15]
    0x2236184: mov    rdi,r15
    0x2236187: call   QWORD PTR [rax+0x38]
    0x223618a: add    rbx,0x8
    0x223618e: cmp    r12,rbx
    0x2236191: jne    2236130
    0x2236193: mov    rdi,r15
    0x2236196: pop    rbx
    0x2236197: pop    r12
    0x2236199: pop    r13
    0x223619b: pop    r14
    0x223619d: pop    r15
    0x223619f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22361a4: pop    rbx
    0x22361a5: pop    r12
    0x22361a7: pop    r13
    0x22361a9: pop    r14
    0x22361ab: pop    r15
    0x22361ad: ret
    0x22361ae: jmp    22361b2
    0x22361b0: jmp    22361b2
    0x22361b2: mov    rbx,rax
    0x22361b5: mov    rdi,r15
    0x22361b8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22361bd: mov    rdi,rbx
    0x22361c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22360d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Government_SlotCountGovernmentReferencePropertyBuilder>
// XP2 pending 0x22365f0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Government_SlotCountGovernmentReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & referencedDefinitions) {
    /* XP2 assembly
    0x22365f0: push   r15
    0x22365f2: push   r14
    0x22365f4: push   r13
    0x22365f6: push   r12
    0x22365f8: push   rbx
    0x22365f9: mov    r14,rdx
    0x22365fc: mov    r12,rsi
    0x22365ff: mov    rbx,rdi
    0x2236602: mov    rax,QWORD PTR [rbx]
    0x2236605: mov    r15,QWORD PTR [rax+0x18]
    0x2236609: call   1f230d0 <GameCore::Definition::Government_SlotCountGovernmentReferencePropertyBuilder::GetPropertySql()@plt>
    0x223660e: mov    edx,0xffffffff
    0x2236613: mov    rdi,rbx
    0x2236616: mov    rsi,rax
    0x2236619: call   r15
    0x223661c: mov    r15,rax
    0x223661f: test   r15,r15
    0x2236622: je     22366c4
    0x2236628: mov    rdi,r12
    0x223662b: call   1f59880 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::begin()@plt>
    0x2236630: mov    rbx,rax
    0x2236633: mov    rdi,r12
    0x2236636: call   1f802b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::end()@plt>
    0x223663b: mov    r12,rax
    0x223663e: cmp    rbx,r12
    0x2236641: je     22366b3
    0x2236643: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2236650: mov    rax,QWORD PTR [r15]
    0x2236653: mov    r13,QWORD PTR [rax+0x68]
    0x2236657: mov    rdi,QWORD PTR [rbx]
    0x223665a: call   1ec8110 <GameCore::Definition::Government_SlotCount::GetDatabaseRowId() const@plt>
    0x223665f: mov    esi,0x1
    0x2236664: mov    rdi,r15
    0x2236667: mov    edx,eax
    0x2236669: call   r13
    0x223666c: mov    rax,QWORD PTR [r15]
    0x223666f: mov    rdi,r15
    0x2236672: call   QWORD PTR [rax+0x20]
    0x2236675: test   al,al
    0x2236677: je     22366a1
    0x2236679: mov    rax,QWORD PTR [r15]
    0x223667c: xor    esi,esi
    0x223667e: mov    rdi,r15
    0x2236681: call   QWORD PTR [rax+0xf8]
    0x2236687: mov    rdi,r14
    0x223668a: mov    esi,eax
    0x223668c: call   1e12d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::AtRow(int) const@plt>
    0x2236691: test   rax,rax
    0x2236694: je     22366a1
    0x2236696: mov    rdi,QWORD PTR [rbx]
    0x2236699: mov    rsi,rax
    0x223669c: call   1edeb00 <GameCore::Definition::Government_SlotCountGovernmentReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government_SlotCount*, GameCore::Definition::Government const*)@plt>
    0x22366a1: mov    rax,QWORD PTR [r15]
    0x22366a4: mov    rdi,r15
    0x22366a7: call   QWORD PTR [rax+0x38]
    0x22366aa: add    rbx,0x8
    0x22366ae: cmp    r12,rbx
    0x22366b1: jne    2236650
    0x22366b3: mov    rdi,r15
    0x22366b6: pop    rbx
    0x22366b7: pop    r12
    0x22366b9: pop    r13
    0x22366bb: pop    r14
    0x22366bd: pop    r15
    0x22366bf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22366c4: pop    rbx
    0x22366c5: pop    r12
    0x22366c7: pop    r13
    0x22366c9: pop    r14
    0x22366cb: pop    r15
    0x22366cd: ret
    0x22366ce: jmp    22366d2
    0x22366d0: jmp    22366d2
    0x22366d2: mov    rbx,rax
    0x22366d5: mov    rdi,r15
    0x22366d8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22366dd: mov    rdi,rbx
    0x22366e0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22365f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Government_SlotCountSlotReferencePropertyBuilder>
// XP2 pending 0x22366f0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Government_SlotCountSlotReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> & referencedDefinitions) {
    /* XP2 assembly
    0x22366f0: push   r15
    0x22366f2: push   r14
    0x22366f4: push   r13
    0x22366f6: push   r12
    0x22366f8: push   rbx
    0x22366f9: mov    r14,rdx
    0x22366fc: mov    r12,rsi
    0x22366ff: mov    rbx,rdi
    0x2236702: mov    rax,QWORD PTR [rbx]
    0x2236705: mov    r15,QWORD PTR [rax+0x18]
    0x2236709: call   1f98810 <GameCore::Definition::Government_SlotCountSlotReferencePropertyBuilder::GetPropertySql()@plt>
    0x223670e: mov    edx,0xffffffff
    0x2236713: mov    rdi,rbx
    0x2236716: mov    rsi,rax
    0x2236719: call   r15
    0x223671c: mov    r15,rax
    0x223671f: test   r15,r15
    0x2236722: je     22367c4
    0x2236728: mov    rdi,r12
    0x223672b: call   1f59880 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::begin()@plt>
    0x2236730: mov    rbx,rax
    0x2236733: mov    rdi,r12
    0x2236736: call   1f802b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::end()@plt>
    0x223673b: mov    r12,rax
    0x223673e: cmp    rbx,r12
    0x2236741: je     22367b3
    0x2236743: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2236750: mov    rax,QWORD PTR [r15]
    0x2236753: mov    r13,QWORD PTR [rax+0x68]
    0x2236757: mov    rdi,QWORD PTR [rbx]
    0x223675a: call   1ec8110 <GameCore::Definition::Government_SlotCount::GetDatabaseRowId() const@plt>
    0x223675f: mov    esi,0x1
    0x2236764: mov    rdi,r15
    0x2236767: mov    edx,eax
    0x2236769: call   r13
    0x223676c: mov    rax,QWORD PTR [r15]
    0x223676f: mov    rdi,r15
    0x2236772: call   QWORD PTR [rax+0x20]
    0x2236775: test   al,al
    0x2236777: je     22367a1
    0x2236779: mov    rax,QWORD PTR [r15]
    0x223677c: xor    esi,esi
    0x223677e: mov    rdi,r15
    0x2236781: call   QWORD PTR [rax+0xf8]
    0x2236787: mov    rdi,r14
    0x223678a: mov    esi,eax
    0x223678c: call   1e47af0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::AtRow(int) const@plt>
    0x2236791: test   rax,rax
    0x2236794: je     22367a1
    0x2236796: mov    rdi,QWORD PTR [rbx]
    0x2236799: mov    rsi,rax
    0x223679c: call   1eed390 <GameCore::Definition::Government_SlotCountSlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government_SlotCount*, GameCore::Definition::GovernmentSlot const*)@plt>
    0x22367a1: mov    rax,QWORD PTR [r15]
    0x22367a4: mov    rdi,r15
    0x22367a7: call   QWORD PTR [rax+0x38]
    0x22367aa: add    rbx,0x8
    0x22367ae: cmp    r12,rbx
    0x22367b1: jne    2236750
    0x22367b3: mov    rdi,r15
    0x22367b6: pop    rbx
    0x22367b7: pop    r12
    0x22367b9: pop    r13
    0x22367bb: pop    r14
    0x22367bd: pop    r15
    0x22367bf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22367c4: pop    rbx
    0x22367c5: pop    r12
    0x22367c7: pop    r13
    0x22367c9: pop    r14
    0x22367cb: pop    r15
    0x22367cd: ret
    0x22367ce: jmp    22367d2
    0x22367d0: jmp    22367d2
    0x22367d2: mov    rbx,rax
    0x22367d5: mov    rdi,r15
    0x22367d8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22367dd: mov    rdi,rbx
    0x22367e0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22366f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder>
// XP2 pending 0x2237080
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x2237080: push   r15
    0x2237082: push   r14
    0x2237084: push   r13
    0x2237086: push   r12
    0x2237088: push   rbx
    0x2237089: mov    r14,rdx
    0x223708c: mov    r12,rsi
    0x223708f: mov    rbx,rdi
    0x2237092: mov    rax,QWORD PTR [rbx]
    0x2237095: mov    r15,QWORD PTR [rax+0x18]
    0x2237099: call   1ef1800 <GameCore::Definition::GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x223709e: mov    edx,0xffffffff
    0x22370a3: mov    rdi,rbx
    0x22370a6: mov    rsi,rax
    0x22370a9: call   r15
    0x22370ac: mov    r15,rax
    0x22370af: test   r15,r15
    0x22370b2: je     2237154
    0x22370b8: mov    rdi,r12
    0x22370bb: call   1f16890 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::begin()@plt>
    0x22370c0: mov    rbx,rax
    0x22370c3: mov    rdi,r12
    0x22370c6: call   1f1b820 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::end()@plt>
    0x22370cb: mov    r12,rax
    0x22370ce: cmp    rbx,r12
    0x22370d1: je     2237143
    0x22370d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22370e0: mov    rax,QWORD PTR [r15]
    0x22370e3: mov    r13,QWORD PTR [rax+0x68]
    0x22370e7: mov    rdi,QWORD PTR [rbx]
    0x22370ea: call   1f6ed20 <GameCore::Definition::GovernorPromotionCondition::GetDatabaseRowId() const@plt>
    0x22370ef: mov    esi,0x1
    0x22370f4: mov    rdi,r15
    0x22370f7: mov    edx,eax
    0x22370f9: call   r13
    0x22370fc: mov    rax,QWORD PTR [r15]
    0x22370ff: mov    rdi,r15
    0x2237102: call   QWORD PTR [rax+0x20]
    0x2237105: test   al,al
    0x2237107: je     2237131
    0x2237109: mov    rax,QWORD PTR [r15]
    0x223710c: xor    esi,esi
    0x223710e: mov    rdi,r15
    0x2237111: call   QWORD PTR [rax+0xf8]
    0x2237117: mov    rdi,r14
    0x223711a: mov    esi,eax
    0x223711c: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x2237121: test   rax,rax
    0x2237124: je     2237131
    0x2237126: mov    rdi,QWORD PTR [rbx]
    0x2237129: mov    rsi,rax
    0x223712c: call   1ea7320 <GameCore::Definition::GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotionCondition*, GameCore::Definition::Era const*)@plt>
    0x2237131: mov    rax,QWORD PTR [r15]
    0x2237134: mov    rdi,r15
    0x2237137: call   QWORD PTR [rax+0x38]
    0x223713a: add    rbx,0x8
    0x223713e: cmp    r12,rbx
    0x2237141: jne    22370e0
    0x2237143: mov    rdi,r15
    0x2237146: pop    rbx
    0x2237147: pop    r12
    0x2237149: pop    r13
    0x223714b: pop    r14
    0x223714d: pop    r15
    0x223714f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2237154: pop    rbx
    0x2237155: pop    r12
    0x2237157: pop    r13
    0x2237159: pop    r14
    0x223715b: pop    r15
    0x223715d: ret
    0x223715e: jmp    2237162
    0x2237160: jmp    2237162
    0x2237162: mov    rbx,rax
    0x2237165: mov    rdi,r15
    0x2237168: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223716d: mov    rdi,rbx
    0x2237170: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2237080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder>
// XP2 pending 0x22371f0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & referencedDefinitions) {
    /* XP2 assembly
    0x22371f0: push   r15
    0x22371f2: push   r14
    0x22371f4: push   r13
    0x22371f6: push   r12
    0x22371f8: push   rbx
    0x22371f9: mov    r14,rdx
    0x22371fc: mov    r12,rsi
    0x22371ff: mov    rbx,rdi
    0x2237202: mov    rax,QWORD PTR [rbx]
    0x2237205: mov    r15,QWORD PTR [rax+0x18]
    0x2237209: call   1ebc220 <GameCore::Definition::GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::GetPropertySql()@plt>
    0x223720e: mov    edx,0xffffffff
    0x2237213: mov    rdi,rbx
    0x2237216: mov    rsi,rax
    0x2237219: call   r15
    0x223721c: mov    r15,rax
    0x223721f: test   r15,r15
    0x2237222: je     22372c4
    0x2237228: mov    rdi,r12
    0x223722b: call   1e16e70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::begin()@plt>
    0x2237230: mov    rbx,rax
    0x2237233: mov    rdi,r12
    0x2237236: call   1f01fa0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::end()@plt>
    0x223723b: mov    r12,rax
    0x223723e: cmp    rbx,r12
    0x2237241: je     22372b3
    0x2237243: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2237250: mov    rax,QWORD PTR [r15]
    0x2237253: mov    r13,QWORD PTR [rax+0x68]
    0x2237257: mov    rdi,QWORD PTR [rbx]
    0x223725a: call   1e22600 <GameCore::Definition::GovernorPromotionModifier::GetDatabaseRowId() const@plt>
    0x223725f: mov    esi,0x1
    0x2237264: mov    rdi,r15
    0x2237267: mov    edx,eax
    0x2237269: call   r13
    0x223726c: mov    rax,QWORD PTR [r15]
    0x223726f: mov    rdi,r15
    0x2237272: call   QWORD PTR [rax+0x20]
    0x2237275: test   al,al
    0x2237277: je     22372a1
    0x2237279: mov    rax,QWORD PTR [r15]
    0x223727c: xor    esi,esi
    0x223727e: mov    rdi,r15
    0x2237281: call   QWORD PTR [rax+0xf8]
    0x2237287: mov    rdi,r14
    0x223728a: mov    esi,eax
    0x223728c: call   1e3e7b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::AtRow(int) const@plt>
    0x2237291: test   rax,rax
    0x2237294: je     22372a1
    0x2237296: mov    rdi,QWORD PTR [rbx]
    0x2237299: mov    rsi,rax
    0x223729c: call   1e711a0 <GameCore::Definition::GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotionModifier*, GameCore::Definition::GovernorPromotion const*)@plt>
    0x22372a1: mov    rax,QWORD PTR [r15]
    0x22372a4: mov    rdi,r15
    0x22372a7: call   QWORD PTR [rax+0x38]
    0x22372aa: add    rbx,0x8
    0x22372ae: cmp    r12,rbx
    0x22372b1: jne    2237250
    0x22372b3: mov    rdi,r15
    0x22372b6: pop    rbx
    0x22372b7: pop    r12
    0x22372b9: pop    r13
    0x22372bb: pop    r14
    0x22372bd: pop    r15
    0x22372bf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22372c4: pop    rbx
    0x22372c5: pop    r12
    0x22372c7: pop    r13
    0x22372c9: pop    r14
    0x22372cb: pop    r15
    0x22372cd: ret
    0x22372ce: jmp    22372d2
    0x22372d0: jmp    22372d2
    0x22372d2: mov    rbx,rax
    0x22372d5: mov    rdi,r15
    0x22372d8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22372dd: mov    rdi,rbx
    0x22372e0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22371f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorReplaceBaseGovernorReferencePropertyBuilder>
// XP2 pending 0x2237440
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorReplaceBaseGovernorReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & referencedDefinitions) {
    /* XP2 assembly
    0x2237440: push   r15
    0x2237442: push   r14
    0x2237444: push   r13
    0x2237446: push   r12
    0x2237448: push   rbx
    0x2237449: mov    r14,rdx
    0x223744c: mov    r12,rsi
    0x223744f: mov    rbx,rdi
    0x2237452: mov    rax,QWORD PTR [rbx]
    0x2237455: mov    r15,QWORD PTR [rax+0x18]
    0x2237459: call   1f97f90 <GameCore::Definition::GovernorReplaceBaseGovernorReferencePropertyBuilder::GetPropertySql()@plt>
    0x223745e: mov    edx,0xffffffff
    0x2237463: mov    rdi,rbx
    0x2237466: mov    rsi,rax
    0x2237469: call   r15
    0x223746c: mov    r15,rax
    0x223746f: test   r15,r15
    0x2237472: je     2237514
    0x2237478: mov    rdi,r12
    0x223747b: call   1f64a60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::begin()@plt>
    0x2237480: mov    rbx,rax
    0x2237483: mov    rdi,r12
    0x2237486: call   1e91570 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::end()@plt>
    0x223748b: mov    r12,rax
    0x223748e: cmp    rbx,r12
    0x2237491: je     2237503
    0x2237493: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22374a0: mov    rax,QWORD PTR [r15]
    0x22374a3: mov    r13,QWORD PTR [rax+0x68]
    0x22374a7: mov    rdi,QWORD PTR [rbx]
    0x22374aa: call   1edfe00 <GameCore::Definition::GovernorReplace::GetDatabaseRowId() const@plt>
    0x22374af: mov    esi,0x1
    0x22374b4: mov    rdi,r15
    0x22374b7: mov    edx,eax
    0x22374b9: call   r13
    0x22374bc: mov    rax,QWORD PTR [r15]
    0x22374bf: mov    rdi,r15
    0x22374c2: call   QWORD PTR [rax+0x20]
    0x22374c5: test   al,al
    0x22374c7: je     22374f1
    0x22374c9: mov    rax,QWORD PTR [r15]
    0x22374cc: xor    esi,esi
    0x22374ce: mov    rdi,r15
    0x22374d1: call   QWORD PTR [rax+0xf8]
    0x22374d7: mov    rdi,r14
    0x22374da: mov    esi,eax
    0x22374dc: call   1e26b10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::AtRow(int) const@plt>
    0x22374e1: test   rax,rax
    0x22374e4: je     22374f1
    0x22374e6: mov    rdi,QWORD PTR [rbx]
    0x22374e9: mov    rsi,rax
    0x22374ec: call   1faa4c0 <GameCore::Definition::GovernorReplaceBaseGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorReplace*, GameCore::Definition::Governor const*)@plt>
    0x22374f1: mov    rax,QWORD PTR [r15]
    0x22374f4: mov    rdi,r15
    0x22374f7: call   QWORD PTR [rax+0x38]
    0x22374fa: add    rbx,0x8
    0x22374fe: cmp    r12,rbx
    0x2237501: jne    22374a0
    0x2237503: mov    rdi,r15
    0x2237506: pop    rbx
    0x2237507: pop    r12
    0x2237509: pop    r13
    0x223750b: pop    r14
    0x223750d: pop    r15
    0x223750f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2237514: pop    rbx
    0x2237515: pop    r12
    0x2237517: pop    r13
    0x2237519: pop    r14
    0x223751b: pop    r15
    0x223751d: ret
    0x223751e: jmp    2237522
    0x2237520: jmp    2237522
    0x2237522: mov    rbx,rax
    0x2237525: mov    rdi,r15
    0x2237528: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223752d: mov    rdi,rbx
    0x2237530: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2237440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorReplaceReplacementGovernorReferencePropertyBuilder>
// XP2 pending 0x2237540
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorReplaceReplacementGovernorReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & referencedDefinitions) {
    /* XP2 assembly
    0x2237540: push   r15
    0x2237542: push   r14
    0x2237544: push   r13
    0x2237546: push   r12
    0x2237548: push   rbx
    0x2237549: mov    r14,rdx
    0x223754c: mov    r12,rsi
    0x223754f: mov    rbx,rdi
    0x2237552: mov    rax,QWORD PTR [rbx]
    0x2237555: mov    r15,QWORD PTR [rax+0x18]
    0x2237559: call   1f6b440 <GameCore::Definition::GovernorReplaceReplacementGovernorReferencePropertyBuilder::GetPropertySql()@plt>
    0x223755e: mov    edx,0xffffffff
    0x2237563: mov    rdi,rbx
    0x2237566: mov    rsi,rax
    0x2237569: call   r15
    0x223756c: mov    r15,rax
    0x223756f: test   r15,r15
    0x2237572: je     2237614
    0x2237578: mov    rdi,r12
    0x223757b: call   1f64a60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::begin()@plt>
    0x2237580: mov    rbx,rax
    0x2237583: mov    rdi,r12
    0x2237586: call   1e91570 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::end()@plt>
    0x223758b: mov    r12,rax
    0x223758e: cmp    rbx,r12
    0x2237591: je     2237603
    0x2237593: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22375a0: mov    rax,QWORD PTR [r15]
    0x22375a3: mov    r13,QWORD PTR [rax+0x68]
    0x22375a7: mov    rdi,QWORD PTR [rbx]
    0x22375aa: call   1edfe00 <GameCore::Definition::GovernorReplace::GetDatabaseRowId() const@plt>
    0x22375af: mov    esi,0x1
    0x22375b4: mov    rdi,r15
    0x22375b7: mov    edx,eax
    0x22375b9: call   r13
    0x22375bc: mov    rax,QWORD PTR [r15]
    0x22375bf: mov    rdi,r15
    0x22375c2: call   QWORD PTR [rax+0x20]
    0x22375c5: test   al,al
    0x22375c7: je     22375f1
    0x22375c9: mov    rax,QWORD PTR [r15]
    0x22375cc: xor    esi,esi
    0x22375ce: mov    rdi,r15
    0x22375d1: call   QWORD PTR [rax+0xf8]
    0x22375d7: mov    rdi,r14
    0x22375da: mov    esi,eax
    0x22375dc: call   1e26b10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::AtRow(int) const@plt>
    0x22375e1: test   rax,rax
    0x22375e4: je     22375f1
    0x22375e6: mov    rdi,QWORD PTR [rbx]
    0x22375e9: mov    rsi,rax
    0x22375ec: call   1f323f0 <GameCore::Definition::GovernorReplaceReplacementGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorReplace*, GameCore::Definition::Governor const*)@plt>
    0x22375f1: mov    rax,QWORD PTR [r15]
    0x22375f4: mov    rdi,r15
    0x22375f7: call   QWORD PTR [rax+0x38]
    0x22375fa: add    rbx,0x8
    0x22375fe: cmp    r12,rbx
    0x2237601: jne    22375a0
    0x2237603: mov    rdi,r15
    0x2237606: pop    rbx
    0x2237607: pop    r12
    0x2237609: pop    r13
    0x223760b: pop    r14
    0x223760d: pop    r15
    0x223760f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2237614: pop    rbx
    0x2237615: pop    r12
    0x2237617: pop    r13
    0x2237619: pop    r14
    0x223761b: pop    r15
    0x223761d: ret
    0x223761e: jmp    2237622
    0x2237620: jmp    2237622
    0x2237622: mov    rbx,rax
    0x2237625: mov    rdi,r15
    0x2237628: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223762d: mov    rdi,rbx
    0x2237630: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2237540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassDistrictReferencePropertyBuilder>
// XP2 pending 0x22377f0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x22377f0: push   r15
    0x22377f2: push   r14
    0x22377f4: push   r13
    0x22377f6: push   r12
    0x22377f8: push   rbx
    0x22377f9: mov    r14,rdx
    0x22377fc: mov    r12,rsi
    0x22377ff: mov    rbx,rdi
    0x2237802: mov    rax,QWORD PTR [rbx]
    0x2237805: mov    r15,QWORD PTR [rax+0x18]
    0x2237809: call   1efe0b0 <GameCore::Definition::GreatPersonClassDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x223780e: mov    edx,0xffffffff
    0x2237813: mov    rdi,rbx
    0x2237816: mov    rsi,rax
    0x2237819: call   r15
    0x223781c: mov    r15,rax
    0x223781f: test   r15,r15
    0x2237822: je     22378c4
    0x2237828: mov    rdi,r12
    0x223782b: call   1e8ded0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin()@plt>
    0x2237830: mov    rbx,rax
    0x2237833: mov    rdi,r12
    0x2237836: call   1e8cfb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end()@plt>
    0x223783b: mov    r12,rax
    0x223783e: cmp    rbx,r12
    0x2237841: je     22378b3
    0x2237843: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2237850: mov    rax,QWORD PTR [r15]
    0x2237853: mov    r13,QWORD PTR [rax+0x68]
    0x2237857: mov    rdi,QWORD PTR [rbx]
    0x223785a: call   1f13a30 <GameCore::Definition::GreatPersonClass::GetDatabaseRowId() const@plt>
    0x223785f: mov    esi,0x1
    0x2237864: mov    rdi,r15
    0x2237867: mov    edx,eax
    0x2237869: call   r13
    0x223786c: mov    rax,QWORD PTR [r15]
    0x223786f: mov    rdi,r15
    0x2237872: call   QWORD PTR [rax+0x20]
    0x2237875: test   al,al
    0x2237877: je     22378a1
    0x2237879: mov    rax,QWORD PTR [r15]
    0x223787c: xor    esi,esi
    0x223787e: mov    rdi,r15
    0x2237881: call   QWORD PTR [rax+0xf8]
    0x2237887: mov    rdi,r14
    0x223788a: mov    esi,eax
    0x223788c: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x2237891: test   rax,rax
    0x2237894: je     22378a1
    0x2237896: mov    rdi,QWORD PTR [rbx]
    0x2237899: mov    rsi,rax
    0x223789c: call   1e6f4c0 <GameCore::Definition::GreatPersonClassDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass*, GameCore::Definition::District const*)@plt>
    0x22378a1: mov    rax,QWORD PTR [r15]
    0x22378a4: mov    rdi,r15
    0x22378a7: call   QWORD PTR [rax+0x38]
    0x22378aa: add    rbx,0x8
    0x22378ae: cmp    r12,rbx
    0x22378b1: jne    2237850
    0x22378b3: mov    rdi,r15
    0x22378b6: pop    rbx
    0x22378b7: pop    r12
    0x22378b9: pop    r13
    0x22378bb: pop    r14
    0x22378bd: pop    r15
    0x22378bf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22378c4: pop    rbx
    0x22378c5: pop    r12
    0x22378c7: pop    r13
    0x22378c9: pop    r14
    0x22378cb: pop    r15
    0x22378cd: ret
    0x22378ce: jmp    22378d2
    0x22378d0: jmp    22378d2
    0x22378d2: mov    rbx,rax
    0x22378d5: mov    rdi,r15
    0x22378d8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22378dd: mov    rdi,rbx
    0x22378e0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22377f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassPseudoYieldReferencePropertyBuilder>
// XP2 pending 0x2237a20
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassPseudoYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & referencedDefinitions) {
    /* XP2 assembly
    0x2237a20: push   r15
    0x2237a22: push   r14
    0x2237a24: push   r13
    0x2237a26: push   r12
    0x2237a28: push   rbx
    0x2237a29: mov    r14,rdx
    0x2237a2c: mov    r12,rsi
    0x2237a2f: mov    rbx,rdi
    0x2237a32: mov    rax,QWORD PTR [rbx]
    0x2237a35: mov    r15,QWORD PTR [rax+0x18]
    0x2237a39: call   1f35780 <GameCore::Definition::GreatPersonClassPseudoYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x2237a3e: mov    edx,0xffffffff
    0x2237a43: mov    rdi,rbx
    0x2237a46: mov    rsi,rax
    0x2237a49: call   r15
    0x2237a4c: mov    r15,rax
    0x2237a4f: test   r15,r15
    0x2237a52: je     2237af4
    0x2237a58: mov    rdi,r12
    0x2237a5b: call   1e8ded0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin()@plt>
    0x2237a60: mov    rbx,rax
    0x2237a63: mov    rdi,r12
    0x2237a66: call   1e8cfb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end()@plt>
    0x2237a6b: mov    r12,rax
    0x2237a6e: cmp    rbx,r12
    0x2237a71: je     2237ae3
    0x2237a73: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2237a80: mov    rax,QWORD PTR [r15]
    0x2237a83: mov    r13,QWORD PTR [rax+0x68]
    0x2237a87: mov    rdi,QWORD PTR [rbx]
    0x2237a8a: call   1f13a30 <GameCore::Definition::GreatPersonClass::GetDatabaseRowId() const@plt>
    0x2237a8f: mov    esi,0x1
    0x2237a94: mov    rdi,r15
    0x2237a97: mov    edx,eax
    0x2237a99: call   r13
    0x2237a9c: mov    rax,QWORD PTR [r15]
    0x2237a9f: mov    rdi,r15
    0x2237aa2: call   QWORD PTR [rax+0x20]
    0x2237aa5: test   al,al
    0x2237aa7: je     2237ad1
    0x2237aa9: mov    rax,QWORD PTR [r15]
    0x2237aac: xor    esi,esi
    0x2237aae: mov    rdi,r15
    0x2237ab1: call   QWORD PTR [rax+0xf8]
    0x2237ab7: mov    rdi,r14
    0x2237aba: mov    esi,eax
    0x2237abc: call   1e67ac0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::AtRow(int) const@plt>
    0x2237ac1: test   rax,rax
    0x2237ac4: je     2237ad1
    0x2237ac6: mov    rdi,QWORD PTR [rbx]
    0x2237ac9: mov    rsi,rax
    0x2237acc: call   1fb5490 <GameCore::Definition::GreatPersonClassPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass*, GameCore::Definition::PseudoYield const*)@plt>
    0x2237ad1: mov    rax,QWORD PTR [r15]
    0x2237ad4: mov    rdi,r15
    0x2237ad7: call   QWORD PTR [rax+0x38]
    0x2237ada: add    rbx,0x8
    0x2237ade: cmp    r12,rbx
    0x2237ae1: jne    2237a80
    0x2237ae3: mov    rdi,r15
    0x2237ae6: pop    rbx
    0x2237ae7: pop    r12
    0x2237ae9: pop    r13
    0x2237aeb: pop    r14
    0x2237aed: pop    r15
    0x2237aef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2237af4: pop    rbx
    0x2237af5: pop    r12
    0x2237af7: pop    r13
    0x2237af9: pop    r14
    0x2237afb: pop    r15
    0x2237afd: ret
    0x2237afe: jmp    2237b02
    0x2237b00: jmp    2237b02
    0x2237b02: mov    rbx,rax
    0x2237b05: mov    rdi,r15
    0x2237b08: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2237b0d: mov    rdi,rbx
    0x2237b10: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2237a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder>
// XP2 pending 0x2237b20
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2237b20: push   r15
    0x2237b22: push   r14
    0x2237b24: push   r13
    0x2237b26: push   r12
    0x2237b28: push   rbx
    0x2237b29: mov    r14,rdx
    0x2237b2c: mov    r12,rsi
    0x2237b2f: mov    rbx,rdi
    0x2237b32: mov    rax,QWORD PTR [rbx]
    0x2237b35: mov    r15,QWORD PTR [rax+0x18]
    0x2237b39: call   1e9beb0 <GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x2237b3e: mov    edx,0xffffffff
    0x2237b43: mov    rdi,rbx
    0x2237b46: mov    rsi,rax
    0x2237b49: call   r15
    0x2237b4c: mov    r15,rax
    0x2237b4f: test   r15,r15
    0x2237b52: je     2237bf4
    0x2237b58: mov    rdi,r12
    0x2237b5b: call   1e8ded0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin()@plt>
    0x2237b60: mov    rbx,rax
    0x2237b63: mov    rdi,r12
    0x2237b66: call   1e8cfb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end()@plt>
    0x2237b6b: mov    r12,rax
    0x2237b6e: cmp    rbx,r12
    0x2237b71: je     2237be3
    0x2237b73: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2237b80: mov    rax,QWORD PTR [r15]
    0x2237b83: mov    r13,QWORD PTR [rax+0x68]
    0x2237b87: mov    rdi,QWORD PTR [rbx]
    0x2237b8a: call   1f13a30 <GameCore::Definition::GreatPersonClass::GetDatabaseRowId() const@plt>
    0x2237b8f: mov    esi,0x1
    0x2237b94: mov    rdi,r15
    0x2237b97: mov    edx,eax
    0x2237b99: call   r13
    0x2237b9c: mov    rax,QWORD PTR [r15]
    0x2237b9f: mov    rdi,r15
    0x2237ba2: call   QWORD PTR [rax+0x20]
    0x2237ba5: test   al,al
    0x2237ba7: je     2237bd1
    0x2237ba9: mov    rax,QWORD PTR [r15]
    0x2237bac: xor    esi,esi
    0x2237bae: mov    rdi,r15
    0x2237bb1: call   QWORD PTR [rax+0xf8]
    0x2237bb7: mov    rdi,r14
    0x2237bba: mov    esi,eax
    0x2237bbc: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2237bc1: test   rax,rax
    0x2237bc4: je     2237bd1
    0x2237bc6: mov    rdi,QWORD PTR [rbx]
    0x2237bc9: mov    rsi,rax
    0x2237bcc: call   1ed1760 <GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass*, GameCore::Definition::Unit const*)@plt>
    0x2237bd1: mov    rax,QWORD PTR [r15]
    0x2237bd4: mov    rdi,r15
    0x2237bd7: call   QWORD PTR [rax+0x38]
    0x2237bda: add    rbx,0x8
    0x2237bde: cmp    r12,rbx
    0x2237be1: jne    2237b80
    0x2237be3: mov    rdi,r15
    0x2237be6: pop    rbx
    0x2237be7: pop    r12
    0x2237be9: pop    r13
    0x2237beb: pop    r14
    0x2237bed: pop    r15
    0x2237bef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2237bf4: pop    rbx
    0x2237bf5: pop    r12
    0x2237bf7: pop    r13
    0x2237bf9: pop    r14
    0x2237bfb: pop    r15
    0x2237bfd: ret
    0x2237bfe: jmp    2237c02
    0x2237c00: jmp    2237c02
    0x2237c02: mov    rbx,rax
    0x2237c05: mov    rdi,r15
    0x2237c08: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2237c0d: mov    rdi,rbx
    0x2237c10: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2237b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder>
// XP2 pending 0x2238130
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & referencedDefinitions) {
    /* XP2 assembly
    0x2238130: push   r15
    0x2238132: push   r14
    0x2238134: push   r13
    0x2238136: push   r12
    0x2238138: push   rbx
    0x2238139: mov    r14,rdx
    0x223813c: mov    r12,rsi
    0x223813f: mov    rbx,rdi
    0x2238142: mov    rax,QWORD PTR [rbx]
    0x2238145: mov    r15,QWORD PTR [rax+0x18]
    0x2238149: call   1e7ffb0 <GameCore::Definition::GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x223814e: mov    edx,0xffffffff
    0x2238153: mov    rdi,rbx
    0x2238156: mov    rsi,rax
    0x2238159: call   r15
    0x223815c: mov    r15,rax
    0x223815f: test   r15,r15
    0x2238162: je     2238204
    0x2238168: mov    rdi,r12
    0x223816b: call   1e2d3d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::begin()@plt>
    0x2238170: mov    rbx,rax
    0x2238173: mov    rdi,r12
    0x2238176: call   1f76d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::end()@plt>
    0x223817b: mov    r12,rax
    0x223817e: cmp    rbx,r12
    0x2238181: je     22381f3
    0x2238183: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2238190: mov    rax,QWORD PTR [r15]
    0x2238193: mov    r13,QWORD PTR [rax+0x68]
    0x2238197: mov    rdi,QWORD PTR [rbx]
    0x223819a: call   1f4f810 <GameCore::Definition::GreatPersonIndividual::GetDatabaseRowId() const@plt>
    0x223819f: mov    esi,0x1
    0x22381a4: mov    rdi,r15
    0x22381a7: mov    edx,eax
    0x22381a9: call   r13
    0x22381ac: mov    rax,QWORD PTR [r15]
    0x22381af: mov    rdi,r15
    0x22381b2: call   QWORD PTR [rax+0x20]
    0x22381b5: test   al,al
    0x22381b7: je     22381e1
    0x22381b9: mov    rax,QWORD PTR [r15]
    0x22381bc: xor    esi,esi
    0x22381be: mov    rdi,r15
    0x22381c1: call   QWORD PTR [rax+0xf8]
    0x22381c7: mov    rdi,r14
    0x22381ca: mov    esi,eax
    0x22381cc: call   1f15750 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::AtRow(int) const@plt>
    0x22381d1: test   rax,rax
    0x22381d4: je     22381e1
    0x22381d6: mov    rdi,QWORD PTR [rbx]
    0x22381d9: mov    rsi,rax
    0x22381dc: call   1fb7280 <GameCore::Definition::GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual*, GameCore::Definition::GreatWorkObjectType const*)@plt>
    0x22381e1: mov    rax,QWORD PTR [r15]
    0x22381e4: mov    rdi,r15
    0x22381e7: call   QWORD PTR [rax+0x38]
    0x22381ea: add    rbx,0x8
    0x22381ee: cmp    r12,rbx
    0x22381f1: jne    2238190
    0x22381f3: mov    rdi,r15
    0x22381f6: pop    rbx
    0x22381f7: pop    r12
    0x22381f9: pop    r13
    0x22381fb: pop    r14
    0x22381fd: pop    r15
    0x22381ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238204: pop    rbx
    0x2238205: pop    r12
    0x2238207: pop    r13
    0x2238209: pop    r14
    0x223820b: pop    r15
    0x223820d: ret
    0x223820e: jmp    2238212
    0x2238210: jmp    2238212
    0x2238212: mov    rbx,rax
    0x2238215: mov    rdi,r15
    0x2238218: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223821d: mov    rdi,rbx
    0x2238220: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2238130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder>
// XP2 pending 0x2238230
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2238230: push   r15
    0x2238232: push   r14
    0x2238234: push   r13
    0x2238236: push   r12
    0x2238238: push   rbx
    0x2238239: mov    r14,rdx
    0x223823c: mov    r12,rsi
    0x223823f: mov    rbx,rdi
    0x2238242: mov    rax,QWORD PTR [rbx]
    0x2238245: mov    r15,QWORD PTR [rax+0x18]
    0x2238249: call   1f1e3d0 <GameCore::Definition::GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x223824e: mov    edx,0xffffffff
    0x2238253: mov    rdi,rbx
    0x2238256: mov    rsi,rax
    0x2238259: call   r15
    0x223825c: mov    r15,rax
    0x223825f: test   r15,r15
    0x2238262: je     2238304
    0x2238268: mov    rdi,r12
    0x223826b: call   1e2d3d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::begin()@plt>
    0x2238270: mov    rbx,rax
    0x2238273: mov    rdi,r12
    0x2238276: call   1f76d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::end()@plt>
    0x223827b: mov    r12,rax
    0x223827e: cmp    rbx,r12
    0x2238281: je     22382f3
    0x2238283: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2238290: mov    rax,QWORD PTR [r15]
    0x2238293: mov    r13,QWORD PTR [rax+0x68]
    0x2238297: mov    rdi,QWORD PTR [rbx]
    0x223829a: call   1f4f810 <GameCore::Definition::GreatPersonIndividual::GetDatabaseRowId() const@plt>
    0x223829f: mov    esi,0x1
    0x22382a4: mov    rdi,r15
    0x22382a7: mov    edx,eax
    0x22382a9: call   r13
    0x22382ac: mov    rax,QWORD PTR [r15]
    0x22382af: mov    rdi,r15
    0x22382b2: call   QWORD PTR [rax+0x20]
    0x22382b5: test   al,al
    0x22382b7: je     22382e1
    0x22382b9: mov    rax,QWORD PTR [r15]
    0x22382bc: xor    esi,esi
    0x22382be: mov    rdi,r15
    0x22382c1: call   QWORD PTR [rax+0xf8]
    0x22382c7: mov    rdi,r14
    0x22382ca: mov    esi,eax
    0x22382cc: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x22382d1: test   rax,rax
    0x22382d4: je     22382e1
    0x22382d6: mov    rdi,QWORD PTR [rbx]
    0x22382d9: mov    rsi,rax
    0x22382dc: call   1e09c70 <GameCore::Definition::GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual*, GameCore::Definition::District const*)@plt>
    0x22382e1: mov    rax,QWORD PTR [r15]
    0x22382e4: mov    rdi,r15
    0x22382e7: call   QWORD PTR [rax+0x38]
    0x22382ea: add    rbx,0x8
    0x22382ee: cmp    r12,rbx
    0x22382f1: jne    2238290
    0x22382f3: mov    rdi,r15
    0x22382f6: pop    rbx
    0x22382f7: pop    r12
    0x22382f9: pop    r13
    0x22382fb: pop    r14
    0x22382fd: pop    r15
    0x22382ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238304: pop    rbx
    0x2238305: pop    r12
    0x2238307: pop    r13
    0x2238309: pop    r14
    0x223830b: pop    r15
    0x223830d: ret
    0x223830e: jmp    2238312
    0x2238310: jmp    2238312
    0x2238312: mov    rbx,rax
    0x2238315: mov    rdi,r15
    0x2238318: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223831d: mov    rdi,rbx
    0x2238320: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2238230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder>
// XP2 pending 0x2238330
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2238330: push   r15
    0x2238332: push   r14
    0x2238334: push   r13
    0x2238336: push   r12
    0x2238338: push   rbx
    0x2238339: mov    r14,rdx
    0x223833c: mov    r12,rsi
    0x223833f: mov    rbx,rdi
    0x2238342: mov    rax,QWORD PTR [rbx]
    0x2238345: mov    r15,QWORD PTR [rax+0x18]
    0x2238349: call   1f3ec60 <GameCore::Definition::GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x223834e: mov    edx,0xffffffff
    0x2238353: mov    rdi,rbx
    0x2238356: mov    rsi,rax
    0x2238359: call   r15
    0x223835c: mov    r15,rax
    0x223835f: test   r15,r15
    0x2238362: je     2238404
    0x2238368: mov    rdi,r12
    0x223836b: call   1e2d3d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::begin()@plt>
    0x2238370: mov    rbx,rax
    0x2238373: mov    rdi,r12
    0x2238376: call   1f76d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::end()@plt>
    0x223837b: mov    r12,rax
    0x223837e: cmp    rbx,r12
    0x2238381: je     22383f3
    0x2238383: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2238390: mov    rax,QWORD PTR [r15]
    0x2238393: mov    r13,QWORD PTR [rax+0x68]
    0x2238397: mov    rdi,QWORD PTR [rbx]
    0x223839a: call   1f4f810 <GameCore::Definition::GreatPersonIndividual::GetDatabaseRowId() const@plt>
    0x223839f: mov    esi,0x1
    0x22383a4: mov    rdi,r15
    0x22383a7: mov    edx,eax
    0x22383a9: call   r13
    0x22383ac: mov    rax,QWORD PTR [r15]
    0x22383af: mov    rdi,r15
    0x22383b2: call   QWORD PTR [rax+0x20]
    0x22383b5: test   al,al
    0x22383b7: je     22383e1
    0x22383b9: mov    rax,QWORD PTR [r15]
    0x22383bc: xor    esi,esi
    0x22383be: mov    rdi,r15
    0x22383c1: call   QWORD PTR [rax+0xf8]
    0x22383c7: mov    rdi,r14
    0x22383ca: mov    esi,eax
    0x22383cc: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x22383d1: test   rax,rax
    0x22383d4: je     22383e1
    0x22383d6: mov    rdi,QWORD PTR [rbx]
    0x22383d9: mov    rsi,rax
    0x22383dc: call   1f912a0 <GameCore::Definition::GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual*, GameCore::Definition::Building const*)@plt>
    0x22383e1: mov    rax,QWORD PTR [r15]
    0x22383e4: mov    rdi,r15
    0x22383e7: call   QWORD PTR [rax+0x38]
    0x22383ea: add    rbx,0x8
    0x22383ee: cmp    r12,rbx
    0x22383f1: jne    2238390
    0x22383f3: mov    rdi,r15
    0x22383f6: pop    rbx
    0x22383f7: pop    r12
    0x22383f9: pop    r13
    0x22383fb: pop    r14
    0x22383fd: pop    r15
    0x22383ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238404: pop    rbx
    0x2238405: pop    r12
    0x2238407: pop    r13
    0x2238409: pop    r14
    0x223840b: pop    r15
    0x223840d: ret
    0x223840e: jmp    2238412
    0x2238410: jmp    2238412
    0x2238412: mov    rbx,rax
    0x2238415: mov    rdi,r15
    0x2238418: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223841d: mov    rdi,rbx
    0x2238420: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2238330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder>
// XP2 pending 0x2238430
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x2238430: push   r15
    0x2238432: push   r14
    0x2238434: push   r13
    0x2238436: push   r12
    0x2238438: push   rbx
    0x2238439: mov    r14,rdx
    0x223843c: mov    r12,rsi
    0x223843f: mov    rbx,rdi
    0x2238442: mov    rax,QWORD PTR [rbx]
    0x2238445: mov    r15,QWORD PTR [rax+0x18]
    0x2238449: call   1e12cf0 <GameCore::Definition::GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x223844e: mov    edx,0xffffffff
    0x2238453: mov    rdi,rbx
    0x2238456: mov    rsi,rax
    0x2238459: call   r15
    0x223845c: mov    r15,rax
    0x223845f: test   r15,r15
    0x2238462: je     2238504
    0x2238468: mov    rdi,r12
    0x223846b: call   1e2d3d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::begin()@plt>
    0x2238470: mov    rbx,rax
    0x2238473: mov    rdi,r12
    0x2238476: call   1f76d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::end()@plt>
    0x223847b: mov    r12,rax
    0x223847e: cmp    rbx,r12
    0x2238481: je     22384f3
    0x2238483: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2238490: mov    rax,QWORD PTR [r15]
    0x2238493: mov    r13,QWORD PTR [rax+0x68]
    0x2238497: mov    rdi,QWORD PTR [rbx]
    0x223849a: call   1f4f810 <GameCore::Definition::GreatPersonIndividual::GetDatabaseRowId() const@plt>
    0x223849f: mov    esi,0x1
    0x22384a4: mov    rdi,r15
    0x22384a7: mov    edx,eax
    0x22384a9: call   r13
    0x22384ac: mov    rax,QWORD PTR [r15]
    0x22384af: mov    rdi,r15
    0x22384b2: call   QWORD PTR [rax+0x20]
    0x22384b5: test   al,al
    0x22384b7: je     22384e1
    0x22384b9: mov    rax,QWORD PTR [r15]
    0x22384bc: xor    esi,esi
    0x22384be: mov    rdi,r15
    0x22384c1: call   QWORD PTR [rax+0xf8]
    0x22384c7: mov    rdi,r14
    0x22384ca: mov    esi,eax
    0x22384cc: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x22384d1: test   rax,rax
    0x22384d4: je     22384e1
    0x22384d6: mov    rdi,QWORD PTR [rbx]
    0x22384d9: mov    rsi,rax
    0x22384dc: call   1eea7b0 <GameCore::Definition::GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual*, GameCore::Definition::Feature const*)@plt>
    0x22384e1: mov    rax,QWORD PTR [r15]
    0x22384e4: mov    rdi,r15
    0x22384e7: call   QWORD PTR [rax+0x38]
    0x22384ea: add    rbx,0x8
    0x22384ee: cmp    r12,rbx
    0x22384f1: jne    2238490
    0x22384f3: mov    rdi,r15
    0x22384f6: pop    rbx
    0x22384f7: pop    r12
    0x22384f9: pop    r13
    0x22384fb: pop    r14
    0x22384fd: pop    r15
    0x22384ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238504: pop    rbx
    0x2238505: pop    r12
    0x2238507: pop    r13
    0x2238509: pop    r14
    0x223850b: pop    r15
    0x223850d: ret
    0x223850e: jmp    2238512
    0x2238510: jmp    2238512
    0x2238512: mov    rbx,rax
    0x2238515: mov    rdi,r15
    0x2238518: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223851d: mov    rdi,rbx
    0x2238520: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2238430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualEraReferencePropertyBuilder>
// XP2 pending 0x2238530
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x2238530: push   r15
    0x2238532: push   r14
    0x2238534: push   r13
    0x2238536: push   r12
    0x2238538: push   rbx
    0x2238539: mov    r14,rdx
    0x223853c: mov    r12,rsi
    0x223853f: mov    rbx,rdi
    0x2238542: mov    rax,QWORD PTR [rbx]
    0x2238545: mov    r15,QWORD PTR [rax+0x18]
    0x2238549: call   1f923f0 <GameCore::Definition::GreatPersonIndividualEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x223854e: mov    edx,0xffffffff
    0x2238553: mov    rdi,rbx
    0x2238556: mov    rsi,rax
    0x2238559: call   r15
    0x223855c: mov    r15,rax
    0x223855f: test   r15,r15
    0x2238562: je     2238604
    0x2238568: mov    rdi,r12
    0x223856b: call   1e2d3d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::begin()@plt>
    0x2238570: mov    rbx,rax
    0x2238573: mov    rdi,r12
    0x2238576: call   1f76d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::end()@plt>
    0x223857b: mov    r12,rax
    0x223857e: cmp    rbx,r12
    0x2238581: je     22385f3
    0x2238583: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2238590: mov    rax,QWORD PTR [r15]
    0x2238593: mov    r13,QWORD PTR [rax+0x68]
    0x2238597: mov    rdi,QWORD PTR [rbx]
    0x223859a: call   1f4f810 <GameCore::Definition::GreatPersonIndividual::GetDatabaseRowId() const@plt>
    0x223859f: mov    esi,0x1
    0x22385a4: mov    rdi,r15
    0x22385a7: mov    edx,eax
    0x22385a9: call   r13
    0x22385ac: mov    rax,QWORD PTR [r15]
    0x22385af: mov    rdi,r15
    0x22385b2: call   QWORD PTR [rax+0x20]
    0x22385b5: test   al,al
    0x22385b7: je     22385e1
    0x22385b9: mov    rax,QWORD PTR [r15]
    0x22385bc: xor    esi,esi
    0x22385be: mov    rdi,r15
    0x22385c1: call   QWORD PTR [rax+0xf8]
    0x22385c7: mov    rdi,r14
    0x22385ca: mov    esi,eax
    0x22385cc: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x22385d1: test   rax,rax
    0x22385d4: je     22385e1
    0x22385d6: mov    rdi,QWORD PTR [rbx]
    0x22385d9: mov    rsi,rax
    0x22385dc: call   1e90570 <GameCore::Definition::GreatPersonIndividualEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual*, GameCore::Definition::Era const*)@plt>
    0x22385e1: mov    rax,QWORD PTR [r15]
    0x22385e4: mov    rdi,r15
    0x22385e7: call   QWORD PTR [rax+0x38]
    0x22385ea: add    rbx,0x8
    0x22385ee: cmp    r12,rbx
    0x22385f1: jne    2238590
    0x22385f3: mov    rdi,r15
    0x22385f6: pop    rbx
    0x22385f7: pop    r12
    0x22385f9: pop    r13
    0x22385fb: pop    r14
    0x22385fd: pop    r15
    0x22385ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238604: pop    rbx
    0x2238605: pop    r12
    0x2238607: pop    r13
    0x2238609: pop    r14
    0x223860b: pop    r15
    0x223860d: ret
    0x223860e: jmp    2238612
    0x2238610: jmp    2238612
    0x2238612: mov    rbx,rax
    0x2238615: mov    rdi,r15
    0x2238618: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223861d: mov    rdi,rbx
    0x2238620: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2238530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualGreatPersonClassReferencePropertyBuilder>
// XP2 pending 0x2238630
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualGreatPersonClassReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & referencedDefinitions) {
    /* XP2 assembly
    0x2238630: push   r15
    0x2238632: push   r14
    0x2238634: push   r13
    0x2238636: push   r12
    0x2238638: push   rbx
    0x2238639: mov    r14,rdx
    0x223863c: mov    r12,rsi
    0x223863f: mov    rbx,rdi
    0x2238642: mov    rax,QWORD PTR [rbx]
    0x2238645: mov    r15,QWORD PTR [rax+0x18]
    0x2238649: call   1ef04c0 <GameCore::Definition::GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::GetPropertySql()@plt>
    0x223864e: mov    edx,0xffffffff
    0x2238653: mov    rdi,rbx
    0x2238656: mov    rsi,rax
    0x2238659: call   r15
    0x223865c: mov    r15,rax
    0x223865f: test   r15,r15
    0x2238662: je     2238704
    0x2238668: mov    rdi,r12
    0x223866b: call   1e2d3d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::begin()@plt>
    0x2238670: mov    rbx,rax
    0x2238673: mov    rdi,r12
    0x2238676: call   1f76d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::end()@plt>
    0x223867b: mov    r12,rax
    0x223867e: cmp    rbx,r12
    0x2238681: je     22386f3
    0x2238683: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2238690: mov    rax,QWORD PTR [r15]
    0x2238693: mov    r13,QWORD PTR [rax+0x68]
    0x2238697: mov    rdi,QWORD PTR [rbx]
    0x223869a: call   1f4f810 <GameCore::Definition::GreatPersonIndividual::GetDatabaseRowId() const@plt>
    0x223869f: mov    esi,0x1
    0x22386a4: mov    rdi,r15
    0x22386a7: mov    edx,eax
    0x22386a9: call   r13
    0x22386ac: mov    rax,QWORD PTR [r15]
    0x22386af: mov    rdi,r15
    0x22386b2: call   QWORD PTR [rax+0x20]
    0x22386b5: test   al,al
    0x22386b7: je     22386e1
    0x22386b9: mov    rax,QWORD PTR [r15]
    0x22386bc: xor    esi,esi
    0x22386be: mov    rdi,r15
    0x22386c1: call   QWORD PTR [rax+0xf8]
    0x22386c7: mov    rdi,r14
    0x22386ca: mov    esi,eax
    0x22386cc: call   1f99be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::AtRow(int) const@plt>
    0x22386d1: test   rax,rax
    0x22386d4: je     22386e1
    0x22386d6: mov    rdi,QWORD PTR [rbx]
    0x22386d9: mov    rsi,rax
    0x22386dc: call   1ec7970 <GameCore::Definition::GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual*, GameCore::Definition::GreatPersonClass const*)@plt>
    0x22386e1: mov    rax,QWORD PTR [r15]
    0x22386e4: mov    rdi,r15
    0x22386e7: call   QWORD PTR [rax+0x38]
    0x22386ea: add    rbx,0x8
    0x22386ee: cmp    r12,rbx
    0x22386f1: jne    2238690
    0x22386f3: mov    rdi,r15
    0x22386f6: pop    rbx
    0x22386f7: pop    r12
    0x22386f9: pop    r13
    0x22386fb: pop    r14
    0x22386fd: pop    r15
    0x22386ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238704: pop    rbx
    0x2238705: pop    r12
    0x2238707: pop    r13
    0x2238709: pop    r14
    0x223870b: pop    r15
    0x223870d: ret
    0x223870e: jmp    2238712
    0x2238710: jmp    2238712
    0x2238712: mov    rbx,rax
    0x2238715: mov    rdi,r15
    0x2238718: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223871d: mov    rdi,rbx
    0x2238720: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2238630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkEraReferencePropertyBuilder>
// XP2 pending 0x2238af0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x2238af0: push   r15
    0x2238af2: push   r14
    0x2238af4: push   r13
    0x2238af6: push   r12
    0x2238af8: push   rbx
    0x2238af9: mov    r14,rdx
    0x2238afc: mov    r12,rsi
    0x2238aff: mov    rbx,rdi
    0x2238b02: mov    rax,QWORD PTR [rbx]
    0x2238b05: mov    r15,QWORD PTR [rax+0x18]
    0x2238b09: call   1e42c00 <GameCore::Definition::GreatWorkEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x2238b0e: mov    edx,0xffffffff
    0x2238b13: mov    rdi,rbx
    0x2238b16: mov    rsi,rax
    0x2238b19: call   r15
    0x2238b1c: mov    r15,rax
    0x2238b1f: test   r15,r15
    0x2238b22: je     2238bc4
    0x2238b28: mov    rdi,r12
    0x2238b2b: call   1f1e1e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::begin()@plt>
    0x2238b30: mov    rbx,rax
    0x2238b33: mov    rdi,r12
    0x2238b36: call   1f14010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::end()@plt>
    0x2238b3b: mov    r12,rax
    0x2238b3e: cmp    rbx,r12
    0x2238b41: je     2238bb3
    0x2238b43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2238b50: mov    rax,QWORD PTR [r15]
    0x2238b53: mov    r13,QWORD PTR [rax+0x68]
    0x2238b57: mov    rdi,QWORD PTR [rbx]
    0x2238b5a: call   1eff7f0 <GameCore::Definition::GreatWork::GetDatabaseRowId() const@plt>
    0x2238b5f: mov    esi,0x1
    0x2238b64: mov    rdi,r15
    0x2238b67: mov    edx,eax
    0x2238b69: call   r13
    0x2238b6c: mov    rax,QWORD PTR [r15]
    0x2238b6f: mov    rdi,r15
    0x2238b72: call   QWORD PTR [rax+0x20]
    0x2238b75: test   al,al
    0x2238b77: je     2238ba1
    0x2238b79: mov    rax,QWORD PTR [r15]
    0x2238b7c: xor    esi,esi
    0x2238b7e: mov    rdi,r15
    0x2238b81: call   QWORD PTR [rax+0xf8]
    0x2238b87: mov    rdi,r14
    0x2238b8a: mov    esi,eax
    0x2238b8c: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x2238b91: test   rax,rax
    0x2238b94: je     2238ba1
    0x2238b96: mov    rdi,QWORD PTR [rbx]
    0x2238b99: mov    rsi,rax
    0x2238b9c: call   1e3d450 <GameCore::Definition::GreatWorkEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork*, GameCore::Definition::Era const*)@plt>
    0x2238ba1: mov    rax,QWORD PTR [r15]
    0x2238ba4: mov    rdi,r15
    0x2238ba7: call   QWORD PTR [rax+0x38]
    0x2238baa: add    rbx,0x8
    0x2238bae: cmp    r12,rbx
    0x2238bb1: jne    2238b50
    0x2238bb3: mov    rdi,r15
    0x2238bb6: pop    rbx
    0x2238bb7: pop    r12
    0x2238bb9: pop    r13
    0x2238bbb: pop    r14
    0x2238bbd: pop    r15
    0x2238bbf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238bc4: pop    rbx
    0x2238bc5: pop    r12
    0x2238bc7: pop    r13
    0x2238bc9: pop    r14
    0x2238bcb: pop    r15
    0x2238bcd: ret
    0x2238bce: jmp    2238bd2
    0x2238bd0: jmp    2238bd2
    0x2238bd2: mov    rbx,rax
    0x2238bd5: mov    rdi,r15
    0x2238bd8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238bdd: mov    rdi,rbx
    0x2238be0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2238af0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkGreatPersonReferencePropertyBuilder>
// XP2 pending 0x2238bf0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkGreatPersonReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & referencedDefinitions) {
    /* XP2 assembly
    0x2238bf0: push   r15
    0x2238bf2: push   r14
    0x2238bf4: push   r13
    0x2238bf6: push   r12
    0x2238bf8: push   rbx
    0x2238bf9: mov    r14,rdx
    0x2238bfc: mov    r12,rsi
    0x2238bff: mov    rbx,rdi
    0x2238c02: mov    rax,QWORD PTR [rbx]
    0x2238c05: mov    r15,QWORD PTR [rax+0x18]
    0x2238c09: call   1fa98e0 <GameCore::Definition::GreatWorkGreatPersonReferencePropertyBuilder::GetPropertySql()@plt>
    0x2238c0e: mov    edx,0xffffffff
    0x2238c13: mov    rdi,rbx
    0x2238c16: mov    rsi,rax
    0x2238c19: call   r15
    0x2238c1c: mov    r15,rax
    0x2238c1f: test   r15,r15
    0x2238c22: je     2238cc4
    0x2238c28: mov    rdi,r12
    0x2238c2b: call   1f1e1e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::begin()@plt>
    0x2238c30: mov    rbx,rax
    0x2238c33: mov    rdi,r12
    0x2238c36: call   1f14010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::end()@plt>
    0x2238c3b: mov    r12,rax
    0x2238c3e: cmp    rbx,r12
    0x2238c41: je     2238cb3
    0x2238c43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2238c50: mov    rax,QWORD PTR [r15]
    0x2238c53: mov    r13,QWORD PTR [rax+0x68]
    0x2238c57: mov    rdi,QWORD PTR [rbx]
    0x2238c5a: call   1eff7f0 <GameCore::Definition::GreatWork::GetDatabaseRowId() const@plt>
    0x2238c5f: mov    esi,0x1
    0x2238c64: mov    rdi,r15
    0x2238c67: mov    edx,eax
    0x2238c69: call   r13
    0x2238c6c: mov    rax,QWORD PTR [r15]
    0x2238c6f: mov    rdi,r15
    0x2238c72: call   QWORD PTR [rax+0x20]
    0x2238c75: test   al,al
    0x2238c77: je     2238ca1
    0x2238c79: mov    rax,QWORD PTR [r15]
    0x2238c7c: xor    esi,esi
    0x2238c7e: mov    rdi,r15
    0x2238c81: call   QWORD PTR [rax+0xf8]
    0x2238c87: mov    rdi,r14
    0x2238c8a: mov    esi,eax
    0x2238c8c: call   1f74840 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::AtRow(int) const@plt>
    0x2238c91: test   rax,rax
    0x2238c94: je     2238ca1
    0x2238c96: mov    rdi,QWORD PTR [rbx]
    0x2238c99: mov    rsi,rax
    0x2238c9c: call   1f34c90 <GameCore::Definition::GreatWorkGreatPersonReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork*, GameCore::Definition::GreatPersonIndividual const*)@plt>
    0x2238ca1: mov    rax,QWORD PTR [r15]
    0x2238ca4: mov    rdi,r15
    0x2238ca7: call   QWORD PTR [rax+0x38]
    0x2238caa: add    rbx,0x8
    0x2238cae: cmp    r12,rbx
    0x2238cb1: jne    2238c50
    0x2238cb3: mov    rdi,r15
    0x2238cb6: pop    rbx
    0x2238cb7: pop    r12
    0x2238cb9: pop    r13
    0x2238cbb: pop    r14
    0x2238cbd: pop    r15
    0x2238cbf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238cc4: pop    rbx
    0x2238cc5: pop    r12
    0x2238cc7: pop    r13
    0x2238cc9: pop    r14
    0x2238ccb: pop    r15
    0x2238ccd: ret
    0x2238cce: jmp    2238cd2
    0x2238cd0: jmp    2238cd2
    0x2238cd2: mov    rbx,rax
    0x2238cd5: mov    rdi,r15
    0x2238cd8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238cdd: mov    rdi,rbx
    0x2238ce0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2238bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkGreatWorkObjectReferencePropertyBuilder>
// XP2 pending 0x2238cf0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkGreatWorkObjectReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & referencedDefinitions) {
    /* XP2 assembly
    0x2238cf0: push   r15
    0x2238cf2: push   r14
    0x2238cf4: push   r13
    0x2238cf6: push   r12
    0x2238cf8: push   rbx
    0x2238cf9: mov    r14,rdx
    0x2238cfc: mov    r12,rsi
    0x2238cff: mov    rbx,rdi
    0x2238d02: mov    rax,QWORD PTR [rbx]
    0x2238d05: mov    r15,QWORD PTR [rax+0x18]
    0x2238d09: call   1f79df0 <GameCore::Definition::GreatWorkGreatWorkObjectReferencePropertyBuilder::GetPropertySql()@plt>
    0x2238d0e: mov    edx,0xffffffff
    0x2238d13: mov    rdi,rbx
    0x2238d16: mov    rsi,rax
    0x2238d19: call   r15
    0x2238d1c: mov    r15,rax
    0x2238d1f: test   r15,r15
    0x2238d22: je     2238dc4
    0x2238d28: mov    rdi,r12
    0x2238d2b: call   1f1e1e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::begin()@plt>
    0x2238d30: mov    rbx,rax
    0x2238d33: mov    rdi,r12
    0x2238d36: call   1f14010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::end()@plt>
    0x2238d3b: mov    r12,rax
    0x2238d3e: cmp    rbx,r12
    0x2238d41: je     2238db3
    0x2238d43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2238d50: mov    rax,QWORD PTR [r15]
    0x2238d53: mov    r13,QWORD PTR [rax+0x68]
    0x2238d57: mov    rdi,QWORD PTR [rbx]
    0x2238d5a: call   1eff7f0 <GameCore::Definition::GreatWork::GetDatabaseRowId() const@plt>
    0x2238d5f: mov    esi,0x1
    0x2238d64: mov    rdi,r15
    0x2238d67: mov    edx,eax
    0x2238d69: call   r13
    0x2238d6c: mov    rax,QWORD PTR [r15]
    0x2238d6f: mov    rdi,r15
    0x2238d72: call   QWORD PTR [rax+0x20]
    0x2238d75: test   al,al
    0x2238d77: je     2238da1
    0x2238d79: mov    rax,QWORD PTR [r15]
    0x2238d7c: xor    esi,esi
    0x2238d7e: mov    rdi,r15
    0x2238d81: call   QWORD PTR [rax+0xf8]
    0x2238d87: mov    rdi,r14
    0x2238d8a: mov    esi,eax
    0x2238d8c: call   1f15750 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::AtRow(int) const@plt>
    0x2238d91: test   rax,rax
    0x2238d94: je     2238da1
    0x2238d96: mov    rdi,QWORD PTR [rbx]
    0x2238d99: mov    rsi,rax
    0x2238d9c: call   1ecf5f0 <GameCore::Definition::GreatWorkGreatWorkObjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork*, GameCore::Definition::GreatWorkObjectType const*)@plt>
    0x2238da1: mov    rax,QWORD PTR [r15]
    0x2238da4: mov    rdi,r15
    0x2238da7: call   QWORD PTR [rax+0x38]
    0x2238daa: add    rbx,0x8
    0x2238dae: cmp    r12,rbx
    0x2238db1: jne    2238d50
    0x2238db3: mov    rdi,r15
    0x2238db6: pop    rbx
    0x2238db7: pop    r12
    0x2238db9: pop    r13
    0x2238dbb: pop    r14
    0x2238dbd: pop    r15
    0x2238dbf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238dc4: pop    rbx
    0x2238dc5: pop    r12
    0x2238dc7: pop    r13
    0x2238dc9: pop    r14
    0x2238dcb: pop    r15
    0x2238dcd: ret
    0x2238dce: jmp    2238dd2
    0x2238dd0: jmp    2238dd2
    0x2238dd2: mov    rbx,rax
    0x2238dd5: mov    rdi,r15
    0x2238dd8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2238ddd: mov    rdi,rbx
    0x2238de0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2238cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkObjectTypePseudoYieldReferencePropertyBuilder>
// XP2 pending 0x2239180
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkObjectTypePseudoYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & referencedDefinitions) {
    /* XP2 assembly
    0x2239180: push   r15
    0x2239182: push   r14
    0x2239184: push   r13
    0x2239186: push   r12
    0x2239188: push   rbx
    0x2239189: mov    r14,rdx
    0x223918c: mov    r12,rsi
    0x223918f: mov    rbx,rdi
    0x2239192: mov    rax,QWORD PTR [rbx]
    0x2239195: mov    r15,QWORD PTR [rax+0x18]
    0x2239199: call   1f51060 <GameCore::Definition::GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x223919e: mov    edx,0xffffffff
    0x22391a3: mov    rdi,rbx
    0x22391a6: mov    rsi,rax
    0x22391a9: call   r15
    0x22391ac: mov    r15,rax
    0x22391af: test   r15,r15
    0x22391b2: je     2239254
    0x22391b8: mov    rdi,r12
    0x22391bb: call   1e4d030 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::begin()@plt>
    0x22391c0: mov    rbx,rax
    0x22391c3: mov    rdi,r12
    0x22391c6: call   1e0af90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::end()@plt>
    0x22391cb: mov    r12,rax
    0x22391ce: cmp    rbx,r12
    0x22391d1: je     2239243
    0x22391d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22391e0: mov    rax,QWORD PTR [r15]
    0x22391e3: mov    r13,QWORD PTR [rax+0x68]
    0x22391e7: mov    rdi,QWORD PTR [rbx]
    0x22391ea: call   1e2b8d0 <GameCore::Definition::GreatWorkObjectType::GetDatabaseRowId() const@plt>
    0x22391ef: mov    esi,0x1
    0x22391f4: mov    rdi,r15
    0x22391f7: mov    edx,eax
    0x22391f9: call   r13
    0x22391fc: mov    rax,QWORD PTR [r15]
    0x22391ff: mov    rdi,r15
    0x2239202: call   QWORD PTR [rax+0x20]
    0x2239205: test   al,al
    0x2239207: je     2239231
    0x2239209: mov    rax,QWORD PTR [r15]
    0x223920c: xor    esi,esi
    0x223920e: mov    rdi,r15
    0x2239211: call   QWORD PTR [rax+0xf8]
    0x2239217: mov    rdi,r14
    0x223921a: mov    esi,eax
    0x223921c: call   1e67ac0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::AtRow(int) const@plt>
    0x2239221: test   rax,rax
    0x2239224: je     2239231
    0x2239226: mov    rdi,QWORD PTR [rbx]
    0x2239229: mov    rsi,rax
    0x223922c: call   1e53df0 <GameCore::Definition::GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWorkObjectType*, GameCore::Definition::PseudoYield const*)@plt>
    0x2239231: mov    rax,QWORD PTR [r15]
    0x2239234: mov    rdi,r15
    0x2239237: call   QWORD PTR [rax+0x38]
    0x223923a: add    rbx,0x8
    0x223923e: cmp    r12,rbx
    0x2239241: jne    22391e0
    0x2239243: mov    rdi,r15
    0x2239246: pop    rbx
    0x2239247: pop    r12
    0x2239249: pop    r13
    0x223924b: pop    r14
    0x223924d: pop    r15
    0x223924f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239254: pop    rbx
    0x2239255: pop    r12
    0x2239257: pop    r13
    0x2239259: pop    r14
    0x223925b: pop    r15
    0x223925d: ret
    0x223925e: jmp    2239262
    0x2239260: jmp    2239262
    0x2239262: mov    rbx,rax
    0x2239265: mov    rdi,r15
    0x2239268: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223926d: mov    rdi,rbx
    0x2239270: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2239180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_ValidSubTypeObjectReferencePropertyBuilder>
// XP2 pending 0x2239440
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_ValidSubTypeObjectReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & referencedDefinitions) {
    /* XP2 assembly
    0x2239440: push   r15
    0x2239442: push   r14
    0x2239444: push   r13
    0x2239446: push   r12
    0x2239448: push   rbx
    0x2239449: mov    r14,rdx
    0x223944c: mov    r12,rsi
    0x223944f: mov    rbx,rdi
    0x2239452: mov    rax,QWORD PTR [rbx]
    0x2239455: mov    r15,QWORD PTR [rax+0x18]
    0x2239459: call   1f11dc0 <GameCore::Definition::GreatWork_ValidSubTypeObjectReferencePropertyBuilder::GetPropertySql()@plt>
    0x223945e: mov    edx,0xffffffff
    0x2239463: mov    rdi,rbx
    0x2239466: mov    rsi,rax
    0x2239469: call   r15
    0x223946c: mov    r15,rax
    0x223946f: test   r15,r15
    0x2239472: je     2239514
    0x2239478: mov    rdi,r12
    0x223947b: call   1f060a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::begin()@plt>
    0x2239480: mov    rbx,rax
    0x2239483: mov    rdi,r12
    0x2239486: call   1e753c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::end()@plt>
    0x223948b: mov    r12,rax
    0x223948e: cmp    rbx,r12
    0x2239491: je     2239503
    0x2239493: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22394a0: mov    rax,QWORD PTR [r15]
    0x22394a3: mov    r13,QWORD PTR [rax+0x68]
    0x22394a7: mov    rdi,QWORD PTR [rbx]
    0x22394aa: call   1fa2fb0 <GameCore::Definition::GreatWork_ValidSubType::GetDatabaseRowId() const@plt>
    0x22394af: mov    esi,0x1
    0x22394b4: mov    rdi,r15
    0x22394b7: mov    edx,eax
    0x22394b9: call   r13
    0x22394bc: mov    rax,QWORD PTR [r15]
    0x22394bf: mov    rdi,r15
    0x22394c2: call   QWORD PTR [rax+0x20]
    0x22394c5: test   al,al
    0x22394c7: je     22394f1
    0x22394c9: mov    rax,QWORD PTR [r15]
    0x22394cc: xor    esi,esi
    0x22394ce: mov    rdi,r15
    0x22394d1: call   QWORD PTR [rax+0xf8]
    0x22394d7: mov    rdi,r14
    0x22394da: mov    esi,eax
    0x22394dc: call   1f15750 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::AtRow(int) const@plt>
    0x22394e1: test   rax,rax
    0x22394e4: je     22394f1
    0x22394e6: mov    rdi,QWORD PTR [rbx]
    0x22394e9: mov    rsi,rax
    0x22394ec: call   1f27290 <GameCore::Definition::GreatWork_ValidSubTypeObjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_ValidSubType*, GameCore::Definition::GreatWorkObjectType const*)@plt>
    0x22394f1: mov    rax,QWORD PTR [r15]
    0x22394f4: mov    rdi,r15
    0x22394f7: call   QWORD PTR [rax+0x38]
    0x22394fa: add    rbx,0x8
    0x22394fe: cmp    r12,rbx
    0x2239501: jne    22394a0
    0x2239503: mov    rdi,r15
    0x2239506: pop    rbx
    0x2239507: pop    r12
    0x2239509: pop    r13
    0x223950b: pop    r14
    0x223950d: pop    r15
    0x223950f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239514: pop    rbx
    0x2239515: pop    r12
    0x2239517: pop    r13
    0x2239519: pop    r14
    0x223951b: pop    r15
    0x223951d: ret
    0x223951e: jmp    2239522
    0x2239520: jmp    2239522
    0x2239522: mov    rbx,rax
    0x2239525: mov    rdi,r15
    0x2239528: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223952d: mov    rdi,rbx
    0x2239530: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2239440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_ValidSubTypeSlotReferencePropertyBuilder>
// XP2 pending 0x2239540
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_ValidSubTypeSlotReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> & referencedDefinitions) {
    /* XP2 assembly
    0x2239540: push   r15
    0x2239542: push   r14
    0x2239544: push   r13
    0x2239546: push   r12
    0x2239548: push   rbx
    0x2239549: mov    r14,rdx
    0x223954c: mov    r12,rsi
    0x223954f: mov    rbx,rdi
    0x2239552: mov    rax,QWORD PTR [rbx]
    0x2239555: mov    r15,QWORD PTR [rax+0x18]
    0x2239559: call   1f1f510 <GameCore::Definition::GreatWork_ValidSubTypeSlotReferencePropertyBuilder::GetPropertySql()@plt>
    0x223955e: mov    edx,0xffffffff
    0x2239563: mov    rdi,rbx
    0x2239566: mov    rsi,rax
    0x2239569: call   r15
    0x223956c: mov    r15,rax
    0x223956f: test   r15,r15
    0x2239572: je     2239614
    0x2239578: mov    rdi,r12
    0x223957b: call   1f060a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::begin()@plt>
    0x2239580: mov    rbx,rax
    0x2239583: mov    rdi,r12
    0x2239586: call   1e753c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::end()@plt>
    0x223958b: mov    r12,rax
    0x223958e: cmp    rbx,r12
    0x2239591: je     2239603
    0x2239593: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22395a0: mov    rax,QWORD PTR [r15]
    0x22395a3: mov    r13,QWORD PTR [rax+0x68]
    0x22395a7: mov    rdi,QWORD PTR [rbx]
    0x22395aa: call   1fa2fb0 <GameCore::Definition::GreatWork_ValidSubType::GetDatabaseRowId() const@plt>
    0x22395af: mov    esi,0x1
    0x22395b4: mov    rdi,r15
    0x22395b7: mov    edx,eax
    0x22395b9: call   r13
    0x22395bc: mov    rax,QWORD PTR [r15]
    0x22395bf: mov    rdi,r15
    0x22395c2: call   QWORD PTR [rax+0x20]
    0x22395c5: test   al,al
    0x22395c7: je     22395f1
    0x22395c9: mov    rax,QWORD PTR [r15]
    0x22395cc: xor    esi,esi
    0x22395ce: mov    rdi,r15
    0x22395d1: call   QWORD PTR [rax+0xf8]
    0x22395d7: mov    rdi,r14
    0x22395da: mov    esi,eax
    0x22395dc: call   1f9d100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::AtRow(int) const@plt>
    0x22395e1: test   rax,rax
    0x22395e4: je     22395f1
    0x22395e6: mov    rdi,QWORD PTR [rbx]
    0x22395e9: mov    rsi,rax
    0x22395ec: call   1fa5400 <GameCore::Definition::GreatWork_ValidSubTypeSlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_ValidSubType*, GameCore::Definition::GreatWorkSlotType const*)@plt>
    0x22395f1: mov    rax,QWORD PTR [r15]
    0x22395f4: mov    rdi,r15
    0x22395f7: call   QWORD PTR [rax+0x38]
    0x22395fa: add    rbx,0x8
    0x22395fe: cmp    r12,rbx
    0x2239601: jne    22395a0
    0x2239603: mov    rdi,r15
    0x2239606: pop    rbx
    0x2239607: pop    r12
    0x2239609: pop    r13
    0x223960b: pop    r14
    0x223960d: pop    r15
    0x223960f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239614: pop    rbx
    0x2239615: pop    r12
    0x2239617: pop    r13
    0x2239619: pop    r14
    0x223961b: pop    r15
    0x223961d: ret
    0x223961e: jmp    2239622
    0x2239620: jmp    2239622
    0x2239622: mov    rbx,rax
    0x2239625: mov    rdi,r15
    0x2239628: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223962d: mov    rdi,rbx
    0x2239630: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2239540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_YieldChangeYieldReferencePropertyBuilder>
// XP2 pending 0x22396c0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_YieldChangeYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x22396c0: push   r15
    0x22396c2: push   r14
    0x22396c4: push   r13
    0x22396c6: push   r12
    0x22396c8: push   rbx
    0x22396c9: mov    r14,rdx
    0x22396cc: mov    r12,rsi
    0x22396cf: mov    rbx,rdi
    0x22396d2: mov    rax,QWORD PTR [rbx]
    0x22396d5: mov    r15,QWORD PTR [rax+0x18]
    0x22396d9: call   1f04430 <GameCore::Definition::GreatWork_YieldChangeYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x22396de: mov    edx,0xffffffff
    0x22396e3: mov    rdi,rbx
    0x22396e6: mov    rsi,rax
    0x22396e9: call   r15
    0x22396ec: mov    r15,rax
    0x22396ef: test   r15,r15
    0x22396f2: je     2239794
    0x22396f8: mov    rdi,r12
    0x22396fb: call   1f7e780 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>::begin()@plt>
    0x2239700: mov    rbx,rax
    0x2239703: mov    rdi,r12
    0x2239706: call   1f58510 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>::end()@plt>
    0x223970b: mov    r12,rax
    0x223970e: cmp    rbx,r12
    0x2239711: je     2239783
    0x2239713: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2239720: mov    rax,QWORD PTR [r15]
    0x2239723: mov    r13,QWORD PTR [rax+0x68]
    0x2239727: mov    rdi,QWORD PTR [rbx]
    0x223972a: call   1f5f660 <GameCore::Definition::GreatWork_YieldChange::GetDatabaseRowId() const@plt>
    0x223972f: mov    esi,0x1
    0x2239734: mov    rdi,r15
    0x2239737: mov    edx,eax
    0x2239739: call   r13
    0x223973c: mov    rax,QWORD PTR [r15]
    0x223973f: mov    rdi,r15
    0x2239742: call   QWORD PTR [rax+0x20]
    0x2239745: test   al,al
    0x2239747: je     2239771
    0x2239749: mov    rax,QWORD PTR [r15]
    0x223974c: xor    esi,esi
    0x223974e: mov    rdi,r15
    0x2239751: call   QWORD PTR [rax+0xf8]
    0x2239757: mov    rdi,r14
    0x223975a: mov    esi,eax
    0x223975c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2239761: test   rax,rax
    0x2239764: je     2239771
    0x2239766: mov    rdi,QWORD PTR [rbx]
    0x2239769: mov    rsi,rax
    0x223976c: call   1f44d80 <GameCore::Definition::GreatWork_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_YieldChange*, GameCore::Definition::Yield const*)@plt>
    0x2239771: mov    rax,QWORD PTR [r15]
    0x2239774: mov    rdi,r15
    0x2239777: call   QWORD PTR [rax+0x38]
    0x223977a: add    rbx,0x8
    0x223977e: cmp    r12,rbx
    0x2239781: jne    2239720
    0x2239783: mov    rdi,r15
    0x2239786: pop    rbx
    0x2239787: pop    r12
    0x2239789: pop    r13
    0x223978b: pop    r14
    0x223978d: pop    r15
    0x223978f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239794: pop    rbx
    0x2239795: pop    r12
    0x2239797: pop    r13
    0x2239799: pop    r14
    0x223979b: pop    r15
    0x223979d: ret
    0x223979e: jmp    22397a2
    0x22397a0: jmp    22397a2
    0x22397a2: mov    rbx,rax
    0x22397a5: mov    rdi,r15
    0x22397a8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22397ad: mov    rdi,rbx
    0x22397b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22396c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder>
// XP2 pending 0x2239a50
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x2239a50: push   r15
    0x2239a52: push   r14
    0x2239a54: push   r13
    0x2239a56: push   r12
    0x2239a58: push   rbx
    0x2239a59: mov    r14,rdx
    0x2239a5c: mov    r12,rsi
    0x2239a5f: mov    rbx,rdi
    0x2239a62: mov    rax,QWORD PTR [rbx]
    0x2239a65: mov    r15,QWORD PTR [rax+0x18]
    0x2239a69: call   1e69bf0 <GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x2239a6e: mov    edx,0xffffffff
    0x2239a73: mov    rdi,rbx
    0x2239a76: mov    rsi,rax
    0x2239a79: call   r15
    0x2239a7c: mov    r15,rax
    0x2239a7f: test   r15,r15
    0x2239a82: je     2239b24
    0x2239a88: mov    rdi,r12
    0x2239a8b: call   1e1c130 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::begin()@plt>
    0x2239a90: mov    rbx,rax
    0x2239a93: mov    rdi,r12
    0x2239a96: call   1fb74b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::end()@plt>
    0x2239a9b: mov    r12,rax
    0x2239a9e: cmp    rbx,r12
    0x2239aa1: je     2239b13
    0x2239aa3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2239ab0: mov    rax,QWORD PTR [r15]
    0x2239ab3: mov    r13,QWORD PTR [rax+0x68]
    0x2239ab7: mov    rdi,QWORD PTR [rbx]
    0x2239aba: call   1e4b2b0 <GameCore::Definition::HeroClass::GetDatabaseRowId() const@plt>
    0x2239abf: mov    esi,0x1
    0x2239ac4: mov    rdi,r15
    0x2239ac7: mov    edx,eax
    0x2239ac9: call   r13
    0x2239acc: mov    rax,QWORD PTR [r15]
    0x2239acf: mov    rdi,r15
    0x2239ad2: call   QWORD PTR [rax+0x20]
    0x2239ad5: test   al,al
    0x2239ad7: je     2239b01
    0x2239ad9: mov    rax,QWORD PTR [r15]
    0x2239adc: xor    esi,esi
    0x2239ade: mov    rdi,r15
    0x2239ae1: call   QWORD PTR [rax+0xf8]
    0x2239ae7: mov    rdi,r14
    0x2239aea: mov    esi,eax
    0x2239aec: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x2239af1: test   rax,rax
    0x2239af4: je     2239b01
    0x2239af6: mov    rdi,QWORD PTR [rbx]
    0x2239af9: mov    rsi,rax
    0x2239afc: call   1f67be0 <GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClass*, GameCore::Definition::Era const*)@plt>
    0x2239b01: mov    rax,QWORD PTR [r15]
    0x2239b04: mov    rdi,r15
    0x2239b07: call   QWORD PTR [rax+0x38]
    0x2239b0a: add    rbx,0x8
    0x2239b0e: cmp    r12,rbx
    0x2239b11: jne    2239ab0
    0x2239b13: mov    rdi,r15
    0x2239b16: pop    rbx
    0x2239b17: pop    r12
    0x2239b19: pop    r13
    0x2239b1b: pop    r14
    0x2239b1d: pop    r15
    0x2239b1f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239b24: pop    rbx
    0x2239b25: pop    r12
    0x2239b27: pop    r13
    0x2239b29: pop    r14
    0x2239b2b: pop    r15
    0x2239b2d: ret
    0x2239b2e: jmp    2239b32
    0x2239b30: jmp    2239b32
    0x2239b32: mov    rbx,rax
    0x2239b35: mov    rdi,r15
    0x2239b38: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239b3d: mov    rdi,rbx
    0x2239b40: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2239a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassProgressionHeroClassReferencePropertyBuilder>
// XP2 pending 0x2239d10
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassProgressionHeroClassReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> & referencedDefinitions) {
    /* XP2 assembly
    0x2239d10: push   r15
    0x2239d12: push   r14
    0x2239d14: push   r13
    0x2239d16: push   r12
    0x2239d18: push   rbx
    0x2239d19: mov    r14,rdx
    0x2239d1c: mov    r12,rsi
    0x2239d1f: mov    rbx,rdi
    0x2239d22: mov    rax,QWORD PTR [rbx]
    0x2239d25: mov    r15,QWORD PTR [rax+0x18]
    0x2239d29: call   1e14fd0 <GameCore::Definition::HeroClassProgressionHeroClassReferencePropertyBuilder::GetPropertySql()@plt>
    0x2239d2e: mov    edx,0xffffffff
    0x2239d33: mov    rdi,rbx
    0x2239d36: mov    rsi,rax
    0x2239d39: call   r15
    0x2239d3c: mov    r15,rax
    0x2239d3f: test   r15,r15
    0x2239d42: je     2239de4
    0x2239d48: mov    rdi,r12
    0x2239d4b: call   1ef4740 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::begin()@plt>
    0x2239d50: mov    rbx,rax
    0x2239d53: mov    rdi,r12
    0x2239d56: call   1e83350 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::end()@plt>
    0x2239d5b: mov    r12,rax
    0x2239d5e: cmp    rbx,r12
    0x2239d61: je     2239dd3
    0x2239d63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2239d70: mov    rax,QWORD PTR [r15]
    0x2239d73: mov    r13,QWORD PTR [rax+0x68]
    0x2239d77: mov    rdi,QWORD PTR [rbx]
    0x2239d7a: call   1e19390 <GameCore::Definition::HeroClassProgression::GetDatabaseRowId() const@plt>
    0x2239d7f: mov    esi,0x1
    0x2239d84: mov    rdi,r15
    0x2239d87: mov    edx,eax
    0x2239d89: call   r13
    0x2239d8c: mov    rax,QWORD PTR [r15]
    0x2239d8f: mov    rdi,r15
    0x2239d92: call   QWORD PTR [rax+0x20]
    0x2239d95: test   al,al
    0x2239d97: je     2239dc1
    0x2239d99: mov    rax,QWORD PTR [r15]
    0x2239d9c: xor    esi,esi
    0x2239d9e: mov    rdi,r15
    0x2239da1: call   QWORD PTR [rax+0xf8]
    0x2239da7: mov    rdi,r14
    0x2239daa: mov    esi,eax
    0x2239dac: call   1fa64b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::AtRow(int) const@plt>
    0x2239db1: test   rax,rax
    0x2239db4: je     2239dc1
    0x2239db6: mov    rdi,QWORD PTR [rbx]
    0x2239db9: mov    rsi,rax
    0x2239dbc: call   1e1e0d0 <GameCore::Definition::HeroClassProgressionHeroClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassProgression*, GameCore::Definition::HeroClass const*)@plt>
    0x2239dc1: mov    rax,QWORD PTR [r15]
    0x2239dc4: mov    rdi,r15
    0x2239dc7: call   QWORD PTR [rax+0x38]
    0x2239dca: add    rbx,0x8
    0x2239dce: cmp    r12,rbx
    0x2239dd1: jne    2239d70
    0x2239dd3: mov    rdi,r15
    0x2239dd6: pop    rbx
    0x2239dd7: pop    r12
    0x2239dd9: pop    r13
    0x2239ddb: pop    r14
    0x2239ddd: pop    r15
    0x2239ddf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239de4: pop    rbx
    0x2239de5: pop    r12
    0x2239de7: pop    r13
    0x2239de9: pop    r14
    0x2239deb: pop    r15
    0x2239ded: ret
    0x2239dee: jmp    2239df2
    0x2239df0: jmp    2239df2
    0x2239df2: mov    rbx,rax
    0x2239df5: mov    rdi,r15
    0x2239df8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239dfd: mov    rdi,rbx
    0x2239e00: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2239d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitCommandHeroClassReferencePropertyBuilder>
// XP2 pending 0x2239ea0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitCommandHeroClassReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> & referencedDefinitions) {
    /* XP2 assembly
    0x2239ea0: push   r15
    0x2239ea2: push   r14
    0x2239ea4: push   r13
    0x2239ea6: push   r12
    0x2239ea8: push   rbx
    0x2239ea9: mov    r14,rdx
    0x2239eac: mov    r12,rsi
    0x2239eaf: mov    rbx,rdi
    0x2239eb2: mov    rax,QWORD PTR [rbx]
    0x2239eb5: mov    r15,QWORD PTR [rax+0x18]
    0x2239eb9: call   1e6c770 <GameCore::Definition::HeroClassUnitCommandHeroClassReferencePropertyBuilder::GetPropertySql()@plt>
    0x2239ebe: mov    edx,0xffffffff
    0x2239ec3: mov    rdi,rbx
    0x2239ec6: mov    rsi,rax
    0x2239ec9: call   r15
    0x2239ecc: mov    r15,rax
    0x2239ecf: test   r15,r15
    0x2239ed2: je     2239f74
    0x2239ed8: mov    rdi,r12
    0x2239edb: call   1e1abd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::begin()@plt>
    0x2239ee0: mov    rbx,rax
    0x2239ee3: mov    rdi,r12
    0x2239ee6: call   1f0e240 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::end()@plt>
    0x2239eeb: mov    r12,rax
    0x2239eee: cmp    rbx,r12
    0x2239ef1: je     2239f63
    0x2239ef3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2239f00: mov    rax,QWORD PTR [r15]
    0x2239f03: mov    r13,QWORD PTR [rax+0x68]
    0x2239f07: mov    rdi,QWORD PTR [rbx]
    0x2239f0a: call   1efbe60 <GameCore::Definition::HeroClassUnitCommand::GetDatabaseRowId() const@plt>
    0x2239f0f: mov    esi,0x1
    0x2239f14: mov    rdi,r15
    0x2239f17: mov    edx,eax
    0x2239f19: call   r13
    0x2239f1c: mov    rax,QWORD PTR [r15]
    0x2239f1f: mov    rdi,r15
    0x2239f22: call   QWORD PTR [rax+0x20]
    0x2239f25: test   al,al
    0x2239f27: je     2239f51
    0x2239f29: mov    rax,QWORD PTR [r15]
    0x2239f2c: xor    esi,esi
    0x2239f2e: mov    rdi,r15
    0x2239f31: call   QWORD PTR [rax+0xf8]
    0x2239f37: mov    rdi,r14
    0x2239f3a: mov    esi,eax
    0x2239f3c: call   1fa64b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::AtRow(int) const@plt>
    0x2239f41: test   rax,rax
    0x2239f44: je     2239f51
    0x2239f46: mov    rdi,QWORD PTR [rbx]
    0x2239f49: mov    rsi,rax
    0x2239f4c: call   1f5c4d0 <GameCore::Definition::HeroClassUnitCommandHeroClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassUnitCommand*, GameCore::Definition::HeroClass const*)@plt>
    0x2239f51: mov    rax,QWORD PTR [r15]
    0x2239f54: mov    rdi,r15
    0x2239f57: call   QWORD PTR [rax+0x38]
    0x2239f5a: add    rbx,0x8
    0x2239f5e: cmp    r12,rbx
    0x2239f61: jne    2239f00
    0x2239f63: mov    rdi,r15
    0x2239f66: pop    rbx
    0x2239f67: pop    r12
    0x2239f69: pop    r13
    0x2239f6b: pop    r14
    0x2239f6d: pop    r15
    0x2239f6f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239f74: pop    rbx
    0x2239f75: pop    r12
    0x2239f77: pop    r13
    0x2239f79: pop    r14
    0x2239f7b: pop    r15
    0x2239f7d: ret
    0x2239f7e: jmp    2239f82
    0x2239f80: jmp    2239f82
    0x2239f82: mov    rbx,rax
    0x2239f85: mov    rdi,r15
    0x2239f88: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239f8d: mov    rdi,rbx
    0x2239f90: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2239ea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder>
// XP2 pending 0x2239fa0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> & referencedDefinitions) {
    /* XP2 assembly
    0x2239fa0: push   r15
    0x2239fa2: push   r14
    0x2239fa4: push   r13
    0x2239fa6: push   r12
    0x2239fa8: push   rbx
    0x2239fa9: mov    r14,rdx
    0x2239fac: mov    r12,rsi
    0x2239faf: mov    rbx,rdi
    0x2239fb2: mov    rax,QWORD PTR [rbx]
    0x2239fb5: mov    r15,QWORD PTR [rax+0x18]
    0x2239fb9: call   1e332e0 <GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder::GetPropertySql()@plt>
    0x2239fbe: mov    edx,0xffffffff
    0x2239fc3: mov    rdi,rbx
    0x2239fc6: mov    rsi,rax
    0x2239fc9: call   r15
    0x2239fcc: mov    r15,rax
    0x2239fcf: test   r15,r15
    0x2239fd2: je     223a074
    0x2239fd8: mov    rdi,r12
    0x2239fdb: call   1e1abd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::begin()@plt>
    0x2239fe0: mov    rbx,rax
    0x2239fe3: mov    rdi,r12
    0x2239fe6: call   1f0e240 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::end()@plt>
    0x2239feb: mov    r12,rax
    0x2239fee: cmp    rbx,r12
    0x2239ff1: je     223a063
    0x2239ff3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223a000: mov    rax,QWORD PTR [r15]
    0x223a003: mov    r13,QWORD PTR [rax+0x68]
    0x223a007: mov    rdi,QWORD PTR [rbx]
    0x223a00a: call   1efbe60 <GameCore::Definition::HeroClassUnitCommand::GetDatabaseRowId() const@plt>
    0x223a00f: mov    esi,0x1
    0x223a014: mov    rdi,r15
    0x223a017: mov    edx,eax
    0x223a019: call   r13
    0x223a01c: mov    rax,QWORD PTR [r15]
    0x223a01f: mov    rdi,r15
    0x223a022: call   QWORD PTR [rax+0x20]
    0x223a025: test   al,al
    0x223a027: je     223a051
    0x223a029: mov    rax,QWORD PTR [r15]
    0x223a02c: xor    esi,esi
    0x223a02e: mov    rdi,r15
    0x223a031: call   QWORD PTR [rax+0xf8]
    0x223a037: mov    rdi,r14
    0x223a03a: mov    esi,eax
    0x223a03c: call   1f7a540 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::AtRow(int) const@plt>
    0x223a041: test   rax,rax
    0x223a044: je     223a051
    0x223a046: mov    rdi,QWORD PTR [rbx]
    0x223a049: mov    rsi,rax
    0x223a04c: call   1f58460 <GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassUnitCommand*, GameCore::Definition::UnitCommand const*)@plt>
    0x223a051: mov    rax,QWORD PTR [r15]
    0x223a054: mov    rdi,r15
    0x223a057: call   QWORD PTR [rax+0x38]
    0x223a05a: add    rbx,0x8
    0x223a05e: cmp    r12,rbx
    0x223a061: jne    223a000
    0x223a063: mov    rdi,r15
    0x223a066: pop    rbx
    0x223a067: pop    r12
    0x223a069: pop    r13
    0x223a06b: pop    r14
    0x223a06d: pop    r15
    0x223a06f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223a074: pop    rbx
    0x223a075: pop    r12
    0x223a077: pop    r13
    0x223a079: pop    r14
    0x223a07b: pop    r15
    0x223a07d: ret
    0x223a07e: jmp    223a082
    0x223a080: jmp    223a082
    0x223a082: mov    rbx,rax
    0x223a085: mov    rdi,r15
    0x223a088: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223a08d: mov    rdi,rbx
    0x223a090: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2239fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitReferencePropertyBuilder>
// XP2 pending 0x2239b50
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2239b50: push   r15
    0x2239b52: push   r14
    0x2239b54: push   r13
    0x2239b56: push   r12
    0x2239b58: push   rbx
    0x2239b59: mov    r14,rdx
    0x2239b5c: mov    r12,rsi
    0x2239b5f: mov    rbx,rdi
    0x2239b62: mov    rax,QWORD PTR [rbx]
    0x2239b65: mov    r15,QWORD PTR [rax+0x18]
    0x2239b69: call   1f49940 <GameCore::Definition::HeroClassUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x2239b6e: mov    edx,0xffffffff
    0x2239b73: mov    rdi,rbx
    0x2239b76: mov    rsi,rax
    0x2239b79: call   r15
    0x2239b7c: mov    r15,rax
    0x2239b7f: test   r15,r15
    0x2239b82: je     2239c24
    0x2239b88: mov    rdi,r12
    0x2239b8b: call   1e1c130 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::begin()@plt>
    0x2239b90: mov    rbx,rax
    0x2239b93: mov    rdi,r12
    0x2239b96: call   1fb74b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::end()@plt>
    0x2239b9b: mov    r12,rax
    0x2239b9e: cmp    rbx,r12
    0x2239ba1: je     2239c13
    0x2239ba3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2239bb0: mov    rax,QWORD PTR [r15]
    0x2239bb3: mov    r13,QWORD PTR [rax+0x68]
    0x2239bb7: mov    rdi,QWORD PTR [rbx]
    0x2239bba: call   1e4b2b0 <GameCore::Definition::HeroClass::GetDatabaseRowId() const@plt>
    0x2239bbf: mov    esi,0x1
    0x2239bc4: mov    rdi,r15
    0x2239bc7: mov    edx,eax
    0x2239bc9: call   r13
    0x2239bcc: mov    rax,QWORD PTR [r15]
    0x2239bcf: mov    rdi,r15
    0x2239bd2: call   QWORD PTR [rax+0x20]
    0x2239bd5: test   al,al
    0x2239bd7: je     2239c01
    0x2239bd9: mov    rax,QWORD PTR [r15]
    0x2239bdc: xor    esi,esi
    0x2239bde: mov    rdi,r15
    0x2239be1: call   QWORD PTR [rax+0xf8]
    0x2239be7: mov    rdi,r14
    0x2239bea: mov    esi,eax
    0x2239bec: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2239bf1: test   rax,rax
    0x2239bf4: je     2239c01
    0x2239bf6: mov    rdi,QWORD PTR [rbx]
    0x2239bf9: mov    rsi,rax
    0x2239bfc: call   1e732d0 <GameCore::Definition::HeroClassUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClass*, GameCore::Definition::Unit const*)@plt>
    0x2239c01: mov    rax,QWORD PTR [r15]
    0x2239c04: mov    rdi,r15
    0x2239c07: call   QWORD PTR [rax+0x38]
    0x2239c0a: add    rbx,0x8
    0x2239c0e: cmp    r12,rbx
    0x2239c11: jne    2239bb0
    0x2239c13: mov    rdi,r15
    0x2239c16: pop    rbx
    0x2239c17: pop    r12
    0x2239c19: pop    r13
    0x2239c1b: pop    r14
    0x2239c1d: pop    r15
    0x2239c1f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239c24: pop    rbx
    0x2239c25: pop    r12
    0x2239c27: pop    r13
    0x2239c29: pop    r14
    0x2239c2b: pop    r15
    0x2239c2d: ret
    0x2239c2e: jmp    2239c32
    0x2239c30: jmp    2239c32
    0x2239c32: mov    rbx,rax
    0x2239c35: mov    rdi,r15
    0x2239c38: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2239c3d: mov    rdi,rbx
    0x2239c40: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2239b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x223aa30
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x223aa30: push   r15
    0x223aa32: push   r14
    0x223aa34: push   r13
    0x223aa36: push   r12
    0x223aa38: push   rbx
    0x223aa39: mov    r14,rdx
    0x223aa3c: mov    r12,rsi
    0x223aa3f: mov    rbx,rdi
    0x223aa42: mov    rax,QWORD PTR [rbx]
    0x223aa45: mov    r15,QWORD PTR [rax+0x18]
    0x223aa49: call   1e27f20 <GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x223aa4e: mov    edx,0xffffffff
    0x223aa53: mov    rdi,rbx
    0x223aa56: mov    rsi,rax
    0x223aa59: call   r15
    0x223aa5c: mov    r15,rax
    0x223aa5f: test   r15,r15
    0x223aa62: je     223ab04
    0x223aa68: mov    rdi,r12
    0x223aa6b: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223aa70: mov    rbx,rax
    0x223aa73: mov    rdi,r12
    0x223aa76: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223aa7b: mov    r12,rax
    0x223aa7e: cmp    rbx,r12
    0x223aa81: je     223aaf3
    0x223aa83: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223aa90: mov    rax,QWORD PTR [r15]
    0x223aa93: mov    r13,QWORD PTR [rax+0x68]
    0x223aa97: mov    rdi,QWORD PTR [rbx]
    0x223aa9a: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223aa9f: mov    esi,0x1
    0x223aaa4: mov    rdi,r15
    0x223aaa7: mov    edx,eax
    0x223aaa9: call   r13
    0x223aaac: mov    rax,QWORD PTR [r15]
    0x223aaaf: mov    rdi,r15
    0x223aab2: call   QWORD PTR [rax+0x20]
    0x223aab5: test   al,al
    0x223aab7: je     223aae1
    0x223aab9: mov    rax,QWORD PTR [r15]
    0x223aabc: xor    esi,esi
    0x223aabe: mov    rdi,r15
    0x223aac1: call   QWORD PTR [rax+0xf8]
    0x223aac7: mov    rdi,r14
    0x223aaca: mov    esi,eax
    0x223aacc: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x223aad1: test   rax,rax
    0x223aad4: je     223aae1
    0x223aad6: mov    rdi,QWORD PTR [rbx]
    0x223aad9: mov    rsi,rax
    0x223aadc: call   1e7c370 <GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::Civic const*)@plt>
    0x223aae1: mov    rax,QWORD PTR [r15]
    0x223aae4: mov    rdi,r15
    0x223aae7: call   QWORD PTR [rax+0x38]
    0x223aaea: add    rbx,0x8
    0x223aaee: cmp    r12,rbx
    0x223aaf1: jne    223aa90
    0x223aaf3: mov    rdi,r15
    0x223aaf6: pop    rbx
    0x223aaf7: pop    r12
    0x223aaf9: pop    r13
    0x223aafb: pop    r14
    0x223aafd: pop    r15
    0x223aaff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ab04: pop    rbx
    0x223ab05: pop    r12
    0x223ab07: pop    r13
    0x223ab09: pop    r14
    0x223ab0b: pop    r15
    0x223ab0d: ret
    0x223ab0e: jmp    223ab12
    0x223ab10: jmp    223ab12
    0x223ab12: mov    rbx,rax
    0x223ab15: mov    rdi,r15
    0x223ab18: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ab1d: mov    rdi,rbx
    0x223ab20: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223aa30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder>
// XP2 pending 0x223ab30
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x223ab30: push   r15
    0x223ab32: push   r14
    0x223ab34: push   r13
    0x223ab36: push   r12
    0x223ab38: push   rbx
    0x223ab39: mov    r14,rdx
    0x223ab3c: mov    r12,rsi
    0x223ab3f: mov    rbx,rdi
    0x223ab42: mov    rax,QWORD PTR [rbx]
    0x223ab45: mov    r15,QWORD PTR [rax+0x18]
    0x223ab49: call   1e0ca30 <GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x223ab4e: mov    edx,0xffffffff
    0x223ab53: mov    rdi,rbx
    0x223ab56: mov    rsi,rax
    0x223ab59: call   r15
    0x223ab5c: mov    r15,rax
    0x223ab5f: test   r15,r15
    0x223ab62: je     223ac04
    0x223ab68: mov    rdi,r12
    0x223ab6b: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223ab70: mov    rbx,rax
    0x223ab73: mov    rdi,r12
    0x223ab76: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223ab7b: mov    r12,rax
    0x223ab7e: cmp    rbx,r12
    0x223ab81: je     223abf3
    0x223ab83: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223ab90: mov    rax,QWORD PTR [r15]
    0x223ab93: mov    r13,QWORD PTR [rax+0x68]
    0x223ab97: mov    rdi,QWORD PTR [rbx]
    0x223ab9a: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223ab9f: mov    esi,0x1
    0x223aba4: mov    rdi,r15
    0x223aba7: mov    edx,eax
    0x223aba9: call   r13
    0x223abac: mov    rax,QWORD PTR [r15]
    0x223abaf: mov    rdi,r15
    0x223abb2: call   QWORD PTR [rax+0x20]
    0x223abb5: test   al,al
    0x223abb7: je     223abe1
    0x223abb9: mov    rax,QWORD PTR [r15]
    0x223abbc: xor    esi,esi
    0x223abbe: mov    rdi,r15
    0x223abc1: call   QWORD PTR [rax+0xf8]
    0x223abc7: mov    rdi,r14
    0x223abca: mov    esi,eax
    0x223abcc: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x223abd1: test   rax,rax
    0x223abd4: je     223abe1
    0x223abd6: mov    rdi,QWORD PTR [rbx]
    0x223abd9: mov    rsi,rax
    0x223abdc: call   1fa1cd0 <GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::Technology const*)@plt>
    0x223abe1: mov    rax,QWORD PTR [r15]
    0x223abe4: mov    rdi,r15
    0x223abe7: call   QWORD PTR [rax+0x38]
    0x223abea: add    rbx,0x8
    0x223abee: cmp    r12,rbx
    0x223abf1: jne    223ab90
    0x223abf3: mov    rdi,r15
    0x223abf6: pop    rbx
    0x223abf7: pop    r12
    0x223abf9: pop    r13
    0x223abfb: pop    r14
    0x223abfd: pop    r15
    0x223abff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ac04: pop    rbx
    0x223ac05: pop    r12
    0x223ac07: pop    r13
    0x223ac09: pop    r14
    0x223ac0b: pop    r15
    0x223ac0d: ret
    0x223ac0e: jmp    223ac12
    0x223ac10: jmp    223ac12
    0x223ac12: mov    rbx,rax
    0x223ac15: mov    rdi,r15
    0x223ac18: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ac1d: mov    rdi,rbx
    0x223ac20: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223ab30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementTraitReferencePropertyBuilder>
// XP2 pending 0x223ad60
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementTraitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions) {
    /* XP2 assembly
    0x223ad60: push   r15
    0x223ad62: push   r14
    0x223ad64: push   r13
    0x223ad66: push   r12
    0x223ad68: push   rbx
    0x223ad69: mov    r14,rdx
    0x223ad6c: mov    r12,rsi
    0x223ad6f: mov    rbx,rdi
    0x223ad72: mov    rax,QWORD PTR [rbx]
    0x223ad75: mov    r15,QWORD PTR [rax+0x18]
    0x223ad79: call   1f77530 <GameCore::Definition::ImprovementTraitReferencePropertyBuilder::GetPropertySql()@plt>
    0x223ad7e: mov    edx,0xffffffff
    0x223ad83: mov    rdi,rbx
    0x223ad86: mov    rsi,rax
    0x223ad89: call   r15
    0x223ad8c: mov    r15,rax
    0x223ad8f: test   r15,r15
    0x223ad92: je     223ae34
    0x223ad98: mov    rdi,r12
    0x223ad9b: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223ada0: mov    rbx,rax
    0x223ada3: mov    rdi,r12
    0x223ada6: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223adab: mov    r12,rax
    0x223adae: cmp    rbx,r12
    0x223adb1: je     223ae23
    0x223adb3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223adc0: mov    rax,QWORD PTR [r15]
    0x223adc3: mov    r13,QWORD PTR [rax+0x68]
    0x223adc7: mov    rdi,QWORD PTR [rbx]
    0x223adca: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223adcf: mov    esi,0x1
    0x223add4: mov    rdi,r15
    0x223add7: mov    edx,eax
    0x223add9: call   r13
    0x223addc: mov    rax,QWORD PTR [r15]
    0x223addf: mov    rdi,r15
    0x223ade2: call   QWORD PTR [rax+0x20]
    0x223ade5: test   al,al
    0x223ade7: je     223ae11
    0x223ade9: mov    rax,QWORD PTR [r15]
    0x223adec: xor    esi,esi
    0x223adee: mov    rdi,r15
    0x223adf1: call   QWORD PTR [rax+0xf8]
    0x223adf7: mov    rdi,r14
    0x223adfa: mov    esi,eax
    0x223adfc: call   1f5d680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int) const@plt>
    0x223ae01: test   rax,rax
    0x223ae04: je     223ae11
    0x223ae06: mov    rdi,QWORD PTR [rbx]
    0x223ae09: mov    rsi,rax
    0x223ae0c: call   1f53db0 <GameCore::Definition::ImprovementTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::Trait const*)@plt>
    0x223ae11: mov    rax,QWORD PTR [r15]
    0x223ae14: mov    rdi,r15
    0x223ae17: call   QWORD PTR [rax+0x38]
    0x223ae1a: add    rbx,0x8
    0x223ae1e: cmp    r12,rbx
    0x223ae21: jne    223adc0
    0x223ae23: mov    rdi,r15
    0x223ae26: pop    rbx
    0x223ae27: pop    r12
    0x223ae29: pop    r13
    0x223ae2b: pop    r14
    0x223ae2d: pop    r15
    0x223ae2f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ae34: pop    rbx
    0x223ae35: pop    r12
    0x223ae37: pop    r13
    0x223ae39: pop    r14
    0x223ae3b: pop    r15
    0x223ae3d: ret
    0x223ae3e: jmp    223ae42
    0x223ae40: jmp    223ae42
    0x223ae42: mov    rbx,rax
    0x223ae45: mov    rdi,r15
    0x223ae48: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ae4d: mov    rdi,rbx
    0x223ae50: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223ad60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder>
// XP2 pending 0x223b6b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x223b6b0: push   r15
    0x223b6b2: push   r14
    0x223b6b4: push   r13
    0x223b6b6: push   r12
    0x223b6b8: push   rbx
    0x223b6b9: mov    r14,rdx
    0x223b6bc: mov    r12,rsi
    0x223b6bf: mov    rbx,rdi
    0x223b6c2: mov    rax,QWORD PTR [rbx]
    0x223b6c5: mov    r15,QWORD PTR [rax+0x18]
    0x223b6c9: call   1f34b90 <GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder::GetPropertySql()@plt>
    0x223b6ce: mov    edx,0xffffffff
    0x223b6d3: mov    rdi,rbx
    0x223b6d6: mov    rsi,rax
    0x223b6d9: call   r15
    0x223b6dc: mov    r15,rax
    0x223b6df: test   r15,r15
    0x223b6e2: je     223b784
    0x223b6e8: mov    rdi,r12
    0x223b6eb: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223b6f0: mov    rbx,rax
    0x223b6f3: mov    rdi,r12
    0x223b6f6: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223b6fb: mov    r12,rax
    0x223b6fe: cmp    rbx,r12
    0x223b701: je     223b773
    0x223b703: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223b710: mov    rax,QWORD PTR [r15]
    0x223b713: mov    r13,QWORD PTR [rax+0x68]
    0x223b717: mov    rdi,QWORD PTR [rbx]
    0x223b71a: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223b71f: mov    esi,0x1
    0x223b724: mov    rdi,r15
    0x223b727: mov    edx,eax
    0x223b729: call   r13
    0x223b72c: mov    rax,QWORD PTR [r15]
    0x223b72f: mov    rdi,r15
    0x223b732: call   QWORD PTR [rax+0x20]
    0x223b735: test   al,al
    0x223b737: je     223b761
    0x223b739: mov    rax,QWORD PTR [r15]
    0x223b73c: xor    esi,esi
    0x223b73e: mov    rdi,r15
    0x223b741: call   QWORD PTR [rax+0xf8]
    0x223b747: mov    rdi,r14
    0x223b74a: mov    esi,eax
    0x223b74c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x223b751: test   rax,rax
    0x223b754: je     223b761
    0x223b756: mov    rdi,QWORD PTR [rbx]
    0x223b759: mov    rsi,rax
    0x223b75c: call   1eb4b40 <GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::Yield const*)@plt>
    0x223b761: mov    rax,QWORD PTR [r15]
    0x223b764: mov    rdi,r15
    0x223b767: call   QWORD PTR [rax+0x38]
    0x223b76a: add    rbx,0x8
    0x223b76e: cmp    r12,rbx
    0x223b771: jne    223b710
    0x223b773: mov    rdi,r15
    0x223b776: pop    rbx
    0x223b777: pop    r12
    0x223b779: pop    r13
    0x223b77b: pop    r14
    0x223b77d: pop    r15
    0x223b77f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b784: pop    rbx
    0x223b785: pop    r12
    0x223b787: pop    r13
    0x223b789: pop    r14
    0x223b78b: pop    r15
    0x223b78d: ret
    0x223b78e: jmp    223b792
    0x223b790: jmp    223b792
    0x223b792: mov    rbx,rax
    0x223b795: mov    rdi,r15
    0x223b798: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b79d: mov    rdi,rbx
    0x223b7a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223b6b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_AdjacencyYieldChangeReferencePropertyBuilder>
// XP2 pending 0x223b820
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_AdjacencyYieldChangeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x223b820: push   r15
    0x223b822: push   r14
    0x223b824: push   r13
    0x223b826: push   r12
    0x223b828: push   rbx
    0x223b829: mov    r14,rdx
    0x223b82c: mov    r12,rsi
    0x223b82f: mov    rbx,rdi
    0x223b832: mov    rax,QWORD PTR [rbx]
    0x223b835: mov    r15,QWORD PTR [rax+0x18]
    0x223b839: call   1e50e20 <GameCore::Definition::Improvement_AdjacencyYieldChangeReferencePropertyBuilder::GetPropertySql()@plt>
    0x223b83e: mov    edx,0xffffffff
    0x223b843: mov    rdi,rbx
    0x223b846: mov    rsi,rax
    0x223b849: call   r15
    0x223b84c: mov    r15,rax
    0x223b84f: test   r15,r15
    0x223b852: je     223b8f4
    0x223b858: mov    rdi,r12
    0x223b85b: call   1f69ab0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>::begin()@plt>
    0x223b860: mov    rbx,rax
    0x223b863: mov    rdi,r12
    0x223b866: call   1ebacc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>::end()@plt>
    0x223b86b: mov    r12,rax
    0x223b86e: cmp    rbx,r12
    0x223b871: je     223b8e3
    0x223b873: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223b880: mov    rax,QWORD PTR [r15]
    0x223b883: mov    r13,QWORD PTR [rax+0x68]
    0x223b887: mov    rdi,QWORD PTR [rbx]
    0x223b88a: call   1e6aea0 <GameCore::Definition::Improvement_Adjacency::GetDatabaseRowId() const@plt>
    0x223b88f: mov    esi,0x1
    0x223b894: mov    rdi,r15
    0x223b897: mov    edx,eax
    0x223b899: call   r13
    0x223b89c: mov    rax,QWORD PTR [r15]
    0x223b89f: mov    rdi,r15
    0x223b8a2: call   QWORD PTR [rax+0x20]
    0x223b8a5: test   al,al
    0x223b8a7: je     223b8d1
    0x223b8a9: mov    rax,QWORD PTR [r15]
    0x223b8ac: xor    esi,esi
    0x223b8ae: mov    rdi,r15
    0x223b8b1: call   QWORD PTR [rax+0xf8]
    0x223b8b7: mov    rdi,r14
    0x223b8ba: mov    esi,eax
    0x223b8bc: call   1f3cef0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::AtRow(int) const@plt>
    0x223b8c1: test   rax,rax
    0x223b8c4: je     223b8d1
    0x223b8c6: mov    rdi,QWORD PTR [rbx]
    0x223b8c9: mov    rsi,rax
    0x223b8cc: call   1e61290 <GameCore::Definition::Improvement_AdjacencyYieldChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Adjacency*, GameCore::Definition::Adjacency_YieldChange const*)@plt>
    0x223b8d1: mov    rax,QWORD PTR [r15]
    0x223b8d4: mov    rdi,r15
    0x223b8d7: call   QWORD PTR [rax+0x38]
    0x223b8da: add    rbx,0x8
    0x223b8de: cmp    r12,rbx
    0x223b8e1: jne    223b880
    0x223b8e3: mov    rdi,r15
    0x223b8e6: pop    rbx
    0x223b8e7: pop    r12
    0x223b8e9: pop    r13
    0x223b8eb: pop    r14
    0x223b8ed: pop    r15
    0x223b8ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b8f4: pop    rbx
    0x223b8f5: pop    r12
    0x223b8f7: pop    r13
    0x223b8f9: pop    r14
    0x223b8fb: pop    r15
    0x223b8fd: ret
    0x223b8fe: jmp    223b902
    0x223b900: jmp    223b902
    0x223b902: mov    rbx,rax
    0x223b905: mov    rdi,r15
    0x223b908: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b90d: mov    rdi,rbx
    0x223b910: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223b820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangeImprovementReferencePropertyBuilder>
// XP2 pending 0x223b9e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangeImprovementReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x223b9e0: push   r15
    0x223b9e2: push   r14
    0x223b9e4: push   r13
    0x223b9e6: push   r12
    0x223b9e8: push   rbx
    0x223b9e9: mov    r14,rdx
    0x223b9ec: mov    r12,rsi
    0x223b9ef: mov    rbx,rdi
    0x223b9f2: mov    rax,QWORD PTR [rbx]
    0x223b9f5: mov    r15,QWORD PTR [rax+0x18]
    0x223b9f9: call   1fa5ab0 <GameCore::Definition::Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::GetPropertySql()@plt>
    0x223b9fe: mov    edx,0xffffffff
    0x223ba03: mov    rdi,rbx
    0x223ba06: mov    rsi,rax
    0x223ba09: call   r15
    0x223ba0c: mov    r15,rax
    0x223ba0f: test   r15,r15
    0x223ba12: je     223bab4
    0x223ba18: mov    rdi,r12
    0x223ba1b: call   1e537a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::begin()@plt>
    0x223ba20: mov    rbx,rax
    0x223ba23: mov    rdi,r12
    0x223ba26: call   1ed84f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::end()@plt>
    0x223ba2b: mov    r12,rax
    0x223ba2e: cmp    rbx,r12
    0x223ba31: je     223baa3
    0x223ba33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223ba40: mov    rax,QWORD PTR [r15]
    0x223ba43: mov    r13,QWORD PTR [rax+0x68]
    0x223ba47: mov    rdi,QWORD PTR [rbx]
    0x223ba4a: call   1e4b6f0 <GameCore::Definition::Improvement_BonusYieldChange::GetDatabaseRowId() const@plt>
    0x223ba4f: mov    esi,0x1
    0x223ba54: mov    rdi,r15
    0x223ba57: mov    edx,eax
    0x223ba59: call   r13
    0x223ba5c: mov    rax,QWORD PTR [r15]
    0x223ba5f: mov    rdi,r15
    0x223ba62: call   QWORD PTR [rax+0x20]
    0x223ba65: test   al,al
    0x223ba67: je     223ba91
    0x223ba69: mov    rax,QWORD PTR [r15]
    0x223ba6c: xor    esi,esi
    0x223ba6e: mov    rdi,r15
    0x223ba71: call   QWORD PTR [rax+0xf8]
    0x223ba77: mov    rdi,r14
    0x223ba7a: mov    esi,eax
    0x223ba7c: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x223ba81: test   rax,rax
    0x223ba84: je     223ba91
    0x223ba86: mov    rdi,QWORD PTR [rbx]
    0x223ba89: mov    rsi,rax
    0x223ba8c: call   1f33260 <GameCore::Definition::Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_BonusYieldChange*, GameCore::Definition::Improvement const*)@plt>
    0x223ba91: mov    rax,QWORD PTR [r15]
    0x223ba94: mov    rdi,r15
    0x223ba97: call   QWORD PTR [rax+0x38]
    0x223ba9a: add    rbx,0x8
    0x223ba9e: cmp    r12,rbx
    0x223baa1: jne    223ba40
    0x223baa3: mov    rdi,r15
    0x223baa6: pop    rbx
    0x223baa7: pop    r12
    0x223baa9: pop    r13
    0x223baab: pop    r14
    0x223baad: pop    r15
    0x223baaf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223bab4: pop    rbx
    0x223bab5: pop    r12
    0x223bab7: pop    r13
    0x223bab9: pop    r14
    0x223babb: pop    r15
    0x223babd: ret
    0x223babe: jmp    223bac2
    0x223bac0: jmp    223bac2
    0x223bac2: mov    rbx,rax
    0x223bac5: mov    rdi,r15
    0x223bac8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223bacd: mov    rdi,rbx
    0x223bad0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223b9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder>
// XP2 pending 0x223bae0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x223bae0: push   r15
    0x223bae2: push   r14
    0x223bae4: push   r13
    0x223bae6: push   r12
    0x223bae8: push   rbx
    0x223bae9: mov    r14,rdx
    0x223baec: mov    r12,rsi
    0x223baef: mov    rbx,rdi
    0x223baf2: mov    rax,QWORD PTR [rbx]
    0x223baf5: mov    r15,QWORD PTR [rax+0x18]
    0x223baf9: call   1e36bd0 <GameCore::Definition::Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x223bafe: mov    edx,0xffffffff
    0x223bb03: mov    rdi,rbx
    0x223bb06: mov    rsi,rax
    0x223bb09: call   r15
    0x223bb0c: mov    r15,rax
    0x223bb0f: test   r15,r15
    0x223bb12: je     223bbb4
    0x223bb18: mov    rdi,r12
    0x223bb1b: call   1e537a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::begin()@plt>
    0x223bb20: mov    rbx,rax
    0x223bb23: mov    rdi,r12
    0x223bb26: call   1ed84f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::end()@plt>
    0x223bb2b: mov    r12,rax
    0x223bb2e: cmp    rbx,r12
    0x223bb31: je     223bba3
    0x223bb33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223bb40: mov    rax,QWORD PTR [r15]
    0x223bb43: mov    r13,QWORD PTR [rax+0x68]
    0x223bb47: mov    rdi,QWORD PTR [rbx]
    0x223bb4a: call   1e4b6f0 <GameCore::Definition::Improvement_BonusYieldChange::GetDatabaseRowId() const@plt>
    0x223bb4f: mov    esi,0x1
    0x223bb54: mov    rdi,r15
    0x223bb57: mov    edx,eax
    0x223bb59: call   r13
    0x223bb5c: mov    rax,QWORD PTR [r15]
    0x223bb5f: mov    rdi,r15
    0x223bb62: call   QWORD PTR [rax+0x20]
    0x223bb65: test   al,al
    0x223bb67: je     223bb91
    0x223bb69: mov    rax,QWORD PTR [r15]
    0x223bb6c: xor    esi,esi
    0x223bb6e: mov    rdi,r15
    0x223bb71: call   QWORD PTR [rax+0xf8]
    0x223bb77: mov    rdi,r14
    0x223bb7a: mov    esi,eax
    0x223bb7c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x223bb81: test   rax,rax
    0x223bb84: je     223bb91
    0x223bb86: mov    rdi,QWORD PTR [rbx]
    0x223bb89: mov    rsi,rax
    0x223bb8c: call   1ee5f60 <GameCore::Definition::Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_BonusYieldChange*, GameCore::Definition::Civic const*)@plt>
    0x223bb91: mov    rax,QWORD PTR [r15]
    0x223bb94: mov    rdi,r15
    0x223bb97: call   QWORD PTR [rax+0x38]
    0x223bb9a: add    rbx,0x8
    0x223bb9e: cmp    r12,rbx
    0x223bba1: jne    223bb40
    0x223bba3: mov    rdi,r15
    0x223bba6: pop    rbx
    0x223bba7: pop    r12
    0x223bba9: pop    r13
    0x223bbab: pop    r14
    0x223bbad: pop    r15
    0x223bbaf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223bbb4: pop    rbx
    0x223bbb5: pop    r12
    0x223bbb7: pop    r13
    0x223bbb9: pop    r14
    0x223bbbb: pop    r15
    0x223bbbd: ret
    0x223bbbe: jmp    223bbc2
    0x223bbc0: jmp    223bbc2
    0x223bbc2: mov    rbx,rax
    0x223bbc5: mov    rdi,r15
    0x223bbc8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223bbcd: mov    rdi,rbx
    0x223bbd0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223bae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder>
// XP2 pending 0x223bbe0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x223bbe0: push   r15
    0x223bbe2: push   r14
    0x223bbe4: push   r13
    0x223bbe6: push   r12
    0x223bbe8: push   rbx
    0x223bbe9: mov    r14,rdx
    0x223bbec: mov    r12,rsi
    0x223bbef: mov    rbx,rdi
    0x223bbf2: mov    rax,QWORD PTR [rbx]
    0x223bbf5: mov    r15,QWORD PTR [rax+0x18]
    0x223bbf9: call   1f6ca40 <GameCore::Definition::Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x223bbfe: mov    edx,0xffffffff
    0x223bc03: mov    rdi,rbx
    0x223bc06: mov    rsi,rax
    0x223bc09: call   r15
    0x223bc0c: mov    r15,rax
    0x223bc0f: test   r15,r15
    0x223bc12: je     223bcb4
    0x223bc18: mov    rdi,r12
    0x223bc1b: call   1e537a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::begin()@plt>
    0x223bc20: mov    rbx,rax
    0x223bc23: mov    rdi,r12
    0x223bc26: call   1ed84f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::end()@plt>
    0x223bc2b: mov    r12,rax
    0x223bc2e: cmp    rbx,r12
    0x223bc31: je     223bca3
    0x223bc33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223bc40: mov    rax,QWORD PTR [r15]
    0x223bc43: mov    r13,QWORD PTR [rax+0x68]
    0x223bc47: mov    rdi,QWORD PTR [rbx]
    0x223bc4a: call   1e4b6f0 <GameCore::Definition::Improvement_BonusYieldChange::GetDatabaseRowId() const@plt>
    0x223bc4f: mov    esi,0x1
    0x223bc54: mov    rdi,r15
    0x223bc57: mov    edx,eax
    0x223bc59: call   r13
    0x223bc5c: mov    rax,QWORD PTR [r15]
    0x223bc5f: mov    rdi,r15
    0x223bc62: call   QWORD PTR [rax+0x20]
    0x223bc65: test   al,al
    0x223bc67: je     223bc91
    0x223bc69: mov    rax,QWORD PTR [r15]
    0x223bc6c: xor    esi,esi
    0x223bc6e: mov    rdi,r15
    0x223bc71: call   QWORD PTR [rax+0xf8]
    0x223bc77: mov    rdi,r14
    0x223bc7a: mov    esi,eax
    0x223bc7c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x223bc81: test   rax,rax
    0x223bc84: je     223bc91
    0x223bc86: mov    rdi,QWORD PTR [rbx]
    0x223bc89: mov    rsi,rax
    0x223bc8c: call   1e1f3d0 <GameCore::Definition::Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_BonusYieldChange*, GameCore::Definition::Technology const*)@plt>
    0x223bc91: mov    rax,QWORD PTR [r15]
    0x223bc94: mov    rdi,r15
    0x223bc97: call   QWORD PTR [rax+0x38]
    0x223bc9a: add    rbx,0x8
    0x223bc9e: cmp    r12,rbx
    0x223bca1: jne    223bc40
    0x223bca3: mov    rdi,r15
    0x223bca6: pop    rbx
    0x223bca7: pop    r12
    0x223bca9: pop    r13
    0x223bcab: pop    r14
    0x223bcad: pop    r15
    0x223bcaf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223bcb4: pop    rbx
    0x223bcb5: pop    r12
    0x223bcb7: pop    r13
    0x223bcb9: pop    r14
    0x223bcbb: pop    r15
    0x223bcbd: ret
    0x223bcbe: jmp    223bcc2
    0x223bcc0: jmp    223bcc2
    0x223bcc2: mov    rbx,rax
    0x223bcc5: mov    rdi,r15
    0x223bcc8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223bccd: mov    rdi,rbx
    0x223bcd0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223bbe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangeYieldReferencePropertyBuilder>
// XP2 pending 0x223bce0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangeYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x223bce0: push   r15
    0x223bce2: push   r14
    0x223bce4: push   r13
    0x223bce6: push   r12
    0x223bce8: push   rbx
    0x223bce9: mov    r14,rdx
    0x223bcec: mov    r12,rsi
    0x223bcef: mov    rbx,rdi
    0x223bcf2: mov    rax,QWORD PTR [rbx]
    0x223bcf5: mov    r15,QWORD PTR [rax+0x18]
    0x223bcf9: call   1eb7370 <GameCore::Definition::Improvement_BonusYieldChangeYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x223bcfe: mov    edx,0xffffffff
    0x223bd03: mov    rdi,rbx
    0x223bd06: mov    rsi,rax
    0x223bd09: call   r15
    0x223bd0c: mov    r15,rax
    0x223bd0f: test   r15,r15
    0x223bd12: je     223bdb4
    0x223bd18: mov    rdi,r12
    0x223bd1b: call   1e537a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::begin()@plt>
    0x223bd20: mov    rbx,rax
    0x223bd23: mov    rdi,r12
    0x223bd26: call   1ed84f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::end()@plt>
    0x223bd2b: mov    r12,rax
    0x223bd2e: cmp    rbx,r12
    0x223bd31: je     223bda3
    0x223bd33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223bd40: mov    rax,QWORD PTR [r15]
    0x223bd43: mov    r13,QWORD PTR [rax+0x68]
    0x223bd47: mov    rdi,QWORD PTR [rbx]
    0x223bd4a: call   1e4b6f0 <GameCore::Definition::Improvement_BonusYieldChange::GetDatabaseRowId() const@plt>
    0x223bd4f: mov    esi,0x1
    0x223bd54: mov    rdi,r15
    0x223bd57: mov    edx,eax
    0x223bd59: call   r13
    0x223bd5c: mov    rax,QWORD PTR [r15]
    0x223bd5f: mov    rdi,r15
    0x223bd62: call   QWORD PTR [rax+0x20]
    0x223bd65: test   al,al
    0x223bd67: je     223bd91
    0x223bd69: mov    rax,QWORD PTR [r15]
    0x223bd6c: xor    esi,esi
    0x223bd6e: mov    rdi,r15
    0x223bd71: call   QWORD PTR [rax+0xf8]
    0x223bd77: mov    rdi,r14
    0x223bd7a: mov    esi,eax
    0x223bd7c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x223bd81: test   rax,rax
    0x223bd84: je     223bd91
    0x223bd86: mov    rdi,QWORD PTR [rbx]
    0x223bd89: mov    rsi,rax
    0x223bd8c: call   1f27e80 <GameCore::Definition::Improvement_BonusYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_BonusYieldChange*, GameCore::Definition::Yield const*)@plt>
    0x223bd91: mov    rax,QWORD PTR [r15]
    0x223bd94: mov    rdi,r15
    0x223bd97: call   QWORD PTR [rax+0x38]
    0x223bd9a: add    rbx,0x8
    0x223bd9e: cmp    r12,rbx
    0x223bda1: jne    223bd40
    0x223bda3: mov    rdi,r15
    0x223bda6: pop    rbx
    0x223bda7: pop    r12
    0x223bda9: pop    r13
    0x223bdab: pop    r14
    0x223bdad: pop    r15
    0x223bdaf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223bdb4: pop    rbx
    0x223bdb5: pop    r12
    0x223bdb7: pop    r13
    0x223bdb9: pop    r14
    0x223bdbb: pop    r15
    0x223bdbd: ret
    0x223bdbe: jmp    223bdc2
    0x223bdc0: jmp    223bdc2
    0x223bdc2: mov    rbx,rax
    0x223bdc5: mov    rdi,r15
    0x223bdc8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223bdcd: mov    rdi,rbx
    0x223bdd0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223bce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder>
// XP2 pending 0x223be50
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x223be50: push   r15
    0x223be52: push   r14
    0x223be54: push   r13
    0x223be56: push   r12
    0x223be58: push   rbx
    0x223be59: mov    r14,rdx
    0x223be5c: mov    r12,rsi
    0x223be5f: mov    rbx,rdi
    0x223be62: mov    rax,QWORD PTR [rbx]
    0x223be65: mov    r15,QWORD PTR [rax+0x18]
    0x223be69: call   1ed8a80 <GameCore::Definition::Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::GetPropertySql()@plt>
    0x223be6e: mov    edx,0xffffffff
    0x223be73: mov    rdi,rbx
    0x223be76: mov    rsi,rax
    0x223be79: call   r15
    0x223be7c: mov    r15,rax
    0x223be7f: test   r15,r15
    0x223be82: je     223bf24
    0x223be88: mov    rdi,r12
    0x223be8b: call   1eebc60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::begin()@plt>
    0x223be90: mov    rbx,rax
    0x223be93: mov    rdi,r12
    0x223be96: call   1ef3ad0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::end()@plt>
    0x223be9b: mov    r12,rax
    0x223be9e: cmp    rbx,r12
    0x223bea1: je     223bf13
    0x223bea3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223beb0: mov    rax,QWORD PTR [r15]
    0x223beb3: mov    r13,QWORD PTR [rax+0x68]
    0x223beb7: mov    rdi,QWORD PTR [rbx]
    0x223beba: call   1f77d20 <GameCore::Definition::Improvement_InvalidAdjacentFeature::GetDatabaseRowId() const@plt>
    0x223bebf: mov    esi,0x1
    0x223bec4: mov    rdi,r15
    0x223bec7: mov    edx,eax
    0x223bec9: call   r13
    0x223becc: mov    rax,QWORD PTR [r15]
    0x223becf: mov    rdi,r15
    0x223bed2: call   QWORD PTR [rax+0x20]
    0x223bed5: test   al,al
    0x223bed7: je     223bf01
    0x223bed9: mov    rax,QWORD PTR [r15]
    0x223bedc: xor    esi,esi
    0x223bede: mov    rdi,r15
    0x223bee1: call   QWORD PTR [rax+0xf8]
    0x223bee7: mov    rdi,r14
    0x223beea: mov    esi,eax
    0x223beec: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x223bef1: test   rax,rax
    0x223bef4: je     223bf01
    0x223bef6: mov    rdi,QWORD PTR [rbx]
    0x223bef9: mov    rsi,rax
    0x223befc: call   1e23340 <GameCore::Definition::Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature*, GameCore::Definition::Feature const*)@plt>
    0x223bf01: mov    rax,QWORD PTR [r15]
    0x223bf04: mov    rdi,r15
    0x223bf07: call   QWORD PTR [rax+0x38]
    0x223bf0a: add    rbx,0x8
    0x223bf0e: cmp    r12,rbx
    0x223bf11: jne    223beb0
    0x223bf13: mov    rdi,r15
    0x223bf16: pop    rbx
    0x223bf17: pop    r12
    0x223bf19: pop    r13
    0x223bf1b: pop    r14
    0x223bf1d: pop    r15
    0x223bf1f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223bf24: pop    rbx
    0x223bf25: pop    r12
    0x223bf27: pop    r13
    0x223bf29: pop    r14
    0x223bf2b: pop    r15
    0x223bf2d: ret
    0x223bf2e: jmp    223bf32
    0x223bf30: jmp    223bf32
    0x223bf32: mov    rbx,rax
    0x223bf35: mov    rdi,r15
    0x223bf38: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223bf3d: mov    rdi,rbx
    0x223bf40: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223be50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder>
// XP2 pending 0x223bf50
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x223bf50: push   r15
    0x223bf52: push   r14
    0x223bf54: push   r13
    0x223bf56: push   r12
    0x223bf58: push   rbx
    0x223bf59: mov    r14,rdx
    0x223bf5c: mov    r12,rsi
    0x223bf5f: mov    rbx,rdi
    0x223bf62: mov    rax,QWORD PTR [rbx]
    0x223bf65: mov    r15,QWORD PTR [rax+0x18]
    0x223bf69: call   1eac360 <GameCore::Definition::Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::GetPropertySql()@plt>
    0x223bf6e: mov    edx,0xffffffff
    0x223bf73: mov    rdi,rbx
    0x223bf76: mov    rsi,rax
    0x223bf79: call   r15
    0x223bf7c: mov    r15,rax
    0x223bf7f: test   r15,r15
    0x223bf82: je     223c024
    0x223bf88: mov    rdi,r12
    0x223bf8b: call   1eebc60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::begin()@plt>
    0x223bf90: mov    rbx,rax
    0x223bf93: mov    rdi,r12
    0x223bf96: call   1ef3ad0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::end()@plt>
    0x223bf9b: mov    r12,rax
    0x223bf9e: cmp    rbx,r12
    0x223bfa1: je     223c013
    0x223bfa3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223bfb0: mov    rax,QWORD PTR [r15]
    0x223bfb3: mov    r13,QWORD PTR [rax+0x68]
    0x223bfb7: mov    rdi,QWORD PTR [rbx]
    0x223bfba: call   1f77d20 <GameCore::Definition::Improvement_InvalidAdjacentFeature::GetDatabaseRowId() const@plt>
    0x223bfbf: mov    esi,0x1
    0x223bfc4: mov    rdi,r15
    0x223bfc7: mov    edx,eax
    0x223bfc9: call   r13
    0x223bfcc: mov    rax,QWORD PTR [r15]
    0x223bfcf: mov    rdi,r15
    0x223bfd2: call   QWORD PTR [rax+0x20]
    0x223bfd5: test   al,al
    0x223bfd7: je     223c001
    0x223bfd9: mov    rax,QWORD PTR [r15]
    0x223bfdc: xor    esi,esi
    0x223bfde: mov    rdi,r15
    0x223bfe1: call   QWORD PTR [rax+0xf8]
    0x223bfe7: mov    rdi,r14
    0x223bfea: mov    esi,eax
    0x223bfec: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x223bff1: test   rax,rax
    0x223bff4: je     223c001
    0x223bff6: mov    rdi,QWORD PTR [rbx]
    0x223bff9: mov    rsi,rax
    0x223bffc: call   1f5d2b0 <GameCore::Definition::Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature*, GameCore::Definition::Improvement const*)@plt>
    0x223c001: mov    rax,QWORD PTR [r15]
    0x223c004: mov    rdi,r15
    0x223c007: call   QWORD PTR [rax+0x38]
    0x223c00a: add    rbx,0x8
    0x223c00e: cmp    r12,rbx
    0x223c011: jne    223bfb0
    0x223c013: mov    rdi,r15
    0x223c016: pop    rbx
    0x223c017: pop    r12
    0x223c019: pop    r13
    0x223c01b: pop    r14
    0x223c01d: pop    r15
    0x223c01f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c024: pop    rbx
    0x223c025: pop    r12
    0x223c027: pop    r13
    0x223c029: pop    r14
    0x223c02b: pop    r15
    0x223c02d: ret
    0x223c02e: jmp    223c032
    0x223c030: jmp    223c032
    0x223c032: mov    rbx,rax
    0x223c035: mov    rdi,r15
    0x223c038: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c03d: mov    rdi,rbx
    0x223c040: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223bf50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismImprovementReferencePropertyBuilder>
// XP2 pending 0x223c170
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismImprovementReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x223c170: push   r15
    0x223c172: push   r14
    0x223c174: push   r13
    0x223c176: push   r12
    0x223c178: push   rbx
    0x223c179: mov    r14,rdx
    0x223c17c: mov    r12,rsi
    0x223c17f: mov    rbx,rdi
    0x223c182: mov    rax,QWORD PTR [rbx]
    0x223c185: mov    r15,QWORD PTR [rax+0x18]
    0x223c189: call   1f0f970 <GameCore::Definition::Improvement_TourismImprovementReferencePropertyBuilder::GetPropertySql()@plt>
    0x223c18e: mov    edx,0xffffffff
    0x223c193: mov    rdi,rbx
    0x223c196: mov    rsi,rax
    0x223c199: call   r15
    0x223c19c: mov    r15,rax
    0x223c19f: test   r15,r15
    0x223c1a2: je     223c244
    0x223c1a8: mov    rdi,r12
    0x223c1ab: call   1fb23a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::begin()@plt>
    0x223c1b0: mov    rbx,rax
    0x223c1b3: mov    rdi,r12
    0x223c1b6: call   1e44fa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::end()@plt>
    0x223c1bb: mov    r12,rax
    0x223c1be: cmp    rbx,r12
    0x223c1c1: je     223c233
    0x223c1c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223c1d0: mov    rax,QWORD PTR [r15]
    0x223c1d3: mov    r13,QWORD PTR [rax+0x68]
    0x223c1d7: mov    rdi,QWORD PTR [rbx]
    0x223c1da: call   1faac40 <GameCore::Definition::Improvement_Tourism::GetDatabaseRowId() const@plt>
    0x223c1df: mov    esi,0x1
    0x223c1e4: mov    rdi,r15
    0x223c1e7: mov    edx,eax
    0x223c1e9: call   r13
    0x223c1ec: mov    rax,QWORD PTR [r15]
    0x223c1ef: mov    rdi,r15
    0x223c1f2: call   QWORD PTR [rax+0x20]
    0x223c1f5: test   al,al
    0x223c1f7: je     223c221
    0x223c1f9: mov    rax,QWORD PTR [r15]
    0x223c1fc: xor    esi,esi
    0x223c1fe: mov    rdi,r15
    0x223c201: call   QWORD PTR [rax+0xf8]
    0x223c207: mov    rdi,r14
    0x223c20a: mov    esi,eax
    0x223c20c: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x223c211: test   rax,rax
    0x223c214: je     223c221
    0x223c216: mov    rdi,QWORD PTR [rbx]
    0x223c219: mov    rsi,rax
    0x223c21c: call   1e9be20 <GameCore::Definition::Improvement_TourismImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Tourism*, GameCore::Definition::Improvement const*)@plt>
    0x223c221: mov    rax,QWORD PTR [r15]
    0x223c224: mov    rdi,r15
    0x223c227: call   QWORD PTR [rax+0x38]
    0x223c22a: add    rbx,0x8
    0x223c22e: cmp    r12,rbx
    0x223c231: jne    223c1d0
    0x223c233: mov    rdi,r15
    0x223c236: pop    rbx
    0x223c237: pop    r12
    0x223c239: pop    r13
    0x223c23b: pop    r14
    0x223c23d: pop    r15
    0x223c23f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c244: pop    rbx
    0x223c245: pop    r12
    0x223c247: pop    r13
    0x223c249: pop    r14
    0x223c24b: pop    r15
    0x223c24d: ret
    0x223c24e: jmp    223c252
    0x223c250: jmp    223c252
    0x223c252: mov    rbx,rax
    0x223c255: mov    rdi,r15
    0x223c258: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c25d: mov    rdi,rbx
    0x223c260: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223c170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x223c270
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x223c270: push   r15
    0x223c272: push   r14
    0x223c274: push   r13
    0x223c276: push   r12
    0x223c278: push   rbx
    0x223c279: mov    r14,rdx
    0x223c27c: mov    r12,rsi
    0x223c27f: mov    rbx,rdi
    0x223c282: mov    rax,QWORD PTR [rbx]
    0x223c285: mov    r15,QWORD PTR [rax+0x18]
    0x223c289: call   1e67f30 <GameCore::Definition::Improvement_TourismPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x223c28e: mov    edx,0xffffffff
    0x223c293: mov    rdi,rbx
    0x223c296: mov    rsi,rax
    0x223c299: call   r15
    0x223c29c: mov    r15,rax
    0x223c29f: test   r15,r15
    0x223c2a2: je     223c344
    0x223c2a8: mov    rdi,r12
    0x223c2ab: call   1fb23a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::begin()@plt>
    0x223c2b0: mov    rbx,rax
    0x223c2b3: mov    rdi,r12
    0x223c2b6: call   1e44fa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::end()@plt>
    0x223c2bb: mov    r12,rax
    0x223c2be: cmp    rbx,r12
    0x223c2c1: je     223c333
    0x223c2c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223c2d0: mov    rax,QWORD PTR [r15]
    0x223c2d3: mov    r13,QWORD PTR [rax+0x68]
    0x223c2d7: mov    rdi,QWORD PTR [rbx]
    0x223c2da: call   1faac40 <GameCore::Definition::Improvement_Tourism::GetDatabaseRowId() const@plt>
    0x223c2df: mov    esi,0x1
    0x223c2e4: mov    rdi,r15
    0x223c2e7: mov    edx,eax
    0x223c2e9: call   r13
    0x223c2ec: mov    rax,QWORD PTR [r15]
    0x223c2ef: mov    rdi,r15
    0x223c2f2: call   QWORD PTR [rax+0x20]
    0x223c2f5: test   al,al
    0x223c2f7: je     223c321
    0x223c2f9: mov    rax,QWORD PTR [r15]
    0x223c2fc: xor    esi,esi
    0x223c2fe: mov    rdi,r15
    0x223c301: call   QWORD PTR [rax+0xf8]
    0x223c307: mov    rdi,r14
    0x223c30a: mov    esi,eax
    0x223c30c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x223c311: test   rax,rax
    0x223c314: je     223c321
    0x223c316: mov    rdi,QWORD PTR [rbx]
    0x223c319: mov    rsi,rax
    0x223c31c: call   1e85690 <GameCore::Definition::Improvement_TourismPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Tourism*, GameCore::Definition::Civic const*)@plt>
    0x223c321: mov    rax,QWORD PTR [r15]
    0x223c324: mov    rdi,r15
    0x223c327: call   QWORD PTR [rax+0x38]
    0x223c32a: add    rbx,0x8
    0x223c32e: cmp    r12,rbx
    0x223c331: jne    223c2d0
    0x223c333: mov    rdi,r15
    0x223c336: pop    rbx
    0x223c337: pop    r12
    0x223c339: pop    r13
    0x223c33b: pop    r14
    0x223c33d: pop    r15
    0x223c33f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c344: pop    rbx
    0x223c345: pop    r12
    0x223c347: pop    r13
    0x223c349: pop    r14
    0x223c34b: pop    r15
    0x223c34d: ret
    0x223c34e: jmp    223c352
    0x223c350: jmp    223c352
    0x223c352: mov    rbx,rax
    0x223c355: mov    rdi,r15
    0x223c358: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c35d: mov    rdi,rbx
    0x223c360: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223c270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismPrereqTechReferencePropertyBuilder>
// XP2 pending 0x223c370
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x223c370: push   r15
    0x223c372: push   r14
    0x223c374: push   r13
    0x223c376: push   r12
    0x223c378: push   rbx
    0x223c379: mov    r14,rdx
    0x223c37c: mov    r12,rsi
    0x223c37f: mov    rbx,rdi
    0x223c382: mov    rax,QWORD PTR [rbx]
    0x223c385: mov    r15,QWORD PTR [rax+0x18]
    0x223c389: call   1fb7450 <GameCore::Definition::Improvement_TourismPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x223c38e: mov    edx,0xffffffff
    0x223c393: mov    rdi,rbx
    0x223c396: mov    rsi,rax
    0x223c399: call   r15
    0x223c39c: mov    r15,rax
    0x223c39f: test   r15,r15
    0x223c3a2: je     223c444
    0x223c3a8: mov    rdi,r12
    0x223c3ab: call   1fb23a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::begin()@plt>
    0x223c3b0: mov    rbx,rax
    0x223c3b3: mov    rdi,r12
    0x223c3b6: call   1e44fa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::end()@plt>
    0x223c3bb: mov    r12,rax
    0x223c3be: cmp    rbx,r12
    0x223c3c1: je     223c433
    0x223c3c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223c3d0: mov    rax,QWORD PTR [r15]
    0x223c3d3: mov    r13,QWORD PTR [rax+0x68]
    0x223c3d7: mov    rdi,QWORD PTR [rbx]
    0x223c3da: call   1faac40 <GameCore::Definition::Improvement_Tourism::GetDatabaseRowId() const@plt>
    0x223c3df: mov    esi,0x1
    0x223c3e4: mov    rdi,r15
    0x223c3e7: mov    edx,eax
    0x223c3e9: call   r13
    0x223c3ec: mov    rax,QWORD PTR [r15]
    0x223c3ef: mov    rdi,r15
    0x223c3f2: call   QWORD PTR [rax+0x20]
    0x223c3f5: test   al,al
    0x223c3f7: je     223c421
    0x223c3f9: mov    rax,QWORD PTR [r15]
    0x223c3fc: xor    esi,esi
    0x223c3fe: mov    rdi,r15
    0x223c401: call   QWORD PTR [rax+0xf8]
    0x223c407: mov    rdi,r14
    0x223c40a: mov    esi,eax
    0x223c40c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x223c411: test   rax,rax
    0x223c414: je     223c421
    0x223c416: mov    rdi,QWORD PTR [rbx]
    0x223c419: mov    rsi,rax
    0x223c41c: call   1e54470 <GameCore::Definition::Improvement_TourismPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Tourism*, GameCore::Definition::Technology const*)@plt>
    0x223c421: mov    rax,QWORD PTR [r15]
    0x223c424: mov    rdi,r15
    0x223c427: call   QWORD PTR [rax+0x38]
    0x223c42a: add    rbx,0x8
    0x223c42e: cmp    r12,rbx
    0x223c431: jne    223c3d0
    0x223c433: mov    rdi,r15
    0x223c436: pop    rbx
    0x223c437: pop    r12
    0x223c439: pop    r13
    0x223c43b: pop    r14
    0x223c43d: pop    r15
    0x223c43f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c444: pop    rbx
    0x223c445: pop    r12
    0x223c447: pop    r13
    0x223c449: pop    r14
    0x223c44b: pop    r15
    0x223c44d: ret
    0x223c44e: jmp    223c452
    0x223c450: jmp    223c452
    0x223c452: mov    rbx,rax
    0x223c455: mov    rdi,r15
    0x223c458: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c45d: mov    rdi,rbx
    0x223c460: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223c370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder>
// XP2 pending 0x223c4e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x223c4e0: push   r15
    0x223c4e2: push   r14
    0x223c4e4: push   r13
    0x223c4e6: push   r12
    0x223c4e8: push   rbx
    0x223c4e9: mov    r14,rdx
    0x223c4ec: mov    r12,rsi
    0x223c4ef: mov    rbx,rdi
    0x223c4f2: mov    rax,QWORD PTR [rbx]
    0x223c4f5: mov    r15,QWORD PTR [rax+0x18]
    0x223c4f9: call   1f53a10 <GameCore::Definition::Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::GetPropertySql()@plt>
    0x223c4fe: mov    edx,0xffffffff
    0x223c503: mov    rdi,rbx
    0x223c506: mov    rsi,rax
    0x223c509: call   r15
    0x223c50c: mov    r15,rax
    0x223c50f: test   r15,r15
    0x223c512: je     223c5b4
    0x223c518: mov    rdi,r12
    0x223c51b: call   1e54330 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::begin()@plt>
    0x223c520: mov    rbx,rax
    0x223c523: mov    rdi,r12
    0x223c526: call   1e7c9a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::end()@plt>
    0x223c52b: mov    r12,rax
    0x223c52e: cmp    rbx,r12
    0x223c531: je     223c5a3
    0x223c533: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223c540: mov    rax,QWORD PTR [r15]
    0x223c543: mov    r13,QWORD PTR [rax+0x68]
    0x223c547: mov    rdi,QWORD PTR [rbx]
    0x223c54a: call   1f9ee50 <GameCore::Definition::Improvement_ValidAdjacentResource::GetDatabaseRowId() const@plt>
    0x223c54f: mov    esi,0x1
    0x223c554: mov    rdi,r15
    0x223c557: mov    edx,eax
    0x223c559: call   r13
    0x223c55c: mov    rax,QWORD PTR [r15]
    0x223c55f: mov    rdi,r15
    0x223c562: call   QWORD PTR [rax+0x20]
    0x223c565: test   al,al
    0x223c567: je     223c591
    0x223c569: mov    rax,QWORD PTR [r15]
    0x223c56c: xor    esi,esi
    0x223c56e: mov    rdi,r15
    0x223c571: call   QWORD PTR [rax+0xf8]
    0x223c577: mov    rdi,r14
    0x223c57a: mov    esi,eax
    0x223c57c: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x223c581: test   rax,rax
    0x223c584: je     223c591
    0x223c586: mov    rdi,QWORD PTR [rbx]
    0x223c589: mov    rsi,rax
    0x223c58c: call   1f48810 <GameCore::Definition::Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource*, GameCore::Definition::Improvement const*)@plt>
    0x223c591: mov    rax,QWORD PTR [r15]
    0x223c594: mov    rdi,r15
    0x223c597: call   QWORD PTR [rax+0x38]
    0x223c59a: add    rbx,0x8
    0x223c59e: cmp    r12,rbx
    0x223c5a1: jne    223c540
    0x223c5a3: mov    rdi,r15
    0x223c5a6: pop    rbx
    0x223c5a7: pop    r12
    0x223c5a9: pop    r13
    0x223c5ab: pop    r14
    0x223c5ad: pop    r15
    0x223c5af: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c5b4: pop    rbx
    0x223c5b5: pop    r12
    0x223c5b7: pop    r13
    0x223c5b9: pop    r14
    0x223c5bb: pop    r15
    0x223c5bd: ret
    0x223c5be: jmp    223c5c2
    0x223c5c0: jmp    223c5c2
    0x223c5c2: mov    rbx,rax
    0x223c5c5: mov    rdi,r15
    0x223c5c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c5cd: mov    rdi,rbx
    0x223c5d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223c4e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder>
// XP2 pending 0x223c5e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x223c5e0: push   r15
    0x223c5e2: push   r14
    0x223c5e4: push   r13
    0x223c5e6: push   r12
    0x223c5e8: push   rbx
    0x223c5e9: mov    r14,rdx
    0x223c5ec: mov    r12,rsi
    0x223c5ef: mov    rbx,rdi
    0x223c5f2: mov    rax,QWORD PTR [rbx]
    0x223c5f5: mov    r15,QWORD PTR [rax+0x18]
    0x223c5f9: call   1e85d10 <GameCore::Definition::Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x223c5fe: mov    edx,0xffffffff
    0x223c603: mov    rdi,rbx
    0x223c606: mov    rsi,rax
    0x223c609: call   r15
    0x223c60c: mov    r15,rax
    0x223c60f: test   r15,r15
    0x223c612: je     223c6b4
    0x223c618: mov    rdi,r12
    0x223c61b: call   1e54330 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::begin()@plt>
    0x223c620: mov    rbx,rax
    0x223c623: mov    rdi,r12
    0x223c626: call   1e7c9a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::end()@plt>
    0x223c62b: mov    r12,rax
    0x223c62e: cmp    rbx,r12
    0x223c631: je     223c6a3
    0x223c633: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223c640: mov    rax,QWORD PTR [r15]
    0x223c643: mov    r13,QWORD PTR [rax+0x68]
    0x223c647: mov    rdi,QWORD PTR [rbx]
    0x223c64a: call   1f9ee50 <GameCore::Definition::Improvement_ValidAdjacentResource::GetDatabaseRowId() const@plt>
    0x223c64f: mov    esi,0x1
    0x223c654: mov    rdi,r15
    0x223c657: mov    edx,eax
    0x223c659: call   r13
    0x223c65c: mov    rax,QWORD PTR [r15]
    0x223c65f: mov    rdi,r15
    0x223c662: call   QWORD PTR [rax+0x20]
    0x223c665: test   al,al
    0x223c667: je     223c691
    0x223c669: mov    rax,QWORD PTR [r15]
    0x223c66c: xor    esi,esi
    0x223c66e: mov    rdi,r15
    0x223c671: call   QWORD PTR [rax+0xf8]
    0x223c677: mov    rdi,r14
    0x223c67a: mov    esi,eax
    0x223c67c: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x223c681: test   rax,rax
    0x223c684: je     223c691
    0x223c686: mov    rdi,QWORD PTR [rbx]
    0x223c689: mov    rsi,rax
    0x223c68c: call   1e42fe0 <GameCore::Definition::Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource*, GameCore::Definition::Resource const*)@plt>
    0x223c691: mov    rax,QWORD PTR [r15]
    0x223c694: mov    rdi,r15
    0x223c697: call   QWORD PTR [rax+0x38]
    0x223c69a: add    rbx,0x8
    0x223c69e: cmp    r12,rbx
    0x223c6a1: jne    223c640
    0x223c6a3: mov    rdi,r15
    0x223c6a6: pop    rbx
    0x223c6a7: pop    r12
    0x223c6a9: pop    r13
    0x223c6ab: pop    r14
    0x223c6ad: pop    r15
    0x223c6af: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c6b4: pop    rbx
    0x223c6b5: pop    r12
    0x223c6b7: pop    r13
    0x223c6b9: pop    r14
    0x223c6bb: pop    r15
    0x223c6bd: ret
    0x223c6be: jmp    223c6c2
    0x223c6c0: jmp    223c6c2
    0x223c6c2: mov    rbx,rax
    0x223c6c5: mov    rdi,r15
    0x223c6c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c6cd: mov    rdi,rbx
    0x223c6d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223c5e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder>
// XP2 pending 0x223c750
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x223c750: push   r15
    0x223c752: push   r14
    0x223c754: push   r13
    0x223c756: push   r12
    0x223c758: push   rbx
    0x223c759: mov    r14,rdx
    0x223c75c: mov    r12,rsi
    0x223c75f: mov    rbx,rdi
    0x223c762: mov    rax,QWORD PTR [rbx]
    0x223c765: mov    r15,QWORD PTR [rax+0x18]
    0x223c769: call   1e5ee90 <GameCore::Definition::Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::GetPropertySql()@plt>
    0x223c76e: mov    edx,0xffffffff
    0x223c773: mov    rdi,rbx
    0x223c776: mov    rsi,rax
    0x223c779: call   r15
    0x223c77c: mov    r15,rax
    0x223c77f: test   r15,r15
    0x223c782: je     223c824
    0x223c788: mov    rdi,r12
    0x223c78b: call   1f122c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::begin()@plt>
    0x223c790: mov    rbx,rax
    0x223c793: mov    rdi,r12
    0x223c796: call   1e43ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::end()@plt>
    0x223c79b: mov    r12,rax
    0x223c79e: cmp    rbx,r12
    0x223c7a1: je     223c813
    0x223c7a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223c7b0: mov    rax,QWORD PTR [r15]
    0x223c7b3: mov    r13,QWORD PTR [rax+0x68]
    0x223c7b7: mov    rdi,QWORD PTR [rbx]
    0x223c7ba: call   1e7ba20 <GameCore::Definition::Improvement_ValidAdjacentTerrain::GetDatabaseRowId() const@plt>
    0x223c7bf: mov    esi,0x1
    0x223c7c4: mov    rdi,r15
    0x223c7c7: mov    edx,eax
    0x223c7c9: call   r13
    0x223c7cc: mov    rax,QWORD PTR [r15]
    0x223c7cf: mov    rdi,r15
    0x223c7d2: call   QWORD PTR [rax+0x20]
    0x223c7d5: test   al,al
    0x223c7d7: je     223c801
    0x223c7d9: mov    rax,QWORD PTR [r15]
    0x223c7dc: xor    esi,esi
    0x223c7de: mov    rdi,r15
    0x223c7e1: call   QWORD PTR [rax+0xf8]
    0x223c7e7: mov    rdi,r14
    0x223c7ea: mov    esi,eax
    0x223c7ec: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x223c7f1: test   rax,rax
    0x223c7f4: je     223c801
    0x223c7f6: mov    rdi,QWORD PTR [rbx]
    0x223c7f9: mov    rsi,rax
    0x223c7fc: call   1e60c00 <GameCore::Definition::Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain*, GameCore::Definition::Improvement const*)@plt>
    0x223c801: mov    rax,QWORD PTR [r15]
    0x223c804: mov    rdi,r15
    0x223c807: call   QWORD PTR [rax+0x38]
    0x223c80a: add    rbx,0x8
    0x223c80e: cmp    r12,rbx
    0x223c811: jne    223c7b0
    0x223c813: mov    rdi,r15
    0x223c816: pop    rbx
    0x223c817: pop    r12
    0x223c819: pop    r13
    0x223c81b: pop    r14
    0x223c81d: pop    r15
    0x223c81f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c824: pop    rbx
    0x223c825: pop    r12
    0x223c827: pop    r13
    0x223c829: pop    r14
    0x223c82b: pop    r15
    0x223c82d: ret
    0x223c82e: jmp    223c832
    0x223c830: jmp    223c832
    0x223c832: mov    rbx,rax
    0x223c835: mov    rdi,r15
    0x223c838: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c83d: mov    rdi,rbx
    0x223c840: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223c750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder>
// XP2 pending 0x223c850
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x223c850: push   r15
    0x223c852: push   r14
    0x223c854: push   r13
    0x223c856: push   r12
    0x223c858: push   rbx
    0x223c859: mov    r14,rdx
    0x223c85c: mov    r12,rsi
    0x223c85f: mov    rbx,rdi
    0x223c862: mov    rax,QWORD PTR [rbx]
    0x223c865: mov    r15,QWORD PTR [rax+0x18]
    0x223c869: call   1e0e0b0 <GameCore::Definition::Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::GetPropertySql()@plt>
    0x223c86e: mov    edx,0xffffffff
    0x223c873: mov    rdi,rbx
    0x223c876: mov    rsi,rax
    0x223c879: call   r15
    0x223c87c: mov    r15,rax
    0x223c87f: test   r15,r15
    0x223c882: je     223c924
    0x223c888: mov    rdi,r12
    0x223c88b: call   1f122c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::begin()@plt>
    0x223c890: mov    rbx,rax
    0x223c893: mov    rdi,r12
    0x223c896: call   1e43ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::end()@plt>
    0x223c89b: mov    r12,rax
    0x223c89e: cmp    rbx,r12
    0x223c8a1: je     223c913
    0x223c8a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223c8b0: mov    rax,QWORD PTR [r15]
    0x223c8b3: mov    r13,QWORD PTR [rax+0x68]
    0x223c8b7: mov    rdi,QWORD PTR [rbx]
    0x223c8ba: call   1e7ba20 <GameCore::Definition::Improvement_ValidAdjacentTerrain::GetDatabaseRowId() const@plt>
    0x223c8bf: mov    esi,0x1
    0x223c8c4: mov    rdi,r15
    0x223c8c7: mov    edx,eax
    0x223c8c9: call   r13
    0x223c8cc: mov    rax,QWORD PTR [r15]
    0x223c8cf: mov    rdi,r15
    0x223c8d2: call   QWORD PTR [rax+0x20]
    0x223c8d5: test   al,al
    0x223c8d7: je     223c901
    0x223c8d9: mov    rax,QWORD PTR [r15]
    0x223c8dc: xor    esi,esi
    0x223c8de: mov    rdi,r15
    0x223c8e1: call   QWORD PTR [rax+0xf8]
    0x223c8e7: mov    rdi,r14
    0x223c8ea: mov    esi,eax
    0x223c8ec: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x223c8f1: test   rax,rax
    0x223c8f4: je     223c901
    0x223c8f6: mov    rdi,QWORD PTR [rbx]
    0x223c8f9: mov    rsi,rax
    0x223c8fc: call   1f1de50 <GameCore::Definition::Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain*, GameCore::Definition::Terrain const*)@plt>
    0x223c901: mov    rax,QWORD PTR [r15]
    0x223c904: mov    rdi,r15
    0x223c907: call   QWORD PTR [rax+0x38]
    0x223c90a: add    rbx,0x8
    0x223c90e: cmp    r12,rbx
    0x223c911: jne    223c8b0
    0x223c913: mov    rdi,r15
    0x223c916: pop    rbx
    0x223c917: pop    r12
    0x223c919: pop    r13
    0x223c91b: pop    r14
    0x223c91d: pop    r15
    0x223c91f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c924: pop    rbx
    0x223c925: pop    r12
    0x223c927: pop    r13
    0x223c929: pop    r14
    0x223c92b: pop    r15
    0x223c92d: ret
    0x223c92e: jmp    223c932
    0x223c930: jmp    223c932
    0x223c932: mov    rbx,rax
    0x223c935: mov    rdi,r15
    0x223c938: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223c93d: mov    rdi,rbx
    0x223c940: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223c850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidBuildUnitUnitReferencePropertyBuilder>
// XP2 pending 0x223c9e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidBuildUnitUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x223c9e0: push   r15
    0x223c9e2: push   r14
    0x223c9e4: push   r13
    0x223c9e6: push   r12
    0x223c9e8: push   rbx
    0x223c9e9: mov    r14,rdx
    0x223c9ec: mov    r12,rsi
    0x223c9ef: mov    rbx,rdi
    0x223c9f2: mov    rax,QWORD PTR [rbx]
    0x223c9f5: mov    r15,QWORD PTR [rax+0x18]
    0x223c9f9: call   1e8eb40 <GameCore::Definition::Improvement_ValidBuildUnitUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x223c9fe: mov    edx,0xffffffff
    0x223ca03: mov    rdi,rbx
    0x223ca06: mov    rsi,rax
    0x223ca09: call   r15
    0x223ca0c: mov    r15,rax
    0x223ca0f: test   r15,r15
    0x223ca12: je     223cab4
    0x223ca18: mov    rdi,r12
    0x223ca1b: call   1f1a7f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>::begin()@plt>
    0x223ca20: mov    rbx,rax
    0x223ca23: mov    rdi,r12
    0x223ca26: call   1e536a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>::end()@plt>
    0x223ca2b: mov    r12,rax
    0x223ca2e: cmp    rbx,r12
    0x223ca31: je     223caa3
    0x223ca33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223ca40: mov    rax,QWORD PTR [r15]
    0x223ca43: mov    r13,QWORD PTR [rax+0x68]
    0x223ca47: mov    rdi,QWORD PTR [rbx]
    0x223ca4a: call   1f453c0 <GameCore::Definition::Improvement_ValidBuildUnit::GetDatabaseRowId() const@plt>
    0x223ca4f: mov    esi,0x1
    0x223ca54: mov    rdi,r15
    0x223ca57: mov    edx,eax
    0x223ca59: call   r13
    0x223ca5c: mov    rax,QWORD PTR [r15]
    0x223ca5f: mov    rdi,r15
    0x223ca62: call   QWORD PTR [rax+0x20]
    0x223ca65: test   al,al
    0x223ca67: je     223ca91
    0x223ca69: mov    rax,QWORD PTR [r15]
    0x223ca6c: xor    esi,esi
    0x223ca6e: mov    rdi,r15
    0x223ca71: call   QWORD PTR [rax+0xf8]
    0x223ca77: mov    rdi,r14
    0x223ca7a: mov    esi,eax
    0x223ca7c: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x223ca81: test   rax,rax
    0x223ca84: je     223ca91
    0x223ca86: mov    rdi,QWORD PTR [rbx]
    0x223ca89: mov    rsi,rax
    0x223ca8c: call   1e05c30 <GameCore::Definition::Improvement_ValidBuildUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidBuildUnit*, GameCore::Definition::Unit const*)@plt>
    0x223ca91: mov    rax,QWORD PTR [r15]
    0x223ca94: mov    rdi,r15
    0x223ca97: call   QWORD PTR [rax+0x38]
    0x223ca9a: add    rbx,0x8
    0x223ca9e: cmp    r12,rbx
    0x223caa1: jne    223ca40
    0x223caa3: mov    rdi,r15
    0x223caa6: pop    rbx
    0x223caa7: pop    r12
    0x223caa9: pop    r13
    0x223caab: pop    r14
    0x223caad: pop    r15
    0x223caaf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223cab4: pop    rbx
    0x223cab5: pop    r12
    0x223cab7: pop    r13
    0x223cab9: pop    r14
    0x223cabb: pop    r15
    0x223cabd: ret
    0x223cabe: jmp    223cac2
    0x223cac0: jmp    223cac2
    0x223cac2: mov    rbx,rax
    0x223cac5: mov    rdi,r15
    0x223cac8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223cacd: mov    rdi,rbx
    0x223cad0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223c9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeatureFeatureReferencePropertyBuilder>
// XP2 pending 0x223cb80
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeatureFeatureReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x223cb80: push   r15
    0x223cb82: push   r14
    0x223cb84: push   r13
    0x223cb86: push   r12
    0x223cb88: push   rbx
    0x223cb89: mov    r14,rdx
    0x223cb8c: mov    r12,rsi
    0x223cb8f: mov    rbx,rdi
    0x223cb92: mov    rax,QWORD PTR [rbx]
    0x223cb95: mov    r15,QWORD PTR [rax+0x18]
    0x223cb99: call   1e6fec0 <GameCore::Definition::Improvement_ValidFeatureFeatureReferencePropertyBuilder::GetPropertySql()@plt>
    0x223cb9e: mov    edx,0xffffffff
    0x223cba3: mov    rdi,rbx
    0x223cba6: mov    rsi,rax
    0x223cba9: call   r15
    0x223cbac: mov    r15,rax
    0x223cbaf: test   r15,r15
    0x223cbb2: je     223cc54
    0x223cbb8: mov    rdi,r12
    0x223cbbb: call   1e95800 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::begin()@plt>
    0x223cbc0: mov    rbx,rax
    0x223cbc3: mov    rdi,r12
    0x223cbc6: call   1ec8980 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::end()@plt>
    0x223cbcb: mov    r12,rax
    0x223cbce: cmp    rbx,r12
    0x223cbd1: je     223cc43
    0x223cbd3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223cbe0: mov    rax,QWORD PTR [r15]
    0x223cbe3: mov    r13,QWORD PTR [rax+0x68]
    0x223cbe7: mov    rdi,QWORD PTR [rbx]
    0x223cbea: call   1e3d740 <GameCore::Definition::Improvement_ValidFeature::GetDatabaseRowId() const@plt>
    0x223cbef: mov    esi,0x1
    0x223cbf4: mov    rdi,r15
    0x223cbf7: mov    edx,eax
    0x223cbf9: call   r13
    0x223cbfc: mov    rax,QWORD PTR [r15]
    0x223cbff: mov    rdi,r15
    0x223cc02: call   QWORD PTR [rax+0x20]
    0x223cc05: test   al,al
    0x223cc07: je     223cc31
    0x223cc09: mov    rax,QWORD PTR [r15]
    0x223cc0c: xor    esi,esi
    0x223cc0e: mov    rdi,r15
    0x223cc11: call   QWORD PTR [rax+0xf8]
    0x223cc17: mov    rdi,r14
    0x223cc1a: mov    esi,eax
    0x223cc1c: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x223cc21: test   rax,rax
    0x223cc24: je     223cc31
    0x223cc26: mov    rdi,QWORD PTR [rbx]
    0x223cc29: mov    rsi,rax
    0x223cc2c: call   1e9a0a0 <GameCore::Definition::Improvement_ValidFeatureFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature*, GameCore::Definition::Feature const*)@plt>
    0x223cc31: mov    rax,QWORD PTR [r15]
    0x223cc34: mov    rdi,r15
    0x223cc37: call   QWORD PTR [rax+0x38]
    0x223cc3a: add    rbx,0x8
    0x223cc3e: cmp    r12,rbx
    0x223cc41: jne    223cbe0
    0x223cc43: mov    rdi,r15
    0x223cc46: pop    rbx
    0x223cc47: pop    r12
    0x223cc49: pop    r13
    0x223cc4b: pop    r14
    0x223cc4d: pop    r15
    0x223cc4f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223cc54: pop    rbx
    0x223cc55: pop    r12
    0x223cc57: pop    r13
    0x223cc59: pop    r14
    0x223cc5b: pop    r15
    0x223cc5d: ret
    0x223cc5e: jmp    223cc62
    0x223cc60: jmp    223cc62
    0x223cc62: mov    rbx,rax
    0x223cc65: mov    rdi,r15
    0x223cc68: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223cc6d: mov    rdi,rbx
    0x223cc70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223cb80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder>
// XP2 pending 0x223cc80
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x223cc80: push   r15
    0x223cc82: push   r14
    0x223cc84: push   r13
    0x223cc86: push   r12
    0x223cc88: push   rbx
    0x223cc89: mov    r14,rdx
    0x223cc8c: mov    r12,rsi
    0x223cc8f: mov    rbx,rdi
    0x223cc92: mov    rax,QWORD PTR [rbx]
    0x223cc95: mov    r15,QWORD PTR [rax+0x18]
    0x223cc99: call   1f43180 <GameCore::Definition::Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x223cc9e: mov    edx,0xffffffff
    0x223cca3: mov    rdi,rbx
    0x223cca6: mov    rsi,rax
    0x223cca9: call   r15
    0x223ccac: mov    r15,rax
    0x223ccaf: test   r15,r15
    0x223ccb2: je     223cd54
    0x223ccb8: mov    rdi,r12
    0x223ccbb: call   1e95800 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::begin()@plt>
    0x223ccc0: mov    rbx,rax
    0x223ccc3: mov    rdi,r12
    0x223ccc6: call   1ec8980 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::end()@plt>
    0x223cccb: mov    r12,rax
    0x223ccce: cmp    rbx,r12
    0x223ccd1: je     223cd43
    0x223ccd3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223cce0: mov    rax,QWORD PTR [r15]
    0x223cce3: mov    r13,QWORD PTR [rax+0x68]
    0x223cce7: mov    rdi,QWORD PTR [rbx]
    0x223ccea: call   1e3d740 <GameCore::Definition::Improvement_ValidFeature::GetDatabaseRowId() const@plt>
    0x223ccef: mov    esi,0x1
    0x223ccf4: mov    rdi,r15
    0x223ccf7: mov    edx,eax
    0x223ccf9: call   r13
    0x223ccfc: mov    rax,QWORD PTR [r15]
    0x223ccff: mov    rdi,r15
    0x223cd02: call   QWORD PTR [rax+0x20]
    0x223cd05: test   al,al
    0x223cd07: je     223cd31
    0x223cd09: mov    rax,QWORD PTR [r15]
    0x223cd0c: xor    esi,esi
    0x223cd0e: mov    rdi,r15
    0x223cd11: call   QWORD PTR [rax+0xf8]
    0x223cd17: mov    rdi,r14
    0x223cd1a: mov    esi,eax
    0x223cd1c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x223cd21: test   rax,rax
    0x223cd24: je     223cd31
    0x223cd26: mov    rdi,QWORD PTR [rbx]
    0x223cd29: mov    rsi,rax
    0x223cd2c: call   1fa9e70 <GameCore::Definition::Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature*, GameCore::Definition::Civic const*)@plt>
    0x223cd31: mov    rax,QWORD PTR [r15]
    0x223cd34: mov    rdi,r15
    0x223cd37: call   QWORD PTR [rax+0x38]
    0x223cd3a: add    rbx,0x8
    0x223cd3e: cmp    r12,rbx
    0x223cd41: jne    223cce0
    0x223cd43: mov    rdi,r15
    0x223cd46: pop    rbx
    0x223cd47: pop    r12
    0x223cd49: pop    r13
    0x223cd4b: pop    r14
    0x223cd4d: pop    r15
    0x223cd4f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223cd54: pop    rbx
    0x223cd55: pop    r12
    0x223cd57: pop    r13
    0x223cd59: pop    r14
    0x223cd5b: pop    r15
    0x223cd5d: ret
    0x223cd5e: jmp    223cd62
    0x223cd60: jmp    223cd62
    0x223cd62: mov    rbx,rax
    0x223cd65: mov    rdi,r15
    0x223cd68: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223cd6d: mov    rdi,rbx
    0x223cd70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223cc80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeaturePrereqTechReferencePropertyBuilder>
// XP2 pending 0x223cd80
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeaturePrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x223cd80: push   r15
    0x223cd82: push   r14
    0x223cd84: push   r13
    0x223cd86: push   r12
    0x223cd88: push   rbx
    0x223cd89: mov    r14,rdx
    0x223cd8c: mov    r12,rsi
    0x223cd8f: mov    rbx,rdi
    0x223cd92: mov    rax,QWORD PTR [rbx]
    0x223cd95: mov    r15,QWORD PTR [rax+0x18]
    0x223cd99: call   1f47c40 <GameCore::Definition::Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x223cd9e: mov    edx,0xffffffff
    0x223cda3: mov    rdi,rbx
    0x223cda6: mov    rsi,rax
    0x223cda9: call   r15
    0x223cdac: mov    r15,rax
    0x223cdaf: test   r15,r15
    0x223cdb2: je     223ce54
    0x223cdb8: mov    rdi,r12
    0x223cdbb: call   1e95800 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::begin()@plt>
    0x223cdc0: mov    rbx,rax
    0x223cdc3: mov    rdi,r12
    0x223cdc6: call   1ec8980 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::end()@plt>
    0x223cdcb: mov    r12,rax
    0x223cdce: cmp    rbx,r12
    0x223cdd1: je     223ce43
    0x223cdd3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223cde0: mov    rax,QWORD PTR [r15]
    0x223cde3: mov    r13,QWORD PTR [rax+0x68]
    0x223cde7: mov    rdi,QWORD PTR [rbx]
    0x223cdea: call   1e3d740 <GameCore::Definition::Improvement_ValidFeature::GetDatabaseRowId() const@plt>
    0x223cdef: mov    esi,0x1
    0x223cdf4: mov    rdi,r15
    0x223cdf7: mov    edx,eax
    0x223cdf9: call   r13
    0x223cdfc: mov    rax,QWORD PTR [r15]
    0x223cdff: mov    rdi,r15
    0x223ce02: call   QWORD PTR [rax+0x20]
    0x223ce05: test   al,al
    0x223ce07: je     223ce31
    0x223ce09: mov    rax,QWORD PTR [r15]
    0x223ce0c: xor    esi,esi
    0x223ce0e: mov    rdi,r15
    0x223ce11: call   QWORD PTR [rax+0xf8]
    0x223ce17: mov    rdi,r14
    0x223ce1a: mov    esi,eax
    0x223ce1c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x223ce21: test   rax,rax
    0x223ce24: je     223ce31
    0x223ce26: mov    rdi,QWORD PTR [rbx]
    0x223ce29: mov    rsi,rax
    0x223ce2c: call   1f39c20 <GameCore::Definition::Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature*, GameCore::Definition::Technology const*)@plt>
    0x223ce31: mov    rax,QWORD PTR [r15]
    0x223ce34: mov    rdi,r15
    0x223ce37: call   QWORD PTR [rax+0x38]
    0x223ce3a: add    rbx,0x8
    0x223ce3e: cmp    r12,rbx
    0x223ce41: jne    223cde0
    0x223ce43: mov    rdi,r15
    0x223ce46: pop    rbx
    0x223ce47: pop    r12
    0x223ce49: pop    r13
    0x223ce4b: pop    r14
    0x223ce4d: pop    r15
    0x223ce4f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ce54: pop    rbx
    0x223ce55: pop    r12
    0x223ce57: pop    r13
    0x223ce59: pop    r14
    0x223ce5b: pop    r15
    0x223ce5d: ret
    0x223ce5e: jmp    223ce62
    0x223ce60: jmp    223ce62
    0x223ce62: mov    rbx,rax
    0x223ce65: mov    rdi,r15
    0x223ce68: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ce6d: mov    rdi,rbx
    0x223ce70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223cd80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder>
// XP2 pending 0x223cf00
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x223cf00: push   r15
    0x223cf02: push   r14
    0x223cf04: push   r13
    0x223cf06: push   r12
    0x223cf08: push   rbx
    0x223cf09: mov    r14,rdx
    0x223cf0c: mov    r12,rsi
    0x223cf0f: mov    rbx,rdi
    0x223cf12: mov    rax,QWORD PTR [rbx]
    0x223cf15: mov    r15,QWORD PTR [rax+0x18]
    0x223cf19: call   1ed83a0 <GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder::GetPropertySql()@plt>
    0x223cf1e: mov    edx,0xffffffff
    0x223cf23: mov    rdi,rbx
    0x223cf26: mov    rsi,rax
    0x223cf29: call   r15
    0x223cf2c: mov    r15,rax
    0x223cf2f: test   r15,r15
    0x223cf32: je     223cfd4
    0x223cf38: mov    rdi,r12
    0x223cf3b: call   1f816a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::begin()@plt>
    0x223cf40: mov    rbx,rax
    0x223cf43: mov    rdi,r12
    0x223cf46: call   1e2ba40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::end()@plt>
    0x223cf4b: mov    r12,rax
    0x223cf4e: cmp    rbx,r12
    0x223cf51: je     223cfc3
    0x223cf53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223cf60: mov    rax,QWORD PTR [r15]
    0x223cf63: mov    r13,QWORD PTR [rax+0x68]
    0x223cf67: mov    rdi,QWORD PTR [rbx]
    0x223cf6a: call   1eabba0 <GameCore::Definition::Improvement_ValidResource::GetDatabaseRowId() const@plt>
    0x223cf6f: mov    esi,0x1
    0x223cf74: mov    rdi,r15
    0x223cf77: mov    edx,eax
    0x223cf79: call   r13
    0x223cf7c: mov    rax,QWORD PTR [r15]
    0x223cf7f: mov    rdi,r15
    0x223cf82: call   QWORD PTR [rax+0x20]
    0x223cf85: test   al,al
    0x223cf87: je     223cfb1
    0x223cf89: mov    rax,QWORD PTR [r15]
    0x223cf8c: xor    esi,esi
    0x223cf8e: mov    rdi,r15
    0x223cf91: call   QWORD PTR [rax+0xf8]
    0x223cf97: mov    rdi,r14
    0x223cf9a: mov    esi,eax
    0x223cf9c: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x223cfa1: test   rax,rax
    0x223cfa4: je     223cfb1
    0x223cfa6: mov    rdi,QWORD PTR [rbx]
    0x223cfa9: mov    rsi,rax
    0x223cfac: call   1e61f40 <GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidResource*, GameCore::Definition::Improvement const*)@plt>
    0x223cfb1: mov    rax,QWORD PTR [r15]
    0x223cfb4: mov    rdi,r15
    0x223cfb7: call   QWORD PTR [rax+0x38]
    0x223cfba: add    rbx,0x8
    0x223cfbe: cmp    r12,rbx
    0x223cfc1: jne    223cf60
    0x223cfc3: mov    rdi,r15
    0x223cfc6: pop    rbx
    0x223cfc7: pop    r12
    0x223cfc9: pop    r13
    0x223cfcb: pop    r14
    0x223cfcd: pop    r15
    0x223cfcf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223cfd4: pop    rbx
    0x223cfd5: pop    r12
    0x223cfd7: pop    r13
    0x223cfd9: pop    r14
    0x223cfdb: pop    r15
    0x223cfdd: ret
    0x223cfde: jmp    223cfe2
    0x223cfe0: jmp    223cfe2
    0x223cfe2: mov    rbx,rax
    0x223cfe5: mov    rdi,r15
    0x223cfe8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223cfed: mov    rdi,rbx
    0x223cff0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223cf00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidResourceResourceReferencePropertyBuilder>
// XP2 pending 0x223d000
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidResourceResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x223d000: push   r15
    0x223d002: push   r14
    0x223d004: push   r13
    0x223d006: push   r12
    0x223d008: push   rbx
    0x223d009: mov    r14,rdx
    0x223d00c: mov    r12,rsi
    0x223d00f: mov    rbx,rdi
    0x223d012: mov    rax,QWORD PTR [rbx]
    0x223d015: mov    r15,QWORD PTR [rax+0x18]
    0x223d019: call   1e35990 <GameCore::Definition::Improvement_ValidResourceResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x223d01e: mov    edx,0xffffffff
    0x223d023: mov    rdi,rbx
    0x223d026: mov    rsi,rax
    0x223d029: call   r15
    0x223d02c: mov    r15,rax
    0x223d02f: test   r15,r15
    0x223d032: je     223d0d4
    0x223d038: mov    rdi,r12
    0x223d03b: call   1f816a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::begin()@plt>
    0x223d040: mov    rbx,rax
    0x223d043: mov    rdi,r12
    0x223d046: call   1e2ba40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::end()@plt>
    0x223d04b: mov    r12,rax
    0x223d04e: cmp    rbx,r12
    0x223d051: je     223d0c3
    0x223d053: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223d060: mov    rax,QWORD PTR [r15]
    0x223d063: mov    r13,QWORD PTR [rax+0x68]
    0x223d067: mov    rdi,QWORD PTR [rbx]
    0x223d06a: call   1eabba0 <GameCore::Definition::Improvement_ValidResource::GetDatabaseRowId() const@plt>
    0x223d06f: mov    esi,0x1
    0x223d074: mov    rdi,r15
    0x223d077: mov    edx,eax
    0x223d079: call   r13
    0x223d07c: mov    rax,QWORD PTR [r15]
    0x223d07f: mov    rdi,r15
    0x223d082: call   QWORD PTR [rax+0x20]
    0x223d085: test   al,al
    0x223d087: je     223d0b1
    0x223d089: mov    rax,QWORD PTR [r15]
    0x223d08c: xor    esi,esi
    0x223d08e: mov    rdi,r15
    0x223d091: call   QWORD PTR [rax+0xf8]
    0x223d097: mov    rdi,r14
    0x223d09a: mov    esi,eax
    0x223d09c: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x223d0a1: test   rax,rax
    0x223d0a4: je     223d0b1
    0x223d0a6: mov    rdi,QWORD PTR [rbx]
    0x223d0a9: mov    rsi,rax
    0x223d0ac: call   1e211e0 <GameCore::Definition::Improvement_ValidResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidResource*, GameCore::Definition::Resource const*)@plt>
    0x223d0b1: mov    rax,QWORD PTR [r15]
    0x223d0b4: mov    rdi,r15
    0x223d0b7: call   QWORD PTR [rax+0x38]
    0x223d0ba: add    rbx,0x8
    0x223d0be: cmp    r12,rbx
    0x223d0c1: jne    223d060
    0x223d0c3: mov    rdi,r15
    0x223d0c6: pop    rbx
    0x223d0c7: pop    r12
    0x223d0c9: pop    r13
    0x223d0cb: pop    r14
    0x223d0cd: pop    r15
    0x223d0cf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d0d4: pop    rbx
    0x223d0d5: pop    r12
    0x223d0d7: pop    r13
    0x223d0d9: pop    r14
    0x223d0db: pop    r15
    0x223d0dd: ret
    0x223d0de: jmp    223d0e2
    0x223d0e0: jmp    223d0e2
    0x223d0e2: mov    rbx,rax
    0x223d0e5: mov    rdi,r15
    0x223d0e8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d0ed: mov    rdi,rbx
    0x223d0f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223d000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainImprovementReferencePropertyBuilder>
// XP2 pending 0x223d1a0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainImprovementReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x223d1a0: push   r15
    0x223d1a2: push   r14
    0x223d1a4: push   r13
    0x223d1a6: push   r12
    0x223d1a8: push   rbx
    0x223d1a9: mov    r14,rdx
    0x223d1ac: mov    r12,rsi
    0x223d1af: mov    rbx,rdi
    0x223d1b2: mov    rax,QWORD PTR [rbx]
    0x223d1b5: mov    r15,QWORD PTR [rax+0x18]
    0x223d1b9: call   1e84d00 <GameCore::Definition::Improvement_ValidTerrainImprovementReferencePropertyBuilder::GetPropertySql()@plt>
    0x223d1be: mov    edx,0xffffffff
    0x223d1c3: mov    rdi,rbx
    0x223d1c6: mov    rsi,rax
    0x223d1c9: call   r15
    0x223d1cc: mov    r15,rax
    0x223d1cf: test   r15,r15
    0x223d1d2: je     223d274
    0x223d1d8: mov    rdi,r12
    0x223d1db: call   1f3da80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::begin()@plt>
    0x223d1e0: mov    rbx,rax
    0x223d1e3: mov    rdi,r12
    0x223d1e6: call   1f2aca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::end()@plt>
    0x223d1eb: mov    r12,rax
    0x223d1ee: cmp    rbx,r12
    0x223d1f1: je     223d263
    0x223d1f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223d200: mov    rax,QWORD PTR [r15]
    0x223d203: mov    r13,QWORD PTR [rax+0x68]
    0x223d207: mov    rdi,QWORD PTR [rbx]
    0x223d20a: call   1eb2970 <GameCore::Definition::Improvement_ValidTerrain::GetDatabaseRowId() const@plt>
    0x223d20f: mov    esi,0x1
    0x223d214: mov    rdi,r15
    0x223d217: mov    edx,eax
    0x223d219: call   r13
    0x223d21c: mov    rax,QWORD PTR [r15]
    0x223d21f: mov    rdi,r15
    0x223d222: call   QWORD PTR [rax+0x20]
    0x223d225: test   al,al
    0x223d227: je     223d251
    0x223d229: mov    rax,QWORD PTR [r15]
    0x223d22c: xor    esi,esi
    0x223d22e: mov    rdi,r15
    0x223d231: call   QWORD PTR [rax+0xf8]
    0x223d237: mov    rdi,r14
    0x223d23a: mov    esi,eax
    0x223d23c: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x223d241: test   rax,rax
    0x223d244: je     223d251
    0x223d246: mov    rdi,QWORD PTR [rbx]
    0x223d249: mov    rsi,rax
    0x223d24c: call   1f3da90 <GameCore::Definition::Improvement_ValidTerrainImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain*, GameCore::Definition::Improvement const*)@plt>
    0x223d251: mov    rax,QWORD PTR [r15]
    0x223d254: mov    rdi,r15
    0x223d257: call   QWORD PTR [rax+0x38]
    0x223d25a: add    rbx,0x8
    0x223d25e: cmp    r12,rbx
    0x223d261: jne    223d200
    0x223d263: mov    rdi,r15
    0x223d266: pop    rbx
    0x223d267: pop    r12
    0x223d269: pop    r13
    0x223d26b: pop    r14
    0x223d26d: pop    r15
    0x223d26f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d274: pop    rbx
    0x223d275: pop    r12
    0x223d277: pop    r13
    0x223d279: pop    r14
    0x223d27b: pop    r15
    0x223d27d: ret
    0x223d27e: jmp    223d282
    0x223d280: jmp    223d282
    0x223d282: mov    rbx,rax
    0x223d285: mov    rdi,r15
    0x223d288: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d28d: mov    rdi,rbx
    0x223d290: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223d1a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x223d2a0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x223d2a0: push   r15
    0x223d2a2: push   r14
    0x223d2a4: push   r13
    0x223d2a6: push   r12
    0x223d2a8: push   rbx
    0x223d2a9: mov    r14,rdx
    0x223d2ac: mov    r12,rsi
    0x223d2af: mov    rbx,rdi
    0x223d2b2: mov    rax,QWORD PTR [rbx]
    0x223d2b5: mov    r15,QWORD PTR [rax+0x18]
    0x223d2b9: call   1e86ea0 <GameCore::Definition::Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x223d2be: mov    edx,0xffffffff
    0x223d2c3: mov    rdi,rbx
    0x223d2c6: mov    rsi,rax
    0x223d2c9: call   r15
    0x223d2cc: mov    r15,rax
    0x223d2cf: test   r15,r15
    0x223d2d2: je     223d374
    0x223d2d8: mov    rdi,r12
    0x223d2db: call   1f3da80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::begin()@plt>
    0x223d2e0: mov    rbx,rax
    0x223d2e3: mov    rdi,r12
    0x223d2e6: call   1f2aca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::end()@plt>
    0x223d2eb: mov    r12,rax
    0x223d2ee: cmp    rbx,r12
    0x223d2f1: je     223d363
    0x223d2f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223d300: mov    rax,QWORD PTR [r15]
    0x223d303: mov    r13,QWORD PTR [rax+0x68]
    0x223d307: mov    rdi,QWORD PTR [rbx]
    0x223d30a: call   1eb2970 <GameCore::Definition::Improvement_ValidTerrain::GetDatabaseRowId() const@plt>
    0x223d30f: mov    esi,0x1
    0x223d314: mov    rdi,r15
    0x223d317: mov    edx,eax
    0x223d319: call   r13
    0x223d31c: mov    rax,QWORD PTR [r15]
    0x223d31f: mov    rdi,r15
    0x223d322: call   QWORD PTR [rax+0x20]
    0x223d325: test   al,al
    0x223d327: je     223d351
    0x223d329: mov    rax,QWORD PTR [r15]
    0x223d32c: xor    esi,esi
    0x223d32e: mov    rdi,r15
    0x223d331: call   QWORD PTR [rax+0xf8]
    0x223d337: mov    rdi,r14
    0x223d33a: mov    esi,eax
    0x223d33c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x223d341: test   rax,rax
    0x223d344: je     223d351
    0x223d346: mov    rdi,QWORD PTR [rbx]
    0x223d349: mov    rsi,rax
    0x223d34c: call   1f999e0 <GameCore::Definition::Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain*, GameCore::Definition::Civic const*)@plt>
    0x223d351: mov    rax,QWORD PTR [r15]
    0x223d354: mov    rdi,r15
    0x223d357: call   QWORD PTR [rax+0x38]
    0x223d35a: add    rbx,0x8
    0x223d35e: cmp    r12,rbx
    0x223d361: jne    223d300
    0x223d363: mov    rdi,r15
    0x223d366: pop    rbx
    0x223d367: pop    r12
    0x223d369: pop    r13
    0x223d36b: pop    r14
    0x223d36d: pop    r15
    0x223d36f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d374: pop    rbx
    0x223d375: pop    r12
    0x223d377: pop    r13
    0x223d379: pop    r14
    0x223d37b: pop    r15
    0x223d37d: ret
    0x223d37e: jmp    223d382
    0x223d380: jmp    223d382
    0x223d382: mov    rbx,rax
    0x223d385: mov    rdi,r15
    0x223d388: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d38d: mov    rdi,rbx
    0x223d390: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223d2a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainPrereqTechReferencePropertyBuilder>
// XP2 pending 0x223d3a0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x223d3a0: push   r15
    0x223d3a2: push   r14
    0x223d3a4: push   r13
    0x223d3a6: push   r12
    0x223d3a8: push   rbx
    0x223d3a9: mov    r14,rdx
    0x223d3ac: mov    r12,rsi
    0x223d3af: mov    rbx,rdi
    0x223d3b2: mov    rax,QWORD PTR [rbx]
    0x223d3b5: mov    r15,QWORD PTR [rax+0x18]
    0x223d3b9: call   1e25820 <GameCore::Definition::Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x223d3be: mov    edx,0xffffffff
    0x223d3c3: mov    rdi,rbx
    0x223d3c6: mov    rsi,rax
    0x223d3c9: call   r15
    0x223d3cc: mov    r15,rax
    0x223d3cf: test   r15,r15
    0x223d3d2: je     223d474
    0x223d3d8: mov    rdi,r12
    0x223d3db: call   1f3da80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::begin()@plt>
    0x223d3e0: mov    rbx,rax
    0x223d3e3: mov    rdi,r12
    0x223d3e6: call   1f2aca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::end()@plt>
    0x223d3eb: mov    r12,rax
    0x223d3ee: cmp    rbx,r12
    0x223d3f1: je     223d463
    0x223d3f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223d400: mov    rax,QWORD PTR [r15]
    0x223d403: mov    r13,QWORD PTR [rax+0x68]
    0x223d407: mov    rdi,QWORD PTR [rbx]
    0x223d40a: call   1eb2970 <GameCore::Definition::Improvement_ValidTerrain::GetDatabaseRowId() const@plt>
    0x223d40f: mov    esi,0x1
    0x223d414: mov    rdi,r15
    0x223d417: mov    edx,eax
    0x223d419: call   r13
    0x223d41c: mov    rax,QWORD PTR [r15]
    0x223d41f: mov    rdi,r15
    0x223d422: call   QWORD PTR [rax+0x20]
    0x223d425: test   al,al
    0x223d427: je     223d451
    0x223d429: mov    rax,QWORD PTR [r15]
    0x223d42c: xor    esi,esi
    0x223d42e: mov    rdi,r15
    0x223d431: call   QWORD PTR [rax+0xf8]
    0x223d437: mov    rdi,r14
    0x223d43a: mov    esi,eax
    0x223d43c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x223d441: test   rax,rax
    0x223d444: je     223d451
    0x223d446: mov    rdi,QWORD PTR [rbx]
    0x223d449: mov    rsi,rax
    0x223d44c: call   1f04710 <GameCore::Definition::Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain*, GameCore::Definition::Technology const*)@plt>
    0x223d451: mov    rax,QWORD PTR [r15]
    0x223d454: mov    rdi,r15
    0x223d457: call   QWORD PTR [rax+0x38]
    0x223d45a: add    rbx,0x8
    0x223d45e: cmp    r12,rbx
    0x223d461: jne    223d400
    0x223d463: mov    rdi,r15
    0x223d466: pop    rbx
    0x223d467: pop    r12
    0x223d469: pop    r13
    0x223d46b: pop    r14
    0x223d46d: pop    r15
    0x223d46f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d474: pop    rbx
    0x223d475: pop    r12
    0x223d477: pop    r13
    0x223d479: pop    r14
    0x223d47b: pop    r15
    0x223d47d: ret
    0x223d47e: jmp    223d482
    0x223d480: jmp    223d482
    0x223d482: mov    rbx,rax
    0x223d485: mov    rdi,r15
    0x223d488: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d48d: mov    rdi,rbx
    0x223d490: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223d3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainTerrainReferencePropertyBuilder>
// XP2 pending 0x223d4a0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainTerrainReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x223d4a0: push   r15
    0x223d4a2: push   r14
    0x223d4a4: push   r13
    0x223d4a6: push   r12
    0x223d4a8: push   rbx
    0x223d4a9: mov    r14,rdx
    0x223d4ac: mov    r12,rsi
    0x223d4af: mov    rbx,rdi
    0x223d4b2: mov    rax,QWORD PTR [rbx]
    0x223d4b5: mov    r15,QWORD PTR [rax+0x18]
    0x223d4b9: call   1f4f0c0 <GameCore::Definition::Improvement_ValidTerrainTerrainReferencePropertyBuilder::GetPropertySql()@plt>
    0x223d4be: mov    edx,0xffffffff
    0x223d4c3: mov    rdi,rbx
    0x223d4c6: mov    rsi,rax
    0x223d4c9: call   r15
    0x223d4cc: mov    r15,rax
    0x223d4cf: test   r15,r15
    0x223d4d2: je     223d574
    0x223d4d8: mov    rdi,r12
    0x223d4db: call   1f3da80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::begin()@plt>
    0x223d4e0: mov    rbx,rax
    0x223d4e3: mov    rdi,r12
    0x223d4e6: call   1f2aca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::end()@plt>
    0x223d4eb: mov    r12,rax
    0x223d4ee: cmp    rbx,r12
    0x223d4f1: je     223d563
    0x223d4f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223d500: mov    rax,QWORD PTR [r15]
    0x223d503: mov    r13,QWORD PTR [rax+0x68]
    0x223d507: mov    rdi,QWORD PTR [rbx]
    0x223d50a: call   1eb2970 <GameCore::Definition::Improvement_ValidTerrain::GetDatabaseRowId() const@plt>
    0x223d50f: mov    esi,0x1
    0x223d514: mov    rdi,r15
    0x223d517: mov    edx,eax
    0x223d519: call   r13
    0x223d51c: mov    rax,QWORD PTR [r15]
    0x223d51f: mov    rdi,r15
    0x223d522: call   QWORD PTR [rax+0x20]
    0x223d525: test   al,al
    0x223d527: je     223d551
    0x223d529: mov    rax,QWORD PTR [r15]
    0x223d52c: xor    esi,esi
    0x223d52e: mov    rdi,r15
    0x223d531: call   QWORD PTR [rax+0xf8]
    0x223d537: mov    rdi,r14
    0x223d53a: mov    esi,eax
    0x223d53c: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x223d541: test   rax,rax
    0x223d544: je     223d551
    0x223d546: mov    rdi,QWORD PTR [rbx]
    0x223d549: mov    rsi,rax
    0x223d54c: call   1ef2750 <GameCore::Definition::Improvement_ValidTerrainTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain*, GameCore::Definition::Terrain const*)@plt>
    0x223d551: mov    rax,QWORD PTR [r15]
    0x223d554: mov    rdi,r15
    0x223d557: call   QWORD PTR [rax+0x38]
    0x223d55a: add    rbx,0x8
    0x223d55e: cmp    r12,rbx
    0x223d561: jne    223d500
    0x223d563: mov    rdi,r15
    0x223d566: pop    rbx
    0x223d567: pop    r12
    0x223d569: pop    r13
    0x223d56b: pop    r14
    0x223d56d: pop    r15
    0x223d56f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d574: pop    rbx
    0x223d575: pop    r12
    0x223d577: pop    r13
    0x223d579: pop    r14
    0x223d57b: pop    r15
    0x223d57d: ret
    0x223d57e: jmp    223d582
    0x223d580: jmp    223d582
    0x223d582: mov    rbx,rax
    0x223d585: mov    rdi,r15
    0x223d588: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d58d: mov    rdi,rbx
    0x223d590: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223d4a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_YieldChangeImprovementReferencePropertyBuilder>
// XP2 pending 0x223d6b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_YieldChangeImprovementReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x223d6b0: push   r15
    0x223d6b2: push   r14
    0x223d6b4: push   r13
    0x223d6b6: push   r12
    0x223d6b8: push   rbx
    0x223d6b9: mov    r14,rdx
    0x223d6bc: mov    r12,rsi
    0x223d6bf: mov    rbx,rdi
    0x223d6c2: mov    rax,QWORD PTR [rbx]
    0x223d6c5: mov    r15,QWORD PTR [rax+0x18]
    0x223d6c9: call   1e07f00 <GameCore::Definition::Improvement_YieldChangeImprovementReferencePropertyBuilder::GetPropertySql()@plt>
    0x223d6ce: mov    edx,0xffffffff
    0x223d6d3: mov    rdi,rbx
    0x223d6d6: mov    rsi,rax
    0x223d6d9: call   r15
    0x223d6dc: mov    r15,rax
    0x223d6df: test   r15,r15
    0x223d6e2: je     223d784
    0x223d6e8: mov    rdi,r12
    0x223d6eb: call   1ecb2c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::begin()@plt>
    0x223d6f0: mov    rbx,rax
    0x223d6f3: mov    rdi,r12
    0x223d6f6: call   1ebf4d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::end()@plt>
    0x223d6fb: mov    r12,rax
    0x223d6fe: cmp    rbx,r12
    0x223d701: je     223d773
    0x223d703: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223d710: mov    rax,QWORD PTR [r15]
    0x223d713: mov    r13,QWORD PTR [rax+0x68]
    0x223d717: mov    rdi,QWORD PTR [rbx]
    0x223d71a: call   1f91930 <GameCore::Definition::Improvement_YieldChange::GetDatabaseRowId() const@plt>
    0x223d71f: mov    esi,0x1
    0x223d724: mov    rdi,r15
    0x223d727: mov    edx,eax
    0x223d729: call   r13
    0x223d72c: mov    rax,QWORD PTR [r15]
    0x223d72f: mov    rdi,r15
    0x223d732: call   QWORD PTR [rax+0x20]
    0x223d735: test   al,al
    0x223d737: je     223d761
    0x223d739: mov    rax,QWORD PTR [r15]
    0x223d73c: xor    esi,esi
    0x223d73e: mov    rdi,r15
    0x223d741: call   QWORD PTR [rax+0xf8]
    0x223d747: mov    rdi,r14
    0x223d74a: mov    esi,eax
    0x223d74c: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x223d751: test   rax,rax
    0x223d754: je     223d761
    0x223d756: mov    rdi,QWORD PTR [rbx]
    0x223d759: mov    rsi,rax
    0x223d75c: call   1ec2a40 <GameCore::Definition::Improvement_YieldChangeImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_YieldChange*, GameCore::Definition::Improvement const*)@plt>
    0x223d761: mov    rax,QWORD PTR [r15]
    0x223d764: mov    rdi,r15
    0x223d767: call   QWORD PTR [rax+0x38]
    0x223d76a: add    rbx,0x8
    0x223d76e: cmp    r12,rbx
    0x223d771: jne    223d710
    0x223d773: mov    rdi,r15
    0x223d776: pop    rbx
    0x223d777: pop    r12
    0x223d779: pop    r13
    0x223d77b: pop    r14
    0x223d77d: pop    r15
    0x223d77f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d784: pop    rbx
    0x223d785: pop    r12
    0x223d787: pop    r13
    0x223d789: pop    r14
    0x223d78b: pop    r15
    0x223d78d: ret
    0x223d78e: jmp    223d792
    0x223d790: jmp    223d792
    0x223d792: mov    rbx,rax
    0x223d795: mov    rdi,r15
    0x223d798: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d79d: mov    rdi,rbx
    0x223d7a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223d6b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_YieldChangeYieldReferencePropertyBuilder>
// XP2 pending 0x223d7b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_YieldChangeYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x223d7b0: push   r15
    0x223d7b2: push   r14
    0x223d7b4: push   r13
    0x223d7b6: push   r12
    0x223d7b8: push   rbx
    0x223d7b9: mov    r14,rdx
    0x223d7bc: mov    r12,rsi
    0x223d7bf: mov    rbx,rdi
    0x223d7c2: mov    rax,QWORD PTR [rbx]
    0x223d7c5: mov    r15,QWORD PTR [rax+0x18]
    0x223d7c9: call   1f23d20 <GameCore::Definition::Improvement_YieldChangeYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x223d7ce: mov    edx,0xffffffff
    0x223d7d3: mov    rdi,rbx
    0x223d7d6: mov    rsi,rax
    0x223d7d9: call   r15
    0x223d7dc: mov    r15,rax
    0x223d7df: test   r15,r15
    0x223d7e2: je     223d884
    0x223d7e8: mov    rdi,r12
    0x223d7eb: call   1ecb2c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::begin()@plt>
    0x223d7f0: mov    rbx,rax
    0x223d7f3: mov    rdi,r12
    0x223d7f6: call   1ebf4d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::end()@plt>
    0x223d7fb: mov    r12,rax
    0x223d7fe: cmp    rbx,r12
    0x223d801: je     223d873
    0x223d803: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223d810: mov    rax,QWORD PTR [r15]
    0x223d813: mov    r13,QWORD PTR [rax+0x68]
    0x223d817: mov    rdi,QWORD PTR [rbx]
    0x223d81a: call   1f91930 <GameCore::Definition::Improvement_YieldChange::GetDatabaseRowId() const@plt>
    0x223d81f: mov    esi,0x1
    0x223d824: mov    rdi,r15
    0x223d827: mov    edx,eax
    0x223d829: call   r13
    0x223d82c: mov    rax,QWORD PTR [r15]
    0x223d82f: mov    rdi,r15
    0x223d832: call   QWORD PTR [rax+0x20]
    0x223d835: test   al,al
    0x223d837: je     223d861
    0x223d839: mov    rax,QWORD PTR [r15]
    0x223d83c: xor    esi,esi
    0x223d83e: mov    rdi,r15
    0x223d841: call   QWORD PTR [rax+0xf8]
    0x223d847: mov    rdi,r14
    0x223d84a: mov    esi,eax
    0x223d84c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x223d851: test   rax,rax
    0x223d854: je     223d861
    0x223d856: mov    rdi,QWORD PTR [rbx]
    0x223d859: mov    rsi,rax
    0x223d85c: call   1fb4870 <GameCore::Definition::Improvement_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_YieldChange*, GameCore::Definition::Yield const*)@plt>
    0x223d861: mov    rax,QWORD PTR [r15]
    0x223d864: mov    rdi,r15
    0x223d867: call   QWORD PTR [rax+0x38]
    0x223d86a: add    rbx,0x8
    0x223d86e: cmp    r12,rbx
    0x223d871: jne    223d810
    0x223d873: mov    rdi,r15
    0x223d876: pop    rbx
    0x223d877: pop    r12
    0x223d879: pop    r13
    0x223d87b: pop    r14
    0x223d87d: pop    r15
    0x223d87f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d884: pop    rbx
    0x223d885: pop    r12
    0x223d887: pop    r13
    0x223d889: pop    r14
    0x223d88b: pop    r15
    0x223d88d: ret
    0x223d88e: jmp    223d892
    0x223d890: jmp    223d892
    0x223d892: mov    rbx,rax
    0x223d895: mov    rdi,r15
    0x223d898: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223d89d: mov    rdi,rbx
    0x223d8a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223d7b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder>
// XP2 pending 0x223dbb0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & referencedDefinitions) {
    /* XP2 assembly
    0x223dbb0: push   r15
    0x223dbb2: push   r14
    0x223dbb4: push   r13
    0x223dbb6: push   r12
    0x223dbb8: push   rbx
    0x223dbb9: mov    r14,rdx
    0x223dbbc: mov    r12,rsi
    0x223dbbf: mov    rbx,rdi
    0x223dbc2: mov    rax,QWORD PTR [rbx]
    0x223dbc5: mov    r15,QWORD PTR [rax+0x18]
    0x223dbc9: call   1f40300 <GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder::GetPropertySql()@plt>
    0x223dbce: mov    edx,0xffffffff
    0x223dbd3: mov    rdi,rbx
    0x223dbd6: mov    rsi,rax
    0x223dbd9: call   r15
    0x223dbdc: mov    r15,rax
    0x223dbdf: test   r15,r15
    0x223dbe2: je     223dc84
    0x223dbe8: mov    rdi,r12
    0x223dbeb: call   1ee5dc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::begin()@plt>
    0x223dbf0: mov    rbx,rax
    0x223dbf3: mov    rdi,r12
    0x223dbf6: call   1e61f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::end()@plt>
    0x223dbfb: mov    r12,rax
    0x223dbfe: cmp    rbx,r12
    0x223dc01: je     223dc73
    0x223dc03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223dc10: mov    rax,QWORD PTR [r15]
    0x223dc13: mov    r13,QWORD PTR [rax+0x68]
    0x223dc17: mov    rdi,QWORD PTR [rbx]
    0x223dc1a: call   1ef5d00 <GameCore::Definition::Leader::GetDatabaseRowId() const@plt>
    0x223dc1f: mov    esi,0x1
    0x223dc24: mov    rdi,r15
    0x223dc27: mov    edx,eax
    0x223dc29: call   r13
    0x223dc2c: mov    rax,QWORD PTR [r15]
    0x223dc2f: mov    rdi,r15
    0x223dc32: call   QWORD PTR [rax+0x20]
    0x223dc35: test   al,al
    0x223dc37: je     223dc61
    0x223dc39: mov    rax,QWORD PTR [r15]
    0x223dc3c: xor    esi,esi
    0x223dc3e: mov    rdi,r15
    0x223dc41: call   QWORD PTR [rax+0xf8]
    0x223dc47: mov    rdi,r14
    0x223dc4a: mov    esi,eax
    0x223dc4c: call   1f973c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::AtRow(int) const@plt>
    0x223dc51: test   rax,rax
    0x223dc54: je     223dc61
    0x223dc56: mov    rdi,QWORD PTR [rbx]
    0x223dc59: mov    rsi,rax
    0x223dc5c: call   1f292a0 <GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder::AssignProperty(GameCore::Definition::Leader*, GameCore::Definition::Leader const*)@plt>
    0x223dc61: mov    rax,QWORD PTR [r15]
    0x223dc64: mov    rdi,r15
    0x223dc67: call   QWORD PTR [rax+0x38]
    0x223dc6a: add    rbx,0x8
    0x223dc6e: cmp    r12,rbx
    0x223dc71: jne    223dc10
    0x223dc73: mov    rdi,r15
    0x223dc76: pop    rbx
    0x223dc77: pop    r12
    0x223dc79: pop    r13
    0x223dc7b: pop    r14
    0x223dc7d: pop    r15
    0x223dc7f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223dc84: pop    rbx
    0x223dc85: pop    r12
    0x223dc87: pop    r13
    0x223dc89: pop    r14
    0x223dc8b: pop    r15
    0x223dc8d: ret
    0x223dc8e: jmp    223dc92
    0x223dc90: jmp    223dc92
    0x223dc92: mov    rbx,rax
    0x223dc95: mov    rdi,r15
    0x223dc98: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223dc9d: mov    rdi,rbx
    0x223dca0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223dbb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitDifficultyReferencePropertyBuilder>
// XP2 pending 0x223e300
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitDifficultyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & referencedDefinitions) {
    /* XP2 assembly
    0x223e300: push   r15
    0x223e302: push   r14
    0x223e304: push   r13
    0x223e306: push   r12
    0x223e308: push   rbx
    0x223e309: mov    r14,rdx
    0x223e30c: mov    r12,rsi
    0x223e30f: mov    rbx,rdi
    0x223e312: mov    rax,QWORD PTR [rbx]
    0x223e315: mov    r15,QWORD PTR [rax+0x18]
    0x223e319: call   1ee5a20 <GameCore::Definition::MajorStartingUnitDifficultyReferencePropertyBuilder::GetPropertySql()@plt>
    0x223e31e: mov    edx,0xffffffff
    0x223e323: mov    rdi,rbx
    0x223e326: mov    rsi,rax
    0x223e329: call   r15
    0x223e32c: mov    r15,rax
    0x223e32f: test   r15,r15
    0x223e332: je     223e3d4
    0x223e338: mov    rdi,r12
    0x223e33b: call   1e4a6a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::begin()@plt>
    0x223e340: mov    rbx,rax
    0x223e343: mov    rdi,r12
    0x223e346: call   1f95100 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::end()@plt>
    0x223e34b: mov    r12,rax
    0x223e34e: cmp    rbx,r12
    0x223e351: je     223e3c3
    0x223e353: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223e360: mov    rax,QWORD PTR [r15]
    0x223e363: mov    r13,QWORD PTR [rax+0x68]
    0x223e367: mov    rdi,QWORD PTR [rbx]
    0x223e36a: call   1eff2b0 <GameCore::Definition::MajorStartingUnit::GetDatabaseRowId() const@plt>
    0x223e36f: mov    esi,0x1
    0x223e374: mov    rdi,r15
    0x223e377: mov    edx,eax
    0x223e379: call   r13
    0x223e37c: mov    rax,QWORD PTR [r15]
    0x223e37f: mov    rdi,r15
    0x223e382: call   QWORD PTR [rax+0x20]
    0x223e385: test   al,al
    0x223e387: je     223e3b1
    0x223e389: mov    rax,QWORD PTR [r15]
    0x223e38c: xor    esi,esi
    0x223e38e: mov    rdi,r15
    0x223e391: call   QWORD PTR [rax+0xf8]
    0x223e397: mov    rdi,r14
    0x223e39a: mov    esi,eax
    0x223e39c: call   1f5ce20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::AtRow(int) const@plt>
    0x223e3a1: test   rax,rax
    0x223e3a4: je     223e3b1
    0x223e3a6: mov    rdi,QWORD PTR [rbx]
    0x223e3a9: mov    rsi,rax
    0x223e3ac: call   1e7af50 <GameCore::Definition::MajorStartingUnitDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit*, GameCore::Definition::Difficulty const*)@plt>
    0x223e3b1: mov    rax,QWORD PTR [r15]
    0x223e3b4: mov    rdi,r15
    0x223e3b7: call   QWORD PTR [rax+0x38]
    0x223e3ba: add    rbx,0x8
    0x223e3be: cmp    r12,rbx
    0x223e3c1: jne    223e360
    0x223e3c3: mov    rdi,r15
    0x223e3c6: pop    rbx
    0x223e3c7: pop    r12
    0x223e3c9: pop    r13
    0x223e3cb: pop    r14
    0x223e3cd: pop    r15
    0x223e3cf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223e3d4: pop    rbx
    0x223e3d5: pop    r12
    0x223e3d7: pop    r13
    0x223e3d9: pop    r14
    0x223e3db: pop    r15
    0x223e3dd: ret
    0x223e3de: jmp    223e3e2
    0x223e3e0: jmp    223e3e2
    0x223e3e2: mov    rbx,rax
    0x223e3e5: mov    rdi,r15
    0x223e3e8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223e3ed: mov    rdi,rbx
    0x223e3f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223e300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitEraReferencePropertyBuilder>
// XP2 pending 0x223e400
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x223e400: push   r15
    0x223e402: push   r14
    0x223e404: push   r13
    0x223e406: push   r12
    0x223e408: push   rbx
    0x223e409: mov    r14,rdx
    0x223e40c: mov    r12,rsi
    0x223e40f: mov    rbx,rdi
    0x223e412: mov    rax,QWORD PTR [rbx]
    0x223e415: mov    r15,QWORD PTR [rax+0x18]
    0x223e419: call   1f9d8c0 <GameCore::Definition::MajorStartingUnitEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x223e41e: mov    edx,0xffffffff
    0x223e423: mov    rdi,rbx
    0x223e426: mov    rsi,rax
    0x223e429: call   r15
    0x223e42c: mov    r15,rax
    0x223e42f: test   r15,r15
    0x223e432: je     223e4d4
    0x223e438: mov    rdi,r12
    0x223e43b: call   1e4a6a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::begin()@plt>
    0x223e440: mov    rbx,rax
    0x223e443: mov    rdi,r12
    0x223e446: call   1f95100 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::end()@plt>
    0x223e44b: mov    r12,rax
    0x223e44e: cmp    rbx,r12
    0x223e451: je     223e4c3
    0x223e453: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223e460: mov    rax,QWORD PTR [r15]
    0x223e463: mov    r13,QWORD PTR [rax+0x68]
    0x223e467: mov    rdi,QWORD PTR [rbx]
    0x223e46a: call   1eff2b0 <GameCore::Definition::MajorStartingUnit::GetDatabaseRowId() const@plt>
    0x223e46f: mov    esi,0x1
    0x223e474: mov    rdi,r15
    0x223e477: mov    edx,eax
    0x223e479: call   r13
    0x223e47c: mov    rax,QWORD PTR [r15]
    0x223e47f: mov    rdi,r15
    0x223e482: call   QWORD PTR [rax+0x20]
    0x223e485: test   al,al
    0x223e487: je     223e4b1
    0x223e489: mov    rax,QWORD PTR [r15]
    0x223e48c: xor    esi,esi
    0x223e48e: mov    rdi,r15
    0x223e491: call   QWORD PTR [rax+0xf8]
    0x223e497: mov    rdi,r14
    0x223e49a: mov    esi,eax
    0x223e49c: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x223e4a1: test   rax,rax
    0x223e4a4: je     223e4b1
    0x223e4a6: mov    rdi,QWORD PTR [rbx]
    0x223e4a9: mov    rsi,rax
    0x223e4ac: call   1e384e0 <GameCore::Definition::MajorStartingUnitEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit*, GameCore::Definition::Era const*)@plt>
    0x223e4b1: mov    rax,QWORD PTR [r15]
    0x223e4b4: mov    rdi,r15
    0x223e4b7: call   QWORD PTR [rax+0x38]
    0x223e4ba: add    rbx,0x8
    0x223e4be: cmp    r12,rbx
    0x223e4c1: jne    223e460
    0x223e4c3: mov    rdi,r15
    0x223e4c6: pop    rbx
    0x223e4c7: pop    r12
    0x223e4c9: pop    r13
    0x223e4cb: pop    r14
    0x223e4cd: pop    r15
    0x223e4cf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223e4d4: pop    rbx
    0x223e4d5: pop    r12
    0x223e4d7: pop    r13
    0x223e4d9: pop    r14
    0x223e4db: pop    r15
    0x223e4dd: ret
    0x223e4de: jmp    223e4e2
    0x223e4e0: jmp    223e4e2
    0x223e4e2: mov    rbx,rax
    0x223e4e5: mov    rdi,r15
    0x223e4e8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223e4ed: mov    rdi,rbx
    0x223e4f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223e400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitUnitReferencePropertyBuilder>
// XP2 pending 0x223e500
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x223e500: push   r15
    0x223e502: push   r14
    0x223e504: push   r13
    0x223e506: push   r12
    0x223e508: push   rbx
    0x223e509: mov    r14,rdx
    0x223e50c: mov    r12,rsi
    0x223e50f: mov    rbx,rdi
    0x223e512: mov    rax,QWORD PTR [rbx]
    0x223e515: mov    r15,QWORD PTR [rax+0x18]
    0x223e519: call   1f8a990 <GameCore::Definition::MajorStartingUnitUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x223e51e: mov    edx,0xffffffff
    0x223e523: mov    rdi,rbx
    0x223e526: mov    rsi,rax
    0x223e529: call   r15
    0x223e52c: mov    r15,rax
    0x223e52f: test   r15,r15
    0x223e532: je     223e5d4
    0x223e538: mov    rdi,r12
    0x223e53b: call   1e4a6a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::begin()@plt>
    0x223e540: mov    rbx,rax
    0x223e543: mov    rdi,r12
    0x223e546: call   1f95100 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::end()@plt>
    0x223e54b: mov    r12,rax
    0x223e54e: cmp    rbx,r12
    0x223e551: je     223e5c3
    0x223e553: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223e560: mov    rax,QWORD PTR [r15]
    0x223e563: mov    r13,QWORD PTR [rax+0x68]
    0x223e567: mov    rdi,QWORD PTR [rbx]
    0x223e56a: call   1eff2b0 <GameCore::Definition::MajorStartingUnit::GetDatabaseRowId() const@plt>
    0x223e56f: mov    esi,0x1
    0x223e574: mov    rdi,r15
    0x223e577: mov    edx,eax
    0x223e579: call   r13
    0x223e57c: mov    rax,QWORD PTR [r15]
    0x223e57f: mov    rdi,r15
    0x223e582: call   QWORD PTR [rax+0x20]
    0x223e585: test   al,al
    0x223e587: je     223e5b1
    0x223e589: mov    rax,QWORD PTR [r15]
    0x223e58c: xor    esi,esi
    0x223e58e: mov    rdi,r15
    0x223e591: call   QWORD PTR [rax+0xf8]
    0x223e597: mov    rdi,r14
    0x223e59a: mov    esi,eax
    0x223e59c: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x223e5a1: test   rax,rax
    0x223e5a4: je     223e5b1
    0x223e5a6: mov    rdi,QWORD PTR [rbx]
    0x223e5a9: mov    rsi,rax
    0x223e5ac: call   1f0a450 <GameCore::Definition::MajorStartingUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit*, GameCore::Definition::Unit const*)@plt>
    0x223e5b1: mov    rax,QWORD PTR [r15]
    0x223e5b4: mov    rdi,r15
    0x223e5b7: call   QWORD PTR [rax+0x38]
    0x223e5ba: add    rbx,0x8
    0x223e5be: cmp    r12,rbx
    0x223e5c1: jne    223e560
    0x223e5c3: mov    rdi,r15
    0x223e5c6: pop    rbx
    0x223e5c7: pop    r12
    0x223e5c9: pop    r13
    0x223e5cb: pop    r14
    0x223e5cd: pop    r15
    0x223e5cf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223e5d4: pop    rbx
    0x223e5d5: pop    r12
    0x223e5d7: pop    r13
    0x223e5d9: pop    r14
    0x223e5db: pop    r15
    0x223e5dd: ret
    0x223e5de: jmp    223e5e2
    0x223e5e0: jmp    223e5e2
    0x223e5e2: mov    rbx,rax
    0x223e5e5: mov    rdi,r15
    0x223e5e8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223e5ed: mov    rdi,rbx
    0x223e5f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223e500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder>
// XP2 pending 0x223ea10
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & referencedDefinitions) {
    /* XP2 assembly
    0x223ea10: push   r15
    0x223ea12: push   r14
    0x223ea14: push   r13
    0x223ea16: push   r12
    0x223ea18: push   rbx
    0x223ea19: mov    r14,rdx
    0x223ea1c: mov    r12,rsi
    0x223ea1f: mov    rbx,rdi
    0x223ea22: mov    rax,QWORD PTR [rbx]
    0x223ea25: mov    r15,QWORD PTR [rax+0x18]
    0x223ea29: call   1e35ba0 <GameCore::Definition::Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::GetPropertySql()@plt>
    0x223ea2e: mov    edx,0xffffffff
    0x223ea33: mov    rdi,rbx
    0x223ea36: mov    rsi,rax
    0x223ea39: call   r15
    0x223ea3c: mov    r15,rax
    0x223ea3f: test   r15,r15
    0x223ea42: je     223eae4
    0x223ea48: mov    rdi,r12
    0x223ea4b: call   1e441e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::begin()@plt>
    0x223ea50: mov    rbx,rax
    0x223ea53: mov    rdi,r12
    0x223ea56: call   1f34350 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::end()@plt>
    0x223ea5b: mov    r12,rax
    0x223ea5e: cmp    rbx,r12
    0x223ea61: je     223ead3
    0x223ea63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223ea70: mov    rax,QWORD PTR [r15]
    0x223ea73: mov    r13,QWORD PTR [rax+0x68]
    0x223ea77: mov    rdi,QWORD PTR [rbx]
    0x223ea7a: call   1f452f0 <GameCore::Definition::Map_GreatPersonClass::GetDatabaseRowId() const@plt>
    0x223ea7f: mov    esi,0x1
    0x223ea84: mov    rdi,r15
    0x223ea87: mov    edx,eax
    0x223ea89: call   r13
    0x223ea8c: mov    rax,QWORD PTR [r15]
    0x223ea8f: mov    rdi,r15
    0x223ea92: call   QWORD PTR [rax+0x20]
    0x223ea95: test   al,al
    0x223ea97: je     223eac1
    0x223ea99: mov    rax,QWORD PTR [r15]
    0x223ea9c: xor    esi,esi
    0x223ea9e: mov    rdi,r15
    0x223eaa1: call   QWORD PTR [rax+0xf8]
    0x223eaa7: mov    rdi,r14
    0x223eaaa: mov    esi,eax
    0x223eaac: call   1f99be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::AtRow(int) const@plt>
    0x223eab1: test   rax,rax
    0x223eab4: je     223eac1
    0x223eab6: mov    rdi,QWORD PTR [rbx]
    0x223eab9: mov    rsi,rax
    0x223eabc: call   1f480e0 <GameCore::Definition::Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Map_GreatPersonClass*, GameCore::Definition::GreatPersonClass const*)@plt>
    0x223eac1: mov    rax,QWORD PTR [r15]
    0x223eac4: mov    rdi,r15
    0x223eac7: call   QWORD PTR [rax+0x38]
    0x223eaca: add    rbx,0x8
    0x223eace: cmp    r12,rbx
    0x223ead1: jne    223ea70
    0x223ead3: mov    rdi,r15
    0x223ead6: pop    rbx
    0x223ead7: pop    r12
    0x223ead9: pop    r13
    0x223eadb: pop    r14
    0x223eadd: pop    r15
    0x223eadf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223eae4: pop    rbx
    0x223eae5: pop    r12
    0x223eae7: pop    r13
    0x223eae9: pop    r14
    0x223eaeb: pop    r15
    0x223eaed: ret
    0x223eaee: jmp    223eaf2
    0x223eaf0: jmp    223eaf2
    0x223eaf2: mov    rbx,rax
    0x223eaf5: mov    rdi,r15
    0x223eaf8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223eafd: mov    rdi,rbx
    0x223eb00: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223ea10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Map_GreatPersonClassMapSizeReferencePropertyBuilder>
// XP2 pending 0x223eb10
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Map_GreatPersonClassMapSizeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> & referencedDefinitions) {
    /* XP2 assembly
    0x223eb10: push   r15
    0x223eb12: push   r14
    0x223eb14: push   r13
    0x223eb16: push   r12
    0x223eb18: push   rbx
    0x223eb19: mov    r14,rdx
    0x223eb1c: mov    r12,rsi
    0x223eb1f: mov    rbx,rdi
    0x223eb22: mov    rax,QWORD PTR [rbx]
    0x223eb25: mov    r15,QWORD PTR [rax+0x18]
    0x223eb29: call   1e48640 <GameCore::Definition::Map_GreatPersonClassMapSizeReferencePropertyBuilder::GetPropertySql()@plt>
    0x223eb2e: mov    edx,0xffffffff
    0x223eb33: mov    rdi,rbx
    0x223eb36: mov    rsi,rax
    0x223eb39: call   r15
    0x223eb3c: mov    r15,rax
    0x223eb3f: test   r15,r15
    0x223eb42: je     223ebe4
    0x223eb48: mov    rdi,r12
    0x223eb4b: call   1e441e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::begin()@plt>
    0x223eb50: mov    rbx,rax
    0x223eb53: mov    rdi,r12
    0x223eb56: call   1f34350 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::end()@plt>
    0x223eb5b: mov    r12,rax
    0x223eb5e: cmp    rbx,r12
    0x223eb61: je     223ebd3
    0x223eb63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223eb70: mov    rax,QWORD PTR [r15]
    0x223eb73: mov    r13,QWORD PTR [rax+0x68]
    0x223eb77: mov    rdi,QWORD PTR [rbx]
    0x223eb7a: call   1f452f0 <GameCore::Definition::Map_GreatPersonClass::GetDatabaseRowId() const@plt>
    0x223eb7f: mov    esi,0x1
    0x223eb84: mov    rdi,r15
    0x223eb87: mov    edx,eax
    0x223eb89: call   r13
    0x223eb8c: mov    rax,QWORD PTR [r15]
    0x223eb8f: mov    rdi,r15
    0x223eb92: call   QWORD PTR [rax+0x20]
    0x223eb95: test   al,al
    0x223eb97: je     223ebc1
    0x223eb99: mov    rax,QWORD PTR [r15]
    0x223eb9c: xor    esi,esi
    0x223eb9e: mov    rdi,r15
    0x223eba1: call   QWORD PTR [rax+0xf8]
    0x223eba7: mov    rdi,r14
    0x223ebaa: mov    esi,eax
    0x223ebac: call   1e8fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::AtRow(int) const@plt>
    0x223ebb1: test   rax,rax
    0x223ebb4: je     223ebc1
    0x223ebb6: mov    rdi,QWORD PTR [rbx]
    0x223ebb9: mov    rsi,rax
    0x223ebbc: call   1e02ab0 <GameCore::Definition::Map_GreatPersonClassMapSizeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Map_GreatPersonClass*, GameCore::Definition::Map const*)@plt>
    0x223ebc1: mov    rax,QWORD PTR [r15]
    0x223ebc4: mov    rdi,r15
    0x223ebc7: call   QWORD PTR [rax+0x38]
    0x223ebca: add    rbx,0x8
    0x223ebce: cmp    r12,rbx
    0x223ebd1: jne    223eb70
    0x223ebd3: mov    rdi,r15
    0x223ebd6: pop    rbx
    0x223ebd7: pop    r12
    0x223ebd9: pop    r13
    0x223ebdb: pop    r14
    0x223ebdd: pop    r15
    0x223ebdf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ebe4: pop    rbx
    0x223ebe5: pop    r12
    0x223ebe7: pop    r13
    0x223ebe9: pop    r14
    0x223ebeb: pop    r15
    0x223ebed: ret
    0x223ebee: jmp    223ebf2
    0x223ebf0: jmp    223ebf2
    0x223ebf2: mov    rbx,rax
    0x223ebf5: mov    rdi,r15
    0x223ebf8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ebfd: mov    rdi,rbx
    0x223ec00: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223eb10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentCommemorationReferencePropertyBuilder>
// XP2 pending 0x223ef20
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentCommemorationReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> & referencedDefinitions) {
    /* XP2 assembly
    0x223ef20: push   r15
    0x223ef22: push   r14
    0x223ef24: push   r13
    0x223ef26: push   r12
    0x223ef28: push   rbx
    0x223ef29: mov    r14,rdx
    0x223ef2c: mov    r12,rsi
    0x223ef2f: mov    rbx,rdi
    0x223ef32: mov    rax,QWORD PTR [rbx]
    0x223ef35: mov    r15,QWORD PTR [rax+0x18]
    0x223ef39: call   1efe360 <GameCore::Definition::MomentCommemorationReferencePropertyBuilder::GetPropertySql()@plt>
    0x223ef3e: mov    edx,0xffffffff
    0x223ef43: mov    rdi,rbx
    0x223ef46: mov    rsi,rax
    0x223ef49: call   r15
    0x223ef4c: mov    r15,rax
    0x223ef4f: test   r15,r15
    0x223ef52: je     223eff4
    0x223ef58: mov    rdi,r12
    0x223ef5b: call   1e247a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::begin()@plt>
    0x223ef60: mov    rbx,rax
    0x223ef63: mov    rdi,r12
    0x223ef66: call   1f6d310 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::end()@plt>
    0x223ef6b: mov    r12,rax
    0x223ef6e: cmp    rbx,r12
    0x223ef71: je     223efe3
    0x223ef73: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223ef80: mov    rax,QWORD PTR [r15]
    0x223ef83: mov    r13,QWORD PTR [rax+0x68]
    0x223ef87: mov    rdi,QWORD PTR [rbx]
    0x223ef8a: call   1f830c0 <GameCore::Definition::Moment::GetDatabaseRowId() const@plt>
    0x223ef8f: mov    esi,0x1
    0x223ef94: mov    rdi,r15
    0x223ef97: mov    edx,eax
    0x223ef99: call   r13
    0x223ef9c: mov    rax,QWORD PTR [r15]
    0x223ef9f: mov    rdi,r15
    0x223efa2: call   QWORD PTR [rax+0x20]
    0x223efa5: test   al,al
    0x223efa7: je     223efd1
    0x223efa9: mov    rax,QWORD PTR [r15]
    0x223efac: xor    esi,esi
    0x223efae: mov    rdi,r15
    0x223efb1: call   QWORD PTR [rax+0xf8]
    0x223efb7: mov    rdi,r14
    0x223efba: mov    esi,eax
    0x223efbc: call   1f4dbf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::AtRow(int) const@plt>
    0x223efc1: test   rax,rax
    0x223efc4: je     223efd1
    0x223efc6: mov    rdi,QWORD PTR [rbx]
    0x223efc9: mov    rsi,rax
    0x223efcc: call   1f1bc40 <GameCore::Definition::MomentCommemorationReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment*, GameCore::Definition::CommemorationType const*)@plt>
    0x223efd1: mov    rax,QWORD PTR [r15]
    0x223efd4: mov    rdi,r15
    0x223efd7: call   QWORD PTR [rax+0x38]
    0x223efda: add    rbx,0x8
    0x223efde: cmp    r12,rbx
    0x223efe1: jne    223ef80
    0x223efe3: mov    rdi,r15
    0x223efe6: pop    rbx
    0x223efe7: pop    r12
    0x223efe9: pop    r13
    0x223efeb: pop    r14
    0x223efed: pop    r15
    0x223efef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223eff4: pop    rbx
    0x223eff5: pop    r12
    0x223eff7: pop    r13
    0x223eff9: pop    r14
    0x223effb: pop    r15
    0x223effd: ret
    0x223effe: jmp    223f002
    0x223f000: jmp    223f002
    0x223f002: mov    rbx,rax
    0x223f005: mov    rdi,r15
    0x223f008: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f00d: mov    rdi,rbx
    0x223f010: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223ef20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentMaximumGameEraReferencePropertyBuilder>
// XP2 pending 0x223f020
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentMaximumGameEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x223f020: push   r15
    0x223f022: push   r14
    0x223f024: push   r13
    0x223f026: push   r12
    0x223f028: push   rbx
    0x223f029: mov    r14,rdx
    0x223f02c: mov    r12,rsi
    0x223f02f: mov    rbx,rdi
    0x223f032: mov    rax,QWORD PTR [rbx]
    0x223f035: mov    r15,QWORD PTR [rax+0x18]
    0x223f039: call   1e3b850 <GameCore::Definition::MomentMaximumGameEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x223f03e: mov    edx,0xffffffff
    0x223f043: mov    rdi,rbx
    0x223f046: mov    rsi,rax
    0x223f049: call   r15
    0x223f04c: mov    r15,rax
    0x223f04f: test   r15,r15
    0x223f052: je     223f0f4
    0x223f058: mov    rdi,r12
    0x223f05b: call   1e247a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::begin()@plt>
    0x223f060: mov    rbx,rax
    0x223f063: mov    rdi,r12
    0x223f066: call   1f6d310 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::end()@plt>
    0x223f06b: mov    r12,rax
    0x223f06e: cmp    rbx,r12
    0x223f071: je     223f0e3
    0x223f073: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223f080: mov    rax,QWORD PTR [r15]
    0x223f083: mov    r13,QWORD PTR [rax+0x68]
    0x223f087: mov    rdi,QWORD PTR [rbx]
    0x223f08a: call   1f830c0 <GameCore::Definition::Moment::GetDatabaseRowId() const@plt>
    0x223f08f: mov    esi,0x1
    0x223f094: mov    rdi,r15
    0x223f097: mov    edx,eax
    0x223f099: call   r13
    0x223f09c: mov    rax,QWORD PTR [r15]
    0x223f09f: mov    rdi,r15
    0x223f0a2: call   QWORD PTR [rax+0x20]
    0x223f0a5: test   al,al
    0x223f0a7: je     223f0d1
    0x223f0a9: mov    rax,QWORD PTR [r15]
    0x223f0ac: xor    esi,esi
    0x223f0ae: mov    rdi,r15
    0x223f0b1: call   QWORD PTR [rax+0xf8]
    0x223f0b7: mov    rdi,r14
    0x223f0ba: mov    esi,eax
    0x223f0bc: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x223f0c1: test   rax,rax
    0x223f0c4: je     223f0d1
    0x223f0c6: mov    rdi,QWORD PTR [rbx]
    0x223f0c9: mov    rsi,rax
    0x223f0cc: call   1f271f0 <GameCore::Definition::MomentMaximumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment*, GameCore::Definition::Era const*)@plt>
    0x223f0d1: mov    rax,QWORD PTR [r15]
    0x223f0d4: mov    rdi,r15
    0x223f0d7: call   QWORD PTR [rax+0x38]
    0x223f0da: add    rbx,0x8
    0x223f0de: cmp    r12,rbx
    0x223f0e1: jne    223f080
    0x223f0e3: mov    rdi,r15
    0x223f0e6: pop    rbx
    0x223f0e7: pop    r12
    0x223f0e9: pop    r13
    0x223f0eb: pop    r14
    0x223f0ed: pop    r15
    0x223f0ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f0f4: pop    rbx
    0x223f0f5: pop    r12
    0x223f0f7: pop    r13
    0x223f0f9: pop    r14
    0x223f0fb: pop    r15
    0x223f0fd: ret
    0x223f0fe: jmp    223f102
    0x223f100: jmp    223f102
    0x223f102: mov    rbx,rax
    0x223f105: mov    rdi,r15
    0x223f108: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f10d: mov    rdi,rbx
    0x223f110: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentMinimumGameEraReferencePropertyBuilder>
// XP2 pending 0x223f120
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentMinimumGameEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x223f120: push   r15
    0x223f122: push   r14
    0x223f124: push   r13
    0x223f126: push   r12
    0x223f128: push   rbx
    0x223f129: mov    r14,rdx
    0x223f12c: mov    r12,rsi
    0x223f12f: mov    rbx,rdi
    0x223f132: mov    rax,QWORD PTR [rbx]
    0x223f135: mov    r15,QWORD PTR [rax+0x18]
    0x223f139: call   1f6e560 <GameCore::Definition::MomentMinimumGameEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x223f13e: mov    edx,0xffffffff
    0x223f143: mov    rdi,rbx
    0x223f146: mov    rsi,rax
    0x223f149: call   r15
    0x223f14c: mov    r15,rax
    0x223f14f: test   r15,r15
    0x223f152: je     223f1f4
    0x223f158: mov    rdi,r12
    0x223f15b: call   1e247a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::begin()@plt>
    0x223f160: mov    rbx,rax
    0x223f163: mov    rdi,r12
    0x223f166: call   1f6d310 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::end()@plt>
    0x223f16b: mov    r12,rax
    0x223f16e: cmp    rbx,r12
    0x223f171: je     223f1e3
    0x223f173: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223f180: mov    rax,QWORD PTR [r15]
    0x223f183: mov    r13,QWORD PTR [rax+0x68]
    0x223f187: mov    rdi,QWORD PTR [rbx]
    0x223f18a: call   1f830c0 <GameCore::Definition::Moment::GetDatabaseRowId() const@plt>
    0x223f18f: mov    esi,0x1
    0x223f194: mov    rdi,r15
    0x223f197: mov    edx,eax
    0x223f199: call   r13
    0x223f19c: mov    rax,QWORD PTR [r15]
    0x223f19f: mov    rdi,r15
    0x223f1a2: call   QWORD PTR [rax+0x20]
    0x223f1a5: test   al,al
    0x223f1a7: je     223f1d1
    0x223f1a9: mov    rax,QWORD PTR [r15]
    0x223f1ac: xor    esi,esi
    0x223f1ae: mov    rdi,r15
    0x223f1b1: call   QWORD PTR [rax+0xf8]
    0x223f1b7: mov    rdi,r14
    0x223f1ba: mov    esi,eax
    0x223f1bc: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x223f1c1: test   rax,rax
    0x223f1c4: je     223f1d1
    0x223f1c6: mov    rdi,QWORD PTR [rbx]
    0x223f1c9: mov    rsi,rax
    0x223f1cc: call   1f6ae30 <GameCore::Definition::MomentMinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment*, GameCore::Definition::Era const*)@plt>
    0x223f1d1: mov    rax,QWORD PTR [r15]
    0x223f1d4: mov    rdi,r15
    0x223f1d7: call   QWORD PTR [rax+0x38]
    0x223f1da: add    rbx,0x8
    0x223f1de: cmp    r12,rbx
    0x223f1e1: jne    223f180
    0x223f1e3: mov    rdi,r15
    0x223f1e6: pop    rbx
    0x223f1e7: pop    r12
    0x223f1e9: pop    r13
    0x223f1eb: pop    r14
    0x223f1ed: pop    r15
    0x223f1ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f1f4: pop    rbx
    0x223f1f5: pop    r12
    0x223f1f7: pop    r13
    0x223f1f9: pop    r14
    0x223f1fb: pop    r15
    0x223f1fd: ret
    0x223f1fe: jmp    223f202
    0x223f200: jmp    223f202
    0x223f202: mov    rbx,rax
    0x223f205: mov    rdi,r15
    0x223f208: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f20d: mov    rdi,rbx
    0x223f210: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentObsoleteEraReferencePropertyBuilder>
// XP2 pending 0x223f220
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentObsoleteEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x223f220: push   r15
    0x223f222: push   r14
    0x223f224: push   r13
    0x223f226: push   r12
    0x223f228: push   rbx
    0x223f229: mov    r14,rdx
    0x223f22c: mov    r12,rsi
    0x223f22f: mov    rbx,rdi
    0x223f232: mov    rax,QWORD PTR [rbx]
    0x223f235: mov    r15,QWORD PTR [rax+0x18]
    0x223f239: call   1f3c440 <GameCore::Definition::MomentObsoleteEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x223f23e: mov    edx,0xffffffff
    0x223f243: mov    rdi,rbx
    0x223f246: mov    rsi,rax
    0x223f249: call   r15
    0x223f24c: mov    r15,rax
    0x223f24f: test   r15,r15
    0x223f252: je     223f2f4
    0x223f258: mov    rdi,r12
    0x223f25b: call   1e247a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::begin()@plt>
    0x223f260: mov    rbx,rax
    0x223f263: mov    rdi,r12
    0x223f266: call   1f6d310 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::end()@plt>
    0x223f26b: mov    r12,rax
    0x223f26e: cmp    rbx,r12
    0x223f271: je     223f2e3
    0x223f273: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223f280: mov    rax,QWORD PTR [r15]
    0x223f283: mov    r13,QWORD PTR [rax+0x68]
    0x223f287: mov    rdi,QWORD PTR [rbx]
    0x223f28a: call   1f830c0 <GameCore::Definition::Moment::GetDatabaseRowId() const@plt>
    0x223f28f: mov    esi,0x1
    0x223f294: mov    rdi,r15
    0x223f297: mov    edx,eax
    0x223f299: call   r13
    0x223f29c: mov    rax,QWORD PTR [r15]
    0x223f29f: mov    rdi,r15
    0x223f2a2: call   QWORD PTR [rax+0x20]
    0x223f2a5: test   al,al
    0x223f2a7: je     223f2d1
    0x223f2a9: mov    rax,QWORD PTR [r15]
    0x223f2ac: xor    esi,esi
    0x223f2ae: mov    rdi,r15
    0x223f2b1: call   QWORD PTR [rax+0xf8]
    0x223f2b7: mov    rdi,r14
    0x223f2ba: mov    esi,eax
    0x223f2bc: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x223f2c1: test   rax,rax
    0x223f2c4: je     223f2d1
    0x223f2c6: mov    rdi,QWORD PTR [rbx]
    0x223f2c9: mov    rsi,rax
    0x223f2cc: call   1e3ddd0 <GameCore::Definition::MomentObsoleteEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment*, GameCore::Definition::Era const*)@plt>
    0x223f2d1: mov    rax,QWORD PTR [r15]
    0x223f2d4: mov    rdi,r15
    0x223f2d7: call   QWORD PTR [rax+0x38]
    0x223f2da: add    rbx,0x8
    0x223f2de: cmp    r12,rbx
    0x223f2e1: jne    223f280
    0x223f2e3: mov    rdi,r15
    0x223f2e6: pop    rbx
    0x223f2e7: pop    r12
    0x223f2e9: pop    r13
    0x223f2eb: pop    r14
    0x223f2ed: pop    r15
    0x223f2ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f2f4: pop    rbx
    0x223f2f5: pop    r12
    0x223f2f7: pop    r13
    0x223f2f9: pop    r14
    0x223f2fb: pop    r15
    0x223f2fd: ret
    0x223f2fe: jmp    223f302
    0x223f300: jmp    223f302
    0x223f302: mov    rbx,rax
    0x223f305: mov    rdi,r15
    0x223f308: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f30d: mov    rdi,rbx
    0x223f310: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f220";
}
#endif // XP2 scaffold
