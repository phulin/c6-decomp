
#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder>
// XP2 pending 0x223f560
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x223f560: push   r15
    0x223f562: push   r14
    0x223f564: push   r13
    0x223f566: push   r12
    0x223f568: push   rbx
    0x223f569: mov    r14,rdx
    0x223f56c: mov    r12,rsi
    0x223f56f: mov    rbx,rdi
    0x223f572: mov    rax,QWORD PTR [rbx]
    0x223f575: mov    r15,QWORD PTR [rax+0x18]
    0x223f579: call   1e00ab0 <GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x223f57e: mov    edx,0xffffffff
    0x223f583: mov    rdi,rbx
    0x223f586: mov    rsi,rax
    0x223f589: call   r15
    0x223f58c: mov    r15,rax
    0x223f58f: test   r15,r15
    0x223f592: je     223f634
    0x223f598: mov    rdi,r12
    0x223f59b: call   1f285a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::begin()@plt>
    0x223f5a0: mov    rbx,rax
    0x223f5a3: mov    rdi,r12
    0x223f5a6: call   1ef8fb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::end()@plt>
    0x223f5ab: mov    r12,rax
    0x223f5ae: cmp    rbx,r12
    0x223f5b1: je     223f623
    0x223f5b3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223f5c0: mov    rax,QWORD PTR [r15]
    0x223f5c3: mov    r13,QWORD PTR [rax+0x68]
    0x223f5c7: mov    rdi,QWORD PTR [rbx]
    0x223f5ca: call   1ec72e0 <GameCore::Definition::MutuallyExclusiveBuilding::GetDatabaseRowId() const@plt>
    0x223f5cf: mov    esi,0x1
    0x223f5d4: mov    rdi,r15
    0x223f5d7: mov    edx,eax
    0x223f5d9: call   r13
    0x223f5dc: mov    rax,QWORD PTR [r15]
    0x223f5df: mov    rdi,r15
    0x223f5e2: call   QWORD PTR [rax+0x20]
    0x223f5e5: test   al,al
    0x223f5e7: je     223f611
    0x223f5e9: mov    rax,QWORD PTR [r15]
    0x223f5ec: xor    esi,esi
    0x223f5ee: mov    rdi,r15
    0x223f5f1: call   QWORD PTR [rax+0xf8]
    0x223f5f7: mov    rdi,r14
    0x223f5fa: mov    esi,eax
    0x223f5fc: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x223f601: test   rax,rax
    0x223f604: je     223f611
    0x223f606: mov    rdi,QWORD PTR [rbx]
    0x223f609: mov    rsi,rax
    0x223f60c: call   1f30bd0 <GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding*, GameCore::Definition::Building const*)@plt>
    0x223f611: mov    rax,QWORD PTR [r15]
    0x223f614: mov    rdi,r15
    0x223f617: call   QWORD PTR [rax+0x38]
    0x223f61a: add    rbx,0x8
    0x223f61e: cmp    r12,rbx
    0x223f621: jne    223f5c0
    0x223f623: mov    rdi,r15
    0x223f626: pop    rbx
    0x223f627: pop    r12
    0x223f629: pop    r13
    0x223f62b: pop    r14
    0x223f62d: pop    r15
    0x223f62f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f634: pop    rbx
    0x223f635: pop    r12
    0x223f637: pop    r13
    0x223f639: pop    r14
    0x223f63b: pop    r15
    0x223f63d: ret
    0x223f63e: jmp    223f642
    0x223f640: jmp    223f642
    0x223f642: mov    rbx,rax
    0x223f645: mov    rdi,r15
    0x223f648: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f64d: mov    rdi,rbx
    0x223f650: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder>
// XP2 pending 0x223f660
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x223f660: push   r15
    0x223f662: push   r14
    0x223f664: push   r13
    0x223f666: push   r12
    0x223f668: push   rbx
    0x223f669: mov    r14,rdx
    0x223f66c: mov    r12,rsi
    0x223f66f: mov    rbx,rdi
    0x223f672: mov    rax,QWORD PTR [rbx]
    0x223f675: mov    r15,QWORD PTR [rax+0x18]
    0x223f679: call   1ea0180 <GameCore::Definition::MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x223f67e: mov    edx,0xffffffff
    0x223f683: mov    rdi,rbx
    0x223f686: mov    rsi,rax
    0x223f689: call   r15
    0x223f68c: mov    r15,rax
    0x223f68f: test   r15,r15
    0x223f692: je     223f734
    0x223f698: mov    rdi,r12
    0x223f69b: call   1f285a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::begin()@plt>
    0x223f6a0: mov    rbx,rax
    0x223f6a3: mov    rdi,r12
    0x223f6a6: call   1ef8fb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::end()@plt>
    0x223f6ab: mov    r12,rax
    0x223f6ae: cmp    rbx,r12
    0x223f6b1: je     223f723
    0x223f6b3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223f6c0: mov    rax,QWORD PTR [r15]
    0x223f6c3: mov    r13,QWORD PTR [rax+0x68]
    0x223f6c7: mov    rdi,QWORD PTR [rbx]
    0x223f6ca: call   1ec72e0 <GameCore::Definition::MutuallyExclusiveBuilding::GetDatabaseRowId() const@plt>
    0x223f6cf: mov    esi,0x1
    0x223f6d4: mov    rdi,r15
    0x223f6d7: mov    edx,eax
    0x223f6d9: call   r13
    0x223f6dc: mov    rax,QWORD PTR [r15]
    0x223f6df: mov    rdi,r15
    0x223f6e2: call   QWORD PTR [rax+0x20]
    0x223f6e5: test   al,al
    0x223f6e7: je     223f711
    0x223f6e9: mov    rax,QWORD PTR [r15]
    0x223f6ec: xor    esi,esi
    0x223f6ee: mov    rdi,r15
    0x223f6f1: call   QWORD PTR [rax+0xf8]
    0x223f6f7: mov    rdi,r14
    0x223f6fa: mov    esi,eax
    0x223f6fc: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x223f701: test   rax,rax
    0x223f704: je     223f711
    0x223f706: mov    rdi,QWORD PTR [rbx]
    0x223f709: mov    rsi,rax
    0x223f70c: call   1e9ead0 <GameCore::Definition::MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding*, GameCore::Definition::Building const*)@plt>
    0x223f711: mov    rax,QWORD PTR [r15]
    0x223f714: mov    rdi,r15
    0x223f717: call   QWORD PTR [rax+0x38]
    0x223f71a: add    rbx,0x8
    0x223f71e: cmp    r12,rbx
    0x223f721: jne    223f6c0
    0x223f723: mov    rdi,r15
    0x223f726: pop    rbx
    0x223f727: pop    r12
    0x223f729: pop    r13
    0x223f72b: pop    r14
    0x223f72d: pop    r15
    0x223f72f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f734: pop    rbx
    0x223f735: pop    r12
    0x223f737: pop    r13
    0x223f739: pop    r14
    0x223f73b: pop    r15
    0x223f73d: ret
    0x223f73e: jmp    223f742
    0x223f740: jmp    223f742
    0x223f742: mov    rbx,rax
    0x223f745: mov    rdi,r15
    0x223f748: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f74d: mov    rdi,rbx
    0x223f750: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveDistrictDistrictReferencePropertyBuilder>
// XP2 pending 0x223f7d0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveDistrictDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x223f7d0: push   r15
    0x223f7d2: push   r14
    0x223f7d4: push   r13
    0x223f7d6: push   r12
    0x223f7d8: push   rbx
    0x223f7d9: mov    r14,rdx
    0x223f7dc: mov    r12,rsi
    0x223f7df: mov    rbx,rdi
    0x223f7e2: mov    rax,QWORD PTR [rbx]
    0x223f7e5: mov    r15,QWORD PTR [rax+0x18]
    0x223f7e9: call   1f16630 <GameCore::Definition::MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x223f7ee: mov    edx,0xffffffff
    0x223f7f3: mov    rdi,rbx
    0x223f7f6: mov    rsi,rax
    0x223f7f9: call   r15
    0x223f7fc: mov    r15,rax
    0x223f7ff: test   r15,r15
    0x223f802: je     223f8a4
    0x223f808: mov    rdi,r12
    0x223f80b: call   1e96f50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::begin()@plt>
    0x223f810: mov    rbx,rax
    0x223f813: mov    rdi,r12
    0x223f816: call   1f13d90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::end()@plt>
    0x223f81b: mov    r12,rax
    0x223f81e: cmp    rbx,r12
    0x223f821: je     223f893
    0x223f823: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223f830: mov    rax,QWORD PTR [r15]
    0x223f833: mov    r13,QWORD PTR [rax+0x68]
    0x223f837: mov    rdi,QWORD PTR [rbx]
    0x223f83a: call   1eafab0 <GameCore::Definition::MutuallyExclusiveDistrict::GetDatabaseRowId() const@plt>
    0x223f83f: mov    esi,0x1
    0x223f844: mov    rdi,r15
    0x223f847: mov    edx,eax
    0x223f849: call   r13
    0x223f84c: mov    rax,QWORD PTR [r15]
    0x223f84f: mov    rdi,r15
    0x223f852: call   QWORD PTR [rax+0x20]
    0x223f855: test   al,al
    0x223f857: je     223f881
    0x223f859: mov    rax,QWORD PTR [r15]
    0x223f85c: xor    esi,esi
    0x223f85e: mov    rdi,r15
    0x223f861: call   QWORD PTR [rax+0xf8]
    0x223f867: mov    rdi,r14
    0x223f86a: mov    esi,eax
    0x223f86c: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x223f871: test   rax,rax
    0x223f874: je     223f881
    0x223f876: mov    rdi,QWORD PTR [rbx]
    0x223f879: mov    rsi,rax
    0x223f87c: call   1eeb0e0 <GameCore::Definition::MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict*, GameCore::Definition::District const*)@plt>
    0x223f881: mov    rax,QWORD PTR [r15]
    0x223f884: mov    rdi,r15
    0x223f887: call   QWORD PTR [rax+0x38]
    0x223f88a: add    rbx,0x8
    0x223f88e: cmp    r12,rbx
    0x223f891: jne    223f830
    0x223f893: mov    rdi,r15
    0x223f896: pop    rbx
    0x223f897: pop    r12
    0x223f899: pop    r13
    0x223f89b: pop    r14
    0x223f89d: pop    r15
    0x223f89f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f8a4: pop    rbx
    0x223f8a5: pop    r12
    0x223f8a7: pop    r13
    0x223f8a9: pop    r14
    0x223f8ab: pop    r15
    0x223f8ad: ret
    0x223f8ae: jmp    223f8b2
    0x223f8b0: jmp    223f8b2
    0x223f8b2: mov    rbx,rax
    0x223f8b5: mov    rdi,r15
    0x223f8b8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f8bd: mov    rdi,rbx
    0x223f8c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder>
// XP2 pending 0x223f8d0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x223f8d0: push   r15
    0x223f8d2: push   r14
    0x223f8d4: push   r13
    0x223f8d6: push   r12
    0x223f8d8: push   rbx
    0x223f8d9: mov    r14,rdx
    0x223f8dc: mov    r12,rsi
    0x223f8df: mov    rbx,rdi
    0x223f8e2: mov    rax,QWORD PTR [rbx]
    0x223f8e5: mov    r15,QWORD PTR [rax+0x18]
    0x223f8e9: call   1f07260 <GameCore::Definition::MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x223f8ee: mov    edx,0xffffffff
    0x223f8f3: mov    rdi,rbx
    0x223f8f6: mov    rsi,rax
    0x223f8f9: call   r15
    0x223f8fc: mov    r15,rax
    0x223f8ff: test   r15,r15
    0x223f902: je     223f9a4
    0x223f908: mov    rdi,r12
    0x223f90b: call   1e96f50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::begin()@plt>
    0x223f910: mov    rbx,rax
    0x223f913: mov    rdi,r12
    0x223f916: call   1f13d90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::end()@plt>
    0x223f91b: mov    r12,rax
    0x223f91e: cmp    rbx,r12
    0x223f921: je     223f993
    0x223f923: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223f930: mov    rax,QWORD PTR [r15]
    0x223f933: mov    r13,QWORD PTR [rax+0x68]
    0x223f937: mov    rdi,QWORD PTR [rbx]
    0x223f93a: call   1eafab0 <GameCore::Definition::MutuallyExclusiveDistrict::GetDatabaseRowId() const@plt>
    0x223f93f: mov    esi,0x1
    0x223f944: mov    rdi,r15
    0x223f947: mov    edx,eax
    0x223f949: call   r13
    0x223f94c: mov    rax,QWORD PTR [r15]
    0x223f94f: mov    rdi,r15
    0x223f952: call   QWORD PTR [rax+0x20]
    0x223f955: test   al,al
    0x223f957: je     223f981
    0x223f959: mov    rax,QWORD PTR [r15]
    0x223f95c: xor    esi,esi
    0x223f95e: mov    rdi,r15
    0x223f961: call   QWORD PTR [rax+0xf8]
    0x223f967: mov    rdi,r14
    0x223f96a: mov    esi,eax
    0x223f96c: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x223f971: test   rax,rax
    0x223f974: je     223f981
    0x223f976: mov    rdi,QWORD PTR [rbx]
    0x223f979: mov    rsi,rax
    0x223f97c: call   1e384c0 <GameCore::Definition::MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict*, GameCore::Definition::District const*)@plt>
    0x223f981: mov    rax,QWORD PTR [r15]
    0x223f984: mov    rdi,r15
    0x223f987: call   QWORD PTR [rax+0x38]
    0x223f98a: add    rbx,0x8
    0x223f98e: cmp    r12,rbx
    0x223f991: jne    223f930
    0x223f993: mov    rdi,r15
    0x223f996: pop    rbx
    0x223f997: pop    r12
    0x223f999: pop    r13
    0x223f99b: pop    r14
    0x223f99d: pop    r15
    0x223f99f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f9a4: pop    rbx
    0x223f9a5: pop    r12
    0x223f9a7: pop    r13
    0x223f9a9: pop    r14
    0x223f9ab: pop    r15
    0x223f9ad: ret
    0x223f9ae: jmp    223f9b2
    0x223f9b0: jmp    223f9b2
    0x223f9b2: mov    rbx,rax
    0x223f9b5: mov    rdi,r15
    0x223f9b8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223f9bd: mov    rdi,rbx
    0x223f9c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedDesertCivilizationNamedDesertReferencePropertyBuilder>
// XP2 pending 0x223fbf0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedDesertCivilizationNamedDesertReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> & referencedDefinitions) {
    /* XP2 assembly
    0x223fbf0: push   r15
    0x223fbf2: push   r14
    0x223fbf4: push   r13
    0x223fbf6: push   r12
    0x223fbf8: push   rbx
    0x223fbf9: mov    r14,rdx
    0x223fbfc: mov    r12,rsi
    0x223fbff: mov    rbx,rdi
    0x223fc02: mov    rax,QWORD PTR [rbx]
    0x223fc05: mov    r15,QWORD PTR [rax+0x18]
    0x223fc09: call   1ec0db0 <GameCore::Definition::NamedDesertCivilizationNamedDesertReferencePropertyBuilder::GetPropertySql()@plt>
    0x223fc0e: mov    edx,0xffffffff
    0x223fc13: mov    rdi,rbx
    0x223fc16: mov    rsi,rax
    0x223fc19: call   r15
    0x223fc1c: mov    r15,rax
    0x223fc1f: test   r15,r15
    0x223fc22: je     223fcc4
    0x223fc28: mov    rdi,r12
    0x223fc2b: call   1f7c2e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::begin()@plt>
    0x223fc30: mov    rbx,rax
    0x223fc33: mov    rdi,r12
    0x223fc36: call   1f8b620 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::end()@plt>
    0x223fc3b: mov    r12,rax
    0x223fc3e: cmp    rbx,r12
    0x223fc41: je     223fcb3
    0x223fc43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223fc50: mov    rax,QWORD PTR [r15]
    0x223fc53: mov    r13,QWORD PTR [rax+0x68]
    0x223fc57: mov    rdi,QWORD PTR [rbx]
    0x223fc5a: call   1eca300 <GameCore::Definition::NamedDesertCivilization::GetDatabaseRowId() const@plt>
    0x223fc5f: mov    esi,0x1
    0x223fc64: mov    rdi,r15
    0x223fc67: mov    edx,eax
    0x223fc69: call   r13
    0x223fc6c: mov    rax,QWORD PTR [r15]
    0x223fc6f: mov    rdi,r15
    0x223fc72: call   QWORD PTR [rax+0x20]
    0x223fc75: test   al,al
    0x223fc77: je     223fca1
    0x223fc79: mov    rax,QWORD PTR [r15]
    0x223fc7c: xor    esi,esi
    0x223fc7e: mov    rdi,r15
    0x223fc81: call   QWORD PTR [rax+0xf8]
    0x223fc87: mov    rdi,r14
    0x223fc8a: mov    esi,eax
    0x223fc8c: call   1e66c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::AtRow(int) const@plt>
    0x223fc91: test   rax,rax
    0x223fc94: je     223fca1
    0x223fc96: mov    rdi,QWORD PTR [rbx]
    0x223fc99: mov    rsi,rax
    0x223fc9c: call   1e642f0 <GameCore::Definition::NamedDesertCivilizationNamedDesertReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedDesertCivilization*, GameCore::Definition::NamedDesert const*)@plt>
    0x223fca1: mov    rax,QWORD PTR [r15]
    0x223fca4: mov    rdi,r15
    0x223fca7: call   QWORD PTR [rax+0x38]
    0x223fcaa: add    rbx,0x8
    0x223fcae: cmp    r12,rbx
    0x223fcb1: jne    223fc50
    0x223fcb3: mov    rdi,r15
    0x223fcb6: pop    rbx
    0x223fcb7: pop    r12
    0x223fcb9: pop    r13
    0x223fcbb: pop    r14
    0x223fcbd: pop    r15
    0x223fcbf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223fcc4: pop    rbx
    0x223fcc5: pop    r12
    0x223fcc7: pop    r13
    0x223fcc9: pop    r14
    0x223fccb: pop    r15
    0x223fccd: ret
    0x223fcce: jmp    223fcd2
    0x223fcd0: jmp    223fcd2
    0x223fcd2: mov    rbx,rax
    0x223fcd5: mov    rdi,r15
    0x223fcd8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223fcdd: mov    rdi,rbx
    0x223fce0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223fbf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder>
// XP2 pending 0x223ff10
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> & referencedDefinitions) {
    /* XP2 assembly
    0x223ff10: push   r15
    0x223ff12: push   r14
    0x223ff14: push   r13
    0x223ff16: push   r12
    0x223ff18: push   rbx
    0x223ff19: mov    r14,rdx
    0x223ff1c: mov    r12,rsi
    0x223ff1f: mov    rbx,rdi
    0x223ff22: mov    rax,QWORD PTR [rbx]
    0x223ff25: mov    r15,QWORD PTR [rax+0x18]
    0x223ff29: call   1eecfa0 <GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder::GetPropertySql()@plt>
    0x223ff2e: mov    edx,0xffffffff
    0x223ff33: mov    rdi,rbx
    0x223ff36: mov    rsi,rax
    0x223ff39: call   r15
    0x223ff3c: mov    r15,rax
    0x223ff3f: test   r15,r15
    0x223ff42: je     223ffe4
    0x223ff48: mov    rdi,r12
    0x223ff4b: call   1e9f000 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::begin()@plt>
    0x223ff50: mov    rbx,rax
    0x223ff53: mov    rdi,r12
    0x223ff56: call   1e08c60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::end()@plt>
    0x223ff5b: mov    r12,rax
    0x223ff5e: cmp    rbx,r12
    0x223ff61: je     223ffd3
    0x223ff63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x223ff70: mov    rax,QWORD PTR [r15]
    0x223ff73: mov    r13,QWORD PTR [rax+0x68]
    0x223ff77: mov    rdi,QWORD PTR [rbx]
    0x223ff7a: call   1e72ad0 <GameCore::Definition::NamedLakeCivilization::GetDatabaseRowId() const@plt>
    0x223ff7f: mov    esi,0x1
    0x223ff84: mov    rdi,r15
    0x223ff87: mov    edx,eax
    0x223ff89: call   r13
    0x223ff8c: mov    rax,QWORD PTR [r15]
    0x223ff8f: mov    rdi,r15
    0x223ff92: call   QWORD PTR [rax+0x20]
    0x223ff95: test   al,al
    0x223ff97: je     223ffc1
    0x223ff99: mov    rax,QWORD PTR [r15]
    0x223ff9c: xor    esi,esi
    0x223ff9e: mov    rdi,r15
    0x223ffa1: call   QWORD PTR [rax+0xf8]
    0x223ffa7: mov    rdi,r14
    0x223ffaa: mov    esi,eax
    0x223ffac: call   1ebb7d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::AtRow(int) const@plt>
    0x223ffb1: test   rax,rax
    0x223ffb4: je     223ffc1
    0x223ffb6: mov    rdi,QWORD PTR [rbx]
    0x223ffb9: mov    rsi,rax
    0x223ffbc: call   1f2c690 <GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedLakeCivilization*, GameCore::Definition::NamedLake const*)@plt>
    0x223ffc1: mov    rax,QWORD PTR [r15]
    0x223ffc4: mov    rdi,r15
    0x223ffc7: call   QWORD PTR [rax+0x38]
    0x223ffca: add    rbx,0x8
    0x223ffce: cmp    r12,rbx
    0x223ffd1: jne    223ff70
    0x223ffd3: mov    rdi,r15
    0x223ffd6: pop    rbx
    0x223ffd7: pop    r12
    0x223ffd9: pop    r13
    0x223ffdb: pop    r14
    0x223ffdd: pop    r15
    0x223ffdf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223ffe4: pop    rbx
    0x223ffe5: pop    r12
    0x223ffe7: pop    r13
    0x223ffe9: pop    r14
    0x223ffeb: pop    r15
    0x223ffed: ret
    0x223ffee: jmp    223fff2
    0x223fff0: jmp    223fff2
    0x223fff2: mov    rbx,rax
    0x223fff5: mov    rdi,r15
    0x223fff8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x223fffd: mov    rdi,rbx
    0x2240000: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223ff10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedMountainCivilizationNamedMountainReferencePropertyBuilder>
// XP2 pending 0x2240230
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedMountainCivilizationNamedMountainReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> & referencedDefinitions) {
    /* XP2 assembly
    0x2240230: push   r15
    0x2240232: push   r14
    0x2240234: push   r13
    0x2240236: push   r12
    0x2240238: push   rbx
    0x2240239: mov    r14,rdx
    0x224023c: mov    r12,rsi
    0x224023f: mov    rbx,rdi
    0x2240242: mov    rax,QWORD PTR [rbx]
    0x2240245: mov    r15,QWORD PTR [rax+0x18]
    0x2240249: call   1ee9a80 <GameCore::Definition::NamedMountainCivilizationNamedMountainReferencePropertyBuilder::GetPropertySql()@plt>
    0x224024e: mov    edx,0xffffffff
    0x2240253: mov    rdi,rbx
    0x2240256: mov    rsi,rax
    0x2240259: call   r15
    0x224025c: mov    r15,rax
    0x224025f: test   r15,r15
    0x2240262: je     2240304
    0x2240268: mov    rdi,r12
    0x224026b: call   1e2c5d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::begin()@plt>
    0x2240270: mov    rbx,rax
    0x2240273: mov    rdi,r12
    0x2240276: call   1e595d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::end()@plt>
    0x224027b: mov    r12,rax
    0x224027e: cmp    rbx,r12
    0x2240281: je     22402f3
    0x2240283: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2240290: mov    rax,QWORD PTR [r15]
    0x2240293: mov    r13,QWORD PTR [rax+0x68]
    0x2240297: mov    rdi,QWORD PTR [rbx]
    0x224029a: call   1e5c980 <GameCore::Definition::NamedMountainCivilization::GetDatabaseRowId() const@plt>
    0x224029f: mov    esi,0x1
    0x22402a4: mov    rdi,r15
    0x22402a7: mov    edx,eax
    0x22402a9: call   r13
    0x22402ac: mov    rax,QWORD PTR [r15]
    0x22402af: mov    rdi,r15
    0x22402b2: call   QWORD PTR [rax+0x20]
    0x22402b5: test   al,al
    0x22402b7: je     22402e1
    0x22402b9: mov    rax,QWORD PTR [r15]
    0x22402bc: xor    esi,esi
    0x22402be: mov    rdi,r15
    0x22402c1: call   QWORD PTR [rax+0xf8]
    0x22402c7: mov    rdi,r14
    0x22402ca: mov    esi,eax
    0x22402cc: call   1e955e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::AtRow(int) const@plt>
    0x22402d1: test   rax,rax
    0x22402d4: je     22402e1
    0x22402d6: mov    rdi,QWORD PTR [rbx]
    0x22402d9: mov    rsi,rax
    0x22402dc: call   1eb5040 <GameCore::Definition::NamedMountainCivilizationNamedMountainReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedMountainCivilization*, GameCore::Definition::NamedMountain const*)@plt>
    0x22402e1: mov    rax,QWORD PTR [r15]
    0x22402e4: mov    rdi,r15
    0x22402e7: call   QWORD PTR [rax+0x38]
    0x22402ea: add    rbx,0x8
    0x22402ee: cmp    r12,rbx
    0x22402f1: jne    2240290
    0x22402f3: mov    rdi,r15
    0x22402f6: pop    rbx
    0x22402f7: pop    r12
    0x22402f9: pop    r13
    0x22402fb: pop    r14
    0x22402fd: pop    r15
    0x22402ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2240304: pop    rbx
    0x2240305: pop    r12
    0x2240307: pop    r13
    0x2240309: pop    r14
    0x224030b: pop    r15
    0x224030d: ret
    0x224030e: jmp    2240312
    0x2240310: jmp    2240312
    0x2240312: mov    rbx,rax
    0x2240315: mov    rdi,r15
    0x2240318: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224031d: mov    rdi,rbx
    0x2240320: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder>
// XP2 pending 0x2240550
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> & referencedDefinitions) {
    /* XP2 assembly
    0x2240550: push   r15
    0x2240552: push   r14
    0x2240554: push   r13
    0x2240556: push   r12
    0x2240558: push   rbx
    0x2240559: mov    r14,rdx
    0x224055c: mov    r12,rsi
    0x224055f: mov    rbx,rdi
    0x2240562: mov    rax,QWORD PTR [rbx]
    0x2240565: mov    r15,QWORD PTR [rax+0x18]
    0x2240569: call   1e79a60 <GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder::GetPropertySql()@plt>
    0x224056e: mov    edx,0xffffffff
    0x2240573: mov    rdi,rbx
    0x2240576: mov    rsi,rax
    0x2240579: call   r15
    0x224057c: mov    r15,rax
    0x224057f: test   r15,r15
    0x2240582: je     2240624
    0x2240588: mov    rdi,r12
    0x224058b: call   1f3ede0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::begin()@plt>
    0x2240590: mov    rbx,rax
    0x2240593: mov    rdi,r12
    0x2240596: call   1f4f880 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::end()@plt>
    0x224059b: mov    r12,rax
    0x224059e: cmp    rbx,r12
    0x22405a1: je     2240613
    0x22405a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22405b0: mov    rax,QWORD PTR [r15]
    0x22405b3: mov    r13,QWORD PTR [rax+0x68]
    0x22405b7: mov    rdi,QWORD PTR [rbx]
    0x22405ba: call   1f8bbe0 <GameCore::Definition::NamedOceanCivilization::GetDatabaseRowId() const@plt>
    0x22405bf: mov    esi,0x1
    0x22405c4: mov    rdi,r15
    0x22405c7: mov    edx,eax
    0x22405c9: call   r13
    0x22405cc: mov    rax,QWORD PTR [r15]
    0x22405cf: mov    rdi,r15
    0x22405d2: call   QWORD PTR [rax+0x20]
    0x22405d5: test   al,al
    0x22405d7: je     2240601
    0x22405d9: mov    rax,QWORD PTR [r15]
    0x22405dc: xor    esi,esi
    0x22405de: mov    rdi,r15
    0x22405e1: call   QWORD PTR [rax+0xf8]
    0x22405e7: mov    rdi,r14
    0x22405ea: mov    esi,eax
    0x22405ec: call   1e9af20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::AtRow(int) const@plt>
    0x22405f1: test   rax,rax
    0x22405f4: je     2240601
    0x22405f6: mov    rdi,QWORD PTR [rbx]
    0x22405f9: mov    rsi,rax
    0x22405fc: call   1fa5d20 <GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedOceanCivilization*, GameCore::Definition::NamedOcean const*)@plt>
    0x2240601: mov    rax,QWORD PTR [r15]
    0x2240604: mov    rdi,r15
    0x2240607: call   QWORD PTR [rax+0x38]
    0x224060a: add    rbx,0x8
    0x224060e: cmp    r12,rbx
    0x2240611: jne    22405b0
    0x2240613: mov    rdi,r15
    0x2240616: pop    rbx
    0x2240617: pop    r12
    0x2240619: pop    r13
    0x224061b: pop    r14
    0x224061d: pop    r15
    0x224061f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2240624: pop    rbx
    0x2240625: pop    r12
    0x2240627: pop    r13
    0x2240629: pop    r14
    0x224062b: pop    r15
    0x224062d: ret
    0x224062e: jmp    2240632
    0x2240630: jmp    2240632
    0x2240632: mov    rbx,rax
    0x2240635: mov    rdi,r15
    0x2240638: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224063d: mov    rdi,rbx
    0x2240640: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedRiverCivilizationNamedRiverReferencePropertyBuilder>
// XP2 pending 0x2240870
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedRiverCivilizationNamedRiverReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> & referencedDefinitions) {
    /* XP2 assembly
    0x2240870: push   r15
    0x2240872: push   r14
    0x2240874: push   r13
    0x2240876: push   r12
    0x2240878: push   rbx
    0x2240879: mov    r14,rdx
    0x224087c: mov    r12,rsi
    0x224087f: mov    rbx,rdi
    0x2240882: mov    rax,QWORD PTR [rbx]
    0x2240885: mov    r15,QWORD PTR [rax+0x18]
    0x2240889: call   1eb6f20 <GameCore::Definition::NamedRiverCivilizationNamedRiverReferencePropertyBuilder::GetPropertySql()@plt>
    0x224088e: mov    edx,0xffffffff
    0x2240893: mov    rdi,rbx
    0x2240896: mov    rsi,rax
    0x2240899: call   r15
    0x224089c: mov    r15,rax
    0x224089f: test   r15,r15
    0x22408a2: je     2240944
    0x22408a8: mov    rdi,r12
    0x22408ab: call   1ed6390 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::begin()@plt>
    0x22408b0: mov    rbx,rax
    0x22408b3: mov    rdi,r12
    0x22408b6: call   1f946a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::end()@plt>
    0x22408bb: mov    r12,rax
    0x22408be: cmp    rbx,r12
    0x22408c1: je     2240933
    0x22408c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22408d0: mov    rax,QWORD PTR [r15]
    0x22408d3: mov    r13,QWORD PTR [rax+0x68]
    0x22408d7: mov    rdi,QWORD PTR [rbx]
    0x22408da: call   1e48000 <GameCore::Definition::NamedRiverCivilization::GetDatabaseRowId() const@plt>
    0x22408df: mov    esi,0x1
    0x22408e4: mov    rdi,r15
    0x22408e7: mov    edx,eax
    0x22408e9: call   r13
    0x22408ec: mov    rax,QWORD PTR [r15]
    0x22408ef: mov    rdi,r15
    0x22408f2: call   QWORD PTR [rax+0x20]
    0x22408f5: test   al,al
    0x22408f7: je     2240921
    0x22408f9: mov    rax,QWORD PTR [r15]
    0x22408fc: xor    esi,esi
    0x22408fe: mov    rdi,r15
    0x2240901: call   QWORD PTR [rax+0xf8]
    0x2240907: mov    rdi,r14
    0x224090a: mov    esi,eax
    0x224090c: call   1e65c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::AtRow(int) const@plt>
    0x2240911: test   rax,rax
    0x2240914: je     2240921
    0x2240916: mov    rdi,QWORD PTR [rbx]
    0x2240919: mov    rsi,rax
    0x224091c: call   1ee2950 <GameCore::Definition::NamedRiverCivilizationNamedRiverReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedRiverCivilization*, GameCore::Definition::NamedRiver const*)@plt>
    0x2240921: mov    rax,QWORD PTR [r15]
    0x2240924: mov    rdi,r15
    0x2240927: call   QWORD PTR [rax+0x38]
    0x224092a: add    rbx,0x8
    0x224092e: cmp    r12,rbx
    0x2240931: jne    22408d0
    0x2240933: mov    rdi,r15
    0x2240936: pop    rbx
    0x2240937: pop    r12
    0x2240939: pop    r13
    0x224093b: pop    r14
    0x224093d: pop    r15
    0x224093f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2240944: pop    rbx
    0x2240945: pop    r12
    0x2240947: pop    r13
    0x2240949: pop    r14
    0x224094b: pop    r15
    0x224094d: ret
    0x224094e: jmp    2240952
    0x2240950: jmp    2240952
    0x2240952: mov    rbx,rax
    0x2240955: mov    rdi,r15
    0x2240958: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224095d: mov    rdi,rbx
    0x2240960: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240870";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedSeaCivilizationNamedSeaReferencePropertyBuilder>
// XP2 pending 0x2240b90
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedSeaCivilizationNamedSeaReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> & referencedDefinitions) {
    /* XP2 assembly
    0x2240b90: push   r15
    0x2240b92: push   r14
    0x2240b94: push   r13
    0x2240b96: push   r12
    0x2240b98: push   rbx
    0x2240b99: mov    r14,rdx
    0x2240b9c: mov    r12,rsi
    0x2240b9f: mov    rbx,rdi
    0x2240ba2: mov    rax,QWORD PTR [rbx]
    0x2240ba5: mov    r15,QWORD PTR [rax+0x18]
    0x2240ba9: call   1f3f100 <GameCore::Definition::NamedSeaCivilizationNamedSeaReferencePropertyBuilder::GetPropertySql()@plt>
    0x2240bae: mov    edx,0xffffffff
    0x2240bb3: mov    rdi,rbx
    0x2240bb6: mov    rsi,rax
    0x2240bb9: call   r15
    0x2240bbc: mov    r15,rax
    0x2240bbf: test   r15,r15
    0x2240bc2: je     2240c64
    0x2240bc8: mov    rdi,r12
    0x2240bcb: call   1fb4240 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::begin()@plt>
    0x2240bd0: mov    rbx,rax
    0x2240bd3: mov    rdi,r12
    0x2240bd6: call   1edc7d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::end()@plt>
    0x2240bdb: mov    r12,rax
    0x2240bde: cmp    rbx,r12
    0x2240be1: je     2240c53
    0x2240be3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2240bf0: mov    rax,QWORD PTR [r15]
    0x2240bf3: mov    r13,QWORD PTR [rax+0x68]
    0x2240bf7: mov    rdi,QWORD PTR [rbx]
    0x2240bfa: call   1f74e20 <GameCore::Definition::NamedSeaCivilization::GetDatabaseRowId() const@plt>
    0x2240bff: mov    esi,0x1
    0x2240c04: mov    rdi,r15
    0x2240c07: mov    edx,eax
    0x2240c09: call   r13
    0x2240c0c: mov    rax,QWORD PTR [r15]
    0x2240c0f: mov    rdi,r15
    0x2240c12: call   QWORD PTR [rax+0x20]
    0x2240c15: test   al,al
    0x2240c17: je     2240c41
    0x2240c19: mov    rax,QWORD PTR [r15]
    0x2240c1c: xor    esi,esi
    0x2240c1e: mov    rdi,r15
    0x2240c21: call   QWORD PTR [rax+0xf8]
    0x2240c27: mov    rdi,r14
    0x2240c2a: mov    esi,eax
    0x2240c2c: call   1e24e50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::AtRow(int) const@plt>
    0x2240c31: test   rax,rax
    0x2240c34: je     2240c41
    0x2240c36: mov    rdi,QWORD PTR [rbx]
    0x2240c39: mov    rsi,rax
    0x2240c3c: call   1e22f70 <GameCore::Definition::NamedSeaCivilizationNamedSeaReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedSeaCivilization*, GameCore::Definition::NamedSea const*)@plt>
    0x2240c41: mov    rax,QWORD PTR [r15]
    0x2240c44: mov    rdi,r15
    0x2240c47: call   QWORD PTR [rax+0x38]
    0x2240c4a: add    rbx,0x8
    0x2240c4e: cmp    r12,rbx
    0x2240c51: jne    2240bf0
    0x2240c53: mov    rdi,r15
    0x2240c56: pop    rbx
    0x2240c57: pop    r12
    0x2240c59: pop    r13
    0x2240c5b: pop    r14
    0x2240c5d: pop    r15
    0x2240c5f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2240c64: pop    rbx
    0x2240c65: pop    r12
    0x2240c67: pop    r13
    0x2240c69: pop    r14
    0x2240c6b: pop    r15
    0x2240c6d: ret
    0x2240c6e: jmp    2240c72
    0x2240c70: jmp    2240c72
    0x2240c72: mov    rbx,rax
    0x2240c75: mov    rdi,r15
    0x2240c78: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2240c7d: mov    rdi,rbx
    0x2240c80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240b90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder>
// XP2 pending 0x2240eb0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> & referencedDefinitions) {
    /* XP2 assembly
    0x2240eb0: push   r15
    0x2240eb2: push   r14
    0x2240eb4: push   r13
    0x2240eb6: push   r12
    0x2240eb8: push   rbx
    0x2240eb9: mov    r14,rdx
    0x2240ebc: mov    r12,rsi
    0x2240ebf: mov    rbx,rdi
    0x2240ec2: mov    rax,QWORD PTR [rbx]
    0x2240ec5: mov    r15,QWORD PTR [rax+0x18]
    0x2240ec9: call   1eeb550 <GameCore::Definition::NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::GetPropertySql()@plt>
    0x2240ece: mov    edx,0xffffffff
    0x2240ed3: mov    rdi,rbx
    0x2240ed6: mov    rsi,rax
    0x2240ed9: call   r15
    0x2240edc: mov    r15,rax
    0x2240edf: test   r15,r15
    0x2240ee2: je     2240f84
    0x2240ee8: mov    rdi,r12
    0x2240eeb: call   1f17740 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::begin()@plt>
    0x2240ef0: mov    rbx,rax
    0x2240ef3: mov    rdi,r12
    0x2240ef6: call   1ea1ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::end()@plt>
    0x2240efb: mov    r12,rax
    0x2240efe: cmp    rbx,r12
    0x2240f01: je     2240f73
    0x2240f03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2240f10: mov    rax,QWORD PTR [r15]
    0x2240f13: mov    r13,QWORD PTR [rax+0x68]
    0x2240f17: mov    rdi,QWORD PTR [rbx]
    0x2240f1a: call   1f8da90 <GameCore::Definition::NamedVolcanoCivilization::GetDatabaseRowId() const@plt>
    0x2240f1f: mov    esi,0x1
    0x2240f24: mov    rdi,r15
    0x2240f27: mov    edx,eax
    0x2240f29: call   r13
    0x2240f2c: mov    rax,QWORD PTR [r15]
    0x2240f2f: mov    rdi,r15
    0x2240f32: call   QWORD PTR [rax+0x20]
    0x2240f35: test   al,al
    0x2240f37: je     2240f61
    0x2240f39: mov    rax,QWORD PTR [r15]
    0x2240f3c: xor    esi,esi
    0x2240f3e: mov    rdi,r15
    0x2240f41: call   QWORD PTR [rax+0xf8]
    0x2240f47: mov    rdi,r14
    0x2240f4a: mov    esi,eax
    0x2240f4c: call   1f58bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::AtRow(int) const@plt>
    0x2240f51: test   rax,rax
    0x2240f54: je     2240f61
    0x2240f56: mov    rdi,QWORD PTR [rbx]
    0x2240f59: mov    rsi,rax
    0x2240f5c: call   1e24fa0 <GameCore::Definition::NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedVolcanoCivilization*, GameCore::Definition::NamedVolcano const*)@plt>
    0x2240f61: mov    rax,QWORD PTR [r15]
    0x2240f64: mov    rdi,r15
    0x2240f67: call   QWORD PTR [rax+0x38]
    0x2240f6a: add    rbx,0x8
    0x2240f6e: cmp    r12,rbx
    0x2240f71: jne    2240f10
    0x2240f73: mov    rdi,r15
    0x2240f76: pop    rbx
    0x2240f77: pop    r12
    0x2240f79: pop    r13
    0x2240f7b: pop    r14
    0x2240f7d: pop    r15
    0x2240f7f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2240f84: pop    rbx
    0x2240f85: pop    r12
    0x2240f87: pop    r13
    0x2240f89: pop    r14
    0x2240f8b: pop    r15
    0x2240f8d: ret
    0x2240f8e: jmp    2240f92
    0x2240f90: jmp    2240f92
    0x2240f92: mov    rbx,rax
    0x2240f95: mov    rdi,r15
    0x2240f98: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2240f9d: mov    rdi,rbx
    0x2240fa0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240eb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyObsoletePolicyReferencePropertyBuilder>
// XP2 pending 0x22412a0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyObsoletePolicyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & referencedDefinitions) {
    /* XP2 assembly
    0x22412a0: push   r15
    0x22412a2: push   r14
    0x22412a4: push   r13
    0x22412a6: push   r12
    0x22412a8: push   rbx
    0x22412a9: mov    r14,rdx
    0x22412ac: mov    r12,rsi
    0x22412af: mov    rbx,rdi
    0x22412b2: mov    rax,QWORD PTR [rbx]
    0x22412b5: mov    r15,QWORD PTR [rax+0x18]
    0x22412b9: call   1e517e0 <GameCore::Definition::ObsoletePolicyObsoletePolicyReferencePropertyBuilder::GetPropertySql()@plt>
    0x22412be: mov    edx,0xffffffff
    0x22412c3: mov    rdi,rbx
    0x22412c6: mov    rsi,rax
    0x22412c9: call   r15
    0x22412cc: mov    r15,rax
    0x22412cf: test   r15,r15
    0x22412d2: je     2241374
    0x22412d8: mov    rdi,r12
    0x22412db: call   1fb4ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::begin()@plt>
    0x22412e0: mov    rbx,rax
    0x22412e3: mov    rdi,r12
    0x22412e6: call   1e4a830 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::end()@plt>
    0x22412eb: mov    r12,rax
    0x22412ee: cmp    rbx,r12
    0x22412f1: je     2241363
    0x22412f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2241300: mov    rax,QWORD PTR [r15]
    0x2241303: mov    r13,QWORD PTR [rax+0x68]
    0x2241307: mov    rdi,QWORD PTR [rbx]
    0x224130a: call   1eb7de0 <GameCore::Definition::ObsoletePolicy::GetDatabaseRowId() const@plt>
    0x224130f: mov    esi,0x1
    0x2241314: mov    rdi,r15
    0x2241317: mov    edx,eax
    0x2241319: call   r13
    0x224131c: mov    rax,QWORD PTR [r15]
    0x224131f: mov    rdi,r15
    0x2241322: call   QWORD PTR [rax+0x20]
    0x2241325: test   al,al
    0x2241327: je     2241351
    0x2241329: mov    rax,QWORD PTR [r15]
    0x224132c: xor    esi,esi
    0x224132e: mov    rdi,r15
    0x2241331: call   QWORD PTR [rax+0xf8]
    0x2241337: mov    rdi,r14
    0x224133a: mov    esi,eax
    0x224133c: call   1f34410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::AtRow(int) const@plt>
    0x2241341: test   rax,rax
    0x2241344: je     2241351
    0x2241346: mov    rdi,QWORD PTR [rbx]
    0x2241349: mov    rsi,rax
    0x224134c: call   1e20500 <GameCore::Definition::ObsoletePolicyObsoletePolicyReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy*, GameCore::Definition::Policy const*)@plt>
    0x2241351: mov    rax,QWORD PTR [r15]
    0x2241354: mov    rdi,r15
    0x2241357: call   QWORD PTR [rax+0x38]
    0x224135a: add    rbx,0x8
    0x224135e: cmp    r12,rbx
    0x2241361: jne    2241300
    0x2241363: mov    rdi,r15
    0x2241366: pop    rbx
    0x2241367: pop    r12
    0x2241369: pop    r13
    0x224136b: pop    r14
    0x224136d: pop    r15
    0x224136f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241374: pop    rbx
    0x2241375: pop    r12
    0x2241377: pop    r13
    0x2241379: pop    r14
    0x224137b: pop    r15
    0x224137d: ret
    0x224137e: jmp    2241382
    0x2241380: jmp    2241382
    0x2241382: mov    rbx,rax
    0x2241385: mov    rdi,r15
    0x2241388: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224138d: mov    rdi,rbx
    0x2241390: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22412a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyPolicyReferencePropertyBuilder>
// XP2 pending 0x22413a0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyPolicyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & referencedDefinitions) {
    /* XP2 assembly
    0x22413a0: push   r15
    0x22413a2: push   r14
    0x22413a4: push   r13
    0x22413a6: push   r12
    0x22413a8: push   rbx
    0x22413a9: mov    r14,rdx
    0x22413ac: mov    r12,rsi
    0x22413af: mov    rbx,rdi
    0x22413b2: mov    rax,QWORD PTR [rbx]
    0x22413b5: mov    r15,QWORD PTR [rax+0x18]
    0x22413b9: call   1e18480 <GameCore::Definition::ObsoletePolicyPolicyReferencePropertyBuilder::GetPropertySql()@plt>
    0x22413be: mov    edx,0xffffffff
    0x22413c3: mov    rdi,rbx
    0x22413c6: mov    rsi,rax
    0x22413c9: call   r15
    0x22413cc: mov    r15,rax
    0x22413cf: test   r15,r15
    0x22413d2: je     2241474
    0x22413d8: mov    rdi,r12
    0x22413db: call   1fb4ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::begin()@plt>
    0x22413e0: mov    rbx,rax
    0x22413e3: mov    rdi,r12
    0x22413e6: call   1e4a830 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::end()@plt>
    0x22413eb: mov    r12,rax
    0x22413ee: cmp    rbx,r12
    0x22413f1: je     2241463
    0x22413f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2241400: mov    rax,QWORD PTR [r15]
    0x2241403: mov    r13,QWORD PTR [rax+0x68]
    0x2241407: mov    rdi,QWORD PTR [rbx]
    0x224140a: call   1eb7de0 <GameCore::Definition::ObsoletePolicy::GetDatabaseRowId() const@plt>
    0x224140f: mov    esi,0x1
    0x2241414: mov    rdi,r15
    0x2241417: mov    edx,eax
    0x2241419: call   r13
    0x224141c: mov    rax,QWORD PTR [r15]
    0x224141f: mov    rdi,r15
    0x2241422: call   QWORD PTR [rax+0x20]
    0x2241425: test   al,al
    0x2241427: je     2241451
    0x2241429: mov    rax,QWORD PTR [r15]
    0x224142c: xor    esi,esi
    0x224142e: mov    rdi,r15
    0x2241431: call   QWORD PTR [rax+0xf8]
    0x2241437: mov    rdi,r14
    0x224143a: mov    esi,eax
    0x224143c: call   1f34410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::AtRow(int) const@plt>
    0x2241441: test   rax,rax
    0x2241444: je     2241451
    0x2241446: mov    rdi,QWORD PTR [rbx]
    0x2241449: mov    rsi,rax
    0x224144c: call   1f6ef60 <GameCore::Definition::ObsoletePolicyPolicyReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy*, GameCore::Definition::Policy const*)@plt>
    0x2241451: mov    rax,QWORD PTR [r15]
    0x2241454: mov    rdi,r15
    0x2241457: call   QWORD PTR [rax+0x38]
    0x224145a: add    rbx,0x8
    0x224145e: cmp    r12,rbx
    0x2241461: jne    2241400
    0x2241463: mov    rdi,r15
    0x2241466: pop    rbx
    0x2241467: pop    r12
    0x2241469: pop    r13
    0x224146b: pop    r14
    0x224146d: pop    r15
    0x224146f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241474: pop    rbx
    0x2241475: pop    r12
    0x2241477: pop    r13
    0x2241479: pop    r14
    0x224147b: pop    r15
    0x224147d: ret
    0x224147e: jmp    2241482
    0x2241480: jmp    2241482
    0x2241482: mov    rbx,rax
    0x2241485: mov    rdi,r15
    0x2241488: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224148d: mov    rdi,rbx
    0x2241490: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22413a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder>
// XP2 pending 0x22414a0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & referencedDefinitions) {
    /* XP2 assembly
    0x22414a0: push   r15
    0x22414a2: push   r14
    0x22414a4: push   r13
    0x22414a6: push   r12
    0x22414a8: push   rbx
    0x22414a9: mov    r14,rdx
    0x22414ac: mov    r12,rsi
    0x22414af: mov    rbx,rdi
    0x22414b2: mov    rax,QWORD PTR [rbx]
    0x22414b5: mov    r15,QWORD PTR [rax+0x18]
    0x22414b9: call   1e1dff0 <GameCore::Definition::ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::GetPropertySql()@plt>
    0x22414be: mov    edx,0xffffffff
    0x22414c3: mov    rdi,rbx
    0x22414c6: mov    rsi,rax
    0x22414c9: call   r15
    0x22414cc: mov    r15,rax
    0x22414cf: test   r15,r15
    0x22414d2: je     2241574
    0x22414d8: mov    rdi,r12
    0x22414db: call   1fb4ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::begin()@plt>
    0x22414e0: mov    rbx,rax
    0x22414e3: mov    rdi,r12
    0x22414e6: call   1e4a830 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::end()@plt>
    0x22414eb: mov    r12,rax
    0x22414ee: cmp    rbx,r12
    0x22414f1: je     2241563
    0x22414f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2241500: mov    rax,QWORD PTR [r15]
    0x2241503: mov    r13,QWORD PTR [rax+0x68]
    0x2241507: mov    rdi,QWORD PTR [rbx]
    0x224150a: call   1eb7de0 <GameCore::Definition::ObsoletePolicy::GetDatabaseRowId() const@plt>
    0x224150f: mov    esi,0x1
    0x2241514: mov    rdi,r15
    0x2241517: mov    edx,eax
    0x2241519: call   r13
    0x224151c: mov    rax,QWORD PTR [r15]
    0x224151f: mov    rdi,r15
    0x2241522: call   QWORD PTR [rax+0x20]
    0x2241525: test   al,al
    0x2241527: je     2241551
    0x2241529: mov    rax,QWORD PTR [r15]
    0x224152c: xor    esi,esi
    0x224152e: mov    rdi,r15
    0x2241531: call   QWORD PTR [rax+0xf8]
    0x2241537: mov    rdi,r14
    0x224153a: mov    esi,eax
    0x224153c: call   1f99be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::AtRow(int) const@plt>
    0x2241541: test   rax,rax
    0x2241544: je     2241551
    0x2241546: mov    rdi,QWORD PTR [rbx]
    0x2241549: mov    rsi,rax
    0x224154c: call   1e85ef0 <GameCore::Definition::ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy*, GameCore::Definition::GreatPersonClass const*)@plt>
    0x2241551: mov    rax,QWORD PTR [r15]
    0x2241554: mov    rdi,r15
    0x2241557: call   QWORD PTR [rax+0x38]
    0x224155a: add    rbx,0x8
    0x224155e: cmp    r12,rbx
    0x2241561: jne    2241500
    0x2241563: mov    rdi,r15
    0x2241566: pop    rbx
    0x2241567: pop    r12
    0x2241569: pop    r13
    0x224156b: pop    r14
    0x224156d: pop    r15
    0x224156f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241574: pop    rbx
    0x2241575: pop    r12
    0x2241577: pop    r13
    0x2241579: pop    r14
    0x224157b: pop    r15
    0x224157d: ret
    0x224157e: jmp    2241582
    0x2241580: jmp    2241582
    0x2241582: mov    rbx,rax
    0x2241585: mov    rdi,r15
    0x2241588: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224158d: mov    rdi,rbx
    0x2241590: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22414a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x22418b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x22418b0: push   r15
    0x22418b2: push   r14
    0x22418b4: push   r13
    0x22418b6: push   r12
    0x22418b8: push   rbx
    0x22418b9: mov    r14,rdx
    0x22418bc: mov    r12,rsi
    0x22418bf: mov    rbx,rdi
    0x22418c2: mov    rax,QWORD PTR [rbx]
    0x22418c5: mov    r15,QWORD PTR [rax+0x18]
    0x22418c9: call   1f1f750 <GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x22418ce: mov    edx,0xffffffff
    0x22418d3: mov    rdi,rbx
    0x22418d6: mov    rsi,rax
    0x22418d9: call   r15
    0x22418dc: mov    r15,rax
    0x22418df: test   r15,r15
    0x22418e2: je     2241984
    0x22418e8: mov    rdi,r12
    0x22418eb: call   1ed99e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::begin()@plt>
    0x22418f0: mov    rbx,rax
    0x22418f3: mov    rdi,r12
    0x22418f6: call   1f189f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::end()@plt>
    0x22418fb: mov    r12,rax
    0x22418fe: cmp    rbx,r12
    0x2241901: je     2241973
    0x2241903: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2241910: mov    rax,QWORD PTR [r15]
    0x2241913: mov    r13,QWORD PTR [rax+0x68]
    0x2241917: mov    rdi,QWORD PTR [rbx]
    0x224191a: call   1e7f7b0 <GameCore::Definition::Policy::GetDatabaseRowId() const@plt>
    0x224191f: mov    esi,0x1
    0x2241924: mov    rdi,r15
    0x2241927: mov    edx,eax
    0x2241929: call   r13
    0x224192c: mov    rax,QWORD PTR [r15]
    0x224192f: mov    rdi,r15
    0x2241932: call   QWORD PTR [rax+0x20]
    0x2241935: test   al,al
    0x2241937: je     2241961
    0x2241939: mov    rax,QWORD PTR [r15]
    0x224193c: xor    esi,esi
    0x224193e: mov    rdi,r15
    0x2241941: call   QWORD PTR [rax+0xf8]
    0x2241947: mov    rdi,r14
    0x224194a: mov    esi,eax
    0x224194c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2241951: test   rax,rax
    0x2241954: je     2241961
    0x2241956: mov    rdi,QWORD PTR [rbx]
    0x2241959: mov    rsi,rax
    0x224195c: call   1e52520 <GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy*, GameCore::Definition::Civic const*)@plt>
    0x2241961: mov    rax,QWORD PTR [r15]
    0x2241964: mov    rdi,r15
    0x2241967: call   QWORD PTR [rax+0x38]
    0x224196a: add    rbx,0x8
    0x224196e: cmp    r12,rbx
    0x2241971: jne    2241910
    0x2241973: mov    rdi,r15
    0x2241976: pop    rbx
    0x2241977: pop    r12
    0x2241979: pop    r13
    0x224197b: pop    r14
    0x224197d: pop    r15
    0x224197f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241984: pop    rbx
    0x2241985: pop    r12
    0x2241987: pop    r13
    0x2241989: pop    r14
    0x224198b: pop    r15
    0x224198d: ret
    0x224198e: jmp    2241992
    0x2241990: jmp    2241992
    0x2241992: mov    rbx,rax
    0x2241995: mov    rdi,r15
    0x2241998: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224199d: mov    rdi,rbx
    0x22419a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22418b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder>
// XP2 pending 0x22419b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x22419b0: push   r15
    0x22419b2: push   r14
    0x22419b4: push   r13
    0x22419b6: push   r12
    0x22419b8: push   rbx
    0x22419b9: mov    r14,rdx
    0x22419bc: mov    r12,rsi
    0x22419bf: mov    rbx,rdi
    0x22419c2: mov    rax,QWORD PTR [rbx]
    0x22419c5: mov    r15,QWORD PTR [rax+0x18]
    0x22419c9: call   1e94710 <GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x22419ce: mov    edx,0xffffffff
    0x22419d3: mov    rdi,rbx
    0x22419d6: mov    rsi,rax
    0x22419d9: call   r15
    0x22419dc: mov    r15,rax
    0x22419df: test   r15,r15
    0x22419e2: je     2241a84
    0x22419e8: mov    rdi,r12
    0x22419eb: call   1ed99e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::begin()@plt>
    0x22419f0: mov    rbx,rax
    0x22419f3: mov    rdi,r12
    0x22419f6: call   1f189f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::end()@plt>
    0x22419fb: mov    r12,rax
    0x22419fe: cmp    rbx,r12
    0x2241a01: je     2241a73
    0x2241a03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2241a10: mov    rax,QWORD PTR [r15]
    0x2241a13: mov    r13,QWORD PTR [rax+0x68]
    0x2241a17: mov    rdi,QWORD PTR [rbx]
    0x2241a1a: call   1e7f7b0 <GameCore::Definition::Policy::GetDatabaseRowId() const@plt>
    0x2241a1f: mov    esi,0x1
    0x2241a24: mov    rdi,r15
    0x2241a27: mov    edx,eax
    0x2241a29: call   r13
    0x2241a2c: mov    rax,QWORD PTR [r15]
    0x2241a2f: mov    rdi,r15
    0x2241a32: call   QWORD PTR [rax+0x20]
    0x2241a35: test   al,al
    0x2241a37: je     2241a61
    0x2241a39: mov    rax,QWORD PTR [r15]
    0x2241a3c: xor    esi,esi
    0x2241a3e: mov    rdi,r15
    0x2241a41: call   QWORD PTR [rax+0xf8]
    0x2241a47: mov    rdi,r14
    0x2241a4a: mov    esi,eax
    0x2241a4c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2241a51: test   rax,rax
    0x2241a54: je     2241a61
    0x2241a56: mov    rdi,QWORD PTR [rbx]
    0x2241a59: mov    rsi,rax
    0x2241a5c: call   1e25490 <GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy*, GameCore::Definition::Technology const*)@plt>
    0x2241a61: mov    rax,QWORD PTR [r15]
    0x2241a64: mov    rdi,r15
    0x2241a67: call   QWORD PTR [rax+0x38]
    0x2241a6a: add    rbx,0x8
    0x2241a6e: cmp    r12,rbx
    0x2241a71: jne    2241a10
    0x2241a73: mov    rdi,r15
    0x2241a76: pop    rbx
    0x2241a77: pop    r12
    0x2241a79: pop    r13
    0x2241a7b: pop    r14
    0x2241a7d: pop    r15
    0x2241a7f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241a84: pop    rbx
    0x2241a85: pop    r12
    0x2241a87: pop    r13
    0x2241a89: pop    r14
    0x2241a8b: pop    r15
    0x2241a8d: ret
    0x2241a8e: jmp    2241a92
    0x2241a90: jmp    2241a92
    0x2241a92: mov    rbx,rax
    0x2241a95: mov    rdi,r15
    0x2241a98: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241a9d: mov    rdi,rbx
    0x2241aa0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22419b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicySlotReferencePropertyBuilder>
// XP2 pending 0x2241ab0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicySlotReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> & referencedDefinitions) {
    /* XP2 assembly
    0x2241ab0: push   r15
    0x2241ab2: push   r14
    0x2241ab4: push   r13
    0x2241ab6: push   r12
    0x2241ab8: push   rbx
    0x2241ab9: mov    r14,rdx
    0x2241abc: mov    r12,rsi
    0x2241abf: mov    rbx,rdi
    0x2241ac2: mov    rax,QWORD PTR [rbx]
    0x2241ac5: mov    r15,QWORD PTR [rax+0x18]
    0x2241ac9: call   1f67820 <GameCore::Definition::PolicySlotReferencePropertyBuilder::GetPropertySql()@plt>
    0x2241ace: mov    edx,0xffffffff
    0x2241ad3: mov    rdi,rbx
    0x2241ad6: mov    rsi,rax
    0x2241ad9: call   r15
    0x2241adc: mov    r15,rax
    0x2241adf: test   r15,r15
    0x2241ae2: je     2241b84
    0x2241ae8: mov    rdi,r12
    0x2241aeb: call   1ed99e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::begin()@plt>
    0x2241af0: mov    rbx,rax
    0x2241af3: mov    rdi,r12
    0x2241af6: call   1f189f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::end()@plt>
    0x2241afb: mov    r12,rax
    0x2241afe: cmp    rbx,r12
    0x2241b01: je     2241b73
    0x2241b03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2241b10: mov    rax,QWORD PTR [r15]
    0x2241b13: mov    r13,QWORD PTR [rax+0x68]
    0x2241b17: mov    rdi,QWORD PTR [rbx]
    0x2241b1a: call   1e7f7b0 <GameCore::Definition::Policy::GetDatabaseRowId() const@plt>
    0x2241b1f: mov    esi,0x1
    0x2241b24: mov    rdi,r15
    0x2241b27: mov    edx,eax
    0x2241b29: call   r13
    0x2241b2c: mov    rax,QWORD PTR [r15]
    0x2241b2f: mov    rdi,r15
    0x2241b32: call   QWORD PTR [rax+0x20]
    0x2241b35: test   al,al
    0x2241b37: je     2241b61
    0x2241b39: mov    rax,QWORD PTR [r15]
    0x2241b3c: xor    esi,esi
    0x2241b3e: mov    rdi,r15
    0x2241b41: call   QWORD PTR [rax+0xf8]
    0x2241b47: mov    rdi,r14
    0x2241b4a: mov    esi,eax
    0x2241b4c: call   1e47af0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::AtRow(int) const@plt>
    0x2241b51: test   rax,rax
    0x2241b54: je     2241b61
    0x2241b56: mov    rdi,QWORD PTR [rbx]
    0x2241b59: mov    rsi,rax
    0x2241b5c: call   1e8e190 <GameCore::Definition::PolicySlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy*, GameCore::Definition::GovernmentSlot const*)@plt>
    0x2241b61: mov    rax,QWORD PTR [r15]
    0x2241b64: mov    rdi,r15
    0x2241b67: call   QWORD PTR [rax+0x38]
    0x2241b6a: add    rbx,0x8
    0x2241b6e: cmp    r12,rbx
    0x2241b71: jne    2241b10
    0x2241b73: mov    rdi,r15
    0x2241b76: pop    rbx
    0x2241b77: pop    r12
    0x2241b79: pop    r13
    0x2241b7b: pop    r14
    0x2241b7d: pop    r15
    0x2241b7f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241b84: pop    rbx
    0x2241b85: pop    r12
    0x2241b87: pop    r13
    0x2241b89: pop    r14
    0x2241b8b: pop    r15
    0x2241b8d: ret
    0x2241b8e: jmp    2241b92
    0x2241b90: jmp    2241b92
    0x2241b92: mov    rbx,rax
    0x2241b95: mov    rdi,r15
    0x2241b98: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241b9d: mov    rdi,rbx
    0x2241ba0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2241ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Policy_XP1MaximumGameEraReferencePropertyBuilder>
// XP2 pending 0x2241d40
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Policy_XP1MaximumGameEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x2241d40: push   r15
    0x2241d42: push   r14
    0x2241d44: push   r13
    0x2241d46: push   r12
    0x2241d48: push   rbx
    0x2241d49: mov    r14,rdx
    0x2241d4c: mov    r12,rsi
    0x2241d4f: mov    rbx,rdi
    0x2241d52: mov    rax,QWORD PTR [rbx]
    0x2241d55: mov    r15,QWORD PTR [rax+0x18]
    0x2241d59: call   1eeb880 <GameCore::Definition::Policy_XP1MaximumGameEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x2241d5e: mov    edx,0xffffffff
    0x2241d63: mov    rdi,rbx
    0x2241d66: mov    rsi,rax
    0x2241d69: call   r15
    0x2241d6c: mov    r15,rax
    0x2241d6f: test   r15,r15
    0x2241d72: je     2241e14
    0x2241d78: mov    rdi,r12
    0x2241d7b: call   1efb170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::begin()@plt>
    0x2241d80: mov    rbx,rax
    0x2241d83: mov    rdi,r12
    0x2241d86: call   1edf0b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::end()@plt>
    0x2241d8b: mov    r12,rax
    0x2241d8e: cmp    rbx,r12
    0x2241d91: je     2241e03
    0x2241d93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2241da0: mov    rax,QWORD PTR [r15]
    0x2241da3: mov    r13,QWORD PTR [rax+0x68]
    0x2241da7: mov    rdi,QWORD PTR [rbx]
    0x2241daa: call   1f7ab80 <GameCore::Definition::Policy_XP1::GetDatabaseRowId() const@plt>
    0x2241daf: mov    esi,0x1
    0x2241db4: mov    rdi,r15
    0x2241db7: mov    edx,eax
    0x2241db9: call   r13
    0x2241dbc: mov    rax,QWORD PTR [r15]
    0x2241dbf: mov    rdi,r15
    0x2241dc2: call   QWORD PTR [rax+0x20]
    0x2241dc5: test   al,al
    0x2241dc7: je     2241df1
    0x2241dc9: mov    rax,QWORD PTR [r15]
    0x2241dcc: xor    esi,esi
    0x2241dce: mov    rdi,r15
    0x2241dd1: call   QWORD PTR [rax+0xf8]
    0x2241dd7: mov    rdi,r14
    0x2241dda: mov    esi,eax
    0x2241ddc: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x2241de1: test   rax,rax
    0x2241de4: je     2241df1
    0x2241de6: mov    rdi,QWORD PTR [rbx]
    0x2241de9: mov    rsi,rax
    0x2241dec: call   1e26780 <GameCore::Definition::Policy_XP1MaximumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy_XP1*, GameCore::Definition::Era const*)@plt>
    0x2241df1: mov    rax,QWORD PTR [r15]
    0x2241df4: mov    rdi,r15
    0x2241df7: call   QWORD PTR [rax+0x38]
    0x2241dfa: add    rbx,0x8
    0x2241dfe: cmp    r12,rbx
    0x2241e01: jne    2241da0
    0x2241e03: mov    rdi,r15
    0x2241e06: pop    rbx
    0x2241e07: pop    r12
    0x2241e09: pop    r13
    0x2241e0b: pop    r14
    0x2241e0d: pop    r15
    0x2241e0f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241e14: pop    rbx
    0x2241e15: pop    r12
    0x2241e17: pop    r13
    0x2241e19: pop    r14
    0x2241e1b: pop    r15
    0x2241e1d: ret
    0x2241e1e: jmp    2241e22
    0x2241e20: jmp    2241e22
    0x2241e22: mov    rbx,rax
    0x2241e25: mov    rdi,r15
    0x2241e28: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241e2d: mov    rdi,rbx
    0x2241e30: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2241d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Policy_XP1MinimumGameEraReferencePropertyBuilder>
// XP2 pending 0x2241e40
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Policy_XP1MinimumGameEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x2241e40: push   r15
    0x2241e42: push   r14
    0x2241e44: push   r13
    0x2241e46: push   r12
    0x2241e48: push   rbx
    0x2241e49: mov    r14,rdx
    0x2241e4c: mov    r12,rsi
    0x2241e4f: mov    rbx,rdi
    0x2241e52: mov    rax,QWORD PTR [rbx]
    0x2241e55: mov    r15,QWORD PTR [rax+0x18]
    0x2241e59: call   1e9f6c0 <GameCore::Definition::Policy_XP1MinimumGameEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x2241e5e: mov    edx,0xffffffff
    0x2241e63: mov    rdi,rbx
    0x2241e66: mov    rsi,rax
    0x2241e69: call   r15
    0x2241e6c: mov    r15,rax
    0x2241e6f: test   r15,r15
    0x2241e72: je     2241f14
    0x2241e78: mov    rdi,r12
    0x2241e7b: call   1efb170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::begin()@plt>
    0x2241e80: mov    rbx,rax
    0x2241e83: mov    rdi,r12
    0x2241e86: call   1edf0b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::end()@plt>
    0x2241e8b: mov    r12,rax
    0x2241e8e: cmp    rbx,r12
    0x2241e91: je     2241f03
    0x2241e93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2241ea0: mov    rax,QWORD PTR [r15]
    0x2241ea3: mov    r13,QWORD PTR [rax+0x68]
    0x2241ea7: mov    rdi,QWORD PTR [rbx]
    0x2241eaa: call   1f7ab80 <GameCore::Definition::Policy_XP1::GetDatabaseRowId() const@plt>
    0x2241eaf: mov    esi,0x1
    0x2241eb4: mov    rdi,r15
    0x2241eb7: mov    edx,eax
    0x2241eb9: call   r13
    0x2241ebc: mov    rax,QWORD PTR [r15]
    0x2241ebf: mov    rdi,r15
    0x2241ec2: call   QWORD PTR [rax+0x20]
    0x2241ec5: test   al,al
    0x2241ec7: je     2241ef1
    0x2241ec9: mov    rax,QWORD PTR [r15]
    0x2241ecc: xor    esi,esi
    0x2241ece: mov    rdi,r15
    0x2241ed1: call   QWORD PTR [rax+0xf8]
    0x2241ed7: mov    rdi,r14
    0x2241eda: mov    esi,eax
    0x2241edc: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x2241ee1: test   rax,rax
    0x2241ee4: je     2241ef1
    0x2241ee6: mov    rdi,QWORD PTR [rbx]
    0x2241ee9: mov    rsi,rax
    0x2241eec: call   1f2d1c0 <GameCore::Definition::Policy_XP1MinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy_XP1*, GameCore::Definition::Era const*)@plt>
    0x2241ef1: mov    rax,QWORD PTR [r15]
    0x2241ef4: mov    rdi,r15
    0x2241ef7: call   QWORD PTR [rax+0x38]
    0x2241efa: add    rbx,0x8
    0x2241efe: cmp    r12,rbx
    0x2241f01: jne    2241ea0
    0x2241f03: mov    rdi,r15
    0x2241f06: pop    rbx
    0x2241f07: pop    r12
    0x2241f09: pop    r13
    0x2241f0b: pop    r14
    0x2241f0d: pop    r15
    0x2241f0f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241f14: pop    rbx
    0x2241f15: pop    r12
    0x2241f17: pop    r13
    0x2241f19: pop    r14
    0x2241f1b: pop    r15
    0x2241f1d: ret
    0x2241f1e: jmp    2241f22
    0x2241f20: jmp    2241f22
    0x2241f22: mov    rbx,rax
    0x2241f25: mov    rdi,r15
    0x2241f28: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2241f2d: mov    rdi,rbx
    0x2241f30: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2241e40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqCivicReferencePropertyBuilder>
// XP2 pending 0x2242500
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x2242500: push   r15
    0x2242502: push   r14
    0x2242504: push   r13
    0x2242506: push   r12
    0x2242508: push   rbx
    0x2242509: mov    r14,rdx
    0x224250c: mov    r12,rsi
    0x224250f: mov    rbx,rdi
    0x2242512: mov    rax,QWORD PTR [rbx]
    0x2242515: mov    r15,QWORD PTR [rax+0x18]
    0x2242519: call   1e54f40 <GameCore::Definition::ProjectPrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x224251e: mov    edx,0xffffffff
    0x2242523: mov    rdi,rbx
    0x2242526: mov    rsi,rax
    0x2242529: call   r15
    0x224252c: mov    r15,rax
    0x224252f: test   r15,r15
    0x2242532: je     22425d4
    0x2242538: mov    rdi,r12
    0x224253b: call   1fa7e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin()@plt>
    0x2242540: mov    rbx,rax
    0x2242543: mov    rdi,r12
    0x2242546: call   1e4c280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end()@plt>
    0x224254b: mov    r12,rax
    0x224254e: cmp    rbx,r12
    0x2242551: je     22425c3
    0x2242553: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2242560: mov    rax,QWORD PTR [r15]
    0x2242563: mov    r13,QWORD PTR [rax+0x68]
    0x2242567: mov    rdi,QWORD PTR [rbx]
    0x224256a: call   1f79110 <GameCore::Definition::Project::GetDatabaseRowId() const@plt>
    0x224256f: mov    esi,0x1
    0x2242574: mov    rdi,r15
    0x2242577: mov    edx,eax
    0x2242579: call   r13
    0x224257c: mov    rax,QWORD PTR [r15]
    0x224257f: mov    rdi,r15
    0x2242582: call   QWORD PTR [rax+0x20]
    0x2242585: test   al,al
    0x2242587: je     22425b1
    0x2242589: mov    rax,QWORD PTR [r15]
    0x224258c: xor    esi,esi
    0x224258e: mov    rdi,r15
    0x2242591: call   QWORD PTR [rax+0xf8]
    0x2242597: mov    rdi,r14
    0x224259a: mov    esi,eax
    0x224259c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x22425a1: test   rax,rax
    0x22425a4: je     22425b1
    0x22425a6: mov    rdi,QWORD PTR [rbx]
    0x22425a9: mov    rsi,rax
    0x22425ac: call   1ee2b50 <GameCore::Definition::ProjectPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project*, GameCore::Definition::Civic const*)@plt>
    0x22425b1: mov    rax,QWORD PTR [r15]
    0x22425b4: mov    rdi,r15
    0x22425b7: call   QWORD PTR [rax+0x38]
    0x22425ba: add    rbx,0x8
    0x22425be: cmp    r12,rbx
    0x22425c1: jne    2242560
    0x22425c3: mov    rdi,r15
    0x22425c6: pop    rbx
    0x22425c7: pop    r12
    0x22425c9: pop    r13
    0x22425cb: pop    r14
    0x22425cd: pop    r15
    0x22425cf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22425d4: pop    rbx
    0x22425d5: pop    r12
    0x22425d7: pop    r13
    0x22425d9: pop    r14
    0x22425db: pop    r15
    0x22425dd: ret
    0x22425de: jmp    22425e2
    0x22425e0: jmp    22425e2
    0x22425e2: mov    rbx,rax
    0x22425e5: mov    rdi,r15
    0x22425e8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22425ed: mov    rdi,rbx
    0x22425f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2242500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqDistrictReferencePropertyBuilder>
// XP2 pending 0x2242600
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x2242600: push   r15
    0x2242602: push   r14
    0x2242604: push   r13
    0x2242606: push   r12
    0x2242608: push   rbx
    0x2242609: mov    r14,rdx
    0x224260c: mov    r12,rsi
    0x224260f: mov    rbx,rdi
    0x2242612: mov    rax,QWORD PTR [rbx]
    0x2242615: mov    r15,QWORD PTR [rax+0x18]
    0x2242619: call   1e09ae0 <GameCore::Definition::ProjectPrereqDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x224261e: mov    edx,0xffffffff
    0x2242623: mov    rdi,rbx
    0x2242626: mov    rsi,rax
    0x2242629: call   r15
    0x224262c: mov    r15,rax
    0x224262f: test   r15,r15
    0x2242632: je     22426d4
    0x2242638: mov    rdi,r12
    0x224263b: call   1fa7e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin()@plt>
    0x2242640: mov    rbx,rax
    0x2242643: mov    rdi,r12
    0x2242646: call   1e4c280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end()@plt>
    0x224264b: mov    r12,rax
    0x224264e: cmp    rbx,r12
    0x2242651: je     22426c3
    0x2242653: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2242660: mov    rax,QWORD PTR [r15]
    0x2242663: mov    r13,QWORD PTR [rax+0x68]
    0x2242667: mov    rdi,QWORD PTR [rbx]
    0x224266a: call   1f79110 <GameCore::Definition::Project::GetDatabaseRowId() const@plt>
    0x224266f: mov    esi,0x1
    0x2242674: mov    rdi,r15
    0x2242677: mov    edx,eax
    0x2242679: call   r13
    0x224267c: mov    rax,QWORD PTR [r15]
    0x224267f: mov    rdi,r15
    0x2242682: call   QWORD PTR [rax+0x20]
    0x2242685: test   al,al
    0x2242687: je     22426b1
    0x2242689: mov    rax,QWORD PTR [r15]
    0x224268c: xor    esi,esi
    0x224268e: mov    rdi,r15
    0x2242691: call   QWORD PTR [rax+0xf8]
    0x2242697: mov    rdi,r14
    0x224269a: mov    esi,eax
    0x224269c: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x22426a1: test   rax,rax
    0x22426a4: je     22426b1
    0x22426a6: mov    rdi,QWORD PTR [rbx]
    0x22426a9: mov    rsi,rax
    0x22426ac: call   1ed9c30 <GameCore::Definition::ProjectPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project*, GameCore::Definition::District const*)@plt>
    0x22426b1: mov    rax,QWORD PTR [r15]
    0x22426b4: mov    rdi,r15
    0x22426b7: call   QWORD PTR [rax+0x38]
    0x22426ba: add    rbx,0x8
    0x22426be: cmp    r12,rbx
    0x22426c1: jne    2242660
    0x22426c3: mov    rdi,r15
    0x22426c6: pop    rbx
    0x22426c7: pop    r12
    0x22426c9: pop    r13
    0x22426cb: pop    r14
    0x22426cd: pop    r15
    0x22426cf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22426d4: pop    rbx
    0x22426d5: pop    r12
    0x22426d7: pop    r13
    0x22426d9: pop    r14
    0x22426db: pop    r15
    0x22426dd: ret
    0x22426de: jmp    22426e2
    0x22426e0: jmp    22426e2
    0x22426e2: mov    rbx,rax
    0x22426e5: mov    rdi,r15
    0x22426e8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22426ed: mov    rdi,rbx
    0x22426f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2242600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqPrereqProjectReferencePropertyBuilder>
// XP2 pending 0x2242de0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqPrereqProjectReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & referencedDefinitions) {
    /* XP2 assembly
    0x2242de0: push   r15
    0x2242de2: push   r14
    0x2242de4: push   r13
    0x2242de6: push   r12
    0x2242de8: push   rbx
    0x2242de9: mov    r14,rdx
    0x2242dec: mov    r12,rsi
    0x2242def: mov    rbx,rdi
    0x2242df2: mov    rax,QWORD PTR [rbx]
    0x2242df5: mov    r15,QWORD PTR [rax+0x18]
    0x2242df9: call   1f18a80 <GameCore::Definition::ProjectPrereqPrereqProjectReferencePropertyBuilder::GetPropertySql()@plt>
    0x2242dfe: mov    edx,0xffffffff
    0x2242e03: mov    rdi,rbx
    0x2242e06: mov    rsi,rax
    0x2242e09: call   r15
    0x2242e0c: mov    r15,rax
    0x2242e0f: test   r15,r15
    0x2242e12: je     2242eb4
    0x2242e18: mov    rdi,r12
    0x2242e1b: call   1f96fe0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::begin()@plt>
    0x2242e20: mov    rbx,rax
    0x2242e23: mov    rdi,r12
    0x2242e26: call   1ebb8f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::end()@plt>
    0x2242e2b: mov    r12,rax
    0x2242e2e: cmp    rbx,r12
    0x2242e31: je     2242ea3
    0x2242e33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2242e40: mov    rax,QWORD PTR [r15]
    0x2242e43: mov    r13,QWORD PTR [rax+0x68]
    0x2242e47: mov    rdi,QWORD PTR [rbx]
    0x2242e4a: call   1ed6770 <GameCore::Definition::ProjectPrereq::GetDatabaseRowId() const@plt>
    0x2242e4f: mov    esi,0x1
    0x2242e54: mov    rdi,r15
    0x2242e57: mov    edx,eax
    0x2242e59: call   r13
    0x2242e5c: mov    rax,QWORD PTR [r15]
    0x2242e5f: mov    rdi,r15
    0x2242e62: call   QWORD PTR [rax+0x20]
    0x2242e65: test   al,al
    0x2242e67: je     2242e91
    0x2242e69: mov    rax,QWORD PTR [r15]
    0x2242e6c: xor    esi,esi
    0x2242e6e: mov    rdi,r15
    0x2242e71: call   QWORD PTR [rax+0xf8]
    0x2242e77: mov    rdi,r14
    0x2242e7a: mov    esi,eax
    0x2242e7c: call   1f54170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::AtRow(int) const@plt>
    0x2242e81: test   rax,rax
    0x2242e84: je     2242e91
    0x2242e86: mov    rdi,QWORD PTR [rbx]
    0x2242e89: mov    rsi,rax
    0x2242e8c: call   1f01610 <GameCore::Definition::ProjectPrereqPrereqProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::ProjectPrereq*, GameCore::Definition::Project const*)@plt>
    0x2242e91: mov    rax,QWORD PTR [r15]
    0x2242e94: mov    rdi,r15
    0x2242e97: call   QWORD PTR [rax+0x38]
    0x2242e9a: add    rbx,0x8
    0x2242e9e: cmp    r12,rbx
    0x2242ea1: jne    2242e40
    0x2242ea3: mov    rdi,r15
    0x2242ea6: pop    rbx
    0x2242ea7: pop    r12
    0x2242ea9: pop    r13
    0x2242eab: pop    r14
    0x2242ead: pop    r15
    0x2242eaf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242eb4: pop    rbx
    0x2242eb5: pop    r12
    0x2242eb7: pop    r13
    0x2242eb9: pop    r14
    0x2242ebb: pop    r15
    0x2242ebd: ret
    0x2242ebe: jmp    2242ec2
    0x2242ec0: jmp    2242ec2
    0x2242ec2: mov    rbx,rax
    0x2242ec5: mov    rdi,r15
    0x2242ec8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242ecd: mov    rdi,rbx
    0x2242ed0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2242de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqProjectReferencePropertyBuilder>
// XP2 pending 0x2242ee0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqProjectReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & referencedDefinitions) {
    /* XP2 assembly
    0x2242ee0: push   r15
    0x2242ee2: push   r14
    0x2242ee4: push   r13
    0x2242ee6: push   r12
    0x2242ee8: push   rbx
    0x2242ee9: mov    r14,rdx
    0x2242eec: mov    r12,rsi
    0x2242eef: mov    rbx,rdi
    0x2242ef2: mov    rax,QWORD PTR [rbx]
    0x2242ef5: mov    r15,QWORD PTR [rax+0x18]
    0x2242ef9: call   1f24560 <GameCore::Definition::ProjectPrereqProjectReferencePropertyBuilder::GetPropertySql()@plt>
    0x2242efe: mov    edx,0xffffffff
    0x2242f03: mov    rdi,rbx
    0x2242f06: mov    rsi,rax
    0x2242f09: call   r15
    0x2242f0c: mov    r15,rax
    0x2242f0f: test   r15,r15
    0x2242f12: je     2242fb4
    0x2242f18: mov    rdi,r12
    0x2242f1b: call   1f96fe0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::begin()@plt>
    0x2242f20: mov    rbx,rax
    0x2242f23: mov    rdi,r12
    0x2242f26: call   1ebb8f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::end()@plt>
    0x2242f2b: mov    r12,rax
    0x2242f2e: cmp    rbx,r12
    0x2242f31: je     2242fa3
    0x2242f33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2242f40: mov    rax,QWORD PTR [r15]
    0x2242f43: mov    r13,QWORD PTR [rax+0x68]
    0x2242f47: mov    rdi,QWORD PTR [rbx]
    0x2242f4a: call   1ed6770 <GameCore::Definition::ProjectPrereq::GetDatabaseRowId() const@plt>
    0x2242f4f: mov    esi,0x1
    0x2242f54: mov    rdi,r15
    0x2242f57: mov    edx,eax
    0x2242f59: call   r13
    0x2242f5c: mov    rax,QWORD PTR [r15]
    0x2242f5f: mov    rdi,r15
    0x2242f62: call   QWORD PTR [rax+0x20]
    0x2242f65: test   al,al
    0x2242f67: je     2242f91
    0x2242f69: mov    rax,QWORD PTR [r15]
    0x2242f6c: xor    esi,esi
    0x2242f6e: mov    rdi,r15
    0x2242f71: call   QWORD PTR [rax+0xf8]
    0x2242f77: mov    rdi,r14
    0x2242f7a: mov    esi,eax
    0x2242f7c: call   1f54170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::AtRow(int) const@plt>
    0x2242f81: test   rax,rax
    0x2242f84: je     2242f91
    0x2242f86: mov    rdi,QWORD PTR [rbx]
    0x2242f89: mov    rsi,rax
    0x2242f8c: call   1ef2810 <GameCore::Definition::ProjectPrereqProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::ProjectPrereq*, GameCore::Definition::Project const*)@plt>
    0x2242f91: mov    rax,QWORD PTR [r15]
    0x2242f94: mov    rdi,r15
    0x2242f97: call   QWORD PTR [rax+0x38]
    0x2242f9a: add    rbx,0x8
    0x2242f9e: cmp    r12,rbx
    0x2242fa1: jne    2242f40
    0x2242fa3: mov    rdi,r15
    0x2242fa6: pop    rbx
    0x2242fa7: pop    r12
    0x2242fa9: pop    r13
    0x2242fab: pop    r14
    0x2242fad: pop    r15
    0x2242faf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242fb4: pop    rbx
    0x2242fb5: pop    r12
    0x2242fb7: pop    r13
    0x2242fb9: pop    r14
    0x2242fbb: pop    r15
    0x2242fbd: ret
    0x2242fbe: jmp    2242fc2
    0x2242fc0: jmp    2242fc2
    0x2242fc2: mov    rbx,rax
    0x2242fc5: mov    rdi,r15
    0x2242fc8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242fcd: mov    rdi,rbx
    0x2242fd0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2242ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqResourceReferencePropertyBuilder>
// XP2 pending 0x2242830
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x2242830: push   r15
    0x2242832: push   r14
    0x2242834: push   r13
    0x2242836: push   r12
    0x2242838: push   rbx
    0x2242839: mov    r14,rdx
    0x224283c: mov    r12,rsi
    0x224283f: mov    rbx,rdi
    0x2242842: mov    rax,QWORD PTR [rbx]
    0x2242845: mov    r15,QWORD PTR [rax+0x18]
    0x2242849: call   1e83cf0 <GameCore::Definition::ProjectPrereqResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x224284e: mov    edx,0xffffffff
    0x2242853: mov    rdi,rbx
    0x2242856: mov    rsi,rax
    0x2242859: call   r15
    0x224285c: mov    r15,rax
    0x224285f: test   r15,r15
    0x2242862: je     2242904
    0x2242868: mov    rdi,r12
    0x224286b: call   1fa7e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin()@plt>
    0x2242870: mov    rbx,rax
    0x2242873: mov    rdi,r12
    0x2242876: call   1e4c280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end()@plt>
    0x224287b: mov    r12,rax
    0x224287e: cmp    rbx,r12
    0x2242881: je     22428f3
    0x2242883: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2242890: mov    rax,QWORD PTR [r15]
    0x2242893: mov    r13,QWORD PTR [rax+0x68]
    0x2242897: mov    rdi,QWORD PTR [rbx]
    0x224289a: call   1f79110 <GameCore::Definition::Project::GetDatabaseRowId() const@plt>
    0x224289f: mov    esi,0x1
    0x22428a4: mov    rdi,r15
    0x22428a7: mov    edx,eax
    0x22428a9: call   r13
    0x22428ac: mov    rax,QWORD PTR [r15]
    0x22428af: mov    rdi,r15
    0x22428b2: call   QWORD PTR [rax+0x20]
    0x22428b5: test   al,al
    0x22428b7: je     22428e1
    0x22428b9: mov    rax,QWORD PTR [r15]
    0x22428bc: xor    esi,esi
    0x22428be: mov    rdi,r15
    0x22428c1: call   QWORD PTR [rax+0xf8]
    0x22428c7: mov    rdi,r14
    0x22428ca: mov    esi,eax
    0x22428cc: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x22428d1: test   rax,rax
    0x22428d4: je     22428e1
    0x22428d6: mov    rdi,QWORD PTR [rbx]
    0x22428d9: mov    rsi,rax
    0x22428dc: call   1f14060 <GameCore::Definition::ProjectPrereqResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project*, GameCore::Definition::Resource const*)@plt>
    0x22428e1: mov    rax,QWORD PTR [r15]
    0x22428e4: mov    rdi,r15
    0x22428e7: call   QWORD PTR [rax+0x38]
    0x22428ea: add    rbx,0x8
    0x22428ee: cmp    r12,rbx
    0x22428f1: jne    2242890
    0x22428f3: mov    rdi,r15
    0x22428f6: pop    rbx
    0x22428f7: pop    r12
    0x22428f9: pop    r13
    0x22428fb: pop    r14
    0x22428fd: pop    r15
    0x22428ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242904: pop    rbx
    0x2242905: pop    r12
    0x2242907: pop    r13
    0x2242909: pop    r14
    0x224290b: pop    r15
    0x224290d: ret
    0x224290e: jmp    2242912
    0x2242910: jmp    2242912
    0x2242912: mov    rbx,rax
    0x2242915: mov    rdi,r15
    0x2242918: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224291d: mov    rdi,rbx
    0x2242920: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2242830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqTechReferencePropertyBuilder>
// XP2 pending 0x2242930
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x2242930: push   r15
    0x2242932: push   r14
    0x2242934: push   r13
    0x2242936: push   r12
    0x2242938: push   rbx
    0x2242939: mov    r14,rdx
    0x224293c: mov    r12,rsi
    0x224293f: mov    rbx,rdi
    0x2242942: mov    rax,QWORD PTR [rbx]
    0x2242945: mov    r15,QWORD PTR [rax+0x18]
    0x2242949: call   1eb1fc0 <GameCore::Definition::ProjectPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x224294e: mov    edx,0xffffffff
    0x2242953: mov    rdi,rbx
    0x2242956: mov    rsi,rax
    0x2242959: call   r15
    0x224295c: mov    r15,rax
    0x224295f: test   r15,r15
    0x2242962: je     2242a04
    0x2242968: mov    rdi,r12
    0x224296b: call   1fa7e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin()@plt>
    0x2242970: mov    rbx,rax
    0x2242973: mov    rdi,r12
    0x2242976: call   1e4c280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end()@plt>
    0x224297b: mov    r12,rax
    0x224297e: cmp    rbx,r12
    0x2242981: je     22429f3
    0x2242983: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2242990: mov    rax,QWORD PTR [r15]
    0x2242993: mov    r13,QWORD PTR [rax+0x68]
    0x2242997: mov    rdi,QWORD PTR [rbx]
    0x224299a: call   1f79110 <GameCore::Definition::Project::GetDatabaseRowId() const@plt>
    0x224299f: mov    esi,0x1
    0x22429a4: mov    rdi,r15
    0x22429a7: mov    edx,eax
    0x22429a9: call   r13
    0x22429ac: mov    rax,QWORD PTR [r15]
    0x22429af: mov    rdi,r15
    0x22429b2: call   QWORD PTR [rax+0x20]
    0x22429b5: test   al,al
    0x22429b7: je     22429e1
    0x22429b9: mov    rax,QWORD PTR [r15]
    0x22429bc: xor    esi,esi
    0x22429be: mov    rdi,r15
    0x22429c1: call   QWORD PTR [rax+0xf8]
    0x22429c7: mov    rdi,r14
    0x22429ca: mov    esi,eax
    0x22429cc: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x22429d1: test   rax,rax
    0x22429d4: je     22429e1
    0x22429d6: mov    rdi,QWORD PTR [rbx]
    0x22429d9: mov    rsi,rax
    0x22429dc: call   1fac260 <GameCore::Definition::ProjectPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project*, GameCore::Definition::Technology const*)@plt>
    0x22429e1: mov    rax,QWORD PTR [r15]
    0x22429e4: mov    rdi,r15
    0x22429e7: call   QWORD PTR [rax+0x38]
    0x22429ea: add    rbx,0x8
    0x22429ee: cmp    r12,rbx
    0x22429f1: jne    2242990
    0x22429f3: mov    rdi,r15
    0x22429f6: pop    rbx
    0x22429f7: pop    r12
    0x22429f9: pop    r13
    0x22429fb: pop    r14
    0x22429fd: pop    r15
    0x22429ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242a04: pop    rbx
    0x2242a05: pop    r12
    0x2242a07: pop    r13
    0x2242a09: pop    r14
    0x2242a0b: pop    r15
    0x2242a0d: ret
    0x2242a0e: jmp    2242a12
    0x2242a10: jmp    2242a12
    0x2242a12: mov    rbx,rax
    0x2242a15: mov    rdi,r15
    0x2242a18: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242a1d: mov    rdi,rbx
    0x2242a20: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2242930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectRequiredBuildingReferencePropertyBuilder>
// XP2 pending 0x2242a30
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectRequiredBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2242a30: push   r15
    0x2242a32: push   r14
    0x2242a34: push   r13
    0x2242a36: push   r12
    0x2242a38: push   rbx
    0x2242a39: mov    r14,rdx
    0x2242a3c: mov    r12,rsi
    0x2242a3f: mov    rbx,rdi
    0x2242a42: mov    rax,QWORD PTR [rbx]
    0x2242a45: mov    r15,QWORD PTR [rax+0x18]
    0x2242a49: call   1f868e0 <GameCore::Definition::ProjectRequiredBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x2242a4e: mov    edx,0xffffffff
    0x2242a53: mov    rdi,rbx
    0x2242a56: mov    rsi,rax
    0x2242a59: call   r15
    0x2242a5c: mov    r15,rax
    0x2242a5f: test   r15,r15
    0x2242a62: je     2242b04
    0x2242a68: mov    rdi,r12
    0x2242a6b: call   1fa7e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin()@plt>
    0x2242a70: mov    rbx,rax
    0x2242a73: mov    rdi,r12
    0x2242a76: call   1e4c280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end()@plt>
    0x2242a7b: mov    r12,rax
    0x2242a7e: cmp    rbx,r12
    0x2242a81: je     2242af3
    0x2242a83: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2242a90: mov    rax,QWORD PTR [r15]
    0x2242a93: mov    r13,QWORD PTR [rax+0x68]
    0x2242a97: mov    rdi,QWORD PTR [rbx]
    0x2242a9a: call   1f79110 <GameCore::Definition::Project::GetDatabaseRowId() const@plt>
    0x2242a9f: mov    esi,0x1
    0x2242aa4: mov    rdi,r15
    0x2242aa7: mov    edx,eax
    0x2242aa9: call   r13
    0x2242aac: mov    rax,QWORD PTR [r15]
    0x2242aaf: mov    rdi,r15
    0x2242ab2: call   QWORD PTR [rax+0x20]
    0x2242ab5: test   al,al
    0x2242ab7: je     2242ae1
    0x2242ab9: mov    rax,QWORD PTR [r15]
    0x2242abc: xor    esi,esi
    0x2242abe: mov    rdi,r15
    0x2242ac1: call   QWORD PTR [rax+0xf8]
    0x2242ac7: mov    rdi,r14
    0x2242aca: mov    esi,eax
    0x2242acc: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2242ad1: test   rax,rax
    0x2242ad4: je     2242ae1
    0x2242ad6: mov    rdi,QWORD PTR [rbx]
    0x2242ad9: mov    rsi,rax
    0x2242adc: call   1f87a90 <GameCore::Definition::ProjectRequiredBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project*, GameCore::Definition::Building const*)@plt>
    0x2242ae1: mov    rax,QWORD PTR [r15]
    0x2242ae4: mov    rdi,r15
    0x2242ae7: call   QWORD PTR [rax+0x38]
    0x2242aea: add    rbx,0x8
    0x2242aee: cmp    r12,rbx
    0x2242af1: jne    2242a90
    0x2242af3: mov    rdi,r15
    0x2242af6: pop    rbx
    0x2242af7: pop    r12
    0x2242af9: pop    r13
    0x2242afb: pop    r14
    0x2242afd: pop    r15
    0x2242aff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242b04: pop    rbx
    0x2242b05: pop    r12
    0x2242b07: pop    r13
    0x2242b09: pop    r14
    0x2242b0b: pop    r15
    0x2242b0d: ret
    0x2242b0e: jmp    2242b12
    0x2242b10: jmp    2242b12
    0x2242b12: mov    rbx,rax
    0x2242b15: mov    rdi,r15
    0x2242b18: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242b1d: mov    rdi,rbx
    0x2242b20: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2242a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder>
// XP2 pending 0x2242b30
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2242b30: push   r15
    0x2242b32: push   r14
    0x2242b34: push   r13
    0x2242b36: push   r12
    0x2242b38: push   rbx
    0x2242b39: mov    r14,rdx
    0x2242b3c: mov    r12,rsi
    0x2242b3f: mov    rbx,rdi
    0x2242b42: mov    rax,QWORD PTR [rbx]
    0x2242b45: mov    r15,QWORD PTR [rax+0x18]
    0x2242b49: call   1f8f2e0 <GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x2242b4e: mov    edx,0xffffffff
    0x2242b53: mov    rdi,rbx
    0x2242b56: mov    rsi,rax
    0x2242b59: call   r15
    0x2242b5c: mov    r15,rax
    0x2242b5f: test   r15,r15
    0x2242b62: je     2242c04
    0x2242b68: mov    rdi,r12
    0x2242b6b: call   1fa7e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin()@plt>
    0x2242b70: mov    rbx,rax
    0x2242b73: mov    rdi,r12
    0x2242b76: call   1e4c280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end()@plt>
    0x2242b7b: mov    r12,rax
    0x2242b7e: cmp    rbx,r12
    0x2242b81: je     2242bf3
    0x2242b83: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2242b90: mov    rax,QWORD PTR [r15]
    0x2242b93: mov    r13,QWORD PTR [rax+0x68]
    0x2242b97: mov    rdi,QWORD PTR [rbx]
    0x2242b9a: call   1f79110 <GameCore::Definition::Project::GetDatabaseRowId() const@plt>
    0x2242b9f: mov    esi,0x1
    0x2242ba4: mov    rdi,r15
    0x2242ba7: mov    edx,eax
    0x2242ba9: call   r13
    0x2242bac: mov    rax,QWORD PTR [r15]
    0x2242baf: mov    rdi,r15
    0x2242bb2: call   QWORD PTR [rax+0x20]
    0x2242bb5: test   al,al
    0x2242bb7: je     2242be1
    0x2242bb9: mov    rax,QWORD PTR [r15]
    0x2242bbc: xor    esi,esi
    0x2242bbe: mov    rdi,r15
    0x2242bc1: call   QWORD PTR [rax+0xf8]
    0x2242bc7: mov    rdi,r14
    0x2242bca: mov    esi,eax
    0x2242bcc: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2242bd1: test   rax,rax
    0x2242bd4: je     2242be1
    0x2242bd6: mov    rdi,QWORD PTR [rbx]
    0x2242bd9: mov    rsi,rax
    0x2242bdc: call   1f2ba50 <GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project*, GameCore::Definition::Building const*)@plt>
    0x2242be1: mov    rax,QWORD PTR [r15]
    0x2242be4: mov    rdi,r15
    0x2242be7: call   QWORD PTR [rax+0x38]
    0x2242bea: add    rbx,0x8
    0x2242bee: cmp    r12,rbx
    0x2242bf1: jne    2242b90
    0x2242bf3: mov    rdi,r15
    0x2242bf6: pop    rbx
    0x2242bf7: pop    r12
    0x2242bf9: pop    r13
    0x2242bfb: pop    r14
    0x2242bfd: pop    r15
    0x2242bff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242c04: pop    rbx
    0x2242c05: pop    r12
    0x2242c07: pop    r13
    0x2242c09: pop    r14
    0x2242c0b: pop    r15
    0x2242c0d: ret
    0x2242c0e: jmp    2242c12
    0x2242c10: jmp    2242c12
    0x2242c12: mov    rbx,rax
    0x2242c15: mov    rdi,r15
    0x2242c18: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2242c1d: mov    rdi,rbx
    0x2242c20: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2242b30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_BuildingCostConsumedBuildingReferencePropertyBuilder>
// XP2 pending 0x2243050
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_BuildingCostConsumedBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2243050: push   r15
    0x2243052: push   r14
    0x2243054: push   r13
    0x2243056: push   r12
    0x2243058: push   rbx
    0x2243059: mov    r14,rdx
    0x224305c: mov    r12,rsi
    0x224305f: mov    rbx,rdi
    0x2243062: mov    rax,QWORD PTR [rbx]
    0x2243065: mov    r15,QWORD PTR [rax+0x18]
    0x2243069: call   1fb6270 <GameCore::Definition::Project_BuildingCostConsumedBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x224306e: mov    edx,0xffffffff
    0x2243073: mov    rdi,rbx
    0x2243076: mov    rsi,rax
    0x2243079: call   r15
    0x224307c: mov    r15,rax
    0x224307f: test   r15,r15
    0x2243082: je     2243124
    0x2243088: mov    rdi,r12
    0x224308b: call   1e5bc40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::begin()@plt>
    0x2243090: mov    rbx,rax
    0x2243093: mov    rdi,r12
    0x2243096: call   1f869b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::end()@plt>
    0x224309b: mov    r12,rax
    0x224309e: cmp    rbx,r12
    0x22430a1: je     2243113
    0x22430a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22430b0: mov    rax,QWORD PTR [r15]
    0x22430b3: mov    r13,QWORD PTR [rax+0x68]
    0x22430b7: mov    rdi,QWORD PTR [rbx]
    0x22430ba: call   1e9cc90 <GameCore::Definition::Project_BuildingCost::GetDatabaseRowId() const@plt>
    0x22430bf: mov    esi,0x1
    0x22430c4: mov    rdi,r15
    0x22430c7: mov    edx,eax
    0x22430c9: call   r13
    0x22430cc: mov    rax,QWORD PTR [r15]
    0x22430cf: mov    rdi,r15
    0x22430d2: call   QWORD PTR [rax+0x20]
    0x22430d5: test   al,al
    0x22430d7: je     2243101
    0x22430d9: mov    rax,QWORD PTR [r15]
    0x22430dc: xor    esi,esi
    0x22430de: mov    rdi,r15
    0x22430e1: call   QWORD PTR [rax+0xf8]
    0x22430e7: mov    rdi,r14
    0x22430ea: mov    esi,eax
    0x22430ec: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x22430f1: test   rax,rax
    0x22430f4: je     2243101
    0x22430f6: mov    rdi,QWORD PTR [rbx]
    0x22430f9: mov    rsi,rax
    0x22430fc: call   1e3b650 <GameCore::Definition::Project_BuildingCostConsumedBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_BuildingCost*, GameCore::Definition::Building const*)@plt>
    0x2243101: mov    rax,QWORD PTR [r15]
    0x2243104: mov    rdi,r15
    0x2243107: call   QWORD PTR [rax+0x38]
    0x224310a: add    rbx,0x8
    0x224310e: cmp    r12,rbx
    0x2243111: jne    22430b0
    0x2243113: mov    rdi,r15
    0x2243116: pop    rbx
    0x2243117: pop    r12
    0x2243119: pop    r13
    0x224311b: pop    r14
    0x224311d: pop    r15
    0x224311f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2243124: pop    rbx
    0x2243125: pop    r12
    0x2243127: pop    r13
    0x2243129: pop    r14
    0x224312b: pop    r15
    0x224312d: ret
    0x224312e: jmp    2243132
    0x2243130: jmp    2243132
    0x2243132: mov    rbx,rax
    0x2243135: mov    rdi,r15
    0x2243138: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224313d: mov    rdi,rbx
    0x2243140: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_BuildingCostProjectReferencePropertyBuilder>
// XP2 pending 0x2243150
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_BuildingCostProjectReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & referencedDefinitions) {
    /* XP2 assembly
    0x2243150: push   r15
    0x2243152: push   r14
    0x2243154: push   r13
    0x2243156: push   r12
    0x2243158: push   rbx
    0x2243159: mov    r14,rdx
    0x224315c: mov    r12,rsi
    0x224315f: mov    rbx,rdi
    0x2243162: mov    rax,QWORD PTR [rbx]
    0x2243165: mov    r15,QWORD PTR [rax+0x18]
    0x2243169: call   1fb7030 <GameCore::Definition::Project_BuildingCostProjectReferencePropertyBuilder::GetPropertySql()@plt>
    0x224316e: mov    edx,0xffffffff
    0x2243173: mov    rdi,rbx
    0x2243176: mov    rsi,rax
    0x2243179: call   r15
    0x224317c: mov    r15,rax
    0x224317f: test   r15,r15
    0x2243182: je     2243224
    0x2243188: mov    rdi,r12
    0x224318b: call   1e5bc40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::begin()@plt>
    0x2243190: mov    rbx,rax
    0x2243193: mov    rdi,r12
    0x2243196: call   1f869b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::end()@plt>
    0x224319b: mov    r12,rax
    0x224319e: cmp    rbx,r12
    0x22431a1: je     2243213
    0x22431a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22431b0: mov    rax,QWORD PTR [r15]
    0x22431b3: mov    r13,QWORD PTR [rax+0x68]
    0x22431b7: mov    rdi,QWORD PTR [rbx]
    0x22431ba: call   1e9cc90 <GameCore::Definition::Project_BuildingCost::GetDatabaseRowId() const@plt>
    0x22431bf: mov    esi,0x1
    0x22431c4: mov    rdi,r15
    0x22431c7: mov    edx,eax
    0x22431c9: call   r13
    0x22431cc: mov    rax,QWORD PTR [r15]
    0x22431cf: mov    rdi,r15
    0x22431d2: call   QWORD PTR [rax+0x20]
    0x22431d5: test   al,al
    0x22431d7: je     2243201
    0x22431d9: mov    rax,QWORD PTR [r15]
    0x22431dc: xor    esi,esi
    0x22431de: mov    rdi,r15
    0x22431e1: call   QWORD PTR [rax+0xf8]
    0x22431e7: mov    rdi,r14
    0x22431ea: mov    esi,eax
    0x22431ec: call   1f54170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::AtRow(int) const@plt>
    0x22431f1: test   rax,rax
    0x22431f4: je     2243201
    0x22431f6: mov    rdi,QWORD PTR [rbx]
    0x22431f9: mov    rsi,rax
    0x22431fc: call   1e90380 <GameCore::Definition::Project_BuildingCostProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_BuildingCost*, GameCore::Definition::Project const*)@plt>
    0x2243201: mov    rax,QWORD PTR [r15]
    0x2243204: mov    rdi,r15
    0x2243207: call   QWORD PTR [rax+0x38]
    0x224320a: add    rbx,0x8
    0x224320e: cmp    r12,rbx
    0x2243211: jne    22431b0
    0x2243213: mov    rdi,r15
    0x2243216: pop    rbx
    0x2243217: pop    r12
    0x2243219: pop    r13
    0x224321b: pop    r14
    0x224321d: pop    r15
    0x224321f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2243224: pop    rbx
    0x2243225: pop    r12
    0x2243227: pop    r13
    0x2243229: pop    r14
    0x224322b: pop    r15
    0x224322d: ret
    0x224322e: jmp    2243232
    0x2243230: jmp    2243232
    0x2243232: mov    rbx,rax
    0x2243235: mov    rdi,r15
    0x2243238: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224323d: mov    rdi,rbx
    0x2243240: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder>
// XP2 pending 0x2243300
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & referencedDefinitions) {
    /* XP2 assembly
    0x2243300: push   r15
    0x2243302: push   r14
    0x2243304: push   r13
    0x2243306: push   r12
    0x2243308: push   rbx
    0x2243309: mov    r14,rdx
    0x224330c: mov    r12,rsi
    0x224330f: mov    rbx,rdi
    0x2243312: mov    rax,QWORD PTR [rbx]
    0x2243315: mov    r15,QWORD PTR [rax+0x18]
    0x2243319: call   1e26cf0 <GameCore::Definition::Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql()@plt>
    0x224331e: mov    edx,0xffffffff
    0x2243323: mov    rdi,rbx
    0x2243326: mov    rsi,rax
    0x2243329: call   r15
    0x224332c: mov    r15,rax
    0x224332f: test   r15,r15
    0x2243332: je     22433d4
    0x2243338: mov    rdi,r12
    0x224333b: call   1f97d90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::begin()@plt>
    0x2243340: mov    rbx,rax
    0x2243343: mov    rdi,r12
    0x2243346: call   1f1e610 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::end()@plt>
    0x224334b: mov    r12,rax
    0x224334e: cmp    rbx,r12
    0x2243351: je     22433c3
    0x2243353: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2243360: mov    rax,QWORD PTR [r15]
    0x2243363: mov    r13,QWORD PTR [rax+0x68]
    0x2243367: mov    rdi,QWORD PTR [rbx]
    0x224336a: call   1eab4f0 <GameCore::Definition::Project_GreatPersonPoint::GetDatabaseRowId() const@plt>
    0x224336f: mov    esi,0x1
    0x2243374: mov    rdi,r15
    0x2243377: mov    edx,eax
    0x2243379: call   r13
    0x224337c: mov    rax,QWORD PTR [r15]
    0x224337f: mov    rdi,r15
    0x2243382: call   QWORD PTR [rax+0x20]
    0x2243385: test   al,al
    0x2243387: je     22433b1
    0x2243389: mov    rax,QWORD PTR [r15]
    0x224338c: xor    esi,esi
    0x224338e: mov    rdi,r15
    0x2243391: call   QWORD PTR [rax+0xf8]
    0x2243397: mov    rdi,r14
    0x224339a: mov    esi,eax
    0x224339c: call   1f99be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::AtRow(int) const@plt>
    0x22433a1: test   rax,rax
    0x22433a4: je     22433b1
    0x22433a6: mov    rdi,QWORD PTR [rbx]
    0x22433a9: mov    rsi,rax
    0x22433ac: call   1f4cb90 <GameCore::Definition::Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_GreatPersonPoint*, GameCore::Definition::GreatPersonClass const*)@plt>
    0x22433b1: mov    rax,QWORD PTR [r15]
    0x22433b4: mov    rdi,r15
    0x22433b7: call   QWORD PTR [rax+0x38]
    0x22433ba: add    rbx,0x8
    0x22433be: cmp    r12,rbx
    0x22433c1: jne    2243360
    0x22433c3: mov    rdi,r15
    0x22433c6: pop    rbx
    0x22433c7: pop    r12
    0x22433c9: pop    r13
    0x22433cb: pop    r14
    0x22433cd: pop    r15
    0x22433cf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22433d4: pop    rbx
    0x22433d5: pop    r12
    0x22433d7: pop    r13
    0x22433d9: pop    r14
    0x22433db: pop    r15
    0x22433dd: ret
    0x22433de: jmp    22433e2
    0x22433e0: jmp    22433e2
    0x22433e2: mov    rbx,rax
    0x22433e5: mov    rdi,r15
    0x22433e8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22433ed: mov    rdi,rbx
    0x22433f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_GreatPersonPointProjectReferencePropertyBuilder>
// XP2 pending 0x2243400
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_GreatPersonPointProjectReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & referencedDefinitions) {
    /* XP2 assembly
    0x2243400: push   r15
    0x2243402: push   r14
    0x2243404: push   r13
    0x2243406: push   r12
    0x2243408: push   rbx
    0x2243409: mov    r14,rdx
    0x224340c: mov    r12,rsi
    0x224340f: mov    rbx,rdi
    0x2243412: mov    rax,QWORD PTR [rbx]
    0x2243415: mov    r15,QWORD PTR [rax+0x18]
    0x2243419: call   1dff510 <GameCore::Definition::Project_GreatPersonPointProjectReferencePropertyBuilder::GetPropertySql()@plt>
    0x224341e: mov    edx,0xffffffff
    0x2243423: mov    rdi,rbx
    0x2243426: mov    rsi,rax
    0x2243429: call   r15
    0x224342c: mov    r15,rax
    0x224342f: test   r15,r15
    0x2243432: je     22434d4
    0x2243438: mov    rdi,r12
    0x224343b: call   1f97d90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::begin()@plt>
    0x2243440: mov    rbx,rax
    0x2243443: mov    rdi,r12
    0x2243446: call   1f1e610 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::end()@plt>
    0x224344b: mov    r12,rax
    0x224344e: cmp    rbx,r12
    0x2243451: je     22434c3
    0x2243453: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2243460: mov    rax,QWORD PTR [r15]
    0x2243463: mov    r13,QWORD PTR [rax+0x68]
    0x2243467: mov    rdi,QWORD PTR [rbx]
    0x224346a: call   1eab4f0 <GameCore::Definition::Project_GreatPersonPoint::GetDatabaseRowId() const@plt>
    0x224346f: mov    esi,0x1
    0x2243474: mov    rdi,r15
    0x2243477: mov    edx,eax
    0x2243479: call   r13
    0x224347c: mov    rax,QWORD PTR [r15]
    0x224347f: mov    rdi,r15
    0x2243482: call   QWORD PTR [rax+0x20]
    0x2243485: test   al,al
    0x2243487: je     22434b1
    0x2243489: mov    rax,QWORD PTR [r15]
    0x224348c: xor    esi,esi
    0x224348e: mov    rdi,r15
    0x2243491: call   QWORD PTR [rax+0xf8]
    0x2243497: mov    rdi,r14
    0x224349a: mov    esi,eax
    0x224349c: call   1f54170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::AtRow(int) const@plt>
    0x22434a1: test   rax,rax
    0x22434a4: je     22434b1
    0x22434a6: mov    rdi,QWORD PTR [rbx]
    0x22434a9: mov    rsi,rax
    0x22434ac: call   1ef39b0 <GameCore::Definition::Project_GreatPersonPointProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_GreatPersonPoint*, GameCore::Definition::Project const*)@plt>
    0x22434b1: mov    rax,QWORD PTR [r15]
    0x22434b4: mov    rdi,r15
    0x22434b7: call   QWORD PTR [rax+0x38]
    0x22434ba: add    rbx,0x8
    0x22434be: cmp    r12,rbx
    0x22434c1: jne    2243460
    0x22434c3: mov    rdi,r15
    0x22434c6: pop    rbx
    0x22434c7: pop    r12
    0x22434c9: pop    r13
    0x22434cb: pop    r14
    0x22434cd: pop    r15
    0x22434cf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22434d4: pop    rbx
    0x22434d5: pop    r12
    0x22434d7: pop    r13
    0x22434d9: pop    r14
    0x22434db: pop    r15
    0x22434dd: ret
    0x22434de: jmp    22434e2
    0x22434e0: jmp    22434e2
    0x22434e2: mov    rbx,rax
    0x22434e5: mov    rdi,r15
    0x22434e8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22434ed: mov    rdi,rbx
    0x22434f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_ResourceCostProjectReferencePropertyBuilder>
// XP2 pending 0x2243610
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_ResourceCostProjectReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & referencedDefinitions) {
    /* XP2 assembly
    0x2243610: push   r15
    0x2243612: push   r14
    0x2243614: push   r13
    0x2243616: push   r12
    0x2243618: push   rbx
    0x2243619: mov    r14,rdx
    0x224361c: mov    r12,rsi
    0x224361f: mov    rbx,rdi
    0x2243622: mov    rax,QWORD PTR [rbx]
    0x2243625: mov    r15,QWORD PTR [rax+0x18]
    0x2243629: call   1f25f00 <GameCore::Definition::Project_ResourceCostProjectReferencePropertyBuilder::GetPropertySql()@plt>
    0x224362e: mov    edx,0xffffffff
    0x2243633: mov    rdi,rbx
    0x2243636: mov    rsi,rax
    0x2243639: call   r15
    0x224363c: mov    r15,rax
    0x224363f: test   r15,r15
    0x2243642: je     22436e4
    0x2243648: mov    rdi,r12
    0x224364b: call   1e8b220 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::begin()@plt>
    0x2243650: mov    rbx,rax
    0x2243653: mov    rdi,r12
    0x2243656: call   1dff9b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::end()@plt>
    0x224365b: mov    r12,rax
    0x224365e: cmp    rbx,r12
    0x2243661: je     22436d3
    0x2243663: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2243670: mov    rax,QWORD PTR [r15]
    0x2243673: mov    r13,QWORD PTR [rax+0x68]
    0x2243677: mov    rdi,QWORD PTR [rbx]
    0x224367a: call   1e4e950 <GameCore::Definition::Project_ResourceCost::GetDatabaseRowId() const@plt>
    0x224367f: mov    esi,0x1
    0x2243684: mov    rdi,r15
    0x2243687: mov    edx,eax
    0x2243689: call   r13
    0x224368c: mov    rax,QWORD PTR [r15]
    0x224368f: mov    rdi,r15
    0x2243692: call   QWORD PTR [rax+0x20]
    0x2243695: test   al,al
    0x2243697: je     22436c1
    0x2243699: mov    rax,QWORD PTR [r15]
    0x224369c: xor    esi,esi
    0x224369e: mov    rdi,r15
    0x22436a1: call   QWORD PTR [rax+0xf8]
    0x22436a7: mov    rdi,r14
    0x22436aa: mov    esi,eax
    0x22436ac: call   1f54170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::AtRow(int) const@plt>
    0x22436b1: test   rax,rax
    0x22436b4: je     22436c1
    0x22436b6: mov    rdi,QWORD PTR [rbx]
    0x22436b9: mov    rsi,rax
    0x22436bc: call   1f1fc80 <GameCore::Definition::Project_ResourceCostProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_ResourceCost*, GameCore::Definition::Project const*)@plt>
    0x22436c1: mov    rax,QWORD PTR [r15]
    0x22436c4: mov    rdi,r15
    0x22436c7: call   QWORD PTR [rax+0x38]
    0x22436ca: add    rbx,0x8
    0x22436ce: cmp    r12,rbx
    0x22436d1: jne    2243670
    0x22436d3: mov    rdi,r15
    0x22436d6: pop    rbx
    0x22436d7: pop    r12
    0x22436d9: pop    r13
    0x22436db: pop    r14
    0x22436dd: pop    r15
    0x22436df: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22436e4: pop    rbx
    0x22436e5: pop    r12
    0x22436e7: pop    r13
    0x22436e9: pop    r14
    0x22436eb: pop    r15
    0x22436ed: ret
    0x22436ee: jmp    22436f2
    0x22436f0: jmp    22436f2
    0x22436f2: mov    rbx,rax
    0x22436f5: mov    rdi,r15
    0x22436f8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22436fd: mov    rdi,rbx
    0x2243700: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_ResourceCostResourceReferencePropertyBuilder>
// XP2 pending 0x2243710
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_ResourceCostResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x2243710: push   r15
    0x2243712: push   r14
    0x2243714: push   r13
    0x2243716: push   r12
    0x2243718: push   rbx
    0x2243719: mov    r14,rdx
    0x224371c: mov    r12,rsi
    0x224371f: mov    rbx,rdi
    0x2243722: mov    rax,QWORD PTR [rbx]
    0x2243725: mov    r15,QWORD PTR [rax+0x18]
    0x2243729: call   1fa69f0 <GameCore::Definition::Project_ResourceCostResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x224372e: mov    edx,0xffffffff
    0x2243733: mov    rdi,rbx
    0x2243736: mov    rsi,rax
    0x2243739: call   r15
    0x224373c: mov    r15,rax
    0x224373f: test   r15,r15
    0x2243742: je     22437e4
    0x2243748: mov    rdi,r12
    0x224374b: call   1e8b220 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::begin()@plt>
    0x2243750: mov    rbx,rax
    0x2243753: mov    rdi,r12
    0x2243756: call   1dff9b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::end()@plt>
    0x224375b: mov    r12,rax
    0x224375e: cmp    rbx,r12
    0x2243761: je     22437d3
    0x2243763: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2243770: mov    rax,QWORD PTR [r15]
    0x2243773: mov    r13,QWORD PTR [rax+0x68]
    0x2243777: mov    rdi,QWORD PTR [rbx]
    0x224377a: call   1e4e950 <GameCore::Definition::Project_ResourceCost::GetDatabaseRowId() const@plt>
    0x224377f: mov    esi,0x1
    0x2243784: mov    rdi,r15
    0x2243787: mov    edx,eax
    0x2243789: call   r13
    0x224378c: mov    rax,QWORD PTR [r15]
    0x224378f: mov    rdi,r15
    0x2243792: call   QWORD PTR [rax+0x20]
    0x2243795: test   al,al
    0x2243797: je     22437c1
    0x2243799: mov    rax,QWORD PTR [r15]
    0x224379c: xor    esi,esi
    0x224379e: mov    rdi,r15
    0x22437a1: call   QWORD PTR [rax+0xf8]
    0x22437a7: mov    rdi,r14
    0x22437aa: mov    esi,eax
    0x22437ac: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x22437b1: test   rax,rax
    0x22437b4: je     22437c1
    0x22437b6: mov    rdi,QWORD PTR [rbx]
    0x22437b9: mov    rsi,rax
    0x22437bc: call   1f6d550 <GameCore::Definition::Project_ResourceCostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_ResourceCost*, GameCore::Definition::Resource const*)@plt>
    0x22437c1: mov    rax,QWORD PTR [r15]
    0x22437c4: mov    rdi,r15
    0x22437c7: call   QWORD PTR [rax+0x38]
    0x22437ca: add    rbx,0x8
    0x22437ce: cmp    r12,rbx
    0x22437d1: jne    2243770
    0x22437d3: mov    rdi,r15
    0x22437d6: pop    rbx
    0x22437d7: pop    r12
    0x22437d9: pop    r13
    0x22437db: pop    r14
    0x22437dd: pop    r15
    0x22437df: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22437e4: pop    rbx
    0x22437e5: pop    r12
    0x22437e7: pop    r13
    0x22437e9: pop    r14
    0x22437eb: pop    r15
    0x22437ed: ret
    0x22437ee: jmp    22437f2
    0x22437f0: jmp    22437f2
    0x22437f2: mov    rbx,rax
    0x22437f5: mov    rdi,r15
    0x22437f8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22437fd: mov    rdi,rbx
    0x2243800: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_XP2CreateBuildingReferencePropertyBuilder>
// XP2 pending 0x2243ac0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_XP2CreateBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2243ac0: push   r15
    0x2243ac2: push   r14
    0x2243ac4: push   r13
    0x2243ac6: push   r12
    0x2243ac8: push   rbx
    0x2243ac9: mov    r14,rdx
    0x2243acc: mov    r12,rsi
    0x2243acf: mov    rbx,rdi
    0x2243ad2: mov    rax,QWORD PTR [rbx]
    0x2243ad5: mov    r15,QWORD PTR [rax+0x18]
    0x2243ad9: call   1e9dc80 <GameCore::Definition::Project_XP2CreateBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x2243ade: mov    edx,0xffffffff
    0x2243ae3: mov    rdi,rbx
    0x2243ae6: mov    rsi,rax
    0x2243ae9: call   r15
    0x2243aec: mov    r15,rax
    0x2243aef: test   r15,r15
    0x2243af2: je     2243b94
    0x2243af8: mov    rdi,r12
    0x2243afb: call   1f6be00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::begin()@plt>
    0x2243b00: mov    rbx,rax
    0x2243b03: mov    rdi,r12
    0x2243b06: call   1f5b440 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::end()@plt>
    0x2243b0b: mov    r12,rax
    0x2243b0e: cmp    rbx,r12
    0x2243b11: je     2243b83
    0x2243b13: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2243b20: mov    rax,QWORD PTR [r15]
    0x2243b23: mov    r13,QWORD PTR [rax+0x68]
    0x2243b27: mov    rdi,QWORD PTR [rbx]
    0x2243b2a: call   1e9bbf0 <GameCore::Definition::Project_XP2::GetDatabaseRowId() const@plt>
    0x2243b2f: mov    esi,0x1
    0x2243b34: mov    rdi,r15
    0x2243b37: mov    edx,eax
    0x2243b39: call   r13
    0x2243b3c: mov    rax,QWORD PTR [r15]
    0x2243b3f: mov    rdi,r15
    0x2243b42: call   QWORD PTR [rax+0x20]
    0x2243b45: test   al,al
    0x2243b47: je     2243b71
    0x2243b49: mov    rax,QWORD PTR [r15]
    0x2243b4c: xor    esi,esi
    0x2243b4e: mov    rdi,r15
    0x2243b51: call   QWORD PTR [rax+0xf8]
    0x2243b57: mov    rdi,r14
    0x2243b5a: mov    esi,eax
    0x2243b5c: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2243b61: test   rax,rax
    0x2243b64: je     2243b71
    0x2243b66: mov    rdi,QWORD PTR [rbx]
    0x2243b69: mov    rsi,rax
    0x2243b6c: call   1f41a80 <GameCore::Definition::Project_XP2CreateBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2*, GameCore::Definition::Building const*)@plt>
    0x2243b71: mov    rax,QWORD PTR [r15]
    0x2243b74: mov    rdi,r15
    0x2243b77: call   QWORD PTR [rax+0x38]
    0x2243b7a: add    rbx,0x8
    0x2243b7e: cmp    r12,rbx
    0x2243b81: jne    2243b20
    0x2243b83: mov    rdi,r15
    0x2243b86: pop    rbx
    0x2243b87: pop    r12
    0x2243b89: pop    r13
    0x2243b8b: pop    r14
    0x2243b8d: pop    r15
    0x2243b8f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2243b94: pop    rbx
    0x2243b95: pop    r12
    0x2243b97: pop    r13
    0x2243b99: pop    r14
    0x2243b9b: pop    r15
    0x2243b9d: ret
    0x2243b9e: jmp    2243ba2
    0x2243ba0: jmp    2243ba2
    0x2243ba2: mov    rbx,rax
    0x2243ba5: mov    rdi,r15
    0x2243ba8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2243bad: mov    rdi,rbx
    0x2243bb0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_XP2RequiredBuildingReferencePropertyBuilder>
// XP2 pending 0x2243cf0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_XP2RequiredBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2243cf0: push   r15
    0x2243cf2: push   r14
    0x2243cf4: push   r13
    0x2243cf6: push   r12
    0x2243cf8: push   rbx
    0x2243cf9: mov    r14,rdx
    0x2243cfc: mov    r12,rsi
    0x2243cff: mov    rbx,rdi
    0x2243d02: mov    rax,QWORD PTR [rbx]
    0x2243d05: mov    r15,QWORD PTR [rax+0x18]
    0x2243d09: call   1e8a920 <GameCore::Definition::Project_XP2RequiredBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x2243d0e: mov    edx,0xffffffff
    0x2243d13: mov    rdi,rbx
    0x2243d16: mov    rsi,rax
    0x2243d19: call   r15
    0x2243d1c: mov    r15,rax
    0x2243d1f: test   r15,r15
    0x2243d22: je     2243dc4
    0x2243d28: mov    rdi,r12
    0x2243d2b: call   1f6be00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::begin()@plt>
    0x2243d30: mov    rbx,rax
    0x2243d33: mov    rdi,r12
    0x2243d36: call   1f5b440 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::end()@plt>
    0x2243d3b: mov    r12,rax
    0x2243d3e: cmp    rbx,r12
    0x2243d41: je     2243db3
    0x2243d43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2243d50: mov    rax,QWORD PTR [r15]
    0x2243d53: mov    r13,QWORD PTR [rax+0x68]
    0x2243d57: mov    rdi,QWORD PTR [rbx]
    0x2243d5a: call   1e9bbf0 <GameCore::Definition::Project_XP2::GetDatabaseRowId() const@plt>
    0x2243d5f: mov    esi,0x1
    0x2243d64: mov    rdi,r15
    0x2243d67: mov    edx,eax
    0x2243d69: call   r13
    0x2243d6c: mov    rax,QWORD PTR [r15]
    0x2243d6f: mov    rdi,r15
    0x2243d72: call   QWORD PTR [rax+0x20]
    0x2243d75: test   al,al
    0x2243d77: je     2243da1
    0x2243d79: mov    rax,QWORD PTR [r15]
    0x2243d7c: xor    esi,esi
    0x2243d7e: mov    rdi,r15
    0x2243d81: call   QWORD PTR [rax+0xf8]
    0x2243d87: mov    rdi,r14
    0x2243d8a: mov    esi,eax
    0x2243d8c: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x2243d91: test   rax,rax
    0x2243d94: je     2243da1
    0x2243d96: mov    rdi,QWORD PTR [rbx]
    0x2243d99: mov    rsi,rax
    0x2243d9c: call   1dffe60 <GameCore::Definition::Project_XP2RequiredBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2*, GameCore::Definition::Building const*)@plt>
    0x2243da1: mov    rax,QWORD PTR [r15]
    0x2243da4: mov    rdi,r15
    0x2243da7: call   QWORD PTR [rax+0x38]
    0x2243daa: add    rbx,0x8
    0x2243dae: cmp    r12,rbx
    0x2243db1: jne    2243d50
    0x2243db3: mov    rdi,r15
    0x2243db6: pop    rbx
    0x2243db7: pop    r12
    0x2243db9: pop    r13
    0x2243dbb: pop    r14
    0x2243dbd: pop    r15
    0x2243dbf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2243dc4: pop    rbx
    0x2243dc5: pop    r12
    0x2243dc7: pop    r13
    0x2243dc9: pop    r14
    0x2243dcb: pop    r15
    0x2243dcd: ret
    0x2243dce: jmp    2243dd2
    0x2243dd0: jmp    2243dd2
    0x2243dd2: mov    rbx,rax
    0x2243dd5: mov    rdi,r15
    0x2243dd8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2243ddd: mov    rdi,rbx
    0x2243de0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_YieldConversionProjectReferencePropertyBuilder>
// XP2 pending 0x2243e70
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_YieldConversionProjectReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & referencedDefinitions) {
    /* XP2 assembly
    0x2243e70: push   r15
    0x2243e72: push   r14
    0x2243e74: push   r13
    0x2243e76: push   r12
    0x2243e78: push   rbx
    0x2243e79: mov    r14,rdx
    0x2243e7c: mov    r12,rsi
    0x2243e7f: mov    rbx,rdi
    0x2243e82: mov    rax,QWORD PTR [rbx]
    0x2243e85: mov    r15,QWORD PTR [rax+0x18]
    0x2243e89: call   1e807c0 <GameCore::Definition::Project_YieldConversionProjectReferencePropertyBuilder::GetPropertySql()@plt>
    0x2243e8e: mov    edx,0xffffffff
    0x2243e93: mov    rdi,rbx
    0x2243e96: mov    rsi,rax
    0x2243e99: call   r15
    0x2243e9c: mov    r15,rax
    0x2243e9f: test   r15,r15
    0x2243ea2: je     2243f44
    0x2243ea8: mov    rdi,r12
    0x2243eab: call   1e4f670 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::begin()@plt>
    0x2243eb0: mov    rbx,rax
    0x2243eb3: mov    rdi,r12
    0x2243eb6: call   1e666e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::end()@plt>
    0x2243ebb: mov    r12,rax
    0x2243ebe: cmp    rbx,r12
    0x2243ec1: je     2243f33
    0x2243ec3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2243ed0: mov    rax,QWORD PTR [r15]
    0x2243ed3: mov    r13,QWORD PTR [rax+0x68]
    0x2243ed7: mov    rdi,QWORD PTR [rbx]
    0x2243eda: call   1e36bc0 <GameCore::Definition::Project_YieldConversion::GetDatabaseRowId() const@plt>
    0x2243edf: mov    esi,0x1
    0x2243ee4: mov    rdi,r15
    0x2243ee7: mov    edx,eax
    0x2243ee9: call   r13
    0x2243eec: mov    rax,QWORD PTR [r15]
    0x2243eef: mov    rdi,r15
    0x2243ef2: call   QWORD PTR [rax+0x20]
    0x2243ef5: test   al,al
    0x2243ef7: je     2243f21
    0x2243ef9: mov    rax,QWORD PTR [r15]
    0x2243efc: xor    esi,esi
    0x2243efe: mov    rdi,r15
    0x2243f01: call   QWORD PTR [rax+0xf8]
    0x2243f07: mov    rdi,r14
    0x2243f0a: mov    esi,eax
    0x2243f0c: call   1f54170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::AtRow(int) const@plt>
    0x2243f11: test   rax,rax
    0x2243f14: je     2243f21
    0x2243f16: mov    rdi,QWORD PTR [rbx]
    0x2243f19: mov    rsi,rax
    0x2243f1c: call   1e0e650 <GameCore::Definition::Project_YieldConversionProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_YieldConversion*, GameCore::Definition::Project const*)@plt>
    0x2243f21: mov    rax,QWORD PTR [r15]
    0x2243f24: mov    rdi,r15
    0x2243f27: call   QWORD PTR [rax+0x38]
    0x2243f2a: add    rbx,0x8
    0x2243f2e: cmp    r12,rbx
    0x2243f31: jne    2243ed0
    0x2243f33: mov    rdi,r15
    0x2243f36: pop    rbx
    0x2243f37: pop    r12
    0x2243f39: pop    r13
    0x2243f3b: pop    r14
    0x2243f3d: pop    r15
    0x2243f3f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2243f44: pop    rbx
    0x2243f45: pop    r12
    0x2243f47: pop    r13
    0x2243f49: pop    r14
    0x2243f4b: pop    r15
    0x2243f4d: ret
    0x2243f4e: jmp    2243f52
    0x2243f50: jmp    2243f52
    0x2243f52: mov    rbx,rax
    0x2243f55: mov    rdi,r15
    0x2243f58: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2243f5d: mov    rdi,rbx
    0x2243f60: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_YieldConversionYieldReferencePropertyBuilder>
// XP2 pending 0x2243f70
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_YieldConversionYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2243f70: push   r15
    0x2243f72: push   r14
    0x2243f74: push   r13
    0x2243f76: push   r12
    0x2243f78: push   rbx
    0x2243f79: mov    r14,rdx
    0x2243f7c: mov    r12,rsi
    0x2243f7f: mov    rbx,rdi
    0x2243f82: mov    rax,QWORD PTR [rbx]
    0x2243f85: mov    r15,QWORD PTR [rax+0x18]
    0x2243f89: call   1f56dc0 <GameCore::Definition::Project_YieldConversionYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x2243f8e: mov    edx,0xffffffff
    0x2243f93: mov    rdi,rbx
    0x2243f96: mov    rsi,rax
    0x2243f99: call   r15
    0x2243f9c: mov    r15,rax
    0x2243f9f: test   r15,r15
    0x2243fa2: je     2244044
    0x2243fa8: mov    rdi,r12
    0x2243fab: call   1e4f670 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::begin()@plt>
    0x2243fb0: mov    rbx,rax
    0x2243fb3: mov    rdi,r12
    0x2243fb6: call   1e666e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::end()@plt>
    0x2243fbb: mov    r12,rax
    0x2243fbe: cmp    rbx,r12
    0x2243fc1: je     2244033
    0x2243fc3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2243fd0: mov    rax,QWORD PTR [r15]
    0x2243fd3: mov    r13,QWORD PTR [rax+0x68]
    0x2243fd7: mov    rdi,QWORD PTR [rbx]
    0x2243fda: call   1e36bc0 <GameCore::Definition::Project_YieldConversion::GetDatabaseRowId() const@plt>
    0x2243fdf: mov    esi,0x1
    0x2243fe4: mov    rdi,r15
    0x2243fe7: mov    edx,eax
    0x2243fe9: call   r13
    0x2243fec: mov    rax,QWORD PTR [r15]
    0x2243fef: mov    rdi,r15
    0x2243ff2: call   QWORD PTR [rax+0x20]
    0x2243ff5: test   al,al
    0x2243ff7: je     2244021
    0x2243ff9: mov    rax,QWORD PTR [r15]
    0x2243ffc: xor    esi,esi
    0x2243ffe: mov    rdi,r15
    0x2244001: call   QWORD PTR [rax+0xf8]
    0x2244007: mov    rdi,r14
    0x224400a: mov    esi,eax
    0x224400c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2244011: test   rax,rax
    0x2244014: je     2244021
    0x2244016: mov    rdi,QWORD PTR [rbx]
    0x2244019: mov    rsi,rax
    0x224401c: call   1f34960 <GameCore::Definition::Project_YieldConversionYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_YieldConversion*, GameCore::Definition::Yield const*)@plt>
    0x2244021: mov    rax,QWORD PTR [r15]
    0x2244024: mov    rdi,r15
    0x2244027: call   QWORD PTR [rax+0x38]
    0x224402a: add    rbx,0x8
    0x224402e: cmp    r12,rbx
    0x2244031: jne    2243fd0
    0x2244033: mov    rdi,r15
    0x2244036: pop    rbx
    0x2244037: pop    r12
    0x2244039: pop    r13
    0x224403b: pop    r14
    0x224403d: pop    r15
    0x224403f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244044: pop    rbx
    0x2244045: pop    r12
    0x2244047: pop    r13
    0x2244049: pop    r14
    0x224404b: pop    r15
    0x224404d: ret
    0x224404e: jmp    2244052
    0x2244050: jmp    2244052
    0x2244052: mov    rbx,rax
    0x2244055: mov    rdi,r15
    0x2244058: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224405d: mov    rdi,rbx
    0x2244060: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaAgendaReferencePropertyBuilder>
// XP2 pending 0x22443b0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaAgendaReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & referencedDefinitions) {
    /* XP2 assembly
    0x22443b0: push   r15
    0x22443b2: push   r14
    0x22443b4: push   r13
    0x22443b6: push   r12
    0x22443b8: push   rbx
    0x22443b9: mov    r14,rdx
    0x22443bc: mov    r12,rsi
    0x22443bf: mov    rbx,rdi
    0x22443c2: mov    rax,QWORD PTR [rbx]
    0x22443c5: mov    r15,QWORD PTR [rax+0x18]
    0x22443c9: call   1f23930 <GameCore::Definition::RandomAgendaAgendaReferencePropertyBuilder::GetPropertySql()@plt>
    0x22443ce: mov    edx,0xffffffff
    0x22443d3: mov    rdi,rbx
    0x22443d6: mov    rsi,rax
    0x22443d9: call   r15
    0x22443dc: mov    r15,rax
    0x22443df: test   r15,r15
    0x22443e2: je     2244484
    0x22443e8: mov    rdi,r12
    0x22443eb: call   1f83860 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::begin()@plt>
    0x22443f0: mov    rbx,rax
    0x22443f3: mov    rdi,r12
    0x22443f6: call   1eb7850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::end()@plt>
    0x22443fb: mov    r12,rax
    0x22443fe: cmp    rbx,r12
    0x2244401: je     2244473
    0x2244403: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2244410: mov    rax,QWORD PTR [r15]
    0x2244413: mov    r13,QWORD PTR [rax+0x68]
    0x2244417: mov    rdi,QWORD PTR [rbx]
    0x224441a: call   1f05dd0 <GameCore::Definition::RandomAgenda::GetDatabaseRowId() const@plt>
    0x224441f: mov    esi,0x1
    0x2244424: mov    rdi,r15
    0x2244427: mov    edx,eax
    0x2244429: call   r13
    0x224442c: mov    rax,QWORD PTR [r15]
    0x224442f: mov    rdi,r15
    0x2244432: call   QWORD PTR [rax+0x20]
    0x2244435: test   al,al
    0x2244437: je     2244461
    0x2244439: mov    rax,QWORD PTR [r15]
    0x224443c: xor    esi,esi
    0x224443e: mov    rdi,r15
    0x2244441: call   QWORD PTR [rax+0xf8]
    0x2244447: mov    rdi,r14
    0x224444a: mov    esi,eax
    0x224444c: call   1ecbf80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::AtRow(int) const@plt>
    0x2244451: test   rax,rax
    0x2244454: je     2244461
    0x2244456: mov    rdi,QWORD PTR [rbx]
    0x2244459: mov    rsi,rax
    0x224445c: call   1f409f0 <GameCore::Definition::RandomAgendaAgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda*, GameCore::Definition::Agenda const*)@plt>
    0x2244461: mov    rax,QWORD PTR [r15]
    0x2244464: mov    rdi,r15
    0x2244467: call   QWORD PTR [rax+0x38]
    0x224446a: add    rbx,0x8
    0x224446e: cmp    r12,rbx
    0x2244471: jne    2244410
    0x2244473: mov    rdi,r15
    0x2244476: pop    rbx
    0x2244477: pop    r12
    0x2244479: pop    r13
    0x224447b: pop    r14
    0x224447d: pop    r15
    0x224447f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244484: pop    rbx
    0x2244485: pop    r12
    0x2244487: pop    r13
    0x2244489: pop    r14
    0x224448b: pop    r15
    0x224448d: ret
    0x224448e: jmp    2244492
    0x2244490: jmp    2244492
    0x2244492: mov    rbx,rax
    0x2244495: mov    rdi,r15
    0x2244498: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224449d: mov    rdi,rbx
    0x22444a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22443b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaForCivicCivicReferencePropertyBuilder>
// XP2 pending 0x2244880
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaForCivicCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x2244880: push   r15
    0x2244882: push   r14
    0x2244884: push   r13
    0x2244886: push   r12
    0x2244888: push   rbx
    0x2244889: mov    r14,rdx
    0x224488c: mov    r12,rsi
    0x224488f: mov    rbx,rdi
    0x2244892: mov    rax,QWORD PTR [rbx]
    0x2244895: mov    r15,QWORD PTR [rax+0x18]
    0x2244899: call   1e2cde0 <GameCore::Definition::RandomAgendaForCivicCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x224489e: mov    edx,0xffffffff
    0x22448a3: mov    rdi,rbx
    0x22448a6: mov    rsi,rax
    0x22448a9: call   r15
    0x22448ac: mov    r15,rax
    0x22448af: test   r15,r15
    0x22448b2: je     2244954
    0x22448b8: mov    rdi,r12
    0x22448bb: call   1f95950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::begin()@plt>
    0x22448c0: mov    rbx,rax
    0x22448c3: mov    rdi,r12
    0x22448c6: call   1e23800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::end()@plt>
    0x22448cb: mov    r12,rax
    0x22448ce: cmp    rbx,r12
    0x22448d1: je     2244943
    0x22448d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22448e0: mov    rax,QWORD PTR [r15]
    0x22448e3: mov    r13,QWORD PTR [rax+0x68]
    0x22448e7: mov    rdi,QWORD PTR [rbx]
    0x22448ea: call   1edccc0 <GameCore::Definition::RandomAgendaForCivic::GetDatabaseRowId() const@plt>
    0x22448ef: mov    esi,0x1
    0x22448f4: mov    rdi,r15
    0x22448f7: mov    edx,eax
    0x22448f9: call   r13
    0x22448fc: mov    rax,QWORD PTR [r15]
    0x22448ff: mov    rdi,r15
    0x2244902: call   QWORD PTR [rax+0x20]
    0x2244905: test   al,al
    0x2244907: je     2244931
    0x2244909: mov    rax,QWORD PTR [r15]
    0x224490c: xor    esi,esi
    0x224490e: mov    rdi,r15
    0x2244911: call   QWORD PTR [rax+0xf8]
    0x2244917: mov    rdi,r14
    0x224491a: mov    esi,eax
    0x224491c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x2244921: test   rax,rax
    0x2244924: je     2244931
    0x2244926: mov    rdi,QWORD PTR [rbx]
    0x2244929: mov    rsi,rax
    0x224492c: call   1e48e60 <GameCore::Definition::RandomAgendaForCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic*, GameCore::Definition::Civic const*)@plt>
    0x2244931: mov    rax,QWORD PTR [r15]
    0x2244934: mov    rdi,r15
    0x2244937: call   QWORD PTR [rax+0x38]
    0x224493a: add    rbx,0x8
    0x224493e: cmp    r12,rbx
    0x2244941: jne    22448e0
    0x2244943: mov    rdi,r15
    0x2244946: pop    rbx
    0x2244947: pop    r12
    0x2244949: pop    r13
    0x224494b: pop    r14
    0x224494d: pop    r15
    0x224494f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244954: pop    rbx
    0x2244955: pop    r12
    0x2244957: pop    r13
    0x2244959: pop    r14
    0x224495b: pop    r15
    0x224495d: ret
    0x224495e: jmp    2244962
    0x2244960: jmp    2244962
    0x2244962: mov    rbx,rax
    0x2244965: mov    rdi,r15
    0x2244968: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224496d: mov    rdi,rbx
    0x2244970: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaForCivicVisibilityReferencePropertyBuilder>
// XP2 pending 0x2244980
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaForCivicVisibilityReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> & referencedDefinitions) {
    /* XP2 assembly
    0x2244980: push   r15
    0x2244982: push   r14
    0x2244984: push   r13
    0x2244986: push   r12
    0x2244988: push   rbx
    0x2244989: mov    r14,rdx
    0x224498c: mov    r12,rsi
    0x224498f: mov    rbx,rdi
    0x2244992: mov    rax,QWORD PTR [rbx]
    0x2244995: mov    r15,QWORD PTR [rax+0x18]
    0x2244999: call   1f06800 <GameCore::Definition::RandomAgendaForCivicVisibilityReferencePropertyBuilder::GetPropertySql()@plt>
    0x224499e: mov    edx,0xffffffff
    0x22449a3: mov    rdi,rbx
    0x22449a6: mov    rsi,rax
    0x22449a9: call   r15
    0x22449ac: mov    r15,rax
    0x22449af: test   r15,r15
    0x22449b2: je     2244a54
    0x22449b8: mov    rdi,r12
    0x22449bb: call   1f95950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::begin()@plt>
    0x22449c0: mov    rbx,rax
    0x22449c3: mov    rdi,r12
    0x22449c6: call   1e23800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::end()@plt>
    0x22449cb: mov    r12,rax
    0x22449ce: cmp    rbx,r12
    0x22449d1: je     2244a43
    0x22449d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22449e0: mov    rax,QWORD PTR [r15]
    0x22449e3: mov    r13,QWORD PTR [rax+0x68]
    0x22449e7: mov    rdi,QWORD PTR [rbx]
    0x22449ea: call   1edccc0 <GameCore::Definition::RandomAgendaForCivic::GetDatabaseRowId() const@plt>
    0x22449ef: mov    esi,0x1
    0x22449f4: mov    rdi,r15
    0x22449f7: mov    edx,eax
    0x22449f9: call   r13
    0x22449fc: mov    rax,QWORD PTR [r15]
    0x22449ff: mov    rdi,r15
    0x2244a02: call   QWORD PTR [rax+0x20]
    0x2244a05: test   al,al
    0x2244a07: je     2244a31
    0x2244a09: mov    rax,QWORD PTR [r15]
    0x2244a0c: xor    esi,esi
    0x2244a0e: mov    rdi,r15
    0x2244a11: call   QWORD PTR [rax+0xf8]
    0x2244a17: mov    rdi,r14
    0x2244a1a: mov    esi,eax
    0x2244a1c: call   1f67b90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::AtRow(int) const@plt>
    0x2244a21: test   rax,rax
    0x2244a24: je     2244a31
    0x2244a26: mov    rdi,QWORD PTR [rbx]
    0x2244a29: mov    rsi,rax
    0x2244a2c: call   1f8e410 <GameCore::Definition::RandomAgendaForCivicVisibilityReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic*, GameCore::Definition::Visibility const*)@plt>
    0x2244a31: mov    rax,QWORD PTR [r15]
    0x2244a34: mov    rdi,r15
    0x2244a37: call   QWORD PTR [rax+0x38]
    0x2244a3a: add    rbx,0x8
    0x2244a3e: cmp    r12,rbx
    0x2244a41: jne    22449e0
    0x2244a43: mov    rdi,r15
    0x2244a46: pop    rbx
    0x2244a47: pop    r12
    0x2244a49: pop    r13
    0x2244a4b: pop    r14
    0x2244a4d: pop    r15
    0x2244a4f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244a54: pop    rbx
    0x2244a55: pop    r12
    0x2244a57: pop    r13
    0x2244a59: pop    r14
    0x2244a5b: pop    r15
    0x2244a5d: ret
    0x2244a5e: jmp    2244a62
    0x2244a60: jmp    2244a62
    0x2244a62: mov    rbx,rax
    0x2244a65: mov    rdi,r15
    0x2244a68: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244a6d: mov    rdi,rbx
    0x2244a70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaInEraEraReferencePropertyBuilder>
// XP2 pending 0x2244c40
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaInEraEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x2244c40: push   r15
    0x2244c42: push   r14
    0x2244c44: push   r13
    0x2244c46: push   r12
    0x2244c48: push   rbx
    0x2244c49: mov    r14,rdx
    0x2244c4c: mov    r12,rsi
    0x2244c4f: mov    rbx,rdi
    0x2244c52: mov    rax,QWORD PTR [rbx]
    0x2244c55: mov    r15,QWORD PTR [rax+0x18]
    0x2244c59: call   1f17e60 <GameCore::Definition::RandomAgendaInEraEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x2244c5e: mov    edx,0xffffffff
    0x2244c63: mov    rdi,rbx
    0x2244c66: mov    rsi,rax
    0x2244c69: call   r15
    0x2244c6c: mov    r15,rax
    0x2244c6f: test   r15,r15
    0x2244c72: je     2244d14
    0x2244c78: mov    rdi,r12
    0x2244c7b: call   1e0abf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::begin()@plt>
    0x2244c80: mov    rbx,rax
    0x2244c83: mov    rdi,r12
    0x2244c86: call   1f02b30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::end()@plt>
    0x2244c8b: mov    r12,rax
    0x2244c8e: cmp    rbx,r12
    0x2244c91: je     2244d03
    0x2244c93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2244ca0: mov    rax,QWORD PTR [r15]
    0x2244ca3: mov    r13,QWORD PTR [rax+0x68]
    0x2244ca7: mov    rdi,QWORD PTR [rbx]
    0x2244caa: call   1f96970 <GameCore::Definition::RandomAgendaInEra::GetDatabaseRowId() const@plt>
    0x2244caf: mov    esi,0x1
    0x2244cb4: mov    rdi,r15
    0x2244cb7: mov    edx,eax
    0x2244cb9: call   r13
    0x2244cbc: mov    rax,QWORD PTR [r15]
    0x2244cbf: mov    rdi,r15
    0x2244cc2: call   QWORD PTR [rax+0x20]
    0x2244cc5: test   al,al
    0x2244cc7: je     2244cf1
    0x2244cc9: mov    rax,QWORD PTR [r15]
    0x2244ccc: xor    esi,esi
    0x2244cce: mov    rdi,r15
    0x2244cd1: call   QWORD PTR [rax+0xf8]
    0x2244cd7: mov    rdi,r14
    0x2244cda: mov    esi,eax
    0x2244cdc: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x2244ce1: test   rax,rax
    0x2244ce4: je     2244cf1
    0x2244ce6: mov    rdi,QWORD PTR [rbx]
    0x2244ce9: mov    rsi,rax
    0x2244cec: call   1f6cae0 <GameCore::Definition::RandomAgendaInEraEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra*, GameCore::Definition::Era const*)@plt>
    0x2244cf1: mov    rax,QWORD PTR [r15]
    0x2244cf4: mov    rdi,r15
    0x2244cf7: call   QWORD PTR [rax+0x38]
    0x2244cfa: add    rbx,0x8
    0x2244cfe: cmp    r12,rbx
    0x2244d01: jne    2244ca0
    0x2244d03: mov    rdi,r15
    0x2244d06: pop    rbx
    0x2244d07: pop    r12
    0x2244d09: pop    r13
    0x2244d0b: pop    r14
    0x2244d0d: pop    r15
    0x2244d0f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244d14: pop    rbx
    0x2244d15: pop    r12
    0x2244d17: pop    r13
    0x2244d19: pop    r14
    0x2244d1b: pop    r15
    0x2244d1d: ret
    0x2244d1e: jmp    2244d22
    0x2244d20: jmp    2244d22
    0x2244d22: mov    rbx,rax
    0x2244d25: mov    rdi,r15
    0x2244d28: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244d2d: mov    rdi,rbx
    0x2244d30: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244c40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaInEraVisibilityReferencePropertyBuilder>
// XP2 pending 0x2244d40
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaInEraVisibilityReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> & referencedDefinitions) {
    /* XP2 assembly
    0x2244d40: push   r15
    0x2244d42: push   r14
    0x2244d44: push   r13
    0x2244d46: push   r12
    0x2244d48: push   rbx
    0x2244d49: mov    r14,rdx
    0x2244d4c: mov    r12,rsi
    0x2244d4f: mov    rbx,rdi
    0x2244d52: mov    rax,QWORD PTR [rbx]
    0x2244d55: mov    r15,QWORD PTR [rax+0x18]
    0x2244d59: call   1f77860 <GameCore::Definition::RandomAgendaInEraVisibilityReferencePropertyBuilder::GetPropertySql()@plt>
    0x2244d5e: mov    edx,0xffffffff
    0x2244d63: mov    rdi,rbx
    0x2244d66: mov    rsi,rax
    0x2244d69: call   r15
    0x2244d6c: mov    r15,rax
    0x2244d6f: test   r15,r15
    0x2244d72: je     2244e14
    0x2244d78: mov    rdi,r12
    0x2244d7b: call   1e0abf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::begin()@plt>
    0x2244d80: mov    rbx,rax
    0x2244d83: mov    rdi,r12
    0x2244d86: call   1f02b30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::end()@plt>
    0x2244d8b: mov    r12,rax
    0x2244d8e: cmp    rbx,r12
    0x2244d91: je     2244e03
    0x2244d93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2244da0: mov    rax,QWORD PTR [r15]
    0x2244da3: mov    r13,QWORD PTR [rax+0x68]
    0x2244da7: mov    rdi,QWORD PTR [rbx]
    0x2244daa: call   1f96970 <GameCore::Definition::RandomAgendaInEra::GetDatabaseRowId() const@plt>
    0x2244daf: mov    esi,0x1
    0x2244db4: mov    rdi,r15
    0x2244db7: mov    edx,eax
    0x2244db9: call   r13
    0x2244dbc: mov    rax,QWORD PTR [r15]
    0x2244dbf: mov    rdi,r15
    0x2244dc2: call   QWORD PTR [rax+0x20]
    0x2244dc5: test   al,al
    0x2244dc7: je     2244df1
    0x2244dc9: mov    rax,QWORD PTR [r15]
    0x2244dcc: xor    esi,esi
    0x2244dce: mov    rdi,r15
    0x2244dd1: call   QWORD PTR [rax+0xf8]
    0x2244dd7: mov    rdi,r14
    0x2244dda: mov    esi,eax
    0x2244ddc: call   1f67b90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::AtRow(int) const@plt>
    0x2244de1: test   rax,rax
    0x2244de4: je     2244df1
    0x2244de6: mov    rdi,QWORD PTR [rbx]
    0x2244de9: mov    rsi,rax
    0x2244dec: call   1e02df0 <GameCore::Definition::RandomAgendaInEraVisibilityReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra*, GameCore::Definition::Visibility const*)@plt>
    0x2244df1: mov    rax,QWORD PTR [r15]
    0x2244df4: mov    rdi,r15
    0x2244df7: call   QWORD PTR [rax+0x38]
    0x2244dfa: add    rbx,0x8
    0x2244dfe: cmp    r12,rbx
    0x2244e01: jne    2244da0
    0x2244e03: mov    rdi,r15
    0x2244e06: pop    rbx
    0x2244e07: pop    r12
    0x2244e09: pop    r13
    0x2244e0b: pop    r14
    0x2244e0d: pop    r15
    0x2244e0f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244e14: pop    rbx
    0x2244e15: pop    r12
    0x2244e17: pop    r13
    0x2244e19: pop    r14
    0x2244e1b: pop    r15
    0x2244e1d: ret
    0x2244e1e: jmp    2244e22
    0x2244e20: jmp    2244e22
    0x2244e22: mov    rbx,rax
    0x2244e25: mov    rdi,r15
    0x2244e28: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244e2d: mov    rdi,rbx
    0x2244e30: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgenda_XP2AgendaReferencePropertyBuilder>
// XP2 pending 0x2244ed0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgenda_XP2AgendaReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & referencedDefinitions) {
    /* XP2 assembly
    0x2244ed0: push   r15
    0x2244ed2: push   r14
    0x2244ed4: push   r13
    0x2244ed6: push   r12
    0x2244ed8: push   rbx
    0x2244ed9: mov    r14,rdx
    0x2244edc: mov    r12,rsi
    0x2244edf: mov    rbx,rdi
    0x2244ee2: mov    rax,QWORD PTR [rbx]
    0x2244ee5: mov    r15,QWORD PTR [rax+0x18]
    0x2244ee9: call   1e4b7f0 <GameCore::Definition::RandomAgenda_XP2AgendaReferencePropertyBuilder::GetPropertySql()@plt>
    0x2244eee: mov    edx,0xffffffff
    0x2244ef3: mov    rdi,rbx
    0x2244ef6: mov    rsi,rax
    0x2244ef9: call   r15
    0x2244efc: mov    r15,rax
    0x2244eff: test   r15,r15
    0x2244f02: je     2244fa4
    0x2244f08: mov    rdi,r12
    0x2244f0b: call   1e269d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::begin()@plt>
    0x2244f10: mov    rbx,rax
    0x2244f13: mov    rdi,r12
    0x2244f16: call   1e6b180 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::end()@plt>
    0x2244f1b: mov    r12,rax
    0x2244f1e: cmp    rbx,r12
    0x2244f21: je     2244f93
    0x2244f23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2244f30: mov    rax,QWORD PTR [r15]
    0x2244f33: mov    r13,QWORD PTR [rax+0x68]
    0x2244f37: mov    rdi,QWORD PTR [rbx]
    0x2244f3a: call   1e62a00 <GameCore::Definition::RandomAgenda_XP2::GetDatabaseRowId() const@plt>
    0x2244f3f: mov    esi,0x1
    0x2244f44: mov    rdi,r15
    0x2244f47: mov    edx,eax
    0x2244f49: call   r13
    0x2244f4c: mov    rax,QWORD PTR [r15]
    0x2244f4f: mov    rdi,r15
    0x2244f52: call   QWORD PTR [rax+0x20]
    0x2244f55: test   al,al
    0x2244f57: je     2244f81
    0x2244f59: mov    rax,QWORD PTR [r15]
    0x2244f5c: xor    esi,esi
    0x2244f5e: mov    rdi,r15
    0x2244f61: call   QWORD PTR [rax+0xf8]
    0x2244f67: mov    rdi,r14
    0x2244f6a: mov    esi,eax
    0x2244f6c: call   1ecbf80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::AtRow(int) const@plt>
    0x2244f71: test   rax,rax
    0x2244f74: je     2244f81
    0x2244f76: mov    rdi,QWORD PTR [rbx]
    0x2244f79: mov    rsi,rax
    0x2244f7c: call   1f229f0 <GameCore::Definition::RandomAgenda_XP2AgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda_XP2*, GameCore::Definition::Agenda const*)@plt>
    0x2244f81: mov    rax,QWORD PTR [r15]
    0x2244f84: mov    rdi,r15
    0x2244f87: call   QWORD PTR [rax+0x38]
    0x2244f8a: add    rbx,0x8
    0x2244f8e: cmp    r12,rbx
    0x2244f91: jne    2244f30
    0x2244f93: mov    rdi,r15
    0x2244f96: pop    rbx
    0x2244f97: pop    r12
    0x2244f99: pop    r13
    0x2244f9b: pop    r14
    0x2244f9d: pop    r15
    0x2244f9f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244fa4: pop    rbx
    0x2244fa5: pop    r12
    0x2244fa7: pop    r13
    0x2244fa9: pop    r14
    0x2244fab: pop    r15
    0x2244fad: ret
    0x2244fae: jmp    2244fb2
    0x2244fb0: jmp    2244fb2
    0x2244fb2: mov    rbx,rax
    0x2244fb5: mov    rdi,r15
    0x2244fb8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2244fbd: mov    rdi,rbx
    0x2244fc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomEventNaturalWonderReferencePropertyBuilder>
// XP2 pending 0x2245670
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomEventNaturalWonderReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x2245670: push   r15
    0x2245672: push   r14
    0x2245674: push   r13
    0x2245676: push   r12
    0x2245678: push   rbx
    0x2245679: mov    r14,rdx
    0x224567c: mov    r12,rsi
    0x224567f: mov    rbx,rdi
    0x2245682: mov    rax,QWORD PTR [rbx]
    0x2245685: mov    r15,QWORD PTR [rax+0x18]
    0x2245689: call   1f7af90 <GameCore::Definition::RandomEventNaturalWonderReferencePropertyBuilder::GetPropertySql()@plt>
    0x224568e: mov    edx,0xffffffff
    0x2245693: mov    rdi,rbx
    0x2245696: mov    rsi,rax
    0x2245699: call   r15
    0x224569c: mov    r15,rax
    0x224569f: test   r15,r15
    0x22456a2: je     2245744
    0x22456a8: mov    rdi,r12
    0x22456ab: call   1e89760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::begin()@plt>
    0x22456b0: mov    rbx,rax
    0x22456b3: mov    rdi,r12
    0x22456b6: call   1f5f0e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::end()@plt>
    0x22456bb: mov    r12,rax
    0x22456be: cmp    rbx,r12
    0x22456c1: je     2245733
    0x22456c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22456d0: mov    rax,QWORD PTR [r15]
    0x22456d3: mov    r13,QWORD PTR [rax+0x68]
    0x22456d7: mov    rdi,QWORD PTR [rbx]
    0x22456da: call   1f0e580 <GameCore::Definition::RandomEvent::GetDatabaseRowId() const@plt>
    0x22456df: mov    esi,0x1
    0x22456e4: mov    rdi,r15
    0x22456e7: mov    edx,eax
    0x22456e9: call   r13
    0x22456ec: mov    rax,QWORD PTR [r15]
    0x22456ef: mov    rdi,r15
    0x22456f2: call   QWORD PTR [rax+0x20]
    0x22456f5: test   al,al
    0x22456f7: je     2245721
    0x22456f9: mov    rax,QWORD PTR [r15]
    0x22456fc: xor    esi,esi
    0x22456fe: mov    rdi,r15
    0x2245701: call   QWORD PTR [rax+0xf8]
    0x2245707: mov    rdi,r14
    0x224570a: mov    esi,eax
    0x224570c: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x2245711: test   rax,rax
    0x2245714: je     2245721
    0x2245716: mov    rdi,QWORD PTR [rbx]
    0x2245719: mov    rsi,rax
    0x224571c: call   1eace60 <GameCore::Definition::RandomEventNaturalWonderReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent*, GameCore::Definition::Feature const*)@plt>
    0x2245721: mov    rax,QWORD PTR [r15]
    0x2245724: mov    rdi,r15
    0x2245727: call   QWORD PTR [rax+0x38]
    0x224572a: add    rbx,0x8
    0x224572e: cmp    r12,rbx
    0x2245731: jne    22456d0
    0x2245733: mov    rdi,r15
    0x2245736: pop    rbx
    0x2245737: pop    r12
    0x2245739: pop    r13
    0x224573b: pop    r14
    0x224573d: pop    r15
    0x224573f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2245744: pop    rbx
    0x2245745: pop    r12
    0x2245747: pop    r13
    0x2245749: pop    r14
    0x224574b: pop    r15
    0x224574d: ret
    0x224574e: jmp    2245752
    0x2245750: jmp    2245752
    0x2245752: mov    rbx,rax
    0x2245755: mov    rdi,r15
    0x2245758: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x224575d: mov    rdi,rbx
    0x2245760: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2245670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomEvent_DamageRandomEventReferencePropertyBuilder>
// XP2 pending 0x2245c10
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomEvent_DamageRandomEventReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & referencedDefinitions) {
    /* XP2 assembly
    0x2245c10: push   r15
    0x2245c12: push   r14
    0x2245c14: push   r13
    0x2245c16: push   r12
    0x2245c18: push   rbx
    0x2245c19: mov    r14,rdx
    0x2245c1c: mov    r12,rsi
    0x2245c1f: mov    rbx,rdi
    0x2245c22: mov    rax,QWORD PTR [rbx]
    0x2245c25: mov    r15,QWORD PTR [rax+0x18]
    0x2245c29: call   1f99270 <GameCore::Definition::RandomEvent_DamageRandomEventReferencePropertyBuilder::GetPropertySql()@plt>
    0x2245c2e: mov    edx,0xffffffff
    0x2245c33: mov    rdi,rbx
    0x2245c36: mov    rsi,rax
    0x2245c39: call   r15
    0x2245c3c: mov    r15,rax
    0x2245c3f: test   r15,r15
    0x2245c42: je     2245ce4
    0x2245c48: mov    rdi,r12
    0x2245c4b: call   1f64400 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::begin()@plt>
    0x2245c50: mov    rbx,rax
    0x2245c53: mov    rdi,r12
    0x2245c56: call   1e82760 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::end()@plt>
    0x2245c5b: mov    r12,rax
    0x2245c5e: cmp    rbx,r12
    0x2245c61: je     2245cd3
    0x2245c63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2245c70: mov    rax,QWORD PTR [r15]
    0x2245c73: mov    r13,QWORD PTR [rax+0x68]
    0x2245c77: mov    rdi,QWORD PTR [rbx]
    0x2245c7a: call   1ebee90 <GameCore::Definition::RandomEvent_Damage::GetDatabaseRowId() const@plt>
    0x2245c7f: mov    esi,0x1
    0x2245c84: mov    rdi,r15
    0x2245c87: mov    edx,eax
    0x2245c89: call   r13
    0x2245c8c: mov    rax,QWORD PTR [r15]
    0x2245c8f: mov    rdi,r15
    0x2245c92: call   QWORD PTR [rax+0x20]
    0x2245c95: test   al,al
    0x2245c97: je     2245cc1
    0x2245c99: mov    rax,QWORD PTR [r15]
    0x2245c9c: xor    esi,esi
    0x2245c9e: mov    rdi,r15
    0x2245ca1: call   QWORD PTR [rax+0xf8]
    0x2245ca7: mov    rdi,r14
    0x2245caa: mov    esi,eax
    0x2245cac: call   1f0a970 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::AtRow(int) const@plt>
    0x2245cb1: test   rax,rax
    0x2245cb4: je     2245cc1
    0x2245cb6: mov    rdi,QWORD PTR [rbx]
    0x2245cb9: mov    rsi,rax
    0x2245cbc: call   1eae470 <GameCore::Definition::RandomEvent_DamageRandomEventReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent_Damage*, GameCore::Definition::RandomEvent const*)@plt>
    0x2245cc1: mov    rax,QWORD PTR [r15]
    0x2245cc4: mov    rdi,r15
    0x2245cc7: call   QWORD PTR [rax+0x38]
    0x2245cca: add    rbx,0x8
    0x2245cce: cmp    r12,rbx
    0x2245cd1: jne    2245c70
    0x2245cd3: mov    rdi,r15
    0x2245cd6: pop    rbx
    0x2245cd7: pop    r12
    0x2245cd9: pop    r13
    0x2245cdb: pop    r14
    0x2245cdd: pop    r15
    0x2245cdf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2245ce4: pop    rbx
    0x2245ce5: pop    r12
    0x2245ce7: pop    r13
    0x2245ce9: pop    r14
    0x2245ceb: pop    r15
    0x2245ced: ret
    0x2245cee: jmp    2245cf2
    0x2245cf0: jmp    2245cf2
    0x2245cf2: mov    rbx,rax
    0x2245cf5: mov    rdi,r15
    0x2245cf8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2245cfd: mov    rdi,rbx
    0x2245d00: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2245c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ResourcePrereqCivicReferencePropertyBuilder>
// XP2 pending 0x226ba70
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ResourcePrereqCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x226ba70: push   r15
    0x226ba72: push   r14
    0x226ba74: push   r13
    0x226ba76: push   r12
    0x226ba78: push   rbx
    0x226ba79: mov    r14,rdx
    0x226ba7c: mov    r12,rsi
    0x226ba7f: mov    rbx,rdi
    0x226ba82: mov    rax,QWORD PTR [rbx]
    0x226ba85: mov    r15,QWORD PTR [rax+0x18]
    0x226ba89: call   1faee70 <GameCore::Definition::ResourcePrereqCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x226ba8e: mov    edx,0xffffffff
    0x226ba93: mov    rdi,rbx
    0x226ba96: mov    rsi,rax
    0x226ba99: call   r15
    0x226ba9c: mov    r15,rax
    0x226ba9f: test   r15,r15
    0x226baa2: je     226bb44
    0x226baa8: mov    rdi,r12
    0x226baab: call   1fad780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin()@plt>
    0x226bab0: mov    rbx,rax
    0x226bab3: mov    rdi,r12
    0x226bab6: call   1e62eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end()@plt>
    0x226babb: mov    r12,rax
    0x226babe: cmp    rbx,r12
    0x226bac1: je     226bb33
    0x226bac3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226bad0: mov    rax,QWORD PTR [r15]
    0x226bad3: mov    r13,QWORD PTR [rax+0x68]
    0x226bad7: mov    rdi,QWORD PTR [rbx]
    0x226bada: call   1f23530 <GameCore::Definition::Resource::GetDatabaseRowId() const@plt>
    0x226badf: mov    esi,0x1
    0x226bae4: mov    rdi,r15
    0x226bae7: mov    edx,eax
    0x226bae9: call   r13
    0x226baec: mov    rax,QWORD PTR [r15]
    0x226baef: mov    rdi,r15
    0x226baf2: call   QWORD PTR [rax+0x20]
    0x226baf5: test   al,al
    0x226baf7: je     226bb21
    0x226baf9: mov    rax,QWORD PTR [r15]
    0x226bafc: xor    esi,esi
    0x226bafe: mov    rdi,r15
    0x226bb01: call   QWORD PTR [rax+0xf8]
    0x226bb07: mov    rdi,r14
    0x226bb0a: mov    esi,eax
    0x226bb0c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x226bb11: test   rax,rax
    0x226bb14: je     226bb21
    0x226bb16: mov    rdi,QWORD PTR [rbx]
    0x226bb19: mov    rsi,rax
    0x226bb1c: call   1f0f390 <GameCore::Definition::ResourcePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource*, GameCore::Definition::Civic const*)@plt>
    0x226bb21: mov    rax,QWORD PTR [r15]
    0x226bb24: mov    rdi,r15
    0x226bb27: call   QWORD PTR [rax+0x38]
    0x226bb2a: add    rbx,0x8
    0x226bb2e: cmp    r12,rbx
    0x226bb31: jne    226bad0
    0x226bb33: mov    rdi,r15
    0x226bb36: pop    rbx
    0x226bb37: pop    r12
    0x226bb39: pop    r13
    0x226bb3b: pop    r14
    0x226bb3d: pop    r15
    0x226bb3f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226bb44: pop    rbx
    0x226bb45: pop    r12
    0x226bb47: pop    r13
    0x226bb49: pop    r14
    0x226bb4b: pop    r15
    0x226bb4d: ret
    0x226bb4e: jmp    226bb52
    0x226bb50: jmp    226bb52
    0x226bb52: mov    rbx,rax
    0x226bb55: mov    rdi,r15
    0x226bb58: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226bb5d: mov    rdi,rbx
    0x226bb60: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226ba70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ResourcePrereqTechReferencePropertyBuilder>
// XP2 pending 0x226bb70
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ResourcePrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x226bb70: push   r15
    0x226bb72: push   r14
    0x226bb74: push   r13
    0x226bb76: push   r12
    0x226bb78: push   rbx
    0x226bb79: mov    r14,rdx
    0x226bb7c: mov    r12,rsi
    0x226bb7f: mov    rbx,rdi
    0x226bb82: mov    rax,QWORD PTR [rbx]
    0x226bb85: mov    r15,QWORD PTR [rax+0x18]
    0x226bb89: call   1f978c0 <GameCore::Definition::ResourcePrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x226bb8e: mov    edx,0xffffffff
    0x226bb93: mov    rdi,rbx
    0x226bb96: mov    rsi,rax
    0x226bb99: call   r15
    0x226bb9c: mov    r15,rax
    0x226bb9f: test   r15,r15
    0x226bba2: je     226bc44
    0x226bba8: mov    rdi,r12
    0x226bbab: call   1fad780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin()@plt>
    0x226bbb0: mov    rbx,rax
    0x226bbb3: mov    rdi,r12
    0x226bbb6: call   1e62eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end()@plt>
    0x226bbbb: mov    r12,rax
    0x226bbbe: cmp    rbx,r12
    0x226bbc1: je     226bc33
    0x226bbc3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226bbd0: mov    rax,QWORD PTR [r15]
    0x226bbd3: mov    r13,QWORD PTR [rax+0x68]
    0x226bbd7: mov    rdi,QWORD PTR [rbx]
    0x226bbda: call   1f23530 <GameCore::Definition::Resource::GetDatabaseRowId() const@plt>
    0x226bbdf: mov    esi,0x1
    0x226bbe4: mov    rdi,r15
    0x226bbe7: mov    edx,eax
    0x226bbe9: call   r13
    0x226bbec: mov    rax,QWORD PTR [r15]
    0x226bbef: mov    rdi,r15
    0x226bbf2: call   QWORD PTR [rax+0x20]
    0x226bbf5: test   al,al
    0x226bbf7: je     226bc21
    0x226bbf9: mov    rax,QWORD PTR [r15]
    0x226bbfc: xor    esi,esi
    0x226bbfe: mov    rdi,r15
    0x226bc01: call   QWORD PTR [rax+0xf8]
    0x226bc07: mov    rdi,r14
    0x226bc0a: mov    esi,eax
    0x226bc0c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x226bc11: test   rax,rax
    0x226bc14: je     226bc21
    0x226bc16: mov    rdi,QWORD PTR [rbx]
    0x226bc19: mov    rsi,rax
    0x226bc1c: call   1f08440 <GameCore::Definition::ResourcePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource*, GameCore::Definition::Technology const*)@plt>
    0x226bc21: mov    rax,QWORD PTR [r15]
    0x226bc24: mov    rdi,r15
    0x226bc27: call   QWORD PTR [rax+0x38]
    0x226bc2a: add    rbx,0x8
    0x226bc2e: cmp    r12,rbx
    0x226bc31: jne    226bbd0
    0x226bc33: mov    rdi,r15
    0x226bc36: pop    rbx
    0x226bc37: pop    r12
    0x226bc39: pop    r13
    0x226bc3b: pop    r14
    0x226bc3d: pop    r15
    0x226bc3f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226bc44: pop    rbx
    0x226bc45: pop    r12
    0x226bc47: pop    r13
    0x226bc49: pop    r14
    0x226bc4b: pop    r15
    0x226bc4d: ret
    0x226bc4e: jmp    226bc52
    0x226bc50: jmp    226bc52
    0x226bc52: mov    rbx,rax
    0x226bc55: mov    rdi,r15
    0x226bc58: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226bc5d: mov    rdi,rbx
    0x226bc60: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226bb70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConditionResourceReferencePropertyBuilder>
// XP2 pending 0x226c510
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConditionResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x226c510: push   r15
    0x226c512: push   r14
    0x226c514: push   r13
    0x226c516: push   r12
    0x226c518: push   rbx
    0x226c519: mov    r14,rdx
    0x226c51c: mov    r12,rsi
    0x226c51f: mov    rbx,rdi
    0x226c522: mov    rax,QWORD PTR [rbx]
    0x226c525: mov    r15,QWORD PTR [rax+0x18]
    0x226c529: call   1e3ac60 <GameCore::Definition::Resource_ConditionResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x226c52e: mov    edx,0xffffffff
    0x226c533: mov    rdi,rbx
    0x226c536: mov    rsi,rax
    0x226c539: call   r15
    0x226c53c: mov    r15,rax
    0x226c53f: test   r15,r15
    0x226c542: je     226c5e4
    0x226c548: mov    rdi,r12
    0x226c54b: call   1e585f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::begin()@plt>
    0x226c550: mov    rbx,rax
    0x226c553: mov    rdi,r12
    0x226c556: call   1f633c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::end()@plt>
    0x226c55b: mov    r12,rax
    0x226c55e: cmp    rbx,r12
    0x226c561: je     226c5d3
    0x226c563: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226c570: mov    rax,QWORD PTR [r15]
    0x226c573: mov    r13,QWORD PTR [rax+0x68]
    0x226c577: mov    rdi,QWORD PTR [rbx]
    0x226c57a: call   1dfebc0 <GameCore::Definition::Resource_Condition::GetDatabaseRowId() const@plt>
    0x226c57f: mov    esi,0x1
    0x226c584: mov    rdi,r15
    0x226c587: mov    edx,eax
    0x226c589: call   r13
    0x226c58c: mov    rax,QWORD PTR [r15]
    0x226c58f: mov    rdi,r15
    0x226c592: call   QWORD PTR [rax+0x20]
    0x226c595: test   al,al
    0x226c597: je     226c5c1
    0x226c599: mov    rax,QWORD PTR [r15]
    0x226c59c: xor    esi,esi
    0x226c59e: mov    rdi,r15
    0x226c5a1: call   QWORD PTR [rax+0xf8]
    0x226c5a7: mov    rdi,r14
    0x226c5aa: mov    esi,eax
    0x226c5ac: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x226c5b1: test   rax,rax
    0x226c5b4: je     226c5c1
    0x226c5b6: mov    rdi,QWORD PTR [rbx]
    0x226c5b9: mov    rsi,rax
    0x226c5bc: call   1f9e490 <GameCore::Definition::Resource_ConditionResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Condition*, GameCore::Definition::Resource const*)@plt>
    0x226c5c1: mov    rax,QWORD PTR [r15]
    0x226c5c4: mov    rdi,r15
    0x226c5c7: call   QWORD PTR [rax+0x38]
    0x226c5ca: add    rbx,0x8
    0x226c5ce: cmp    r12,rbx
    0x226c5d1: jne    226c570
    0x226c5d3: mov    rdi,r15
    0x226c5d6: pop    rbx
    0x226c5d7: pop    r12
    0x226c5d9: pop    r13
    0x226c5db: pop    r14
    0x226c5dd: pop    r15
    0x226c5df: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226c5e4: pop    rbx
    0x226c5e5: pop    r12
    0x226c5e7: pop    r13
    0x226c5e9: pop    r14
    0x226c5eb: pop    r15
    0x226c5ed: ret
    0x226c5ee: jmp    226c5f2
    0x226c5f0: jmp    226c5f2
    0x226c5f2: mov    rbx,rax
    0x226c5f5: mov    rdi,r15
    0x226c5f8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226c5fd: mov    rdi,rbx
    0x226c600: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226c510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConsumptionResourceReferencePropertyBuilder>
// XP2 pending 0x226c6e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConsumptionResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x226c6e0: push   r15
    0x226c6e2: push   r14
    0x226c6e4: push   r13
    0x226c6e6: push   r12
    0x226c6e8: push   rbx
    0x226c6e9: mov    r14,rdx
    0x226c6ec: mov    r12,rsi
    0x226c6ef: mov    rbx,rdi
    0x226c6f2: mov    rax,QWORD PTR [rbx]
    0x226c6f5: mov    r15,QWORD PTR [rax+0x18]
    0x226c6f9: call   1f31560 <GameCore::Definition::Resource_ConsumptionResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x226c6fe: mov    edx,0xffffffff
    0x226c703: mov    rdi,rbx
    0x226c706: mov    rsi,rax
    0x226c709: call   r15
    0x226c70c: mov    r15,rax
    0x226c70f: test   r15,r15
    0x226c712: je     226c7b4
    0x226c718: mov    rdi,r12
    0x226c71b: call   1fa3270 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::begin()@plt>
    0x226c720: mov    rbx,rax
    0x226c723: mov    rdi,r12
    0x226c726: call   1f235d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::end()@plt>
    0x226c72b: mov    r12,rax
    0x226c72e: cmp    rbx,r12
    0x226c731: je     226c7a3
    0x226c733: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226c740: mov    rax,QWORD PTR [r15]
    0x226c743: mov    r13,QWORD PTR [rax+0x68]
    0x226c747: mov    rdi,QWORD PTR [rbx]
    0x226c74a: call   1e09a40 <GameCore::Definition::Resource_Consumption::GetDatabaseRowId() const@plt>
    0x226c74f: mov    esi,0x1
    0x226c754: mov    rdi,r15
    0x226c757: mov    edx,eax
    0x226c759: call   r13
    0x226c75c: mov    rax,QWORD PTR [r15]
    0x226c75f: mov    rdi,r15
    0x226c762: call   QWORD PTR [rax+0x20]
    0x226c765: test   al,al
    0x226c767: je     226c791
    0x226c769: mov    rax,QWORD PTR [r15]
    0x226c76c: xor    esi,esi
    0x226c76e: mov    rdi,r15
    0x226c771: call   QWORD PTR [rax+0xf8]
    0x226c777: mov    rdi,r14
    0x226c77a: mov    esi,eax
    0x226c77c: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x226c781: test   rax,rax
    0x226c784: je     226c791
    0x226c786: mov    rdi,QWORD PTR [rbx]
    0x226c789: mov    rsi,rax
    0x226c78c: call   1ebd090 <GameCore::Definition::Resource_ConsumptionResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Consumption*, GameCore::Definition::Resource const*)@plt>
    0x226c791: mov    rax,QWORD PTR [r15]
    0x226c794: mov    rdi,r15
    0x226c797: call   QWORD PTR [rax+0x38]
    0x226c79a: add    rbx,0x8
    0x226c79e: cmp    r12,rbx
    0x226c7a1: jne    226c740
    0x226c7a3: mov    rdi,r15
    0x226c7a6: pop    rbx
    0x226c7a7: pop    r12
    0x226c7a9: pop    r13
    0x226c7ab: pop    r14
    0x226c7ad: pop    r15
    0x226c7af: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226c7b4: pop    rbx
    0x226c7b5: pop    r12
    0x226c7b7: pop    r13
    0x226c7b9: pop    r14
    0x226c7bb: pop    r15
    0x226c7bd: ret
    0x226c7be: jmp    226c7c2
    0x226c7c0: jmp    226c7c2
    0x226c7c2: mov    rbx,rax
    0x226c7c5: mov    rdi,r15
    0x226c7c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226c7cd: mov    rdi,rbx
    0x226c7d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226c6e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConsumptionTechnologyReferencePropertyBuilder>
// XP2 pending 0x226c7e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConsumptionTechnologyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x226c7e0: push   r15
    0x226c7e2: push   r14
    0x226c7e4: push   r13
    0x226c7e6: push   r12
    0x226c7e8: push   rbx
    0x226c7e9: mov    r14,rdx
    0x226c7ec: mov    r12,rsi
    0x226c7ef: mov    rbx,rdi
    0x226c7f2: mov    rax,QWORD PTR [rbx]
    0x226c7f5: mov    r15,QWORD PTR [rax+0x18]
    0x226c7f9: call   1f26c20 <GameCore::Definition::Resource_ConsumptionTechnologyReferencePropertyBuilder::GetPropertySql()@plt>
    0x226c7fe: mov    edx,0xffffffff
    0x226c803: mov    rdi,rbx
    0x226c806: mov    rsi,rax
    0x226c809: call   r15
    0x226c80c: mov    r15,rax
    0x226c80f: test   r15,r15
    0x226c812: je     226c8b4
    0x226c818: mov    rdi,r12
    0x226c81b: call   1fa3270 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::begin()@plt>
    0x226c820: mov    rbx,rax
    0x226c823: mov    rdi,r12
    0x226c826: call   1f235d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::end()@plt>
    0x226c82b: mov    r12,rax
    0x226c82e: cmp    rbx,r12
    0x226c831: je     226c8a3
    0x226c833: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226c840: mov    rax,QWORD PTR [r15]
    0x226c843: mov    r13,QWORD PTR [rax+0x68]
    0x226c847: mov    rdi,QWORD PTR [rbx]
    0x226c84a: call   1e09a40 <GameCore::Definition::Resource_Consumption::GetDatabaseRowId() const@plt>
    0x226c84f: mov    esi,0x1
    0x226c854: mov    rdi,r15
    0x226c857: mov    edx,eax
    0x226c859: call   r13
    0x226c85c: mov    rax,QWORD PTR [r15]
    0x226c85f: mov    rdi,r15
    0x226c862: call   QWORD PTR [rax+0x20]
    0x226c865: test   al,al
    0x226c867: je     226c891
    0x226c869: mov    rax,QWORD PTR [r15]
    0x226c86c: xor    esi,esi
    0x226c86e: mov    rdi,r15
    0x226c871: call   QWORD PTR [rax+0xf8]
    0x226c877: mov    rdi,r14
    0x226c87a: mov    esi,eax
    0x226c87c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x226c881: test   rax,rax
    0x226c884: je     226c891
    0x226c886: mov    rdi,QWORD PTR [rbx]
    0x226c889: mov    rsi,rax
    0x226c88c: call   1e45bd0 <GameCore::Definition::Resource_ConsumptionTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Consumption*, GameCore::Definition::Technology const*)@plt>
    0x226c891: mov    rax,QWORD PTR [r15]
    0x226c894: mov    rdi,r15
    0x226c897: call   QWORD PTR [rax+0x38]
    0x226c89a: add    rbx,0x8
    0x226c89e: cmp    r12,rbx
    0x226c8a1: jne    226c840
    0x226c8a3: mov    rdi,r15
    0x226c8a6: pop    rbx
    0x226c8a7: pop    r12
    0x226c8a9: pop    r13
    0x226c8ab: pop    r14
    0x226c8ad: pop    r15
    0x226c8af: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226c8b4: pop    rbx
    0x226c8b5: pop    r12
    0x226c8b7: pop    r13
    0x226c8b9: pop    r14
    0x226c8bb: pop    r15
    0x226c8bd: ret
    0x226c8be: jmp    226c8c2
    0x226c8c0: jmp    226c8c2
    0x226c8c2: mov    rbx,rax
    0x226c8c5: mov    rdi,r15
    0x226c8c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226c8cd: mov    rdi,rbx
    0x226c8d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226c7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_HarvestPrereqTechReferencePropertyBuilder>
// XP2 pending 0x226ca00
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_HarvestPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x226ca00: push   r15
    0x226ca02: push   r14
    0x226ca04: push   r13
    0x226ca06: push   r12
    0x226ca08: push   rbx
    0x226ca09: mov    r14,rdx
    0x226ca0c: mov    r12,rsi
    0x226ca0f: mov    rbx,rdi
    0x226ca12: mov    rax,QWORD PTR [rbx]
    0x226ca15: mov    r15,QWORD PTR [rax+0x18]
    0x226ca19: call   1ef5850 <GameCore::Definition::Resource_HarvestPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x226ca1e: mov    edx,0xffffffff
    0x226ca23: mov    rdi,rbx
    0x226ca26: mov    rsi,rax
    0x226ca29: call   r15
    0x226ca2c: mov    r15,rax
    0x226ca2f: test   r15,r15
    0x226ca32: je     226cad4
    0x226ca38: mov    rdi,r12
    0x226ca3b: call   1fa1bb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::begin()@plt>
    0x226ca40: mov    rbx,rax
    0x226ca43: mov    rdi,r12
    0x226ca46: call   1f60a70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::end()@plt>
    0x226ca4b: mov    r12,rax
    0x226ca4e: cmp    rbx,r12
    0x226ca51: je     226cac3
    0x226ca53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226ca60: mov    rax,QWORD PTR [r15]
    0x226ca63: mov    r13,QWORD PTR [rax+0x68]
    0x226ca67: mov    rdi,QWORD PTR [rbx]
    0x226ca6a: call   1e62500 <GameCore::Definition::Resource_Harvest::GetDatabaseRowId() const@plt>
    0x226ca6f: mov    esi,0x1
    0x226ca74: mov    rdi,r15
    0x226ca77: mov    edx,eax
    0x226ca79: call   r13
    0x226ca7c: mov    rax,QWORD PTR [r15]
    0x226ca7f: mov    rdi,r15
    0x226ca82: call   QWORD PTR [rax+0x20]
    0x226ca85: test   al,al
    0x226ca87: je     226cab1
    0x226ca89: mov    rax,QWORD PTR [r15]
    0x226ca8c: xor    esi,esi
    0x226ca8e: mov    rdi,r15
    0x226ca91: call   QWORD PTR [rax+0xf8]
    0x226ca97: mov    rdi,r14
    0x226ca9a: mov    esi,eax
    0x226ca9c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x226caa1: test   rax,rax
    0x226caa4: je     226cab1
    0x226caa6: mov    rdi,QWORD PTR [rbx]
    0x226caa9: mov    rsi,rax
    0x226caac: call   1f01370 <GameCore::Definition::Resource_HarvestPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Harvest*, GameCore::Definition::Technology const*)@plt>
    0x226cab1: mov    rax,QWORD PTR [r15]
    0x226cab4: mov    rdi,r15
    0x226cab7: call   QWORD PTR [rax+0x38]
    0x226caba: add    rbx,0x8
    0x226cabe: cmp    r12,rbx
    0x226cac1: jne    226ca60
    0x226cac3: mov    rdi,r15
    0x226cac6: pop    rbx
    0x226cac7: pop    r12
    0x226cac9: pop    r13
    0x226cacb: pop    r14
    0x226cacd: pop    r15
    0x226cacf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226cad4: pop    rbx
    0x226cad5: pop    r12
    0x226cad7: pop    r13
    0x226cad9: pop    r14
    0x226cadb: pop    r15
    0x226cadd: ret
    0x226cade: jmp    226cae2
    0x226cae0: jmp    226cae2
    0x226cae2: mov    rbx,rax
    0x226cae5: mov    rdi,r15
    0x226cae8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226caed: mov    rdi,rbx
    0x226caf0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226ca00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_HarvestYieldReferencePropertyBuilder>
// XP2 pending 0x226cb00
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_HarvestYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x226cb00: push   r15
    0x226cb02: push   r14
    0x226cb04: push   r13
    0x226cb06: push   r12
    0x226cb08: push   rbx
    0x226cb09: mov    r14,rdx
    0x226cb0c: mov    r12,rsi
    0x226cb0f: mov    rbx,rdi
    0x226cb12: mov    rax,QWORD PTR [rbx]
    0x226cb15: mov    r15,QWORD PTR [rax+0x18]
    0x226cb19: call   1fb4d70 <GameCore::Definition::Resource_HarvestYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x226cb1e: mov    edx,0xffffffff
    0x226cb23: mov    rdi,rbx
    0x226cb26: mov    rsi,rax
    0x226cb29: call   r15
    0x226cb2c: mov    r15,rax
    0x226cb2f: test   r15,r15
    0x226cb32: je     226cbd4
    0x226cb38: mov    rdi,r12
    0x226cb3b: call   1fa1bb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::begin()@plt>
    0x226cb40: mov    rbx,rax
    0x226cb43: mov    rdi,r12
    0x226cb46: call   1f60a70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::end()@plt>
    0x226cb4b: mov    r12,rax
    0x226cb4e: cmp    rbx,r12
    0x226cb51: je     226cbc3
    0x226cb53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226cb60: mov    rax,QWORD PTR [r15]
    0x226cb63: mov    r13,QWORD PTR [rax+0x68]
    0x226cb67: mov    rdi,QWORD PTR [rbx]
    0x226cb6a: call   1e62500 <GameCore::Definition::Resource_Harvest::GetDatabaseRowId() const@plt>
    0x226cb6f: mov    esi,0x1
    0x226cb74: mov    rdi,r15
    0x226cb77: mov    edx,eax
    0x226cb79: call   r13
    0x226cb7c: mov    rax,QWORD PTR [r15]
    0x226cb7f: mov    rdi,r15
    0x226cb82: call   QWORD PTR [rax+0x20]
    0x226cb85: test   al,al
    0x226cb87: je     226cbb1
    0x226cb89: mov    rax,QWORD PTR [r15]
    0x226cb8c: xor    esi,esi
    0x226cb8e: mov    rdi,r15
    0x226cb91: call   QWORD PTR [rax+0xf8]
    0x226cb97: mov    rdi,r14
    0x226cb9a: mov    esi,eax
    0x226cb9c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x226cba1: test   rax,rax
    0x226cba4: je     226cbb1
    0x226cba6: mov    rdi,QWORD PTR [rbx]
    0x226cba9: mov    rsi,rax
    0x226cbac: call   1e40bd0 <GameCore::Definition::Resource_HarvestYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Harvest*, GameCore::Definition::Yield const*)@plt>
    0x226cbb1: mov    rax,QWORD PTR [r15]
    0x226cbb4: mov    rdi,r15
    0x226cbb7: call   QWORD PTR [rax+0x38]
    0x226cbba: add    rbx,0x8
    0x226cbbe: cmp    r12,rbx
    0x226cbc1: jne    226cb60
    0x226cbc3: mov    rdi,r15
    0x226cbc6: pop    rbx
    0x226cbc7: pop    r12
    0x226cbc9: pop    r13
    0x226cbcb: pop    r14
    0x226cbcd: pop    r15
    0x226cbcf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226cbd4: pop    rbx
    0x226cbd5: pop    r12
    0x226cbd7: pop    r13
    0x226cbd9: pop    r14
    0x226cbdb: pop    r15
    0x226cbdd: ret
    0x226cbde: jmp    226cbe2
    0x226cbe0: jmp    226cbe2
    0x226cbe2: mov    rbx,rax
    0x226cbe5: mov    rdi,r15
    0x226cbe8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226cbed: mov    rdi,rbx
    0x226cbf0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226cb00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_TradeRouteYieldYieldReferencePropertyBuilder>
// XP2 pending 0x226ce20
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_TradeRouteYieldYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x226ce20: push   r15
    0x226ce22: push   r14
    0x226ce24: push   r13
    0x226ce26: push   r12
    0x226ce28: push   rbx
    0x226ce29: mov    r14,rdx
    0x226ce2c: mov    r12,rsi
    0x226ce2f: mov    rbx,rdi
    0x226ce32: mov    rax,QWORD PTR [rbx]
    0x226ce35: mov    r15,QWORD PTR [rax+0x18]
    0x226ce39: call   1e750d0 <GameCore::Definition::Resource_TradeRouteYieldYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x226ce3e: mov    edx,0xffffffff
    0x226ce43: mov    rdi,rbx
    0x226ce46: mov    rsi,rax
    0x226ce49: call   r15
    0x226ce4c: mov    r15,rax
    0x226ce4f: test   r15,r15
    0x226ce52: je     226cef4
    0x226ce58: mov    rdi,r12
    0x226ce5b: call   1f331a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::begin()@plt>
    0x226ce60: mov    rbx,rax
    0x226ce63: mov    rdi,r12
    0x226ce66: call   1f134b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::end()@plt>
    0x226ce6b: mov    r12,rax
    0x226ce6e: cmp    rbx,r12
    0x226ce71: je     226cee3
    0x226ce73: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226ce80: mov    rax,QWORD PTR [r15]
    0x226ce83: mov    r13,QWORD PTR [rax+0x68]
    0x226ce87: mov    rdi,QWORD PTR [rbx]
    0x226ce8a: call   1f61000 <GameCore::Definition::Resource_TradeRouteYield::GetDatabaseRowId() const@plt>
    0x226ce8f: mov    esi,0x1
    0x226ce94: mov    rdi,r15
    0x226ce97: mov    edx,eax
    0x226ce99: call   r13
    0x226ce9c: mov    rax,QWORD PTR [r15]
    0x226ce9f: mov    rdi,r15
    0x226cea2: call   QWORD PTR [rax+0x20]
    0x226cea5: test   al,al
    0x226cea7: je     226ced1
    0x226cea9: mov    rax,QWORD PTR [r15]
    0x226ceac: xor    esi,esi
    0x226ceae: mov    rdi,r15
    0x226ceb1: call   QWORD PTR [rax+0xf8]
    0x226ceb7: mov    rdi,r14
    0x226ceba: mov    esi,eax
    0x226cebc: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x226cec1: test   rax,rax
    0x226cec4: je     226ced1
    0x226cec6: mov    rdi,QWORD PTR [rbx]
    0x226cec9: mov    rsi,rax
    0x226cecc: call   1e172b0 <GameCore::Definition::Resource_TradeRouteYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_TradeRouteYield*, GameCore::Definition::Yield const*)@plt>
    0x226ced1: mov    rax,QWORD PTR [r15]
    0x226ced4: mov    rdi,r15
    0x226ced7: call   QWORD PTR [rax+0x38]
    0x226ceda: add    rbx,0x8
    0x226cede: cmp    r12,rbx
    0x226cee1: jne    226ce80
    0x226cee3: mov    rdi,r15
    0x226cee6: pop    rbx
    0x226cee7: pop    r12
    0x226cee9: pop    r13
    0x226ceeb: pop    r14
    0x226ceed: pop    r15
    0x226ceef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226cef4: pop    rbx
    0x226cef5: pop    r12
    0x226cef7: pop    r13
    0x226cef9: pop    r14
    0x226cefb: pop    r15
    0x226cefd: ret
    0x226cefe: jmp    226cf02
    0x226cf00: jmp    226cf02
    0x226cf02: mov    rbx,rax
    0x226cf05: mov    rdi,r15
    0x226cf08: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226cf0d: mov    rdi,rbx
    0x226cf10: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226ce20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_YieldChangeYieldReferencePropertyBuilder>
// XP2 pending 0x226d010
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_YieldChangeYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x226d010: push   r15
    0x226d012: push   r14
    0x226d014: push   r13
    0x226d016: push   r12
    0x226d018: push   rbx
    0x226d019: mov    r14,rdx
    0x226d01c: mov    r12,rsi
    0x226d01f: mov    rbx,rdi
    0x226d022: mov    rax,QWORD PTR [rbx]
    0x226d025: mov    r15,QWORD PTR [rax+0x18]
    0x226d029: call   1e1ed30 <GameCore::Definition::Resource_YieldChangeYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x226d02e: mov    edx,0xffffffff
    0x226d033: mov    rdi,rbx
    0x226d036: mov    rsi,rax
    0x226d039: call   r15
    0x226d03c: mov    r15,rax
    0x226d03f: test   r15,r15
    0x226d042: je     226d0e4
    0x226d048: mov    rdi,r12
    0x226d04b: call   1ebac00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::begin()@plt>
    0x226d050: mov    rbx,rax
    0x226d053: mov    rdi,r12
    0x226d056: call   1eee800 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::end()@plt>
    0x226d05b: mov    r12,rax
    0x226d05e: cmp    rbx,r12
    0x226d061: je     226d0d3
    0x226d063: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226d070: mov    rax,QWORD PTR [r15]
    0x226d073: mov    r13,QWORD PTR [rax+0x68]
    0x226d077: mov    rdi,QWORD PTR [rbx]
    0x226d07a: call   1eedb40 <GameCore::Definition::Resource_YieldChange::GetDatabaseRowId() const@plt>
    0x226d07f: mov    esi,0x1
    0x226d084: mov    rdi,r15
    0x226d087: mov    edx,eax
    0x226d089: call   r13
    0x226d08c: mov    rax,QWORD PTR [r15]
    0x226d08f: mov    rdi,r15
    0x226d092: call   QWORD PTR [rax+0x20]
    0x226d095: test   al,al
    0x226d097: je     226d0c1
    0x226d099: mov    rax,QWORD PTR [r15]
    0x226d09c: xor    esi,esi
    0x226d09e: mov    rdi,r15
    0x226d0a1: call   QWORD PTR [rax+0xf8]
    0x226d0a7: mov    rdi,r14
    0x226d0aa: mov    esi,eax
    0x226d0ac: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x226d0b1: test   rax,rax
    0x226d0b4: je     226d0c1
    0x226d0b6: mov    rdi,QWORD PTR [rbx]
    0x226d0b9: mov    rsi,rax
    0x226d0bc: call   1f18f90 <GameCore::Definition::Resource_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_YieldChange*, GameCore::Definition::Yield const*)@plt>
    0x226d0c1: mov    rax,QWORD PTR [r15]
    0x226d0c4: mov    rdi,r15
    0x226d0c7: call   QWORD PTR [rax+0x38]
    0x226d0ca: add    rbx,0x8
    0x226d0ce: cmp    r12,rbx
    0x226d0d1: jne    226d070
    0x226d0d3: mov    rdi,r15
    0x226d0d6: pop    rbx
    0x226d0d7: pop    r12
    0x226d0d9: pop    r13
    0x226d0db: pop    r14
    0x226d0dd: pop    r15
    0x226d0df: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d0e4: pop    rbx
    0x226d0e5: pop    r12
    0x226d0e7: pop    r13
    0x226d0e9: pop    r14
    0x226d0eb: pop    r15
    0x226d0ed: ret
    0x226d0ee: jmp    226d0f2
    0x226d0f0: jmp    226d0f2
    0x226d0f2: mov    rbx,rax
    0x226d0f5: mov    rdi,r15
    0x226d0f8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d0fd: mov    rdi,rbx
    0x226d100: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226d010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RoutePrereqEraReferencePropertyBuilder>
// XP2 pending 0x226d210
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RoutePrereqEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x226d210: push   r15
    0x226d212: push   r14
    0x226d214: push   r13
    0x226d216: push   r12
    0x226d218: push   rbx
    0x226d219: mov    r14,rdx
    0x226d21c: mov    r12,rsi
    0x226d21f: mov    rbx,rdi
    0x226d222: mov    rax,QWORD PTR [rbx]
    0x226d225: mov    r15,QWORD PTR [rax+0x18]
    0x226d229: call   1e7c380 <GameCore::Definition::RoutePrereqEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x226d22e: mov    edx,0xffffffff
    0x226d233: mov    rdi,rbx
    0x226d236: mov    rsi,rax
    0x226d239: call   r15
    0x226d23c: mov    r15,rax
    0x226d23f: test   r15,r15
    0x226d242: je     226d2e4
    0x226d248: mov    rdi,r12
    0x226d24b: call   1f67e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::begin()@plt>
    0x226d250: mov    rbx,rax
    0x226d253: mov    rdi,r12
    0x226d256: call   1e95ca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::end()@plt>
    0x226d25b: mov    r12,rax
    0x226d25e: cmp    rbx,r12
    0x226d261: je     226d2d3
    0x226d263: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226d270: mov    rax,QWORD PTR [r15]
    0x226d273: mov    r13,QWORD PTR [rax+0x68]
    0x226d277: mov    rdi,QWORD PTR [rbx]
    0x226d27a: call   1e2a6c0 <GameCore::Definition::Route::GetDatabaseRowId() const@plt>
    0x226d27f: mov    esi,0x1
    0x226d284: mov    rdi,r15
    0x226d287: mov    edx,eax
    0x226d289: call   r13
    0x226d28c: mov    rax,QWORD PTR [r15]
    0x226d28f: mov    rdi,r15
    0x226d292: call   QWORD PTR [rax+0x20]
    0x226d295: test   al,al
    0x226d297: je     226d2c1
    0x226d299: mov    rax,QWORD PTR [r15]
    0x226d29c: xor    esi,esi
    0x226d29e: mov    rdi,r15
    0x226d2a1: call   QWORD PTR [rax+0xf8]
    0x226d2a7: mov    rdi,r14
    0x226d2aa: mov    esi,eax
    0x226d2ac: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x226d2b1: test   rax,rax
    0x226d2b4: je     226d2c1
    0x226d2b6: mov    rdi,QWORD PTR [rbx]
    0x226d2b9: mov    rsi,rax
    0x226d2bc: call   1eb6220 <GameCore::Definition::RoutePrereqEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route*, GameCore::Definition::Era const*)@plt>
    0x226d2c1: mov    rax,QWORD PTR [r15]
    0x226d2c4: mov    rdi,r15
    0x226d2c7: call   QWORD PTR [rax+0x38]
    0x226d2ca: add    rbx,0x8
    0x226d2ce: cmp    r12,rbx
    0x226d2d1: jne    226d270
    0x226d2d3: mov    rdi,r15
    0x226d2d6: pop    rbx
    0x226d2d7: pop    r12
    0x226d2d9: pop    r13
    0x226d2db: pop    r14
    0x226d2dd: pop    r15
    0x226d2df: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d2e4: pop    rbx
    0x226d2e5: pop    r12
    0x226d2e7: pop    r13
    0x226d2e9: pop    r14
    0x226d2eb: pop    r15
    0x226d2ed: ret
    0x226d2ee: jmp    226d2f2
    0x226d2f0: jmp    226d2f2
    0x226d2f2: mov    rbx,rax
    0x226d2f5: mov    rdi,r15
    0x226d2f8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d2fd: mov    rdi,rbx
    0x226d300: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226d210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ResourceCostResourceReferencePropertyBuilder>
// XP2 pending 0x226d4c0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ResourceCostResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x226d4c0: push   r15
    0x226d4c2: push   r14
    0x226d4c4: push   r13
    0x226d4c6: push   r12
    0x226d4c8: push   rbx
    0x226d4c9: mov    r14,rdx
    0x226d4cc: mov    r12,rsi
    0x226d4cf: mov    rbx,rdi
    0x226d4d2: mov    rax,QWORD PTR [rbx]
    0x226d4d5: mov    r15,QWORD PTR [rax+0x18]
    0x226d4d9: call   1f9afa0 <GameCore::Definition::Route_ResourceCostResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x226d4de: mov    edx,0xffffffff
    0x226d4e3: mov    rdi,rbx
    0x226d4e6: mov    rsi,rax
    0x226d4e9: call   r15
    0x226d4ec: mov    r15,rax
    0x226d4ef: test   r15,r15
    0x226d4f2: je     226d594
    0x226d4f8: mov    rdi,r12
    0x226d4fb: call   1f2ffe0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::begin()@plt>
    0x226d500: mov    rbx,rax
    0x226d503: mov    rdi,r12
    0x226d506: call   1ebe490 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::end()@plt>
    0x226d50b: mov    r12,rax
    0x226d50e: cmp    rbx,r12
    0x226d511: je     226d583
    0x226d513: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226d520: mov    rax,QWORD PTR [r15]
    0x226d523: mov    r13,QWORD PTR [rax+0x68]
    0x226d527: mov    rdi,QWORD PTR [rbx]
    0x226d52a: call   1ed6360 <GameCore::Definition::Route_ResourceCost::GetDatabaseRowId() const@plt>
    0x226d52f: mov    esi,0x1
    0x226d534: mov    rdi,r15
    0x226d537: mov    edx,eax
    0x226d539: call   r13
    0x226d53c: mov    rax,QWORD PTR [r15]
    0x226d53f: mov    rdi,r15
    0x226d542: call   QWORD PTR [rax+0x20]
    0x226d545: test   al,al
    0x226d547: je     226d571
    0x226d549: mov    rax,QWORD PTR [r15]
    0x226d54c: xor    esi,esi
    0x226d54e: mov    rdi,r15
    0x226d551: call   QWORD PTR [rax+0xf8]
    0x226d557: mov    rdi,r14
    0x226d55a: mov    esi,eax
    0x226d55c: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x226d561: test   rax,rax
    0x226d564: je     226d571
    0x226d566: mov    rdi,QWORD PTR [rbx]
    0x226d569: mov    rsi,rax
    0x226d56c: call   1e533f0 <GameCore::Definition::Route_ResourceCostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ResourceCost*, GameCore::Definition::Resource const*)@plt>
    0x226d571: mov    rax,QWORD PTR [r15]
    0x226d574: mov    rdi,r15
    0x226d577: call   QWORD PTR [rax+0x38]
    0x226d57a: add    rbx,0x8
    0x226d57e: cmp    r12,rbx
    0x226d581: jne    226d520
    0x226d583: mov    rdi,r15
    0x226d586: pop    rbx
    0x226d587: pop    r12
    0x226d589: pop    r13
    0x226d58b: pop    r14
    0x226d58d: pop    r15
    0x226d58f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d594: pop    rbx
    0x226d595: pop    r12
    0x226d597: pop    r13
    0x226d599: pop    r14
    0x226d59b: pop    r15
    0x226d59d: ret
    0x226d59e: jmp    226d5a2
    0x226d5a0: jmp    226d5a2
    0x226d5a2: mov    rbx,rax
    0x226d5a5: mov    rdi,r15
    0x226d5a8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d5ad: mov    rdi,rbx
    0x226d5b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226d4c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ResourceCostRouteReferencePropertyBuilder>
// XP2 pending 0x226d5c0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ResourceCostRouteReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & referencedDefinitions) {
    /* XP2 assembly
    0x226d5c0: push   r15
    0x226d5c2: push   r14
    0x226d5c4: push   r13
    0x226d5c6: push   r12
    0x226d5c8: push   rbx
    0x226d5c9: mov    r14,rdx
    0x226d5cc: mov    r12,rsi
    0x226d5cf: mov    rbx,rdi
    0x226d5d2: mov    rax,QWORD PTR [rbx]
    0x226d5d5: mov    r15,QWORD PTR [rax+0x18]
    0x226d5d9: call   1e32ce0 <GameCore::Definition::Route_ResourceCostRouteReferencePropertyBuilder::GetPropertySql()@plt>
    0x226d5de: mov    edx,0xffffffff
    0x226d5e3: mov    rdi,rbx
    0x226d5e6: mov    rsi,rax
    0x226d5e9: call   r15
    0x226d5ec: mov    r15,rax
    0x226d5ef: test   r15,r15
    0x226d5f2: je     226d694
    0x226d5f8: mov    rdi,r12
    0x226d5fb: call   1f2ffe0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::begin()@plt>
    0x226d600: mov    rbx,rax
    0x226d603: mov    rdi,r12
    0x226d606: call   1ebe490 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::end()@plt>
    0x226d60b: mov    r12,rax
    0x226d60e: cmp    rbx,r12
    0x226d611: je     226d683
    0x226d613: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226d620: mov    rax,QWORD PTR [r15]
    0x226d623: mov    r13,QWORD PTR [rax+0x68]
    0x226d627: mov    rdi,QWORD PTR [rbx]
    0x226d62a: call   1ed6360 <GameCore::Definition::Route_ResourceCost::GetDatabaseRowId() const@plt>
    0x226d62f: mov    esi,0x1
    0x226d634: mov    rdi,r15
    0x226d637: mov    edx,eax
    0x226d639: call   r13
    0x226d63c: mov    rax,QWORD PTR [r15]
    0x226d63f: mov    rdi,r15
    0x226d642: call   QWORD PTR [rax+0x20]
    0x226d645: test   al,al
    0x226d647: je     226d671
    0x226d649: mov    rax,QWORD PTR [r15]
    0x226d64c: xor    esi,esi
    0x226d64e: mov    rdi,r15
    0x226d651: call   QWORD PTR [rax+0xf8]
    0x226d657: mov    rdi,r14
    0x226d65a: mov    esi,eax
    0x226d65c: call   1e43d30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::AtRow(int) const@plt>
    0x226d661: test   rax,rax
    0x226d664: je     226d671
    0x226d666: mov    rdi,QWORD PTR [rbx]
    0x226d669: mov    rsi,rax
    0x226d66c: call   1e7ced0 <GameCore::Definition::Route_ResourceCostRouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ResourceCost*, GameCore::Definition::Route const*)@plt>
    0x226d671: mov    rax,QWORD PTR [r15]
    0x226d674: mov    rdi,r15
    0x226d677: call   QWORD PTR [rax+0x38]
    0x226d67a: add    rbx,0x8
    0x226d67e: cmp    r12,rbx
    0x226d681: jne    226d620
    0x226d683: mov    rdi,r15
    0x226d686: pop    rbx
    0x226d687: pop    r12
    0x226d689: pop    r13
    0x226d68b: pop    r14
    0x226d68d: pop    r15
    0x226d68f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d694: pop    rbx
    0x226d695: pop    r12
    0x226d697: pop    r13
    0x226d699: pop    r14
    0x226d69b: pop    r15
    0x226d69d: ret
    0x226d69e: jmp    226d6a2
    0x226d6a0: jmp    226d6a2
    0x226d6a2: mov    rbx,rax
    0x226d6a5: mov    rdi,r15
    0x226d6a8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d6ad: mov    rdi,rbx
    0x226d6b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226d5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder>
// XP2 pending 0x226d730
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & referencedDefinitions) {
    /* XP2 assembly
    0x226d730: push   r15
    0x226d732: push   r14
    0x226d734: push   r13
    0x226d736: push   r12
    0x226d738: push   rbx
    0x226d739: mov    r14,rdx
    0x226d73c: mov    r12,rsi
    0x226d73f: mov    rbx,rdi
    0x226d742: mov    rax,QWORD PTR [rbx]
    0x226d745: mov    r15,QWORD PTR [rax+0x18]
    0x226d749: call   1f8d410 <GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder::GetPropertySql()@plt>
    0x226d74e: mov    edx,0xffffffff
    0x226d753: mov    rdi,rbx
    0x226d756: mov    rsi,rax
    0x226d759: call   r15
    0x226d75c: mov    r15,rax
    0x226d75f: test   r15,r15
    0x226d762: je     226d804
    0x226d768: mov    rdi,r12
    0x226d76b: call   1f83a50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::begin()@plt>
    0x226d770: mov    rbx,rax
    0x226d773: mov    rdi,r12
    0x226d776: call   1f3e690 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::end()@plt>
    0x226d77b: mov    r12,rax
    0x226d77e: cmp    rbx,r12
    0x226d781: je     226d7f3
    0x226d783: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226d790: mov    rax,QWORD PTR [r15]
    0x226d793: mov    r13,QWORD PTR [rax+0x68]
    0x226d797: mov    rdi,QWORD PTR [rbx]
    0x226d79a: call   1f28bc0 <GameCore::Definition::Route_ValidBuildUnit::GetDatabaseRowId() const@plt>
    0x226d79f: mov    esi,0x1
    0x226d7a4: mov    rdi,r15
    0x226d7a7: mov    edx,eax
    0x226d7a9: call   r13
    0x226d7ac: mov    rax,QWORD PTR [r15]
    0x226d7af: mov    rdi,r15
    0x226d7b2: call   QWORD PTR [rax+0x20]
    0x226d7b5: test   al,al
    0x226d7b7: je     226d7e1
    0x226d7b9: mov    rax,QWORD PTR [r15]
    0x226d7bc: xor    esi,esi
    0x226d7be: mov    rdi,r15
    0x226d7c1: call   QWORD PTR [rax+0xf8]
    0x226d7c7: mov    rdi,r14
    0x226d7ca: mov    esi,eax
    0x226d7cc: call   1e43d30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::AtRow(int) const@plt>
    0x226d7d1: test   rax,rax
    0x226d7d4: je     226d7e1
    0x226d7d6: mov    rdi,QWORD PTR [rbx]
    0x226d7d9: mov    rsi,rax
    0x226d7dc: call   1eb14a0 <GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ValidBuildUnit*, GameCore::Definition::Route const*)@plt>
    0x226d7e1: mov    rax,QWORD PTR [r15]
    0x226d7e4: mov    rdi,r15
    0x226d7e7: call   QWORD PTR [rax+0x38]
    0x226d7ea: add    rbx,0x8
    0x226d7ee: cmp    r12,rbx
    0x226d7f1: jne    226d790
    0x226d7f3: mov    rdi,r15
    0x226d7f6: pop    rbx
    0x226d7f7: pop    r12
    0x226d7f9: pop    r13
    0x226d7fb: pop    r14
    0x226d7fd: pop    r15
    0x226d7ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d804: pop    rbx
    0x226d805: pop    r12
    0x226d807: pop    r13
    0x226d809: pop    r14
    0x226d80b: pop    r15
    0x226d80d: ret
    0x226d80e: jmp    226d812
    0x226d810: jmp    226d812
    0x226d812: mov    rbx,rax
    0x226d815: mov    rdi,r15
    0x226d818: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d81d: mov    rdi,rbx
    0x226d820: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226d730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder>
// XP2 pending 0x226d830
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x226d830: push   r15
    0x226d832: push   r14
    0x226d834: push   r13
    0x226d836: push   r12
    0x226d838: push   rbx
    0x226d839: mov    r14,rdx
    0x226d83c: mov    r12,rsi
    0x226d83f: mov    rbx,rdi
    0x226d842: mov    rax,QWORD PTR [rbx]
    0x226d845: mov    r15,QWORD PTR [rax+0x18]
    0x226d849: call   1f186e0 <GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x226d84e: mov    edx,0xffffffff
    0x226d853: mov    rdi,rbx
    0x226d856: mov    rsi,rax
    0x226d859: call   r15
    0x226d85c: mov    r15,rax
    0x226d85f: test   r15,r15
    0x226d862: je     226d904
    0x226d868: mov    rdi,r12
    0x226d86b: call   1f83a50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::begin()@plt>
    0x226d870: mov    rbx,rax
    0x226d873: mov    rdi,r12
    0x226d876: call   1f3e690 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::end()@plt>
    0x226d87b: mov    r12,rax
    0x226d87e: cmp    rbx,r12
    0x226d881: je     226d8f3
    0x226d883: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226d890: mov    rax,QWORD PTR [r15]
    0x226d893: mov    r13,QWORD PTR [rax+0x68]
    0x226d897: mov    rdi,QWORD PTR [rbx]
    0x226d89a: call   1f28bc0 <GameCore::Definition::Route_ValidBuildUnit::GetDatabaseRowId() const@plt>
    0x226d89f: mov    esi,0x1
    0x226d8a4: mov    rdi,r15
    0x226d8a7: mov    edx,eax
    0x226d8a9: call   r13
    0x226d8ac: mov    rax,QWORD PTR [r15]
    0x226d8af: mov    rdi,r15
    0x226d8b2: call   QWORD PTR [rax+0x20]
    0x226d8b5: test   al,al
    0x226d8b7: je     226d8e1
    0x226d8b9: mov    rax,QWORD PTR [r15]
    0x226d8bc: xor    esi,esi
    0x226d8be: mov    rdi,r15
    0x226d8c1: call   QWORD PTR [rax+0xf8]
    0x226d8c7: mov    rdi,r14
    0x226d8ca: mov    esi,eax
    0x226d8cc: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x226d8d1: test   rax,rax
    0x226d8d4: je     226d8e1
    0x226d8d6: mov    rdi,QWORD PTR [rbx]
    0x226d8d9: mov    rsi,rax
    0x226d8dc: call   1e92bd0 <GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ValidBuildUnit*, GameCore::Definition::Unit const*)@plt>
    0x226d8e1: mov    rax,QWORD PTR [r15]
    0x226d8e4: mov    rdi,r15
    0x226d8e7: call   QWORD PTR [rax+0x38]
    0x226d8ea: add    rbx,0x8
    0x226d8ee: cmp    r12,rbx
    0x226d8f1: jne    226d890
    0x226d8f3: mov    rdi,r15
    0x226d8f6: pop    rbx
    0x226d8f7: pop    r12
    0x226d8f9: pop    r13
    0x226d8fb: pop    r14
    0x226d8fd: pop    r15
    0x226d8ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d904: pop    rbx
    0x226d905: pop    r12
    0x226d907: pop    r13
    0x226d909: pop    r14
    0x226d90b: pop    r15
    0x226d90d: ret
    0x226d90e: jmp    226d912
    0x226d910: jmp    226d912
    0x226d912: mov    rbx,rax
    0x226d915: mov    rdi,r15
    0x226d918: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226d91d: mov    rdi,rbx
    0x226d920: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226d830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_XP2PrereqTechReferencePropertyBuilder>
// XP2 pending 0x226d9c0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_XP2PrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x226d9c0: push   r15
    0x226d9c2: push   r14
    0x226d9c4: push   r13
    0x226d9c6: push   r12
    0x226d9c8: push   rbx
    0x226d9c9: mov    r14,rdx
    0x226d9cc: mov    r12,rsi
    0x226d9cf: mov    rbx,rdi
    0x226d9d2: mov    rax,QWORD PTR [rbx]
    0x226d9d5: mov    r15,QWORD PTR [rax+0x18]
    0x226d9d9: call   1e7d9a0 <GameCore::Definition::Route_XP2PrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x226d9de: mov    edx,0xffffffff
    0x226d9e3: mov    rdi,rbx
    0x226d9e6: mov    rsi,rax
    0x226d9e9: call   r15
    0x226d9ec: mov    r15,rax
    0x226d9ef: test   r15,r15
    0x226d9f2: je     226da94
    0x226d9f8: mov    rdi,r12
    0x226d9fb: call   1e9abf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::begin()@plt>
    0x226da00: mov    rbx,rax
    0x226da03: mov    rdi,r12
    0x226da06: call   1e72690 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::end()@plt>
    0x226da0b: mov    r12,rax
    0x226da0e: cmp    rbx,r12
    0x226da11: je     226da83
    0x226da13: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226da20: mov    rax,QWORD PTR [r15]
    0x226da23: mov    r13,QWORD PTR [rax+0x68]
    0x226da27: mov    rdi,QWORD PTR [rbx]
    0x226da2a: call   1e4f600 <GameCore::Definition::Route_XP2::GetDatabaseRowId() const@plt>
    0x226da2f: mov    esi,0x1
    0x226da34: mov    rdi,r15
    0x226da37: mov    edx,eax
    0x226da39: call   r13
    0x226da3c: mov    rax,QWORD PTR [r15]
    0x226da3f: mov    rdi,r15
    0x226da42: call   QWORD PTR [rax+0x20]
    0x226da45: test   al,al
    0x226da47: je     226da71
    0x226da49: mov    rax,QWORD PTR [r15]
    0x226da4c: xor    esi,esi
    0x226da4e: mov    rdi,r15
    0x226da51: call   QWORD PTR [rax+0xf8]
    0x226da57: mov    rdi,r14
    0x226da5a: mov    esi,eax
    0x226da5c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x226da61: test   rax,rax
    0x226da64: je     226da71
    0x226da66: mov    rdi,QWORD PTR [rbx]
    0x226da69: mov    rsi,rax
    0x226da6c: call   1e7ae80 <GameCore::Definition::Route_XP2PrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_XP2*, GameCore::Definition::Technology const*)@plt>
    0x226da71: mov    rax,QWORD PTR [r15]
    0x226da74: mov    rdi,r15
    0x226da77: call   QWORD PTR [rax+0x38]
    0x226da7a: add    rbx,0x8
    0x226da7e: cmp    r12,rbx
    0x226da81: jne    226da20
    0x226da83: mov    rdi,r15
    0x226da86: pop    rbx
    0x226da87: pop    r12
    0x226da89: pop    r13
    0x226da8b: pop    r14
    0x226da8d: pop    r15
    0x226da8f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226da94: pop    rbx
    0x226da95: pop    r12
    0x226da97: pop    r13
    0x226da99: pop    r14
    0x226da9b: pop    r15
    0x226da9d: ret
    0x226da9e: jmp    226daa2
    0x226daa0: jmp    226daa2
    0x226daa2: mov    rbx,rax
    0x226daa5: mov    rdi,r15
    0x226daa8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226daad: mov    rdi,rbx
    0x226dab0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226d9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_XP2RouteReferencePropertyBuilder>
// XP2 pending 0x226dac0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_XP2RouteReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & referencedDefinitions) {
    /* XP2 assembly
    0x226dac0: push   r15
    0x226dac2: push   r14
    0x226dac4: push   r13
    0x226dac6: push   r12
    0x226dac8: push   rbx
    0x226dac9: mov    r14,rdx
    0x226dacc: mov    r12,rsi
    0x226dacf: mov    rbx,rdi
    0x226dad2: mov    rax,QWORD PTR [rbx]
    0x226dad5: mov    r15,QWORD PTR [rax+0x18]
    0x226dad9: call   1e092c0 <GameCore::Definition::Route_XP2RouteReferencePropertyBuilder::GetPropertySql()@plt>
    0x226dade: mov    edx,0xffffffff
    0x226dae3: mov    rdi,rbx
    0x226dae6: mov    rsi,rax
    0x226dae9: call   r15
    0x226daec: mov    r15,rax
    0x226daef: test   r15,r15
    0x226daf2: je     226db94
    0x226daf8: mov    rdi,r12
    0x226dafb: call   1e9abf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::begin()@plt>
    0x226db00: mov    rbx,rax
    0x226db03: mov    rdi,r12
    0x226db06: call   1e72690 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::end()@plt>
    0x226db0b: mov    r12,rax
    0x226db0e: cmp    rbx,r12
    0x226db11: je     226db83
    0x226db13: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226db20: mov    rax,QWORD PTR [r15]
    0x226db23: mov    r13,QWORD PTR [rax+0x68]
    0x226db27: mov    rdi,QWORD PTR [rbx]
    0x226db2a: call   1e4f600 <GameCore::Definition::Route_XP2::GetDatabaseRowId() const@plt>
    0x226db2f: mov    esi,0x1
    0x226db34: mov    rdi,r15
    0x226db37: mov    edx,eax
    0x226db39: call   r13
    0x226db3c: mov    rax,QWORD PTR [r15]
    0x226db3f: mov    rdi,r15
    0x226db42: call   QWORD PTR [rax+0x20]
    0x226db45: test   al,al
    0x226db47: je     226db71
    0x226db49: mov    rax,QWORD PTR [r15]
    0x226db4c: xor    esi,esi
    0x226db4e: mov    rdi,r15
    0x226db51: call   QWORD PTR [rax+0xf8]
    0x226db57: mov    rdi,r14
    0x226db5a: mov    esi,eax
    0x226db5c: call   1e43d30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::AtRow(int) const@plt>
    0x226db61: test   rax,rax
    0x226db64: je     226db71
    0x226db66: mov    rdi,QWORD PTR [rbx]
    0x226db69: mov    rsi,rax
    0x226db6c: call   1ef4110 <GameCore::Definition::Route_XP2RouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_XP2*, GameCore::Definition::Route const*)@plt>
    0x226db71: mov    rax,QWORD PTR [r15]
    0x226db74: mov    rdi,r15
    0x226db77: call   QWORD PTR [rax+0x38]
    0x226db7a: add    rbx,0x8
    0x226db7e: cmp    r12,rbx
    0x226db81: jne    226db20
    0x226db83: mov    rdi,r15
    0x226db86: pop    rbx
    0x226db87: pop    r12
    0x226db89: pop    r13
    0x226db8b: pop    r14
    0x226db8d: pop    r15
    0x226db8f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226db94: pop    rbx
    0x226db95: pop    r12
    0x226db97: pop    r13
    0x226db99: pop    r14
    0x226db9b: pop    r15
    0x226db9d: ret
    0x226db9e: jmp    226dba2
    0x226dba0: jmp    226dba2
    0x226dba2: mov    rbx,rax
    0x226dba5: mov    rdi,r15
    0x226dba8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226dbad: mov    rdi,rbx
    0x226dbb0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226dac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ScoringLineItemCategoryReferencePropertyBuilder>
// XP2 pending 0x226e0e0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ScoringLineItemCategoryReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> & referencedDefinitions) {
    /* XP2 assembly
    0x226e0e0: push   r15
    0x226e0e2: push   r14
    0x226e0e4: push   r13
    0x226e0e6: push   r12
    0x226e0e8: push   rbx
    0x226e0e9: mov    r14,rdx
    0x226e0ec: mov    r12,rsi
    0x226e0ef: mov    rbx,rdi
    0x226e0f2: mov    rax,QWORD PTR [rbx]
    0x226e0f5: mov    r15,QWORD PTR [rax+0x18]
    0x226e0f9: call   1f5a9a0 <GameCore::Definition::ScoringLineItemCategoryReferencePropertyBuilder::GetPropertySql()@plt>
    0x226e0fe: mov    edx,0xffffffff
    0x226e103: mov    rdi,rbx
    0x226e106: mov    rsi,rax
    0x226e109: call   r15
    0x226e10c: mov    r15,rax
    0x226e10f: test   r15,r15
    0x226e112: je     226e1b4
    0x226e118: mov    rdi,r12
    0x226e11b: call   1f68580 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::begin()@plt>
    0x226e120: mov    rbx,rax
    0x226e123: mov    rdi,r12
    0x226e126: call   1e5c2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::end()@plt>
    0x226e12b: mov    r12,rax
    0x226e12e: cmp    rbx,r12
    0x226e131: je     226e1a3
    0x226e133: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226e140: mov    rax,QWORD PTR [r15]
    0x226e143: mov    r13,QWORD PTR [rax+0x68]
    0x226e147: mov    rdi,QWORD PTR [rbx]
    0x226e14a: call   1f756a0 <GameCore::Definition::ScoringLineItem::GetDatabaseRowId() const@plt>
    0x226e14f: mov    esi,0x1
    0x226e154: mov    rdi,r15
    0x226e157: mov    edx,eax
    0x226e159: call   r13
    0x226e15c: mov    rax,QWORD PTR [r15]
    0x226e15f: mov    rdi,r15
    0x226e162: call   QWORD PTR [rax+0x20]
    0x226e165: test   al,al
    0x226e167: je     226e191
    0x226e169: mov    rax,QWORD PTR [r15]
    0x226e16c: xor    esi,esi
    0x226e16e: mov    rdi,r15
    0x226e171: call   QWORD PTR [rax+0xf8]
    0x226e177: mov    rdi,r14
    0x226e17a: mov    esi,eax
    0x226e17c: call   1f124b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::AtRow(int) const@plt>
    0x226e181: test   rax,rax
    0x226e184: je     226e191
    0x226e186: mov    rdi,QWORD PTR [rbx]
    0x226e189: mov    rsi,rax
    0x226e18c: call   1e52820 <GameCore::Definition::ScoringLineItemCategoryReferencePropertyBuilder::AssignProperty(GameCore::Definition::ScoringLineItem*, GameCore::Definition::ScoringCategory const*)@plt>
    0x226e191: mov    rax,QWORD PTR [r15]
    0x226e194: mov    rdi,r15
    0x226e197: call   QWORD PTR [rax+0x38]
    0x226e19a: add    rbx,0x8
    0x226e19e: cmp    r12,rbx
    0x226e1a1: jne    226e140
    0x226e1a3: mov    rdi,r15
    0x226e1a6: pop    rbx
    0x226e1a7: pop    r12
    0x226e1a9: pop    r13
    0x226e1ab: pop    r14
    0x226e1ad: pop    r15
    0x226e1af: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226e1b4: pop    rbx
    0x226e1b5: pop    r12
    0x226e1b7: pop    r13
    0x226e1b9: pop    r14
    0x226e1bb: pop    r15
    0x226e1bd: ret
    0x226e1be: jmp    226e1c2
    0x226e1c0: jmp    226e1c2
    0x226e1c2: mov    rbx,rax
    0x226e1c5: mov    rdi,r15
    0x226e1c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226e1cd: mov    rdi,rbx
    0x226e1d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226e0e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::SecretSocietyGovernorReferencePropertyBuilder>
// XP2 pending 0x226e3c0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::SecretSocietyGovernorReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & referencedDefinitions) {
    /* XP2 assembly
    0x226e3c0: push   r15
    0x226e3c2: push   r14
    0x226e3c4: push   r13
    0x226e3c6: push   r12
    0x226e3c8: push   rbx
    0x226e3c9: mov    r14,rdx
    0x226e3cc: mov    r12,rsi
    0x226e3cf: mov    rbx,rdi
    0x226e3d2: mov    rax,QWORD PTR [rbx]
    0x226e3d5: mov    r15,QWORD PTR [rax+0x18]
    0x226e3d9: call   1f84890 <GameCore::Definition::SecretSocietyGovernorReferencePropertyBuilder::GetPropertySql()@plt>
    0x226e3de: mov    edx,0xffffffff
    0x226e3e3: mov    rdi,rbx
    0x226e3e6: mov    rsi,rax
    0x226e3e9: call   r15
    0x226e3ec: mov    r15,rax
    0x226e3ef: test   r15,r15
    0x226e3f2: je     226e494
    0x226e3f8: mov    rdi,r12
    0x226e3fb: call   1e55fb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::begin()@plt>
    0x226e400: mov    rbx,rax
    0x226e403: mov    rdi,r12
    0x226e406: call   1f14810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::end()@plt>
    0x226e40b: mov    r12,rax
    0x226e40e: cmp    rbx,r12
    0x226e411: je     226e483
    0x226e413: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226e420: mov    rax,QWORD PTR [r15]
    0x226e423: mov    r13,QWORD PTR [rax+0x68]
    0x226e427: mov    rdi,QWORD PTR [rbx]
    0x226e42a: call   1e3dab0 <GameCore::Definition::SecretSociety::GetDatabaseRowId() const@plt>
    0x226e42f: mov    esi,0x1
    0x226e434: mov    rdi,r15
    0x226e437: mov    edx,eax
    0x226e439: call   r13
    0x226e43c: mov    rax,QWORD PTR [r15]
    0x226e43f: mov    rdi,r15
    0x226e442: call   QWORD PTR [rax+0x20]
    0x226e445: test   al,al
    0x226e447: je     226e471
    0x226e449: mov    rax,QWORD PTR [r15]
    0x226e44c: xor    esi,esi
    0x226e44e: mov    rdi,r15
    0x226e451: call   QWORD PTR [rax+0xf8]
    0x226e457: mov    rdi,r14
    0x226e45a: mov    esi,eax
    0x226e45c: call   1e26b10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::AtRow(int) const@plt>
    0x226e461: test   rax,rax
    0x226e464: je     226e471
    0x226e466: mov    rdi,QWORD PTR [rbx]
    0x226e469: mov    rsi,rax
    0x226e46c: call   1eefcc0 <GameCore::Definition::SecretSocietyGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::SecretSociety*, GameCore::Definition::Governor const*)@plt>
    0x226e471: mov    rax,QWORD PTR [r15]
    0x226e474: mov    rdi,r15
    0x226e477: call   QWORD PTR [rax+0x38]
    0x226e47a: add    rbx,0x8
    0x226e47e: cmp    r12,rbx
    0x226e481: jne    226e420
    0x226e483: mov    rdi,r15
    0x226e486: pop    rbx
    0x226e487: pop    r12
    0x226e489: pop    r13
    0x226e48b: pop    r14
    0x226e48d: pop    r15
    0x226e48f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226e494: pop    rbx
    0x226e495: pop    r12
    0x226e497: pop    r13
    0x226e499: pop    r14
    0x226e49b: pop    r15
    0x226e49d: ret
    0x226e49e: jmp    226e4a2
    0x226e4a0: jmp    226e4a2
    0x226e4a2: mov    rbx,rax
    0x226e4a5: mov    rdi,r15
    0x226e4a8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226e4ad: mov    rdi,rbx
    0x226e4b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226e3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasFeatureCivilizationReferencePropertyBuilder>
// XP2 pending 0x226e590
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasFeatureCivilizationReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & referencedDefinitions) {
    /* XP2 assembly
    0x226e590: push   r15
    0x226e592: push   r14
    0x226e594: push   r13
    0x226e596: push   r12
    0x226e598: push   rbx
    0x226e599: mov    r14,rdx
    0x226e59c: mov    r12,rsi
    0x226e59f: mov    rbx,rdi
    0x226e5a2: mov    rax,QWORD PTR [rbx]
    0x226e5a5: mov    r15,QWORD PTR [rax+0x18]
    0x226e5a9: call   1ed0730 <GameCore::Definition::StartBiasFeatureCivilizationReferencePropertyBuilder::GetPropertySql()@plt>
    0x226e5ae: mov    edx,0xffffffff
    0x226e5b3: mov    rdi,rbx
    0x226e5b6: mov    rsi,rax
    0x226e5b9: call   r15
    0x226e5bc: mov    r15,rax
    0x226e5bf: test   r15,r15
    0x226e5c2: je     226e664
    0x226e5c8: mov    rdi,r12
    0x226e5cb: call   1e92910 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::begin()@plt>
    0x226e5d0: mov    rbx,rax
    0x226e5d3: mov    rdi,r12
    0x226e5d6: call   1e6ec00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::end()@plt>
    0x226e5db: mov    r12,rax
    0x226e5de: cmp    rbx,r12
    0x226e5e1: je     226e653
    0x226e5e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226e5f0: mov    rax,QWORD PTR [r15]
    0x226e5f3: mov    r13,QWORD PTR [rax+0x68]
    0x226e5f7: mov    rdi,QWORD PTR [rbx]
    0x226e5fa: call   1f62ab0 <GameCore::Definition::StartBiasFeature::GetDatabaseRowId() const@plt>
    0x226e5ff: mov    esi,0x1
    0x226e604: mov    rdi,r15
    0x226e607: mov    edx,eax
    0x226e609: call   r13
    0x226e60c: mov    rax,QWORD PTR [r15]
    0x226e60f: mov    rdi,r15
    0x226e612: call   QWORD PTR [rax+0x20]
    0x226e615: test   al,al
    0x226e617: je     226e641
    0x226e619: mov    rax,QWORD PTR [r15]
    0x226e61c: xor    esi,esi
    0x226e61e: mov    rdi,r15
    0x226e621: call   QWORD PTR [rax+0xf8]
    0x226e627: mov    rdi,r14
    0x226e62a: mov    esi,eax
    0x226e62c: call   1ecebe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int) const@plt>
    0x226e631: test   rax,rax
    0x226e634: je     226e641
    0x226e636: mov    rdi,QWORD PTR [rbx]
    0x226e639: mov    rsi,rax
    0x226e63c: call   1e824a0 <GameCore::Definition::StartBiasFeatureCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasFeature*, GameCore::Definition::Civilization const*)@plt>
    0x226e641: mov    rax,QWORD PTR [r15]
    0x226e644: mov    rdi,r15
    0x226e647: call   QWORD PTR [rax+0x38]
    0x226e64a: add    rbx,0x8
    0x226e64e: cmp    r12,rbx
    0x226e651: jne    226e5f0
    0x226e653: mov    rdi,r15
    0x226e656: pop    rbx
    0x226e657: pop    r12
    0x226e659: pop    r13
    0x226e65b: pop    r14
    0x226e65d: pop    r15
    0x226e65f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226e664: pop    rbx
    0x226e665: pop    r12
    0x226e667: pop    r13
    0x226e669: pop    r14
    0x226e66b: pop    r15
    0x226e66d: ret
    0x226e66e: jmp    226e672
    0x226e670: jmp    226e672
    0x226e672: mov    rbx,rax
    0x226e675: mov    rdi,r15
    0x226e678: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226e67d: mov    rdi,rbx
    0x226e680: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226e590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasFeatureFeatureReferencePropertyBuilder>
// XP2 pending 0x226e690
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasFeatureFeatureReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & referencedDefinitions) {
    /* XP2 assembly
    0x226e690: push   r15
    0x226e692: push   r14
    0x226e694: push   r13
    0x226e696: push   r12
    0x226e698: push   rbx
    0x226e699: mov    r14,rdx
    0x226e69c: mov    r12,rsi
    0x226e69f: mov    rbx,rdi
    0x226e6a2: mov    rax,QWORD PTR [rbx]
    0x226e6a5: mov    r15,QWORD PTR [rax+0x18]
    0x226e6a9: call   1f25d90 <GameCore::Definition::StartBiasFeatureFeatureReferencePropertyBuilder::GetPropertySql()@plt>
    0x226e6ae: mov    edx,0xffffffff
    0x226e6b3: mov    rdi,rbx
    0x226e6b6: mov    rsi,rax
    0x226e6b9: call   r15
    0x226e6bc: mov    r15,rax
    0x226e6bf: test   r15,r15
    0x226e6c2: je     226e764
    0x226e6c8: mov    rdi,r12
    0x226e6cb: call   1e92910 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::begin()@plt>
    0x226e6d0: mov    rbx,rax
    0x226e6d3: mov    rdi,r12
    0x226e6d6: call   1e6ec00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::end()@plt>
    0x226e6db: mov    r12,rax
    0x226e6de: cmp    rbx,r12
    0x226e6e1: je     226e753
    0x226e6e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226e6f0: mov    rax,QWORD PTR [r15]
    0x226e6f3: mov    r13,QWORD PTR [rax+0x68]
    0x226e6f7: mov    rdi,QWORD PTR [rbx]
    0x226e6fa: call   1f62ab0 <GameCore::Definition::StartBiasFeature::GetDatabaseRowId() const@plt>
    0x226e6ff: mov    esi,0x1
    0x226e704: mov    rdi,r15
    0x226e707: mov    edx,eax
    0x226e709: call   r13
    0x226e70c: mov    rax,QWORD PTR [r15]
    0x226e70f: mov    rdi,r15
    0x226e712: call   QWORD PTR [rax+0x20]
    0x226e715: test   al,al
    0x226e717: je     226e741
    0x226e719: mov    rax,QWORD PTR [r15]
    0x226e71c: xor    esi,esi
    0x226e71e: mov    rdi,r15
    0x226e721: call   QWORD PTR [rax+0xf8]
    0x226e727: mov    rdi,r14
    0x226e72a: mov    esi,eax
    0x226e72c: call   1f50d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int) const@plt>
    0x226e731: test   rax,rax
    0x226e734: je     226e741
    0x226e736: mov    rdi,QWORD PTR [rbx]
    0x226e739: mov    rsi,rax
    0x226e73c: call   1e24ae0 <GameCore::Definition::StartBiasFeatureFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasFeature*, GameCore::Definition::Feature const*)@plt>
    0x226e741: mov    rax,QWORD PTR [r15]
    0x226e744: mov    rdi,r15
    0x226e747: call   QWORD PTR [rax+0x38]
    0x226e74a: add    rbx,0x8
    0x226e74e: cmp    r12,rbx
    0x226e751: jne    226e6f0
    0x226e753: mov    rdi,r15
    0x226e756: pop    rbx
    0x226e757: pop    r12
    0x226e759: pop    r13
    0x226e75b: pop    r14
    0x226e75d: pop    r15
    0x226e75f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226e764: pop    rbx
    0x226e765: pop    r12
    0x226e767: pop    r13
    0x226e769: pop    r14
    0x226e76b: pop    r15
    0x226e76d: ret
    0x226e76e: jmp    226e772
    0x226e770: jmp    226e772
    0x226e772: mov    rbx,rax
    0x226e775: mov    rdi,r15
    0x226e778: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226e77d: mov    rdi,rbx
    0x226e780: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226e690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasResourceCivilizationReferencePropertyBuilder>
// XP2 pending 0x226e810
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasResourceCivilizationReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & referencedDefinitions) {
    /* XP2 assembly
    0x226e810: push   r15
    0x226e812: push   r14
    0x226e814: push   r13
    0x226e816: push   r12
    0x226e818: push   rbx
    0x226e819: mov    r14,rdx
    0x226e81c: mov    r12,rsi
    0x226e81f: mov    rbx,rdi
    0x226e822: mov    rax,QWORD PTR [rbx]
    0x226e825: mov    r15,QWORD PTR [rax+0x18]
    0x226e829: call   1e1ad10 <GameCore::Definition::StartBiasResourceCivilizationReferencePropertyBuilder::GetPropertySql()@plt>
    0x226e82e: mov    edx,0xffffffff
    0x226e833: mov    rdi,rbx
    0x226e836: mov    rsi,rax
    0x226e839: call   r15
    0x226e83c: mov    r15,rax
    0x226e83f: test   r15,r15
    0x226e842: je     226e8e4
    0x226e848: mov    rdi,r12
    0x226e84b: call   1e1cd90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::begin()@plt>
    0x226e850: mov    rbx,rax
    0x226e853: mov    rdi,r12
    0x226e856: call   1e7e3b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::end()@plt>
    0x226e85b: mov    r12,rax
    0x226e85e: cmp    rbx,r12
    0x226e861: je     226e8d3
    0x226e863: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226e870: mov    rax,QWORD PTR [r15]
    0x226e873: mov    r13,QWORD PTR [rax+0x68]
    0x226e877: mov    rdi,QWORD PTR [rbx]
    0x226e87a: call   1e531f0 <GameCore::Definition::StartBiasResource::GetDatabaseRowId() const@plt>
    0x226e87f: mov    esi,0x1
    0x226e884: mov    rdi,r15
    0x226e887: mov    edx,eax
    0x226e889: call   r13
    0x226e88c: mov    rax,QWORD PTR [r15]
    0x226e88f: mov    rdi,r15
    0x226e892: call   QWORD PTR [rax+0x20]
    0x226e895: test   al,al
    0x226e897: je     226e8c1
    0x226e899: mov    rax,QWORD PTR [r15]
    0x226e89c: xor    esi,esi
    0x226e89e: mov    rdi,r15
    0x226e8a1: call   QWORD PTR [rax+0xf8]
    0x226e8a7: mov    rdi,r14
    0x226e8aa: mov    esi,eax
    0x226e8ac: call   1ecebe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int) const@plt>
    0x226e8b1: test   rax,rax
    0x226e8b4: je     226e8c1
    0x226e8b6: mov    rdi,QWORD PTR [rbx]
    0x226e8b9: mov    rsi,rax
    0x226e8bc: call   1e45bc0 <GameCore::Definition::StartBiasResourceCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasResource*, GameCore::Definition::Civilization const*)@plt>
    0x226e8c1: mov    rax,QWORD PTR [r15]
    0x226e8c4: mov    rdi,r15
    0x226e8c7: call   QWORD PTR [rax+0x38]
    0x226e8ca: add    rbx,0x8
    0x226e8ce: cmp    r12,rbx
    0x226e8d1: jne    226e870
    0x226e8d3: mov    rdi,r15
    0x226e8d6: pop    rbx
    0x226e8d7: pop    r12
    0x226e8d9: pop    r13
    0x226e8db: pop    r14
    0x226e8dd: pop    r15
    0x226e8df: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226e8e4: pop    rbx
    0x226e8e5: pop    r12
    0x226e8e7: pop    r13
    0x226e8e9: pop    r14
    0x226e8eb: pop    r15
    0x226e8ed: ret
    0x226e8ee: jmp    226e8f2
    0x226e8f0: jmp    226e8f2
    0x226e8f2: mov    rbx,rax
    0x226e8f5: mov    rdi,r15
    0x226e8f8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226e8fd: mov    rdi,rbx
    0x226e900: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226e810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder>
// XP2 pending 0x226e910
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions) {
    /* XP2 assembly
    0x226e910: push   r15
    0x226e912: push   r14
    0x226e914: push   r13
    0x226e916: push   r12
    0x226e918: push   rbx
    0x226e919: mov    r14,rdx
    0x226e91c: mov    r12,rsi
    0x226e91f: mov    rbx,rdi
    0x226e922: mov    rax,QWORD PTR [rbx]
    0x226e925: mov    r15,QWORD PTR [rax+0x18]
    0x226e929: call   1f39410 <GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder::GetPropertySql()@plt>
    0x226e92e: mov    edx,0xffffffff
    0x226e933: mov    rdi,rbx
    0x226e936: mov    rsi,rax
    0x226e939: call   r15
    0x226e93c: mov    r15,rax
    0x226e93f: test   r15,r15
    0x226e942: je     226e9e4
    0x226e948: mov    rdi,r12
    0x226e94b: call   1e1cd90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::begin()@plt>
    0x226e950: mov    rbx,rax
    0x226e953: mov    rdi,r12
    0x226e956: call   1e7e3b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::end()@plt>
    0x226e95b: mov    r12,rax
    0x226e95e: cmp    rbx,r12
    0x226e961: je     226e9d3
    0x226e963: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226e970: mov    rax,QWORD PTR [r15]
    0x226e973: mov    r13,QWORD PTR [rax+0x68]
    0x226e977: mov    rdi,QWORD PTR [rbx]
    0x226e97a: call   1e531f0 <GameCore::Definition::StartBiasResource::GetDatabaseRowId() const@plt>
    0x226e97f: mov    esi,0x1
    0x226e984: mov    rdi,r15
    0x226e987: mov    edx,eax
    0x226e989: call   r13
    0x226e98c: mov    rax,QWORD PTR [r15]
    0x226e98f: mov    rdi,r15
    0x226e992: call   QWORD PTR [rax+0x20]
    0x226e995: test   al,al
    0x226e997: je     226e9c1
    0x226e999: mov    rax,QWORD PTR [r15]
    0x226e99c: xor    esi,esi
    0x226e99e: mov    rdi,r15
    0x226e9a1: call   QWORD PTR [rax+0xf8]
    0x226e9a7: mov    rdi,r14
    0x226e9aa: mov    esi,eax
    0x226e9ac: call   1e7d010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::AtRow(int) const@plt>
    0x226e9b1: test   rax,rax
    0x226e9b4: je     226e9c1
    0x226e9b6: mov    rdi,QWORD PTR [rbx]
    0x226e9b9: mov    rsi,rax
    0x226e9bc: call   1eee640 <GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasResource*, GameCore::Definition::Resource const*)@plt>
    0x226e9c1: mov    rax,QWORD PTR [r15]
    0x226e9c4: mov    rdi,r15
    0x226e9c7: call   QWORD PTR [rax+0x38]
    0x226e9ca: add    rbx,0x8
    0x226e9ce: cmp    r12,rbx
    0x226e9d1: jne    226e970
    0x226e9d3: mov    rdi,r15
    0x226e9d6: pop    rbx
    0x226e9d7: pop    r12
    0x226e9d9: pop    r13
    0x226e9db: pop    r14
    0x226e9dd: pop    r15
    0x226e9df: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226e9e4: pop    rbx
    0x226e9e5: pop    r12
    0x226e9e7: pop    r13
    0x226e9e9: pop    r14
    0x226e9eb: pop    r15
    0x226e9ed: ret
    0x226e9ee: jmp    226e9f2
    0x226e9f0: jmp    226e9f2
    0x226e9f2: mov    rbx,rax
    0x226e9f5: mov    rdi,r15
    0x226e9f8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226e9fd: mov    rdi,rbx
    0x226ea00: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226e910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasRiverCivilizationReferencePropertyBuilder>
// XP2 pending 0x226ea70
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasRiverCivilizationReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & referencedDefinitions) {
    /* XP2 assembly
    0x226ea70: push   r15
    0x226ea72: push   r14
    0x226ea74: push   r13
    0x226ea76: push   r12
    0x226ea78: push   rbx
    0x226ea79: mov    r14,rdx
    0x226ea7c: mov    r12,rsi
    0x226ea7f: mov    rbx,rdi
    0x226ea82: mov    rax,QWORD PTR [rbx]
    0x226ea85: mov    r15,QWORD PTR [rax+0x18]
    0x226ea89: call   1f97910 <GameCore::Definition::StartBiasRiverCivilizationReferencePropertyBuilder::GetPropertySql()@plt>
    0x226ea8e: mov    edx,0xffffffff
    0x226ea93: mov    rdi,rbx
    0x226ea96: mov    rsi,rax
    0x226ea99: call   r15
    0x226ea9c: mov    r15,rax
    0x226ea9f: test   r15,r15
    0x226eaa2: je     226eb44
    0x226eaa8: mov    rdi,r12
    0x226eaab: call   1f7af40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::begin()@plt>
    0x226eab0: mov    rbx,rax
    0x226eab3: mov    rdi,r12
    0x226eab6: call   1e07f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::end()@plt>
    0x226eabb: mov    r12,rax
    0x226eabe: cmp    rbx,r12
    0x226eac1: je     226eb33
    0x226eac3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226ead0: mov    rax,QWORD PTR [r15]
    0x226ead3: mov    r13,QWORD PTR [rax+0x68]
    0x226ead7: mov    rdi,QWORD PTR [rbx]
    0x226eada: call   1ebf100 <GameCore::Definition::StartBiasRiver::GetDatabaseRowId() const@plt>
    0x226eadf: mov    esi,0x1
    0x226eae4: mov    rdi,r15
    0x226eae7: mov    edx,eax
    0x226eae9: call   r13
    0x226eaec: mov    rax,QWORD PTR [r15]
    0x226eaef: mov    rdi,r15
    0x226eaf2: call   QWORD PTR [rax+0x20]
    0x226eaf5: test   al,al
    0x226eaf7: je     226eb21
    0x226eaf9: mov    rax,QWORD PTR [r15]
    0x226eafc: xor    esi,esi
    0x226eafe: mov    rdi,r15
    0x226eb01: call   QWORD PTR [rax+0xf8]
    0x226eb07: mov    rdi,r14
    0x226eb0a: mov    esi,eax
    0x226eb0c: call   1ecebe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int) const@plt>
    0x226eb11: test   rax,rax
    0x226eb14: je     226eb21
    0x226eb16: mov    rdi,QWORD PTR [rbx]
    0x226eb19: mov    rsi,rax
    0x226eb1c: call   1e9f5d0 <GameCore::Definition::StartBiasRiverCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasRiver*, GameCore::Definition::Civilization const*)@plt>
    0x226eb21: mov    rax,QWORD PTR [r15]
    0x226eb24: mov    rdi,r15
    0x226eb27: call   QWORD PTR [rax+0x38]
    0x226eb2a: add    rbx,0x8
    0x226eb2e: cmp    r12,rbx
    0x226eb31: jne    226ead0
    0x226eb33: mov    rdi,r15
    0x226eb36: pop    rbx
    0x226eb37: pop    r12
    0x226eb39: pop    r13
    0x226eb3b: pop    r14
    0x226eb3d: pop    r15
    0x226eb3f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226eb44: pop    rbx
    0x226eb45: pop    r12
    0x226eb47: pop    r13
    0x226eb49: pop    r14
    0x226eb4b: pop    r15
    0x226eb4d: ret
    0x226eb4e: jmp    226eb52
    0x226eb50: jmp    226eb52
    0x226eb52: mov    rbx,rax
    0x226eb55: mov    rdi,r15
    0x226eb58: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226eb5d: mov    rdi,rbx
    0x226eb60: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226ea70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder>
// XP2 pending 0x226ebf0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & referencedDefinitions) {
    /* XP2 assembly
    0x226ebf0: push   r15
    0x226ebf2: push   r14
    0x226ebf4: push   r13
    0x226ebf6: push   r12
    0x226ebf8: push   rbx
    0x226ebf9: mov    r14,rdx
    0x226ebfc: mov    r12,rsi
    0x226ebff: mov    rbx,rdi
    0x226ec02: mov    rax,QWORD PTR [rbx]
    0x226ec05: mov    r15,QWORD PTR [rax+0x18]
    0x226ec09: call   1e899b0 <GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder::GetPropertySql()@plt>
    0x226ec0e: mov    edx,0xffffffff
    0x226ec13: mov    rdi,rbx
    0x226ec16: mov    rsi,rax
    0x226ec19: call   r15
    0x226ec1c: mov    r15,rax
    0x226ec1f: test   r15,r15
    0x226ec22: je     226ecc4
    0x226ec28: mov    rdi,r12
    0x226ec2b: call   1e43f30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::begin()@plt>
    0x226ec30: mov    rbx,rax
    0x226ec33: mov    rdi,r12
    0x226ec36: call   1e33af0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::end()@plt>
    0x226ec3b: mov    r12,rax
    0x226ec3e: cmp    rbx,r12
    0x226ec41: je     226ecb3
    0x226ec43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226ec50: mov    rax,QWORD PTR [r15]
    0x226ec53: mov    r13,QWORD PTR [rax+0x68]
    0x226ec57: mov    rdi,QWORD PTR [rbx]
    0x226ec5a: call   1f07f90 <GameCore::Definition::StartBiasTerrain::GetDatabaseRowId() const@plt>
    0x226ec5f: mov    esi,0x1
    0x226ec64: mov    rdi,r15
    0x226ec67: mov    edx,eax
    0x226ec69: call   r13
    0x226ec6c: mov    rax,QWORD PTR [r15]
    0x226ec6f: mov    rdi,r15
    0x226ec72: call   QWORD PTR [rax+0x20]
    0x226ec75: test   al,al
    0x226ec77: je     226eca1
    0x226ec79: mov    rax,QWORD PTR [r15]
    0x226ec7c: xor    esi,esi
    0x226ec7e: mov    rdi,r15
    0x226ec81: call   QWORD PTR [rax+0xf8]
    0x226ec87: mov    rdi,r14
    0x226ec8a: mov    esi,eax
    0x226ec8c: call   1ecebe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int) const@plt>
    0x226ec91: test   rax,rax
    0x226ec94: je     226eca1
    0x226ec96: mov    rdi,QWORD PTR [rbx]
    0x226ec99: mov    rsi,rax
    0x226ec9c: call   1f13a70 <GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasTerrain*, GameCore::Definition::Civilization const*)@plt>
    0x226eca1: mov    rax,QWORD PTR [r15]
    0x226eca4: mov    rdi,r15
    0x226eca7: call   QWORD PTR [rax+0x38]
    0x226ecaa: add    rbx,0x8
    0x226ecae: cmp    r12,rbx
    0x226ecb1: jne    226ec50
    0x226ecb3: mov    rdi,r15
    0x226ecb6: pop    rbx
    0x226ecb7: pop    r12
    0x226ecb9: pop    r13
    0x226ecbb: pop    r14
    0x226ecbd: pop    r15
    0x226ecbf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226ecc4: pop    rbx
    0x226ecc5: pop    r12
    0x226ecc7: pop    r13
    0x226ecc9: pop    r14
    0x226eccb: pop    r15
    0x226eccd: ret
    0x226ecce: jmp    226ecd2
    0x226ecd0: jmp    226ecd2
    0x226ecd2: mov    rbx,rax
    0x226ecd5: mov    rdi,r15
    0x226ecd8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226ecdd: mov    rdi,rbx
    0x226ece0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226ebf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasTerrainTerrainReferencePropertyBuilder>
// XP2 pending 0x226ecf0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasTerrainTerrainReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions) {
    /* XP2 assembly
    0x226ecf0: push   r15
    0x226ecf2: push   r14
    0x226ecf4: push   r13
    0x226ecf6: push   r12
    0x226ecf8: push   rbx
    0x226ecf9: mov    r14,rdx
    0x226ecfc: mov    r12,rsi
    0x226ecff: mov    rbx,rdi
    0x226ed02: mov    rax,QWORD PTR [rbx]
    0x226ed05: mov    r15,QWORD PTR [rax+0x18]
    0x226ed09: call   1f9e3e0 <GameCore::Definition::StartBiasTerrainTerrainReferencePropertyBuilder::GetPropertySql()@plt>
    0x226ed0e: mov    edx,0xffffffff
    0x226ed13: mov    rdi,rbx
    0x226ed16: mov    rsi,rax
    0x226ed19: call   r15
    0x226ed1c: mov    r15,rax
    0x226ed1f: test   r15,r15
    0x226ed22: je     226edc4
    0x226ed28: mov    rdi,r12
    0x226ed2b: call   1e43f30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::begin()@plt>
    0x226ed30: mov    rbx,rax
    0x226ed33: mov    rdi,r12
    0x226ed36: call   1e33af0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::end()@plt>
    0x226ed3b: mov    r12,rax
    0x226ed3e: cmp    rbx,r12
    0x226ed41: je     226edb3
    0x226ed43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226ed50: mov    rax,QWORD PTR [r15]
    0x226ed53: mov    r13,QWORD PTR [rax+0x68]
    0x226ed57: mov    rdi,QWORD PTR [rbx]
    0x226ed5a: call   1f07f90 <GameCore::Definition::StartBiasTerrain::GetDatabaseRowId() const@plt>
    0x226ed5f: mov    esi,0x1
    0x226ed64: mov    rdi,r15
    0x226ed67: mov    edx,eax
    0x226ed69: call   r13
    0x226ed6c: mov    rax,QWORD PTR [r15]
    0x226ed6f: mov    rdi,r15
    0x226ed72: call   QWORD PTR [rax+0x20]
    0x226ed75: test   al,al
    0x226ed77: je     226eda1
    0x226ed79: mov    rax,QWORD PTR [r15]
    0x226ed7c: xor    esi,esi
    0x226ed7e: mov    rdi,r15
    0x226ed81: call   QWORD PTR [rax+0xf8]
    0x226ed87: mov    rdi,r14
    0x226ed8a: mov    esi,eax
    0x226ed8c: call   1ea2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int) const@plt>
    0x226ed91: test   rax,rax
    0x226ed94: je     226eda1
    0x226ed96: mov    rdi,QWORD PTR [rbx]
    0x226ed99: mov    rsi,rax
    0x226ed9c: call   1ed7900 <GameCore::Definition::StartBiasTerrainTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasTerrain*, GameCore::Definition::Terrain const*)@plt>
    0x226eda1: mov    rax,QWORD PTR [r15]
    0x226eda4: mov    rdi,r15
    0x226eda7: call   QWORD PTR [rax+0x38]
    0x226edaa: add    rbx,0x8
    0x226edae: cmp    r12,rbx
    0x226edb1: jne    226ed50
    0x226edb3: mov    rdi,r15
    0x226edb6: pop    rbx
    0x226edb7: pop    r12
    0x226edb9: pop    r13
    0x226edbb: pop    r14
    0x226edbd: pop    r15
    0x226edbf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226edc4: pop    rbx
    0x226edc5: pop    r12
    0x226edc7: pop    r13
    0x226edc9: pop    r14
    0x226edcb: pop    r15
    0x226edcd: ret
    0x226edce: jmp    226edd2
    0x226edd0: jmp    226edd2
    0x226edd2: mov    rbx,rax
    0x226edd5: mov    rdi,r15
    0x226edd8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226eddd: mov    rdi,rbx
    0x226ede0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226ecf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartEraEraReferencePropertyBuilder>
// XP2 pending 0x226ef80
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartEraEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x226ef80: push   r15
    0x226ef82: push   r14
    0x226ef84: push   r13
    0x226ef86: push   r12
    0x226ef88: push   rbx
    0x226ef89: mov    r14,rdx
    0x226ef8c: mov    r12,rsi
    0x226ef8f: mov    rbx,rdi
    0x226ef92: mov    rax,QWORD PTR [rbx]
    0x226ef95: mov    r15,QWORD PTR [rax+0x18]
    0x226ef99: call   1eca4f0 <GameCore::Definition::StartEraEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x226ef9e: mov    edx,0xffffffff
    0x226efa3: mov    rdi,rbx
    0x226efa6: mov    rsi,rax
    0x226efa9: call   r15
    0x226efac: mov    r15,rax
    0x226efaf: test   r15,r15
    0x226efb2: je     226f054
    0x226efb8: mov    rdi,r12
    0x226efbb: call   1f59f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::begin()@plt>
    0x226efc0: mov    rbx,rax
    0x226efc3: mov    rdi,r12
    0x226efc6: call   1e69d60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::end()@plt>
    0x226efcb: mov    r12,rax
    0x226efce: cmp    rbx,r12
    0x226efd1: je     226f043
    0x226efd3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226efe0: mov    rax,QWORD PTR [r15]
    0x226efe3: mov    r13,QWORD PTR [rax+0x68]
    0x226efe7: mov    rdi,QWORD PTR [rbx]
    0x226efea: call   1ec6c10 <GameCore::Definition::StartEra::GetDatabaseRowId() const@plt>
    0x226efef: mov    esi,0x1
    0x226eff4: mov    rdi,r15
    0x226eff7: mov    edx,eax
    0x226eff9: call   r13
    0x226effc: mov    rax,QWORD PTR [r15]
    0x226efff: mov    rdi,r15
    0x226f002: call   QWORD PTR [rax+0x20]
    0x226f005: test   al,al
    0x226f007: je     226f031
    0x226f009: mov    rax,QWORD PTR [r15]
    0x226f00c: xor    esi,esi
    0x226f00e: mov    rdi,r15
    0x226f011: call   QWORD PTR [rax+0xf8]
    0x226f017: mov    rdi,r14
    0x226f01a: mov    esi,eax
    0x226f01c: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x226f021: test   rax,rax
    0x226f024: je     226f031
    0x226f026: mov    rdi,QWORD PTR [rbx]
    0x226f029: mov    rsi,rax
    0x226f02c: call   1e831c0 <GameCore::Definition::StartEraEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartEra*, GameCore::Definition::Era const*)@plt>
    0x226f031: mov    rax,QWORD PTR [r15]
    0x226f034: mov    rdi,r15
    0x226f037: call   QWORD PTR [rax+0x38]
    0x226f03a: add    rbx,0x8
    0x226f03e: cmp    r12,rbx
    0x226f041: jne    226efe0
    0x226f043: mov    rdi,r15
    0x226f046: pop    rbx
    0x226f047: pop    r12
    0x226f049: pop    r13
    0x226f04b: pop    r14
    0x226f04d: pop    r15
    0x226f04f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f054: pop    rbx
    0x226f055: pop    r12
    0x226f057: pop    r13
    0x226f059: pop    r14
    0x226f05b: pop    r15
    0x226f05d: ret
    0x226f05e: jmp    226f062
    0x226f060: jmp    226f062
    0x226f062: mov    rbx,rax
    0x226f065: mov    rdi,r15
    0x226f068: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f06d: mov    rdi,rbx
    0x226f070: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226ef80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedCivicCivicReferencePropertyBuilder>
// XP2 pending 0x226f150
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedCivicCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x226f150: push   r15
    0x226f152: push   r14
    0x226f154: push   r13
    0x226f156: push   r12
    0x226f158: push   rbx
    0x226f159: mov    r14,rdx
    0x226f15c: mov    r12,rsi
    0x226f15f: mov    rbx,rdi
    0x226f162: mov    rax,QWORD PTR [rbx]
    0x226f165: mov    r15,QWORD PTR [rax+0x18]
    0x226f169: call   1e2e900 <GameCore::Definition::StartingBoostedCivicCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x226f16e: mov    edx,0xffffffff
    0x226f173: mov    rdi,rbx
    0x226f176: mov    rsi,rax
    0x226f179: call   r15
    0x226f17c: mov    r15,rax
    0x226f17f: test   r15,r15
    0x226f182: je     226f224
    0x226f188: mov    rdi,r12
    0x226f18b: call   1f37c00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::begin()@plt>
    0x226f190: mov    rbx,rax
    0x226f193: mov    rdi,r12
    0x226f196: call   1ebb7b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::end()@plt>
    0x226f19b: mov    r12,rax
    0x226f19e: cmp    rbx,r12
    0x226f1a1: je     226f213
    0x226f1a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226f1b0: mov    rax,QWORD PTR [r15]
    0x226f1b3: mov    r13,QWORD PTR [rax+0x68]
    0x226f1b7: mov    rdi,QWORD PTR [rbx]
    0x226f1ba: call   1ee5f70 <GameCore::Definition::StartingBoostedCivic::GetDatabaseRowId() const@plt>
    0x226f1bf: mov    esi,0x1
    0x226f1c4: mov    rdi,r15
    0x226f1c7: mov    edx,eax
    0x226f1c9: call   r13
    0x226f1cc: mov    rax,QWORD PTR [r15]
    0x226f1cf: mov    rdi,r15
    0x226f1d2: call   QWORD PTR [rax+0x20]
    0x226f1d5: test   al,al
    0x226f1d7: je     226f201
    0x226f1d9: mov    rax,QWORD PTR [r15]
    0x226f1dc: xor    esi,esi
    0x226f1de: mov    rdi,r15
    0x226f1e1: call   QWORD PTR [rax+0xf8]
    0x226f1e7: mov    rdi,r14
    0x226f1ea: mov    esi,eax
    0x226f1ec: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x226f1f1: test   rax,rax
    0x226f1f4: je     226f201
    0x226f1f6: mov    rdi,QWORD PTR [rbx]
    0x226f1f9: mov    rsi,rax
    0x226f1fc: call   1e09120 <GameCore::Definition::StartingBoostedCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedCivic*, GameCore::Definition::Civic const*)@plt>
    0x226f201: mov    rax,QWORD PTR [r15]
    0x226f204: mov    rdi,r15
    0x226f207: call   QWORD PTR [rax+0x38]
    0x226f20a: add    rbx,0x8
    0x226f20e: cmp    r12,rbx
    0x226f211: jne    226f1b0
    0x226f213: mov    rdi,r15
    0x226f216: pop    rbx
    0x226f217: pop    r12
    0x226f219: pop    r13
    0x226f21b: pop    r14
    0x226f21d: pop    r15
    0x226f21f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f224: pop    rbx
    0x226f225: pop    r12
    0x226f227: pop    r13
    0x226f229: pop    r14
    0x226f22b: pop    r15
    0x226f22d: ret
    0x226f22e: jmp    226f232
    0x226f230: jmp    226f232
    0x226f232: mov    rbx,rax
    0x226f235: mov    rdi,r15
    0x226f238: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f23d: mov    rdi,rbx
    0x226f240: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226f150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedCivicEraReferencePropertyBuilder>
// XP2 pending 0x226f250
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedCivicEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x226f250: push   r15
    0x226f252: push   r14
    0x226f254: push   r13
    0x226f256: push   r12
    0x226f258: push   rbx
    0x226f259: mov    r14,rdx
    0x226f25c: mov    r12,rsi
    0x226f25f: mov    rbx,rdi
    0x226f262: mov    rax,QWORD PTR [rbx]
    0x226f265: mov    r15,QWORD PTR [rax+0x18]
    0x226f269: call   1f937d0 <GameCore::Definition::StartingBoostedCivicEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x226f26e: mov    edx,0xffffffff
    0x226f273: mov    rdi,rbx
    0x226f276: mov    rsi,rax
    0x226f279: call   r15
    0x226f27c: mov    r15,rax
    0x226f27f: test   r15,r15
    0x226f282: je     226f324
    0x226f288: mov    rdi,r12
    0x226f28b: call   1f37c00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::begin()@plt>
    0x226f290: mov    rbx,rax
    0x226f293: mov    rdi,r12
    0x226f296: call   1ebb7b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::end()@plt>
    0x226f29b: mov    r12,rax
    0x226f29e: cmp    rbx,r12
    0x226f2a1: je     226f313
    0x226f2a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226f2b0: mov    rax,QWORD PTR [r15]
    0x226f2b3: mov    r13,QWORD PTR [rax+0x68]
    0x226f2b7: mov    rdi,QWORD PTR [rbx]
    0x226f2ba: call   1ee5f70 <GameCore::Definition::StartingBoostedCivic::GetDatabaseRowId() const@plt>
    0x226f2bf: mov    esi,0x1
    0x226f2c4: mov    rdi,r15
    0x226f2c7: mov    edx,eax
    0x226f2c9: call   r13
    0x226f2cc: mov    rax,QWORD PTR [r15]
    0x226f2cf: mov    rdi,r15
    0x226f2d2: call   QWORD PTR [rax+0x20]
    0x226f2d5: test   al,al
    0x226f2d7: je     226f301
    0x226f2d9: mov    rax,QWORD PTR [r15]
    0x226f2dc: xor    esi,esi
    0x226f2de: mov    rdi,r15
    0x226f2e1: call   QWORD PTR [rax+0xf8]
    0x226f2e7: mov    rdi,r14
    0x226f2ea: mov    esi,eax
    0x226f2ec: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x226f2f1: test   rax,rax
    0x226f2f4: je     226f301
    0x226f2f6: mov    rdi,QWORD PTR [rbx]
    0x226f2f9: mov    rsi,rax
    0x226f2fc: call   1ea8330 <GameCore::Definition::StartingBoostedCivicEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedCivic*, GameCore::Definition::Era const*)@plt>
    0x226f301: mov    rax,QWORD PTR [r15]
    0x226f304: mov    rdi,r15
    0x226f307: call   QWORD PTR [rax+0x38]
    0x226f30a: add    rbx,0x8
    0x226f30e: cmp    r12,rbx
    0x226f311: jne    226f2b0
    0x226f313: mov    rdi,r15
    0x226f316: pop    rbx
    0x226f317: pop    r12
    0x226f319: pop    r13
    0x226f31b: pop    r14
    0x226f31d: pop    r15
    0x226f31f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f324: pop    rbx
    0x226f325: pop    r12
    0x226f327: pop    r13
    0x226f329: pop    r14
    0x226f32b: pop    r15
    0x226f32d: ret
    0x226f32e: jmp    226f332
    0x226f330: jmp    226f332
    0x226f332: mov    rbx,rax
    0x226f335: mov    rdi,r15
    0x226f338: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f33d: mov    rdi,rbx
    0x226f340: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226f250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedTechnologyEraReferencePropertyBuilder>
// XP2 pending 0x226f3c0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedTechnologyEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x226f3c0: push   r15
    0x226f3c2: push   r14
    0x226f3c4: push   r13
    0x226f3c6: push   r12
    0x226f3c8: push   rbx
    0x226f3c9: mov    r14,rdx
    0x226f3cc: mov    r12,rsi
    0x226f3cf: mov    rbx,rdi
    0x226f3d2: mov    rax,QWORD PTR [rbx]
    0x226f3d5: mov    r15,QWORD PTR [rax+0x18]
    0x226f3d9: call   1f6c890 <GameCore::Definition::StartingBoostedTechnologyEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x226f3de: mov    edx,0xffffffff
    0x226f3e3: mov    rdi,rbx
    0x226f3e6: mov    rsi,rax
    0x226f3e9: call   r15
    0x226f3ec: mov    r15,rax
    0x226f3ef: test   r15,r15
    0x226f3f2: je     226f494
    0x226f3f8: mov    rdi,r12
    0x226f3fb: call   1e7c180 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::begin()@plt>
    0x226f400: mov    rbx,rax
    0x226f403: mov    rdi,r12
    0x226f406: call   1f798b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::end()@plt>
    0x226f40b: mov    r12,rax
    0x226f40e: cmp    rbx,r12
    0x226f411: je     226f483
    0x226f413: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226f420: mov    rax,QWORD PTR [r15]
    0x226f423: mov    r13,QWORD PTR [rax+0x68]
    0x226f427: mov    rdi,QWORD PTR [rbx]
    0x226f42a: call   1f1efb0 <GameCore::Definition::StartingBoostedTechnology::GetDatabaseRowId() const@plt>
    0x226f42f: mov    esi,0x1
    0x226f434: mov    rdi,r15
    0x226f437: mov    edx,eax
    0x226f439: call   r13
    0x226f43c: mov    rax,QWORD PTR [r15]
    0x226f43f: mov    rdi,r15
    0x226f442: call   QWORD PTR [rax+0x20]
    0x226f445: test   al,al
    0x226f447: je     226f471
    0x226f449: mov    rax,QWORD PTR [r15]
    0x226f44c: xor    esi,esi
    0x226f44e: mov    rdi,r15
    0x226f451: call   QWORD PTR [rax+0xf8]
    0x226f457: mov    rdi,r14
    0x226f45a: mov    esi,eax
    0x226f45c: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x226f461: test   rax,rax
    0x226f464: je     226f471
    0x226f466: mov    rdi,QWORD PTR [rbx]
    0x226f469: mov    rsi,rax
    0x226f46c: call   1e230c0 <GameCore::Definition::StartingBoostedTechnologyEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedTechnology*, GameCore::Definition::Era const*)@plt>
    0x226f471: mov    rax,QWORD PTR [r15]
    0x226f474: mov    rdi,r15
    0x226f477: call   QWORD PTR [rax+0x38]
    0x226f47a: add    rbx,0x8
    0x226f47e: cmp    r12,rbx
    0x226f481: jne    226f420
    0x226f483: mov    rdi,r15
    0x226f486: pop    rbx
    0x226f487: pop    r12
    0x226f489: pop    r13
    0x226f48b: pop    r14
    0x226f48d: pop    r15
    0x226f48f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f494: pop    rbx
    0x226f495: pop    r12
    0x226f497: pop    r13
    0x226f499: pop    r14
    0x226f49b: pop    r15
    0x226f49d: ret
    0x226f49e: jmp    226f4a2
    0x226f4a0: jmp    226f4a2
    0x226f4a2: mov    rbx,rax
    0x226f4a5: mov    rdi,r15
    0x226f4a8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f4ad: mov    rdi,rbx
    0x226f4b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226f3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedTechnologyTechnologyReferencePropertyBuilder>
// XP2 pending 0x226f4c0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedTechnologyTechnologyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x226f4c0: push   r15
    0x226f4c2: push   r14
    0x226f4c4: push   r13
    0x226f4c6: push   r12
    0x226f4c8: push   rbx
    0x226f4c9: mov    r14,rdx
    0x226f4cc: mov    r12,rsi
    0x226f4cf: mov    rbx,rdi
    0x226f4d2: mov    rax,QWORD PTR [rbx]
    0x226f4d5: mov    r15,QWORD PTR [rax+0x18]
    0x226f4d9: call   1f224f0 <GameCore::Definition::StartingBoostedTechnologyTechnologyReferencePropertyBuilder::GetPropertySql()@plt>
    0x226f4de: mov    edx,0xffffffff
    0x226f4e3: mov    rdi,rbx
    0x226f4e6: mov    rsi,rax
    0x226f4e9: call   r15
    0x226f4ec: mov    r15,rax
    0x226f4ef: test   r15,r15
    0x226f4f2: je     226f594
    0x226f4f8: mov    rdi,r12
    0x226f4fb: call   1e7c180 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::begin()@plt>
    0x226f500: mov    rbx,rax
    0x226f503: mov    rdi,r12
    0x226f506: call   1f798b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::end()@plt>
    0x226f50b: mov    r12,rax
    0x226f50e: cmp    rbx,r12
    0x226f511: je     226f583
    0x226f513: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226f520: mov    rax,QWORD PTR [r15]
    0x226f523: mov    r13,QWORD PTR [rax+0x68]
    0x226f527: mov    rdi,QWORD PTR [rbx]
    0x226f52a: call   1f1efb0 <GameCore::Definition::StartingBoostedTechnology::GetDatabaseRowId() const@plt>
    0x226f52f: mov    esi,0x1
    0x226f534: mov    rdi,r15
    0x226f537: mov    edx,eax
    0x226f539: call   r13
    0x226f53c: mov    rax,QWORD PTR [r15]
    0x226f53f: mov    rdi,r15
    0x226f542: call   QWORD PTR [rax+0x20]
    0x226f545: test   al,al
    0x226f547: je     226f571
    0x226f549: mov    rax,QWORD PTR [r15]
    0x226f54c: xor    esi,esi
    0x226f54e: mov    rdi,r15
    0x226f551: call   QWORD PTR [rax+0xf8]
    0x226f557: mov    rdi,r14
    0x226f55a: mov    esi,eax
    0x226f55c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x226f561: test   rax,rax
    0x226f564: je     226f571
    0x226f566: mov    rdi,QWORD PTR [rbx]
    0x226f569: mov    rsi,rax
    0x226f56c: call   1eeb500 <GameCore::Definition::StartingBoostedTechnologyTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedTechnology*, GameCore::Definition::Technology const*)@plt>
    0x226f571: mov    rax,QWORD PTR [r15]
    0x226f574: mov    rdi,r15
    0x226f577: call   QWORD PTR [rax+0x38]
    0x226f57a: add    rbx,0x8
    0x226f57e: cmp    r12,rbx
    0x226f581: jne    226f520
    0x226f583: mov    rdi,r15
    0x226f586: pop    rbx
    0x226f587: pop    r12
    0x226f589: pop    r13
    0x226f58b: pop    r14
    0x226f58d: pop    r15
    0x226f58f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f594: pop    rbx
    0x226f595: pop    r12
    0x226f597: pop    r13
    0x226f599: pop    r14
    0x226f59b: pop    r15
    0x226f59d: ret
    0x226f59e: jmp    226f5a2
    0x226f5a0: jmp    226f5a2
    0x226f5a2: mov    rbx,rax
    0x226f5a5: mov    rdi,r15
    0x226f5a8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f5ad: mov    rdi,rbx
    0x226f5b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226f4c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingBuildingReferencePropertyBuilder>
// XP2 pending 0x226f670
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x226f670: push   r15
    0x226f672: push   r14
    0x226f674: push   r13
    0x226f676: push   r12
    0x226f678: push   rbx
    0x226f679: mov    r14,rdx
    0x226f67c: mov    r12,rsi
    0x226f67f: mov    rbx,rdi
    0x226f682: mov    rax,QWORD PTR [rbx]
    0x226f685: mov    r15,QWORD PTR [rax+0x18]
    0x226f689: call   1e784d0 <GameCore::Definition::StartingBuildingBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x226f68e: mov    edx,0xffffffff
    0x226f693: mov    rdi,rbx
    0x226f696: mov    rsi,rax
    0x226f699: call   r15
    0x226f69c: mov    r15,rax
    0x226f69f: test   r15,r15
    0x226f6a2: je     226f744
    0x226f6a8: mov    rdi,r12
    0x226f6ab: call   1e48020 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::begin()@plt>
    0x226f6b0: mov    rbx,rax
    0x226f6b3: mov    rdi,r12
    0x226f6b6: call   1fabe90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::end()@plt>
    0x226f6bb: mov    r12,rax
    0x226f6be: cmp    rbx,r12
    0x226f6c1: je     226f733
    0x226f6c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226f6d0: mov    rax,QWORD PTR [r15]
    0x226f6d3: mov    r13,QWORD PTR [rax+0x68]
    0x226f6d7: mov    rdi,QWORD PTR [rbx]
    0x226f6da: call   1f6e370 <GameCore::Definition::StartingBuilding::GetDatabaseRowId() const@plt>
    0x226f6df: mov    esi,0x1
    0x226f6e4: mov    rdi,r15
    0x226f6e7: mov    edx,eax
    0x226f6e9: call   r13
    0x226f6ec: mov    rax,QWORD PTR [r15]
    0x226f6ef: mov    rdi,r15
    0x226f6f2: call   QWORD PTR [rax+0x20]
    0x226f6f5: test   al,al
    0x226f6f7: je     226f721
    0x226f6f9: mov    rax,QWORD PTR [r15]
    0x226f6fc: xor    esi,esi
    0x226f6fe: mov    rdi,r15
    0x226f701: call   QWORD PTR [rax+0xf8]
    0x226f707: mov    rdi,r14
    0x226f70a: mov    esi,eax
    0x226f70c: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x226f711: test   rax,rax
    0x226f714: je     226f721
    0x226f716: mov    rdi,QWORD PTR [rbx]
    0x226f719: mov    rsi,rax
    0x226f71c: call   1f45710 <GameCore::Definition::StartingBuildingBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding*, GameCore::Definition::Building const*)@plt>
    0x226f721: mov    rax,QWORD PTR [r15]
    0x226f724: mov    rdi,r15
    0x226f727: call   QWORD PTR [rax+0x38]
    0x226f72a: add    rbx,0x8
    0x226f72e: cmp    r12,rbx
    0x226f731: jne    226f6d0
    0x226f733: mov    rdi,r15
    0x226f736: pop    rbx
    0x226f737: pop    r12
    0x226f739: pop    r13
    0x226f73b: pop    r14
    0x226f73d: pop    r15
    0x226f73f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f744: pop    rbx
    0x226f745: pop    r12
    0x226f747: pop    r13
    0x226f749: pop    r14
    0x226f74b: pop    r15
    0x226f74d: ret
    0x226f74e: jmp    226f752
    0x226f750: jmp    226f752
    0x226f752: mov    rbx,rax
    0x226f755: mov    rdi,r15
    0x226f758: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f75d: mov    rdi,rbx
    0x226f760: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226f670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingDifficultyReferencePropertyBuilder>
// XP2 pending 0x226f770
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingDifficultyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & referencedDefinitions) {
    /* XP2 assembly
    0x226f770: push   r15
    0x226f772: push   r14
    0x226f774: push   r13
    0x226f776: push   r12
    0x226f778: push   rbx
    0x226f779: mov    r14,rdx
    0x226f77c: mov    r12,rsi
    0x226f77f: mov    rbx,rdi
    0x226f782: mov    rax,QWORD PTR [rbx]
    0x226f785: mov    r15,QWORD PTR [rax+0x18]
    0x226f789: call   1e774a0 <GameCore::Definition::StartingBuildingDifficultyReferencePropertyBuilder::GetPropertySql()@plt>
    0x226f78e: mov    edx,0xffffffff
    0x226f793: mov    rdi,rbx
    0x226f796: mov    rsi,rax
    0x226f799: call   r15
    0x226f79c: mov    r15,rax
    0x226f79f: test   r15,r15
    0x226f7a2: je     226f844
    0x226f7a8: mov    rdi,r12
    0x226f7ab: call   1e48020 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::begin()@plt>
    0x226f7b0: mov    rbx,rax
    0x226f7b3: mov    rdi,r12
    0x226f7b6: call   1fabe90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::end()@plt>
    0x226f7bb: mov    r12,rax
    0x226f7be: cmp    rbx,r12
    0x226f7c1: je     226f833
    0x226f7c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226f7d0: mov    rax,QWORD PTR [r15]
    0x226f7d3: mov    r13,QWORD PTR [rax+0x68]
    0x226f7d7: mov    rdi,QWORD PTR [rbx]
    0x226f7da: call   1f6e370 <GameCore::Definition::StartingBuilding::GetDatabaseRowId() const@plt>
    0x226f7df: mov    esi,0x1
    0x226f7e4: mov    rdi,r15
    0x226f7e7: mov    edx,eax
    0x226f7e9: call   r13
    0x226f7ec: mov    rax,QWORD PTR [r15]
    0x226f7ef: mov    rdi,r15
    0x226f7f2: call   QWORD PTR [rax+0x20]
    0x226f7f5: test   al,al
    0x226f7f7: je     226f821
    0x226f7f9: mov    rax,QWORD PTR [r15]
    0x226f7fc: xor    esi,esi
    0x226f7fe: mov    rdi,r15
    0x226f801: call   QWORD PTR [rax+0xf8]
    0x226f807: mov    rdi,r14
    0x226f80a: mov    esi,eax
    0x226f80c: call   1f5ce20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::AtRow(int) const@plt>
    0x226f811: test   rax,rax
    0x226f814: je     226f821
    0x226f816: mov    rdi,QWORD PTR [rbx]
    0x226f819: mov    rsi,rax
    0x226f81c: call   1f59750 <GameCore::Definition::StartingBuildingDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding*, GameCore::Definition::Difficulty const*)@plt>
    0x226f821: mov    rax,QWORD PTR [r15]
    0x226f824: mov    rdi,r15
    0x226f827: call   QWORD PTR [rax+0x38]
    0x226f82a: add    rbx,0x8
    0x226f82e: cmp    r12,rbx
    0x226f831: jne    226f7d0
    0x226f833: mov    rdi,r15
    0x226f836: pop    rbx
    0x226f837: pop    r12
    0x226f839: pop    r13
    0x226f83b: pop    r14
    0x226f83d: pop    r15
    0x226f83f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f844: pop    rbx
    0x226f845: pop    r12
    0x226f847: pop    r13
    0x226f849: pop    r14
    0x226f84b: pop    r15
    0x226f84d: ret
    0x226f84e: jmp    226f852
    0x226f850: jmp    226f852
    0x226f852: mov    rbx,rax
    0x226f855: mov    rdi,r15
    0x226f858: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f85d: mov    rdi,rbx
    0x226f860: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226f770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingDistrictReferencePropertyBuilder>
// XP2 pending 0x226f870
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingDistrictReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & referencedDefinitions) {
    /* XP2 assembly
    0x226f870: push   r15
    0x226f872: push   r14
    0x226f874: push   r13
    0x226f876: push   r12
    0x226f878: push   rbx
    0x226f879: mov    r14,rdx
    0x226f87c: mov    r12,rsi
    0x226f87f: mov    rbx,rdi
    0x226f882: mov    rax,QWORD PTR [rbx]
    0x226f885: mov    r15,QWORD PTR [rax+0x18]
    0x226f889: call   1f4fe30 <GameCore::Definition::StartingBuildingDistrictReferencePropertyBuilder::GetPropertySql()@plt>
    0x226f88e: mov    edx,0xffffffff
    0x226f893: mov    rdi,rbx
    0x226f896: mov    rsi,rax
    0x226f899: call   r15
    0x226f89c: mov    r15,rax
    0x226f89f: test   r15,r15
    0x226f8a2: je     226f944
    0x226f8a8: mov    rdi,r12
    0x226f8ab: call   1e48020 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::begin()@plt>
    0x226f8b0: mov    rbx,rax
    0x226f8b3: mov    rdi,r12
    0x226f8b6: call   1fabe90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::end()@plt>
    0x226f8bb: mov    r12,rax
    0x226f8be: cmp    rbx,r12
    0x226f8c1: je     226f933
    0x226f8c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226f8d0: mov    rax,QWORD PTR [r15]
    0x226f8d3: mov    r13,QWORD PTR [rax+0x68]
    0x226f8d7: mov    rdi,QWORD PTR [rbx]
    0x226f8da: call   1f6e370 <GameCore::Definition::StartingBuilding::GetDatabaseRowId() const@plt>
    0x226f8df: mov    esi,0x1
    0x226f8e4: mov    rdi,r15
    0x226f8e7: mov    edx,eax
    0x226f8e9: call   r13
    0x226f8ec: mov    rax,QWORD PTR [r15]
    0x226f8ef: mov    rdi,r15
    0x226f8f2: call   QWORD PTR [rax+0x20]
    0x226f8f5: test   al,al
    0x226f8f7: je     226f921
    0x226f8f9: mov    rax,QWORD PTR [r15]
    0x226f8fc: xor    esi,esi
    0x226f8fe: mov    rdi,r15
    0x226f901: call   QWORD PTR [rax+0xf8]
    0x226f907: mov    rdi,r14
    0x226f90a: mov    esi,eax
    0x226f90c: call   1e6a340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::AtRow(int) const@plt>
    0x226f911: test   rax,rax
    0x226f914: je     226f921
    0x226f916: mov    rdi,QWORD PTR [rbx]
    0x226f919: mov    rsi,rax
    0x226f91c: call   1f8e700 <GameCore::Definition::StartingBuildingDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding*, GameCore::Definition::District const*)@plt>
    0x226f921: mov    rax,QWORD PTR [r15]
    0x226f924: mov    rdi,r15
    0x226f927: call   QWORD PTR [rax+0x38]
    0x226f92a: add    rbx,0x8
    0x226f92e: cmp    r12,rbx
    0x226f931: jne    226f8d0
    0x226f933: mov    rdi,r15
    0x226f936: pop    rbx
    0x226f937: pop    r12
    0x226f939: pop    r13
    0x226f93b: pop    r14
    0x226f93d: pop    r15
    0x226f93f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f944: pop    rbx
    0x226f945: pop    r12
    0x226f947: pop    r13
    0x226f949: pop    r14
    0x226f94b: pop    r15
    0x226f94d: ret
    0x226f94e: jmp    226f952
    0x226f950: jmp    226f952
    0x226f952: mov    rbx,rax
    0x226f955: mov    rdi,r15
    0x226f958: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226f95d: mov    rdi,rbx
    0x226f960: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226f870";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingEraReferencePropertyBuilder>
// XP2 pending 0x226f970
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x226f970: push   r15
    0x226f972: push   r14
    0x226f974: push   r13
    0x226f976: push   r12
    0x226f978: push   rbx
    0x226f979: mov    r14,rdx
    0x226f97c: mov    r12,rsi
    0x226f97f: mov    rbx,rdi
    0x226f982: mov    rax,QWORD PTR [rbx]
    0x226f985: mov    r15,QWORD PTR [rax+0x18]
    0x226f989: call   1e6fd70 <GameCore::Definition::StartingBuildingEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x226f98e: mov    edx,0xffffffff
    0x226f993: mov    rdi,rbx
    0x226f996: mov    rsi,rax
    0x226f999: call   r15
    0x226f99c: mov    r15,rax
    0x226f99f: test   r15,r15
    0x226f9a2: je     226fa44
    0x226f9a8: mov    rdi,r12
    0x226f9ab: call   1e48020 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::begin()@plt>
    0x226f9b0: mov    rbx,rax
    0x226f9b3: mov    rdi,r12
    0x226f9b6: call   1fabe90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::end()@plt>
    0x226f9bb: mov    r12,rax
    0x226f9be: cmp    rbx,r12
    0x226f9c1: je     226fa33
    0x226f9c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226f9d0: mov    rax,QWORD PTR [r15]
    0x226f9d3: mov    r13,QWORD PTR [rax+0x68]
    0x226f9d7: mov    rdi,QWORD PTR [rbx]
    0x226f9da: call   1f6e370 <GameCore::Definition::StartingBuilding::GetDatabaseRowId() const@plt>
    0x226f9df: mov    esi,0x1
    0x226f9e4: mov    rdi,r15
    0x226f9e7: mov    edx,eax
    0x226f9e9: call   r13
    0x226f9ec: mov    rax,QWORD PTR [r15]
    0x226f9ef: mov    rdi,r15
    0x226f9f2: call   QWORD PTR [rax+0x20]
    0x226f9f5: test   al,al
    0x226f9f7: je     226fa21
    0x226f9f9: mov    rax,QWORD PTR [r15]
    0x226f9fc: xor    esi,esi
    0x226f9fe: mov    rdi,r15
    0x226fa01: call   QWORD PTR [rax+0xf8]
    0x226fa07: mov    rdi,r14
    0x226fa0a: mov    esi,eax
    0x226fa0c: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x226fa11: test   rax,rax
    0x226fa14: je     226fa21
    0x226fa16: mov    rdi,QWORD PTR [rbx]
    0x226fa19: mov    rsi,rax
    0x226fa1c: call   1ebdb90 <GameCore::Definition::StartingBuildingEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding*, GameCore::Definition::Era const*)@plt>
    0x226fa21: mov    rax,QWORD PTR [r15]
    0x226fa24: mov    rdi,r15
    0x226fa27: call   QWORD PTR [rax+0x38]
    0x226fa2a: add    rbx,0x8
    0x226fa2e: cmp    r12,rbx
    0x226fa31: jne    226f9d0
    0x226fa33: mov    rdi,r15
    0x226fa36: pop    rbx
    0x226fa37: pop    r12
    0x226fa39: pop    r13
    0x226fa3b: pop    r14
    0x226fa3d: pop    r15
    0x226fa3f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226fa44: pop    rbx
    0x226fa45: pop    r12
    0x226fa47: pop    r13
    0x226fa49: pop    r14
    0x226fa4b: pop    r15
    0x226fa4d: ret
    0x226fa4e: jmp    226fa52
    0x226fa50: jmp    226fa52
    0x226fa52: mov    rbx,rax
    0x226fa55: mov    rdi,r15
    0x226fa58: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226fa5d: mov    rdi,rbx
    0x226fa60: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226f970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingCivicCivicReferencePropertyBuilder>
// XP2 pending 0x226fae0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingCivicCivicReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & referencedDefinitions) {
    /* XP2 assembly
    0x226fae0: push   r15
    0x226fae2: push   r14
    0x226fae4: push   r13
    0x226fae6: push   r12
    0x226fae8: push   rbx
    0x226fae9: mov    r14,rdx
    0x226faec: mov    r12,rsi
    0x226faef: mov    rbx,rdi
    0x226faf2: mov    rax,QWORD PTR [rbx]
    0x226faf5: mov    r15,QWORD PTR [rax+0x18]
    0x226faf9: call   1f6a1a0 <GameCore::Definition::StartingCivicCivicReferencePropertyBuilder::GetPropertySql()@plt>
    0x226fafe: mov    edx,0xffffffff
    0x226fb03: mov    rdi,rbx
    0x226fb06: mov    rsi,rax
    0x226fb09: call   r15
    0x226fb0c: mov    r15,rax
    0x226fb0f: test   r15,r15
    0x226fb12: je     226fbb4
    0x226fb18: mov    rdi,r12
    0x226fb1b: call   1f5d9c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::begin()@plt>
    0x226fb20: mov    rbx,rax
    0x226fb23: mov    rdi,r12
    0x226fb26: call   1f18bb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::end()@plt>
    0x226fb2b: mov    r12,rax
    0x226fb2e: cmp    rbx,r12
    0x226fb31: je     226fba3
    0x226fb33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226fb40: mov    rax,QWORD PTR [r15]
    0x226fb43: mov    r13,QWORD PTR [rax+0x68]
    0x226fb47: mov    rdi,QWORD PTR [rbx]
    0x226fb4a: call   1e25430 <GameCore::Definition::StartingCivic::GetDatabaseRowId() const@plt>
    0x226fb4f: mov    esi,0x1
    0x226fb54: mov    rdi,r15
    0x226fb57: mov    edx,eax
    0x226fb59: call   r13
    0x226fb5c: mov    rax,QWORD PTR [r15]
    0x226fb5f: mov    rdi,r15
    0x226fb62: call   QWORD PTR [rax+0x20]
    0x226fb65: test   al,al
    0x226fb67: je     226fb91
    0x226fb69: mov    rax,QWORD PTR [r15]
    0x226fb6c: xor    esi,esi
    0x226fb6e: mov    rdi,r15
    0x226fb71: call   QWORD PTR [rax+0xf8]
    0x226fb77: mov    rdi,r14
    0x226fb7a: mov    esi,eax
    0x226fb7c: call   1f86a90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::AtRow(int) const@plt>
    0x226fb81: test   rax,rax
    0x226fb84: je     226fb91
    0x226fb86: mov    rdi,QWORD PTR [rbx]
    0x226fb89: mov    rsi,rax
    0x226fb8c: call   1f468a0 <GameCore::Definition::StartingCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingCivic*, GameCore::Definition::Civic const*)@plt>
    0x226fb91: mov    rax,QWORD PTR [r15]
    0x226fb94: mov    rdi,r15
    0x226fb97: call   QWORD PTR [rax+0x38]
    0x226fb9a: add    rbx,0x8
    0x226fb9e: cmp    r12,rbx
    0x226fba1: jne    226fb40
    0x226fba3: mov    rdi,r15
    0x226fba6: pop    rbx
    0x226fba7: pop    r12
    0x226fba9: pop    r13
    0x226fbab: pop    r14
    0x226fbad: pop    r15
    0x226fbaf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226fbb4: pop    rbx
    0x226fbb5: pop    r12
    0x226fbb7: pop    r13
    0x226fbb9: pop    r14
    0x226fbbb: pop    r15
    0x226fbbd: ret
    0x226fbbe: jmp    226fbc2
    0x226fbc0: jmp    226fbc2
    0x226fbc2: mov    rbx,rax
    0x226fbc5: mov    rdi,r15
    0x226fbc8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226fbcd: mov    rdi,rbx
    0x226fbd0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226fae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingCivicEraReferencePropertyBuilder>
// XP2 pending 0x226fbe0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingCivicEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x226fbe0: push   r15
    0x226fbe2: push   r14
    0x226fbe4: push   r13
    0x226fbe6: push   r12
    0x226fbe8: push   rbx
    0x226fbe9: mov    r14,rdx
    0x226fbec: mov    r12,rsi
    0x226fbef: mov    rbx,rdi
    0x226fbf2: mov    rax,QWORD PTR [rbx]
    0x226fbf5: mov    r15,QWORD PTR [rax+0x18]
    0x226fbf9: call   1f45a50 <GameCore::Definition::StartingCivicEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x226fbfe: mov    edx,0xffffffff
    0x226fc03: mov    rdi,rbx
    0x226fc06: mov    rsi,rax
    0x226fc09: call   r15
    0x226fc0c: mov    r15,rax
    0x226fc0f: test   r15,r15
    0x226fc12: je     226fcb4
    0x226fc18: mov    rdi,r12
    0x226fc1b: call   1f5d9c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::begin()@plt>
    0x226fc20: mov    rbx,rax
    0x226fc23: mov    rdi,r12
    0x226fc26: call   1f18bb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::end()@plt>
    0x226fc2b: mov    r12,rax
    0x226fc2e: cmp    rbx,r12
    0x226fc31: je     226fca3
    0x226fc33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226fc40: mov    rax,QWORD PTR [r15]
    0x226fc43: mov    r13,QWORD PTR [rax+0x68]
    0x226fc47: mov    rdi,QWORD PTR [rbx]
    0x226fc4a: call   1e25430 <GameCore::Definition::StartingCivic::GetDatabaseRowId() const@plt>
    0x226fc4f: mov    esi,0x1
    0x226fc54: mov    rdi,r15
    0x226fc57: mov    edx,eax
    0x226fc59: call   r13
    0x226fc5c: mov    rax,QWORD PTR [r15]
    0x226fc5f: mov    rdi,r15
    0x226fc62: call   QWORD PTR [rax+0x20]
    0x226fc65: test   al,al
    0x226fc67: je     226fc91
    0x226fc69: mov    rax,QWORD PTR [r15]
    0x226fc6c: xor    esi,esi
    0x226fc6e: mov    rdi,r15
    0x226fc71: call   QWORD PTR [rax+0xf8]
    0x226fc77: mov    rdi,r14
    0x226fc7a: mov    esi,eax
    0x226fc7c: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x226fc81: test   rax,rax
    0x226fc84: je     226fc91
    0x226fc86: mov    rdi,QWORD PTR [rbx]
    0x226fc89: mov    rsi,rax
    0x226fc8c: call   1ed3240 <GameCore::Definition::StartingCivicEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingCivic*, GameCore::Definition::Era const*)@plt>
    0x226fc91: mov    rax,QWORD PTR [r15]
    0x226fc94: mov    rdi,r15
    0x226fc97: call   QWORD PTR [rax+0x38]
    0x226fc9a: add    rbx,0x8
    0x226fc9e: cmp    r12,rbx
    0x226fca1: jne    226fc40
    0x226fca3: mov    rdi,r15
    0x226fca6: pop    rbx
    0x226fca7: pop    r12
    0x226fca9: pop    r13
    0x226fcab: pop    r14
    0x226fcad: pop    r15
    0x226fcaf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226fcb4: pop    rbx
    0x226fcb5: pop    r12
    0x226fcb7: pop    r13
    0x226fcb9: pop    r14
    0x226fcbb: pop    r15
    0x226fcbd: ret
    0x226fcbe: jmp    226fcc2
    0x226fcc0: jmp    226fcc2
    0x226fcc2: mov    rbx,rax
    0x226fcc5: mov    rdi,r15
    0x226fcc8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226fccd: mov    rdi,rbx
    0x226fcd0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226fbe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder>
// XP2 pending 0x226fd60
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x226fd60: push   r15
    0x226fd62: push   r14
    0x226fd64: push   r13
    0x226fd66: push   r12
    0x226fd68: push   rbx
    0x226fd69: mov    r14,rdx
    0x226fd6c: mov    r12,rsi
    0x226fd6f: mov    rbx,rdi
    0x226fd72: mov    rax,QWORD PTR [rbx]
    0x226fd75: mov    r15,QWORD PTR [rax+0x18]
    0x226fd79: call   1f63c30 <GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x226fd7e: mov    edx,0xffffffff
    0x226fd83: mov    rdi,rbx
    0x226fd86: mov    rsi,rax
    0x226fd89: call   r15
    0x226fd8c: mov    r15,rax
    0x226fd8f: test   r15,r15
    0x226fd92: je     226fe34
    0x226fd98: mov    rdi,r12
    0x226fd9b: call   1f00ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::begin()@plt>
    0x226fda0: mov    rbx,rax
    0x226fda3: mov    rdi,r12
    0x226fda6: call   1f0d4b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::end()@plt>
    0x226fdab: mov    r12,rax
    0x226fdae: cmp    rbx,r12
    0x226fdb1: je     226fe23
    0x226fdb3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226fdc0: mov    rax,QWORD PTR [r15]
    0x226fdc3: mov    r13,QWORD PTR [rax+0x68]
    0x226fdc7: mov    rdi,QWORD PTR [rbx]
    0x226fdca: call   1e6d5c0 <GameCore::Definition::StartingGovernment::GetDatabaseRowId() const@plt>
    0x226fdcf: mov    esi,0x1
    0x226fdd4: mov    rdi,r15
    0x226fdd7: mov    edx,eax
    0x226fdd9: call   r13
    0x226fddc: mov    rax,QWORD PTR [r15]
    0x226fddf: mov    rdi,r15
    0x226fde2: call   QWORD PTR [rax+0x20]
    0x226fde5: test   al,al
    0x226fde7: je     226fe11
    0x226fde9: mov    rax,QWORD PTR [r15]
    0x226fdec: xor    esi,esi
    0x226fdee: mov    rdi,r15
    0x226fdf1: call   QWORD PTR [rax+0xf8]
    0x226fdf7: mov    rdi,r14
    0x226fdfa: mov    esi,eax
    0x226fdfc: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x226fe01: test   rax,rax
    0x226fe04: je     226fe11
    0x226fe06: mov    rdi,QWORD PTR [rbx]
    0x226fe09: mov    rsi,rax
    0x226fe0c: call   1e0a020 <GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingGovernment*, GameCore::Definition::Era const*)@plt>
    0x226fe11: mov    rax,QWORD PTR [r15]
    0x226fe14: mov    rdi,r15
    0x226fe17: call   QWORD PTR [rax+0x38]
    0x226fe1a: add    rbx,0x8
    0x226fe1e: cmp    r12,rbx
    0x226fe21: jne    226fdc0
    0x226fe23: mov    rdi,r15
    0x226fe26: pop    rbx
    0x226fe27: pop    r12
    0x226fe29: pop    r13
    0x226fe2b: pop    r14
    0x226fe2d: pop    r15
    0x226fe2f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226fe34: pop    rbx
    0x226fe35: pop    r12
    0x226fe37: pop    r13
    0x226fe39: pop    r14
    0x226fe3b: pop    r15
    0x226fe3d: ret
    0x226fe3e: jmp    226fe42
    0x226fe40: jmp    226fe42
    0x226fe42: mov    rbx,rax
    0x226fe45: mov    rdi,r15
    0x226fe48: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226fe4d: mov    rdi,rbx
    0x226fe50: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226fd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingGovernmentGovernmentReferencePropertyBuilder>
// XP2 pending 0x226fe60
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingGovernmentGovernmentReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & referencedDefinitions) {
    /* XP2 assembly
    0x226fe60: push   r15
    0x226fe62: push   r14
    0x226fe64: push   r13
    0x226fe66: push   r12
    0x226fe68: push   rbx
    0x226fe69: mov    r14,rdx
    0x226fe6c: mov    r12,rsi
    0x226fe6f: mov    rbx,rdi
    0x226fe72: mov    rax,QWORD PTR [rbx]
    0x226fe75: mov    r15,QWORD PTR [rax+0x18]
    0x226fe79: call   1e7a750 <GameCore::Definition::StartingGovernmentGovernmentReferencePropertyBuilder::GetPropertySql()@plt>
    0x226fe7e: mov    edx,0xffffffff
    0x226fe83: mov    rdi,rbx
    0x226fe86: mov    rsi,rax
    0x226fe89: call   r15
    0x226fe8c: mov    r15,rax
    0x226fe8f: test   r15,r15
    0x226fe92: je     226ff34
    0x226fe98: mov    rdi,r12
    0x226fe9b: call   1f00ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::begin()@plt>
    0x226fea0: mov    rbx,rax
    0x226fea3: mov    rdi,r12
    0x226fea6: call   1f0d4b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::end()@plt>
    0x226feab: mov    r12,rax
    0x226feae: cmp    rbx,r12
    0x226feb1: je     226ff23
    0x226feb3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x226fec0: mov    rax,QWORD PTR [r15]
    0x226fec3: mov    r13,QWORD PTR [rax+0x68]
    0x226fec7: mov    rdi,QWORD PTR [rbx]
    0x226feca: call   1e6d5c0 <GameCore::Definition::StartingGovernment::GetDatabaseRowId() const@plt>
    0x226fecf: mov    esi,0x1
    0x226fed4: mov    rdi,r15
    0x226fed7: mov    edx,eax
    0x226fed9: call   r13
    0x226fedc: mov    rax,QWORD PTR [r15]
    0x226fedf: mov    rdi,r15
    0x226fee2: call   QWORD PTR [rax+0x20]
    0x226fee5: test   al,al
    0x226fee7: je     226ff11
    0x226fee9: mov    rax,QWORD PTR [r15]
    0x226feec: xor    esi,esi
    0x226feee: mov    rdi,r15
    0x226fef1: call   QWORD PTR [rax+0xf8]
    0x226fef7: mov    rdi,r14
    0x226fefa: mov    esi,eax
    0x226fefc: call   1e12d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::AtRow(int) const@plt>
    0x226ff01: test   rax,rax
    0x226ff04: je     226ff11
    0x226ff06: mov    rdi,QWORD PTR [rbx]
    0x226ff09: mov    rsi,rax
    0x226ff0c: call   1fb8120 <GameCore::Definition::StartingGovernmentGovernmentReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingGovernment*, GameCore::Definition::Government const*)@plt>
    0x226ff11: mov    rax,QWORD PTR [r15]
    0x226ff14: mov    rdi,r15
    0x226ff17: call   QWORD PTR [rax+0x38]
    0x226ff1a: add    rbx,0x8
    0x226ff1e: cmp    r12,rbx
    0x226ff21: jne    226fec0
    0x226ff23: mov    rdi,r15
    0x226ff26: pop    rbx
    0x226ff27: pop    r12
    0x226ff29: pop    r13
    0x226ff2b: pop    r14
    0x226ff2d: pop    r15
    0x226ff2f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226ff34: pop    rbx
    0x226ff35: pop    r12
    0x226ff37: pop    r13
    0x226ff39: pop    r14
    0x226ff3b: pop    r15
    0x226ff3d: ret
    0x226ff3e: jmp    226ff42
    0x226ff40: jmp    226ff42
    0x226ff42: mov    rbx,rax
    0x226ff45: mov    rdi,r15
    0x226ff48: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x226ff4d: mov    rdi,rbx
    0x226ff50: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226fe60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StrategyConditionStrategyReferencePropertyBuilder>
// XP2 pending 0x2270560
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StrategyConditionStrategyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & referencedDefinitions) {
    /* XP2 assembly
    0x2270560: push   r15
    0x2270562: push   r14
    0x2270564: push   r13
    0x2270566: push   r12
    0x2270568: push   rbx
    0x2270569: mov    r14,rdx
    0x227056c: mov    r12,rsi
    0x227056f: mov    rbx,rdi
    0x2270572: mov    rax,QWORD PTR [rbx]
    0x2270575: mov    r15,QWORD PTR [rax+0x18]
    0x2270579: call   1f18010 <GameCore::Definition::StrategyConditionStrategyReferencePropertyBuilder::GetPropertySql()@plt>
    0x227057e: mov    edx,0xffffffff
    0x2270583: mov    rdi,rbx
    0x2270586: mov    rsi,rax
    0x2270589: call   r15
    0x227058c: mov    r15,rax
    0x227058f: test   r15,r15
    0x2270592: je     2270634
    0x2270598: mov    rdi,r12
    0x227059b: call   1f6fb50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::begin()@plt>
    0x22705a0: mov    rbx,rax
    0x22705a3: mov    rdi,r12
    0x22705a6: call   1f304a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::end()@plt>
    0x22705ab: mov    r12,rax
    0x22705ae: cmp    rbx,r12
    0x22705b1: je     2270623
    0x22705b3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22705c0: mov    rax,QWORD PTR [r15]
    0x22705c3: mov    r13,QWORD PTR [rax+0x68]
    0x22705c7: mov    rdi,QWORD PTR [rbx]
    0x22705ca: call   1ed7410 <GameCore::Definition::StrategyCondition::GetDatabaseRowId() const@plt>
    0x22705cf: mov    esi,0x1
    0x22705d4: mov    rdi,r15
    0x22705d7: mov    edx,eax
    0x22705d9: call   r13
    0x22705dc: mov    rax,QWORD PTR [r15]
    0x22705df: mov    rdi,r15
    0x22705e2: call   QWORD PTR [rax+0x20]
    0x22705e5: test   al,al
    0x22705e7: je     2270611
    0x22705e9: mov    rax,QWORD PTR [r15]
    0x22705ec: xor    esi,esi
    0x22705ee: mov    rdi,r15
    0x22705f1: call   QWORD PTR [rax+0xf8]
    0x22705f7: mov    rdi,r14
    0x22705fa: mov    esi,eax
    0x22705fc: call   1e26f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::AtRow(int) const@plt>
    0x2270601: test   rax,rax
    0x2270604: je     2270611
    0x2270606: mov    rdi,QWORD PTR [rbx]
    0x2270609: mov    rsi,rax
    0x227060c: call   1f78000 <GameCore::Definition::StrategyConditionStrategyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StrategyCondition*, GameCore::Definition::Strategy const*)@plt>
    0x2270611: mov    rax,QWORD PTR [r15]
    0x2270614: mov    rdi,r15
    0x2270617: call   QWORD PTR [rax+0x38]
    0x227061a: add    rbx,0x8
    0x227061e: cmp    r12,rbx
    0x2270621: jne    22705c0
    0x2270623: mov    rdi,r15
    0x2270626: pop    rbx
    0x2270627: pop    r12
    0x2270629: pop    r13
    0x227062b: pop    r14
    0x227062d: pop    r15
    0x227062f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270634: pop    rbx
    0x2270635: pop    r12
    0x2270637: pop    r13
    0x2270639: pop    r14
    0x227063b: pop    r15
    0x227063d: ret
    0x227063e: jmp    2270642
    0x2270640: jmp    2270642
    0x2270642: mov    rbx,rax
    0x2270645: mov    rdi,r15
    0x2270648: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227064d: mov    rdi,rbx
    0x2270650: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StrategyVictoryReferencePropertyBuilder>
// XP2 pending 0x2270260
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StrategyVictoryReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> & referencedDefinitions) {
    /* XP2 assembly
    0x2270260: push   r15
    0x2270262: push   r14
    0x2270264: push   r13
    0x2270266: push   r12
    0x2270268: push   rbx
    0x2270269: mov    r14,rdx
    0x227026c: mov    r12,rsi
    0x227026f: mov    rbx,rdi
    0x2270272: mov    rax,QWORD PTR [rbx]
    0x2270275: mov    r15,QWORD PTR [rax+0x18]
    0x2270279: call   1f43b30 <GameCore::Definition::StrategyVictoryReferencePropertyBuilder::GetPropertySql()@plt>
    0x227027e: mov    edx,0xffffffff
    0x2270283: mov    rdi,rbx
    0x2270286: mov    rsi,rax
    0x2270289: call   r15
    0x227028c: mov    r15,rax
    0x227028f: test   r15,r15
    0x2270292: je     2270334
    0x2270298: mov    rdi,r12
    0x227029b: call   1eda010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::begin()@plt>
    0x22702a0: mov    rbx,rax
    0x22702a3: mov    rdi,r12
    0x22702a6: call   1ef2d60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::end()@plt>
    0x22702ab: mov    r12,rax
    0x22702ae: cmp    rbx,r12
    0x22702b1: je     2270323
    0x22702b3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22702c0: mov    rax,QWORD PTR [r15]
    0x22702c3: mov    r13,QWORD PTR [rax+0x68]
    0x22702c7: mov    rdi,QWORD PTR [rbx]
    0x22702ca: call   1f53a30 <GameCore::Definition::Strategy::GetDatabaseRowId() const@plt>
    0x22702cf: mov    esi,0x1
    0x22702d4: mov    rdi,r15
    0x22702d7: mov    edx,eax
    0x22702d9: call   r13
    0x22702dc: mov    rax,QWORD PTR [r15]
    0x22702df: mov    rdi,r15
    0x22702e2: call   QWORD PTR [rax+0x20]
    0x22702e5: test   al,al
    0x22702e7: je     2270311
    0x22702e9: mov    rax,QWORD PTR [r15]
    0x22702ec: xor    esi,esi
    0x22702ee: mov    rdi,r15
    0x22702f1: call   QWORD PTR [rax+0xf8]
    0x22702f7: mov    rdi,r14
    0x22702fa: mov    esi,eax
    0x22702fc: call   1f8ce70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::AtRow(int) const@plt>
    0x2270301: test   rax,rax
    0x2270304: je     2270311
    0x2270306: mov    rdi,QWORD PTR [rbx]
    0x2270309: mov    rsi,rax
    0x227030c: call   1fb6620 <GameCore::Definition::StrategyVictoryReferencePropertyBuilder::AssignProperty(GameCore::Definition::Strategy*, GameCore::Definition::Victory const*)@plt>
    0x2270311: mov    rax,QWORD PTR [r15]
    0x2270314: mov    rdi,r15
    0x2270317: call   QWORD PTR [rax+0x38]
    0x227031a: add    rbx,0x8
    0x227031e: cmp    r12,rbx
    0x2270321: jne    22702c0
    0x2270323: mov    rdi,r15
    0x2270326: pop    rbx
    0x2270327: pop    r12
    0x2270329: pop    r13
    0x227032b: pop    r14
    0x227032d: pop    r15
    0x227032f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270334: pop    rbx
    0x2270335: pop    r12
    0x2270337: pop    r13
    0x2270339: pop    r14
    0x227033b: pop    r15
    0x227033d: ret
    0x227033e: jmp    2270342
    0x2270340: jmp    2270342
    0x2270342: mov    rbx,rax
    0x2270345: mov    rdi,r15
    0x2270348: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227034d: mov    rdi,rbx
    0x2270350: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder>
// XP2 pending 0x2270770
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & referencedDefinitions) {
    /* XP2 assembly
    0x2270770: push   r15
    0x2270772: push   r14
    0x2270774: push   r13
    0x2270776: push   r12
    0x2270778: push   rbx
    0x2270779: mov    r14,rdx
    0x227077c: mov    r12,rsi
    0x227077f: mov    rbx,rdi
    0x2270782: mov    rax,QWORD PTR [rbx]
    0x2270785: mov    r15,QWORD PTR [rax+0x18]
    0x2270789: call   1f60120 <GameCore::Definition::Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x227078e: mov    edx,0xffffffff
    0x2270793: mov    rdi,rbx
    0x2270796: mov    rsi,rax
    0x2270799: call   r15
    0x227079c: mov    r15,rax
    0x227079f: test   r15,r15
    0x22707a2: je     2270844
    0x22707a8: mov    rdi,r12
    0x22707ab: call   1e382b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::begin()@plt>
    0x22707b0: mov    rbx,rax
    0x22707b3: mov    rdi,r12
    0x22707b6: call   1e65cd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::end()@plt>
    0x22707bb: mov    r12,rax
    0x22707be: cmp    rbx,r12
    0x22707c1: je     2270833
    0x22707c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22707d0: mov    rax,QWORD PTR [r15]
    0x22707d3: mov    r13,QWORD PTR [rax+0x68]
    0x22707d7: mov    rdi,QWORD PTR [rbx]
    0x22707da: call   1e41b80 <GameCore::Definition::Strategy_YieldPriority::GetDatabaseRowId() const@plt>
    0x22707df: mov    esi,0x1
    0x22707e4: mov    rdi,r15
    0x22707e7: mov    edx,eax
    0x22707e9: call   r13
    0x22707ec: mov    rax,QWORD PTR [r15]
    0x22707ef: mov    rdi,r15
    0x22707f2: call   QWORD PTR [rax+0x20]
    0x22707f5: test   al,al
    0x22707f7: je     2270821
    0x22707f9: mov    rax,QWORD PTR [r15]
    0x22707fc: xor    esi,esi
    0x22707fe: mov    rdi,r15
    0x2270801: call   QWORD PTR [rax+0xf8]
    0x2270807: mov    rdi,r14
    0x227080a: mov    esi,eax
    0x227080c: call   1e67ac0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::AtRow(int) const@plt>
    0x2270811: test   rax,rax
    0x2270814: je     2270821
    0x2270816: mov    rdi,QWORD PTR [rbx]
    0x2270819: mov    rsi,rax
    0x227081c: call   1ea9800 <GameCore::Definition::Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Strategy_YieldPriority*, GameCore::Definition::PseudoYield const*)@plt>
    0x2270821: mov    rax,QWORD PTR [r15]
    0x2270824: mov    rdi,r15
    0x2270827: call   QWORD PTR [rax+0x38]
    0x227082a: add    rbx,0x8
    0x227082e: cmp    r12,rbx
    0x2270831: jne    22707d0
    0x2270833: mov    rdi,r15
    0x2270836: pop    rbx
    0x2270837: pop    r12
    0x2270839: pop    r13
    0x227083b: pop    r14
    0x227083d: pop    r15
    0x227083f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270844: pop    rbx
    0x2270845: pop    r12
    0x2270847: pop    r13
    0x2270849: pop    r14
    0x227084b: pop    r15
    0x227084d: ret
    0x227084e: jmp    2270852
    0x2270850: jmp    2270852
    0x2270852: mov    rbx,rax
    0x2270855: mov    rdi,r15
    0x2270858: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227085d: mov    rdi,rbx
    0x2270860: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Strategy_YieldPriorityYieldReferencePropertyBuilder>
// XP2 pending 0x2270870
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Strategy_YieldPriorityYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2270870: push   r15
    0x2270872: push   r14
    0x2270874: push   r13
    0x2270876: push   r12
    0x2270878: push   rbx
    0x2270879: mov    r14,rdx
    0x227087c: mov    r12,rsi
    0x227087f: mov    rbx,rdi
    0x2270882: mov    rax,QWORD PTR [rbx]
    0x2270885: mov    r15,QWORD PTR [rax+0x18]
    0x2270889: call   1f2f230 <GameCore::Definition::Strategy_YieldPriorityYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x227088e: mov    edx,0xffffffff
    0x2270893: mov    rdi,rbx
    0x2270896: mov    rsi,rax
    0x2270899: call   r15
    0x227089c: mov    r15,rax
    0x227089f: test   r15,r15
    0x22708a2: je     2270944
    0x22708a8: mov    rdi,r12
    0x22708ab: call   1e382b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::begin()@plt>
    0x22708b0: mov    rbx,rax
    0x22708b3: mov    rdi,r12
    0x22708b6: call   1e65cd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::end()@plt>
    0x22708bb: mov    r12,rax
    0x22708be: cmp    rbx,r12
    0x22708c1: je     2270933
    0x22708c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22708d0: mov    rax,QWORD PTR [r15]
    0x22708d3: mov    r13,QWORD PTR [rax+0x68]
    0x22708d7: mov    rdi,QWORD PTR [rbx]
    0x22708da: call   1e41b80 <GameCore::Definition::Strategy_YieldPriority::GetDatabaseRowId() const@plt>
    0x22708df: mov    esi,0x1
    0x22708e4: mov    rdi,r15
    0x22708e7: mov    edx,eax
    0x22708e9: call   r13
    0x22708ec: mov    rax,QWORD PTR [r15]
    0x22708ef: mov    rdi,r15
    0x22708f2: call   QWORD PTR [rax+0x20]
    0x22708f5: test   al,al
    0x22708f7: je     2270921
    0x22708f9: mov    rax,QWORD PTR [r15]
    0x22708fc: xor    esi,esi
    0x22708fe: mov    rdi,r15
    0x2270901: call   QWORD PTR [rax+0xf8]
    0x2270907: mov    rdi,r14
    0x227090a: mov    esi,eax
    0x227090c: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2270911: test   rax,rax
    0x2270914: je     2270921
    0x2270916: mov    rdi,QWORD PTR [rbx]
    0x2270919: mov    rsi,rax
    0x227091c: call   1f0d530 <GameCore::Definition::Strategy_YieldPriorityYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Strategy_YieldPriority*, GameCore::Definition::Yield const*)@plt>
    0x2270921: mov    rax,QWORD PTR [r15]
    0x2270924: mov    rdi,r15
    0x2270927: call   QWORD PTR [rax+0x38]
    0x227092a: add    rbx,0x8
    0x227092e: cmp    r12,rbx
    0x2270931: jne    22708d0
    0x2270933: mov    rdi,r15
    0x2270936: pop    rbx
    0x2270937: pop    r12
    0x2270939: pop    r13
    0x227093b: pop    r14
    0x227093d: pop    r15
    0x227093f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270944: pop    rbx
    0x2270945: pop    r12
    0x2270947: pop    r13
    0x2270949: pop    r14
    0x227094b: pop    r15
    0x227094d: ret
    0x227094e: jmp    2270952
    0x2270950: jmp    2270952
    0x2270952: mov    rbx,rax
    0x2270955: mov    rdi,r15
    0x2270958: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227095d: mov    rdi,rbx
    0x2270960: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270870";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyEmbarkUnitReferencePropertyBuilder>
// XP2 pending 0x2270f20
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyEmbarkUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2270f20: push   r15
    0x2270f22: push   r14
    0x2270f24: push   r13
    0x2270f26: push   r12
    0x2270f28: push   rbx
    0x2270f29: mov    r14,rdx
    0x2270f2c: mov    r12,rsi
    0x2270f2f: mov    rbx,rdi
    0x2270f32: mov    rax,QWORD PTR [rbx]
    0x2270f35: mov    r15,QWORD PTR [rax+0x18]
    0x2270f39: call   1e1e8b0 <GameCore::Definition::TechnologyEmbarkUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x2270f3e: mov    edx,0xffffffff
    0x2270f43: mov    rdi,rbx
    0x2270f46: mov    rsi,rax
    0x2270f49: call   r15
    0x2270f4c: mov    r15,rax
    0x2270f4f: test   r15,r15
    0x2270f52: je     2270ff4
    0x2270f58: mov    rdi,r12
    0x2270f5b: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x2270f60: mov    rbx,rax
    0x2270f63: mov    rdi,r12
    0x2270f66: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x2270f6b: mov    r12,rax
    0x2270f6e: cmp    rbx,r12
    0x2270f71: je     2270fe3
    0x2270f73: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2270f80: mov    rax,QWORD PTR [r15]
    0x2270f83: mov    r13,QWORD PTR [rax+0x68]
    0x2270f87: mov    rdi,QWORD PTR [rbx]
    0x2270f8a: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x2270f8f: mov    esi,0x1
    0x2270f94: mov    rdi,r15
    0x2270f97: mov    edx,eax
    0x2270f99: call   r13
    0x2270f9c: mov    rax,QWORD PTR [r15]
    0x2270f9f: mov    rdi,r15
    0x2270fa2: call   QWORD PTR [rax+0x20]
    0x2270fa5: test   al,al
    0x2270fa7: je     2270fd1
    0x2270fa9: mov    rax,QWORD PTR [r15]
    0x2270fac: xor    esi,esi
    0x2270fae: mov    rdi,r15
    0x2270fb1: call   QWORD PTR [rax+0xf8]
    0x2270fb7: mov    rdi,r14
    0x2270fba: mov    esi,eax
    0x2270fbc: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x2270fc1: test   rax,rax
    0x2270fc4: je     2270fd1
    0x2270fc6: mov    rdi,QWORD PTR [rbx]
    0x2270fc9: mov    rsi,rax
    0x2270fcc: call   1e511e0 <GameCore::Definition::TechnologyEmbarkUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::Unit const*)@plt>
    0x2270fd1: mov    rax,QWORD PTR [r15]
    0x2270fd4: mov    rdi,r15
    0x2270fd7: call   QWORD PTR [rax+0x38]
    0x2270fda: add    rbx,0x8
    0x2270fde: cmp    r12,rbx
    0x2270fe1: jne    2270f80
    0x2270fe3: mov    rdi,r15
    0x2270fe6: pop    rbx
    0x2270fe7: pop    r12
    0x2270fe9: pop    r13
    0x2270feb: pop    r14
    0x2270fed: pop    r15
    0x2270fef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2270ff4: pop    rbx
    0x2270ff5: pop    r12
    0x2270ff7: pop    r13
    0x2270ff9: pop    r14
    0x2270ffb: pop    r15
    0x2270ffd: ret
    0x2270ffe: jmp    2271002
    0x2271000: jmp    2271002
    0x2271002: mov    rbx,rax
    0x2271005: mov    rdi,r15
    0x2271008: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227100d: mov    rdi,rbx
    0x2271010: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyEraReferencePropertyBuilder>
// XP2 pending 0x2271020
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyEraReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & referencedDefinitions) {
    /* XP2 assembly
    0x2271020: push   r15
    0x2271022: push   r14
    0x2271024: push   r13
    0x2271026: push   r12
    0x2271028: push   rbx
    0x2271029: mov    r14,rdx
    0x227102c: mov    r12,rsi
    0x227102f: mov    rbx,rdi
    0x2271032: mov    rax,QWORD PTR [rbx]
    0x2271035: mov    r15,QWORD PTR [rax+0x18]
    0x2271039: call   1ea26b0 <GameCore::Definition::TechnologyEraReferencePropertyBuilder::GetPropertySql()@plt>
    0x227103e: mov    edx,0xffffffff
    0x2271043: mov    rdi,rbx
    0x2271046: mov    rsi,rax
    0x2271049: call   r15
    0x227104c: mov    r15,rax
    0x227104f: test   r15,r15
    0x2271052: je     22710f4
    0x2271058: mov    rdi,r12
    0x227105b: call   1fb5ff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin()@plt>
    0x2271060: mov    rbx,rax
    0x2271063: mov    rdi,r12
    0x2271066: call   1e169a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end()@plt>
    0x227106b: mov    r12,rax
    0x227106e: cmp    rbx,r12
    0x2271071: je     22710e3
    0x2271073: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2271080: mov    rax,QWORD PTR [r15]
    0x2271083: mov    r13,QWORD PTR [rax+0x68]
    0x2271087: mov    rdi,QWORD PTR [rbx]
    0x227108a: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x227108f: mov    esi,0x1
    0x2271094: mov    rdi,r15
    0x2271097: mov    edx,eax
    0x2271099: call   r13
    0x227109c: mov    rax,QWORD PTR [r15]
    0x227109f: mov    rdi,r15
    0x22710a2: call   QWORD PTR [rax+0x20]
    0x22710a5: test   al,al
    0x22710a7: je     22710d1
    0x22710a9: mov    rax,QWORD PTR [r15]
    0x22710ac: xor    esi,esi
    0x22710ae: mov    rdi,r15
    0x22710b1: call   QWORD PTR [rax+0xf8]
    0x22710b7: mov    rdi,r14
    0x22710ba: mov    esi,eax
    0x22710bc: call   1ea7510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int) const@plt>
    0x22710c1: test   rax,rax
    0x22710c4: je     22710d1
    0x22710c6: mov    rdi,QWORD PTR [rbx]
    0x22710c9: mov    rsi,rax
    0x22710cc: call   1f34910 <GameCore::Definition::TechnologyEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology*, GameCore::Definition::Era const*)@plt>
    0x22710d1: mov    rax,QWORD PTR [r15]
    0x22710d4: mov    rdi,r15
    0x22710d7: call   QWORD PTR [rax+0x38]
    0x22710da: add    rbx,0x8
    0x22710de: cmp    r12,rbx
    0x22710e1: jne    2271080
    0x22710e3: mov    rdi,r15
    0x22710e6: pop    rbx
    0x22710e7: pop    r12
    0x22710e9: pop    r13
    0x22710eb: pop    r14
    0x22710ed: pop    r15
    0x22710ef: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22710f4: pop    rbx
    0x22710f5: pop    r12
    0x22710f7: pop    r13
    0x22710f9: pop    r14
    0x22710fb: pop    r15
    0x22710fd: ret
    0x22710fe: jmp    2271102
    0x2271100: jmp    2271102
    0x2271102: mov    rbx,rax
    0x2271105: mov    rdi,r15
    0x2271108: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227110d: mov    rdi,rbx
    0x2271110: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2271020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyPrereqPrereqTechReferencePropertyBuilder>
// XP2 pending 0x2271b10
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyPrereqPrereqTechReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x2271b10: push   r15
    0x2271b12: push   r14
    0x2271b14: push   r13
    0x2271b16: push   r12
    0x2271b18: push   rbx
    0x2271b19: mov    r14,rdx
    0x2271b1c: mov    r12,rsi
    0x2271b1f: mov    rbx,rdi
    0x2271b22: mov    rax,QWORD PTR [rbx]
    0x2271b25: mov    r15,QWORD PTR [rax+0x18]
    0x2271b29: call   1ec87f0 <GameCore::Definition::TechnologyPrereqPrereqTechReferencePropertyBuilder::GetPropertySql()@plt>
    0x2271b2e: mov    edx,0xffffffff
    0x2271b33: mov    rdi,rbx
    0x2271b36: mov    rsi,rax
    0x2271b39: call   r15
    0x2271b3c: mov    r15,rax
    0x2271b3f: test   r15,r15
    0x2271b42: je     2271be4
    0x2271b48: mov    rdi,r12
    0x2271b4b: call   1f61db0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::begin()@plt>
    0x2271b50: mov    rbx,rax
    0x2271b53: mov    rdi,r12
    0x2271b56: call   1e9e990 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::end()@plt>
    0x2271b5b: mov    r12,rax
    0x2271b5e: cmp    rbx,r12
    0x2271b61: je     2271bd3
    0x2271b63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2271b70: mov    rax,QWORD PTR [r15]
    0x2271b73: mov    r13,QWORD PTR [rax+0x68]
    0x2271b77: mov    rdi,QWORD PTR [rbx]
    0x2271b7a: call   1f23e10 <GameCore::Definition::TechnologyPrereq::GetDatabaseRowId() const@plt>
    0x2271b7f: mov    esi,0x1
    0x2271b84: mov    rdi,r15
    0x2271b87: mov    edx,eax
    0x2271b89: call   r13
    0x2271b8c: mov    rax,QWORD PTR [r15]
    0x2271b8f: mov    rdi,r15
    0x2271b92: call   QWORD PTR [rax+0x20]
    0x2271b95: test   al,al
    0x2271b97: je     2271bc1
    0x2271b99: mov    rax,QWORD PTR [r15]
    0x2271b9c: xor    esi,esi
    0x2271b9e: mov    rdi,r15
    0x2271ba1: call   QWORD PTR [rax+0xf8]
    0x2271ba7: mov    rdi,r14
    0x2271baa: mov    esi,eax
    0x2271bac: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2271bb1: test   rax,rax
    0x2271bb4: je     2271bc1
    0x2271bb6: mov    rdi,QWORD PTR [rbx]
    0x2271bb9: mov    rsi,rax
    0x2271bbc: call   1f72860 <GameCore::Definition::TechnologyPrereqPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyPrereq*, GameCore::Definition::Technology const*)@plt>
    0x2271bc1: mov    rax,QWORD PTR [r15]
    0x2271bc4: mov    rdi,r15
    0x2271bc7: call   QWORD PTR [rax+0x38]
    0x2271bca: add    rbx,0x8
    0x2271bce: cmp    r12,rbx
    0x2271bd1: jne    2271b70
    0x2271bd3: mov    rdi,r15
    0x2271bd6: pop    rbx
    0x2271bd7: pop    r12
    0x2271bd9: pop    r13
    0x2271bdb: pop    r14
    0x2271bdd: pop    r15
    0x2271bdf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271be4: pop    rbx
    0x2271be5: pop    r12
    0x2271be7: pop    r13
    0x2271be9: pop    r14
    0x2271beb: pop    r15
    0x2271bed: ret
    0x2271bee: jmp    2271bf2
    0x2271bf0: jmp    2271bf2
    0x2271bf2: mov    rbx,rax
    0x2271bf5: mov    rdi,r15
    0x2271bf8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271bfd: mov    rdi,rbx
    0x2271c00: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2271b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyPrereqTechnologyReferencePropertyBuilder>
// XP2 pending 0x2271c10
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyPrereqTechnologyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x2271c10: push   r15
    0x2271c12: push   r14
    0x2271c14: push   r13
    0x2271c16: push   r12
    0x2271c18: push   rbx
    0x2271c19: mov    r14,rdx
    0x2271c1c: mov    r12,rsi
    0x2271c1f: mov    rbx,rdi
    0x2271c22: mov    rax,QWORD PTR [rbx]
    0x2271c25: mov    r15,QWORD PTR [rax+0x18]
    0x2271c29: call   1e68ac0 <GameCore::Definition::TechnologyPrereqTechnologyReferencePropertyBuilder::GetPropertySql()@plt>
    0x2271c2e: mov    edx,0xffffffff
    0x2271c33: mov    rdi,rbx
    0x2271c36: mov    rsi,rax
    0x2271c39: call   r15
    0x2271c3c: mov    r15,rax
    0x2271c3f: test   r15,r15
    0x2271c42: je     2271ce4
    0x2271c48: mov    rdi,r12
    0x2271c4b: call   1f61db0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::begin()@plt>
    0x2271c50: mov    rbx,rax
    0x2271c53: mov    rdi,r12
    0x2271c56: call   1e9e990 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::end()@plt>
    0x2271c5b: mov    r12,rax
    0x2271c5e: cmp    rbx,r12
    0x2271c61: je     2271cd3
    0x2271c63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2271c70: mov    rax,QWORD PTR [r15]
    0x2271c73: mov    r13,QWORD PTR [rax+0x68]
    0x2271c77: mov    rdi,QWORD PTR [rbx]
    0x2271c7a: call   1f23e10 <GameCore::Definition::TechnologyPrereq::GetDatabaseRowId() const@plt>
    0x2271c7f: mov    esi,0x1
    0x2271c84: mov    rdi,r15
    0x2271c87: mov    edx,eax
    0x2271c89: call   r13
    0x2271c8c: mov    rax,QWORD PTR [r15]
    0x2271c8f: mov    rdi,r15
    0x2271c92: call   QWORD PTR [rax+0x20]
    0x2271c95: test   al,al
    0x2271c97: je     2271cc1
    0x2271c99: mov    rax,QWORD PTR [r15]
    0x2271c9c: xor    esi,esi
    0x2271c9e: mov    rdi,r15
    0x2271ca1: call   QWORD PTR [rax+0xf8]
    0x2271ca7: mov    rdi,r14
    0x2271caa: mov    esi,eax
    0x2271cac: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2271cb1: test   rax,rax
    0x2271cb4: je     2271cc1
    0x2271cb6: mov    rdi,QWORD PTR [rbx]
    0x2271cb9: mov    rsi,rax
    0x2271cbc: call   1f437e0 <GameCore::Definition::TechnologyPrereqTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyPrereq*, GameCore::Definition::Technology const*)@plt>
    0x2271cc1: mov    rax,QWORD PTR [r15]
    0x2271cc4: mov    rdi,r15
    0x2271cc7: call   QWORD PTR [rax+0x38]
    0x2271cca: add    rbx,0x8
    0x2271cce: cmp    r12,rbx
    0x2271cd1: jne    2271c70
    0x2271cd3: mov    rdi,r15
    0x2271cd6: pop    rbx
    0x2271cd7: pop    r12
    0x2271cd9: pop    r13
    0x2271cdb: pop    r14
    0x2271cdd: pop    r15
    0x2271cdf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271ce4: pop    rbx
    0x2271ce5: pop    r12
    0x2271ce7: pop    r13
    0x2271ce9: pop    r14
    0x2271ceb: pop    r15
    0x2271ced: ret
    0x2271cee: jmp    2271cf2
    0x2271cf0: jmp    2271cf2
    0x2271cf2: mov    rbx,rax
    0x2271cf5: mov    rdi,r15
    0x2271cf8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271cfd: mov    rdi,rbx
    0x2271d00: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2271c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyRandomCostTechnologyReferencePropertyBuilder>
// XP2 pending 0x2271d70
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyRandomCostTechnologyReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions) {
    /* XP2 assembly
    0x2271d70: push   r15
    0x2271d72: push   r14
    0x2271d74: push   r13
    0x2271d76: push   r12
    0x2271d78: push   rbx
    0x2271d79: mov    r14,rdx
    0x2271d7c: mov    r12,rsi
    0x2271d7f: mov    rbx,rdi
    0x2271d82: mov    rax,QWORD PTR [rbx]
    0x2271d85: mov    r15,QWORD PTR [rax+0x18]
    0x2271d89: call   1f736b0 <GameCore::Definition::TechnologyRandomCostTechnologyReferencePropertyBuilder::GetPropertySql()@plt>
    0x2271d8e: mov    edx,0xffffffff
    0x2271d93: mov    rdi,rbx
    0x2271d96: mov    rsi,rax
    0x2271d99: call   r15
    0x2271d9c: mov    r15,rax
    0x2271d9f: test   r15,r15
    0x2271da2: je     2271e44
    0x2271da8: mov    rdi,r12
    0x2271dab: call   1f18d10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::begin()@plt>
    0x2271db0: mov    rbx,rax
    0x2271db3: mov    rdi,r12
    0x2271db6: call   1e5d8d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::end()@plt>
    0x2271dbb: mov    r12,rax
    0x2271dbe: cmp    rbx,r12
    0x2271dc1: je     2271e33
    0x2271dc3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2271dd0: mov    rax,QWORD PTR [r15]
    0x2271dd3: mov    r13,QWORD PTR [rax+0x68]
    0x2271dd7: mov    rdi,QWORD PTR [rbx]
    0x2271dda: call   1f5f250 <GameCore::Definition::TechnologyRandomCost::GetDatabaseRowId() const@plt>
    0x2271ddf: mov    esi,0x1
    0x2271de4: mov    rdi,r15
    0x2271de7: mov    edx,eax
    0x2271de9: call   r13
    0x2271dec: mov    rax,QWORD PTR [r15]
    0x2271def: mov    rdi,r15
    0x2271df2: call   QWORD PTR [rax+0x20]
    0x2271df5: test   al,al
    0x2271df7: je     2271e21
    0x2271df9: mov    rax,QWORD PTR [r15]
    0x2271dfc: xor    esi,esi
    0x2271dfe: mov    rdi,r15
    0x2271e01: call   QWORD PTR [rax+0xf8]
    0x2271e07: mov    rdi,r14
    0x2271e0a: mov    esi,eax
    0x2271e0c: call   1e06760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::AtRow(int) const@plt>
    0x2271e11: test   rax,rax
    0x2271e14: je     2271e21
    0x2271e16: mov    rdi,QWORD PTR [rbx]
    0x2271e19: mov    rsi,rax
    0x2271e1c: call   1eca4b0 <GameCore::Definition::TechnologyRandomCostTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyRandomCost*, GameCore::Definition::Technology const*)@plt>
    0x2271e21: mov    rax,QWORD PTR [r15]
    0x2271e24: mov    rdi,r15
    0x2271e27: call   QWORD PTR [rax+0x38]
    0x2271e2a: add    rbx,0x8
    0x2271e2e: cmp    r12,rbx
    0x2271e31: jne    2271dd0
    0x2271e33: mov    rdi,r15
    0x2271e36: pop    rbx
    0x2271e37: pop    r12
    0x2271e39: pop    r13
    0x2271e3b: pop    r14
    0x2271e3d: pop    r15
    0x2271e3f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271e44: pop    rbx
    0x2271e45: pop    r12
    0x2271e47: pop    r13
    0x2271e49: pop    r14
    0x2271e4b: pop    r15
    0x2271e4d: ret
    0x2271e4e: jmp    2271e52
    0x2271e50: jmp    2271e52
    0x2271e52: mov    rbx,rax
    0x2271e55: mov    rdi,r15
    0x2271e58: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2271e5d: mov    rdi,rbx
    0x2271e60: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2271d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Terrain_YieldChangeYieldReferencePropertyBuilder>
// XP2 pending 0x2272860
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Terrain_YieldChangeYieldReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & referencedDefinitions) {
    /* XP2 assembly
    0x2272860: push   r15
    0x2272862: push   r14
    0x2272864: push   r13
    0x2272866: push   r12
    0x2272868: push   rbx
    0x2272869: mov    r14,rdx
    0x227286c: mov    r12,rsi
    0x227286f: mov    rbx,rdi
    0x2272872: mov    rax,QWORD PTR [rbx]
    0x2272875: mov    r15,QWORD PTR [rax+0x18]
    0x2272879: call   1e82830 <GameCore::Definition::Terrain_YieldChangeYieldReferencePropertyBuilder::GetPropertySql()@plt>
    0x227287e: mov    edx,0xffffffff
    0x2272883: mov    rdi,rbx
    0x2272886: mov    rsi,rax
    0x2272889: call   r15
    0x227288c: mov    r15,rax
    0x227288f: test   r15,r15
    0x2272892: je     2272934
    0x2272898: mov    rdi,r12
    0x227289b: call   1e6aac0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::begin()@plt>
    0x22728a0: mov    rbx,rax
    0x22728a3: mov    rdi,r12
    0x22728a6: call   1e4e2e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::end()@plt>
    0x22728ab: mov    r12,rax
    0x22728ae: cmp    rbx,r12
    0x22728b1: je     2272923
    0x22728b3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22728c0: mov    rax,QWORD PTR [r15]
    0x22728c3: mov    r13,QWORD PTR [rax+0x68]
    0x22728c7: mov    rdi,QWORD PTR [rbx]
    0x22728ca: call   1e352c0 <GameCore::Definition::Terrain_YieldChange::GetDatabaseRowId() const@plt>
    0x22728cf: mov    esi,0x1
    0x22728d4: mov    rdi,r15
    0x22728d7: mov    edx,eax
    0x22728d9: call   r13
    0x22728dc: mov    rax,QWORD PTR [r15]
    0x22728df: mov    rdi,r15
    0x22728e2: call   QWORD PTR [rax+0x20]
    0x22728e5: test   al,al
    0x22728e7: je     2272911
    0x22728e9: mov    rax,QWORD PTR [r15]
    0x22728ec: xor    esi,esi
    0x22728ee: mov    rdi,r15
    0x22728f1: call   QWORD PTR [rax+0xf8]
    0x22728f7: mov    rdi,r14
    0x22728fa: mov    esi,eax
    0x22728fc: call   1f379e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int) const@plt>
    0x2272901: test   rax,rax
    0x2272904: je     2272911
    0x2272906: mov    rdi,QWORD PTR [rbx]
    0x2272909: mov    rsi,rax
    0x227290c: call   1edbe10 <GameCore::Definition::Terrain_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Terrain_YieldChange*, GameCore::Definition::Yield const*)@plt>
    0x2272911: mov    rax,QWORD PTR [r15]
    0x2272914: mov    rdi,r15
    0x2272917: call   QWORD PTR [rax+0x38]
    0x227291a: add    rbx,0x8
    0x227291e: cmp    r12,rbx
    0x2272921: jne    22728c0
    0x2272923: mov    rdi,r15
    0x2272926: pop    rbx
    0x2272927: pop    r12
    0x2272929: pop    r13
    0x227292b: pop    r14
    0x227292d: pop    r15
    0x227292f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272934: pop    rbx
    0x2272935: pop    r12
    0x2272937: pop    r13
    0x2272939: pop    r14
    0x227293b: pop    r15
    0x227293d: ret
    0x227293e: jmp    2272942
    0x2272940: jmp    2272942
    0x2272942: mov    rbx,rax
    0x2272945: mov    rdi,r15
    0x2272948: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227294d: mov    rdi,rbx
    0x2272950: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2272860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TriggeredBehaviorTreeEventReferencePropertyBuilder>
// XP2 pending 0x2272c60
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TriggeredBehaviorTreeEventReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> & referencedDefinitions) {
    /* XP2 assembly
    0x2272c60: push   r15
    0x2272c62: push   r14
    0x2272c64: push   r13
    0x2272c66: push   r12
    0x2272c68: push   rbx
    0x2272c69: mov    r14,rdx
    0x2272c6c: mov    r12,rsi
    0x2272c6f: mov    rbx,rdi
    0x2272c72: mov    rax,QWORD PTR [rbx]
    0x2272c75: mov    r15,QWORD PTR [rax+0x18]
    0x2272c79: call   1f61d40 <GameCore::Definition::TriggeredBehaviorTreeEventReferencePropertyBuilder::GetPropertySql()@plt>
    0x2272c7e: mov    edx,0xffffffff
    0x2272c83: mov    rdi,rbx
    0x2272c86: mov    rsi,rax
    0x2272c89: call   r15
    0x2272c8c: mov    r15,rax
    0x2272c8f: test   r15,r15
    0x2272c92: je     2272d34
    0x2272c98: mov    rdi,r12
    0x2272c9b: call   1f10aa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::begin()@plt>
    0x2272ca0: mov    rbx,rax
    0x2272ca3: mov    rdi,r12
    0x2272ca6: call   1e1b250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::end()@plt>
    0x2272cab: mov    r12,rax
    0x2272cae: cmp    rbx,r12
    0x2272cb1: je     2272d23
    0x2272cb3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2272cc0: mov    rax,QWORD PTR [r15]
    0x2272cc3: mov    r13,QWORD PTR [rax+0x68]
    0x2272cc7: mov    rdi,QWORD PTR [rbx]
    0x2272cca: call   1f32780 <GameCore::Definition::TriggeredBehaviorTree::GetDatabaseRowId() const@plt>
    0x2272ccf: mov    esi,0x1
    0x2272cd4: mov    rdi,r15
    0x2272cd7: mov    edx,eax
    0x2272cd9: call   r13
    0x2272cdc: mov    rax,QWORD PTR [r15]
    0x2272cdf: mov    rdi,r15
    0x2272ce2: call   QWORD PTR [rax+0x20]
    0x2272ce5: test   al,al
    0x2272ce7: je     2272d11
    0x2272ce9: mov    rax,QWORD PTR [r15]
    0x2272cec: xor    esi,esi
    0x2272cee: mov    rdi,r15
    0x2272cf1: call   QWORD PTR [rax+0xf8]
    0x2272cf7: mov    rdi,r14
    0x2272cfa: mov    esi,eax
    0x2272cfc: call   1f9f8d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::AtRow(int) const@plt>
    0x2272d01: test   rax,rax
    0x2272d04: je     2272d11
    0x2272d06: mov    rdi,QWORD PTR [rbx]
    0x2272d09: mov    rsi,rax
    0x2272d0c: call   1ecac10 <GameCore::Definition::TriggeredBehaviorTreeEventReferencePropertyBuilder::AssignProperty(GameCore::Definition::TriggeredBehaviorTree*, GameCore::Definition::AiEvent const*)@plt>
    0x2272d11: mov    rax,QWORD PTR [r15]
    0x2272d14: mov    rdi,r15
    0x2272d17: call   QWORD PTR [rax+0x38]
    0x2272d1a: add    rbx,0x8
    0x2272d1e: cmp    r12,rbx
    0x2272d21: jne    2272cc0
    0x2272d23: mov    rdi,r15
    0x2272d26: pop    rbx
    0x2272d27: pop    r12
    0x2272d29: pop    r13
    0x2272d2b: pop    r14
    0x2272d2d: pop    r15
    0x2272d2f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272d34: pop    rbx
    0x2272d35: pop    r12
    0x2272d37: pop    r13
    0x2272d39: pop    r14
    0x2272d3b: pop    r15
    0x2272d3d: ret
    0x2272d3e: jmp    2272d42
    0x2272d40: jmp    2272d42
    0x2272d42: mov    rbx,rax
    0x2272d45: mov    rdi,r15
    0x2272d48: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272d4d: mov    rdi,rbx
    0x2272d50: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2272c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TriggeredBehaviorTreeTreeReferencePropertyBuilder>
// XP2 pending 0x2272d60
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TriggeredBehaviorTreeTreeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> & referencedDefinitions) {
    /* XP2 assembly
    0x2272d60: push   r15
    0x2272d62: push   r14
    0x2272d64: push   r13
    0x2272d66: push   r12
    0x2272d68: push   rbx
    0x2272d69: mov    r14,rdx
    0x2272d6c: mov    r12,rsi
    0x2272d6f: mov    rbx,rdi
    0x2272d72: mov    rax,QWORD PTR [rbx]
    0x2272d75: mov    r15,QWORD PTR [rax+0x18]
    0x2272d79: call   1e52e00 <GameCore::Definition::TriggeredBehaviorTreeTreeReferencePropertyBuilder::GetPropertySql()@plt>
    0x2272d7e: mov    edx,0xffffffff
    0x2272d83: mov    rdi,rbx
    0x2272d86: mov    rsi,rax
    0x2272d89: call   r15
    0x2272d8c: mov    r15,rax
    0x2272d8f: test   r15,r15
    0x2272d92: je     2272e34
    0x2272d98: mov    rdi,r12
    0x2272d9b: call   1f10aa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::begin()@plt>
    0x2272da0: mov    rbx,rax
    0x2272da3: mov    rdi,r12
    0x2272da6: call   1e1b250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::end()@plt>
    0x2272dab: mov    r12,rax
    0x2272dae: cmp    rbx,r12
    0x2272db1: je     2272e23
    0x2272db3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2272dc0: mov    rax,QWORD PTR [r15]
    0x2272dc3: mov    r13,QWORD PTR [rax+0x68]
    0x2272dc7: mov    rdi,QWORD PTR [rbx]
    0x2272dca: call   1f32780 <GameCore::Definition::TriggeredBehaviorTree::GetDatabaseRowId() const@plt>
    0x2272dcf: mov    esi,0x1
    0x2272dd4: mov    rdi,r15
    0x2272dd7: mov    edx,eax
    0x2272dd9: call   r13
    0x2272ddc: mov    rax,QWORD PTR [r15]
    0x2272ddf: mov    rdi,r15
    0x2272de2: call   QWORD PTR [rax+0x20]
    0x2272de5: test   al,al
    0x2272de7: je     2272e11
    0x2272de9: mov    rax,QWORD PTR [r15]
    0x2272dec: xor    esi,esi
    0x2272dee: mov    rdi,r15
    0x2272df1: call   QWORD PTR [rax+0xf8]
    0x2272df7: mov    rdi,r14
    0x2272dfa: mov    esi,eax
    0x2272dfc: call   1e57ee0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::AtRow(int) const@plt>
    0x2272e01: test   rax,rax
    0x2272e04: je     2272e11
    0x2272e06: mov    rdi,QWORD PTR [rbx]
    0x2272e09: mov    rsi,rax
    0x2272e0c: call   1e462f0 <GameCore::Definition::TriggeredBehaviorTreeTreeReferencePropertyBuilder::AssignProperty(GameCore::Definition::TriggeredBehaviorTree*, GameCore::Definition::BehaviorTree const*)@plt>
    0x2272e11: mov    rax,QWORD PTR [r15]
    0x2272e14: mov    rdi,r15
    0x2272e17: call   QWORD PTR [rax+0x38]
    0x2272e1a: add    rbx,0x8
    0x2272e1e: cmp    r12,rbx
    0x2272e21: jne    2272dc0
    0x2272e23: mov    rdi,r15
    0x2272e26: pop    rbx
    0x2272e27: pop    r12
    0x2272e29: pop    r13
    0x2272e2b: pop    r14
    0x2272e2d: pop    r15
    0x2272e2f: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272e34: pop    rbx
    0x2272e35: pop    r12
    0x2272e37: pop    r13
    0x2272e39: pop    r14
    0x2272e3b: pop    r15
    0x2272e3d: ret
    0x2272e3e: jmp    2272e42
    0x2272e40: jmp    2272e42
    0x2272e42: mov    rbx,rax
    0x2272e45: mov    rdi,r15
    0x2272e48: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2272e4d: mov    rdi,rbx
    0x2272e50: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2272d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder>
// XP2 pending 0x2272f30
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> & referencedDefinitions) {
    /* XP2 assembly
    0x2272f30: push   r15
    0x2272f32: push   r14
    0x2272f34: push   r13
    0x2272f36: push   r12
    0x2272f38: push   rbx
    0x2272f39: mov    r14,rdx
    0x2272f3c: mov    r12,rsi
    0x2272f3f: mov    rbx,rdi
    0x2272f42: mov    rax,QWORD PTR [rbx]
    0x2272f45: mov    r15,QWORD PTR [rax+0x18]
    0x2272f49: call   1eea2a0 <GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder::GetPropertySql()@plt>
    0x2272f4e: mov    edx,0xffffffff
    0x2272f53: mov    rdi,rbx
    0x2272f56: mov    rsi,rax
    0x2272f59: call   r15
    0x2272f5c: mov    r15,rax
    0x2272f5f: test   r15,r15
    0x2272f62: je     2273004
    0x2272f68: mov    rdi,r12
    0x2272f6b: call   1ec6250 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::begin()@plt>
    0x2272f70: mov    rbx,rax
    0x2272f73: mov    rdi,r12
    0x2272f76: call   1f109f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::end()@plt>
    0x2272f7b: mov    r12,rax
    0x2272f7e: cmp    rbx,r12
    0x2272f81: je     2272ff3
    0x2272f83: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2272f90: mov    rax,QWORD PTR [r15]
    0x2272f93: mov    r13,QWORD PTR [rax+0x68]
    0x2272f97: mov    rdi,QWORD PTR [rbx]
    0x2272f9a: call   1e06040 <GameCore::Definition::TurnPhase::GetDatabaseRowId() const@plt>
    0x2272f9f: mov    esi,0x1
    0x2272fa4: mov    rdi,r15
    0x2272fa7: mov    edx,eax
    0x2272fa9: call   r13
    0x2272fac: mov    rax,QWORD PTR [r15]
    0x2272faf: mov    rdi,r15
    0x2272fb2: call   QWORD PTR [rax+0x20]
    0x2272fb5: test   al,al
    0x2272fb7: je     2272fe1
    0x2272fb9: mov    rax,QWORD PTR [r15]
    0x2272fbc: xor    esi,esi
    0x2272fbe: mov    rdi,r15
    0x2272fc1: call   QWORD PTR [rax+0xf8]
    0x2272fc7: mov    rdi,r14
    0x2272fca: mov    esi,eax
    0x2272fcc: call   1f12a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::AtRow(int) const@plt>
    0x2272fd1: test   rax,rax
    0x2272fd4: je     2272fe1
    0x2272fd6: mov    rdi,QWORD PTR [rbx]
    0x2272fd9: mov    rsi,rax
    0x2272fdc: call   1e9ed60 <GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder::AssignProperty(GameCore::Definition::TurnPhase*, GameCore::Definition::TurnSegment const*)@plt>
    0x2272fe1: mov    rax,QWORD PTR [r15]
    0x2272fe4: mov    rdi,r15
    0x2272fe7: call   QWORD PTR [rax+0x38]
    0x2272fea: add    rbx,0x8
    0x2272fee: cmp    r12,rbx
    0x2272ff1: jne    2272f90
    0x2272ff3: mov    rdi,r15
    0x2272ff6: pop    rbx
    0x2272ff7: pop    r12
    0x2272ff9: pop    r13
    0x2272ffb: pop    r14
    0x2272ffd: pop    r15
    0x2272fff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2273004: pop    rbx
    0x2273005: pop    r12
    0x2273007: pop    r13
    0x2273009: pop    r14
    0x227300b: pop    r15
    0x227300d: ret
    0x227300e: jmp    2273012
    0x2273010: jmp    2273012
    0x2273012: mov    rbx,rax
    0x2273015: mov    rdi,r15
    0x2273018: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227301d: mov    rdi,rbx
    0x2273020: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2272f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder>
// XP2 pending 0x2273030
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> & referencedDefinitions) {
    /* XP2 assembly
    0x2273030: push   r15
    0x2273032: push   r14
    0x2273034: push   r13
    0x2273036: push   r12
    0x2273038: push   rbx
    0x2273039: mov    r14,rdx
    0x227303c: mov    r12,rsi
    0x227303f: mov    rbx,rdi
    0x2273042: mov    rax,QWORD PTR [rbx]
    0x2273045: mov    r15,QWORD PTR [rax+0x18]
    0x2273049: call   1e60490 <GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder::GetPropertySql()@plt>
    0x227304e: mov    edx,0xffffffff
    0x2273053: mov    rdi,rbx
    0x2273056: mov    rsi,rax
    0x2273059: call   r15
    0x227305c: mov    r15,rax
    0x227305f: test   r15,r15
    0x2273062: je     2273104
    0x2273068: mov    rdi,r12
    0x227306b: call   1ec6250 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::begin()@plt>
    0x2273070: mov    rbx,rax
    0x2273073: mov    rdi,r12
    0x2273076: call   1f109f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::end()@plt>
    0x227307b: mov    r12,rax
    0x227307e: cmp    rbx,r12
    0x2273081: je     22730f3
    0x2273083: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2273090: mov    rax,QWORD PTR [r15]
    0x2273093: mov    r13,QWORD PTR [rax+0x68]
    0x2273097: mov    rdi,QWORD PTR [rbx]
    0x227309a: call   1e06040 <GameCore::Definition::TurnPhase::GetDatabaseRowId() const@plt>
    0x227309f: mov    esi,0x1
    0x22730a4: mov    rdi,r15
    0x22730a7: mov    edx,eax
    0x22730a9: call   r13
    0x22730ac: mov    rax,QWORD PTR [r15]
    0x22730af: mov    rdi,r15
    0x22730b2: call   QWORD PTR [rax+0x20]
    0x22730b5: test   al,al
    0x22730b7: je     22730e1
    0x22730b9: mov    rax,QWORD PTR [r15]
    0x22730bc: xor    esi,esi
    0x22730be: mov    rdi,r15
    0x22730c1: call   QWORD PTR [rax+0xf8]
    0x22730c7: mov    rdi,r14
    0x22730ca: mov    esi,eax
    0x22730cc: call   1f12a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::AtRow(int) const@plt>
    0x22730d1: test   rax,rax
    0x22730d4: je     22730e1
    0x22730d6: mov    rdi,QWORD PTR [rbx]
    0x22730d9: mov    rsi,rax
    0x22730dc: call   1ea8d90 <GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder::AssignProperty(GameCore::Definition::TurnPhase*, GameCore::Definition::TurnSegment const*)@plt>
    0x22730e1: mov    rax,QWORD PTR [r15]
    0x22730e4: mov    rdi,r15
    0x22730e7: call   QWORD PTR [rax+0x38]
    0x22730ea: add    rbx,0x8
    0x22730ee: cmp    r12,rbx
    0x22730f1: jne    2273090
    0x22730f3: mov    rdi,r15
    0x22730f6: pop    rbx
    0x22730f7: pop    r12
    0x22730f9: pop    r13
    0x22730fb: pop    r14
    0x22730fd: pop    r15
    0x22730ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2273104: pop    rbx
    0x2273105: pop    r12
    0x2273107: pop    r13
    0x2273109: pop    r14
    0x227310b: pop    r15
    0x227310d: ret
    0x227310e: jmp    2273112
    0x2273110: jmp    2273112
    0x2273112: mov    rbx,rax
    0x2273115: mov    rdi,r15
    0x2273118: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227311d: mov    rdi,rbx
    0x2273120: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2273030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitAiInfoUnitAiTypeReferencePropertyBuilder>
// XP2 pending 0x22754f0
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitAiInfoUnitAiTypeReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> & referencedDefinitions) {
    /* XP2 assembly
    0x22754f0: push   r15
    0x22754f2: push   r14
    0x22754f4: push   r13
    0x22754f6: push   r12
    0x22754f8: push   rbx
    0x22754f9: mov    r14,rdx
    0x22754fc: mov    r12,rsi
    0x22754ff: mov    rbx,rdi
    0x2275502: mov    rax,QWORD PTR [rbx]
    0x2275505: mov    r15,QWORD PTR [rax+0x18]
    0x2275509: call   1ea4ff0 <GameCore::Definition::UnitAiInfoUnitAiTypeReferencePropertyBuilder::GetPropertySql()@plt>
    0x227550e: mov    edx,0xffffffff
    0x2275513: mov    rdi,rbx
    0x2275516: mov    rsi,rax
    0x2275519: call   r15
    0x227551c: mov    r15,rax
    0x227551f: test   r15,r15
    0x2275522: je     22755c4
    0x2275528: mov    rdi,r12
    0x227552b: call   1f80540 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::begin()@plt>
    0x2275530: mov    rbx,rax
    0x2275533: mov    rdi,r12
    0x2275536: call   1f109d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::end()@plt>
    0x227553b: mov    r12,rax
    0x227553e: cmp    rbx,r12
    0x2275541: je     22755b3
    0x2275543: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2275550: mov    rax,QWORD PTR [r15]
    0x2275553: mov    r13,QWORD PTR [rax+0x68]
    0x2275557: mov    rdi,QWORD PTR [rbx]
    0x227555a: call   1f36440 <GameCore::Definition::UnitAiInfo::GetDatabaseRowId() const@plt>
    0x227555f: mov    esi,0x1
    0x2275564: mov    rdi,r15
    0x2275567: mov    edx,eax
    0x2275569: call   r13
    0x227556c: mov    rax,QWORD PTR [r15]
    0x227556f: mov    rdi,r15
    0x2275572: call   QWORD PTR [rax+0x20]
    0x2275575: test   al,al
    0x2275577: je     22755a1
    0x2275579: mov    rax,QWORD PTR [r15]
    0x227557c: xor    esi,esi
    0x227557e: mov    rdi,r15
    0x2275581: call   QWORD PTR [rax+0xf8]
    0x2275587: mov    rdi,r14
    0x227558a: mov    esi,eax
    0x227558c: call   1f45200 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::AtRow(int) const@plt>
    0x2275591: test   rax,rax
    0x2275594: je     22755a1
    0x2275596: mov    rdi,QWORD PTR [rbx]
    0x2275599: mov    rsi,rax
    0x227559c: call   1e8ec90 <GameCore::Definition::UnitAiInfoUnitAiTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitAiInfo*, GameCore::Definition::UnitAiType const*)@plt>
    0x22755a1: mov    rax,QWORD PTR [r15]
    0x22755a4: mov    rdi,r15
    0x22755a7: call   QWORD PTR [rax+0x38]
    0x22755aa: add    rbx,0x8
    0x22755ae: cmp    r12,rbx
    0x22755b1: jne    2275550
    0x22755b3: mov    rdi,r15
    0x22755b6: pop    rbx
    0x22755b7: pop    r12
    0x22755b9: pop    r13
    0x22755bb: pop    r14
    0x22755bd: pop    r15
    0x22755bf: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22755c4: pop    rbx
    0x22755c5: pop    r12
    0x22755c7: pop    r13
    0x22755c9: pop    r14
    0x22755cb: pop    r15
    0x22755cd: ret
    0x22755ce: jmp    22755d2
    0x22755d0: jmp    22755d2
    0x22755d2: mov    rbx,rax
    0x22755d5: mov    rdi,r15
    0x22755d8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x22755dd: mov    rdi,rbx
    0x22755e0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22754f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder>
// XP2 pending 0x2277030
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & referencedDefinitions) {
    /* XP2 assembly
    0x2277030: push   r15
    0x2277032: push   r14
    0x2277034: push   r13
    0x2277036: push   r12
    0x2277038: push   rbx
    0x2277039: mov    r14,rdx
    0x227703c: mov    r12,rsi
    0x227703f: mov    rbx,rdi
    0x2277042: mov    rax,QWORD PTR [rbx]
    0x2277045: mov    r15,QWORD PTR [rax+0x18]
    0x2277049: call   1f23eb0 <GameCore::Definition::Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::GetPropertySql()@plt>
    0x227704e: mov    edx,0xffffffff
    0x2277053: mov    rdi,rbx
    0x2277056: mov    rsi,rax
    0x2277059: call   r15
    0x227705c: mov    r15,rax
    0x227705f: test   r15,r15
    0x2277062: je     2277104
    0x2277068: mov    rdi,r12
    0x227706b: call   1ed4260 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::begin()@plt>
    0x2277070: mov    rbx,rax
    0x2277073: mov    rdi,r12
    0x2277076: call   1e67fe0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::end()@plt>
    0x227707b: mov    r12,rax
    0x227707e: cmp    rbx,r12
    0x2277081: je     22770f3
    0x2277083: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2277090: mov    rax,QWORD PTR [r15]
    0x2277093: mov    r13,QWORD PTR [rax+0x68]
    0x2277097: mov    rdi,QWORD PTR [rbx]
    0x227709a: call   1f3dde0 <GameCore::Definition::Unit_BuildingPrereq::GetDatabaseRowId() const@plt>
    0x227709f: mov    esi,0x1
    0x22770a4: mov    rdi,r15
    0x22770a7: mov    edx,eax
    0x22770a9: call   r13
    0x22770ac: mov    rax,QWORD PTR [r15]
    0x22770af: mov    rdi,r15
    0x22770b2: call   QWORD PTR [rax+0x20]
    0x22770b5: test   al,al
    0x22770b7: je     22770e1
    0x22770b9: mov    rax,QWORD PTR [r15]
    0x22770bc: xor    esi,esi
    0x22770be: mov    rdi,r15
    0x22770c1: call   QWORD PTR [rax+0xf8]
    0x22770c7: mov    rdi,r14
    0x22770ca: mov    esi,eax
    0x22770cc: call   1f4cef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::AtRow(int) const@plt>
    0x22770d1: test   rax,rax
    0x22770d4: je     22770e1
    0x22770d6: mov    rdi,QWORD PTR [rbx]
    0x22770d9: mov    rsi,rax
    0x22770dc: call   1f317b0 <GameCore::Definition::Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_BuildingPrereq*, GameCore::Definition::Building const*)@plt>
    0x22770e1: mov    rax,QWORD PTR [r15]
    0x22770e4: mov    rdi,r15
    0x22770e7: call   QWORD PTR [rax+0x38]
    0x22770ea: add    rbx,0x8
    0x22770ee: cmp    r12,rbx
    0x22770f1: jne    2277090
    0x22770f3: mov    rdi,r15
    0x22770f6: pop    rbx
    0x22770f7: pop    r12
    0x22770f9: pop    r13
    0x22770fb: pop    r14
    0x22770fd: pop    r15
    0x22770ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2277104: pop    rbx
    0x2277105: pop    r12
    0x2277107: pop    r13
    0x2277109: pop    r14
    0x227710b: pop    r15
    0x227710d: ret
    0x227710e: jmp    2277112
    0x2277110: jmp    2277112
    0x2277112: mov    rbx,rax
    0x2277115: mov    rdi,r15
    0x2277118: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227711d: mov    rdi,rbx
    0x2277120: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_BuildingPrereqUnitReferencePropertyBuilder>
// XP2 pending 0x2277130
void GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_BuildingPrereqUnitReferencePropertyBuilder>::ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions) {
    /* XP2 assembly
    0x2277130: push   r15
    0x2277132: push   r14
    0x2277134: push   r13
    0x2277136: push   r12
    0x2277138: push   rbx
    0x2277139: mov    r14,rdx
    0x227713c: mov    r12,rsi
    0x227713f: mov    rbx,rdi
    0x2277142: mov    rax,QWORD PTR [rbx]
    0x2277145: mov    r15,QWORD PTR [rax+0x18]
    0x2277149: call   1e0ee00 <GameCore::Definition::Unit_BuildingPrereqUnitReferencePropertyBuilder::GetPropertySql()@plt>
    0x227714e: mov    edx,0xffffffff
    0x2277153: mov    rdi,rbx
    0x2277156: mov    rsi,rax
    0x2277159: call   r15
    0x227715c: mov    r15,rax
    0x227715f: test   r15,r15
    0x2277162: je     2277204
    0x2277168: mov    rdi,r12
    0x227716b: call   1ed4260 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::begin()@plt>
    0x2277170: mov    rbx,rax
    0x2277173: mov    rdi,r12
    0x2277176: call   1e67fe0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::end()@plt>
    0x227717b: mov    r12,rax
    0x227717e: cmp    rbx,r12
    0x2277181: je     22771f3
    0x2277183: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2277190: mov    rax,QWORD PTR [r15]
    0x2277193: mov    r13,QWORD PTR [rax+0x68]
    0x2277197: mov    rdi,QWORD PTR [rbx]
    0x227719a: call   1f3dde0 <GameCore::Definition::Unit_BuildingPrereq::GetDatabaseRowId() const@plt>
    0x227719f: mov    esi,0x1
    0x22771a4: mov    rdi,r15
    0x22771a7: mov    edx,eax
    0x22771a9: call   r13
    0x22771ac: mov    rax,QWORD PTR [r15]
    0x22771af: mov    rdi,r15
    0x22771b2: call   QWORD PTR [rax+0x20]
    0x22771b5: test   al,al
    0x22771b7: je     22771e1
    0x22771b9: mov    rax,QWORD PTR [r15]
    0x22771bc: xor    esi,esi
    0x22771be: mov    rdi,r15
    0x22771c1: call   QWORD PTR [rax+0xf8]
    0x22771c7: mov    rdi,r14
    0x22771ca: mov    esi,eax
    0x22771cc: call   1f4ca00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::AtRow(int) const@plt>
    0x22771d1: test   rax,rax
    0x22771d4: je     22771e1
    0x22771d6: mov    rdi,QWORD PTR [rbx]
    0x22771d9: mov    rsi,rax
    0x22771dc: call   1f0ef00 <GameCore::Definition::Unit_BuildingPrereqUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_BuildingPrereq*, GameCore::Definition::Unit const*)@plt>
    0x22771e1: mov    rax,QWORD PTR [r15]
    0x22771e4: mov    rdi,r15
    0x22771e7: call   QWORD PTR [rax+0x38]
    0x22771ea: add    rbx,0x8
    0x22771ee: cmp    r12,rbx
    0x22771f1: jne    2277190
    0x22771f3: mov    rdi,r15
    0x22771f6: pop    rbx
    0x22771f7: pop    r12
    0x22771f9: pop    r13
    0x22771fb: pop    r14
    0x22771fd: pop    r15
    0x22771ff: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2277204: pop    rbx
    0x2277205: pop    r12
    0x2277207: pop    r13
    0x2277209: pop    r14
    0x227720b: pop    r15
    0x227720d: ret
    0x227720e: jmp    2277212
    0x2277210: jmp    2277212
    0x2277212: mov    rbx,rax
    0x2277215: mov    rdi,r15
    0x2277218: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x227721d: mov    rdi,rbx
    0x2277220: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277130";
}
#endif // XP2 scaffold
