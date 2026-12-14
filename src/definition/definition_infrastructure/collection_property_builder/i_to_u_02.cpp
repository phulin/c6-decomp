
#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> >
// XP2 pending 0x2220990
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> & referencedDefinitions) {
    /* XP2 assembly
    0x2220990: push   rbp
    0x2220991: push   r15
    0x2220993: push   r14
    0x2220995: push   r13
    0x2220997: push   r12
    0x2220999: push   rbx
    0x222099a: sub    rsp,0x18
    0x222099e: mov    r14,rdx
    0x22209a1: mov    r12,rsi
    0x22209a4: mov    rbx,rdi
    0x22209a7: mov    rax,QWORD PTR [rbx]
    0x22209aa: mov    r15,QWORD PTR [rax+0x18]
    0x22209ae: call   1f3c070 <GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22209b3: mov    edx,0xffffffff
    0x22209b8: mov    rdi,rbx
    0x22209bb: mov    rsi,rax
    0x22209be: call   r15
    0x22209c1: mov    rbx,rax
    0x22209c4: test   rbx,rbx
    0x22209c7: je     2220a88
    0x22209cd: mov    rdi,r12
    0x22209d0: call   1ee2040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::begin()@plt>
    0x22209d5: mov    r15,rax
    0x22209d8: mov    rdi,r12
    0x22209db: call   1ed80f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::end()@plt>
    0x22209e0: mov    r12,rax
    0x22209e3: cmp    r15,r12
    0x22209e6: je     2220a80
    0x22209ec: mov    r13,rsp
    0x22209ef: mov    rdi,r13
    0x22209f2: call   1f32610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::DefinitionReferenceCollection()@plt>
    0x22209f7: mov    rax,QWORD PTR [rbx]
    0x22209fa: mov    rbp,QWORD PTR [rax+0x68]
    0x22209fe: mov    rdi,QWORD PTR [r15]
    0x2220a01: call   1e5c1c0 <GameCore::Definition::Agenda::GetDatabaseRowId() const@plt>
    0x2220a06: mov    esi,0x1
    0x2220a0b: mov    rdi,rbx
    0x2220a0e: mov    edx,eax
    0x2220a10: call   rbp
    0x2220a12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2220a20: mov    rax,QWORD PTR [rbx]
    0x2220a23: mov    rdi,rbx
    0x2220a26: call   QWORD PTR [rax+0x20]
    0x2220a29: test   al,al
    0x2220a2b: je     2220a57
    0x2220a2d: mov    rax,QWORD PTR [rbx]
    0x2220a30: xor    esi,esi
    0x2220a32: mov    rdi,rbx
    0x2220a35: call   QWORD PTR [rax+0xf8]
    0x2220a3b: mov    rdi,r14
    0x2220a3e: mov    esi,eax
    0x2220a40: call   1f99560 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::AtRow(int) const@plt>
    0x2220a45: test   rax,rax
    0x2220a48: je     2220a20
    0x2220a4a: mov    rdi,r13
    0x2220a4d: mov    rsi,rax
    0x2220a50: call   1e7a830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::push_back(GameCore::Definition::RandomAgenda const*)@plt>
    0x2220a55: jmp    2220a20
    0x2220a57: mov    rdi,QWORD PTR [r15]
    0x2220a5a: mov    rsi,r13
    0x2220a5d: call   1e198f0 <GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Agenda*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>&&)@plt>
    0x2220a62: mov    rax,QWORD PTR [rbx]
    0x2220a65: mov    rdi,rbx
    0x2220a68: call   QWORD PTR [rax+0x38]
    0x2220a6b: mov    rdi,r13
    0x2220a6e: call   1ef9460 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::~DefinitionReferenceCollection()@plt>
    0x2220a73: add    r15,0x8
    0x2220a77: cmp    r15,r12
    0x2220a7a: jne    22209ef
    0x2220a80: mov    rdi,rbx
    0x2220a83: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220a88: add    rsp,0x18
    0x2220a8c: pop    rbx
    0x2220a8d: pop    r12
    0x2220a8f: pop    r13
    0x2220a91: pop    r14
    0x2220a93: pop    r15
    0x2220a95: pop    rbp
    0x2220a96: ret
    0x2220a97: jmp    2220a9d
    0x2220a99: jmp    2220a9d
    0x2220a9b: jmp    2220a9d
    0x2220a9d: mov    r14,rax
    0x2220aa0: mov    rdi,rsp
    0x2220aa3: call   1ef9460 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::~DefinitionReferenceCollection()@plt>
    0x2220aa8: mov    rdi,rbx
    0x2220aab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220ab0: mov    rdi,r14
    0x2220ab3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2220990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> >
// XP2 pending 0x2220bf0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions) {
    /* XP2 assembly
    0x2220bf0: push   rbp
    0x2220bf1: push   r15
    0x2220bf3: push   r14
    0x2220bf5: push   r13
    0x2220bf7: push   r12
    0x2220bf9: push   rbx
    0x2220bfa: sub    rsp,0x18
    0x2220bfe: mov    r14,rdx
    0x2220c01: mov    r12,rsi
    0x2220c04: mov    rbx,rdi
    0x2220c07: mov    rax,QWORD PTR [rbx]
    0x2220c0a: mov    r15,QWORD PTR [rax+0x18]
    0x2220c0e: call   1e63310 <GameCore::Definition::AgendaTraitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2220c13: mov    edx,0xffffffff
    0x2220c18: mov    rdi,rbx
    0x2220c1b: mov    rsi,rax
    0x2220c1e: call   r15
    0x2220c21: mov    rbx,rax
    0x2220c24: test   rbx,rbx
    0x2220c27: je     2220ce8
    0x2220c2d: mov    rdi,r12
    0x2220c30: call   1ee2040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::begin()@plt>
    0x2220c35: mov    r15,rax
    0x2220c38: mov    rdi,r12
    0x2220c3b: call   1ed80f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::end()@plt>
    0x2220c40: mov    r12,rax
    0x2220c43: cmp    r15,r12
    0x2220c46: je     2220ce0
    0x2220c4c: mov    r13,rsp
    0x2220c4f: mov    rdi,r13
    0x2220c52: call   1e1f280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::DefinitionReferenceCollection()@plt>
    0x2220c57: mov    rax,QWORD PTR [rbx]
    0x2220c5a: mov    rbp,QWORD PTR [rax+0x68]
    0x2220c5e: mov    rdi,QWORD PTR [r15]
    0x2220c61: call   1e5c1c0 <GameCore::Definition::Agenda::GetDatabaseRowId() const@plt>
    0x2220c66: mov    esi,0x1
    0x2220c6b: mov    rdi,rbx
    0x2220c6e: mov    edx,eax
    0x2220c70: call   rbp
    0x2220c72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2220c80: mov    rax,QWORD PTR [rbx]
    0x2220c83: mov    rdi,rbx
    0x2220c86: call   QWORD PTR [rax+0x20]
    0x2220c89: test   al,al
    0x2220c8b: je     2220cb7
    0x2220c8d: mov    rax,QWORD PTR [rbx]
    0x2220c90: xor    esi,esi
    0x2220c92: mov    rdi,rbx
    0x2220c95: call   QWORD PTR [rax+0xf8]
    0x2220c9b: mov    rdi,r14
    0x2220c9e: mov    esi,eax
    0x2220ca0: call   1f5d680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int) const@plt>
    0x2220ca5: test   rax,rax
    0x2220ca8: je     2220c80
    0x2220caa: mov    rdi,r13
    0x2220cad: mov    rsi,rax
    0x2220cb0: call   1e92b30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::push_back(GameCore::Definition::Trait const*)@plt>
    0x2220cb5: jmp    2220c80
    0x2220cb7: mov    rdi,QWORD PTR [r15]
    0x2220cba: mov    rsi,r13
    0x2220cbd: call   1e18a30 <GameCore::Definition::AgendaTraitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Agenda*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    0x2220cc2: mov    rax,QWORD PTR [rbx]
    0x2220cc5: mov    rdi,rbx
    0x2220cc8: call   QWORD PTR [rax+0x38]
    0x2220ccb: mov    rdi,r13
    0x2220cce: call   1f6a3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection()@plt>
    0x2220cd3: add    r15,0x8
    0x2220cd7: cmp    r15,r12
    0x2220cda: jne    2220c4f
    0x2220ce0: mov    rdi,rbx
    0x2220ce3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220ce8: add    rsp,0x18
    0x2220cec: pop    rbx
    0x2220ced: pop    r12
    0x2220cef: pop    r13
    0x2220cf1: pop    r14
    0x2220cf3: pop    r15
    0x2220cf5: pop    rbp
    0x2220cf6: ret
    0x2220cf7: jmp    2220cfd
    0x2220cf9: jmp    2220cfd
    0x2220cfb: jmp    2220cfd
    0x2220cfd: mov    r14,rax
    0x2220d00: mov    rdi,rsp
    0x2220d03: call   1f6a3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection()@plt>
    0x2220d08: mov    rdi,rbx
    0x2220d0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2220d10: mov    rdi,r14
    0x2220d13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2220bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree> >
// XP2 pending 0x2222df0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree> >::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> & referencedDefinitions) {
    /* XP2 assembly
    0x2222df0: push   rbp
    0x2222df1: push   r15
    0x2222df3: push   r14
    0x2222df5: push   r13
    0x2222df7: push   r12
    0x2222df9: push   rbx
    0x2222dfa: sub    rsp,0x18
    0x2222dfe: mov    r14,rdx
    0x2222e01: mov    r12,rsi
    0x2222e04: mov    rbx,rdi
    0x2222e07: mov    rax,QWORD PTR [rbx]
    0x2222e0a: mov    r15,QWORD PTR [rax+0x18]
    0x2222e0e: call   1f915e0 <GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2222e13: mov    edx,0xffffffff
    0x2222e18: mov    rdi,rbx
    0x2222e1b: mov    rsi,rax
    0x2222e1e: call   r15
    0x2222e21: mov    rbx,rax
    0x2222e24: test   rbx,rbx
    0x2222e27: je     2222ee8
    0x2222e2d: mov    rdi,r12
    0x2222e30: call   1eb6570 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::begin()@plt>
    0x2222e35: mov    r15,rax
    0x2222e38: mov    rdi,r12
    0x2222e3b: call   1fabba0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::end()@plt>
    0x2222e40: mov    r12,rax
    0x2222e43: cmp    r15,r12
    0x2222e46: je     2222ee0
    0x2222e4c: mov    r13,rsp
    0x2222e4f: mov    rdi,r13
    0x2222e52: call   1e3bf30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>::DefinitionReferenceCollection()@plt>
    0x2222e57: mov    rax,QWORD PTR [rbx]
    0x2222e5a: mov    rbp,QWORD PTR [rax+0x68]
    0x2222e5e: mov    rdi,QWORD PTR [r15]
    0x2222e61: call   1ec2600 <GameCore::Definition::BehaviorTree::GetDatabaseRowId() const@plt>
    0x2222e66: mov    esi,0x1
    0x2222e6b: mov    rdi,rbx
    0x2222e6e: mov    edx,eax
    0x2222e70: call   rbp
    0x2222e72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2222e80: mov    rax,QWORD PTR [rbx]
    0x2222e83: mov    rdi,rbx
    0x2222e86: call   QWORD PTR [rax+0x20]
    0x2222e89: test   al,al
    0x2222e8b: je     2222eb7
    0x2222e8d: mov    rax,QWORD PTR [rbx]
    0x2222e90: xor    esi,esi
    0x2222e92: mov    rdi,rbx
    0x2222e95: call   QWORD PTR [rax+0xf8]
    0x2222e9b: mov    rdi,r14
    0x2222e9e: mov    esi,eax
    0x2222ea0: call   1f1bf30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::AtRow(int) const@plt>
    0x2222ea5: test   rax,rax
    0x2222ea8: je     2222e80
    0x2222eaa: mov    rdi,r13
    0x2222ead: mov    rsi,rax
    0x2222eb0: call   1e7ae90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>::push_back(GameCore::Definition::TriggeredBehaviorTree const*)@plt>
    0x2222eb5: jmp    2222e80
    0x2222eb7: mov    rdi,QWORD PTR [r15]
    0x2222eba: mov    rsi,r13
    0x2222ebd: call   1e60690 <GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder::AssignProperty(GameCore::Definition::BehaviorTree*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>&&)@plt>
    0x2222ec2: mov    rax,QWORD PTR [rbx]
    0x2222ec5: mov    rdi,rbx
    0x2222ec8: call   QWORD PTR [rax+0x38]
    0x2222ecb: mov    rdi,r13
    0x2222ece: call   1e6ad80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>::~DefinitionReferenceCollection()@plt>
    0x2222ed3: add    r15,0x8
    0x2222ed7: cmp    r15,r12
    0x2222eda: jne    2222e4f
    0x2222ee0: mov    rdi,rbx
    0x2222ee3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2222ee8: add    rsp,0x18
    0x2222eec: pop    rbx
    0x2222eed: pop    r12
    0x2222eef: pop    r13
    0x2222ef1: pop    r14
    0x2222ef3: pop    r15
    0x2222ef5: pop    rbp
    0x2222ef6: ret
    0x2222ef7: jmp    2222efd
    0x2222ef9: jmp    2222efd
    0x2222efb: jmp    2222efd
    0x2222efd: mov    r14,rax
    0x2222f00: mov    rdi,rsp
    0x2222f03: call   1e6ad80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>::~DefinitionReferenceCollection()@plt>
    0x2222f08: mov    rdi,rbx
    0x2222f0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2222f10: mov    rdi,r14
    0x2222f13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2222df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding> >
// XP2 pending 0x2225530
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> & referencedDefinitions) {
    /* XP2 assembly
    0x2225530: push   rbp
    0x2225531: push   r15
    0x2225533: push   r14
    0x2225535: push   r13
    0x2225537: push   r12
    0x2225539: push   rbx
    0x222553a: sub    rsp,0x18
    0x222553e: mov    r14,rdx
    0x2225541: mov    r12,rsi
    0x2225544: mov    rbx,rdi
    0x2225547: mov    rax,QWORD PTR [rbx]
    0x222554a: mov    r15,QWORD PTR [rax+0x18]
    0x222554e: call   1e5d9a0 <GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x2225553: mov    edx,0xffffffff
    0x2225558: mov    rdi,rbx
    0x222555b: mov    rsi,rax
    0x222555e: call   r15
    0x2225561: mov    rbx,rax
    0x2225564: test   rbx,rbx
    0x2225567: je     2225628
    0x222556d: mov    rdi,r12
    0x2225570: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2225575: mov    r15,rax
    0x2225578: mov    rdi,r12
    0x222557b: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2225580: mov    r12,rax
    0x2225583: cmp    r15,r12
    0x2225586: je     2225620
    0x222558c: mov    r13,rsp
    0x222558f: mov    rdi,r13
    0x2225592: call   1f7c440 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::DefinitionReferenceCollection()@plt>
    0x2225597: mov    rax,QWORD PTR [rbx]
    0x222559a: mov    rbp,QWORD PTR [rax+0x68]
    0x222559e: mov    rdi,QWORD PTR [r15]
    0x22255a1: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x22255a6: mov    esi,0x1
    0x22255ab: mov    rdi,rbx
    0x22255ae: mov    edx,eax
    0x22255b0: call   rbp
    0x22255b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22255c0: mov    rax,QWORD PTR [rbx]
    0x22255c3: mov    rdi,rbx
    0x22255c6: call   QWORD PTR [rax+0x20]
    0x22255c9: test   al,al
    0x22255cb: je     22255f7
    0x22255cd: mov    rax,QWORD PTR [rbx]
    0x22255d0: xor    esi,esi
    0x22255d2: mov    rdi,rbx
    0x22255d5: call   QWORD PTR [rax+0xf8]
    0x22255db: mov    rdi,r14
    0x22255de: mov    esi,eax
    0x22255e0: call   1faf190 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::AtRow(int) const@plt>
    0x22255e5: test   rax,rax
    0x22255e8: je     22255c0
    0x22255ea: mov    rdi,r13
    0x22255ed: mov    rsi,rax
    0x22255f0: call   1ed0480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::push_back(GameCore::Definition::MutuallyExclusiveBuilding const*)@plt>
    0x22255f5: jmp    22255c0
    0x22255f7: mov    rdi,QWORD PTR [r15]
    0x22255fa: mov    rsi,r13
    0x22255fd: call   1e30980 <GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>&&)@plt>
    0x2225602: mov    rax,QWORD PTR [rbx]
    0x2225605: mov    rdi,rbx
    0x2225608: call   QWORD PTR [rax+0x38]
    0x222560b: mov    rdi,r13
    0x222560e: call   1e448c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::~DefinitionReferenceCollection()@plt>
    0x2225613: add    r15,0x8
    0x2225617: cmp    r15,r12
    0x222561a: jne    222558f
    0x2225620: mov    rdi,rbx
    0x2225623: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225628: add    rsp,0x18
    0x222562c: pop    rbx
    0x222562d: pop    r12
    0x222562f: pop    r13
    0x2225631: pop    r14
    0x2225633: pop    r15
    0x2225635: pop    rbp
    0x2225636: ret
    0x2225637: jmp    222563d
    0x2225639: jmp    222563d
    0x222563b: jmp    222563d
    0x222563d: mov    r14,rax
    0x2225640: mov    rdi,rsp
    0x2225643: call   1e448c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::~DefinitionReferenceCollection()@plt>
    0x2225648: mov    rdi,rbx
    0x222564b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2225650: mov    rdi,r14
    0x2225653: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2225530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> >
// XP2 pending 0x2225f20
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> & referencedDefinitions) {
    /* XP2 assembly
    0x2225f20: push   rbp
    0x2225f21: push   r15
    0x2225f23: push   r14
    0x2225f25: push   r13
    0x2225f27: push   r12
    0x2225f29: push   rbx
    0x2225f2a: sub    rsp,0x18
    0x2225f2e: mov    r14,rdx
    0x2225f31: mov    r12,rsi
    0x2225f34: mov    rbx,rdi
    0x2225f37: mov    rax,QWORD PTR [rbx]
    0x2225f3a: mov    r15,QWORD PTR [rax+0x18]
    0x2225f3e: call   1e47770 <GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2225f43: mov    edx,0xffffffff
    0x2225f48: mov    rdi,rbx
    0x2225f4b: mov    rsi,rax
    0x2225f4e: call   r15
    0x2225f51: mov    rbx,rax
    0x2225f54: test   rbx,rbx
    0x2225f57: je     2226018
    0x2225f5d: mov    rdi,r12
    0x2225f60: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x2225f65: mov    r15,rax
    0x2225f68: mov    rdi,r12
    0x2225f6b: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2225f70: mov    r12,rax
    0x2225f73: cmp    r15,r12
    0x2225f76: je     2226010
    0x2225f7c: mov    r13,rsp
    0x2225f7f: mov    rdi,r13
    0x2225f82: call   1f3dfd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::DefinitionReferenceCollection()@plt>
    0x2225f87: mov    rax,QWORD PTR [rbx]
    0x2225f8a: mov    rbp,QWORD PTR [rax+0x68]
    0x2225f8e: mov    rdi,QWORD PTR [r15]
    0x2225f91: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2225f96: mov    esi,0x1
    0x2225f9b: mov    rdi,rbx
    0x2225f9e: mov    edx,eax
    0x2225fa0: call   rbp
    0x2225fa2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2225fb0: mov    rax,QWORD PTR [rbx]
    0x2225fb3: mov    rdi,rbx
    0x2225fb6: call   QWORD PTR [rax+0x20]
    0x2225fb9: test   al,al
    0x2225fbb: je     2225fe7
    0x2225fbd: mov    rax,QWORD PTR [rbx]
    0x2225fc0: xor    esi,esi
    0x2225fc2: mov    rdi,rbx
    0x2225fc5: call   QWORD PTR [rax+0xf8]
    0x2225fcb: mov    rdi,r14
    0x2225fce: mov    esi,eax
    0x2225fd0: call   1e4a7d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::AtRow(int) const@plt>
    0x2225fd5: test   rax,rax
    0x2225fd8: je     2225fb0
    0x2225fda: mov    rdi,r13
    0x2225fdd: mov    rsi,rax
    0x2225fe0: call   1f040d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::push_back(GameCore::Definition::StartingBuilding const*)@plt>
    0x2225fe5: jmp    2225fb0
    0x2225fe7: mov    rdi,QWORD PTR [r15]
    0x2225fea: mov    rsi,r13
    0x2225fed: call   1f12f30 <GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>&&)@plt>
    0x2225ff2: mov    rax,QWORD PTR [rbx]
    0x2225ff5: mov    rdi,rbx
    0x2225ff8: call   QWORD PTR [rax+0x38]
    0x2225ffb: mov    rdi,r13
    0x2225ffe: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x2226003: add    r15,0x8
    0x2226007: cmp    r15,r12
    0x222600a: jne    2225f7f
    0x2226010: mov    rdi,rbx
    0x2226013: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226018: add    rsp,0x18
    0x222601c: pop    rbx
    0x222601d: pop    r12
    0x222601f: pop    r13
    0x2226021: pop    r14
    0x2226023: pop    r15
    0x2226025: pop    rbp
    0x2226026: ret
    0x2226027: jmp    222602d
    0x2226029: jmp    222602d
    0x222602b: jmp    222602d
    0x222602d: mov    r14,rax
    0x2226030: mov    rdi,rsp
    0x2226033: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x2226038: mov    rdi,rbx
    0x222603b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2226040: mov    rdi,r14
    0x2226043: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2225f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
// XP2 pending 0x22263b0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x22263b0: push   rbp
    0x22263b1: push   r15
    0x22263b3: push   r14
    0x22263b5: push   r13
    0x22263b7: push   r12
    0x22263b9: push   rbx
    0x22263ba: sub    rsp,0x18
    0x22263be: mov    r14,rdx
    0x22263c1: mov    r12,rsi
    0x22263c4: mov    rbx,rdi
    0x22263c7: mov    rax,QWORD PTR [rbx]
    0x22263ca: mov    r15,QWORD PTR [rax+0x18]
    0x22263ce: call   1f00be0 <GameCore::Definition::BuildingValidTerrainsPropertyBuilder::GetPropertySql()@plt>
    0x22263d3: mov    edx,0xffffffff
    0x22263d8: mov    rdi,rbx
    0x22263db: mov    rsi,rax
    0x22263de: call   r15
    0x22263e1: mov    rbx,rax
    0x22263e4: test   rbx,rbx
    0x22263e7: je     22264a8
    0x22263ed: mov    rdi,r12
    0x22263f0: call   1f92590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin()@plt>
    0x22263f5: mov    r15,rax
    0x22263f8: mov    rdi,r12
    0x22263fb: call   1e055a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end()@plt>
    0x2226400: mov    r12,rax
    0x2226403: cmp    r15,r12
    0x2226406: je     22264a0
    0x222640c: mov    r13,rsp
    0x222640f: mov    rdi,r13
    0x2226412: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x2226417: mov    rax,QWORD PTR [rbx]
    0x222641a: mov    rbp,QWORD PTR [rax+0x68]
    0x222641e: mov    rdi,QWORD PTR [r15]
    0x2226421: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2226426: mov    esi,0x1
    0x222642b: mov    rdi,rbx
    0x222642e: mov    edx,eax
    0x2226430: call   rbp
    0x2226432: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2226440: mov    rax,QWORD PTR [rbx]
    0x2226443: mov    rdi,rbx
    0x2226446: call   QWORD PTR [rax+0x20]
    0x2226449: test   al,al
    0x222644b: je     2226477
    0x222644d: mov    rax,QWORD PTR [rbx]
    0x2226450: xor    esi,esi
    0x2226452: mov    rdi,rbx
    0x2226455: call   QWORD PTR [rax+0xf8]
    0x222645b: mov    rdi,r14
    0x222645e: mov    esi,eax
    0x2226460: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x2226465: test   rax,rax
    0x2226468: je     2226440
    0x222646a: mov    rdi,r13
    0x222646d: mov    rsi,rax
    0x2226470: call   1f74210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::push_back(GameCore::Definition::Terrain const*)@plt>
    0x2226475: jmp    2226440
    0x2226477: mov    rdi,QWORD PTR [r15]
    0x222647a: mov    rsi,r13
    0x222647d: call   1f58ca0 <GameCore::Definition::BuildingValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Building*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    0x2226482: mov    rax,QWORD PTR [rbx]
    0x2226485: mov    rdi,rbx
    0x2226488: call   QWORD PTR [rax+0x38]
    0x222648b: mov    rdi,r13
    0x222648e: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x2226493: add    r15,0x8
    0x2226497: cmp    r15,r12
    0x222649a: jne    222640f
    0x22264a0: mov    rdi,rbx
    0x22264a3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22264a8: add    rsp,0x18
    0x22264ac: pop    rbx
    0x22264ad: pop    r12
    0x22264af: pop    r13
    0x22264b1: pop    r14
    0x22264b3: pop    r15
    0x22264b5: pop    rbp
    0x22264b6: ret
    0x22264b7: jmp    22264bd
    0x22264b9: jmp    22264bd
    0x22264bb: jmp    22264bd
    0x22264bd: mov    r14,rax
    0x22264c0: mov    rdi,rsp
    0x22264c3: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x22264c8: mov    rdi,rbx
    0x22264cb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22264d0: mov    rdi,r14
    0x22264d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22263b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> >
// XP2 pending 0x2228cc0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & referencedDefinitions) {
    /* XP2 assembly
    0x2228cc0: push   rbp
    0x2228cc1: push   r15
    0x2228cc3: push   r14
    0x2228cc5: push   r13
    0x2228cc7: push   r12
    0x2228cc9: push   rbx
    0x2228cca: sub    rsp,0x18
    0x2228cce: mov    r14,rdx
    0x2228cd1: mov    r12,rsi
    0x2228cd4: mov    rbx,rdi
    0x2228cd7: mov    rax,QWORD PTR [rbx]
    0x2228cda: mov    r15,QWORD PTR [rax+0x18]
    0x2228cde: call   1f1f670 <GameCore::Definition::CivicImprovementTourismCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2228ce3: mov    edx,0xffffffff
    0x2228ce8: mov    rdi,rbx
    0x2228ceb: mov    rsi,rax
    0x2228cee: call   r15
    0x2228cf1: mov    rbx,rax
    0x2228cf4: test   rbx,rbx
    0x2228cf7: je     2228db8
    0x2228cfd: mov    rdi,r12
    0x2228d00: call   1e8f1d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin()@plt>
    0x2228d05: mov    r15,rax
    0x2228d08: mov    rdi,r12
    0x2228d0b: call   1e2f810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end()@plt>
    0x2228d10: mov    r12,rax
    0x2228d13: cmp    r15,r12
    0x2228d16: je     2228db0
    0x2228d1c: mov    r13,rsp
    0x2228d1f: mov    rdi,r13
    0x2228d22: call   1ea21f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::DefinitionReferenceCollection()@plt>
    0x2228d27: mov    rax,QWORD PTR [rbx]
    0x2228d2a: mov    rbp,QWORD PTR [rax+0x68]
    0x2228d2e: mov    rdi,QWORD PTR [r15]
    0x2228d31: call   1e029c0 <GameCore::Definition::Civic::GetDatabaseRowId() const@plt>
    0x2228d36: mov    esi,0x1
    0x2228d3b: mov    rdi,rbx
    0x2228d3e: mov    edx,eax
    0x2228d40: call   rbp
    0x2228d42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2228d50: mov    rax,QWORD PTR [rbx]
    0x2228d53: mov    rdi,rbx
    0x2228d56: call   QWORD PTR [rax+0x20]
    0x2228d59: test   al,al
    0x2228d5b: je     2228d87
    0x2228d5d: mov    rax,QWORD PTR [rbx]
    0x2228d60: xor    esi,esi
    0x2228d62: mov    rdi,rbx
    0x2228d65: call   QWORD PTR [rax+0xf8]
    0x2228d6b: mov    rdi,r14
    0x2228d6e: mov    esi,eax
    0x2228d70: call   1e4f700 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::AtRow(int) const@plt>
    0x2228d75: test   rax,rax
    0x2228d78: je     2228d50
    0x2228d7a: mov    rdi,r13
    0x2228d7d: mov    rsi,rax
    0x2228d80: call   1ee96b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::push_back(GameCore::Definition::Improvement_Tourism const*)@plt>
    0x2228d85: jmp    2228d50
    0x2228d87: mov    rdi,QWORD PTR [r15]
    0x2228d8a: mov    rsi,r13
    0x2228d8d: call   1f92b00 <GameCore::Definition::CivicImprovementTourismCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>&&)@plt>
    0x2228d92: mov    rax,QWORD PTR [rbx]
    0x2228d95: mov    rdi,rbx
    0x2228d98: call   QWORD PTR [rax+0x38]
    0x2228d9b: mov    rdi,r13
    0x2228d9e: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x2228da3: add    r15,0x8
    0x2228da7: cmp    r15,r12
    0x2228daa: jne    2228d1f
    0x2228db0: mov    rdi,rbx
    0x2228db3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228db8: add    rsp,0x18
    0x2228dbc: pop    rbx
    0x2228dbd: pop    r12
    0x2228dbf: pop    r13
    0x2228dc1: pop    r14
    0x2228dc3: pop    r15
    0x2228dc5: pop    rbp
    0x2228dc6: ret
    0x2228dc7: jmp    2228dcd
    0x2228dc9: jmp    2228dcd
    0x2228dcb: jmp    2228dcd
    0x2228dcd: mov    r14,rax
    0x2228dd0: mov    rdi,rsp
    0x2228dd3: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x2228dd8: mov    rdi,rbx
    0x2228ddb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2228de0: mov    rdi,r14
    0x2228de3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> >
// XP2 pending 0x2229050
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & referencedDefinitions) {
    /* XP2 assembly
    0x2229050: push   rbp
    0x2229051: push   r15
    0x2229053: push   r14
    0x2229055: push   r13
    0x2229057: push   r12
    0x2229059: push   rbx
    0x222905a: sub    rsp,0x18
    0x222905e: mov    r14,rdx
    0x2229061: mov    r12,rsi
    0x2229064: mov    rbx,rdi
    0x2229067: mov    rax,QWORD PTR [rbx]
    0x222906a: mov    r15,QWORD PTR [rax+0x18]
    0x222906e: call   1f4ca50 <GameCore::Definition::CivicPolicyCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2229073: mov    edx,0xffffffff
    0x2229078: mov    rdi,rbx
    0x222907b: mov    rsi,rax
    0x222907e: call   r15
    0x2229081: mov    rbx,rax
    0x2229084: test   rbx,rbx
    0x2229087: je     2229148
    0x222908d: mov    rdi,r12
    0x2229090: call   1e8f1d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin()@plt>
    0x2229095: mov    r15,rax
    0x2229098: mov    rdi,r12
    0x222909b: call   1e2f810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end()@plt>
    0x22290a0: mov    r12,rax
    0x22290a3: cmp    r15,r12
    0x22290a6: je     2229140
    0x22290ac: mov    r13,rsp
    0x22290af: mov    rdi,r13
    0x22290b2: call   1f87c80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::DefinitionReferenceCollection()@plt>
    0x22290b7: mov    rax,QWORD PTR [rbx]
    0x22290ba: mov    rbp,QWORD PTR [rax+0x68]
    0x22290be: mov    rdi,QWORD PTR [r15]
    0x22290c1: call   1e029c0 <GameCore::Definition::Civic::GetDatabaseRowId() const@plt>
    0x22290c6: mov    esi,0x1
    0x22290cb: mov    rdi,rbx
    0x22290ce: mov    edx,eax
    0x22290d0: call   rbp
    0x22290d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22290e0: mov    rax,QWORD PTR [rbx]
    0x22290e3: mov    rdi,rbx
    0x22290e6: call   QWORD PTR [rax+0x20]
    0x22290e9: test   al,al
    0x22290eb: je     2229117
    0x22290ed: mov    rax,QWORD PTR [rbx]
    0x22290f0: xor    esi,esi
    0x22290f2: mov    rdi,rbx
    0x22290f5: call   QWORD PTR [rax+0xf8]
    0x22290fb: mov    rdi,r14
    0x22290fe: mov    esi,eax
    0x2229100: call   1f34410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::AtRow(int) const@plt>
    0x2229105: test   rax,rax
    0x2229108: je     22290e0
    0x222910a: mov    rdi,r13
    0x222910d: mov    rsi,rax
    0x2229110: call   1e0d640 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::push_back(GameCore::Definition::Policy const*)@plt>
    0x2229115: jmp    22290e0
    0x2229117: mov    rdi,QWORD PTR [r15]
    0x222911a: mov    rsi,r13
    0x222911d: call   1f99610 <GameCore::Definition::CivicPolicyCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>&&)@plt>
    0x2229122: mov    rax,QWORD PTR [rbx]
    0x2229125: mov    rdi,rbx
    0x2229128: call   QWORD PTR [rax+0x38]
    0x222912b: mov    rdi,r13
    0x222912e: call   1e3b950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::~DefinitionReferenceCollection()@plt>
    0x2229133: add    r15,0x8
    0x2229137: cmp    r15,r12
    0x222913a: jne    22290af
    0x2229140: mov    rdi,rbx
    0x2229143: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229148: add    rsp,0x18
    0x222914c: pop    rbx
    0x222914d: pop    r12
    0x222914f: pop    r13
    0x2229151: pop    r14
    0x2229153: pop    r15
    0x2229155: pop    rbp
    0x2229156: ret
    0x2229157: jmp    222915d
    0x2229159: jmp    222915d
    0x222915b: jmp    222915d
    0x222915d: mov    r14,rax
    0x2229160: mov    rdi,rsp
    0x2229163: call   1e3b950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::~DefinitionReferenceCollection()@plt>
    0x2229168: mov    rdi,rbx
    0x222916b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229170: mov    rdi,r14
    0x2229173: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2229050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> >
// XP2 pending 0x22292b0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> & referencedDefinitions) {
    /* XP2 assembly
    0x22292b0: push   rbp
    0x22292b1: push   r15
    0x22292b3: push   r14
    0x22292b5: push   r13
    0x22292b7: push   r12
    0x22292b9: push   rbx
    0x22292ba: sub    rsp,0x18
    0x22292be: mov    r14,rdx
    0x22292c1: mov    r12,rsi
    0x22292c4: mov    rbx,rdi
    0x22292c7: mov    rax,QWORD PTR [rbx]
    0x22292ca: mov    r15,QWORD PTR [rax+0x18]
    0x22292ce: call   1e8a040 <GameCore::Definition::CivicStartingCivicCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22292d3: mov    edx,0xffffffff
    0x22292d8: mov    rdi,rbx
    0x22292db: mov    rsi,rax
    0x22292de: call   r15
    0x22292e1: mov    rbx,rax
    0x22292e4: test   rbx,rbx
    0x22292e7: je     22293a8
    0x22292ed: mov    rdi,r12
    0x22292f0: call   1e8f1d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin()@plt>
    0x22292f5: mov    r15,rax
    0x22292f8: mov    rdi,r12
    0x22292fb: call   1e2f810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end()@plt>
    0x2229300: mov    r12,rax
    0x2229303: cmp    r15,r12
    0x2229306: je     22293a0
    0x222930c: mov    r13,rsp
    0x222930f: mov    rdi,r13
    0x2229312: call   1dff0d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::DefinitionReferenceCollection()@plt>
    0x2229317: mov    rax,QWORD PTR [rbx]
    0x222931a: mov    rbp,QWORD PTR [rax+0x68]
    0x222931e: mov    rdi,QWORD PTR [r15]
    0x2229321: call   1e029c0 <GameCore::Definition::Civic::GetDatabaseRowId() const@plt>
    0x2229326: mov    esi,0x1
    0x222932b: mov    rdi,rbx
    0x222932e: mov    edx,eax
    0x2229330: call   rbp
    0x2229332: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2229340: mov    rax,QWORD PTR [rbx]
    0x2229343: mov    rdi,rbx
    0x2229346: call   QWORD PTR [rax+0x20]
    0x2229349: test   al,al
    0x222934b: je     2229377
    0x222934d: mov    rax,QWORD PTR [rbx]
    0x2229350: xor    esi,esi
    0x2229352: mov    rdi,rbx
    0x2229355: call   QWORD PTR [rax+0xf8]
    0x222935b: mov    rdi,r14
    0x222935e: mov    esi,eax
    0x2229360: call   1f99510 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::AtRow(int) const@plt>
    0x2229365: test   rax,rax
    0x2229368: je     2229340
    0x222936a: mov    rdi,r13
    0x222936d: mov    rsi,rax
    0x2229370: call   1f64250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::push_back(GameCore::Definition::StartingCivic const*)@plt>
    0x2229375: jmp    2229340
    0x2229377: mov    rdi,QWORD PTR [r15]
    0x222937a: mov    rsi,r13
    0x222937d: call   1e522d0 <GameCore::Definition::CivicStartingCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>&&)@plt>
    0x2229382: mov    rax,QWORD PTR [rbx]
    0x2229385: mov    rdi,rbx
    0x2229388: call   QWORD PTR [rax+0x38]
    0x222938b: mov    rdi,r13
    0x222938e: call   1f92f00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::~DefinitionReferenceCollection()@plt>
    0x2229393: add    r15,0x8
    0x2229397: cmp    r15,r12
    0x222939a: jne    222930f
    0x22293a0: mov    rdi,rbx
    0x22293a3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22293a8: add    rsp,0x18
    0x22293ac: pop    rbx
    0x22293ad: pop    r12
    0x22293af: pop    r13
    0x22293b1: pop    r14
    0x22293b3: pop    r15
    0x22293b5: pop    rbp
    0x22293b6: ret
    0x22293b7: jmp    22293bd
    0x22293b9: jmp    22293bd
    0x22293bb: jmp    22293bd
    0x22293bd: mov    r14,rax
    0x22293c0: mov    rdi,rsp
    0x22293c3: call   1f92f00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::~DefinitionReferenceCollection()@plt>
    0x22293c8: mov    rdi,rbx
    0x22293cb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22293d0: mov    rdi,r14
    0x22293d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22292b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> >
// XP2 pending 0x2229e30
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> & referencedDefinitions) {
    /* XP2 assembly
    0x2229e30: push   rbp
    0x2229e31: push   r15
    0x2229e33: push   r14
    0x2229e35: push   r13
    0x2229e37: push   r12
    0x2229e39: push   rbx
    0x2229e3a: sub    rsp,0x18
    0x2229e3e: mov    r14,rdx
    0x2229e41: mov    r12,rsi
    0x2229e44: mov    rbx,rdi
    0x2229e47: mov    rax,QWORD PTR [rbx]
    0x2229e4a: mov    r15,QWORD PTR [rax+0x18]
    0x2229e4e: call   1eac7e0 <GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2229e53: mov    edx,0xffffffff
    0x2229e58: mov    rdi,rbx
    0x2229e5b: mov    rsi,rax
    0x2229e5e: call   r15
    0x2229e61: mov    rbx,rax
    0x2229e64: test   rbx,rbx
    0x2229e67: je     2229f28
    0x2229e6d: mov    rdi,r12
    0x2229e70: call   1fa6c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::begin()@plt>
    0x2229e75: mov    r15,rax
    0x2229e78: mov    rdi,r12
    0x2229e7b: call   1e3b350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::end()@plt>
    0x2229e80: mov    r12,rax
    0x2229e83: cmp    r15,r12
    0x2229e86: je     2229f20
    0x2229e8c: mov    r13,rsp
    0x2229e8f: mov    rdi,r13
    0x2229e92: call   1f79930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::DefinitionReferenceCollection()@plt>
    0x2229e97: mov    rax,QWORD PTR [rbx]
    0x2229e9a: mov    rbp,QWORD PTR [rax+0x68]
    0x2229e9e: mov    rdi,QWORD PTR [r15]
    0x2229ea1: call   1e919b0 <GameCore::Definition::Civilization::GetDatabaseRowId() const@plt>
    0x2229ea6: mov    esi,0x1
    0x2229eab: mov    rdi,rbx
    0x2229eae: mov    edx,eax
    0x2229eb0: call   rbp
    0x2229eb2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2229ec0: mov    rax,QWORD PTR [rbx]
    0x2229ec3: mov    rdi,rbx
    0x2229ec6: call   QWORD PTR [rax+0x20]
    0x2229ec9: test   al,al
    0x2229ecb: je     2229ef7
    0x2229ecd: mov    rax,QWORD PTR [rbx]
    0x2229ed0: xor    esi,esi
    0x2229ed2: mov    rdi,rbx
    0x2229ed5: call   QWORD PTR [rax+0xf8]
    0x2229edb: mov    rdi,r14
    0x2229ede: mov    esi,eax
    0x2229ee0: call   1e03c80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::AtRow(int) const@plt>
    0x2229ee5: test   rax,rax
    0x2229ee8: je     2229ec0
    0x2229eea: mov    rdi,r13
    0x2229eed: mov    rsi,rax
    0x2229ef0: call   1f5b740 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::push_back(GameCore::Definition::StartBiasFeature const*)@plt>
    0x2229ef5: jmp    2229ec0
    0x2229ef7: mov    rdi,QWORD PTR [r15]
    0x2229efa: mov    rsi,r13
    0x2229efd: call   1fb7f90 <GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>&&)@plt>
    0x2229f02: mov    rax,QWORD PTR [rbx]
    0x2229f05: mov    rdi,rbx
    0x2229f08: call   QWORD PTR [rax+0x38]
    0x2229f0b: mov    rdi,r13
    0x2229f0e: call   1f48770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::~DefinitionReferenceCollection()@plt>
    0x2229f13: add    r15,0x8
    0x2229f17: cmp    r15,r12
    0x2229f1a: jne    2229e8f
    0x2229f20: mov    rdi,rbx
    0x2229f23: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229f28: add    rsp,0x18
    0x2229f2c: pop    rbx
    0x2229f2d: pop    r12
    0x2229f2f: pop    r13
    0x2229f31: pop    r14
    0x2229f33: pop    r15
    0x2229f35: pop    rbp
    0x2229f36: ret
    0x2229f37: jmp    2229f3d
    0x2229f39: jmp    2229f3d
    0x2229f3b: jmp    2229f3d
    0x2229f3d: mov    r14,rax
    0x2229f40: mov    rdi,rsp
    0x2229f43: call   1f48770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::~DefinitionReferenceCollection()@plt>
    0x2229f48: mov    rdi,rbx
    0x2229f4b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2229f50: mov    rdi,r14
    0x2229f53: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2229e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> >
// XP2 pending 0x2229f60
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> & referencedDefinitions) {
    /* XP2 assembly
    0x2229f60: push   rbp
    0x2229f61: push   r15
    0x2229f63: push   r14
    0x2229f65: push   r13
    0x2229f67: push   r12
    0x2229f69: push   rbx
    0x2229f6a: sub    rsp,0x18
    0x2229f6e: mov    r14,rdx
    0x2229f71: mov    r12,rsi
    0x2229f74: mov    rbx,rdi
    0x2229f77: mov    rax,QWORD PTR [rbx]
    0x2229f7a: mov    r15,QWORD PTR [rax+0x18]
    0x2229f7e: call   1e40410 <GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2229f83: mov    edx,0xffffffff
    0x2229f88: mov    rdi,rbx
    0x2229f8b: mov    rsi,rax
    0x2229f8e: call   r15
    0x2229f91: mov    rbx,rax
    0x2229f94: test   rbx,rbx
    0x2229f97: je     222a058
    0x2229f9d: mov    rdi,r12
    0x2229fa0: call   1fa6c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::begin()@plt>
    0x2229fa5: mov    r15,rax
    0x2229fa8: mov    rdi,r12
    0x2229fab: call   1e3b350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::end()@plt>
    0x2229fb0: mov    r12,rax
    0x2229fb3: cmp    r15,r12
    0x2229fb6: je     222a050
    0x2229fbc: mov    r13,rsp
    0x2229fbf: mov    rdi,r13
    0x2229fc2: call   1e49f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::DefinitionReferenceCollection()@plt>
    0x2229fc7: mov    rax,QWORD PTR [rbx]
    0x2229fca: mov    rbp,QWORD PTR [rax+0x68]
    0x2229fce: mov    rdi,QWORD PTR [r15]
    0x2229fd1: call   1e919b0 <GameCore::Definition::Civilization::GetDatabaseRowId() const@plt>
    0x2229fd6: mov    esi,0x1
    0x2229fdb: mov    rdi,rbx
    0x2229fde: mov    edx,eax
    0x2229fe0: call   rbp
    0x2229fe2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2229ff0: mov    rax,QWORD PTR [rbx]
    0x2229ff3: mov    rdi,rbx
    0x2229ff6: call   QWORD PTR [rax+0x20]
    0x2229ff9: test   al,al
    0x2229ffb: je     222a027
    0x2229ffd: mov    rax,QWORD PTR [rbx]
    0x222a000: xor    esi,esi
    0x222a002: mov    rdi,rbx
    0x222a005: call   QWORD PTR [rax+0xf8]
    0x222a00b: mov    rdi,r14
    0x222a00e: mov    esi,eax
    0x222a010: call   1e2c2b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::AtRow(int) const@plt>
    0x222a015: test   rax,rax
    0x222a018: je     2229ff0
    0x222a01a: mov    rdi,r13
    0x222a01d: mov    rsi,rax
    0x222a020: call   1f3c8a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::push_back(GameCore::Definition::StartBiasResource const*)@plt>
    0x222a025: jmp    2229ff0
    0x222a027: mov    rdi,QWORD PTR [r15]
    0x222a02a: mov    rsi,r13
    0x222a02d: call   1f2c9c0 <GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>&&)@plt>
    0x222a032: mov    rax,QWORD PTR [rbx]
    0x222a035: mov    rdi,rbx
    0x222a038: call   QWORD PTR [rax+0x38]
    0x222a03b: mov    rdi,r13
    0x222a03e: call   1f48b70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::~DefinitionReferenceCollection()@plt>
    0x222a043: add    r15,0x8
    0x222a047: cmp    r15,r12
    0x222a04a: jne    2229fbf
    0x222a050: mov    rdi,rbx
    0x222a053: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222a058: add    rsp,0x18
    0x222a05c: pop    rbx
    0x222a05d: pop    r12
    0x222a05f: pop    r13
    0x222a061: pop    r14
    0x222a063: pop    r15
    0x222a065: pop    rbp
    0x222a066: ret
    0x222a067: jmp    222a06d
    0x222a069: jmp    222a06d
    0x222a06b: jmp    222a06d
    0x222a06d: mov    r14,rax
    0x222a070: mov    rdi,rsp
    0x222a073: call   1f48b70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::~DefinitionReferenceCollection()@plt>
    0x222a078: mov    rdi,rbx
    0x222a07b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222a080: mov    rdi,r14
    0x222a083: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2229f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver> >
// XP2 pending 0x222a090
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> & referencedDefinitions) {
    /* XP2 assembly
    0x222a090: push   rbp
    0x222a091: push   r15
    0x222a093: push   r14
    0x222a095: push   r13
    0x222a097: push   r12
    0x222a099: push   rbx
    0x222a09a: sub    rsp,0x18
    0x222a09e: mov    r14,rdx
    0x222a0a1: mov    r12,rsi
    0x222a0a4: mov    rbx,rdi
    0x222a0a7: mov    rax,QWORD PTR [rbx]
    0x222a0aa: mov    r15,QWORD PTR [rax+0x18]
    0x222a0ae: call   1e76fc0 <GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder::GetPropertySql()@plt>
    0x222a0b3: mov    edx,0xffffffff
    0x222a0b8: mov    rdi,rbx
    0x222a0bb: mov    rsi,rax
    0x222a0be: call   r15
    0x222a0c1: mov    rbx,rax
    0x222a0c4: test   rbx,rbx
    0x222a0c7: je     222a188
    0x222a0cd: mov    rdi,r12
    0x222a0d0: call   1fa6c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::begin()@plt>
    0x222a0d5: mov    r15,rax
    0x222a0d8: mov    rdi,r12
    0x222a0db: call   1e3b350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::end()@plt>
    0x222a0e0: mov    r12,rax
    0x222a0e3: cmp    r15,r12
    0x222a0e6: je     222a180
    0x222a0ec: mov    r13,rsp
    0x222a0ef: mov    rdi,r13
    0x222a0f2: call   1f60e60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver>::DefinitionReferenceCollection()@plt>
    0x222a0f7: mov    rax,QWORD PTR [rbx]
    0x222a0fa: mov    rbp,QWORD PTR [rax+0x68]
    0x222a0fe: mov    rdi,QWORD PTR [r15]
    0x222a101: call   1e919b0 <GameCore::Definition::Civilization::GetDatabaseRowId() const@plt>
    0x222a106: mov    esi,0x1
    0x222a10b: mov    rdi,rbx
    0x222a10e: mov    edx,eax
    0x222a110: call   rbp
    0x222a112: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222a120: mov    rax,QWORD PTR [rbx]
    0x222a123: mov    rdi,rbx
    0x222a126: call   QWORD PTR [rax+0x20]
    0x222a129: test   al,al
    0x222a12b: je     222a157
    0x222a12d: mov    rax,QWORD PTR [rbx]
    0x222a130: xor    esi,esi
    0x222a132: mov    rdi,rbx
    0x222a135: call   QWORD PTR [rax+0xf8]
    0x222a13b: mov    rdi,r14
    0x222a13e: mov    esi,eax
    0x222a140: call   1e986d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::AtRow(int) const@plt>
    0x222a145: test   rax,rax
    0x222a148: je     222a120
    0x222a14a: mov    rdi,r13
    0x222a14d: mov    rsi,rax
    0x222a150: call   1e66a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver>::push_back(GameCore::Definition::StartBiasRiver const*)@plt>
    0x222a155: jmp    222a120
    0x222a157: mov    rdi,QWORD PTR [r15]
    0x222a15a: mov    rsi,r13
    0x222a15d: call   1f8f490 <GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver>&&)@plt>
    0x222a162: mov    rax,QWORD PTR [rbx]
    0x222a165: mov    rdi,rbx
    0x222a168: call   QWORD PTR [rax+0x38]
    0x222a16b: mov    rdi,r13
    0x222a16e: call   1f76620 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver>::~DefinitionReferenceCollection()@plt>
    0x222a173: add    r15,0x8
    0x222a177: cmp    r15,r12
    0x222a17a: jne    222a0ef
    0x222a180: mov    rdi,rbx
    0x222a183: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222a188: add    rsp,0x18
    0x222a18c: pop    rbx
    0x222a18d: pop    r12
    0x222a18f: pop    r13
    0x222a191: pop    r14
    0x222a193: pop    r15
    0x222a195: pop    rbp
    0x222a196: ret
    0x222a197: jmp    222a19d
    0x222a199: jmp    222a19d
    0x222a19b: jmp    222a19d
    0x222a19d: mov    r14,rax
    0x222a1a0: mov    rdi,rsp
    0x222a1a3: call   1f76620 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver>::~DefinitionReferenceCollection()@plt>
    0x222a1a8: mov    rdi,rbx
    0x222a1ab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222a1b0: mov    rdi,r14
    0x222a1b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222a090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> >
// XP2 pending 0x222a1c0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> & referencedDefinitions) {
    /* XP2 assembly
    0x222a1c0: push   rbp
    0x222a1c1: push   r15
    0x222a1c3: push   r14
    0x222a1c5: push   r13
    0x222a1c7: push   r12
    0x222a1c9: push   rbx
    0x222a1ca: sub    rsp,0x18
    0x222a1ce: mov    r14,rdx
    0x222a1d1: mov    r12,rsi
    0x222a1d4: mov    rbx,rdi
    0x222a1d7: mov    rax,QWORD PTR [rbx]
    0x222a1da: mov    r15,QWORD PTR [rax+0x18]
    0x222a1de: call   1eee470 <GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder::GetPropertySql()@plt>
    0x222a1e3: mov    edx,0xffffffff
    0x222a1e8: mov    rdi,rbx
    0x222a1eb: mov    rsi,rax
    0x222a1ee: call   r15
    0x222a1f1: mov    rbx,rax
    0x222a1f4: test   rbx,rbx
    0x222a1f7: je     222a2b8
    0x222a1fd: mov    rdi,r12
    0x222a200: call   1fa6c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::begin()@plt>
    0x222a205: mov    r15,rax
    0x222a208: mov    rdi,r12
    0x222a20b: call   1e3b350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::end()@plt>
    0x222a210: mov    r12,rax
    0x222a213: cmp    r15,r12
    0x222a216: je     222a2b0
    0x222a21c: mov    r13,rsp
    0x222a21f: mov    rdi,r13
    0x222a222: call   1e839c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::DefinitionReferenceCollection()@plt>
    0x222a227: mov    rax,QWORD PTR [rbx]
    0x222a22a: mov    rbp,QWORD PTR [rax+0x68]
    0x222a22e: mov    rdi,QWORD PTR [r15]
    0x222a231: call   1e919b0 <GameCore::Definition::Civilization::GetDatabaseRowId() const@plt>
    0x222a236: mov    esi,0x1
    0x222a23b: mov    rdi,rbx
    0x222a23e: mov    edx,eax
    0x222a240: call   rbp
    0x222a242: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222a250: mov    rax,QWORD PTR [rbx]
    0x222a253: mov    rdi,rbx
    0x222a256: call   QWORD PTR [rax+0x20]
    0x222a259: test   al,al
    0x222a25b: je     222a287
    0x222a25d: mov    rax,QWORD PTR [rbx]
    0x222a260: xor    esi,esi
    0x222a262: mov    rdi,rbx
    0x222a265: call   QWORD PTR [rax+0xf8]
    0x222a26b: mov    rdi,r14
    0x222a26e: mov    esi,eax
    0x222a270: call   1f64f90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::AtRow(int) const@plt>
    0x222a275: test   rax,rax
    0x222a278: je     222a250
    0x222a27a: mov    rdi,r13
    0x222a27d: mov    rsi,rax
    0x222a280: call   1e8b390 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::push_back(GameCore::Definition::StartBiasTerrain const*)@plt>
    0x222a285: jmp    222a250
    0x222a287: mov    rdi,QWORD PTR [r15]
    0x222a28a: mov    rsi,r13
    0x222a28d: call   1ea36e0 <GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>&&)@plt>
    0x222a292: mov    rax,QWORD PTR [rbx]
    0x222a295: mov    rdi,rbx
    0x222a298: call   QWORD PTR [rax+0x38]
    0x222a29b: mov    rdi,r13
    0x222a29e: call   1e9a980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::~DefinitionReferenceCollection()@plt>
    0x222a2a3: add    r15,0x8
    0x222a2a7: cmp    r15,r12
    0x222a2aa: jne    222a21f
    0x222a2b0: mov    rdi,rbx
    0x222a2b3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222a2b8: add    rsp,0x18
    0x222a2bc: pop    rbx
    0x222a2bd: pop    r12
    0x222a2bf: pop    r13
    0x222a2c1: pop    r14
    0x222a2c3: pop    r15
    0x222a2c5: pop    rbp
    0x222a2c6: ret
    0x222a2c7: jmp    222a2cd
    0x222a2c9: jmp    222a2cd
    0x222a2cb: jmp    222a2cd
    0x222a2cd: mov    r14,rax
    0x222a2d0: mov    rdi,rsp
    0x222a2d3: call   1e9a980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::~DefinitionReferenceCollection()@plt>
    0x222a2d8: mov    rdi,rbx
    0x222a2db: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222a2e0: mov    rdi,r14
    0x222a2e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222a1c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> >
// XP2 pending 0x222a2f0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions) {
    /* XP2 assembly
    0x222a2f0: push   rbp
    0x222a2f1: push   r15
    0x222a2f3: push   r14
    0x222a2f5: push   r13
    0x222a2f7: push   r12
    0x222a2f9: push   rbx
    0x222a2fa: sub    rsp,0x18
    0x222a2fe: mov    r14,rdx
    0x222a301: mov    r12,rsi
    0x222a304: mov    rbx,rdi
    0x222a307: mov    rax,QWORD PTR [rbx]
    0x222a30a: mov    r15,QWORD PTR [rax+0x18]
    0x222a30e: call   1f195e0 <GameCore::Definition::CivilizationTraitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x222a313: mov    edx,0xffffffff
    0x222a318: mov    rdi,rbx
    0x222a31b: mov    rsi,rax
    0x222a31e: call   r15
    0x222a321: mov    rbx,rax
    0x222a324: test   rbx,rbx
    0x222a327: je     222a3e8
    0x222a32d: mov    rdi,r12
    0x222a330: call   1fa6c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::begin()@plt>
    0x222a335: mov    r15,rax
    0x222a338: mov    rdi,r12
    0x222a33b: call   1e3b350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::end()@plt>
    0x222a340: mov    r12,rax
    0x222a343: cmp    r15,r12
    0x222a346: je     222a3e0
    0x222a34c: mov    r13,rsp
    0x222a34f: mov    rdi,r13
    0x222a352: call   1e1f280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::DefinitionReferenceCollection()@plt>
    0x222a357: mov    rax,QWORD PTR [rbx]
    0x222a35a: mov    rbp,QWORD PTR [rax+0x68]
    0x222a35e: mov    rdi,QWORD PTR [r15]
    0x222a361: call   1e919b0 <GameCore::Definition::Civilization::GetDatabaseRowId() const@plt>
    0x222a366: mov    esi,0x1
    0x222a36b: mov    rdi,rbx
    0x222a36e: mov    edx,eax
    0x222a370: call   rbp
    0x222a372: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222a380: mov    rax,QWORD PTR [rbx]
    0x222a383: mov    rdi,rbx
    0x222a386: call   QWORD PTR [rax+0x20]
    0x222a389: test   al,al
    0x222a38b: je     222a3b7
    0x222a38d: mov    rax,QWORD PTR [rbx]
    0x222a390: xor    esi,esi
    0x222a392: mov    rdi,rbx
    0x222a395: call   QWORD PTR [rax+0xf8]
    0x222a39b: mov    rdi,r14
    0x222a39e: mov    esi,eax
    0x222a3a0: call   1f5d680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int) const@plt>
    0x222a3a5: test   rax,rax
    0x222a3a8: je     222a380
    0x222a3aa: mov    rdi,r13
    0x222a3ad: mov    rsi,rax
    0x222a3b0: call   1e92b30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::push_back(GameCore::Definition::Trait const*)@plt>
    0x222a3b5: jmp    222a380
    0x222a3b7: mov    rdi,QWORD PTR [r15]
    0x222a3ba: mov    rsi,r13
    0x222a3bd: call   1e7ba30 <GameCore::Definition::CivilizationTraitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    0x222a3c2: mov    rax,QWORD PTR [rbx]
    0x222a3c5: mov    rdi,rbx
    0x222a3c8: call   QWORD PTR [rax+0x38]
    0x222a3cb: mov    rdi,r13
    0x222a3ce: call   1f6a3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection()@plt>
    0x222a3d3: add    r15,0x8
    0x222a3d7: cmp    r15,r12
    0x222a3da: jne    222a34f
    0x222a3e0: mov    rdi,rbx
    0x222a3e3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222a3e8: add    rsp,0x18
    0x222a3ec: pop    rbx
    0x222a3ed: pop    r12
    0x222a3ef: pop    r13
    0x222a3f1: pop    r14
    0x222a3f3: pop    r15
    0x222a3f5: pop    rbp
    0x222a3f6: ret
    0x222a3f7: jmp    222a3fd
    0x222a3f9: jmp    222a3fd
    0x222a3fb: jmp    222a3fd
    0x222a3fd: mov    r14,rax
    0x222a400: mov    rdi,rsp
    0x222a403: call   1f6a3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection()@plt>
    0x222a408: mov    rdi,rbx
    0x222a40b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222a410: mov    rdi,r14
    0x222a413: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222a2f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict> >
// XP2 pending 0x222f330
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> & referencedDefinitions) {
    /* XP2 assembly
    0x222f330: push   rbp
    0x222f331: push   r15
    0x222f333: push   r14
    0x222f335: push   r13
    0x222f337: push   r12
    0x222f339: push   rbx
    0x222f33a: sub    rsp,0x18
    0x222f33e: mov    r14,rdx
    0x222f341: mov    r12,rsi
    0x222f344: mov    rbx,rdi
    0x222f347: mov    rax,QWORD PTR [rbx]
    0x222f34a: mov    r15,QWORD PTR [rax+0x18]
    0x222f34e: call   1eec2e0 <GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x222f353: mov    edx,0xffffffff
    0x222f358: mov    rdi,rbx
    0x222f35b: mov    rsi,rax
    0x222f35e: call   r15
    0x222f361: mov    rbx,rax
    0x222f364: test   rbx,rbx
    0x222f367: je     222f428
    0x222f36d: mov    rdi,r12
    0x222f370: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222f375: mov    r15,rax
    0x222f378: mov    rdi,r12
    0x222f37b: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222f380: mov    r12,rax
    0x222f383: cmp    r15,r12
    0x222f386: je     222f420
    0x222f38c: mov    r13,rsp
    0x222f38f: mov    rdi,r13
    0x222f392: call   1f46d40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>::DefinitionReferenceCollection()@plt>
    0x222f397: mov    rax,QWORD PTR [rbx]
    0x222f39a: mov    rbp,QWORD PTR [rax+0x68]
    0x222f39e: mov    rdi,QWORD PTR [r15]
    0x222f3a1: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222f3a6: mov    esi,0x1
    0x222f3ab: mov    rdi,rbx
    0x222f3ae: mov    edx,eax
    0x222f3b0: call   rbp
    0x222f3b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222f3c0: mov    rax,QWORD PTR [rbx]
    0x222f3c3: mov    rdi,rbx
    0x222f3c6: call   QWORD PTR [rax+0x20]
    0x222f3c9: test   al,al
    0x222f3cb: je     222f3f7
    0x222f3cd: mov    rax,QWORD PTR [rbx]
    0x222f3d0: xor    esi,esi
    0x222f3d2: mov    rdi,rbx
    0x222f3d5: call   QWORD PTR [rax+0xf8]
    0x222f3db: mov    rdi,r14
    0x222f3de: mov    esi,eax
    0x222f3e0: call   1f6f630 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::AtRow(int) const@plt>
    0x222f3e5: test   rax,rax
    0x222f3e8: je     222f3c0
    0x222f3ea: mov    rdi,r13
    0x222f3ed: mov    rsi,rax
    0x222f3f0: call   1ef0fb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>::push_back(GameCore::Definition::MutuallyExclusiveDistrict const*)@plt>
    0x222f3f5: jmp    222f3c0
    0x222f3f7: mov    rdi,QWORD PTR [r15]
    0x222f3fa: mov    rsi,r13
    0x222f3fd: call   1fa8ca0 <GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>&&)@plt>
    0x222f402: mov    rax,QWORD PTR [rbx]
    0x222f405: mov    rdi,rbx
    0x222f408: call   QWORD PTR [rax+0x38]
    0x222f40b: mov    rdi,r13
    0x222f40e: call   1f0b370 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>::~DefinitionReferenceCollection()@plt>
    0x222f413: add    r15,0x8
    0x222f417: cmp    r15,r12
    0x222f41a: jne    222f38f
    0x222f420: mov    rdi,rbx
    0x222f423: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f428: add    rsp,0x18
    0x222f42c: pop    rbx
    0x222f42d: pop    r12
    0x222f42f: pop    r13
    0x222f431: pop    r14
    0x222f433: pop    r15
    0x222f435: pop    rbp
    0x222f436: ret
    0x222f437: jmp    222f43d
    0x222f439: jmp    222f43d
    0x222f43b: jmp    222f43d
    0x222f43d: mov    r14,rax
    0x222f440: mov    rdi,rsp
    0x222f443: call   1f0b370 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>::~DefinitionReferenceCollection()@plt>
    0x222f448: mov    rdi,rbx
    0x222f44b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f450: mov    rdi,r14
    0x222f453: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222f330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> >
// XP2 pending 0x222f660
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & referencedDefinitions) {
    /* XP2 assembly
    0x222f660: push   rbp
    0x222f661: push   r15
    0x222f663: push   r14
    0x222f665: push   r13
    0x222f667: push   r12
    0x222f669: push   rbx
    0x222f66a: sub    rsp,0x18
    0x222f66e: mov    r14,rdx
    0x222f671: mov    r12,rsi
    0x222f674: mov    rbx,rdi
    0x222f677: mov    rax,QWORD PTR [rbx]
    0x222f67a: mov    r15,QWORD PTR [rax+0x18]
    0x222f67e: call   1fa9ce0 <GameCore::Definition::DistrictProjectCollectionPropertyBuilder::GetPropertySql()@plt>
    0x222f683: mov    edx,0xffffffff
    0x222f688: mov    rdi,rbx
    0x222f68b: mov    rsi,rax
    0x222f68e: call   r15
    0x222f691: mov    rbx,rax
    0x222f694: test   rbx,rbx
    0x222f697: je     222f758
    0x222f69d: mov    rdi,r12
    0x222f6a0: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222f6a5: mov    r15,rax
    0x222f6a8: mov    rdi,r12
    0x222f6ab: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222f6b0: mov    r12,rax
    0x222f6b3: cmp    r15,r12
    0x222f6b6: je     222f750
    0x222f6bc: mov    r13,rsp
    0x222f6bf: mov    rdi,r13
    0x222f6c2: call   1f35480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::DefinitionReferenceCollection()@plt>
    0x222f6c7: mov    rax,QWORD PTR [rbx]
    0x222f6ca: mov    rbp,QWORD PTR [rax+0x68]
    0x222f6ce: mov    rdi,QWORD PTR [r15]
    0x222f6d1: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222f6d6: mov    esi,0x1
    0x222f6db: mov    rdi,rbx
    0x222f6de: mov    edx,eax
    0x222f6e0: call   rbp
    0x222f6e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222f6f0: mov    rax,QWORD PTR [rbx]
    0x222f6f3: mov    rdi,rbx
    0x222f6f6: call   QWORD PTR [rax+0x20]
    0x222f6f9: test   al,al
    0x222f6fb: je     222f727
    0x222f6fd: mov    rax,QWORD PTR [rbx]
    0x222f700: xor    esi,esi
    0x222f702: mov    rdi,rbx
    0x222f705: call   QWORD PTR [rax+0xf8]
    0x222f70b: mov    rdi,r14
    0x222f70e: mov    esi,eax
    0x222f710: call   1f54170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::AtRow(int) const@plt>
    0x222f715: test   rax,rax
    0x222f718: je     222f6f0
    0x222f71a: mov    rdi,r13
    0x222f71d: mov    rsi,rax
    0x222f720: call   1eb8390 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::push_back(GameCore::Definition::Project const*)@plt>
    0x222f725: jmp    222f6f0
    0x222f727: mov    rdi,QWORD PTR [r15]
    0x222f72a: mov    rsi,r13
    0x222f72d: call   1f58c80 <GameCore::Definition::DistrictProjectCollectionPropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>&&)@plt>
    0x222f732: mov    rax,QWORD PTR [rbx]
    0x222f735: mov    rdi,rbx
    0x222f738: call   QWORD PTR [rax+0x38]
    0x222f73b: mov    rdi,r13
    0x222f73e: call   1e58300 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::~DefinitionReferenceCollection()@plt>
    0x222f743: add    r15,0x8
    0x222f747: cmp    r15,r12
    0x222f74a: jne    222f6bf
    0x222f750: mov    rdi,rbx
    0x222f753: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f758: add    rsp,0x18
    0x222f75c: pop    rbx
    0x222f75d: pop    r12
    0x222f75f: pop    r13
    0x222f761: pop    r14
    0x222f763: pop    r15
    0x222f765: pop    rbp
    0x222f766: ret
    0x222f767: jmp    222f76d
    0x222f769: jmp    222f76d
    0x222f76b: jmp    222f76d
    0x222f76d: mov    r14,rax
    0x222f770: mov    rdi,rsp
    0x222f773: call   1e58300 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::~DefinitionReferenceCollection()@plt>
    0x222f778: mov    rdi,rbx
    0x222f77b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222f780: mov    rdi,r14
    0x222f783: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222f660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> >
// XP2 pending 0x222fb20
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> & referencedDefinitions) {
    /* XP2 assembly
    0x222fb20: push   rbp
    0x222fb21: push   r15
    0x222fb23: push   r14
    0x222fb25: push   r13
    0x222fb27: push   r12
    0x222fb29: push   rbx
    0x222fb2a: sub    rsp,0x18
    0x222fb2e: mov    r14,rdx
    0x222fb31: mov    r12,rsi
    0x222fb34: mov    rbx,rdi
    0x222fb37: mov    rax,QWORD PTR [rbx]
    0x222fb3a: mov    r15,QWORD PTR [rax+0x18]
    0x222fb3e: call   1f079e0 <GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder::GetPropertySql()@plt>
    0x222fb43: mov    edx,0xffffffff
    0x222fb48: mov    rdi,rbx
    0x222fb4b: mov    rsi,rax
    0x222fb4e: call   r15
    0x222fb51: mov    rbx,rax
    0x222fb54: test   rbx,rbx
    0x222fb57: je     222fc18
    0x222fb5d: mov    rdi,r12
    0x222fb60: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222fb65: mov    r15,rax
    0x222fb68: mov    rdi,r12
    0x222fb6b: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222fb70: mov    r12,rax
    0x222fb73: cmp    r15,r12
    0x222fb76: je     222fc10
    0x222fb7c: mov    r13,rsp
    0x222fb7f: mov    rdi,r13
    0x222fb82: call   1f3dfd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::DefinitionReferenceCollection()@plt>
    0x222fb87: mov    rax,QWORD PTR [rbx]
    0x222fb8a: mov    rbp,QWORD PTR [rax+0x68]
    0x222fb8e: mov    rdi,QWORD PTR [r15]
    0x222fb91: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222fb96: mov    esi,0x1
    0x222fb9b: mov    rdi,rbx
    0x222fb9e: mov    edx,eax
    0x222fba0: call   rbp
    0x222fba2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222fbb0: mov    rax,QWORD PTR [rbx]
    0x222fbb3: mov    rdi,rbx
    0x222fbb6: call   QWORD PTR [rax+0x20]
    0x222fbb9: test   al,al
    0x222fbbb: je     222fbe7
    0x222fbbd: mov    rax,QWORD PTR [rbx]
    0x222fbc0: xor    esi,esi
    0x222fbc2: mov    rdi,rbx
    0x222fbc5: call   QWORD PTR [rax+0xf8]
    0x222fbcb: mov    rdi,r14
    0x222fbce: mov    esi,eax
    0x222fbd0: call   1e4a7d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::AtRow(int) const@plt>
    0x222fbd5: test   rax,rax
    0x222fbd8: je     222fbb0
    0x222fbda: mov    rdi,r13
    0x222fbdd: mov    rsi,rax
    0x222fbe0: call   1f040d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::push_back(GameCore::Definition::StartingBuilding const*)@plt>
    0x222fbe5: jmp    222fbb0
    0x222fbe7: mov    rdi,QWORD PTR [r15]
    0x222fbea: mov    rsi,r13
    0x222fbed: call   1e05310 <GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>&&)@plt>
    0x222fbf2: mov    rax,QWORD PTR [rbx]
    0x222fbf5: mov    rdi,rbx
    0x222fbf8: call   QWORD PTR [rax+0x38]
    0x222fbfb: mov    rdi,r13
    0x222fbfe: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x222fc03: add    r15,0x8
    0x222fc07: cmp    r15,r12
    0x222fc0a: jne    222fb7f
    0x222fc10: mov    rdi,rbx
    0x222fc13: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222fc18: add    rsp,0x18
    0x222fc1c: pop    rbx
    0x222fc1d: pop    r12
    0x222fc1f: pop    r13
    0x222fc21: pop    r14
    0x222fc23: pop    r15
    0x222fc25: pop    rbp
    0x222fc26: ret
    0x222fc27: jmp    222fc2d
    0x222fc29: jmp    222fc2d
    0x222fc2b: jmp    222fc2d
    0x222fc2d: mov    r14,rax
    0x222fc30: mov    rdi,rsp
    0x222fc33: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x222fc38: mov    rdi,rbx
    0x222fc3b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222fc40: mov    rdi,r14
    0x222fc43: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222fb20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
// XP2 pending 0x222fe80
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x222fe80: push   rbp
    0x222fe81: push   r15
    0x222fe83: push   r14
    0x222fe85: push   r13
    0x222fe87: push   r12
    0x222fe89: push   rbx
    0x222fe8a: sub    rsp,0x18
    0x222fe8e: mov    r14,rdx
    0x222fe91: mov    r12,rsi
    0x222fe94: mov    rbx,rdi
    0x222fe97: mov    rax,QWORD PTR [rbx]
    0x222fe9a: mov    r15,QWORD PTR [rax+0x18]
    0x222fe9e: call   1e47e60 <GameCore::Definition::DistrictValidTerrainsPropertyBuilder::GetPropertySql()@plt>
    0x222fea3: mov    edx,0xffffffff
    0x222fea8: mov    rdi,rbx
    0x222feab: mov    rsi,rax
    0x222feae: call   r15
    0x222feb1: mov    rbx,rax
    0x222feb4: test   rbx,rbx
    0x222feb7: je     222ff78
    0x222febd: mov    rdi,r12
    0x222fec0: call   1ed89e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin()@plt>
    0x222fec5: mov    r15,rax
    0x222fec8: mov    rdi,r12
    0x222fecb: call   1f102e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end()@plt>
    0x222fed0: mov    r12,rax
    0x222fed3: cmp    r15,r12
    0x222fed6: je     222ff70
    0x222fedc: mov    r13,rsp
    0x222fedf: mov    rdi,r13
    0x222fee2: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x222fee7: mov    rax,QWORD PTR [rbx]
    0x222feea: mov    rbp,QWORD PTR [rax+0x68]
    0x222feee: mov    rdi,QWORD PTR [r15]
    0x222fef1: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x222fef6: mov    esi,0x1
    0x222fefb: mov    rdi,rbx
    0x222fefe: mov    edx,eax
    0x222ff00: call   rbp
    0x222ff02: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x222ff10: mov    rax,QWORD PTR [rbx]
    0x222ff13: mov    rdi,rbx
    0x222ff16: call   QWORD PTR [rax+0x20]
    0x222ff19: test   al,al
    0x222ff1b: je     222ff47
    0x222ff1d: mov    rax,QWORD PTR [rbx]
    0x222ff20: xor    esi,esi
    0x222ff22: mov    rdi,rbx
    0x222ff25: call   QWORD PTR [rax+0xf8]
    0x222ff2b: mov    rdi,r14
    0x222ff2e: mov    esi,eax
    0x222ff30: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x222ff35: test   rax,rax
    0x222ff38: je     222ff10
    0x222ff3a: mov    rdi,r13
    0x222ff3d: mov    rsi,rax
    0x222ff40: call   1f74210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::push_back(GameCore::Definition::Terrain const*)@plt>
    0x222ff45: jmp    222ff10
    0x222ff47: mov    rdi,QWORD PTR [r15]
    0x222ff4a: mov    rsi,r13
    0x222ff4d: call   1e53650 <GameCore::Definition::DistrictValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::District*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    0x222ff52: mov    rax,QWORD PTR [rbx]
    0x222ff55: mov    rdi,rbx
    0x222ff58: call   QWORD PTR [rax+0x38]
    0x222ff5b: mov    rdi,r13
    0x222ff5e: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x222ff63: add    r15,0x8
    0x222ff67: cmp    r15,r12
    0x222ff6a: jne    222fedf
    0x222ff70: mov    rdi,rbx
    0x222ff73: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ff78: add    rsp,0x18
    0x222ff7c: pop    rbx
    0x222ff7d: pop    r12
    0x222ff7f: pop    r13
    0x222ff81: pop    r14
    0x222ff83: pop    r15
    0x222ff85: pop    rbp
    0x222ff86: ret
    0x222ff87: jmp    222ff8d
    0x222ff89: jmp    222ff8d
    0x222ff8b: jmp    222ff8d
    0x222ff8d: mov    r14,rax
    0x222ff90: mov    rdi,rsp
    0x222ff93: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x222ff98: mov    rdi,rbx
    0x222ff9b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x222ffa0: mov    rdi,r14
    0x222ffa3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222fe80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> >
// XP2 pending 0x2232500
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> & referencedDefinitions) {
    /* XP2 assembly
    0x2232500: push   rbp
    0x2232501: push   r15
    0x2232503: push   r14
    0x2232505: push   r13
    0x2232507: push   r12
    0x2232509: push   rbx
    0x223250a: sub    rsp,0x18
    0x223250e: mov    r14,rdx
    0x2232511: mov    r12,rsi
    0x2232514: mov    rbx,rdi
    0x2232517: mov    rax,QWORD PTR [rbx]
    0x223251a: mov    r15,QWORD PTR [rax+0x18]
    0x223251e: call   1f12e00 <GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2232523: mov    edx,0xffffffff
    0x2232528: mov    rdi,rbx
    0x223252b: mov    rsi,rax
    0x223252e: call   r15
    0x2232531: mov    rbx,rax
    0x2232534: test   rbx,rbx
    0x2232537: je     22325f8
    0x223253d: mov    rdi,r12
    0x2232540: call   1ec73d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin()@plt>
    0x2232545: mov    r15,rax
    0x2232548: mov    rdi,r12
    0x223254b: call   1f696f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end()@plt>
    0x2232550: mov    r12,rax
    0x2232553: cmp    r15,r12
    0x2232556: je     22325f0
    0x223255c: mov    r13,rsp
    0x223255f: mov    rdi,r13
    0x2232562: call   1e65030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x2232567: mov    rax,QWORD PTR [rbx]
    0x223256a: mov    rbp,QWORD PTR [rax+0x68]
    0x223256e: mov    rdi,QWORD PTR [r15]
    0x2232571: call   1f01b50 <GameCore::Definition::Era::GetDatabaseRowId() const@plt>
    0x2232576: mov    esi,0x1
    0x223257b: mov    rdi,rbx
    0x223257e: mov    edx,eax
    0x2232580: call   rbp
    0x2232582: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2232590: mov    rax,QWORD PTR [rbx]
    0x2232593: mov    rdi,rbx
    0x2232596: call   QWORD PTR [rax+0x20]
    0x2232599: test   al,al
    0x223259b: je     22325c7
    0x223259d: mov    rax,QWORD PTR [rbx]
    0x22325a0: xor    esi,esi
    0x22325a2: mov    rdi,rbx
    0x22325a5: call   QWORD PTR [rax+0xf8]
    0x22325ab: mov    rdi,r14
    0x22325ae: mov    esi,eax
    0x22325b0: call   1e51220 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::AtRow(int) const@plt>
    0x22325b5: test   rax,rax
    0x22325b8: je     2232590
    0x22325ba: mov    rdi,r13
    0x22325bd: mov    rsi,rax
    0x22325c0: call   1f92540 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::push_back(GameCore::Definition::MajorStartingUnit const*)@plt>
    0x22325c5: jmp    2232590
    0x22325c7: mov    rdi,QWORD PTR [r15]
    0x22325ca: mov    rsi,r13
    0x22325cd: call   1ec8330 <GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>&&)@plt>
    0x22325d2: mov    rax,QWORD PTR [rbx]
    0x22325d5: mov    rdi,rbx
    0x22325d8: call   QWORD PTR [rax+0x38]
    0x22325db: mov    rdi,r13
    0x22325de: call   1f2e5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x22325e3: add    r15,0x8
    0x22325e7: cmp    r15,r12
    0x22325ea: jne    223255f
    0x22325f0: mov    rdi,rbx
    0x22325f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22325f8: add    rsp,0x18
    0x22325fc: pop    rbx
    0x22325fd: pop    r12
    0x22325ff: pop    r13
    0x2232601: pop    r14
    0x2232603: pop    r15
    0x2232605: pop    rbp
    0x2232606: ret
    0x2232607: jmp    223260d
    0x2232609: jmp    223260d
    0x223260b: jmp    223260d
    0x223260d: mov    r14,rax
    0x2232610: mov    rdi,rsp
    0x2232613: call   1f2e5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x2232618: mov    rdi,rbx
    0x223261b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232620: mov    rdi,r14
    0x2232623: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2232500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> >
// XP2 pending 0x2232630
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> & referencedDefinitions) {
    /* XP2 assembly
    0x2232630: push   rbp
    0x2232631: push   r15
    0x2232633: push   r14
    0x2232635: push   r13
    0x2232637: push   r12
    0x2232639: push   rbx
    0x223263a: sub    rsp,0x18
    0x223263e: mov    r14,rdx
    0x2232641: mov    r12,rsi
    0x2232644: mov    rbx,rdi
    0x2232647: mov    rax,QWORD PTR [rbx]
    0x223264a: mov    r15,QWORD PTR [rax+0x18]
    0x223264e: call   1e190e0 <GameCore::Definition::EraStartingBuildingCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2232653: mov    edx,0xffffffff
    0x2232658: mov    rdi,rbx
    0x223265b: mov    rsi,rax
    0x223265e: call   r15
    0x2232661: mov    rbx,rax
    0x2232664: test   rbx,rbx
    0x2232667: je     2232728
    0x223266d: mov    rdi,r12
    0x2232670: call   1ec73d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin()@plt>
    0x2232675: mov    r15,rax
    0x2232678: mov    rdi,r12
    0x223267b: call   1f696f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end()@plt>
    0x2232680: mov    r12,rax
    0x2232683: cmp    r15,r12
    0x2232686: je     2232720
    0x223268c: mov    r13,rsp
    0x223268f: mov    rdi,r13
    0x2232692: call   1f3dfd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::DefinitionReferenceCollection()@plt>
    0x2232697: mov    rax,QWORD PTR [rbx]
    0x223269a: mov    rbp,QWORD PTR [rax+0x68]
    0x223269e: mov    rdi,QWORD PTR [r15]
    0x22326a1: call   1f01b50 <GameCore::Definition::Era::GetDatabaseRowId() const@plt>
    0x22326a6: mov    esi,0x1
    0x22326ab: mov    rdi,rbx
    0x22326ae: mov    edx,eax
    0x22326b0: call   rbp
    0x22326b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22326c0: mov    rax,QWORD PTR [rbx]
    0x22326c3: mov    rdi,rbx
    0x22326c6: call   QWORD PTR [rax+0x20]
    0x22326c9: test   al,al
    0x22326cb: je     22326f7
    0x22326cd: mov    rax,QWORD PTR [rbx]
    0x22326d0: xor    esi,esi
    0x22326d2: mov    rdi,rbx
    0x22326d5: call   QWORD PTR [rax+0xf8]
    0x22326db: mov    rdi,r14
    0x22326de: mov    esi,eax
    0x22326e0: call   1e4a7d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::AtRow(int) const@plt>
    0x22326e5: test   rax,rax
    0x22326e8: je     22326c0
    0x22326ea: mov    rdi,r13
    0x22326ed: mov    rsi,rax
    0x22326f0: call   1f040d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::push_back(GameCore::Definition::StartingBuilding const*)@plt>
    0x22326f5: jmp    22326c0
    0x22326f7: mov    rdi,QWORD PTR [r15]
    0x22326fa: mov    rsi,r13
    0x22326fd: call   1f5d6d0 <GameCore::Definition::EraStartingBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>&&)@plt>
    0x2232702: mov    rax,QWORD PTR [rbx]
    0x2232705: mov    rdi,rbx
    0x2232708: call   QWORD PTR [rax+0x38]
    0x223270b: mov    rdi,r13
    0x223270e: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x2232713: add    r15,0x8
    0x2232717: cmp    r15,r12
    0x223271a: jne    223268f
    0x2232720: mov    rdi,rbx
    0x2232723: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232728: add    rsp,0x18
    0x223272c: pop    rbx
    0x223272d: pop    r12
    0x223272f: pop    r13
    0x2232731: pop    r14
    0x2232733: pop    r15
    0x2232735: pop    rbp
    0x2232736: ret
    0x2232737: jmp    223273d
    0x2232739: jmp    223273d
    0x223273b: jmp    223273d
    0x223273d: mov    r14,rax
    0x2232740: mov    rdi,rsp
    0x2232743: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x2232748: mov    rdi,rbx
    0x223274b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232750: mov    rdi,r14
    0x2232753: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2232630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> >
// XP2 pending 0x2232760
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> & referencedDefinitions) {
    /* XP2 assembly
    0x2232760: push   rbp
    0x2232761: push   r15
    0x2232763: push   r14
    0x2232765: push   r13
    0x2232767: push   r12
    0x2232769: push   rbx
    0x223276a: sub    rsp,0x18
    0x223276e: mov    r14,rdx
    0x2232771: mov    r12,rsi
    0x2232774: mov    rbx,rdi
    0x2232777: mov    rax,QWORD PTR [rbx]
    0x223277a: mov    r15,QWORD PTR [rax+0x18]
    0x223277e: call   1e2b430 <GameCore::Definition::EraStartingCivicBoostedCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2232783: mov    edx,0xffffffff
    0x2232788: mov    rdi,rbx
    0x223278b: mov    rsi,rax
    0x223278e: call   r15
    0x2232791: mov    rbx,rax
    0x2232794: test   rbx,rbx
    0x2232797: je     2232858
    0x223279d: mov    rdi,r12
    0x22327a0: call   1ec73d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin()@plt>
    0x22327a5: mov    r15,rax
    0x22327a8: mov    rdi,r12
    0x22327ab: call   1f696f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end()@plt>
    0x22327b0: mov    r12,rax
    0x22327b3: cmp    r15,r12
    0x22327b6: je     2232850
    0x22327bc: mov    r13,rsp
    0x22327bf: mov    rdi,r13
    0x22327c2: call   1f45e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::DefinitionReferenceCollection()@plt>
    0x22327c7: mov    rax,QWORD PTR [rbx]
    0x22327ca: mov    rbp,QWORD PTR [rax+0x68]
    0x22327ce: mov    rdi,QWORD PTR [r15]
    0x22327d1: call   1f01b50 <GameCore::Definition::Era::GetDatabaseRowId() const@plt>
    0x22327d6: mov    esi,0x1
    0x22327db: mov    rdi,rbx
    0x22327de: mov    edx,eax
    0x22327e0: call   rbp
    0x22327e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22327f0: mov    rax,QWORD PTR [rbx]
    0x22327f3: mov    rdi,rbx
    0x22327f6: call   QWORD PTR [rax+0x20]
    0x22327f9: test   al,al
    0x22327fb: je     2232827
    0x22327fd: mov    rax,QWORD PTR [rbx]
    0x2232800: xor    esi,esi
    0x2232802: mov    rdi,rbx
    0x2232805: call   QWORD PTR [rax+0xf8]
    0x223280b: mov    rdi,r14
    0x223280e: mov    esi,eax
    0x2232810: call   1e78760 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::AtRow(int) const@plt>
    0x2232815: test   rax,rax
    0x2232818: je     22327f0
    0x223281a: mov    rdi,r13
    0x223281d: mov    rsi,rax
    0x2232820: call   1e7b610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::push_back(GameCore::Definition::StartingBoostedCivic const*)@plt>
    0x2232825: jmp    22327f0
    0x2232827: mov    rdi,QWORD PTR [r15]
    0x223282a: mov    rsi,r13
    0x223282d: call   1f4af10 <GameCore::Definition::EraStartingCivicBoostedCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>&&)@plt>
    0x2232832: mov    rax,QWORD PTR [rbx]
    0x2232835: mov    rdi,rbx
    0x2232838: call   QWORD PTR [rax+0x38]
    0x223283b: mov    rdi,r13
    0x223283e: call   1e788a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::~DefinitionReferenceCollection()@plt>
    0x2232843: add    r15,0x8
    0x2232847: cmp    r15,r12
    0x223284a: jne    22327bf
    0x2232850: mov    rdi,rbx
    0x2232853: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232858: add    rsp,0x18
    0x223285c: pop    rbx
    0x223285d: pop    r12
    0x223285f: pop    r13
    0x2232861: pop    r14
    0x2232863: pop    r15
    0x2232865: pop    rbp
    0x2232866: ret
    0x2232867: jmp    223286d
    0x2232869: jmp    223286d
    0x223286b: jmp    223286d
    0x223286d: mov    r14,rax
    0x2232870: mov    rdi,rsp
    0x2232873: call   1e788a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::~DefinitionReferenceCollection()@plt>
    0x2232878: mov    rdi,rbx
    0x223287b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232880: mov    rdi,r14
    0x2232883: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2232760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> >
// XP2 pending 0x2232890
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> & referencedDefinitions) {
    /* XP2 assembly
    0x2232890: push   rbp
    0x2232891: push   r15
    0x2232893: push   r14
    0x2232895: push   r13
    0x2232897: push   r12
    0x2232899: push   rbx
    0x223289a: sub    rsp,0x18
    0x223289e: mov    r14,rdx
    0x22328a1: mov    r12,rsi
    0x22328a4: mov    rbx,rdi
    0x22328a7: mov    rax,QWORD PTR [rbx]
    0x22328aa: mov    r15,QWORD PTR [rax+0x18]
    0x22328ae: call   1f9b580 <GameCore::Definition::EraStartingCivicCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22328b3: mov    edx,0xffffffff
    0x22328b8: mov    rdi,rbx
    0x22328bb: mov    rsi,rax
    0x22328be: call   r15
    0x22328c1: mov    rbx,rax
    0x22328c4: test   rbx,rbx
    0x22328c7: je     2232988
    0x22328cd: mov    rdi,r12
    0x22328d0: call   1ec73d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin()@plt>
    0x22328d5: mov    r15,rax
    0x22328d8: mov    rdi,r12
    0x22328db: call   1f696f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end()@plt>
    0x22328e0: mov    r12,rax
    0x22328e3: cmp    r15,r12
    0x22328e6: je     2232980
    0x22328ec: mov    r13,rsp
    0x22328ef: mov    rdi,r13
    0x22328f2: call   1dff0d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::DefinitionReferenceCollection()@plt>
    0x22328f7: mov    rax,QWORD PTR [rbx]
    0x22328fa: mov    rbp,QWORD PTR [rax+0x68]
    0x22328fe: mov    rdi,QWORD PTR [r15]
    0x2232901: call   1f01b50 <GameCore::Definition::Era::GetDatabaseRowId() const@plt>
    0x2232906: mov    esi,0x1
    0x223290b: mov    rdi,rbx
    0x223290e: mov    edx,eax
    0x2232910: call   rbp
    0x2232912: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2232920: mov    rax,QWORD PTR [rbx]
    0x2232923: mov    rdi,rbx
    0x2232926: call   QWORD PTR [rax+0x20]
    0x2232929: test   al,al
    0x223292b: je     2232957
    0x223292d: mov    rax,QWORD PTR [rbx]
    0x2232930: xor    esi,esi
    0x2232932: mov    rdi,rbx
    0x2232935: call   QWORD PTR [rax+0xf8]
    0x223293b: mov    rdi,r14
    0x223293e: mov    esi,eax
    0x2232940: call   1f99510 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::AtRow(int) const@plt>
    0x2232945: test   rax,rax
    0x2232948: je     2232920
    0x223294a: mov    rdi,r13
    0x223294d: mov    rsi,rax
    0x2232950: call   1f64250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::push_back(GameCore::Definition::StartingCivic const*)@plt>
    0x2232955: jmp    2232920
    0x2232957: mov    rdi,QWORD PTR [r15]
    0x223295a: mov    rsi,r13
    0x223295d: call   1f4e850 <GameCore::Definition::EraStartingCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>&&)@plt>
    0x2232962: mov    rax,QWORD PTR [rbx]
    0x2232965: mov    rdi,rbx
    0x2232968: call   QWORD PTR [rax+0x38]
    0x223296b: mov    rdi,r13
    0x223296e: call   1f92f00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::~DefinitionReferenceCollection()@plt>
    0x2232973: add    r15,0x8
    0x2232977: cmp    r15,r12
    0x223297a: jne    22328ef
    0x2232980: mov    rdi,rbx
    0x2232983: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232988: add    rsp,0x18
    0x223298c: pop    rbx
    0x223298d: pop    r12
    0x223298f: pop    r13
    0x2232991: pop    r14
    0x2232993: pop    r15
    0x2232995: pop    rbp
    0x2232996: ret
    0x2232997: jmp    223299d
    0x2232999: jmp    223299d
    0x223299b: jmp    223299d
    0x223299d: mov    r14,rax
    0x22329a0: mov    rdi,rsp
    0x22329a3: call   1f92f00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::~DefinitionReferenceCollection()@plt>
    0x22329a8: mov    rdi,rbx
    0x22329ab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22329b0: mov    rdi,r14
    0x22329b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2232890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingEraCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra> >
// XP2 pending 0x22329c0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingEraCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> & referencedDefinitions) {
    /* XP2 assembly
    0x22329c0: push   rbp
    0x22329c1: push   r15
    0x22329c3: push   r14
    0x22329c5: push   r13
    0x22329c7: push   r12
    0x22329c9: push   rbx
    0x22329ca: sub    rsp,0x18
    0x22329ce: mov    r14,rdx
    0x22329d1: mov    r12,rsi
    0x22329d4: mov    rbx,rdi
    0x22329d7: mov    rax,QWORD PTR [rbx]
    0x22329da: mov    r15,QWORD PTR [rax+0x18]
    0x22329de: call   1e015c0 <GameCore::Definition::EraStartingEraCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22329e3: mov    edx,0xffffffff
    0x22329e8: mov    rdi,rbx
    0x22329eb: mov    rsi,rax
    0x22329ee: call   r15
    0x22329f1: mov    rbx,rax
    0x22329f4: test   rbx,rbx
    0x22329f7: je     2232ab8
    0x22329fd: mov    rdi,r12
    0x2232a00: call   1ec73d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin()@plt>
    0x2232a05: mov    r15,rax
    0x2232a08: mov    rdi,r12
    0x2232a0b: call   1f696f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end()@plt>
    0x2232a10: mov    r12,rax
    0x2232a13: cmp    r15,r12
    0x2232a16: je     2232ab0
    0x2232a1c: mov    r13,rsp
    0x2232a1f: mov    rdi,r13
    0x2232a22: call   1ec8ea0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::DefinitionReferenceCollection()@plt>
    0x2232a27: mov    rax,QWORD PTR [rbx]
    0x2232a2a: mov    rbp,QWORD PTR [rax+0x68]
    0x2232a2e: mov    rdi,QWORD PTR [r15]
    0x2232a31: call   1f01b50 <GameCore::Definition::Era::GetDatabaseRowId() const@plt>
    0x2232a36: mov    esi,0x1
    0x2232a3b: mov    rdi,rbx
    0x2232a3e: mov    edx,eax
    0x2232a40: call   rbp
    0x2232a42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2232a50: mov    rax,QWORD PTR [rbx]
    0x2232a53: mov    rdi,rbx
    0x2232a56: call   QWORD PTR [rax+0x20]
    0x2232a59: test   al,al
    0x2232a5b: je     2232a87
    0x2232a5d: mov    rax,QWORD PTR [rbx]
    0x2232a60: xor    esi,esi
    0x2232a62: mov    rdi,rbx
    0x2232a65: call   QWORD PTR [rax+0xf8]
    0x2232a6b: mov    rdi,r14
    0x2232a6e: mov    esi,eax
    0x2232a70: call   1ea1360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::AtRow(int) const@plt>
    0x2232a75: test   rax,rax
    0x2232a78: je     2232a50
    0x2232a7a: mov    rdi,r13
    0x2232a7d: mov    rsi,rax
    0x2232a80: call   1e9e710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::push_back(GameCore::Definition::StartEra const*)@plt>
    0x2232a85: jmp    2232a50
    0x2232a87: mov    rdi,QWORD PTR [r15]
    0x2232a8a: mov    rsi,r13
    0x2232a8d: call   1e56860 <GameCore::Definition::EraStartingEraCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>&&)@plt>
    0x2232a92: mov    rax,QWORD PTR [rbx]
    0x2232a95: mov    rdi,rbx
    0x2232a98: call   QWORD PTR [rax+0x38]
    0x2232a9b: mov    rdi,r13
    0x2232a9e: call   1e1b940 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::~DefinitionReferenceCollection()@plt>
    0x2232aa3: add    r15,0x8
    0x2232aa7: cmp    r15,r12
    0x2232aaa: jne    2232a1f
    0x2232ab0: mov    rdi,rbx
    0x2232ab3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232ab8: add    rsp,0x18
    0x2232abc: pop    rbx
    0x2232abd: pop    r12
    0x2232abf: pop    r13
    0x2232ac1: pop    r14
    0x2232ac3: pop    r15
    0x2232ac5: pop    rbp
    0x2232ac6: ret
    0x2232ac7: jmp    2232acd
    0x2232ac9: jmp    2232acd
    0x2232acb: jmp    2232acd
    0x2232acd: mov    r14,rax
    0x2232ad0: mov    rdi,rsp
    0x2232ad3: call   1e1b940 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::~DefinitionReferenceCollection()@plt>
    0x2232ad8: mov    rdi,rbx
    0x2232adb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232ae0: mov    rdi,r14
    0x2232ae3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22329c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> >
// XP2 pending 0x2232af0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> & referencedDefinitions) {
    /* XP2 assembly
    0x2232af0: push   rbp
    0x2232af1: push   r15
    0x2232af3: push   r14
    0x2232af5: push   r13
    0x2232af7: push   r12
    0x2232af9: push   rbx
    0x2232afa: sub    rsp,0x18
    0x2232afe: mov    r14,rdx
    0x2232b01: mov    r12,rsi
    0x2232b04: mov    rbx,rdi
    0x2232b07: mov    rax,QWORD PTR [rbx]
    0x2232b0a: mov    r15,QWORD PTR [rax+0x18]
    0x2232b0e: call   1ecf170 <GameCore::Definition::EraStartingGovernmentCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2232b13: mov    edx,0xffffffff
    0x2232b18: mov    rdi,rbx
    0x2232b1b: mov    rsi,rax
    0x2232b1e: call   r15
    0x2232b21: mov    rbx,rax
    0x2232b24: test   rbx,rbx
    0x2232b27: je     2232be8
    0x2232b2d: mov    rdi,r12
    0x2232b30: call   1ec73d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin()@plt>
    0x2232b35: mov    r15,rax
    0x2232b38: mov    rdi,r12
    0x2232b3b: call   1f696f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end()@plt>
    0x2232b40: mov    r12,rax
    0x2232b43: cmp    r15,r12
    0x2232b46: je     2232be0
    0x2232b4c: mov    r13,rsp
    0x2232b4f: mov    rdi,r13
    0x2232b52: call   1f12270 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::DefinitionReferenceCollection()@plt>
    0x2232b57: mov    rax,QWORD PTR [rbx]
    0x2232b5a: mov    rbp,QWORD PTR [rax+0x68]
    0x2232b5e: mov    rdi,QWORD PTR [r15]
    0x2232b61: call   1f01b50 <GameCore::Definition::Era::GetDatabaseRowId() const@plt>
    0x2232b66: mov    esi,0x1
    0x2232b6b: mov    rdi,rbx
    0x2232b6e: mov    edx,eax
    0x2232b70: call   rbp
    0x2232b72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2232b80: mov    rax,QWORD PTR [rbx]
    0x2232b83: mov    rdi,rbx
    0x2232b86: call   QWORD PTR [rax+0x20]
    0x2232b89: test   al,al
    0x2232b8b: je     2232bb7
    0x2232b8d: mov    rax,QWORD PTR [rbx]
    0x2232b90: xor    esi,esi
    0x2232b92: mov    rdi,rbx
    0x2232b95: call   QWORD PTR [rax+0xf8]
    0x2232b9b: mov    rdi,r14
    0x2232b9e: mov    esi,eax
    0x2232ba0: call   1ee04f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::AtRow(int) const@plt>
    0x2232ba5: test   rax,rax
    0x2232ba8: je     2232b80
    0x2232baa: mov    rdi,r13
    0x2232bad: mov    rsi,rax
    0x2232bb0: call   1f7b3c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::push_back(GameCore::Definition::StartingGovernment const*)@plt>
    0x2232bb5: jmp    2232b80
    0x2232bb7: mov    rdi,QWORD PTR [r15]
    0x2232bba: mov    rsi,r13
    0x2232bbd: call   1f115a0 <GameCore::Definition::EraStartingGovernmentCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>&&)@plt>
    0x2232bc2: mov    rax,QWORD PTR [rbx]
    0x2232bc5: mov    rdi,rbx
    0x2232bc8: call   QWORD PTR [rax+0x38]
    0x2232bcb: mov    rdi,r13
    0x2232bce: call   1faf8f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::~DefinitionReferenceCollection()@plt>
    0x2232bd3: add    r15,0x8
    0x2232bd7: cmp    r15,r12
    0x2232bda: jne    2232b4f
    0x2232be0: mov    rdi,rbx
    0x2232be3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232be8: add    rsp,0x18
    0x2232bec: pop    rbx
    0x2232bed: pop    r12
    0x2232bef: pop    r13
    0x2232bf1: pop    r14
    0x2232bf3: pop    r15
    0x2232bf5: pop    rbp
    0x2232bf6: ret
    0x2232bf7: jmp    2232bfd
    0x2232bf9: jmp    2232bfd
    0x2232bfb: jmp    2232bfd
    0x2232bfd: mov    r14,rax
    0x2232c00: mov    rdi,rsp
    0x2232c03: call   1faf8f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::~DefinitionReferenceCollection()@plt>
    0x2232c08: mov    rdi,rbx
    0x2232c0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232c10: mov    rdi,r14
    0x2232c13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2232af0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingTechnologyBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology> >
// XP2 pending 0x2232c20
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingTechnologyBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> & referencedDefinitions) {
    /* XP2 assembly
    0x2232c20: push   rbp
    0x2232c21: push   r15
    0x2232c23: push   r14
    0x2232c25: push   r13
    0x2232c27: push   r12
    0x2232c29: push   rbx
    0x2232c2a: sub    rsp,0x18
    0x2232c2e: mov    r14,rdx
    0x2232c31: mov    r12,rsi
    0x2232c34: mov    rbx,rdi
    0x2232c37: mov    rax,QWORD PTR [rbx]
    0x2232c3a: mov    r15,QWORD PTR [rax+0x18]
    0x2232c3e: call   1f8bdb0 <GameCore::Definition::EraStartingTechnologyBoostedCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2232c43: mov    edx,0xffffffff
    0x2232c48: mov    rdi,rbx
    0x2232c4b: mov    rsi,rax
    0x2232c4e: call   r15
    0x2232c51: mov    rbx,rax
    0x2232c54: test   rbx,rbx
    0x2232c57: je     2232d18
    0x2232c5d: mov    rdi,r12
    0x2232c60: call   1ec73d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin()@plt>
    0x2232c65: mov    r15,rax
    0x2232c68: mov    rdi,r12
    0x2232c6b: call   1f696f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end()@plt>
    0x2232c70: mov    r12,rax
    0x2232c73: cmp    r15,r12
    0x2232c76: je     2232d10
    0x2232c7c: mov    r13,rsp
    0x2232c7f: mov    rdi,r13
    0x2232c82: call   1ebc380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::DefinitionReferenceCollection()@plt>
    0x2232c87: mov    rax,QWORD PTR [rbx]
    0x2232c8a: mov    rbp,QWORD PTR [rax+0x68]
    0x2232c8e: mov    rdi,QWORD PTR [r15]
    0x2232c91: call   1f01b50 <GameCore::Definition::Era::GetDatabaseRowId() const@plt>
    0x2232c96: mov    esi,0x1
    0x2232c9b: mov    rdi,rbx
    0x2232c9e: mov    edx,eax
    0x2232ca0: call   rbp
    0x2232ca2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2232cb0: mov    rax,QWORD PTR [rbx]
    0x2232cb3: mov    rdi,rbx
    0x2232cb6: call   QWORD PTR [rax+0x20]
    0x2232cb9: test   al,al
    0x2232cbb: je     2232ce7
    0x2232cbd: mov    rax,QWORD PTR [rbx]
    0x2232cc0: xor    esi,esi
    0x2232cc2: mov    rdi,rbx
    0x2232cc5: call   QWORD PTR [rax+0xf8]
    0x2232ccb: mov    rdi,r14
    0x2232cce: mov    esi,eax
    0x2232cd0: call   1e7a910 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::AtRow(int) const@plt>
    0x2232cd5: test   rax,rax
    0x2232cd8: je     2232cb0
    0x2232cda: mov    rdi,r13
    0x2232cdd: mov    rsi,rax
    0x2232ce0: call   1ef23b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::push_back(GameCore::Definition::StartingBoostedTechnology const*)@plt>
    0x2232ce5: jmp    2232cb0
    0x2232ce7: mov    rdi,QWORD PTR [r15]
    0x2232cea: mov    rsi,r13
    0x2232ced: call   1f95510 <GameCore::Definition::EraStartingTechnologyBoostedCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>&&)@plt>
    0x2232cf2: mov    rax,QWORD PTR [rbx]
    0x2232cf5: mov    rdi,rbx
    0x2232cf8: call   QWORD PTR [rax+0x38]
    0x2232cfb: mov    rdi,r13
    0x2232cfe: call   1f27350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::~DefinitionReferenceCollection()@plt>
    0x2232d03: add    r15,0x8
    0x2232d07: cmp    r15,r12
    0x2232d0a: jne    2232c7f
    0x2232d10: mov    rdi,rbx
    0x2232d13: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232d18: add    rsp,0x18
    0x2232d1c: pop    rbx
    0x2232d1d: pop    r12
    0x2232d1f: pop    r13
    0x2232d21: pop    r14
    0x2232d23: pop    r15
    0x2232d25: pop    rbp
    0x2232d26: ret
    0x2232d27: jmp    2232d2d
    0x2232d29: jmp    2232d2d
    0x2232d2b: jmp    2232d2d
    0x2232d2d: mov    r14,rax
    0x2232d30: mov    rdi,rsp
    0x2232d33: call   1f27350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::~DefinitionReferenceCollection()@plt>
    0x2232d38: mov    rdi,rbx
    0x2232d3b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232d40: mov    rdi,r14
    0x2232d43: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2232c20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraTechCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology> >
// XP2 pending 0x2232d50
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraTechCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x2232d50: push   rbp
    0x2232d51: push   r15
    0x2232d53: push   r14
    0x2232d55: push   r13
    0x2232d57: push   r12
    0x2232d59: push   rbx
    0x2232d5a: sub    rsp,0x18
    0x2232d5e: mov    r14,rdx
    0x2232d61: mov    r12,rsi
    0x2232d64: mov    rbx,rdi
    0x2232d67: mov    rax,QWORD PTR [rbx]
    0x2232d6a: mov    r15,QWORD PTR [rax+0x18]
    0x2232d6e: call   1e148b0 <GameCore::Definition::EraTechCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x2232d73: mov    edx,0xffffffff
    0x2232d78: mov    rdi,rbx
    0x2232d7b: mov    rsi,rax
    0x2232d7e: call   r15
    0x2232d81: mov    rbx,rax
    0x2232d84: test   rbx,rbx
    0x2232d87: je     2232e48
    0x2232d8d: mov    rdi,r12
    0x2232d90: call   1ec73d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin()@plt>
    0x2232d95: mov    r15,rax
    0x2232d98: mov    rdi,r12
    0x2232d9b: call   1f696f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end()@plt>
    0x2232da0: mov    r12,rax
    0x2232da3: cmp    r15,r12
    0x2232da6: je     2232e40
    0x2232dac: mov    r13,rsp
    0x2232daf: mov    rdi,r13
    0x2232db2: call   1e467e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::DefinitionReferenceCollection()@plt>
    0x2232db7: mov    rax,QWORD PTR [rbx]
    0x2232dba: mov    rbp,QWORD PTR [rax+0x68]
    0x2232dbe: mov    rdi,QWORD PTR [r15]
    0x2232dc1: call   1f01b50 <GameCore::Definition::Era::GetDatabaseRowId() const@plt>
    0x2232dc6: mov    esi,0x1
    0x2232dcb: mov    rdi,rbx
    0x2232dce: mov    edx,eax
    0x2232dd0: call   rbp
    0x2232dd2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2232de0: mov    rax,QWORD PTR [rbx]
    0x2232de3: mov    rdi,rbx
    0x2232de6: call   QWORD PTR [rax+0x20]
    0x2232de9: test   al,al
    0x2232deb: je     2232e17
    0x2232ded: mov    rax,QWORD PTR [rbx]
    0x2232df0: xor    esi,esi
    0x2232df2: mov    rdi,rbx
    0x2232df5: call   QWORD PTR [rax+0xf8]
    0x2232dfb: mov    rdi,r14
    0x2232dfe: mov    esi,eax
    0x2232e00: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2232e05: test   rax,rax
    0x2232e08: je     2232de0
    0x2232e0a: mov    rdi,r13
    0x2232e0d: mov    rsi,rax
    0x2232e10: call   1e127c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::push_back(GameCore::Definition::Technology const*)@plt>
    0x2232e15: jmp    2232de0
    0x2232e17: mov    rdi,QWORD PTR [r15]
    0x2232e1a: mov    rsi,r13
    0x2232e1d: call   1f57da0 <GameCore::Definition::EraTechCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Era*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>&&)@plt>
    0x2232e22: mov    rax,QWORD PTR [rbx]
    0x2232e25: mov    rdi,rbx
    0x2232e28: call   QWORD PTR [rax+0x38]
    0x2232e2b: mov    rdi,r13
    0x2232e2e: call   1f6cab0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::~DefinitionReferenceCollection()@plt>
    0x2232e33: add    r15,0x8
    0x2232e37: cmp    r15,r12
    0x2232e3a: jne    2232daf
    0x2232e40: mov    rdi,rbx
    0x2232e43: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232e48: add    rsp,0x18
    0x2232e4c: pop    rbx
    0x2232e4d: pop    r12
    0x2232e4f: pop    r13
    0x2232e51: pop    r14
    0x2232e53: pop    r15
    0x2232e55: pop    rbp
    0x2232e56: ret
    0x2232e57: jmp    2232e5d
    0x2232e59: jmp    2232e5d
    0x2232e5b: jmp    2232e5d
    0x2232e5d: mov    r14,rax
    0x2232e60: mov    rdi,rsp
    0x2232e63: call   1f6cab0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::~DefinitionReferenceCollection()@plt>
    0x2232e68: mov    rdi,rbx
    0x2232e6b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2232e70: mov    rdi,r14
    0x2232e73: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2232d50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
// XP2 pending 0x2233dc0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x2233dc0: push   rbp
    0x2233dc1: push   r15
    0x2233dc3: push   r14
    0x2233dc5: push   r13
    0x2233dc7: push   r12
    0x2233dc9: push   rbx
    0x2233dca: sub    rsp,0x18
    0x2233dce: mov    r14,rdx
    0x2233dd1: mov    r12,rsi
    0x2233dd4: mov    rbx,rdi
    0x2233dd7: mov    rax,QWORD PTR [rbx]
    0x2233dda: mov    r15,QWORD PTR [rax+0x18]
    0x2233dde: call   1f97350 <GameCore::Definition::FeatureAdjacentTerrainsPropertyBuilder::GetPropertySql()@plt>
    0x2233de3: mov    edx,0xffffffff
    0x2233de8: mov    rdi,rbx
    0x2233deb: mov    rsi,rax
    0x2233dee: call   r15
    0x2233df1: mov    rbx,rax
    0x2233df4: test   rbx,rbx
    0x2233df7: je     2233eb8
    0x2233dfd: mov    rdi,r12
    0x2233e00: call   1e672a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin()@plt>
    0x2233e05: mov    r15,rax
    0x2233e08: mov    rdi,r12
    0x2233e0b: call   1e4faa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end()@plt>
    0x2233e10: mov    r12,rax
    0x2233e13: cmp    r15,r12
    0x2233e16: je     2233eb0
    0x2233e1c: mov    r13,rsp
    0x2233e1f: mov    rdi,r13
    0x2233e22: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x2233e27: mov    rax,QWORD PTR [rbx]
    0x2233e2a: mov    rbp,QWORD PTR [rax+0x68]
    0x2233e2e: mov    rdi,QWORD PTR [r15]
    0x2233e31: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x2233e36: mov    esi,0x1
    0x2233e3b: mov    rdi,rbx
    0x2233e3e: mov    edx,eax
    0x2233e40: call   rbp
    0x2233e42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2233e50: mov    rax,QWORD PTR [rbx]
    0x2233e53: mov    rdi,rbx
    0x2233e56: call   QWORD PTR [rax+0x20]
    0x2233e59: test   al,al
    0x2233e5b: je     2233e87
    0x2233e5d: mov    rax,QWORD PTR [rbx]
    0x2233e60: xor    esi,esi
    0x2233e62: mov    rdi,rbx
    0x2233e65: call   QWORD PTR [rax+0xf8]
    0x2233e6b: mov    rdi,r14
    0x2233e6e: mov    esi,eax
    0x2233e70: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x2233e75: test   rax,rax
    0x2233e78: je     2233e50
    0x2233e7a: mov    rdi,r13
    0x2233e7d: mov    rsi,rax
    0x2233e80: call   1f74210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::push_back(GameCore::Definition::Terrain const*)@plt>
    0x2233e85: jmp    2233e50
    0x2233e87: mov    rdi,QWORD PTR [r15]
    0x2233e8a: mov    rsi,r13
    0x2233e8d: call   1ece020 <GameCore::Definition::FeatureAdjacentTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Feature*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    0x2233e92: mov    rax,QWORD PTR [rbx]
    0x2233e95: mov    rdi,rbx
    0x2233e98: call   QWORD PTR [rax+0x38]
    0x2233e9b: mov    rdi,r13
    0x2233e9e: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x2233ea3: add    r15,0x8
    0x2233ea7: cmp    r15,r12
    0x2233eaa: jne    2233e1f
    0x2233eb0: mov    rdi,rbx
    0x2233eb3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2233eb8: add    rsp,0x18
    0x2233ebc: pop    rbx
    0x2233ebd: pop    r12
    0x2233ebf: pop    r13
    0x2233ec1: pop    r14
    0x2233ec3: pop    r15
    0x2233ec5: pop    rbp
    0x2233ec6: ret
    0x2233ec7: jmp    2233ecd
    0x2233ec9: jmp    2233ecd
    0x2233ecb: jmp    2233ecd
    0x2233ecd: mov    r14,rax
    0x2233ed0: mov    rdi,rsp
    0x2233ed3: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x2233ed8: mov    rdi,rbx
    0x2233edb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2233ee0: mov    rdi,r14
    0x2233ee3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureNotAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
// XP2 pending 0x2234150
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureNotAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x2234150: push   rbp
    0x2234151: push   r15
    0x2234153: push   r14
    0x2234155: push   r13
    0x2234157: push   r12
    0x2234159: push   rbx
    0x223415a: sub    rsp,0x18
    0x223415e: mov    r14,rdx
    0x2234161: mov    r12,rsi
    0x2234164: mov    rbx,rdi
    0x2234167: mov    rax,QWORD PTR [rbx]
    0x223416a: mov    r15,QWORD PTR [rax+0x18]
    0x223416e: call   1e0c090 <GameCore::Definition::FeatureNotAdjacentTerrainsPropertyBuilder::GetPropertySql()@plt>
    0x2234173: mov    edx,0xffffffff
    0x2234178: mov    rdi,rbx
    0x223417b: mov    rsi,rax
    0x223417e: call   r15
    0x2234181: mov    rbx,rax
    0x2234184: test   rbx,rbx
    0x2234187: je     2234248
    0x223418d: mov    rdi,r12
    0x2234190: call   1e672a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin()@plt>
    0x2234195: mov    r15,rax
    0x2234198: mov    rdi,r12
    0x223419b: call   1e4faa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end()@plt>
    0x22341a0: mov    r12,rax
    0x22341a3: cmp    r15,r12
    0x22341a6: je     2234240
    0x22341ac: mov    r13,rsp
    0x22341af: mov    rdi,r13
    0x22341b2: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x22341b7: mov    rax,QWORD PTR [rbx]
    0x22341ba: mov    rbp,QWORD PTR [rax+0x68]
    0x22341be: mov    rdi,QWORD PTR [r15]
    0x22341c1: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x22341c6: mov    esi,0x1
    0x22341cb: mov    rdi,rbx
    0x22341ce: mov    edx,eax
    0x22341d0: call   rbp
    0x22341d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22341e0: mov    rax,QWORD PTR [rbx]
    0x22341e3: mov    rdi,rbx
    0x22341e6: call   QWORD PTR [rax+0x20]
    0x22341e9: test   al,al
    0x22341eb: je     2234217
    0x22341ed: mov    rax,QWORD PTR [rbx]
    0x22341f0: xor    esi,esi
    0x22341f2: mov    rdi,rbx
    0x22341f5: call   QWORD PTR [rax+0xf8]
    0x22341fb: mov    rdi,r14
    0x22341fe: mov    esi,eax
    0x2234200: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x2234205: test   rax,rax
    0x2234208: je     22341e0
    0x223420a: mov    rdi,r13
    0x223420d: mov    rsi,rax
    0x2234210: call   1f74210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::push_back(GameCore::Definition::Terrain const*)@plt>
    0x2234215: jmp    22341e0
    0x2234217: mov    rdi,QWORD PTR [r15]
    0x223421a: mov    rsi,r13
    0x223421d: call   1ea85f0 <GameCore::Definition::FeatureNotAdjacentTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Feature*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    0x2234222: mov    rax,QWORD PTR [rbx]
    0x2234225: mov    rdi,rbx
    0x2234228: call   QWORD PTR [rax+0x38]
    0x223422b: mov    rdi,r13
    0x223422e: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x2234233: add    r15,0x8
    0x2234237: cmp    r15,r12
    0x223423a: jne    22341af
    0x2234240: mov    rdi,rbx
    0x2234243: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234248: add    rsp,0x18
    0x223424c: pop    rbx
    0x223424d: pop    r12
    0x223424f: pop    r13
    0x2234251: pop    r14
    0x2234253: pop    r15
    0x2234255: pop    rbp
    0x2234256: ret
    0x2234257: jmp    223425d
    0x2234259: jmp    223425d
    0x223425b: jmp    223425d
    0x223425d: mov    r14,rax
    0x2234260: mov    rdi,rsp
    0x2234263: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x2234268: mov    rdi,rbx
    0x223426b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234270: mov    rdi,r14
    0x2234273: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> >
// XP2 pending 0x22344b0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> & referencedDefinitions) {
    /* XP2 assembly
    0x22344b0: push   rbp
    0x22344b1: push   r15
    0x22344b3: push   r14
    0x22344b5: push   r13
    0x22344b7: push   r12
    0x22344b9: push   rbx
    0x22344ba: sub    rsp,0x18
    0x22344be: mov    r14,rdx
    0x22344c1: mov    r12,rsi
    0x22344c4: mov    rbx,rdi
    0x22344c7: mov    rax,QWORD PTR [rbx]
    0x22344ca: mov    r15,QWORD PTR [rax+0x18]
    0x22344ce: call   1e0fa90 <GameCore::Definition::FeatureStartBiasFeatureCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22344d3: mov    edx,0xffffffff
    0x22344d8: mov    rdi,rbx
    0x22344db: mov    rsi,rax
    0x22344de: call   r15
    0x22344e1: mov    rbx,rax
    0x22344e4: test   rbx,rbx
    0x22344e7: je     22345a8
    0x22344ed: mov    rdi,r12
    0x22344f0: call   1e672a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin()@plt>
    0x22344f5: mov    r15,rax
    0x22344f8: mov    rdi,r12
    0x22344fb: call   1e4faa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end()@plt>
    0x2234500: mov    r12,rax
    0x2234503: cmp    r15,r12
    0x2234506: je     22345a0
    0x223450c: mov    r13,rsp
    0x223450f: mov    rdi,r13
    0x2234512: call   1f79930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::DefinitionReferenceCollection()@plt>
    0x2234517: mov    rax,QWORD PTR [rbx]
    0x223451a: mov    rbp,QWORD PTR [rax+0x68]
    0x223451e: mov    rdi,QWORD PTR [r15]
    0x2234521: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x2234526: mov    esi,0x1
    0x223452b: mov    rdi,rbx
    0x223452e: mov    edx,eax
    0x2234530: call   rbp
    0x2234532: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2234540: mov    rax,QWORD PTR [rbx]
    0x2234543: mov    rdi,rbx
    0x2234546: call   QWORD PTR [rax+0x20]
    0x2234549: test   al,al
    0x223454b: je     2234577
    0x223454d: mov    rax,QWORD PTR [rbx]
    0x2234550: xor    esi,esi
    0x2234552: mov    rdi,rbx
    0x2234555: call   QWORD PTR [rax+0xf8]
    0x223455b: mov    rdi,r14
    0x223455e: mov    esi,eax
    0x2234560: call   1e03c80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::AtRow(int) const@plt>
    0x2234565: test   rax,rax
    0x2234568: je     2234540
    0x223456a: mov    rdi,r13
    0x223456d: mov    rsi,rax
    0x2234570: call   1f5b740 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::push_back(GameCore::Definition::StartBiasFeature const*)@plt>
    0x2234575: jmp    2234540
    0x2234577: mov    rdi,QWORD PTR [r15]
    0x223457a: mov    rsi,r13
    0x223457d: call   1f22a50 <GameCore::Definition::FeatureStartBiasFeatureCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Feature*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>&&)@plt>
    0x2234582: mov    rax,QWORD PTR [rbx]
    0x2234585: mov    rdi,rbx
    0x2234588: call   QWORD PTR [rax+0x38]
    0x223458b: mov    rdi,r13
    0x223458e: call   1f48770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::~DefinitionReferenceCollection()@plt>
    0x2234593: add    r15,0x8
    0x2234597: cmp    r15,r12
    0x223459a: jne    223450f
    0x22345a0: mov    rdi,rbx
    0x22345a3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22345a8: add    rsp,0x18
    0x22345ac: pop    rbx
    0x22345ad: pop    r12
    0x22345af: pop    r13
    0x22345b1: pop    r14
    0x22345b3: pop    r15
    0x22345b5: pop    rbp
    0x22345b6: ret
    0x22345b7: jmp    22345bd
    0x22345b9: jmp    22345bd
    0x22345bb: jmp    22345bd
    0x22345bd: mov    r14,rax
    0x22345c0: mov    rdi,rsp
    0x22345c3: call   1f48770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::~DefinitionReferenceCollection()@plt>
    0x22345c8: mov    rdi,rbx
    0x22345cb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22345d0: mov    rdi,r14
    0x22345d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22344b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
// XP2 pending 0x2234710
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x2234710: push   rbp
    0x2234711: push   r15
    0x2234713: push   r14
    0x2234715: push   r13
    0x2234717: push   r12
    0x2234719: push   rbx
    0x223471a: sub    rsp,0x18
    0x223471e: mov    r14,rdx
    0x2234721: mov    r12,rsi
    0x2234724: mov    rbx,rdi
    0x2234727: mov    rax,QWORD PTR [rbx]
    0x223472a: mov    r15,QWORD PTR [rax+0x18]
    0x223472e: call   1e1e0c0 <GameCore::Definition::FeatureValidTerrainsPropertyBuilder::GetPropertySql()@plt>
    0x2234733: mov    edx,0xffffffff
    0x2234738: mov    rdi,rbx
    0x223473b: mov    rsi,rax
    0x223473e: call   r15
    0x2234741: mov    rbx,rax
    0x2234744: test   rbx,rbx
    0x2234747: je     2234808
    0x223474d: mov    rdi,r12
    0x2234750: call   1e672a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin()@plt>
    0x2234755: mov    r15,rax
    0x2234758: mov    rdi,r12
    0x223475b: call   1e4faa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end()@plt>
    0x2234760: mov    r12,rax
    0x2234763: cmp    r15,r12
    0x2234766: je     2234800
    0x223476c: mov    r13,rsp
    0x223476f: mov    rdi,r13
    0x2234772: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x2234777: mov    rax,QWORD PTR [rbx]
    0x223477a: mov    rbp,QWORD PTR [rax+0x68]
    0x223477e: mov    rdi,QWORD PTR [r15]
    0x2234781: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x2234786: mov    esi,0x1
    0x223478b: mov    rdi,rbx
    0x223478e: mov    edx,eax
    0x2234790: call   rbp
    0x2234792: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22347a0: mov    rax,QWORD PTR [rbx]
    0x22347a3: mov    rdi,rbx
    0x22347a6: call   QWORD PTR [rax+0x20]
    0x22347a9: test   al,al
    0x22347ab: je     22347d7
    0x22347ad: mov    rax,QWORD PTR [rbx]
    0x22347b0: xor    esi,esi
    0x22347b2: mov    rdi,rbx
    0x22347b5: call   QWORD PTR [rax+0xf8]
    0x22347bb: mov    rdi,r14
    0x22347be: mov    esi,eax
    0x22347c0: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x22347c5: test   rax,rax
    0x22347c8: je     22347a0
    0x22347ca: mov    rdi,r13
    0x22347cd: mov    rsi,rax
    0x22347d0: call   1f74210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::push_back(GameCore::Definition::Terrain const*)@plt>
    0x22347d5: jmp    22347a0
    0x22347d7: mov    rdi,QWORD PTR [r15]
    0x22347da: mov    rsi,r13
    0x22347dd: call   1e438c0 <GameCore::Definition::FeatureValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Feature*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    0x22347e2: mov    rax,QWORD PTR [rbx]
    0x22347e5: mov    rdi,rbx
    0x22347e8: call   QWORD PTR [rax+0x38]
    0x22347eb: mov    rdi,r13
    0x22347ee: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x22347f3: add    r15,0x8
    0x22347f7: cmp    r15,r12
    0x22347fa: jne    223476f
    0x2234800: mov    rdi,rbx
    0x2234803: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234808: add    rsp,0x18
    0x223480c: pop    rbx
    0x223480d: pop    r12
    0x223480f: pop    r13
    0x2234811: pop    r14
    0x2234813: pop    r15
    0x2234815: pop    rbp
    0x2234816: ret
    0x2234817: jmp    223481d
    0x2234819: jmp    223481d
    0x223481b: jmp    223481d
    0x223481d: mov    r14,rax
    0x2234820: mov    rdi,rsp
    0x2234823: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x2234828: mov    rdi,rbx
    0x223482b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2234830: mov    rdi,r14
    0x2234833: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> >
// XP2 pending 0x22361d0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> & referencedDefinitions) {
    /* XP2 assembly
    0x22361d0: push   rbp
    0x22361d1: push   r15
    0x22361d3: push   r14
    0x22361d5: push   r13
    0x22361d7: push   r12
    0x22361d9: push   rbx
    0x22361da: sub    rsp,0x18
    0x22361de: mov    r14,rdx
    0x22361e1: mov    r12,rsi
    0x22361e4: mov    rbx,rdi
    0x22361e7: mov    rax,QWORD PTR [rbx]
    0x22361ea: mov    r15,QWORD PTR [rax+0x18]
    0x22361ee: call   1ed0680 <GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22361f3: mov    edx,0xffffffff
    0x22361f8: mov    rdi,rbx
    0x22361fb: mov    rsi,rax
    0x22361fe: call   r15
    0x2236201: mov    rbx,rax
    0x2236204: test   rbx,rbx
    0x2236207: je     22362c8
    0x223620d: mov    rdi,r12
    0x2236210: call   1f31c90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::begin()@plt>
    0x2236215: mov    r15,rax
    0x2236218: mov    rdi,r12
    0x223621b: call   1eb9a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::end()@plt>
    0x2236220: mov    r12,rax
    0x2236223: cmp    r15,r12
    0x2236226: je     22362c0
    0x223622c: mov    r13,rsp
    0x223622f: mov    rdi,r13
    0x2236232: call   1f12270 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::DefinitionReferenceCollection()@plt>
    0x2236237: mov    rax,QWORD PTR [rbx]
    0x223623a: mov    rbp,QWORD PTR [rax+0x68]
    0x223623e: mov    rdi,QWORD PTR [r15]
    0x2236241: call   1e9ae20 <GameCore::Definition::Government::GetDatabaseRowId() const@plt>
    0x2236246: mov    esi,0x1
    0x223624b: mov    rdi,rbx
    0x223624e: mov    edx,eax
    0x2236250: call   rbp
    0x2236252: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2236260: mov    rax,QWORD PTR [rbx]
    0x2236263: mov    rdi,rbx
    0x2236266: call   QWORD PTR [rax+0x20]
    0x2236269: test   al,al
    0x223626b: je     2236297
    0x223626d: mov    rax,QWORD PTR [rbx]
    0x2236270: xor    esi,esi
    0x2236272: mov    rdi,rbx
    0x2236275: call   QWORD PTR [rax+0xf8]
    0x223627b: mov    rdi,r14
    0x223627e: mov    esi,eax
    0x2236280: call   1ee04f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::AtRow(int) const@plt>
    0x2236285: test   rax,rax
    0x2236288: je     2236260
    0x223628a: mov    rdi,r13
    0x223628d: mov    rsi,rax
    0x2236290: call   1f7b3c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::push_back(GameCore::Definition::StartingGovernment const*)@plt>
    0x2236295: jmp    2236260
    0x2236297: mov    rdi,QWORD PTR [r15]
    0x223629a: mov    rsi,r13
    0x223629d: call   1e716c0 <GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Government*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>&&)@plt>
    0x22362a2: mov    rax,QWORD PTR [rbx]
    0x22362a5: mov    rdi,rbx
    0x22362a8: call   QWORD PTR [rax+0x38]
    0x22362ab: mov    rdi,r13
    0x22362ae: call   1faf8f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::~DefinitionReferenceCollection()@plt>
    0x22362b3: add    r15,0x8
    0x22362b7: cmp    r15,r12
    0x22362ba: jne    223622f
    0x22362c0: mov    rdi,rbx
    0x22362c3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22362c8: add    rsp,0x18
    0x22362cc: pop    rbx
    0x22362cd: pop    r12
    0x22362cf: pop    r13
    0x22362d1: pop    r14
    0x22362d3: pop    r15
    0x22362d5: pop    rbp
    0x22362d6: ret
    0x22362d7: jmp    22362dd
    0x22362d9: jmp    22362dd
    0x22362db: jmp    22362dd
    0x22362dd: mov    r14,rax
    0x22362e0: mov    rdi,rsp
    0x22362e3: call   1faf8f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::~DefinitionReferenceCollection()@plt>
    0x22362e8: mov    rdi,rbx
    0x22362eb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22362f0: mov    rdi,r14
    0x22362f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22361d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety> >
// XP2 pending 0x2236ad0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> & referencedDefinitions) {
    /* XP2 assembly
    0x2236ad0: push   rbp
    0x2236ad1: push   r15
    0x2236ad3: push   r14
    0x2236ad5: push   r13
    0x2236ad7: push   r12
    0x2236ad9: push   rbx
    0x2236ada: sub    rsp,0x18
    0x2236ade: mov    r14,rdx
    0x2236ae1: mov    r12,rsi
    0x2236ae4: mov    rbx,rdi
    0x2236ae7: mov    rax,QWORD PTR [rbx]
    0x2236aea: mov    r15,QWORD PTR [rax+0x18]
    0x2236aee: call   1e5c6e0 <GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2236af3: mov    edx,0xffffffff
    0x2236af8: mov    rdi,rbx
    0x2236afb: mov    rsi,rax
    0x2236afe: call   r15
    0x2236b01: mov    rbx,rax
    0x2236b04: test   rbx,rbx
    0x2236b07: je     2236bc8
    0x2236b0d: mov    rdi,r12
    0x2236b10: call   1f3cab0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::begin()@plt>
    0x2236b15: mov    r15,rax
    0x2236b18: mov    rdi,r12
    0x2236b1b: call   1e04dc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::end()@plt>
    0x2236b20: mov    r12,rax
    0x2236b23: cmp    r15,r12
    0x2236b26: je     2236bc0
    0x2236b2c: mov    r13,rsp
    0x2236b2f: mov    rdi,r13
    0x2236b32: call   1e78720 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::DefinitionReferenceCollection()@plt>
    0x2236b37: mov    rax,QWORD PTR [rbx]
    0x2236b3a: mov    rbp,QWORD PTR [rax+0x68]
    0x2236b3e: mov    rdi,QWORD PTR [r15]
    0x2236b41: call   1f0b180 <GameCore::Definition::Governor::GetDatabaseRowId() const@plt>
    0x2236b46: mov    esi,0x1
    0x2236b4b: mov    rdi,rbx
    0x2236b4e: mov    edx,eax
    0x2236b50: call   rbp
    0x2236b52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2236b60: mov    rax,QWORD PTR [rbx]
    0x2236b63: mov    rdi,rbx
    0x2236b66: call   QWORD PTR [rax+0x20]
    0x2236b69: test   al,al
    0x2236b6b: je     2236b97
    0x2236b6d: mov    rax,QWORD PTR [rbx]
    0x2236b70: xor    esi,esi
    0x2236b72: mov    rdi,rbx
    0x2236b75: call   QWORD PTR [rax+0xf8]
    0x2236b7b: mov    rdi,r14
    0x2236b7e: mov    esi,eax
    0x2236b80: call   1f827c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::AtRow(int) const@plt>
    0x2236b85: test   rax,rax
    0x2236b88: je     2236b60
    0x2236b8a: mov    rdi,r13
    0x2236b8d: mov    rsi,rax
    0x2236b90: call   1e318c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::push_back(GameCore::Definition::SecretSociety const*)@plt>
    0x2236b95: jmp    2236b60
    0x2236b97: mov    rdi,QWORD PTR [r15]
    0x2236b9a: mov    rsi,r13
    0x2236b9d: call   1f7ecf0 <GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Governor*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>&&)@plt>
    0x2236ba2: mov    rax,QWORD PTR [rbx]
    0x2236ba5: mov    rdi,rbx
    0x2236ba8: call   QWORD PTR [rax+0x38]
    0x2236bab: mov    rdi,r13
    0x2236bae: call   1eeb6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::~DefinitionReferenceCollection()@plt>
    0x2236bb3: add    r15,0x8
    0x2236bb7: cmp    r15,r12
    0x2236bba: jne    2236b2f
    0x2236bc0: mov    rdi,rbx
    0x2236bc3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2236bc8: add    rsp,0x18
    0x2236bcc: pop    rbx
    0x2236bcd: pop    r12
    0x2236bcf: pop    r13
    0x2236bd1: pop    r14
    0x2236bd3: pop    r15
    0x2236bd5: pop    rbp
    0x2236bd6: ret
    0x2236bd7: jmp    2236bdd
    0x2236bd9: jmp    2236bdd
    0x2236bdb: jmp    2236bdd
    0x2236bdd: mov    r14,rax
    0x2236be0: mov    rdi,rsp
    0x2236be3: call   1eeb6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::~DefinitionReferenceCollection()@plt>
    0x2236be8: mov    rdi,rbx
    0x2236beb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2236bf0: mov    rdi,r14
    0x2236bf3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2236ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency> >
// XP2 pending 0x223a6a0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> & referencedDefinitions) {
    /* XP2 assembly
    0x223a6a0: push   rbp
    0x223a6a1: push   r15
    0x223a6a3: push   r14
    0x223a6a5: push   r13
    0x223a6a7: push   r12
    0x223a6a9: push   rbx
    0x223a6aa: sub    rsp,0x18
    0x223a6ae: mov    r14,rdx
    0x223a6b1: mov    r12,rsi
    0x223a6b4: mov    rbx,rdi
    0x223a6b7: mov    rax,QWORD PTR [rbx]
    0x223a6ba: mov    r15,QWORD PTR [rax+0x18]
    0x223a6be: call   1ee2320 <GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder::GetPropertySql()@plt>
    0x223a6c3: mov    edx,0xffffffff
    0x223a6c8: mov    rdi,rbx
    0x223a6cb: mov    rsi,rax
    0x223a6ce: call   r15
    0x223a6d1: mov    rbx,rax
    0x223a6d4: test   rbx,rbx
    0x223a6d7: je     223a798
    0x223a6dd: mov    rdi,r12
    0x223a6e0: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223a6e5: mov    r15,rax
    0x223a6e8: mov    rdi,r12
    0x223a6eb: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223a6f0: mov    r12,rax
    0x223a6f3: cmp    r15,r12
    0x223a6f6: je     223a790
    0x223a6fc: mov    r13,rsp
    0x223a6ff: mov    rdi,r13
    0x223a702: call   1f8e7a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::DefinitionReferenceCollection()@plt>
    0x223a707: mov    rax,QWORD PTR [rbx]
    0x223a70a: mov    rbp,QWORD PTR [rax+0x68]
    0x223a70e: mov    rdi,QWORD PTR [r15]
    0x223a711: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223a716: mov    esi,0x1
    0x223a71b: mov    rdi,rbx
    0x223a71e: mov    edx,eax
    0x223a720: call   rbp
    0x223a722: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223a730: mov    rax,QWORD PTR [rbx]
    0x223a733: mov    rdi,rbx
    0x223a736: call   QWORD PTR [rax+0x20]
    0x223a739: test   al,al
    0x223a73b: je     223a767
    0x223a73d: mov    rax,QWORD PTR [rbx]
    0x223a740: xor    esi,esi
    0x223a742: mov    rdi,rbx
    0x223a745: call   QWORD PTR [rax+0xf8]
    0x223a74b: mov    rdi,r14
    0x223a74e: mov    esi,eax
    0x223a750: call   1e98600 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>::AtRow(int) const@plt>
    0x223a755: test   rax,rax
    0x223a758: je     223a730
    0x223a75a: mov    rdi,r13
    0x223a75d: mov    rsi,rax
    0x223a760: call   1f1ea60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::push_back(GameCore::Definition::Improvement_Adjacency const*)@plt>
    0x223a765: jmp    223a730
    0x223a767: mov    rdi,QWORD PTR [r15]
    0x223a76a: mov    rsi,r13
    0x223a76d: call   1ebebb0 <GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>&&)@plt>
    0x223a772: mov    rax,QWORD PTR [rbx]
    0x223a775: mov    rdi,rbx
    0x223a778: call   QWORD PTR [rax+0x38]
    0x223a77b: mov    rdi,r13
    0x223a77e: call   1e465f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::~DefinitionReferenceCollection()@plt>
    0x223a783: add    r15,0x8
    0x223a787: cmp    r15,r12
    0x223a78a: jne    223a6ff
    0x223a790: mov    rdi,rbx
    0x223a793: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223a798: add    rsp,0x18
    0x223a79c: pop    rbx
    0x223a79d: pop    r12
    0x223a79f: pop    r13
    0x223a7a1: pop    r14
    0x223a7a3: pop    r15
    0x223a7a5: pop    rbp
    0x223a7a6: ret
    0x223a7a7: jmp    223a7ad
    0x223a7a9: jmp    223a7ad
    0x223a7ab: jmp    223a7ad
    0x223a7ad: mov    r14,rax
    0x223a7b0: mov    rdi,rsp
    0x223a7b3: call   1e465f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::~DefinitionReferenceCollection()@plt>
    0x223a7b8: mov    rdi,rbx
    0x223a7bb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223a7c0: mov    rdi,r14
    0x223a7c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223a6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> >
// XP2 pending 0x223a7d0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x223a7d0: push   rbp
    0x223a7d1: push   r15
    0x223a7d3: push   r14
    0x223a7d5: push   r13
    0x223a7d7: push   r12
    0x223a7d9: push   rbx
    0x223a7da: sub    rsp,0x18
    0x223a7de: mov    r14,rdx
    0x223a7e1: mov    r12,rsi
    0x223a7e4: mov    rbx,rdi
    0x223a7e7: mov    rax,QWORD PTR [rbx]
    0x223a7ea: mov    r15,QWORD PTR [rax+0x18]
    0x223a7ee: call   1f62e20 <GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder::GetPropertySql()@plt>
    0x223a7f3: mov    edx,0xffffffff
    0x223a7f8: mov    rdi,rbx
    0x223a7fb: mov    rsi,rax
    0x223a7fe: call   r15
    0x223a801: mov    rbx,rax
    0x223a804: test   rbx,rbx
    0x223a807: je     223a8c8
    0x223a80d: mov    rdi,r12
    0x223a810: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223a815: mov    r15,rax
    0x223a818: mov    rdi,r12
    0x223a81b: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223a820: mov    r12,rax
    0x223a823: cmp    r15,r12
    0x223a826: je     223a8c0
    0x223a82c: mov    r13,rsp
    0x223a82f: mov    rdi,r13
    0x223a832: call   1f89f40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::DefinitionReferenceCollection()@plt>
    0x223a837: mov    rax,QWORD PTR [rbx]
    0x223a83a: mov    rbp,QWORD PTR [rax+0x68]
    0x223a83e: mov    rdi,QWORD PTR [r15]
    0x223a841: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223a846: mov    esi,0x1
    0x223a84b: mov    rdi,rbx
    0x223a84e: mov    edx,eax
    0x223a850: call   rbp
    0x223a852: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223a860: mov    rax,QWORD PTR [rbx]
    0x223a863: mov    rdi,rbx
    0x223a866: call   QWORD PTR [rax+0x20]
    0x223a869: test   al,al
    0x223a86b: je     223a897
    0x223a86d: mov    rax,QWORD PTR [rbx]
    0x223a870: xor    esi,esi
    0x223a872: mov    rdi,rbx
    0x223a875: call   QWORD PTR [rax+0xf8]
    0x223a87b: mov    rdi,r14
    0x223a87e: mov    esi,eax
    0x223a880: call   1e47b50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::AtRow(int) const@plt>
    0x223a885: test   rax,rax
    0x223a888: je     223a860
    0x223a88a: mov    rdi,r13
    0x223a88d: mov    rsi,rax
    0x223a890: call   1eebff0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::push_back(GameCore::Definition::Improvement_BonusYieldChange const*)@plt>
    0x223a895: jmp    223a860
    0x223a897: mov    rdi,QWORD PTR [r15]
    0x223a89a: mov    rsi,r13
    0x223a89d: call   1f0dca0 <GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>&&)@plt>
    0x223a8a2: mov    rax,QWORD PTR [rbx]
    0x223a8a5: mov    rdi,rbx
    0x223a8a8: call   QWORD PTR [rax+0x38]
    0x223a8ab: mov    rdi,r13
    0x223a8ae: call   1e0ead0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::~DefinitionReferenceCollection()@plt>
    0x223a8b3: add    r15,0x8
    0x223a8b7: cmp    r15,r12
    0x223a8ba: jne    223a82f
    0x223a8c0: mov    rdi,rbx
    0x223a8c3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223a8c8: add    rsp,0x18
    0x223a8cc: pop    rbx
    0x223a8cd: pop    r12
    0x223a8cf: pop    r13
    0x223a8d1: pop    r14
    0x223a8d3: pop    r15
    0x223a8d5: pop    rbp
    0x223a8d6: ret
    0x223a8d7: jmp    223a8dd
    0x223a8d9: jmp    223a8dd
    0x223a8db: jmp    223a8dd
    0x223a8dd: mov    r14,rax
    0x223a8e0: mov    rdi,rsp
    0x223a8e3: call   1e0ead0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::~DefinitionReferenceCollection()@plt>
    0x223a8e8: mov    rdi,rbx
    0x223a8eb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223a8f0: mov    rdi,r14
    0x223a8f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223a7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> >
// XP2 pending 0x223a900
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> & referencedDefinitions) {
    /* XP2 assembly
    0x223a900: push   rbp
    0x223a901: push   r15
    0x223a903: push   r14
    0x223a905: push   r13
    0x223a907: push   r12
    0x223a909: push   rbx
    0x223a90a: sub    rsp,0x18
    0x223a90e: mov    r14,rdx
    0x223a911: mov    r12,rsi
    0x223a914: mov    rbx,rdi
    0x223a917: mov    rax,QWORD PTR [rbx]
    0x223a91a: mov    r15,QWORD PTR [rax+0x18]
    0x223a91e: call   1f82770 <GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder::GetPropertySql()@plt>
    0x223a923: mov    edx,0xffffffff
    0x223a928: mov    rdi,rbx
    0x223a92b: mov    rsi,rax
    0x223a92e: call   r15
    0x223a931: mov    rbx,rax
    0x223a934: test   rbx,rbx
    0x223a937: je     223a9f8
    0x223a93d: mov    rdi,r12
    0x223a940: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223a945: mov    r15,rax
    0x223a948: mov    rdi,r12
    0x223a94b: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223a950: mov    r12,rax
    0x223a953: cmp    r15,r12
    0x223a956: je     223a9f0
    0x223a95c: mov    r13,rsp
    0x223a95f: mov    rdi,r13
    0x223a962: call   1e05270 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::DefinitionReferenceCollection()@plt>
    0x223a967: mov    rax,QWORD PTR [rbx]
    0x223a96a: mov    rbp,QWORD PTR [rax+0x68]
    0x223a96e: mov    rdi,QWORD PTR [r15]
    0x223a971: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223a976: mov    esi,0x1
    0x223a97b: mov    rdi,rbx
    0x223a97e: mov    edx,eax
    0x223a980: call   rbp
    0x223a982: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223a990: mov    rax,QWORD PTR [rbx]
    0x223a993: mov    rdi,rbx
    0x223a996: call   QWORD PTR [rax+0x20]
    0x223a999: test   al,al
    0x223a99b: je     223a9c7
    0x223a99d: mov    rax,QWORD PTR [rbx]
    0x223a9a0: xor    esi,esi
    0x223a9a2: mov    rdi,rbx
    0x223a9a5: call   QWORD PTR [rax+0xf8]
    0x223a9ab: mov    rdi,r14
    0x223a9ae: mov    esi,eax
    0x223a9b0: call   1f6dab0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::AtRow(int) const@plt>
    0x223a9b5: test   rax,rax
    0x223a9b8: je     223a990
    0x223a9ba: mov    rdi,r13
    0x223a9bd: mov    rsi,rax
    0x223a9c0: call   1f935f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::push_back(GameCore::Definition::Improvement_InvalidAdjacentFeature const*)@plt>
    0x223a9c5: jmp    223a990
    0x223a9c7: mov    rdi,QWORD PTR [r15]
    0x223a9ca: mov    rsi,r13
    0x223a9cd: call   1ebad10 <GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&&)@plt>
    0x223a9d2: mov    rax,QWORD PTR [rbx]
    0x223a9d5: mov    rdi,rbx
    0x223a9d8: call   QWORD PTR [rax+0x38]
    0x223a9db: mov    rdi,r13
    0x223a9de: call   1fb0500 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::~DefinitionReferenceCollection()@plt>
    0x223a9e3: add    r15,0x8
    0x223a9e7: cmp    r15,r12
    0x223a9ea: jne    223a95f
    0x223a9f0: mov    rdi,rbx
    0x223a9f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223a9f8: add    rsp,0x18
    0x223a9fc: pop    rbx
    0x223a9fd: pop    r12
    0x223a9ff: pop    r13
    0x223aa01: pop    r14
    0x223aa03: pop    r15
    0x223aa05: pop    rbp
    0x223aa06: ret
    0x223aa07: jmp    223aa0d
    0x223aa09: jmp    223aa0d
    0x223aa0b: jmp    223aa0d
    0x223aa0d: mov    r14,rax
    0x223aa10: mov    rdi,rsp
    0x223aa13: call   1fb0500 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::~DefinitionReferenceCollection()@plt>
    0x223aa18: mov    rdi,rbx
    0x223aa1b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223aa20: mov    rdi,r14
    0x223aa23: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223a900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> >
// XP2 pending 0x223ac30
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & referencedDefinitions) {
    /* XP2 assembly
    0x223ac30: push   rbp
    0x223ac31: push   r15
    0x223ac33: push   r14
    0x223ac35: push   r13
    0x223ac37: push   r12
    0x223ac39: push   rbx
    0x223ac3a: sub    rsp,0x18
    0x223ac3e: mov    r14,rdx
    0x223ac41: mov    r12,rsi
    0x223ac44: mov    rbx,rdi
    0x223ac47: mov    rax,QWORD PTR [rbx]
    0x223ac4a: mov    r15,QWORD PTR [rax+0x18]
    0x223ac4e: call   1f07e70 <GameCore::Definition::ImprovementTourismCollectionPropertyBuilder::GetPropertySql()@plt>
    0x223ac53: mov    edx,0xffffffff
    0x223ac58: mov    rdi,rbx
    0x223ac5b: mov    rsi,rax
    0x223ac5e: call   r15
    0x223ac61: mov    rbx,rax
    0x223ac64: test   rbx,rbx
    0x223ac67: je     223ad28
    0x223ac6d: mov    rdi,r12
    0x223ac70: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223ac75: mov    r15,rax
    0x223ac78: mov    rdi,r12
    0x223ac7b: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223ac80: mov    r12,rax
    0x223ac83: cmp    r15,r12
    0x223ac86: je     223ad20
    0x223ac8c: mov    r13,rsp
    0x223ac8f: mov    rdi,r13
    0x223ac92: call   1ea21f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::DefinitionReferenceCollection()@plt>
    0x223ac97: mov    rax,QWORD PTR [rbx]
    0x223ac9a: mov    rbp,QWORD PTR [rax+0x68]
    0x223ac9e: mov    rdi,QWORD PTR [r15]
    0x223aca1: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223aca6: mov    esi,0x1
    0x223acab: mov    rdi,rbx
    0x223acae: mov    edx,eax
    0x223acb0: call   rbp
    0x223acb2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223acc0: mov    rax,QWORD PTR [rbx]
    0x223acc3: mov    rdi,rbx
    0x223acc6: call   QWORD PTR [rax+0x20]
    0x223acc9: test   al,al
    0x223accb: je     223acf7
    0x223accd: mov    rax,QWORD PTR [rbx]
    0x223acd0: xor    esi,esi
    0x223acd2: mov    rdi,rbx
    0x223acd5: call   QWORD PTR [rax+0xf8]
    0x223acdb: mov    rdi,r14
    0x223acde: mov    esi,eax
    0x223ace0: call   1e4f700 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::AtRow(int) const@plt>
    0x223ace5: test   rax,rax
    0x223ace8: je     223acc0
    0x223acea: mov    rdi,r13
    0x223aced: mov    rsi,rax
    0x223acf0: call   1ee96b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::push_back(GameCore::Definition::Improvement_Tourism const*)@plt>
    0x223acf5: jmp    223acc0
    0x223acf7: mov    rdi,QWORD PTR [r15]
    0x223acfa: mov    rsi,r13
    0x223acfd: call   1ea4050 <GameCore::Definition::ImprovementTourismCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>&&)@plt>
    0x223ad02: mov    rax,QWORD PTR [rbx]
    0x223ad05: mov    rdi,rbx
    0x223ad08: call   QWORD PTR [rax+0x38]
    0x223ad0b: mov    rdi,r13
    0x223ad0e: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x223ad13: add    r15,0x8
    0x223ad17: cmp    r15,r12
    0x223ad1a: jne    223ac8f
    0x223ad20: mov    rdi,rbx
    0x223ad23: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ad28: add    rsp,0x18
    0x223ad2c: pop    rbx
    0x223ad2d: pop    r12
    0x223ad2f: pop    r13
    0x223ad31: pop    r14
    0x223ad33: pop    r15
    0x223ad35: pop    rbp
    0x223ad36: ret
    0x223ad37: jmp    223ad3d
    0x223ad39: jmp    223ad3d
    0x223ad3b: jmp    223ad3d
    0x223ad3d: mov    r14,rax
    0x223ad40: mov    rdi,rsp
    0x223ad43: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x223ad48: mov    rdi,rbx
    0x223ad4b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ad50: mov    rdi,r14
    0x223ad53: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223ac30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >
// XP2 pending 0x223ae60
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> & referencedDefinitions) {
    /* XP2 assembly
    0x223ae60: push   rbp
    0x223ae61: push   r15
    0x223ae63: push   r14
    0x223ae65: push   r13
    0x223ae67: push   r12
    0x223ae69: push   rbx
    0x223ae6a: sub    rsp,0x18
    0x223ae6e: mov    r14,rdx
    0x223ae71: mov    r12,rsi
    0x223ae74: mov    rbx,rdi
    0x223ae77: mov    rax,QWORD PTR [rbx]
    0x223ae7a: mov    r15,QWORD PTR [rax+0x18]
    0x223ae7e: call   1e89920 <GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder::GetPropertySql()@plt>
    0x223ae83: mov    edx,0xffffffff
    0x223ae88: mov    rdi,rbx
    0x223ae8b: mov    rsi,rax
    0x223ae8e: call   r15
    0x223ae91: mov    rbx,rax
    0x223ae94: test   rbx,rbx
    0x223ae97: je     223af58
    0x223ae9d: mov    rdi,r12
    0x223aea0: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223aea5: mov    r15,rax
    0x223aea8: mov    rdi,r12
    0x223aeab: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223aeb0: mov    r12,rax
    0x223aeb3: cmp    r15,r12
    0x223aeb6: je     223af50
    0x223aebc: mov    r13,rsp
    0x223aebf: mov    rdi,r13
    0x223aec2: call   1f35970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::DefinitionReferenceCollection()@plt>
    0x223aec7: mov    rax,QWORD PTR [rbx]
    0x223aeca: mov    rbp,QWORD PTR [rax+0x68]
    0x223aece: mov    rdi,QWORD PTR [r15]
    0x223aed1: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223aed6: mov    esi,0x1
    0x223aedb: mov    rdi,rbx
    0x223aede: mov    edx,eax
    0x223aee0: call   rbp
    0x223aee2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223aef0: mov    rax,QWORD PTR [rbx]
    0x223aef3: mov    rdi,rbx
    0x223aef6: call   QWORD PTR [rax+0x20]
    0x223aef9: test   al,al
    0x223aefb: je     223af27
    0x223aefd: mov    rax,QWORD PTR [rbx]
    0x223af00: xor    esi,esi
    0x223af02: mov    rdi,rbx
    0x223af05: call   QWORD PTR [rax+0xf8]
    0x223af0b: mov    rdi,r14
    0x223af0e: mov    esi,eax
    0x223af10: call   1e379f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::AtRow(int) const@plt>
    0x223af15: test   rax,rax
    0x223af18: je     223aef0
    0x223af1a: mov    rdi,r13
    0x223af1d: mov    rsi,rax
    0x223af20: call   1f75950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::push_back(GameCore::Definition::Improvement_ValidAdjacentResource const*)@plt>
    0x223af25: jmp    223aef0
    0x223af27: mov    rdi,QWORD PTR [r15]
    0x223af2a: mov    rsi,r13
    0x223af2d: call   1e346d0 <GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&&)@plt>
    0x223af32: mov    rax,QWORD PTR [rbx]
    0x223af35: mov    rdi,rbx
    0x223af38: call   QWORD PTR [rax+0x38]
    0x223af3b: mov    rdi,r13
    0x223af3e: call   1e3a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::~DefinitionReferenceCollection()@plt>
    0x223af43: add    r15,0x8
    0x223af47: cmp    r15,r12
    0x223af4a: jne    223aebf
    0x223af50: mov    rdi,rbx
    0x223af53: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223af58: add    rsp,0x18
    0x223af5c: pop    rbx
    0x223af5d: pop    r12
    0x223af5f: pop    r13
    0x223af61: pop    r14
    0x223af63: pop    r15
    0x223af65: pop    rbp
    0x223af66: ret
    0x223af67: jmp    223af6d
    0x223af69: jmp    223af6d
    0x223af6b: jmp    223af6d
    0x223af6d: mov    r14,rax
    0x223af70: mov    rdi,rsp
    0x223af73: call   1e3a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::~DefinitionReferenceCollection()@plt>
    0x223af78: mov    rdi,rbx
    0x223af7b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223af80: mov    rdi,r14
    0x223af83: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223ae60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >
// XP2 pending 0x223af90
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> & referencedDefinitions) {
    /* XP2 assembly
    0x223af90: push   rbp
    0x223af91: push   r15
    0x223af93: push   r14
    0x223af95: push   r13
    0x223af97: push   r12
    0x223af99: push   rbx
    0x223af9a: sub    rsp,0x18
    0x223af9e: mov    r14,rdx
    0x223afa1: mov    r12,rsi
    0x223afa4: mov    rbx,rdi
    0x223afa7: mov    rax,QWORD PTR [rbx]
    0x223afaa: mov    r15,QWORD PTR [rax+0x18]
    0x223afae: call   1e7f180 <GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder::GetPropertySql()@plt>
    0x223afb3: mov    edx,0xffffffff
    0x223afb8: mov    rdi,rbx
    0x223afbb: mov    rsi,rax
    0x223afbe: call   r15
    0x223afc1: mov    rbx,rax
    0x223afc4: test   rbx,rbx
    0x223afc7: je     223b088
    0x223afcd: mov    rdi,r12
    0x223afd0: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223afd5: mov    r15,rax
    0x223afd8: mov    rdi,r12
    0x223afdb: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223afe0: mov    r12,rax
    0x223afe3: cmp    r15,r12
    0x223afe6: je     223b080
    0x223afec: mov    r13,rsp
    0x223afef: mov    rdi,r13
    0x223aff2: call   1e7eb80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::DefinitionReferenceCollection()@plt>
    0x223aff7: mov    rax,QWORD PTR [rbx]
    0x223affa: mov    rbp,QWORD PTR [rax+0x68]
    0x223affe: mov    rdi,QWORD PTR [r15]
    0x223b001: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223b006: mov    esi,0x1
    0x223b00b: mov    rdi,rbx
    0x223b00e: mov    edx,eax
    0x223b010: call   rbp
    0x223b012: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223b020: mov    rax,QWORD PTR [rbx]
    0x223b023: mov    rdi,rbx
    0x223b026: call   QWORD PTR [rax+0x20]
    0x223b029: test   al,al
    0x223b02b: je     223b057
    0x223b02d: mov    rax,QWORD PTR [rbx]
    0x223b030: xor    esi,esi
    0x223b032: mov    rdi,rbx
    0x223b035: call   QWORD PTR [rax+0xf8]
    0x223b03b: mov    rdi,r14
    0x223b03e: mov    esi,eax
    0x223b040: call   1f73af0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::AtRow(int) const@plt>
    0x223b045: test   rax,rax
    0x223b048: je     223b020
    0x223b04a: mov    rdi,r13
    0x223b04d: mov    rsi,rax
    0x223b050: call   1f925b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::push_back(GameCore::Definition::Improvement_ValidAdjacentTerrain const*)@plt>
    0x223b055: jmp    223b020
    0x223b057: mov    rdi,QWORD PTR [r15]
    0x223b05a: mov    rsi,r13
    0x223b05d: call   1f2dbc0 <GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&&)@plt>
    0x223b062: mov    rax,QWORD PTR [rbx]
    0x223b065: mov    rdi,rbx
    0x223b068: call   QWORD PTR [rax+0x38]
    0x223b06b: mov    rdi,r13
    0x223b06e: call   1e4ef10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::~DefinitionReferenceCollection()@plt>
    0x223b073: add    r15,0x8
    0x223b077: cmp    r15,r12
    0x223b07a: jne    223afef
    0x223b080: mov    rdi,rbx
    0x223b083: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b088: add    rsp,0x18
    0x223b08c: pop    rbx
    0x223b08d: pop    r12
    0x223b08f: pop    r13
    0x223b091: pop    r14
    0x223b093: pop    r15
    0x223b095: pop    rbp
    0x223b096: ret
    0x223b097: jmp    223b09d
    0x223b099: jmp    223b09d
    0x223b09b: jmp    223b09d
    0x223b09d: mov    r14,rax
    0x223b0a0: mov    rdi,rsp
    0x223b0a3: call   1e4ef10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::~DefinitionReferenceCollection()@plt>
    0x223b0a8: mov    rdi,rbx
    0x223b0ab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b0b0: mov    rdi,r14
    0x223b0b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223af90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit> >
// XP2 pending 0x223b0c0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> & referencedDefinitions) {
    /* XP2 assembly
    0x223b0c0: push   rbp
    0x223b0c1: push   r15
    0x223b0c3: push   r14
    0x223b0c5: push   r13
    0x223b0c7: push   r12
    0x223b0c9: push   rbx
    0x223b0ca: sub    rsp,0x18
    0x223b0ce: mov    r14,rdx
    0x223b0d1: mov    r12,rsi
    0x223b0d4: mov    rbx,rdi
    0x223b0d7: mov    rax,QWORD PTR [rbx]
    0x223b0da: mov    r15,QWORD PTR [rax+0x18]
    0x223b0de: call   1f9aa10 <GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder::GetPropertySql()@plt>
    0x223b0e3: mov    edx,0xffffffff
    0x223b0e8: mov    rdi,rbx
    0x223b0eb: mov    rsi,rax
    0x223b0ee: call   r15
    0x223b0f1: mov    rbx,rax
    0x223b0f4: test   rbx,rbx
    0x223b0f7: je     223b1b8
    0x223b0fd: mov    rdi,r12
    0x223b100: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223b105: mov    r15,rax
    0x223b108: mov    rdi,r12
    0x223b10b: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223b110: mov    r12,rax
    0x223b113: cmp    r15,r12
    0x223b116: je     223b1b0
    0x223b11c: mov    r13,rsp
    0x223b11f: mov    rdi,r13
    0x223b122: call   1e3a580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::DefinitionReferenceCollection()@plt>
    0x223b127: mov    rax,QWORD PTR [rbx]
    0x223b12a: mov    rbp,QWORD PTR [rax+0x68]
    0x223b12e: mov    rdi,QWORD PTR [r15]
    0x223b131: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223b136: mov    esi,0x1
    0x223b13b: mov    rdi,rbx
    0x223b13e: mov    edx,eax
    0x223b140: call   rbp
    0x223b142: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223b150: mov    rax,QWORD PTR [rbx]
    0x223b153: mov    rdi,rbx
    0x223b156: call   QWORD PTR [rax+0x20]
    0x223b159: test   al,al
    0x223b15b: je     223b187
    0x223b15d: mov    rax,QWORD PTR [rbx]
    0x223b160: xor    esi,esi
    0x223b162: mov    rdi,rbx
    0x223b165: call   QWORD PTR [rax+0xf8]
    0x223b16b: mov    rdi,r14
    0x223b16e: mov    esi,eax
    0x223b170: call   1ea1ff0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>::AtRow(int) const@plt>
    0x223b175: test   rax,rax
    0x223b178: je     223b150
    0x223b17a: mov    rdi,r13
    0x223b17d: mov    rsi,rax
    0x223b180: call   1f3eec0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::push_back(GameCore::Definition::Improvement_ValidBuildUnit const*)@plt>
    0x223b185: jmp    223b150
    0x223b187: mov    rdi,QWORD PTR [r15]
    0x223b18a: mov    rsi,r13
    0x223b18d: call   1e7a710 <GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>&&)@plt>
    0x223b192: mov    rax,QWORD PTR [rbx]
    0x223b195: mov    rdi,rbx
    0x223b198: call   QWORD PTR [rax+0x38]
    0x223b19b: mov    rdi,r13
    0x223b19e: call   1ee7f50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::~DefinitionReferenceCollection()@plt>
    0x223b1a3: add    r15,0x8
    0x223b1a7: cmp    r15,r12
    0x223b1aa: jne    223b11f
    0x223b1b0: mov    rdi,rbx
    0x223b1b3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b1b8: add    rsp,0x18
    0x223b1bc: pop    rbx
    0x223b1bd: pop    r12
    0x223b1bf: pop    r13
    0x223b1c1: pop    r14
    0x223b1c3: pop    r15
    0x223b1c5: pop    rbp
    0x223b1c6: ret
    0x223b1c7: jmp    223b1cd
    0x223b1c9: jmp    223b1cd
    0x223b1cb: jmp    223b1cd
    0x223b1cd: mov    r14,rax
    0x223b1d0: mov    rdi,rsp
    0x223b1d3: call   1ee7f50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::~DefinitionReferenceCollection()@plt>
    0x223b1d8: mov    rdi,rbx
    0x223b1db: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b1e0: mov    rdi,r14
    0x223b1e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223b0c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> >
// XP2 pending 0x223b320
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> & referencedDefinitions) {
    /* XP2 assembly
    0x223b320: push   rbp
    0x223b321: push   r15
    0x223b323: push   r14
    0x223b325: push   r13
    0x223b327: push   r12
    0x223b329: push   rbx
    0x223b32a: sub    rsp,0x18
    0x223b32e: mov    r14,rdx
    0x223b331: mov    r12,rsi
    0x223b334: mov    rbx,rdi
    0x223b337: mov    rax,QWORD PTR [rbx]
    0x223b33a: mov    r15,QWORD PTR [rax+0x18]
    0x223b33e: call   1ec2170 <GameCore::Definition::ImprovementValidResourcesPropertyBuilder::GetPropertySql()@plt>
    0x223b343: mov    edx,0xffffffff
    0x223b348: mov    rdi,rbx
    0x223b34b: mov    rsi,rax
    0x223b34e: call   r15
    0x223b351: mov    rbx,rax
    0x223b354: test   rbx,rbx
    0x223b357: je     223b418
    0x223b35d: mov    rdi,r12
    0x223b360: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223b365: mov    r15,rax
    0x223b368: mov    rdi,r12
    0x223b36b: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223b370: mov    r12,rax
    0x223b373: cmp    r15,r12
    0x223b376: je     223b410
    0x223b37c: mov    r13,rsp
    0x223b37f: mov    rdi,r13
    0x223b382: call   1f3e900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::DefinitionReferenceCollection()@plt>
    0x223b387: mov    rax,QWORD PTR [rbx]
    0x223b38a: mov    rbp,QWORD PTR [rax+0x68]
    0x223b38e: mov    rdi,QWORD PTR [r15]
    0x223b391: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223b396: mov    esi,0x1
    0x223b39b: mov    rdi,rbx
    0x223b39e: mov    edx,eax
    0x223b3a0: call   rbp
    0x223b3a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223b3b0: mov    rax,QWORD PTR [rbx]
    0x223b3b3: mov    rdi,rbx
    0x223b3b6: call   QWORD PTR [rax+0x20]
    0x223b3b9: test   al,al
    0x223b3bb: je     223b3e7
    0x223b3bd: mov    rax,QWORD PTR [rbx]
    0x223b3c0: xor    esi,esi
    0x223b3c2: mov    rdi,rbx
    0x223b3c5: call   QWORD PTR [rax+0xf8]
    0x223b3cb: mov    rdi,r14
    0x223b3ce: mov    esi,eax
    0x223b3d0: call   1e22c20 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::AtRow(int) const@plt>
    0x223b3d5: test   rax,rax
    0x223b3d8: je     223b3b0
    0x223b3da: mov    rdi,r13
    0x223b3dd: mov    rsi,rax
    0x223b3e0: call   1f20280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::push_back(GameCore::Definition::Improvement_ValidResource const*)@plt>
    0x223b3e5: jmp    223b3b0
    0x223b3e7: mov    rdi,QWORD PTR [r15]
    0x223b3ea: mov    rsi,r13
    0x223b3ed: call   1e4d930 <GameCore::Definition::ImprovementValidResourcesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>&&)@plt>
    0x223b3f2: mov    rax,QWORD PTR [rbx]
    0x223b3f5: mov    rdi,rbx
    0x223b3f8: call   QWORD PTR [rax+0x38]
    0x223b3fb: mov    rdi,r13
    0x223b3fe: call   1e18170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::~DefinitionReferenceCollection()@plt>
    0x223b403: add    r15,0x8
    0x223b407: cmp    r15,r12
    0x223b40a: jne    223b37f
    0x223b410: mov    rdi,rbx
    0x223b413: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b418: add    rsp,0x18
    0x223b41c: pop    rbx
    0x223b41d: pop    r12
    0x223b41f: pop    r13
    0x223b421: pop    r14
    0x223b423: pop    r15
    0x223b425: pop    rbp
    0x223b426: ret
    0x223b427: jmp    223b42d
    0x223b429: jmp    223b42d
    0x223b42b: jmp    223b42d
    0x223b42d: mov    r14,rax
    0x223b430: mov    rdi,rsp
    0x223b433: call   1e18170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::~DefinitionReferenceCollection()@plt>
    0x223b438: mov    rdi,rbx
    0x223b43b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b440: mov    rdi,r14
    0x223b443: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223b320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
// XP2 pending 0x223b450
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x223b450: push   rbp
    0x223b451: push   r15
    0x223b453: push   r14
    0x223b455: push   r13
    0x223b457: push   r12
    0x223b459: push   rbx
    0x223b45a: sub    rsp,0x18
    0x223b45e: mov    r14,rdx
    0x223b461: mov    r12,rsi
    0x223b464: mov    rbx,rdi
    0x223b467: mov    rax,QWORD PTR [rbx]
    0x223b46a: mov    r15,QWORD PTR [rax+0x18]
    0x223b46e: call   1f422b0 <GameCore::Definition::ImprovementValidTerrainsPropertyBuilder::GetPropertySql()@plt>
    0x223b473: mov    edx,0xffffffff
    0x223b478: mov    rdi,rbx
    0x223b47b: mov    rsi,rax
    0x223b47e: call   r15
    0x223b481: mov    rbx,rax
    0x223b484: test   rbx,rbx
    0x223b487: je     223b548
    0x223b48d: mov    rdi,r12
    0x223b490: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223b495: mov    r15,rax
    0x223b498: mov    rdi,r12
    0x223b49b: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223b4a0: mov    r12,rax
    0x223b4a3: cmp    r15,r12
    0x223b4a6: je     223b540
    0x223b4ac: mov    r13,rsp
    0x223b4af: mov    rdi,r13
    0x223b4b2: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x223b4b7: mov    rax,QWORD PTR [rbx]
    0x223b4ba: mov    rbp,QWORD PTR [rax+0x68]
    0x223b4be: mov    rdi,QWORD PTR [r15]
    0x223b4c1: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223b4c6: mov    esi,0x1
    0x223b4cb: mov    rdi,rbx
    0x223b4ce: mov    edx,eax
    0x223b4d0: call   rbp
    0x223b4d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223b4e0: mov    rax,QWORD PTR [rbx]
    0x223b4e3: mov    rdi,rbx
    0x223b4e6: call   QWORD PTR [rax+0x20]
    0x223b4e9: test   al,al
    0x223b4eb: je     223b517
    0x223b4ed: mov    rax,QWORD PTR [rbx]
    0x223b4f0: xor    esi,esi
    0x223b4f2: mov    rdi,rbx
    0x223b4f5: call   QWORD PTR [rax+0xf8]
    0x223b4fb: mov    rdi,r14
    0x223b4fe: mov    esi,eax
    0x223b500: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x223b505: test   rax,rax
    0x223b508: je     223b4e0
    0x223b50a: mov    rdi,r13
    0x223b50d: mov    rsi,rax
    0x223b510: call   1f74210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::push_back(GameCore::Definition::Terrain const*)@plt>
    0x223b515: jmp    223b4e0
    0x223b517: mov    rdi,QWORD PTR [r15]
    0x223b51a: mov    rsi,r13
    0x223b51d: call   1f79b40 <GameCore::Definition::ImprovementValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    0x223b522: mov    rax,QWORD PTR [rbx]
    0x223b525: mov    rdi,rbx
    0x223b528: call   QWORD PTR [rax+0x38]
    0x223b52b: mov    rdi,r13
    0x223b52e: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x223b533: add    r15,0x8
    0x223b537: cmp    r15,r12
    0x223b53a: jne    223b4af
    0x223b540: mov    rdi,rbx
    0x223b543: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b548: add    rsp,0x18
    0x223b54c: pop    rbx
    0x223b54d: pop    r12
    0x223b54f: pop    r13
    0x223b551: pop    r14
    0x223b553: pop    r15
    0x223b555: pop    rbp
    0x223b556: ret
    0x223b557: jmp    223b55d
    0x223b559: jmp    223b55d
    0x223b55b: jmp    223b55d
    0x223b55d: mov    r14,rax
    0x223b560: mov    rdi,rsp
    0x223b563: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x223b568: mov    rdi,rbx
    0x223b56b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b570: mov    rdi,r14
    0x223b573: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223b450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange> >
// XP2 pending 0x223b580
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x223b580: push   rbp
    0x223b581: push   r15
    0x223b583: push   r14
    0x223b585: push   r13
    0x223b587: push   r12
    0x223b589: push   rbx
    0x223b58a: sub    rsp,0x18
    0x223b58e: mov    r14,rdx
    0x223b591: mov    r12,rsi
    0x223b594: mov    rbx,rdi
    0x223b597: mov    rax,QWORD PTR [rbx]
    0x223b59a: mov    r15,QWORD PTR [rax+0x18]
    0x223b59e: call   1e2d2b0 <GameCore::Definition::ImprovementYieldChangesPropertyBuilder::GetPropertySql()@plt>
    0x223b5a3: mov    edx,0xffffffff
    0x223b5a8: mov    rdi,rbx
    0x223b5ab: mov    rsi,rax
    0x223b5ae: call   r15
    0x223b5b1: mov    rbx,rax
    0x223b5b4: test   rbx,rbx
    0x223b5b7: je     223b678
    0x223b5bd: mov    rdi,r12
    0x223b5c0: call   1f131a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin()@plt>
    0x223b5c5: mov    r15,rax
    0x223b5c8: mov    rdi,r12
    0x223b5cb: call   1f69ec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end()@plt>
    0x223b5d0: mov    r12,rax
    0x223b5d3: cmp    r15,r12
    0x223b5d6: je     223b670
    0x223b5dc: mov    r13,rsp
    0x223b5df: mov    rdi,r13
    0x223b5e2: call   1f15960 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::DefinitionReferenceCollection()@plt>
    0x223b5e7: mov    rax,QWORD PTR [rbx]
    0x223b5ea: mov    rbp,QWORD PTR [rax+0x68]
    0x223b5ee: mov    rdi,QWORD PTR [r15]
    0x223b5f1: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x223b5f6: mov    esi,0x1
    0x223b5fb: mov    rdi,rbx
    0x223b5fe: mov    edx,eax
    0x223b600: call   rbp
    0x223b602: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223b610: mov    rax,QWORD PTR [rbx]
    0x223b613: mov    rdi,rbx
    0x223b616: call   QWORD PTR [rax+0x20]
    0x223b619: test   al,al
    0x223b61b: je     223b647
    0x223b61d: mov    rax,QWORD PTR [rbx]
    0x223b620: xor    esi,esi
    0x223b622: mov    rdi,rbx
    0x223b625: call   QWORD PTR [rax+0xf8]
    0x223b62b: mov    rdi,r14
    0x223b62e: mov    esi,eax
    0x223b630: call   1ef5f70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::AtRow(int) const@plt>
    0x223b635: test   rax,rax
    0x223b638: je     223b610
    0x223b63a: mov    rdi,r13
    0x223b63d: mov    rsi,rax
    0x223b640: call   1eb73d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::push_back(GameCore::Definition::Improvement_YieldChange const*)@plt>
    0x223b645: jmp    223b610
    0x223b647: mov    rdi,QWORD PTR [r15]
    0x223b64a: mov    rsi,r13
    0x223b64d: call   1f727d0 <GameCore::Definition::ImprovementYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>&&)@plt>
    0x223b652: mov    rax,QWORD PTR [rbx]
    0x223b655: mov    rdi,rbx
    0x223b658: call   QWORD PTR [rax+0x38]
    0x223b65b: mov    rdi,r13
    0x223b65e: call   1f334c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x223b663: add    r15,0x8
    0x223b667: cmp    r15,r12
    0x223b66a: jne    223b5df
    0x223b670: mov    rdi,rbx
    0x223b673: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b678: add    rsp,0x18
    0x223b67c: pop    rbx
    0x223b67d: pop    r12
    0x223b67f: pop    r13
    0x223b681: pop    r14
    0x223b683: pop    r15
    0x223b685: pop    rbp
    0x223b686: ret
    0x223b687: jmp    223b68d
    0x223b689: jmp    223b68d
    0x223b68b: jmp    223b68d
    0x223b68d: mov    r14,rax
    0x223b690: mov    rdi,rsp
    0x223b693: call   1f334c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x223b698: mov    rdi,rbx
    0x223b69b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223b6a0: mov    rdi,r14
    0x223b6a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223b580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> >
// XP2 pending 0x223dde0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> & referencedDefinitions) {
    /* XP2 assembly
    0x223dde0: push   rbp
    0x223dde1: push   r15
    0x223dde3: push   r14
    0x223dde5: push   r13
    0x223dde7: push   r12
    0x223dde9: push   rbx
    0x223ddea: sub    rsp,0x18
    0x223ddee: mov    r14,rdx
    0x223ddf1: mov    r12,rsi
    0x223ddf4: mov    rbx,rdi
    0x223ddf7: mov    rax,QWORD PTR [rbx]
    0x223ddfa: mov    r15,QWORD PTR [rax+0x18]
    0x223ddfe: call   1dff4a0 <GameCore::Definition::LeaderReligionCollectionPropertyBuilder::GetPropertySql()@plt>
    0x223de03: mov    edx,0xffffffff
    0x223de08: mov    rdi,rbx
    0x223de0b: mov    rsi,rax
    0x223de0e: call   r15
    0x223de11: mov    rbx,rax
    0x223de14: test   rbx,rbx
    0x223de17: je     223ded8
    0x223de1d: mov    rdi,r12
    0x223de20: call   1ee5dc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::begin()@plt>
    0x223de25: mov    r15,rax
    0x223de28: mov    rdi,r12
    0x223de2b: call   1e61f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::end()@plt>
    0x223de30: mov    r12,rax
    0x223de33: cmp    r15,r12
    0x223de36: je     223ded0
    0x223de3c: mov    r13,rsp
    0x223de3f: mov    rdi,r13
    0x223de42: call   1e829c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::DefinitionReferenceCollection()@plt>
    0x223de47: mov    rax,QWORD PTR [rbx]
    0x223de4a: mov    rbp,QWORD PTR [rax+0x68]
    0x223de4e: mov    rdi,QWORD PTR [r15]
    0x223de51: call   1ef5d00 <GameCore::Definition::Leader::GetDatabaseRowId() const@plt>
    0x223de56: mov    esi,0x1
    0x223de5b: mov    rdi,rbx
    0x223de5e: mov    edx,eax
    0x223de60: call   rbp
    0x223de62: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223de70: mov    rax,QWORD PTR [rbx]
    0x223de73: mov    rdi,rbx
    0x223de76: call   QWORD PTR [rax+0x20]
    0x223de79: test   al,al
    0x223de7b: je     223dea7
    0x223de7d: mov    rax,QWORD PTR [rbx]
    0x223de80: xor    esi,esi
    0x223de82: mov    rdi,rbx
    0x223de85: call   QWORD PTR [rax+0xf8]
    0x223de8b: mov    rdi,r14
    0x223de8e: mov    esi,eax
    0x223de90: call   1ef2190 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::AtRow(int) const@plt>
    0x223de95: test   rax,rax
    0x223de98: je     223de70
    0x223de9a: mov    rdi,r13
    0x223de9d: mov    rsi,rax
    0x223dea0: call   1fa6420 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::push_back(GameCore::Definition::Religion const*)@plt>
    0x223dea5: jmp    223de70
    0x223dea7: mov    rdi,QWORD PTR [r15]
    0x223deaa: mov    rsi,r13
    0x223dead: call   1e4c5b0 <GameCore::Definition::LeaderReligionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Leader*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>&&)@plt>
    0x223deb2: mov    rax,QWORD PTR [rbx]
    0x223deb5: mov    rdi,rbx
    0x223deb8: call   QWORD PTR [rax+0x38]
    0x223debb: mov    rdi,r13
    0x223debe: call   1ea7960 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::~DefinitionReferenceCollection()@plt>
    0x223dec3: add    r15,0x8
    0x223dec7: cmp    r15,r12
    0x223deca: jne    223de3f
    0x223ded0: mov    rdi,rbx
    0x223ded3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ded8: add    rsp,0x18
    0x223dedc: pop    rbx
    0x223dedd: pop    r12
    0x223dedf: pop    r13
    0x223dee1: pop    r14
    0x223dee3: pop    r15
    0x223dee5: pop    rbp
    0x223dee6: ret
    0x223dee7: jmp    223deed
    0x223dee9: jmp    223deed
    0x223deeb: jmp    223deed
    0x223deed: mov    r14,rax
    0x223def0: mov    rdi,rsp
    0x223def3: call   1ea7960 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::~DefinitionReferenceCollection()@plt>
    0x223def8: mov    rdi,rbx
    0x223defb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223df00: mov    rdi,r14
    0x223df03: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223dde0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> >
// XP2 pending 0x223df10
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions) {
    /* XP2 assembly
    0x223df10: push   rbp
    0x223df11: push   r15
    0x223df13: push   r14
    0x223df15: push   r13
    0x223df17: push   r12
    0x223df19: push   rbx
    0x223df1a: sub    rsp,0x18
    0x223df1e: mov    r14,rdx
    0x223df21: mov    r12,rsi
    0x223df24: mov    rbx,rdi
    0x223df27: mov    rax,QWORD PTR [rbx]
    0x223df2a: mov    r15,QWORD PTR [rax+0x18]
    0x223df2e: call   1eb2fe0 <GameCore::Definition::LeaderTraitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x223df33: mov    edx,0xffffffff
    0x223df38: mov    rdi,rbx
    0x223df3b: mov    rsi,rax
    0x223df3e: call   r15
    0x223df41: mov    rbx,rax
    0x223df44: test   rbx,rbx
    0x223df47: je     223e008
    0x223df4d: mov    rdi,r12
    0x223df50: call   1ee5dc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::begin()@plt>
    0x223df55: mov    r15,rax
    0x223df58: mov    rdi,r12
    0x223df5b: call   1e61f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::end()@plt>
    0x223df60: mov    r12,rax
    0x223df63: cmp    r15,r12
    0x223df66: je     223e000
    0x223df6c: mov    r13,rsp
    0x223df6f: mov    rdi,r13
    0x223df72: call   1e1f280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::DefinitionReferenceCollection()@plt>
    0x223df77: mov    rax,QWORD PTR [rbx]
    0x223df7a: mov    rbp,QWORD PTR [rax+0x68]
    0x223df7e: mov    rdi,QWORD PTR [r15]
    0x223df81: call   1ef5d00 <GameCore::Definition::Leader::GetDatabaseRowId() const@plt>
    0x223df86: mov    esi,0x1
    0x223df8b: mov    rdi,rbx
    0x223df8e: mov    edx,eax
    0x223df90: call   rbp
    0x223df92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223dfa0: mov    rax,QWORD PTR [rbx]
    0x223dfa3: mov    rdi,rbx
    0x223dfa6: call   QWORD PTR [rax+0x20]
    0x223dfa9: test   al,al
    0x223dfab: je     223dfd7
    0x223dfad: mov    rax,QWORD PTR [rbx]
    0x223dfb0: xor    esi,esi
    0x223dfb2: mov    rdi,rbx
    0x223dfb5: call   QWORD PTR [rax+0xf8]
    0x223dfbb: mov    rdi,r14
    0x223dfbe: mov    esi,eax
    0x223dfc0: call   1f5d680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int) const@plt>
    0x223dfc5: test   rax,rax
    0x223dfc8: je     223dfa0
    0x223dfca: mov    rdi,r13
    0x223dfcd: mov    rsi,rax
    0x223dfd0: call   1e92b30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::push_back(GameCore::Definition::Trait const*)@plt>
    0x223dfd5: jmp    223dfa0
    0x223dfd7: mov    rdi,QWORD PTR [r15]
    0x223dfda: mov    rsi,r13
    0x223dfdd: call   1e85130 <GameCore::Definition::LeaderTraitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Leader*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    0x223dfe2: mov    rax,QWORD PTR [rbx]
    0x223dfe5: mov    rdi,rbx
    0x223dfe8: call   QWORD PTR [rax+0x38]
    0x223dfeb: mov    rdi,r13
    0x223dfee: call   1f6a3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection()@plt>
    0x223dff3: add    r15,0x8
    0x223dff7: cmp    r15,r12
    0x223dffa: jne    223df6f
    0x223e000: mov    rdi,rbx
    0x223e003: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223e008: add    rsp,0x18
    0x223e00c: pop    rbx
    0x223e00d: pop    r12
    0x223e00f: pop    r13
    0x223e011: pop    r14
    0x223e013: pop    r15
    0x223e015: pop    rbp
    0x223e016: ret
    0x223e017: jmp    223e01d
    0x223e019: jmp    223e01d
    0x223e01b: jmp    223e01d
    0x223e01d: mov    r14,rax
    0x223e020: mov    rdi,rsp
    0x223e023: call   1f6a3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection()@plt>
    0x223e028: mov    rdi,rbx
    0x223e02b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223e030: mov    rdi,r14
    0x223e033: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223df10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass> >
// XP2 pending 0x223e7a0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> & referencedDefinitions) {
    /* XP2 assembly
    0x223e7a0: push   rbp
    0x223e7a1: push   r15
    0x223e7a3: push   r14
    0x223e7a5: push   r13
    0x223e7a7: push   r12
    0x223e7a9: push   rbx
    0x223e7aa: sub    rsp,0x18
    0x223e7ae: mov    r14,rdx
    0x223e7b1: mov    r12,rsi
    0x223e7b4: mov    rbx,rdi
    0x223e7b7: mov    rax,QWORD PTR [rbx]
    0x223e7ba: mov    r15,QWORD PTR [rax+0x18]
    0x223e7be: call   1f07210 <GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder::GetPropertySql()@plt>
    0x223e7c3: mov    edx,0xffffffff
    0x223e7c8: mov    rdi,rbx
    0x223e7cb: mov    rsi,rax
    0x223e7ce: call   r15
    0x223e7d1: mov    rbx,rax
    0x223e7d4: test   rbx,rbx
    0x223e7d7: je     223e898
    0x223e7dd: mov    rdi,r12
    0x223e7e0: call   1e982e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::begin()@plt>
    0x223e7e5: mov    r15,rax
    0x223e7e8: mov    rdi,r12
    0x223e7eb: call   1ec7710 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::end()@plt>
    0x223e7f0: mov    r12,rax
    0x223e7f3: cmp    r15,r12
    0x223e7f6: je     223e890
    0x223e7fc: mov    r13,rsp
    0x223e7ff: mov    rdi,r13
    0x223e802: call   1eddd90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>::DefinitionReferenceCollection()@plt>
    0x223e807: mov    rax,QWORD PTR [rbx]
    0x223e80a: mov    rbp,QWORD PTR [rax+0x68]
    0x223e80e: mov    rdi,QWORD PTR [r15]
    0x223e811: call   1e58080 <GameCore::Definition::Map::GetDatabaseRowId() const@plt>
    0x223e816: mov    esi,0x1
    0x223e81b: mov    rdi,rbx
    0x223e81e: mov    edx,eax
    0x223e820: call   rbp
    0x223e822: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223e830: mov    rax,QWORD PTR [rbx]
    0x223e833: mov    rdi,rbx
    0x223e836: call   QWORD PTR [rax+0x20]
    0x223e839: test   al,al
    0x223e83b: je     223e867
    0x223e83d: mov    rax,QWORD PTR [rbx]
    0x223e840: xor    esi,esi
    0x223e842: mov    rdi,rbx
    0x223e845: call   QWORD PTR [rax+0xf8]
    0x223e84b: mov    rdi,r14
    0x223e84e: mov    esi,eax
    0x223e850: call   1f51290 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::AtRow(int) const@plt>
    0x223e855: test   rax,rax
    0x223e858: je     223e830
    0x223e85a: mov    rdi,r13
    0x223e85d: mov    rsi,rax
    0x223e860: call   1e4b8a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>::push_back(GameCore::Definition::Map_GreatPersonClass const*)@plt>
    0x223e865: jmp    223e830
    0x223e867: mov    rdi,QWORD PTR [r15]
    0x223e86a: mov    rsi,r13
    0x223e86d: call   1faf510 <GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder::AssignProperty(GameCore::Definition::Map*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>&&)@plt>
    0x223e872: mov    rax,QWORD PTR [rbx]
    0x223e875: mov    rdi,rbx
    0x223e878: call   QWORD PTR [rax+0x38]
    0x223e87b: mov    rdi,r13
    0x223e87e: call   1e93ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>::~DefinitionReferenceCollection()@plt>
    0x223e883: add    r15,0x8
    0x223e887: cmp    r15,r12
    0x223e88a: jne    223e7ff
    0x223e890: mov    rdi,rbx
    0x223e893: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223e898: add    rsp,0x18
    0x223e89c: pop    rbx
    0x223e89d: pop    r12
    0x223e89f: pop    r13
    0x223e8a1: pop    r14
    0x223e8a3: pop    r15
    0x223e8a5: pop    rbp
    0x223e8a6: ret
    0x223e8a7: jmp    223e8ad
    0x223e8a9: jmp    223e8ad
    0x223e8ab: jmp    223e8ad
    0x223e8ad: mov    r14,rax
    0x223e8b0: mov    rdi,rsp
    0x223e8b3: call   1e93ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>::~DefinitionReferenceCollection()@plt>
    0x223e8b8: mov    rdi,rbx
    0x223e8bb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223e8c0: mov    rdi,r14
    0x223e8c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223e7a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::PolicyPolicyModifiersPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier> >
// XP2 pending 0x2241780
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::PolicyPolicyModifiersPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> & referencedDefinitions) {
    /* XP2 assembly
    0x2241780: push   rbp
    0x2241781: push   r15
    0x2241783: push   r14
    0x2241785: push   r13
    0x2241787: push   r12
    0x2241789: push   rbx
    0x224178a: sub    rsp,0x18
    0x224178e: mov    r14,rdx
    0x2241791: mov    r12,rsi
    0x2241794: mov    rbx,rdi
    0x2241797: mov    rax,QWORD PTR [rbx]
    0x224179a: mov    r15,QWORD PTR [rax+0x18]
    0x224179e: call   1f0e140 <GameCore::Definition::PolicyPolicyModifiersPropertyBuilder::GetPropertySql()@plt>
    0x22417a3: mov    edx,0xffffffff
    0x22417a8: mov    rdi,rbx
    0x22417ab: mov    rsi,rax
    0x22417ae: call   r15
    0x22417b1: mov    rbx,rax
    0x22417b4: test   rbx,rbx
    0x22417b7: je     2241878
    0x22417bd: mov    rdi,r12
    0x22417c0: call   1ed99e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::begin()@plt>
    0x22417c5: mov    r15,rax
    0x22417c8: mov    rdi,r12
    0x22417cb: call   1f189f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::end()@plt>
    0x22417d0: mov    r12,rax
    0x22417d3: cmp    r15,r12
    0x22417d6: je     2241870
    0x22417dc: mov    r13,rsp
    0x22417df: mov    rdi,r13
    0x22417e2: call   1f8bed0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>::DefinitionReferenceCollection()@plt>
    0x22417e7: mov    rax,QWORD PTR [rbx]
    0x22417ea: mov    rbp,QWORD PTR [rax+0x68]
    0x22417ee: mov    rdi,QWORD PTR [r15]
    0x22417f1: call   1e7f7b0 <GameCore::Definition::Policy::GetDatabaseRowId() const@plt>
    0x22417f6: mov    esi,0x1
    0x22417fb: mov    rdi,rbx
    0x22417fe: mov    edx,eax
    0x2241800: call   rbp
    0x2241802: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2241810: mov    rax,QWORD PTR [rbx]
    0x2241813: mov    rdi,rbx
    0x2241816: call   QWORD PTR [rax+0x20]
    0x2241819: test   al,al
    0x224181b: je     2241847
    0x224181d: mov    rax,QWORD PTR [rbx]
    0x2241820: xor    esi,esi
    0x2241822: mov    rdi,rbx
    0x2241825: call   QWORD PTR [rax+0xf8]
    0x224182b: mov    rdi,r14
    0x224182e: mov    esi,eax
    0x2241830: call   1f17f80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>::AtRow(int) const@plt>
    0x2241835: test   rax,rax
    0x2241838: je     2241810
    0x224183a: mov    rdi,r13
    0x224183d: mov    rsi,rax
    0x2241840: call   1e9fc40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>::push_back(GameCore::Definition::PolicyModifier const*)@plt>
    0x2241845: jmp    2241810
    0x2241847: mov    rdi,QWORD PTR [r15]
    0x224184a: mov    rsi,r13
    0x224184d: call   1f24910 <GameCore::Definition::PolicyPolicyModifiersPropertyBuilder::AssignProperty(GameCore::Definition::Policy*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>&&)@plt>
    0x2241852: mov    rax,QWORD PTR [rbx]
    0x2241855: mov    rdi,rbx
    0x2241858: call   QWORD PTR [rax+0x38]
    0x224185b: mov    rdi,r13
    0x224185e: call   1f5c340 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>::~DefinitionReferenceCollection()@plt>
    0x2241863: add    r15,0x8
    0x2241867: cmp    r15,r12
    0x224186a: jne    22417df
    0x2241870: mov    rdi,rbx
    0x2241873: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241878: add    rsp,0x18
    0x224187c: pop    rbx
    0x224187d: pop    r12
    0x224187f: pop    r13
    0x2241881: pop    r14
    0x2241883: pop    r15
    0x2241885: pop    rbp
    0x2241886: ret
    0x2241887: jmp    224188d
    0x2241889: jmp    224188d
    0x224188b: jmp    224188d
    0x224188d: mov    r14,rax
    0x2241890: mov    rdi,rsp
    0x2241893: call   1f5c340 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>::~DefinitionReferenceCollection()@plt>
    0x2241898: mov    rdi,rbx
    0x224189b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22418a0: mov    rdi,r14
    0x22418a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2241780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> >
// XP2 pending 0x22422a0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> & referencedDefinitions) {
    /* XP2 assembly
    0x22422a0: push   rbp
    0x22422a1: push   r15
    0x22422a3: push   r14
    0x22422a5: push   r13
    0x22422a7: push   r12
    0x22422a9: push   rbx
    0x22422aa: sub    rsp,0x18
    0x22422ae: mov    r14,rdx
    0x22422b1: mov    r12,rsi
    0x22422b4: mov    rbx,rdi
    0x22422b7: mov    rax,QWORD PTR [rbx]
    0x22422ba: mov    r15,QWORD PTR [rax+0x18]
    0x22422be: call   1f06e70 <GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x22422c3: mov    edx,0xffffffff
    0x22422c8: mov    rdi,rbx
    0x22422cb: mov    rsi,rax
    0x22422ce: call   r15
    0x22422d1: mov    rbx,rax
    0x22422d4: test   rbx,rbx
    0x22422d7: je     2242398
    0x22422dd: mov    rdi,r12
    0x22422e0: call   1fa7e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin()@plt>
    0x22422e5: mov    r15,rax
    0x22422e8: mov    rdi,r12
    0x22422eb: call   1e4c280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end()@plt>
    0x22422f0: mov    r12,rax
    0x22422f3: cmp    r15,r12
    0x22422f6: je     2242390
    0x22422fc: mov    r13,rsp
    0x22422ff: mov    rdi,r13
    0x2242302: call   1e80580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::DefinitionReferenceCollection()@plt>
    0x2242307: mov    rax,QWORD PTR [rbx]
    0x224230a: mov    rbp,QWORD PTR [rax+0x68]
    0x224230e: mov    rdi,QWORD PTR [r15]
    0x2242311: call   1f79110 <GameCore::Definition::Project::GetDatabaseRowId() const@plt>
    0x2242316: mov    esi,0x1
    0x224231b: mov    rdi,rbx
    0x224231e: mov    edx,eax
    0x2242320: call   rbp
    0x2242322: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2242330: mov    rax,QWORD PTR [rbx]
    0x2242333: mov    rdi,rbx
    0x2242336: call   QWORD PTR [rax+0x20]
    0x2242339: test   al,al
    0x224233b: je     2242367
    0x224233d: mov    rax,QWORD PTR [rbx]
    0x2242340: xor    esi,esi
    0x2242342: mov    rdi,rbx
    0x2242345: call   QWORD PTR [rax+0xf8]
    0x224234b: mov    rdi,r14
    0x224234e: mov    esi,eax
    0x2242350: call   1f29eb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::AtRow(int) const@plt>
    0x2242355: test   rax,rax
    0x2242358: je     2242330
    0x224235a: mov    rdi,r13
    0x224235d: mov    rsi,rax
    0x2242360: call   1ec89d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::push_back(GameCore::Definition::ProjectPrereq const*)@plt>
    0x2242365: jmp    2242330
    0x2242367: mov    rdi,QWORD PTR [r15]
    0x224236a: mov    rsi,r13
    0x224236d: call   1e20a50 <GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>&&)@plt>
    0x2242372: mov    rax,QWORD PTR [rbx]
    0x2242375: mov    rdi,rbx
    0x2242378: call   QWORD PTR [rax+0x38]
    0x224237b: mov    rdi,r13
    0x224237e: call   1ee2d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::~DefinitionReferenceCollection()@plt>
    0x2242383: add    r15,0x8
    0x2242387: cmp    r15,r12
    0x224238a: jne    22422ff
    0x2242390: mov    rdi,rbx
    0x2242393: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242398: add    rsp,0x18
    0x224239c: pop    rbx
    0x224239d: pop    r12
    0x224239f: pop    r13
    0x22423a1: pop    r14
    0x22423a3: pop    r15
    0x22423a5: pop    rbp
    0x22423a6: ret
    0x22423a7: jmp    22423ad
    0x22423a9: jmp    22423ad
    0x22423ab: jmp    22423ad
    0x22423ad: mov    r14,rax
    0x22423b0: mov    rdi,rsp
    0x22423b3: call   1ee2d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::~DefinitionReferenceCollection()@plt>
    0x22423b8: mov    rdi,rbx
    0x22423bb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22423c0: mov    rdi,r14
    0x22423c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22422a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint> >
// XP2 pending 0x22423d0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> & referencedDefinitions) {
    /* XP2 assembly
    0x22423d0: push   rbp
    0x22423d1: push   r15
    0x22423d3: push   r14
    0x22423d5: push   r13
    0x22423d7: push   r12
    0x22423d9: push   rbx
    0x22423da: sub    rsp,0x18
    0x22423de: mov    r14,rdx
    0x22423e1: mov    r12,rsi
    0x22423e4: mov    rbx,rdi
    0x22423e7: mov    rax,QWORD PTR [rbx]
    0x22423ea: mov    r15,QWORD PTR [rax+0x18]
    0x22423ee: call   1f2be70 <GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder::GetPropertySql()@plt>
    0x22423f3: mov    edx,0xffffffff
    0x22423f8: mov    rdi,rbx
    0x22423fb: mov    rsi,rax
    0x22423fe: call   r15
    0x2242401: mov    rbx,rax
    0x2242404: test   rbx,rbx
    0x2242407: je     22424c8
    0x224240d: mov    rdi,r12
    0x2242410: call   1fa7e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin()@plt>
    0x2242415: mov    r15,rax
    0x2242418: mov    rdi,r12
    0x224241b: call   1e4c280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end()@plt>
    0x2242420: mov    r12,rax
    0x2242423: cmp    r15,r12
    0x2242426: je     22424c0
    0x224242c: mov    r13,rsp
    0x224242f: mov    rdi,r13
    0x2242432: call   1f24a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x2242437: mov    rax,QWORD PTR [rbx]
    0x224243a: mov    rbp,QWORD PTR [rax+0x68]
    0x224243e: mov    rdi,QWORD PTR [r15]
    0x2242441: call   1f79110 <GameCore::Definition::Project::GetDatabaseRowId() const@plt>
    0x2242446: mov    esi,0x1
    0x224244b: mov    rdi,rbx
    0x224244e: mov    edx,eax
    0x2242450: call   rbp
    0x2242452: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2242460: mov    rax,QWORD PTR [rbx]
    0x2242463: mov    rdi,rbx
    0x2242466: call   QWORD PTR [rax+0x20]
    0x2242469: test   al,al
    0x224246b: je     2242497
    0x224246d: mov    rax,QWORD PTR [rbx]
    0x2242470: xor    esi,esi
    0x2242472: mov    rdi,rbx
    0x2242475: call   QWORD PTR [rax+0xf8]
    0x224247b: mov    rdi,r14
    0x224247e: mov    esi,eax
    0x2242480: call   1f430f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::AtRow(int) const@plt>
    0x2242485: test   rax,rax
    0x2242488: je     2242460
    0x224248a: mov    rdi,r13
    0x224248d: mov    rsi,rax
    0x2242490: call   1f43710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::push_back(GameCore::Definition::Project_GreatPersonPoint const*)@plt>
    0x2242495: jmp    2242460
    0x2242497: mov    rdi,QWORD PTR [r15]
    0x224249a: mov    rsi,r13
    0x224249d: call   1f56520 <GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>&&)@plt>
    0x22424a2: mov    rax,QWORD PTR [rbx]
    0x22424a5: mov    rdi,rbx
    0x22424a8: call   QWORD PTR [rax+0x38]
    0x22424ab: mov    rdi,r13
    0x22424ae: call   1e252e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x22424b3: add    r15,0x8
    0x22424b7: cmp    r15,r12
    0x22424ba: jne    224242f
    0x22424c0: mov    rdi,rbx
    0x22424c3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22424c8: add    rsp,0x18
    0x22424cc: pop    rbx
    0x22424cd: pop    r12
    0x22424cf: pop    r13
    0x22424d1: pop    r14
    0x22424d3: pop    r15
    0x22424d5: pop    rbp
    0x22424d6: ret
    0x22424d7: jmp    22424dd
    0x22424d9: jmp    22424dd
    0x22424db: jmp    22424dd
    0x22424dd: mov    r14,rax
    0x22424e0: mov    rdi,rsp
    0x22424e3: call   1e252e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x22424e8: mov    rdi,rbx
    0x22424eb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22424f0: mov    rdi,r14
    0x22424f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22423d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> >
// XP2 pending 0x2242700
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> & referencedDefinitions) {
    /* XP2 assembly
    0x2242700: push   rbp
    0x2242701: push   r15
    0x2242703: push   r14
    0x2242705: push   r13
    0x2242707: push   r12
    0x2242709: push   rbx
    0x224270a: sub    rsp,0x18
    0x224270e: mov    r14,rdx
    0x2242711: mov    r12,rsi
    0x2242714: mov    rbx,rdi
    0x2242717: mov    rax,QWORD PTR [rbx]
    0x224271a: mov    r15,QWORD PTR [rax+0x18]
    0x224271e: call   1e46310 <GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x2242723: mov    edx,0xffffffff
    0x2242728: mov    rdi,rbx
    0x224272b: mov    rsi,rax
    0x224272e: call   r15
    0x2242731: mov    rbx,rax
    0x2242734: test   rbx,rbx
    0x2242737: je     22427f8
    0x224273d: mov    rdi,r12
    0x2242740: call   1fa7e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin()@plt>
    0x2242745: mov    r15,rax
    0x2242748: mov    rdi,r12
    0x224274b: call   1e4c280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end()@plt>
    0x2242750: mov    r12,rax
    0x2242753: cmp    r15,r12
    0x2242756: je     22427f0
    0x224275c: mov    r13,rsp
    0x224275f: mov    rdi,r13
    0x2242762: call   1e80580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::DefinitionReferenceCollection()@plt>
    0x2242767: mov    rax,QWORD PTR [rbx]
    0x224276a: mov    rbp,QWORD PTR [rax+0x68]
    0x224276e: mov    rdi,QWORD PTR [r15]
    0x2242771: call   1f79110 <GameCore::Definition::Project::GetDatabaseRowId() const@plt>
    0x2242776: mov    esi,0x1
    0x224277b: mov    rdi,rbx
    0x224277e: mov    edx,eax
    0x2242780: call   rbp
    0x2242782: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2242790: mov    rax,QWORD PTR [rbx]
    0x2242793: mov    rdi,rbx
    0x2242796: call   QWORD PTR [rax+0x20]
    0x2242799: test   al,al
    0x224279b: je     22427c7
    0x224279d: mov    rax,QWORD PTR [rbx]
    0x22427a0: xor    esi,esi
    0x22427a2: mov    rdi,rbx
    0x22427a5: call   QWORD PTR [rax+0xf8]
    0x22427ab: mov    rdi,r14
    0x22427ae: mov    esi,eax
    0x22427b0: call   1f29eb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::AtRow(int) const@plt>
    0x22427b5: test   rax,rax
    0x22427b8: je     2242790
    0x22427ba: mov    rdi,r13
    0x22427bd: mov    rsi,rax
    0x22427c0: call   1ec89d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::push_back(GameCore::Definition::ProjectPrereq const*)@plt>
    0x22427c5: jmp    2242790
    0x22427c7: mov    rdi,QWORD PTR [r15]
    0x22427ca: mov    rsi,r13
    0x22427cd: call   1e035a0 <GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>&&)@plt>
    0x22427d2: mov    rax,QWORD PTR [rbx]
    0x22427d5: mov    rdi,rbx
    0x22427d8: call   QWORD PTR [rax+0x38]
    0x22427db: mov    rdi,r13
    0x22427de: call   1ee2d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::~DefinitionReferenceCollection()@plt>
    0x22427e3: add    r15,0x8
    0x22427e7: cmp    r15,r12
    0x22427ea: jne    224275f
    0x22427f0: mov    rdi,rbx
    0x22427f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22427f8: add    rsp,0x18
    0x22427fc: pop    rbx
    0x22427fd: pop    r12
    0x22427ff: pop    r13
    0x2242801: pop    r14
    0x2242803: pop    r15
    0x2242805: pop    rbp
    0x2242806: ret
    0x2242807: jmp    224280d
    0x2242809: jmp    224280d
    0x224280b: jmp    224280d
    0x224280d: mov    r14,rax
    0x2242810: mov    rdi,rsp
    0x2242813: call   1ee2d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::~DefinitionReferenceCollection()@plt>
    0x2242818: mov    rdi,rbx
    0x224281b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242820: mov    rdi,r14
    0x2242823: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2242700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion> >
// XP2 pending 0x2242c30
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> & referencedDefinitions) {
    /* XP2 assembly
    0x2242c30: push   rbp
    0x2242c31: push   r15
    0x2242c33: push   r14
    0x2242c35: push   r13
    0x2242c37: push   r12
    0x2242c39: push   rbx
    0x2242c3a: sub    rsp,0x18
    0x2242c3e: mov    r14,rdx
    0x2242c41: mov    r12,rsi
    0x2242c44: mov    rbx,rdi
    0x2242c47: mov    rax,QWORD PTR [rbx]
    0x2242c4a: mov    r15,QWORD PTR [rax+0x18]
    0x2242c4e: call   1e88f90 <GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x2242c53: mov    edx,0xffffffff
    0x2242c58: mov    rdi,rbx
    0x2242c5b: mov    rsi,rax
    0x2242c5e: call   r15
    0x2242c61: mov    rbx,rax
    0x2242c64: test   rbx,rbx
    0x2242c67: je     2242d28
    0x2242c6d: mov    rdi,r12
    0x2242c70: call   1fa7e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin()@plt>
    0x2242c75: mov    r15,rax
    0x2242c78: mov    rdi,r12
    0x2242c7b: call   1e4c280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end()@plt>
    0x2242c80: mov    r12,rax
    0x2242c83: cmp    r15,r12
    0x2242c86: je     2242d20
    0x2242c8c: mov    r13,rsp
    0x2242c8f: mov    rdi,r13
    0x2242c92: call   1eb1a80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::DefinitionReferenceCollection()@plt>
    0x2242c97: mov    rax,QWORD PTR [rbx]
    0x2242c9a: mov    rbp,QWORD PTR [rax+0x68]
    0x2242c9e: mov    rdi,QWORD PTR [r15]
    0x2242ca1: call   1f79110 <GameCore::Definition::Project::GetDatabaseRowId() const@plt>
    0x2242ca6: mov    esi,0x1
    0x2242cab: mov    rdi,rbx
    0x2242cae: mov    edx,eax
    0x2242cb0: call   rbp
    0x2242cb2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2242cc0: mov    rax,QWORD PTR [rbx]
    0x2242cc3: mov    rdi,rbx
    0x2242cc6: call   QWORD PTR [rax+0x20]
    0x2242cc9: test   al,al
    0x2242ccb: je     2242cf7
    0x2242ccd: mov    rax,QWORD PTR [rbx]
    0x2242cd0: xor    esi,esi
    0x2242cd2: mov    rdi,rbx
    0x2242cd5: call   QWORD PTR [rax+0xf8]
    0x2242cdb: mov    rdi,r14
    0x2242cde: mov    esi,eax
    0x2242ce0: call   1f79d10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::AtRow(int) const@plt>
    0x2242ce5: test   rax,rax
    0x2242ce8: je     2242cc0
    0x2242cea: mov    rdi,r13
    0x2242ced: mov    rsi,rax
    0x2242cf0: call   1e460f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::push_back(GameCore::Definition::Project_YieldConversion const*)@plt>
    0x2242cf5: jmp    2242cc0
    0x2242cf7: mov    rdi,QWORD PTR [r15]
    0x2242cfa: mov    rsi,r13
    0x2242cfd: call   1f6a920 <GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>&&)@plt>
    0x2242d02: mov    rax,QWORD PTR [rbx]
    0x2242d05: mov    rdi,rbx
    0x2242d08: call   QWORD PTR [rax+0x38]
    0x2242d0b: mov    rdi,r13
    0x2242d0e: call   1f426a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::~DefinitionReferenceCollection()@plt>
    0x2242d13: add    r15,0x8
    0x2242d17: cmp    r15,r12
    0x2242d1a: jne    2242c8f
    0x2242d20: mov    rdi,rbx
    0x2242d23: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242d28: add    rsp,0x18
    0x2242d2c: pop    rbx
    0x2242d2d: pop    r12
    0x2242d2f: pop    r13
    0x2242d31: pop    r14
    0x2242d33: pop    r15
    0x2242d35: pop    rbp
    0x2242d36: ret
    0x2242d37: jmp    2242d3d
    0x2242d39: jmp    2242d3d
    0x2242d3b: jmp    2242d3d
    0x2242d3d: mov    r14,rax
    0x2242d40: mov    rdi,rsp
    0x2242d43: call   1f426a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::~DefinitionReferenceCollection()@plt>
    0x2242d48: mov    rdi,rbx
    0x2242d4b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242d50: mov    rdi,r14
    0x2242d53: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2242c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost> >
// XP2 pending 0x2243990
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> & referencedDefinitions) {
    /* XP2 assembly
    0x2243990: push   rbp
    0x2243991: push   r15
    0x2243993: push   r14
    0x2243995: push   r13
    0x2243997: push   r12
    0x2243999: push   rbx
    0x224399a: sub    rsp,0x18
    0x224399e: mov    r14,rdx
    0x22439a1: mov    r12,rsi
    0x22439a4: mov    rbx,rdi
    0x22439a7: mov    rax,QWORD PTR [rbx]
    0x22439aa: mov    r15,QWORD PTR [rax+0x18]
    0x22439ae: call   1e4cef0 <GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder::GetPropertySql()@plt>
    0x22439b3: mov    edx,0xffffffff
    0x22439b8: mov    rdi,rbx
    0x22439bb: mov    rsi,rax
    0x22439be: call   r15
    0x22439c1: mov    rbx,rax
    0x22439c4: test   rbx,rbx
    0x22439c7: je     2243a88
    0x22439cd: mov    rdi,r12
    0x22439d0: call   1f6be00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::begin()@plt>
    0x22439d5: mov    r15,rax
    0x22439d8: mov    rdi,r12
    0x22439db: call   1f5b440 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::end()@plt>
    0x22439e0: mov    r12,rax
    0x22439e3: cmp    r15,r12
    0x22439e6: je     2243a80
    0x22439ec: mov    r13,rsp
    0x22439ef: mov    rdi,r13
    0x22439f2: call   1e93fe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::DefinitionReferenceCollection()@plt>
    0x22439f7: mov    rax,QWORD PTR [rbx]
    0x22439fa: mov    rbp,QWORD PTR [rax+0x68]
    0x22439fe: mov    rdi,QWORD PTR [r15]
    0x2243a01: call   1e9bbf0 <GameCore::Definition::Project_XP2::GetDatabaseRowId() const@plt>
    0x2243a06: mov    esi,0x1
    0x2243a0b: mov    rdi,rbx
    0x2243a0e: mov    edx,eax
    0x2243a10: call   rbp
    0x2243a12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2243a20: mov    rax,QWORD PTR [rbx]
    0x2243a23: mov    rdi,rbx
    0x2243a26: call   QWORD PTR [rax+0x20]
    0x2243a29: test   al,al
    0x2243a2b: je     2243a57
    0x2243a2d: mov    rax,QWORD PTR [rbx]
    0x2243a30: xor    esi,esi
    0x2243a32: mov    rdi,rbx
    0x2243a35: call   QWORD PTR [rax+0xf8]
    0x2243a3b: mov    rdi,r14
    0x2243a3e: mov    esi,eax
    0x2243a40: call   1eb5870 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::AtRow(int) const@plt>
    0x2243a45: test   rax,rax
    0x2243a48: je     2243a20
    0x2243a4a: mov    rdi,r13
    0x2243a4d: mov    rsi,rax
    0x2243a50: call   1e0af40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::push_back(GameCore::Definition::Project_BuildingCost const*)@plt>
    0x2243a55: jmp    2243a20
    0x2243a57: mov    rdi,QWORD PTR [r15]
    0x2243a5a: mov    rsi,r13
    0x2243a5d: call   1eb8750 <GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>&&)@plt>
    0x2243a62: mov    rax,QWORD PTR [rbx]
    0x2243a65: mov    rdi,rbx
    0x2243a68: call   QWORD PTR [rax+0x38]
    0x2243a6b: mov    rdi,r13
    0x2243a6e: call   1e8c390 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::~DefinitionReferenceCollection()@plt>
    0x2243a73: add    r15,0x8
    0x2243a77: cmp    r15,r12
    0x2243a7a: jne    22439ef
    0x2243a80: mov    rdi,rbx
    0x2243a83: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2243a88: add    rsp,0x18
    0x2243a8c: pop    rbx
    0x2243a8d: pop    r12
    0x2243a8f: pop    r13
    0x2243a91: pop    r14
    0x2243a93: pop    r15
    0x2243a95: pop    rbp
    0x2243a96: ret
    0x2243a97: jmp    2243a9d
    0x2243a99: jmp    2243a9d
    0x2243a9b: jmp    2243a9d
    0x2243a9d: mov    r14,rax
    0x2243aa0: mov    rdi,rsp
    0x2243aa3: call   1e8c390 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::~DefinitionReferenceCollection()@plt>
    0x2243aa8: mov    rdi,rbx
    0x2243aab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2243ab0: mov    rdi,r14
    0x2243ab3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader> >
// XP2 pending 0x22444b0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & referencedDefinitions) {
    /* XP2 assembly
    0x22444b0: push   rbp
    0x22444b1: push   r15
    0x22444b3: push   r14
    0x22444b5: push   r13
    0x22444b7: push   r12
    0x22444b9: push   rbx
    0x22444ba: sub    rsp,0x18
    0x22444be: mov    r14,rdx
    0x22444c1: mov    r12,rsi
    0x22444c4: mov    rbx,rdi
    0x22444c7: mov    rax,QWORD PTR [rbx]
    0x22444ca: mov    r15,QWORD PTR [rax+0x18]
    0x22444ce: call   1f4ce30 <GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22444d3: mov    edx,0xffffffff
    0x22444d8: mov    rdi,rbx
    0x22444db: mov    rsi,rax
    0x22444de: call   r15
    0x22444e1: mov    rbx,rax
    0x22444e4: test   rbx,rbx
    0x22444e7: je     22445a8
    0x22444ed: mov    rdi,r12
    0x22444f0: call   1f83860 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::begin()@plt>
    0x22444f5: mov    r15,rax
    0x22444f8: mov    rdi,r12
    0x22444fb: call   1eb7850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::end()@plt>
    0x2244500: mov    r12,rax
    0x2244503: cmp    r15,r12
    0x2244506: je     22445a0
    0x224450c: mov    r13,rsp
    0x224450f: mov    rdi,r13
    0x2244512: call   1f16160 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>::DefinitionReferenceCollection()@plt>
    0x2244517: mov    rax,QWORD PTR [rbx]
    0x224451a: mov    rbp,QWORD PTR [rax+0x68]
    0x224451e: mov    rdi,QWORD PTR [r15]
    0x2244521: call   1f05dd0 <GameCore::Definition::RandomAgenda::GetDatabaseRowId() const@plt>
    0x2244526: mov    esi,0x1
    0x224452b: mov    rdi,rbx
    0x224452e: mov    edx,eax
    0x2244530: call   rbp
    0x2244532: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2244540: mov    rax,QWORD PTR [rbx]
    0x2244543: mov    rdi,rbx
    0x2244546: call   QWORD PTR [rax+0x20]
    0x2244549: test   al,al
    0x224454b: je     2244577
    0x224454d: mov    rax,QWORD PTR [rbx]
    0x2244550: xor    esi,esi
    0x2244552: mov    rdi,rbx
    0x2244555: call   QWORD PTR [rax+0xf8]
    0x224455b: mov    rdi,r14
    0x224455e: mov    esi,eax
    0x2244560: call   1f973c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::AtRow(int) const@plt>
    0x2244565: test   rax,rax
    0x2244568: je     2244540
    0x224456a: mov    rdi,r13
    0x224456d: mov    rsi,rax
    0x2244570: call   1e21730 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>::push_back(GameCore::Definition::Leader const*)@plt>
    0x2244575: jmp    2244540
    0x2244577: mov    rdi,QWORD PTR [r15]
    0x224457a: mov    rsi,r13
    0x224457d: call   1f1fdd0 <GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>&&)@plt>
    0x2244582: mov    rax,QWORD PTR [rbx]
    0x2244585: mov    rdi,rbx
    0x2244588: call   QWORD PTR [rax+0x38]
    0x224458b: mov    rdi,r13
    0x224458e: call   1e06f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>::~DefinitionReferenceCollection()@plt>
    0x2244593: add    r15,0x8
    0x2244597: cmp    r15,r12
    0x224459a: jne    224450f
    0x22445a0: mov    rdi,rbx
    0x22445a3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22445a8: add    rsp,0x18
    0x22445ac: pop    rbx
    0x22445ad: pop    r12
    0x22445af: pop    r13
    0x22445b1: pop    r14
    0x22445b3: pop    r15
    0x22445b5: pop    rbp
    0x22445b6: ret
    0x22445b7: jmp    22445bd
    0x22445b9: jmp    22445bd
    0x22445bb: jmp    22445bd
    0x22445bd: mov    r14,rax
    0x22445c0: mov    rdi,rsp
    0x22445c3: call   1e06f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>::~DefinitionReferenceCollection()@plt>
    0x22445c8: mov    rdi,rbx
    0x22445cb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22445d0: mov    rdi,r14
    0x22445d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22444b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> >
// XP2 pending 0x2244fd0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> & referencedDefinitions) {
    /* XP2 assembly
    0x2244fd0: push   rbp
    0x2244fd1: push   r15
    0x2244fd3: push   r14
    0x2244fd5: push   r13
    0x2244fd7: push   r12
    0x2244fd9: push   rbx
    0x2244fda: sub    rsp,0x18
    0x2244fde: mov    r14,rdx
    0x2244fe1: mov    r12,rsi
    0x2244fe4: mov    rbx,rdi
    0x2244fe7: mov    rax,QWORD PTR [rbx]
    0x2244fea: mov    r15,QWORD PTR [rax+0x18]
    0x2244fee: call   1e11390 <GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2244ff3: mov    edx,0xffffffff
    0x2244ff8: mov    rdi,rbx
    0x2244ffb: mov    rsi,rax
    0x2244ffe: call   r15
    0x2245001: mov    rbx,rax
    0x2245004: test   rbx,rbx
    0x2245007: je     22450c8
    0x224500d: mov    rdi,r12
    0x2245010: call   1e269d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::begin()@plt>
    0x2245015: mov    r15,rax
    0x2245018: mov    rdi,r12
    0x224501b: call   1e6b180 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::end()@plt>
    0x2245020: mov    r12,rax
    0x2245023: cmp    r15,r12
    0x2245026: je     22450c0
    0x224502c: mov    r13,rsp
    0x224502f: mov    rdi,r13
    0x2245032: call   1f32610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::DefinitionReferenceCollection()@plt>
    0x2245037: mov    rax,QWORD PTR [rbx]
    0x224503a: mov    rbp,QWORD PTR [rax+0x68]
    0x224503e: mov    rdi,QWORD PTR [r15]
    0x2245041: call   1e62a00 <GameCore::Definition::RandomAgenda_XP2::GetDatabaseRowId() const@plt>
    0x2245046: mov    esi,0x1
    0x224504b: mov    rdi,rbx
    0x224504e: mov    edx,eax
    0x2245050: call   rbp
    0x2245052: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2245060: mov    rax,QWORD PTR [rbx]
    0x2245063: mov    rdi,rbx
    0x2245066: call   QWORD PTR [rax+0x20]
    0x2245069: test   al,al
    0x224506b: je     2245097
    0x224506d: mov    rax,QWORD PTR [rbx]
    0x2245070: xor    esi,esi
    0x2245072: mov    rdi,rbx
    0x2245075: call   QWORD PTR [rax+0xf8]
    0x224507b: mov    rdi,r14
    0x224507e: mov    esi,eax
    0x2245080: call   1f99560 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::AtRow(int) const@plt>
    0x2245085: test   rax,rax
    0x2245088: je     2245060
    0x224508a: mov    rdi,r13
    0x224508d: mov    rsi,rax
    0x2245090: call   1e7a830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::push_back(GameCore::Definition::RandomAgenda const*)@plt>
    0x2245095: jmp    2245060
    0x2245097: mov    rdi,QWORD PTR [r15]
    0x224509a: mov    rsi,r13
    0x224509d: call   1e93c30 <GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda_XP2*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>&&)@plt>
    0x22450a2: mov    rax,QWORD PTR [rbx]
    0x22450a5: mov    rdi,rbx
    0x22450a8: call   QWORD PTR [rax+0x38]
    0x22450ab: mov    rdi,r13
    0x22450ae: call   1ef9460 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::~DefinitionReferenceCollection()@plt>
    0x22450b3: add    r15,0x8
    0x22450b7: cmp    r15,r12
    0x22450ba: jne    224502f
    0x22450c0: mov    rdi,rbx
    0x22450c3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22450c8: add    rsp,0x18
    0x22450cc: pop    rbx
    0x22450cd: pop    r12
    0x22450cf: pop    r13
    0x22450d1: pop    r14
    0x22450d3: pop    r15
    0x22450d5: pop    rbp
    0x22450d6: ret
    0x22450d7: jmp    22450dd
    0x22450d9: jmp    22450dd
    0x22450db: jmp    22450dd
    0x22450dd: mov    r14,rax
    0x22450e0: mov    rdi,rsp
    0x22450e3: call   1ef9460 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::~DefinitionReferenceCollection()@plt>
    0x22450e8: mov    rdi,rbx
    0x22450eb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22450f0: mov    rdi,r14
    0x22450f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244fd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventDamageCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage> >
// XP2 pending 0x2245410
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventDamageCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> & referencedDefinitions) {
    /* XP2 assembly
    0x2245410: push   rbp
    0x2245411: push   r15
    0x2245413: push   r14
    0x2245415: push   r13
    0x2245417: push   r12
    0x2245419: push   rbx
    0x224541a: sub    rsp,0x18
    0x224541e: mov    r14,rdx
    0x2245421: mov    r12,rsi
    0x2245424: mov    rbx,rdi
    0x2245427: mov    rax,QWORD PTR [rbx]
    0x224542a: mov    r15,QWORD PTR [rax+0x18]
    0x224542e: call   1e68af0 <GameCore::Definition::RandomEventDamageCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2245433: mov    edx,0xffffffff
    0x2245438: mov    rdi,rbx
    0x224543b: mov    rsi,rax
    0x224543e: call   r15
    0x2245441: mov    rbx,rax
    0x2245444: test   rbx,rbx
    0x2245447: je     2245508
    0x224544d: mov    rdi,r12
    0x2245450: call   1e89760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::begin()@plt>
    0x2245455: mov    r15,rax
    0x2245458: mov    rdi,r12
    0x224545b: call   1f5f0e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::end()@plt>
    0x2245460: mov    r12,rax
    0x2245463: cmp    r15,r12
    0x2245466: je     2245500
    0x224546c: mov    r13,rsp
    0x224546f: mov    rdi,r13
    0x2245472: call   1f0b9d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::DefinitionReferenceCollection()@plt>
    0x2245477: mov    rax,QWORD PTR [rbx]
    0x224547a: mov    rbp,QWORD PTR [rax+0x68]
    0x224547e: mov    rdi,QWORD PTR [r15]
    0x2245481: call   1f0e580 <GameCore::Definition::RandomEvent::GetDatabaseRowId() const@plt>
    0x2245486: mov    esi,0x1
    0x224548b: mov    rdi,rbx
    0x224548e: mov    edx,eax
    0x2245490: call   rbp
    0x2245492: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22454a0: mov    rax,QWORD PTR [rbx]
    0x22454a3: mov    rdi,rbx
    0x22454a6: call   QWORD PTR [rax+0x20]
    0x22454a9: test   al,al
    0x22454ab: je     22454d7
    0x22454ad: mov    rax,QWORD PTR [rbx]
    0x22454b0: xor    esi,esi
    0x22454b2: mov    rdi,rbx
    0x22454b5: call   QWORD PTR [rax+0xf8]
    0x22454bb: mov    rdi,r14
    0x22454be: mov    esi,eax
    0x22454c0: call   1ef8d30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::AtRow(int) const@plt>
    0x22454c5: test   rax,rax
    0x22454c8: je     22454a0
    0x22454ca: mov    rdi,r13
    0x22454cd: mov    rsi,rax
    0x22454d0: call   1e6c220 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::push_back(GameCore::Definition::RandomEvent_Damage const*)@plt>
    0x22454d5: jmp    22454a0
    0x22454d7: mov    rdi,QWORD PTR [r15]
    0x22454da: mov    rsi,r13
    0x22454dd: call   1eff760 <GameCore::Definition::RandomEventDamageCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>&&)@plt>
    0x22454e2: mov    rax,QWORD PTR [rbx]
    0x22454e5: mov    rdi,rbx
    0x22454e8: call   QWORD PTR [rax+0x38]
    0x22454eb: mov    rdi,r13
    0x22454ee: call   1e94610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::~DefinitionReferenceCollection()@plt>
    0x22454f3: add    r15,0x8
    0x22454f7: cmp    r15,r12
    0x22454fa: jne    224546f
    0x2245500: mov    rdi,rbx
    0x2245503: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2245508: add    rsp,0x18
    0x224550c: pop    rbx
    0x224550d: pop    r12
    0x224550f: pop    r13
    0x2245511: pop    r14
    0x2245513: pop    r15
    0x2245515: pop    rbp
    0x2245516: ret
    0x2245517: jmp    224551d
    0x2245519: jmp    224551d
    0x224551b: jmp    224551d
    0x224551d: mov    r14,rax
    0x2245520: mov    rdi,rsp
    0x2245523: call   1e94610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::~DefinitionReferenceCollection()@plt>
    0x2245528: mov    rdi,rbx
    0x224552b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2245530: mov    rdi,r14
    0x2245533: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2245410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency> >
// XP2 pending 0x2245540
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> & referencedDefinitions) {
    /* XP2 assembly
    0x2245540: push   rbp
    0x2245541: push   r15
    0x2245543: push   r14
    0x2245545: push   r13
    0x2245547: push   r12
    0x2245549: push   rbx
    0x224554a: sub    rsp,0x18
    0x224554e: mov    r14,rdx
    0x2245551: mov    r12,rsi
    0x2245554: mov    rbx,rdi
    0x2245557: mov    rax,QWORD PTR [rbx]
    0x224555a: mov    r15,QWORD PTR [rax+0x18]
    0x224555e: call   1f2e660 <GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2245563: mov    edx,0xffffffff
    0x2245568: mov    rdi,rbx
    0x224556b: mov    rsi,rax
    0x224556e: call   r15
    0x2245571: mov    rbx,rax
    0x2245574: test   rbx,rbx
    0x2245577: je     2245638
    0x224557d: mov    rdi,r12
    0x2245580: call   1e89760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::begin()@plt>
    0x2245585: mov    r15,rax
    0x2245588: mov    rdi,r12
    0x224558b: call   1f5f0e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::end()@plt>
    0x2245590: mov    r12,rax
    0x2245593: cmp    r15,r12
    0x2245596: je     2245630
    0x224559c: mov    r13,rsp
    0x224559f: mov    rdi,r13
    0x22455a2: call   1eafcd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::DefinitionReferenceCollection()@plt>
    0x22455a7: mov    rax,QWORD PTR [rbx]
    0x22455aa: mov    rbp,QWORD PTR [rax+0x68]
    0x22455ae: mov    rdi,QWORD PTR [r15]
    0x22455b1: call   1f0e580 <GameCore::Definition::RandomEvent::GetDatabaseRowId() const@plt>
    0x22455b6: mov    esi,0x1
    0x22455bb: mov    rdi,rbx
    0x22455be: mov    edx,eax
    0x22455c0: call   rbp
    0x22455c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22455d0: mov    rax,QWORD PTR [rbx]
    0x22455d3: mov    rdi,rbx
    0x22455d6: call   QWORD PTR [rax+0x20]
    0x22455d9: test   al,al
    0x22455db: je     2245607
    0x22455dd: mov    rax,QWORD PTR [rbx]
    0x22455e0: xor    esi,esi
    0x22455e2: mov    rdi,rbx
    0x22455e5: call   QWORD PTR [rax+0xf8]
    0x22455eb: mov    rdi,r14
    0x22455ee: mov    esi,eax
    0x22455f0: call   1e78880 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::AtRow(int) const@plt>
    0x22455f5: test   rax,rax
    0x22455f8: je     22455d0
    0x22455fa: mov    rdi,r13
    0x22455fd: mov    rsi,rax
    0x2245600: call   1e38280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::push_back(GameCore::Definition::RandomEvent_Frequency const*)@plt>
    0x2245605: jmp    22455d0
    0x2245607: mov    rdi,QWORD PTR [r15]
    0x224560a: mov    rsi,r13
    0x224560d: call   1e93bc0 <GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>&&)@plt>
    0x2245612: mov    rax,QWORD PTR [rbx]
    0x2245615: mov    rdi,rbx
    0x2245618: call   QWORD PTR [rax+0x38]
    0x224561b: mov    rdi,r13
    0x224561e: call   1e114c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::~DefinitionReferenceCollection()@plt>
    0x2245623: add    r15,0x8
    0x2245627: cmp    r15,r12
    0x224562a: jne    224559f
    0x2245630: mov    rdi,rbx
    0x2245633: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2245638: add    rsp,0x18
    0x224563c: pop    rbx
    0x224563d: pop    r12
    0x224563f: pop    r13
    0x2245641: pop    r14
    0x2245643: pop    r15
    0x2245645: pop    rbp
    0x2245646: ret
    0x2245647: jmp    224564d
    0x2245649: jmp    224564d
    0x224564b: jmp    224564d
    0x224564d: mov    r14,rax
    0x2245650: mov    rdi,rsp
    0x2245653: call   1e114c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::~DefinitionReferenceCollection()@plt>
    0x2245658: mov    rdi,rbx
    0x224565b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2245660: mov    rdi,r14
    0x2245663: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2245540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement> >
// XP2 pending 0x2245770
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> & referencedDefinitions) {
    /* XP2 assembly
    0x2245770: push   rbp
    0x2245771: push   r15
    0x2245773: push   r14
    0x2245775: push   r13
    0x2245777: push   r12
    0x2245779: push   rbx
    0x224577a: sub    rsp,0x18
    0x224577e: mov    r14,rdx
    0x2245781: mov    r12,rsi
    0x2245784: mov    rbx,rdi
    0x2245787: mov    rax,QWORD PTR [rbx]
    0x224578a: mov    r15,QWORD PTR [rax+0x18]
    0x224578e: call   1f787f0 <GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2245793: mov    edx,0xffffffff
    0x2245798: mov    rdi,rbx
    0x224579b: mov    rsi,rax
    0x224579e: call   r15
    0x22457a1: mov    rbx,rax
    0x22457a4: test   rbx,rbx
    0x22457a7: je     2245868
    0x22457ad: mov    rdi,r12
    0x22457b0: call   1e89760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::begin()@plt>
    0x22457b5: mov    r15,rax
    0x22457b8: mov    rdi,r12
    0x22457bb: call   1f5f0e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::end()@plt>
    0x22457c0: mov    r12,rax
    0x22457c3: cmp    r15,r12
    0x22457c6: je     2245860
    0x22457cc: mov    r13,rsp
    0x22457cf: mov    rdi,r13
    0x22457d2: call   1f9b7d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::DefinitionReferenceCollection()@plt>
    0x22457d7: mov    rax,QWORD PTR [rbx]
    0x22457da: mov    rbp,QWORD PTR [rax+0x68]
    0x22457de: mov    rdi,QWORD PTR [r15]
    0x22457e1: call   1f0e580 <GameCore::Definition::RandomEvent::GetDatabaseRowId() const@plt>
    0x22457e6: mov    esi,0x1
    0x22457eb: mov    rdi,rbx
    0x22457ee: mov    edx,eax
    0x22457f0: call   rbp
    0x22457f2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2245800: mov    rax,QWORD PTR [rbx]
    0x2245803: mov    rdi,rbx
    0x2245806: call   QWORD PTR [rax+0x20]
    0x2245809: test   al,al
    0x224580b: je     2245837
    0x224580d: mov    rax,QWORD PTR [rbx]
    0x2245810: xor    esi,esi
    0x2245812: mov    rdi,rbx
    0x2245815: call   QWORD PTR [rax+0xf8]
    0x224581b: mov    rdi,r14
    0x224581e: mov    esi,eax
    0x2245820: call   1f594b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::AtRow(int) const@plt>
    0x2245825: test   rax,rax
    0x2245828: je     2245800
    0x224582a: mov    rdi,r13
    0x224582d: mov    rsi,rax
    0x2245830: call   1effe80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::push_back(GameCore::Definition::RandomEvent_PillagedImprovement const*)@plt>
    0x2245835: jmp    2245800
    0x2245837: mov    rdi,QWORD PTR [r15]
    0x224583a: mov    rsi,r13
    0x224583d: call   1f1f350 <GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>&&)@plt>
    0x2245842: mov    rax,QWORD PTR [rbx]
    0x2245845: mov    rdi,rbx
    0x2245848: call   QWORD PTR [rax+0x38]
    0x224584b: mov    rdi,r13
    0x224584e: call   1f87b10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::~DefinitionReferenceCollection()@plt>
    0x2245853: add    r15,0x8
    0x2245857: cmp    r15,r12
    0x224585a: jne    22457cf
    0x2245860: mov    rdi,rbx
    0x2245863: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2245868: add    rsp,0x18
    0x224586c: pop    rbx
    0x224586d: pop    r12
    0x224586f: pop    r13
    0x2245871: pop    r14
    0x2245873: pop    r15
    0x2245875: pop    rbp
    0x2245876: ret
    0x2245877: jmp    224587d
    0x2245879: jmp    224587d
    0x224587b: jmp    224587d
    0x224587d: mov    r14,rax
    0x2245880: mov    rdi,rsp
    0x2245883: call   1f87b10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::~DefinitionReferenceCollection()@plt>
    0x2245888: mov    rdi,rbx
    0x224588b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2245890: mov    rdi,r14
    0x2245893: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2245770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain> >
// XP2 pending 0x22458a0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x22458a0: push   rbp
    0x22458a1: push   r15
    0x22458a3: push   r14
    0x22458a5: push   r13
    0x22458a7: push   r12
    0x22458a9: push   rbx
    0x22458aa: sub    rsp,0x18
    0x22458ae: mov    r14,rdx
    0x22458b1: mov    r12,rsi
    0x22458b4: mov    rbx,rdi
    0x22458b7: mov    rax,QWORD PTR [rbx]
    0x22458ba: mov    r15,QWORD PTR [rax+0x18]
    0x22458be: call   1e85260 <GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22458c3: mov    edx,0xffffffff
    0x22458c8: mov    rdi,rbx
    0x22458cb: mov    rsi,rax
    0x22458ce: call   r15
    0x22458d1: mov    rbx,rax
    0x22458d4: test   rbx,rbx
    0x22458d7: je     2245998
    0x22458dd: mov    rdi,r12
    0x22458e0: call   1e89760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::begin()@plt>
    0x22458e5: mov    r15,rax
    0x22458e8: mov    rdi,r12
    0x22458eb: call   1f5f0e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::end()@plt>
    0x22458f0: mov    r12,rax
    0x22458f3: cmp    r15,r12
    0x22458f6: je     2245990
    0x22458fc: mov    r13,rsp
    0x22458ff: mov    rdi,r13
    0x2245902: call   1e4ee20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::DefinitionReferenceCollection()@plt>
    0x2245907: mov    rax,QWORD PTR [rbx]
    0x224590a: mov    rbp,QWORD PTR [rax+0x68]
    0x224590e: mov    rdi,QWORD PTR [r15]
    0x2245911: call   1f0e580 <GameCore::Definition::RandomEvent::GetDatabaseRowId() const@plt>
    0x2245916: mov    esi,0x1
    0x224591b: mov    rdi,rbx
    0x224591e: mov    edx,eax
    0x2245920: call   rbp
    0x2245922: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2245930: mov    rax,QWORD PTR [rbx]
    0x2245933: mov    rdi,rbx
    0x2245936: call   QWORD PTR [rax+0x20]
    0x2245939: test   al,al
    0x224593b: je     2245967
    0x224593d: mov    rax,QWORD PTR [rbx]
    0x2245940: xor    esi,esi
    0x2245942: mov    rdi,rbx
    0x2245945: call   QWORD PTR [rax+0xf8]
    0x224594b: mov    rdi,r14
    0x224594e: mov    esi,eax
    0x2245950: call   1e5fd30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::AtRow(int) const@plt>
    0x2245955: test   rax,rax
    0x2245958: je     2245930
    0x224595a: mov    rdi,r13
    0x224595d: mov    rsi,rax
    0x2245960: call   1ea4520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::push_back(GameCore::Definition::RandomEvent_Terrain const*)@plt>
    0x2245965: jmp    2245930
    0x2245967: mov    rdi,QWORD PTR [r15]
    0x224596a: mov    rsi,r13
    0x224596d: call   1e11330 <GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>&&)@plt>
    0x2245972: mov    rax,QWORD PTR [rbx]
    0x2245975: mov    rdi,rbx
    0x2245978: call   QWORD PTR [rax+0x38]
    0x224597b: mov    rdi,r13
    0x224597e: call   1f138a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::~DefinitionReferenceCollection()@plt>
    0x2245983: add    r15,0x8
    0x2245987: cmp    r15,r12
    0x224598a: jne    22458ff
    0x2245990: mov    rdi,rbx
    0x2245993: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2245998: add    rsp,0x18
    0x224599c: pop    rbx
    0x224599d: pop    r12
    0x224599f: pop    r13
    0x22459a1: pop    r14
    0x22459a3: pop    r15
    0x22459a5: pop    rbp
    0x22459a6: ret
    0x22459a7: jmp    22459ad
    0x22459a9: jmp    22459ad
    0x22459ab: jmp    22459ad
    0x22459ad: mov    r14,rax
    0x22459b0: mov    rdi,rsp
    0x22459b3: call   1f138a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::~DefinitionReferenceCollection()@plt>
    0x22459b8: mov    rdi,rbx
    0x22459bb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22459c0: mov    rdi,r14
    0x22459c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22458a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield> >
// XP2 pending 0x22459d0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x22459d0: push   rbp
    0x22459d1: push   r15
    0x22459d3: push   r14
    0x22459d5: push   r13
    0x22459d7: push   r12
    0x22459d9: push   rbx
    0x22459da: sub    rsp,0x18
    0x22459de: mov    r14,rdx
    0x22459e1: mov    r12,rsi
    0x22459e4: mov    rbx,rdi
    0x22459e7: mov    rax,QWORD PTR [rbx]
    0x22459ea: mov    r15,QWORD PTR [rax+0x18]
    0x22459ee: call   1f1f6b0 <GameCore::Definition::RandomEventYieldCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22459f3: mov    edx,0xffffffff
    0x22459f8: mov    rdi,rbx
    0x22459fb: mov    rsi,rax
    0x22459fe: call   r15
    0x2245a01: mov    rbx,rax
    0x2245a04: test   rbx,rbx
    0x2245a07: je     2245ac8
    0x2245a0d: mov    rdi,r12
    0x2245a10: call   1e89760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::begin()@plt>
    0x2245a15: mov    r15,rax
    0x2245a18: mov    rdi,r12
    0x2245a1b: call   1f5f0e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::end()@plt>
    0x2245a20: mov    r12,rax
    0x2245a23: cmp    r15,r12
    0x2245a26: je     2245ac0
    0x2245a2c: mov    r13,rsp
    0x2245a2f: mov    rdi,r13
    0x2245a32: call   1e58120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::DefinitionReferenceCollection()@plt>
    0x2245a37: mov    rax,QWORD PTR [rbx]
    0x2245a3a: mov    rbp,QWORD PTR [rax+0x68]
    0x2245a3e: mov    rdi,QWORD PTR [r15]
    0x2245a41: call   1f0e580 <GameCore::Definition::RandomEvent::GetDatabaseRowId() const@plt>
    0x2245a46: mov    esi,0x1
    0x2245a4b: mov    rdi,rbx
    0x2245a4e: mov    edx,eax
    0x2245a50: call   rbp
    0x2245a52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2245a60: mov    rax,QWORD PTR [rbx]
    0x2245a63: mov    rdi,rbx
    0x2245a66: call   QWORD PTR [rax+0x20]
    0x2245a69: test   al,al
    0x2245a6b: je     2245a97
    0x2245a6d: mov    rax,QWORD PTR [rbx]
    0x2245a70: xor    esi,esi
    0x2245a72: mov    rdi,rbx
    0x2245a75: call   QWORD PTR [rax+0xf8]
    0x2245a7b: mov    rdi,r14
    0x2245a7e: mov    esi,eax
    0x2245a80: call   1e55100 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::AtRow(int) const@plt>
    0x2245a85: test   rax,rax
    0x2245a88: je     2245a60
    0x2245a8a: mov    rdi,r13
    0x2245a8d: mov    rsi,rax
    0x2245a90: call   1eaa690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::push_back(GameCore::Definition::RandomEvent_Yield const*)@plt>
    0x2245a95: jmp    2245a60
    0x2245a97: mov    rdi,QWORD PTR [r15]
    0x2245a9a: mov    rsi,r13
    0x2245a9d: call   1e31dd0 <GameCore::Definition::RandomEventYieldCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>&&)@plt>
    0x2245aa2: mov    rax,QWORD PTR [rbx]
    0x2245aa5: mov    rdi,rbx
    0x2245aa8: call   QWORD PTR [rax+0x38]
    0x2245aab: mov    rdi,r13
    0x2245aae: call   1f8fbc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::~DefinitionReferenceCollection()@plt>
    0x2245ab3: add    r15,0x8
    0x2245ab7: cmp    r15,r12
    0x2245aba: jne    2245a2f
    0x2245ac0: mov    rdi,rbx
    0x2245ac3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2245ac8: add    rsp,0x18
    0x2245acc: pop    rbx
    0x2245acd: pop    r12
    0x2245acf: pop    r13
    0x2245ad1: pop    r14
    0x2245ad3: pop    r15
    0x2245ad5: pop    rbp
    0x2245ad6: ret
    0x2245ad7: jmp    2245add
    0x2245ad9: jmp    2245add
    0x2245adb: jmp    2245add
    0x2245add: mov    r14,rax
    0x2245ae0: mov    rdi,rsp
    0x2245ae3: call   1f8fbc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::~DefinitionReferenceCollection()@plt>
    0x2245ae8: mov    rdi,rbx
    0x2245aeb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2245af0: mov    rdi,r14
    0x2245af3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22459d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResolutionEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect> >
// XP2 pending 0x226b340
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResolutionEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> & referencedDefinitions) {
    /* XP2 assembly
    0x226b340: push   rbp
    0x226b341: push   r15
    0x226b343: push   r14
    0x226b345: push   r13
    0x226b347: push   r12
    0x226b349: push   rbx
    0x226b34a: sub    rsp,0x18
    0x226b34e: mov    r14,rdx
    0x226b351: mov    r12,rsi
    0x226b354: mov    rbx,rdi
    0x226b357: mov    rax,QWORD PTR [rbx]
    0x226b35a: mov    r15,QWORD PTR [rax+0x18]
    0x226b35e: call   1f26460 <GameCore::Definition::ResolutionEffectsPropertyBuilder::GetPropertySql()@plt>
    0x226b363: mov    edx,0xffffffff
    0x226b368: mov    rdi,rbx
    0x226b36b: mov    rsi,rax
    0x226b36e: call   r15
    0x226b371: mov    rbx,rax
    0x226b374: test   rbx,rbx
    0x226b377: je     226b438
    0x226b37d: mov    rdi,r12
    0x226b380: call   1f6c2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::begin()@plt>
    0x226b385: mov    r15,rax
    0x226b388: mov    rdi,r12
    0x226b38b: call   1ed8e10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::end()@plt>
    0x226b390: mov    r12,rax
    0x226b393: cmp    r15,r12
    0x226b396: je     226b430
    0x226b39c: mov    r13,rsp
    0x226b39f: mov    rdi,r13
    0x226b3a2: call   1eb6ae0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::DefinitionReferenceCollection()@plt>
    0x226b3a7: mov    rax,QWORD PTR [rbx]
    0x226b3aa: mov    rbp,QWORD PTR [rax+0x68]
    0x226b3ae: mov    rdi,QWORD PTR [r15]
    0x226b3b1: call   1ebe5e0 <GameCore::Definition::Resolution::GetDatabaseRowId() const@plt>
    0x226b3b6: mov    esi,0x1
    0x226b3bb: mov    rdi,rbx
    0x226b3be: mov    edx,eax
    0x226b3c0: call   rbp
    0x226b3c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226b3d0: mov    rax,QWORD PTR [rbx]
    0x226b3d3: mov    rdi,rbx
    0x226b3d6: call   QWORD PTR [rax+0x20]
    0x226b3d9: test   al,al
    0x226b3db: je     226b407
    0x226b3dd: mov    rax,QWORD PTR [rbx]
    0x226b3e0: xor    esi,esi
    0x226b3e2: mov    rdi,rbx
    0x226b3e5: call   QWORD PTR [rax+0xf8]
    0x226b3eb: mov    rdi,r14
    0x226b3ee: mov    esi,eax
    0x226b3f0: call   1f60870 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::AtRow(int) const@plt>
    0x226b3f5: test   rax,rax
    0x226b3f8: je     226b3d0
    0x226b3fa: mov    rdi,r13
    0x226b3fd: mov    rsi,rax
    0x226b400: call   1f2a6a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::push_back(GameCore::Definition::ResolutionEffect const*)@plt>
    0x226b405: jmp    226b3d0
    0x226b407: mov    rdi,QWORD PTR [r15]
    0x226b40a: mov    rsi,r13
    0x226b40d: call   1f21b90 <GameCore::Definition::ResolutionEffectsPropertyBuilder::AssignProperty(GameCore::Definition::Resolution*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>&&)@plt>
    0x226b412: mov    rax,QWORD PTR [rbx]
    0x226b415: mov    rdi,rbx
    0x226b418: call   QWORD PTR [rax+0x38]
    0x226b41b: mov    rdi,r13
    0x226b41e: call   1e262b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::~DefinitionReferenceCollection()@plt>
    0x226b423: add    r15,0x8
    0x226b427: cmp    r15,r12
    0x226b42a: jne    226b39f
    0x226b430: mov    rdi,rbx
    0x226b433: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226b438: add    rsp,0x18
    0x226b43c: pop    rbx
    0x226b43d: pop    r12
    0x226b43f: pop    r13
    0x226b441: pop    r14
    0x226b443: pop    r15
    0x226b445: pop    rbp
    0x226b446: ret
    0x226b447: jmp    226b44d
    0x226b449: jmp    226b44d
    0x226b44b: jmp    226b44d
    0x226b44d: mov    r14,rax
    0x226b450: mov    rdi,rsp
    0x226b453: call   1e262b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::~DefinitionReferenceCollection()@plt>
    0x226b458: mov    rdi,rbx
    0x226b45b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226b460: mov    rdi,r14
    0x226b463: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226b340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceHarvestsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest> >
// XP2 pending 0x226b6e0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceHarvestsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> & referencedDefinitions) {
    /* XP2 assembly
    0x226b6e0: push   rbp
    0x226b6e1: push   r15
    0x226b6e3: push   r14
    0x226b6e5: push   r13
    0x226b6e7: push   r12
    0x226b6e9: push   rbx
    0x226b6ea: sub    rsp,0x18
    0x226b6ee: mov    r14,rdx
    0x226b6f1: mov    r12,rsi
    0x226b6f4: mov    rbx,rdi
    0x226b6f7: mov    rax,QWORD PTR [rbx]
    0x226b6fa: mov    r15,QWORD PTR [rax+0x18]
    0x226b6fe: call   1e30530 <GameCore::Definition::ResourceHarvestsPropertyBuilder::GetPropertySql()@plt>
    0x226b703: mov    edx,0xffffffff
    0x226b708: mov    rdi,rbx
    0x226b70b: mov    rsi,rax
    0x226b70e: call   r15
    0x226b711: mov    rbx,rax
    0x226b714: test   rbx,rbx
    0x226b717: je     226b7d8
    0x226b71d: mov    rdi,r12
    0x226b720: call   1fad780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin()@plt>
    0x226b725: mov    r15,rax
    0x226b728: mov    rdi,r12
    0x226b72b: call   1e62eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end()@plt>
    0x226b730: mov    r12,rax
    0x226b733: cmp    r15,r12
    0x226b736: je     226b7d0
    0x226b73c: mov    r13,rsp
    0x226b73f: mov    rdi,r13
    0x226b742: call   1f5b160 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::DefinitionReferenceCollection()@plt>
    0x226b747: mov    rax,QWORD PTR [rbx]
    0x226b74a: mov    rbp,QWORD PTR [rax+0x68]
    0x226b74e: mov    rdi,QWORD PTR [r15]
    0x226b751: call   1f23530 <GameCore::Definition::Resource::GetDatabaseRowId() const@plt>
    0x226b756: mov    esi,0x1
    0x226b75b: mov    rdi,rbx
    0x226b75e: mov    edx,eax
    0x226b760: call   rbp
    0x226b762: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226b770: mov    rax,QWORD PTR [rbx]
    0x226b773: mov    rdi,rbx
    0x226b776: call   QWORD PTR [rax+0x20]
    0x226b779: test   al,al
    0x226b77b: je     226b7a7
    0x226b77d: mov    rax,QWORD PTR [rbx]
    0x226b780: xor    esi,esi
    0x226b782: mov    rdi,rbx
    0x226b785: call   QWORD PTR [rax+0xf8]
    0x226b78b: mov    rdi,r14
    0x226b78e: mov    esi,eax
    0x226b790: call   1e4be90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::AtRow(int) const@plt>
    0x226b795: test   rax,rax
    0x226b798: je     226b770
    0x226b79a: mov    rdi,r13
    0x226b79d: mov    rsi,rax
    0x226b7a0: call   1f9b3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::push_back(GameCore::Definition::Resource_Harvest const*)@plt>
    0x226b7a5: jmp    226b770
    0x226b7a7: mov    rdi,QWORD PTR [r15]
    0x226b7aa: mov    rsi,r13
    0x226b7ad: call   1e8d5d0 <GameCore::Definition::ResourceHarvestsPropertyBuilder::AssignProperty(GameCore::Definition::Resource*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>&&)@plt>
    0x226b7b2: mov    rax,QWORD PTR [rbx]
    0x226b7b5: mov    rdi,rbx
    0x226b7b8: call   QWORD PTR [rax+0x38]
    0x226b7bb: mov    rdi,r13
    0x226b7be: call   1e83c90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::~DefinitionReferenceCollection()@plt>
    0x226b7c3: add    r15,0x8
    0x226b7c7: cmp    r15,r12
    0x226b7ca: jne    226b73f
    0x226b7d0: mov    rdi,rbx
    0x226b7d3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226b7d8: add    rsp,0x18
    0x226b7dc: pop    rbx
    0x226b7dd: pop    r12
    0x226b7df: pop    r13
    0x226b7e1: pop    r14
    0x226b7e3: pop    r15
    0x226b7e5: pop    rbp
    0x226b7e6: ret
    0x226b7e7: jmp    226b7ed
    0x226b7e9: jmp    226b7ed
    0x226b7eb: jmp    226b7ed
    0x226b7ed: mov    r14,rax
    0x226b7f0: mov    rdi,rsp
    0x226b7f3: call   1e83c90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::~DefinitionReferenceCollection()@plt>
    0x226b7f8: mov    rdi,rbx
    0x226b7fb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226b800: mov    rdi,r14
    0x226b803: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226b6e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >
// XP2 pending 0x226b810
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> & referencedDefinitions) {
    /* XP2 assembly
    0x226b810: push   rbp
    0x226b811: push   r15
    0x226b813: push   r14
    0x226b815: push   r13
    0x226b817: push   r12
    0x226b819: push   rbx
    0x226b81a: sub    rsp,0x18
    0x226b81e: mov    r14,rdx
    0x226b821: mov    r12,rsi
    0x226b824: mov    rbx,rdi
    0x226b827: mov    rax,QWORD PTR [rbx]
    0x226b82a: mov    r15,QWORD PTR [rax+0x18]
    0x226b82e: call   1f049e0 <GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder::GetPropertySql()@plt>
    0x226b833: mov    edx,0xffffffff
    0x226b838: mov    rdi,rbx
    0x226b83b: mov    rsi,rax
    0x226b83e: call   r15
    0x226b841: mov    rbx,rax
    0x226b844: test   rbx,rbx
    0x226b847: je     226b908
    0x226b84d: mov    rdi,r12
    0x226b850: call   1fad780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin()@plt>
    0x226b855: mov    r15,rax
    0x226b858: mov    rdi,r12
    0x226b85b: call   1e62eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end()@plt>
    0x226b860: mov    r12,rax
    0x226b863: cmp    r15,r12
    0x226b866: je     226b900
    0x226b86c: mov    r13,rsp
    0x226b86f: mov    rdi,r13
    0x226b872: call   1f35970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::DefinitionReferenceCollection()@plt>
    0x226b877: mov    rax,QWORD PTR [rbx]
    0x226b87a: mov    rbp,QWORD PTR [rax+0x68]
    0x226b87e: mov    rdi,QWORD PTR [r15]
    0x226b881: call   1f23530 <GameCore::Definition::Resource::GetDatabaseRowId() const@plt>
    0x226b886: mov    esi,0x1
    0x226b88b: mov    rdi,rbx
    0x226b88e: mov    edx,eax
    0x226b890: call   rbp
    0x226b892: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226b8a0: mov    rax,QWORD PTR [rbx]
    0x226b8a3: mov    rdi,rbx
    0x226b8a6: call   QWORD PTR [rax+0x20]
    0x226b8a9: test   al,al
    0x226b8ab: je     226b8d7
    0x226b8ad: mov    rax,QWORD PTR [rbx]
    0x226b8b0: xor    esi,esi
    0x226b8b2: mov    rdi,rbx
    0x226b8b5: call   QWORD PTR [rax+0xf8]
    0x226b8bb: mov    rdi,r14
    0x226b8be: mov    esi,eax
    0x226b8c0: call   1e379f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::AtRow(int) const@plt>
    0x226b8c5: test   rax,rax
    0x226b8c8: je     226b8a0
    0x226b8ca: mov    rdi,r13
    0x226b8cd: mov    rsi,rax
    0x226b8d0: call   1f75950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::push_back(GameCore::Definition::Improvement_ValidAdjacentResource const*)@plt>
    0x226b8d5: jmp    226b8a0
    0x226b8d7: mov    rdi,QWORD PTR [r15]
    0x226b8da: mov    rsi,r13
    0x226b8dd: call   1e15c60 <GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&&)@plt>
    0x226b8e2: mov    rax,QWORD PTR [rbx]
    0x226b8e5: mov    rdi,rbx
    0x226b8e8: call   QWORD PTR [rax+0x38]
    0x226b8eb: mov    rdi,r13
    0x226b8ee: call   1e3a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::~DefinitionReferenceCollection()@plt>
    0x226b8f3: add    r15,0x8
    0x226b8f7: cmp    r15,r12
    0x226b8fa: jne    226b86f
    0x226b900: mov    rdi,rbx
    0x226b903: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226b908: add    rsp,0x18
    0x226b90c: pop    rbx
    0x226b90d: pop    r12
    0x226b90f: pop    r13
    0x226b911: pop    r14
    0x226b913: pop    r15
    0x226b915: pop    rbp
    0x226b916: ret
    0x226b917: jmp    226b91d
    0x226b919: jmp    226b91d
    0x226b91b: jmp    226b91d
    0x226b91d: mov    r14,rax
    0x226b920: mov    rdi,rsp
    0x226b923: call   1e3a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::~DefinitionReferenceCollection()@plt>
    0x226b928: mov    rdi,rbx
    0x226b92b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226b930: mov    rdi,r14
    0x226b933: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226b810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> >
// XP2 pending 0x226b940
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> & referencedDefinitions) {
    /* XP2 assembly
    0x226b940: push   rbp
    0x226b941: push   r15
    0x226b943: push   r14
    0x226b945: push   r13
    0x226b947: push   r12
    0x226b949: push   rbx
    0x226b94a: sub    rsp,0x18
    0x226b94e: mov    r14,rdx
    0x226b951: mov    r12,rsi
    0x226b954: mov    rbx,rdi
    0x226b957: mov    rax,QWORD PTR [rbx]
    0x226b95a: mov    r15,QWORD PTR [rax+0x18]
    0x226b95e: call   1e29190 <GameCore::Definition::ResourceImprovementCollectionPropertyBuilder::GetPropertySql()@plt>
    0x226b963: mov    edx,0xffffffff
    0x226b968: mov    rdi,rbx
    0x226b96b: mov    rsi,rax
    0x226b96e: call   r15
    0x226b971: mov    rbx,rax
    0x226b974: test   rbx,rbx
    0x226b977: je     226ba38
    0x226b97d: mov    rdi,r12
    0x226b980: call   1fad780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin()@plt>
    0x226b985: mov    r15,rax
    0x226b988: mov    rdi,r12
    0x226b98b: call   1e62eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end()@plt>
    0x226b990: mov    r12,rax
    0x226b993: cmp    r15,r12
    0x226b996: je     226ba30
    0x226b99c: mov    r13,rsp
    0x226b99f: mov    rdi,r13
    0x226b9a2: call   1f3e900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::DefinitionReferenceCollection()@plt>
    0x226b9a7: mov    rax,QWORD PTR [rbx]
    0x226b9aa: mov    rbp,QWORD PTR [rax+0x68]
    0x226b9ae: mov    rdi,QWORD PTR [r15]
    0x226b9b1: call   1f23530 <GameCore::Definition::Resource::GetDatabaseRowId() const@plt>
    0x226b9b6: mov    esi,0x1
    0x226b9bb: mov    rdi,rbx
    0x226b9be: mov    edx,eax
    0x226b9c0: call   rbp
    0x226b9c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226b9d0: mov    rax,QWORD PTR [rbx]
    0x226b9d3: mov    rdi,rbx
    0x226b9d6: call   QWORD PTR [rax+0x20]
    0x226b9d9: test   al,al
    0x226b9db: je     226ba07
    0x226b9dd: mov    rax,QWORD PTR [rbx]
    0x226b9e0: xor    esi,esi
    0x226b9e2: mov    rdi,rbx
    0x226b9e5: call   QWORD PTR [rax+0xf8]
    0x226b9eb: mov    rdi,r14
    0x226b9ee: mov    esi,eax
    0x226b9f0: call   1e22c20 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::AtRow(int) const@plt>
    0x226b9f5: test   rax,rax
    0x226b9f8: je     226b9d0
    0x226b9fa: mov    rdi,r13
    0x226b9fd: mov    rsi,rax
    0x226ba00: call   1f20280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::push_back(GameCore::Definition::Improvement_ValidResource const*)@plt>
    0x226ba05: jmp    226b9d0
    0x226ba07: mov    rdi,QWORD PTR [r15]
    0x226ba0a: mov    rsi,r13
    0x226ba0d: call   1dfe430 <GameCore::Definition::ResourceImprovementCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>&&)@plt>
    0x226ba12: mov    rax,QWORD PTR [rbx]
    0x226ba15: mov    rdi,rbx
    0x226ba18: call   QWORD PTR [rax+0x38]
    0x226ba1b: mov    rdi,r13
    0x226ba1e: call   1e18170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::~DefinitionReferenceCollection()@plt>
    0x226ba23: add    r15,0x8
    0x226ba27: cmp    r15,r12
    0x226ba2a: jne    226b99f
    0x226ba30: mov    rdi,rbx
    0x226ba33: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226ba38: add    rsp,0x18
    0x226ba3c: pop    rbx
    0x226ba3d: pop    r12
    0x226ba3f: pop    r13
    0x226ba41: pop    r14
    0x226ba43: pop    r15
    0x226ba45: pop    rbp
    0x226ba46: ret
    0x226ba47: jmp    226ba4d
    0x226ba49: jmp    226ba4d
    0x226ba4b: jmp    226ba4d
    0x226ba4d: mov    r14,rax
    0x226ba50: mov    rdi,rsp
    0x226ba53: call   1e18170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::~DefinitionReferenceCollection()@plt>
    0x226ba58: mov    rdi,rbx
    0x226ba5b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226ba60: mov    rdi,r14
    0x226ba63: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226b940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceResourceProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> >
// XP2 pending 0x226bc70
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceResourceProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & referencedDefinitions) {
    /* XP2 assembly
    0x226bc70: push   rbp
    0x226bc71: push   r15
    0x226bc73: push   r14
    0x226bc75: push   r13
    0x226bc77: push   r12
    0x226bc79: push   rbx
    0x226bc7a: sub    rsp,0x18
    0x226bc7e: mov    r14,rdx
    0x226bc81: mov    r12,rsi
    0x226bc84: mov    rbx,rdi
    0x226bc87: mov    rax,QWORD PTR [rbx]
    0x226bc8a: mov    r15,QWORD PTR [rax+0x18]
    0x226bc8e: call   1f853d0 <GameCore::Definition::ResourceResourceProjectCollectionPropertyBuilder::GetPropertySql()@plt>
    0x226bc93: mov    edx,0xffffffff
    0x226bc98: mov    rdi,rbx
    0x226bc9b: mov    rsi,rax
    0x226bc9e: call   r15
    0x226bca1: mov    rbx,rax
    0x226bca4: test   rbx,rbx
    0x226bca7: je     226bd68
    0x226bcad: mov    rdi,r12
    0x226bcb0: call   1fad780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin()@plt>
    0x226bcb5: mov    r15,rax
    0x226bcb8: mov    rdi,r12
    0x226bcbb: call   1e62eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end()@plt>
    0x226bcc0: mov    r12,rax
    0x226bcc3: cmp    r15,r12
    0x226bcc6: je     226bd60
    0x226bccc: mov    r13,rsp
    0x226bccf: mov    rdi,r13
    0x226bcd2: call   1f35480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::DefinitionReferenceCollection()@plt>
    0x226bcd7: mov    rax,QWORD PTR [rbx]
    0x226bcda: mov    rbp,QWORD PTR [rax+0x68]
    0x226bcde: mov    rdi,QWORD PTR [r15]
    0x226bce1: call   1f23530 <GameCore::Definition::Resource::GetDatabaseRowId() const@plt>
    0x226bce6: mov    esi,0x1
    0x226bceb: mov    rdi,rbx
    0x226bcee: mov    edx,eax
    0x226bcf0: call   rbp
    0x226bcf2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226bd00: mov    rax,QWORD PTR [rbx]
    0x226bd03: mov    rdi,rbx
    0x226bd06: call   QWORD PTR [rax+0x20]
    0x226bd09: test   al,al
    0x226bd0b: je     226bd37
    0x226bd0d: mov    rax,QWORD PTR [rbx]
    0x226bd10: xor    esi,esi
    0x226bd12: mov    rdi,rbx
    0x226bd15: call   QWORD PTR [rax+0xf8]
    0x226bd1b: mov    rdi,r14
    0x226bd1e: mov    esi,eax
    0x226bd20: call   1f54170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::AtRow(int) const@plt>
    0x226bd25: test   rax,rax
    0x226bd28: je     226bd00
    0x226bd2a: mov    rdi,r13
    0x226bd2d: mov    rsi,rax
    0x226bd30: call   1eb8390 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::push_back(GameCore::Definition::Project const*)@plt>
    0x226bd35: jmp    226bd00
    0x226bd37: mov    rdi,QWORD PTR [r15]
    0x226bd3a: mov    rsi,r13
    0x226bd3d: call   1ed0230 <GameCore::Definition::ResourceResourceProjectCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>&&)@plt>
    0x226bd42: mov    rax,QWORD PTR [rbx]
    0x226bd45: mov    rdi,rbx
    0x226bd48: call   QWORD PTR [rax+0x38]
    0x226bd4b: mov    rdi,r13
    0x226bd4e: call   1e58300 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::~DefinitionReferenceCollection()@plt>
    0x226bd53: add    r15,0x8
    0x226bd57: cmp    r15,r12
    0x226bd5a: jne    226bccf
    0x226bd60: mov    rdi,rbx
    0x226bd63: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226bd68: add    rsp,0x18
    0x226bd6c: pop    rbx
    0x226bd6d: pop    r12
    0x226bd6f: pop    r13
    0x226bd71: pop    r14
    0x226bd73: pop    r15
    0x226bd75: pop    rbp
    0x226bd76: ret
    0x226bd77: jmp    226bd7d
    0x226bd79: jmp    226bd7d
    0x226bd7b: jmp    226bd7d
    0x226bd7d: mov    r14,rax
    0x226bd80: mov    rdi,rsp
    0x226bd83: call   1e58300 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::~DefinitionReferenceCollection()@plt>
    0x226bd88: mov    rdi,rbx
    0x226bd8b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226bd90: mov    rdi,r14
    0x226bd93: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226bc70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> >
// XP2 pending 0x226bda0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> & referencedDefinitions) {
    /* XP2 assembly
    0x226bda0: push   rbp
    0x226bda1: push   r15
    0x226bda3: push   r14
    0x226bda5: push   r13
    0x226bda7: push   r12
    0x226bda9: push   rbx
    0x226bdaa: sub    rsp,0x18
    0x226bdae: mov    r14,rdx
    0x226bdb1: mov    r12,rsi
    0x226bdb4: mov    rbx,rdi
    0x226bdb7: mov    rax,QWORD PTR [rbx]
    0x226bdba: mov    r15,QWORD PTR [rax+0x18]
    0x226bdbe: call   1f651c0 <GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder::GetPropertySql()@plt>
    0x226bdc3: mov    edx,0xffffffff
    0x226bdc8: mov    rdi,rbx
    0x226bdcb: mov    rsi,rax
    0x226bdce: call   r15
    0x226bdd1: mov    rbx,rax
    0x226bdd4: test   rbx,rbx
    0x226bdd7: je     226be98
    0x226bddd: mov    rdi,r12
    0x226bde0: call   1fad780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin()@plt>
    0x226bde5: mov    r15,rax
    0x226bde8: mov    rdi,r12
    0x226bdeb: call   1e62eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end()@plt>
    0x226bdf0: mov    r12,rax
    0x226bdf3: cmp    r15,r12
    0x226bdf6: je     226be90
    0x226bdfc: mov    r13,rsp
    0x226bdff: mov    rdi,r13
    0x226be02: call   1e49f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::DefinitionReferenceCollection()@plt>
    0x226be07: mov    rax,QWORD PTR [rbx]
    0x226be0a: mov    rbp,QWORD PTR [rax+0x68]
    0x226be0e: mov    rdi,QWORD PTR [r15]
    0x226be11: call   1f23530 <GameCore::Definition::Resource::GetDatabaseRowId() const@plt>
    0x226be16: mov    esi,0x1
    0x226be1b: mov    rdi,rbx
    0x226be1e: mov    edx,eax
    0x226be20: call   rbp
    0x226be22: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226be30: mov    rax,QWORD PTR [rbx]
    0x226be33: mov    rdi,rbx
    0x226be36: call   QWORD PTR [rax+0x20]
    0x226be39: test   al,al
    0x226be3b: je     226be67
    0x226be3d: mov    rax,QWORD PTR [rbx]
    0x226be40: xor    esi,esi
    0x226be42: mov    rdi,rbx
    0x226be45: call   QWORD PTR [rax+0xf8]
    0x226be4b: mov    rdi,r14
    0x226be4e: mov    esi,eax
    0x226be50: call   1e2c2b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::AtRow(int) const@plt>
    0x226be55: test   rax,rax
    0x226be58: je     226be30
    0x226be5a: mov    rdi,r13
    0x226be5d: mov    rsi,rax
    0x226be60: call   1f3c8a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::push_back(GameCore::Definition::StartBiasResource const*)@plt>
    0x226be65: jmp    226be30
    0x226be67: mov    rdi,QWORD PTR [r15]
    0x226be6a: mov    rsi,r13
    0x226be6d: call   1e0a460 <GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>&&)@plt>
    0x226be72: mov    rax,QWORD PTR [rbx]
    0x226be75: mov    rdi,rbx
    0x226be78: call   QWORD PTR [rax+0x38]
    0x226be7b: mov    rdi,r13
    0x226be7e: call   1f48b70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::~DefinitionReferenceCollection()@plt>
    0x226be83: add    r15,0x8
    0x226be87: cmp    r15,r12
    0x226be8a: jne    226bdff
    0x226be90: mov    rdi,rbx
    0x226be93: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226be98: add    rsp,0x18
    0x226be9c: pop    rbx
    0x226be9d: pop    r12
    0x226be9f: pop    r13
    0x226bea1: pop    r14
    0x226bea3: pop    r15
    0x226bea5: pop    rbp
    0x226bea6: ret
    0x226bea7: jmp    226bead
    0x226bea9: jmp    226bead
    0x226beab: jmp    226bead
    0x226bead: mov    r14,rax
    0x226beb0: mov    rdi,rsp
    0x226beb3: call   1f48b70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::~DefinitionReferenceCollection()@plt>
    0x226beb8: mov    rdi,rbx
    0x226bebb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226bec0: mov    rdi,r14
    0x226bec3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226bda0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
// XP2 pending 0x226bed0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x226bed0: push   rbp
    0x226bed1: push   r15
    0x226bed3: push   r14
    0x226bed5: push   r13
    0x226bed7: push   r12
    0x226bed9: push   rbx
    0x226beda: sub    rsp,0x18
    0x226bede: mov    r14,rdx
    0x226bee1: mov    r12,rsi
    0x226bee4: mov    rbx,rdi
    0x226bee7: mov    rax,QWORD PTR [rbx]
    0x226beea: mov    r15,QWORD PTR [rax+0x18]
    0x226beee: call   1f8a540 <GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x226bef3: mov    edx,0xffffffff
    0x226bef8: mov    rdi,rbx
    0x226befb: mov    rsi,rax
    0x226befe: call   r15
    0x226bf01: mov    rbx,rax
    0x226bf04: test   rbx,rbx
    0x226bf07: je     226bfc8
    0x226bf0d: mov    rdi,r12
    0x226bf10: call   1fad780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin()@plt>
    0x226bf15: mov    r15,rax
    0x226bf18: mov    rdi,r12
    0x226bf1b: call   1e62eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end()@plt>
    0x226bf20: mov    r12,rax
    0x226bf23: cmp    r15,r12
    0x226bf26: je     226bfc0
    0x226bf2c: mov    r13,rsp
    0x226bf2f: mov    rdi,r13
    0x226bf32: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x226bf37: mov    rax,QWORD PTR [rbx]
    0x226bf3a: mov    rbp,QWORD PTR [rax+0x68]
    0x226bf3e: mov    rdi,QWORD PTR [r15]
    0x226bf41: call   1f23530 <GameCore::Definition::Resource::GetDatabaseRowId() const@plt>
    0x226bf46: mov    esi,0x1
    0x226bf4b: mov    rdi,rbx
    0x226bf4e: mov    edx,eax
    0x226bf50: call   rbp
    0x226bf52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226bf60: mov    rax,QWORD PTR [rbx]
    0x226bf63: mov    rdi,rbx
    0x226bf66: call   QWORD PTR [rax+0x20]
    0x226bf69: test   al,al
    0x226bf6b: je     226bf97
    0x226bf6d: mov    rax,QWORD PTR [rbx]
    0x226bf70: xor    esi,esi
    0x226bf72: mov    rdi,rbx
    0x226bf75: call   QWORD PTR [rax+0xf8]
    0x226bf7b: mov    rdi,r14
    0x226bf7e: mov    esi,eax
    0x226bf80: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x226bf85: test   rax,rax
    0x226bf88: je     226bf60
    0x226bf8a: mov    rdi,r13
    0x226bf8d: mov    rsi,rax
    0x226bf90: call   1f08ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::push_back(GameCore::Definition::Unit const*)@plt>
    0x226bf95: jmp    226bf60
    0x226bf97: mov    rdi,QWORD PTR [r15]
    0x226bf9a: mov    rsi,r13
    0x226bf9d: call   1f9e590 <GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    0x226bfa2: mov    rax,QWORD PTR [rbx]
    0x226bfa5: mov    rdi,rbx
    0x226bfa8: call   QWORD PTR [rax+0x38]
    0x226bfab: mov    rdi,r13
    0x226bfae: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x226bfb3: add    r15,0x8
    0x226bfb7: cmp    r15,r12
    0x226bfba: jne    226bf2f
    0x226bfc0: mov    rdi,rbx
    0x226bfc3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226bfc8: add    rsp,0x18
    0x226bfcc: pop    rbx
    0x226bfcd: pop    r12
    0x226bfcf: pop    r13
    0x226bfd1: pop    r14
    0x226bfd3: pop    r15
    0x226bfd5: pop    rbp
    0x226bfd6: ret
    0x226bfd7: jmp    226bfdd
    0x226bfd9: jmp    226bfdd
    0x226bfdb: jmp    226bfdd
    0x226bfdd: mov    r14,rax
    0x226bfe0: mov    rdi,rsp
    0x226bfe3: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x226bfe8: mov    rdi,rbx
    0x226bfeb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226bff0: mov    rdi,r14
    0x226bff3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226bed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield> >
// XP2 pending 0x226c000
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> & referencedDefinitions) {
    /* XP2 assembly
    0x226c000: push   rbp
    0x226c001: push   r15
    0x226c003: push   r14
    0x226c005: push   r13
    0x226c007: push   r12
    0x226c009: push   rbx
    0x226c00a: sub    rsp,0x18
    0x226c00e: mov    r14,rdx
    0x226c011: mov    r12,rsi
    0x226c014: mov    rbx,rdi
    0x226c017: mov    rax,QWORD PTR [rbx]
    0x226c01a: mov    r15,QWORD PTR [rax+0x18]
    0x226c01e: call   1e90660 <GameCore::Definition::ResourceTradeRouteYieldChangesPropertyBuilder::GetPropertySql()@plt>
    0x226c023: mov    edx,0xffffffff
    0x226c028: mov    rdi,rbx
    0x226c02b: mov    rsi,rax
    0x226c02e: call   r15
    0x226c031: mov    rbx,rax
    0x226c034: test   rbx,rbx
    0x226c037: je     226c0f8
    0x226c03d: mov    rdi,r12
    0x226c040: call   1fad780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin()@plt>
    0x226c045: mov    r15,rax
    0x226c048: mov    rdi,r12
    0x226c04b: call   1e62eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end()@plt>
    0x226c050: mov    r12,rax
    0x226c053: cmp    r15,r12
    0x226c056: je     226c0f0
    0x226c05c: mov    r13,rsp
    0x226c05f: mov    rdi,r13
    0x226c062: call   1f52cd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>::DefinitionReferenceCollection()@plt>
    0x226c067: mov    rax,QWORD PTR [rbx]
    0x226c06a: mov    rbp,QWORD PTR [rax+0x68]
    0x226c06e: mov    rdi,QWORD PTR [r15]
    0x226c071: call   1f23530 <GameCore::Definition::Resource::GetDatabaseRowId() const@plt>
    0x226c076: mov    esi,0x1
    0x226c07b: mov    rdi,rbx
    0x226c07e: mov    edx,eax
    0x226c080: call   rbp
    0x226c082: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226c090: mov    rax,QWORD PTR [rbx]
    0x226c093: mov    rdi,rbx
    0x226c096: call   QWORD PTR [rax+0x20]
    0x226c099: test   al,al
    0x226c09b: je     226c0c7
    0x226c09d: mov    rax,QWORD PTR [rbx]
    0x226c0a0: xor    esi,esi
    0x226c0a2: mov    rdi,rbx
    0x226c0a5: call   QWORD PTR [rax+0xf8]
    0x226c0ab: mov    rdi,r14
    0x226c0ae: mov    esi,eax
    0x226c0b0: call   1e98440 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::AtRow(int) const@plt>
    0x226c0b5: test   rax,rax
    0x226c0b8: je     226c090
    0x226c0ba: mov    rdi,r13
    0x226c0bd: mov    rsi,rax
    0x226c0c0: call   1e6b150 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>::push_back(GameCore::Definition::Resource_TradeRouteYield const*)@plt>
    0x226c0c5: jmp    226c090
    0x226c0c7: mov    rdi,QWORD PTR [r15]
    0x226c0ca: mov    rsi,r13
    0x226c0cd: call   1e3cd50 <GameCore::Definition::ResourceTradeRouteYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Resource*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>&&)@plt>
    0x226c0d2: mov    rax,QWORD PTR [rbx]
    0x226c0d5: mov    rdi,rbx
    0x226c0d8: call   QWORD PTR [rax+0x38]
    0x226c0db: mov    rdi,r13
    0x226c0de: call   1e986b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>::~DefinitionReferenceCollection()@plt>
    0x226c0e3: add    r15,0x8
    0x226c0e7: cmp    r15,r12
    0x226c0ea: jne    226c05f
    0x226c0f0: mov    rdi,rbx
    0x226c0f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226c0f8: add    rsp,0x18
    0x226c0fc: pop    rbx
    0x226c0fd: pop    r12
    0x226c0ff: pop    r13
    0x226c101: pop    r14
    0x226c103: pop    r15
    0x226c105: pop    rbp
    0x226c106: ret
    0x226c107: jmp    226c10d
    0x226c109: jmp    226c10d
    0x226c10b: jmp    226c10d
    0x226c10d: mov    r14,rax
    0x226c110: mov    rdi,rsp
    0x226c113: call   1e986b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>::~DefinitionReferenceCollection()@plt>
    0x226c118: mov    rdi,rbx
    0x226c11b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226c120: mov    rdi,r14
    0x226c123: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226c000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
// XP2 pending 0x226c130
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x226c130: push   rbp
    0x226c131: push   r15
    0x226c133: push   r14
    0x226c135: push   r13
    0x226c137: push   r12
    0x226c139: push   rbx
    0x226c13a: sub    rsp,0x18
    0x226c13e: mov    r14,rdx
    0x226c141: mov    r12,rsi
    0x226c144: mov    rbx,rdi
    0x226c147: mov    rax,QWORD PTR [rbx]
    0x226c14a: mov    r15,QWORD PTR [rax+0x18]
    0x226c14e: call   1e05c50 <GameCore::Definition::ResourceValidTerrainsPropertyBuilder::GetPropertySql()@plt>
    0x226c153: mov    edx,0xffffffff
    0x226c158: mov    rdi,rbx
    0x226c15b: mov    rsi,rax
    0x226c15e: call   r15
    0x226c161: mov    rbx,rax
    0x226c164: test   rbx,rbx
    0x226c167: je     226c228
    0x226c16d: mov    rdi,r12
    0x226c170: call   1fad780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin()@plt>
    0x226c175: mov    r15,rax
    0x226c178: mov    rdi,r12
    0x226c17b: call   1e62eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end()@plt>
    0x226c180: mov    r12,rax
    0x226c183: cmp    r15,r12
    0x226c186: je     226c220
    0x226c18c: mov    r13,rsp
    0x226c18f: mov    rdi,r13
    0x226c192: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x226c197: mov    rax,QWORD PTR [rbx]
    0x226c19a: mov    rbp,QWORD PTR [rax+0x68]
    0x226c19e: mov    rdi,QWORD PTR [r15]
    0x226c1a1: call   1f23530 <GameCore::Definition::Resource::GetDatabaseRowId() const@plt>
    0x226c1a6: mov    esi,0x1
    0x226c1ab: mov    rdi,rbx
    0x226c1ae: mov    edx,eax
    0x226c1b0: call   rbp
    0x226c1b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226c1c0: mov    rax,QWORD PTR [rbx]
    0x226c1c3: mov    rdi,rbx
    0x226c1c6: call   QWORD PTR [rax+0x20]
    0x226c1c9: test   al,al
    0x226c1cb: je     226c1f7
    0x226c1cd: mov    rax,QWORD PTR [rbx]
    0x226c1d0: xor    esi,esi
    0x226c1d2: mov    rdi,rbx
    0x226c1d5: call   QWORD PTR [rax+0xf8]
    0x226c1db: mov    rdi,r14
    0x226c1de: mov    esi,eax
    0x226c1e0: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x226c1e5: test   rax,rax
    0x226c1e8: je     226c1c0
    0x226c1ea: mov    rdi,r13
    0x226c1ed: mov    rsi,rax
    0x226c1f0: call   1f74210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::push_back(GameCore::Definition::Terrain const*)@plt>
    0x226c1f5: jmp    226c1c0
    0x226c1f7: mov    rdi,QWORD PTR [r15]
    0x226c1fa: mov    rsi,r13
    0x226c1fd: call   1e1c950 <GameCore::Definition::ResourceValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Resource*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    0x226c202: mov    rax,QWORD PTR [rbx]
    0x226c205: mov    rdi,rbx
    0x226c208: call   QWORD PTR [rax+0x38]
    0x226c20b: mov    rdi,r13
    0x226c20e: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x226c213: add    r15,0x8
    0x226c217: cmp    r15,r12
    0x226c21a: jne    226c18f
    0x226c220: mov    rdi,rbx
    0x226c223: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226c228: add    rsp,0x18
    0x226c22c: pop    rbx
    0x226c22d: pop    r12
    0x226c22f: pop    r13
    0x226c231: pop    r14
    0x226c233: pop    r15
    0x226c235: pop    rbp
    0x226c236: ret
    0x226c237: jmp    226c23d
    0x226c239: jmp    226c23d
    0x226c23b: jmp    226c23d
    0x226c23d: mov    r14,rax
    0x226c240: mov    rdi,rsp
    0x226c243: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x226c248: mov    rdi,rbx
    0x226c24b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226c250: mov    rdi,r14
    0x226c253: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226c130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceYieldChangeCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> >
// XP2 pending 0x226c260
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceYieldChangeCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x226c260: push   rbp
    0x226c261: push   r15
    0x226c263: push   r14
    0x226c265: push   r13
    0x226c267: push   r12
    0x226c269: push   rbx
    0x226c26a: sub    rsp,0x18
    0x226c26e: mov    r14,rdx
    0x226c271: mov    r12,rsi
    0x226c274: mov    rbx,rdi
    0x226c277: mov    rax,QWORD PTR [rbx]
    0x226c27a: mov    r15,QWORD PTR [rax+0x18]
    0x226c27e: call   1e98f10 <GameCore::Definition::ResourceYieldChangeCollectionPropertyBuilder::GetPropertySql()@plt>
    0x226c283: mov    edx,0xffffffff
    0x226c288: mov    rdi,rbx
    0x226c28b: mov    rsi,rax
    0x226c28e: call   r15
    0x226c291: mov    rbx,rax
    0x226c294: test   rbx,rbx
    0x226c297: je     226c358
    0x226c29d: mov    rdi,r12
    0x226c2a0: call   1fad780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin()@plt>
    0x226c2a5: mov    r15,rax
    0x226c2a8: mov    rdi,r12
    0x226c2ab: call   1e62eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end()@plt>
    0x226c2b0: mov    r12,rax
    0x226c2b3: cmp    r15,r12
    0x226c2b6: je     226c350
    0x226c2bc: mov    r13,rsp
    0x226c2bf: mov    rdi,r13
    0x226c2c2: call   1f21e50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::DefinitionReferenceCollection()@plt>
    0x226c2c7: mov    rax,QWORD PTR [rbx]
    0x226c2ca: mov    rbp,QWORD PTR [rax+0x68]
    0x226c2ce: mov    rdi,QWORD PTR [r15]
    0x226c2d1: call   1f23530 <GameCore::Definition::Resource::GetDatabaseRowId() const@plt>
    0x226c2d6: mov    esi,0x1
    0x226c2db: mov    rdi,rbx
    0x226c2de: mov    edx,eax
    0x226c2e0: call   rbp
    0x226c2e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226c2f0: mov    rax,QWORD PTR [rbx]
    0x226c2f3: mov    rdi,rbx
    0x226c2f6: call   QWORD PTR [rax+0x20]
    0x226c2f9: test   al,al
    0x226c2fb: je     226c327
    0x226c2fd: mov    rax,QWORD PTR [rbx]
    0x226c300: xor    esi,esi
    0x226c302: mov    rdi,rbx
    0x226c305: call   QWORD PTR [rax+0xf8]
    0x226c30b: mov    rdi,r14
    0x226c30e: mov    esi,eax
    0x226c310: call   1f0cac0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::AtRow(int) const@plt>
    0x226c315: test   rax,rax
    0x226c318: je     226c2f0
    0x226c31a: mov    rdi,r13
    0x226c31d: mov    rsi,rax
    0x226c320: call   1f7f400 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::push_back(GameCore::Definition::Resource_YieldChange const*)@plt>
    0x226c325: jmp    226c2f0
    0x226c327: mov    rdi,QWORD PTR [r15]
    0x226c32a: mov    rsi,r13
    0x226c32d: call   1fa17e0 <GameCore::Definition::ResourceYieldChangeCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>&&)@plt>
    0x226c332: mov    rax,QWORD PTR [rbx]
    0x226c335: mov    rdi,rbx
    0x226c338: call   QWORD PTR [rax+0x38]
    0x226c33b: mov    rdi,r13
    0x226c33e: call   1f63060 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x226c343: add    r15,0x8
    0x226c347: cmp    r15,r12
    0x226c34a: jne    226c2bf
    0x226c350: mov    rdi,rbx
    0x226c353: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226c358: add    rsp,0x18
    0x226c35c: pop    rbx
    0x226c35d: pop    r12
    0x226c35f: pop    r13
    0x226c361: pop    r14
    0x226c363: pop    r15
    0x226c365: pop    rbp
    0x226c366: ret
    0x226c367: jmp    226c36d
    0x226c369: jmp    226c36d
    0x226c36b: jmp    226c36d
    0x226c36d: mov    r14,rax
    0x226c370: mov    rdi,rsp
    0x226c373: call   1f63060 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x226c378: mov    rdi,rbx
    0x226c37b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226c380: mov    rdi,r14
    0x226c383: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226c260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RouteValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit> >
// XP2 pending 0x226d310
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RouteValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> & referencedDefinitions) {
    /* XP2 assembly
    0x226d310: push   rbp
    0x226d311: push   r15
    0x226d313: push   r14
    0x226d315: push   r13
    0x226d317: push   r12
    0x226d319: push   rbx
    0x226d31a: sub    rsp,0x18
    0x226d31e: mov    r14,rdx
    0x226d321: mov    r12,rsi
    0x226d324: mov    rbx,rdi
    0x226d327: mov    rax,QWORD PTR [rbx]
    0x226d32a: mov    r15,QWORD PTR [rax+0x18]
    0x226d32e: call   1ef6460 <GameCore::Definition::RouteValidBuildUnitsPropertyBuilder::GetPropertySql()@plt>
    0x226d333: mov    edx,0xffffffff
    0x226d338: mov    rdi,rbx
    0x226d33b: mov    rsi,rax
    0x226d33e: call   r15
    0x226d341: mov    rbx,rax
    0x226d344: test   rbx,rbx
    0x226d347: je     226d408
    0x226d34d: mov    rdi,r12
    0x226d350: call   1f67e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::begin()@plt>
    0x226d355: mov    r15,rax
    0x226d358: mov    rdi,r12
    0x226d35b: call   1e95ca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::end()@plt>
    0x226d360: mov    r12,rax
    0x226d363: cmp    r15,r12
    0x226d366: je     226d400
    0x226d36c: mov    r13,rsp
    0x226d36f: mov    rdi,r13
    0x226d372: call   1fa6a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>::DefinitionReferenceCollection()@plt>
    0x226d377: mov    rax,QWORD PTR [rbx]
    0x226d37a: mov    rbp,QWORD PTR [rax+0x68]
    0x226d37e: mov    rdi,QWORD PTR [r15]
    0x226d381: call   1e2a6c0 <GameCore::Definition::Route::GetDatabaseRowId() const@plt>
    0x226d386: mov    esi,0x1
    0x226d38b: mov    rdi,rbx
    0x226d38e: mov    edx,eax
    0x226d390: call   rbp
    0x226d392: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226d3a0: mov    rax,QWORD PTR [rbx]
    0x226d3a3: mov    rdi,rbx
    0x226d3a6: call   QWORD PTR [rax+0x20]
    0x226d3a9: test   al,al
    0x226d3ab: je     226d3d7
    0x226d3ad: mov    rax,QWORD PTR [rbx]
    0x226d3b0: xor    esi,esi
    0x226d3b2: mov    rdi,rbx
    0x226d3b5: call   QWORD PTR [rax+0xf8]
    0x226d3bb: mov    rdi,r14
    0x226d3be: mov    esi,eax
    0x226d3c0: call   1e5fa10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::AtRow(int) const@plt>
    0x226d3c5: test   rax,rax
    0x226d3c8: je     226d3a0
    0x226d3ca: mov    rdi,r13
    0x226d3cd: mov    rsi,rax
    0x226d3d0: call   1ed9430 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>::push_back(GameCore::Definition::Route_ValidBuildUnit const*)@plt>
    0x226d3d5: jmp    226d3a0
    0x226d3d7: mov    rdi,QWORD PTR [r15]
    0x226d3da: mov    rsi,r13
    0x226d3dd: call   1f0d0b0 <GameCore::Definition::RouteValidBuildUnitsPropertyBuilder::AssignProperty(GameCore::Definition::Route*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>&&)@plt>
    0x226d3e2: mov    rax,QWORD PTR [rbx]
    0x226d3e5: mov    rdi,rbx
    0x226d3e8: call   QWORD PTR [rax+0x38]
    0x226d3eb: mov    rdi,r13
    0x226d3ee: call   1fa8250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>::~DefinitionReferenceCollection()@plt>
    0x226d3f3: add    r15,0x8
    0x226d3f7: cmp    r15,r12
    0x226d3fa: jne    226d36f
    0x226d400: mov    rdi,rbx
    0x226d403: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d408: add    rsp,0x18
    0x226d40c: pop    rbx
    0x226d40d: pop    r12
    0x226d40f: pop    r13
    0x226d411: pop    r14
    0x226d413: pop    r15
    0x226d415: pop    rbp
    0x226d416: ret
    0x226d417: jmp    226d41d
    0x226d419: jmp    226d41d
    0x226d41b: jmp    226d41d
    0x226d41d: mov    r14,rax
    0x226d420: mov    rdi,rsp
    0x226d423: call   1fa8250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>::~DefinitionReferenceCollection()@plt>
    0x226d428: mov    rdi,rbx
    0x226d42b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d430: mov    rdi,r14
    0x226d433: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226d310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ScoringCategoryScoringLineItemCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem> >
// XP2 pending 0x226dd30
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ScoringCategoryScoringLineItemCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> & referencedDefinitions) {
    /* XP2 assembly
    0x226dd30: push   rbp
    0x226dd31: push   r15
    0x226dd33: push   r14
    0x226dd35: push   r13
    0x226dd37: push   r12
    0x226dd39: push   rbx
    0x226dd3a: sub    rsp,0x18
    0x226dd3e: mov    r14,rdx
    0x226dd41: mov    r12,rsi
    0x226dd44: mov    rbx,rdi
    0x226dd47: mov    rax,QWORD PTR [rbx]
    0x226dd4a: mov    r15,QWORD PTR [rax+0x18]
    0x226dd4e: call   1f59f50 <GameCore::Definition::ScoringCategoryScoringLineItemCollectionPropertyBuilder::GetPropertySql()@plt>
    0x226dd53: mov    edx,0xffffffff
    0x226dd58: mov    rdi,rbx
    0x226dd5b: mov    rsi,rax
    0x226dd5e: call   r15
    0x226dd61: mov    rbx,rax
    0x226dd64: test   rbx,rbx
    0x226dd67: je     226de28
    0x226dd6d: mov    rdi,r12
    0x226dd70: call   1e64c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::begin()@plt>
    0x226dd75: mov    r15,rax
    0x226dd78: mov    rdi,r12
    0x226dd7b: call   1ea7360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::end()@plt>
    0x226dd80: mov    r12,rax
    0x226dd83: cmp    r15,r12
    0x226dd86: je     226de20
    0x226dd8c: mov    r13,rsp
    0x226dd8f: mov    rdi,r13
    0x226dd92: call   1e5f460 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>::DefinitionReferenceCollection()@plt>
    0x226dd97: mov    rax,QWORD PTR [rbx]
    0x226dd9a: mov    rbp,QWORD PTR [rax+0x68]
    0x226dd9e: mov    rdi,QWORD PTR [r15]
    0x226dda1: call   1f21540 <GameCore::Definition::ScoringCategory::GetDatabaseRowId() const@plt>
    0x226dda6: mov    esi,0x1
    0x226ddab: mov    rdi,rbx
    0x226ddae: mov    edx,eax
    0x226ddb0: call   rbp
    0x226ddb2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226ddc0: mov    rax,QWORD PTR [rbx]
    0x226ddc3: mov    rdi,rbx
    0x226ddc6: call   QWORD PTR [rax+0x20]
    0x226ddc9: test   al,al
    0x226ddcb: je     226ddf7
    0x226ddcd: mov    rax,QWORD PTR [rbx]
    0x226ddd0: xor    esi,esi
    0x226ddd2: mov    rdi,rbx
    0x226ddd5: call   QWORD PTR [rax+0xf8]
    0x226dddb: mov    rdi,r14
    0x226ddde: mov    esi,eax
    0x226dde0: call   1edf1f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::AtRow(int) const@plt>
    0x226dde5: test   rax,rax
    0x226dde8: je     226ddc0
    0x226ddea: mov    rdi,r13
    0x226dded: mov    rsi,rax
    0x226ddf0: call   1e78140 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>::push_back(GameCore::Definition::ScoringLineItem const*)@plt>
    0x226ddf5: jmp    226ddc0
    0x226ddf7: mov    rdi,QWORD PTR [r15]
    0x226ddfa: mov    rsi,r13
    0x226ddfd: call   1e75dd0 <GameCore::Definition::ScoringCategoryScoringLineItemCollectionPropertyBuilder::AssignProperty(GameCore::Definition::ScoringCategory*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>&&)@plt>
    0x226de02: mov    rax,QWORD PTR [rbx]
    0x226de05: mov    rdi,rbx
    0x226de08: call   QWORD PTR [rax+0x38]
    0x226de0b: mov    rdi,r13
    0x226de0e: call   1e3de90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>::~DefinitionReferenceCollection()@plt>
    0x226de13: add    r15,0x8
    0x226de17: cmp    r15,r12
    0x226de1a: jne    226dd8f
    0x226de20: mov    rdi,rbx
    0x226de23: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226de28: add    rsp,0x18
    0x226de2c: pop    rbx
    0x226de2d: pop    r12
    0x226de2f: pop    r13
    0x226de31: pop    r14
    0x226de33: pop    r15
    0x226de35: pop    rbp
    0x226de36: ret
    0x226de37: jmp    226de3d
    0x226de39: jmp    226de3d
    0x226de3b: jmp    226de3d
    0x226de3d: mov    r14,rax
    0x226de40: mov    rdi,rsp
    0x226de43: call   1e3de90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>::~DefinitionReferenceCollection()@plt>
    0x226de48: mov    rdi,rbx
    0x226de4b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226de50: mov    rdi,r14
    0x226de53: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226dd30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyConditionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition> >
// XP2 pending 0x2270000
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyConditionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> & referencedDefinitions) {
    /* XP2 assembly
    0x2270000: push   rbp
    0x2270001: push   r15
    0x2270003: push   r14
    0x2270005: push   r13
    0x2270007: push   r12
    0x2270009: push   rbx
    0x227000a: sub    rsp,0x18
    0x227000e: mov    r14,rdx
    0x2270011: mov    r12,rsi
    0x2270014: mov    rbx,rdi
    0x2270017: mov    rax,QWORD PTR [rbx]
    0x227001a: mov    r15,QWORD PTR [rax+0x18]
    0x227001e: call   1f4ee20 <GameCore::Definition::StrategyConditionCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2270023: mov    edx,0xffffffff
    0x2270028: mov    rdi,rbx
    0x227002b: mov    rsi,rax
    0x227002e: call   r15
    0x2270031: mov    rbx,rax
    0x2270034: test   rbx,rbx
    0x2270037: je     22700f8
    0x227003d: mov    rdi,r12
    0x2270040: call   1eda010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::begin()@plt>
    0x2270045: mov    r15,rax
    0x2270048: mov    rdi,r12
    0x227004b: call   1ef2d60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::end()@plt>
    0x2270050: mov    r12,rax
    0x2270053: cmp    r15,r12
    0x2270056: je     22700f0
    0x227005c: mov    r13,rsp
    0x227005f: mov    rdi,r13
    0x2270062: call   1f7b280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::DefinitionReferenceCollection()@plt>
    0x2270067: mov    rax,QWORD PTR [rbx]
    0x227006a: mov    rbp,QWORD PTR [rax+0x68]
    0x227006e: mov    rdi,QWORD PTR [r15]
    0x2270071: call   1f53a30 <GameCore::Definition::Strategy::GetDatabaseRowId() const@plt>
    0x2270076: mov    esi,0x1
    0x227007b: mov    rdi,rbx
    0x227007e: mov    edx,eax
    0x2270080: call   rbp
    0x2270082: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2270090: mov    rax,QWORD PTR [rbx]
    0x2270093: mov    rdi,rbx
    0x2270096: call   QWORD PTR [rax+0x20]
    0x2270099: test   al,al
    0x227009b: je     22700c7
    0x227009d: mov    rax,QWORD PTR [rbx]
    0x22700a0: xor    esi,esi
    0x22700a2: mov    rdi,rbx
    0x22700a5: call   QWORD PTR [rax+0xf8]
    0x22700ab: mov    rdi,r14
    0x22700ae: mov    esi,eax
    0x22700b0: call   1e9ba80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::AtRow(int) const@plt>
    0x22700b5: test   rax,rax
    0x22700b8: je     2270090
    0x22700ba: mov    rdi,r13
    0x22700bd: mov    rsi,rax
    0x22700c0: call   1f8bd10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::push_back(GameCore::Definition::StrategyCondition const*)@plt>
    0x22700c5: jmp    2270090
    0x22700c7: mov    rdi,QWORD PTR [r15]
    0x22700ca: mov    rsi,r13
    0x22700cd: call   1e37f70 <GameCore::Definition::StrategyConditionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Strategy*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>&&)@plt>
    0x22700d2: mov    rax,QWORD PTR [rbx]
    0x22700d5: mov    rdi,rbx
    0x22700d8: call   QWORD PTR [rax+0x38]
    0x22700db: mov    rdi,r13
    0x22700de: call   1ecd6d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::~DefinitionReferenceCollection()@plt>
    0x22700e3: add    r15,0x8
    0x22700e7: cmp    r15,r12
    0x22700ea: jne    227005f
    0x22700f0: mov    rdi,rbx
    0x22700f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22700f8: add    rsp,0x18
    0x22700fc: pop    rbx
    0x22700fd: pop    r12
    0x22700ff: pop    r13
    0x2270101: pop    r14
    0x2270103: pop    r15
    0x2270105: pop    rbp
    0x2270106: ret
    0x2270107: jmp    227010d
    0x2270109: jmp    227010d
    0x227010b: jmp    227010d
    0x227010d: mov    r14,rax
    0x2270110: mov    rdi,rsp
    0x2270113: call   1ecd6d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::~DefinitionReferenceCollection()@plt>
    0x2270118: mov    rdi,rbx
    0x227011b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270120: mov    rdi,r14
    0x2270123: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyPriorityCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority> >
// XP2 pending 0x2270130
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyPriorityCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> & referencedDefinitions) {
    /* XP2 assembly
    0x2270130: push   rbp
    0x2270131: push   r15
    0x2270133: push   r14
    0x2270135: push   r13
    0x2270137: push   r12
    0x2270139: push   rbx
    0x227013a: sub    rsp,0x18
    0x227013e: mov    r14,rdx
    0x2270141: mov    r12,rsi
    0x2270144: mov    rbx,rdi
    0x2270147: mov    rax,QWORD PTR [rbx]
    0x227014a: mov    r15,QWORD PTR [rax+0x18]
    0x227014e: call   1e56dd0 <GameCore::Definition::StrategyPriorityCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2270153: mov    edx,0xffffffff
    0x2270158: mov    rdi,rbx
    0x227015b: mov    rsi,rax
    0x227015e: call   r15
    0x2270161: mov    rbx,rax
    0x2270164: test   rbx,rbx
    0x2270167: je     2270228
    0x227016d: mov    rdi,r12
    0x2270170: call   1eda010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::begin()@plt>
    0x2270175: mov    r15,rax
    0x2270178: mov    rdi,r12
    0x227017b: call   1ef2d60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::end()@plt>
    0x2270180: mov    r12,rax
    0x2270183: cmp    r15,r12
    0x2270186: je     2270220
    0x227018c: mov    r13,rsp
    0x227018f: mov    rdi,r13
    0x2270192: call   1f3b530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::DefinitionReferenceCollection()@plt>
    0x2270197: mov    rax,QWORD PTR [rbx]
    0x227019a: mov    rbp,QWORD PTR [rax+0x68]
    0x227019e: mov    rdi,QWORD PTR [r15]
    0x22701a1: call   1f53a30 <GameCore::Definition::Strategy::GetDatabaseRowId() const@plt>
    0x22701a6: mov    esi,0x1
    0x22701ab: mov    rdi,rbx
    0x22701ae: mov    edx,eax
    0x22701b0: call   rbp
    0x22701b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22701c0: mov    rax,QWORD PTR [rbx]
    0x22701c3: mov    rdi,rbx
    0x22701c6: call   QWORD PTR [rax+0x20]
    0x22701c9: test   al,al
    0x22701cb: je     22701f7
    0x22701cd: mov    rax,QWORD PTR [rbx]
    0x22701d0: xor    esi,esi
    0x22701d2: mov    rdi,rbx
    0x22701d5: call   QWORD PTR [rax+0xf8]
    0x22701db: mov    rdi,r14
    0x22701de: mov    esi,eax
    0x22701e0: call   1f51ea0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::AtRow(int) const@plt>
    0x22701e5: test   rax,rax
    0x22701e8: je     22701c0
    0x22701ea: mov    rdi,r13
    0x22701ed: mov    rsi,rax
    0x22701f0: call   1e46ba0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::push_back(GameCore::Definition::Strategy_Priority const*)@plt>
    0x22701f5: jmp    22701c0
    0x22701f7: mov    rdi,QWORD PTR [r15]
    0x22701fa: mov    rsi,r13
    0x22701fd: call   1e19990 <GameCore::Definition::StrategyPriorityCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Strategy*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>&&)@plt>
    0x2270202: mov    rax,QWORD PTR [rbx]
    0x2270205: mov    rdi,rbx
    0x2270208: call   QWORD PTR [rax+0x38]
    0x227020b: mov    rdi,r13
    0x227020e: call   1eb9110 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::~DefinitionReferenceCollection()@plt>
    0x2270213: add    r15,0x8
    0x2270217: cmp    r15,r12
    0x227021a: jne    227018f
    0x2270220: mov    rdi,rbx
    0x2270223: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270228: add    rsp,0x18
    0x227022c: pop    rbx
    0x227022d: pop    r12
    0x227022f: pop    r13
    0x2270231: pop    r14
    0x2270233: pop    r15
    0x2270235: pop    rbp
    0x2270236: ret
    0x2270237: jmp    227023d
    0x2270239: jmp    227023d
    0x227023b: jmp    227023d
    0x227023d: mov    r14,rax
    0x2270240: mov    rdi,rsp
    0x2270243: call   1eb9110 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::~DefinitionReferenceCollection()@plt>
    0x2270248: mov    rdi,rbx
    0x227024b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270250: mov    rdi,r14
    0x2270253: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority> >
// XP2 pending 0x2270360
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> & referencedDefinitions) {
    /* XP2 assembly
    0x2270360: push   rbp
    0x2270361: push   r15
    0x2270363: push   r14
    0x2270365: push   r13
    0x2270367: push   r12
    0x2270369: push   rbx
    0x227036a: sub    rsp,0x18
    0x227036e: mov    r14,rdx
    0x2270371: mov    r12,rsi
    0x2270374: mov    rbx,rdi
    0x2270377: mov    rax,QWORD PTR [rbx]
    0x227037a: mov    r15,QWORD PTR [rax+0x18]
    0x227037e: call   1ec4a80 <GameCore::Definition::StrategyYieldCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2270383: mov    edx,0xffffffff
    0x2270388: mov    rdi,rbx
    0x227038b: mov    rsi,rax
    0x227038e: call   r15
    0x2270391: mov    rbx,rax
    0x2270394: test   rbx,rbx
    0x2270397: je     2270458
    0x227039d: mov    rdi,r12
    0x22703a0: call   1eda010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::begin()@plt>
    0x22703a5: mov    r15,rax
    0x22703a8: mov    rdi,r12
    0x22703ab: call   1ef2d60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::end()@plt>
    0x22703b0: mov    r12,rax
    0x22703b3: cmp    r15,r12
    0x22703b6: je     2270450
    0x22703bc: mov    r13,rsp
    0x22703bf: mov    rdi,r13
    0x22703c2: call   1f43060 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::DefinitionReferenceCollection()@plt>
    0x22703c7: mov    rax,QWORD PTR [rbx]
    0x22703ca: mov    rbp,QWORD PTR [rax+0x68]
    0x22703ce: mov    rdi,QWORD PTR [r15]
    0x22703d1: call   1f53a30 <GameCore::Definition::Strategy::GetDatabaseRowId() const@plt>
    0x22703d6: mov    esi,0x1
    0x22703db: mov    rdi,rbx
    0x22703de: mov    edx,eax
    0x22703e0: call   rbp
    0x22703e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22703f0: mov    rax,QWORD PTR [rbx]
    0x22703f3: mov    rdi,rbx
    0x22703f6: call   QWORD PTR [rax+0x20]
    0x22703f9: test   al,al
    0x22703fb: je     2270427
    0x22703fd: mov    rax,QWORD PTR [rbx]
    0x2270400: xor    esi,esi
    0x2270402: mov    rdi,rbx
    0x2270405: call   QWORD PTR [rax+0xf8]
    0x227040b: mov    rdi,r14
    0x227040e: mov    esi,eax
    0x2270410: call   1f3deb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::AtRow(int) const@plt>
    0x2270415: test   rax,rax
    0x2270418: je     22703f0
    0x227041a: mov    rdi,r13
    0x227041d: mov    rsi,rax
    0x2270420: call   1e461d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::push_back(GameCore::Definition::Strategy_YieldPriority const*)@plt>
    0x2270425: jmp    22703f0
    0x2270427: mov    rdi,QWORD PTR [r15]
    0x227042a: mov    rsi,r13
    0x227042d: call   1e744b0 <GameCore::Definition::StrategyYieldCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Strategy*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>&&)@plt>
    0x2270432: mov    rax,QWORD PTR [rbx]
    0x2270435: mov    rdi,rbx
    0x2270438: call   QWORD PTR [rax+0x38]
    0x227043b: mov    rdi,r13
    0x227043e: call   1eca0e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::~DefinitionReferenceCollection()@plt>
    0x2270443: add    r15,0x8
    0x2270447: cmp    r15,r12
    0x227044a: jne    22703bf
    0x2270450: mov    rdi,rbx
    0x2270453: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270458: add    rsp,0x18
    0x227045c: pop    rbx
    0x227045d: pop    r12
    0x227045f: pop    r13
    0x2270461: pop    r14
    0x2270463: pop    r15
    0x2270465: pop    rbp
    0x2270466: ret
    0x2270467: jmp    227046d
    0x2270469: jmp    227046d
    0x227046b: jmp    227046d
    0x227046d: mov    r14,rax
    0x2270470: mov    rdi,rsp
    0x2270473: call   1eca0e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::~DefinitionReferenceCollection()@plt>
    0x2270478: mov    rdi,rbx
    0x227047b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270480: mov    rdi,r14
    0x2270483: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> >
// XP2 pending 0x2271250
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & referencedDefinitions) {
    /* XP2 assembly
    0x2271250: push   rbp
    0x2271251: push   r15
    0x2271253: push   r14
    0x2271255: push   r13
    0x2271257: push   r12
    0x2271259: push   rbx
    0x227125a: sub    rsp,0x18
    0x227125e: mov    r14,rdx
    0x2271261: mov    r12,rsi
    0x2271264: mov    rbx,rdi
    0x2271267: mov    rax,QWORD PTR [rbx]
    0x227126a: mov    r15,QWORD PTR [rax+0x18]
    0x227126e: call   1f488f0 <GameCore::Definition::TechnologyImprovementTourismCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2271273: mov    edx,0xffffffff
    0x2271278: mov    rdi,rbx
    0x227127b: mov    rsi,rax
    0x227127e: call   r15
    0x2271281: mov    rbx,rax
    0x2271284: test   rbx,rbx
    0x2271287: je     2271348
    0x227128d: mov    rdi,r12
    0x2271290: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x2271295: mov    r15,rax
    0x2271298: mov    rdi,r12
    0x227129b: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x22712a0: mov    r12,rax
    0x22712a3: cmp    r15,r12
    0x22712a6: je     2271340
    0x22712ac: mov    r13,rsp
    0x22712af: mov    rdi,r13
    0x22712b2: call   1ea21f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::DefinitionReferenceCollection()@plt>
    0x22712b7: mov    rax,QWORD PTR [rbx]
    0x22712ba: mov    rbp,QWORD PTR [rax+0x68]
    0x22712be: mov    rdi,QWORD PTR [r15]
    0x22712c1: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x22712c6: mov    esi,0x1
    0x22712cb: mov    rdi,rbx
    0x22712ce: mov    edx,eax
    0x22712d0: call   rbp
    0x22712d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22712e0: mov    rax,QWORD PTR [rbx]
    0x22712e3: mov    rdi,rbx
    0x22712e6: call   QWORD PTR [rax+0x20]
    0x22712e9: test   al,al
    0x22712eb: je     2271317
    0x22712ed: mov    rax,QWORD PTR [rbx]
    0x22712f0: xor    esi,esi
    0x22712f2: mov    rdi,rbx
    0x22712f5: call   QWORD PTR [rax+0xf8]
    0x22712fb: mov    rdi,r14
    0x22712fe: mov    esi,eax
    0x2271300: call   1e4f700 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::AtRow(int) const@plt>
    0x2271305: test   rax,rax
    0x2271308: je     22712e0
    0x227130a: mov    rdi,r13
    0x227130d: mov    rsi,rax
    0x2271310: call   1ee96b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::push_back(GameCore::Definition::Improvement_Tourism const*)@plt>
    0x2271315: jmp    22712e0
    0x2271317: mov    rdi,QWORD PTR [r15]
    0x227131a: mov    rsi,r13
    0x227131d: call   1f0c180 <GameCore::Definition::TechnologyImprovementTourismCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>&&)@plt>
    0x2271322: mov    rax,QWORD PTR [rbx]
    0x2271325: mov    rdi,rbx
    0x2271328: call   QWORD PTR [rax+0x38]
    0x227132b: mov    rdi,r13
    0x227132e: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x2271333: add    r15,0x8
    0x2271337: cmp    r15,r12
    0x227133a: jne    22712af
    0x2271340: mov    rdi,rbx
    0x2271343: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271348: add    rsp,0x18
    0x227134c: pop    rbx
    0x227134d: pop    r12
    0x227134f: pop    r13
    0x2271351: pop    r14
    0x2271353: pop    r15
    0x2271355: pop    rbp
    0x2271356: ret
    0x2271357: jmp    227135d
    0x2271359: jmp    227135d
    0x227135b: jmp    227135d
    0x227135d: mov    r14,rax
    0x2271360: mov    rdi,rsp
    0x2271363: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x2271368: mov    rdi,rbx
    0x227136b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271370: mov    rdi,r14
    0x2271373: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2271250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyMandatoryObsoleteTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
// XP2 pending 0x2271380
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyMandatoryObsoleteTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2271380: push   rbp
    0x2271381: push   r15
    0x2271383: push   r14
    0x2271385: push   r13
    0x2271387: push   r12
    0x2271389: push   rbx
    0x227138a: sub    rsp,0x18
    0x227138e: mov    r14,rdx
    0x2271391: mov    r12,rsi
    0x2271394: mov    rbx,rdi
    0x2271397: mov    rax,QWORD PTR [rbx]
    0x227139a: mov    r15,QWORD PTR [rax+0x18]
    0x227139e: call   1eced10 <GameCore::Definition::TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22713a3: mov    edx,0xffffffff
    0x22713a8: mov    rdi,rbx
    0x22713ab: mov    rsi,rax
    0x22713ae: call   r15
    0x22713b1: mov    rbx,rax
    0x22713b4: test   rbx,rbx
    0x22713b7: je     2271478
    0x22713bd: mov    rdi,r12
    0x22713c0: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x22713c5: mov    r15,rax
    0x22713c8: mov    rdi,r12
    0x22713cb: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x22713d0: mov    r12,rax
    0x22713d3: cmp    r15,r12
    0x22713d6: je     2271470
    0x22713dc: mov    r13,rsp
    0x22713df: mov    rdi,r13
    0x22713e2: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x22713e7: mov    rax,QWORD PTR [rbx]
    0x22713ea: mov    rbp,QWORD PTR [rax+0x68]
    0x22713ee: mov    rdi,QWORD PTR [r15]
    0x22713f1: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x22713f6: mov    esi,0x1
    0x22713fb: mov    rdi,rbx
    0x22713fe: mov    edx,eax
    0x2271400: call   rbp
    0x2271402: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2271410: mov    rax,QWORD PTR [rbx]
    0x2271413: mov    rdi,rbx
    0x2271416: call   QWORD PTR [rax+0x20]
    0x2271419: test   al,al
    0x227141b: je     2271447
    0x227141d: mov    rax,QWORD PTR [rbx]
    0x2271420: xor    esi,esi
    0x2271422: mov    rdi,rbx
    0x2271425: call   QWORD PTR [rax+0xf8]
    0x227142b: mov    rdi,r14
    0x227142e: mov    esi,eax
    0x2271430: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2271435: test   rax,rax
    0x2271438: je     2271410
    0x227143a: mov    rdi,r13
    0x227143d: mov    rsi,rax
    0x2271440: call   1f08ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::push_back(GameCore::Definition::Unit const*)@plt>
    0x2271445: jmp    2271410
    0x2271447: mov    rdi,QWORD PTR [r15]
    0x227144a: mov    rsi,r13
    0x227144d: call   1f601c0 <GameCore::Definition::TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    0x2271452: mov    rax,QWORD PTR [rbx]
    0x2271455: mov    rdi,rbx
    0x2271458: call   QWORD PTR [rax+0x38]
    0x227145b: mov    rdi,r13
    0x227145e: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2271463: add    r15,0x8
    0x2271467: cmp    r15,r12
    0x227146a: jne    22713df
    0x2271470: mov    rdi,rbx
    0x2271473: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271478: add    rsp,0x18
    0x227147c: pop    rbx
    0x227147d: pop    r12
    0x227147f: pop    r13
    0x2271481: pop    r14
    0x2271483: pop    r15
    0x2271485: pop    rbp
    0x2271486: ret
    0x2271487: jmp    227148d
    0x2271489: jmp    227148d
    0x227148b: jmp    227148d
    0x227148d: mov    r14,rax
    0x2271490: mov    rdi,rsp
    0x2271493: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2271498: mov    rdi,rbx
    0x227149b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22714a0: mov    rdi,r14
    0x22714a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2271380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyObsoleteTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
// XP2 pending 0x22714b0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyObsoleteTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x22714b0: push   rbp
    0x22714b1: push   r15
    0x22714b3: push   r14
    0x22714b5: push   r13
    0x22714b7: push   r12
    0x22714b9: push   rbx
    0x22714ba: sub    rsp,0x18
    0x22714be: mov    r14,rdx
    0x22714c1: mov    r12,rsi
    0x22714c4: mov    rbx,rdi
    0x22714c7: mov    rax,QWORD PTR [rbx]
    0x22714ca: mov    r15,QWORD PTR [rax+0x18]
    0x22714ce: call   1f06f00 <GameCore::Definition::TechnologyObsoleteTechCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22714d3: mov    edx,0xffffffff
    0x22714d8: mov    rdi,rbx
    0x22714db: mov    rsi,rax
    0x22714de: call   r15
    0x22714e1: mov    rbx,rax
    0x22714e4: test   rbx,rbx
    0x22714e7: je     22715a8
    0x22714ed: mov    rdi,r12
    0x22714f0: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x22714f5: mov    r15,rax
    0x22714f8: mov    rdi,r12
    0x22714fb: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x2271500: mov    r12,rax
    0x2271503: cmp    r15,r12
    0x2271506: je     22715a0
    0x227150c: mov    r13,rsp
    0x227150f: mov    rdi,r13
    0x2271512: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x2271517: mov    rax,QWORD PTR [rbx]
    0x227151a: mov    rbp,QWORD PTR [rax+0x68]
    0x227151e: mov    rdi,QWORD PTR [r15]
    0x2271521: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x2271526: mov    esi,0x1
    0x227152b: mov    rdi,rbx
    0x227152e: mov    edx,eax
    0x2271530: call   rbp
    0x2271532: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2271540: mov    rax,QWORD PTR [rbx]
    0x2271543: mov    rdi,rbx
    0x2271546: call   QWORD PTR [rax+0x20]
    0x2271549: test   al,al
    0x227154b: je     2271577
    0x227154d: mov    rax,QWORD PTR [rbx]
    0x2271550: xor    esi,esi
    0x2271552: mov    rdi,rbx
    0x2271555: call   QWORD PTR [rax+0xf8]
    0x227155b: mov    rdi,r14
    0x227155e: mov    esi,eax
    0x2271560: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2271565: test   rax,rax
    0x2271568: je     2271540
    0x227156a: mov    rdi,r13
    0x227156d: mov    rsi,rax
    0x2271570: call   1f08ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::push_back(GameCore::Definition::Unit const*)@plt>
    0x2271575: jmp    2271540
    0x2271577: mov    rdi,QWORD PTR [r15]
    0x227157a: mov    rsi,r13
    0x227157d: call   1ee4e50 <GameCore::Definition::TechnologyObsoleteTechCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    0x2271582: mov    rax,QWORD PTR [rbx]
    0x2271585: mov    rdi,rbx
    0x2271588: call   QWORD PTR [rax+0x38]
    0x227158b: mov    rdi,r13
    0x227158e: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2271593: add    r15,0x8
    0x2271597: cmp    r15,r12
    0x227159a: jne    227150f
    0x22715a0: mov    rdi,rbx
    0x22715a3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22715a8: add    rsp,0x18
    0x22715ac: pop    rbx
    0x22715ad: pop    r12
    0x22715af: pop    r13
    0x22715b1: pop    r14
    0x22715b3: pop    r15
    0x22715b5: pop    rbp
    0x22715b6: ret
    0x22715b7: jmp    22715bd
    0x22715b9: jmp    22715bd
    0x22715bb: jmp    22715bd
    0x22715bd: mov    r14,rax
    0x22715c0: mov    rdi,rsp
    0x22715c3: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x22715c8: mov    rdi,rbx
    0x22715cb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22715d0: mov    rdi,r14
    0x22715d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22714b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> >
// XP2 pending 0x22715e0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & referencedDefinitions) {
    /* XP2 assembly
    0x22715e0: push   rbp
    0x22715e1: push   r15
    0x22715e3: push   r14
    0x22715e5: push   r13
    0x22715e7: push   r12
    0x22715e9: push   rbx
    0x22715ea: sub    rsp,0x18
    0x22715ee: mov    r14,rdx
    0x22715f1: mov    r12,rsi
    0x22715f4: mov    rbx,rdi
    0x22715f7: mov    rax,QWORD PTR [rbx]
    0x22715fa: mov    r15,QWORD PTR [rax+0x18]
    0x22715fe: call   1e56f10 <GameCore::Definition::TechnologyPolicyCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2271603: mov    edx,0xffffffff
    0x2271608: mov    rdi,rbx
    0x227160b: mov    rsi,rax
    0x227160e: call   r15
    0x2271611: mov    rbx,rax
    0x2271614: test   rbx,rbx
    0x2271617: je     22716d8
    0x227161d: mov    rdi,r12
    0x2271620: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x2271625: mov    r15,rax
    0x2271628: mov    rdi,r12
    0x227162b: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x2271630: mov    r12,rax
    0x2271633: cmp    r15,r12
    0x2271636: je     22716d0
    0x227163c: mov    r13,rsp
    0x227163f: mov    rdi,r13
    0x2271642: call   1f87c80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::DefinitionReferenceCollection()@plt>
    0x2271647: mov    rax,QWORD PTR [rbx]
    0x227164a: mov    rbp,QWORD PTR [rax+0x68]
    0x227164e: mov    rdi,QWORD PTR [r15]
    0x2271651: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x2271656: mov    esi,0x1
    0x227165b: mov    rdi,rbx
    0x227165e: mov    edx,eax
    0x2271660: call   rbp
    0x2271662: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2271670: mov    rax,QWORD PTR [rbx]
    0x2271673: mov    rdi,rbx
    0x2271676: call   QWORD PTR [rax+0x20]
    0x2271679: test   al,al
    0x227167b: je     22716a7
    0x227167d: mov    rax,QWORD PTR [rbx]
    0x2271680: xor    esi,esi
    0x2271682: mov    rdi,rbx
    0x2271685: call   QWORD PTR [rax+0xf8]
    0x227168b: mov    rdi,r14
    0x227168e: mov    esi,eax
    0x2271690: call   1f34410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::AtRow(int) const@plt>
    0x2271695: test   rax,rax
    0x2271698: je     2271670
    0x227169a: mov    rdi,r13
    0x227169d: mov    rsi,rax
    0x22716a0: call   1e0d640 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::push_back(GameCore::Definition::Policy const*)@plt>
    0x22716a5: jmp    2271670
    0x22716a7: mov    rdi,QWORD PTR [r15]
    0x22716aa: mov    rsi,r13
    0x22716ad: call   1e42a90 <GameCore::Definition::TechnologyPolicyCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>&&)@plt>
    0x22716b2: mov    rax,QWORD PTR [rbx]
    0x22716b5: mov    rdi,rbx
    0x22716b8: call   QWORD PTR [rax+0x38]
    0x22716bb: mov    rdi,r13
    0x22716be: call   1e3b950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::~DefinitionReferenceCollection()@plt>
    0x22716c3: add    r15,0x8
    0x22716c7: cmp    r15,r12
    0x22716ca: jne    227163f
    0x22716d0: mov    rdi,rbx
    0x22716d3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22716d8: add    rsp,0x18
    0x22716dc: pop    rbx
    0x22716dd: pop    r12
    0x22716df: pop    r13
    0x22716e1: pop    r14
    0x22716e3: pop    r15
    0x22716e5: pop    rbp
    0x22716e6: ret
    0x22716e7: jmp    22716ed
    0x22716e9: jmp    22716ed
    0x22716eb: jmp    22716ed
    0x22716ed: mov    r14,rax
    0x22716f0: mov    rdi,rsp
    0x22716f3: call   1e3b950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::~DefinitionReferenceCollection()@plt>
    0x22716f8: mov    rdi,rbx
    0x22716fb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271700: mov    rdi,r14
    0x2271703: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22715e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyPrereqTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq> >
// XP2 pending 0x2271710
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyPrereqTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> & referencedDefinitions) {
    /* XP2 assembly
    0x2271710: push   rbp
    0x2271711: push   r15
    0x2271713: push   r14
    0x2271715: push   r13
    0x2271717: push   r12
    0x2271719: push   rbx
    0x227171a: sub    rsp,0x18
    0x227171e: mov    r14,rdx
    0x2271721: mov    r12,rsi
    0x2271724: mov    rbx,rdi
    0x2271727: mov    rax,QWORD PTR [rbx]
    0x227172a: mov    r15,QWORD PTR [rax+0x18]
    0x227172e: call   1f0f500 <GameCore::Definition::TechnologyPrereqTechCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2271733: mov    edx,0xffffffff
    0x2271738: mov    rdi,rbx
    0x227173b: mov    rsi,rax
    0x227173e: call   r15
    0x2271741: mov    rbx,rax
    0x2271744: test   rbx,rbx
    0x2271747: je     2271808
    0x227174d: mov    rdi,r12
    0x2271750: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x2271755: mov    r15,rax
    0x2271758: mov    rdi,r12
    0x227175b: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x2271760: mov    r12,rax
    0x2271763: cmp    r15,r12
    0x2271766: je     2271800
    0x227176c: mov    r13,rsp
    0x227176f: mov    rdi,r13
    0x2271772: call   1fb2c40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::DefinitionReferenceCollection()@plt>
    0x2271777: mov    rax,QWORD PTR [rbx]
    0x227177a: mov    rbp,QWORD PTR [rax+0x68]
    0x227177e: mov    rdi,QWORD PTR [r15]
    0x2271781: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x2271786: mov    esi,0x1
    0x227178b: mov    rdi,rbx
    0x227178e: mov    edx,eax
    0x2271790: call   rbp
    0x2271792: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22717a0: mov    rax,QWORD PTR [rbx]
    0x22717a3: mov    rdi,rbx
    0x22717a6: call   QWORD PTR [rax+0x20]
    0x22717a9: test   al,al
    0x22717ab: je     22717d7
    0x22717ad: mov    rax,QWORD PTR [rbx]
    0x22717b0: xor    esi,esi
    0x22717b2: mov    rdi,rbx
    0x22717b5: call   QWORD PTR [rax+0xf8]
    0x22717bb: mov    rdi,r14
    0x22717be: mov    esi,eax
    0x22717c0: call   1e6c750 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::AtRow(int) const@plt>
    0x22717c5: test   rax,rax
    0x22717c8: je     22717a0
    0x22717ca: mov    rdi,r13
    0x22717cd: mov    rsi,rax
    0x22717d0: call   1f9f280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::push_back(GameCore::Definition::TechnologyPrereq const*)@plt>
    0x22717d5: jmp    22717a0
    0x22717d7: mov    rdi,QWORD PTR [r15]
    0x22717da: mov    rsi,r13
    0x22717dd: call   1ec94e0 <GameCore::Definition::TechnologyPrereqTechCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>&&)@plt>
    0x22717e2: mov    rax,QWORD PTR [rbx]
    0x22717e5: mov    rdi,rbx
    0x22717e8: call   QWORD PTR [rax+0x38]
    0x22717eb: mov    rdi,r13
    0x22717ee: call   1ebdb30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::~DefinitionReferenceCollection()@plt>
    0x22717f3: add    r15,0x8
    0x22717f7: cmp    r15,r12
    0x22717fa: jne    227176f
    0x2271800: mov    rdi,rbx
    0x2271803: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271808: add    rsp,0x18
    0x227180c: pop    rbx
    0x227180d: pop    r12
    0x227180f: pop    r13
    0x2271811: pop    r14
    0x2271813: pop    r15
    0x2271815: pop    rbp
    0x2271816: ret
    0x2271817: jmp    227181d
    0x2271819: jmp    227181d
    0x227181b: jmp    227181d
    0x227181d: mov    r14,rax
    0x2271820: mov    rdi,rsp
    0x2271823: call   1ebdb30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::~DefinitionReferenceCollection()@plt>
    0x2271828: mov    rdi,rbx
    0x227182b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271830: mov    rdi,r14
    0x2271833: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2271710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> >
// XP2 pending 0x2271840
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & referencedDefinitions) {
    /* XP2 assembly
    0x2271840: push   rbp
    0x2271841: push   r15
    0x2271843: push   r14
    0x2271845: push   r13
    0x2271847: push   r12
    0x2271849: push   rbx
    0x227184a: sub    rsp,0x18
    0x227184e: mov    r14,rdx
    0x2271851: mov    r12,rsi
    0x2271854: mov    rbx,rdi
    0x2271857: mov    rax,QWORD PTR [rbx]
    0x227185a: mov    r15,QWORD PTR [rax+0x18]
    0x227185e: call   1eb3500 <GameCore::Definition::TechnologyProjectCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2271863: mov    edx,0xffffffff
    0x2271868: mov    rdi,rbx
    0x227186b: mov    rsi,rax
    0x227186e: call   r15
    0x2271871: mov    rbx,rax
    0x2271874: test   rbx,rbx
    0x2271877: je     2271938
    0x227187d: mov    rdi,r12
    0x2271880: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x2271885: mov    r15,rax
    0x2271888: mov    rdi,r12
    0x227188b: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x2271890: mov    r12,rax
    0x2271893: cmp    r15,r12
    0x2271896: je     2271930
    0x227189c: mov    r13,rsp
    0x227189f: mov    rdi,r13
    0x22718a2: call   1f35480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::DefinitionReferenceCollection()@plt>
    0x22718a7: mov    rax,QWORD PTR [rbx]
    0x22718aa: mov    rbp,QWORD PTR [rax+0x68]
    0x22718ae: mov    rdi,QWORD PTR [r15]
    0x22718b1: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x22718b6: mov    esi,0x1
    0x22718bb: mov    rdi,rbx
    0x22718be: mov    edx,eax
    0x22718c0: call   rbp
    0x22718c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22718d0: mov    rax,QWORD PTR [rbx]
    0x22718d3: mov    rdi,rbx
    0x22718d6: call   QWORD PTR [rax+0x20]
    0x22718d9: test   al,al
    0x22718db: je     2271907
    0x22718dd: mov    rax,QWORD PTR [rbx]
    0x22718e0: xor    esi,esi
    0x22718e2: mov    rdi,rbx
    0x22718e5: call   QWORD PTR [rax+0xf8]
    0x22718eb: mov    rdi,r14
    0x22718ee: mov    esi,eax
    0x22718f0: call   1f54170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::AtRow(int) const@plt>
    0x22718f5: test   rax,rax
    0x22718f8: je     22718d0
    0x22718fa: mov    rdi,r13
    0x22718fd: mov    rsi,rax
    0x2271900: call   1eb8390 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::push_back(GameCore::Definition::Project const*)@plt>
    0x2271905: jmp    22718d0
    0x2271907: mov    rdi,QWORD PTR [r15]
    0x227190a: mov    rsi,r13
    0x227190d: call   1fb3a20 <GameCore::Definition::TechnologyProjectCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>&&)@plt>
    0x2271912: mov    rax,QWORD PTR [rbx]
    0x2271915: mov    rdi,rbx
    0x2271918: call   QWORD PTR [rax+0x38]
    0x227191b: mov    rdi,r13
    0x227191e: call   1e58300 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::~DefinitionReferenceCollection()@plt>
    0x2271923: add    r15,0x8
    0x2271927: cmp    r15,r12
    0x227192a: jne    227189f
    0x2271930: mov    rdi,rbx
    0x2271933: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271938: add    rsp,0x18
    0x227193c: pop    rbx
    0x227193d: pop    r12
    0x227193f: pop    r13
    0x2271941: pop    r14
    0x2271943: pop    r15
    0x2271945: pop    rbp
    0x2271946: ret
    0x2271947: jmp    227194d
    0x2271949: jmp    227194d
    0x227194b: jmp    227194d
    0x227194d: mov    r14,rax
    0x2271950: mov    rdi,rsp
    0x2271953: call   1e58300 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::~DefinitionReferenceCollection()@plt>
    0x2271958: mov    rdi,rbx
    0x227195b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271960: mov    rdi,r14
    0x2271963: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2271840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
// XP2 pending 0x2271970
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2271970: push   rbp
    0x2271971: push   r15
    0x2271973: push   r14
    0x2271975: push   r13
    0x2271977: push   r12
    0x2271979: push   rbx
    0x227197a: sub    rsp,0x18
    0x227197e: mov    r14,rdx
    0x2271981: mov    r12,rsi
    0x2271984: mov    rbx,rdi
    0x2271987: mov    rax,QWORD PTR [rbx]
    0x227198a: mov    r15,QWORD PTR [rax+0x18]
    0x227198e: call   1ed60f0 <GameCore::Definition::TechnologyUnitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2271993: mov    edx,0xffffffff
    0x2271998: mov    rdi,rbx
    0x227199b: mov    rsi,rax
    0x227199e: call   r15
    0x22719a1: mov    rbx,rax
    0x22719a4: test   rbx,rbx
    0x22719a7: je     2271a68
    0x22719ad: mov    rdi,r12
    0x22719b0: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x22719b5: mov    r15,rax
    0x22719b8: mov    rdi,r12
    0x22719bb: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x22719c0: mov    r12,rax
    0x22719c3: cmp    r15,r12
    0x22719c6: je     2271a60
    0x22719cc: mov    r13,rsp
    0x22719cf: mov    rdi,r13
    0x22719d2: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x22719d7: mov    rax,QWORD PTR [rbx]
    0x22719da: mov    rbp,QWORD PTR [rax+0x68]
    0x22719de: mov    rdi,QWORD PTR [r15]
    0x22719e1: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x22719e6: mov    esi,0x1
    0x22719eb: mov    rdi,rbx
    0x22719ee: mov    edx,eax
    0x22719f0: call   rbp
    0x22719f2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2271a00: mov    rax,QWORD PTR [rbx]
    0x2271a03: mov    rdi,rbx
    0x2271a06: call   QWORD PTR [rax+0x20]
    0x2271a09: test   al,al
    0x2271a0b: je     2271a37
    0x2271a0d: mov    rax,QWORD PTR [rbx]
    0x2271a10: xor    esi,esi
    0x2271a12: mov    rdi,rbx
    0x2271a15: call   QWORD PTR [rax+0xf8]
    0x2271a1b: mov    rdi,r14
    0x2271a1e: mov    esi,eax
    0x2271a20: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2271a25: test   rax,rax
    0x2271a28: je     2271a00
    0x2271a2a: mov    rdi,r13
    0x2271a2d: mov    rsi,rax
    0x2271a30: call   1f08ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::push_back(GameCore::Definition::Unit const*)@plt>
    0x2271a35: jmp    2271a00
    0x2271a37: mov    rdi,QWORD PTR [r15]
    0x2271a3a: mov    rsi,r13
    0x2271a3d: call   1f05b00 <GameCore::Definition::TechnologyUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    0x2271a42: mov    rax,QWORD PTR [rbx]
    0x2271a45: mov    rdi,rbx
    0x2271a48: call   QWORD PTR [rax+0x38]
    0x2271a4b: mov    rdi,r13
    0x2271a4e: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2271a53: add    r15,0x8
    0x2271a57: cmp    r15,r12
    0x2271a5a: jne    22719cf
    0x2271a60: mov    rdi,rbx
    0x2271a63: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271a68: add    rsp,0x18
    0x2271a6c: pop    rbx
    0x2271a6d: pop    r12
    0x2271a6f: pop    r13
    0x2271a71: pop    r14
    0x2271a73: pop    r15
    0x2271a75: pop    rbp
    0x2271a76: ret
    0x2271a77: jmp    2271a7d
    0x2271a79: jmp    2271a7d
    0x2271a7b: jmp    2271a7d
    0x2271a7d: mov    r14,rax
    0x2271a80: mov    rdi,rsp
    0x2271a83: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2271a88: mov    rdi,rbx
    0x2271a8b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271a90: mov    rdi,r14
    0x2271a93: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2271970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainClassTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
// XP2 pending 0x22726b0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainClassTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x22726b0: push   rbp
    0x22726b1: push   r15
    0x22726b3: push   r14
    0x22726b5: push   r13
    0x22726b7: push   r12
    0x22726b9: push   rbx
    0x22726ba: sub    rsp,0x18
    0x22726be: mov    r14,rdx
    0x22726c1: mov    r12,rsi
    0x22726c4: mov    rbx,rdi
    0x22726c7: mov    rax,QWORD PTR [rbx]
    0x22726ca: mov    r15,QWORD PTR [rax+0x18]
    0x22726ce: call   1e56880 <GameCore::Definition::TerrainClassTerrainsPropertyBuilder::GetPropertySql()@plt>
    0x22726d3: mov    edx,0xffffffff
    0x22726d8: mov    rdi,rbx
    0x22726db: mov    rsi,rax
    0x22726de: call   r15
    0x22726e1: mov    rbx,rax
    0x22726e4: test   rbx,rbx
    0x22726e7: je     22727a8
    0x22726ed: mov    rdi,r12
    0x22726f0: call   1f283f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::begin()@plt>
    0x22726f5: mov    r15,rax
    0x22726f8: mov    rdi,r12
    0x22726fb: call   1f41720 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::end()@plt>
    0x2272700: mov    r12,rax
    0x2272703: cmp    r15,r12
    0x2272706: je     22727a0
    0x227270c: mov    r13,rsp
    0x227270f: mov    rdi,r13
    0x2272712: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x2272717: mov    rax,QWORD PTR [rbx]
    0x227271a: mov    rbp,QWORD PTR [rax+0x68]
    0x227271e: mov    rdi,QWORD PTR [r15]
    0x2272721: call   1ebd590 <GameCore::Definition::TerrainClass::GetDatabaseRowId() const@plt>
    0x2272726: mov    esi,0x1
    0x227272b: mov    rdi,rbx
    0x227272e: mov    edx,eax
    0x2272730: call   rbp
    0x2272732: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2272740: mov    rax,QWORD PTR [rbx]
    0x2272743: mov    rdi,rbx
    0x2272746: call   QWORD PTR [rax+0x20]
    0x2272749: test   al,al
    0x227274b: je     2272777
    0x227274d: mov    rax,QWORD PTR [rbx]
    0x2272750: xor    esi,esi
    0x2272752: mov    rdi,rbx
    0x2272755: call   QWORD PTR [rax+0xf8]
    0x227275b: mov    rdi,r14
    0x227275e: mov    esi,eax
    0x2272760: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x2272765: test   rax,rax
    0x2272768: je     2272740
    0x227276a: mov    rdi,r13
    0x227276d: mov    rsi,rax
    0x2272770: call   1f74210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::push_back(GameCore::Definition::Terrain const*)@plt>
    0x2272775: jmp    2272740
    0x2272777: mov    rdi,QWORD PTR [r15]
    0x227277a: mov    rsi,r13
    0x227277d: call   1ec9a90 <GameCore::Definition::TerrainClassTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::TerrainClass*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    0x2272782: mov    rax,QWORD PTR [rbx]
    0x2272785: mov    rdi,rbx
    0x2272788: call   QWORD PTR [rax+0x38]
    0x227278b: mov    rdi,r13
    0x227278e: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x2272793: add    r15,0x8
    0x2272797: cmp    r15,r12
    0x227279a: jne    227270f
    0x22727a0: mov    rdi,rbx
    0x22727a3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22727a8: add    rsp,0x18
    0x22727ac: pop    rbx
    0x22727ad: pop    r12
    0x22727af: pop    r13
    0x22727b1: pop    r14
    0x22727b3: pop    r15
    0x22727b5: pop    rbp
    0x22727b6: ret
    0x22727b7: jmp    22727bd
    0x22727b9: jmp    22727bd
    0x22727bb: jmp    22727bd
    0x22727bd: mov    r14,rax
    0x22727c0: mov    rdi,rsp
    0x22727c3: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x22727c8: mov    rdi,rbx
    0x22727cb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22727d0: mov    rdi,r14
    0x22727d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22726b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >
// XP2 pending 0x2272040
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> & referencedDefinitions) {
    /* XP2 assembly
    0x2272040: push   rbp
    0x2272041: push   r15
    0x2272043: push   r14
    0x2272045: push   r13
    0x2272047: push   r12
    0x2272049: push   rbx
    0x227204a: sub    rsp,0x18
    0x227204e: mov    r14,rdx
    0x2272051: mov    r12,rsi
    0x2272054: mov    rbx,rdi
    0x2272057: mov    rax,QWORD PTR [rbx]
    0x227205a: mov    r15,QWORD PTR [rax+0x18]
    0x227205e: call   1f8fe80 <GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2272063: mov    edx,0xffffffff
    0x2272068: mov    rdi,rbx
    0x227206b: mov    rsi,rax
    0x227206e: call   r15
    0x2272071: mov    rbx,rax
    0x2272074: test   rbx,rbx
    0x2272077: je     2272138
    0x227207d: mov    rdi,r12
    0x2272080: call   1e0d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::begin()@plt>
    0x2272085: mov    r15,rax
    0x2272088: mov    rdi,r12
    0x227208b: call   1e7c570 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::end()@plt>
    0x2272090: mov    r12,rax
    0x2272093: cmp    r15,r12
    0x2272096: je     2272130
    0x227209c: mov    r13,rsp
    0x227209f: mov    rdi,r13
    0x22720a2: call   1e7eb80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::DefinitionReferenceCollection()@plt>
    0x22720a7: mov    rax,QWORD PTR [rbx]
    0x22720aa: mov    rbp,QWORD PTR [rax+0x68]
    0x22720ae: mov    rdi,QWORD PTR [r15]
    0x22720b1: call   1faae80 <GameCore::Definition::Terrain::GetDatabaseRowId() const@plt>
    0x22720b6: mov    esi,0x1
    0x22720bb: mov    rdi,rbx
    0x22720be: mov    edx,eax
    0x22720c0: call   rbp
    0x22720c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22720d0: mov    rax,QWORD PTR [rbx]
    0x22720d3: mov    rdi,rbx
    0x22720d6: call   QWORD PTR [rax+0x20]
    0x22720d9: test   al,al
    0x22720db: je     2272107
    0x22720dd: mov    rax,QWORD PTR [rbx]
    0x22720e0: xor    esi,esi
    0x22720e2: mov    rdi,rbx
    0x22720e5: call   QWORD PTR [rax+0xf8]
    0x22720eb: mov    rdi,r14
    0x22720ee: mov    esi,eax
    0x22720f0: call   1f73af0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::AtRow(int) const@plt>
    0x22720f5: test   rax,rax
    0x22720f8: je     22720d0
    0x22720fa: mov    rdi,r13
    0x22720fd: mov    rsi,rax
    0x2272100: call   1f925b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::push_back(GameCore::Definition::Improvement_ValidAdjacentTerrain const*)@plt>
    0x2272105: jmp    22720d0
    0x2272107: mov    rdi,QWORD PTR [r15]
    0x227210a: mov    rsi,r13
    0x227210d: call   1f29c60 <GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Terrain*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&&)@plt>
    0x2272112: mov    rax,QWORD PTR [rbx]
    0x2272115: mov    rdi,rbx
    0x2272118: call   QWORD PTR [rax+0x38]
    0x227211b: mov    rdi,r13
    0x227211e: call   1e4ef10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::~DefinitionReferenceCollection()@plt>
    0x2272123: add    r15,0x8
    0x2272127: cmp    r15,r12
    0x227212a: jne    227209f
    0x2272130: mov    rdi,rbx
    0x2272133: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272138: add    rsp,0x18
    0x227213c: pop    rbx
    0x227213d: pop    r12
    0x227213f: pop    r13
    0x2272141: pop    r14
    0x2272143: pop    r15
    0x2272145: pop    rbp
    0x2272146: ret
    0x2272147: jmp    227214d
    0x2272149: jmp    227214d
    0x227214b: jmp    227214d
    0x227214d: mov    r14,rax
    0x2272150: mov    rdi,rsp
    0x2272153: call   1e4ef10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::~DefinitionReferenceCollection()@plt>
    0x2272158: mov    rdi,rbx
    0x227215b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272160: mov    rdi,r14
    0x2272163: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2272040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain> >
// XP2 pending 0x2272170
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> & referencedDefinitions) {
    /* XP2 assembly
    0x2272170: push   rbp
    0x2272171: push   r15
    0x2272173: push   r14
    0x2272175: push   r13
    0x2272177: push   r12
    0x2272179: push   rbx
    0x227217a: sub    rsp,0x18
    0x227217e: mov    r14,rdx
    0x2272181: mov    r12,rsi
    0x2272184: mov    rbx,rdi
    0x2272187: mov    rax,QWORD PTR [rbx]
    0x227218a: mov    r15,QWORD PTR [rax+0x18]
    0x227218e: call   1ece730 <GameCore::Definition::TerrainImprovementCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2272193: mov    edx,0xffffffff
    0x2272198: mov    rdi,rbx
    0x227219b: mov    rsi,rax
    0x227219e: call   r15
    0x22721a1: mov    rbx,rax
    0x22721a4: test   rbx,rbx
    0x22721a7: je     2272268
    0x22721ad: mov    rdi,r12
    0x22721b0: call   1e0d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::begin()@plt>
    0x22721b5: mov    r15,rax
    0x22721b8: mov    rdi,r12
    0x22721bb: call   1e7c570 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::end()@plt>
    0x22721c0: mov    r12,rax
    0x22721c3: cmp    r15,r12
    0x22721c6: je     2272260
    0x22721cc: mov    r13,rsp
    0x22721cf: mov    rdi,r13
    0x22721d2: call   1e8ba40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::DefinitionReferenceCollection()@plt>
    0x22721d7: mov    rax,QWORD PTR [rbx]
    0x22721da: mov    rbp,QWORD PTR [rax+0x68]
    0x22721de: mov    rdi,QWORD PTR [r15]
    0x22721e1: call   1faae80 <GameCore::Definition::Terrain::GetDatabaseRowId() const@plt>
    0x22721e6: mov    esi,0x1
    0x22721eb: mov    rdi,rbx
    0x22721ee: mov    edx,eax
    0x22721f0: call   rbp
    0x22721f2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2272200: mov    rax,QWORD PTR [rbx]
    0x2272203: mov    rdi,rbx
    0x2272206: call   QWORD PTR [rax+0x20]
    0x2272209: test   al,al
    0x227220b: je     2272237
    0x227220d: mov    rax,QWORD PTR [rbx]
    0x2272210: xor    esi,esi
    0x2272212: mov    rdi,rbx
    0x2272215: call   QWORD PTR [rax+0xf8]
    0x227221b: mov    rdi,r14
    0x227221e: mov    esi,eax
    0x2272220: call   1e86590 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::AtRow(int) const@plt>
    0x2272225: test   rax,rax
    0x2272228: je     2272200
    0x227222a: mov    rdi,r13
    0x227222d: mov    rsi,rax
    0x2272230: call   1f338b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::push_back(GameCore::Definition::Improvement_ValidTerrain const*)@plt>
    0x2272235: jmp    2272200
    0x2272237: mov    rdi,QWORD PTR [r15]
    0x227223a: mov    rsi,r13
    0x227223d: call   1f82f20 <GameCore::Definition::TerrainImprovementCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Terrain*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>&&)@plt>
    0x2272242: mov    rax,QWORD PTR [rbx]
    0x2272245: mov    rdi,rbx
    0x2272248: call   QWORD PTR [rax+0x38]
    0x227224b: mov    rdi,r13
    0x227224e: call   1f201b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::~DefinitionReferenceCollection()@plt>
    0x2272253: add    r15,0x8
    0x2272257: cmp    r15,r12
    0x227225a: jne    22721cf
    0x2272260: mov    rdi,rbx
    0x2272263: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272268: add    rsp,0x18
    0x227226c: pop    rbx
    0x227226d: pop    r12
    0x227226f: pop    r13
    0x2272271: pop    r14
    0x2272273: pop    r15
    0x2272275: pop    rbp
    0x2272276: ret
    0x2272277: jmp    227227d
    0x2272279: jmp    227227d
    0x227227b: jmp    227227d
    0x227227d: mov    r14,rax
    0x2272280: mov    rdi,rsp
    0x2272283: call   1f201b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::~DefinitionReferenceCollection()@plt>
    0x2272288: mov    rdi,rbx
    0x227228b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272290: mov    rdi,r14
    0x2272293: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2272170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> >
// XP2 pending 0x22722a0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> & referencedDefinitions) {
    /* XP2 assembly
    0x22722a0: push   rbp
    0x22722a1: push   r15
    0x22722a3: push   r14
    0x22722a5: push   r13
    0x22722a7: push   r12
    0x22722a9: push   rbx
    0x22722aa: sub    rsp,0x18
    0x22722ae: mov    r14,rdx
    0x22722b1: mov    r12,rsi
    0x22722b4: mov    rbx,rdi
    0x22722b7: mov    rax,QWORD PTR [rbx]
    0x22722ba: mov    r15,QWORD PTR [rax+0x18]
    0x22722be: call   1e9a560 <GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22722c3: mov    edx,0xffffffff
    0x22722c8: mov    rdi,rbx
    0x22722cb: mov    rsi,rax
    0x22722ce: call   r15
    0x22722d1: mov    rbx,rax
    0x22722d4: test   rbx,rbx
    0x22722d7: je     2272398
    0x22722dd: mov    rdi,r12
    0x22722e0: call   1e0d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::begin()@plt>
    0x22722e5: mov    r15,rax
    0x22722e8: mov    rdi,r12
    0x22722eb: call   1e7c570 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::end()@plt>
    0x22722f0: mov    r12,rax
    0x22722f3: cmp    r15,r12
    0x22722f6: je     2272390
    0x22722fc: mov    r13,rsp
    0x22722ff: mov    rdi,r13
    0x2272302: call   1e839c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::DefinitionReferenceCollection()@plt>
    0x2272307: mov    rax,QWORD PTR [rbx]
    0x227230a: mov    rbp,QWORD PTR [rax+0x68]
    0x227230e: mov    rdi,QWORD PTR [r15]
    0x2272311: call   1faae80 <GameCore::Definition::Terrain::GetDatabaseRowId() const@plt>
    0x2272316: mov    esi,0x1
    0x227231b: mov    rdi,rbx
    0x227231e: mov    edx,eax
    0x2272320: call   rbp
    0x2272322: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2272330: mov    rax,QWORD PTR [rbx]
    0x2272333: mov    rdi,rbx
    0x2272336: call   QWORD PTR [rax+0x20]
    0x2272339: test   al,al
    0x227233b: je     2272367
    0x227233d: mov    rax,QWORD PTR [rbx]
    0x2272340: xor    esi,esi
    0x2272342: mov    rdi,rbx
    0x2272345: call   QWORD PTR [rax+0xf8]
    0x227234b: mov    rdi,r14
    0x227234e: mov    esi,eax
    0x2272350: call   1f64f90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::AtRow(int) const@plt>
    0x2272355: test   rax,rax
    0x2272358: je     2272330
    0x227235a: mov    rdi,r13
    0x227235d: mov    rsi,rax
    0x2272360: call   1e8b390 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::push_back(GameCore::Definition::StartBiasTerrain const*)@plt>
    0x2272365: jmp    2272330
    0x2272367: mov    rdi,QWORD PTR [r15]
    0x227236a: mov    rsi,r13
    0x227236d: call   1f5a520 <GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Terrain*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>&&)@plt>
    0x2272372: mov    rax,QWORD PTR [rbx]
    0x2272375: mov    rdi,rbx
    0x2272378: call   QWORD PTR [rax+0x38]
    0x227237b: mov    rdi,r13
    0x227237e: call   1e9a980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::~DefinitionReferenceCollection()@plt>
    0x2272383: add    r15,0x8
    0x2272387: cmp    r15,r12
    0x227238a: jne    22722ff
    0x2272390: mov    rdi,rbx
    0x2272393: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272398: add    rsp,0x18
    0x227239c: pop    rbx
    0x227239d: pop    r12
    0x227239f: pop    r13
    0x22723a1: pop    r14
    0x22723a3: pop    r15
    0x22723a5: pop    rbp
    0x22723a6: ret
    0x22723a7: jmp    22723ad
    0x22723a9: jmp    22723ad
    0x22723ab: jmp    22723ad
    0x22723ad: mov    r14,rax
    0x22723b0: mov    rdi,rsp
    0x22723b3: call   1e9a980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::~DefinitionReferenceCollection()@plt>
    0x22723b8: mov    rdi,rbx
    0x22723bb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22723c0: mov    rdi,r14
    0x22723c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22722a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainTerrainClassesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass> >
// XP2 pending 0x22723d0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainTerrainClassesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> & referencedDefinitions) {
    /* XP2 assembly
    0x22723d0: push   rbp
    0x22723d1: push   r15
    0x22723d3: push   r14
    0x22723d5: push   r13
    0x22723d7: push   r12
    0x22723d9: push   rbx
    0x22723da: sub    rsp,0x18
    0x22723de: mov    r14,rdx
    0x22723e1: mov    r12,rsi
    0x22723e4: mov    rbx,rdi
    0x22723e7: mov    rax,QWORD PTR [rbx]
    0x22723ea: mov    r15,QWORD PTR [rax+0x18]
    0x22723ee: call   1edbae0 <GameCore::Definition::TerrainTerrainClassesPropertyBuilder::GetPropertySql()@plt>
    0x22723f3: mov    edx,0xffffffff
    0x22723f8: mov    rdi,rbx
    0x22723fb: mov    rsi,rax
    0x22723fe: call   r15
    0x2272401: mov    rbx,rax
    0x2272404: test   rbx,rbx
    0x2272407: je     22724c8
    0x227240d: mov    rdi,r12
    0x2272410: call   1e0d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::begin()@plt>
    0x2272415: mov    r15,rax
    0x2272418: mov    rdi,r12
    0x227241b: call   1e7c570 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::end()@plt>
    0x2272420: mov    r12,rax
    0x2272423: cmp    r15,r12
    0x2272426: je     22724c0
    0x227242c: mov    r13,rsp
    0x227242f: mov    rdi,r13
    0x2272432: call   1f3da40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::DefinitionReferenceCollection()@plt>
    0x2272437: mov    rax,QWORD PTR [rbx]
    0x227243a: mov    rbp,QWORD PTR [rax+0x68]
    0x227243e: mov    rdi,QWORD PTR [r15]
    0x2272441: call   1faae80 <GameCore::Definition::Terrain::GetDatabaseRowId() const@plt>
    0x2272446: mov    esi,0x1
    0x227244b: mov    rdi,rbx
    0x227244e: mov    edx,eax
    0x2272450: call   rbp
    0x2272452: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2272460: mov    rax,QWORD PTR [rbx]
    0x2272463: mov    rdi,rbx
    0x2272466: call   QWORD PTR [rax+0x20]
    0x2272469: test   al,al
    0x227246b: je     2272497
    0x227246d: mov    rax,QWORD PTR [rbx]
    0x2272470: xor    esi,esi
    0x2272472: mov    rdi,rbx
    0x2272475: call   QWORD PTR [rax+0xf8]
    0x227247b: mov    rdi,r14
    0x227247e: mov    esi,eax
    0x2272480: call   1f9a1c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::AtRow(int) const@plt>
    0x2272485: test   rax,rax
    0x2272488: je     2272460
    0x227248a: mov    rdi,r13
    0x227248d: mov    rsi,rax
    0x2272490: call   1e86000 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::push_back(GameCore::Definition::TerrainClass const*)@plt>
    0x2272495: jmp    2272460
    0x2272497: mov    rdi,QWORD PTR [r15]
    0x227249a: mov    rsi,r13
    0x227249d: call   1f39ef0 <GameCore::Definition::TerrainTerrainClassesPropertyBuilder::AssignProperty(GameCore::Definition::Terrain*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>&&)@plt>
    0x22724a2: mov    rax,QWORD PTR [rbx]
    0x22724a5: mov    rdi,rbx
    0x22724a8: call   QWORD PTR [rax+0x38]
    0x22724ab: mov    rdi,r13
    0x22724ae: call   1f86690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::~DefinitionReferenceCollection()@plt>
    0x22724b3: add    r15,0x8
    0x22724b7: cmp    r15,r12
    0x22724ba: jne    227242f
    0x22724c0: mov    rdi,rbx
    0x22724c3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22724c8: add    rsp,0x18
    0x22724cc: pop    rbx
    0x22724cd: pop    r12
    0x22724cf: pop    r13
    0x22724d1: pop    r14
    0x22724d3: pop    r15
    0x22724d5: pop    rbp
    0x22724d6: ret
    0x22724d7: jmp    22724dd
    0x22724d9: jmp    22724dd
    0x22724db: jmp    22724dd
    0x22724dd: mov    r14,rax
    0x22724e0: mov    rdi,rsp
    0x22724e3: call   1f86690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::~DefinitionReferenceCollection()@plt>
    0x22724e8: mov    rdi,rbx
    0x22724eb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22724f0: mov    rdi,r14
    0x22724f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22723d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource> >
// XP2 pending 0x2272500
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x2272500: push   rbp
    0x2272501: push   r15
    0x2272503: push   r14
    0x2272505: push   r13
    0x2272507: push   r12
    0x2272509: push   rbx
    0x227250a: sub    rsp,0x18
    0x227250e: mov    r14,rdx
    0x2272511: mov    r12,rsi
    0x2272514: mov    rbx,rdi
    0x2272517: mov    rax,QWORD PTR [rbx]
    0x227251a: mov    r15,QWORD PTR [rax+0x18]
    0x227251e: call   1f41af0 <GameCore::Definition::TerrainValidResourcesPropertyBuilder::GetPropertySql()@plt>
    0x2272523: mov    edx,0xffffffff
    0x2272528: mov    rdi,rbx
    0x227252b: mov    rsi,rax
    0x227252e: call   r15
    0x2272531: mov    rbx,rax
    0x2272534: test   rbx,rbx
    0x2272537: je     22725f8
    0x227253d: mov    rdi,r12
    0x2272540: call   1e0d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::begin()@plt>
    0x2272545: mov    r15,rax
    0x2272548: mov    rdi,r12
    0x227254b: call   1e7c570 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::end()@plt>
    0x2272550: mov    r12,rax
    0x2272553: cmp    r15,r12
    0x2272556: je     22725f0
    0x227255c: mov    r13,rsp
    0x227255f: mov    rdi,r13
    0x2272562: call   1e28940 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>::DefinitionReferenceCollection()@plt>
    0x2272567: mov    rax,QWORD PTR [rbx]
    0x227256a: mov    rbp,QWORD PTR [rax+0x68]
    0x227256e: mov    rdi,QWORD PTR [r15]
    0x2272571: call   1faae80 <GameCore::Definition::Terrain::GetDatabaseRowId() const@plt>
    0x2272576: mov    esi,0x1
    0x227257b: mov    rdi,rbx
    0x227257e: mov    edx,eax
    0x2272580: call   rbp
    0x2272582: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2272590: mov    rax,QWORD PTR [rbx]
    0x2272593: mov    rdi,rbx
    0x2272596: call   QWORD PTR [rax+0x20]
    0x2272599: test   al,al
    0x227259b: je     22725c7
    0x227259d: mov    rax,QWORD PTR [rbx]
    0x22725a0: xor    esi,esi
    0x22725a2: mov    rdi,rbx
    0x22725a5: call   QWORD PTR [rax+0xf8]
    0x22725ab: mov    rdi,r14
    0x22725ae: mov    esi,eax
    0x22725b0: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x22725b5: test   rax,rax
    0x22725b8: je     2272590
    0x22725ba: mov    rdi,r13
    0x22725bd: mov    rsi,rax
    0x22725c0: call   1f24740 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>::push_back(GameCore::Definition::Resource const*)@plt>
    0x22725c5: jmp    2272590
    0x22725c7: mov    rdi,QWORD PTR [r15]
    0x22725ca: mov    rsi,r13
    0x22725cd: call   1e74f00 <GameCore::Definition::TerrainValidResourcesPropertyBuilder::AssignProperty(GameCore::Definition::Terrain*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>&&)@plt>
    0x22725d2: mov    rax,QWORD PTR [rbx]
    0x22725d5: mov    rdi,rbx
    0x22725d8: call   QWORD PTR [rax+0x38]
    0x22725db: mov    rdi,r13
    0x22725de: call   1eee030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>::~DefinitionReferenceCollection()@plt>
    0x22725e3: add    r15,0x8
    0x22725e7: cmp    r15,r12
    0x22725ea: jne    227255f
    0x22725f0: mov    rdi,rbx
    0x22725f3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22725f8: add    rsp,0x18
    0x22725fc: pop    rbx
    0x22725fd: pop    r12
    0x22725ff: pop    r13
    0x2272601: pop    r14
    0x2272603: pop    r15
    0x2272605: pop    rbp
    0x2272606: ret
    0x2272607: jmp    227260d
    0x2272609: jmp    227260d
    0x227260b: jmp    227260d
    0x227260d: mov    r14,rax
    0x2272610: mov    rdi,rsp
    0x2272613: call   1eee030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>::~DefinitionReferenceCollection()@plt>
    0x2272618: mov    rdi,rbx
    0x227261b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272620: mov    rdi,r14
    0x2272623: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2272500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TraitModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier> >
// XP2 pending 0x2272a10
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TraitModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>, GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> & referencedDefinitions) {
    /* XP2 assembly
    0x2272a10: push   rbp
    0x2272a11: push   r15
    0x2272a13: push   r14
    0x2272a15: push   r13
    0x2272a17: push   r12
    0x2272a19: push   rbx
    0x2272a1a: sub    rsp,0x18
    0x2272a1e: mov    r14,rdx
    0x2272a21: mov    r12,rsi
    0x2272a24: mov    rbx,rdi
    0x2272a27: mov    rax,QWORD PTR [rbx]
    0x2272a2a: mov    r15,QWORD PTR [rax+0x18]
    0x2272a2e: call   1f83040 <GameCore::Definition::TraitModifierCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2272a33: mov    edx,0xffffffff
    0x2272a38: mov    rdi,rbx
    0x2272a3b: mov    rsi,rax
    0x2272a3e: call   r15
    0x2272a41: mov    rbx,rax
    0x2272a44: test   rbx,rbx
    0x2272a47: je     2272b08
    0x2272a4d: mov    rdi,r12
    0x2272a50: call   1e732b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::begin()@plt>
    0x2272a55: mov    r15,rax
    0x2272a58: mov    rdi,r12
    0x2272a5b: call   1ed58d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::end()@plt>
    0x2272a60: mov    r12,rax
    0x2272a63: cmp    r15,r12
    0x2272a66: je     2272b00
    0x2272a6c: mov    r13,rsp
    0x2272a6f: mov    rdi,r13
    0x2272a72: call   1ebe3f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::DefinitionReferenceCollection()@plt>
    0x2272a77: mov    rax,QWORD PTR [rbx]
    0x2272a7a: mov    rbp,QWORD PTR [rax+0x68]
    0x2272a7e: mov    rdi,QWORD PTR [r15]
    0x2272a81: call   1e5e7c0 <GameCore::Definition::Trait::GetDatabaseRowId() const@plt>
    0x2272a86: mov    esi,0x1
    0x2272a8b: mov    rdi,rbx
    0x2272a8e: mov    edx,eax
    0x2272a90: call   rbp
    0x2272a92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2272aa0: mov    rax,QWORD PTR [rbx]
    0x2272aa3: mov    rdi,rbx
    0x2272aa6: call   QWORD PTR [rax+0x20]
    0x2272aa9: test   al,al
    0x2272aab: je     2272ad7
    0x2272aad: mov    rax,QWORD PTR [rbx]
    0x2272ab0: xor    esi,esi
    0x2272ab2: mov    rdi,rbx
    0x2272ab5: call   QWORD PTR [rax+0xf8]
    0x2272abb: mov    rdi,r14
    0x2272abe: mov    esi,eax
    0x2272ac0: call   1f81fc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::AtRow(int) const@plt>
    0x2272ac5: test   rax,rax
    0x2272ac8: je     2272aa0
    0x2272aca: mov    rdi,r13
    0x2272acd: mov    rsi,rax
    0x2272ad0: call   1e1eaf0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::push_back(GameCore::Definition::TraitModifier const*)@plt>
    0x2272ad5: jmp    2272aa0
    0x2272ad7: mov    rdi,QWORD PTR [r15]
    0x2272ada: mov    rsi,r13
    0x2272add: call   1f589f0 <GameCore::Definition::TraitModifierCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Trait*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>&&)@plt>
    0x2272ae2: mov    rax,QWORD PTR [rbx]
    0x2272ae5: mov    rdi,rbx
    0x2272ae8: call   QWORD PTR [rax+0x38]
    0x2272aeb: mov    rdi,r13
    0x2272aee: call   1f04030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::~DefinitionReferenceCollection()@plt>
    0x2272af3: add    r15,0x8
    0x2272af7: cmp    r15,r12
    0x2272afa: jne    2272a6f
    0x2272b00: mov    rdi,rbx
    0x2272b03: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272b08: add    rsp,0x18
    0x2272b0c: pop    rbx
    0x2272b0d: pop    r12
    0x2272b0f: pop    r13
    0x2272b11: pop    r14
    0x2272b13: pop    r15
    0x2272b15: pop    rbp
    0x2272b16: ret
    0x2272b17: jmp    2272b1d
    0x2272b19: jmp    2272b1d
    0x2272b1b: jmp    2272b1d
    0x2272b1d: mov    r14,rax
    0x2272b20: mov    rdi,rsp
    0x2272b23: call   1f04030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::~DefinitionReferenceCollection()@plt>
    0x2272b28: mov    rdi,rbx
    0x2272b2b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272b30: mov    rdi,r14
    0x2272b33: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2272a10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier> >
// XP2 pending 0x22752e0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> & referencedDefinitions) {
    /* XP2 assembly
    0x22752e0: push   rbp
    0x22752e1: push   r15
    0x22752e3: push   r14
    0x22752e5: push   r13
    0x22752e7: push   r12
    0x22752e9: push   rbx
    0x22752ea: sub    rsp,0x18
    0x22752ee: mov    r14,rdx
    0x22752f1: mov    r12,rsi
    0x22752f4: mov    rbx,rdi
    0x22752f7: mov    rax,QWORD PTR [rbx]
    0x22752fa: mov    r15,QWORD PTR [rax+0x18]
    0x22752fe: call   1f76040 <GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2275303: mov    edx,0xffffffff
    0x2275308: mov    rdi,rbx
    0x227530b: mov    rsi,rax
    0x227530e: call   r15
    0x2275311: mov    rbx,rax
    0x2275314: test   rbx,rbx
    0x2275317: je     22753d8
    0x227531d: mov    rdi,r12
    0x2275320: call   1e601c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::begin()@plt>
    0x2275325: mov    r15,rax
    0x2275328: mov    rdi,r12
    0x227532b: call   1e70050 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::end()@plt>
    0x2275330: mov    r12,rax
    0x2275333: cmp    r15,r12
    0x2275336: je     22753d0
    0x227533c: mov    r13,rsp
    0x227533f: mov    rdi,r13
    0x2275342: call   1f3a730 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::DefinitionReferenceCollection()@plt>
    0x2275347: mov    rax,QWORD PTR [rbx]
    0x227534a: mov    rbp,QWORD PTR [rax+0x68]
    0x227534e: mov    rdi,QWORD PTR [r15]
    0x2275351: call   1f7aed0 <GameCore::Definition::UnitAbility::GetDatabaseRowId() const@plt>
    0x2275356: mov    esi,0x1
    0x227535b: mov    rdi,rbx
    0x227535e: mov    edx,eax
    0x2275360: call   rbp
    0x2275362: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2275370: mov    rax,QWORD PTR [rbx]
    0x2275373: mov    rdi,rbx
    0x2275376: call   QWORD PTR [rax+0x20]
    0x2275379: test   al,al
    0x227537b: je     22753a7
    0x227537d: mov    rax,QWORD PTR [rbx]
    0x2275380: xor    esi,esi
    0x2275382: mov    rdi,rbx
    0x2275385: call   QWORD PTR [rax+0xf8]
    0x227538b: mov    rdi,r14
    0x227538e: mov    esi,eax
    0x2275390: call   1e68340 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::AtRow(int) const@plt>
    0x2275395: test   rax,rax
    0x2275398: je     2275370
    0x227539a: mov    rdi,r13
    0x227539d: mov    rsi,rax
    0x22753a0: call   1e8c860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::push_back(GameCore::Definition::UnitAbilityModifier const*)@plt>
    0x22753a5: jmp    2275370
    0x22753a7: mov    rdi,QWORD PTR [r15]
    0x22753aa: mov    rsi,r13
    0x22753ad: call   1e9f9f0 <GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::AssignProperty(GameCore::Definition::UnitAbility*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>&&)@plt>
    0x22753b2: mov    rax,QWORD PTR [rbx]
    0x22753b5: mov    rdi,rbx
    0x22753b8: call   QWORD PTR [rax+0x38]
    0x22753bb: mov    rdi,r13
    0x22753be: call   1eed420 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::~DefinitionReferenceCollection()@plt>
    0x22753c3: add    r15,0x8
    0x22753c7: cmp    r15,r12
    0x22753ca: jne    227533f
    0x22753d0: mov    rdi,rbx
    0x22753d3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22753d8: add    rsp,0x18
    0x22753dc: pop    rbx
    0x22753dd: pop    r12
    0x22753df: pop    r13
    0x22753e1: pop    r14
    0x22753e3: pop    r15
    0x22753e5: pop    rbp
    0x22753e6: ret
    0x22753e7: jmp    22753ed
    0x22753e9: jmp    22753ed
    0x22753eb: jmp    22753ed
    0x22753ed: mov    r14,rax
    0x22753f0: mov    rdi,rsp
    0x22753f3: call   1eed420 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::~DefinitionReferenceCollection()@plt>
    0x22753f8: mov    rdi,rbx
    0x22753fb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2275400: mov    rdi,r14
    0x2275403: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22752e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAiInfoCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo> >
// XP2 pending 0x2273b60
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAiInfoCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> & referencedDefinitions) {
    /* XP2 assembly
    0x2273b60: push   rbp
    0x2273b61: push   r15
    0x2273b63: push   r14
    0x2273b65: push   r13
    0x2273b67: push   r12
    0x2273b69: push   rbx
    0x2273b6a: sub    rsp,0x18
    0x2273b6e: mov    r14,rdx
    0x2273b71: mov    r12,rsi
    0x2273b74: mov    rbx,rdi
    0x2273b77: mov    rax,QWORD PTR [rbx]
    0x2273b7a: mov    r15,QWORD PTR [rax+0x18]
    0x2273b7e: call   1e435e0 <GameCore::Definition::UnitAiInfoCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2273b83: mov    edx,0xffffffff
    0x2273b88: mov    rdi,rbx
    0x2273b8b: mov    rsi,rax
    0x2273b8e: call   r15
    0x2273b91: mov    rbx,rax
    0x2273b94: test   rbx,rbx
    0x2273b97: je     2273c58
    0x2273b9d: mov    rdi,r12
    0x2273ba0: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2273ba5: mov    r15,rax
    0x2273ba8: mov    rdi,r12
    0x2273bab: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x2273bb0: mov    r12,rax
    0x2273bb3: cmp    r15,r12
    0x2273bb6: je     2273c50
    0x2273bbc: mov    r13,rsp
    0x2273bbf: mov    rdi,r13
    0x2273bc2: call   1e0d850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::DefinitionReferenceCollection()@plt>
    0x2273bc7: mov    rax,QWORD PTR [rbx]
    0x2273bca: mov    rbp,QWORD PTR [rax+0x68]
    0x2273bce: mov    rdi,QWORD PTR [r15]
    0x2273bd1: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x2273bd6: mov    esi,0x1
    0x2273bdb: mov    rdi,rbx
    0x2273bde: mov    edx,eax
    0x2273be0: call   rbp
    0x2273be2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2273bf0: mov    rax,QWORD PTR [rbx]
    0x2273bf3: mov    rdi,rbx
    0x2273bf6: call   QWORD PTR [rax+0x20]
    0x2273bf9: test   al,al
    0x2273bfb: je     2273c27
    0x2273bfd: mov    rax,QWORD PTR [rbx]
    0x2273c00: xor    esi,esi
    0x2273c02: mov    rdi,rbx
    0x2273c05: call   QWORD PTR [rax+0xf8]
    0x2273c0b: mov    rdi,r14
    0x2273c0e: mov    esi,eax
    0x2273c10: call   1f1fb00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::AtRow(int) const@plt>
    0x2273c15: test   rax,rax
    0x2273c18: je     2273bf0
    0x2273c1a: mov    rdi,r13
    0x2273c1d: mov    rsi,rax
    0x2273c20: call   1e8ed10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::push_back(GameCore::Definition::UnitAiInfo const*)@plt>
    0x2273c25: jmp    2273bf0
    0x2273c27: mov    rdi,QWORD PTR [r15]
    0x2273c2a: mov    rsi,r13
    0x2273c2d: call   1f292b0 <GameCore::Definition::UnitAiInfoCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>&&)@plt>
    0x2273c32: mov    rax,QWORD PTR [rbx]
    0x2273c35: mov    rdi,rbx
    0x2273c38: call   QWORD PTR [rax+0x38]
    0x2273c3b: mov    rdi,r13
    0x2273c3e: call   1e3eca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::~DefinitionReferenceCollection()@plt>
    0x2273c43: add    r15,0x8
    0x2273c47: cmp    r15,r12
    0x2273c4a: jne    2273bbf
    0x2273c50: mov    rdi,rbx
    0x2273c53: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2273c58: add    rsp,0x18
    0x2273c5c: pop    rbx
    0x2273c5d: pop    r12
    0x2273c5f: pop    r13
    0x2273c61: pop    r14
    0x2273c63: pop    r15
    0x2273c65: pop    rbp
    0x2273c66: ret
    0x2273c67: jmp    2273c6d
    0x2273c69: jmp    2273c6d
    0x2273c6b: jmp    2273c6d
    0x2273c6d: mov    r14,rax
    0x2273c70: mov    rdi,rsp
    0x2273c73: call   1e3eca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::~DefinitionReferenceCollection()@plt>
    0x2273c78: mov    rdi,rbx
    0x2273c7b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2273c80: mov    rdi,r14
    0x2273c83: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2273b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> >
// XP2 pending 0x2273c90
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> & referencedDefinitions) {
    /* XP2 assembly
    0x2273c90: push   rbp
    0x2273c91: push   r15
    0x2273c93: push   r14
    0x2273c95: push   r13
    0x2273c97: push   r12
    0x2273c99: push   rbx
    0x2273c9a: sub    rsp,0x18
    0x2273c9e: mov    r14,rdx
    0x2273ca1: mov    r12,rsi
    0x2273ca4: mov    rbx,rdi
    0x2273ca7: mov    rax,QWORD PTR [rbx]
    0x2273caa: mov    r15,QWORD PTR [rax+0x18]
    0x2273cae: call   1f2ae90 <GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2273cb3: mov    edx,0xffffffff
    0x2273cb8: mov    rdi,rbx
    0x2273cbb: mov    rsi,rax
    0x2273cbe: call   r15
    0x2273cc1: mov    rbx,rax
    0x2273cc4: test   rbx,rbx
    0x2273cc7: je     2273d88
    0x2273ccd: mov    rdi,r12
    0x2273cd0: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2273cd5: mov    r15,rax
    0x2273cd8: mov    rdi,r12
    0x2273cdb: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x2273ce0: mov    r12,rax
    0x2273ce3: cmp    r15,r12
    0x2273ce6: je     2273d80
    0x2273cec: mov    r13,rsp
    0x2273cef: mov    rdi,r13
    0x2273cf2: call   1f308b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::DefinitionReferenceCollection()@plt>
    0x2273cf7: mov    rax,QWORD PTR [rbx]
    0x2273cfa: mov    rbp,QWORD PTR [rax+0x68]
    0x2273cfe: mov    rdi,QWORD PTR [r15]
    0x2273d01: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x2273d06: mov    esi,0x1
    0x2273d0b: mov    rdi,rbx
    0x2273d0e: mov    edx,eax
    0x2273d10: call   rbp
    0x2273d12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2273d20: mov    rax,QWORD PTR [rbx]
    0x2273d23: mov    rdi,rbx
    0x2273d26: call   QWORD PTR [rax+0x20]
    0x2273d29: test   al,al
    0x2273d2b: je     2273d57
    0x2273d2d: mov    rax,QWORD PTR [rbx]
    0x2273d30: xor    esi,esi
    0x2273d32: mov    rdi,rbx
    0x2273d35: call   QWORD PTR [rax+0xf8]
    0x2273d3b: mov    rdi,r14
    0x2273d3e: mov    esi,eax
    0x2273d40: call   1f169c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::AtRow(int) const@plt>
    0x2273d45: test   rax,rax
    0x2273d48: je     2273d20
    0x2273d4a: mov    rdi,r13
    0x2273d4d: mov    rsi,rax
    0x2273d50: call   1f74730 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::push_back(GameCore::Definition::UnitUpgrade const*)@plt>
    0x2273d55: jmp    2273d20
    0x2273d57: mov    rdi,QWORD PTR [r15]
    0x2273d5a: mov    rsi,r13
    0x2273d5d: call   1ea3180 <GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>&&)@plt>
    0x2273d62: mov    rax,QWORD PTR [rbx]
    0x2273d65: mov    rdi,rbx
    0x2273d68: call   QWORD PTR [rax+0x38]
    0x2273d6b: mov    rdi,r13
    0x2273d6e: call   1ea0240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::~DefinitionReferenceCollection()@plt>
    0x2273d73: add    r15,0x8
    0x2273d77: cmp    r15,r12
    0x2273d7a: jne    2273cef
    0x2273d80: mov    rdi,rbx
    0x2273d83: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2273d88: add    rsp,0x18
    0x2273d8c: pop    rbx
    0x2273d8d: pop    r12
    0x2273d8f: pop    r13
    0x2273d91: pop    r14
    0x2273d93: pop    r15
    0x2273d95: pop    rbp
    0x2273d96: ret
    0x2273d97: jmp    2273d9d
    0x2273d99: jmp    2273d9d
    0x2273d9b: jmp    2273d9d
    0x2273d9d: mov    r14,rax
    0x2273da0: mov    rdi,rsp
    0x2273da3: call   1ea0240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::~DefinitionReferenceCollection()@plt>
    0x2273da8: mov    rdi,rbx
    0x2273dab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2273db0: mov    rdi,r14
    0x2273db3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2273c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitCaptureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture> >
// XP2 pending 0x2273ef0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitCaptureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> & referencedDefinitions) {
    /* XP2 assembly
    0x2273ef0: push   rbp
    0x2273ef1: push   r15
    0x2273ef3: push   r14
    0x2273ef5: push   r13
    0x2273ef7: push   r12
    0x2273ef9: push   rbx
    0x2273efa: sub    rsp,0x18
    0x2273efe: mov    r14,rdx
    0x2273f01: mov    r12,rsi
    0x2273f04: mov    rbx,rdi
    0x2273f07: mov    rax,QWORD PTR [rbx]
    0x2273f0a: mov    r15,QWORD PTR [rax+0x18]
    0x2273f0e: call   1ef43f0 <GameCore::Definition::UnitCaptureCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2273f13: mov    edx,0xffffffff
    0x2273f18: mov    rdi,rbx
    0x2273f1b: mov    rsi,rax
    0x2273f1e: call   r15
    0x2273f21: mov    rbx,rax
    0x2273f24: test   rbx,rbx
    0x2273f27: je     2273fe8
    0x2273f2d: mov    rdi,r12
    0x2273f30: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2273f35: mov    r15,rax
    0x2273f38: mov    rdi,r12
    0x2273f3b: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x2273f40: mov    r12,rax
    0x2273f43: cmp    r15,r12
    0x2273f46: je     2273fe0
    0x2273f4c: mov    r13,rsp
    0x2273f4f: mov    rdi,r13
    0x2273f52: call   1e5e9a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::DefinitionReferenceCollection()@plt>
    0x2273f57: mov    rax,QWORD PTR [rbx]
    0x2273f5a: mov    rbp,QWORD PTR [rax+0x68]
    0x2273f5e: mov    rdi,QWORD PTR [r15]
    0x2273f61: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x2273f66: mov    esi,0x1
    0x2273f6b: mov    rdi,rbx
    0x2273f6e: mov    edx,eax
    0x2273f70: call   rbp
    0x2273f72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2273f80: mov    rax,QWORD PTR [rbx]
    0x2273f83: mov    rdi,rbx
    0x2273f86: call   QWORD PTR [rax+0x20]
    0x2273f89: test   al,al
    0x2273f8b: je     2273fb7
    0x2273f8d: mov    rax,QWORD PTR [rbx]
    0x2273f90: xor    esi,esi
    0x2273f92: mov    rdi,rbx
    0x2273f95: call   QWORD PTR [rax+0xf8]
    0x2273f9b: mov    rdi,r14
    0x2273f9e: mov    esi,eax
    0x2273fa0: call   1fa23e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::AtRow(int) const@plt>
    0x2273fa5: test   rax,rax
    0x2273fa8: je     2273f80
    0x2273faa: mov    rdi,r13
    0x2273fad: mov    rsi,rax
    0x2273fb0: call   1f9b110 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::push_back(GameCore::Definition::UnitCapture const*)@plt>
    0x2273fb5: jmp    2273f80
    0x2273fb7: mov    rdi,QWORD PTR [r15]
    0x2273fba: mov    rsi,r13
    0x2273fbd: call   1f36a10 <GameCore::Definition::UnitCaptureCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>&&)@plt>
    0x2273fc2: mov    rax,QWORD PTR [rbx]
    0x2273fc5: mov    rdi,rbx
    0x2273fc8: call   QWORD PTR [rax+0x38]
    0x2273fcb: mov    rdi,r13
    0x2273fce: call   1f33ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::~DefinitionReferenceCollection()@plt>
    0x2273fd3: add    r15,0x8
    0x2273fd7: cmp    r15,r12
    0x2273fda: jne    2273f4f
    0x2273fe0: mov    rdi,rbx
    0x2273fe3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2273fe8: add    rsp,0x18
    0x2273fec: pop    rbx
    0x2273fed: pop    r12
    0x2273fef: pop    r13
    0x2273ff1: pop    r14
    0x2273ff3: pop    r15
    0x2273ff5: pop    rbp
    0x2273ff6: ret
    0x2273ff7: jmp    2273ffd
    0x2273ff9: jmp    2273ffd
    0x2273ffb: jmp    2273ffd
    0x2273ffd: mov    r14,rax
    0x2274000: mov    rdi,rsp
    0x2274003: call   1f33ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::~DefinitionReferenceCollection()@plt>
    0x2274008: mov    rdi,rbx
    0x227400b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274010: mov    rdi,r14
    0x2274013: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2273ef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> >
// XP2 pending 0x2274020
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> & referencedDefinitions) {
    /* XP2 assembly
    0x2274020: push   rbp
    0x2274021: push   r15
    0x2274023: push   r14
    0x2274025: push   r13
    0x2274027: push   r12
    0x2274029: push   rbx
    0x227402a: sub    rsp,0x18
    0x227402e: mov    r14,rdx
    0x2274031: mov    r12,rsi
    0x2274034: mov    rbx,rdi
    0x2274037: mov    rax,QWORD PTR [rbx]
    0x227403a: mov    r15,QWORD PTR [rax+0x18]
    0x227403e: call   1fa2370 <GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2274043: mov    edx,0xffffffff
    0x2274048: mov    rdi,rbx
    0x227404b: mov    rsi,rax
    0x227404e: call   r15
    0x2274051: mov    rbx,rax
    0x2274054: test   rbx,rbx
    0x2274057: je     2274118
    0x227405d: mov    rdi,r12
    0x2274060: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2274065: mov    r15,rax
    0x2274068: mov    rdi,r12
    0x227406b: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x2274070: mov    r12,rax
    0x2274073: cmp    r15,r12
    0x2274076: je     2274110
    0x227407c: mov    r13,rsp
    0x227407f: mov    rdi,r13
    0x2274082: call   1e65030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x2274087: mov    rax,QWORD PTR [rbx]
    0x227408a: mov    rbp,QWORD PTR [rax+0x68]
    0x227408e: mov    rdi,QWORD PTR [r15]
    0x2274091: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x2274096: mov    esi,0x1
    0x227409b: mov    rdi,rbx
    0x227409e: mov    edx,eax
    0x22740a0: call   rbp
    0x22740a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22740b0: mov    rax,QWORD PTR [rbx]
    0x22740b3: mov    rdi,rbx
    0x22740b6: call   QWORD PTR [rax+0x20]
    0x22740b9: test   al,al
    0x22740bb: je     22740e7
    0x22740bd: mov    rax,QWORD PTR [rbx]
    0x22740c0: xor    esi,esi
    0x22740c2: mov    rdi,rbx
    0x22740c5: call   QWORD PTR [rax+0xf8]
    0x22740cb: mov    rdi,r14
    0x22740ce: mov    esi,eax
    0x22740d0: call   1e51220 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::AtRow(int) const@plt>
    0x22740d5: test   rax,rax
    0x22740d8: je     22740b0
    0x22740da: mov    rdi,r13
    0x22740dd: mov    rsi,rax
    0x22740e0: call   1f92540 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::push_back(GameCore::Definition::MajorStartingUnit const*)@plt>
    0x22740e5: jmp    22740b0
    0x22740e7: mov    rdi,QWORD PTR [r15]
    0x22740ea: mov    rsi,r13
    0x22740ed: call   1e29a80 <GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>&&)@plt>
    0x22740f2: mov    rax,QWORD PTR [rbx]
    0x22740f5: mov    rdi,rbx
    0x22740f8: call   QWORD PTR [rax+0x38]
    0x22740fb: mov    rdi,r13
    0x22740fe: call   1f2e5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x2274103: add    r15,0x8
    0x2274107: cmp    r15,r12
    0x227410a: jne    227407f
    0x2274110: mov    rdi,rbx
    0x2274113: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274118: add    rsp,0x18
    0x227411c: pop    rbx
    0x227411d: pop    r12
    0x227411f: pop    r13
    0x2274121: pop    r14
    0x2274123: pop    r15
    0x2274125: pop    rbp
    0x2274126: ret
    0x2274127: jmp    227412d
    0x2274129: jmp    227412d
    0x227412b: jmp    227412d
    0x227412d: mov    r14,rax
    0x2274130: mov    rdi,rsp
    0x2274133: call   1f2e5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x2274138: mov    rdi,rbx
    0x227413b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274140: mov    rdi,r14
    0x2274143: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion> >
// XP2 pending 0x2276560
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & referencedDefinitions) {
    /* XP2 assembly
    0x2276560: push   rbp
    0x2276561: push   r15
    0x2276563: push   r14
    0x2276565: push   r13
    0x2276567: push   r12
    0x2276569: push   rbx
    0x227656a: sub    rsp,0x18
    0x227656e: mov    r14,rdx
    0x2276571: mov    r12,rsi
    0x2276574: mov    rbx,rdi
    0x2276577: mov    rax,QWORD PTR [rbx]
    0x227657a: mov    r15,QWORD PTR [rax+0x18]
    0x227657e: call   1e14bf0 <GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2276583: mov    edx,0xffffffff
    0x2276588: mov    rdi,rbx
    0x227658b: mov    rsi,rax
    0x227658e: call   r15
    0x2276591: mov    rbx,rax
    0x2276594: test   rbx,rbx
    0x2276597: je     2276658
    0x227659d: mov    rdi,r12
    0x22765a0: call   1f600b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::begin()@plt>
    0x22765a5: mov    r15,rax
    0x22765a8: mov    rdi,r12
    0x22765ab: call   1f3ff80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::end()@plt>
    0x22765b0: mov    r12,rax
    0x22765b3: cmp    r15,r12
    0x22765b6: je     2276650
    0x22765bc: mov    r13,rsp
    0x22765bf: mov    rdi,r13
    0x22765c2: call   1ecaa80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::DefinitionReferenceCollection()@plt>
    0x22765c7: mov    rax,QWORD PTR [rbx]
    0x22765ca: mov    rbp,QWORD PTR [rax+0x68]
    0x22765ce: mov    rdi,QWORD PTR [r15]
    0x22765d1: call   1f5c3c0 <GameCore::Definition::UnitPromotionClass::GetDatabaseRowId() const@plt>
    0x22765d6: mov    esi,0x1
    0x22765db: mov    rdi,rbx
    0x22765de: mov    edx,eax
    0x22765e0: call   rbp
    0x22765e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22765f0: mov    rax,QWORD PTR [rbx]
    0x22765f3: mov    rdi,rbx
    0x22765f6: call   QWORD PTR [rax+0x20]
    0x22765f9: test   al,al
    0x22765fb: je     2276627
    0x22765fd: mov    rax,QWORD PTR [rbx]
    0x2276600: xor    esi,esi
    0x2276602: mov    rdi,rbx
    0x2276605: call   QWORD PTR [rax+0xf8]
    0x227660b: mov    rdi,r14
    0x227660e: mov    esi,eax
    0x2276610: call   1f8fd80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::AtRow(int) const@plt>
    0x2276615: test   rax,rax
    0x2276618: je     22765f0
    0x227661a: mov    rdi,r13
    0x227661d: mov    rsi,rax
    0x2276620: call   1e03e40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::push_back(GameCore::Definition::UnitPromotion const*)@plt>
    0x2276625: jmp    22765f0
    0x2276627: mov    rdi,QWORD PTR [r15]
    0x227662a: mov    rsi,r13
    0x227662d: call   1fab020 <GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionClass*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>&&)@plt>
    0x2276632: mov    rax,QWORD PTR [rbx]
    0x2276635: mov    rdi,rbx
    0x2276638: call   QWORD PTR [rax+0x38]
    0x227663b: mov    rdi,r13
    0x227663e: call   1f16410 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::~DefinitionReferenceCollection()@plt>
    0x2276643: add    r15,0x8
    0x2276647: cmp    r15,r12
    0x227664a: jne    22765bf
    0x2276650: mov    rdi,rbx
    0x2276653: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276658: add    rsp,0x18
    0x227665c: pop    rbx
    0x227665d: pop    r12
    0x227665f: pop    r13
    0x2276661: pop    r14
    0x2276663: pop    r15
    0x2276665: pop    rbp
    0x2276666: ret
    0x2276667: jmp    227666d
    0x2276669: jmp    227666d
    0x227666b: jmp    227666d
    0x227666d: mov    r14,rax
    0x2276670: mov    rdi,rsp
    0x2276673: call   1f16410 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::~DefinitionReferenceCollection()@plt>
    0x2276678: mov    rdi,rbx
    0x227667b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276680: mov    rdi,r14
    0x2276683: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
// XP2 pending 0x2276690
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2276690: push   rbp
    0x2276691: push   r15
    0x2276693: push   r14
    0x2276695: push   r13
    0x2276697: push   r12
    0x2276699: push   rbx
    0x227669a: sub    rsp,0x18
    0x227669e: mov    r14,rdx
    0x22766a1: mov    r12,rsi
    0x22766a4: mov    rbx,rdi
    0x22766a7: mov    rax,QWORD PTR [rbx]
    0x22766aa: mov    r15,QWORD PTR [rax+0x18]
    0x22766ae: call   1e97b10 <GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22766b3: mov    edx,0xffffffff
    0x22766b8: mov    rdi,rbx
    0x22766bb: mov    rsi,rax
    0x22766be: call   r15
    0x22766c1: mov    rbx,rax
    0x22766c4: test   rbx,rbx
    0x22766c7: je     2276788
    0x22766cd: mov    rdi,r12
    0x22766d0: call   1f600b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::begin()@plt>
    0x22766d5: mov    r15,rax
    0x22766d8: mov    rdi,r12
    0x22766db: call   1f3ff80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::end()@plt>
    0x22766e0: mov    r12,rax
    0x22766e3: cmp    r15,r12
    0x22766e6: je     2276780
    0x22766ec: mov    r13,rsp
    0x22766ef: mov    rdi,r13
    0x22766f2: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x22766f7: mov    rax,QWORD PTR [rbx]
    0x22766fa: mov    rbp,QWORD PTR [rax+0x68]
    0x22766fe: mov    rdi,QWORD PTR [r15]
    0x2276701: call   1f5c3c0 <GameCore::Definition::UnitPromotionClass::GetDatabaseRowId() const@plt>
    0x2276706: mov    esi,0x1
    0x227670b: mov    rdi,rbx
    0x227670e: mov    edx,eax
    0x2276710: call   rbp
    0x2276712: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2276720: mov    rax,QWORD PTR [rbx]
    0x2276723: mov    rdi,rbx
    0x2276726: call   QWORD PTR [rax+0x20]
    0x2276729: test   al,al
    0x227672b: je     2276757
    0x227672d: mov    rax,QWORD PTR [rbx]
    0x2276730: xor    esi,esi
    0x2276732: mov    rdi,rbx
    0x2276735: call   QWORD PTR [rax+0xf8]
    0x227673b: mov    rdi,r14
    0x227673e: mov    esi,eax
    0x2276740: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2276745: test   rax,rax
    0x2276748: je     2276720
    0x227674a: mov    rdi,r13
    0x227674d: mov    rsi,rax
    0x2276750: call   1f08ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::push_back(GameCore::Definition::Unit const*)@plt>
    0x2276755: jmp    2276720
    0x2276757: mov    rdi,QWORD PTR [r15]
    0x227675a: mov    rsi,r13
    0x227675d: call   1f5be60 <GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionClass*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    0x2276762: mov    rax,QWORD PTR [rbx]
    0x2276765: mov    rdi,rbx
    0x2276768: call   QWORD PTR [rax+0x38]
    0x227676b: mov    rdi,r13
    0x227676e: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2276773: add    r15,0x8
    0x2276777: cmp    r15,r12
    0x227677a: jne    22766ef
    0x2276780: mov    rdi,rbx
    0x2276783: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2276788: add    rsp,0x18
    0x227678c: pop    rbx
    0x227678d: pop    r12
    0x227678f: pop    r13
    0x2276791: pop    r14
    0x2276793: pop    r15
    0x2276795: pop    rbp
    0x2276796: ret
    0x2276797: jmp    227679d
    0x2276799: jmp    227679d
    0x227679b: jmp    227679d
    0x227679d: mov    r14,rax
    0x22767a0: mov    rdi,rsp
    0x22767a3: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x22767a8: mov    rdi,rbx
    0x22767ab: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22767b0: mov    rdi,r14
    0x22767b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq> >
// XP2 pending 0x22762b0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> & referencedDefinitions) {
    /* XP2 assembly
    0x22762b0: push   rbp
    0x22762b1: push   r15
    0x22762b3: push   r14
    0x22762b5: push   r13
    0x22762b7: push   r12
    0x22762b9: push   rbx
    0x22762ba: sub    rsp,0x18
    0x22762be: mov    r14,rdx
    0x22762c1: mov    r12,rsi
    0x22762c4: mov    rbx,rdi
    0x22762c7: mov    rax,QWORD PTR [rbx]
    0x22762ca: mov    r15,QWORD PTR [rax+0x18]
    0x22762ce: call   1e83730 <GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::GetPropertySql()@plt>
    0x22762d3: mov    edx,0xffffffff
    0x22762d8: mov    rdi,rbx
    0x22762db: mov    rsi,rax
    0x22762de: call   r15
    0x22762e1: mov    rbx,rax
    0x22762e4: test   rbx,rbx
    0x22762e7: je     22763a8
    0x22762ed: mov    rdi,r12
    0x22762f0: call   1ee64b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::begin()@plt>
    0x22762f5: mov    r15,rax
    0x22762f8: mov    rdi,r12
    0x22762fb: call   1e44750 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::end()@plt>
    0x2276300: mov    r12,rax
    0x2276303: cmp    r15,r12
    0x2276306: je     22763a0
    0x227630c: mov    r13,rsp
    0x227630f: mov    rdi,r13
    0x2276312: call   1e12de0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::DefinitionReferenceCollection()@plt>
    0x2276317: mov    rax,QWORD PTR [rbx]
    0x227631a: mov    rbp,QWORD PTR [rax+0x68]
    0x227631e: mov    rdi,QWORD PTR [r15]
    0x2276321: call   1fa1d30 <GameCore::Definition::UnitPromotion::GetDatabaseRowId() const@plt>
    0x2276326: mov    esi,0x1
    0x227632b: mov    rdi,rbx
    0x227632e: mov    edx,eax
    0x2276330: call   rbp
    0x2276332: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2276340: mov    rax,QWORD PTR [rbx]
    0x2276343: mov    rdi,rbx
    0x2276346: call   QWORD PTR [rax+0x20]
    0x2276349: test   al,al
    0x227634b: je     2276377
    0x227634d: mov    rax,QWORD PTR [rbx]
    0x2276350: xor    esi,esi
    0x2276352: mov    rdi,rbx
    0x2276355: call   QWORD PTR [rax+0xf8]
    0x227635b: mov    rdi,r14
    0x227635e: mov    esi,eax
    0x2276360: call   1f02ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::AtRow(int) const@plt>
    0x2276365: test   rax,rax
    0x2276368: je     2276340
    0x227636a: mov    rdi,r13
    0x227636d: mov    rsi,rax
    0x2276370: call   1eb07d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::push_back(GameCore::Definition::UnitPromotionPrereq const*)@plt>
    0x2276375: jmp    2276340
    0x2276377: mov    rdi,QWORD PTR [r15]
    0x227637a: mov    rsi,r13
    0x227637d: call   1f13f50 <GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotion*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>&&)@plt>
    0x2276382: mov    rax,QWORD PTR [rbx]
    0x2276385: mov    rdi,rbx
    0x2276388: call   QWORD PTR [rax+0x38]
    0x227638b: mov    rdi,r13
    0x227638e: call   1f1d720 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::~DefinitionReferenceCollection()@plt>
    0x2276393: add    r15,0x8
    0x2276397: cmp    r15,r12
    0x227639a: jne    227630f
    0x22763a0: mov    rdi,rbx
    0x22763a3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22763a8: add    rsp,0x18
    0x22763ac: pop    rbx
    0x22763ad: pop    r12
    0x22763af: pop    r13
    0x22763b1: pop    r14
    0x22763b3: pop    r15
    0x22763b5: pop    rbp
    0x22763b6: ret
    0x22763b7: jmp    22763bd
    0x22763b9: jmp    22763bd
    0x22763bb: jmp    22763bd
    0x22763bd: mov    r14,rax
    0x22763c0: mov    rdi,rsp
    0x22763c3: call   1f1d720 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::~DefinitionReferenceCollection()@plt>
    0x22763c8: mov    rdi,rbx
    0x22763cb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22763d0: mov    rdi,r14
    0x22763d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22762b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> >
// XP2 pending 0x2274b80
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> & referencedDefinitions) {
    /* XP2 assembly
    0x2274b80: push   rbp
    0x2274b81: push   r15
    0x2274b83: push   r14
    0x2274b85: push   r13
    0x2274b87: push   r12
    0x2274b89: push   rbx
    0x2274b8a: sub    rsp,0x18
    0x2274b8e: mov    r14,rdx
    0x2274b91: mov    r12,rsi
    0x2274b94: mov    rbx,rdi
    0x2274b97: mov    rax,QWORD PTR [rbx]
    0x2274b9a: mov    r15,QWORD PTR [rax+0x18]
    0x2274b9e: call   1f22bd0 <GameCore::Definition::UnitReplacedByCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2274ba3: mov    edx,0xffffffff
    0x2274ba8: mov    rdi,rbx
    0x2274bab: mov    rsi,rax
    0x2274bae: call   r15
    0x2274bb1: mov    rbx,rax
    0x2274bb4: test   rbx,rbx
    0x2274bb7: je     2274c78
    0x2274bbd: mov    rdi,r12
    0x2274bc0: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2274bc5: mov    r15,rax
    0x2274bc8: mov    rdi,r12
    0x2274bcb: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x2274bd0: mov    r12,rax
    0x2274bd3: cmp    r15,r12
    0x2274bd6: je     2274c70
    0x2274bdc: mov    r13,rsp
    0x2274bdf: mov    rdi,r13
    0x2274be2: call   1f930b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::DefinitionReferenceCollection()@plt>
    0x2274be7: mov    rax,QWORD PTR [rbx]
    0x2274bea: mov    rbp,QWORD PTR [rax+0x68]
    0x2274bee: mov    rdi,QWORD PTR [r15]
    0x2274bf1: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x2274bf6: mov    esi,0x1
    0x2274bfb: mov    rdi,rbx
    0x2274bfe: mov    edx,eax
    0x2274c00: call   rbp
    0x2274c02: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2274c10: mov    rax,QWORD PTR [rbx]
    0x2274c13: mov    rdi,rbx
    0x2274c16: call   QWORD PTR [rax+0x20]
    0x2274c19: test   al,al
    0x2274c1b: je     2274c47
    0x2274c1d: mov    rax,QWORD PTR [rbx]
    0x2274c20: xor    esi,esi
    0x2274c22: mov    rdi,rbx
    0x2274c25: call   QWORD PTR [rax+0xf8]
    0x2274c2b: mov    rdi,r14
    0x2274c2e: mov    esi,eax
    0x2274c30: call   1eeccd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::AtRow(int) const@plt>
    0x2274c35: test   rax,rax
    0x2274c38: je     2274c10
    0x2274c3a: mov    rdi,r13
    0x2274c3d: mov    rsi,rax
    0x2274c40: call   1e0f160 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::push_back(GameCore::Definition::UnitReplace const*)@plt>
    0x2274c45: jmp    2274c10
    0x2274c47: mov    rdi,QWORD PTR [r15]
    0x2274c4a: mov    rsi,r13
    0x2274c4d: call   1f902f0 <GameCore::Definition::UnitReplacedByCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>&&)@plt>
    0x2274c52: mov    rax,QWORD PTR [rbx]
    0x2274c55: mov    rdi,rbx
    0x2274c58: call   QWORD PTR [rax+0x38]
    0x2274c5b: mov    rdi,r13
    0x2274c5e: call   1e86e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::~DefinitionReferenceCollection()@plt>
    0x2274c63: add    r15,0x8
    0x2274c67: cmp    r15,r12
    0x2274c6a: jne    2274bdf
    0x2274c70: mov    rdi,rbx
    0x2274c73: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274c78: add    rsp,0x18
    0x2274c7c: pop    rbx
    0x2274c7d: pop    r12
    0x2274c7f: pop    r13
    0x2274c81: pop    r14
    0x2274c83: pop    r15
    0x2274c85: pop    rbp
    0x2274c86: ret
    0x2274c87: jmp    2274c8d
    0x2274c89: jmp    2274c8d
    0x2274c8b: jmp    2274c8d
    0x2274c8d: mov    r14,rax
    0x2274c90: mov    rdi,rsp
    0x2274c93: call   1e86e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::~DefinitionReferenceCollection()@plt>
    0x2274c98: mov    rdi,rbx
    0x2274c9b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274ca0: mov    rdi,r14
    0x2274ca3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> >
// XP2 pending 0x2274cb0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> & referencedDefinitions) {
    /* XP2 assembly
    0x2274cb0: push   rbp
    0x2274cb1: push   r15
    0x2274cb3: push   r14
    0x2274cb5: push   r13
    0x2274cb7: push   r12
    0x2274cb9: push   rbx
    0x2274cba: sub    rsp,0x18
    0x2274cbe: mov    r14,rdx
    0x2274cc1: mov    r12,rsi
    0x2274cc4: mov    rbx,rdi
    0x2274cc7: mov    rax,QWORD PTR [rbx]
    0x2274cca: mov    r15,QWORD PTR [rax+0x18]
    0x2274cce: call   1f15d60 <GameCore::Definition::UnitReplacesCollectionPropertyBuilder::GetPropertySql()@plt>
    0x2274cd3: mov    edx,0xffffffff
    0x2274cd8: mov    rdi,rbx
    0x2274cdb: mov    rsi,rax
    0x2274cde: call   r15
    0x2274ce1: mov    rbx,rax
    0x2274ce4: test   rbx,rbx
    0x2274ce7: je     2274da8
    0x2274ced: mov    rdi,r12
    0x2274cf0: call   1e86470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin()@plt>
    0x2274cf5: mov    r15,rax
    0x2274cf8: mov    rdi,r12
    0x2274cfb: call   1eff4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end()@plt>
    0x2274d00: mov    r12,rax
    0x2274d03: cmp    r15,r12
    0x2274d06: je     2274da0
    0x2274d0c: mov    r13,rsp
    0x2274d0f: mov    rdi,r13
    0x2274d12: call   1f930b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::DefinitionReferenceCollection()@plt>
    0x2274d17: mov    rax,QWORD PTR [rbx]
    0x2274d1a: mov    rbp,QWORD PTR [rax+0x68]
    0x2274d1e: mov    rdi,QWORD PTR [r15]
    0x2274d21: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x2274d26: mov    esi,0x1
    0x2274d2b: mov    rdi,rbx
    0x2274d2e: mov    edx,eax
    0x2274d30: call   rbp
    0x2274d32: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2274d40: mov    rax,QWORD PTR [rbx]
    0x2274d43: mov    rdi,rbx
    0x2274d46: call   QWORD PTR [rax+0x20]
    0x2274d49: test   al,al
    0x2274d4b: je     2274d77
    0x2274d4d: mov    rax,QWORD PTR [rbx]
    0x2274d50: xor    esi,esi
    0x2274d52: mov    rdi,rbx
    0x2274d55: call   QWORD PTR [rax+0xf8]
    0x2274d5b: mov    rdi,r14
    0x2274d5e: mov    esi,eax
    0x2274d60: call   1eeccd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::AtRow(int) const@plt>
    0x2274d65: test   rax,rax
    0x2274d68: je     2274d40
    0x2274d6a: mov    rdi,r13
    0x2274d6d: mov    rsi,rax
    0x2274d70: call   1e0f160 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::push_back(GameCore::Definition::UnitReplace const*)@plt>
    0x2274d75: jmp    2274d40
    0x2274d77: mov    rdi,QWORD PTR [r15]
    0x2274d7a: mov    rsi,r13
    0x2274d7d: call   1e2ca90 <GameCore::Definition::UnitReplacesCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>&&)@plt>
    0x2274d82: mov    rax,QWORD PTR [rbx]
    0x2274d85: mov    rdi,rbx
    0x2274d88: call   QWORD PTR [rax+0x38]
    0x2274d8b: mov    rdi,r13
    0x2274d8e: call   1e86e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::~DefinitionReferenceCollection()@plt>
    0x2274d93: add    r15,0x8
    0x2274d97: cmp    r15,r12
    0x2274d9a: jne    2274d0f
    0x2274da0: mov    rdi,rbx
    0x2274da3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274da8: add    rsp,0x18
    0x2274dac: pop    rbx
    0x2274dad: pop    r12
    0x2274daf: pop    r13
    0x2274db1: pop    r14
    0x2274db3: pop    r15
    0x2274db5: pop    rbp
    0x2274db6: ret
    0x2274db7: jmp    2274dbd
    0x2274db9: jmp    2274dbd
    0x2274dbb: jmp    2274dbd
    0x2274dbd: mov    r14,rax
    0x2274dc0: mov    rdi,rsp
    0x2274dc3: call   1e86e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::~DefinitionReferenceCollection()@plt>
    0x2274dc8: mov    rdi,rbx
    0x2274dcb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2274dd0: mov    rdi,r14
    0x2274dd3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2274cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> >
// XP2 pending 0x2277c80
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x2277c80: push   rbp
    0x2277c81: push   r15
    0x2277c83: push   r14
    0x2277c85: push   r13
    0x2277c87: push   r12
    0x2277c89: push   rbx
    0x2277c8a: sub    rsp,0x18
    0x2277c8e: mov    r14,rdx
    0x2277c91: mov    r12,rsi
    0x2277c94: mov    rbx,rdi
    0x2277c97: mov    rax,QWORD PTR [rbx]
    0x2277c9a: mov    r15,QWORD PTR [rax+0x18]
    0x2277c9e: call   1f507d0 <GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder::GetPropertySql()@plt>
    0x2277ca3: mov    edx,0xffffffff
    0x2277ca8: mov    rdi,rbx
    0x2277cab: mov    rsi,rax
    0x2277cae: call   r15
    0x2277cb1: mov    rbx,rax
    0x2277cb4: test   rbx,rbx
    0x2277cb7: je     2277d78
    0x2277cbd: mov    rdi,r12
    0x2277cc0: call   1e1d0a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin()@plt>
    0x2277cc5: mov    r15,rax
    0x2277cc8: mov    rdi,r12
    0x2277ccb: call   1e0a400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end()@plt>
    0x2277cd0: mov    r12,rax
    0x2277cd3: cmp    r15,r12
    0x2277cd6: je     2277d70
    0x2277cdc: mov    r13,rsp
    0x2277cdf: mov    rdi,r13
    0x2277ce2: call   1f89f40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::DefinitionReferenceCollection()@plt>
    0x2277ce7: mov    rax,QWORD PTR [rbx]
    0x2277cea: mov    rbp,QWORD PTR [rax+0x68]
    0x2277cee: mov    rdi,QWORD PTR [r15]
    0x2277cf1: call   1ed5630 <GameCore::Definition::Yield::GetDatabaseRowId() const@plt>
    0x2277cf6: mov    esi,0x1
    0x2277cfb: mov    rdi,rbx
    0x2277cfe: mov    edx,eax
    0x2277d00: call   rbp
    0x2277d02: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2277d10: mov    rax,QWORD PTR [rbx]
    0x2277d13: mov    rdi,rbx
    0x2277d16: call   QWORD PTR [rax+0x20]
    0x2277d19: test   al,al
    0x2277d1b: je     2277d47
    0x2277d1d: mov    rax,QWORD PTR [rbx]
    0x2277d20: xor    esi,esi
    0x2277d22: mov    rdi,rbx
    0x2277d25: call   QWORD PTR [rax+0xf8]
    0x2277d2b: mov    rdi,r14
    0x2277d2e: mov    esi,eax
    0x2277d30: call   1e47b50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::AtRow(int) const@plt>
    0x2277d35: test   rax,rax
    0x2277d38: je     2277d10
    0x2277d3a: mov    rdi,r13
    0x2277d3d: mov    rsi,rax
    0x2277d40: call   1eebff0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::push_back(GameCore::Definition::Improvement_BonusYieldChange const*)@plt>
    0x2277d45: jmp    2277d10
    0x2277d47: mov    rdi,QWORD PTR [r15]
    0x2277d4a: mov    rsi,r13
    0x2277d4d: call   1ed10d0 <GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder::AssignProperty(GameCore::Definition::Yield*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>&&)@plt>
    0x2277d52: mov    rax,QWORD PTR [rbx]
    0x2277d55: mov    rdi,rbx
    0x2277d58: call   QWORD PTR [rax+0x38]
    0x2277d5b: mov    rdi,r13
    0x2277d5e: call   1e0ead0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::~DefinitionReferenceCollection()@plt>
    0x2277d63: add    r15,0x8
    0x2277d67: cmp    r15,r12
    0x2277d6a: jne    2277cdf
    0x2277d70: mov    rdi,rbx
    0x2277d73: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2277d78: add    rsp,0x18
    0x2277d7c: pop    rbx
    0x2277d7d: pop    r12
    0x2277d7f: pop    r13
    0x2277d81: pop    r14
    0x2277d83: pop    r15
    0x2277d85: pop    rbp
    0x2277d86: ret
    0x2277d87: jmp    2277d8d
    0x2277d89: jmp    2277d8d
    0x2277d8b: jmp    2277d8d
    0x2277d8d: mov    r14,rax
    0x2277d90: mov    rdi,rsp
    0x2277d93: call   1e0ead0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::~DefinitionReferenceCollection()@plt>
    0x2277d98: mov    rdi,rbx
    0x2277d9b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2277da0: mov    rdi,r14
    0x2277da3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldResourceChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> >
// XP2 pending 0x2277db0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldResourceChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x2277db0: push   rbp
    0x2277db1: push   r15
    0x2277db3: push   r14
    0x2277db5: push   r13
    0x2277db7: push   r12
    0x2277db9: push   rbx
    0x2277dba: sub    rsp,0x18
    0x2277dbe: mov    r14,rdx
    0x2277dc1: mov    r12,rsi
    0x2277dc4: mov    rbx,rdi
    0x2277dc7: mov    rax,QWORD PTR [rbx]
    0x2277dca: mov    r15,QWORD PTR [rax+0x18]
    0x2277dce: call   1eec700 <GameCore::Definition::YieldResourceChange_RefsPropertyBuilder::GetPropertySql()@plt>
    0x2277dd3: mov    edx,0xffffffff
    0x2277dd8: mov    rdi,rbx
    0x2277ddb: mov    rsi,rax
    0x2277dde: call   r15
    0x2277de1: mov    rbx,rax
    0x2277de4: test   rbx,rbx
    0x2277de7: je     2277ea8
    0x2277ded: mov    rdi,r12
    0x2277df0: call   1e1d0a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin()@plt>
    0x2277df5: mov    r15,rax
    0x2277df8: mov    rdi,r12
    0x2277dfb: call   1e0a400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end()@plt>
    0x2277e00: mov    r12,rax
    0x2277e03: cmp    r15,r12
    0x2277e06: je     2277ea0
    0x2277e0c: mov    r13,rsp
    0x2277e0f: mov    rdi,r13
    0x2277e12: call   1f21e50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2277e17: mov    rax,QWORD PTR [rbx]
    0x2277e1a: mov    rbp,QWORD PTR [rax+0x68]
    0x2277e1e: mov    rdi,QWORD PTR [r15]
    0x2277e21: call   1ed5630 <GameCore::Definition::Yield::GetDatabaseRowId() const@plt>
    0x2277e26: mov    esi,0x1
    0x2277e2b: mov    rdi,rbx
    0x2277e2e: mov    edx,eax
    0x2277e30: call   rbp
    0x2277e32: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2277e40: mov    rax,QWORD PTR [rbx]
    0x2277e43: mov    rdi,rbx
    0x2277e46: call   QWORD PTR [rax+0x20]
    0x2277e49: test   al,al
    0x2277e4b: je     2277e77
    0x2277e4d: mov    rax,QWORD PTR [rbx]
    0x2277e50: xor    esi,esi
    0x2277e52: mov    rdi,rbx
    0x2277e55: call   QWORD PTR [rax+0xf8]
    0x2277e5b: mov    rdi,r14
    0x2277e5e: mov    esi,eax
    0x2277e60: call   1f0cac0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::AtRow(int) const@plt>
    0x2277e65: test   rax,rax
    0x2277e68: je     2277e40
    0x2277e6a: mov    rdi,r13
    0x2277e6d: mov    rsi,rax
    0x2277e70: call   1f7f400 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::push_back(GameCore::Definition::Resource_YieldChange const*)@plt>
    0x2277e75: jmp    2277e40
    0x2277e77: mov    rdi,QWORD PTR [r15]
    0x2277e7a: mov    rsi,r13
    0x2277e7d: call   1f01f50 <GameCore::Definition::YieldResourceChange_RefsPropertyBuilder::AssignProperty(GameCore::Definition::Yield*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>&&)@plt>
    0x2277e82: mov    rax,QWORD PTR [rbx]
    0x2277e85: mov    rdi,rbx
    0x2277e88: call   QWORD PTR [rax+0x38]
    0x2277e8b: mov    rdi,r13
    0x2277e8e: call   1f63060 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2277e93: add    r15,0x8
    0x2277e97: cmp    r15,r12
    0x2277e9a: jne    2277e0f
    0x2277ea0: mov    rdi,rbx
    0x2277ea3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2277ea8: add    rsp,0x18
    0x2277eac: pop    rbx
    0x2277ead: pop    r12
    0x2277eaf: pop    r13
    0x2277eb1: pop    r14
    0x2277eb3: pop    r15
    0x2277eb5: pop    rbp
    0x2277eb6: ret
    0x2277eb7: jmp    2277ebd
    0x2277eb9: jmp    2277ebd
    0x2277ebb: jmp    2277ebd
    0x2277ebd: mov    r14,rax
    0x2277ec0: mov    rdi,rsp
    0x2277ec3: call   1f63060 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2277ec8: mov    rdi,rbx
    0x2277ecb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2277ed0: mov    rdi,r14
    0x2277ed3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange> >
// XP2 pending 0x2277ee0
void GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange> >::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> & referencedDefinitions) {
    /* XP2 assembly
    0x2277ee0: push   rbp
    0x2277ee1: push   r15
    0x2277ee3: push   r14
    0x2277ee5: push   r13
    0x2277ee7: push   r12
    0x2277ee9: push   rbx
    0x2277eea: sub    rsp,0x18
    0x2277eee: mov    r14,rdx
    0x2277ef1: mov    r12,rsi
    0x2277ef4: mov    rbx,rdi
    0x2277ef7: mov    rax,QWORD PTR [rbx]
    0x2277efa: mov    r15,QWORD PTR [rax+0x18]
    0x2277efe: call   1e35960 <GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder::GetPropertySql()@plt>
    0x2277f03: mov    edx,0xffffffff
    0x2277f08: mov    rdi,rbx
    0x2277f0b: mov    rsi,rax
    0x2277f0e: call   r15
    0x2277f11: mov    rbx,rax
    0x2277f14: test   rbx,rbx
    0x2277f17: je     2277fd8
    0x2277f1d: mov    rdi,r12
    0x2277f20: call   1e1d0a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin()@plt>
    0x2277f25: mov    r15,rax
    0x2277f28: mov    rdi,r12
    0x2277f2b: call   1e0a400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end()@plt>
    0x2277f30: mov    r12,rax
    0x2277f33: cmp    r15,r12
    0x2277f36: je     2277fd0
    0x2277f3c: mov    r13,rsp
    0x2277f3f: mov    rdi,r13
    0x2277f42: call   1f9f050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2277f47: mov    rax,QWORD PTR [rbx]
    0x2277f4a: mov    rbp,QWORD PTR [rax+0x68]
    0x2277f4e: mov    rdi,QWORD PTR [r15]
    0x2277f51: call   1ed5630 <GameCore::Definition::Yield::GetDatabaseRowId() const@plt>
    0x2277f56: mov    esi,0x1
    0x2277f5b: mov    rdi,rbx
    0x2277f5e: mov    edx,eax
    0x2277f60: call   rbp
    0x2277f62: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2277f70: mov    rax,QWORD PTR [rbx]
    0x2277f73: mov    rdi,rbx
    0x2277f76: call   QWORD PTR [rax+0x20]
    0x2277f79: test   al,al
    0x2277f7b: je     2277fa7
    0x2277f7d: mov    rax,QWORD PTR [rbx]
    0x2277f80: xor    esi,esi
    0x2277f82: mov    rdi,rbx
    0x2277f85: call   QWORD PTR [rax+0xf8]
    0x2277f8b: mov    rdi,r14
    0x2277f8e: mov    esi,eax
    0x2277f90: call   1ea1b40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::AtRow(int) const@plt>
    0x2277f95: test   rax,rax
    0x2277f98: je     2277f70
    0x2277f9a: mov    rdi,r13
    0x2277f9d: mov    rsi,rax
    0x2277fa0: call   1f84340 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>::push_back(GameCore::Definition::Terrain_YieldChange const*)@plt>
    0x2277fa5: jmp    2277f70
    0x2277fa7: mov    rdi,QWORD PTR [r15]
    0x2277faa: mov    rsi,r13
    0x2277fad: call   1f0a590 <GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder::AssignProperty(GameCore::Definition::Yield*, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>&&)@plt>
    0x2277fb2: mov    rax,QWORD PTR [rbx]
    0x2277fb5: mov    rdi,rbx
    0x2277fb8: call   QWORD PTR [rax+0x38]
    0x2277fbb: mov    rdi,r13
    0x2277fbe: call   1e8aab0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2277fc3: add    r15,0x8
    0x2277fc7: cmp    r15,r12
    0x2277fca: jne    2277f3f
    0x2277fd0: mov    rdi,rbx
    0x2277fd3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2277fd8: add    rsp,0x18
    0x2277fdc: pop    rbx
    0x2277fdd: pop    r12
    0x2277fdf: pop    r13
    0x2277fe1: pop    r14
    0x2277fe3: pop    r15
    0x2277fe5: pop    rbp
    0x2277fe6: ret
    0x2277fe7: jmp    2277fed
    0x2277fe9: jmp    2277fed
    0x2277feb: jmp    2277fed
    0x2277fed: mov    r14,rax
    0x2277ff0: mov    rdi,rsp
    0x2277ff3: call   1e8aab0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2277ff8: mov    rdi,rbx
    0x2277ffb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2278000: mov    rdi,r14
    0x2278003: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277ee0";
}
#endif // XP2 scaffold
