
#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCaptureBecomeUnitReferencePropertyBuilder>
// XP2 pending 0x22756f0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCaptureBecomeUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x22756f0: push   r15
    0x22756f2: push   r14
    0x22756f4: push   r13
    0x22756f6: push   r12
    0x22756f8: push   rbx
    0x22756f9: mov    r14,rdx
    0x22756fc: mov    r12,rsi
    0x22756ff: mov    rbx,rdi
    0x2275702: mov    rax,QWORD PTR [rbx]
    0x2275705: mov    r15,QWORD PTR [rax+0x18]
    0x2275709: call   1e404f0 <GameCore::Definition::UnitCaptureBecomeUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x227570e: mov    edx,0xffffffff
    0x2275713: mov    rdi,rbx
    0x2275716: mov    rsi,rax
    0x2275719: call   r15
    0x227571c: mov    r15,rax
    0x227571f: test   r15,r15
    0x2275722: je     22757c4
    0x2275728: mov    rdi,r12
    0x227572b: call   1f08ea0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::begin()@plt>
    0x2275730: mov    rbx,rax
    0x2275733: mov    rdi,r12
    0x2275736: call   1f1c200 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::end()@plt>
    0x227573b: mov    r12,rax
    0x227573e: cmp    rbx,r12
    0x2275741: je     22757b3
    0x2275743: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2275750: mov    rax,QWORD PTR [r15]
    0x2275753: mov    r13,QWORD PTR [rax+0x68]
    0x2275757: mov    rdi,QWORD PTR [rbx]
    0x227575a: call   1e756b0 <GameCore::Definition::UnitCapture::GetDatabaseRowId() const@plt>
    0x227575f: mov    esi,0x1
    0x2275764: mov    rdi,r15
    0x2275767: mov    edx,eax
    0x2275769: call   r13
    0x227576c: mov    rax,QWORD PTR [r15]
    0x227576f: mov    rdi,r15
    0x2275772: call   QWORD PTR [rax+0x20]
    0x2275775: test   al,al
    0x2275777: je     22757a1
    0x2275779: mov    rax,QWORD PTR [r15]
    0x227577c: xor    esi,esi
    0x227577e: mov    rdi,r15
    0x2275781: call   QWORD PTR [rax+0xf8]
    0x2275787: mov    rdi,r14
    0x227578a: mov    esi,eax
    0x227578c: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2275791: test   rax,rax
    0x2275794: je     22757a1
    0x2275796: mov    rdi,QWORD PTR [rbx]
    0x2275799: mov    rsi,rax
    0x227579c: call   1ef63c0 <GameCore::Definition::UnitCaptureBecomeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCapture*, GameCore::Definition::Unit const*)@plt>
    0x22757a1: mov    rax,QWORD PTR [r15]
    0x22757a4: mov    rdi,r15
    0x22757a7: call   QWORD PTR [rax+0x38]
    0x22757aa: add    rbx,0x8
    0x22757ae: cmp    r12,rbx
    0x22757b1: jne    2275750
    0x22757b3: mov    rdi,r15
    0x22757b6: pop    rbx
    0x22757b7: pop    r12
    0x22757b9: pop    r13
    0x22757bb: pop    r14
    0x22757bd: pop    r15
    0x22757bf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22757c4: pop    rbx
    0x22757c5: pop    r12
    0x22757c7: pop    r13
    0x22757c9: pop    r14
    0x22757cb: pop    r15
    0x22757cd: ret
    0x22757ce: jmp    22757d2
    0x22757d0: jmp    22757d2
    0x22757d2: mov    rbx,rax
    0x22757d5: mov    rdi,r15
    0x22757d8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22757dd: mov    rdi,rbx
    0x22757e0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22756f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCommandPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x22759e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCommandPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x22759e0: push   r15
    0x22759e2: push   r14
    0x22759e4: push   r13
    0x22759e6: push   r12
    0x22759e8: push   rbx
    0x22759e9: mov    r14,rdx
    0x22759ec: mov    r12,rsi
    0x22759ef: mov    rbx,rdi
    0x22759f2: mov    rax,QWORD PTR [rbx]
    0x22759f5: mov    r15,QWORD PTR [rax+0x18]
    0x22759f9: call   1eb3320 <GameCore::Definition::UnitCommandPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x22759fe: mov    edx,0xffffffff
    0x2275a03: mov    rdi,rbx
    0x2275a06: mov    rsi,rax
    0x2275a09: call   r15
    0x2275a0c: mov    r15,rax
    0x2275a0f: test   r15,r15
    0x2275a12: je     2275ab4
    0x2275a18: mov    rdi,r12
    0x2275a1b: call   1e53aa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::begin()@plt>
    0x2275a20: mov    rbx,rax
    0x2275a23: mov    rdi,r12
    0x2275a26: call   1eaecd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::end()@plt>
    0x2275a2b: mov    r12,rax
    0x2275a2e: cmp    rbx,r12
    0x2275a31: je     2275aa3
    0x2275a33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2275a40: mov    rax,QWORD PTR [r15]
    0x2275a43: mov    r13,QWORD PTR [rax+0x68]
    0x2275a47: mov    rdi,QWORD PTR [rbx]
    0x2275a4a: call   1e5a890 <GameCore::Definition::UnitCommand::GetDatabaseRowId() const@plt>
    0x2275a4f: mov    esi,0x1
    0x2275a54: mov    rdi,r15
    0x2275a57: mov    edx,eax
    0x2275a59: call   r13
    0x2275a5c: mov    rax,QWORD PTR [r15]
    0x2275a5f: mov    rdi,r15
    0x2275a62: call   QWORD PTR [rax+0x20]
    0x2275a65: test   al,al
    0x2275a67: je     2275a91
    0x2275a69: mov    rax,QWORD PTR [r15]
    0x2275a6c: xor    esi,esi
    0x2275a6e: mov    rdi,r15
    0x2275a71: call   QWORD PTR [rax+0xf8]
    0x2275a77: mov    rdi,r14
    0x2275a7a: mov    esi,eax
    0x2275a7c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2275a81: test   rax,rax
    0x2275a84: je     2275a91
    0x2275a86: mov    rdi,QWORD PTR [rbx]
    0x2275a89: mov    rsi,rax
    0x2275a8c: call   1e8fc50 <GameCore::Definition::UnitCommandPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCommand*, GameCore::Definition::Civic const*)@plt>
    0x2275a91: mov    rax,QWORD PTR [r15]
    0x2275a94: mov    rdi,r15
    0x2275a97: call   QWORD PTR [rax+0x38]
    0x2275a9a: add    rbx,0x8
    0x2275a9e: cmp    r12,rbx
    0x2275aa1: jne    2275a40
    0x2275aa3: mov    rdi,r15
    0x2275aa6: pop    rbx
    0x2275aa7: pop    r12
    0x2275aa9: pop    r13
    0x2275aab: pop    r14
    0x2275aad: pop    r15
    0x2275aaf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2275ab4: pop    rbx
    0x2275ab5: pop    r12
    0x2275ab7: pop    r13
    0x2275ab9: pop    r14
    0x2275abb: pop    r15
    0x2275abd: ret
    0x2275abe: jmp    2275ac2
    0x2275ac0: jmp    2275ac2
    0x2275ac2: mov    rbx,rax
    0x2275ac5: mov    rdi,r15
    0x2275ac8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2275acd: mov    rdi,rbx
    0x2275ad0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22759e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCommandPrereqTechReferencePropertyBuilder>
// XP2 pending 0x2275ae0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCommandPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x2275ae0: push   r15
    0x2275ae2: push   r14
    0x2275ae4: push   r13
    0x2275ae6: push   r12
    0x2275ae8: push   rbx
    0x2275ae9: mov    r14,rdx
    0x2275aec: mov    r12,rsi
    0x2275aef: mov    rbx,rdi
    0x2275af2: mov    rax,QWORD PTR [rbx]
    0x2275af5: mov    r15,QWORD PTR [rax+0x18]
    0x2275af9: call   1f08870 <GameCore::Definition::UnitCommandPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x2275afe: mov    edx,0xffffffff
    0x2275b03: mov    rdi,rbx
    0x2275b06: mov    rsi,rax
    0x2275b09: call   r15
    0x2275b0c: mov    r15,rax
    0x2275b0f: test   r15,r15
    0x2275b12: je     2275bb4
    0x2275b18: mov    rdi,r12
    0x2275b1b: call   1e53aa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::begin()@plt>
    0x2275b20: mov    rbx,rax
    0x2275b23: mov    rdi,r12
    0x2275b26: call   1eaecd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::end()@plt>
    0x2275b2b: mov    r12,rax
    0x2275b2e: cmp    rbx,r12
    0x2275b31: je     2275ba3
    0x2275b33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2275b40: mov    rax,QWORD PTR [r15]
    0x2275b43: mov    r13,QWORD PTR [rax+0x68]
    0x2275b47: mov    rdi,QWORD PTR [rbx]
    0x2275b4a: call   1e5a890 <GameCore::Definition::UnitCommand::GetDatabaseRowId() const@plt>
    0x2275b4f: mov    esi,0x1
    0x2275b54: mov    rdi,r15
    0x2275b57: mov    edx,eax
    0x2275b59: call   r13
    0x2275b5c: mov    rax,QWORD PTR [r15]
    0x2275b5f: mov    rdi,r15
    0x2275b62: call   QWORD PTR [rax+0x20]
    0x2275b65: test   al,al
    0x2275b67: je     2275b91
    0x2275b69: mov    rax,QWORD PTR [r15]
    0x2275b6c: xor    esi,esi
    0x2275b6e: mov    rdi,r15
    0x2275b71: call   QWORD PTR [rax+0xf8]
    0x2275b77: mov    rdi,r14
    0x2275b7a: mov    esi,eax
    0x2275b7c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2275b81: test   rax,rax
    0x2275b84: je     2275b91
    0x2275b86: mov    rdi,QWORD PTR [rbx]
    0x2275b89: mov    rsi,rax
    0x2275b8c: call   1f3ba80 <GameCore::Definition::UnitCommandPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCommand*, GameCore::Definition::Technology const*)@plt>
    0x2275b91: mov    rax,QWORD PTR [r15]
    0x2275b94: mov    rdi,r15
    0x2275b97: call   QWORD PTR [rax+0x38]
    0x2275b9a: add    rbx,0x8
    0x2275b9e: cmp    r12,rbx
    0x2275ba1: jne    2275b40
    0x2275ba3: mov    rdi,r15
    0x2275ba6: pop    rbx
    0x2275ba7: pop    r12
    0x2275ba9: pop    r13
    0x2275bab: pop    r14
    0x2275bad: pop    r15
    0x2275baf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2275bb4: pop    rbx
    0x2275bb5: pop    r12
    0x2275bb7: pop    r13
    0x2275bb9: pop    r14
    0x2275bbb: pop    r15
    0x2275bbd: ret
    0x2275bbe: jmp    2275bc2
    0x2275bc0: jmp    2275bc2
    0x2275bc2: mov    rbx,rax
    0x2275bc5: mov    rdi,r15
    0x2275bc8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2275bcd: mov    rdi,rbx
    0x2275bd0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2275ae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder>
