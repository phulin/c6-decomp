
#if 0 // XP2 scaffold
// GameCore::Definition::Building_XP2BuildingReferencePropertyBuilder
// XP2 pending 0x2287b40
const char * GameCore::Definition::Building_XP2BuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287b40: lea    rax,[rip+0xbbf932]        # 2e47479 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11859>
    0x2287b47: ret
    */
    throw "TODO: reconstruct 0x2287b40";
}
// XP2 pending 0x2287b80
void GameCore::Definition::Building_XP2BuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_XP2 * building_XP2, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287b80: jmp    1f2e860 <GameCore::Definition::Building_XP2::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x2287b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_XP2CollectionBuilder
// XP2 pending 0x21ee410
GameCore::Definition::Building_XP2 * GameCore::Definition::Building_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ee410: push   r14
    0x21ee412: push   rbx
    0x21ee413: push   rax
    0x21ee414: mov    rbx,rdi
    0x21ee417: mov    edi,0x60
    0x21ee41c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ee421: mov    r14,rax
    0x21ee424: xorps  xmm0,xmm0
    0x21ee427: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21ee42c: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21ee431: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21ee436: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21ee43b: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21ee440: movaps XMMWORD PTR [r14],xmm0
    0x21ee444: mov    rdi,r14
    0x21ee447: call   1f196a0 <GameCore::Definition::Building_XP2::Building_XP2()@plt>
    0x21ee44c: mov    rax,QWORD PTR [rbx]
    0x21ee44f: xor    esi,esi
    0x21ee451: mov    rdi,rbx
    0x21ee454: call   QWORD PTR [rax+0xf8]
    0x21ee45a: mov    rdi,r14
    0x21ee45d: mov    esi,eax
    0x21ee45f: call   1e12af0 <GameCore::Definition::Building_XP2::SetDatabaseRowId(int)@plt>
    0x21ee464: mov    rax,QWORD PTR [rbx]
    0x21ee467: mov    esi,0x1
    0x21ee46c: mov    rdi,rbx
    0x21ee46f: call   QWORD PTR [rax+0xf0]
    0x21ee475: movzx  esi,al
    0x21ee478: mov    rdi,r14
    0x21ee47b: call   1faab70 <GameCore::Definition::Building_XP2::SetIsBlocksCoastalFlooding(bool)@plt>
    0x21ee480: mov    rax,QWORD PTR [rbx]
    0x21ee483: mov    esi,0x2
    0x21ee488: mov    rdi,rbx
    0x21ee48b: call   QWORD PTR [rax+0xf0]
    0x21ee491: movzx  esi,al
    0x21ee494: mov    rdi,r14
    0x21ee497: call   1f59b20 <GameCore::Definition::Building_XP2::SetIsBridge(bool)@plt>
    0x21ee49c: mov    rax,QWORD PTR [rbx]
    0x21ee49f: mov    esi,0x3
    0x21ee4a4: mov    rdi,rbx
    0x21ee4a7: call   QWORD PTR [rax+0xe8]
    0x21ee4ad: mov    rdi,r14
    0x21ee4b0: mov    rsi,rax
    0x21ee4b3: call   1e610b0 <GameCore::Definition::Building_XP2::SetBuildingType(char const*)@plt>
    0x21ee4b8: mov    rax,QWORD PTR [rbx]
    0x21ee4bb: mov    esi,0x4
    0x21ee4c0: mov    rdi,rbx
    0x21ee4c3: call   QWORD PTR [rax+0xf0]
    0x21ee4c9: movzx  esi,al
    0x21ee4cc: mov    rdi,r14
    0x21ee4cf: call   1f8aa00 <GameCore::Definition::Building_XP2::SetIsCanalWonder(bool)@plt>
    0x21ee4d4: mov    rax,QWORD PTR [rbx]
    0x21ee4d7: mov    esi,0x5
    0x21ee4dc: mov    rdi,rbx
    0x21ee4df: call   QWORD PTR [rax+0xf8]
    0x21ee4e5: mov    rdi,r14
    0x21ee4e8: mov    esi,eax
    0x21ee4ea: call   1fac9a0 <GameCore::Definition::Building_XP2::SetCostMultiplierPerSeaLevel(int)@plt>
    0x21ee4ef: mov    rax,QWORD PTR [rbx]
    0x21ee4f2: mov    esi,0x6
    0x21ee4f7: mov    rdi,rbx
    0x21ee4fa: call   QWORD PTR [rax+0xf8]
    0x21ee500: mov    rdi,r14
    0x21ee503: mov    esi,eax
    0x21ee505: call   1e35e10 <GameCore::Definition::Building_XP2::SetCostMultiplierPerTile(int)@plt>
    0x21ee50a: mov    rax,QWORD PTR [rbx]
    0x21ee50d: mov    esi,0x7
    0x21ee512: mov    rdi,rbx
    0x21ee515: call   QWORD PTR [rax+0xf8]
    0x21ee51b: mov    rdi,r14
    0x21ee51e: mov    esi,eax
    0x21ee520: call   1e00ff0 <GameCore::Definition::Building_XP2::SetEntertainmentBonusWithPower(int)@plt>
    0x21ee525: mov    rax,QWORD PTR [rbx]
    0x21ee528: mov    esi,0x8
    0x21ee52d: mov    rdi,rbx
    0x21ee530: call   QWORD PTR [rax+0xf0]
    0x21ee536: movzx  esi,al
    0x21ee539: mov    rdi,r14
    0x21ee53c: call   1e3ed30 <GameCore::Definition::Building_XP2::SetIsNuclearReactor(bool)@plt>
    0x21ee541: mov    rax,QWORD PTR [rbx]
    0x21ee544: mov    esi,0x9
    0x21ee549: mov    rdi,rbx
    0x21ee54c: call   QWORD PTR [rax+0xf0]
    0x21ee552: movzx  esi,al
    0x21ee555: mov    rdi,r14
    0x21ee558: call   1ef0820 <GameCore::Definition::Building_XP2::SetIsPillage(bool)@plt>
    0x21ee55d: mov    rax,QWORD PTR [rbx]
    0x21ee560: mov    esi,0xa
    0x21ee565: mov    rdi,rbx
    0x21ee568: call   QWORD PTR [rax+0xf0]
    0x21ee56e: movzx  esi,al
    0x21ee571: mov    rdi,r14
    0x21ee574: call   1f08be0 <GameCore::Definition::Building_XP2::SetIsPreventsDrought(bool)@plt>
    0x21ee579: mov    rax,QWORD PTR [rbx]
    0x21ee57c: mov    esi,0xb
    0x21ee581: mov    rdi,rbx
    0x21ee584: call   QWORD PTR [rax+0xf0]
    0x21ee58a: movzx  esi,al
    0x21ee58d: mov    rdi,r14
    0x21ee590: call   1eb1360 <GameCore::Definition::Building_XP2::SetIsPreventsFloods(bool)@plt>
    0x21ee595: mov    rax,QWORD PTR [rbx]
    0x21ee598: mov    esi,0xc
    0x21ee59d: mov    rdi,rbx
    0x21ee5a0: call   QWORD PTR [rax+0xf8]
    0x21ee5a6: mov    rdi,r14
    0x21ee5a9: mov    esi,eax
    0x21ee5ab: call   1e7e9e0 <GameCore::Definition::Building_XP2::SetRequiredPower(int)@plt>
    0x21ee5b0: mov    rax,QWORD PTR [rbx]
    0x21ee5b3: mov    esi,0xd
    0x21ee5b8: mov    rdi,rbx
    0x21ee5bb: call   QWORD PTR [rax+0xd0]
    0x21ee5c1: cmp    eax,0x5
    0x21ee5c4: jne    21ee5cd
    0x21ee5c6: xor    esi,esi
    0x21ee5c8: mov    rdi,r14
    0x21ee5cb: jmp    21ee5e4
    0x21ee5cd: mov    rax,QWORD PTR [rbx]
    0x21ee5d0: mov    esi,0xd
    0x21ee5d5: mov    rdi,rbx
    0x21ee5d8: call   QWORD PTR [rax+0xe8]
    0x21ee5de: mov    rdi,r14
    0x21ee5e1: mov    rsi,rax
    0x21ee5e4: call   1e90820 <GameCore::Definition::Building_XP2::SetResourceTypeConvertedToPower(char const*)@plt>
    0x21ee5e9: mov    rax,r14
    0x21ee5ec: add    rsp,0x8
    0x21ee5f0: pop    rbx
    0x21ee5f1: pop    r14
    0x21ee5f3: ret
    0x21ee5f4: mov    rbx,rax
    0x21ee5f7: mov    rdi,r14
    0x21ee5fa: call   1e79f60 <operator delete(void*)@plt>
    0x21ee5ff: mov    rdi,rbx
    0x21ee602: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ee410";
}
// XP2 pending 0x21ee610
const char * GameCore::Definition::Building_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ee610: lea    rax,[rip+0xc4938e]        # 2e379a5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d85>
    0x21ee617: ret
    */
    throw "TODO: reconstruct 0x21ee610";
}
// XP2 pending 0x21ee620
const char * GameCore::Definition::Building_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ee620: lea    rax,[rip+0xc493a1]        # 2e379c8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1da8>
    0x21ee627: ret
    */
    throw "TODO: reconstruct 0x21ee620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder
// XP2 pending 0x2287ba0
const char * GameCore::Definition::Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287ba0: lea    rax,[rip+0xbbf96c]        # 2e47513 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x118f3>
    0x2287ba7: ret
    */
    throw "TODO: reconstruct 0x2287ba0";
}
// XP2 pending 0x2287bb0
void GameCore::Definition::Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_XP2 * building_XP2, const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference) {
    /* XP2 assembly
    0x2287bb0: jmp    1e91200 <GameCore::Definition::Building_XP2::SetResourceTypeConvertedToPowerReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x2287bb0";
}
#endif // XP2 scaffold
