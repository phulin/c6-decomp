
#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeDistrictReferencePropertyBuilder>
// XP2 pending 0x221fcb0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x221fcb0: push   r15
    0x221fcb2: push   r14
    0x221fcb4: push   r13
    0x221fcb6: push   r12
    0x221fcb8: push   rbx
    0x221fcb9: mov    r14,rdx
    0x221fcbc: mov    r12,rsi
    0x221fcbf: mov    rbx,rdi
    0x221fcc2: mov    rax,QWORD PTR [rbx]
    0x221fcc5: mov    r15,QWORD PTR [rax+0x18]
    0x221fcc9: call   1f80490 <GameCore::Definition::Adjacency_YieldChangeDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x221fcce: mov    edx,0xffffffff
    0x221fcd3: mov    rdi,rbx
    0x221fcd6: mov    rsi,rax
    0x221fcd9: call   r15
    0x221fcdc: mov    r15,rax
    0x221fcdf: test   r15,r15
    0x221fce2: je     221fd84
    0x221fce8: mov    rdi,r12
    0x221fceb: call   1fac660 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::begin()@plt>
    0x221fcf0: mov    rbx,rax
    0x221fcf3: mov    rdi,r12
    0x221fcf6: call   1f60ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::end()@plt>
    0x221fcfb: mov    r12,rax
    0x221fcfe: cmp    rbx,r12
    0x221fd01: je     221fd73
    0x221fd03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x221fd10: mov    rax,QWORD PTR [r15]
    0x221fd13: mov    r13,QWORD PTR [rax+0x68]
    0x221fd17: mov    rdi,QWORD PTR [rbx]
    0x221fd1a: call   1e38a10 <GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const@plt>
    0x221fd1f: mov    esi,0x1
    0x221fd24: mov    rdi,r15
    0x221fd27: mov    edx,eax
    0x221fd29: call   r13
    0x221fd2c: mov    rax,QWORD PTR [r15]
    0x221fd2f: mov    rdi,r15
    0x221fd32: call   QWORD PTR [rax+0x20]
    0x221fd35: test   al,al
    0x221fd37: je     221fd61
    0x221fd39: mov    rax,QWORD PTR [r15]
    0x221fd3c: xor    esi,esi
    0x221fd3e: mov    rdi,r15
    0x221fd41: call   QWORD PTR [rax+0xf8]
    0x221fd47: mov    rdi,r14
    0x221fd4a: mov    esi,eax
    0x221fd4c: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x221fd51: test   rax,rax
    0x221fd54: je     221fd61
    0x221fd56: mov    rdi,QWORD PTR [rbx]
    0x221fd59: mov    rsi,rax
    0x221fd5c: call   1f40050 <GameCore::Definition::Adjacency_YieldChangeDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange*, GameCore::Definition::District const*)@plt>
    0x221fd61: mov    rax,QWORD PTR [r15]
    0x221fd64: mov    rdi,r15
    0x221fd67: call   QWORD PTR [rax+0x38]
    0x221fd6a: add    rbx,0x8
    0x221fd6e: cmp    r12,rbx
    0x221fd71: jne    221fd10
    0x221fd73: mov    rdi,r15
    0x221fd76: pop    rbx
    0x221fd77: pop    r12
    0x221fd79: pop    r13
    0x221fd7b: pop    r14
    0x221fd7d: pop    r15
    0x221fd7f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x221fd84: pop    rbx
    0x221fd85: pop    r12
    0x221fd87: pop    r13
    0x221fd89: pop    r14
    0x221fd8b: pop    r15
    0x221fd8d: ret
    0x221fd8e: jmp    221fd92
    0x221fd90: jmp    221fd92
    0x221fd92: mov    rbx,rax
    0x221fd95: mov    rdi,r15
    0x221fd98: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x221fd9d: mov    rdi,rbx
    0x221fda0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221fcb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeFeatureReferencePropertyBuilder>
// XP2 pending 0x221fdb0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeFeatureReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x221fdb0: push   r15
    0x221fdb2: push   r14
    0x221fdb4: push   r13
    0x221fdb6: push   r12
    0x221fdb8: push   rbx
    0x221fdb9: mov    r14,rdx
    0x221fdbc: mov    r12,rsi
    0x221fdbf: mov    rbx,rdi
    0x221fdc2: mov    rax,QWORD PTR [rbx]
    0x221fdc5: mov    r15,QWORD PTR [rax+0x18]
    0x221fdc9: call   1e93b60 <GameCore::Definition::Adjacency_YieldChangeFeatureReferencePropertyBuilder::GetPropertySql()@plt>
    0x221fdce: mov    edx,0xffffffff
    0x221fdd3: mov    rdi,rbx
    0x221fdd6: mov    rsi,rax
    0x221fdd9: call   r15
    0x221fddc: mov    r15,rax
    0x221fddf: test   r15,r15
    0x221fde2: je     221fe84
    0x221fde8: mov    rdi,r12
    0x221fdeb: call   1fac660 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::begin()@plt>
    0x221fdf0: mov    rbx,rax
    0x221fdf3: mov    rdi,r12
    0x221fdf6: call   1f60ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::end()@plt>
    0x221fdfb: mov    r12,rax
    0x221fdfe: cmp    rbx,r12
    0x221fe01: je     221fe73
    0x221fe03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x221fe10: mov    rax,QWORD PTR [r15]
    0x221fe13: mov    r13,QWORD PTR [rax+0x68]
    0x221fe17: mov    rdi,QWORD PTR [rbx]
    0x221fe1a: call   1e38a10 <GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const@plt>
    0x221fe1f: mov    esi,0x1
    0x221fe24: mov    rdi,r15
    0x221fe27: mov    edx,eax
    0x221fe29: call   r13
    0x221fe2c: mov    rax,QWORD PTR [r15]
    0x221fe2f: mov    rdi,r15
    0x221fe32: call   QWORD PTR [rax+0x20]
    0x221fe35: test   al,al
    0x221fe37: je     221fe61
    0x221fe39: mov    rax,QWORD PTR [r15]
    0x221fe3c: xor    esi,esi
    0x221fe3e: mov    rdi,r15
    0x221fe41: call   QWORD PTR [rax+0xf8]
    0x221fe47: mov    rdi,r14
    0x221fe4a: mov    esi,eax
    0x221fe4c: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x221fe51: test   rax,rax
    0x221fe54: je     221fe61
    0x221fe56: mov    rdi,QWORD PTR [rbx]
    0x221fe59: mov    rsi,rax
    0x221fe5c: call   1eddac0 <GameCore::Definition::Adjacency_YieldChangeFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange*, GameCore::Definition::Feature const*)@plt>
    0x221fe61: mov    rax,QWORD PTR [r15]
    0x221fe64: mov    rdi,r15
    0x221fe67: call   QWORD PTR [rax+0x38]
    0x221fe6a: add    rbx,0x8
    0x221fe6e: cmp    r12,rbx
    0x221fe71: jne    221fe10
    0x221fe73: mov    rdi,r15
    0x221fe76: pop    rbx
    0x221fe77: pop    r12
    0x221fe79: pop    r13
    0x221fe7b: pop    r14
    0x221fe7d: pop    r15
    0x221fe7f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x221fe84: pop    rbx
    0x221fe85: pop    r12
    0x221fe87: pop    r13
    0x221fe89: pop    r14
    0x221fe8b: pop    r15
    0x221fe8d: ret
    0x221fe8e: jmp    221fe92
    0x221fe90: jmp    221fe92
    0x221fe92: mov    rbx,rax
    0x221fe95: mov    rdi,r15
    0x221fe98: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x221fe9d: mov    rdi,rbx
    0x221fea0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221fdb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeImprovementReferencePropertyBuilder>
// XP2 pending 0x221feb0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeImprovementReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x221feb0: push   r15
    0x221feb2: push   r14
    0x221feb4: push   r13
    0x221feb6: push   r12
    0x221feb8: push   rbx
    0x221feb9: mov    r14,rdx
    0x221febc: mov    r12,rsi
    0x221febf: mov    rbx,rdi
    0x221fec2: mov    rax,QWORD PTR [rbx]
    0x221fec5: mov    r15,QWORD PTR [rax+0x18]
    0x221fec9: call   1ed9270 <GameCore::Definition::Adjacency_YieldChangeImprovementReferencePropertyBuilder::GetPropertySql()@plt>
    0x221fece: mov    edx,0xffffffff
    0x221fed3: mov    rdi,rbx
    0x221fed6: mov    rsi,rax
    0x221fed9: call   r15
    0x221fedc: mov    r15,rax
    0x221fedf: test   r15,r15
    0x221fee2: je     221ff84
    0x221fee8: mov    rdi,r12
    0x221feeb: call   1fac660 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::begin()@plt>
    0x221fef0: mov    rbx,rax
    0x221fef3: mov    rdi,r12
    0x221fef6: call   1f60ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::end()@plt>
    0x221fefb: mov    r12,rax
    0x221fefe: cmp    rbx,r12
    0x221ff01: je     221ff73
    0x221ff03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x221ff10: mov    rax,QWORD PTR [r15]
    0x221ff13: mov    r13,QWORD PTR [rax+0x68]
    0x221ff17: mov    rdi,QWORD PTR [rbx]
    0x221ff1a: call   1e38a10 <GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const@plt>
    0x221ff1f: mov    esi,0x1
    0x221ff24: mov    rdi,r15
    0x221ff27: mov    edx,eax
    0x221ff29: call   r13
    0x221ff2c: mov    rax,QWORD PTR [r15]
    0x221ff2f: mov    rdi,r15
    0x221ff32: call   QWORD PTR [rax+0x20]
    0x221ff35: test   al,al
    0x221ff37: je     221ff61
    0x221ff39: mov    rax,QWORD PTR [r15]
    0x221ff3c: xor    esi,esi
    0x221ff3e: mov    rdi,r15
    0x221ff41: call   QWORD PTR [rax+0xf8]
    0x221ff47: mov    rdi,r14
    0x221ff4a: mov    esi,eax
    0x221ff4c: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x221ff51: test   rax,rax
    0x221ff54: je     221ff61
    0x221ff56: mov    rdi,QWORD PTR [rbx]
    0x221ff59: mov    rsi,rax
    0x221ff5c: call   1e911d0 <GameCore::Definition::Adjacency_YieldChangeImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange*, GameCore::Definition::Improvement const*)@plt>
    0x221ff61: mov    rax,QWORD PTR [r15]
    0x221ff64: mov    rdi,r15
    0x221ff67: call   QWORD PTR [rax+0x38]
    0x221ff6a: add    rbx,0x8
    0x221ff6e: cmp    r12,rbx
    0x221ff71: jne    221ff10
    0x221ff73: mov    rdi,r15
    0x221ff76: pop    rbx
    0x221ff77: pop    r12
    0x221ff79: pop    r13
    0x221ff7b: pop    r14
    0x221ff7d: pop    r15
    0x221ff7f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x221ff84: pop    rbx
    0x221ff85: pop    r12
    0x221ff87: pop    r13
    0x221ff89: pop    r14
    0x221ff8b: pop    r15
    0x221ff8d: ret
    0x221ff8e: jmp    221ff92
    0x221ff90: jmp    221ff92
    0x221ff92: mov    rbx,rax
    0x221ff95: mov    rdi,r15
    0x221ff98: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x221ff9d: mov    rdi,rbx
    0x221ffa0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221feb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder>
// XP2 pending 0x221ffb0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x221ffb0: push   r15
    0x221ffb2: push   r14
    0x221ffb4: push   r13
    0x221ffb6: push   r12
    0x221ffb8: push   rbx
    0x221ffb9: mov    r14,rdx
    0x221ffbc: mov    r12,rsi
    0x221ffbf: mov    rbx,rdi
    0x221ffc2: mov    rax,QWORD PTR [rbx]
    0x221ffc5: mov    r15,QWORD PTR [rax+0x18]
    0x221ffc9: call   1e7fb30 <GameCore::Definition::Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x221ffce: mov    edx,0xffffffff
    0x221ffd3: mov    rdi,rbx
    0x221ffd6: mov    rsi,rax
    0x221ffd9: call   r15
    0x221ffdc: mov    r15,rax
    0x221ffdf: test   r15,r15
    0x221ffe2: je     2220084
    0x221ffe8: mov    rdi,r12
    0x221ffeb: call   1fac660 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::begin()@plt>
    0x221fff0: mov    rbx,rax
    0x221fff3: mov    rdi,r12
    0x221fff6: call   1f60ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::end()@plt>
    0x221fffb: mov    r12,rax
    0x221fffe: cmp    rbx,r12
    0x2220001: je     2220073
    0x2220003: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2220010: mov    rax,QWORD PTR [r15]
    0x2220013: mov    r13,QWORD PTR [rax+0x68]
    0x2220017: mov    rdi,QWORD PTR [rbx]
    0x222001a: call   1e38a10 <GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const@plt>
    0x222001f: mov    esi,0x1
    0x2220024: mov    rdi,r15
    0x2220027: mov    edx,eax
    0x2220029: call   r13
    0x222002c: mov    rax,QWORD PTR [r15]
    0x222002f: mov    rdi,r15
    0x2220032: call   QWORD PTR [rax+0x20]
    0x2220035: test   al,al
    0x2220037: je     2220061
    0x2220039: mov    rax,QWORD PTR [r15]
    0x222003c: xor    esi,esi
    0x222003e: mov    rdi,r15
    0x2220041: call   QWORD PTR [rax+0xf8]
    0x2220047: mov    rdi,r14
    0x222004a: mov    esi,eax
    0x222004c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2220051: test   rax,rax
    0x2220054: je     2220061
    0x2220056: mov    rdi,QWORD PTR [rbx]
    0x2220059: mov    rsi,rax
    0x222005c: call   1f19970 <GameCore::Definition::Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange*, GameCore::Definition::Civic const*)@plt>
    0x2220061: mov    rax,QWORD PTR [r15]
    0x2220064: mov    rdi,r15
    0x2220067: call   QWORD PTR [rax+0x38]
    0x222006a: add    rbx,0x8
    0x222006e: cmp    r12,rbx
    0x2220071: jne    2220010
    0x2220073: mov    rdi,r15
    0x2220076: pop    rbx
    0x2220077: pop    r12
    0x2220079: pop    r13
    0x222007b: pop    r14
    0x222007d: pop    r15
    0x222007f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220084: pop    rbx
    0x2220085: pop    r12
    0x2220087: pop    r13
    0x2220089: pop    r14
    0x222008b: pop    r15
    0x222008d: ret
    0x222008e: jmp    2220092
    0x2220090: jmp    2220092
    0x2220092: mov    rbx,rax
    0x2220095: mov    rdi,r15
    0x2220098: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222009d: mov    rdi,rbx
    0x22200a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221ffb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder>
// XP2 pending 0x22200b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x22200b0: push   r15
    0x22200b2: push   r14
    0x22200b4: push   r13
    0x22200b6: push   r12
    0x22200b8: push   rbx
    0x22200b9: mov    r14,rdx
    0x22200bc: mov    r12,rsi
    0x22200bf: mov    rbx,rdi
    0x22200c2: mov    rax,QWORD PTR [rbx]
    0x22200c5: mov    r15,QWORD PTR [rax+0x18]
    0x22200c9: call   1dfe840 <GameCore::Definition::Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x22200ce: mov    edx,0xffffffff
    0x22200d3: mov    rdi,rbx
    0x22200d6: mov    rsi,rax
    0x22200d9: call   r15
    0x22200dc: mov    r15,rax
    0x22200df: test   r15,r15
    0x22200e2: je     2220184
    0x22200e8: mov    rdi,r12
    0x22200eb: call   1fac660 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::begin()@plt>
    0x22200f0: mov    rbx,rax
    0x22200f3: mov    rdi,r12
    0x22200f6: call   1f60ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::end()@plt>
    0x22200fb: mov    r12,rax
    0x22200fe: cmp    rbx,r12
    0x2220101: je     2220173
    0x2220103: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2220110: mov    rax,QWORD PTR [r15]
    0x2220113: mov    r13,QWORD PTR [rax+0x68]
    0x2220117: mov    rdi,QWORD PTR [rbx]
    0x222011a: call   1e38a10 <GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const@plt>
    0x222011f: mov    esi,0x1
    0x2220124: mov    rdi,r15
    0x2220127: mov    edx,eax
    0x2220129: call   r13
    0x222012c: mov    rax,QWORD PTR [r15]
    0x222012f: mov    rdi,r15
    0x2220132: call   QWORD PTR [rax+0x20]
    0x2220135: test   al,al
    0x2220137: je     2220161
    0x2220139: mov    rax,QWORD PTR [r15]
    0x222013c: xor    esi,esi
    0x222013e: mov    rdi,r15
    0x2220141: call   QWORD PTR [rax+0xf8]
    0x2220147: mov    rdi,r14
    0x222014a: mov    esi,eax
    0x222014c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2220151: test   rax,rax
    0x2220154: je     2220161
    0x2220156: mov    rdi,QWORD PTR [rbx]
    0x2220159: mov    rsi,rax
    0x222015c: call   1e58700 <GameCore::Definition::Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange*, GameCore::Definition::Technology const*)@plt>
    0x2220161: mov    rax,QWORD PTR [r15]
    0x2220164: mov    rdi,r15
    0x2220167: call   QWORD PTR [rax+0x38]
    0x222016a: add    rbx,0x8
    0x222016e: cmp    r12,rbx
    0x2220171: jne    2220110
    0x2220173: mov    rdi,r15
    0x2220176: pop    rbx
    0x2220177: pop    r12
    0x2220179: pop    r13
    0x222017b: pop    r14
    0x222017d: pop    r15
    0x222017f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220184: pop    rbx
    0x2220185: pop    r12
    0x2220187: pop    r13
    0x2220189: pop    r14
    0x222018b: pop    r15
    0x222018d: ret
    0x222018e: jmp    2220192
    0x2220190: jmp    2220192
    0x2220192: mov    rbx,rax
    0x2220195: mov    rdi,r15
    0x2220198: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222019d: mov    rdi,rbx
    0x22201a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22200b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangePrereqCivicReferencePropertyBuilder>
// XP2 pending 0x22201b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangePrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x22201b0: push   r15
    0x22201b2: push   r14
    0x22201b4: push   r13
    0x22201b6: push   r12
    0x22201b8: push   rbx
    0x22201b9: mov    r14,rdx
    0x22201bc: mov    r12,rsi
    0x22201bf: mov    rbx,rdi
    0x22201c2: mov    rax,QWORD PTR [rbx]
    0x22201c5: mov    r15,QWORD PTR [rax+0x18]
    0x22201c9: call   1f7e860 <GameCore::Definition::Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x22201ce: mov    edx,0xffffffff
    0x22201d3: mov    rdi,rbx
    0x22201d6: mov    rsi,rax
    0x22201d9: call   r15
    0x22201dc: mov    r15,rax
    0x22201df: test   r15,r15
    0x22201e2: je     2220284
    0x22201e8: mov    rdi,r12
    0x22201eb: call   1fac660 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::begin()@plt>
    0x22201f0: mov    rbx,rax
    0x22201f3: mov    rdi,r12
    0x22201f6: call   1f60ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::end()@plt>
    0x22201fb: mov    r12,rax
    0x22201fe: cmp    rbx,r12
    0x2220201: je     2220273
    0x2220203: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2220210: mov    rax,QWORD PTR [r15]
    0x2220213: mov    r13,QWORD PTR [rax+0x68]
    0x2220217: mov    rdi,QWORD PTR [rbx]
    0x222021a: call   1e38a10 <GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const@plt>
    0x222021f: mov    esi,0x1
    0x2220224: mov    rdi,r15
    0x2220227: mov    edx,eax
    0x2220229: call   r13
    0x222022c: mov    rax,QWORD PTR [r15]
    0x222022f: mov    rdi,r15
    0x2220232: call   QWORD PTR [rax+0x20]
    0x2220235: test   al,al
    0x2220237: je     2220261
    0x2220239: mov    rax,QWORD PTR [r15]
    0x222023c: xor    esi,esi
    0x222023e: mov    rdi,r15
    0x2220241: call   QWORD PTR [rax+0xf8]
    0x2220247: mov    rdi,r14
    0x222024a: mov    esi,eax
    0x222024c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2220251: test   rax,rax
    0x2220254: je     2220261
    0x2220256: mov    rdi,QWORD PTR [rbx]
    0x2220259: mov    rsi,rax
    0x222025c: call   1ed5130 <GameCore::Definition::Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange*, GameCore::Definition::Civic const*)@plt>
    0x2220261: mov    rax,QWORD PTR [r15]
    0x2220264: mov    rdi,r15
    0x2220267: call   QWORD PTR [rax+0x38]
    0x222026a: add    rbx,0x8
    0x222026e: cmp    r12,rbx
    0x2220271: jne    2220210
    0x2220273: mov    rdi,r15
    0x2220276: pop    rbx
    0x2220277: pop    r12
    0x2220279: pop    r13
    0x222027b: pop    r14
    0x222027d: pop    r15
    0x222027f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220284: pop    rbx
    0x2220285: pop    r12
    0x2220287: pop    r13
    0x2220289: pop    r14
    0x222028b: pop    r15
    0x222028d: ret
    0x222028e: jmp    2220292
    0x2220290: jmp    2220292
    0x2220292: mov    rbx,rax
    0x2220295: mov    rdi,r15
    0x2220298: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222029d: mov    rdi,rbx
    0x22202a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22201b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangePrereqTechReferencePropertyBuilder>
// XP2 pending 0x22202b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangePrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x22202b0: push   r15
    0x22202b2: push   r14
    0x22202b4: push   r13
    0x22202b6: push   r12
    0x22202b8: push   rbx
    0x22202b9: mov    r14,rdx
    0x22202bc: mov    r12,rsi
    0x22202bf: mov    rbx,rdi
    0x22202c2: mov    rax,QWORD PTR [rbx]
    0x22202c5: mov    r15,QWORD PTR [rax+0x18]
    0x22202c9: call   1e047c0 <GameCore::Definition::Adjacency_YieldChangePrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x22202ce: mov    edx,0xffffffff
    0x22202d3: mov    rdi,rbx
    0x22202d6: mov    rsi,rax
    0x22202d9: call   r15
    0x22202dc: mov    r15,rax
    0x22202df: test   r15,r15
    0x22202e2: je     2220384
    0x22202e8: mov    rdi,r12
    0x22202eb: call   1fac660 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::begin()@plt>
    0x22202f0: mov    rbx,rax
    0x22202f3: mov    rdi,r12
    0x22202f6: call   1f60ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::end()@plt>
    0x22202fb: mov    r12,rax
    0x22202fe: cmp    rbx,r12
    0x2220301: je     2220373
    0x2220303: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2220310: mov    rax,QWORD PTR [r15]
    0x2220313: mov    r13,QWORD PTR [rax+0x68]
    0x2220317: mov    rdi,QWORD PTR [rbx]
    0x222031a: call   1e38a10 <GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const@plt>
    0x222031f: mov    esi,0x1
    0x2220324: mov    rdi,r15
    0x2220327: mov    edx,eax
    0x2220329: call   r13
    0x222032c: mov    rax,QWORD PTR [r15]
    0x222032f: mov    rdi,r15
    0x2220332: call   QWORD PTR [rax+0x20]
    0x2220335: test   al,al
    0x2220337: je     2220361
    0x2220339: mov    rax,QWORD PTR [r15]
    0x222033c: xor    esi,esi
    0x222033e: mov    rdi,r15
    0x2220341: call   QWORD PTR [rax+0xf8]
    0x2220347: mov    rdi,r14
    0x222034a: mov    esi,eax
    0x222034c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2220351: test   rax,rax
    0x2220354: je     2220361
    0x2220356: mov    rdi,QWORD PTR [rbx]
    0x2220359: mov    rsi,rax
    0x222035c: call   1ee47d0 <GameCore::Definition::Adjacency_YieldChangePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange*, GameCore::Definition::Technology const*)@plt>
    0x2220361: mov    rax,QWORD PTR [r15]
    0x2220364: mov    rdi,r15
    0x2220367: call   QWORD PTR [rax+0x38]
    0x222036a: add    rbx,0x8
    0x222036e: cmp    r12,rbx
    0x2220371: jne    2220310
    0x2220373: mov    rdi,r15
    0x2220376: pop    rbx
    0x2220377: pop    r12
    0x2220379: pop    r13
    0x222037b: pop    r14
    0x222037d: pop    r15
    0x222037f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220384: pop    rbx
    0x2220385: pop    r12
    0x2220387: pop    r13
    0x2220389: pop    r14
    0x222038b: pop    r15
    0x222038d: ret
    0x222038e: jmp    2220392
    0x2220390: jmp    2220392
    0x2220392: mov    rbx,rax
    0x2220395: mov    rdi,r15
    0x2220398: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222039d: mov    rdi,rbx
    0x22203a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22202b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeTerrainReferencePropertyBuilder>
// XP2 pending 0x22203b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeTerrainReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x22203b0: push   r15
    0x22203b2: push   r14
    0x22203b4: push   r13
    0x22203b6: push   r12
    0x22203b8: push   rbx
    0x22203b9: mov    r14,rdx
    0x22203bc: mov    r12,rsi
    0x22203bf: mov    rbx,rdi
    0x22203c2: mov    rax,QWORD PTR [rbx]
    0x22203c5: mov    r15,QWORD PTR [rax+0x18]
    0x22203c9: call   1e35bf0 <GameCore::Definition::Adjacency_YieldChangeTerrainReferencePropertyBuilder::GetPropertySql()@plt>
    0x22203ce: mov    edx,0xffffffff
    0x22203d3: mov    rdi,rbx
    0x22203d6: mov    rsi,rax
    0x22203d9: call   r15
    0x22203dc: mov    r15,rax
    0x22203df: test   r15,r15
    0x22203e2: je     2220484
    0x22203e8: mov    rdi,r12
    0x22203eb: call   1fac660 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::begin()@plt>
    0x22203f0: mov    rbx,rax
    0x22203f3: mov    rdi,r12
    0x22203f6: call   1f60ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::end()@plt>
    0x22203fb: mov    r12,rax
    0x22203fe: cmp    rbx,r12
    0x2220401: je     2220473
    0x2220403: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2220410: mov    rax,QWORD PTR [r15]
    0x2220413: mov    r13,QWORD PTR [rax+0x68]
    0x2220417: mov    rdi,QWORD PTR [rbx]
    0x222041a: call   1e38a10 <GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const@plt>
    0x222041f: mov    esi,0x1
    0x2220424: mov    rdi,r15
    0x2220427: mov    edx,eax
    0x2220429: call   r13
    0x222042c: mov    rax,QWORD PTR [r15]
    0x222042f: mov    rdi,r15
    0x2220432: call   QWORD PTR [rax+0x20]
    0x2220435: test   al,al
    0x2220437: je     2220461
    0x2220439: mov    rax,QWORD PTR [r15]
    0x222043c: xor    esi,esi
    0x222043e: mov    rdi,r15
    0x2220441: call   QWORD PTR [rax+0xf8]
    0x2220447: mov    rdi,r14
    0x222044a: mov    esi,eax
    0x222044c: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x2220451: test   rax,rax
    0x2220454: je     2220461
    0x2220456: mov    rdi,QWORD PTR [rbx]
    0x2220459: mov    rsi,rax
    0x222045c: call   1e75720 <GameCore::Definition::Adjacency_YieldChangeTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange*, GameCore::Definition::Terrain const*)@plt>
    0x2220461: mov    rax,QWORD PTR [r15]
    0x2220464: mov    rdi,r15
    0x2220467: call   QWORD PTR [rax+0x38]
    0x222046a: add    rbx,0x8
    0x222046e: cmp    r12,rbx
    0x2220471: jne    2220410
    0x2220473: mov    rdi,r15
    0x2220476: pop    rbx
    0x2220477: pop    r12
    0x2220479: pop    r13
    0x222047b: pop    r14
    0x222047d: pop    r15
    0x222047f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220484: pop    rbx
    0x2220485: pop    r12
    0x2220487: pop    r13
    0x2220489: pop    r14
    0x222048b: pop    r15
    0x222048d: ret
    0x222048e: jmp    2220492
    0x2220490: jmp    2220492
    0x2220492: mov    rbx,rax
    0x2220495: mov    rdi,r15
    0x2220498: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222049d: mov    rdi,rbx
    0x22204a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22203b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder>
// XP2 pending 0x22204b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x22204b0: push   r15
    0x22204b2: push   r14
    0x22204b4: push   r13
    0x22204b6: push   r12
    0x22204b8: push   rbx
    0x22204b9: mov    r14,rdx
    0x22204bc: mov    r12,rsi
    0x22204bf: mov    rbx,rdi
    0x22204c2: mov    rax,QWORD PTR [rbx]
    0x22204c5: mov    r15,QWORD PTR [rax+0x18]
    0x22204c9: call   1e23c30 <GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x22204ce: mov    edx,0xffffffff
    0x22204d3: mov    rdi,rbx
    0x22204d6: mov    rsi,rax
    0x22204d9: call   r15
    0x22204dc: mov    r15,rax
    0x22204df: test   r15,r15
    0x22204e2: je     2220584
    0x22204e8: mov    rdi,r12
    0x22204eb: call   1fac660 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::begin()@plt>
    0x22204f0: mov    rbx,rax
    0x22204f3: mov    rdi,r12
    0x22204f6: call   1f60ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::end()@plt>
    0x22204fb: mov    r12,rax
    0x22204fe: cmp    rbx,r12
    0x2220501: je     2220573
    0x2220503: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2220510: mov    rax,QWORD PTR [r15]
    0x2220513: mov    r13,QWORD PTR [rax+0x68]
    0x2220517: mov    rdi,QWORD PTR [rbx]
    0x222051a: call   1e38a10 <GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const@plt>
    0x222051f: mov    esi,0x1
    0x2220524: mov    rdi,r15
    0x2220527: mov    edx,eax
    0x2220529: call   r13
    0x222052c: mov    rax,QWORD PTR [r15]
    0x222052f: mov    rdi,r15
    0x2220532: call   QWORD PTR [rax+0x20]
    0x2220535: test   al,al
    0x2220537: je     2220561
    0x2220539: mov    rax,QWORD PTR [r15]
    0x222053c: xor    esi,esi
    0x222053e: mov    rdi,r15
    0x2220541: call   QWORD PTR [rax+0xf8]
    0x2220547: mov    rdi,r14
    0x222054a: mov    esi,eax
    0x222054c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2220551: test   rax,rax
    0x2220554: je     2220561
    0x2220556: mov    rdi,QWORD PTR [rbx]
    0x2220559: mov    rsi,rax
    0x222055c: call   1f198a0 <GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange*, GameCore::Definition::Yield const*)@plt>
    0x2220561: mov    rax,QWORD PTR [r15]
    0x2220564: mov    rdi,r15
    0x2220567: call   QWORD PTR [rax+0x38]
    0x222056a: add    rbx,0x8
    0x222056e: cmp    r12,rbx
    0x2220571: jne    2220510
    0x2220573: mov    rdi,r15
    0x2220576: pop    rbx
    0x2220577: pop    r12
    0x2220579: pop    r13
    0x222057b: pop    r14
    0x222057d: pop    r15
    0x222057f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220584: pop    rbx
    0x2220585: pop    r12
    0x2220587: pop    r13
    0x2220589: pop    r14
    0x222058b: pop    r15
    0x222058d: ret
    0x222058e: jmp    2220592
    0x2220590: jmp    2220592
    0x2220592: mov    rbx,rax
    0x2220595: mov    rdi,r15
    0x2220598: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222059d: mov    rdi,rbx
    0x22205a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22204b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacent_AppealYieldChangeYieldReferencePropertyBuilder>
// XP2 pending 0x2220690
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacent_AppealYieldChangeYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2220690: push   r15
    0x2220692: push   r14
    0x2220694: push   r13
    0x2220696: push   r12
    0x2220698: push   rbx
    0x2220699: mov    r14,rdx
    0x222069c: mov    r12,rsi
    0x222069f: mov    rbx,rdi
    0x22206a2: mov    rax,QWORD PTR [rbx]
    0x22206a5: mov    r15,QWORD PTR [rax+0x18]
    0x22206a9: call   1ebb9d0 <GameCore::Definition::Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x22206ae: mov    edx,0xffffffff
    0x22206b3: mov    rdi,rbx
    0x22206b6: mov    rsi,rax
    0x22206b9: call   r15
    0x22206bc: mov    r15,rax
    0x22206bf: test   r15,r15
    0x22206c2: je     2220764
    0x22206c8: mov    rdi,r12
    0x22206cb: call   1e4c3b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>::begin()@plt>
    0x22206d0: mov    rbx,rax
    0x22206d3: mov    rdi,r12
    0x22206d6: call   1f4f4b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>::end()@plt>
    0x22206db: mov    r12,rax
    0x22206de: cmp    rbx,r12
    0x22206e1: je     2220753
    0x22206e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22206f0: mov    rax,QWORD PTR [r15]
    0x22206f3: mov    r13,QWORD PTR [rax+0x68]
    0x22206f7: mov    rdi,QWORD PTR [rbx]
    0x22206fa: call   1e957b0 <GameCore::Definition::Adjacent_AppealYieldChange::GetDatabaseRowId() const@plt>
    0x22206ff: mov    esi,0x1
    0x2220704: mov    rdi,r15
    0x2220707: mov    edx,eax
    0x2220709: call   r13
    0x222070c: mov    rax,QWORD PTR [r15]
    0x222070f: mov    rdi,r15
    0x2220712: call   QWORD PTR [rax+0x20]
    0x2220715: test   al,al
    0x2220717: je     2220741
    0x2220719: mov    rax,QWORD PTR [r15]
    0x222071c: xor    esi,esi
    0x222071e: mov    rdi,r15
    0x2220721: call   QWORD PTR [rax+0xf8]
    0x2220727: mov    rdi,r14
    0x222072a: mov    esi,eax
    0x222072c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2220731: test   rax,rax
    0x2220734: je     2220741
    0x2220736: mov    rdi,QWORD PTR [rbx]
    0x2220739: mov    rsi,rax
    0x222073c: call   1eb56b0 <GameCore::Definition::Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacent_AppealYieldChange*, GameCore::Definition::Yield const*)@plt>
    0x2220741: mov    rax,QWORD PTR [r15]
    0x2220744: mov    rdi,r15
    0x2220747: call   QWORD PTR [rax+0x38]
    0x222074a: add    rbx,0x8
    0x222074e: cmp    r12,rbx
    0x2220751: jne    22206f0
    0x2220753: mov    rdi,r15
    0x2220756: pop    rbx
    0x2220757: pop    r12
    0x2220759: pop    r13
    0x222075b: pop    r14
    0x222075d: pop    r15
    0x222075f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220764: pop    rbx
    0x2220765: pop    r12
    0x2220767: pop    r13
    0x2220769: pop    r14
    0x222076b: pop    r15
    0x222076d: ret
    0x222076e: jmp    2220772
    0x2220770: jmp    2220772
    0x2220772: mov    rbx,rax
    0x2220775: mov    rdi,r15
    0x2220778: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222077d: mov    rdi,rbx
    0x2220780: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2220690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder>
// XP2 pending 0x2220da0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & referencedDefinitions) {
    /* XP2 assembly
    0x2220da0: push   r15
    0x2220da2: push   r14
    0x2220da4: push   r13
    0x2220da6: push   r12
    0x2220da8: push   rbx
    0x2220da9: mov    r14,rdx
    0x2220dac: mov    r12,rsi
    0x2220daf: mov    rbx,rdi
    0x2220db2: mov    rax,QWORD PTR [rbx]
    0x2220db5: mov    r15,QWORD PTR [rax+0x18]
    0x2220db9: call   1ec5d00 <GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder::GetPropertySql()@plt>
    0x2220dbe: mov    edx,0xffffffff
    0x2220dc3: mov    rdi,rbx
    0x2220dc6: mov    rsi,rax
    0x2220dc9: call   r15
    0x2220dcc: mov    r15,rax
    0x2220dcf: test   r15,r15
    0x2220dd2: je     2220e74
    0x2220dd8: mov    rdi,r12
    0x2220ddb: call   1ec20c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::begin()@plt>
    0x2220de0: mov    rbx,rax
    0x2220de3: mov    rdi,r12
    0x2220de6: call   1ec8e40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::end()@plt>
    0x2220deb: mov    r12,rax
    0x2220dee: cmp    rbx,r12
    0x2220df1: je     2220e63
    0x2220df3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2220e00: mov    rax,QWORD PTR [r15]
    0x2220e03: mov    r13,QWORD PTR [rax+0x68]
    0x2220e07: mov    rdi,QWORD PTR [rbx]
    0x2220e0a: call   1faaf00 <GameCore::Definition::AgendaPreferredLeader::GetDatabaseRowId() const@plt>
    0x2220e0f: mov    esi,0x1
    0x2220e14: mov    rdi,r15
    0x2220e17: mov    edx,eax
    0x2220e19: call   r13
    0x2220e1c: mov    rax,QWORD PTR [r15]
    0x2220e1f: mov    rdi,r15
    0x2220e22: call   QWORD PTR [rax+0x20]
    0x2220e25: test   al,al
    0x2220e27: je     2220e51
    0x2220e29: mov    rax,QWORD PTR [r15]
    0x2220e2c: xor    esi,esi
    0x2220e2e: mov    rdi,r15
    0x2220e31: call   QWORD PTR [rax+0xf8]
    0x2220e37: mov    rdi,r14
    0x2220e3a: mov    esi,eax
    0x2220e3c: call   1f973c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::AtRow(int) const@plt>
    0x2220e41: test   rax,rax
    0x2220e44: je     2220e51
    0x2220e46: mov    rdi,QWORD PTR [rbx]
    0x2220e49: mov    rsi,rax
    0x2220e4c: call   1f26bd0 <GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder::AssignProperty(GameCore::Definition::AgendaPreferredLeader*, GameCore::Definition::Leader const*)@plt>
    0x2220e51: mov    rax,QWORD PTR [r15]
    0x2220e54: mov    rdi,r15
    0x2220e57: call   QWORD PTR [rax+0x38]
    0x2220e5a: add    rbx,0x8
    0x2220e5e: cmp    r12,rbx
    0x2220e61: jne    2220e00
    0x2220e63: mov    rdi,r15
    0x2220e66: pop    rbx
    0x2220e67: pop    r12
    0x2220e69: pop    r13
    0x2220e6b: pop    r14
    0x2220e6d: pop    r15
    0x2220e6f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220e74: pop    rbx
    0x2220e75: pop    r12
    0x2220e77: pop    r13
    0x2220e79: pop    r14
    0x2220e7b: pop    r15
    0x2220e7d: ret
    0x2220e7e: jmp    2220e82
    0x2220e80: jmp    2220e82
    0x2220e82: mov    rbx,rax
    0x2220e85: mov    rdi,r15
    0x2220e88: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220e8d: mov    rdi,rbx
    0x2220e90: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2220da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder>
// XP2 pending 0x2220ea0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> & referencedDefinitions) {
    /* XP2 assembly
    0x2220ea0: push   r15
    0x2220ea2: push   r14
    0x2220ea4: push   r13
    0x2220ea6: push   r12
    0x2220ea8: push   rbx
    0x2220ea9: mov    r14,rdx
    0x2220eac: mov    r12,rsi
    0x2220eaf: mov    rbx,rdi
    0x2220eb2: mov    rax,QWORD PTR [rbx]
    0x2220eb5: mov    r15,QWORD PTR [rax+0x18]
    0x2220eb9: call   1fb80c0 <GameCore::Definition::AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::GetPropertySql()@plt>
    0x2220ebe: mov    edx,0xffffffff
    0x2220ec3: mov    rdi,rbx
    0x2220ec6: mov    rsi,rax
    0x2220ec9: call   r15
    0x2220ecc: mov    r15,rax
    0x2220ecf: test   r15,r15
    0x2220ed2: je     2220f74
    0x2220ed8: mov    rdi,r12
    0x2220edb: call   1ec20c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::begin()@plt>
    0x2220ee0: mov    rbx,rax
    0x2220ee3: mov    rdi,r12
    0x2220ee6: call   1ec8e40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::end()@plt>
    0x2220eeb: mov    r12,rax
    0x2220eee: cmp    rbx,r12
    0x2220ef1: je     2220f63
    0x2220ef3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2220f00: mov    rax,QWORD PTR [r15]
    0x2220f03: mov    r13,QWORD PTR [rax+0x68]
    0x2220f07: mov    rdi,QWORD PTR [rbx]
    0x2220f0a: call   1faaf00 <GameCore::Definition::AgendaPreferredLeader::GetDatabaseRowId() const@plt>
    0x2220f0f: mov    esi,0x1
    0x2220f14: mov    rdi,r15
    0x2220f17: mov    edx,eax
    0x2220f19: call   r13
    0x2220f1c: mov    rax,QWORD PTR [r15]
    0x2220f1f: mov    rdi,r15
    0x2220f22: call   QWORD PTR [rax+0x20]
    0x2220f25: test   al,al
    0x2220f27: je     2220f51
    0x2220f29: mov    rax,QWORD PTR [r15]
    0x2220f2c: xor    esi,esi
    0x2220f2e: mov    rdi,r15
    0x2220f31: call   QWORD PTR [rax+0xf8]
    0x2220f37: mov    rdi,r14
    0x2220f3a: mov    esi,eax
    0x2220f3c: call   1f99560 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::AtRow(int) const@plt>
    0x2220f41: test   rax,rax
    0x2220f44: je     2220f51
    0x2220f46: mov    rdi,QWORD PTR [rbx]
    0x2220f49: mov    rsi,rax
    0x2220f4c: call   1f904a0 <GameCore::Definition::AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::AgendaPreferredLeader*, GameCore::Definition::RandomAgenda const*)@plt>
    0x2220f51: mov    rax,QWORD PTR [r15]
    0x2220f54: mov    rdi,r15
    0x2220f57: call   QWORD PTR [rax+0x38]
    0x2220f5a: add    rbx,0x8
    0x2220f5e: cmp    r12,rbx
    0x2220f61: jne    2220f00
    0x2220f63: mov    rdi,r15
    0x2220f66: pop    rbx
    0x2220f67: pop    r12
    0x2220f69: pop    r13
    0x2220f6b: pop    r14
    0x2220f6d: pop    r15
    0x2220f6f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220f74: pop    rbx
    0x2220f75: pop    r12
    0x2220f77: pop    r13
    0x2220f79: pop    r14
    0x2220f7b: pop    r15
    0x2220f7d: ret
    0x2220f7e: jmp    2220f82
    0x2220f80: jmp    2220f82
    0x2220f82: mov    rbx,rax
    0x2220f85: mov    rdi,r15
    0x2220f88: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220f8d: mov    rdi,rbx
    0x2220f90: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2220ea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder>
// XP2 pending 0x2221280
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2221280: push   r15
    0x2221282: push   r14
    0x2221284: push   r13
    0x2221286: push   r12
    0x2221288: push   rbx
    0x2221289: mov    r14,rdx
    0x222128c: mov    r12,rsi
    0x222128f: mov    rbx,rdi
    0x2221292: mov    rax,QWORD PTR [rbx]
    0x2221295: mov    r15,QWORD PTR [rax+0x18]
    0x2221299: call   1e9e870 <GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder::GetPropertySql()@plt>
    0x222129e: mov    edx,0xffffffff
    0x22212a3: mov    rdi,rbx
    0x22212a6: mov    rsi,rax
    0x22212a9: call   r15
    0x22212ac: mov    r15,rax
    0x22212af: test   r15,r15
    0x22212b2: je     2221354
    0x22212b8: mov    rdi,r12
    0x22212bb: call   1f01da0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::begin()@plt>
    0x22212c0: mov    rbx,rax
    0x22212c3: mov    rdi,r12
    0x22212c6: call   1ea22b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::end()@plt>
    0x22212cb: mov    r12,rax
    0x22212ce: cmp    rbx,r12
    0x22212d1: je     2221343
    0x22212d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22212e0: mov    rax,QWORD PTR [r15]
    0x22212e3: mov    r13,QWORD PTR [rax+0x68]
    0x22212e7: mov    rdi,QWORD PTR [rbx]
    0x22212ea: call   1e86110 <GameCore::Definition::AiBuildSpecialization::GetDatabaseRowId() const@plt>
    0x22212ef: mov    esi,0x1
    0x22212f4: mov    rdi,r15
    0x22212f7: mov    edx,eax
    0x22212f9: call   r13
    0x22212fc: mov    rax,QWORD PTR [r15]
    0x22212ff: mov    rdi,r15
    0x2221302: call   QWORD PTR [rax+0x20]
    0x2221305: test   al,al
    0x2221307: je     2221331
    0x2221309: mov    rax,QWORD PTR [r15]
    0x222130c: xor    esi,esi
    0x222130e: mov    rdi,r15
    0x2221311: call   QWORD PTR [rax+0xf8]
    0x2221317: mov    rdi,r14
    0x222131a: mov    esi,eax
    0x222131c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2221321: test   rax,rax
    0x2221324: je     2221331
    0x2221326: mov    rdi,QWORD PTR [rbx]
    0x2221329: mov    rsi,rax
    0x222132c: call   1e16c30 <GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiBuildSpecialization*, GameCore::Definition::Yield const*)@plt>
    0x2221331: mov    rax,QWORD PTR [r15]
    0x2221334: mov    rdi,r15
    0x2221337: call   QWORD PTR [rax+0x38]
    0x222133a: add    rbx,0x8
    0x222133e: cmp    r12,rbx
    0x2221341: jne    22212e0
    0x2221343: mov    rdi,r15
    0x2221346: pop    rbx
    0x2221347: pop    r12
    0x2221349: pop    r13
    0x222134b: pop    r14
    0x222134d: pop    r15
    0x222134f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2221354: pop    rbx
    0x2221355: pop    r12
    0x2221357: pop    r13
    0x2221359: pop    r14
    0x222135b: pop    r15
    0x222135d: ret
    0x222135e: jmp    2221362
    0x2221360: jmp    2221362
    0x2221362: mov    rbx,rax
    0x2221365: mov    rdi,r15
    0x2221368: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222136d: mov    rdi,rbx
    0x2221370: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2221280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiBuildSpecializationYieldReferencePropertyBuilder>
// XP2 pending 0x2221380
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiBuildSpecializationYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2221380: push   r15
    0x2221382: push   r14
    0x2221384: push   r13
    0x2221386: push   r12
    0x2221388: push   rbx
    0x2221389: mov    r14,rdx
    0x222138c: mov    r12,rsi
    0x222138f: mov    rbx,rdi
    0x2221392: mov    rax,QWORD PTR [rbx]
    0x2221395: mov    r15,QWORD PTR [rax+0x18]
    0x2221399: call   1e8c830 <GameCore::Definition::AiBuildSpecializationYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x222139e: mov    edx,0xffffffff
    0x22213a3: mov    rdi,rbx
    0x22213a6: mov    rsi,rax
    0x22213a9: call   r15
    0x22213ac: mov    r15,rax
    0x22213af: test   r15,r15
    0x22213b2: je     2221454
    0x22213b8: mov    rdi,r12
    0x22213bb: call   1f01da0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::begin()@plt>
    0x22213c0: mov    rbx,rax
    0x22213c3: mov    rdi,r12
    0x22213c6: call   1ea22b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::end()@plt>
    0x22213cb: mov    r12,rax
    0x22213ce: cmp    rbx,r12
    0x22213d1: je     2221443
    0x22213d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22213e0: mov    rax,QWORD PTR [r15]
    0x22213e3: mov    r13,QWORD PTR [rax+0x68]
    0x22213e7: mov    rdi,QWORD PTR [rbx]
    0x22213ea: call   1e86110 <GameCore::Definition::AiBuildSpecialization::GetDatabaseRowId() const@plt>
    0x22213ef: mov    esi,0x1
    0x22213f4: mov    rdi,r15
    0x22213f7: mov    edx,eax
    0x22213f9: call   r13
    0x22213fc: mov    rax,QWORD PTR [r15]
    0x22213ff: mov    rdi,r15
    0x2221402: call   QWORD PTR [rax+0x20]
    0x2221405: test   al,al
    0x2221407: je     2221431
    0x2221409: mov    rax,QWORD PTR [r15]
    0x222140c: xor    esi,esi
    0x222140e: mov    rdi,r15
    0x2221411: call   QWORD PTR [rax+0xf8]
    0x2221417: mov    rdi,r14
    0x222141a: mov    esi,eax
    0x222141c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2221421: test   rax,rax
    0x2221424: je     2221431
    0x2221426: mov    rdi,QWORD PTR [rbx]
    0x2221429: mov    rsi,rax
    0x222142c: call   1e96780 <GameCore::Definition::AiBuildSpecializationYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiBuildSpecialization*, GameCore::Definition::Yield const*)@plt>
    0x2221431: mov    rax,QWORD PTR [r15]
    0x2221434: mov    rdi,r15
    0x2221437: call   QWORD PTR [rax+0x38]
    0x222143a: add    rbx,0x8
    0x222143e: cmp    r12,rbx
    0x2221441: jne    22213e0
    0x2221443: mov    rdi,r15
    0x2221446: pop    rbx
    0x2221447: pop    r12
    0x2221449: pop    r13
    0x222144b: pop    r14
    0x222144d: pop    r15
    0x222144f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2221454: pop    rbx
    0x2221455: pop    r12
    0x2221457: pop    r13
    0x2221459: pop    r14
    0x222145b: pop    r15
    0x222145d: ret
    0x222145e: jmp    2221462
    0x2221460: jmp    2221462
    0x2221462: mov    rbx,rax
    0x2221465: mov    rdi,r15
    0x2221468: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222146d: mov    rdi,rbx
    0x2221470: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2221380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiListMaxDifficultyReferencePropertyBuilder>
// XP2 pending 0x22215b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiListMaxDifficultyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & referencedDefinitions) {
    /* XP2 assembly
    0x22215b0: push   r15
    0x22215b2: push   r14
    0x22215b4: push   r13
    0x22215b6: push   r12
    0x22215b8: push   rbx
    0x22215b9: mov    r14,rdx
    0x22215bc: mov    r12,rsi
    0x22215bf: mov    rbx,rdi
    0x22215c2: mov    rax,QWORD PTR [rbx]
    0x22215c5: mov    r15,QWORD PTR [rax+0x18]
    0x22215c9: call   1f0bf20 <GameCore::Definition::AiListMaxDifficultyReferencePropertyBuilder::GetPropertySql()@plt>
    0x22215ce: mov    edx,0xffffffff
    0x22215d3: mov    rdi,rbx
    0x22215d6: mov    rsi,rax
    0x22215d9: call   r15
    0x22215dc: mov    r15,rax
    0x22215df: test   r15,r15
    0x22215e2: je     2221684
    0x22215e8: mov    rdi,r12
    0x22215eb: call   1fa9e10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::begin()@plt>
    0x22215f0: mov    rbx,rax
    0x22215f3: mov    rdi,r12
    0x22215f6: call   1e76e50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::end()@plt>
    0x22215fb: mov    r12,rax
    0x22215fe: cmp    rbx,r12
    0x2221601: je     2221673
    0x2221603: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2221610: mov    rax,QWORD PTR [r15]
    0x2221613: mov    r13,QWORD PTR [rax+0x68]
    0x2221617: mov    rdi,QWORD PTR [rbx]
    0x222161a: call   1ebb400 <GameCore::Definition::AiList::GetDatabaseRowId() const@plt>
    0x222161f: mov    esi,0x1
    0x2221624: mov    rdi,r15
    0x2221627: mov    edx,eax
    0x2221629: call   r13
    0x222162c: mov    rax,QWORD PTR [r15]
    0x222162f: mov    rdi,r15
    0x2221632: call   QWORD PTR [rax+0x20]
    0x2221635: test   al,al
    0x2221637: je     2221661
    0x2221639: mov    rax,QWORD PTR [r15]
    0x222163c: xor    esi,esi
    0x222163e: mov    rdi,r15
    0x2221641: call   QWORD PTR [rax+0xf8]
    0x2221647: mov    rdi,r14
    0x222164a: mov    esi,eax
    0x222164c: call   1f5ce20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::AtRow(int) const@plt>
    0x2221651: test   rax,rax
    0x2221654: je     2221661
    0x2221656: mov    rdi,QWORD PTR [rbx]
    0x2221659: mov    rsi,rax
    0x222165c: call   1e44a30 <GameCore::Definition::AiListMaxDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiList*, GameCore::Definition::Difficulty const*)@plt>
    0x2221661: mov    rax,QWORD PTR [r15]
    0x2221664: mov    rdi,r15
    0x2221667: call   QWORD PTR [rax+0x38]
    0x222166a: add    rbx,0x8
    0x222166e: cmp    r12,rbx
    0x2221671: jne    2221610
    0x2221673: mov    rdi,r15
    0x2221676: pop    rbx
    0x2221677: pop    r12
    0x2221679: pop    r13
    0x222167b: pop    r14
    0x222167d: pop    r15
    0x222167f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2221684: pop    rbx
    0x2221685: pop    r12
    0x2221687: pop    r13
    0x2221689: pop    r14
    0x222168b: pop    r15
    0x222168d: ret
    0x222168e: jmp    2221692
    0x2221690: jmp    2221692
    0x2221692: mov    rbx,rax
    0x2221695: mov    rdi,r15
    0x2221698: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222169d: mov    rdi,rbx
    0x22216a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22215b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiListMinDifficultyReferencePropertyBuilder>
// XP2 pending 0x22216b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiListMinDifficultyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & referencedDefinitions) {
    /* XP2 assembly
    0x22216b0: push   r15
    0x22216b2: push   r14
    0x22216b4: push   r13
    0x22216b6: push   r12
    0x22216b8: push   rbx
    0x22216b9: mov    r14,rdx
    0x22216bc: mov    r12,rsi
    0x22216bf: mov    rbx,rdi
    0x22216c2: mov    rax,QWORD PTR [rbx]
    0x22216c5: mov    r15,QWORD PTR [rax+0x18]
    0x22216c9: call   1f7c030 <GameCore::Definition::AiListMinDifficultyReferencePropertyBuilder::GetPropertySql()@plt>
    0x22216ce: mov    edx,0xffffffff
    0x22216d3: mov    rdi,rbx
    0x22216d6: mov    rsi,rax
    0x22216d9: call   r15
    0x22216dc: mov    r15,rax
    0x22216df: test   r15,r15
    0x22216e2: je     2221784
    0x22216e8: mov    rdi,r12
    0x22216eb: call   1fa9e10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::begin()@plt>
    0x22216f0: mov    rbx,rax
    0x22216f3: mov    rdi,r12
    0x22216f6: call   1e76e50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::end()@plt>
    0x22216fb: mov    r12,rax
    0x22216fe: cmp    rbx,r12
    0x2221701: je     2221773
    0x2221703: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2221710: mov    rax,QWORD PTR [r15]
    0x2221713: mov    r13,QWORD PTR [rax+0x68]
    0x2221717: mov    rdi,QWORD PTR [rbx]
    0x222171a: call   1ebb400 <GameCore::Definition::AiList::GetDatabaseRowId() const@plt>
    0x222171f: mov    esi,0x1
    0x2221724: mov    rdi,r15
    0x2221727: mov    edx,eax
    0x2221729: call   r13
    0x222172c: mov    rax,QWORD PTR [r15]
    0x222172f: mov    rdi,r15
    0x2221732: call   QWORD PTR [rax+0x20]
    0x2221735: test   al,al
    0x2221737: je     2221761
    0x2221739: mov    rax,QWORD PTR [r15]
    0x222173c: xor    esi,esi
    0x222173e: mov    rdi,r15
    0x2221741: call   QWORD PTR [rax+0xf8]
    0x2221747: mov    rdi,r14
    0x222174a: mov    esi,eax
    0x222174c: call   1f5ce20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::AtRow(int) const@plt>
    0x2221751: test   rax,rax
    0x2221754: je     2221761
    0x2221756: mov    rdi,QWORD PTR [rbx]
    0x2221759: mov    rsi,rax
    0x222175c: call   1f062a0 <GameCore::Definition::AiListMinDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiList*, GameCore::Definition::Difficulty const*)@plt>
    0x2221761: mov    rax,QWORD PTR [r15]
    0x2221764: mov    rdi,r15
    0x2221767: call   QWORD PTR [rax+0x38]
    0x222176a: add    rbx,0x8
    0x222176e: cmp    r12,rbx
    0x2221771: jne    2221710
    0x2221773: mov    rdi,r15
    0x2221776: pop    rbx
    0x2221777: pop    r12
    0x2221779: pop    r13
    0x222177b: pop    r14
    0x222177d: pop    r15
    0x222177f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2221784: pop    rbx
    0x2221785: pop    r12
    0x2221787: pop    r13
    0x2221789: pop    r14
    0x222178b: pop    r15
    0x222178d: ret
    0x222178e: jmp    2221792
    0x2221790: jmp    2221792
    0x2221792: mov    rbx,rax
    0x2221795: mov    rdi,r15
    0x2221798: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222179d: mov    rdi,rbx
    0x22217a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22216b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianAttackForceMaxDifficultyReferencePropertyBuilder>
// XP2 pending 0x2221d40
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianAttackForceMaxDifficultyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & referencedDefinitions) {
    /* XP2 assembly
    0x2221d40: push   r15
    0x2221d42: push   r14
    0x2221d44: push   r13
    0x2221d46: push   r12
    0x2221d48: push   rbx
    0x2221d49: mov    r14,rdx
    0x2221d4c: mov    r12,rsi
    0x2221d4f: mov    rbx,rdi
    0x2221d52: mov    rax,QWORD PTR [rbx]
    0x2221d55: mov    r15,QWORD PTR [rax+0x18]
    0x2221d59: call   1f60090 <GameCore::Definition::BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::GetPropertySql()@plt>
    0x2221d5e: mov    edx,0xffffffff
    0x2221d63: mov    rdi,rbx
    0x2221d66: mov    rsi,rax
    0x2221d69: call   r15
    0x2221d6c: mov    r15,rax
    0x2221d6f: test   r15,r15
    0x2221d72: je     2221e14
    0x2221d78: mov    rdi,r12
    0x2221d7b: call   1e91280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::begin()@plt>
    0x2221d80: mov    rbx,rax
    0x2221d83: mov    rdi,r12
    0x2221d86: call   1e17480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::end()@plt>
    0x2221d8b: mov    r12,rax
    0x2221d8e: cmp    rbx,r12
    0x2221d91: je     2221e03
    0x2221d93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2221da0: mov    rax,QWORD PTR [r15]
    0x2221da3: mov    r13,QWORD PTR [rax+0x68]
    0x2221da7: mov    rdi,QWORD PTR [rbx]
    0x2221daa: call   1e912c0 <GameCore::Definition::BarbarianAttackForce::GetDatabaseRowId() const@plt>
    0x2221daf: mov    esi,0x1
    0x2221db4: mov    rdi,r15
    0x2221db7: mov    edx,eax
    0x2221db9: call   r13
    0x2221dbc: mov    rax,QWORD PTR [r15]
    0x2221dbf: mov    rdi,r15
    0x2221dc2: call   QWORD PTR [rax+0x20]
    0x2221dc5: test   al,al
    0x2221dc7: je     2221df1
    0x2221dc9: mov    rax,QWORD PTR [r15]
    0x2221dcc: xor    esi,esi
    0x2221dce: mov    rdi,r15
    0x2221dd1: call   QWORD PTR [rax+0xf8]
    0x2221dd7: mov    rdi,r14
    0x2221dda: mov    esi,eax
    0x2221ddc: call   1f5ce20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::AtRow(int) const@plt>
    0x2221de1: test   rax,rax
    0x2221de4: je     2221df1
    0x2221de6: mov    rdi,QWORD PTR [rbx]
    0x2221de9: mov    rsi,rax
    0x2221dec: call   1ec21a0 <GameCore::Definition::BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianAttackForce*, GameCore::Definition::Difficulty const*)@plt>
    0x2221df1: mov    rax,QWORD PTR [r15]
    0x2221df4: mov    rdi,r15
    0x2221df7: call   QWORD PTR [rax+0x38]
    0x2221dfa: add    rbx,0x8
    0x2221dfe: cmp    r12,rbx
    0x2221e01: jne    2221da0
    0x2221e03: mov    rdi,r15
    0x2221e06: pop    rbx
    0x2221e07: pop    r12
    0x2221e09: pop    r13
    0x2221e0b: pop    r14
    0x2221e0d: pop    r15
    0x2221e0f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2221e14: pop    rbx
    0x2221e15: pop    r12
    0x2221e17: pop    r13
    0x2221e19: pop    r14
    0x2221e1b: pop    r15
    0x2221e1d: ret
    0x2221e1e: jmp    2221e22
    0x2221e20: jmp    2221e22
    0x2221e22: mov    rbx,rax
    0x2221e25: mov    rdi,r15
    0x2221e28: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2221e2d: mov    rdi,rbx
    0x2221e30: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2221d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianAttackForceMinDifficultyReferencePropertyBuilder>
// XP2 pending 0x2221e40
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianAttackForceMinDifficultyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & referencedDefinitions) {
    /* XP2 assembly
    0x2221e40: push   r15
    0x2221e42: push   r14
    0x2221e44: push   r13
    0x2221e46: push   r12
    0x2221e48: push   rbx
    0x2221e49: mov    r14,rdx
    0x2221e4c: mov    r12,rsi
    0x2221e4f: mov    rbx,rdi
    0x2221e52: mov    rax,QWORD PTR [rbx]
    0x2221e55: mov    r15,QWORD PTR [rax+0x18]
    0x2221e59: call   1f713d0 <GameCore::Definition::BarbarianAttackForceMinDifficultyReferencePropertyBuilder::GetPropertySql()@plt>
    0x2221e5e: mov    edx,0xffffffff
    0x2221e63: mov    rdi,rbx
    0x2221e66: mov    rsi,rax
    0x2221e69: call   r15
    0x2221e6c: mov    r15,rax
    0x2221e6f: test   r15,r15
    0x2221e72: je     2221f14
    0x2221e78: mov    rdi,r12
    0x2221e7b: call   1e91280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::begin()@plt>
    0x2221e80: mov    rbx,rax
    0x2221e83: mov    rdi,r12
    0x2221e86: call   1e17480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::end()@plt>
    0x2221e8b: mov    r12,rax
    0x2221e8e: cmp    rbx,r12
    0x2221e91: je     2221f03
    0x2221e93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2221ea0: mov    rax,QWORD PTR [r15]
    0x2221ea3: mov    r13,QWORD PTR [rax+0x68]
    0x2221ea7: mov    rdi,QWORD PTR [rbx]
    0x2221eaa: call   1e912c0 <GameCore::Definition::BarbarianAttackForce::GetDatabaseRowId() const@plt>
    0x2221eaf: mov    esi,0x1
    0x2221eb4: mov    rdi,r15
    0x2221eb7: mov    edx,eax
    0x2221eb9: call   r13
    0x2221ebc: mov    rax,QWORD PTR [r15]
    0x2221ebf: mov    rdi,r15
    0x2221ec2: call   QWORD PTR [rax+0x20]
    0x2221ec5: test   al,al
    0x2221ec7: je     2221ef1
    0x2221ec9: mov    rax,QWORD PTR [r15]
    0x2221ecc: xor    esi,esi
    0x2221ece: mov    rdi,r15
    0x2221ed1: call   QWORD PTR [rax+0xf8]
    0x2221ed7: mov    rdi,r14
    0x2221eda: mov    esi,eax
    0x2221edc: call   1f5ce20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::AtRow(int) const@plt>
    0x2221ee1: test   rax,rax
    0x2221ee4: je     2221ef1
    0x2221ee6: mov    rdi,QWORD PTR [rbx]
    0x2221ee9: mov    rsi,rax
    0x2221eec: call   1ea0390 <GameCore::Definition::BarbarianAttackForceMinDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianAttackForce*, GameCore::Definition::Difficulty const*)@plt>
    0x2221ef1: mov    rax,QWORD PTR [r15]
    0x2221ef4: mov    rdi,r15
    0x2221ef7: call   QWORD PTR [rax+0x38]
    0x2221efa: add    rbx,0x8
    0x2221efe: cmp    r12,rbx
    0x2221f01: jne    2221ea0
    0x2221f03: mov    rdi,r15
    0x2221f06: pop    rbx
    0x2221f07: pop    r12
    0x2221f09: pop    r13
    0x2221f0b: pop    r14
    0x2221f0d: pop    r15
    0x2221f0f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2221f14: pop    rbx
    0x2221f15: pop    r12
    0x2221f17: pop    r13
    0x2221f19: pop    r14
    0x2221f1b: pop    r15
    0x2221f1d: ret
    0x2221f1e: jmp    2221f22
    0x2221f20: jmp    2221f22
    0x2221f22: mov    rbx,rax
    0x2221f25: mov    rdi,r15
    0x2221f28: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2221f2d: mov    rdi,rbx
    0x2221f30: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2221e40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribeNameTribeTypeReferencePropertyBuilder>
// XP2 pending 0x2222810
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribeNameTribeTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> & referencedDefinitions) {
    /* XP2 assembly
    0x2222810: push   r15
    0x2222812: push   r14
    0x2222814: push   r13
    0x2222816: push   r12
    0x2222818: push   rbx
    0x2222819: mov    r14,rdx
    0x222281c: mov    r12,rsi
    0x222281f: mov    rbx,rdi
    0x2222822: mov    rax,QWORD PTR [rbx]
    0x2222825: mov    r15,QWORD PTR [rax+0x18]
    0x2222829: call   1e25190 <GameCore::Definition::BarbarianTribeNameTribeTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x222282e: mov    edx,0xffffffff
    0x2222833: mov    rdi,rbx
    0x2222836: mov    rsi,rax
    0x2222839: call   r15
    0x222283c: mov    r15,rax
    0x222283f: test   r15,r15
    0x2222842: je     22228e4
    0x2222848: mov    rdi,r12
    0x222284b: call   1e4f0e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::begin()@plt>
    0x2222850: mov    rbx,rax
    0x2222853: mov    rdi,r12
    0x2222856: call   1fb5370 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::end()@plt>
    0x222285b: mov    r12,rax
    0x222285e: cmp    rbx,r12
    0x2222861: je     22228d3
    0x2222863: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2222870: mov    rax,QWORD PTR [r15]
    0x2222873: mov    r13,QWORD PTR [rax+0x68]
    0x2222877: mov    rdi,QWORD PTR [rbx]
    0x222287a: call   1f04fd0 <GameCore::Definition::BarbarianTribeName::GetDatabaseRowId() const@plt>
    0x222287f: mov    esi,0x1
    0x2222884: mov    rdi,r15
    0x2222887: mov    edx,eax
    0x2222889: call   r13
    0x222288c: mov    rax,QWORD PTR [r15]
    0x222288f: mov    rdi,r15
    0x2222892: call   QWORD PTR [rax+0x20]
    0x2222895: test   al,al
    0x2222897: je     22228c1
    0x2222899: mov    rax,QWORD PTR [r15]
    0x222289c: xor    esi,esi
    0x222289e: mov    rdi,r15
    0x22228a1: call   QWORD PTR [rax+0xf8]
    0x22228a7: mov    rdi,r14
    0x22228aa: mov    esi,eax
    0x22228ac: call   1f1bac0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::AtRow(int) const@plt>
    0x22228b1: test   rax,rax
    0x22228b4: je     22228c1
    0x22228b6: mov    rdi,QWORD PTR [rbx]
    0x22228b9: mov    rsi,rax
    0x22228bc: call   1ea5900 <GameCore::Definition::BarbarianTribeNameTribeTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribeName*, GameCore::Definition::BarbarianTribe const*)@plt>
    0x22228c1: mov    rax,QWORD PTR [r15]
    0x22228c4: mov    rdi,r15
    0x22228c7: call   QWORD PTR [rax+0x38]
    0x22228ca: add    rbx,0x8
    0x22228ce: cmp    r12,rbx
    0x22228d1: jne    2222870
    0x22228d3: mov    rdi,r15
    0x22228d6: pop    rbx
    0x22228d7: pop    r12
    0x22228d9: pop    r13
    0x22228db: pop    r14
    0x22228dd: pop    r15
    0x22228df: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22228e4: pop    rbx
    0x22228e5: pop    r12
    0x22228e7: pop    r13
    0x22228e9: pop    r14
    0x22228eb: pop    r15
    0x22228ed: ret
    0x22228ee: jmp    22228f2
    0x22228f0: jmp    22228f2
    0x22228f2: mov    rbx,rax
    0x22228f5: mov    rdi,r15
    0x22228f8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22228fd: mov    rdi,rbx
    0x2222900: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2222810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder>
// XP2 pending 0x22222b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x22222b0: push   r15
    0x22222b2: push   r14
    0x22222b4: push   r13
    0x22222b6: push   r12
    0x22222b8: push   rbx
    0x22222b9: mov    r14,rdx
    0x22222bc: mov    r12,rsi
    0x22222bf: mov    rbx,rdi
    0x22222c2: mov    rax,QWORD PTR [rbx]
    0x22222c5: mov    r15,QWORD PTR [rax+0x18]
    0x22222c9: call   1ed9460 <GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x22222ce: mov    edx,0xffffffff
    0x22222d3: mov    rdi,rbx
    0x22222d6: mov    rsi,rax
    0x22222d9: call   r15
    0x22222dc: mov    r15,rax
    0x22222df: test   r15,r15
    0x22222e2: je     2222384
    0x22222e8: mov    rdi,r12
    0x22222eb: call   1eed650 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::begin()@plt>
    0x22222f0: mov    rbx,rax
    0x22222f3: mov    rdi,r12
    0x22222f6: call   1e92c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::end()@plt>
    0x22222fb: mov    r12,rax
    0x22222fe: cmp    rbx,r12
    0x2222301: je     2222373
    0x2222303: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2222310: mov    rax,QWORD PTR [r15]
    0x2222313: mov    r13,QWORD PTR [rax+0x68]
    0x2222317: mov    rdi,QWORD PTR [rbx]
    0x222231a: call   1f771c0 <GameCore::Definition::BarbarianTribe::GetDatabaseRowId() const@plt>
    0x222231f: mov    esi,0x1
    0x2222324: mov    rdi,r15
    0x2222327: mov    edx,eax
    0x2222329: call   r13
    0x222232c: mov    rax,QWORD PTR [r15]
    0x222232f: mov    rdi,r15
    0x2222332: call   QWORD PTR [rax+0x20]
    0x2222335: test   al,al
    0x2222337: je     2222361
    0x2222339: mov    rax,QWORD PTR [r15]
    0x222233c: xor    esi,esi
    0x222233e: mov    rdi,r15
    0x2222341: call   QWORD PTR [rax+0xf8]
    0x2222347: mov    rdi,r14
    0x222234a: mov    esi,eax
    0x222234c: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x2222351: test   rax,rax
    0x2222354: je     2222361
    0x2222356: mov    rdi,QWORD PTR [rbx]
    0x2222359: mov    rsi,rax
    0x222235c: call   1e05f90 <GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe*, GameCore::Definition::Resource const*)@plt>
    0x2222361: mov    rax,QWORD PTR [r15]
    0x2222364: mov    rdi,r15
    0x2222367: call   QWORD PTR [rax+0x38]
    0x222236a: add    rbx,0x8
    0x222236e: cmp    r12,rbx
    0x2222371: jne    2222310
    0x2222373: mov    rdi,r15
    0x2222376: pop    rbx
    0x2222377: pop    r12
    0x2222379: pop    r13
    0x222237b: pop    r14
    0x222237d: pop    r15
    0x222237f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2222384: pop    rbx
    0x2222385: pop    r12
    0x2222387: pop    r13
    0x2222389: pop    r14
    0x222238b: pop    r15
    0x222238d: ret
    0x222238e: jmp    2222392
    0x2222390: jmp    2222392
    0x2222392: mov    rbx,rax
    0x2222395: mov    rdi,r15
    0x2222398: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222239d: mov    rdi,rbx
    0x22223a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22222b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder>
// XP2 pending 0x2222a50
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> & referencedDefinitions) {
    /* XP2 assembly
    0x2222a50: push   r15
    0x2222a52: push   r14
    0x2222a54: push   r13
    0x2222a56: push   r12
    0x2222a58: push   rbx
    0x2222a59: mov    r14,rdx
    0x2222a5c: mov    r12,rsi
    0x2222a5f: mov    rbx,rdi
    0x2222a62: mov    rax,QWORD PTR [rbx]
    0x2222a65: mov    r15,QWORD PTR [rax+0x18]
    0x2222a69: call   1e4e550 <GameCore::Definition::BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x2222a6e: mov    edx,0xffffffff
    0x2222a73: mov    rdi,rbx
    0x2222a76: mov    rsi,rax
    0x2222a79: call   r15
    0x2222a7c: mov    r15,rax
    0x2222a7f: test   r15,r15
    0x2222a82: je     2222b24
    0x2222a88: mov    rdi,r12
    0x2222a8b: call   1e5cbb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::begin()@plt>
    0x2222a90: mov    rbx,rax
    0x2222a93: mov    rdi,r12
    0x2222a96: call   1e1c490 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::end()@plt>
    0x2222a9b: mov    r12,rax
    0x2222a9e: cmp    rbx,r12
    0x2222aa1: je     2222b13
    0x2222aa3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2222ab0: mov    rax,QWORD PTR [r15]
    0x2222ab3: mov    r13,QWORD PTR [rax+0x68]
    0x2222ab7: mov    rdi,QWORD PTR [rbx]
    0x2222aba: call   1ef61a0 <GameCore::Definition::BarbarianTribe_MapCondition::GetDatabaseRowId() const@plt>
    0x2222abf: mov    esi,0x1
    0x2222ac4: mov    rdi,r15
    0x2222ac7: mov    edx,eax
    0x2222ac9: call   r13
    0x2222acc: mov    rax,QWORD PTR [r15]
    0x2222acf: mov    rdi,r15
    0x2222ad2: call   QWORD PTR [rax+0x20]
    0x2222ad5: test   al,al
    0x2222ad7: je     2222b01
    0x2222ad9: mov    rax,QWORD PTR [r15]
    0x2222adc: xor    esi,esi
    0x2222ade: mov    rdi,r15
    0x2222ae1: call   QWORD PTR [rax+0xf8]
    0x2222ae7: mov    rdi,r14
    0x2222aea: mov    esi,eax
    0x2222aec: call   1f9f0a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::AtRow(int) const@plt>
    0x2222af1: test   rax,rax
    0x2222af4: je     2222b01
    0x2222af6: mov    rdi,QWORD PTR [rbx]
    0x2222af9: mov    rsi,rax
    0x2222afc: call   1f9c710 <GameCore::Definition::BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe_MapCondition*, GameCore::Definition::BarbarianTribe_MapConditionSet const*)@plt>
    0x2222b01: mov    rax,QWORD PTR [r15]
    0x2222b04: mov    rdi,r15
    0x2222b07: call   QWORD PTR [rax+0x38]
    0x2222b0a: add    rbx,0x8
    0x2222b0e: cmp    r12,rbx
    0x2222b11: jne    2222ab0
    0x2222b13: mov    rdi,r15
    0x2222b16: pop    rbx
    0x2222b17: pop    r12
    0x2222b19: pop    r13
    0x2222b1b: pop    r14
    0x2222b1d: pop    r15
    0x2222b1f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2222b24: pop    rbx
    0x2222b25: pop    r12
    0x2222b27: pop    r13
    0x2222b29: pop    r14
    0x2222b2b: pop    r15
    0x2222b2d: ret
    0x2222b2e: jmp    2222b32
    0x2222b30: jmp    2222b32
    0x2222b32: mov    rbx,rax
    0x2222b35: mov    rdi,r15
    0x2222b38: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2222b3d: mov    rdi,rbx
    0x2222b40: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2222a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder>
// XP2 pending 0x2222bf0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> & referencedDefinitions) {
    /* XP2 assembly
    0x2222bf0: push   r15
    0x2222bf2: push   r14
    0x2222bf4: push   r13
    0x2222bf6: push   r12
    0x2222bf8: push   rbx
    0x2222bf9: mov    r14,rdx
    0x2222bfc: mov    r12,rsi
    0x2222bff: mov    rbx,rdi
    0x2222c02: mov    rax,QWORD PTR [rbx]
    0x2222c05: mov    r15,QWORD PTR [rax+0x18]
    0x2222c09: call   1e58a20 <GameCore::Definition::BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x2222c0e: mov    edx,0xffffffff
    0x2222c13: mov    rdi,rbx
    0x2222c16: mov    rsi,rax
    0x2222c19: call   r15
    0x2222c1c: mov    r15,rax
    0x2222c1f: test   r15,r15
    0x2222c22: je     2222cc4
    0x2222c28: mov    rdi,r12
    0x2222c2b: call   1e5d600 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::begin()@plt>
    0x2222c30: mov    rbx,rax
    0x2222c33: mov    rdi,r12
    0x2222c36: call   1e7d880 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::end()@plt>
    0x2222c3b: mov    r12,rax
    0x2222c3e: cmp    rbx,r12
    0x2222c41: je     2222cb3
    0x2222c43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2222c50: mov    rax,QWORD PTR [r15]
    0x2222c53: mov    r13,QWORD PTR [rax+0x68]
    0x2222c57: mov    rdi,QWORD PTR [rbx]
    0x2222c5a: call   1f2a890 <GameCore::Definition::BarbarianTribe_MapConditionSet::GetDatabaseRowId() const@plt>
    0x2222c5f: mov    esi,0x1
    0x2222c64: mov    rdi,r15
    0x2222c67: mov    edx,eax
    0x2222c69: call   r13
    0x2222c6c: mov    rax,QWORD PTR [r15]
    0x2222c6f: mov    rdi,r15
    0x2222c72: call   QWORD PTR [rax+0x20]
    0x2222c75: test   al,al
    0x2222c77: je     2222ca1
    0x2222c79: mov    rax,QWORD PTR [r15]
    0x2222c7c: xor    esi,esi
    0x2222c7e: mov    rdi,r15
    0x2222c81: call   QWORD PTR [rax+0xf8]
    0x2222c87: mov    rdi,r14
    0x2222c8a: mov    esi,eax
    0x2222c8c: call   1f1bac0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::AtRow(int) const@plt>
    0x2222c91: test   rax,rax
    0x2222c94: je     2222ca1
    0x2222c96: mov    rdi,QWORD PTR [rbx]
    0x2222c99: mov    rsi,rax
    0x2222c9c: call   1e97220 <GameCore::Definition::BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Definition::BarbarianTribe const*)@plt>
    0x2222ca1: mov    rax,QWORD PTR [r15]
    0x2222ca4: mov    rdi,r15
    0x2222ca7: call   QWORD PTR [rax+0x38]
    0x2222caa: add    rbx,0x8
    0x2222cae: cmp    r12,rbx
    0x2222cb1: jne    2222c50
    0x2222cb3: mov    rdi,r15
    0x2222cb6: pop    rbx
    0x2222cb7: pop    r12
    0x2222cb9: pop    r13
    0x2222cbb: pop    r14
    0x2222cbd: pop    r15
    0x2222cbf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2222cc4: pop    rbx
    0x2222cc5: pop    r12
    0x2222cc7: pop    r13
    0x2222cc9: pop    r14
    0x2222ccb: pop    r15
    0x2222ccd: ret
    0x2222cce: jmp    2222cd2
    0x2222cd0: jmp    2222cd2
    0x2222cd2: mov    rbx,rax
    0x2222cd5: mov    rdi,r15
    0x2222cd8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2222cdd: mov    rdi,rbx
    0x2222ce0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2222bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BeliefBeliefClassTypeReferencePropertyBuilder>
// XP2 pending 0x2222fc0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BeliefBeliefClassTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> & referencedDefinitions) {
    /* XP2 assembly
    0x2222fc0: push   r15
    0x2222fc2: push   r14
    0x2222fc4: push   r13
    0x2222fc6: push   r12
    0x2222fc8: push   rbx
    0x2222fc9: mov    r14,rdx
    0x2222fcc: mov    r12,rsi
    0x2222fcf: mov    rbx,rdi
    0x2222fd2: mov    rax,QWORD PTR [rbx]
    0x2222fd5: mov    r15,QWORD PTR [rax+0x18]
    0x2222fd9: call   1e037d0 <GameCore::Definition::BeliefBeliefClassTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x2222fde: mov    edx,0xffffffff
    0x2222fe3: mov    rdi,rbx
    0x2222fe6: mov    rsi,rax
    0x2222fe9: call   r15
    0x2222fec: mov    r15,rax
    0x2222fef: test   r15,r15
    0x2222ff2: je     2223094
    0x2222ff8: mov    rdi,r12
    0x2222ffb: call   1f3a230 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::begin()@plt>
    0x2223000: mov    rbx,rax
    0x2223003: mov    rdi,r12
    0x2223006: call   1ecfe00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::end()@plt>
    0x222300b: mov    r12,rax
    0x222300e: cmp    rbx,r12
    0x2223011: je     2223083
    0x2223013: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2223020: mov    rax,QWORD PTR [r15]
    0x2223023: mov    r13,QWORD PTR [rax+0x68]
    0x2223027: mov    rdi,QWORD PTR [rbx]
    0x222302a: call   1e80640 <GameCore::Definition::Belief::GetDatabaseRowId() const@plt>
    0x222302f: mov    esi,0x1
    0x2223034: mov    rdi,r15
    0x2223037: mov    edx,eax
    0x2223039: call   r13
    0x222303c: mov    rax,QWORD PTR [r15]
    0x222303f: mov    rdi,r15
    0x2223042: call   QWORD PTR [rax+0x20]
    0x2223045: test   al,al
    0x2223047: je     2223071
    0x2223049: mov    rax,QWORD PTR [r15]
    0x222304c: xor    esi,esi
    0x222304e: mov    rdi,r15
    0x2223051: call   QWORD PTR [rax+0xf8]
    0x2223057: mov    rdi,r14
    0x222305a: mov    esi,eax
    0x222305c: call   1f43490 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::AtRow(int) const@plt>
    0x2223061: test   rax,rax
    0x2223064: je     2223071
    0x2223066: mov    rdi,QWORD PTR [rbx]
    0x2223069: mov    rsi,rax
    0x222306c: call   1e45e60 <GameCore::Definition::BeliefBeliefClassTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Belief*, GameCore::Definition::BeliefClass const*)@plt>
    0x2223071: mov    rax,QWORD PTR [r15]
    0x2223074: mov    rdi,r15
    0x2223077: call   QWORD PTR [rax+0x38]
    0x222307a: add    rbx,0x8
    0x222307e: cmp    r12,rbx
    0x2223081: jne    2223020
    0x2223083: mov    rdi,r15
    0x2223086: pop    rbx
    0x2223087: pop    r12
    0x2223089: pop    r13
    0x222308b: pop    r14
    0x222308d: pop    r15
    0x222308f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223094: pop    rbx
    0x2223095: pop    r12
    0x2223097: pop    r13
    0x2223099: pop    r14
    0x222309b: pop    r15
    0x222309d: ret
    0x222309e: jmp    22230a2
    0x22230a0: jmp    22230a2
    0x22230a2: mov    rbx,rax
    0x22230a5: mov    rdi,r15
    0x22230a8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22230ad: mov    rdi,rbx
    0x22230b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2222fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitDifficultyReferencePropertyBuilder>
// XP2 pending 0x2223220
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitDifficultyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & referencedDefinitions) {
    /* XP2 assembly
    0x2223220: push   r15
    0x2223222: push   r14
    0x2223224: push   r13
    0x2223226: push   r12
    0x2223228: push   rbx
    0x2223229: mov    r14,rdx
    0x222322c: mov    r12,rsi
    0x222322f: mov    rbx,rdi
    0x2223232: mov    rax,QWORD PTR [rbx]
    0x2223235: mov    r15,QWORD PTR [rax+0x18]
    0x2223239: call   1e74b50 <GameCore::Definition::BonusMinorStartingUnitDifficultyReferencePropertyBuilder::GetPropertySql()@plt>
    0x222323e: mov    edx,0xffffffff
    0x2223243: mov    rdi,rbx
    0x2223246: mov    rsi,rax
    0x2223249: call   r15
    0x222324c: mov    r15,rax
    0x222324f: test   r15,r15
    0x2223252: je     22232f4
    0x2223258: mov    rdi,r12
    0x222325b: call   1fa53e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::begin()@plt>
    0x2223260: mov    rbx,rax
    0x2223263: mov    rdi,r12
    0x2223266: call   1eb1500 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::end()@plt>
    0x222326b: mov    r12,rax
    0x222326e: cmp    rbx,r12
    0x2223271: je     22232e3
    0x2223273: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2223280: mov    rax,QWORD PTR [r15]
    0x2223283: mov    r13,QWORD PTR [rax+0x68]
    0x2223287: mov    rdi,QWORD PTR [rbx]
    0x222328a: call   1e38740 <GameCore::Definition::BonusMinorStartingUnit::GetDatabaseRowId() const@plt>
    0x222328f: mov    esi,0x1
    0x2223294: mov    rdi,r15
    0x2223297: mov    edx,eax
    0x2223299: call   r13
    0x222329c: mov    rax,QWORD PTR [r15]
    0x222329f: mov    rdi,r15
    0x22232a2: call   QWORD PTR [rax+0x20]
    0x22232a5: test   al,al
    0x22232a7: je     22232d1
    0x22232a9: mov    rax,QWORD PTR [r15]
    0x22232ac: xor    esi,esi
    0x22232ae: mov    rdi,r15
    0x22232b1: call   QWORD PTR [rax+0xf8]
    0x22232b7: mov    rdi,r14
    0x22232ba: mov    esi,eax
    0x22232bc: call   1f5ce20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::AtRow(int) const@plt>
    0x22232c1: test   rax,rax
    0x22232c4: je     22232d1
    0x22232c6: mov    rdi,QWORD PTR [rbx]
    0x22232c9: mov    rsi,rax
    0x22232cc: call   1e27b40 <GameCore::Definition::BonusMinorStartingUnitDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BonusMinorStartingUnit*, GameCore::Definition::Difficulty const*)@plt>
    0x22232d1: mov    rax,QWORD PTR [r15]
    0x22232d4: mov    rdi,r15
    0x22232d7: call   QWORD PTR [rax+0x38]
    0x22232da: add    rbx,0x8
    0x22232de: cmp    r12,rbx
    0x22232e1: jne    2223280
    0x22232e3: mov    rdi,r15
    0x22232e6: pop    rbx
    0x22232e7: pop    r12
    0x22232e9: pop    r13
    0x22232eb: pop    r14
    0x22232ed: pop    r15
    0x22232ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22232f4: pop    rbx
    0x22232f5: pop    r12
    0x22232f7: pop    r13
    0x22232f9: pop    r14
    0x22232fb: pop    r15
    0x22232fd: ret
    0x22232fe: jmp    2223302
    0x2223300: jmp    2223302
    0x2223302: mov    rbx,rax
    0x2223305: mov    rdi,r15
    0x2223308: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222330d: mov    rdi,rbx
    0x2223310: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2223220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitEraReferencePropertyBuilder>
// XP2 pending 0x2223320
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x2223320: push   r15
    0x2223322: push   r14
    0x2223324: push   r13
    0x2223326: push   r12
    0x2223328: push   rbx
    0x2223329: mov    r14,rdx
    0x222332c: mov    r12,rsi
    0x222332f: mov    rbx,rdi
    0x2223332: mov    rax,QWORD PTR [rbx]
    0x2223335: mov    r15,QWORD PTR [rax+0x18]
    0x2223339: call   1f938c0 <GameCore::Definition::BonusMinorStartingUnitEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x222333e: mov    edx,0xffffffff
    0x2223343: mov    rdi,rbx
    0x2223346: mov    rsi,rax
    0x2223349: call   r15
    0x222334c: mov    r15,rax
    0x222334f: test   r15,r15
    0x2223352: je     22233f4
    0x2223358: mov    rdi,r12
    0x222335b: call   1fa53e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::begin()@plt>
    0x2223360: mov    rbx,rax
    0x2223363: mov    rdi,r12
    0x2223366: call   1eb1500 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::end()@plt>
    0x222336b: mov    r12,rax
    0x222336e: cmp    rbx,r12
    0x2223371: je     22233e3
    0x2223373: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2223380: mov    rax,QWORD PTR [r15]
    0x2223383: mov    r13,QWORD PTR [rax+0x68]
    0x2223387: mov    rdi,QWORD PTR [rbx]
    0x222338a: call   1e38740 <GameCore::Definition::BonusMinorStartingUnit::GetDatabaseRowId() const@plt>
    0x222338f: mov    esi,0x1
    0x2223394: mov    rdi,r15
    0x2223397: mov    edx,eax
    0x2223399: call   r13
    0x222339c: mov    rax,QWORD PTR [r15]
    0x222339f: mov    rdi,r15
    0x22233a2: call   QWORD PTR [rax+0x20]
    0x22233a5: test   al,al
    0x22233a7: je     22233d1
    0x22233a9: mov    rax,QWORD PTR [r15]
    0x22233ac: xor    esi,esi
    0x22233ae: mov    rdi,r15
    0x22233b1: call   QWORD PTR [rax+0xf8]
    0x22233b7: mov    rdi,r14
    0x22233ba: mov    esi,eax
    0x22233bc: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x22233c1: test   rax,rax
    0x22233c4: je     22233d1
    0x22233c6: mov    rdi,QWORD PTR [rbx]
    0x22233c9: mov    rsi,rax
    0x22233cc: call   1f38b50 <GameCore::Definition::BonusMinorStartingUnitEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::BonusMinorStartingUnit*, GameCore::Definition::Era const*)@plt>
    0x22233d1: mov    rax,QWORD PTR [r15]
    0x22233d4: mov    rdi,r15
    0x22233d7: call   QWORD PTR [rax+0x38]
    0x22233da: add    rbx,0x8
    0x22233de: cmp    r12,rbx
    0x22233e1: jne    2223380
    0x22233e3: mov    rdi,r15
    0x22233e6: pop    rbx
    0x22233e7: pop    r12
    0x22233e9: pop    r13
    0x22233eb: pop    r14
    0x22233ed: pop    r15
    0x22233ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22233f4: pop    rbx
    0x22233f5: pop    r12
    0x22233f7: pop    r13
    0x22233f9: pop    r14
    0x22233fb: pop    r15
    0x22233fd: ret
    0x22233fe: jmp    2223402
    0x2223400: jmp    2223402
    0x2223402: mov    rbx,rax
    0x2223405: mov    rdi,r15
    0x2223408: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222340d: mov    rdi,rbx
    0x2223410: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2223320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitUnitReferencePropertyBuilder>
// XP2 pending 0x2223420
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2223420: push   r15
    0x2223422: push   r14
    0x2223424: push   r13
    0x2223426: push   r12
    0x2223428: push   rbx
    0x2223429: mov    r14,rdx
    0x222342c: mov    r12,rsi
    0x222342f: mov    rbx,rdi
    0x2223432: mov    rax,QWORD PTR [rbx]
    0x2223435: mov    r15,QWORD PTR [rax+0x18]
    0x2223439: call   1f7c680 <GameCore::Definition::BonusMinorStartingUnitUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x222343e: mov    edx,0xffffffff
    0x2223443: mov    rdi,rbx
    0x2223446: mov    rsi,rax
    0x2223449: call   r15
    0x222344c: mov    r15,rax
    0x222344f: test   r15,r15
    0x2223452: je     22234f4
    0x2223458: mov    rdi,r12
    0x222345b: call   1fa53e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::begin()@plt>
    0x2223460: mov    rbx,rax
    0x2223463: mov    rdi,r12
    0x2223466: call   1eb1500 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::end()@plt>
    0x222346b: mov    r12,rax
    0x222346e: cmp    rbx,r12
    0x2223471: je     22234e3
    0x2223473: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2223480: mov    rax,QWORD PTR [r15]
    0x2223483: mov    r13,QWORD PTR [rax+0x68]
    0x2223487: mov    rdi,QWORD PTR [rbx]
    0x222348a: call   1e38740 <GameCore::Definition::BonusMinorStartingUnit::GetDatabaseRowId() const@plt>
    0x222348f: mov    esi,0x1
    0x2223494: mov    rdi,r15
    0x2223497: mov    edx,eax
    0x2223499: call   r13
    0x222349c: mov    rax,QWORD PTR [r15]
    0x222349f: mov    rdi,r15
    0x22234a2: call   QWORD PTR [rax+0x20]
    0x22234a5: test   al,al
    0x22234a7: je     22234d1
    0x22234a9: mov    rax,QWORD PTR [r15]
    0x22234ac: xor    esi,esi
    0x22234ae: mov    rdi,r15
    0x22234b1: call   QWORD PTR [rax+0xf8]
    0x22234b7: mov    rdi,r14
    0x22234ba: mov    esi,eax
    0x22234bc: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x22234c1: test   rax,rax
    0x22234c4: je     22234d1
    0x22234c6: mov    rdi,QWORD PTR [rbx]
    0x22234c9: mov    rsi,rax
    0x22234cc: call   1e95840 <GameCore::Definition::BonusMinorStartingUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::BonusMinorStartingUnit*, GameCore::Definition::Unit const*)@plt>
    0x22234d1: mov    rax,QWORD PTR [r15]
    0x22234d4: mov    rdi,r15
    0x22234d7: call   QWORD PTR [rax+0x38]
    0x22234da: add    rbx,0x8
    0x22234de: cmp    r12,rbx
    0x22234e1: jne    2223480
    0x22234e3: mov    rdi,r15
    0x22234e6: pop    rbx
    0x22234e7: pop    r12
    0x22234e9: pop    r13
    0x22234eb: pop    r14
    0x22234ed: pop    r15
    0x22234ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22234f4: pop    rbx
    0x22234f5: pop    r12
    0x22234f7: pop    r13
    0x22234f9: pop    r14
    0x22234fb: pop    r15
    0x22234fd: ret
    0x22234fe: jmp    2223502
    0x2223500: jmp    2223502
    0x2223502: mov    rbx,rax
    0x2223505: mov    rdi,r15
    0x2223508: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222350d: mov    rdi,rbx
    0x2223510: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2223420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostReferencePropertyBuilder>
// XP2 pending 0x22239d0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> & referencedDefinitions) {
    /* XP2 assembly
    0x22239d0: push   r15
    0x22239d2: push   r14
    0x22239d4: push   r13
    0x22239d6: push   r12
    0x22239d8: push   rbx
    0x22239d9: mov    r14,rdx
    0x22239dc: mov    r12,rsi
    0x22239df: mov    rbx,rdi
    0x22239e2: mov    rax,QWORD PTR [rbx]
    0x22239e5: mov    r15,QWORD PTR [rax+0x18]
    0x22239e9: call   1f43fb0 <GameCore::Definition::BoostBoostReferencePropertyBuilder::GetPropertySql()@plt>
    0x22239ee: mov    edx,0xffffffff
    0x22239f3: mov    rdi,rbx
    0x22239f6: mov    rsi,rax
    0x22239f9: call   r15
    0x22239fc: mov    r15,rax
    0x22239ff: test   r15,r15
    0x2223a02: je     2223aa4
    0x2223a08: mov    rdi,r12
    0x2223a0b: call   1ec4110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::begin()@plt>
    0x2223a10: mov    rbx,rax
    0x2223a13: mov    rdi,r12
    0x2223a16: call   1fb2840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::end()@plt>
    0x2223a1b: mov    r12,rax
    0x2223a1e: cmp    rbx,r12
    0x2223a21: je     2223a93
    0x2223a23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2223a30: mov    rax,QWORD PTR [r15]
    0x2223a33: mov    r13,QWORD PTR [rax+0x68]
    0x2223a37: mov    rdi,QWORD PTR [rbx]
    0x2223a3a: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x2223a3f: mov    esi,0x1
    0x2223a44: mov    rdi,r15
    0x2223a47: mov    edx,eax
    0x2223a49: call   r13
    0x2223a4c: mov    rax,QWORD PTR [r15]
    0x2223a4f: mov    rdi,r15
    0x2223a52: call   QWORD PTR [rax+0x20]
    0x2223a55: test   al,al
    0x2223a57: je     2223a81
    0x2223a59: mov    rax,QWORD PTR [r15]
    0x2223a5c: xor    esi,esi
    0x2223a5e: mov    rdi,r15
    0x2223a61: call   QWORD PTR [rax+0xf8]
    0x2223a67: mov    rdi,r14
    0x2223a6a: mov    esi,eax
    0x2223a6c: call   1e69df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::AtRow(int) const@plt>
    0x2223a71: test   rax,rax
    0x2223a74: je     2223a81
    0x2223a76: mov    rdi,QWORD PTR [rbx]
    0x2223a79: mov    rsi,rax
    0x2223a7c: call   1f7a4a0 <GameCore::Definition::BoostBoostReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost*, GameCore::Definition::BoostName const*)@plt>
    0x2223a81: mov    rax,QWORD PTR [r15]
    0x2223a84: mov    rdi,r15
    0x2223a87: call   QWORD PTR [rax+0x38]
    0x2223a8a: add    rbx,0x8
    0x2223a8e: cmp    r12,rbx
    0x2223a91: jne    2223a30
    0x2223a93: mov    rdi,r15
    0x2223a96: pop    rbx
    0x2223a97: pop    r12
    0x2223a99: pop    r13
    0x2223a9b: pop    r14
    0x2223a9d: pop    r15
    0x2223a9f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223aa4: pop    rbx
    0x2223aa5: pop    r12
    0x2223aa7: pop    r13
    0x2223aa9: pop    r14
    0x2223aab: pop    r15
    0x2223aad: ret
    0x2223aae: jmp    2223ab2
    0x2223ab0: jmp    2223ab2
    0x2223ab2: mov    rbx,rax
    0x2223ab5: mov    rdi,r15
    0x2223ab8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223abd: mov    rdi,rbx
    0x2223ac0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22239d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostingCivicReferencePropertyBuilder>
// XP2 pending 0x22237d0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostingCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x22237d0: push   r15
    0x22237d2: push   r14
    0x22237d4: push   r13
    0x22237d6: push   r12
    0x22237d8: push   rbx
    0x22237d9: mov    r14,rdx
    0x22237dc: mov    r12,rsi
    0x22237df: mov    rbx,rdi
    0x22237e2: mov    rax,QWORD PTR [rbx]
    0x22237e5: mov    r15,QWORD PTR [rax+0x18]
    0x22237e9: call   1e4f190 <GameCore::Definition::BoostBoostingCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x22237ee: mov    edx,0xffffffff
    0x22237f3: mov    rdi,rbx
    0x22237f6: mov    rsi,rax
    0x22237f9: call   r15
    0x22237fc: mov    r15,rax
    0x22237ff: test   r15,r15
    0x2223802: je     22238a4
    0x2223808: mov    rdi,r12
    0x222380b: call   1ec4110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::begin()@plt>
    0x2223810: mov    rbx,rax
    0x2223813: mov    rdi,r12
    0x2223816: call   1fb2840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::end()@plt>
    0x222381b: mov    r12,rax
    0x222381e: cmp    rbx,r12
    0x2223821: je     2223893
    0x2223823: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2223830: mov    rax,QWORD PTR [r15]
    0x2223833: mov    r13,QWORD PTR [rax+0x68]
    0x2223837: mov    rdi,QWORD PTR [rbx]
    0x222383a: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x222383f: mov    esi,0x1
    0x2223844: mov    rdi,r15
    0x2223847: mov    edx,eax
    0x2223849: call   r13
    0x222384c: mov    rax,QWORD PTR [r15]
    0x222384f: mov    rdi,r15
    0x2223852: call   QWORD PTR [rax+0x20]
    0x2223855: test   al,al
    0x2223857: je     2223881
    0x2223859: mov    rax,QWORD PTR [r15]
    0x222385c: xor    esi,esi
    0x222385e: mov    rdi,r15
    0x2223861: call   QWORD PTR [rax+0xf8]
    0x2223867: mov    rdi,r14
    0x222386a: mov    esi,eax
    0x222386c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2223871: test   rax,rax
    0x2223874: je     2223881
    0x2223876: mov    rdi,QWORD PTR [rbx]
    0x2223879: mov    rsi,rax
    0x222387c: call   1f9f540 <GameCore::Definition::BoostBoostingCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost*, GameCore::Definition::Civic const*)@plt>
    0x2223881: mov    rax,QWORD PTR [r15]
    0x2223884: mov    rdi,r15
    0x2223887: call   QWORD PTR [rax+0x38]
    0x222388a: add    rbx,0x8
    0x222388e: cmp    r12,rbx
    0x2223891: jne    2223830
    0x2223893: mov    rdi,r15
    0x2223896: pop    rbx
    0x2223897: pop    r12
    0x2223899: pop    r13
    0x222389b: pop    r14
    0x222389d: pop    r15
    0x222389f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22238a4: pop    rbx
    0x22238a5: pop    r12
    0x22238a7: pop    r13
    0x22238a9: pop    r14
    0x22238ab: pop    r15
    0x22238ad: ret
    0x22238ae: jmp    22238b2
    0x22238b0: jmp    22238b2
    0x22238b2: mov    rbx,rax
    0x22238b5: mov    rdi,r15
    0x22238b8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22238bd: mov    rdi,rbx
    0x22238c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22237d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostingTechReferencePropertyBuilder>
// XP2 pending 0x22238d0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostingTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x22238d0: push   r15
    0x22238d2: push   r14
    0x22238d4: push   r13
    0x22238d6: push   r12
    0x22238d8: push   rbx
    0x22238d9: mov    r14,rdx
    0x22238dc: mov    r12,rsi
    0x22238df: mov    rbx,rdi
    0x22238e2: mov    rax,QWORD PTR [rbx]
    0x22238e5: mov    r15,QWORD PTR [rax+0x18]
    0x22238e9: call   1e16a40 <GameCore::Definition::BoostBoostingTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x22238ee: mov    edx,0xffffffff
    0x22238f3: mov    rdi,rbx
    0x22238f6: mov    rsi,rax
    0x22238f9: call   r15
    0x22238fc: mov    r15,rax
    0x22238ff: test   r15,r15
    0x2223902: je     22239a4
    0x2223908: mov    rdi,r12
    0x222390b: call   1ec4110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::begin()@plt>
    0x2223910: mov    rbx,rax
    0x2223913: mov    rdi,r12
    0x2223916: call   1fb2840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::end()@plt>
    0x222391b: mov    r12,rax
    0x222391e: cmp    rbx,r12
    0x2223921: je     2223993
    0x2223923: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2223930: mov    rax,QWORD PTR [r15]
    0x2223933: mov    r13,QWORD PTR [rax+0x68]
    0x2223937: mov    rdi,QWORD PTR [rbx]
    0x222393a: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x222393f: mov    esi,0x1
    0x2223944: mov    rdi,r15
    0x2223947: mov    edx,eax
    0x2223949: call   r13
    0x222394c: mov    rax,QWORD PTR [r15]
    0x222394f: mov    rdi,r15
    0x2223952: call   QWORD PTR [rax+0x20]
    0x2223955: test   al,al
    0x2223957: je     2223981
    0x2223959: mov    rax,QWORD PTR [r15]
    0x222395c: xor    esi,esi
    0x222395e: mov    rdi,r15
    0x2223961: call   QWORD PTR [rax+0xf8]
    0x2223967: mov    rdi,r14
    0x222396a: mov    esi,eax
    0x222396c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2223971: test   rax,rax
    0x2223974: je     2223981
    0x2223976: mov    rdi,QWORD PTR [rbx]
    0x2223979: mov    rsi,rax
    0x222397c: call   1edf9d0 <GameCore::Definition::BoostBoostingTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost*, GameCore::Definition::Technology const*)@plt>
    0x2223981: mov    rax,QWORD PTR [r15]
    0x2223984: mov    rdi,r15
    0x2223987: call   QWORD PTR [rax+0x38]
    0x222398a: add    rbx,0x8
    0x222398e: cmp    r12,rbx
    0x2223991: jne    2223930
    0x2223993: mov    rdi,r15
    0x2223996: pop    rbx
    0x2223997: pop    r12
    0x2223999: pop    r13
    0x222399b: pop    r14
    0x222399d: pop    r15
    0x222399f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22239a4: pop    rbx
    0x22239a5: pop    r12
    0x22239a7: pop    r13
    0x22239a9: pop    r14
    0x22239ab: pop    r15
    0x22239ad: ret
    0x22239ae: jmp    22239b2
    0x22239b0: jmp    22239b2
    0x22239b2: mov    rbx,rax
    0x22239b5: mov    rdi,r15
    0x22239b8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22239bd: mov    rdi,rbx
    0x22239c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22238d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBuildingReferencePropertyBuilder>
// XP2 pending 0x2223ad0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2223ad0: push   r15
    0x2223ad2: push   r14
    0x2223ad4: push   r13
    0x2223ad6: push   r12
    0x2223ad8: push   rbx
    0x2223ad9: mov    r14,rdx
    0x2223adc: mov    r12,rsi
    0x2223adf: mov    rbx,rdi
    0x2223ae2: mov    rax,QWORD PTR [rbx]
    0x2223ae5: mov    r15,QWORD PTR [rax+0x18]
    0x2223ae9: call   1e96170 <GameCore::Definition::BoostBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x2223aee: mov    edx,0xffffffff
    0x2223af3: mov    rdi,rbx
    0x2223af6: mov    rsi,rax
    0x2223af9: call   r15
    0x2223afc: mov    r15,rax
    0x2223aff: test   r15,r15
    0x2223b02: je     2223ba4
    0x2223b08: mov    rdi,r12
    0x2223b0b: call   1ec4110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::begin()@plt>
    0x2223b10: mov    rbx,rax
    0x2223b13: mov    rdi,r12
    0x2223b16: call   1fb2840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::end()@plt>
    0x2223b1b: mov    r12,rax
    0x2223b1e: cmp    rbx,r12
    0x2223b21: je     2223b93
    0x2223b23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2223b30: mov    rax,QWORD PTR [r15]
    0x2223b33: mov    r13,QWORD PTR [rax+0x68]
    0x2223b37: mov    rdi,QWORD PTR [rbx]
    0x2223b3a: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x2223b3f: mov    esi,0x1
    0x2223b44: mov    rdi,r15
    0x2223b47: mov    edx,eax
    0x2223b49: call   r13
    0x2223b4c: mov    rax,QWORD PTR [r15]
    0x2223b4f: mov    rdi,r15
    0x2223b52: call   QWORD PTR [rax+0x20]
    0x2223b55: test   al,al
    0x2223b57: je     2223b81
    0x2223b59: mov    rax,QWORD PTR [r15]
    0x2223b5c: xor    esi,esi
    0x2223b5e: mov    rdi,r15
    0x2223b61: call   QWORD PTR [rax+0xf8]
    0x2223b67: mov    rdi,r14
    0x2223b6a: mov    esi,eax
    0x2223b6c: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2223b71: test   rax,rax
    0x2223b74: je     2223b81
    0x2223b76: mov    rdi,QWORD PTR [rbx]
    0x2223b79: mov    rsi,rax
    0x2223b7c: call   1e698c0 <GameCore::Definition::BoostBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost*, GameCore::Definition::Building const*)@plt>
    0x2223b81: mov    rax,QWORD PTR [r15]
    0x2223b84: mov    rdi,r15
    0x2223b87: call   QWORD PTR [rax+0x38]
    0x2223b8a: add    rbx,0x8
    0x2223b8e: cmp    r12,rbx
    0x2223b91: jne    2223b30
    0x2223b93: mov    rdi,r15
    0x2223b96: pop    rbx
    0x2223b97: pop    r12
    0x2223b99: pop    r13
    0x2223b9b: pop    r14
    0x2223b9d: pop    r15
    0x2223b9f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223ba4: pop    rbx
    0x2223ba5: pop    r12
    0x2223ba7: pop    r13
    0x2223ba9: pop    r14
    0x2223bab: pop    r15
    0x2223bad: ret
    0x2223bae: jmp    2223bb2
    0x2223bb0: jmp    2223bb2
    0x2223bb2: mov    rbx,rax
    0x2223bb5: mov    rdi,r15
    0x2223bb8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223bbd: mov    rdi,rbx
    0x2223bc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2223ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostCivicReferencePropertyBuilder>
// XP2 pending 0x2223bd0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x2223bd0: push   r15
    0x2223bd2: push   r14
    0x2223bd4: push   r13
    0x2223bd6: push   r12
    0x2223bd8: push   rbx
    0x2223bd9: mov    r14,rdx
    0x2223bdc: mov    r12,rsi
    0x2223bdf: mov    rbx,rdi
    0x2223be2: mov    rax,QWORD PTR [rbx]
    0x2223be5: mov    r15,QWORD PTR [rax+0x18]
    0x2223be9: call   1ebeec0 <GameCore::Definition::BoostCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x2223bee: mov    edx,0xffffffff
    0x2223bf3: mov    rdi,rbx
    0x2223bf6: mov    rsi,rax
    0x2223bf9: call   r15
    0x2223bfc: mov    r15,rax
    0x2223bff: test   r15,r15
    0x2223c02: je     2223ca4
    0x2223c08: mov    rdi,r12
    0x2223c0b: call   1ec4110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::begin()@plt>
    0x2223c10: mov    rbx,rax
    0x2223c13: mov    rdi,r12
    0x2223c16: call   1fb2840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::end()@plt>
    0x2223c1b: mov    r12,rax
    0x2223c1e: cmp    rbx,r12
    0x2223c21: je     2223c93
    0x2223c23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2223c30: mov    rax,QWORD PTR [r15]
    0x2223c33: mov    r13,QWORD PTR [rax+0x68]
    0x2223c37: mov    rdi,QWORD PTR [rbx]
    0x2223c3a: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x2223c3f: mov    esi,0x1
    0x2223c44: mov    rdi,r15
    0x2223c47: mov    edx,eax
    0x2223c49: call   r13
    0x2223c4c: mov    rax,QWORD PTR [r15]
    0x2223c4f: mov    rdi,r15
    0x2223c52: call   QWORD PTR [rax+0x20]
    0x2223c55: test   al,al
    0x2223c57: je     2223c81
    0x2223c59: mov    rax,QWORD PTR [r15]
    0x2223c5c: xor    esi,esi
    0x2223c5e: mov    rdi,r15
    0x2223c61: call   QWORD PTR [rax+0xf8]
    0x2223c67: mov    rdi,r14
    0x2223c6a: mov    esi,eax
    0x2223c6c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2223c71: test   rax,rax
    0x2223c74: je     2223c81
    0x2223c76: mov    rdi,QWORD PTR [rbx]
    0x2223c79: mov    rsi,rax
    0x2223c7c: call   1e39a70 <GameCore::Definition::BoostCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost*, GameCore::Definition::Civic const*)@plt>
    0x2223c81: mov    rax,QWORD PTR [r15]
    0x2223c84: mov    rdi,r15
    0x2223c87: call   QWORD PTR [rax+0x38]
    0x2223c8a: add    rbx,0x8
    0x2223c8e: cmp    r12,rbx
    0x2223c91: jne    2223c30
    0x2223c93: mov    rdi,r15
    0x2223c96: pop    rbx
    0x2223c97: pop    r12
    0x2223c99: pop    r13
    0x2223c9b: pop    r14
    0x2223c9d: pop    r15
    0x2223c9f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223ca4: pop    rbx
    0x2223ca5: pop    r12
    0x2223ca7: pop    r13
    0x2223ca9: pop    r14
    0x2223cab: pop    r15
    0x2223cad: ret
    0x2223cae: jmp    2223cb2
    0x2223cb0: jmp    2223cb2
    0x2223cb2: mov    rbx,rax
    0x2223cb5: mov    rdi,r15
    0x2223cb8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223cbd: mov    rdi,rbx
    0x2223cc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2223bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostDistrictReferencePropertyBuilder>
// XP2 pending 0x2223cd0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2223cd0: push   r15
    0x2223cd2: push   r14
    0x2223cd4: push   r13
    0x2223cd6: push   r12
    0x2223cd8: push   rbx
    0x2223cd9: mov    r14,rdx
    0x2223cdc: mov    r12,rsi
    0x2223cdf: mov    rbx,rdi
    0x2223ce2: mov    rax,QWORD PTR [rbx]
    0x2223ce5: mov    r15,QWORD PTR [rax+0x18]
    0x2223ce9: call   1f9b3e0 <GameCore::Definition::BoostDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x2223cee: mov    edx,0xffffffff
    0x2223cf3: mov    rdi,rbx
    0x2223cf6: mov    rsi,rax
    0x2223cf9: call   r15
    0x2223cfc: mov    r15,rax
    0x2223cff: test   r15,r15
    0x2223d02: je     2223da4
    0x2223d08: mov    rdi,r12
    0x2223d0b: call   1ec4110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::begin()@plt>
    0x2223d10: mov    rbx,rax
    0x2223d13: mov    rdi,r12
    0x2223d16: call   1fb2840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::end()@plt>
    0x2223d1b: mov    r12,rax
    0x2223d1e: cmp    rbx,r12
    0x2223d21: je     2223d93
    0x2223d23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2223d30: mov    rax,QWORD PTR [r15]
    0x2223d33: mov    r13,QWORD PTR [rax+0x68]
    0x2223d37: mov    rdi,QWORD PTR [rbx]
    0x2223d3a: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x2223d3f: mov    esi,0x1
    0x2223d44: mov    rdi,r15
    0x2223d47: mov    edx,eax
    0x2223d49: call   r13
    0x2223d4c: mov    rax,QWORD PTR [r15]
    0x2223d4f: mov    rdi,r15
    0x2223d52: call   QWORD PTR [rax+0x20]
    0x2223d55: test   al,al
    0x2223d57: je     2223d81
    0x2223d59: mov    rax,QWORD PTR [r15]
    0x2223d5c: xor    esi,esi
    0x2223d5e: mov    rdi,r15
    0x2223d61: call   QWORD PTR [rax+0xf8]
    0x2223d67: mov    rdi,r14
    0x2223d6a: mov    esi,eax
    0x2223d6c: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x2223d71: test   rax,rax
    0x2223d74: je     2223d81
    0x2223d76: mov    rdi,QWORD PTR [rbx]
    0x2223d79: mov    rsi,rax
    0x2223d7c: call   1e1a710 <GameCore::Definition::BoostDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost*, GameCore::Definition::District const*)@plt>
    0x2223d81: mov    rax,QWORD PTR [r15]
    0x2223d84: mov    rdi,r15
    0x2223d87: call   QWORD PTR [rax+0x38]
    0x2223d8a: add    rbx,0x8
    0x2223d8e: cmp    r12,rbx
    0x2223d91: jne    2223d30
    0x2223d93: mov    rdi,r15
    0x2223d96: pop    rbx
    0x2223d97: pop    r12
    0x2223d99: pop    r13
    0x2223d9b: pop    r14
    0x2223d9d: pop    r15
    0x2223d9f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223da4: pop    rbx
    0x2223da5: pop    r12
    0x2223da7: pop    r13
    0x2223da9: pop    r14
    0x2223dab: pop    r15
    0x2223dad: ret
    0x2223dae: jmp    2223db2
    0x2223db0: jmp    2223db2
    0x2223db2: mov    rbx,rax
    0x2223db5: mov    rdi,r15
    0x2223db8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223dbd: mov    rdi,rbx
    0x2223dc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2223cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostGovernmentTierReferencePropertyBuilder>
// XP2 pending 0x2223dd0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostGovernmentTierReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> & referencedDefinitions) {
    /* XP2 assembly
    0x2223dd0: push   r15
    0x2223dd2: push   r14
    0x2223dd4: push   r13
    0x2223dd6: push   r12
    0x2223dd8: push   rbx
    0x2223dd9: mov    r14,rdx
    0x2223ddc: mov    r12,rsi
    0x2223ddf: mov    rbx,rdi
    0x2223de2: mov    rax,QWORD PTR [rbx]
    0x2223de5: mov    r15,QWORD PTR [rax+0x18]
    0x2223de9: call   1e10ea0 <GameCore::Definition::BoostGovernmentTierReferencePropertyBuilder::GetPropertySql()@plt>
    0x2223dee: mov    edx,0xffffffff
    0x2223df3: mov    rdi,rbx
    0x2223df6: mov    rsi,rax
    0x2223df9: call   r15
    0x2223dfc: mov    r15,rax
    0x2223dff: test   r15,r15
    0x2223e02: je     2223ea4
    0x2223e08: mov    rdi,r12
    0x2223e0b: call   1ec4110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::begin()@plt>
    0x2223e10: mov    rbx,rax
    0x2223e13: mov    rdi,r12
    0x2223e16: call   1fb2840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::end()@plt>
    0x2223e1b: mov    r12,rax
    0x2223e1e: cmp    rbx,r12
    0x2223e21: je     2223e93
    0x2223e23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2223e30: mov    rax,QWORD PTR [r15]
    0x2223e33: mov    r13,QWORD PTR [rax+0x68]
    0x2223e37: mov    rdi,QWORD PTR [rbx]
    0x2223e3a: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x2223e3f: mov    esi,0x1
    0x2223e44: mov    rdi,r15
    0x2223e47: mov    edx,eax
    0x2223e49: call   r13
    0x2223e4c: mov    rax,QWORD PTR [r15]
    0x2223e4f: mov    rdi,r15
    0x2223e52: call   QWORD PTR [rax+0x20]
    0x2223e55: test   al,al
    0x2223e57: je     2223e81
    0x2223e59: mov    rax,QWORD PTR [r15]
    0x2223e5c: xor    esi,esi
    0x2223e5e: mov    rdi,r15
    0x2223e61: call   QWORD PTR [rax+0xf8]
    0x2223e67: mov    rdi,r14
    0x2223e6a: mov    esi,eax
    0x2223e6c: call   1f49e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::AtRow(int) const@plt>
    0x2223e71: test   rax,rax
    0x2223e74: je     2223e81
    0x2223e76: mov    rdi,QWORD PTR [rbx]
    0x2223e79: mov    rsi,rax
    0x2223e7c: call   1f09d60 <GameCore::Definition::BoostGovernmentTierReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost*, GameCore::Definition::GovernmentTier const*)@plt>
    0x2223e81: mov    rax,QWORD PTR [r15]
    0x2223e84: mov    rdi,r15
    0x2223e87: call   QWORD PTR [rax+0x38]
    0x2223e8a: add    rbx,0x8
    0x2223e8e: cmp    r12,rbx
    0x2223e91: jne    2223e30
    0x2223e93: mov    rdi,r15
    0x2223e96: pop    rbx
    0x2223e97: pop    r12
    0x2223e99: pop    r13
    0x2223e9b: pop    r14
    0x2223e9d: pop    r15
    0x2223e9f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223ea4: pop    rbx
    0x2223ea5: pop    r12
    0x2223ea7: pop    r13
    0x2223ea9: pop    r14
    0x2223eab: pop    r15
    0x2223ead: ret
    0x2223eae: jmp    2223eb2
    0x2223eb0: jmp    2223eb2
    0x2223eb2: mov    rbx,rax
    0x2223eb5: mov    rdi,r15
    0x2223eb8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223ebd: mov    rdi,rbx
    0x2223ec0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2223dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostHandlerBoostTypeReferencePropertyBuilder>
// XP2 pending 0x22244e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostHandlerBoostTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> & referencedDefinitions) {
    /* XP2 assembly
    0x22244e0: push   r15
    0x22244e2: push   r14
    0x22244e4: push   r13
    0x22244e6: push   r12
    0x22244e8: push   rbx
    0x22244e9: mov    r14,rdx
    0x22244ec: mov    r12,rsi
    0x22244ef: mov    rbx,rdi
    0x22244f2: mov    rax,QWORD PTR [rbx]
    0x22244f5: mov    r15,QWORD PTR [rax+0x18]
    0x22244f9: call   1f4bb00 <GameCore::Definition::BoostHandlerBoostTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x22244fe: mov    edx,0xffffffff
    0x2224503: mov    rdi,rbx
    0x2224506: mov    rsi,rax
    0x2224509: call   r15
    0x222450c: mov    r15,rax
    0x222450f: test   r15,r15
    0x2224512: je     22245b4
    0x2224518: mov    rdi,r12
    0x222451b: call   1f96d90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>::begin()@plt>
    0x2224520: mov    rbx,rax
    0x2224523: mov    rdi,r12
    0x2224526: call   1fb0f60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>::end()@plt>
    0x222452b: mov    r12,rax
    0x222452e: cmp    rbx,r12
    0x2224531: je     22245a3
    0x2224533: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2224540: mov    rax,QWORD PTR [r15]
    0x2224543: mov    r13,QWORD PTR [rax+0x68]
    0x2224547: mov    rdi,QWORD PTR [rbx]
    0x222454a: call   1ee4db0 <GameCore::Definition::BoostHandler::GetDatabaseRowId() const@plt>
    0x222454f: mov    esi,0x1
    0x2224554: mov    rdi,r15
    0x2224557: mov    edx,eax
    0x2224559: call   r13
    0x222455c: mov    rax,QWORD PTR [r15]
    0x222455f: mov    rdi,r15
    0x2224562: call   QWORD PTR [rax+0x20]
    0x2224565: test   al,al
    0x2224567: je     2224591
    0x2224569: mov    rax,QWORD PTR [r15]
    0x222456c: xor    esi,esi
    0x222456e: mov    rdi,r15
    0x2224571: call   QWORD PTR [rax+0xf8]
    0x2224577: mov    rdi,r14
    0x222457a: mov    esi,eax
    0x222457c: call   1e69df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::AtRow(int) const@plt>
    0x2224581: test   rax,rax
    0x2224584: je     2224591
    0x2224586: mov    rdi,QWORD PTR [rbx]
    0x2224589: mov    rsi,rax
    0x222458c: call   1e70270 <GameCore::Definition::BoostHandlerBoostTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BoostHandler*, GameCore::Definition::BoostName const*)@plt>
    0x2224591: mov    rax,QWORD PTR [r15]
    0x2224594: mov    rdi,r15
    0x2224597: call   QWORD PTR [rax+0x38]
    0x222459a: add    rbx,0x8
    0x222459e: cmp    r12,rbx
    0x22245a1: jne    2224540
    0x22245a3: mov    rdi,r15
    0x22245a6: pop    rbx
    0x22245a7: pop    r12
    0x22245a9: pop    r13
    0x22245ab: pop    r14
    0x22245ad: pop    r15
    0x22245af: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22245b4: pop    rbx
    0x22245b5: pop    r12
    0x22245b7: pop    r13
    0x22245b9: pop    r14
    0x22245bb: pop    r15
    0x22245bd: ret
    0x22245be: jmp    22245c2
    0x22245c0: jmp    22245c2
    0x22245c2: mov    rbx,rax
    0x22245c5: mov    rdi,r15
    0x22245c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22245cd: mov    rdi,rbx
    0x22245d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22244e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostImprovementReferencePropertyBuilder>
// XP2 pending 0x2223ed0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostImprovementReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x2223ed0: push   r15
    0x2223ed2: push   r14
    0x2223ed4: push   r13
    0x2223ed6: push   r12
    0x2223ed8: push   rbx
    0x2223ed9: mov    r14,rdx
    0x2223edc: mov    r12,rsi
    0x2223edf: mov    rbx,rdi
    0x2223ee2: mov    rax,QWORD PTR [rbx]
    0x2223ee5: mov    r15,QWORD PTR [rax+0x18]
    0x2223ee9: call   1ed6480 <GameCore::Definition::BoostImprovementReferencePropertyBuilder::GetPropertySql()@plt>
    0x2223eee: mov    edx,0xffffffff
    0x2223ef3: mov    rdi,rbx
    0x2223ef6: mov    rsi,rax
    0x2223ef9: call   r15
    0x2223efc: mov    r15,rax
    0x2223eff: test   r15,r15
    0x2223f02: je     2223fa4
    0x2223f08: mov    rdi,r12
    0x2223f0b: call   1ec4110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::begin()@plt>
    0x2223f10: mov    rbx,rax
    0x2223f13: mov    rdi,r12
    0x2223f16: call   1fb2840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::end()@plt>
    0x2223f1b: mov    r12,rax
    0x2223f1e: cmp    rbx,r12
    0x2223f21: je     2223f93
    0x2223f23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2223f30: mov    rax,QWORD PTR [r15]
    0x2223f33: mov    r13,QWORD PTR [rax+0x68]
    0x2223f37: mov    rdi,QWORD PTR [rbx]
    0x2223f3a: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x2223f3f: mov    esi,0x1
    0x2223f44: mov    rdi,r15
    0x2223f47: mov    edx,eax
    0x2223f49: call   r13
    0x2223f4c: mov    rax,QWORD PTR [r15]
    0x2223f4f: mov    rdi,r15
    0x2223f52: call   QWORD PTR [rax+0x20]
    0x2223f55: test   al,al
    0x2223f57: je     2223f81
    0x2223f59: mov    rax,QWORD PTR [r15]
    0x2223f5c: xor    esi,esi
    0x2223f5e: mov    rdi,r15
    0x2223f61: call   QWORD PTR [rax+0xf8]
    0x2223f67: mov    rdi,r14
    0x2223f6a: mov    esi,eax
    0x2223f6c: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x2223f71: test   rax,rax
    0x2223f74: je     2223f81
    0x2223f76: mov    rdi,QWORD PTR [rbx]
    0x2223f79: mov    rsi,rax
    0x2223f7c: call   1f5fc50 <GameCore::Definition::BoostImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost*, GameCore::Definition::Improvement const*)@plt>
    0x2223f81: mov    rax,QWORD PTR [r15]
    0x2223f84: mov    rdi,r15
    0x2223f87: call   QWORD PTR [rax+0x38]
    0x2223f8a: add    rbx,0x8
    0x2223f8e: cmp    r12,rbx
    0x2223f91: jne    2223f30
    0x2223f93: mov    rdi,r15
    0x2223f96: pop    rbx
    0x2223f97: pop    r12
    0x2223f99: pop    r13
    0x2223f9b: pop    r14
    0x2223f9d: pop    r15
    0x2223f9f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223fa4: pop    rbx
    0x2223fa5: pop    r12
    0x2223fa7: pop    r13
    0x2223fa9: pop    r14
    0x2223fab: pop    r15
    0x2223fad: ret
    0x2223fae: jmp    2223fb2
    0x2223fb0: jmp    2223fb2
    0x2223fb2: mov    rbx,rax
    0x2223fb5: mov    rdi,r15
    0x2223fb8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2223fbd: mov    rdi,rbx
    0x2223fc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2223ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostResourceReferencePropertyBuilder>
// XP2 pending 0x2223fd0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x2223fd0: push   r15
    0x2223fd2: push   r14
    0x2223fd4: push   r13
    0x2223fd6: push   r12
    0x2223fd8: push   rbx
    0x2223fd9: mov    r14,rdx
    0x2223fdc: mov    r12,rsi
    0x2223fdf: mov    rbx,rdi
    0x2223fe2: mov    rax,QWORD PTR [rbx]
    0x2223fe5: mov    r15,QWORD PTR [rax+0x18]
    0x2223fe9: call   1f565f0 <GameCore::Definition::BoostResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x2223fee: mov    edx,0xffffffff
    0x2223ff3: mov    rdi,rbx
    0x2223ff6: mov    rsi,rax
    0x2223ff9: call   r15
    0x2223ffc: mov    r15,rax
    0x2223fff: test   r15,r15
    0x2224002: je     22240a4
    0x2224008: mov    rdi,r12
    0x222400b: call   1ec4110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::begin()@plt>
    0x2224010: mov    rbx,rax
    0x2224013: mov    rdi,r12
    0x2224016: call   1fb2840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::end()@plt>
    0x222401b: mov    r12,rax
    0x222401e: cmp    rbx,r12
    0x2224021: je     2224093
    0x2224023: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2224030: mov    rax,QWORD PTR [r15]
    0x2224033: mov    r13,QWORD PTR [rax+0x68]
    0x2224037: mov    rdi,QWORD PTR [rbx]
    0x222403a: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x222403f: mov    esi,0x1
    0x2224044: mov    rdi,r15
    0x2224047: mov    edx,eax
    0x2224049: call   r13
    0x222404c: mov    rax,QWORD PTR [r15]
    0x222404f: mov    rdi,r15
    0x2224052: call   QWORD PTR [rax+0x20]
    0x2224055: test   al,al
    0x2224057: je     2224081
    0x2224059: mov    rax,QWORD PTR [r15]
    0x222405c: xor    esi,esi
    0x222405e: mov    rdi,r15
    0x2224061: call   QWORD PTR [rax+0xf8]
    0x2224067: mov    rdi,r14
    0x222406a: mov    esi,eax
    0x222406c: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x2224071: test   rax,rax
    0x2224074: je     2224081
    0x2224076: mov    rdi,QWORD PTR [rbx]
    0x2224079: mov    rsi,rax
    0x222407c: call   1e07920 <GameCore::Definition::BoostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost*, GameCore::Definition::Resource const*)@plt>
    0x2224081: mov    rax,QWORD PTR [r15]
    0x2224084: mov    rdi,r15
    0x2224087: call   QWORD PTR [rax+0x38]
    0x222408a: add    rbx,0x8
    0x222408e: cmp    r12,rbx
    0x2224091: jne    2224030
    0x2224093: mov    rdi,r15
    0x2224096: pop    rbx
    0x2224097: pop    r12
    0x2224099: pop    r13
    0x222409b: pop    r14
    0x222409d: pop    r15
    0x222409f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22240a4: pop    rbx
    0x22240a5: pop    r12
    0x22240a7: pop    r13
    0x22240a9: pop    r14
    0x22240ab: pop    r15
    0x22240ad: ret
    0x22240ae: jmp    22240b2
    0x22240b0: jmp    22240b2
    0x22240b2: mov    rbx,rax
    0x22240b5: mov    rdi,r15
    0x22240b8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22240bd: mov    rdi,rbx
    0x22240c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2223fd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostTechnologyReferencePropertyBuilder>
// XP2 pending 0x22240d0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostTechnologyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x22240d0: push   r15
    0x22240d2: push   r14
    0x22240d4: push   r13
    0x22240d6: push   r12
    0x22240d8: push   rbx
    0x22240d9: mov    r14,rdx
    0x22240dc: mov    r12,rsi
    0x22240df: mov    rbx,rdi
    0x22240e2: mov    rax,QWORD PTR [rbx]
    0x22240e5: mov    r15,QWORD PTR [rax+0x18]
    0x22240e9: call   1f76110 <GameCore::Definition::BoostTechnologyReferencePropertyBuilder::GetPropertySql()@plt>
    0x22240ee: mov    edx,0xffffffff
    0x22240f3: mov    rdi,rbx
    0x22240f6: mov    rsi,rax
    0x22240f9: call   r15
    0x22240fc: mov    r15,rax
    0x22240ff: test   r15,r15
    0x2224102: je     22241a4
    0x2224108: mov    rdi,r12
    0x222410b: call   1ec4110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::begin()@plt>
    0x2224110: mov    rbx,rax
    0x2224113: mov    rdi,r12
    0x2224116: call   1fb2840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::end()@plt>
    0x222411b: mov    r12,rax
    0x222411e: cmp    rbx,r12
    0x2224121: je     2224193
    0x2224123: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2224130: mov    rax,QWORD PTR [r15]
    0x2224133: mov    r13,QWORD PTR [rax+0x68]
    0x2224137: mov    rdi,QWORD PTR [rbx]
    0x222413a: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x222413f: mov    esi,0x1
    0x2224144: mov    rdi,r15
    0x2224147: mov    edx,eax
    0x2224149: call   r13
    0x222414c: mov    rax,QWORD PTR [r15]
    0x222414f: mov    rdi,r15
    0x2224152: call   QWORD PTR [rax+0x20]
    0x2224155: test   al,al
    0x2224157: je     2224181
    0x2224159: mov    rax,QWORD PTR [r15]
    0x222415c: xor    esi,esi
    0x222415e: mov    rdi,r15
    0x2224161: call   QWORD PTR [rax+0xf8]
    0x2224167: mov    rdi,r14
    0x222416a: mov    esi,eax
    0x222416c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2224171: test   rax,rax
    0x2224174: je     2224181
    0x2224176: mov    rdi,QWORD PTR [rbx]
    0x2224179: mov    rsi,rax
    0x222417c: call   1ee8f10 <GameCore::Definition::BoostTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost*, GameCore::Definition::Technology const*)@plt>
    0x2224181: mov    rax,QWORD PTR [r15]
    0x2224184: mov    rdi,r15
    0x2224187: call   QWORD PTR [rax+0x38]
    0x222418a: add    rbx,0x8
    0x222418e: cmp    r12,rbx
    0x2224191: jne    2224130
    0x2224193: mov    rdi,r15
    0x2224196: pop    rbx
    0x2224197: pop    r12
    0x2224199: pop    r13
    0x222419b: pop    r14
    0x222419d: pop    r15
    0x222419f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22241a4: pop    rbx
    0x22241a5: pop    r12
    0x22241a7: pop    r13
    0x22241a9: pop    r14
    0x22241ab: pop    r15
    0x22241ad: ret
    0x22241ae: jmp    22241b2
    0x22241b0: jmp    22241b2
    0x22241b2: mov    rbx,rax
    0x22241b5: mov    rdi,r15
    0x22241b8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22241bd: mov    rdi,rbx
    0x22241c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22240d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostUnit1ReferencePropertyBuilder>
// XP2 pending 0x22241d0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostUnit1ReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x22241d0: push   r15
    0x22241d2: push   r14
    0x22241d4: push   r13
    0x22241d6: push   r12
    0x22241d8: push   rbx
    0x22241d9: mov    r14,rdx
    0x22241dc: mov    r12,rsi
    0x22241df: mov    rbx,rdi
    0x22241e2: mov    rax,QWORD PTR [rbx]
    0x22241e5: mov    r15,QWORD PTR [rax+0x18]
    0x22241e9: call   1f0ae70 <GameCore::Definition::BoostUnit1ReferencePropertyBuilder::GetPropertySql()@plt>
    0x22241ee: mov    edx,0xffffffff
    0x22241f3: mov    rdi,rbx
    0x22241f6: mov    rsi,rax
    0x22241f9: call   r15
    0x22241fc: mov    r15,rax
    0x22241ff: test   r15,r15
    0x2224202: je     22242a4
    0x2224208: mov    rdi,r12
    0x222420b: call   1ec4110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::begin()@plt>
    0x2224210: mov    rbx,rax
    0x2224213: mov    rdi,r12
    0x2224216: call   1fb2840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::end()@plt>
    0x222421b: mov    r12,rax
    0x222421e: cmp    rbx,r12
    0x2224221: je     2224293
    0x2224223: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2224230: mov    rax,QWORD PTR [r15]
    0x2224233: mov    r13,QWORD PTR [rax+0x68]
    0x2224237: mov    rdi,QWORD PTR [rbx]
    0x222423a: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x222423f: mov    esi,0x1
    0x2224244: mov    rdi,r15
    0x2224247: mov    edx,eax
    0x2224249: call   r13
    0x222424c: mov    rax,QWORD PTR [r15]
    0x222424f: mov    rdi,r15
    0x2224252: call   QWORD PTR [rax+0x20]
    0x2224255: test   al,al
    0x2224257: je     2224281
    0x2224259: mov    rax,QWORD PTR [r15]
    0x222425c: xor    esi,esi
    0x222425e: mov    rdi,r15
    0x2224261: call   QWORD PTR [rax+0xf8]
    0x2224267: mov    rdi,r14
    0x222426a: mov    esi,eax
    0x222426c: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2224271: test   rax,rax
    0x2224274: je     2224281
    0x2224276: mov    rdi,QWORD PTR [rbx]
    0x2224279: mov    rsi,rax
    0x222427c: call   1ef5820 <GameCore::Definition::BoostUnit1ReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost*, GameCore::Definition::Unit const*)@plt>
    0x2224281: mov    rax,QWORD PTR [r15]
    0x2224284: mov    rdi,r15
    0x2224287: call   QWORD PTR [rax+0x38]
    0x222428a: add    rbx,0x8
    0x222428e: cmp    r12,rbx
    0x2224291: jne    2224230
    0x2224293: mov    rdi,r15
    0x2224296: pop    rbx
    0x2224297: pop    r12
    0x2224299: pop    r13
    0x222429b: pop    r14
    0x222429d: pop    r15
    0x222429f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22242a4: pop    rbx
    0x22242a5: pop    r12
    0x22242a7: pop    r13
    0x22242a9: pop    r14
    0x22242ab: pop    r15
    0x22242ad: ret
    0x22242ae: jmp    22242b2
    0x22242b0: jmp    22242b2
    0x22242b2: mov    rbx,rax
    0x22242b5: mov    rdi,r15
    0x22242b8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22242bd: mov    rdi,rbx
    0x22242c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22241d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostUnit2ReferencePropertyBuilder>
// XP2 pending 0x22242d0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostUnit2ReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x22242d0: push   r15
    0x22242d2: push   r14
    0x22242d4: push   r13
    0x22242d6: push   r12
    0x22242d8: push   rbx
    0x22242d9: mov    r14,rdx
    0x22242dc: mov    r12,rsi
    0x22242df: mov    rbx,rdi
    0x22242e2: mov    rax,QWORD PTR [rbx]
    0x22242e5: mov    r15,QWORD PTR [rax+0x18]
    0x22242e9: call   1e2c8a0 <GameCore::Definition::BoostUnit2ReferencePropertyBuilder::GetPropertySql()@plt>
    0x22242ee: mov    edx,0xffffffff
    0x22242f3: mov    rdi,rbx
    0x22242f6: mov    rsi,rax
    0x22242f9: call   r15
    0x22242fc: mov    r15,rax
    0x22242ff: test   r15,r15
    0x2224302: je     22243a4
    0x2224308: mov    rdi,r12
    0x222430b: call   1ec4110 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::begin()@plt>
    0x2224310: mov    rbx,rax
    0x2224313: mov    rdi,r12
    0x2224316: call   1fb2840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::end()@plt>
    0x222431b: mov    r12,rax
    0x222431e: cmp    rbx,r12
    0x2224321: je     2224393
    0x2224323: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2224330: mov    rax,QWORD PTR [r15]
    0x2224333: mov    r13,QWORD PTR [rax+0x68]
    0x2224337: mov    rdi,QWORD PTR [rbx]
    0x222433a: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x222433f: mov    esi,0x1
    0x2224344: mov    rdi,r15
    0x2224347: mov    edx,eax
    0x2224349: call   r13
    0x222434c: mov    rax,QWORD PTR [r15]
    0x222434f: mov    rdi,r15
    0x2224352: call   QWORD PTR [rax+0x20]
    0x2224355: test   al,al
    0x2224357: je     2224381
    0x2224359: mov    rax,QWORD PTR [r15]
    0x222435c: xor    esi,esi
    0x222435e: mov    rdi,r15
    0x2224361: call   QWORD PTR [rax+0xf8]
    0x2224367: mov    rdi,r14
    0x222436a: mov    esi,eax
    0x222436c: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2224371: test   rax,rax
    0x2224374: je     2224381
    0x2224376: mov    rdi,QWORD PTR [rbx]
    0x2224379: mov    rsi,rax
    0x222437c: call   1f775a0 <GameCore::Definition::BoostUnit2ReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost*, GameCore::Definition::Unit const*)@plt>
    0x2224381: mov    rax,QWORD PTR [r15]
    0x2224384: mov    rdi,r15
    0x2224387: call   QWORD PTR [rax+0x38]
    0x222438a: add    rbx,0x8
    0x222438e: cmp    r12,rbx
    0x2224391: jne    2224330
    0x2224393: mov    rdi,r15
    0x2224396: pop    rbx
    0x2224397: pop    r12
    0x2224399: pop    r13
    0x222439b: pop    r14
    0x222439d: pop    r15
    0x222439f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22243a4: pop    rbx
    0x22243a5: pop    r12
    0x22243a7: pop    r13
    0x22243a9: pop    r14
    0x22243ab: pop    r15
    0x22243ad: ret
    0x22243ae: jmp    22243b2
    0x22243b0: jmp    22243b2
    0x22243b2: mov    rbx,rax
    0x22243b5: mov    rdi,r15
    0x22243b8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22243bd: mov    rdi,rbx
    0x22243c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22242d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentDistrictReferencePropertyBuilder>
// XP2 pending 0x2224c70
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2224c70: push   r15
    0x2224c72: push   r14
    0x2224c74: push   r13
    0x2224c76: push   r12
    0x2224c78: push   rbx
    0x2224c79: mov    r14,rdx
    0x2224c7c: mov    r12,rsi
    0x2224c7f: mov    rbx,rdi
    0x2224c82: mov    rax,QWORD PTR [rbx]
    0x2224c85: mov    r15,QWORD PTR [rax+0x18]
    0x2224c89: call   1e65690 <GameCore::Definition::BuildingAdjacentDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x2224c8e: mov    edx,0xffffffff
    0x2224c93: mov    rdi,rbx
    0x2224c96: mov    rsi,rax
    0x2224c99: call   r15
    0x2224c9c: mov    r15,rax
    0x2224c9f: test   r15,r15
    0x2224ca2: je     2224d44
    0x2224ca8: mov    rdi,r12
    0x2224cab: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2224cb0: mov    rbx,rax
    0x2224cb3: mov    rdi,r12
    0x2224cb6: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2224cbb: mov    r12,rax
    0x2224cbe: cmp    rbx,r12
    0x2224cc1: je     2224d33
    0x2224cc3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2224cd0: mov    rax,QWORD PTR [r15]
    0x2224cd3: mov    r13,QWORD PTR [rax+0x68]
    0x2224cd7: mov    rdi,QWORD PTR [rbx]
    0x2224cda: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2224cdf: mov    esi,0x1
    0x2224ce4: mov    rdi,r15
    0x2224ce7: mov    edx,eax
    0x2224ce9: call   r13
    0x2224cec: mov    rax,QWORD PTR [r15]
    0x2224cef: mov    rdi,r15
    0x2224cf2: call   QWORD PTR [rax+0x20]
    0x2224cf5: test   al,al
    0x2224cf7: je     2224d21
    0x2224cf9: mov    rax,QWORD PTR [r15]
    0x2224cfc: xor    esi,esi
    0x2224cfe: mov    rdi,r15
    0x2224d01: call   QWORD PTR [rax+0xf8]
    0x2224d07: mov    rdi,r14
    0x2224d0a: mov    esi,eax
    0x2224d0c: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x2224d11: test   rax,rax
    0x2224d14: je     2224d21
    0x2224d16: mov    rdi,QWORD PTR [rbx]
    0x2224d19: mov    rsi,rax
    0x2224d1c: call   1e21e20 <GameCore::Definition::BuildingAdjacentDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::District const*)@plt>
    0x2224d21: mov    rax,QWORD PTR [r15]
    0x2224d24: mov    rdi,r15
    0x2224d27: call   QWORD PTR [rax+0x38]
    0x2224d2a: add    rbx,0x8
    0x2224d2e: cmp    r12,rbx
    0x2224d31: jne    2224cd0
    0x2224d33: mov    rdi,r15
    0x2224d36: pop    rbx
    0x2224d37: pop    r12
    0x2224d39: pop    r13
    0x2224d3b: pop    r14
    0x2224d3d: pop    r15
    0x2224d3f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2224d44: pop    rbx
    0x2224d45: pop    r12
    0x2224d47: pop    r13
    0x2224d49: pop    r14
    0x2224d4b: pop    r15
    0x2224d4d: ret
    0x2224d4e: jmp    2224d52
    0x2224d50: jmp    2224d52
    0x2224d52: mov    rbx,rax
    0x2224d55: mov    rdi,r15
    0x2224d58: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2224d5d: mov    rdi,rbx
    0x2224d60: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2224c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentImprovementReferencePropertyBuilder>
// XP2 pending 0x2224d70
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentImprovementReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & referencedDefinitions) {
    /* XP2 assembly
    0x2224d70: push   r15
    0x2224d72: push   r14
    0x2224d74: push   r13
    0x2224d76: push   r12
    0x2224d78: push   rbx
    0x2224d79: mov    r14,rdx
    0x2224d7c: mov    r12,rsi
    0x2224d7f: mov    rbx,rdi
    0x2224d82: mov    rax,QWORD PTR [rbx]
    0x2224d85: mov    r15,QWORD PTR [rax+0x18]
    0x2224d89: call   1ea72b0 <GameCore::Definition::BuildingAdjacentImprovementReferencePropertyBuilder::GetPropertySql()@plt>
    0x2224d8e: mov    edx,0xffffffff
    0x2224d93: mov    rdi,rbx
    0x2224d96: mov    rsi,rax
    0x2224d99: call   r15
    0x2224d9c: mov    r15,rax
    0x2224d9f: test   r15,r15
    0x2224da2: je     2224e44
    0x2224da8: mov    rdi,r12
    0x2224dab: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2224db0: mov    rbx,rax
    0x2224db3: mov    rdi,r12
    0x2224db6: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2224dbb: mov    r12,rax
    0x2224dbe: cmp    rbx,r12
    0x2224dc1: je     2224e33
    0x2224dc3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2224dd0: mov    rax,QWORD PTR [r15]
    0x2224dd3: mov    r13,QWORD PTR [rax+0x68]
    0x2224dd7: mov    rdi,QWORD PTR [rbx]
    0x2224dda: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2224ddf: mov    esi,0x1
    0x2224de4: mov    rdi,r15
    0x2224de7: mov    edx,eax
    0x2224de9: call   r13
    0x2224dec: mov    rax,QWORD PTR [r15]
    0x2224def: mov    rdi,r15
    0x2224df2: call   QWORD PTR [rax+0x20]
    0x2224df5: test   al,al
    0x2224df7: je     2224e21
    0x2224df9: mov    rax,QWORD PTR [r15]
    0x2224dfc: xor    esi,esi
    0x2224dfe: mov    rdi,r15
    0x2224e01: call   QWORD PTR [rax+0xf8]
    0x2224e07: mov    rdi,r14
    0x2224e0a: mov    esi,eax
    0x2224e0c: call   1e8dd00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int) const@plt>
    0x2224e11: test   rax,rax
    0x2224e14: je     2224e21
    0x2224e16: mov    rdi,QWORD PTR [rbx]
    0x2224e19: mov    rsi,rax
    0x2224e1c: call   1e51fb0 <GameCore::Definition::BuildingAdjacentImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::Improvement const*)@plt>
    0x2224e21: mov    rax,QWORD PTR [r15]
    0x2224e24: mov    rdi,r15
    0x2224e27: call   QWORD PTR [rax+0x38]
    0x2224e2a: add    rbx,0x8
    0x2224e2e: cmp    r12,rbx
    0x2224e31: jne    2224dd0
    0x2224e33: mov    rdi,r15
    0x2224e36: pop    rbx
    0x2224e37: pop    r12
    0x2224e39: pop    r13
    0x2224e3b: pop    r14
    0x2224e3d: pop    r15
    0x2224e3f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2224e44: pop    rbx
    0x2224e45: pop    r12
    0x2224e47: pop    r13
    0x2224e49: pop    r14
    0x2224e4b: pop    r15
    0x2224e4d: ret
    0x2224e4e: jmp    2224e52
    0x2224e50: jmp    2224e52
    0x2224e52: mov    rbx,rax
    0x2224e55: mov    rdi,r15
    0x2224e58: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2224e5d: mov    rdi,rbx
    0x2224e60: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2224d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentResourceReferencePropertyBuilder>
// XP2 pending 0x2224e70
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x2224e70: push   r15
    0x2224e72: push   r14
    0x2224e74: push   r13
    0x2224e76: push   r12
    0x2224e78: push   rbx
    0x2224e79: mov    r14,rdx
    0x2224e7c: mov    r12,rsi
    0x2224e7f: mov    rbx,rdi
    0x2224e82: mov    rax,QWORD PTR [rbx]
    0x2224e85: mov    r15,QWORD PTR [rax+0x18]
    0x2224e89: call   1eabb50 <GameCore::Definition::BuildingAdjacentResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x2224e8e: mov    edx,0xffffffff
    0x2224e93: mov    rdi,rbx
    0x2224e96: mov    rsi,rax
    0x2224e99: call   r15
    0x2224e9c: mov    r15,rax
    0x2224e9f: test   r15,r15
    0x2224ea2: je     2224f44
    0x2224ea8: mov    rdi,r12
    0x2224eab: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2224eb0: mov    rbx,rax
    0x2224eb3: mov    rdi,r12
    0x2224eb6: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2224ebb: mov    r12,rax
    0x2224ebe: cmp    rbx,r12
    0x2224ec1: je     2224f33
    0x2224ec3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2224ed0: mov    rax,QWORD PTR [r15]
    0x2224ed3: mov    r13,QWORD PTR [rax+0x68]
    0x2224ed7: mov    rdi,QWORD PTR [rbx]
    0x2224eda: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2224edf: mov    esi,0x1
    0x2224ee4: mov    rdi,r15
    0x2224ee7: mov    edx,eax
    0x2224ee9: call   r13
    0x2224eec: mov    rax,QWORD PTR [r15]
    0x2224eef: mov    rdi,r15
    0x2224ef2: call   QWORD PTR [rax+0x20]
    0x2224ef5: test   al,al
    0x2224ef7: je     2224f21
    0x2224ef9: mov    rax,QWORD PTR [r15]
    0x2224efc: xor    esi,esi
    0x2224efe: mov    rdi,r15
    0x2224f01: call   QWORD PTR [rax+0xf8]
    0x2224f07: mov    rdi,r14
    0x2224f0a: mov    esi,eax
    0x2224f0c: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x2224f11: test   rax,rax
    0x2224f14: je     2224f21
    0x2224f16: mov    rdi,QWORD PTR [rbx]
    0x2224f19: mov    rsi,rax
    0x2224f1c: call   1f5ba80 <GameCore::Definition::BuildingAdjacentResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::Resource const*)@plt>
    0x2224f21: mov    rax,QWORD PTR [r15]
    0x2224f24: mov    rdi,r15
    0x2224f27: call   QWORD PTR [rax+0x38]
    0x2224f2a: add    rbx,0x8
    0x2224f2e: cmp    r12,rbx
    0x2224f31: jne    2224ed0
    0x2224f33: mov    rdi,r15
    0x2224f36: pop    rbx
    0x2224f37: pop    r12
    0x2224f39: pop    r13
    0x2224f3b: pop    r14
    0x2224f3d: pop    r15
    0x2224f3f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2224f44: pop    rbx
    0x2224f45: pop    r12
    0x2224f47: pop    r13
    0x2224f49: pop    r14
    0x2224f4b: pop    r15
    0x2224f4d: ret
    0x2224f4e: jmp    2224f52
    0x2224f50: jmp    2224f52
    0x2224f52: mov    rbx,rax
    0x2224f55: mov    rdi,r15
    0x2224f58: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2224f5d: mov    rdi,rbx
    0x2224f60: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2224e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder>
// XP2 pending 0x22250a0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x22250a0: push   r15
    0x22250a2: push   r14
    0x22250a4: push   r13
    0x22250a6: push   r12
    0x22250a8: push   rbx
    0x22250a9: mov    r14,rdx
    0x22250ac: mov    r12,rsi
    0x22250af: mov    rbx,rdi
    0x22250b2: mov    rax,QWORD PTR [rbx]
    0x22250b5: mov    r15,QWORD PTR [rax+0x18]
    0x22250b9: call   1e5bb80 <GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder::GetPropertySql()@plt>
    0x22250be: mov    edx,0xffffffff
    0x22250c3: mov    rdi,rbx
    0x22250c6: mov    rsi,rax
    0x22250c9: call   r15
    0x22250cc: mov    r15,rax
    0x22250cf: test   r15,r15
    0x22250d2: je     2225174
    0x22250d8: mov    rdi,r12
    0x22250db: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x22250e0: mov    rbx,rax
    0x22250e3: mov    rdi,r12
    0x22250e6: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x22250eb: mov    r12,rax
    0x22250ee: cmp    rbx,r12
    0x22250f1: je     2225163
    0x22250f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2225100: mov    rax,QWORD PTR [r15]
    0x2225103: mov    r13,QWORD PTR [rax+0x68]
    0x2225107: mov    rdi,QWORD PTR [rbx]
    0x222510a: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x222510f: mov    esi,0x1
    0x2225114: mov    rdi,r15
    0x2225117: mov    edx,eax
    0x2225119: call   r13
    0x222511c: mov    rax,QWORD PTR [r15]
    0x222511f: mov    rdi,r15
    0x2225122: call   QWORD PTR [rax+0x20]
    0x2225125: test   al,al
    0x2225127: je     2225151
    0x2225129: mov    rax,QWORD PTR [r15]
    0x222512c: xor    esi,esi
    0x222512e: mov    rdi,r15
    0x2225131: call   QWORD PTR [rax+0xf8]
    0x2225137: mov    rdi,r14
    0x222513a: mov    esi,eax
    0x222513c: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x2225141: test   rax,rax
    0x2225144: je     2225151
    0x2225146: mov    rdi,QWORD PTR [rbx]
    0x2225149: mov    rsi,rax
    0x222514c: call   1e85a30 <GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::Terrain const*)@plt>
    0x2225151: mov    rax,QWORD PTR [r15]
    0x2225154: mov    rdi,r15
    0x2225157: call   QWORD PTR [rax+0x38]
    0x222515a: add    rbx,0x8
    0x222515e: cmp    r12,rbx
    0x2225161: jne    2225100
    0x2225163: mov    rdi,r15
    0x2225166: pop    rbx
    0x2225167: pop    r12
    0x2225169: pop    r13
    0x222516b: pop    r14
    0x222516d: pop    r15
    0x222516f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225174: pop    rbx
    0x2225175: pop    r12
    0x2225177: pop    r13
    0x2225179: pop    r14
    0x222517b: pop    r15
    0x222517d: ret
    0x222517e: jmp    2225182
    0x2225180: jmp    2225182
    0x2225182: mov    rbx,rax
    0x2225185: mov    rdi,r15
    0x2225188: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222518d: mov    rdi,rbx
    0x2225190: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22250a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingConditionBuildingReferencePropertyBuilder>
// XP2 pending 0x22268d0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingConditionBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x22268d0: push   r15
    0x22268d2: push   r14
    0x22268d4: push   r13
    0x22268d6: push   r12
    0x22268d8: push   rbx
    0x22268d9: mov    r14,rdx
    0x22268dc: mov    r12,rsi
    0x22268df: mov    rbx,rdi
    0x22268e2: mov    rax,QWORD PTR [rbx]
    0x22268e5: mov    r15,QWORD PTR [rax+0x18]
    0x22268e9: call   1e07ab0 <GameCore::Definition::BuildingConditionBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x22268ee: mov    edx,0xffffffff
    0x22268f3: mov    rdi,rbx
    0x22268f6: mov    rsi,rax
    0x22268f9: call   r15
    0x22268fc: mov    r15,rax
    0x22268ff: test   r15,r15
    0x2226902: je     22269a4
    0x2226908: mov    rdi,r12
    0x222690b: call   1e02be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::begin()@plt>
    0x2226910: mov    rbx,rax
    0x2226913: mov    rdi,r12
    0x2226916: call   1f7e960 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::end()@plt>
    0x222691b: mov    r12,rax
    0x222691e: cmp    rbx,r12
    0x2226921: je     2226993
    0x2226923: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2226930: mov    rax,QWORD PTR [r15]
    0x2226933: mov    r13,QWORD PTR [rax+0x68]
    0x2226937: mov    rdi,QWORD PTR [rbx]
    0x222693a: call   1f34b40 <GameCore::Definition::BuildingCondition::GetDatabaseRowId() const@plt>
    0x222693f: mov    esi,0x1
    0x2226944: mov    rdi,r15
    0x2226947: mov    edx,eax
    0x2226949: call   r13
    0x222694c: mov    rax,QWORD PTR [r15]
    0x222694f: mov    rdi,r15
    0x2226952: call   QWORD PTR [rax+0x20]
    0x2226955: test   al,al
    0x2226957: je     2226981
    0x2226959: mov    rax,QWORD PTR [r15]
    0x222695c: xor    esi,esi
    0x222695e: mov    rdi,r15
    0x2226961: call   QWORD PTR [rax+0xf8]
    0x2226967: mov    rdi,r14
    0x222696a: mov    esi,eax
    0x222696c: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2226971: test   rax,rax
    0x2226974: je     2226981
    0x2226976: mov    rdi,QWORD PTR [rbx]
    0x2226979: mov    rsi,rax
    0x222697c: call   1f2d290 <GameCore::Definition::BuildingConditionBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingCondition*, GameCore::Definition::Building const*)@plt>
    0x2226981: mov    rax,QWORD PTR [r15]
    0x2226984: mov    rdi,r15
    0x2226987: call   QWORD PTR [rax+0x38]
    0x222698a: add    rbx,0x8
    0x222698e: cmp    r12,rbx
    0x2226991: jne    2226930
    0x2226993: mov    rdi,r15
    0x2226996: pop    rbx
    0x2226997: pop    r12
    0x2226999: pop    r13
    0x222699b: pop    r14
    0x222699d: pop    r15
    0x222699f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22269a4: pop    rbx
    0x22269a5: pop    r12
    0x22269a7: pop    r13
    0x22269a9: pop    r14
    0x22269ab: pop    r15
    0x22269ad: ret
    0x22269ae: jmp    22269b2
    0x22269b0: jmp    22269b2
    0x22269b2: mov    rbx,rax
    0x22269b5: mov    rdi,r15
    0x22269b8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22269bd: mov    rdi,rbx
    0x22269c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22268d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqBuildingReferencePropertyBuilder>
// XP2 pending 0x2226a40
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2226a40: push   r15
    0x2226a42: push   r14
    0x2226a44: push   r13
    0x2226a46: push   r12
    0x2226a48: push   rbx
    0x2226a49: mov    r14,rdx
    0x2226a4c: mov    r12,rsi
    0x2226a4f: mov    rbx,rdi
    0x2226a52: mov    rax,QWORD PTR [rbx]
    0x2226a55: mov    r15,QWORD PTR [rax+0x18]
    0x2226a59: call   1f41cf0 <GameCore::Definition::BuildingPrereqBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x2226a5e: mov    edx,0xffffffff
    0x2226a63: mov    rdi,rbx
    0x2226a66: mov    rsi,rax
    0x2226a69: call   r15
    0x2226a6c: mov    r15,rax
    0x2226a6f: test   r15,r15
    0x2226a72: je     2226b14
    0x2226a78: mov    rdi,r12
    0x2226a7b: call   1ecf2f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::begin()@plt>
    0x2226a80: mov    rbx,rax
    0x2226a83: mov    rdi,r12
    0x2226a86: call   1f2a550 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::end()@plt>
    0x2226a8b: mov    r12,rax
    0x2226a8e: cmp    rbx,r12
    0x2226a91: je     2226b03
    0x2226a93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2226aa0: mov    rax,QWORD PTR [r15]
    0x2226aa3: mov    r13,QWORD PTR [rax+0x68]
    0x2226aa7: mov    rdi,QWORD PTR [rbx]
    0x2226aaa: call   1fa7ae0 <GameCore::Definition::BuildingPrereq::GetDatabaseRowId() const@plt>
    0x2226aaf: mov    esi,0x1
    0x2226ab4: mov    rdi,r15
    0x2226ab7: mov    edx,eax
    0x2226ab9: call   r13
    0x2226abc: mov    rax,QWORD PTR [r15]
    0x2226abf: mov    rdi,r15
    0x2226ac2: call   QWORD PTR [rax+0x20]
    0x2226ac5: test   al,al
    0x2226ac7: je     2226af1
    0x2226ac9: mov    rax,QWORD PTR [r15]
    0x2226acc: xor    esi,esi
    0x2226ace: mov    rdi,r15
    0x2226ad1: call   QWORD PTR [rax+0xf8]
    0x2226ad7: mov    rdi,r14
    0x2226ada: mov    esi,eax
    0x2226adc: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2226ae1: test   rax,rax
    0x2226ae4: je     2226af1
    0x2226ae6: mov    rdi,QWORD PTR [rbx]
    0x2226ae9: mov    rsi,rax
    0x2226aec: call   1e66070 <GameCore::Definition::BuildingPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingPrereq*, GameCore::Definition::Building const*)@plt>
    0x2226af1: mov    rax,QWORD PTR [r15]
    0x2226af4: mov    rdi,r15
    0x2226af7: call   QWORD PTR [rax+0x38]
    0x2226afa: add    rbx,0x8
    0x2226afe: cmp    r12,rbx
    0x2226b01: jne    2226aa0
    0x2226b03: mov    rdi,r15
    0x2226b06: pop    rbx
    0x2226b07: pop    r12
    0x2226b09: pop    r13
    0x2226b0b: pop    r14
    0x2226b0d: pop    r15
    0x2226b0f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226b14: pop    rbx
    0x2226b15: pop    r12
    0x2226b17: pop    r13
    0x2226b19: pop    r14
    0x2226b1b: pop    r15
    0x2226b1d: ret
    0x2226b1e: jmp    2226b22
    0x2226b20: jmp    2226b22
    0x2226b22: mov    rbx,rax
    0x2226b25: mov    rdi,r15
    0x2226b28: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226b2d: mov    rdi,rbx
    0x2226b30: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x2225790
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x2225790: push   r15
    0x2225792: push   r14
    0x2225794: push   r13
    0x2225796: push   r12
    0x2225798: push   rbx
    0x2225799: mov    r14,rdx
    0x222579c: mov    r12,rsi
    0x222579f: mov    rbx,rdi
    0x22257a2: mov    rax,QWORD PTR [rbx]
    0x22257a5: mov    r15,QWORD PTR [rax+0x18]
    0x22257a9: call   1ee9ae0 <GameCore::Definition::BuildingPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x22257ae: mov    edx,0xffffffff
    0x22257b3: mov    rdi,rbx
    0x22257b6: mov    rsi,rax
    0x22257b9: call   r15
    0x22257bc: mov    r15,rax
    0x22257bf: test   r15,r15
    0x22257c2: je     2225864
    0x22257c8: mov    rdi,r12
    0x22257cb: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x22257d0: mov    rbx,rax
    0x22257d3: mov    rdi,r12
    0x22257d6: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x22257db: mov    r12,rax
    0x22257de: cmp    rbx,r12
    0x22257e1: je     2225853
    0x22257e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22257f0: mov    rax,QWORD PTR [r15]
    0x22257f3: mov    r13,QWORD PTR [rax+0x68]
    0x22257f7: mov    rdi,QWORD PTR [rbx]
    0x22257fa: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x22257ff: mov    esi,0x1
    0x2225804: mov    rdi,r15
    0x2225807: mov    edx,eax
    0x2225809: call   r13
    0x222580c: mov    rax,QWORD PTR [r15]
    0x222580f: mov    rdi,r15
    0x2225812: call   QWORD PTR [rax+0x20]
    0x2225815: test   al,al
    0x2225817: je     2225841
    0x2225819: mov    rax,QWORD PTR [r15]
    0x222581c: xor    esi,esi
    0x222581e: mov    rdi,r15
    0x2225821: call   QWORD PTR [rax+0xf8]
    0x2225827: mov    rdi,r14
    0x222582a: mov    esi,eax
    0x222582c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2225831: test   rax,rax
    0x2225834: je     2225841
    0x2225836: mov    rdi,QWORD PTR [rbx]
    0x2225839: mov    rsi,rax
    0x222583c: call   1e49c00 <GameCore::Definition::BuildingPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::Civic const*)@plt>
    0x2225841: mov    rax,QWORD PTR [r15]
    0x2225844: mov    rdi,r15
    0x2225847: call   QWORD PTR [rax+0x38]
    0x222584a: add    rbx,0x8
    0x222584e: cmp    r12,rbx
    0x2225851: jne    22257f0
    0x2225853: mov    rdi,r15
    0x2225856: pop    rbx
    0x2225857: pop    r12
    0x2225859: pop    r13
    0x222585b: pop    r14
    0x222585d: pop    r15
    0x222585f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225864: pop    rbx
    0x2225865: pop    r12
    0x2225867: pop    r13
    0x2225869: pop    r14
    0x222586b: pop    r15
    0x222586d: ret
    0x222586e: jmp    2225872
    0x2225870: jmp    2225872
    0x2225872: mov    rbx,rax
    0x2225875: mov    rdi,r15
    0x2225878: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222587d: mov    rdi,rbx
    0x2225880: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2225790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqDistrictReferencePropertyBuilder>
// XP2 pending 0x2225890
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2225890: push   r15
    0x2225892: push   r14
    0x2225894: push   r13
    0x2225896: push   r12
    0x2225898: push   rbx
    0x2225899: mov    r14,rdx
    0x222589c: mov    r12,rsi
    0x222589f: mov    rbx,rdi
    0x22258a2: mov    rax,QWORD PTR [rbx]
    0x22258a5: mov    r15,QWORD PTR [rax+0x18]
    0x22258a9: call   1e27190 <GameCore::Definition::BuildingPrereqDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x22258ae: mov    edx,0xffffffff
    0x22258b3: mov    rdi,rbx
    0x22258b6: mov    rsi,rax
    0x22258b9: call   r15
    0x22258bc: mov    r15,rax
    0x22258bf: test   r15,r15
    0x22258c2: je     2225964
    0x22258c8: mov    rdi,r12
    0x22258cb: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x22258d0: mov    rbx,rax
    0x22258d3: mov    rdi,r12
    0x22258d6: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x22258db: mov    r12,rax
    0x22258de: cmp    rbx,r12
    0x22258e1: je     2225953
    0x22258e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22258f0: mov    rax,QWORD PTR [r15]
    0x22258f3: mov    r13,QWORD PTR [rax+0x68]
    0x22258f7: mov    rdi,QWORD PTR [rbx]
    0x22258fa: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x22258ff: mov    esi,0x1
    0x2225904: mov    rdi,r15
    0x2225907: mov    edx,eax
    0x2225909: call   r13
    0x222590c: mov    rax,QWORD PTR [r15]
    0x222590f: mov    rdi,r15
    0x2225912: call   QWORD PTR [rax+0x20]
    0x2225915: test   al,al
    0x2225917: je     2225941
    0x2225919: mov    rax,QWORD PTR [r15]
    0x222591c: xor    esi,esi
    0x222591e: mov    rdi,r15
    0x2225921: call   QWORD PTR [rax+0xf8]
    0x2225927: mov    rdi,r14
    0x222592a: mov    esi,eax
    0x222592c: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x2225931: test   rax,rax
    0x2225934: je     2225941
    0x2225936: mov    rdi,QWORD PTR [rbx]
    0x2225939: mov    rsi,rax
    0x222593c: call   1eabb70 <GameCore::Definition::BuildingPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::District const*)@plt>
    0x2225941: mov    rax,QWORD PTR [r15]
    0x2225944: mov    rdi,r15
    0x2225947: call   QWORD PTR [rax+0x38]
    0x222594a: add    rbx,0x8
    0x222594e: cmp    r12,rbx
    0x2225951: jne    22258f0
    0x2225953: mov    rdi,r15
    0x2225956: pop    rbx
    0x2225957: pop    r12
    0x2225959: pop    r13
    0x222595b: pop    r14
    0x222595d: pop    r15
    0x222595f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225964: pop    rbx
    0x2225965: pop    r12
    0x2225967: pop    r13
    0x2225969: pop    r14
    0x222596b: pop    r15
    0x222596d: ret
    0x222596e: jmp    2225972
    0x2225970: jmp    2225972
    0x2225972: mov    rbx,rax
    0x2225975: mov    rdi,r15
    0x2225978: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222597d: mov    rdi,rbx
    0x2225980: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2225890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqPrereqBuildingReferencePropertyBuilder>
// XP2 pending 0x2226b40
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqPrereqBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2226b40: push   r15
    0x2226b42: push   r14
    0x2226b44: push   r13
    0x2226b46: push   r12
    0x2226b48: push   rbx
    0x2226b49: mov    r14,rdx
    0x2226b4c: mov    r12,rsi
    0x2226b4f: mov    rbx,rdi
    0x2226b52: mov    rax,QWORD PTR [rbx]
    0x2226b55: mov    r15,QWORD PTR [rax+0x18]
    0x2226b59: call   1e1bf60 <GameCore::Definition::BuildingPrereqPrereqBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x2226b5e: mov    edx,0xffffffff
    0x2226b63: mov    rdi,rbx
    0x2226b66: mov    rsi,rax
    0x2226b69: call   r15
    0x2226b6c: mov    r15,rax
    0x2226b6f: test   r15,r15
    0x2226b72: je     2226c14
    0x2226b78: mov    rdi,r12
    0x2226b7b: call   1ecf2f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::begin()@plt>
    0x2226b80: mov    rbx,rax
    0x2226b83: mov    rdi,r12
    0x2226b86: call   1f2a550 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::end()@plt>
    0x2226b8b: mov    r12,rax
    0x2226b8e: cmp    rbx,r12
    0x2226b91: je     2226c03
    0x2226b93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2226ba0: mov    rax,QWORD PTR [r15]
    0x2226ba3: mov    r13,QWORD PTR [rax+0x68]
    0x2226ba7: mov    rdi,QWORD PTR [rbx]
    0x2226baa: call   1fa7ae0 <GameCore::Definition::BuildingPrereq::GetDatabaseRowId() const@plt>
    0x2226baf: mov    esi,0x1
    0x2226bb4: mov    rdi,r15
    0x2226bb7: mov    edx,eax
    0x2226bb9: call   r13
    0x2226bbc: mov    rax,QWORD PTR [r15]
    0x2226bbf: mov    rdi,r15
    0x2226bc2: call   QWORD PTR [rax+0x20]
    0x2226bc5: test   al,al
    0x2226bc7: je     2226bf1
    0x2226bc9: mov    rax,QWORD PTR [r15]
    0x2226bcc: xor    esi,esi
    0x2226bce: mov    rdi,r15
    0x2226bd1: call   QWORD PTR [rax+0xf8]
    0x2226bd7: mov    rdi,r14
    0x2226bda: mov    esi,eax
    0x2226bdc: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2226be1: test   rax,rax
    0x2226be4: je     2226bf1
    0x2226be6: mov    rdi,QWORD PTR [rbx]
    0x2226be9: mov    rsi,rax
    0x2226bec: call   1eff720 <GameCore::Definition::BuildingPrereqPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingPrereq*, GameCore::Definition::Building const*)@plt>
    0x2226bf1: mov    rax,QWORD PTR [r15]
    0x2226bf4: mov    rdi,r15
    0x2226bf7: call   QWORD PTR [rax+0x38]
    0x2226bfa: add    rbx,0x8
    0x2226bfe: cmp    r12,rbx
    0x2226c01: jne    2226ba0
    0x2226c03: mov    rdi,r15
    0x2226c06: pop    rbx
    0x2226c07: pop    r12
    0x2226c09: pop    r13
    0x2226c0b: pop    r14
    0x2226c0d: pop    r15
    0x2226c0f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226c14: pop    rbx
    0x2226c15: pop    r12
    0x2226c17: pop    r13
    0x2226c19: pop    r14
    0x2226c1b: pop    r15
    0x2226c1d: ret
    0x2226c1e: jmp    2226c22
    0x2226c20: jmp    2226c22
    0x2226c22: mov    rbx,rax
    0x2226c25: mov    rdi,r15
    0x2226c28: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226c2d: mov    rdi,rbx
    0x2226c30: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqTechReferencePropertyBuilder>
// XP2 pending 0x2225990
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x2225990: push   r15
    0x2225992: push   r14
    0x2225994: push   r13
    0x2225996: push   r12
    0x2225998: push   rbx
    0x2225999: mov    r14,rdx
    0x222599c: mov    r12,rsi
    0x222599f: mov    rbx,rdi
    0x22259a2: mov    rax,QWORD PTR [rbx]
    0x22259a5: mov    r15,QWORD PTR [rax+0x18]
    0x22259a9: call   1f977d0 <GameCore::Definition::BuildingPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x22259ae: mov    edx,0xffffffff
    0x22259b3: mov    rdi,rbx
    0x22259b6: mov    rsi,rax
    0x22259b9: call   r15
    0x22259bc: mov    r15,rax
    0x22259bf: test   r15,r15
    0x22259c2: je     2225a64
    0x22259c8: mov    rdi,r12
    0x22259cb: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x22259d0: mov    rbx,rax
    0x22259d3: mov    rdi,r12
    0x22259d6: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x22259db: mov    r12,rax
    0x22259de: cmp    rbx,r12
    0x22259e1: je     2225a53
    0x22259e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22259f0: mov    rax,QWORD PTR [r15]
    0x22259f3: mov    r13,QWORD PTR [rax+0x68]
    0x22259f7: mov    rdi,QWORD PTR [rbx]
    0x22259fa: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x22259ff: mov    esi,0x1
    0x2225a04: mov    rdi,r15
    0x2225a07: mov    edx,eax
    0x2225a09: call   r13
    0x2225a0c: mov    rax,QWORD PTR [r15]
    0x2225a0f: mov    rdi,r15
    0x2225a12: call   QWORD PTR [rax+0x20]
    0x2225a15: test   al,al
    0x2225a17: je     2225a41
    0x2225a19: mov    rax,QWORD PTR [r15]
    0x2225a1c: xor    esi,esi
    0x2225a1e: mov    rdi,r15
    0x2225a21: call   QWORD PTR [rax+0xf8]
    0x2225a27: mov    rdi,r14
    0x2225a2a: mov    esi,eax
    0x2225a2c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2225a31: test   rax,rax
    0x2225a34: je     2225a41
    0x2225a36: mov    rdi,QWORD PTR [rbx]
    0x2225a39: mov    rsi,rax
    0x2225a3c: call   1fb0410 <GameCore::Definition::BuildingPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::Technology const*)@plt>
    0x2225a41: mov    rax,QWORD PTR [r15]
    0x2225a44: mov    rdi,r15
    0x2225a47: call   QWORD PTR [rax+0x38]
    0x2225a4a: add    rbx,0x8
    0x2225a4e: cmp    r12,rbx
    0x2225a51: jne    22259f0
    0x2225a53: mov    rdi,r15
    0x2225a56: pop    rbx
    0x2225a57: pop    r12
    0x2225a59: pop    r13
    0x2225a5b: pop    r14
    0x2225a5d: pop    r15
    0x2225a5f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225a64: pop    rbx
    0x2225a65: pop    r12
    0x2225a67: pop    r13
    0x2225a69: pop    r14
    0x2225a6b: pop    r15
    0x2225a6d: ret
    0x2225a6e: jmp    2225a72
    0x2225a70: jmp    2225a72
    0x2225a72: mov    rbx,rax
    0x2225a75: mov    rdi,r15
    0x2225a78: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225a7d: mov    rdi,rbx
    0x2225a80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2225990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPurchaseYieldReferencePropertyBuilder>
// XP2 pending 0x2225a90
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPurchaseYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2225a90: push   r15
    0x2225a92: push   r14
    0x2225a94: push   r13
    0x2225a96: push   r12
    0x2225a98: push   rbx
    0x2225a99: mov    r14,rdx
    0x2225a9c: mov    r12,rsi
    0x2225a9f: mov    rbx,rdi
    0x2225aa2: mov    rax,QWORD PTR [rbx]
    0x2225aa5: mov    r15,QWORD PTR [rax+0x18]
    0x2225aa9: call   1f426e0 <GameCore::Definition::BuildingPurchaseYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x2225aae: mov    edx,0xffffffff
    0x2225ab3: mov    rdi,rbx
    0x2225ab6: mov    rsi,rax
    0x2225ab9: call   r15
    0x2225abc: mov    r15,rax
    0x2225abf: test   r15,r15
    0x2225ac2: je     2225b64
    0x2225ac8: mov    rdi,r12
    0x2225acb: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2225ad0: mov    rbx,rax
    0x2225ad3: mov    rdi,r12
    0x2225ad6: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2225adb: mov    r12,rax
    0x2225ade: cmp    rbx,r12
    0x2225ae1: je     2225b53
    0x2225ae3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2225af0: mov    rax,QWORD PTR [r15]
    0x2225af3: mov    r13,QWORD PTR [rax+0x68]
    0x2225af7: mov    rdi,QWORD PTR [rbx]
    0x2225afa: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2225aff: mov    esi,0x1
    0x2225b04: mov    rdi,r15
    0x2225b07: mov    edx,eax
    0x2225b09: call   r13
    0x2225b0c: mov    rax,QWORD PTR [r15]
    0x2225b0f: mov    rdi,r15
    0x2225b12: call   QWORD PTR [rax+0x20]
    0x2225b15: test   al,al
    0x2225b17: je     2225b41
    0x2225b19: mov    rax,QWORD PTR [r15]
    0x2225b1c: xor    esi,esi
    0x2225b1e: mov    rdi,r15
    0x2225b21: call   QWORD PTR [rax+0xf8]
    0x2225b27: mov    rdi,r14
    0x2225b2a: mov    esi,eax
    0x2225b2c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2225b31: test   rax,rax
    0x2225b34: je     2225b41
    0x2225b36: mov    rdi,QWORD PTR [rbx]
    0x2225b39: mov    rsi,rax
    0x2225b3c: call   1f2c0d0 <GameCore::Definition::BuildingPurchaseYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::Yield const*)@plt>
    0x2225b41: mov    rax,QWORD PTR [r15]
    0x2225b44: mov    rdi,r15
    0x2225b47: call   QWORD PTR [rax+0x38]
    0x2225b4a: add    rbx,0x8
    0x2225b4e: cmp    r12,rbx
    0x2225b51: jne    2225af0
    0x2225b53: mov    rdi,r15
    0x2225b56: pop    rbx
    0x2225b57: pop    r12
    0x2225b59: pop    r13
    0x2225b5b: pop    r14
    0x2225b5d: pop    r15
    0x2225b5f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225b64: pop    rbx
    0x2225b65: pop    r12
    0x2225b67: pop    r13
    0x2225b69: pop    r14
    0x2225b6b: pop    r15
    0x2225b6d: ret
    0x2225b6e: jmp    2225b72
    0x2225b70: jmp    2225b72
    0x2225b72: mov    rbx,rax
    0x2225b75: mov    rdi,r15
    0x2225b78: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225b7d: mov    rdi,rbx
    0x2225b80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2225a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingReplaceBaseBuildingReferencePropertyBuilder>
// XP2 pending 0x2226cb0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingReplaceBaseBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2226cb0: push   r15
    0x2226cb2: push   r14
    0x2226cb4: push   r13
    0x2226cb6: push   r12
    0x2226cb8: push   rbx
    0x2226cb9: mov    r14,rdx
    0x2226cbc: mov    r12,rsi
    0x2226cbf: mov    rbx,rdi
    0x2226cc2: mov    rax,QWORD PTR [rbx]
    0x2226cc5: mov    r15,QWORD PTR [rax+0x18]
    0x2226cc9: call   1f62000 <GameCore::Definition::BuildingReplaceBaseBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x2226cce: mov    edx,0xffffffff
    0x2226cd3: mov    rdi,rbx
    0x2226cd6: mov    rsi,rax
    0x2226cd9: call   r15
    0x2226cdc: mov    r15,rax
    0x2226cdf: test   r15,r15
    0x2226ce2: je     2226d84
    0x2226ce8: mov    rdi,r12
    0x2226ceb: call   1f02720 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::begin()@plt>
    0x2226cf0: mov    rbx,rax
    0x2226cf3: mov    rdi,r12
    0x2226cf6: call   1f96b80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::end()@plt>
    0x2226cfb: mov    r12,rax
    0x2226cfe: cmp    rbx,r12
    0x2226d01: je     2226d73
    0x2226d03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2226d10: mov    rax,QWORD PTR [r15]
    0x2226d13: mov    r13,QWORD PTR [rax+0x68]
    0x2226d17: mov    rdi,QWORD PTR [rbx]
    0x2226d1a: call   1f06420 <GameCore::Definition::BuildingReplace::GetDatabaseRowId() const@plt>
    0x2226d1f: mov    esi,0x1
    0x2226d24: mov    rdi,r15
    0x2226d27: mov    edx,eax
    0x2226d29: call   r13
    0x2226d2c: mov    rax,QWORD PTR [r15]
    0x2226d2f: mov    rdi,r15
    0x2226d32: call   QWORD PTR [rax+0x20]
    0x2226d35: test   al,al
    0x2226d37: je     2226d61
    0x2226d39: mov    rax,QWORD PTR [r15]
    0x2226d3c: xor    esi,esi
    0x2226d3e: mov    rdi,r15
    0x2226d41: call   QWORD PTR [rax+0xf8]
    0x2226d47: mov    rdi,r14
    0x2226d4a: mov    esi,eax
    0x2226d4c: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2226d51: test   rax,rax
    0x2226d54: je     2226d61
    0x2226d56: mov    rdi,QWORD PTR [rbx]
    0x2226d59: mov    rsi,rax
    0x2226d5c: call   1e6d300 <GameCore::Definition::BuildingReplaceBaseBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingReplace*, GameCore::Definition::Building const*)@plt>
    0x2226d61: mov    rax,QWORD PTR [r15]
    0x2226d64: mov    rdi,r15
    0x2226d67: call   QWORD PTR [rax+0x38]
    0x2226d6a: add    rbx,0x8
    0x2226d6e: cmp    r12,rbx
    0x2226d71: jne    2226d10
    0x2226d73: mov    rdi,r15
    0x2226d76: pop    rbx
    0x2226d77: pop    r12
    0x2226d79: pop    r13
    0x2226d7b: pop    r14
    0x2226d7d: pop    r15
    0x2226d7f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226d84: pop    rbx
    0x2226d85: pop    r12
    0x2226d87: pop    r13
    0x2226d89: pop    r14
    0x2226d8b: pop    r15
    0x2226d8d: ret
    0x2226d8e: jmp    2226d92
    0x2226d90: jmp    2226d92
    0x2226d92: mov    rbx,rax
    0x2226d95: mov    rdi,r15
    0x2226d98: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226d9d: mov    rdi,rbx
    0x2226da0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingReplaceReplacementBuildingReferencePropertyBuilder>
// XP2 pending 0x2226db0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingReplaceReplacementBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2226db0: push   r15
    0x2226db2: push   r14
    0x2226db4: push   r13
    0x2226db6: push   r12
    0x2226db8: push   rbx
    0x2226db9: mov    r14,rdx
    0x2226dbc: mov    r12,rsi
    0x2226dbf: mov    rbx,rdi
    0x2226dc2: mov    rax,QWORD PTR [rbx]
    0x2226dc5: mov    r15,QWORD PTR [rax+0x18]
    0x2226dc9: call   1f5a210 <GameCore::Definition::BuildingReplaceReplacementBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x2226dce: mov    edx,0xffffffff
    0x2226dd3: mov    rdi,rbx
    0x2226dd6: mov    rsi,rax
    0x2226dd9: call   r15
    0x2226ddc: mov    r15,rax
    0x2226ddf: test   r15,r15
    0x2226de2: je     2226e84
    0x2226de8: mov    rdi,r12
    0x2226deb: call   1f02720 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::begin()@plt>
    0x2226df0: mov    rbx,rax
    0x2226df3: mov    rdi,r12
    0x2226df6: call   1f96b80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::end()@plt>
    0x2226dfb: mov    r12,rax
    0x2226dfe: cmp    rbx,r12
    0x2226e01: je     2226e73
    0x2226e03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2226e10: mov    rax,QWORD PTR [r15]
    0x2226e13: mov    r13,QWORD PTR [rax+0x68]
    0x2226e17: mov    rdi,QWORD PTR [rbx]
    0x2226e1a: call   1f06420 <GameCore::Definition::BuildingReplace::GetDatabaseRowId() const@plt>
    0x2226e1f: mov    esi,0x1
    0x2226e24: mov    rdi,r15
    0x2226e27: mov    edx,eax
    0x2226e29: call   r13
    0x2226e2c: mov    rax,QWORD PTR [r15]
    0x2226e2f: mov    rdi,r15
    0x2226e32: call   QWORD PTR [rax+0x20]
    0x2226e35: test   al,al
    0x2226e37: je     2226e61
    0x2226e39: mov    rax,QWORD PTR [r15]
    0x2226e3c: xor    esi,esi
    0x2226e3e: mov    rdi,r15
    0x2226e41: call   QWORD PTR [rax+0xf8]
    0x2226e47: mov    rdi,r14
    0x2226e4a: mov    esi,eax
    0x2226e4c: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2226e51: test   rax,rax
    0x2226e54: je     2226e61
    0x2226e56: mov    rdi,QWORD PTR [rbx]
    0x2226e59: mov    rsi,rax
    0x2226e5c: call   1f2b360 <GameCore::Definition::BuildingReplaceReplacementBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingReplace*, GameCore::Definition::Building const*)@plt>
    0x2226e61: mov    rax,QWORD PTR [r15]
    0x2226e64: mov    rdi,r15
    0x2226e67: call   QWORD PTR [rax+0x38]
    0x2226e6a: add    rbx,0x8
    0x2226e6e: cmp    r12,rbx
    0x2226e71: jne    2226e10
    0x2226e73: mov    rdi,r15
    0x2226e76: pop    rbx
    0x2226e77: pop    r12
    0x2226e79: pop    r13
    0x2226e7b: pop    r14
    0x2226e7d: pop    r15
    0x2226e7f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226e84: pop    rbx
    0x2226e85: pop    r12
    0x2226e87: pop    r13
    0x2226e89: pop    r14
    0x2226e8b: pop    r15
    0x2226e8d: ret
    0x2226e8e: jmp    2226e92
    0x2226e90: jmp    2226e92
    0x2226e92: mov    rbx,rax
    0x2226e95: mov    rdi,r15
    0x2226e98: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226e9d: mov    rdi,rbx
    0x2226ea0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingTraitReferencePropertyBuilder>
// XP2 pending 0x2226050
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingTraitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions) {
    /* XP2 assembly
    0x2226050: push   r15
    0x2226052: push   r14
    0x2226054: push   r13
    0x2226056: push   r12
    0x2226058: push   rbx
    0x2226059: mov    r14,rdx
    0x222605c: mov    r12,rsi
    0x222605f: mov    rbx,rdi
    0x2226062: mov    rax,QWORD PTR [rbx]
    0x2226065: mov    r15,QWORD PTR [rax+0x18]
    0x2226069: call   1e90540 <GameCore::Definition::BuildingTraitReferencePropertyBuilder::GetPropertySql()@plt>
    0x222606e: mov    edx,0xffffffff
    0x2226073: mov    rdi,rbx
    0x2226076: mov    rsi,rax
    0x2226079: call   r15
    0x222607c: mov    r15,rax
    0x222607f: test   r15,r15
    0x2226082: je     2226124
    0x2226088: mov    rdi,r12
    0x222608b: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2226090: mov    rbx,rax
    0x2226093: mov    rdi,r12
    0x2226096: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x222609b: mov    r12,rax
    0x222609e: cmp    rbx,r12
    0x22260a1: je     2226113
    0x22260a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22260b0: mov    rax,QWORD PTR [r15]
    0x22260b3: mov    r13,QWORD PTR [rax+0x68]
    0x22260b7: mov    rdi,QWORD PTR [rbx]
    0x22260ba: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x22260bf: mov    esi,0x1
    0x22260c4: mov    rdi,r15
    0x22260c7: mov    edx,eax
    0x22260c9: call   r13
    0x22260cc: mov    rax,QWORD PTR [r15]
    0x22260cf: mov    rdi,r15
    0x22260d2: call   QWORD PTR [rax+0x20]
    0x22260d5: test   al,al
    0x22260d7: je     2226101
    0x22260d9: mov    rax,QWORD PTR [r15]
    0x22260dc: xor    esi,esi
    0x22260de: mov    rdi,r15
    0x22260e1: call   QWORD PTR [rax+0xf8]
    0x22260e7: mov    rdi,r14
    0x22260ea: mov    esi,eax
    0x22260ec: call   1f5d680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int) const@plt>
    0x22260f1: test   rax,rax
    0x22260f4: je     2226101
    0x22260f6: mov    rdi,QWORD PTR [rbx]
    0x22260f9: mov    rsi,rax
    0x22260fc: call   1e04d90 <GameCore::Definition::BuildingTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::Trait const*)@plt>
    0x2226101: mov    rax,QWORD PTR [r15]
    0x2226104: mov    rdi,r15
    0x2226107: call   QWORD PTR [rax+0x38]
    0x222610a: add    rbx,0x8
    0x222610e: cmp    r12,rbx
    0x2226111: jne    22260b0
    0x2226113: mov    rdi,r15
    0x2226116: pop    rbx
    0x2226117: pop    r12
    0x2226119: pop    r13
    0x222611b: pop    r14
    0x222611d: pop    r15
    0x222611f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226124: pop    rbx
    0x2226125: pop    r12
    0x2226127: pop    r13
    0x2226129: pop    r14
    0x222612b: pop    r15
    0x222612d: ret
    0x222612e: jmp    2226132
    0x2226130: jmp    2226132
    0x2226132: mov    rbx,rax
    0x2226135: mov    rdi,r15
    0x2226138: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222613d: mov    rdi,rbx
    0x2226140: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_CitizenYieldChangeYieldReferencePropertyBuilder>
// XP2 pending 0x2226fb0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_CitizenYieldChangeYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2226fb0: push   r15
    0x2226fb2: push   r14
    0x2226fb4: push   r13
    0x2226fb6: push   r12
    0x2226fb8: push   rbx
    0x2226fb9: mov    r14,rdx
    0x2226fbc: mov    r12,rsi
    0x2226fbf: mov    rbx,rdi
    0x2226fc2: mov    rax,QWORD PTR [rbx]
    0x2226fc5: mov    r15,QWORD PTR [rax+0x18]
    0x2226fc9: call   1f17c20 <GameCore::Definition::Building_CitizenYieldChangeYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x2226fce: mov    edx,0xffffffff
    0x2226fd3: mov    rdi,rbx
    0x2226fd6: mov    rsi,rax
    0x2226fd9: call   r15
    0x2226fdc: mov    r15,rax
    0x2226fdf: test   r15,r15
    0x2226fe2: je     2227084
    0x2226fe8: mov    rdi,r12
    0x2226feb: call   1f3f5e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>::begin()@plt>
    0x2226ff0: mov    rbx,rax
    0x2226ff3: mov    rdi,r12
    0x2226ff6: call   1e2a570 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>::end()@plt>
    0x2226ffb: mov    r12,rax
    0x2226ffe: cmp    rbx,r12
    0x2227001: je     2227073
    0x2227003: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2227010: mov    rax,QWORD PTR [r15]
    0x2227013: mov    r13,QWORD PTR [rax+0x68]
    0x2227017: mov    rdi,QWORD PTR [rbx]
    0x222701a: call   1eb1340 <GameCore::Definition::Building_CitizenYieldChange::GetDatabaseRowId() const@plt>
    0x222701f: mov    esi,0x1
    0x2227024: mov    rdi,r15
    0x2227027: mov    edx,eax
    0x2227029: call   r13
    0x222702c: mov    rax,QWORD PTR [r15]
    0x222702f: mov    rdi,r15
    0x2227032: call   QWORD PTR [rax+0x20]
    0x2227035: test   al,al
    0x2227037: je     2227061
    0x2227039: mov    rax,QWORD PTR [r15]
    0x222703c: xor    esi,esi
    0x222703e: mov    rdi,r15
    0x2227041: call   QWORD PTR [rax+0xf8]
    0x2227047: mov    rdi,r14
    0x222704a: mov    esi,eax
    0x222704c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2227051: test   rax,rax
    0x2227054: je     2227061
    0x2227056: mov    rdi,QWORD PTR [rbx]
    0x2227059: mov    rsi,rax
    0x222705c: call   1e8b6e0 <GameCore::Definition::Building_CitizenYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_CitizenYieldChange*, GameCore::Definition::Yield const*)@plt>
    0x2227061: mov    rax,QWORD PTR [r15]
    0x2227064: mov    rdi,r15
    0x2227067: call   QWORD PTR [rax+0x38]
    0x222706a: add    rbx,0x8
    0x222706e: cmp    r12,rbx
    0x2227071: jne    2227010
    0x2227073: mov    rdi,r15
    0x2227076: pop    rbx
    0x2227077: pop    r12
    0x2227079: pop    r13
    0x222707b: pop    r14
    0x222707d: pop    r15
    0x222707f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227084: pop    rbx
    0x2227085: pop    r12
    0x2227087: pop    r13
    0x2227089: pop    r14
    0x222708b: pop    r15
    0x222708d: ret
    0x222708e: jmp    2227092
    0x2227090: jmp    2227092
    0x2227092: mov    rbx,rax
    0x2227095: mov    rdi,r15
    0x2227098: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222709d: mov    rdi,rbx
    0x22270a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_GreatPersonPointBuildingReferencePropertyBuilder>
// XP2 pending 0x2227130
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_GreatPersonPointBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2227130: push   r15
    0x2227132: push   r14
    0x2227134: push   r13
    0x2227136: push   r12
    0x2227138: push   rbx
    0x2227139: mov    r14,rdx
    0x222713c: mov    r12,rsi
    0x222713f: mov    rbx,rdi
    0x2227142: mov    rax,QWORD PTR [rbx]
    0x2227145: mov    r15,QWORD PTR [rax+0x18]
    0x2227149: call   1ed5290 <GameCore::Definition::Building_GreatPersonPointBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x222714e: mov    edx,0xffffffff
    0x2227153: mov    rdi,rbx
    0x2227156: mov    rsi,rax
    0x2227159: call   r15
    0x222715c: mov    r15,rax
    0x222715f: test   r15,r15
    0x2227162: je     2227204
    0x2227168: mov    rdi,r12
    0x222716b: call   1eb6d10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::begin()@plt>
    0x2227170: mov    rbx,rax
    0x2227173: mov    rdi,r12
    0x2227176: call   1f79f90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::end()@plt>
    0x222717b: mov    r12,rax
    0x222717e: cmp    rbx,r12
    0x2227181: je     22271f3
    0x2227183: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2227190: mov    rax,QWORD PTR [r15]
    0x2227193: mov    r13,QWORD PTR [rax+0x68]
    0x2227197: mov    rdi,QWORD PTR [rbx]
    0x222719a: call   1e153b0 <GameCore::Definition::Building_GreatPersonPoint::GetDatabaseRowId() const@plt>
    0x222719f: mov    esi,0x1
    0x22271a4: mov    rdi,r15
    0x22271a7: mov    edx,eax
    0x22271a9: call   r13
    0x22271ac: mov    rax,QWORD PTR [r15]
    0x22271af: mov    rdi,r15
    0x22271b2: call   QWORD PTR [rax+0x20]
    0x22271b5: test   al,al
    0x22271b7: je     22271e1
    0x22271b9: mov    rax,QWORD PTR [r15]
    0x22271bc: xor    esi,esi
    0x22271be: mov    rdi,r15
    0x22271c1: call   QWORD PTR [rax+0xf8]
    0x22271c7: mov    rdi,r14
    0x22271ca: mov    esi,eax
    0x22271cc: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x22271d1: test   rax,rax
    0x22271d4: je     22271e1
    0x22271d6: mov    rdi,QWORD PTR [rbx]
    0x22271d9: mov    rsi,rax
    0x22271dc: call   1e9cfc0 <GameCore::Definition::Building_GreatPersonPointBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_GreatPersonPoint*, GameCore::Definition::Building const*)@plt>
    0x22271e1: mov    rax,QWORD PTR [r15]
    0x22271e4: mov    rdi,r15
    0x22271e7: call   QWORD PTR [rax+0x38]
    0x22271ea: add    rbx,0x8
    0x22271ee: cmp    r12,rbx
    0x22271f1: jne    2227190
    0x22271f3: mov    rdi,r15
    0x22271f6: pop    rbx
    0x22271f7: pop    r12
    0x22271f9: pop    r13
    0x22271fb: pop    r14
    0x22271fd: pop    r15
    0x22271ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227204: pop    rbx
    0x2227205: pop    r12
    0x2227207: pop    r13
    0x2227209: pop    r14
    0x222720b: pop    r15
    0x222720d: ret
    0x222720e: jmp    2227212
    0x2227210: jmp    2227212
    0x2227212: mov    rbx,rax
    0x2227215: mov    rdi,r15
    0x2227218: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222721d: mov    rdi,rbx
    0x2227220: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder>
// XP2 pending 0x2227230
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & referencedDefinitions) {
    /* XP2 assembly
    0x2227230: push   r15
    0x2227232: push   r14
    0x2227234: push   r13
    0x2227236: push   r12
    0x2227238: push   rbx
    0x2227239: mov    r14,rdx
    0x222723c: mov    r12,rsi
    0x222723f: mov    rbx,rdi
    0x2227242: mov    rax,QWORD PTR [rbx]
    0x2227245: mov    r15,QWORD PTR [rax+0x18]
    0x2227249: call   1e4e070 <GameCore::Definition::Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql()@plt>
    0x222724e: mov    edx,0xffffffff
    0x2227253: mov    rdi,rbx
    0x2227256: mov    rsi,rax
    0x2227259: call   r15
    0x222725c: mov    r15,rax
    0x222725f: test   r15,r15
    0x2227262: je     2227304
    0x2227268: mov    rdi,r12
    0x222726b: call   1eb6d10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::begin()@plt>
    0x2227270: mov    rbx,rax
    0x2227273: mov    rdi,r12
    0x2227276: call   1f79f90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::end()@plt>
    0x222727b: mov    r12,rax
    0x222727e: cmp    rbx,r12
    0x2227281: je     22272f3
    0x2227283: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2227290: mov    rax,QWORD PTR [r15]
    0x2227293: mov    r13,QWORD PTR [rax+0x68]
    0x2227297: mov    rdi,QWORD PTR [rbx]
    0x222729a: call   1e153b0 <GameCore::Definition::Building_GreatPersonPoint::GetDatabaseRowId() const@plt>
    0x222729f: mov    esi,0x1
    0x22272a4: mov    rdi,r15
    0x22272a7: mov    edx,eax
    0x22272a9: call   r13
    0x22272ac: mov    rax,QWORD PTR [r15]
    0x22272af: mov    rdi,r15
    0x22272b2: call   QWORD PTR [rax+0x20]
    0x22272b5: test   al,al
    0x22272b7: je     22272e1
    0x22272b9: mov    rax,QWORD PTR [r15]
    0x22272bc: xor    esi,esi
    0x22272be: mov    rdi,r15
    0x22272c1: call   QWORD PTR [rax+0xf8]
    0x22272c7: mov    rdi,r14
    0x22272ca: mov    esi,eax
    0x22272cc: call   1f99be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::AtRow(int) const@plt>
    0x22272d1: test   rax,rax
    0x22272d4: je     22272e1
    0x22272d6: mov    rdi,QWORD PTR [rbx]
    0x22272d9: mov    rsi,rax
    0x22272dc: call   1f50df0 <GameCore::Definition::Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_GreatPersonPoint*, GameCore::Definition::GreatPersonClass const*)@plt>
    0x22272e1: mov    rax,QWORD PTR [r15]
    0x22272e4: mov    rdi,r15
    0x22272e7: call   QWORD PTR [rax+0x38]
    0x22272ea: add    rbx,0x8
    0x22272ee: cmp    r12,rbx
    0x22272f1: jne    2227290
    0x22272f3: mov    rdi,r15
    0x22272f6: pop    rbx
    0x22272f7: pop    r12
    0x22272f9: pop    r13
    0x22272fb: pop    r14
    0x22272fd: pop    r15
    0x22272ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227304: pop    rbx
    0x2227305: pop    r12
    0x2227307: pop    r13
    0x2227309: pop    r14
    0x222730b: pop    r15
    0x222730d: ret
    0x222730e: jmp    2227312
    0x2227310: jmp    2227312
    0x2227312: mov    rbx,rax
    0x2227315: mov    rdi,r15
    0x2227318: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222731d: mov    rdi,rbx
    0x2227320: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_ResourceCostBuildingReferencePropertyBuilder>
// XP2 pending 0x2227620
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_ResourceCostBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2227620: push   r15
    0x2227622: push   r14
    0x2227624: push   r13
    0x2227626: push   r12
    0x2227628: push   rbx
    0x2227629: mov    r14,rdx
    0x222762c: mov    r12,rsi
    0x222762f: mov    rbx,rdi
    0x2227632: mov    rax,QWORD PTR [rbx]
    0x2227635: mov    r15,QWORD PTR [rax+0x18]
    0x2227639: call   1ebe590 <GameCore::Definition::Building_ResourceCostBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x222763e: mov    edx,0xffffffff
    0x2227643: mov    rdi,rbx
    0x2227646: mov    rsi,rax
    0x2227649: call   r15
    0x222764c: mov    r15,rax
    0x222764f: test   r15,r15
    0x2227652: je     22276f4
    0x2227658: mov    rdi,r12
    0x222765b: call   1f46480 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::begin()@plt>
    0x2227660: mov    rbx,rax
    0x2227663: mov    rdi,r12
    0x2227666: call   1ebd550 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::end()@plt>
    0x222766b: mov    r12,rax
    0x222766e: cmp    rbx,r12
    0x2227671: je     22276e3
    0x2227673: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2227680: mov    rax,QWORD PTR [r15]
    0x2227683: mov    r13,QWORD PTR [rax+0x68]
    0x2227687: mov    rdi,QWORD PTR [rbx]
    0x222768a: call   1e296c0 <GameCore::Definition::Building_ResourceCost::GetDatabaseRowId() const@plt>
    0x222768f: mov    esi,0x1
    0x2227694: mov    rdi,r15
    0x2227697: mov    edx,eax
    0x2227699: call   r13
    0x222769c: mov    rax,QWORD PTR [r15]
    0x222769f: mov    rdi,r15
    0x22276a2: call   QWORD PTR [rax+0x20]
    0x22276a5: test   al,al
    0x22276a7: je     22276d1
    0x22276a9: mov    rax,QWORD PTR [r15]
    0x22276ac: xor    esi,esi
    0x22276ae: mov    rdi,r15
    0x22276b1: call   QWORD PTR [rax+0xf8]
    0x22276b7: mov    rdi,r14
    0x22276ba: mov    esi,eax
    0x22276bc: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x22276c1: test   rax,rax
    0x22276c4: je     22276d1
    0x22276c6: mov    rdi,QWORD PTR [rbx]
    0x22276c9: mov    rsi,rax
    0x22276cc: call   1e093c0 <GameCore::Definition::Building_ResourceCostBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_ResourceCost*, GameCore::Definition::Building const*)@plt>
    0x22276d1: mov    rax,QWORD PTR [r15]
    0x22276d4: mov    rdi,r15
    0x22276d7: call   QWORD PTR [rax+0x38]
    0x22276da: add    rbx,0x8
    0x22276de: cmp    r12,rbx
    0x22276e1: jne    2227680
    0x22276e3: mov    rdi,r15
    0x22276e6: pop    rbx
    0x22276e7: pop    r12
    0x22276e9: pop    r13
    0x22276eb: pop    r14
    0x22276ed: pop    r15
    0x22276ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22276f4: pop    rbx
    0x22276f5: pop    r12
    0x22276f7: pop    r13
    0x22276f9: pop    r14
    0x22276fb: pop    r15
    0x22276fd: ret
    0x22276fe: jmp    2227702
    0x2227700: jmp    2227702
    0x2227702: mov    rbx,rax
    0x2227705: mov    rdi,r15
    0x2227708: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222770d: mov    rdi,rbx
    0x2227710: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_ResourceCostResourceReferencePropertyBuilder>
// XP2 pending 0x2227720
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_ResourceCostResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x2227720: push   r15
    0x2227722: push   r14
    0x2227724: push   r13
    0x2227726: push   r12
    0x2227728: push   rbx
    0x2227729: mov    r14,rdx
    0x222772c: mov    r12,rsi
    0x222772f: mov    rbx,rdi
    0x2227732: mov    rax,QWORD PTR [rbx]
    0x2227735: mov    r15,QWORD PTR [rax+0x18]
    0x2227739: call   1f309d0 <GameCore::Definition::Building_ResourceCostResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x222773e: mov    edx,0xffffffff
    0x2227743: mov    rdi,rbx
    0x2227746: mov    rsi,rax
    0x2227749: call   r15
    0x222774c: mov    r15,rax
    0x222774f: test   r15,r15
    0x2227752: je     22277f4
    0x2227758: mov    rdi,r12
    0x222775b: call   1f46480 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::begin()@plt>
    0x2227760: mov    rbx,rax
    0x2227763: mov    rdi,r12
    0x2227766: call   1ebd550 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::end()@plt>
    0x222776b: mov    r12,rax
    0x222776e: cmp    rbx,r12
    0x2227771: je     22277e3
    0x2227773: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2227780: mov    rax,QWORD PTR [r15]
    0x2227783: mov    r13,QWORD PTR [rax+0x68]
    0x2227787: mov    rdi,QWORD PTR [rbx]
    0x222778a: call   1e296c0 <GameCore::Definition::Building_ResourceCost::GetDatabaseRowId() const@plt>
    0x222778f: mov    esi,0x1
    0x2227794: mov    rdi,r15
    0x2227797: mov    edx,eax
    0x2227799: call   r13
    0x222779c: mov    rax,QWORD PTR [r15]
    0x222779f: mov    rdi,r15
    0x22277a2: call   QWORD PTR [rax+0x20]
    0x22277a5: test   al,al
    0x22277a7: je     22277d1
    0x22277a9: mov    rax,QWORD PTR [r15]
    0x22277ac: xor    esi,esi
    0x22277ae: mov    rdi,r15
    0x22277b1: call   QWORD PTR [rax+0xf8]
    0x22277b7: mov    rdi,r14
    0x22277ba: mov    esi,eax
    0x22277bc: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x22277c1: test   rax,rax
    0x22277c4: je     22277d1
    0x22277c6: mov    rdi,QWORD PTR [rbx]
    0x22277c9: mov    rsi,rax
    0x22277cc: call   1f75350 <GameCore::Definition::Building_ResourceCostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_ResourceCost*, GameCore::Definition::Resource const*)@plt>
    0x22277d1: mov    rax,QWORD PTR [r15]
    0x22277d4: mov    rdi,r15
    0x22277d7: call   QWORD PTR [rax+0x38]
    0x22277da: add    rbx,0x8
    0x22277de: cmp    r12,rbx
    0x22277e1: jne    2227780
    0x22277e3: mov    rdi,r15
    0x22277e6: pop    rbx
    0x22277e7: pop    r12
    0x22277e9: pop    r13
    0x22277eb: pop    r14
    0x22277ed: pop    r15
    0x22277ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22277f4: pop    rbx
    0x22277f5: pop    r12
    0x22277f7: pop    r13
    0x22277f9: pop    r14
    0x22277fb: pop    r15
    0x22277fd: ret
    0x22277fe: jmp    2227802
    0x2227800: jmp    2227802
    0x2227802: mov    rbx,rax
    0x2227805: mov    rdi,r15
    0x2227808: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222780d: mov    rdi,rbx
    0x2227810: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_TourismBomb_XP2BuildingReferencePropertyBuilder>
// XP2 pending 0x2227880
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_TourismBomb_XP2BuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2227880: push   r15
    0x2227882: push   r14
    0x2227884: push   r13
    0x2227886: push   r12
    0x2227888: push   rbx
    0x2227889: mov    r14,rdx
    0x222788c: mov    r12,rsi
    0x222788f: mov    rbx,rdi
    0x2227892: mov    rax,QWORD PTR [rbx]
    0x2227895: mov    r15,QWORD PTR [rax+0x18]
    0x2227899: call   1e917d0 <GameCore::Definition::Building_TourismBomb_XP2BuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x222789e: mov    edx,0xffffffff
    0x22278a3: mov    rdi,rbx
    0x22278a6: mov    rsi,rax
    0x22278a9: call   r15
    0x22278ac: mov    r15,rax
    0x22278af: test   r15,r15
    0x22278b2: je     2227954
    0x22278b8: mov    rdi,r12
    0x22278bb: call   1f2d320 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::begin()@plt>
    0x22278c0: mov    rbx,rax
    0x22278c3: mov    rdi,r12
    0x22278c6: call   1f67d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::end()@plt>
    0x22278cb: mov    r12,rax
    0x22278ce: cmp    rbx,r12
    0x22278d1: je     2227943
    0x22278d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22278e0: mov    rax,QWORD PTR [r15]
    0x22278e3: mov    r13,QWORD PTR [rax+0x68]
    0x22278e7: mov    rdi,QWORD PTR [rbx]
    0x22278ea: call   1e76930 <GameCore::Definition::Building_TourismBomb_XP2::GetDatabaseRowId() const@plt>
    0x22278ef: mov    esi,0x1
    0x22278f4: mov    rdi,r15
    0x22278f7: mov    edx,eax
    0x22278f9: call   r13
    0x22278fc: mov    rax,QWORD PTR [r15]
    0x22278ff: mov    rdi,r15
    0x2227902: call   QWORD PTR [rax+0x20]
    0x2227905: test   al,al
    0x2227907: je     2227931
    0x2227909: mov    rax,QWORD PTR [r15]
    0x222790c: xor    esi,esi
    0x222790e: mov    rdi,r15
    0x2227911: call   QWORD PTR [rax+0xf8]
    0x2227917: mov    rdi,r14
    0x222791a: mov    esi,eax
    0x222791c: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2227921: test   rax,rax
    0x2227924: je     2227931
    0x2227926: mov    rdi,QWORD PTR [rbx]
    0x2227929: mov    rsi,rax
    0x222792c: call   1e7d550 <GameCore::Definition::Building_TourismBomb_XP2BuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_TourismBomb_XP2*, GameCore::Definition::Building const*)@plt>
    0x2227931: mov    rax,QWORD PTR [r15]
    0x2227934: mov    rdi,r15
    0x2227937: call   QWORD PTR [rax+0x38]
    0x222793a: add    rbx,0x8
    0x222793e: cmp    r12,rbx
    0x2227941: jne    22278e0
    0x2227943: mov    rdi,r15
    0x2227946: pop    rbx
    0x2227947: pop    r12
    0x2227949: pop    r13
    0x222794b: pop    r14
    0x222794d: pop    r15
    0x222794f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227954: pop    rbx
    0x2227955: pop    r12
    0x2227957: pop    r13
    0x2227959: pop    r14
    0x222795b: pop    r15
    0x222795d: ret
    0x222795e: jmp    2227962
    0x2227960: jmp    2227962
    0x2227962: mov    rbx,rax
    0x2227965: mov    rdi,r15
    0x2227968: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222796d: mov    rdi,rbx
    0x2227970: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_XP2BuildingReferencePropertyBuilder>
// XP2 pending 0x2227aa0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_XP2BuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2227aa0: push   r15
    0x2227aa2: push   r14
    0x2227aa4: push   r13
    0x2227aa6: push   r12
    0x2227aa8: push   rbx
    0x2227aa9: mov    r14,rdx
    0x2227aac: mov    r12,rsi
    0x2227aaf: mov    rbx,rdi
    0x2227ab2: mov    rax,QWORD PTR [rbx]
    0x2227ab5: mov    r15,QWORD PTR [rax+0x18]
    0x2227ab9: call   1e09a50 <GameCore::Definition::Building_XP2BuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x2227abe: mov    edx,0xffffffff
    0x2227ac3: mov    rdi,rbx
    0x2227ac6: mov    rsi,rax
    0x2227ac9: call   r15
    0x2227acc: mov    r15,rax
    0x2227acf: test   r15,r15
    0x2227ad2: je     2227b74
    0x2227ad8: mov    rdi,r12
    0x2227adb: call   1f1dc60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::begin()@plt>
    0x2227ae0: mov    rbx,rax
    0x2227ae3: mov    rdi,r12
    0x2227ae6: call   1e89c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::end()@plt>
    0x2227aeb: mov    r12,rax
    0x2227aee: cmp    rbx,r12
    0x2227af1: je     2227b63
    0x2227af3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2227b00: mov    rax,QWORD PTR [r15]
    0x2227b03: mov    r13,QWORD PTR [rax+0x68]
    0x2227b07: mov    rdi,QWORD PTR [rbx]
    0x2227b0a: call   1ef3560 <GameCore::Definition::Building_XP2::GetDatabaseRowId() const@plt>
    0x2227b0f: mov    esi,0x1
    0x2227b14: mov    rdi,r15
    0x2227b17: mov    edx,eax
    0x2227b19: call   r13
    0x2227b1c: mov    rax,QWORD PTR [r15]
    0x2227b1f: mov    rdi,r15
    0x2227b22: call   QWORD PTR [rax+0x20]
    0x2227b25: test   al,al
    0x2227b27: je     2227b51
    0x2227b29: mov    rax,QWORD PTR [r15]
    0x2227b2c: xor    esi,esi
    0x2227b2e: mov    rdi,r15
    0x2227b31: call   QWORD PTR [rax+0xf8]
    0x2227b37: mov    rdi,r14
    0x2227b3a: mov    esi,eax
    0x2227b3c: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2227b41: test   rax,rax
    0x2227b44: je     2227b51
    0x2227b46: mov    rdi,QWORD PTR [rbx]
    0x2227b49: mov    rsi,rax
    0x2227b4c: call   1ed73d0 <GameCore::Definition::Building_XP2BuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_XP2*, GameCore::Definition::Building const*)@plt>
    0x2227b51: mov    rax,QWORD PTR [r15]
    0x2227b54: mov    rdi,r15
    0x2227b57: call   QWORD PTR [rax+0x38]
    0x2227b5a: add    rbx,0x8
    0x2227b5e: cmp    r12,rbx
    0x2227b61: jne    2227b00
    0x2227b63: mov    rdi,r15
    0x2227b66: pop    rbx
    0x2227b67: pop    r12
    0x2227b69: pop    r13
    0x2227b6b: pop    r14
    0x2227b6d: pop    r15
    0x2227b6f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227b74: pop    rbx
    0x2227b75: pop    r12
    0x2227b77: pop    r13
    0x2227b79: pop    r14
    0x2227b7b: pop    r15
    0x2227b7d: ret
    0x2227b7e: jmp    2227b82
    0x2227b80: jmp    2227b82
    0x2227b82: mov    rbx,rax
    0x2227b85: mov    rdi,r15
    0x2227b88: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227b8d: mov    rdi,rbx
    0x2227b90: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227aa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder>
// XP2 pending 0x2227ba0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x2227ba0: push   r15
    0x2227ba2: push   r14
    0x2227ba4: push   r13
    0x2227ba6: push   r12
    0x2227ba8: push   rbx
    0x2227ba9: mov    r14,rdx
    0x2227bac: mov    r12,rsi
    0x2227baf: mov    rbx,rdi
    0x2227bb2: mov    rax,QWORD PTR [rbx]
    0x2227bb5: mov    r15,QWORD PTR [rax+0x18]
    0x2227bb9: call   1efb470 <GameCore::Definition::Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::GetPropertySql()@plt>
    0x2227bbe: mov    edx,0xffffffff
    0x2227bc3: mov    rdi,rbx
    0x2227bc6: mov    rsi,rax
    0x2227bc9: call   r15
    0x2227bcc: mov    r15,rax
    0x2227bcf: test   r15,r15
    0x2227bd2: je     2227c74
    0x2227bd8: mov    rdi,r12
    0x2227bdb: call   1f1dc60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::begin()@plt>
    0x2227be0: mov    rbx,rax
    0x2227be3: mov    rdi,r12
    0x2227be6: call   1e89c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::end()@plt>
    0x2227beb: mov    r12,rax
    0x2227bee: cmp    rbx,r12
    0x2227bf1: je     2227c63
    0x2227bf3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2227c00: mov    rax,QWORD PTR [r15]
    0x2227c03: mov    r13,QWORD PTR [rax+0x68]
    0x2227c07: mov    rdi,QWORD PTR [rbx]
    0x2227c0a: call   1ef3560 <GameCore::Definition::Building_XP2::GetDatabaseRowId() const@plt>
    0x2227c0f: mov    esi,0x1
    0x2227c14: mov    rdi,r15
    0x2227c17: mov    edx,eax
    0x2227c19: call   r13
    0x2227c1c: mov    rax,QWORD PTR [r15]
    0x2227c1f: mov    rdi,r15
    0x2227c22: call   QWORD PTR [rax+0x20]
    0x2227c25: test   al,al
    0x2227c27: je     2227c51
    0x2227c29: mov    rax,QWORD PTR [r15]
    0x2227c2c: xor    esi,esi
    0x2227c2e: mov    rdi,r15
    0x2227c31: call   QWORD PTR [rax+0xf8]
    0x2227c37: mov    rdi,r14
    0x2227c3a: mov    esi,eax
    0x2227c3c: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x2227c41: test   rax,rax
    0x2227c44: je     2227c51
    0x2227c46: mov    rdi,QWORD PTR [rbx]
    0x2227c49: mov    rsi,rax
    0x2227c4c: call   1efc650 <GameCore::Definition::Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_XP2*, GameCore::Definition::Resource const*)@plt>
    0x2227c51: mov    rax,QWORD PTR [r15]
    0x2227c54: mov    rdi,r15
    0x2227c57: call   QWORD PTR [rax+0x38]
    0x2227c5a: add    rbx,0x8
    0x2227c5e: cmp    r12,rbx
    0x2227c61: jne    2227c00
    0x2227c63: mov    rdi,r15
    0x2227c66: pop    rbx
    0x2227c67: pop    r12
    0x2227c69: pop    r13
    0x2227c6b: pop    r14
    0x2227c6d: pop    r15
    0x2227c6f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227c74: pop    rbx
    0x2227c75: pop    r12
    0x2227c77: pop    r13
    0x2227c79: pop    r14
    0x2227c7b: pop    r15
    0x2227c7d: ret
    0x2227c7e: jmp    2227c82
    0x2227c80: jmp    2227c82
    0x2227c82: mov    rbx,rax
    0x2227c85: mov    rdi,r15
    0x2227c88: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227c8d: mov    rdi,rbx
    0x2227c90: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder>
// XP2 pending 0x2227ea0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2227ea0: push   r15
    0x2227ea2: push   r14
    0x2227ea4: push   r13
    0x2227ea6: push   r12
    0x2227ea8: push   rbx
    0x2227ea9: mov    r14,rdx
    0x2227eac: mov    r12,rsi
    0x2227eaf: mov    rbx,rdi
    0x2227eb2: mov    rax,QWORD PTR [rbx]
    0x2227eb5: mov    r15,QWORD PTR [rax+0x18]
    0x2227eb9: call   1ec79b0 <GameCore::Definition::Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x2227ebe: mov    edx,0xffffffff
    0x2227ec3: mov    rdi,rbx
    0x2227ec6: mov    rsi,rax
    0x2227ec9: call   r15
    0x2227ecc: mov    r15,rax
    0x2227ecf: test   r15,r15
    0x2227ed2: je     2227f74
    0x2227ed8: mov    rdi,r12
    0x2227edb: call   1e352e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::begin()@plt>
    0x2227ee0: mov    rbx,rax
    0x2227ee3: mov    rdi,r12
    0x2227ee6: call   1e10510 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::end()@plt>
    0x2227eeb: mov    r12,rax
    0x2227eee: cmp    rbx,r12
    0x2227ef1: je     2227f63
    0x2227ef3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2227f00: mov    rax,QWORD PTR [r15]
    0x2227f03: mov    r13,QWORD PTR [rax+0x68]
    0x2227f07: mov    rdi,QWORD PTR [rbx]
    0x2227f0a: call   1e9cb40 <GameCore::Definition::Building_YieldChangeBonusWithPower::GetDatabaseRowId() const@plt>
    0x2227f0f: mov    esi,0x1
    0x2227f14: mov    rdi,r15
    0x2227f17: mov    edx,eax
    0x2227f19: call   r13
    0x2227f1c: mov    rax,QWORD PTR [r15]
    0x2227f1f: mov    rdi,r15
    0x2227f22: call   QWORD PTR [rax+0x20]
    0x2227f25: test   al,al
    0x2227f27: je     2227f51
    0x2227f29: mov    rax,QWORD PTR [r15]
    0x2227f2c: xor    esi,esi
    0x2227f2e: mov    rdi,r15
    0x2227f31: call   QWORD PTR [rax+0xf8]
    0x2227f37: mov    rdi,r14
    0x2227f3a: mov    esi,eax
    0x2227f3c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2227f41: test   rax,rax
    0x2227f44: je     2227f51
    0x2227f46: mov    rdi,QWORD PTR [rbx]
    0x2227f49: mov    rsi,rax
    0x2227f4c: call   1e171f0 <GameCore::Definition::Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldChangeBonusWithPower*, GameCore::Definition::Yield const*)@plt>
    0x2227f51: mov    rax,QWORD PTR [r15]
    0x2227f54: mov    rdi,r15
    0x2227f57: call   QWORD PTR [rax+0x38]
    0x2227f5a: add    rbx,0x8
    0x2227f5e: cmp    r12,rbx
    0x2227f61: jne    2227f00
    0x2227f63: mov    rdi,r15
    0x2227f66: pop    rbx
    0x2227f67: pop    r12
    0x2227f69: pop    r13
    0x2227f6b: pop    r14
    0x2227f6d: pop    r15
    0x2227f6f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227f74: pop    rbx
    0x2227f75: pop    r12
    0x2227f77: pop    r13
    0x2227f79: pop    r14
    0x2227f7b: pop    r15
    0x2227f7d: ret
    0x2227f7e: jmp    2227f82
    0x2227f80: jmp    2227f82
    0x2227f82: mov    rbx,rax
    0x2227f85: mov    rdi,r15
    0x2227f88: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227f8d: mov    rdi,rbx
    0x2227f90: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227ea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldChangeYieldReferencePropertyBuilder>
// XP2 pending 0x2227d20
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldChangeYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2227d20: push   r15
    0x2227d22: push   r14
    0x2227d24: push   r13
    0x2227d26: push   r12
    0x2227d28: push   rbx
    0x2227d29: mov    r14,rdx
    0x2227d2c: mov    r12,rsi
    0x2227d2f: mov    rbx,rdi
    0x2227d32: mov    rax,QWORD PTR [rbx]
    0x2227d35: mov    r15,QWORD PTR [rax+0x18]
    0x2227d39: call   1dff350 <GameCore::Definition::Building_YieldChangeYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x2227d3e: mov    edx,0xffffffff
    0x2227d43: mov    rdi,rbx
    0x2227d46: mov    rsi,rax
    0x2227d49: call   r15
    0x2227d4c: mov    r15,rax
    0x2227d4f: test   r15,r15
    0x2227d52: je     2227df4
    0x2227d58: mov    rdi,r12
    0x2227d5b: call   1f543e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>::begin()@plt>
    0x2227d60: mov    rbx,rax
    0x2227d63: mov    rdi,r12
    0x2227d66: call   1ef1ed0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>::end()@plt>
    0x2227d6b: mov    r12,rax
    0x2227d6e: cmp    rbx,r12
    0x2227d71: je     2227de3
    0x2227d73: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2227d80: mov    rax,QWORD PTR [r15]
    0x2227d83: mov    r13,QWORD PTR [rax+0x68]
    0x2227d87: mov    rdi,QWORD PTR [rbx]
    0x2227d8a: call   1ed7fa0 <GameCore::Definition::Building_YieldChange::GetDatabaseRowId() const@plt>
    0x2227d8f: mov    esi,0x1
    0x2227d94: mov    rdi,r15
    0x2227d97: mov    edx,eax
    0x2227d99: call   r13
    0x2227d9c: mov    rax,QWORD PTR [r15]
    0x2227d9f: mov    rdi,r15
    0x2227da2: call   QWORD PTR [rax+0x20]
    0x2227da5: test   al,al
    0x2227da7: je     2227dd1
    0x2227da9: mov    rax,QWORD PTR [r15]
    0x2227dac: xor    esi,esi
    0x2227dae: mov    rdi,r15
    0x2227db1: call   QWORD PTR [rax+0xf8]
    0x2227db7: mov    rdi,r14
    0x2227dba: mov    esi,eax
    0x2227dbc: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2227dc1: test   rax,rax
    0x2227dc4: je     2227dd1
    0x2227dc6: mov    rdi,QWORD PTR [rbx]
    0x2227dc9: mov    rsi,rax
    0x2227dcc: call   1e33200 <GameCore::Definition::Building_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldChange*, GameCore::Definition::Yield const*)@plt>
    0x2227dd1: mov    rax,QWORD PTR [r15]
    0x2227dd4: mov    rdi,r15
    0x2227dd7: call   QWORD PTR [rax+0x38]
    0x2227dda: add    rbx,0x8
    0x2227dde: cmp    r12,rbx
    0x2227de1: jne    2227d80
    0x2227de3: mov    rdi,r15
    0x2227de6: pop    rbx
    0x2227de7: pop    r12
    0x2227de9: pop    r13
    0x2227deb: pop    r14
    0x2227ded: pop    r15
    0x2227def: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227df4: pop    rbx
    0x2227df5: pop    r12
    0x2227df7: pop    r13
    0x2227df9: pop    r14
    0x2227dfb: pop    r15
    0x2227dfd: ret
    0x2227dfe: jmp    2227e02
    0x2227e00: jmp    2227e02
    0x2227e02: mov    rbx,rax
    0x2227e05: mov    rdi,r15
    0x2227e08: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2227e0d: mov    rdi,rbx
    0x2227e10: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227d20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyBuildingReferencePropertyBuilder>
// XP2 pending 0x2228030
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2228030: push   r15
    0x2228032: push   r14
    0x2228034: push   r13
    0x2228036: push   r12
    0x2228038: push   rbx
    0x2228039: mov    r14,rdx
    0x222803c: mov    r12,rsi
    0x222803f: mov    rbx,rdi
    0x2228042: mov    rax,QWORD PTR [rbx]
    0x2228045: mov    r15,QWORD PTR [rax+0x18]
    0x2228049: call   1f0a630 <GameCore::Definition::Building_YieldDistrictCopyBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x222804e: mov    edx,0xffffffff
    0x2228053: mov    rdi,rbx
    0x2228056: mov    rsi,rax
    0x2228059: call   r15
    0x222805c: mov    r15,rax
    0x222805f: test   r15,r15
    0x2228062: je     2228104
    0x2228068: mov    rdi,r12
    0x222806b: call   1ef3550 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::begin()@plt>
    0x2228070: mov    rbx,rax
    0x2228073: mov    rdi,r12
    0x2228076: call   1f31610 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::end()@plt>
    0x222807b: mov    r12,rax
    0x222807e: cmp    rbx,r12
    0x2228081: je     22280f3
    0x2228083: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2228090: mov    rax,QWORD PTR [r15]
    0x2228093: mov    r13,QWORD PTR [rax+0x68]
    0x2228097: mov    rdi,QWORD PTR [rbx]
    0x222809a: call   1e29ad0 <GameCore::Definition::Building_YieldDistrictCopy::GetDatabaseRowId() const@plt>
    0x222809f: mov    esi,0x1
    0x22280a4: mov    rdi,r15
    0x22280a7: mov    edx,eax
    0x22280a9: call   r13
    0x22280ac: mov    rax,QWORD PTR [r15]
    0x22280af: mov    rdi,r15
    0x22280b2: call   QWORD PTR [rax+0x20]
    0x22280b5: test   al,al
    0x22280b7: je     22280e1
    0x22280b9: mov    rax,QWORD PTR [r15]
    0x22280bc: xor    esi,esi
    0x22280be: mov    rdi,r15
    0x22280c1: call   QWORD PTR [rax+0xf8]
    0x22280c7: mov    rdi,r14
    0x22280ca: mov    esi,eax
    0x22280cc: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x22280d1: test   rax,rax
    0x22280d4: je     22280e1
    0x22280d6: mov    rdi,QWORD PTR [rbx]
    0x22280d9: mov    rsi,rax
    0x22280dc: call   1fa41b0 <GameCore::Definition::Building_YieldDistrictCopyBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldDistrictCopy*, GameCore::Definition::Building const*)@plt>
    0x22280e1: mov    rax,QWORD PTR [r15]
    0x22280e4: mov    rdi,r15
    0x22280e7: call   QWORD PTR [rax+0x38]
    0x22280ea: add    rbx,0x8
    0x22280ee: cmp    r12,rbx
    0x22280f1: jne    2228090
    0x22280f3: mov    rdi,r15
    0x22280f6: pop    rbx
    0x22280f7: pop    r12
    0x22280f9: pop    r13
    0x22280fb: pop    r14
    0x22280fd: pop    r15
    0x22280ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228104: pop    rbx
    0x2228105: pop    r12
    0x2228107: pop    r13
    0x2228109: pop    r14
    0x222810b: pop    r15
    0x222810d: ret
    0x222810e: jmp    2228112
    0x2228110: jmp    2228112
    0x2228112: mov    rbx,rax
    0x2228115: mov    rdi,r15
    0x2228118: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222811d: mov    rdi,rbx
    0x2228120: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder>
// XP2 pending 0x2228130
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2228130: push   r15
    0x2228132: push   r14
    0x2228134: push   r13
    0x2228136: push   r12
    0x2228138: push   rbx
    0x2228139: mov    r14,rdx
    0x222813c: mov    r12,rsi
    0x222813f: mov    rbx,rdi
    0x2228142: mov    rax,QWORD PTR [rbx]
    0x2228145: mov    r15,QWORD PTR [rax+0x18]
    0x2228149: call   1e2e250 <GameCore::Definition::Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x222814e: mov    edx,0xffffffff
    0x2228153: mov    rdi,rbx
    0x2228156: mov    rsi,rax
    0x2228159: call   r15
    0x222815c: mov    r15,rax
    0x222815f: test   r15,r15
    0x2228162: je     2228204
    0x2228168: mov    rdi,r12
    0x222816b: call   1ef3550 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::begin()@plt>
    0x2228170: mov    rbx,rax
    0x2228173: mov    rdi,r12
    0x2228176: call   1f31610 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::end()@plt>
    0x222817b: mov    r12,rax
    0x222817e: cmp    rbx,r12
    0x2228181: je     22281f3
    0x2228183: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2228190: mov    rax,QWORD PTR [r15]
    0x2228193: mov    r13,QWORD PTR [rax+0x68]
    0x2228197: mov    rdi,QWORD PTR [rbx]
    0x222819a: call   1e29ad0 <GameCore::Definition::Building_YieldDistrictCopy::GetDatabaseRowId() const@plt>
    0x222819f: mov    esi,0x1
    0x22281a4: mov    rdi,r15
    0x22281a7: mov    edx,eax
    0x22281a9: call   r13
    0x22281ac: mov    rax,QWORD PTR [r15]
    0x22281af: mov    rdi,r15
    0x22281b2: call   QWORD PTR [rax+0x20]
    0x22281b5: test   al,al
    0x22281b7: je     22281e1
    0x22281b9: mov    rax,QWORD PTR [r15]
    0x22281bc: xor    esi,esi
    0x22281be: mov    rdi,r15
    0x22281c1: call   QWORD PTR [rax+0xf8]
    0x22281c7: mov    rdi,r14
    0x22281ca: mov    esi,eax
    0x22281cc: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x22281d1: test   rax,rax
    0x22281d4: je     22281e1
    0x22281d6: mov    rdi,QWORD PTR [rbx]
    0x22281d9: mov    rsi,rax
    0x22281dc: call   1ec5640 <GameCore::Definition::Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldDistrictCopy*, GameCore::Definition::Yield const*)@plt>
    0x22281e1: mov    rax,QWORD PTR [r15]
    0x22281e4: mov    rdi,r15
    0x22281e7: call   QWORD PTR [rax+0x38]
    0x22281ea: add    rbx,0x8
    0x22281ee: cmp    r12,rbx
    0x22281f1: jne    2228190
    0x22281f3: mov    rdi,r15
    0x22281f6: pop    rbx
    0x22281f7: pop    r12
    0x22281f9: pop    r13
    0x22281fb: pop    r14
    0x22281fd: pop    r15
    0x22281ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228204: pop    rbx
    0x2228205: pop    r12
    0x2228207: pop    r13
    0x2228209: pop    r14
    0x222820b: pop    r15
    0x222820d: ret
    0x222820e: jmp    2228212
    0x2228210: jmp    2228212
    0x2228212: mov    rbx,rax
    0x2228215: mov    rdi,r15
    0x2228218: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222821d: mov    rdi,rbx
    0x2228220: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder>
// XP2 pending 0x2228230
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2228230: push   r15
    0x2228232: push   r14
    0x2228234: push   r13
    0x2228236: push   r12
    0x2228238: push   rbx
    0x2228239: mov    r14,rdx
    0x222823c: mov    r12,rsi
    0x222823f: mov    rbx,rdi
    0x2228242: mov    rax,QWORD PTR [rbx]
    0x2228245: mov    r15,QWORD PTR [rax+0x18]
    0x2228249: call   1f86910 <GameCore::Definition::Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x222824e: mov    edx,0xffffffff
    0x2228253: mov    rdi,rbx
    0x2228256: mov    rsi,rax
    0x2228259: call   r15
    0x222825c: mov    r15,rax
    0x222825f: test   r15,r15
    0x2228262: je     2228304
    0x2228268: mov    rdi,r12
    0x222826b: call   1ef3550 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::begin()@plt>
    0x2228270: mov    rbx,rax
    0x2228273: mov    rdi,r12
    0x2228276: call   1f31610 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::end()@plt>
    0x222827b: mov    r12,rax
    0x222827e: cmp    rbx,r12
    0x2228281: je     22282f3
    0x2228283: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2228290: mov    rax,QWORD PTR [r15]
    0x2228293: mov    r13,QWORD PTR [rax+0x68]
    0x2228297: mov    rdi,QWORD PTR [rbx]
    0x222829a: call   1e29ad0 <GameCore::Definition::Building_YieldDistrictCopy::GetDatabaseRowId() const@plt>
    0x222829f: mov    esi,0x1
    0x22282a4: mov    rdi,r15
    0x22282a7: mov    edx,eax
    0x22282a9: call   r13
    0x22282ac: mov    rax,QWORD PTR [r15]
    0x22282af: mov    rdi,r15
    0x22282b2: call   QWORD PTR [rax+0x20]
    0x22282b5: test   al,al
    0x22282b7: je     22282e1
    0x22282b9: mov    rax,QWORD PTR [r15]
    0x22282bc: xor    esi,esi
    0x22282be: mov    rdi,r15
    0x22282c1: call   QWORD PTR [rax+0xf8]
    0x22282c7: mov    rdi,r14
    0x22282ca: mov    esi,eax
    0x22282cc: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x22282d1: test   rax,rax
    0x22282d4: je     22282e1
    0x22282d6: mov    rdi,QWORD PTR [rbx]
    0x22282d9: mov    rsi,rax
    0x22282dc: call   1f9ca40 <GameCore::Definition::Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldDistrictCopy*, GameCore::Definition::Yield const*)@plt>
    0x22282e1: mov    rax,QWORD PTR [r15]
    0x22282e4: mov    rdi,r15
    0x22282e7: call   QWORD PTR [rax+0x38]
    0x22282ea: add    rbx,0x8
    0x22282ee: cmp    r12,rbx
    0x22282f1: jne    2228290
    0x22282f3: mov    rdi,r15
    0x22282f6: pop    rbx
    0x22282f7: pop    r12
    0x22282f9: pop    r13
    0x22282fb: pop    r14
    0x22282fd: pop    r15
    0x22282ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228304: pop    rbx
    0x2228305: pop    r12
    0x2228307: pop    r13
    0x2228309: pop    r14
    0x222830b: pop    r15
    0x222830d: ret
    0x222830e: jmp    2228312
    0x2228310: jmp    2228312
    0x2228312: mov    rbx,rax
    0x2228315: mov    rdi,r15
    0x2228318: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222831d: mov    rdi,rbx
    0x2228320: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicEraReferencePropertyBuilder>
// XP2 pending 0x2228a90
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x2228a90: push   r15
    0x2228a92: push   r14
    0x2228a94: push   r13
    0x2228a96: push   r12
    0x2228a98: push   rbx
    0x2228a99: mov    r14,rdx
    0x2228a9c: mov    r12,rsi
    0x2228a9f: mov    rbx,rdi
    0x2228aa2: mov    rax,QWORD PTR [rbx]
    0x2228aa5: mov    r15,QWORD PTR [rax+0x18]
    0x2228aa9: call   1e27e90 <GameCore::Definition::CivicEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x2228aae: mov    edx,0xffffffff
    0x2228ab3: mov    rdi,rbx
    0x2228ab6: mov    rsi,rax
    0x2228ab9: call   r15
    0x2228abc: mov    r15,rax
    0x2228abf: test   r15,r15
    0x2228ac2: je     2228b64
    0x2228ac8: mov    rdi,r12
    0x2228acb: call   1e8f1d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin()@plt>
    0x2228ad0: mov    rbx,rax
    0x2228ad3: mov    rdi,r12
    0x2228ad6: call   1e2f810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end()@plt>
    0x2228adb: mov    r12,rax
    0x2228ade: cmp    rbx,r12
    0x2228ae1: je     2228b53
    0x2228ae3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2228af0: mov    rax,QWORD PTR [r15]
    0x2228af3: mov    r13,QWORD PTR [rax+0x68]
    0x2228af7: mov    rdi,QWORD PTR [rbx]
    0x2228afa: call   1e029c0 <GameCore::Definition::Civic::GetDatabaseRowId() const@plt>
    0x2228aff: mov    esi,0x1
    0x2228b04: mov    rdi,r15
    0x2228b07: mov    edx,eax
    0x2228b09: call   r13
    0x2228b0c: mov    rax,QWORD PTR [r15]
    0x2228b0f: mov    rdi,r15
    0x2228b12: call   QWORD PTR [rax+0x20]
    0x2228b15: test   al,al
    0x2228b17: je     2228b41
    0x2228b19: mov    rax,QWORD PTR [r15]
    0x2228b1c: xor    esi,esi
    0x2228b1e: mov    rdi,r15
    0x2228b21: call   QWORD PTR [rax+0xf8]
    0x2228b27: mov    rdi,r14
    0x2228b2a: mov    esi,eax
    0x2228b2c: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x2228b31: test   rax,rax
    0x2228b34: je     2228b41
    0x2228b36: mov    rdi,QWORD PTR [rbx]
    0x2228b39: mov    rsi,rax
    0x2228b3c: call   1fae620 <GameCore::Definition::CivicEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Civic*, GameCore::Definition::Era const*)@plt>
    0x2228b41: mov    rax,QWORD PTR [r15]
    0x2228b44: mov    rdi,r15
    0x2228b47: call   QWORD PTR [rax+0x38]
    0x2228b4a: add    rbx,0x8
    0x2228b4e: cmp    r12,rbx
    0x2228b51: jne    2228af0
    0x2228b53: mov    rdi,r15
    0x2228b56: pop    rbx
    0x2228b57: pop    r12
    0x2228b59: pop    r13
    0x2228b5b: pop    r14
    0x2228b5d: pop    r15
    0x2228b5f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228b64: pop    rbx
    0x2228b65: pop    r12
    0x2228b67: pop    r13
    0x2228b69: pop    r14
    0x2228b6b: pop    r15
    0x2228b6d: ret
    0x2228b6e: jmp    2228b72
    0x2228b70: jmp    2228b72
    0x2228b72: mov    rbx,rax
    0x2228b75: mov    rdi,r15
    0x2228b78: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228b7d: mov    rdi,rbx
    0x2228b80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x2229580
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x2229580: push   r15
    0x2229582: push   r14
    0x2229584: push   r13
    0x2229586: push   r12
    0x2229588: push   rbx
    0x2229589: mov    r14,rdx
    0x222958c: mov    r12,rsi
    0x222958f: mov    rbx,rdi
    0x2229592: mov    rax,QWORD PTR [rbx]
    0x2229595: mov    r15,QWORD PTR [rax+0x18]
    0x2229599: call   1e37930 <GameCore::Definition::CivicPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x222959e: mov    edx,0xffffffff
    0x22295a3: mov    rdi,rbx
    0x22295a6: mov    rsi,rax
    0x22295a9: call   r15
    0x22295ac: mov    r15,rax
    0x22295af: test   r15,r15
    0x22295b2: je     2229654
    0x22295b8: mov    rdi,r12
    0x22295bb: call   1f0d370 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::begin()@plt>
    0x22295c0: mov    rbx,rax
    0x22295c3: mov    rdi,r12
    0x22295c6: call   1f0e150 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::end()@plt>
    0x22295cb: mov    r12,rax
    0x22295ce: cmp    rbx,r12
    0x22295d1: je     2229643
    0x22295d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22295e0: mov    rax,QWORD PTR [r15]
    0x22295e3: mov    r13,QWORD PTR [rax+0x68]
    0x22295e7: mov    rdi,QWORD PTR [rbx]
    0x22295ea: call   1ea0670 <GameCore::Definition::CivicPrereq::GetDatabaseRowId() const@plt>
    0x22295ef: mov    esi,0x1
    0x22295f4: mov    rdi,r15
    0x22295f7: mov    edx,eax
    0x22295f9: call   r13
    0x22295fc: mov    rax,QWORD PTR [r15]
    0x22295ff: mov    rdi,r15
    0x2229602: call   QWORD PTR [rax+0x20]
    0x2229605: test   al,al
    0x2229607: je     2229631
    0x2229609: mov    rax,QWORD PTR [r15]
    0x222960c: xor    esi,esi
    0x222960e: mov    rdi,r15
    0x2229611: call   QWORD PTR [rax+0xf8]
    0x2229617: mov    rdi,r14
    0x222961a: mov    esi,eax
    0x222961c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2229621: test   rax,rax
    0x2229624: je     2229631
    0x2229626: mov    rdi,QWORD PTR [rbx]
    0x2229629: mov    rsi,rax
    0x222962c: call   1fb1aa0 <GameCore::Definition::CivicPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicPrereq*, GameCore::Definition::Civic const*)@plt>
    0x2229631: mov    rax,QWORD PTR [r15]
    0x2229634: mov    rdi,r15
    0x2229637: call   QWORD PTR [rax+0x38]
    0x222963a: add    rbx,0x8
    0x222963e: cmp    r12,rbx
    0x2229641: jne    22295e0
    0x2229643: mov    rdi,r15
    0x2229646: pop    rbx
    0x2229647: pop    r12
    0x2229649: pop    r13
    0x222964b: pop    r14
    0x222964d: pop    r15
    0x222964f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229654: pop    rbx
    0x2229655: pop    r12
    0x2229657: pop    r13
    0x2229659: pop    r14
    0x222965b: pop    r15
    0x222965d: ret
    0x222965e: jmp    2229662
    0x2229660: jmp    2229662
    0x2229662: mov    rbx,rax
    0x2229665: mov    rdi,r15
    0x2229668: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222966d: mov    rdi,rbx
    0x2229670: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2229580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x2229680
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x2229680: push   r15
    0x2229682: push   r14
    0x2229684: push   r13
    0x2229686: push   r12
    0x2229688: push   rbx
    0x2229689: mov    r14,rdx
    0x222968c: mov    r12,rsi
    0x222968f: mov    rbx,rdi
    0x2229692: mov    rax,QWORD PTR [rbx]
    0x2229695: mov    r15,QWORD PTR [rax+0x18]
    0x2229699: call   1ef3c60 <GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x222969e: mov    edx,0xffffffff
    0x22296a3: mov    rdi,rbx
    0x22296a6: mov    rsi,rax
    0x22296a9: call   r15
    0x22296ac: mov    r15,rax
    0x22296af: test   r15,r15
    0x22296b2: je     2229754
    0x22296b8: mov    rdi,r12
    0x22296bb: call   1f0d370 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::begin()@plt>
    0x22296c0: mov    rbx,rax
    0x22296c3: mov    rdi,r12
    0x22296c6: call   1f0e150 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::end()@plt>
    0x22296cb: mov    r12,rax
    0x22296ce: cmp    rbx,r12
    0x22296d1: je     2229743
    0x22296d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22296e0: mov    rax,QWORD PTR [r15]
    0x22296e3: mov    r13,QWORD PTR [rax+0x68]
    0x22296e7: mov    rdi,QWORD PTR [rbx]
    0x22296ea: call   1ea0670 <GameCore::Definition::CivicPrereq::GetDatabaseRowId() const@plt>
    0x22296ef: mov    esi,0x1
    0x22296f4: mov    rdi,r15
    0x22296f7: mov    edx,eax
    0x22296f9: call   r13
    0x22296fc: mov    rax,QWORD PTR [r15]
    0x22296ff: mov    rdi,r15
    0x2229702: call   QWORD PTR [rax+0x20]
    0x2229705: test   al,al
    0x2229707: je     2229731
    0x2229709: mov    rax,QWORD PTR [r15]
    0x222970c: xor    esi,esi
    0x222970e: mov    rdi,r15
    0x2229711: call   QWORD PTR [rax+0xf8]
    0x2229717: mov    rdi,r14
    0x222971a: mov    esi,eax
    0x222971c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2229721: test   rax,rax
    0x2229724: je     2229731
    0x2229726: mov    rdi,QWORD PTR [rbx]
    0x2229729: mov    rsi,rax
    0x222972c: call   1f4fd80 <GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicPrereq*, GameCore::Definition::Civic const*)@plt>
    0x2229731: mov    rax,QWORD PTR [r15]
    0x2229734: mov    rdi,r15
    0x2229737: call   QWORD PTR [rax+0x38]
    0x222973a: add    rbx,0x8
    0x222973e: cmp    r12,rbx
    0x2229741: jne    22296e0
    0x2229743: mov    rdi,r15
    0x2229746: pop    rbx
    0x2229747: pop    r12
    0x2229749: pop    r13
    0x222974b: pop    r14
    0x222974d: pop    r15
    0x222974f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229754: pop    rbx
    0x2229755: pop    r12
    0x2229757: pop    r13
    0x2229759: pop    r14
    0x222975b: pop    r15
    0x222975d: ret
    0x222975e: jmp    2229762
    0x2229760: jmp    2229762
    0x2229762: mov    rbx,rax
    0x2229765: mov    rdi,r15
    0x2229768: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222976d: mov    rdi,rbx
    0x2229770: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2229680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicRandomCostCivicReferencePropertyBuilder>
// XP2 pending 0x22297e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicRandomCostCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x22297e0: push   r15
    0x22297e2: push   r14
    0x22297e4: push   r13
    0x22297e6: push   r12
    0x22297e8: push   rbx
    0x22297e9: mov    r14,rdx
    0x22297ec: mov    r12,rsi
    0x22297ef: mov    rbx,rdi
    0x22297f2: mov    rax,QWORD PTR [rbx]
    0x22297f5: mov    r15,QWORD PTR [rax+0x18]
    0x22297f9: call   1f49d30 <GameCore::Definition::CivicRandomCostCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x22297fe: mov    edx,0xffffffff
    0x2229803: mov    rdi,rbx
    0x2229806: mov    rsi,rax
    0x2229809: call   r15
    0x222980c: mov    r15,rax
    0x222980f: test   r15,r15
    0x2229812: je     22298b4
    0x2229818: mov    rdi,r12
    0x222981b: call   1f5b3f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::begin()@plt>
    0x2229820: mov    rbx,rax
    0x2229823: mov    rdi,r12
    0x2229826: call   1ee8ed0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::end()@plt>
    0x222982b: mov    r12,rax
    0x222982e: cmp    rbx,r12
    0x2229831: je     22298a3
    0x2229833: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2229840: mov    rax,QWORD PTR [r15]
    0x2229843: mov    r13,QWORD PTR [rax+0x68]
    0x2229847: mov    rdi,QWORD PTR [rbx]
    0x222984a: call   1e29d30 <GameCore::Definition::CivicRandomCost::GetDatabaseRowId() const@plt>
    0x222984f: mov    esi,0x1
    0x2229854: mov    rdi,r15
    0x2229857: mov    edx,eax
    0x2229859: call   r13
    0x222985c: mov    rax,QWORD PTR [r15]
    0x222985f: mov    rdi,r15
    0x2229862: call   QWORD PTR [rax+0x20]
    0x2229865: test   al,al
    0x2229867: je     2229891
    0x2229869: mov    rax,QWORD PTR [r15]
    0x222986c: xor    esi,esi
    0x222986e: mov    rdi,r15
    0x2229871: call   QWORD PTR [rax+0xf8]
    0x2229877: mov    rdi,r14
    0x222987a: mov    esi,eax
    0x222987c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2229881: test   rax,rax
    0x2229884: je     2229891
    0x2229886: mov    rdi,QWORD PTR [rbx]
    0x2229889: mov    rsi,rax
    0x222988c: call   1f8bc00 <GameCore::Definition::CivicRandomCostCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicRandomCost*, GameCore::Definition::Civic const*)@plt>
    0x2229891: mov    rax,QWORD PTR [r15]
    0x2229894: mov    rdi,r15
    0x2229897: call   QWORD PTR [rax+0x38]
    0x222989a: add    rbx,0x8
    0x222989e: cmp    r12,rbx
    0x22298a1: jne    2229840
    0x22298a3: mov    rdi,r15
    0x22298a6: pop    rbx
    0x22298a7: pop    r12
    0x22298a9: pop    r13
    0x22298ab: pop    r14
    0x22298ad: pop    r15
    0x22298af: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22298b4: pop    rbx
    0x22298b5: pop    r12
    0x22298b7: pop    r13
    0x22298b9: pop    r14
    0x22298bb: pop    r15
    0x22298bd: ret
    0x22298be: jmp    22298c2
    0x22298c0: jmp    22298c2
    0x22298c2: mov    rbx,rax
    0x22298c5: mov    rdi,r15
    0x22298c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22298cd: mov    rdi,rbx
    0x22298d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22297e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CommemorationTypeMaximumGameEraReferencePropertyBuilder>
// XP2 pending 0x222ad10
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CommemorationTypeMaximumGameEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x222ad10: push   r15
    0x222ad12: push   r14
    0x222ad14: push   r13
    0x222ad16: push   r12
    0x222ad18: push   rbx
    0x222ad19: mov    r14,rdx
    0x222ad1c: mov    r12,rsi
    0x222ad1f: mov    rbx,rdi
    0x222ad22: mov    rax,QWORD PTR [rbx]
    0x222ad25: mov    r15,QWORD PTR [rax+0x18]
    0x222ad29: call   1e437d0 <GameCore::Definition::CommemorationTypeMaximumGameEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x222ad2e: mov    edx,0xffffffff
    0x222ad33: mov    rdi,rbx
    0x222ad36: mov    rsi,rax
    0x222ad39: call   r15
    0x222ad3c: mov    r15,rax
    0x222ad3f: test   r15,r15
    0x222ad42: je     222ade4
    0x222ad48: mov    rdi,r12
    0x222ad4b: call   1ecb620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::begin()@plt>
    0x222ad50: mov    rbx,rax
    0x222ad53: mov    rdi,r12
    0x222ad56: call   1e3e020 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::end()@plt>
    0x222ad5b: mov    r12,rax
    0x222ad5e: cmp    rbx,r12
    0x222ad61: je     222add3
    0x222ad63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222ad70: mov    rax,QWORD PTR [r15]
    0x222ad73: mov    r13,QWORD PTR [rax+0x68]
    0x222ad77: mov    rdi,QWORD PTR [rbx]
    0x222ad7a: call   1e155f0 <GameCore::Definition::CommemorationType::GetDatabaseRowId() const@plt>
    0x222ad7f: mov    esi,0x1
    0x222ad84: mov    rdi,r15
    0x222ad87: mov    edx,eax
    0x222ad89: call   r13
    0x222ad8c: mov    rax,QWORD PTR [r15]
    0x222ad8f: mov    rdi,r15
    0x222ad92: call   QWORD PTR [rax+0x20]
    0x222ad95: test   al,al
    0x222ad97: je     222adc1
    0x222ad99: mov    rax,QWORD PTR [r15]
    0x222ad9c: xor    esi,esi
    0x222ad9e: mov    rdi,r15
    0x222ada1: call   QWORD PTR [rax+0xf8]
    0x222ada7: mov    rdi,r14
    0x222adaa: mov    esi,eax
    0x222adac: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x222adb1: test   rax,rax
    0x222adb4: je     222adc1
    0x222adb6: mov    rdi,QWORD PTR [rbx]
    0x222adb9: mov    rsi,rax
    0x222adbc: call   1f1c500 <GameCore::Definition::CommemorationTypeMaximumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::CommemorationType*, GameCore::Definition::Era const*)@plt>
    0x222adc1: mov    rax,QWORD PTR [r15]
    0x222adc4: mov    rdi,r15
    0x222adc7: call   QWORD PTR [rax+0x38]
    0x222adca: add    rbx,0x8
    0x222adce: cmp    r12,rbx
    0x222add1: jne    222ad70
    0x222add3: mov    rdi,r15
    0x222add6: pop    rbx
    0x222add7: pop    r12
    0x222add9: pop    r13
    0x222addb: pop    r14
    0x222addd: pop    r15
    0x222addf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ade4: pop    rbx
    0x222ade5: pop    r12
    0x222ade7: pop    r13
    0x222ade9: pop    r14
    0x222adeb: pop    r15
    0x222aded: ret
    0x222adee: jmp    222adf2
    0x222adf0: jmp    222adf2
    0x222adf2: mov    rbx,rax
    0x222adf5: mov    rdi,r15
    0x222adf8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222adfd: mov    rdi,rbx
    0x222ae00: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222ad10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CommemorationTypeMinimumGameEraReferencePropertyBuilder>
// XP2 pending 0x222ae10
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CommemorationTypeMinimumGameEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x222ae10: push   r15
    0x222ae12: push   r14
    0x222ae14: push   r13
    0x222ae16: push   r12
    0x222ae18: push   rbx
    0x222ae19: mov    r14,rdx
    0x222ae1c: mov    r12,rsi
    0x222ae1f: mov    rbx,rdi
    0x222ae22: mov    rax,QWORD PTR [rbx]
    0x222ae25: mov    r15,QWORD PTR [rax+0x18]
    0x222ae29: call   1e34840 <GameCore::Definition::CommemorationTypeMinimumGameEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x222ae2e: mov    edx,0xffffffff
    0x222ae33: mov    rdi,rbx
    0x222ae36: mov    rsi,rax
    0x222ae39: call   r15
    0x222ae3c: mov    r15,rax
    0x222ae3f: test   r15,r15
    0x222ae42: je     222aee4
    0x222ae48: mov    rdi,r12
    0x222ae4b: call   1ecb620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::begin()@plt>
    0x222ae50: mov    rbx,rax
    0x222ae53: mov    rdi,r12
    0x222ae56: call   1e3e020 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::end()@plt>
    0x222ae5b: mov    r12,rax
    0x222ae5e: cmp    rbx,r12
    0x222ae61: je     222aed3
    0x222ae63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222ae70: mov    rax,QWORD PTR [r15]
    0x222ae73: mov    r13,QWORD PTR [rax+0x68]
    0x222ae77: mov    rdi,QWORD PTR [rbx]
    0x222ae7a: call   1e155f0 <GameCore::Definition::CommemorationType::GetDatabaseRowId() const@plt>
    0x222ae7f: mov    esi,0x1
    0x222ae84: mov    rdi,r15
    0x222ae87: mov    edx,eax
    0x222ae89: call   r13
    0x222ae8c: mov    rax,QWORD PTR [r15]
    0x222ae8f: mov    rdi,r15
    0x222ae92: call   QWORD PTR [rax+0x20]
    0x222ae95: test   al,al
    0x222ae97: je     222aec1
    0x222ae99: mov    rax,QWORD PTR [r15]
    0x222ae9c: xor    esi,esi
    0x222ae9e: mov    rdi,r15
    0x222aea1: call   QWORD PTR [rax+0xf8]
    0x222aea7: mov    rdi,r14
    0x222aeaa: mov    esi,eax
    0x222aeac: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x222aeb1: test   rax,rax
    0x222aeb4: je     222aec1
    0x222aeb6: mov    rdi,QWORD PTR [rbx]
    0x222aeb9: mov    rsi,rax
    0x222aebc: call   1f1d7c0 <GameCore::Definition::CommemorationTypeMinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::CommemorationType*, GameCore::Definition::Era const*)@plt>
    0x222aec1: mov    rax,QWORD PTR [r15]
    0x222aec4: mov    rdi,r15
    0x222aec7: call   QWORD PTR [rax+0x38]
    0x222aeca: add    rbx,0x8
    0x222aece: cmp    r12,rbx
    0x222aed1: jne    222ae70
    0x222aed3: mov    rdi,r15
    0x222aed6: pop    rbx
    0x222aed7: pop    r12
    0x222aed9: pop    r13
    0x222aedb: pop    r14
    0x222aedd: pop    r15
    0x222aedf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222aee4: pop    rbx
    0x222aee5: pop    r12
    0x222aee7: pop    r13
    0x222aee9: pop    r14
    0x222aeeb: pop    r15
    0x222aeed: ret
    0x222aeee: jmp    222aef2
    0x222aef0: jmp    222aef2
    0x222aef2: mov    rbx,rax
    0x222aef5: mov    rdi,r15
    0x222aef8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222aefd: mov    rdi,rbx
    0x222af00: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222ae10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeDiscussionReferencePropertyBuilder>
// XP2 pending 0x222b030
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeDiscussionReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> & referencedDefinitions) {
    /* XP2 assembly
    0x222b030: push   r15
    0x222b032: push   r14
    0x222b034: push   r13
    0x222b036: push   r12
    0x222b038: push   rbx
    0x222b039: mov    r14,rdx
    0x222b03c: mov    r12,rsi
    0x222b03f: mov    rbx,rdi
    0x222b042: mov    rax,QWORD PTR [rbx]
    0x222b045: mov    r15,QWORD PTR [rax+0x18]
    0x222b049: call   1ecb5f0 <GameCore::Definition::CongressAiChangeDiscussionReferencePropertyBuilder::GetPropertySql()@plt>
    0x222b04e: mov    edx,0xffffffff
    0x222b053: mov    rdi,rbx
    0x222b056: mov    rsi,rax
    0x222b059: call   r15
    0x222b05c: mov    r15,rax
    0x222b05f: test   r15,r15
    0x222b062: je     222b104
    0x222b068: mov    rdi,r12
    0x222b06b: call   1f0eb00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::begin()@plt>
    0x222b070: mov    rbx,rax
    0x222b073: mov    rdi,r12
    0x222b076: call   1f34100 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::end()@plt>
    0x222b07b: mov    r12,rax
    0x222b07e: cmp    rbx,r12
    0x222b081: je     222b0f3
    0x222b083: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222b090: mov    rax,QWORD PTR [r15]
    0x222b093: mov    r13,QWORD PTR [rax+0x68]
    0x222b097: mov    rdi,QWORD PTR [rbx]
    0x222b09a: call   1e35280 <GameCore::Definition::CongressAiChange::GetDatabaseRowId() const@plt>
    0x222b09f: mov    esi,0x1
    0x222b0a4: mov    rdi,r15
    0x222b0a7: mov    edx,eax
    0x222b0a9: call   r13
    0x222b0ac: mov    rax,QWORD PTR [r15]
    0x222b0af: mov    rdi,r15
    0x222b0b2: call   QWORD PTR [rax+0x20]
    0x222b0b5: test   al,al
    0x222b0b7: je     222b0e1
    0x222b0b9: mov    rax,QWORD PTR [r15]
    0x222b0bc: xor    esi,esi
    0x222b0be: mov    rdi,r15
    0x222b0c1: call   QWORD PTR [rax+0xf8]
    0x222b0c7: mov    rdi,r14
    0x222b0ca: mov    esi,eax
    0x222b0cc: call   1e30fc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::AtRow(int) const@plt>
    0x222b0d1: test   rax,rax
    0x222b0d4: je     222b0e1
    0x222b0d6: mov    rdi,QWORD PTR [rbx]
    0x222b0d9: mov    rsi,rax
    0x222b0dc: call   1f67810 <GameCore::Definition::CongressAiChangeDiscussionReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange*, GameCore::Definition::Discussion const*)@plt>
    0x222b0e1: mov    rax,QWORD PTR [r15]
    0x222b0e4: mov    rdi,r15
    0x222b0e7: call   QWORD PTR [rax+0x38]
    0x222b0ea: add    rbx,0x8
    0x222b0ee: cmp    r12,rbx
    0x222b0f1: jne    222b090
    0x222b0f3: mov    rdi,r15
    0x222b0f6: pop    rbx
    0x222b0f7: pop    r12
    0x222b0f9: pop    r13
    0x222b0fb: pop    r14
    0x222b0fd: pop    r15
    0x222b0ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222b104: pop    rbx
    0x222b105: pop    r12
    0x222b107: pop    r13
    0x222b109: pop    r14
    0x222b10b: pop    r15
    0x222b10d: ret
    0x222b10e: jmp    222b112
    0x222b110: jmp    222b112
    0x222b112: mov    rbx,rax
    0x222b115: mov    rdi,r15
    0x222b118: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222b11d: mov    rdi,rbx
    0x222b120: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222b030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangePseudoYieldReferencePropertyBuilder>
// XP2 pending 0x222b130
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangePseudoYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & referencedDefinitions) {
    /* XP2 assembly
    0x222b130: push   r15
    0x222b132: push   r14
    0x222b134: push   r13
    0x222b136: push   r12
    0x222b138: push   rbx
    0x222b139: mov    r14,rdx
    0x222b13c: mov    r12,rsi
    0x222b13f: mov    rbx,rdi
    0x222b142: mov    rax,QWORD PTR [rbx]
    0x222b145: mov    r15,QWORD PTR [rax+0x18]
    0x222b149: call   1f7b2c0 <GameCore::Definition::CongressAiChangePseudoYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x222b14e: mov    edx,0xffffffff
    0x222b153: mov    rdi,rbx
    0x222b156: mov    rsi,rax
    0x222b159: call   r15
    0x222b15c: mov    r15,rax
    0x222b15f: test   r15,r15
    0x222b162: je     222b204
    0x222b168: mov    rdi,r12
    0x222b16b: call   1f0eb00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::begin()@plt>
    0x222b170: mov    rbx,rax
    0x222b173: mov    rdi,r12
    0x222b176: call   1f34100 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::end()@plt>
    0x222b17b: mov    r12,rax
    0x222b17e: cmp    rbx,r12
    0x222b181: je     222b1f3
    0x222b183: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222b190: mov    rax,QWORD PTR [r15]
    0x222b193: mov    r13,QWORD PTR [rax+0x68]
    0x222b197: mov    rdi,QWORD PTR [rbx]
    0x222b19a: call   1e35280 <GameCore::Definition::CongressAiChange::GetDatabaseRowId() const@plt>
    0x222b19f: mov    esi,0x1
    0x222b1a4: mov    rdi,r15
    0x222b1a7: mov    edx,eax
    0x222b1a9: call   r13
    0x222b1ac: mov    rax,QWORD PTR [r15]
    0x222b1af: mov    rdi,r15
    0x222b1b2: call   QWORD PTR [rax+0x20]
    0x222b1b5: test   al,al
    0x222b1b7: je     222b1e1
    0x222b1b9: mov    rax,QWORD PTR [r15]
    0x222b1bc: xor    esi,esi
    0x222b1be: mov    rdi,r15
    0x222b1c1: call   QWORD PTR [rax+0xf8]
    0x222b1c7: mov    rdi,r14
    0x222b1ca: mov    esi,eax
    0x222b1cc: call   1e67ac0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::AtRow(int) const@plt>
    0x222b1d1: test   rax,rax
    0x222b1d4: je     222b1e1
    0x222b1d6: mov    rdi,QWORD PTR [rbx]
    0x222b1d9: mov    rsi,rax
    0x222b1dc: call   1e7b910 <GameCore::Definition::CongressAiChangePseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange*, GameCore::Definition::PseudoYield const*)@plt>
    0x222b1e1: mov    rax,QWORD PTR [r15]
    0x222b1e4: mov    rdi,r15
    0x222b1e7: call   QWORD PTR [rax+0x38]
    0x222b1ea: add    rbx,0x8
    0x222b1ee: cmp    r12,rbx
    0x222b1f1: jne    222b190
    0x222b1f3: mov    rdi,r15
    0x222b1f6: pop    rbx
    0x222b1f7: pop    r12
    0x222b1f9: pop    r13
    0x222b1fb: pop    r14
    0x222b1fd: pop    r15
    0x222b1ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222b204: pop    rbx
    0x222b205: pop    r12
    0x222b207: pop    r13
    0x222b209: pop    r14
    0x222b20b: pop    r15
    0x222b20d: ret
    0x222b20e: jmp    222b212
    0x222b210: jmp    222b212
    0x222b212: mov    rbx,rax
    0x222b215: mov    rdi,r15
    0x222b218: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222b21d: mov    rdi,rbx
    0x222b220: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222b130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeResolutionReferencePropertyBuilder>
// XP2 pending 0x222b230
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeResolutionReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> & referencedDefinitions) {
    /* XP2 assembly
    0x222b230: push   r15
    0x222b232: push   r14
    0x222b234: push   r13
    0x222b236: push   r12
    0x222b238: push   rbx
    0x222b239: mov    r14,rdx
    0x222b23c: mov    r12,rsi
    0x222b23f: mov    rbx,rdi
    0x222b242: mov    rax,QWORD PTR [rbx]
    0x222b245: mov    r15,QWORD PTR [rax+0x18]
    0x222b249: call   1efdc50 <GameCore::Definition::CongressAiChangeResolutionReferencePropertyBuilder::GetPropertySql()@plt>
    0x222b24e: mov    edx,0xffffffff
    0x222b253: mov    rdi,rbx
    0x222b256: mov    rsi,rax
    0x222b259: call   r15
    0x222b25c: mov    r15,rax
    0x222b25f: test   r15,r15
    0x222b262: je     222b304
    0x222b268: mov    rdi,r12
    0x222b26b: call   1f0eb00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::begin()@plt>
    0x222b270: mov    rbx,rax
    0x222b273: mov    rdi,r12
    0x222b276: call   1f34100 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::end()@plt>
    0x222b27b: mov    r12,rax
    0x222b27e: cmp    rbx,r12
    0x222b281: je     222b2f3
    0x222b283: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222b290: mov    rax,QWORD PTR [r15]
    0x222b293: mov    r13,QWORD PTR [rax+0x68]
    0x222b297: mov    rdi,QWORD PTR [rbx]
    0x222b29a: call   1e35280 <GameCore::Definition::CongressAiChange::GetDatabaseRowId() const@plt>
    0x222b29f: mov    esi,0x1
    0x222b2a4: mov    rdi,r15
    0x222b2a7: mov    edx,eax
    0x222b2a9: call   r13
    0x222b2ac: mov    rax,QWORD PTR [r15]
    0x222b2af: mov    rdi,r15
    0x222b2b2: call   QWORD PTR [rax+0x20]
    0x222b2b5: test   al,al
    0x222b2b7: je     222b2e1
    0x222b2b9: mov    rax,QWORD PTR [r15]
    0x222b2bc: xor    esi,esi
    0x222b2be: mov    rdi,r15
    0x222b2c1: call   QWORD PTR [rax+0xf8]
    0x222b2c7: mov    rdi,r14
    0x222b2ca: mov    esi,eax
    0x222b2cc: call   1eca630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::AtRow(int) const@plt>
    0x222b2d1: test   rax,rax
    0x222b2d4: je     222b2e1
    0x222b2d6: mov    rdi,QWORD PTR [rbx]
    0x222b2d9: mov    rsi,rax
    0x222b2dc: call   1e15300 <GameCore::Definition::CongressAiChangeResolutionReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange*, GameCore::Definition::Resolution const*)@plt>
    0x222b2e1: mov    rax,QWORD PTR [r15]
    0x222b2e4: mov    rdi,r15
    0x222b2e7: call   QWORD PTR [rax+0x38]
    0x222b2ea: add    rbx,0x8
    0x222b2ee: cmp    r12,rbx
    0x222b2f1: jne    222b290
    0x222b2f3: mov    rdi,r15
    0x222b2f6: pop    rbx
    0x222b2f7: pop    r12
    0x222b2f9: pop    r13
    0x222b2fb: pop    r14
    0x222b2fd: pop    r15
    0x222b2ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222b304: pop    rbx
    0x222b305: pop    r12
    0x222b307: pop    r13
    0x222b309: pop    r14
    0x222b30b: pop    r15
    0x222b30d: ret
    0x222b30e: jmp    222b312
    0x222b310: jmp    222b312
    0x222b312: mov    rbx,rax
    0x222b315: mov    rdi,r15
    0x222b318: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222b31d: mov    rdi,rbx
    0x222b320: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222b230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeYieldReferencePropertyBuilder>
// XP2 pending 0x222b330
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x222b330: push   r15
    0x222b332: push   r14
    0x222b334: push   r13
    0x222b336: push   r12
    0x222b338: push   rbx
    0x222b339: mov    r14,rdx
    0x222b33c: mov    r12,rsi
    0x222b33f: mov    rbx,rdi
    0x222b342: mov    rax,QWORD PTR [rbx]
    0x222b345: mov    r15,QWORD PTR [rax+0x18]
    0x222b349: call   1ef1a10 <GameCore::Definition::CongressAiChangeYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x222b34e: mov    edx,0xffffffff
    0x222b353: mov    rdi,rbx
    0x222b356: mov    rsi,rax
    0x222b359: call   r15
    0x222b35c: mov    r15,rax
    0x222b35f: test   r15,r15
    0x222b362: je     222b404
    0x222b368: mov    rdi,r12
    0x222b36b: call   1f0eb00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::begin()@plt>
    0x222b370: mov    rbx,rax
    0x222b373: mov    rdi,r12
    0x222b376: call   1f34100 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::end()@plt>
    0x222b37b: mov    r12,rax
    0x222b37e: cmp    rbx,r12
    0x222b381: je     222b3f3
    0x222b383: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222b390: mov    rax,QWORD PTR [r15]
    0x222b393: mov    r13,QWORD PTR [rax+0x68]
    0x222b397: mov    rdi,QWORD PTR [rbx]
    0x222b39a: call   1e35280 <GameCore::Definition::CongressAiChange::GetDatabaseRowId() const@plt>
    0x222b39f: mov    esi,0x1
    0x222b3a4: mov    rdi,r15
    0x222b3a7: mov    edx,eax
    0x222b3a9: call   r13
    0x222b3ac: mov    rax,QWORD PTR [r15]
    0x222b3af: mov    rdi,r15
    0x222b3b2: call   QWORD PTR [rax+0x20]
    0x222b3b5: test   al,al
    0x222b3b7: je     222b3e1
    0x222b3b9: mov    rax,QWORD PTR [r15]
    0x222b3bc: xor    esi,esi
    0x222b3be: mov    rdi,r15
    0x222b3c1: call   QWORD PTR [rax+0xf8]
    0x222b3c7: mov    rdi,r14
    0x222b3ca: mov    esi,eax
    0x222b3cc: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x222b3d1: test   rax,rax
    0x222b3d4: je     222b3e1
    0x222b3d6: mov    rdi,QWORD PTR [rbx]
    0x222b3d9: mov    rsi,rax
    0x222b3dc: call   1e39120 <GameCore::Definition::CongressAiChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange*, GameCore::Definition::Yield const*)@plt>
    0x222b3e1: mov    rax,QWORD PTR [r15]
    0x222b3e4: mov    rdi,r15
    0x222b3e7: call   QWORD PTR [rax+0x38]
    0x222b3ea: add    rbx,0x8
    0x222b3ee: cmp    r12,rbx
    0x222b3f1: jne    222b390
    0x222b3f3: mov    rdi,r15
    0x222b3f6: pop    rbx
    0x222b3f7: pop    r12
    0x222b3f9: pop    r13
    0x222b3fb: pop    r14
    0x222b3fd: pop    r15
    0x222b3ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222b404: pop    rbx
    0x222b405: pop    r12
    0x222b407: pop    r13
    0x222b409: pop    r14
    0x222b40b: pop    r15
    0x222b40d: ret
    0x222b40e: jmp    222b412
    0x222b410: jmp    222b412
    0x222b412: mov    rbx,rax
    0x222b415: mov    rdi,r15
    0x222b418: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222b41d: mov    rdi,rbx
    0x222b420: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222b330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder>
// XP2 pending 0x222bc90
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x222bc90: push   r15
    0x222bc92: push   r14
    0x222bc94: push   r13
    0x222bc96: push   r12
    0x222bc98: push   rbx
    0x222bc99: mov    r14,rdx
    0x222bc9c: mov    r12,rsi
    0x222bc9f: mov    rbx,rdi
    0x222bca2: mov    rax,QWORD PTR [rbx]
    0x222bca5: mov    r15,QWORD PTR [rax+0x18]
    0x222bca9: call   1efd860 <GameCore::Definition::DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x222bcae: mov    edx,0xffffffff
    0x222bcb3: mov    rdi,rbx
    0x222bcb6: mov    rsi,rax
    0x222bcb9: call   r15
    0x222bcbc: mov    r15,rax
    0x222bcbf: test   r15,r15
    0x222bcc2: je     222bd64
    0x222bcc8: mov    rdi,r12
    0x222bccb: call   1ed5700 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::begin()@plt>
    0x222bcd0: mov    rbx,rax
    0x222bcd3: mov    rdi,r12
    0x222bcd6: call   1f8e970 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::end()@plt>
    0x222bcdb: mov    r12,rax
    0x222bcde: cmp    rbx,r12
    0x222bce1: je     222bd53
    0x222bce3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222bcf0: mov    rax,QWORD PTR [r15]
    0x222bcf3: mov    r13,QWORD PTR [rax+0x68]
    0x222bcf7: mov    rdi,QWORD PTR [rbx]
    0x222bcfa: call   1e0eb40 <GameCore::Definition::DiplomaticAction::GetDatabaseRowId() const@plt>
    0x222bcff: mov    esi,0x1
    0x222bd04: mov    rdi,r15
    0x222bd07: mov    edx,eax
    0x222bd09: call   r13
    0x222bd0c: mov    rax,QWORD PTR [r15]
    0x222bd0f: mov    rdi,r15
    0x222bd12: call   QWORD PTR [rax+0x20]
    0x222bd15: test   al,al
    0x222bd17: je     222bd41
    0x222bd19: mov    rax,QWORD PTR [r15]
    0x222bd1c: xor    esi,esi
    0x222bd1e: mov    rdi,r15
    0x222bd21: call   QWORD PTR [rax+0xf8]
    0x222bd27: mov    rdi,r14
    0x222bd2a: mov    esi,eax
    0x222bd2c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x222bd31: test   rax,rax
    0x222bd34: je     222bd41
    0x222bd36: mov    rdi,QWORD PTR [rbx]
    0x222bd39: mov    rsi,rax
    0x222bd3c: call   1ef79d0 <GameCore::Definition::DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction*, GameCore::Definition::Civic const*)@plt>
    0x222bd41: mov    rax,QWORD PTR [r15]
    0x222bd44: mov    rdi,r15
    0x222bd47: call   QWORD PTR [rax+0x38]
    0x222bd4a: add    rbx,0x8
    0x222bd4e: cmp    r12,rbx
    0x222bd51: jne    222bcf0
    0x222bd53: mov    rdi,r15
    0x222bd56: pop    rbx
    0x222bd57: pop    r12
    0x222bd59: pop    r13
    0x222bd5b: pop    r14
    0x222bd5d: pop    r15
    0x222bd5f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222bd64: pop    rbx
    0x222bd65: pop    r12
    0x222bd67: pop    r13
    0x222bd69: pop    r14
    0x222bd6b: pop    r15
    0x222bd6d: ret
    0x222bd6e: jmp    222bd72
    0x222bd70: jmp    222bd72
    0x222bd72: mov    rbx,rax
    0x222bd75: mov    rdi,r15
    0x222bd78: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222bd7d: mov    rdi,rbx
    0x222bd80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222bc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x222bd90
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x222bd90: push   r15
    0x222bd92: push   r14
    0x222bd94: push   r13
    0x222bd96: push   r12
    0x222bd98: push   rbx
    0x222bd99: mov    r14,rdx
    0x222bd9c: mov    r12,rsi
    0x222bd9f: mov    rbx,rdi
    0x222bda2: mov    rax,QWORD PTR [rbx]
    0x222bda5: mov    r15,QWORD PTR [rax+0x18]
    0x222bda9: call   1f6a000 <GameCore::Definition::DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x222bdae: mov    edx,0xffffffff
    0x222bdb3: mov    rdi,rbx
    0x222bdb6: mov    rsi,rax
    0x222bdb9: call   r15
    0x222bdbc: mov    r15,rax
    0x222bdbf: test   r15,r15
    0x222bdc2: je     222be64
    0x222bdc8: mov    rdi,r12
    0x222bdcb: call   1ed5700 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::begin()@plt>
    0x222bdd0: mov    rbx,rax
    0x222bdd3: mov    rdi,r12
    0x222bdd6: call   1f8e970 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::end()@plt>
    0x222bddb: mov    r12,rax
    0x222bdde: cmp    rbx,r12
    0x222bde1: je     222be53
    0x222bde3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222bdf0: mov    rax,QWORD PTR [r15]
    0x222bdf3: mov    r13,QWORD PTR [rax+0x68]
    0x222bdf7: mov    rdi,QWORD PTR [rbx]
    0x222bdfa: call   1e0eb40 <GameCore::Definition::DiplomaticAction::GetDatabaseRowId() const@plt>
    0x222bdff: mov    esi,0x1
    0x222be04: mov    rdi,r15
    0x222be07: mov    edx,eax
    0x222be09: call   r13
    0x222be0c: mov    rax,QWORD PTR [r15]
    0x222be0f: mov    rdi,r15
    0x222be12: call   QWORD PTR [rax+0x20]
    0x222be15: test   al,al
    0x222be17: je     222be41
    0x222be19: mov    rax,QWORD PTR [r15]
    0x222be1c: xor    esi,esi
    0x222be1e: mov    rdi,r15
    0x222be21: call   QWORD PTR [rax+0xf8]
    0x222be27: mov    rdi,r14
    0x222be2a: mov    esi,eax
    0x222be2c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x222be31: test   rax,rax
    0x222be34: je     222be41
    0x222be36: mov    rdi,QWORD PTR [rbx]
    0x222be39: mov    rsi,rax
    0x222be3c: call   1f12b60 <GameCore::Definition::DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction*, GameCore::Definition::Civic const*)@plt>
    0x222be41: mov    rax,QWORD PTR [r15]
    0x222be44: mov    rdi,r15
    0x222be47: call   QWORD PTR [rax+0x38]
    0x222be4a: add    rbx,0x8
    0x222be4e: cmp    r12,rbx
    0x222be51: jne    222bdf0
    0x222be53: mov    rdi,r15
    0x222be56: pop    rbx
    0x222be57: pop    r12
    0x222be59: pop    r13
    0x222be5b: pop    r14
    0x222be5d: pop    r15
    0x222be5f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222be64: pop    rbx
    0x222be65: pop    r12
    0x222be67: pop    r13
    0x222be69: pop    r14
    0x222be6b: pop    r15
    0x222be6d: ret
    0x222be6e: jmp    222be72
    0x222be70: jmp    222be72
    0x222be72: mov    rbx,rax
    0x222be75: mov    rdi,r15
    0x222be78: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222be7d: mov    rdi,rbx
    0x222be80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222bd90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder>
// XP2 pending 0x222be90
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x222be90: push   r15
    0x222be92: push   r14
    0x222be94: push   r13
    0x222be96: push   r12
    0x222be98: push   rbx
    0x222be99: mov    r14,rdx
    0x222be9c: mov    r12,rsi
    0x222be9f: mov    rbx,rdi
    0x222bea2: mov    rax,QWORD PTR [rbx]
    0x222bea5: mov    r15,QWORD PTR [rax+0x18]
    0x222bea9: call   1e6fe90 <GameCore::Definition::DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x222beae: mov    edx,0xffffffff
    0x222beb3: mov    rdi,rbx
    0x222beb6: mov    rsi,rax
    0x222beb9: call   r15
    0x222bebc: mov    r15,rax
    0x222bebf: test   r15,r15
    0x222bec2: je     222bf64
    0x222bec8: mov    rdi,r12
    0x222becb: call   1ed5700 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::begin()@plt>
    0x222bed0: mov    rbx,rax
    0x222bed3: mov    rdi,r12
    0x222bed6: call   1f8e970 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::end()@plt>
    0x222bedb: mov    r12,rax
    0x222bede: cmp    rbx,r12
    0x222bee1: je     222bf53
    0x222bee3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222bef0: mov    rax,QWORD PTR [r15]
    0x222bef3: mov    r13,QWORD PTR [rax+0x68]
    0x222bef7: mov    rdi,QWORD PTR [rbx]
    0x222befa: call   1e0eb40 <GameCore::Definition::DiplomaticAction::GetDatabaseRowId() const@plt>
    0x222beff: mov    esi,0x1
    0x222bf04: mov    rdi,r15
    0x222bf07: mov    edx,eax
    0x222bf09: call   r13
    0x222bf0c: mov    rax,QWORD PTR [r15]
    0x222bf0f: mov    rdi,r15
    0x222bf12: call   QWORD PTR [rax+0x20]
    0x222bf15: test   al,al
    0x222bf17: je     222bf41
    0x222bf19: mov    rax,QWORD PTR [r15]
    0x222bf1c: xor    esi,esi
    0x222bf1e: mov    rdi,r15
    0x222bf21: call   QWORD PTR [rax+0xf8]
    0x222bf27: mov    rdi,r14
    0x222bf2a: mov    esi,eax
    0x222bf2c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x222bf31: test   rax,rax
    0x222bf34: je     222bf41
    0x222bf36: mov    rdi,QWORD PTR [rbx]
    0x222bf39: mov    rsi,rax
    0x222bf3c: call   1f5b900 <GameCore::Definition::DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction*, GameCore::Definition::Technology const*)@plt>
    0x222bf41: mov    rax,QWORD PTR [r15]
    0x222bf44: mov    rdi,r15
    0x222bf47: call   QWORD PTR [rax+0x38]
    0x222bf4a: add    rbx,0x8
    0x222bf4e: cmp    r12,rbx
    0x222bf51: jne    222bef0
    0x222bf53: mov    rdi,r15
    0x222bf56: pop    rbx
    0x222bf57: pop    r12
    0x222bf59: pop    r13
    0x222bf5b: pop    r14
    0x222bf5d: pop    r15
    0x222bf5f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222bf64: pop    rbx
    0x222bf65: pop    r12
    0x222bf67: pop    r13
    0x222bf69: pop    r14
    0x222bf6b: pop    r15
    0x222bf6d: ret
    0x222bf6e: jmp    222bf72
    0x222bf70: jmp    222bf72
    0x222bf72: mov    rbx,rax
    0x222bf75: mov    rdi,r15
    0x222bf78: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222bf7d: mov    rdi,rbx
    0x222bf80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222be90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionTargetPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x222bf90
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionTargetPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x222bf90: push   r15
    0x222bf92: push   r14
    0x222bf94: push   r13
    0x222bf96: push   r12
    0x222bf98: push   rbx
    0x222bf99: mov    r14,rdx
    0x222bf9c: mov    r12,rsi
    0x222bf9f: mov    rbx,rdi
    0x222bfa2: mov    rax,QWORD PTR [rbx]
    0x222bfa5: mov    r15,QWORD PTR [rax+0x18]
    0x222bfa9: call   1e833e0 <GameCore::Definition::DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x222bfae: mov    edx,0xffffffff
    0x222bfb3: mov    rdi,rbx
    0x222bfb6: mov    rsi,rax
    0x222bfb9: call   r15
    0x222bfbc: mov    r15,rax
    0x222bfbf: test   r15,r15
    0x222bfc2: je     222c064
    0x222bfc8: mov    rdi,r12
    0x222bfcb: call   1ed5700 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::begin()@plt>
    0x222bfd0: mov    rbx,rax
    0x222bfd3: mov    rdi,r12
    0x222bfd6: call   1f8e970 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::end()@plt>
    0x222bfdb: mov    r12,rax
    0x222bfde: cmp    rbx,r12
    0x222bfe1: je     222c053
    0x222bfe3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222bff0: mov    rax,QWORD PTR [r15]
    0x222bff3: mov    r13,QWORD PTR [rax+0x68]
    0x222bff7: mov    rdi,QWORD PTR [rbx]
    0x222bffa: call   1e0eb40 <GameCore::Definition::DiplomaticAction::GetDatabaseRowId() const@plt>
    0x222bfff: mov    esi,0x1
    0x222c004: mov    rdi,r15
    0x222c007: mov    edx,eax
    0x222c009: call   r13
    0x222c00c: mov    rax,QWORD PTR [r15]
    0x222c00f: mov    rdi,r15
    0x222c012: call   QWORD PTR [rax+0x20]
    0x222c015: test   al,al
    0x222c017: je     222c041
    0x222c019: mov    rax,QWORD PTR [r15]
    0x222c01c: xor    esi,esi
    0x222c01e: mov    rdi,r15
    0x222c021: call   QWORD PTR [rax+0xf8]
    0x222c027: mov    rdi,r14
    0x222c02a: mov    esi,eax
    0x222c02c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x222c031: test   rax,rax
    0x222c034: je     222c041
    0x222c036: mov    rdi,QWORD PTR [rbx]
    0x222c039: mov    rsi,rax
    0x222c03c: call   1ec48b0 <GameCore::Definition::DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction*, GameCore::Definition::Civic const*)@plt>
    0x222c041: mov    rax,QWORD PTR [r15]
    0x222c044: mov    rdi,r15
    0x222c047: call   QWORD PTR [rax+0x38]
    0x222c04a: add    rbx,0x8
    0x222c04e: cmp    r12,rbx
    0x222c051: jne    222bff0
    0x222c053: mov    rdi,r15
    0x222c056: pop    rbx
    0x222c057: pop    r12
    0x222c059: pop    r13
    0x222c05b: pop    r14
    0x222c05d: pop    r15
    0x222c05f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c064: pop    rbx
    0x222c065: pop    r12
    0x222c067: pop    r13
    0x222c069: pop    r14
    0x222c06b: pop    r15
    0x222c06d: ret
    0x222c06e: jmp    222c072
    0x222c070: jmp    222c072
    0x222c072: mov    rbx,rax
    0x222c075: mov    rdi,r15
    0x222c078: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c07d: mov    rdi,rbx
    0x222c080: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222bf90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionTargetPrereqTechReferencePropertyBuilder>
// XP2 pending 0x222c090
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionTargetPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x222c090: push   r15
    0x222c092: push   r14
    0x222c094: push   r13
    0x222c096: push   r12
    0x222c098: push   rbx
    0x222c099: mov    r14,rdx
    0x222c09c: mov    r12,rsi
    0x222c09f: mov    rbx,rdi
    0x222c0a2: mov    rax,QWORD PTR [rbx]
    0x222c0a5: mov    r15,QWORD PTR [rax+0x18]
    0x222c0a9: call   1f5fcd0 <GameCore::Definition::DiplomaticActionTargetPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x222c0ae: mov    edx,0xffffffff
    0x222c0b3: mov    rdi,rbx
    0x222c0b6: mov    rsi,rax
    0x222c0b9: call   r15
    0x222c0bc: mov    r15,rax
    0x222c0bf: test   r15,r15
    0x222c0c2: je     222c164
    0x222c0c8: mov    rdi,r12
    0x222c0cb: call   1ed5700 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::begin()@plt>
    0x222c0d0: mov    rbx,rax
    0x222c0d3: mov    rdi,r12
    0x222c0d6: call   1f8e970 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::end()@plt>
    0x222c0db: mov    r12,rax
    0x222c0de: cmp    rbx,r12
    0x222c0e1: je     222c153
    0x222c0e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222c0f0: mov    rax,QWORD PTR [r15]
    0x222c0f3: mov    r13,QWORD PTR [rax+0x68]
    0x222c0f7: mov    rdi,QWORD PTR [rbx]
    0x222c0fa: call   1e0eb40 <GameCore::Definition::DiplomaticAction::GetDatabaseRowId() const@plt>
    0x222c0ff: mov    esi,0x1
    0x222c104: mov    rdi,r15
    0x222c107: mov    edx,eax
    0x222c109: call   r13
    0x222c10c: mov    rax,QWORD PTR [r15]
    0x222c10f: mov    rdi,r15
    0x222c112: call   QWORD PTR [rax+0x20]
    0x222c115: test   al,al
    0x222c117: je     222c141
    0x222c119: mov    rax,QWORD PTR [r15]
    0x222c11c: xor    esi,esi
    0x222c11e: mov    rdi,r15
    0x222c121: call   QWORD PTR [rax+0xf8]
    0x222c127: mov    rdi,r14
    0x222c12a: mov    esi,eax
    0x222c12c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x222c131: test   rax,rax
    0x222c134: je     222c141
    0x222c136: mov    rdi,QWORD PTR [rbx]
    0x222c139: mov    rsi,rax
    0x222c13c: call   1e04cf0 <GameCore::Definition::DiplomaticActionTargetPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction*, GameCore::Definition::Technology const*)@plt>
    0x222c141: mov    rax,QWORD PTR [r15]
    0x222c144: mov    rdi,r15
    0x222c147: call   QWORD PTR [rax+0x38]
    0x222c14a: add    rbx,0x8
    0x222c14e: cmp    r12,rbx
    0x222c151: jne    222c0f0
    0x222c153: mov    rdi,r15
    0x222c156: pop    rbx
    0x222c157: pop    r12
    0x222c159: pop    r13
    0x222c15b: pop    r14
    0x222c15d: pop    r15
    0x222c15f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c164: pop    rbx
    0x222c165: pop    r12
    0x222c167: pop    r13
    0x222c169: pop    r14
    0x222c16b: pop    r15
    0x222c16d: ret
    0x222c16e: jmp    222c172
    0x222c170: jmp    222c172
    0x222c172: mov    rbx,rax
    0x222c175: mov    rdi,r15
    0x222c178: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c17d: mov    rdi,rbx
    0x222c180: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222c090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticAction_XP1AllianceReferencePropertyBuilder>
// XP2 pending 0x222c380
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticAction_XP1AllianceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> & referencedDefinitions) {
    /* XP2 assembly
    0x222c380: push   r15
    0x222c382: push   r14
    0x222c384: push   r13
    0x222c386: push   r12
    0x222c388: push   rbx
    0x222c389: mov    r14,rdx
    0x222c38c: mov    r12,rsi
    0x222c38f: mov    rbx,rdi
    0x222c392: mov    rax,QWORD PTR [rbx]
    0x222c395: mov    r15,QWORD PTR [rax+0x18]
    0x222c399: call   1e3b0e0 <GameCore::Definition::DiplomaticAction_XP1AllianceReferencePropertyBuilder::GetPropertySql()@plt>
    0x222c39e: mov    edx,0xffffffff
    0x222c3a3: mov    rdi,rbx
    0x222c3a6: mov    rsi,rax
    0x222c3a9: call   r15
    0x222c3ac: mov    r15,rax
    0x222c3af: test   r15,r15
    0x222c3b2: je     222c454
    0x222c3b8: mov    rdi,r12
    0x222c3bb: call   1fad690 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::begin()@plt>
    0x222c3c0: mov    rbx,rax
    0x222c3c3: mov    rdi,r12
    0x222c3c6: call   1e51080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::end()@plt>
    0x222c3cb: mov    r12,rax
    0x222c3ce: cmp    rbx,r12
    0x222c3d1: je     222c443
    0x222c3d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222c3e0: mov    rax,QWORD PTR [r15]
    0x222c3e3: mov    r13,QWORD PTR [rax+0x68]
    0x222c3e7: mov    rdi,QWORD PTR [rbx]
    0x222c3ea: call   1ed8e50 <GameCore::Definition::DiplomaticAction_XP1::GetDatabaseRowId() const@plt>
    0x222c3ef: mov    esi,0x1
    0x222c3f4: mov    rdi,r15
    0x222c3f7: mov    edx,eax
    0x222c3f9: call   r13
    0x222c3fc: mov    rax,QWORD PTR [r15]
    0x222c3ff: mov    rdi,r15
    0x222c402: call   QWORD PTR [rax+0x20]
    0x222c405: test   al,al
    0x222c407: je     222c431
    0x222c409: mov    rax,QWORD PTR [r15]
    0x222c40c: xor    esi,esi
    0x222c40e: mov    rdi,r15
    0x222c411: call   QWORD PTR [rax+0xf8]
    0x222c417: mov    rdi,r14
    0x222c41a: mov    esi,eax
    0x222c41c: call   1efe770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::AtRow(int) const@plt>
    0x222c421: test   rax,rax
    0x222c424: je     222c431
    0x222c426: mov    rdi,QWORD PTR [rbx]
    0x222c429: mov    rsi,rax
    0x222c42c: call   1e998e0 <GameCore::Definition::DiplomaticAction_XP1AllianceReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction_XP1*, GameCore::Definition::Alliance const*)@plt>
    0x222c431: mov    rax,QWORD PTR [r15]
    0x222c434: mov    rdi,r15
    0x222c437: call   QWORD PTR [rax+0x38]
    0x222c43a: add    rbx,0x8
    0x222c43e: cmp    r12,rbx
    0x222c441: jne    222c3e0
    0x222c443: mov    rdi,r15
    0x222c446: pop    rbx
    0x222c447: pop    r12
    0x222c449: pop    r13
    0x222c44b: pop    r14
    0x222c44d: pop    r15
    0x222c44f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c454: pop    rbx
    0x222c455: pop    r12
    0x222c457: pop    r13
    0x222c459: pop    r14
    0x222c45b: pop    r15
    0x222c45d: ret
    0x222c45e: jmp    222c462
    0x222c460: jmp    222c462
    0x222c462: mov    rbx,rax
    0x222c465: mov    rdi,r15
    0x222c468: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c46d: mov    rdi,rbx
    0x222c470: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222c380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder>
// XP2 pending 0x222c480
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> & referencedDefinitions) {
    /* XP2 assembly
    0x222c480: push   r15
    0x222c482: push   r14
    0x222c484: push   r13
    0x222c486: push   r12
    0x222c488: push   rbx
    0x222c489: mov    r14,rdx
    0x222c48c: mov    r12,rsi
    0x222c48f: mov    rbx,rdi
    0x222c492: mov    rax,QWORD PTR [rbx]
    0x222c495: mov    r15,QWORD PTR [rax+0x18]
    0x222c499: call   1fb31b0 <GameCore::Definition::DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x222c49e: mov    edx,0xffffffff
    0x222c4a3: mov    rdi,rbx
    0x222c4a6: mov    rsi,rax
    0x222c4a9: call   r15
    0x222c4ac: mov    r15,rax
    0x222c4af: test   r15,r15
    0x222c4b2: je     222c554
    0x222c4b8: mov    rdi,r12
    0x222c4bb: call   1fad690 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::begin()@plt>
    0x222c4c0: mov    rbx,rax
    0x222c4c3: mov    rdi,r12
    0x222c4c6: call   1e51080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::end()@plt>
    0x222c4cb: mov    r12,rax
    0x222c4ce: cmp    rbx,r12
    0x222c4d1: je     222c543
    0x222c4d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222c4e0: mov    rax,QWORD PTR [r15]
    0x222c4e3: mov    r13,QWORD PTR [rax+0x68]
    0x222c4e7: mov    rdi,QWORD PTR [rbx]
    0x222c4ea: call   1ed8e50 <GameCore::Definition::DiplomaticAction_XP1::GetDatabaseRowId() const@plt>
    0x222c4ef: mov    esi,0x1
    0x222c4f4: mov    rdi,r15
    0x222c4f7: mov    edx,eax
    0x222c4f9: call   r13
    0x222c4fc: mov    rax,QWORD PTR [r15]
    0x222c4ff: mov    rdi,r15
    0x222c502: call   QWORD PTR [rax+0x20]
    0x222c505: test   al,al
    0x222c507: je     222c531
    0x222c509: mov    rax,QWORD PTR [r15]
    0x222c50c: xor    esi,esi
    0x222c50e: mov    rdi,r15
    0x222c511: call   QWORD PTR [rax+0xf8]
    0x222c517: mov    rdi,r14
    0x222c51a: mov    esi,eax
    0x222c51c: call   1f4dbf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::AtRow(int) const@plt>
    0x222c521: test   rax,rax
    0x222c524: je     222c531
    0x222c526: mov    rdi,QWORD PTR [rbx]
    0x222c529: mov    rsi,rax
    0x222c52c: call   1e9e1f0 <GameCore::Definition::DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction_XP1*, GameCore::Definition::CommemorationType const*)@plt>
    0x222c531: mov    rax,QWORD PTR [r15]
    0x222c534: mov    rdi,r15
    0x222c537: call   QWORD PTR [rax+0x38]
    0x222c53a: add    rbx,0x8
    0x222c53e: cmp    r12,rbx
    0x222c541: jne    222c4e0
    0x222c543: mov    rdi,r15
    0x222c546: pop    rbx
    0x222c547: pop    r12
    0x222c549: pop    r13
    0x222c54b: pop    r14
    0x222c54d: pop    r15
    0x222c54f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c554: pop    rbx
    0x222c555: pop    r12
    0x222c557: pop    r13
    0x222c559: pop    r14
    0x222c55b: pop    r15
    0x222c55d: ret
    0x222c55e: jmp    222c562
    0x222c560: jmp    222c562
    0x222c562: mov    rbx,rax
    0x222c565: mov    rdi,r15
    0x222c568: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c56d: mov    rdi,rbx
    0x222c570: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222c480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStateDiplomaticStateReferencePropertyBuilder>
// XP2 pending 0x222c6e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStateDiplomaticStateReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & referencedDefinitions) {
    /* XP2 assembly
    0x222c6e0: push   r15
    0x222c6e2: push   r14
    0x222c6e4: push   r13
    0x222c6e6: push   r12
    0x222c6e8: push   rbx
    0x222c6e9: mov    r14,rdx
    0x222c6ec: mov    r12,rsi
    0x222c6ef: mov    rbx,rdi
    0x222c6f2: mov    rax,QWORD PTR [rbx]
    0x222c6f5: mov    r15,QWORD PTR [rax+0x18]
    0x222c6f9: call   1e13f70 <GameCore::Definition::DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::GetPropertySql()@plt>
    0x222c6fe: mov    edx,0xffffffff
    0x222c703: mov    rdi,rbx
    0x222c706: mov    rsi,rax
    0x222c709: call   r15
    0x222c70c: mov    r15,rax
    0x222c70f: test   r15,r15
    0x222c712: je     222c7b4
    0x222c718: mov    rdi,r12
    0x222c71b: call   1f93f90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::begin()@plt>
    0x222c720: mov    rbx,rax
    0x222c723: mov    rdi,r12
    0x222c726: call   1e23840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::end()@plt>
    0x222c72b: mov    r12,rax
    0x222c72e: cmp    rbx,r12
    0x222c731: je     222c7a3
    0x222c733: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222c740: mov    rax,QWORD PTR [r15]
    0x222c743: mov    r13,QWORD PTR [rax+0x68]
    0x222c747: mov    rdi,QWORD PTR [rbx]
    0x222c74a: call   1e82aa0 <GameCore::Definition::DiplomaticStartState::GetDatabaseRowId() const@plt>
    0x222c74f: mov    esi,0x1
    0x222c754: mov    rdi,r15
    0x222c757: mov    edx,eax
    0x222c759: call   r13
    0x222c75c: mov    rax,QWORD PTR [r15]
    0x222c75f: mov    rdi,r15
    0x222c762: call   QWORD PTR [rax+0x20]
    0x222c765: test   al,al
    0x222c767: je     222c791
    0x222c769: mov    rax,QWORD PTR [r15]
    0x222c76c: xor    esi,esi
    0x222c76e: mov    rdi,r15
    0x222c771: call   QWORD PTR [rax+0xf8]
    0x222c777: mov    rdi,r14
    0x222c77a: mov    esi,eax
    0x222c77c: call   1fa4f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::AtRow(int) const@plt>
    0x222c781: test   rax,rax
    0x222c784: je     222c791
    0x222c786: mov    rdi,QWORD PTR [rbx]
    0x222c789: mov    rsi,rax
    0x222c78c: call   1e1ade0 <GameCore::Definition::DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState*, GameCore::Definition::DiplomaticState const*)@plt>
    0x222c791: mov    rax,QWORD PTR [r15]
    0x222c794: mov    rdi,r15
    0x222c797: call   QWORD PTR [rax+0x38]
    0x222c79a: add    rbx,0x8
    0x222c79e: cmp    r12,rbx
    0x222c7a1: jne    222c740
    0x222c7a3: mov    rdi,r15
    0x222c7a6: pop    rbx
    0x222c7a7: pop    r12
    0x222c7a9: pop    r13
    0x222c7ab: pop    r14
    0x222c7ad: pop    r15
    0x222c7af: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c7b4: pop    rbx
    0x222c7b5: pop    r12
    0x222c7b7: pop    r13
    0x222c7b9: pop    r14
    0x222c7bb: pop    r15
    0x222c7bd: ret
    0x222c7be: jmp    222c7c2
    0x222c7c0: jmp    222c7c2
    0x222c7c2: mov    rbx,rax
    0x222c7c5: mov    rdi,r15
    0x222c7c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c7cd: mov    rdi,rbx
    0x222c7d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222c6e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder>
// XP2 pending 0x222c7e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> & referencedDefinitions) {
    /* XP2 assembly
    0x222c7e0: push   r15
    0x222c7e2: push   r14
    0x222c7e4: push   r13
    0x222c7e6: push   r12
    0x222c7e8: push   rbx
    0x222c7e9: mov    r14,rdx
    0x222c7ec: mov    r12,rsi
    0x222c7ef: mov    rbx,rdi
    0x222c7f2: mov    rax,QWORD PTR [rbx]
    0x222c7f5: mov    r15,QWORD PTR [rax+0x18]
    0x222c7f9: call   1ed4310 <GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::GetPropertySql()@plt>
    0x222c7fe: mov    edx,0xffffffff
    0x222c803: mov    rdi,rbx
    0x222c806: mov    rsi,rax
    0x222c809: call   r15
    0x222c80c: mov    r15,rax
    0x222c80f: test   r15,r15
    0x222c812: je     222c8b4
    0x222c818: mov    rdi,r12
    0x222c81b: call   1f93f90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::begin()@plt>
    0x222c820: mov    rbx,rax
    0x222c823: mov    rdi,r12
    0x222c826: call   1e23840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::end()@plt>
    0x222c82b: mov    r12,rax
    0x222c82e: cmp    rbx,r12
    0x222c831: je     222c8a3
    0x222c833: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222c840: mov    rax,QWORD PTR [r15]
    0x222c843: mov    r13,QWORD PTR [rax+0x68]
    0x222c847: mov    rdi,QWORD PTR [rbx]
    0x222c84a: call   1e82aa0 <GameCore::Definition::DiplomaticStartState::GetDatabaseRowId() const@plt>
    0x222c84f: mov    esi,0x1
    0x222c854: mov    rdi,r15
    0x222c857: mov    edx,eax
    0x222c859: call   r13
    0x222c85c: mov    rax,QWORD PTR [r15]
    0x222c85f: mov    rdi,r15
    0x222c862: call   QWORD PTR [rax+0x20]
    0x222c865: test   al,al
    0x222c867: je     222c891
    0x222c869: mov    rax,QWORD PTR [r15]
    0x222c86c: xor    esi,esi
    0x222c86e: mov    rdi,r15
    0x222c871: call   QWORD PTR [rax+0xf8]
    0x222c877: mov    rdi,r14
    0x222c87a: mov    esi,eax
    0x222c87c: call   1f38eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::AtRow(int) const@plt>
    0x222c881: test   rax,rax
    0x222c884: je     222c891
    0x222c886: mov    rdi,QWORD PTR [rbx]
    0x222c889: mov    rsi,rax
    0x222c88c: call   1f9fe90 <GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState*, GameCore::Definition::CivilizationLevel const*)@plt>
    0x222c891: mov    rax,QWORD PTR [r15]
    0x222c894: mov    rdi,r15
    0x222c897: call   QWORD PTR [rax+0x38]
    0x222c89a: add    rbx,0x8
    0x222c89e: cmp    r12,rbx
    0x222c8a1: jne    222c840
    0x222c8a3: mov    rdi,r15
    0x222c8a6: pop    rbx
    0x222c8a7: pop    r12
    0x222c8a9: pop    r13
    0x222c8ab: pop    r14
    0x222c8ad: pop    r15
    0x222c8af: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c8b4: pop    rbx
    0x222c8b5: pop    r12
    0x222c8b7: pop    r13
    0x222c8b9: pop    r14
    0x222c8bb: pop    r15
    0x222c8bd: ret
    0x222c8be: jmp    222c8c2
    0x222c8c0: jmp    222c8c2
    0x222c8c2: mov    rbx,rax
    0x222c8c5: mov    rdi,r15
    0x222c8c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c8cd: mov    rdi,rbx
    0x222c8d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222c7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder>
// XP2 pending 0x222c8e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> & referencedDefinitions) {
    /* XP2 assembly
    0x222c8e0: push   r15
    0x222c8e2: push   r14
    0x222c8e4: push   r13
    0x222c8e6: push   r12
    0x222c8e8: push   rbx
    0x222c8e9: mov    r14,rdx
    0x222c8ec: mov    r12,rsi
    0x222c8ef: mov    rbx,rdi
    0x222c8f2: mov    rax,QWORD PTR [rbx]
    0x222c8f5: mov    r15,QWORD PTR [rax+0x18]
    0x222c8f9: call   1f610e0 <GameCore::Definition::DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::GetPropertySql()@plt>
    0x222c8fe: mov    edx,0xffffffff
    0x222c903: mov    rdi,rbx
    0x222c906: mov    rsi,rax
    0x222c909: call   r15
    0x222c90c: mov    r15,rax
    0x222c90f: test   r15,r15
    0x222c912: je     222c9b4
    0x222c918: mov    rdi,r12
    0x222c91b: call   1f93f90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::begin()@plt>
    0x222c920: mov    rbx,rax
    0x222c923: mov    rdi,r12
    0x222c926: call   1e23840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::end()@plt>
    0x222c92b: mov    r12,rax
    0x222c92e: cmp    rbx,r12
    0x222c931: je     222c9a3
    0x222c933: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222c940: mov    rax,QWORD PTR [r15]
    0x222c943: mov    r13,QWORD PTR [rax+0x68]
    0x222c947: mov    rdi,QWORD PTR [rbx]
    0x222c94a: call   1e82aa0 <GameCore::Definition::DiplomaticStartState::GetDatabaseRowId() const@plt>
    0x222c94f: mov    esi,0x1
    0x222c954: mov    rdi,r15
    0x222c957: mov    edx,eax
    0x222c959: call   r13
    0x222c95c: mov    rax,QWORD PTR [r15]
    0x222c95f: mov    rdi,r15
    0x222c962: call   QWORD PTR [rax+0x20]
    0x222c965: test   al,al
    0x222c967: je     222c991
    0x222c969: mov    rax,QWORD PTR [r15]
    0x222c96c: xor    esi,esi
    0x222c96e: mov    rdi,r15
    0x222c971: call   QWORD PTR [rax+0xf8]
    0x222c977: mov    rdi,r14
    0x222c97a: mov    esi,eax
    0x222c97c: call   1f38eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::AtRow(int) const@plt>
    0x222c981: test   rax,rax
    0x222c984: je     222c991
    0x222c986: mov    rdi,QWORD PTR [rbx]
    0x222c989: mov    rsi,rax
    0x222c98c: call   1f50680 <GameCore::Definition::DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState*, GameCore::Definition::CivilizationLevel const*)@plt>
    0x222c991: mov    rax,QWORD PTR [r15]
    0x222c994: mov    rdi,r15
    0x222c997: call   QWORD PTR [rax+0x38]
    0x222c99a: add    rbx,0x8
    0x222c99e: cmp    r12,rbx
    0x222c9a1: jne    222c940
    0x222c9a3: mov    rdi,r15
    0x222c9a6: pop    rbx
    0x222c9a7: pop    r12
    0x222c9a9: pop    r13
    0x222c9ab: pop    r14
    0x222c9ad: pop    r15
    0x222c9af: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c9b4: pop    rbx
    0x222c9b5: pop    r12
    0x222c9b7: pop    r13
    0x222c9b9: pop    r14
    0x222c9bb: pop    r15
    0x222c9bd: ret
    0x222c9be: jmp    222c9c2
    0x222c9c0: jmp    222c9c2
    0x222c9c2: mov    rbx,rax
    0x222c9c5: mov    rdi,r15
    0x222c9c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222c9cd: mov    rdi,rbx
    0x222c9d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222c8e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateActionDiplomaticActionReferencePropertyBuilder>
// XP2 pending 0x222ced0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateActionDiplomaticActionReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & referencedDefinitions) {
    /* XP2 assembly
    0x222ced0: push   r15
    0x222ced2: push   r14
    0x222ced4: push   r13
    0x222ced6: push   r12
    0x222ced8: push   rbx
    0x222ced9: mov    r14,rdx
    0x222cedc: mov    r12,rsi
    0x222cedf: mov    rbx,rdi
    0x222cee2: mov    rax,QWORD PTR [rbx]
    0x222cee5: mov    r15,QWORD PTR [rax+0x18]
    0x222cee9: call   1e6a150 <GameCore::Definition::DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::GetPropertySql()@plt>
    0x222ceee: mov    edx,0xffffffff
    0x222cef3: mov    rdi,rbx
    0x222cef6: mov    rsi,rax
    0x222cef9: call   r15
    0x222cefc: mov    r15,rax
    0x222ceff: test   r15,r15
    0x222cf02: je     222cfa4
    0x222cf08: mov    rdi,r12
    0x222cf0b: call   1eea9b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::begin()@plt>
    0x222cf10: mov    rbx,rax
    0x222cf13: mov    rdi,r12
    0x222cf16: call   1f718c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::end()@plt>
    0x222cf1b: mov    r12,rax
    0x222cf1e: cmp    rbx,r12
    0x222cf21: je     222cf93
    0x222cf23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222cf30: mov    rax,QWORD PTR [r15]
    0x222cf33: mov    r13,QWORD PTR [rax+0x68]
    0x222cf37: mov    rdi,QWORD PTR [rbx]
    0x222cf3a: call   1f9fc20 <GameCore::Definition::DiplomaticStateAction::GetDatabaseRowId() const@plt>
    0x222cf3f: mov    esi,0x1
    0x222cf44: mov    rdi,r15
    0x222cf47: mov    edx,eax
    0x222cf49: call   r13
    0x222cf4c: mov    rax,QWORD PTR [r15]
    0x222cf4f: mov    rdi,r15
    0x222cf52: call   QWORD PTR [rax+0x20]
    0x222cf55: test   al,al
    0x222cf57: je     222cf81
    0x222cf59: mov    rax,QWORD PTR [r15]
    0x222cf5c: xor    esi,esi
    0x222cf5e: mov    rdi,r15
    0x222cf61: call   QWORD PTR [rax+0xf8]
    0x222cf67: mov    rdi,r14
    0x222cf6a: mov    esi,eax
    0x222cf6c: call   1f07c80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::AtRow(int) const@plt>
    0x222cf71: test   rax,rax
    0x222cf74: je     222cf81
    0x222cf76: mov    rdi,QWORD PTR [rbx]
    0x222cf79: mov    rsi,rax
    0x222cf7c: call   1f66590 <GameCore::Definition::DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateAction*, GameCore::Definition::DiplomaticAction const*)@plt>
    0x222cf81: mov    rax,QWORD PTR [r15]
    0x222cf84: mov    rdi,r15
    0x222cf87: call   QWORD PTR [rax+0x38]
    0x222cf8a: add    rbx,0x8
    0x222cf8e: cmp    r12,rbx
    0x222cf91: jne    222cf30
    0x222cf93: mov    rdi,r15
    0x222cf96: pop    rbx
    0x222cf97: pop    r12
    0x222cf99: pop    r13
    0x222cf9b: pop    r14
    0x222cf9d: pop    r15
    0x222cf9f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222cfa4: pop    rbx
    0x222cfa5: pop    r12
    0x222cfa7: pop    r13
    0x222cfa9: pop    r14
    0x222cfab: pop    r15
    0x222cfad: ret
    0x222cfae: jmp    222cfb2
    0x222cfb0: jmp    222cfb2
    0x222cfb2: mov    rbx,rax
    0x222cfb5: mov    rdi,r15
    0x222cfb8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222cfbd: mov    rdi,rbx
    0x222cfc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222ced0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateActionTransitionStateReferencePropertyBuilder>
// XP2 pending 0x222cfd0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateActionTransitionStateReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & referencedDefinitions) {
    /* XP2 assembly
    0x222cfd0: push   r15
    0x222cfd2: push   r14
    0x222cfd4: push   r13
    0x222cfd6: push   r12
    0x222cfd8: push   rbx
    0x222cfd9: mov    r14,rdx
    0x222cfdc: mov    r12,rsi
    0x222cfdf: mov    rbx,rdi
    0x222cfe2: mov    rax,QWORD PTR [rbx]
    0x222cfe5: mov    r15,QWORD PTR [rax+0x18]
    0x222cfe9: call   1e763e0 <GameCore::Definition::DiplomaticStateActionTransitionStateReferencePropertyBuilder::GetPropertySql()@plt>
    0x222cfee: mov    edx,0xffffffff
    0x222cff3: mov    rdi,rbx
    0x222cff6: mov    rsi,rax
    0x222cff9: call   r15
    0x222cffc: mov    r15,rax
    0x222cfff: test   r15,r15
    0x222d002: je     222d0a4
    0x222d008: mov    rdi,r12
    0x222d00b: call   1eea9b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::begin()@plt>
    0x222d010: mov    rbx,rax
    0x222d013: mov    rdi,r12
    0x222d016: call   1f718c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::end()@plt>
    0x222d01b: mov    r12,rax
    0x222d01e: cmp    rbx,r12
    0x222d021: je     222d093
    0x222d023: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222d030: mov    rax,QWORD PTR [r15]
    0x222d033: mov    r13,QWORD PTR [rax+0x68]
    0x222d037: mov    rdi,QWORD PTR [rbx]
    0x222d03a: call   1f9fc20 <GameCore::Definition::DiplomaticStateAction::GetDatabaseRowId() const@plt>
    0x222d03f: mov    esi,0x1
    0x222d044: mov    rdi,r15
    0x222d047: mov    edx,eax
    0x222d049: call   r13
    0x222d04c: mov    rax,QWORD PTR [r15]
    0x222d04f: mov    rdi,r15
    0x222d052: call   QWORD PTR [rax+0x20]
    0x222d055: test   al,al
    0x222d057: je     222d081
    0x222d059: mov    rax,QWORD PTR [r15]
    0x222d05c: xor    esi,esi
    0x222d05e: mov    rdi,r15
    0x222d061: call   QWORD PTR [rax+0xf8]
    0x222d067: mov    rdi,r14
    0x222d06a: mov    esi,eax
    0x222d06c: call   1fa4f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::AtRow(int) const@plt>
    0x222d071: test   rax,rax
    0x222d074: je     222d081
    0x222d076: mov    rdi,QWORD PTR [rbx]
    0x222d079: mov    rsi,rax
    0x222d07c: call   1eeaac0 <GameCore::Definition::DiplomaticStateActionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateAction*, GameCore::Definition::DiplomaticState const*)@plt>
    0x222d081: mov    rax,QWORD PTR [r15]
    0x222d084: mov    rdi,r15
    0x222d087: call   QWORD PTR [rax+0x38]
    0x222d08a: add    rbx,0x8
    0x222d08e: cmp    r12,rbx
    0x222d091: jne    222d030
    0x222d093: mov    rdi,r15
    0x222d096: pop    rbx
    0x222d097: pop    r12
    0x222d099: pop    r13
    0x222d09b: pop    r14
    0x222d09d: pop    r15
    0x222d09f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d0a4: pop    rbx
    0x222d0a5: pop    r12
    0x222d0a7: pop    r13
    0x222d0a9: pop    r14
    0x222d0ab: pop    r15
    0x222d0ad: ret
    0x222d0ae: jmp    222d0b2
    0x222d0b0: jmp    222d0b2
    0x222d0b2: mov    rbx,rax
    0x222d0b5: mov    rdi,r15
    0x222d0b8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d0bd: mov    rdi,rbx
    0x222d0c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222cfd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionBaseStateReferencePropertyBuilder>
// XP2 pending 0x222d1f0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionBaseStateReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & referencedDefinitions) {
    /* XP2 assembly
    0x222d1f0: push   r15
    0x222d1f2: push   r14
    0x222d1f4: push   r13
    0x222d1f6: push   r12
    0x222d1f8: push   rbx
    0x222d1f9: mov    r14,rdx
    0x222d1fc: mov    r12,rsi
    0x222d1ff: mov    rbx,rdi
    0x222d202: mov    rax,QWORD PTR [rbx]
    0x222d205: mov    r15,QWORD PTR [rax+0x18]
    0x222d209: call   1e087a0 <GameCore::Definition::DiplomaticStateTransitionBaseStateReferencePropertyBuilder::GetPropertySql()@plt>
    0x222d20e: mov    edx,0xffffffff
    0x222d213: mov    rdi,rbx
    0x222d216: mov    rsi,rax
    0x222d219: call   r15
    0x222d21c: mov    r15,rax
    0x222d21f: test   r15,r15
    0x222d222: je     222d2c4
    0x222d228: mov    rdi,r12
    0x222d22b: call   1f3eca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::begin()@plt>
    0x222d230: mov    rbx,rax
    0x222d233: mov    rdi,r12
    0x222d236: call   1f698b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::end()@plt>
    0x222d23b: mov    r12,rax
    0x222d23e: cmp    rbx,r12
    0x222d241: je     222d2b3
    0x222d243: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222d250: mov    rax,QWORD PTR [r15]
    0x222d253: mov    r13,QWORD PTR [rax+0x68]
    0x222d257: mov    rdi,QWORD PTR [rbx]
    0x222d25a: call   1dff020 <GameCore::Definition::DiplomaticStateTransition::GetDatabaseRowId() const@plt>
    0x222d25f: mov    esi,0x1
    0x222d264: mov    rdi,r15
    0x222d267: mov    edx,eax
    0x222d269: call   r13
    0x222d26c: mov    rax,QWORD PTR [r15]
    0x222d26f: mov    rdi,r15
    0x222d272: call   QWORD PTR [rax+0x20]
    0x222d275: test   al,al
    0x222d277: je     222d2a1
    0x222d279: mov    rax,QWORD PTR [r15]
    0x222d27c: xor    esi,esi
    0x222d27e: mov    rdi,r15
    0x222d281: call   QWORD PTR [rax+0xf8]
    0x222d287: mov    rdi,r14
    0x222d28a: mov    esi,eax
    0x222d28c: call   1fa4f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::AtRow(int) const@plt>
    0x222d291: test   rax,rax
    0x222d294: je     222d2a1
    0x222d296: mov    rdi,QWORD PTR [rbx]
    0x222d299: mov    rsi,rax
    0x222d29c: call   1e47f50 <GameCore::Definition::DiplomaticStateTransitionBaseStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateTransition*, GameCore::Definition::DiplomaticState const*)@plt>
    0x222d2a1: mov    rax,QWORD PTR [r15]
    0x222d2a4: mov    rdi,r15
    0x222d2a7: call   QWORD PTR [rax+0x38]
    0x222d2aa: add    rbx,0x8
    0x222d2ae: cmp    r12,rbx
    0x222d2b1: jne    222d250
    0x222d2b3: mov    rdi,r15
    0x222d2b6: pop    rbx
    0x222d2b7: pop    r12
    0x222d2b9: pop    r13
    0x222d2bb: pop    r14
    0x222d2bd: pop    r15
    0x222d2bf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d2c4: pop    rbx
    0x222d2c5: pop    r12
    0x222d2c7: pop    r13
    0x222d2c9: pop    r14
    0x222d2cb: pop    r15
    0x222d2cd: ret
    0x222d2ce: jmp    222d2d2
    0x222d2d0: jmp    222d2d2
    0x222d2d2: mov    rbx,rax
    0x222d2d5: mov    rdi,r15
    0x222d2d8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d2dd: mov    rdi,rbx
    0x222d2e0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222d1f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionTransitionStateReferencePropertyBuilder>
// XP2 pending 0x222d2f0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionTransitionStateReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & referencedDefinitions) {
    /* XP2 assembly
    0x222d2f0: push   r15
    0x222d2f2: push   r14
    0x222d2f4: push   r13
    0x222d2f6: push   r12
    0x222d2f8: push   rbx
    0x222d2f9: mov    r14,rdx
    0x222d2fc: mov    r12,rsi
    0x222d2ff: mov    rbx,rdi
    0x222d302: mov    rax,QWORD PTR [rbx]
    0x222d305: mov    r15,QWORD PTR [rax+0x18]
    0x222d309: call   1e66d50 <GameCore::Definition::DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::GetPropertySql()@plt>
    0x222d30e: mov    edx,0xffffffff
    0x222d313: mov    rdi,rbx
    0x222d316: mov    rsi,rax
    0x222d319: call   r15
    0x222d31c: mov    r15,rax
    0x222d31f: test   r15,r15
    0x222d322: je     222d3c4
    0x222d328: mov    rdi,r12
    0x222d32b: call   1f3eca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::begin()@plt>
    0x222d330: mov    rbx,rax
    0x222d333: mov    rdi,r12
    0x222d336: call   1f698b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::end()@plt>
    0x222d33b: mov    r12,rax
    0x222d33e: cmp    rbx,r12
    0x222d341: je     222d3b3
    0x222d343: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222d350: mov    rax,QWORD PTR [r15]
    0x222d353: mov    r13,QWORD PTR [rax+0x68]
    0x222d357: mov    rdi,QWORD PTR [rbx]
    0x222d35a: call   1dff020 <GameCore::Definition::DiplomaticStateTransition::GetDatabaseRowId() const@plt>
    0x222d35f: mov    esi,0x1
    0x222d364: mov    rdi,r15
    0x222d367: mov    edx,eax
    0x222d369: call   r13
    0x222d36c: mov    rax,QWORD PTR [r15]
    0x222d36f: mov    rdi,r15
    0x222d372: call   QWORD PTR [rax+0x20]
    0x222d375: test   al,al
    0x222d377: je     222d3a1
    0x222d379: mov    rax,QWORD PTR [r15]
    0x222d37c: xor    esi,esi
    0x222d37e: mov    rdi,r15
    0x222d381: call   QWORD PTR [rax+0xf8]
    0x222d387: mov    rdi,r14
    0x222d38a: mov    esi,eax
    0x222d38c: call   1fa4f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::AtRow(int) const@plt>
    0x222d391: test   rax,rax
    0x222d394: je     222d3a1
    0x222d396: mov    rdi,QWORD PTR [rbx]
    0x222d399: mov    rsi,rax
    0x222d39c: call   1e3ef40 <GameCore::Definition::DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateTransition*, GameCore::Definition::DiplomaticState const*)@plt>
    0x222d3a1: mov    rax,QWORD PTR [r15]
    0x222d3a4: mov    rdi,r15
    0x222d3a7: call   QWORD PTR [rax+0x38]
    0x222d3aa: add    rbx,0x8
    0x222d3ae: cmp    r12,rbx
    0x222d3b1: jne    222d350
    0x222d3b3: mov    rdi,r15
    0x222d3b6: pop    rbx
    0x222d3b7: pop    r12
    0x222d3b9: pop    r13
    0x222d3bb: pop    r14
    0x222d3bd: pop    r15
    0x222d3bf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d3c4: pop    rbx
    0x222d3c5: pop    r12
    0x222d3c7: pop    r13
    0x222d3c9: pop    r14
    0x222d3cb: pop    r15
    0x222d3cd: ret
    0x222d3ce: jmp    222d3d2
    0x222d3d0: jmp    222d3d2
    0x222d3d2: mov    rbx,rax
    0x222d3d5: mov    rdi,r15
    0x222d3d8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d3dd: mov    rdi,rbx
    0x222d3e0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222d2f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder>
// XP2 pending 0x222d620
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> & referencedDefinitions) {
    /* XP2 assembly
    0x222d620: push   r15
    0x222d622: push   r14
    0x222d624: push   r13
    0x222d626: push   r12
    0x222d628: push   rbx
    0x222d629: mov    r14,rdx
    0x222d62c: mov    r12,rsi
    0x222d62f: mov    rbx,rdi
    0x222d632: mov    rax,QWORD PTR [rbx]
    0x222d635: mov    r15,QWORD PTR [rax+0x18]
    0x222d639: call   1e10da0 <GameCore::Definition::DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder::GetPropertySql()@plt>
    0x222d63e: mov    edx,0xffffffff
    0x222d643: mov    rdi,rbx
    0x222d646: mov    rsi,rax
    0x222d649: call   r15
    0x222d64c: mov    r15,rax
    0x222d64f: test   r15,r15
    0x222d652: je     222d6f4
    0x222d658: mov    rdi,r12
    0x222d65b: call   1e16320 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::begin()@plt>
    0x222d660: mov    rbx,rax
    0x222d663: mov    rdi,r12
    0x222d666: call   1f751f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::end()@plt>
    0x222d66b: mov    r12,rax
    0x222d66e: cmp    rbx,r12
    0x222d671: je     222d6e3
    0x222d673: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222d680: mov    rax,QWORD PTR [r15]
    0x222d683: mov    r13,QWORD PTR [rax+0x68]
    0x222d687: mov    rdi,QWORD PTR [rbx]
    0x222d68a: call   1e036b0 <GameCore::Definition::DiplomaticTriggeredTransition::GetDatabaseRowId() const@plt>
    0x222d68f: mov    esi,0x1
    0x222d694: mov    rdi,r15
    0x222d697: mov    edx,eax
    0x222d699: call   r13
    0x222d69c: mov    rax,QWORD PTR [r15]
    0x222d69f: mov    rdi,r15
    0x222d6a2: call   QWORD PTR [rax+0x20]
    0x222d6a5: test   al,al
    0x222d6a7: je     222d6d1
    0x222d6a9: mov    rax,QWORD PTR [r15]
    0x222d6ac: xor    esi,esi
    0x222d6ae: mov    rdi,r15
    0x222d6b1: call   QWORD PTR [rax+0xf8]
    0x222d6b7: mov    rdi,r14
    0x222d6ba: mov    esi,eax
    0x222d6bc: call   1f38eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::AtRow(int) const@plt>
    0x222d6c1: test   rax,rax
    0x222d6c4: je     222d6d1
    0x222d6c6: mov    rdi,QWORD PTR [rbx]
    0x222d6c9: mov    rsi,rax
    0x222d6cc: call   1e47fb0 <GameCore::Definition::DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition*, GameCore::Definition::CivilizationLevel const*)@plt>
    0x222d6d1: mov    rax,QWORD PTR [r15]
    0x222d6d4: mov    rdi,r15
    0x222d6d7: call   QWORD PTR [rax+0x38]
    0x222d6da: add    rbx,0x8
    0x222d6de: cmp    r12,rbx
    0x222d6e1: jne    222d680
    0x222d6e3: mov    rdi,r15
    0x222d6e6: pop    rbx
    0x222d6e7: pop    r12
    0x222d6e9: pop    r13
    0x222d6eb: pop    r14
    0x222d6ed: pop    r15
    0x222d6ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d6f4: pop    rbx
    0x222d6f5: pop    r12
    0x222d6f7: pop    r13
    0x222d6f9: pop    r14
    0x222d6fb: pop    r15
    0x222d6fd: ret
    0x222d6fe: jmp    222d702
    0x222d700: jmp    222d702
    0x222d702: mov    rbx,rax
    0x222d705: mov    rdi,r15
    0x222d708: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d70d: mov    rdi,rbx
    0x222d710: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222d620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder>
// XP2 pending 0x222d720
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> & referencedDefinitions) {
    /* XP2 assembly
    0x222d720: push   r15
    0x222d722: push   r14
    0x222d724: push   r13
    0x222d726: push   r12
    0x222d728: push   rbx
    0x222d729: mov    r14,rdx
    0x222d72c: mov    r12,rsi
    0x222d72f: mov    rbx,rdi
    0x222d732: mov    rax,QWORD PTR [rbx]
    0x222d735: mov    r15,QWORD PTR [rax+0x18]
    0x222d739: call   1e2e630 <GameCore::Definition::DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::GetPropertySql()@plt>
    0x222d73e: mov    edx,0xffffffff
    0x222d743: mov    rdi,rbx
    0x222d746: mov    rsi,rax
    0x222d749: call   r15
    0x222d74c: mov    r15,rax
    0x222d74f: test   r15,r15
    0x222d752: je     222d7f4
    0x222d758: mov    rdi,r12
    0x222d75b: call   1e16320 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::begin()@plt>
    0x222d760: mov    rbx,rax
    0x222d763: mov    rdi,r12
    0x222d766: call   1f751f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::end()@plt>
    0x222d76b: mov    r12,rax
    0x222d76e: cmp    rbx,r12
    0x222d771: je     222d7e3
    0x222d773: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222d780: mov    rax,QWORD PTR [r15]
    0x222d783: mov    r13,QWORD PTR [rax+0x68]
    0x222d787: mov    rdi,QWORD PTR [rbx]
    0x222d78a: call   1e036b0 <GameCore::Definition::DiplomaticTriggeredTransition::GetDatabaseRowId() const@plt>
    0x222d78f: mov    esi,0x1
    0x222d794: mov    rdi,r15
    0x222d797: mov    edx,eax
    0x222d799: call   r13
    0x222d79c: mov    rax,QWORD PTR [r15]
    0x222d79f: mov    rdi,r15
    0x222d7a2: call   QWORD PTR [rax+0x20]
    0x222d7a5: test   al,al
    0x222d7a7: je     222d7d1
    0x222d7a9: mov    rax,QWORD PTR [r15]
    0x222d7ac: xor    esi,esi
    0x222d7ae: mov    rdi,r15
    0x222d7b1: call   QWORD PTR [rax+0xf8]
    0x222d7b7: mov    rdi,r14
    0x222d7ba: mov    esi,eax
    0x222d7bc: call   1f38eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::AtRow(int) const@plt>
    0x222d7c1: test   rax,rax
    0x222d7c4: je     222d7d1
    0x222d7c6: mov    rdi,QWORD PTR [rbx]
    0x222d7c9: mov    rsi,rax
    0x222d7cc: call   1f19cd0 <GameCore::Definition::DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition*, GameCore::Definition::CivilizationLevel const*)@plt>
    0x222d7d1: mov    rax,QWORD PTR [r15]
    0x222d7d4: mov    rdi,r15
    0x222d7d7: call   QWORD PTR [rax+0x38]
    0x222d7da: add    rbx,0x8
    0x222d7de: cmp    r12,rbx
    0x222d7e1: jne    222d780
    0x222d7e3: mov    rdi,r15
    0x222d7e6: pop    rbx
    0x222d7e7: pop    r12
    0x222d7e9: pop    r13
    0x222d7eb: pop    r14
    0x222d7ed: pop    r15
    0x222d7ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d7f4: pop    rbx
    0x222d7f5: pop    r12
    0x222d7f7: pop    r13
    0x222d7f9: pop    r14
    0x222d7fb: pop    r15
    0x222d7fd: ret
    0x222d7fe: jmp    222d802
    0x222d800: jmp    222d802
    0x222d802: mov    rbx,rax
    0x222d805: mov    rdi,r15
    0x222d808: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d80d: mov    rdi,rbx
    0x222d810: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222d720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder>
// XP2 pending 0x222d820
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & referencedDefinitions) {
    /* XP2 assembly
    0x222d820: push   r15
    0x222d822: push   r14
    0x222d824: push   r13
    0x222d826: push   r12
    0x222d828: push   rbx
    0x222d829: mov    r14,rdx
    0x222d82c: mov    r12,rsi
    0x222d82f: mov    rbx,rdi
    0x222d832: mov    rax,QWORD PTR [rbx]
    0x222d835: mov    r15,QWORD PTR [rax+0x18]
    0x222d839: call   1e21660 <GameCore::Definition::DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::GetPropertySql()@plt>
    0x222d83e: mov    edx,0xffffffff
    0x222d843: mov    rdi,rbx
    0x222d846: mov    rsi,rax
    0x222d849: call   r15
    0x222d84c: mov    r15,rax
    0x222d84f: test   r15,r15
    0x222d852: je     222d8f4
    0x222d858: mov    rdi,r12
    0x222d85b: call   1e16320 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::begin()@plt>
    0x222d860: mov    rbx,rax
    0x222d863: mov    rdi,r12
    0x222d866: call   1f751f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::end()@plt>
    0x222d86b: mov    r12,rax
    0x222d86e: cmp    rbx,r12
    0x222d871: je     222d8e3
    0x222d873: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222d880: mov    rax,QWORD PTR [r15]
    0x222d883: mov    r13,QWORD PTR [rax+0x68]
    0x222d887: mov    rdi,QWORD PTR [rbx]
    0x222d88a: call   1e036b0 <GameCore::Definition::DiplomaticTriggeredTransition::GetDatabaseRowId() const@plt>
    0x222d88f: mov    esi,0x1
    0x222d894: mov    rdi,r15
    0x222d897: mov    edx,eax
    0x222d899: call   r13
    0x222d89c: mov    rax,QWORD PTR [r15]
    0x222d89f: mov    rdi,r15
    0x222d8a2: call   QWORD PTR [rax+0x20]
    0x222d8a5: test   al,al
    0x222d8a7: je     222d8d1
    0x222d8a9: mov    rax,QWORD PTR [r15]
    0x222d8ac: xor    esi,esi
    0x222d8ae: mov    rdi,r15
    0x222d8b1: call   QWORD PTR [rax+0xf8]
    0x222d8b7: mov    rdi,r14
    0x222d8ba: mov    esi,eax
    0x222d8bc: call   1fa4f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::AtRow(int) const@plt>
    0x222d8c1: test   rax,rax
    0x222d8c4: je     222d8d1
    0x222d8c6: mov    rdi,QWORD PTR [rbx]
    0x222d8c9: mov    rsi,rax
    0x222d8cc: call   1eb0820 <GameCore::Definition::DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition*, GameCore::Definition::DiplomaticState const*)@plt>
    0x222d8d1: mov    rax,QWORD PTR [r15]
    0x222d8d4: mov    rdi,r15
    0x222d8d7: call   QWORD PTR [rax+0x38]
    0x222d8da: add    rbx,0x8
    0x222d8de: cmp    r12,rbx
    0x222d8e1: jne    222d880
    0x222d8e3: mov    rdi,r15
    0x222d8e6: pop    rbx
    0x222d8e7: pop    r12
    0x222d8e9: pop    r13
    0x222d8eb: pop    r14
    0x222d8ed: pop    r15
    0x222d8ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d8f4: pop    rbx
    0x222d8f5: pop    r12
    0x222d8f7: pop    r13
    0x222d8f9: pop    r14
    0x222d8fb: pop    r15
    0x222d8fd: ret
    0x222d8fe: jmp    222d902
    0x222d900: jmp    222d902
    0x222d902: mov    rbx,rax
    0x222d905: mov    rdi,r15
    0x222d908: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d90d: mov    rdi,rbx
    0x222d910: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222d820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder>
// XP2 pending 0x222d920
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> & referencedDefinitions) {
    /* XP2 assembly
    0x222d920: push   r15
    0x222d922: push   r14
    0x222d924: push   r13
    0x222d926: push   r12
    0x222d928: push   rbx
    0x222d929: mov    r14,rdx
    0x222d92c: mov    r12,rsi
    0x222d92f: mov    rbx,rdi
    0x222d932: mov    rax,QWORD PTR [rbx]
    0x222d935: mov    r15,QWORD PTR [rax+0x18]
    0x222d939: call   1eebee0 <GameCore::Definition::DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::GetPropertySql()@plt>
    0x222d93e: mov    edx,0xffffffff
    0x222d943: mov    rdi,rbx
    0x222d946: mov    rsi,rax
    0x222d949: call   r15
    0x222d94c: mov    r15,rax
    0x222d94f: test   r15,r15
    0x222d952: je     222d9f4
    0x222d958: mov    rdi,r12
    0x222d95b: call   1e16320 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::begin()@plt>
    0x222d960: mov    rbx,rax
    0x222d963: mov    rdi,r12
    0x222d966: call   1f751f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::end()@plt>
    0x222d96b: mov    r12,rax
    0x222d96e: cmp    rbx,r12
    0x222d971: je     222d9e3
    0x222d973: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222d980: mov    rax,QWORD PTR [r15]
    0x222d983: mov    r13,QWORD PTR [rax+0x68]
    0x222d987: mov    rdi,QWORD PTR [rbx]
    0x222d98a: call   1e036b0 <GameCore::Definition::DiplomaticTriggeredTransition::GetDatabaseRowId() const@plt>
    0x222d98f: mov    esi,0x1
    0x222d994: mov    rdi,r15
    0x222d997: mov    edx,eax
    0x222d999: call   r13
    0x222d99c: mov    rax,QWORD PTR [r15]
    0x222d99f: mov    rdi,r15
    0x222d9a2: call   QWORD PTR [rax+0x20]
    0x222d9a5: test   al,al
    0x222d9a7: je     222d9d1
    0x222d9a9: mov    rax,QWORD PTR [r15]
    0x222d9ac: xor    esi,esi
    0x222d9ae: mov    rdi,r15
    0x222d9b1: call   QWORD PTR [rax+0xf8]
    0x222d9b7: mov    rdi,r14
    0x222d9ba: mov    esi,eax
    0x222d9bc: call   1edddd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::AtRow(int) const@plt>
    0x222d9c1: test   rax,rax
    0x222d9c4: je     222d9d1
    0x222d9c6: mov    rdi,QWORD PTR [rbx]
    0x222d9c9: mov    rsi,rax
    0x222d9cc: call   1f14650 <GameCore::Definition::DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition*, GameCore::Definition::DiplomaticTrigger const*)@plt>
    0x222d9d1: mov    rax,QWORD PTR [r15]
    0x222d9d4: mov    rdi,r15
    0x222d9d7: call   QWORD PTR [rax+0x38]
    0x222d9da: add    rbx,0x8
    0x222d9de: cmp    r12,rbx
    0x222d9e1: jne    222d980
    0x222d9e3: mov    rdi,r15
    0x222d9e6: pop    rbx
    0x222d9e7: pop    r12
    0x222d9e9: pop    r13
    0x222d9eb: pop    r14
    0x222d9ed: pop    r15
    0x222d9ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222d9f4: pop    rbx
    0x222d9f5: pop    r12
    0x222d9f7: pop    r13
    0x222d9f9: pop    r14
    0x222d9fb: pop    r15
    0x222d9fd: ret
    0x222d9fe: jmp    222da02
    0x222da00: jmp    222da02
    0x222da02: mov    rbx,rax
    0x222da05: mov    rdi,r15
    0x222da08: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222da0d: mov    rdi,rbx
    0x222da10: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222d920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder>
// XP2 pending 0x222da90
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & referencedDefinitions) {
    /* XP2 assembly
    0x222da90: push   r15
    0x222da92: push   r14
    0x222da94: push   r13
    0x222da96: push   r12
    0x222da98: push   rbx
    0x222da99: mov    r14,rdx
    0x222da9c: mov    r12,rsi
    0x222da9f: mov    rbx,rdi
    0x222daa2: mov    rax,QWORD PTR [rbx]
    0x222daa5: mov    r15,QWORD PTR [rax+0x18]
    0x222daa9: call   1e7c880 <GameCore::Definition::DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::GetPropertySql()@plt>
    0x222daae: mov    edx,0xffffffff
    0x222dab3: mov    rdi,rbx
    0x222dab6: mov    rsi,rax
    0x222dab9: call   r15
    0x222dabc: mov    r15,rax
    0x222dabf: test   r15,r15
    0x222dac2: je     222db64
    0x222dac8: mov    rdi,r12
    0x222dacb: call   1f9bc60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>::begin()@plt>
    0x222dad0: mov    rbx,rax
    0x222dad3: mov    rdi,r12
    0x222dad6: call   1f80fe0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>::end()@plt>
    0x222dadb: mov    r12,rax
    0x222dade: cmp    rbx,r12
    0x222dae1: je     222db53
    0x222dae3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222daf0: mov    rax,QWORD PTR [r15]
    0x222daf3: mov    r13,QWORD PTR [rax+0x68]
    0x222daf7: mov    rdi,QWORD PTR [rbx]
    0x222dafa: call   1e5b590 <GameCore::Definition::DiplomaticTriggers_RequiredState::GetDatabaseRowId() const@plt>
    0x222daff: mov    esi,0x1
    0x222db04: mov    rdi,r15
    0x222db07: mov    edx,eax
    0x222db09: call   r13
    0x222db0c: mov    rax,QWORD PTR [r15]
    0x222db0f: mov    rdi,r15
    0x222db12: call   QWORD PTR [rax+0x20]
    0x222db15: test   al,al
    0x222db17: je     222db41
    0x222db19: mov    rax,QWORD PTR [r15]
    0x222db1c: xor    esi,esi
    0x222db1e: mov    rdi,r15
    0x222db21: call   QWORD PTR [rax+0xf8]
    0x222db27: mov    rdi,r14
    0x222db2a: mov    esi,eax
    0x222db2c: call   1fa4f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::AtRow(int) const@plt>
    0x222db31: test   rax,rax
    0x222db34: je     222db41
    0x222db36: mov    rdi,QWORD PTR [rbx]
    0x222db39: mov    rsi,rax
    0x222db3c: call   1e4ba90 <GameCore::Definition::DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggers_RequiredState*, GameCore::Definition::DiplomaticState const*)@plt>
    0x222db41: mov    rax,QWORD PTR [r15]
    0x222db44: mov    rdi,r15
    0x222db47: call   QWORD PTR [rax+0x38]
    0x222db4a: add    rbx,0x8
    0x222db4e: cmp    r12,rbx
    0x222db51: jne    222daf0
    0x222db53: mov    rdi,r15
    0x222db56: pop    rbx
    0x222db57: pop    r12
    0x222db59: pop    r13
    0x222db5b: pop    r14
    0x222db5d: pop    r15
    0x222db5f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222db64: pop    rbx
    0x222db65: pop    r12
    0x222db67: pop    r13
    0x222db69: pop    r14
    0x222db6b: pop    r15
    0x222db6d: ret
    0x222db6e: jmp    222db72
    0x222db70: jmp    222db72
    0x222db72: mov    rbx,rax
    0x222db75: mov    rdi,r15
    0x222db78: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222db7d: mov    rdi,rbx
    0x222db80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222da90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder>
// XP2 pending 0x222dd00
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & referencedDefinitions) {
    /* XP2 assembly
    0x222dd00: push   r15
    0x222dd02: push   r14
    0x222dd04: push   r13
    0x222dd06: push   r12
    0x222dd08: push   rbx
    0x222dd09: mov    r14,rdx
    0x222dd0c: mov    r12,rsi
    0x222dd0f: mov    rbx,rdi
    0x222dd12: mov    rax,QWORD PTR [rbx]
    0x222dd15: mov    r15,QWORD PTR [rax+0x18]
    0x222dd19: call   1f33990 <GameCore::Definition::DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder::GetPropertySql()@plt>
    0x222dd1e: mov    edx,0xffffffff
    0x222dd23: mov    rdi,rbx
    0x222dd26: mov    rsi,rax
    0x222dd29: call   r15
    0x222dd2c: mov    r15,rax
    0x222dd2f: test   r15,r15
    0x222dd32: je     222ddd4
    0x222dd38: mov    rdi,r12
    0x222dd3b: call   1ef7800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::begin()@plt>
    0x222dd40: mov    rbx,rax
    0x222dd43: mov    rdi,r12
    0x222dd46: call   1f54480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::end()@plt>
    0x222dd4b: mov    r12,rax
    0x222dd4e: cmp    rbx,r12
    0x222dd51: je     222ddc3
    0x222dd53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222dd60: mov    rax,QWORD PTR [r15]
    0x222dd63: mov    r13,QWORD PTR [rax+0x68]
    0x222dd67: mov    rdi,QWORD PTR [rbx]
    0x222dd6a: call   1f24d40 <GameCore::Definition::DiplomaticVisibilitySource::GetDatabaseRowId() const@plt>
    0x222dd6f: mov    esi,0x1
    0x222dd74: mov    rdi,r15
    0x222dd77: mov    edx,eax
    0x222dd79: call   r13
    0x222dd7c: mov    rax,QWORD PTR [r15]
    0x222dd7f: mov    rdi,r15
    0x222dd82: call   QWORD PTR [rax+0x20]
    0x222dd85: test   al,al
    0x222dd87: je     222ddb1
    0x222dd89: mov    rax,QWORD PTR [r15]
    0x222dd8c: xor    esi,esi
    0x222dd8e: mov    rdi,r15
    0x222dd91: call   QWORD PTR [rax+0xf8]
    0x222dd97: mov    rdi,r14
    0x222dd9a: mov    esi,eax
    0x222dd9c: call   1f74840 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::AtRow(int) const@plt>
    0x222dda1: test   rax,rax
    0x222dda4: je     222ddb1
    0x222dda6: mov    rdi,QWORD PTR [rbx]
    0x222dda9: mov    rsi,rax
    0x222ddac: call   1e8ba30 <GameCore::Definition::DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource*, GameCore::Definition::GreatPersonIndividual const*)@plt>
    0x222ddb1: mov    rax,QWORD PTR [r15]
    0x222ddb4: mov    rdi,r15
    0x222ddb7: call   QWORD PTR [rax+0x38]
    0x222ddba: add    rbx,0x8
    0x222ddbe: cmp    r12,rbx
    0x222ddc1: jne    222dd60
    0x222ddc3: mov    rdi,r15
    0x222ddc6: pop    rbx
    0x222ddc7: pop    r12
    0x222ddc9: pop    r13
    0x222ddcb: pop    r14
    0x222ddcd: pop    r15
    0x222ddcf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ddd4: pop    rbx
    0x222ddd5: pop    r12
    0x222ddd7: pop    r13
    0x222ddd9: pop    r14
    0x222dddb: pop    r15
    0x222dddd: ret
    0x222ddde: jmp    222dde2
    0x222dde0: jmp    222dde2
    0x222dde2: mov    rbx,rax
    0x222dde5: mov    rdi,r15
    0x222dde8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222dded: mov    rdi,rbx
    0x222ddf0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222dd00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder>
// XP2 pending 0x222de00
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x222de00: push   r15
    0x222de02: push   r14
    0x222de04: push   r13
    0x222de06: push   r12
    0x222de08: push   rbx
    0x222de09: mov    r14,rdx
    0x222de0c: mov    r12,rsi
    0x222de0f: mov    rbx,rdi
    0x222de12: mov    rax,QWORD PTR [rbx]
    0x222de15: mov    r15,QWORD PTR [rax+0x18]
    0x222de19: call   1f6bfc0 <GameCore::Definition::DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x222de1e: mov    edx,0xffffffff
    0x222de23: mov    rdi,rbx
    0x222de26: mov    rsi,rax
    0x222de29: call   r15
    0x222de2c: mov    r15,rax
    0x222de2f: test   r15,r15
    0x222de32: je     222ded4
    0x222de38: mov    rdi,r12
    0x222de3b: call   1ef7800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::begin()@plt>
    0x222de40: mov    rbx,rax
    0x222de43: mov    rdi,r12
    0x222de46: call   1f54480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::end()@plt>
    0x222de4b: mov    r12,rax
    0x222de4e: cmp    rbx,r12
    0x222de51: je     222dec3
    0x222de53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222de60: mov    rax,QWORD PTR [r15]
    0x222de63: mov    r13,QWORD PTR [rax+0x68]
    0x222de67: mov    rdi,QWORD PTR [rbx]
    0x222de6a: call   1f24d40 <GameCore::Definition::DiplomaticVisibilitySource::GetDatabaseRowId() const@plt>
    0x222de6f: mov    esi,0x1
    0x222de74: mov    rdi,r15
    0x222de77: mov    edx,eax
    0x222de79: call   r13
    0x222de7c: mov    rax,QWORD PTR [r15]
    0x222de7f: mov    rdi,r15
    0x222de82: call   QWORD PTR [rax+0x20]
    0x222de85: test   al,al
    0x222de87: je     222deb1
    0x222de89: mov    rax,QWORD PTR [r15]
    0x222de8c: xor    esi,esi
    0x222de8e: mov    rdi,r15
    0x222de91: call   QWORD PTR [rax+0xf8]
    0x222de97: mov    rdi,r14
    0x222de9a: mov    esi,eax
    0x222de9c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x222dea1: test   rax,rax
    0x222dea4: je     222deb1
    0x222dea6: mov    rdi,QWORD PTR [rbx]
    0x222dea9: mov    rsi,rax
    0x222deac: call   1e7f000 <GameCore::Definition::DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource*, GameCore::Definition::Technology const*)@plt>
    0x222deb1: mov    rax,QWORD PTR [r15]
    0x222deb4: mov    rdi,r15
    0x222deb7: call   QWORD PTR [rax+0x38]
    0x222deba: add    rbx,0x8
    0x222debe: cmp    r12,rbx
    0x222dec1: jne    222de60
    0x222dec3: mov    rdi,r15
    0x222dec6: pop    rbx
    0x222dec7: pop    r12
    0x222dec9: pop    r13
    0x222decb: pop    r14
    0x222decd: pop    r15
    0x222decf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ded4: pop    rbx
    0x222ded5: pop    r12
    0x222ded7: pop    r13
    0x222ded9: pop    r14
    0x222dedb: pop    r15
    0x222dedd: ret
    0x222dede: jmp    222dee2
    0x222dee0: jmp    222dee2
    0x222dee2: mov    rbx,rax
    0x222dee5: mov    rdi,r15
    0x222dee8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222deed: mov    rdi,rbx
    0x222def0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222de00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourceTraitReferencePropertyBuilder>
// XP2 pending 0x222df00
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourceTraitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions) {
    /* XP2 assembly
    0x222df00: push   r15
    0x222df02: push   r14
    0x222df04: push   r13
    0x222df06: push   r12
    0x222df08: push   rbx
    0x222df09: mov    r14,rdx
    0x222df0c: mov    r12,rsi
    0x222df0f: mov    rbx,rdi
    0x222df12: mov    rax,QWORD PTR [rbx]
    0x222df15: mov    r15,QWORD PTR [rax+0x18]
    0x222df19: call   1e6c130 <GameCore::Definition::DiplomaticVisibilitySourceTraitReferencePropertyBuilder::GetPropertySql()@plt>
    0x222df1e: mov    edx,0xffffffff
    0x222df23: mov    rdi,rbx
    0x222df26: mov    rsi,rax
    0x222df29: call   r15
    0x222df2c: mov    r15,rax
    0x222df2f: test   r15,r15
    0x222df32: je     222dfd4
    0x222df38: mov    rdi,r12
    0x222df3b: call   1ef7800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::begin()@plt>
    0x222df40: mov    rbx,rax
    0x222df43: mov    rdi,r12
    0x222df46: call   1f54480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::end()@plt>
    0x222df4b: mov    r12,rax
    0x222df4e: cmp    rbx,r12
    0x222df51: je     222dfc3
    0x222df53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222df60: mov    rax,QWORD PTR [r15]
    0x222df63: mov    r13,QWORD PTR [rax+0x68]
    0x222df67: mov    rdi,QWORD PTR [rbx]
    0x222df6a: call   1f24d40 <GameCore::Definition::DiplomaticVisibilitySource::GetDatabaseRowId() const@plt>
    0x222df6f: mov    esi,0x1
    0x222df74: mov    rdi,r15
    0x222df77: mov    edx,eax
    0x222df79: call   r13
    0x222df7c: mov    rax,QWORD PTR [r15]
    0x222df7f: mov    rdi,r15
    0x222df82: call   QWORD PTR [rax+0x20]
    0x222df85: test   al,al
    0x222df87: je     222dfb1
    0x222df89: mov    rax,QWORD PTR [r15]
    0x222df8c: xor    esi,esi
    0x222df8e: mov    rdi,r15
    0x222df91: call   QWORD PTR [rax+0xf8]
    0x222df97: mov    rdi,r14
    0x222df9a: mov    esi,eax
    0x222df9c: call   1f5d680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int) const@plt>
    0x222dfa1: test   rax,rax
    0x222dfa4: je     222dfb1
    0x222dfa6: mov    rdi,QWORD PTR [rbx]
    0x222dfa9: mov    rsi,rax
    0x222dfac: call   1ebfea0 <GameCore::Definition::DiplomaticVisibilitySourceTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource*, GameCore::Definition::Trait const*)@plt>
    0x222dfb1: mov    rax,QWORD PTR [r15]
    0x222dfb4: mov    rdi,r15
    0x222dfb7: call   QWORD PTR [rax+0x38]
    0x222dfba: add    rbx,0x8
    0x222dfbe: cmp    r12,rbx
    0x222dfc1: jne    222df60
    0x222dfc3: mov    rdi,r15
    0x222dfc6: pop    rbx
    0x222dfc7: pop    r12
    0x222dfc9: pop    r13
    0x222dfcb: pop    r14
    0x222dfcd: pop    r15
    0x222dfcf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222dfd4: pop    rbx
    0x222dfd5: pop    r12
    0x222dfd7: pop    r13
    0x222dfd9: pop    r14
    0x222dfdb: pop    r15
    0x222dfdd: ret
    0x222dfde: jmp    222dfe2
    0x222dfe0: jmp    222dfe2
    0x222dfe2: mov    rbx,rax
    0x222dfe5: mov    rdi,r15
    0x222dfe8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222dfed: mov    rdi,rbx
    0x222dff0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222df00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder>
// XP2 pending 0x222e070
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions) {
    /* XP2 assembly
    0x222e070: push   r15
    0x222e072: push   r14
    0x222e074: push   r13
    0x222e076: push   r12
    0x222e078: push   rbx
    0x222e079: mov    r14,rdx
    0x222e07c: mov    r12,rsi
    0x222e07f: mov    rbx,rdi
    0x222e082: mov    rax,QWORD PTR [rbx]
    0x222e085: mov    r15,QWORD PTR [rax+0x18]
    0x222e089: call   1f87f30 <GameCore::Definition::DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::GetPropertySql()@plt>
    0x222e08e: mov    edx,0xffffffff
    0x222e093: mov    rdi,rbx
    0x222e096: mov    rsi,rax
    0x222e099: call   r15
    0x222e09c: mov    r15,rax
    0x222e09f: test   r15,r15
    0x222e0a2: je     222e144
    0x222e0a8: mov    rdi,r12
    0x222e0ab: call   1f7a1e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::begin()@plt>
    0x222e0b0: mov    rbx,rax
    0x222e0b3: mov    rdi,r12
    0x222e0b6: call   1f3fd20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::end()@plt>
    0x222e0bb: mov    r12,rax
    0x222e0be: cmp    rbx,r12
    0x222e0c1: je     222e133
    0x222e0c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222e0d0: mov    rax,QWORD PTR [r15]
    0x222e0d3: mov    r13,QWORD PTR [rax+0x68]
    0x222e0d7: mov    rdi,QWORD PTR [rbx]
    0x222e0da: call   1fa0250 <GameCore::Definition::DiplomaticVisibilitySource_XP1::GetDatabaseRowId() const@plt>
    0x222e0df: mov    esi,0x1
    0x222e0e4: mov    rdi,r15
    0x222e0e7: mov    edx,eax
    0x222e0e9: call   r13
    0x222e0ec: mov    rax,QWORD PTR [r15]
    0x222e0ef: mov    rdi,r15
    0x222e0f2: call   QWORD PTR [rax+0x20]
    0x222e0f5: test   al,al
    0x222e0f7: je     222e121
    0x222e0f9: mov    rax,QWORD PTR [r15]
    0x222e0fc: xor    esi,esi
    0x222e0fe: mov    rdi,r15
    0x222e101: call   QWORD PTR [rax+0xf8]
    0x222e107: mov    rdi,r14
    0x222e10a: mov    esi,eax
    0x222e10c: call   1f5d680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int) const@plt>
    0x222e111: test   rax,rax
    0x222e114: je     222e121
    0x222e116: mov    rdi,QWORD PTR [rbx]
    0x222e119: mov    rsi,rax
    0x222e11c: call   1e76410 <GameCore::Definition::DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource_XP1*, GameCore::Definition::Trait const*)@plt>
    0x222e121: mov    rax,QWORD PTR [r15]
    0x222e124: mov    rdi,r15
    0x222e127: call   QWORD PTR [rax+0x38]
    0x222e12a: add    rbx,0x8
    0x222e12e: cmp    r12,rbx
    0x222e131: jne    222e0d0
    0x222e133: mov    rdi,r15
    0x222e136: pop    rbx
    0x222e137: pop    r12
    0x222e139: pop    r13
    0x222e13b: pop    r14
    0x222e13d: pop    r15
    0x222e13f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222e144: pop    rbx
    0x222e145: pop    r12
    0x222e147: pop    r13
    0x222e149: pop    r14
    0x222e14b: pop    r15
    0x222e14d: ret
    0x222e14e: jmp    222e152
    0x222e150: jmp    222e152
    0x222e152: mov    rbx,rax
    0x222e155: mov    rdi,r15
    0x222e158: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222e15d: mov    rdi,rbx
    0x222e160: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222e070";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder>
// XP2 pending 0x222e370
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & referencedDefinitions) {
    /* XP2 assembly
    0x222e370: push   r15
    0x222e372: push   r14
    0x222e374: push   r13
    0x222e376: push   r12
    0x222e378: push   rbx
    0x222e379: mov    r14,rdx
    0x222e37c: mov    r12,rsi
    0x222e37f: mov    rbx,rdi
    0x222e382: mov    rax,QWORD PTR [rbx]
    0x222e385: mov    r15,QWORD PTR [rax+0x18]
    0x222e389: call   1fa3380 <GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder::GetPropertySql()@plt>
    0x222e38e: mov    edx,0xffffffff
    0x222e393: mov    rdi,rbx
    0x222e396: mov    rsi,rax
    0x222e399: call   r15
    0x222e39c: mov    r15,rax
    0x222e39f: test   r15,r15
    0x222e3a2: je     222e444
    0x222e3a8: mov    rdi,r12
    0x222e3ab: call   1f6c9b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::begin()@plt>
    0x222e3b0: mov    rbx,rax
    0x222e3b3: mov    rdi,r12
    0x222e3b6: call   1faf950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::end()@plt>
    0x222e3bb: mov    r12,rax
    0x222e3be: cmp    rbx,r12
    0x222e3c1: je     222e433
    0x222e3c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222e3d0: mov    rax,QWORD PTR [r15]
    0x222e3d3: mov    r13,QWORD PTR [rax+0x68]
    0x222e3d7: mov    rdi,QWORD PTR [rbx]
    0x222e3da: call   1e3b7c0 <GameCore::Definition::Discussion::GetDatabaseRowId() const@plt>
    0x222e3df: mov    esi,0x1
    0x222e3e4: mov    rdi,r15
    0x222e3e7: mov    edx,eax
    0x222e3e9: call   r13
    0x222e3ec: mov    rax,QWORD PTR [r15]
    0x222e3ef: mov    rdi,r15
    0x222e3f2: call   QWORD PTR [rax+0x20]
    0x222e3f5: test   al,al
    0x222e3f7: je     222e421
    0x222e3f9: mov    rax,QWORD PTR [r15]
    0x222e3fc: xor    esi,esi
    0x222e3fe: mov    rdi,r15
    0x222e401: call   QWORD PTR [rax+0xf8]
    0x222e407: mov    rdi,r14
    0x222e40a: mov    esi,eax
    0x222e40c: call   1f5e410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::AtRow(int) const@plt>
    0x222e411: test   rax,rax
    0x222e414: je     222e421
    0x222e416: mov    rdi,QWORD PTR [rbx]
    0x222e419: mov    rsi,rax
    0x222e41c: call   1e5dd10 <GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Discussion*, GameCore::Definition::EmergencyAlliance const*)@plt>
    0x222e421: mov    rax,QWORD PTR [r15]
    0x222e424: mov    rdi,r15
    0x222e427: call   QWORD PTR [rax+0x38]
    0x222e42a: add    rbx,0x8
    0x222e42e: cmp    r12,rbx
    0x222e431: jne    222e3d0
    0x222e433: mov    rdi,r15
    0x222e436: pop    rbx
    0x222e437: pop    r12
    0x222e439: pop    r13
    0x222e43b: pop    r14
    0x222e43d: pop    r15
    0x222e43f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222e444: pop    rbx
    0x222e445: pop    r12
    0x222e447: pop    r13
    0x222e449: pop    r14
    0x222e44b: pop    r15
    0x222e44d: ret
    0x222e44e: jmp    222e452
    0x222e450: jmp    222e452
    0x222e452: mov    rbx,rax
    0x222e455: mov    rdi,r15
    0x222e458: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222e45d: mov    rdi,rbx
    0x222e460: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222e370";
}
#endif // XP2 scaffold