// XP2 pending 0x2274150
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x2274150: push   r15
    0x2274152: push   r14
    0x2274154: push   r13
    0x2274156: push   r12
    0x2274158: push   rbx
    0x2274159: mov    r14,rdx
    0x227415c: mov    r12,rsi
    0x227415f: mov    rbx,rdi
    0x2274162: mov    rax,QWORD PTR [rbx]
    0x2274165: mov    r15,QWORD PTR [rax+0x18]
    0x2274169: call   1e146c0 <GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x227416e: mov    edx,0xffffffff
    0x2274173: mov    rdi,rbx
    0x2274176: mov    rsi,rax
    0x2274179: call   r15
    0x227417c: mov    r15,rax
    0x227417f: test   r15,r15
    0x2274182: je     2274224
    0x2274188: mov    rdi,r12
    0x227418b: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2274190: mov    rbx,rax
    0x2274193: mov    rdi,r12
    0x2274196: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x227419b: mov    r12,rax
    0x227419e: cmp    rbx,r12
    0x22741a1: je     2274213
    0x22741a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22741b0: mov    rax,QWORD PTR [r15]
    0x22741b3: mov    r13,QWORD PTR [rax+0x68]
    0x22741b7: mov    rdi,QWORD PTR [rbx]
    0x22741ba: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x22741bf: mov    esi,0x1
    0x22741c4: mov    rdi,r15
    0x22741c7: mov    edx,eax
    0x22741c9: call   r13
    0x22741cc: mov    rax,QWORD PTR [r15]
    0x22741cf: mov    rdi,r15
    0x22741d2: call   QWORD PTR [rax+0x20]
    0x22741d5: test   al,al
    0x22741d7: je     2274201
    0x22741d9: mov    rax,QWORD PTR [r15]
    0x22741dc: xor    esi,esi
    0x22741de: mov    rdi,r15
    0x22741e1: call   QWORD PTR [rax+0xf8]
    0x22741e7: mov    rdi,r14
    0x22741ea: mov    esi,eax
    0x22741ec: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x22741f1: test   rax,rax
    0x22741f4: je     2274201
    0x22741f6: mov    rdi,QWORD PTR [rbx]
    0x22741f9: mov    rsi,rax
    0x22741fc: call   1e3f220 <GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::Civic const*)@plt>
    0x2274201: mov    rax,QWORD PTR [r15]
    0x2274204: mov    rdi,r15
    0x2274207: call   QWORD PTR [rax+0x38]
    0x227420a: add    rbx,0x8
    0x227420e: cmp    r12,rbx
    0x2274211: jne    22741b0
    0x2274213: mov    rdi,r15
    0x2274216: pop    rbx
    0x2274217: pop    r12
    0x2274219: pop    r13
    0x227421b: pop    r14
    0x227421d: pop    r15
    0x227421f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274224: pop    rbx
    0x2274225: pop    r12
    0x2274227: pop    r13
    0x2274229: pop    r14
    0x227422b: pop    r15
    0x227422d: ret
    0x227422e: jmp    2274232
    0x2274230: jmp    2274232
    0x2274232: mov    rbx,rax
    0x2274235: mov    rdi,r15
    0x2274238: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227423d: mov    rdi,rbx
    0x2274240: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder>
// XP2 pending 0x2274250
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x2274250: push   r15
    0x2274252: push   r14
    0x2274254: push   r13
    0x2274256: push   r12
    0x2274258: push   rbx
    0x2274259: mov    r14,rdx
    0x227425c: mov    r12,rsi
    0x227425f: mov    rbx,rdi
    0x2274262: mov    rax,QWORD PTR [rbx]
    0x2274265: mov    r15,QWORD PTR [rax+0x18]
    0x2274269: call   1e99af0 <GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x227426e: mov    edx,0xffffffff
    0x2274273: mov    rdi,rbx
    0x2274276: mov    rsi,rax
    0x2274279: call   r15
    0x227427c: mov    r15,rax
    0x227427f: test   r15,r15
    0x2274282: je     2274324
    0x2274288: mov    rdi,r12
    0x227428b: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2274290: mov    rbx,rax
    0x2274293: mov    rdi,r12
    0x2274296: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x227429b: mov    r12,rax
    0x227429e: cmp    rbx,r12
    0x22742a1: je     2274313
    0x22742a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22742b0: mov    rax,QWORD PTR [r15]
    0x22742b3: mov    r13,QWORD PTR [rax+0x68]
    0x22742b7: mov    rdi,QWORD PTR [rbx]
    0x22742ba: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x22742bf: mov    esi,0x1
    0x22742c4: mov    rdi,r15
    0x22742c7: mov    edx,eax
    0x22742c9: call   r13
    0x22742cc: mov    rax,QWORD PTR [r15]
    0x22742cf: mov    rdi,r15
    0x22742d2: call   QWORD PTR [rax+0x20]
    0x22742d5: test   al,al
    0x22742d7: je     2274301
    0x22742d9: mov    rax,QWORD PTR [r15]
    0x22742dc: xor    esi,esi
    0x22742de: mov    rdi,r15
    0x22742e1: call   QWORD PTR [rax+0xf8]
    0x22742e7: mov    rdi,r14
    0x22742ea: mov    esi,eax
    0x22742ec: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x22742f1: test   rax,rax
    0x22742f4: je     2274301
    0x22742f6: mov    rdi,QWORD PTR [rbx]
    0x22742f9: mov    rsi,rax
    0x22742fc: call   1e10e60 <GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::Technology const*)@plt>
    0x2274301: mov    rax,QWORD PTR [r15]
    0x2274304: mov    rdi,r15
    0x2274307: call   QWORD PTR [rax+0x38]
    0x227430a: add    rbx,0x8
    0x227430e: cmp    r12,rbx
    0x2274311: jne    22742b0
    0x2274313: mov    rdi,r15
    0x2274316: pop    rbx
    0x2274317: pop    r12
    0x2274319: pop    r13
    0x227431b: pop    r14
    0x227431d: pop    r15
    0x227431f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274324: pop    rbx
    0x2274325: pop    r12
    0x2274327: pop    r13
    0x2274329: pop    r14
    0x227432b: pop    r15
    0x227432d: ret
    0x227432e: jmp    2274332
    0x2274330: jmp    2274332
    0x2274332: mov    rbx,rax
    0x2274335: mov    rdi,r15
    0x2274338: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227433d: mov    rdi,rbx
    0x2274340: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder>
// XP2 pending 0x2274350
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x2274350: push   r15
    0x2274352: push   r14
    0x2274354: push   r13
    0x2274356: push   r12
    0x2274358: push   rbx
    0x2274359: mov    r14,rdx
    0x227435c: mov    r12,rsi
    0x227435f: mov    rbx,rdi
    0x2274362: mov    rax,QWORD PTR [rbx]
    0x2274365: mov    r15,QWORD PTR [rax+0x18]
    0x2274369: call   1f65470 <GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x227436e: mov    edx,0xffffffff
    0x2274373: mov    rdi,rbx
    0x2274376: mov    rsi,rax
    0x2274379: call   r15
    0x227437c: mov    r15,rax
    0x227437f: test   r15,r15
    0x2274382: je     2274424
    0x2274388: mov    rdi,r12
    0x227438b: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2274390: mov    rbx,rax
    0x2274393: mov    rdi,r12
    0x2274396: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x227439b: mov    r12,rax
    0x227439e: cmp    rbx,r12
    0x22743a1: je     2274413
    0x22743a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22743b0: mov    rax,QWORD PTR [r15]
    0x22743b3: mov    r13,QWORD PTR [rax+0x68]
    0x22743b7: mov    rdi,QWORD PTR [rbx]
    0x22743ba: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x22743bf: mov    esi,0x1
    0x22743c4: mov    rdi,r15
    0x22743c7: mov    edx,eax
    0x22743c9: call   r13
    0x22743cc: mov    rax,QWORD PTR [r15]
    0x22743cf: mov    rdi,r15
    0x22743d2: call   QWORD PTR [rax+0x20]
    0x22743d5: test   al,al
    0x22743d7: je     2274401
    0x22743d9: mov    rax,QWORD PTR [r15]
    0x22743dc: xor    esi,esi
    0x22743de: mov    rdi,r15
    0x22743e1: call   QWORD PTR [rax+0xf8]
    0x22743e7: mov    rdi,r14
    0x22743ea: mov    esi,eax
    0x22743ec: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x22743f1: test   rax,rax
    0x22743f4: je     2274401
    0x22743f6: mov    rdi,QWORD PTR [rbx]
    0x22743f9: mov    rsi,rax
    0x22743fc: call   1e28f80 <GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::Civic const*)@plt>
    0x2274401: mov    rax,QWORD PTR [r15]
    0x2274404: mov    rdi,r15
    0x2274407: call   QWORD PTR [rax+0x38]
    0x227440a: add    rbx,0x8
    0x227440e: cmp    r12,rbx
    0x2274411: jne    22743b0
    0x2274413: mov    rdi,r15
    0x2274416: pop    rbx
    0x2274417: pop    r12
    0x2274419: pop    r13
    0x227441b: pop    r14
    0x227441d: pop    r15
    0x227441f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274424: pop    rbx
    0x2274425: pop    r12
    0x2274427: pop    r13
    0x2274429: pop    r14
    0x227442b: pop    r15
    0x227442d: ret
    0x227442e: jmp    2274432
    0x2274430: jmp    2274432
    0x2274432: mov    rbx,rax
    0x2274435: mov    rdi,r15
    0x2274438: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227443d: mov    rdi,rbx
    0x2274440: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder>
// XP2 pending 0x2274450
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x2274450: push   r15
    0x2274452: push   r14
    0x2274454: push   r13
    0x2274456: push   r12
    0x2274458: push   rbx
    0x2274459: mov    r14,rdx
    0x227445c: mov    r12,rsi
    0x227445f: mov    rbx,rdi
    0x2274462: mov    rax,QWORD PTR [rbx]
    0x2274465: mov    r15,QWORD PTR [rax+0x18]
    0x2274469: call   1ef7e60 <GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x227446e: mov    edx,0xffffffff
    0x2274473: mov    rdi,rbx
    0x2274476: mov    rsi,rax
    0x2274479: call   r15
    0x227447c: mov    r15,rax
    0x227447f: test   r15,r15
    0x2274482: je     2274524
    0x2274488: mov    rdi,r12
    0x227448b: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2274490: mov    rbx,rax
    0x2274493: mov    rdi,r12
    0x2274496: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x227449b: mov    r12,rax
    0x227449e: cmp    rbx,r12
    0x22744a1: je     2274513
    0x22744a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22744b0: mov    rax,QWORD PTR [r15]
    0x22744b3: mov    r13,QWORD PTR [rax+0x68]
    0x22744b7: mov    rdi,QWORD PTR [rbx]
    0x22744ba: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x22744bf: mov    esi,0x1
    0x22744c4: mov    rdi,r15
    0x22744c7: mov    edx,eax
    0x22744c9: call   r13
    0x22744cc: mov    rax,QWORD PTR [r15]
    0x22744cf: mov    rdi,r15
    0x22744d2: call   QWORD PTR [rax+0x20]
    0x22744d5: test   al,al
    0x22744d7: je     2274501
    0x22744d9: mov    rax,QWORD PTR [r15]
    0x22744dc: xor    esi,esi
    0x22744de: mov    rdi,r15
    0x22744e1: call   QWORD PTR [rax+0xf8]
    0x22744e7: mov    rdi,r14
    0x22744ea: mov    esi,eax
    0x22744ec: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x22744f1: test   rax,rax
    0x22744f4: je     2274501
    0x22744f6: mov    rdi,QWORD PTR [rbx]
    0x22744f9: mov    rsi,rax
    0x22744fc: call   1e1a8e0 <GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::Technology const*)@plt>
    0x2274501: mov    rax,QWORD PTR [r15]
    0x2274504: mov    rdi,r15
    0x2274507: call   QWORD PTR [rax+0x38]
    0x227450a: add    rbx,0x8
    0x227450e: cmp    r12,rbx
    0x2274511: jne    22744b0
    0x2274513: mov    rdi,r15
    0x2274516: pop    rbx
    0x2274517: pop    r12
    0x2274519: pop    r13
    0x227451b: pop    r14
    0x227451d: pop    r15
    0x227451f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274524: pop    rbx
    0x2274525: pop    r12
    0x2274527: pop    r13
    0x2274529: pop    r14
    0x227452b: pop    r15
    0x227452d: ret
    0x227452e: jmp    2274532
    0x2274530: jmp    2274532
    0x2274532: mov    rbx,rax
    0x2274535: mov    rdi,r15
    0x2274538: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227453d: mov    rdi,rbx
    0x2274540: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x2275e50
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x2275e50: push   r15
    0x2275e52: push   r14
    0x2275e54: push   r13
    0x2275e56: push   r12
    0x2275e58: push   rbx
    0x2275e59: mov    r14,rdx
    0x2275e5c: mov    r12,rsi
    0x2275e5f: mov    rbx,rdi
    0x2275e62: mov    rax,QWORD PTR [rbx]
    0x2275e65: mov    r15,QWORD PTR [rax+0x18]
    0x2275e69: call   1f02fc0 <GameCore::Definition::UnitOperationPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x2275e6e: mov    edx,0xffffffff
    0x2275e73: mov    rdi,rbx
    0x2275e76: mov    rsi,rax
    0x2275e79: call   r15
    0x2275e7c: mov    r15,rax
    0x2275e7f: test   r15,r15
    0x2275e82: je     2275f24
    0x2275e88: mov    rdi,r12
    0x2275e8b: call   1f8f5c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::begin()@plt>
    0x2275e90: mov    rbx,rax
    0x2275e93: mov    rdi,r12
    0x2275e96: call   1eba320 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::end()@plt>
    0x2275e9b: mov    r12,rax
    0x2275e9e: cmp    rbx,r12
    0x2275ea1: je     2275f13
    0x2275ea3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2275eb0: mov    rax,QWORD PTR [r15]
    0x2275eb3: mov    r13,QWORD PTR [rax+0x68]
    0x2275eb7: mov    rdi,QWORD PTR [rbx]
    0x2275eba: call   1e332f0 <GameCore::Definition::UnitOperation::GetDatabaseRowId() const@plt>
    0x2275ebf: mov    esi,0x1
    0x2275ec4: mov    rdi,r15
    0x2275ec7: mov    edx,eax
    0x2275ec9: call   r13
    0x2275ecc: mov    rax,QWORD PTR [r15]
    0x2275ecf: mov    rdi,r15
    0x2275ed2: call   QWORD PTR [rax+0x20]
    0x2275ed5: test   al,al
    0x2275ed7: je     2275f01
    0x2275ed9: mov    rax,QWORD PTR [r15]
    0x2275edc: xor    esi,esi
    0x2275ede: mov    rdi,r15
    0x2275ee1: call   QWORD PTR [rax+0xf8]
    0x2275ee7: mov    rdi,r14
    0x2275eea: mov    esi,eax
    0x2275eec: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2275ef1: test   rax,rax
    0x2275ef4: je     2275f01
    0x2275ef6: mov    rdi,QWORD PTR [rbx]
    0x2275ef9: mov    rsi,rax
    0x2275efc: call   1ec1ce0 <GameCore::Definition::UnitOperationPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitOperation*, GameCore::Definition::Civic const*)@plt>
    0x2275f01: mov    rax,QWORD PTR [r15]
    0x2275f04: mov    rdi,r15
    0x2275f07: call   QWORD PTR [rax+0x38]
    0x2275f0a: add    rbx,0x8
    0x2275f0e: cmp    r12,rbx
    0x2275f11: jne    2275eb0
    0x2275f13: mov    rdi,r15
    0x2275f16: pop    rbx
    0x2275f17: pop    r12
    0x2275f19: pop    r13
    0x2275f1b: pop    r14
    0x2275f1d: pop    r15
    0x2275f1f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2275f24: pop    rbx
    0x2275f25: pop    r12
    0x2275f27: pop    r13
    0x2275f29: pop    r14
    0x2275f2b: pop    r15
    0x2275f2d: ret
    0x2275f2e: jmp    2275f32
    0x2275f30: jmp    2275f32
    0x2275f32: mov    rbx,rax
    0x2275f35: mov    rdi,r15
    0x2275f38: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2275f3d: mov    rdi,rbx
    0x2275f40: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2275e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationPrereqTechReferencePropertyBuilder>
// XP2 pending 0x2275f50
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x2275f50: push   r15
    0x2275f52: push   r14
    0x2275f54: push   r13
    0x2275f56: push   r12
    0x2275f58: push   rbx
    0x2275f59: mov    r14,rdx
    0x2275f5c: mov    r12,rsi
    0x2275f5f: mov    rbx,rdi
    0x2275f62: mov    rax,QWORD PTR [rbx]
    0x2275f65: mov    r15,QWORD PTR [rax+0x18]
    0x2275f69: call   1f7fea0 <GameCore::Definition::UnitOperationPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x2275f6e: mov    edx,0xffffffff
    0x2275f73: mov    rdi,rbx
    0x2275f76: mov    rsi,rax
    0x2275f79: call   r15
    0x2275f7c: mov    r15,rax
    0x2275f7f: test   r15,r15
    0x2275f82: je     2276024
    0x2275f88: mov    rdi,r12
    0x2275f8b: call   1f8f5c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::begin()@plt>
    0x2275f90: mov    rbx,rax
    0x2275f93: mov    rdi,r12
    0x2275f96: call   1eba320 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::end()@plt>
    0x2275f9b: mov    r12,rax
    0x2275f9e: cmp    rbx,r12
    0x2275fa1: je     2276013
    0x2275fa3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2275fb0: mov    rax,QWORD PTR [r15]
    0x2275fb3: mov    r13,QWORD PTR [rax+0x68]
    0x2275fb7: mov    rdi,QWORD PTR [rbx]
    0x2275fba: call   1e332f0 <GameCore::Definition::UnitOperation::GetDatabaseRowId() const@plt>
    0x2275fbf: mov    esi,0x1
    0x2275fc4: mov    rdi,r15
    0x2275fc7: mov    edx,eax
    0x2275fc9: call   r13
    0x2275fcc: mov    rax,QWORD PTR [r15]
    0x2275fcf: mov    rdi,r15
    0x2275fd2: call   QWORD PTR [rax+0x20]
    0x2275fd5: test   al,al
    0x2275fd7: je     2276001
    0x2275fd9: mov    rax,QWORD PTR [r15]
    0x2275fdc: xor    esi,esi
    0x2275fde: mov    rdi,r15
    0x2275fe1: call   QWORD PTR [rax+0xf8]
    0x2275fe7: mov    rdi,r14
    0x2275fea: mov    esi,eax
    0x2275fec: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2275ff1: test   rax,rax
    0x2275ff4: je     2276001
    0x2275ff6: mov    rdi,QWORD PTR [rbx]
    0x2275ff9: mov    rsi,rax
    0x2275ffc: call   1e86db0 <GameCore::Definition::UnitOperationPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitOperation*, GameCore::Definition::Technology const*)@plt>
    0x2276001: mov    rax,QWORD PTR [r15]
    0x2276004: mov    rdi,r15
    0x2276007: call   QWORD PTR [rax+0x38]
    0x227600a: add    rbx,0x8
    0x227600e: cmp    r12,rbx
    0x2276011: jne    2275fb0
    0x2276013: mov    rdi,r15
    0x2276016: pop    rbx
    0x2276017: pop    r12
    0x2276019: pop    r13
    0x227601b: pop    r14
    0x227601d: pop    r15
    0x227601f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276024: pop    rbx
    0x2276025: pop    r12
    0x2276027: pop    r13
    0x2276029: pop    r14
    0x227602b: pop    r15
    0x227602d: ret
    0x227602e: jmp    2276032
    0x2276030: jmp    2276032
    0x2276032: mov    rbx,rax
    0x2276035: mov    rdi,r15
    0x2276038: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227603d: mov    rdi,rbx
    0x2276040: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2275f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationTargetDistrictReferencePropertyBuilder>
// XP2 pending 0x2276050
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationTargetDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2276050: push   r15
    0x2276052: push   r14
    0x2276054: push   r13
    0x2276056: push   r12
    0x2276058: push   rbx
    0x2276059: mov    r14,rdx
    0x227605c: mov    r12,rsi
    0x227605f: mov    rbx,rdi
    0x2276062: mov    rax,QWORD PTR [rbx]
    0x2276065: mov    r15,QWORD PTR [rax+0x18]
    0x2276069: call   1f32f80 <GameCore::Definition::UnitOperationTargetDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x227606e: mov    edx,0xffffffff
    0x2276073: mov    rdi,rbx
    0x2276076: mov    rsi,rax
    0x2276079: call   r15
    0x227607c: mov    r15,rax
    0x227607f: test   r15,r15
    0x2276082: je     2276124
    0x2276088: mov    rdi,r12
    0x227608b: call   1f8f5c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::begin()@plt>
    0x2276090: mov    rbx,rax
    0x2276093: mov    rdi,r12
    0x2276096: call   1eba320 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::end()@plt>
    0x227609b: mov    r12,rax
    0x227609e: cmp    rbx,r12
    0x22760a1: je     2276113
    0x22760a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22760b0: mov    rax,QWORD PTR [r15]
    0x22760b3: mov    r13,QWORD PTR [rax+0x68]
    0x22760b7: mov    rdi,QWORD PTR [rbx]
    0x22760ba: call   1e332f0 <GameCore::Definition::UnitOperation::GetDatabaseRowId() const@plt>
    0x22760bf: mov    esi,0x1
    0x22760c4: mov    rdi,r15
    0x22760c7: mov    edx,eax
    0x22760c9: call   r13
    0x22760cc: mov    rax,QWORD PTR [r15]
    0x22760cf: mov    rdi,r15
    0x22760d2: call   QWORD PTR [rax+0x20]
    0x22760d5: test   al,al
    0x22760d7: je     2276101
    0x22760d9: mov    rax,QWORD PTR [r15]
    0x22760dc: xor    esi,esi
    0x22760de: mov    rdi,r15
    0x22760e1: call   QWORD PTR [rax+0xf8]
    0x22760e7: mov    rdi,r14
    0x22760ea: mov    esi,eax
    0x22760ec: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x22760f1: test   rax,rax
    0x22760f4: je     2276101
    0x22760f6: mov    rdi,QWORD PTR [rbx]
    0x22760f9: mov    rsi,rax
    0x22760fc: call   1eb6b50 <GameCore::Definition::UnitOperationTargetDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitOperation*, GameCore::Definition::District const*)@plt>
    0x2276101: mov    rax,QWORD PTR [r15]
    0x2276104: mov    rdi,r15
    0x2276107: call   QWORD PTR [rax+0x38]
    0x227610a: add    rbx,0x8
    0x227610e: cmp    r12,rbx
    0x2276111: jne    22760b0
    0x2276113: mov    rdi,r15
    0x2276116: pop    rbx
    0x2276117: pop    r12
    0x2276119: pop    r13
    0x227611b: pop    r14
    0x227611d: pop    r15
    0x227611f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276124: pop    rbx
    0x2276125: pop    r12
    0x2276127: pop    r13
    0x2276129: pop    r14
    0x227612b: pop    r15
    0x227612d: ret
    0x227612e: jmp    2276132
    0x2276130: jmp    2276132
    0x2276132: mov    rbx,rax
    0x2276135: mov    rdi,r15
    0x2276138: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227613d: mov    rdi,rbx
    0x2276140: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x2274680
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x2274680: push   r15
    0x2274682: push   r14
    0x2274684: push   r13
    0x2274686: push   r12
    0x2274688: push   rbx
    0x2274689: mov    r14,rdx
    0x227468c: mov    r12,rsi
    0x227468f: mov    rbx,rdi
    0x2274692: mov    rax,QWORD PTR [rbx]
    0x2274695: mov    r15,QWORD PTR [rax+0x18]
    0x2274699: call   1e231a0 <GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x227469e: mov    edx,0xffffffff
    0x22746a3: mov    rdi,rbx
    0x22746a6: mov    rsi,rax
    0x22746a9: call   r15
    0x22746ac: mov    r15,rax
    0x22746af: test   r15,r15
    0x22746b2: je     2274754
    0x22746b8: mov    rdi,r12
    0x22746bb: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x22746c0: mov    rbx,rax
    0x22746c3: mov    rdi,r12
    0x22746c6: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x22746cb: mov    r12,rax
    0x22746ce: cmp    rbx,r12
    0x22746d1: je     2274743
    0x22746d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22746e0: mov    rax,QWORD PTR [r15]
    0x22746e3: mov    r13,QWORD PTR [rax+0x68]
    0x22746e7: mov    rdi,QWORD PTR [rbx]
    0x22746ea: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x22746ef: mov    esi,0x1
    0x22746f4: mov    rdi,r15
    0x22746f7: mov    edx,eax
    0x22746f9: call   r13
    0x22746fc: mov    rax,QWORD PTR [r15]
    0x22746ff: mov    rdi,r15
    0x2274702: call   QWORD PTR [rax+0x20]
    0x2274705: test   al,al
    0x2274707: je     2274731
    0x2274709: mov    rax,QWORD PTR [r15]
    0x227470c: xor    esi,esi
    0x227470e: mov    rdi,r15
    0x2274711: call   QWORD PTR [rax+0xf8]
    0x2274717: mov    rdi,r14
    0x227471a: mov    esi,eax
    0x227471c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2274721: test   rax,rax
    0x2274724: je     2274731
    0x2274726: mov    rdi,QWORD PTR [rbx]
    0x2274729: mov    rsi,rax
    0x227472c: call   1faeb20 <GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::Civic const*)@plt>
    0x2274731: mov    rax,QWORD PTR [r15]
    0x2274734: mov    rdi,r15
    0x2274737: call   QWORD PTR [rax+0x38]
    0x227473a: add    rbx,0x8
    0x227473e: cmp    r12,rbx
    0x2274741: jne    22746e0
    0x2274743: mov    rdi,r15
    0x2274746: pop    rbx
    0x2274747: pop    r12
    0x2274749: pop    r13
    0x227474b: pop    r14
    0x227474d: pop    r15
    0x227474f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274754: pop    rbx
    0x2274755: pop    r12
    0x2274757: pop    r13
    0x2274759: pop    r14
    0x227475b: pop    r15
    0x227475d: ret
    0x227475e: jmp    2274762
    0x2274760: jmp    2274762
    0x2274762: mov    rbx,rax
    0x2274765: mov    rdi,r15
    0x2274768: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227476d: mov    rdi,rbx
    0x2274770: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder>
// XP2 pending 0x2274780
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2274780: push   r15
    0x2274782: push   r14
    0x2274784: push   r13
    0x2274786: push   r12
    0x2274788: push   rbx
    0x2274789: mov    r14,rdx
    0x227478c: mov    r12,rsi
    0x227478f: mov    rbx,rdi
    0x2274792: mov    rax,QWORD PTR [rbx]
    0x2274795: mov    r15,QWORD PTR [rax+0x18]
    0x2274799: call   1f45aa0 <GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x227479e: mov    edx,0xffffffff
    0x22747a3: mov    rdi,rbx
    0x22747a6: mov    rsi,rax
    0x22747a9: call   r15
    0x22747ac: mov    r15,rax
    0x22747af: test   r15,r15
    0x22747b2: je     2274854
    0x22747b8: mov    rdi,r12
    0x22747bb: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x22747c0: mov    rbx,rax
    0x22747c3: mov    rdi,r12
    0x22747c6: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x22747cb: mov    r12,rax
    0x22747ce: cmp    rbx,r12
    0x22747d1: je     2274843
    0x22747d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22747e0: mov    rax,QWORD PTR [r15]
    0x22747e3: mov    r13,QWORD PTR [rax+0x68]
    0x22747e7: mov    rdi,QWORD PTR [rbx]
    0x22747ea: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x22747ef: mov    esi,0x1
    0x22747f4: mov    rdi,r15
    0x22747f7: mov    edx,eax
    0x22747f9: call   r13
    0x22747fc: mov    rax,QWORD PTR [r15]
    0x22747ff: mov    rdi,r15
    0x2274802: call   QWORD PTR [rax+0x20]
    0x2274805: test   al,al
    0x2274807: je     2274831
    0x2274809: mov    rax,QWORD PTR [r15]
    0x227480c: xor    esi,esi
    0x227480e: mov    rdi,r15
    0x2274811: call   QWORD PTR [rax+0xf8]
    0x2274817: mov    rdi,r14
    0x227481a: mov    esi,eax
    0x227481c: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x2274821: test   rax,rax
    0x2274824: je     2274831
    0x2274826: mov    rdi,QWORD PTR [rbx]
    0x2274829: mov    rsi,rax
    0x227482c: call   1f20010 <GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::District const*)@plt>
    0x2274831: mov    rax,QWORD PTR [r15]
    0x2274834: mov    rdi,r15
    0x2274837: call   QWORD PTR [rax+0x38]
    0x227483a: add    rbx,0x8
    0x227483e: cmp    r12,rbx
    0x2274841: jne    22747e0
    0x2274843: mov    rdi,r15
    0x2274846: pop    rbx
    0x2274847: pop    r12
    0x2274849: pop    r13
    0x227484b: pop    r14
    0x227484d: pop    r15
    0x227484f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274854: pop    rbx
    0x2274855: pop    r12
    0x2274857: pop    r13
    0x2274859: pop    r14
    0x227485b: pop    r15
    0x227485d: ret
    0x227485e: jmp    2274862
    0x2274860: jmp    2274862
    0x2274862: mov    rbx,rax
    0x2274865: mov    rdi,r15
    0x2274868: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227486d: mov    rdi,rbx
    0x2274870: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqTechReferencePropertyBuilder>
// XP2 pending 0x2274880
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x2274880: push   r15
    0x2274882: push   r14
    0x2274884: push   r13
    0x2274886: push   r12
    0x2274888: push   rbx
    0x2274889: mov    r14,rdx
    0x227488c: mov    r12,rsi
    0x227488f: mov    rbx,rdi
    0x2274892: mov    rax,QWORD PTR [rbx]
    0x2274895: mov    r15,QWORD PTR [rax+0x18]
    0x2274899: call   1e84670 <GameCore::Definition::UnitPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x227489e: mov    edx,0xffffffff
    0x22748a3: mov    rdi,rbx
    0x22748a6: mov    rsi,rax
    0x22748a9: call   r15
    0x22748ac: mov    r15,rax
    0x22748af: test   r15,r15
    0x22748b2: je     2274954
    0x22748b8: mov    rdi,r12
    0x22748bb: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x22748c0: mov    rbx,rax
    0x22748c3: mov    rdi,r12
    0x22748c6: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x22748cb: mov    r12,rax
    0x22748ce: cmp    rbx,r12
    0x22748d1: je     2274943
    0x22748d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22748e0: mov    rax,QWORD PTR [r15]
    0x22748e3: mov    r13,QWORD PTR [rax+0x68]
    0x22748e7: mov    rdi,QWORD PTR [rbx]
    0x22748ea: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x22748ef: mov    esi,0x1
    0x22748f4: mov    rdi,r15
    0x22748f7: mov    edx,eax
    0x22748f9: call   r13
    0x22748fc: mov    rax,QWORD PTR [r15]
    0x22748ff: mov    rdi,r15
    0x2274902: call   QWORD PTR [rax+0x20]
    0x2274905: test   al,al
    0x2274907: je     2274931
    0x2274909: mov    rax,QWORD PTR [r15]
    0x227490c: xor    esi,esi
    0x227490e: mov    rdi,r15
    0x2274911: call   QWORD PTR [rax+0xf8]
    0x2274917: mov    rdi,r14
    0x227491a: mov    esi,eax
    0x227491c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2274921: test   rax,rax
    0x2274924: je     2274931
    0x2274926: mov    rdi,QWORD PTR [rbx]
    0x2274929: mov    rsi,rax
    0x227492c: call   1e5fde0 <GameCore::Definition::UnitPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::Technology const*)@plt>
    0x2274931: mov    rax,QWORD PTR [r15]
    0x2274934: mov    rdi,r15
    0x2274937: call   QWORD PTR [rax+0x38]
    0x227493a: add    rbx,0x8
    0x227493e: cmp    r12,rbx
    0x2274941: jne    22748e0
    0x2274943: mov    rdi,r15
    0x2274946: pop    rbx
    0x2274947: pop    r12
    0x2274949: pop    r13
    0x227494b: pop    r14
    0x227494d: pop    r15
    0x227494f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274954: pop    rbx
    0x2274955: pop    r12
    0x2274957: pop    r13
    0x2274959: pop    r14
    0x227495b: pop    r15
    0x227495d: ret
    0x227495e: jmp    2274962
    0x2274960: jmp    2274962
    0x2274962: mov    rbx,rax
    0x2274965: mov    rdi,r15
    0x2274968: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227496d: mov    rdi,rbx
    0x2274970: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionClassReferencePropertyBuilder>
// XP2 pending 0x2274980
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionClassReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & referencedDefinitions) {
    /* XP2 assembly
    0x2274980: push   r15
    0x2274982: push   r14
    0x2274984: push   r13
    0x2274986: push   r12
    0x2274988: push   rbx
    0x2274989: mov    r14,rdx
    0x227498c: mov    r12,rsi
    0x227498f: mov    rbx,rdi
    0x2274992: mov    rax,QWORD PTR [rbx]
    0x2274995: mov    r15,QWORD PTR [rax+0x18]
    0x2274999: call   1eac1e0 <GameCore::Definition::UnitPromotionClassReferencePropertyBuilder::GetPropertySql()@plt>
    0x227499e: mov    edx,0xffffffff
    0x22749a3: mov    rdi,rbx
    0x22749a6: mov    rsi,rax
    0x22749a9: call   r15
    0x22749ac: mov    r15,rax
    0x22749af: test   r15,r15
    0x22749b2: je     2274a54
    0x22749b8: mov    rdi,r12
    0x22749bb: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x22749c0: mov    rbx,rax
    0x22749c3: mov    rdi,r12
    0x22749c6: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x22749cb: mov    r12,rax
    0x22749ce: cmp    rbx,r12
    0x22749d1: je     2274a43
    0x22749d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22749e0: mov    rax,QWORD PTR [r15]
    0x22749e3: mov    r13,QWORD PTR [rax+0x68]
    0x22749e7: mov    rdi,QWORD PTR [rbx]
    0x22749ea: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x22749ef: mov    esi,0x1
    0x22749f4: mov    rdi,r15
    0x22749f7: mov    edx,eax
    0x22749f9: call   r13
    0x22749fc: mov    rax,QWORD PTR [r15]
    0x22749ff: mov    rdi,r15
    0x2274a02: call   QWORD PTR [rax+0x20]
    0x2274a05: test   al,al
    0x2274a07: je     2274a31
    0x2274a09: mov    rax,QWORD PTR [r15]
    0x2274a0c: xor    esi,esi
    0x2274a0e: mov    rdi,r15
    0x2274a11: call   QWORD PTR [rax+0xf8]
    0x2274a17: mov    rdi,r14
    0x2274a1a: mov    esi,eax
    0x2274a1c: call   1e5b1f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::AtRow(int) const@plt>
    0x2274a21: test   rax,rax
    0x2274a24: je     2274a31
    0x2274a26: mov    rdi,QWORD PTR [rbx]
    0x2274a29: mov    rsi,rax
    0x2274a2c: call   1e95270 <GameCore::Definition::UnitPromotionClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::UnitPromotionClass const*)@plt>
    0x2274a31: mov    rax,QWORD PTR [r15]
    0x2274a34: mov    rdi,r15
    0x2274a37: call   QWORD PTR [rax+0x38]
    0x2274a3a: add    rbx,0x8
    0x2274a3e: cmp    r12,rbx
    0x2274a41: jne    22749e0
    0x2274a43: mov    rdi,r15
    0x2274a46: pop    rbx
    0x2274a47: pop    r12
    0x2274a49: pop    r13
    0x2274a4b: pop    r14
    0x2274a4d: pop    r15
    0x2274a4f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274a54: pop    rbx
    0x2274a55: pop    r12
    0x2274a57: pop    r13
    0x2274a59: pop    r14
    0x2274a5b: pop    r15
    0x2274a5d: ret
    0x2274a5e: jmp    2274a62
    0x2274a60: jmp    2274a62
    0x2274a62: mov    rbx,rax
    0x2274a65: mov    rdi,r15
    0x2274a68: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274a6d: mov    rdi,rbx
    0x2274a70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder>
// XP2 pending 0x2276830
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & referencedDefinitions) {
    /* XP2 assembly
    0x2276830: push   r15
    0x2276832: push   r14
    0x2276834: push   r13
    0x2276836: push   r12
    0x2276838: push   rbx
    0x2276839: mov    r14,rdx
    0x227683c: mov    r12,rsi
    0x227683f: mov    rbx,rdi
    0x2276842: mov    rax,QWORD PTR [rbx]
    0x2276845: mov    r15,QWORD PTR [rax+0x18]
    0x2276849: call   1f20800 <GameCore::Definition::UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::GetPropertySql()@plt>
    0x227684e: mov    edx,0xffffffff
    0x2276853: mov    rdi,rbx
    0x2276856: mov    rsi,rax
    0x2276859: call   r15
    0x227685c: mov    r15,rax
    0x227685f: test   r15,r15
    0x2276862: je     2276904
    0x2276868: mov    rdi,r12
    0x227686b: call   1ec4460 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::begin()@plt>
    0x2276870: mov    rbx,rax
    0x2276873: mov    rdi,r12
    0x2276876: call   1e7ddb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::end()@plt>
    0x227687b: mov    r12,rax
    0x227687e: cmp    rbx,r12
    0x2276881: je     22768f3
    0x2276883: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2276890: mov    rax,QWORD PTR [r15]
    0x2276893: mov    r13,QWORD PTR [rax+0x68]
    0x2276897: mov    rdi,QWORD PTR [rbx]
    0x227689a: call   1fa6fb0 <GameCore::Definition::UnitPromotionPrereq::GetDatabaseRowId() const@plt>
    0x227689f: mov    esi,0x1
    0x22768a4: mov    rdi,r15
    0x22768a7: mov    edx,eax
    0x22768a9: call   r13
    0x22768ac: mov    rax,QWORD PTR [r15]
    0x22768af: mov    rdi,r15
    0x22768b2: call   QWORD PTR [rax+0x20]
    0x22768b5: test   al,al
    0x22768b7: je     22768e1
    0x22768b9: mov    rax,QWORD PTR [r15]
    0x22768bc: xor    esi,esi
    0x22768be: mov    rdi,r15
    0x22768c1: call   QWORD PTR [rax+0xf8]
    0x22768c7: mov    rdi,r14
    0x22768ca: mov    esi,eax
    0x22768cc: call   1f8fd80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::AtRow(int) const@plt>
    0x22768d1: test   rax,rax
    0x22768d4: je     22768e1
    0x22768d6: mov    rdi,QWORD PTR [rbx]
    0x22768d9: mov    rsi,rax
    0x22768dc: call   1f4ae40 <GameCore::Definition::UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionPrereq*, GameCore::Definition::UnitPromotion const*)@plt>
    0x22768e1: mov    rax,QWORD PTR [r15]
    0x22768e4: mov    rdi,r15
    0x22768e7: call   QWORD PTR [rax+0x38]
    0x22768ea: add    rbx,0x8
    0x22768ee: cmp    r12,rbx
    0x22768f1: jne    2276890
    0x22768f3: mov    rdi,r15
    0x22768f6: pop    rbx
    0x22768f7: pop    r12
    0x22768f9: pop    r13
    0x22768fb: pop    r14
    0x22768fd: pop    r15
    0x22768ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276904: pop    rbx
    0x2276905: pop    r12
    0x2276907: pop    r13
    0x2276909: pop    r14
    0x227690b: pop    r15
    0x227690d: ret
    0x227690e: jmp    2276912
    0x2276910: jmp    2276912
    0x2276912: mov    rbx,rax
    0x2276915: mov    rdi,r15
    0x2276918: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227691d: mov    rdi,rbx
    0x2276920: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionReferencePropertyBuilder>
// XP2 pending 0x2276930
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & referencedDefinitions) {
    /* XP2 assembly
    0x2276930: push   r15
    0x2276932: push   r14
    0x2276934: push   r13
    0x2276936: push   r12
    0x2276938: push   rbx
    0x2276939: mov    r14,rdx
    0x227693c: mov    r12,rsi
    0x227693f: mov    rbx,rdi
    0x2276942: mov    rax,QWORD PTR [rbx]
    0x2276945: mov    r15,QWORD PTR [rax+0x18]
    0x2276949: call   1e2eef0 <GameCore::Definition::UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::GetPropertySql()@plt>
    0x227694e: mov    edx,0xffffffff
    0x2276953: mov    rdi,rbx
    0x2276956: mov    rsi,rax
    0x2276959: call   r15
    0x227695c: mov    r15,rax
    0x227695f: test   r15,r15
    0x2276962: je     2276a04
    0x2276968: mov    rdi,r12
    0x227696b: call   1ec4460 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::begin()@plt>
    0x2276970: mov    rbx,rax
    0x2276973: mov    rdi,r12
    0x2276976: call   1e7ddb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::end()@plt>
    0x227697b: mov    r12,rax
    0x227697e: cmp    rbx,r12
    0x2276981: je     22769f3
    0x2276983: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2276990: mov    rax,QWORD PTR [r15]
    0x2276993: mov    r13,QWORD PTR [rax+0x68]
    0x2276997: mov    rdi,QWORD PTR [rbx]
    0x227699a: call   1fa6fb0 <GameCore::Definition::UnitPromotionPrereq::GetDatabaseRowId() const@plt>
    0x227699f: mov    esi,0x1
    0x22769a4: mov    rdi,r15
    0x22769a7: mov    edx,eax
    0x22769a9: call   r13
    0x22769ac: mov    rax,QWORD PTR [r15]
    0x22769af: mov    rdi,r15
    0x22769b2: call   QWORD PTR [rax+0x20]
    0x22769b5: test   al,al
    0x22769b7: je     22769e1
    0x22769b9: mov    rax,QWORD PTR [r15]
    0x22769bc: xor    esi,esi
    0x22769be: mov    rdi,r15
    0x22769c1: call   QWORD PTR [rax+0xf8]
    0x22769c7: mov    rdi,r14
    0x22769ca: mov    esi,eax
    0x22769cc: call   1f8fd80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::AtRow(int) const@plt>
    0x22769d1: test   rax,rax
    0x22769d4: je     22769e1
    0x22769d6: mov    rdi,QWORD PTR [rbx]
    0x22769d9: mov    rsi,rax
    0x22769dc: call   1efe7a0 <GameCore::Definition::UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionPrereq*, GameCore::Definition::UnitPromotion const*)@plt>
    0x22769e1: mov    rax,QWORD PTR [r15]
    0x22769e4: mov    rdi,r15
    0x22769e7: call   QWORD PTR [rax+0x38]
    0x22769ea: add    rbx,0x8
    0x22769ee: cmp    r12,rbx
    0x22769f1: jne    2276990
    0x22769f3: mov    rdi,r15
    0x22769f6: pop    rbx
    0x22769f7: pop    r12
    0x22769f9: pop    r13
    0x22769fb: pop    r14
    0x22769fd: pop    r15
    0x22769ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276a04: pop    rbx
    0x2276a05: pop    r12
    0x2276a07: pop    r13
    0x2276a09: pop    r14
    0x2276a0b: pop    r15
    0x2276a0d: ret
    0x2276a0e: jmp    2276a12
    0x2276a10: jmp    2276a12
    0x2276a12: mov    rbx,rax
    0x2276a15: mov    rdi,r15
    0x2276a18: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276a1d: mov    rdi,rbx
    0x2276a20: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPromotionClassReferencePropertyBuilder>
// XP2 pending 0x22763e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPromotionClassReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & referencedDefinitions) {
    /* XP2 assembly
    0x22763e0: push   r15
    0x22763e2: push   r14
    0x22763e4: push   r13
    0x22763e6: push   r12
    0x22763e8: push   rbx
    0x22763e9: mov    r14,rdx
    0x22763ec: mov    r12,rsi
    0x22763ef: mov    rbx,rdi
    0x22763f2: mov    rax,QWORD PTR [rbx]
    0x22763f5: mov    r15,QWORD PTR [rax+0x18]
    0x22763f9: call   1f763f0 <GameCore::Definition::UnitPromotionPromotionClassReferencePropertyBuilder::GetPropertySql()@plt>
    0x22763fe: mov    edx,0xffffffff
    0x2276403: mov    rdi,rbx
    0x2276406: mov    rsi,rax
    0x2276409: call   r15
    0x227640c: mov    r15,rax
    0x227640f: test   r15,r15
    0x2276412: je     22764b4
    0x2276418: mov    rdi,r12
    0x227641b: call   1ee64b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::begin()@plt>
    0x2276420: mov    rbx,rax
    0x2276423: mov    rdi,r12
    0x2276426: call   1e44750 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::end()@plt>
    0x227642b: mov    r12,rax
    0x227642e: cmp    rbx,r12
    0x2276431: je     22764a3
    0x2276433: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2276440: mov    rax,QWORD PTR [r15]
    0x2276443: mov    r13,QWORD PTR [rax+0x68]
    0x2276447: mov    rdi,QWORD PTR [rbx]
    0x227644a: call   1fa1d30 <GameCore::Definition::UnitPromotion::GetDatabaseRowId() const@plt>
    0x227644f: mov    esi,0x1
    0x2276454: mov    rdi,r15
    0x2276457: mov    edx,eax
    0x2276459: call   r13
    0x227645c: mov    rax,QWORD PTR [r15]
    0x227645f: mov    rdi,r15
    0x2276462: call   QWORD PTR [rax+0x20]
    0x2276465: test   al,al
    0x2276467: je     2276491
    0x2276469: mov    rax,QWORD PTR [r15]
    0x227646c: xor    esi,esi
    0x227646e: mov    rdi,r15
    0x2276471: call   QWORD PTR [rax+0xf8]
    0x2276477: mov    rdi,r14
    0x227647a: mov    esi,eax
    0x227647c: call   1e5b1f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::AtRow(int) const@plt>
    0x2276481: test   rax,rax
    0x2276484: je     2276491
    0x2276486: mov    rdi,QWORD PTR [rbx]
    0x2276489: mov    rsi,rax
    0x227648c: call   1f96bb0 <GameCore::Definition::UnitPromotionPromotionClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotion*, GameCore::Definition::UnitPromotionClass const*)@plt>
    0x2276491: mov    rax,QWORD PTR [r15]
    0x2276494: mov    rdi,r15
    0x2276497: call   QWORD PTR [rax+0x38]
    0x227649a: add    rbx,0x8
    0x227649e: cmp    r12,rbx
    0x22764a1: jne    2276440
    0x22764a3: mov    rdi,r15
    0x22764a6: pop    rbx
    0x22764a7: pop    r12
    0x22764a9: pop    r13
    0x22764ab: pop    r14
    0x22764ad: pop    r15
    0x22764af: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22764b4: pop    rbx
    0x22764b5: pop    r12
    0x22764b7: pop    r13
    0x22764b9: pop    r14
    0x22764bb: pop    r15
    0x22764bd: ret
    0x22764be: jmp    22764c2
    0x22764c0: jmp    22764c2
    0x22764c2: mov    rbx,rax
    0x22764c5: mov    rdi,r15
    0x22764c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22764cd: mov    rdi,rbx
    0x22764d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22763e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder>
// XP2 pending 0x2274a80
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & referencedDefinitions) {
    /* XP2 assembly
    0x2274a80: push   r15
    0x2274a82: push   r14
    0x2274a84: push   r13
    0x2274a86: push   r12
    0x2274a88: push   rbx
    0x2274a89: mov    r14,rdx
    0x2274a8c: mov    r12,rsi
    0x2274a8f: mov    rbx,rdi
    0x2274a92: mov    rax,QWORD PTR [rbx]
    0x2274a95: mov    r15,QWORD PTR [rax+0x18]
    0x2274a99: call   1e51660 <GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x2274a9e: mov    edx,0xffffffff
    0x2274aa3: mov    rdi,rbx
    0x2274aa6: mov    rsi,rax
    0x2274aa9: call   r15
    0x2274aac: mov    r15,rax
    0x2274aaf: test   r15,r15
    0x2274ab2: je     2274b54
    0x2274ab8: mov    rdi,r12
    0x2274abb: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2274ac0: mov    rbx,rax
    0x2274ac3: mov    rdi,r12
    0x2274ac6: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x2274acb: mov    r12,rax
    0x2274ace: cmp    rbx,r12
    0x2274ad1: je     2274b43
    0x2274ad3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2274ae0: mov    rax,QWORD PTR [r15]
    0x2274ae3: mov    r13,QWORD PTR [rax+0x68]
    0x2274ae7: mov    rdi,QWORD PTR [rbx]
    0x2274aea: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x2274aef: mov    esi,0x1
    0x2274af4: mov    rdi,r15
    0x2274af7: mov    edx,eax
    0x2274af9: call   r13
    0x2274afc: mov    rax,QWORD PTR [r15]
    0x2274aff: mov    rdi,r15
    0x2274b02: call   QWORD PTR [rax+0x20]
    0x2274b05: test   al,al
    0x2274b07: je     2274b31
    0x2274b09: mov    rax,QWORD PTR [r15]
    0x2274b0c: xor    esi,esi
    0x2274b0e: mov    rdi,r15
    0x2274b11: call   QWORD PTR [rax+0xf8]
    0x2274b17: mov    rdi,r14
    0x2274b1a: mov    esi,eax
    0x2274b1c: call   1e67ac0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::AtRow(int) const@plt>
    0x2274b21: test   rax,rax
    0x2274b24: je     2274b31
    0x2274b26: mov    rdi,QWORD PTR [rbx]
    0x2274b29: mov    rsi,rax
    0x2274b2c: call   1e1a960 <GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::PseudoYield const*)@plt>
    0x2274b31: mov    rax,QWORD PTR [r15]
    0x2274b34: mov    rdi,r15
    0x2274b37: call   QWORD PTR [rax+0x38]
    0x2274b3a: add    rbx,0x8
    0x2274b3e: cmp    r12,rbx
    0x2274b41: jne    2274ae0
    0x2274b43: mov    rdi,r15
    0x2274b46: pop    rbx
    0x2274b47: pop    r12
    0x2274b49: pop    r13
    0x2274b4b: pop    r14
    0x2274b4d: pop    r15
    0x2274b4f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274b54: pop    rbx
    0x2274b55: pop    r12
    0x2274b57: pop    r13
    0x2274b59: pop    r14
    0x2274b5b: pop    r15
    0x2274b5d: ret
    0x2274b5e: jmp    2274b62
    0x2274b60: jmp    2274b62
    0x2274b62: mov    rbx,rax
    0x2274b65: mov    rdi,r15
    0x2274b68: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274b6d: mov    rdi,rbx
    0x2274b70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder>
// XP2 pending 0x2276aa0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2276aa0: push   r15
    0x2276aa2: push   r14
    0x2276aa4: push   r13
    0x2276aa6: push   r12
    0x2276aa8: push   rbx
    0x2276aa9: mov    r14,rdx
    0x2276aac: mov    r12,rsi
    0x2276aaf: mov    rbx,rdi
    0x2276ab2: mov    rax,QWORD PTR [rbx]
    0x2276ab5: mov    r15,QWORD PTR [rax+0x18]
    0x2276ab9: call   1eae050 <GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x2276abe: mov    edx,0xffffffff
    0x2276ac3: mov    rdi,rbx
    0x2276ac6: mov    rsi,rax
    0x2276ac9: call   r15
    0x2276acc: mov    r15,rax
    0x2276acf: test   r15,r15
    0x2276ad2: je     2276b74
    0x2276ad8: mov    rdi,r12
    0x2276adb: call   1e46f70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::begin()@plt>
    0x2276ae0: mov    rbx,rax
    0x2276ae3: mov    rdi,r12
    0x2276ae6: call   1f9b960 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::end()@plt>
    0x2276aeb: mov    r12,rax
    0x2276aee: cmp    rbx,r12
    0x2276af1: je     2276b63
    0x2276af3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2276b00: mov    rax,QWORD PTR [r15]
    0x2276b03: mov    r13,QWORD PTR [rax+0x68]
    0x2276b07: mov    rdi,QWORD PTR [rbx]
    0x2276b0a: call   1f984b0 <GameCore::Definition::UnitReplace::GetDatabaseRowId() const@plt>
    0x2276b0f: mov    esi,0x1
    0x2276b14: mov    rdi,r15
    0x2276b17: mov    edx,eax
    0x2276b19: call   r13
    0x2276b1c: mov    rax,QWORD PTR [r15]
    0x2276b1f: mov    rdi,r15
    0x2276b22: call   QWORD PTR [rax+0x20]
    0x2276b25: test   al,al
    0x2276b27: je     2276b51
    0x2276b29: mov    rax,QWORD PTR [r15]
    0x2276b2c: xor    esi,esi
    0x2276b2e: mov    rdi,r15
    0x2276b31: call   QWORD PTR [rax+0xf8]
    0x2276b37: mov    rdi,r14
    0x2276b3a: mov    esi,eax
    0x2276b3c: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2276b41: test   rax,rax
    0x2276b44: je     2276b51
    0x2276b46: mov    rdi,QWORD PTR [rbx]
    0x2276b49: mov    rsi,rax
    0x2276b4c: call   1ebed10 <GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitReplace*, GameCore::Definition::Unit const*)@plt>
    0x2276b51: mov    rax,QWORD PTR [r15]
    0x2276b54: mov    rdi,r15
    0x2276b57: call   QWORD PTR [rax+0x38]
    0x2276b5a: add    rbx,0x8
    0x2276b5e: cmp    r12,rbx
    0x2276b61: jne    2276b00
    0x2276b63: mov    rdi,r15
    0x2276b66: pop    rbx
    0x2276b67: pop    r12
    0x2276b69: pop    r13
    0x2276b6b: pop    r14
    0x2276b6d: pop    r15
    0x2276b6f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276b74: pop    rbx
    0x2276b75: pop    r12
    0x2276b77: pop    r13
    0x2276b79: pop    r14
    0x2276b7b: pop    r15
    0x2276b7d: ret
    0x2276b7e: jmp    2276b82
    0x2276b80: jmp    2276b82
    0x2276b82: mov    rbx,rax
    0x2276b85: mov    rdi,r15
    0x2276b88: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276b8d: mov    rdi,rbx
    0x2276b90: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276aa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitReplaceReplacementUnitReferencePropertyBuilder>
// XP2 pending 0x2276ba0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitReplaceReplacementUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2276ba0: push   r15
    0x2276ba2: push   r14
    0x2276ba4: push   r13
    0x2276ba6: push   r12
    0x2276ba8: push   rbx
    0x2276ba9: mov    r14,rdx
    0x2276bac: mov    r12,rsi
    0x2276baf: mov    rbx,rdi
    0x2276bb2: mov    rax,QWORD PTR [rbx]
    0x2276bb5: mov    r15,QWORD PTR [rax+0x18]
    0x2276bb9: call   1f5b050 <GameCore::Definition::UnitReplaceReplacementUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x2276bbe: mov    edx,0xffffffff
    0x2276bc3: mov    rdi,rbx
    0x2276bc6: mov    rsi,rax
    0x2276bc9: call   r15
    0x2276bcc: mov    r15,rax
    0x2276bcf: test   r15,r15
    0x2276bd2: je     2276c74
    0x2276bd8: mov    rdi,r12
    0x2276bdb: call   1e46f70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::begin()@plt>
    0x2276be0: mov    rbx,rax
    0x2276be3: mov    rdi,r12
    0x2276be6: call   1f9b960 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::end()@plt>
    0x2276beb: mov    r12,rax
    0x2276bee: cmp    rbx,r12
    0x2276bf1: je     2276c63
    0x2276bf3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2276c00: mov    rax,QWORD PTR [r15]
    0x2276c03: mov    r13,QWORD PTR [rax+0x68]
    0x2276c07: mov    rdi,QWORD PTR [rbx]
    0x2276c0a: call   1f984b0 <GameCore::Definition::UnitReplace::GetDatabaseRowId() const@plt>
    0x2276c0f: mov    esi,0x1
    0x2276c14: mov    rdi,r15
    0x2276c17: mov    edx,eax
    0x2276c19: call   r13
    0x2276c1c: mov    rax,QWORD PTR [r15]
    0x2276c1f: mov    rdi,r15
    0x2276c22: call   QWORD PTR [rax+0x20]
    0x2276c25: test   al,al
    0x2276c27: je     2276c51
    0x2276c29: mov    rax,QWORD PTR [r15]
    0x2276c2c: xor    esi,esi
    0x2276c2e: mov    rdi,r15
    0x2276c31: call   QWORD PTR [rax+0xf8]
    0x2276c37: mov    rdi,r14
    0x2276c3a: mov    esi,eax
    0x2276c3c: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2276c41: test   rax,rax
    0x2276c44: je     2276c51
    0x2276c46: mov    rdi,QWORD PTR [rbx]
    0x2276c49: mov    rsi,rax
    0x2276c4c: call   1f1ad20 <GameCore::Definition::UnitReplaceReplacementUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitReplace*, GameCore::Definition::Unit const*)@plt>
    0x2276c51: mov    rax,QWORD PTR [r15]
    0x2276c54: mov    rdi,r15
    0x2276c57: call   QWORD PTR [rax+0x38]
    0x2276c5a: add    rbx,0x8
    0x2276c5e: cmp    r12,rbx
    0x2276c61: jne    2276c00
    0x2276c63: mov    rdi,r15
    0x2276c66: pop    rbx
    0x2276c67: pop    r12
    0x2276c69: pop    r13
    0x2276c6b: pop    r14
    0x2276c6d: pop    r15
    0x2276c6f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276c74: pop    rbx
    0x2276c75: pop    r12
    0x2276c77: pop    r13
    0x2276c79: pop    r14
    0x2276c7b: pop    r15
    0x2276c7d: ret
    0x2276c7e: jmp    2276c82
    0x2276c80: jmp    2276c82
    0x2276c82: mov    rbx,rax
    0x2276c85: mov    rdi,r15
    0x2276c88: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276c8d: mov    rdi,rbx
    0x2276c90: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder>
// XP2 pending 0x2274de0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x2274de0: push   r15
    0x2274de2: push   r14
    0x2274de4: push   r13
    0x2274de6: push   r12
    0x2274de8: push   rbx
    0x2274de9: mov    r14,rdx
    0x2274dec: mov    r12,rsi
    0x2274def: mov    rbx,rdi
    0x2274df2: mov    rax,QWORD PTR [rbx]
    0x2274df5: mov    r15,QWORD PTR [rax+0x18]
    0x2274df9: call   1efb9a0 <GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x2274dfe: mov    edx,0xffffffff
    0x2274e03: mov    rdi,rbx
    0x2274e06: mov    rsi,rax
    0x2274e09: call   r15
    0x2274e0c: mov    r15,rax
    0x2274e0f: test   r15,r15
    0x2274e12: je     2274eb4
    0x2274e18: mov    rdi,r12
    0x2274e1b: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2274e20: mov    rbx,rax
    0x2274e23: mov    rdi,r12
    0x2274e26: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x2274e2b: mov    r12,rax
    0x2274e2e: cmp    rbx,r12
    0x2274e31: je     2274ea3
    0x2274e33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2274e40: mov    rax,QWORD PTR [r15]
    0x2274e43: mov    r13,QWORD PTR [rax+0x68]
    0x2274e47: mov    rdi,QWORD PTR [rbx]
    0x2274e4a: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x2274e4f: mov    esi,0x1
    0x2274e54: mov    rdi,r15
    0x2274e57: mov    edx,eax
    0x2274e59: call   r13
    0x2274e5c: mov    rax,QWORD PTR [r15]
    0x2274e5f: mov    rdi,r15
    0x2274e62: call   QWORD PTR [rax+0x20]
    0x2274e65: test   al,al
    0x2274e67: je     2274e91
    0x2274e69: mov    rax,QWORD PTR [r15]
    0x2274e6c: xor    esi,esi
    0x2274e6e: mov    rdi,r15
    0x2274e71: call   QWORD PTR [rax+0xf8]
    0x2274e77: mov    rdi,r14
    0x2274e7a: mov    esi,eax
    0x2274e7c: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x2274e81: test   rax,rax
    0x2274e84: je     2274e91
    0x2274e86: mov    rdi,QWORD PTR [rbx]
    0x2274e89: mov    rsi,rax
    0x2274e8c: call   1f3b800 <GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::Resource const*)@plt>
    0x2274e91: mov    rax,QWORD PTR [r15]
    0x2274e94: mov    rdi,r15
    0x2274e97: call   QWORD PTR [rax+0x38]
    0x2274e9a: add    rbx,0x8
    0x2274e9e: cmp    r12,rbx
    0x2274ea1: jne    2274e40
    0x2274ea3: mov    rdi,r15
    0x2274ea6: pop    rbx
    0x2274ea7: pop    r12
    0x2274ea9: pop    r13
    0x2274eab: pop    r14
    0x2274ead: pop    r15
    0x2274eaf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274eb4: pop    rbx
    0x2274eb5: pop    r12
    0x2274eb7: pop    r13
    0x2274eb9: pop    r14
    0x2274ebb: pop    r15
    0x2274ebd: ret
    0x2274ebe: jmp    2274ec2
    0x2274ec0: jmp    2274ec2
    0x2274ec2: mov    rbx,rax
    0x2274ec5: mov    rdi,r15
    0x2274ec8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274ecd: mov    rdi,rbx
    0x2274ed0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitTraitReferencePropertyBuilder>
// XP2 pending 0x2274ee0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitTraitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions) {
    /* XP2 assembly
    0x2274ee0: push   r15
    0x2274ee2: push   r14
    0x2274ee4: push   r13
    0x2274ee6: push   r12
    0x2274ee8: push   rbx
    0x2274ee9: mov    r14,rdx
    0x2274eec: mov    r12,rsi
    0x2274eef: mov    rbx,rdi
    0x2274ef2: mov    rax,QWORD PTR [rbx]
    0x2274ef5: mov    r15,QWORD PTR [rax+0x18]
    0x2274ef9: call   1f3ffc0 <GameCore::Definition::UnitTraitReferencePropertyBuilder::GetPropertySql()@plt>
    0x2274efe: mov    edx,0xffffffff
    0x2274f03: mov    rdi,rbx
    0x2274f06: mov    rsi,rax
    0x2274f09: call   r15
    0x2274f0c: mov    r15,rax
    0x2274f0f: test   r15,r15
    0x2274f12: je     2274fb4
    0x2274f18: mov    rdi,r12
    0x2274f1b: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2274f20: mov    rbx,rax
    0x2274f23: mov    rdi,r12
    0x2274f26: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x2274f2b: mov    r12,rax
    0x2274f2e: cmp    rbx,r12
    0x2274f31: je     2274fa3
    0x2274f33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2274f40: mov    rax,QWORD PTR [r15]
    0x2274f43: mov    r13,QWORD PTR [rax+0x68]
    0x2274f47: mov    rdi,QWORD PTR [rbx]
    0x2274f4a: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x2274f4f: mov    esi,0x1
    0x2274f54: mov    rdi,r15
    0x2274f57: mov    edx,eax
    0x2274f59: call   r13
    0x2274f5c: mov    rax,QWORD PTR [r15]
    0x2274f5f: mov    rdi,r15
    0x2274f62: call   QWORD PTR [rax+0x20]
    0x2274f65: test   al,al
    0x2274f67: je     2274f91
    0x2274f69: mov    rax,QWORD PTR [r15]
    0x2274f6c: xor    esi,esi
    0x2274f6e: mov    rdi,r15
    0x2274f71: call   QWORD PTR [rax+0xf8]
    0x2274f77: mov    rdi,r14
    0x2274f7a: mov    esi,eax
    0x2274f7c: call   1f5d680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int) const@plt>
    0x2274f81: test   rax,rax
    0x2274f84: je     2274f91
    0x2274f86: mov    rdi,QWORD PTR [rbx]
    0x2274f89: mov    rsi,rax
    0x2274f8c: call   1ecabc0 <GameCore::Definition::UnitTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::Trait const*)@plt>
    0x2274f91: mov    rax,QWORD PTR [r15]
    0x2274f94: mov    rdi,r15
    0x2274f97: call   QWORD PTR [rax+0x38]
    0x2274f9a: add    rbx,0x8
    0x2274f9e: cmp    r12,rbx
    0x2274fa1: jne    2274f40
    0x2274fa3: mov    rdi,r15
    0x2274fa6: pop    rbx
    0x2274fa7: pop    r12
    0x2274fa9: pop    r13
    0x2274fab: pop    r14
    0x2274fad: pop    r15
    0x2274faf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274fb4: pop    rbx
    0x2274fb5: pop    r12
    0x2274fb7: pop    r13
    0x2274fb9: pop    r14
    0x2274fbb: pop    r15
    0x2274fbd: ret
    0x2274fbe: jmp    2274fc2
    0x2274fc0: jmp    2274fc2
    0x2274fc2: mov    rbx,rax
    0x2274fc5: mov    rdi,r15
    0x2274fc8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274fcd: mov    rdi,rbx
    0x2274fd0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitUpgradeUnitReferencePropertyBuilder>
// XP2 pending 0x2276db0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitUpgradeUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2276db0: push   r15
    0x2276db2: push   r14
    0x2276db4: push   r13
    0x2276db6: push   r12
    0x2276db8: push   rbx
    0x2276db9: mov    r14,rdx
    0x2276dbc: mov    r12,rsi
    0x2276dbf: mov    rbx,rdi
    0x2276dc2: mov    rax,QWORD PTR [rbx]
    0x2276dc5: mov    r15,QWORD PTR [rax+0x18]
    0x2276dc9: call   1e07810 <GameCore::Definition::UnitUpgradeUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x2276dce: mov    edx,0xffffffff
    0x2276dd3: mov    rdi,rbx
    0x2276dd6: mov    rsi,rax
    0x2276dd9: call   r15
    0x2276ddc: mov    r15,rax
    0x2276ddf: test   r15,r15
    0x2276de2: je     2276e84
    0x2276de8: mov    rdi,r12
    0x2276deb: call   1f4f8b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::begin()@plt>
    0x2276df0: mov    rbx,rax
    0x2276df3: mov    rdi,r12
    0x2276df6: call   1f6a140 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::end()@plt>
    0x2276dfb: mov    r12,rax
    0x2276dfe: cmp    rbx,r12
    0x2276e01: je     2276e73
    0x2276e03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2276e10: mov    rax,QWORD PTR [r15]
    0x2276e13: mov    r13,QWORD PTR [rax+0x68]
    0x2276e17: mov    rdi,QWORD PTR [rbx]
    0x2276e1a: call   1f17150 <GameCore::Definition::UnitUpgrade::GetDatabaseRowId() const@plt>
    0x2276e1f: mov    esi,0x1
    0x2276e24: mov    rdi,r15
    0x2276e27: mov    edx,eax
    0x2276e29: call   r13
    0x2276e2c: mov    rax,QWORD PTR [r15]
    0x2276e2f: mov    rdi,r15
    0x2276e32: call   QWORD PTR [rax+0x20]
    0x2276e35: test   al,al
    0x2276e37: je     2276e61
    0x2276e39: mov    rax,QWORD PTR [r15]
    0x2276e3c: xor    esi,esi
    0x2276e3e: mov    rdi,r15
    0x2276e41: call   QWORD PTR [rax+0xf8]
    0x2276e47: mov    rdi,r14
    0x2276e4a: mov    esi,eax
    0x2276e4c: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2276e51: test   rax,rax
    0x2276e54: je     2276e61
    0x2276e56: mov    rdi,QWORD PTR [rbx]
    0x2276e59: mov    rsi,rax
    0x2276e5c: call   1f5b030 <GameCore::Definition::UnitUpgradeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitUpgrade*, GameCore::Definition::Unit const*)@plt>
    0x2276e61: mov    rax,QWORD PTR [r15]
    0x2276e64: mov    rdi,r15
    0x2276e67: call   QWORD PTR [rax+0x38]
    0x2276e6a: add    rbx,0x8
    0x2276e6e: cmp    r12,rbx
    0x2276e71: jne    2276e10
    0x2276e73: mov    rdi,r15
    0x2276e76: pop    rbx
    0x2276e77: pop    r12
    0x2276e79: pop    r13
    0x2276e7b: pop    r14
    0x2276e7d: pop    r15
    0x2276e7f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276e84: pop    rbx
    0x2276e85: pop    r12
    0x2276e87: pop    r13
    0x2276e89: pop    r14
    0x2276e8b: pop    r15
    0x2276e8d: ret
    0x2276e8e: jmp    2276e92
    0x2276e90: jmp    2276e92
    0x2276e92: mov    rbx,rax
    0x2276e95: mov    rdi,r15
    0x2276e98: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276e9d: mov    rdi,rbx
    0x2276ea0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitUpgradeUpgradeUnitReferencePropertyBuilder>
// XP2 pending 0x2276eb0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitUpgradeUpgradeUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2276eb0: push   r15
    0x2276eb2: push   r14
    0x2276eb4: push   r13
    0x2276eb6: push   r12
    0x2276eb8: push   rbx
    0x2276eb9: mov    r14,rdx
    0x2276ebc: mov    r12,rsi
    0x2276ebf: mov    rbx,rdi
    0x2276ec2: mov    rax,QWORD PTR [rbx]
    0x2276ec5: mov    r15,QWORD PTR [rax+0x18]
    0x2276ec9: call   1f7bef0 <GameCore::Definition::UnitUpgradeUpgradeUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x2276ece: mov    edx,0xffffffff
    0x2276ed3: mov    rdi,rbx
    0x2276ed6: mov    rsi,rax
    0x2276ed9: call   r15
    0x2276edc: mov    r15,rax
    0x2276edf: test   r15,r15
    0x2276ee2: je     2276f84
    0x2276ee8: mov    rdi,r12
    0x2276eeb: call   1f4f8b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::begin()@plt>
    0x2276ef0: mov    rbx,rax
    0x2276ef3: mov    rdi,r12
    0x2276ef6: call   1f6a140 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::end()@plt>
    0x2276efb: mov    r12,rax
    0x2276efe: cmp    rbx,r12
    0x2276f01: je     2276f73
    0x2276f03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2276f10: mov    rax,QWORD PTR [r15]
    0x2276f13: mov    r13,QWORD PTR [rax+0x68]
    0x2276f17: mov    rdi,QWORD PTR [rbx]
    0x2276f1a: call   1f17150 <GameCore::Definition::UnitUpgrade::GetDatabaseRowId() const@plt>
    0x2276f1f: mov    esi,0x1
    0x2276f24: mov    rdi,r15
    0x2276f27: mov    edx,eax
    0x2276f29: call   r13
    0x2276f2c: mov    rax,QWORD PTR [r15]
    0x2276f2f: mov    rdi,r15
    0x2276f32: call   QWORD PTR [rax+0x20]
    0x2276f35: test   al,al
    0x2276f37: je     2276f61
    0x2276f39: mov    rax,QWORD PTR [r15]
    0x2276f3c: xor    esi,esi
    0x2276f3e: mov    rdi,r15
    0x2276f41: call   QWORD PTR [rax+0xf8]
    0x2276f47: mov    rdi,r14
    0x2276f4a: mov    esi,eax
    0x2276f4c: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2276f51: test   rax,rax
    0x2276f54: je     2276f61
    0x2276f56: mov    rdi,QWORD PTR [rbx]
    0x2276f59: mov    rsi,rax
    0x2276f5c: call   1f643f0 <GameCore::Definition::UnitUpgradeUpgradeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitUpgrade*, GameCore::Definition::Unit const*)@plt>
    0x2276f61: mov    rax,QWORD PTR [r15]
    0x2276f64: mov    rdi,r15
    0x2276f67: call   QWORD PTR [rax+0x38]
    0x2276f6a: add    rbx,0x8
    0x2276f6e: cmp    r12,rbx
    0x2276f71: jne    2276f10
    0x2276f73: mov    rdi,r15
    0x2276f76: pop    rbx
    0x2276f77: pop    r12
    0x2276f79: pop    r13
    0x2276f7b: pop    r14
    0x2276f7d: pop    r15
    0x2276f7f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276f84: pop    rbx
    0x2276f85: pop    r12
    0x2276f87: pop    r13
    0x2276f89: pop    r14
    0x2276f8b: pop    r15
    0x2276f8d: ret
    0x2276f8e: jmp    2276f92
    0x2276f90: jmp    2276f92
    0x2276f92: mov    rbx,rax
    0x2276f95: mov    rdi,r15
    0x2276f98: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276f9d: mov    rdi,rbx
    0x2276fa0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276eb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitYieldReferencePropertyBuilder>
// XP2 pending 0x2275110
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2275110: push   r15
    0x2275112: push   r14
    0x2275114: push   r13
    0x2275116: push   r12
    0x2275118: push   rbx
    0x2275119: mov    r14,rdx
    0x227511c: mov    r12,rsi
    0x227511f: mov    rbx,rdi
    0x2275122: mov    rax,QWORD PTR [rbx]
    0x2275125: mov    r15,QWORD PTR [rax+0x18]
    0x2275129: call   1e9f3c0 <GameCore::Definition::UnitYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x227512e: mov    edx,0xffffffff
    0x2275133: mov    rdi,rbx
    0x2275136: mov    rsi,rax
    0x2275139: call   r15
    0x227513c: mov    r15,rax
    0x227513f: test   r15,r15
    0x2275142: je     22751e4
    0x2275148: mov    rdi,r12
    0x227514b: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2275150: mov    rbx,rax
    0x2275153: mov    rdi,r12
    0x2275156: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x227515b: mov    r12,rax
    0x227515e: cmp    rbx,r12
    0x2275161: je     22751d3
    0x2275163: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2275170: mov    rax,QWORD PTR [r15]
    0x2275173: mov    r13,QWORD PTR [rax+0x68]
    0x2275177: mov    rdi,QWORD PTR [rbx]
    0x227517a: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x227517f: mov    esi,0x1
    0x2275184: mov    rdi,r15
    0x2275187: mov    edx,eax
    0x2275189: call   r13
    0x227518c: mov    rax,QWORD PTR [r15]
    0x227518f: mov    rdi,r15
    0x2275192: call   QWORD PTR [rax+0x20]
    0x2275195: test   al,al
    0x2275197: je     22751c1
    0x2275199: mov    rax,QWORD PTR [r15]
    0x227519c: xor    esi,esi
    0x227519e: mov    rdi,r15
    0x22751a1: call   QWORD PTR [rax+0xf8]
    0x22751a7: mov    rdi,r14
    0x22751aa: mov    esi,eax
    0x22751ac: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x22751b1: test   rax,rax
    0x22751b4: je     22751c1
    0x22751b6: mov    rdi,QWORD PTR [rbx]
    0x22751b9: mov    rsi,rax
    0x22751bc: call   1e43940 <GameCore::Definition::UnitYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::Yield const*)@plt>
    0x22751c1: mov    rax,QWORD PTR [r15]
    0x22751c4: mov    rdi,r15
    0x22751c7: call   QWORD PTR [rax+0x38]
    0x22751ca: add    rbx,0x8
    0x22751ce: cmp    r12,rbx
    0x22751d1: jne    2275170
    0x22751d3: mov    rdi,r15
    0x22751d6: pop    rbx
    0x22751d7: pop    r12
    0x22751d9: pop    r13
    0x22751db: pop    r14
    0x22751dd: pop    r15
    0x22751df: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22751e4: pop    rbx
    0x22751e5: pop    r12
    0x22751e7: pop    r13
    0x22751e9: pop    r14
    0x22751eb: pop    r15
    0x22751ed: ret
    0x22751ee: jmp    22751f2
    0x22751f0: jmp    22751f2
    0x22751f2: mov    rbx,rax
    0x22751f5: mov    rdi,r15
    0x22751f8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22751fd: mov    rdi,rbx
    0x2275200: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2275110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_XP2ResourceReferencePropertyBuilder>
// XP2 pending 0x2277520
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_XP2ResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x2277520: push   r15
    0x2277522: push   r14
    0x2277524: push   r13
    0x2277526: push   r12
    0x2277528: push   rbx
    0x2277529: mov    r14,rdx
    0x227752c: mov    r12,rsi
    0x227752f: mov    rbx,rdi
    0x2277532: mov    rax,QWORD PTR [rbx]
    0x2277535: mov    r15,QWORD PTR [rax+0x18]
    0x2277539: call   1ecfbb0 <GameCore::Definition::Unit_XP2ResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x227753e: mov    edx,0xffffffff
    0x2277543: mov    rdi,rbx
    0x2277546: mov    rsi,rax
    0x2277549: call   r15
    0x227754c: mov    r15,rax
    0x227754f: test   r15,r15
    0x2277552: je     22775f4
    0x2277558: mov    rdi,r12
    0x227755b: call   1f19d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::begin()@plt>
    0x2277560: mov    rbx,rax
    0x2277563: mov    rdi,r12
    0x2277566: call   1fa9770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::end()@plt>
    0x227756b: mov    r12,rax
    0x227756e: cmp    rbx,r12
    0x2277571: je     22775e3
    0x2277573: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2277580: mov    rax,QWORD PTR [r15]
    0x2277583: mov    r13,QWORD PTR [rax+0x68]
    0x2277587: mov    rdi,QWORD PTR [rbx]
    0x227758a: call   1e270c0 <GameCore::Definition::Unit_XP2::GetDatabaseRowId() const@plt>
    0x227758f: mov    esi,0x1
    0x2277594: mov    rdi,r15
    0x2277597: mov    edx,eax
    0x2277599: call   r13
    0x227759c: mov    rax,QWORD PTR [r15]
    0x227759f: mov    rdi,r15
    0x22775a2: call   QWORD PTR [rax+0x20]
    0x22775a5: test   al,al
    0x22775a7: je     22775d1
    0x22775a9: mov    rax,QWORD PTR [r15]
    0x22775ac: xor    esi,esi
    0x22775ae: mov    rdi,r15
    0x22775b1: call   QWORD PTR [rax+0xf8]
    0x22775b7: mov    rdi,r14
    0x22775ba: mov    esi,eax
    0x22775bc: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x22775c1: test   rax,rax
    0x22775c4: je     22775d1
    0x22775c6: mov    rdi,QWORD PTR [rbx]
    0x22775c9: mov    rsi,rax
    0x22775cc: call   1e79530 <GameCore::Definition::Unit_XP2ResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_XP2*, GameCore::Definition::Resource const*)@plt>
    0x22775d1: mov    rax,QWORD PTR [r15]
    0x22775d4: mov    rdi,r15
    0x22775d7: call   QWORD PTR [rax+0x38]
    0x22775da: add    rbx,0x8
    0x22775de: cmp    r12,rbx
    0x22775e1: jne    2277580
    0x22775e3: mov    rdi,r15
    0x22775e6: pop    rbx
    0x22775e7: pop    r12
    0x22775e9: pop    r13
    0x22775eb: pop    r14
    0x22775ed: pop    r15
    0x22775ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22775f4: pop    rbx
    0x22775f5: pop    r12
    0x22775f7: pop    r13
    0x22775f9: pop    r14
    0x22775fb: pop    r15
    0x22775fd: ret
    0x22775fe: jmp    2277602
    0x2277600: jmp    2277602
    0x2277602: mov    rbx,rax
    0x2277605: mov    rdi,r15
    0x2277608: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227760d: mov    rdi,rbx
    0x2277610: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277520";
}
#endif // XP2 scaffold
