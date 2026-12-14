
#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder
// XP2 pending 0x2296c70
const char * GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296c70: lea    rax,[rip+0xbb817c]        # 2e4edf3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x191d3>
    0x2296c77: ret
    */
    throw "TODO: reconstruct 0x2296c70";
}
// XP2 pending 0x2296d20
void GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    /* XP2 assembly
    0x2296d20: jmp    1f15680 <GameCore::Definition::Improvement::SetAdjacencyYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>&&)@plt>
    */
    throw "TODO: reconstruct 0x2296d20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder
// XP2 pending 0x2297010
const char * GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297010: lea    rax,[rip+0xbb7e81]        # 2e4ee98 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19278>
    0x2297017: ret
    */
    throw "TODO: reconstruct 0x2297010";
}
// XP2 pending 0x22970a0
void GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges) {
    /* XP2 assembly
    0x22970a0: jmp    1e05ba0 <GameCore::Definition::Improvement::SetBonusYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x22970a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementCollectionBuilder
// XP2 pending 0x21ff420
GameCore::Definition::Improvement * GameCore::Definition::ImprovementCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ff420: push   r15
    0x21ff422: push   r14
    0x21ff424: push   rbx
    0x21ff425: sub    rsp,0x10
    0x21ff429: mov    rbx,rdi
    0x21ff42c: mov    edi,0x238
    0x21ff431: call   1e72570 <operator new(unsigned long)@plt>
    0x21ff436: mov    r14,rax
    0x21ff439: xor    esi,esi
    0x21ff43b: mov    edx,0x238
    0x21ff440: mov    rdi,r14
    0x21ff443: call   1f59c70 <memset@plt>
    0x21ff448: mov    rdi,r14
    0x21ff44b: call   1f7a6a0 <GameCore::Definition::Improvement::Improvement()@plt>
    0x21ff450: mov    rax,QWORD PTR [rbx]
    0x21ff453: xor    esi,esi
    0x21ff455: mov    rdi,rbx
    0x21ff458: call   QWORD PTR [rax+0xf8]
    0x21ff45e: mov    rdi,r14
    0x21ff461: mov    esi,eax
    0x21ff463: call   1edce40 <GameCore::Definition::Improvement::SetDatabaseRowId(int)@plt>
    0x21ff468: mov    rax,QWORD PTR [rbx]
    0x21ff46b: mov    esi,0x1
    0x21ff470: mov    rdi,rbx
    0x21ff473: call   QWORD PTR [rax+0xf0]
    0x21ff479: movzx  esi,al
    0x21ff47c: mov    rdi,r14
    0x21ff47f: call   1ea8300 <GameCore::Definition::Improvement::SetIsAdjacentSeaResource(bool)@plt>
    0x21ff484: mov    rax,QWORD PTR [rbx]
    0x21ff487: mov    esi,0x2
    0x21ff48c: mov    rdi,rbx
    0x21ff48f: call   QWORD PTR [rax+0xf0]
    0x21ff495: movzx  esi,al
    0x21ff498: mov    rdi,r14
    0x21ff49b: call   1f99300 <GameCore::Definition::Improvement::SetIsAdjacentToLand(bool)@plt>
    0x21ff4a0: mov    rax,QWORD PTR [rbx]
    0x21ff4a3: mov    esi,0x3
    0x21ff4a8: mov    rdi,rbx
    0x21ff4ab: call   QWORD PTR [rax+0xf8]
    0x21ff4b1: mov    rdi,r14
    0x21ff4b4: mov    esi,eax
    0x21ff4b6: call   1f36bc0 <GameCore::Definition::Improvement::SetAirSlots(int)@plt>
    0x21ff4bb: mov    rax,QWORD PTR [rbx]
    0x21ff4be: mov    esi,0x4
    0x21ff4c3: mov    rdi,rbx
    0x21ff4c6: call   QWORD PTR [rax+0xf8]
    0x21ff4cc: mov    rdi,r14
    0x21ff4cf: mov    esi,eax
    0x21ff4d1: call   1e76dc0 <GameCore::Definition::Improvement::SetAppeal(int)@plt>
    0x21ff4d6: mov    rax,QWORD PTR [rbx]
    0x21ff4d9: mov    esi,0x5
    0x21ff4de: mov    rdi,rbx
    0x21ff4e1: call   QWORD PTR [rax+0xf0]
    0x21ff4e7: movzx  esi,al
    0x21ff4ea: mov    rdi,r14
    0x21ff4ed: call   1e2c070 <GameCore::Definition::Improvement::SetIsBarbarianCamp(bool)@plt>
    0x21ff4f2: mov    rax,QWORD PTR [rbx]
    0x21ff4f5: mov    esi,0x6
    0x21ff4fa: mov    rdi,rbx
    0x21ff4fd: call   QWORD PTR [rax+0xf0]
    0x21ff503: movzx  esi,al
    0x21ff506: mov    rdi,r14
    0x21ff509: call   1e6dfe0 <GameCore::Definition::Improvement::SetIsBuildable(bool)@plt>
    0x21ff50e: mov    rax,QWORD PTR [rbx]
    0x21ff511: mov    esi,0x7
    0x21ff516: mov    rdi,rbx
    0x21ff519: call   QWORD PTR [rax+0xf0]
    0x21ff51f: movzx  esi,al
    0x21ff522: mov    rdi,r14
    0x21ff525: call   1fa1de0 <GameCore::Definition::Improvement::SetIsBuildInLine(bool)@plt>
    0x21ff52a: mov    rax,QWORD PTR [rbx]
    0x21ff52d: mov    esi,0x8
    0x21ff532: mov    rdi,rbx
    0x21ff535: call   QWORD PTR [rax+0xf0]
    0x21ff53b: movzx  esi,al
    0x21ff53e: mov    rdi,r14
    0x21ff541: call   1f1d000 <GameCore::Definition::Improvement::SetIsBuildOnFrontier(bool)@plt>
    0x21ff546: mov    rax,QWORD PTR [rbx]
    0x21ff549: mov    esi,0x9
    0x21ff54e: mov    rdi,rbx
    0x21ff551: call   QWORD PTR [rax+0xf0]
    0x21ff557: movzx  esi,al
    0x21ff55a: mov    rdi,r14
    0x21ff55d: call   1e70470 <GameCore::Definition::Improvement::SetIsCanBuildOutsideTerritory(bool)@plt>
    0x21ff562: mov    rax,QWORD PTR [rbx]
    0x21ff565: mov    esi,0xa
    0x21ff56a: mov    rdi,rbx
    0x21ff56d: call   QWORD PTR [rax+0xf0]
    0x21ff573: movzx  esi,al
    0x21ff576: mov    rdi,r14
    0x21ff579: call   1ee8ce0 <GameCore::Definition::Improvement::SetIsCapturable(bool)@plt>
    0x21ff57e: mov    rax,QWORD PTR [rbx]
    0x21ff581: mov    esi,0xb
    0x21ff586: mov    rdi,rbx
    0x21ff589: call   QWORD PTR [rax+0xf0]
    0x21ff58f: movzx  esi,al
    0x21ff592: mov    rdi,r14
    0x21ff595: call   1e8d1a0 <GameCore::Definition::Improvement::SetIsCoast(bool)@plt>
    0x21ff59a: mov    rax,QWORD PTR [rbx]
    0x21ff59d: mov    esi,0xc
    0x21ff5a2: mov    rdi,rbx
    0x21ff5a5: call   QWORD PTR [rax+0xf8]
    0x21ff5ab: mov    rdi,r14
    0x21ff5ae: mov    esi,eax
    0x21ff5b0: call   1f8bf30 <GameCore::Definition::Improvement::SetDefenseModifier(int)@plt>
    0x21ff5b5: mov    rax,QWORD PTR [rbx]
    0x21ff5b8: mov    esi,0xd
    0x21ff5bd: mov    rdi,rbx
    0x21ff5c0: call   QWORD PTR [rax+0xd0]
    0x21ff5c6: cmp    eax,0x5
    0x21ff5c9: jne    21ff5d2
    0x21ff5cb: xor    esi,esi
    0x21ff5cd: mov    rdi,r14
    0x21ff5d0: jmp    21ff5e9
    0x21ff5d2: mov    rax,QWORD PTR [rbx]
    0x21ff5d5: mov    esi,0xd
    0x21ff5da: mov    rdi,rbx
    0x21ff5dd: call   QWORD PTR [rax+0xe8]
    0x21ff5e3: mov    rdi,r14
    0x21ff5e6: mov    rsi,rax
    0x21ff5e9: call   1f5dde0 <GameCore::Definition::Improvement::SetDescription(char const*)@plt>
    0x21ff5ee: mov    rax,QWORD PTR [rbx]
    0x21ff5f1: mov    esi,0xe
    0x21ff5f6: mov    rdi,rbx
    0x21ff5f9: call   QWORD PTR [rax+0xf8]
    0x21ff5ff: mov    rdi,r14
    0x21ff602: mov    esi,eax
    0x21ff604: call   1ed97a0 <GameCore::Definition::Improvement::SetDispersalGold(int)@plt>
    0x21ff609: mov    rax,QWORD PTR [rbx]
    0x21ff60c: mov    esi,0xf
    0x21ff611: mov    rdi,rbx
    0x21ff614: call   QWORD PTR [rax+0xe8]
    0x21ff61a: mov    rdi,r14
    0x21ff61d: mov    rsi,rax
    0x21ff620: call   1f24a70 <GameCore::Definition::Improvement::SetDomain(char const*)@plt>
    0x21ff625: mov    rax,QWORD PTR [rbx]
    0x21ff628: mov    esi,0x10
    0x21ff62d: mov    rdi,rbx
    0x21ff630: call   QWORD PTR [rax+0xf0]
    0x21ff636: movzx  esi,al
    0x21ff639: mov    rdi,r14
    0x21ff63c: call   1e8b720 <GameCore::Definition::Improvement::SetIsEnforceTerrain(bool)@plt>
    0x21ff641: mov    rax,QWORD PTR [rbx]
    0x21ff644: mov    esi,0x11
    0x21ff649: mov    rdi,rbx
    0x21ff64c: call   QWORD PTR [rax+0xf0]
    0x21ff652: movzx  esi,al
    0x21ff655: mov    rdi,r14
    0x21ff658: call   1e04b80 <GameCore::Definition::Improvement::SetIsGoody(bool)@plt>
    0x21ff65d: mov    rax,QWORD PTR [rbx]
    0x21ff660: mov    esi,0x12
    0x21ff665: mov    rdi,rbx
    0x21ff668: call   QWORD PTR [rax+0xf0]
    0x21ff66e: movzx  esi,al
    0x21ff671: mov    rdi,r14
    0x21ff674: call   1f0f880 <GameCore::Definition::Improvement::SetIsGoodyNotify(bool)@plt>
    0x21ff679: mov    rax,QWORD PTR [rbx]
    0x21ff67c: mov    esi,0x13
    0x21ff681: mov    rdi,rbx
    0x21ff684: call   QWORD PTR [rax+0xd0]
    0x21ff68a: cmp    eax,0x5
    0x21ff68d: jne    21ff6a9
    0x21ff68f: mov    QWORD PTR [rsp],0x0
    0x21ff697: lea    r15,[rsp+0x8]
    0x21ff69c: mov    rsi,rsp
    0x21ff69f: mov    rdi,r15
    0x21ff6a2: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ff6a7: jmp    21ff6cd
    0x21ff6a9: mov    rax,QWORD PTR [rbx]
    0x21ff6ac: mov    esi,0x13
    0x21ff6b1: mov    rdi,rbx
    0x21ff6b4: call   QWORD PTR [rax+0xf8]
    0x21ff6ba: mov    DWORD PTR [rsp],eax
    0x21ff6bd: lea    r15,[rsp+0x8]
    0x21ff6c2: mov    rsi,rsp
    0x21ff6c5: mov    rdi,r15
    0x21ff6c8: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ff6cd: mov    rdi,r14
    0x21ff6d0: mov    rsi,r15
    0x21ff6d3: call   1eaca60 <GameCore::Definition::Improvement::SetGoodyRange(GameCore::Optional<int> const&)@plt>
    0x21ff6d8: mov    rax,QWORD PTR [rbx]
    0x21ff6db: mov    esi,0x14
    0x21ff6e0: mov    rdi,rbx
    0x21ff6e3: call   QWORD PTR [rax+0xf8]
    0x21ff6e9: mov    rdi,r14
    0x21ff6ec: mov    esi,eax
    0x21ff6ee: call   1e90b70 <GameCore::Definition::Improvement::SetGrantFortification(int)@plt>
    0x21ff6f3: mov    rax,QWORD PTR [rbx]
    0x21ff6f6: mov    esi,0x15
    0x21ff6fb: mov    rdi,rbx
    0x21ff6fe: call   QWORD PTR [rax+0xf8]
    0x21ff704: mov    rdi,r14
    0x21ff707: mov    esi,eax
    0x21ff709: call   1f278d0 <GameCore::Definition::Improvement::SetHousing(int)@plt>
    0x21ff70e: mov    rax,QWORD PTR [rbx]
    0x21ff711: mov    esi,0x16
    0x21ff716: mov    rdi,rbx
    0x21ff719: call   QWORD PTR [rax+0xe8]
    0x21ff71f: mov    rdi,r14
    0x21ff722: mov    rsi,rax
    0x21ff725: call   1e22bf0 <GameCore::Definition::Improvement::SetIcon(char const*)@plt>
    0x21ff72a: mov    rax,QWORD PTR [rbx]
    0x21ff72d: mov    esi,0x17
    0x21ff732: mov    rdi,rbx
    0x21ff735: call   QWORD PTR [rax+0xd0]
    0x21ff73b: cmp    eax,0x5
    0x21ff73e: jne    21ff747
    0x21ff740: xor    esi,esi
    0x21ff742: mov    rdi,r14
    0x21ff745: jmp    21ff75e
    0x21ff747: mov    rax,QWORD PTR [rbx]
    0x21ff74a: mov    esi,0x17
    0x21ff74f: mov    rdi,rbx
    0x21ff752: call   QWORD PTR [rax+0xe8]
    0x21ff758: mov    rdi,r14
    0x21ff75b: mov    rsi,rax
    0x21ff75e: call   1e2fb30 <GameCore::Definition::Improvement::SetImprovementOnRemove(char const*)@plt>
    0x21ff763: mov    rax,QWORD PTR [rbx]
    0x21ff766: mov    esi,0x18
    0x21ff76b: mov    rdi,rbx
    0x21ff76e: call   QWORD PTR [rax+0xe8]
    0x21ff774: mov    rdi,r14
    0x21ff777: mov    rsi,rax
    0x21ff77a: call   1e3a810 <GameCore::Definition::Improvement::SetImprovementType(char const*)@plt>
    0x21ff77f: mov    rax,QWORD PTR [rbx]
    0x21ff782: mov    esi,0x19
    0x21ff787: mov    rdi,rbx
    0x21ff78a: call   QWORD PTR [rax+0xd0]
    0x21ff790: cmp    eax,0x5
    0x21ff793: jne    21ff7af
    0x21ff795: mov    QWORD PTR [rsp],0x0
    0x21ff79d: lea    r15,[rsp+0x8]
    0x21ff7a2: mov    rsi,rsp
    0x21ff7a5: mov    rdi,r15
    0x21ff7a8: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ff7ad: jmp    21ff7d3
    0x21ff7af: mov    rax,QWORD PTR [rbx]
    0x21ff7b2: mov    esi,0x19
    0x21ff7b7: mov    rdi,rbx
    0x21ff7ba: call   QWORD PTR [rax+0xf8]
    0x21ff7c0: mov    DWORD PTR [rsp],eax
    0x21ff7c3: lea    r15,[rsp+0x8]
    0x21ff7c8: mov    rsi,rsp
    0x21ff7cb: mov    rdi,r15
    0x21ff7ce: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ff7d3: mov    rdi,r14
    0x21ff7d6: mov    rsi,r15
    0x21ff7d9: call   1ed8100 <GameCore::Definition::Improvement::SetMinimumAppeal(GameCore::Optional<int> const&)@plt>
    0x21ff7de: mov    rax,QWORD PTR [rbx]
    0x21ff7e1: mov    esi,0x1a
    0x21ff7e6: mov    rdi,rbx
    0x21ff7e9: call   QWORD PTR [rax+0xf8]
    0x21ff7ef: mov    rdi,r14
    0x21ff7f2: mov    esi,eax
    0x21ff7f4: call   1f720e0 <GameCore::Definition::Improvement::SetMovementChange(int)@plt>
    0x21ff7f9: mov    rax,QWORD PTR [rbx]
    0x21ff7fc: mov    esi,0x1b
    0x21ff801: mov    rdi,rbx
    0x21ff804: call   QWORD PTR [rax+0xe8]
    0x21ff80a: mov    rdi,r14
    0x21ff80d: mov    rsi,rax
    0x21ff810: call   1f39c70 <GameCore::Definition::Improvement::SetName(char const*)@plt>
    0x21ff815: mov    rax,QWORD PTR [rbx]
    0x21ff818: mov    esi,0x1c
    0x21ff81d: mov    rdi,rbx
    0x21ff820: call   QWORD PTR [rax+0xf0]
    0x21ff826: movzx  esi,al
    0x21ff829: mov    rdi,r14
    0x21ff82c: call   1f381f0 <GameCore::Definition::Improvement::SetIsNoAdjacentSpecialtyDistrict(bool)@plt>
    0x21ff831: mov    rax,QWORD PTR [rbx]
    0x21ff834: mov    esi,0x1d
    0x21ff839: mov    rdi,rbx
    0x21ff83c: call   QWORD PTR [rax+0xf0]
    0x21ff842: movzx  esi,al
    0x21ff845: mov    rdi,r14
    0x21ff848: call   1ead7d0 <GameCore::Definition::Improvement::SetIsOnePerCity(bool)@plt>
    0x21ff84d: mov    rax,QWORD PTR [rbx]
    0x21ff850: mov    esi,0x1e
    0x21ff855: mov    rdi,rbx
    0x21ff858: call   QWORD PTR [rax+0xf0]
    0x21ff85e: movzx  esi,al
    0x21ff861: mov    rdi,r14
    0x21ff864: call   1f03170 <GameCore::Definition::Improvement::SetIsOnlyOpenBorders(bool)@plt>
    0x21ff869: mov    rax,QWORD PTR [rbx]
    0x21ff86c: mov    esi,0x1f
    0x21ff871: mov    rdi,rbx
    0x21ff874: call   QWORD PTR [rax+0xf8]
    0x21ff87a: mov    rdi,r14
    0x21ff87d: mov    esi,eax
    0x21ff87f: call   1e663e0 <GameCore::Definition::Improvement::SetPlunderAmount(int)@plt>
    0x21ff884: mov    rax,QWORD PTR [rbx]
    0x21ff887: mov    esi,0x20
    0x21ff88c: mov    rdi,rbx
    0x21ff88f: call   QWORD PTR [rax+0xe8]
    0x21ff895: mov    rdi,r14
    0x21ff898: mov    rsi,rax
    0x21ff89b: call   1ebb6d0 <GameCore::Definition::Improvement::SetPlunderType(char const*)@plt>
    0x21ff8a0: mov    rax,QWORD PTR [rbx]
    0x21ff8a3: mov    esi,0x21
    0x21ff8a8: mov    rdi,rbx
    0x21ff8ab: call   QWORD PTR [rax+0xd0]
    0x21ff8b1: cmp    eax,0x5
    0x21ff8b4: jne    21ff8bd
    0x21ff8b6: xor    esi,esi
    0x21ff8b8: mov    rdi,r14
    0x21ff8bb: jmp    21ff8d4
    0x21ff8bd: mov    rax,QWORD PTR [rbx]
    0x21ff8c0: mov    esi,0x21
    0x21ff8c5: mov    rdi,rbx
    0x21ff8c8: call   QWORD PTR [rax+0xe8]
    0x21ff8ce: mov    rdi,r14
    0x21ff8d1: mov    rsi,rax
    0x21ff8d4: call   1efeca0 <GameCore::Definition::Improvement::SetPrereqCivic(char const*)@plt>
    0x21ff8d9: mov    rax,QWORD PTR [rbx]
    0x21ff8dc: mov    esi,0x22
    0x21ff8e1: mov    rdi,rbx
    0x21ff8e4: call   QWORD PTR [rax+0xd0]
    0x21ff8ea: cmp    eax,0x5
    0x21ff8ed: jne    21ff8f6
    0x21ff8ef: xor    esi,esi
    0x21ff8f1: mov    rdi,r14
    0x21ff8f4: jmp    21ff90d
    0x21ff8f6: mov    rax,QWORD PTR [rbx]
    0x21ff8f9: mov    esi,0x22
    0x21ff8fe: mov    rdi,rbx
    0x21ff901: call   QWORD PTR [rax+0xe8]
    0x21ff907: mov    rdi,r14
    0x21ff90a: mov    rsi,rax
    0x21ff90d: call   1f40fa0 <GameCore::Definition::Improvement::SetPrereqTech(char const*)@plt>
    0x21ff912: mov    rax,QWORD PTR [rbx]
    0x21ff915: mov    esi,0x23
    0x21ff91a: mov    rdi,rbx
    0x21ff91d: call   QWORD PTR [rax+0xf8]
    0x21ff923: mov    rdi,r14
    0x21ff926: mov    esi,eax
    0x21ff928: call   1f99580 <GameCore::Definition::Improvement::SetReligiousUnitHealRate(int)@plt>
    0x21ff92d: mov    rax,QWORD PTR [rbx]
    0x21ff930: mov    esi,0x24
    0x21ff935: mov    rdi,rbx
    0x21ff938: call   QWORD PTR [rax+0xf0]
    0x21ff93e: movzx  esi,al
    0x21ff941: mov    rdi,r14
    0x21ff944: call   1f562c0 <GameCore::Definition::Improvement::SetIsRemovable(bool)@plt>
    0x21ff949: mov    rax,QWORD PTR [rbx]
    0x21ff94c: mov    esi,0x25
    0x21ff951: mov    rdi,rbx
    0x21ff954: call   QWORD PTR [rax+0xf0]
    0x21ff95a: movzx  esi,al
    0x21ff95d: mov    rdi,r14
    0x21ff960: call   1f38b90 <GameCore::Definition::Improvement::SetIsRemoveOnEntry(bool)@plt>
    0x21ff965: mov    rax,QWORD PTR [rbx]
    0x21ff968: mov    esi,0x26
    0x21ff96d: mov    rdi,rbx
    0x21ff970: call   QWORD PTR [rax+0xf0]
    0x21ff976: movzx  esi,al
    0x21ff979: mov    rdi,r14
    0x21ff97c: call   1e9e670 <GameCore::Definition::Improvement::SetIsRequiresAdjacentBonusOrLuxury(bool)@plt>
    0x21ff981: mov    rax,QWORD PTR [rbx]
    0x21ff984: mov    esi,0x27
    0x21ff989: mov    rdi,rbx
    0x21ff98c: call   QWORD PTR [rax+0xf0]
    0x21ff992: movzx  esi,al
    0x21ff995: mov    rdi,r14
    0x21ff998: call   1e754d0 <GameCore::Definition::Improvement::SetIsRequiresAdjacentLuxury(bool)@plt>
    0x21ff99d: mov    rax,QWORD PTR [rbx]
    0x21ff9a0: mov    esi,0x28
    0x21ff9a5: mov    rdi,rbx
    0x21ff9a8: call   QWORD PTR [rax+0xf8]
    0x21ff9ae: mov    rdi,r14
    0x21ff9b1: mov    esi,eax
    0x21ff9b3: call   1e68b40 <GameCore::Definition::Improvement::SetRequiresRiver(int)@plt>
    0x21ff9b8: mov    rax,QWORD PTR [rbx]
    0x21ff9bb: mov    esi,0x29
    0x21ff9c0: mov    rdi,rbx
    0x21ff9c3: call   QWORD PTR [rax+0xf0]
    0x21ff9c9: movzx  esi,al
    0x21ff9cc: mov    rdi,r14
    0x21ff9cf: call   1eab0f0 <GameCore::Definition::Improvement::SetIsSameAdjacentValid(bool)@plt>
    0x21ff9d4: mov    rax,QWORD PTR [rbx]
    0x21ff9d7: mov    esi,0x2a
    0x21ff9dc: mov    rdi,rbx
    0x21ff9df: call   QWORD PTR [rax+0xd0]
    0x21ff9e5: cmp    eax,0x5
    0x21ff9e8: jne    21ffa04
    0x21ff9ea: mov    QWORD PTR [rsp],0x0
    0x21ff9f2: lea    r15,[rsp+0x8]
    0x21ff9f7: mov    rsi,rsp
    0x21ff9fa: mov    rdi,r15
    0x21ff9fd: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ffa02: jmp    21ffa28
    0x21ffa04: mov    rax,QWORD PTR [rbx]
    0x21ffa07: mov    esi,0x2a
    0x21ffa0c: mov    rdi,rbx
    0x21ffa0f: call   QWORD PTR [rax+0xf8]
    0x21ffa15: mov    DWORD PTR [rsp],eax
    0x21ffa18: lea    r15,[rsp+0x8]
    0x21ffa1d: mov    rsi,rsp
    0x21ffa20: mov    rdi,r15
    0x21ffa23: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ffa28: mov    rdi,r14
    0x21ffa2b: mov    rsi,r15
    0x21ffa2e: call   1f5e3c0 <GameCore::Definition::Improvement::SetTilesPerGoody(GameCore::Optional<int> const&)@plt>
    0x21ffa33: mov    rax,QWORD PTR [rbx]
    0x21ffa36: mov    esi,0x2b
    0x21ffa3b: mov    rdi,rbx
    0x21ffa3e: call   QWORD PTR [rax+0xf8]
    0x21ffa44: mov    rdi,r14
    0x21ffa47: mov    esi,eax
    0x21ffa49: call   1e19480 <GameCore::Definition::Improvement::SetTilesRequired(int)@plt>
    0x21ffa4e: mov    rax,QWORD PTR [rbx]
    0x21ffa51: mov    esi,0x2c
    0x21ffa56: mov    rdi,rbx
    0x21ffa59: call   QWORD PTR [rax+0xd0]
    0x21ffa5f: cmp    eax,0x5
    0x21ffa62: jne    21ffa6b
    0x21ffa64: xor    esi,esi
    0x21ffa66: mov    rdi,r14
    0x21ffa69: jmp    21ffa82
    0x21ffa6b: mov    rax,QWORD PTR [rbx]
    0x21ffa6e: mov    esi,0x2c
    0x21ffa73: mov    rdi,rbx
    0x21ffa76: call   QWORD PTR [rax+0xe8]
    0x21ffa7c: mov    rdi,r14
    0x21ffa7f: mov    rsi,rax
    0x21ffa82: call   1f34e20 <GameCore::Definition::Improvement::SetTraitType(char const*)@plt>
    0x21ffa87: mov    rax,QWORD PTR [rbx]
    0x21ffa8a: mov    esi,0x2d
    0x21ffa8f: mov    rdi,rbx
    0x21ffa92: call   QWORD PTR [rax+0xf8]
    0x21ffa98: mov    rdi,r14
    0x21ffa9b: mov    esi,eax
    0x21ffa9d: call   1e028f0 <GameCore::Definition::Improvement::SetValidAdjacentTerrainAmount(int)@plt>
    0x21ffaa2: mov    rax,QWORD PTR [rbx]
    0x21ffaa5: mov    esi,0x2e
    0x21ffaaa: mov    rdi,rbx
    0x21ffaad: call   QWORD PTR [rax+0xf8]
    0x21ffab3: mov    rdi,r14
    0x21ffab6: mov    esi,eax
    0x21ffab8: call   1f4adf0 <GameCore::Definition::Improvement::SetWeaponSlots(int)@plt>
    0x21ffabd: mov    rax,QWORD PTR [rbx]
    0x21ffac0: mov    esi,0x2f
    0x21ffac5: mov    rdi,rbx
    0x21ffac8: call   QWORD PTR [rax+0xf0]
    0x21fface: movzx  esi,al
    0x21ffad1: mov    rdi,r14
    0x21ffad4: call   1e79a50 <GameCore::Definition::Improvement::SetIsWorkable(bool)@plt>
    0x21ffad9: mov    rax,QWORD PTR [rbx]
    0x21ffadc: mov    esi,0x30
    0x21ffae1: mov    rdi,rbx
    0x21ffae4: call   QWORD PTR [rax+0xd0]
    0x21ffaea: cmp    eax,0x5
    0x21ffaed: jne    21ffaf6
    0x21ffaef: xor    esi,esi
    0x21ffaf1: mov    rdi,r14
    0x21ffaf4: jmp    21ffb0d
    0x21ffaf6: mov    rax,QWORD PTR [rbx]
    0x21ffaf9: mov    esi,0x30
    0x21ffafe: mov    rdi,rbx
    0x21ffb01: call   QWORD PTR [rax+0xe8]
    0x21ffb07: mov    rdi,r14
    0x21ffb0a: mov    rsi,rax
    0x21ffb0d: call   1ef5b80 <GameCore::Definition::Improvement::SetYieldFromAppeal(char const*)@plt>
    0x21ffb12: mov    rax,QWORD PTR [rbx]
    0x21ffb15: mov    esi,0x31
    0x21ffb1a: mov    rdi,rbx
    0x21ffb1d: call   QWORD PTR [rax+0xf8]
    0x21ffb23: mov    rdi,r14
    0x21ffb26: mov    esi,eax
    0x21ffb28: call   1f89fd0 <GameCore::Definition::Improvement::SetYieldFromAppealPercent(int)@plt>
    0x21ffb2d: mov    rax,r14
    0x21ffb30: add    rsp,0x10
    0x21ffb34: pop    rbx
    0x21ffb35: pop    r14
    0x21ffb37: pop    r15
    0x21ffb39: ret
    0x21ffb3a: mov    rbx,rax
    0x21ffb3d: mov    rdi,r14
    0x21ffb40: call   1e79f60 <operator delete(void*)@plt>
    0x21ffb45: mov    rdi,rbx
    0x21ffb48: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ff420";
}
// XP2 pending 0x21ffb50
const char * GameCore::Definition::ImprovementCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ffb50: lea    rax,[rip+0xc3d214]        # 2e3cd6b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x714b>
    0x21ffb57: ret
    */
    throw "TODO: reconstruct 0x21ffb50";
}
// XP2 pending 0x21ffb60
const char * GameCore::Definition::ImprovementCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ffb60: lea    rax,[rip+0xc3d226]        # 2e3cd8d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x716d>
    0x21ffb67: ret
    */
    throw "TODO: reconstruct 0x21ffb60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder
// XP2 pending 0x2297390
const char * GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297390: lea    rax,[rip+0xbb7bac]        # 2e4ef43 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19323>
    0x2297397: ret
    */
    throw "TODO: reconstruct 0x2297390";
}
// XP2 pending 0x2297420
void GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature) {
    /* XP2 assembly
    0x2297420: jmp    1f411e0 <GameCore::Definition::Improvement::SetInvalidAdjacentFeature(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&&)@plt>
    */
    throw "TODO: reconstruct 0x2297420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder
// XP2 pending 0x2297710
const char * GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297710: lea    rax,[rip+0xbb78dd]        # 2e4eff4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x193d4>
    0x2297717: ret
    */
    throw "TODO: reconstruct 0x2297710";
}
// XP2 pending 0x2297720
void GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2297720: jmp    1e6f4d0 <GameCore::Definition::Improvement::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2297720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder
// XP2 pending 0x2297740
const char * GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297740: lea    rax,[rip+0xbb793f]        # 2e4f086 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19466>
    0x2297747: ret
    */
    throw "TODO: reconstruct 0x2297740";
}
// XP2 pending 0x2297750
void GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2297750: jmp    1e79eb0 <GameCore::Definition::Improvement::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x2297750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementTourismCollectionPropertyBuilder
// XP2 pending 0x2297770
const char * GameCore::Definition::ImprovementTourismCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297770: lea    rax,[rip+0xbb79ab]        # 2e4f122 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19502>
    0x2297777: ret
    */
    throw "TODO: reconstruct 0x2297770";
}
// XP2 pending 0x2297780
void GameCore::Definition::ImprovementTourismCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection) {
    /* XP2 assembly
    0x2297780: jmp    1e64610 <GameCore::Definition::Improvement::SetTourismCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>&&)@plt>
    */
    throw "TODO: reconstruct 0x2297780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementTraitReferencePropertyBuilder
// XP2 pending 0x22977a0
const char * GameCore::Definition::ImprovementTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22977a0: lea    rax,[rip+0xbb7a1c]        # 2e4f1c3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x195a3>
    0x22977a7: ret
    */
    throw "TODO: reconstruct 0x22977a0";
}
// XP2 pending 0x22977b0
void GameCore::Definition::ImprovementTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x22977b0: jmp    1e4ced0 <GameCore::Definition::Improvement::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    throw "TODO: reconstruct 0x22977b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder
// XP2 pending 0x22977d0
const char * GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22977d0: lea    rax,[rip+0xbb7a7c]        # 2e4f253 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19633>
    0x22977d7: ret
    */
    throw "TODO: reconstruct 0x22977d0";
}
// XP2 pending 0x2297860
void GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources) {
    /* XP2 assembly
    0x2297860: jmp    1e88630 <GameCore::Definition::Improvement::SetValidAdjacentResources(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&&)@plt>
    */
    throw "TODO: reconstruct 0x2297860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder
// XP2 pending 0x2297b50
const char * GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297b50: lea    rax,[rip+0xbb77ac]        # 2e4f303 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x196e3>
    0x2297b57: ret
    */
    throw "TODO: reconstruct 0x2297b50";
}
// XP2 pending 0x2297be0
void GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains) {
    /* XP2 assembly
    0x2297be0: jmp    1f78a90 <GameCore::Definition::Improvement::SetValidAdjacentTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x2297be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder
// XP2 pending 0x2297ed0
const char * GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297ed0: lea    rax,[rip+0xbb74db]        # 2e4f3b2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19792>
    0x2297ed7: ret
    */
    throw "TODO: reconstruct 0x2297ed0";
}
// XP2 pending 0x2297f60
void GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits) {
    /* XP2 assembly
    0x2297f60: jmp    1ee9d70 <GameCore::Definition::Improvement::SetValidBuildUnits(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>&&)@plt>
    */
    throw "TODO: reconstruct 0x2297f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidFeaturesPropertyBuilder
// XP2 pending 0x2298250
const char * GameCore::Definition::ImprovementValidFeaturesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298250: lea    rax,[rip+0xbb7204]        # 2e4f45b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1983b>
    0x2298257: ret
    */
    throw "TODO: reconstruct 0x2298250";
}
// XP2 pending 0x2298260
void GameCore::Definition::ImprovementValidFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::FeatureReferenceCollection && validFeatures) {
    /* XP2 assembly
    0x2298260: jmp    1e1a8f0 <GameCore::Definition::Improvement::SetValidFeatures(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    throw "TODO: reconstruct 0x2298260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidResourcesPropertyBuilder
// XP2 pending 0x2298280
const char * GameCore::Definition::ImprovementValidResourcesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298280: lea    rax,[rip+0xbb72b8]        # 2e4f53f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1991f>
    0x2298287: ret
    */
    throw "TODO: reconstruct 0x2298280";
}
// XP2 pending 0x2298310
void GameCore::Definition::ImprovementValidResourcesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidResourceReferenceCollection && validResources) {
    /* XP2 assembly
    0x2298310: jmp    1effb00 <GameCore::Definition::Improvement::SetValidResources(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>&&)@plt>
    */
    throw "TODO: reconstruct 0x2298310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidTerrainsPropertyBuilder
// XP2 pending 0x2298600
const char * GameCore::Definition::ImprovementValidTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298600: lea    rax,[rip+0xbb6fe0]        # 2e4f5e7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x199c7>
    0x2298607: ret
    */
    throw "TODO: reconstruct 0x2298600";
}
// XP2 pending 0x2298610
void GameCore::Definition::ImprovementValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x2298610: jmp    1f628e0 <GameCore::Definition::Improvement::SetValidTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x2298610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementYieldChangesPropertyBuilder
// XP2 pending 0x2298630
const char * GameCore::Definition::ImprovementYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298630: lea    rax,[rip+0xbb7094]        # 2e4f6cb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19aab>
    0x2298637: ret
    */
    throw "TODO: reconstruct 0x2298630";
}
// XP2 pending 0x22986c0
void GameCore::Definition::ImprovementYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x22986c0: jmp    1e59040 <GameCore::Definition::Improvement::SetYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x22986c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder
// XP2 pending 0x22989b0
const char * GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22989b0: lea    rax,[rip+0xbb6dba]        # 2e4f771 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19b51>
    0x22989b7: ret
    */
    throw "TODO: reconstruct 0x22989b0";
}
// XP2 pending 0x22989c0
void GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Yield * yieldFromAppealReference) {
    /* XP2 assembly
    0x22989c0: jmp    1e87480 <GameCore::Definition::Improvement::SetYieldFromAppealReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x22989c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement
// XP2 pending 0x223a0a0
GameCore::Definition::Improvement::Improvement() {
    /* XP2 assembly
    0x223a0a0: push   rbp
    0x223a0a1: push   r15
    0x223a0a3: push   r14
    0x223a0a5: push   r13
    0x223a0a7: push   r12
    0x223a0a9: push   rbx
    0x223a0aa: sub    rsp,0x38
    0x223a0ae: mov    rbx,rdi
    0x223a0b1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223a0b6: mov    rax,QWORD PTR [rip+0x18cc2db]        # 3b06398 <vtable for GameCore::Definition::Improvement+0xe09b0>
    0x223a0bd: add    rax,0x10
    0x223a0c1: mov    QWORD PTR [rbx],rax
    0x223a0c4: lea    rdi,[rbx+0x64]
    0x223a0c8: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223a0cd: lea    rdi,[rbx+0x6c]
    0x223a0d1: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223a0d6: lea    rdi,[rbx+0x74]
    0x223a0da: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223a0df: mov    rbp,rbx
    0x223a0e2: sub    rbp,0xffffffffffffff80
    0x223a0e6: mov    rdi,rbp
    0x223a0e9: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a0ee: mov    QWORD PTR [rsp+0x30],rbp
    0x223a0f3: lea    r15,[rbx+0x88]
    0x223a0fa: mov    rdi,r15
    0x223a0fd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a102: lea    r14,[rbx+0x90]
    0x223a109: mov    rdi,r14
    0x223a10c: mov    QWORD PTR [rsp+0x28],r15
    0x223a111: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a116: lea    r12,[rbx+0x98]
    0x223a11d: mov    rdi,r12
    0x223a120: mov    QWORD PTR [rsp+0x20],r14
    0x223a125: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a12a: lea    rbp,[rbx+0xa0]
    0x223a131: mov    rdi,rbp
    0x223a134: mov    QWORD PTR [rsp+0x18],r12
    0x223a139: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a13e: mov    QWORD PTR [rsp+0x10],rbp
    0x223a143: lea    rbp,[rbx+0xa8]
    0x223a14a: mov    rdi,rbp
    0x223a14d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a152: mov    QWORD PTR [rsp+0x8],rbp
    0x223a157: lea    r12,[rbx+0xb8]
    0x223a15e: mov    rdi,r12
    0x223a161: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a166: lea    r13,[rbx+0xc8]
    0x223a16d: mov    rdi,r13
    0x223a170: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a175: lea    rbp,[rbx+0xd8]
    0x223a17c: mov    rdi,rbp
    0x223a17f: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a184: lea    r15,[rbx+0xe8]
    0x223a18b: mov    rdi,r15
    0x223a18e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a193: lea    rdi,[rbx+0xf8]
    0x223a19a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a19f: lea    rdi,[rbx+0x110]
    0x223a1a6: call   1f8e7a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::DefinitionReferenceCollection()@plt>
    0x223a1ab: lea    rdi,[rbx+0x128]
    0x223a1b2: call   1f89f40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::DefinitionReferenceCollection()@plt>
    0x223a1b7: lea    rdi,[rbx+0x140]
    0x223a1be: call   1e05270 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::DefinitionReferenceCollection()@plt>
    0x223a1c3: lea    rdi,[rbx+0x168]
    0x223a1ca: call   1ea21f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::DefinitionReferenceCollection()@plt>
    0x223a1cf: lea    rdi,[rbx+0x188]
    0x223a1d6: call   1f35970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::DefinitionReferenceCollection()@plt>
    0x223a1db: lea    rdi,[rbx+0x1a0]
    0x223a1e2: call   1e7eb80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::DefinitionReferenceCollection()@plt>
    0x223a1e7: lea    rdi,[rbx+0x1b8]
    0x223a1ee: call   1e3a580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::DefinitionReferenceCollection()@plt>
    0x223a1f3: lea    rdi,[rbx+0x1d0]
    0x223a1fa: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x223a1ff: lea    rdi,[rbx+0x1e8]
    0x223a206: call   1f3e900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::DefinitionReferenceCollection()@plt>
    0x223a20b: lea    rdi,[rbx+0x200]
    0x223a212: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x223a217: add    rbx,0x218
    0x223a21e: mov    rdi,rbx
    0x223a221: add    rsp,0x38
    0x223a225: pop    rbx
    0x223a226: pop    r12
    0x223a228: pop    r13
    0x223a22a: pop    r14
    0x223a22c: pop    r15
    0x223a22e: pop    rbp
    0x223a22f: jmp    1f15960 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::DefinitionReferenceCollection()@plt>
    0x223a234: mov    r14,rax
    0x223a237: mov    rdi,r15
    0x223a23a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a23f: jmp    223a244
    0x223a241: mov    r14,rax
    0x223a244: mov    rdi,rbp
    0x223a247: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a24c: jmp    223a251
    0x223a24e: mov    r14,rax
    0x223a251: mov    rdi,r13
    0x223a254: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a259: jmp    223a25e
    0x223a25b: mov    r14,rax
    0x223a25e: mov    rdi,r12
    0x223a261: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a266: jmp    223a26b
    0x223a268: mov    r14,rax
    0x223a26b: mov    rdi,QWORD PTR [rsp+0x8]
    0x223a270: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a275: mov    rdi,QWORD PTR [rsp+0x10]
    0x223a27a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a27f: mov    rdi,QWORD PTR [rsp+0x18]
    0x223a284: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a289: mov    rdi,QWORD PTR [rsp+0x20]
    0x223a28e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a293: mov    rdi,QWORD PTR [rsp+0x28]
    0x223a298: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a29d: mov    rdi,QWORD PTR [rsp+0x30]
    0x223a2a2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a2a7: mov    rdi,rbx
    0x223a2aa: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223a2af: mov    rdi,r14
    0x223a2b2: call   1f76d40 <_Unwind_Resume@plt>
    0x223a2b7: mov    r14,rax
    0x223a2ba: jmp    223a275
    0x223a2bc: mov    r14,rax
    0x223a2bf: jmp    223a27f
    0x223a2c1: mov    r14,rax
    0x223a2c4: jmp    223a289
    0x223a2c6: mov    r14,rax
    0x223a2c9: jmp    223a293
    0x223a2cb: mov    r14,rax
    0x223a2ce: jmp    223a29d
    0x223a2d0: mov    r14,rax
    0x223a2d3: jmp    223a2a7
    */
    throw "TODO: reconstruct 0x223a0a0";
}
// XP2 pending 0x227d350
GameCore::Definition::Improvement::~Improvement() {
    /* XP2 assembly
    0x227d350: push   rbx
    0x227d351: mov    rbx,rdi
    0x227d354: mov    rax,QWORD PTR [rip+0x188903d]        # 3b06398 <vtable for GameCore::Definition::Improvement+0xe09b0>
    0x227d35b: add    rax,0x10
    0x227d35f: mov    QWORD PTR [rbx],rax
    0x227d362: lea    rdi,[rbx+0x218]
    0x227d369: call   1f334c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x227d36e: lea    rdi,[rbx+0x200]
    0x227d375: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227d37a: lea    rdi,[rbx+0x1e8]
    0x227d381: call   1e18170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::~DefinitionReferenceCollection()@plt>
    0x227d386: lea    rdi,[rbx+0x1d0]
    0x227d38d: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x227d392: lea    rdi,[rbx+0x1b8]
    0x227d399: call   1ee7f50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::~DefinitionReferenceCollection()@plt>
    0x227d39e: lea    rdi,[rbx+0x1a0]
    0x227d3a5: call   1e4ef10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::~DefinitionReferenceCollection()@plt>
    0x227d3aa: lea    rdi,[rbx+0x188]
    0x227d3b1: call   1e3a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::~DefinitionReferenceCollection()@plt>
    0x227d3b6: lea    rdi,[rbx+0x168]
    0x227d3bd: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x227d3c2: lea    rdi,[rbx+0x140]
    0x227d3c9: call   1fb0500 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::~DefinitionReferenceCollection()@plt>
    0x227d3ce: lea    rdi,[rbx+0x128]
    0x227d3d5: call   1e0ead0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::~DefinitionReferenceCollection()@plt>
    0x227d3da: lea    rdi,[rbx+0x110]
    0x227d3e1: call   1e465f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::~DefinitionReferenceCollection()@plt>
    0x227d3e6: lea    rdi,[rbx+0xf8]
    0x227d3ed: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d3f2: lea    rdi,[rbx+0xe8]
    0x227d3f9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d3fe: lea    rdi,[rbx+0xd8]
    0x227d405: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d40a: lea    rdi,[rbx+0xc8]
    0x227d411: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d416: lea    rdi,[rbx+0xb8]
    0x227d41d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d422: lea    rdi,[rbx+0xa8]
    0x227d429: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d42e: lea    rdi,[rbx+0xa0]
    0x227d435: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d43a: lea    rdi,[rbx+0x98]
    0x227d441: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d446: lea    rdi,[rbx+0x90]
    0x227d44d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d452: lea    rdi,[rbx+0x88]
    0x227d459: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d45e: mov    rdi,rbx
    0x227d461: sub    rdi,0xffffffffffffff80
    0x227d465: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d46a: mov    rdi,rbx
    0x227d46d: pop    rbx
    0x227d46e: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d350";
}
// XP2 pending 0x227d480
GameCore::Definition::Improvement::~Improvement() {
    /* XP2 assembly
    0x227d480: push   rbx
    0x227d481: mov    rbx,rdi
    0x227d484: call   1e6d770 <GameCore::Definition::Improvement::~Improvement()@plt>
    0x227d489: mov    rdi,rbx
    0x227d48c: pop    rbx
    0x227d48d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d480";
}
// XP2 pending 0x2282070
int32 GameCore::Definition::Improvement::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282070: mov    eax,DWORD PTR [rdi+0x10]
    0x2282073: ret
    */
    throw "TODO: reconstruct 0x2282070";
}
// XP2 pending 0x223a2e0
void GameCore::Definition::Improvement::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223a2e0: mov    DWORD PTR [rdi+0x10],esi
    0x223a2e3: ret
    */
    throw "TODO: reconstruct 0x223a2e0";
}
// XP2 pending 0x22dd8a0
void GameCore::Definition::Improvement::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22dd8a0: mov    DWORD PTR [rdi+0x14],esi
    0x22dd8a3: ret
    */
    throw "TODO: reconstruct 0x22dd8a0";
}
// XP2 pending 0x223a2f0
void GameCore::Definition::Improvement::SetIsAdjacentSeaResource(bool adjacentSeaResource) {
    /* XP2 assembly
    0x223a2f0: mov    eax,DWORD PTR [rdi+0x108]
    0x223a2f6: and    eax,0xfffffffe
    0x223a2f9: or     eax,esi
    0x223a2fb: mov    DWORD PTR [rdi+0x108],eax
    0x223a301: ret
    */
    throw "TODO: reconstruct 0x223a2f0";
}
// XP2 pending 0x223a310
void GameCore::Definition::Improvement::SetIsAdjacentToLand(bool adjacentToLand) {
    /* XP2 assembly
    0x223a310: mov    eax,DWORD PTR [rdi+0x108]
    0x223a316: and    eax,0xfffffffd
    0x223a319: lea    eax,[rax+rsi*2]
    0x223a31c: mov    DWORD PTR [rdi+0x108],eax
    0x223a322: ret
    */
    throw "TODO: reconstruct 0x223a310";
}
// XP2 pending 0x223a330
void GameCore::Definition::Improvement::SetAirSlots(int32 airSlots) {
    /* XP2 assembly
    0x223a330: mov    DWORD PTR [rdi+0x2c],esi
    0x223a333: ret
    */
    throw "TODO: reconstruct 0x223a330";
}
// XP2 pending 0x223a340
void GameCore::Definition::Improvement::SetAppeal(int32 appeal) {
    /* XP2 assembly
    0x223a340: mov    DWORD PTR [rdi+0x30],esi
    0x223a343: ret
    */
    throw "TODO: reconstruct 0x223a340";
}
// XP2 pending 0x223a350
void GameCore::Definition::Improvement::SetIsBarbarianCamp(bool barbarianCamp) {
    /* XP2 assembly
    0x223a350: mov    eax,DWORD PTR [rdi+0x108]
    0x223a356: and    eax,0xfffffffb
    0x223a359: lea    eax,[rax+rsi*4]
    0x223a35c: mov    DWORD PTR [rdi+0x108],eax
    0x223a362: ret
    */
    throw "TODO: reconstruct 0x223a350";
}
// XP2 pending 0x223a370
void GameCore::Definition::Improvement::SetIsBuildable(bool buildable) {
    /* XP2 assembly
    0x223a370: mov    eax,DWORD PTR [rdi+0x108]
    0x223a376: and    eax,0xfffffff7
    0x223a379: lea    eax,[rax+rsi*8]
    0x223a37c: mov    DWORD PTR [rdi+0x108],eax
    0x223a382: ret
    */
    throw "TODO: reconstruct 0x223a370";
}
// XP2 pending 0x223a390
void GameCore::Definition::Improvement::SetIsBuildInLine(bool buildInLine) {
    /* XP2 assembly
    0x223a390: mov    eax,DWORD PTR [rdi+0x108]
    0x223a396: shl    esi,0x4
    0x223a399: and    eax,0xffffffef
    0x223a39c: or     eax,esi
    0x223a39e: mov    DWORD PTR [rdi+0x108],eax
    0x223a3a4: ret
    */
    throw "TODO: reconstruct 0x223a390";
}
// XP2 pending 0x223a3b0
void GameCore::Definition::Improvement::SetIsBuildOnFrontier(bool buildOnFrontier) {
    /* XP2 assembly
    0x223a3b0: mov    eax,DWORD PTR [rdi+0x108]
    0x223a3b6: shl    esi,0x5
    0x223a3b9: and    eax,0xffffffdf
    0x223a3bc: or     eax,esi
    0x223a3be: mov    DWORD PTR [rdi+0x108],eax
    0x223a3c4: ret
    */
    throw "TODO: reconstruct 0x223a3b0";
}
// XP2 pending 0x223a3d0
void GameCore::Definition::Improvement::SetIsCanBuildOutsideTerritory(bool canBuildOutsideTerritory) {
    /* XP2 assembly
    0x223a3d0: mov    eax,DWORD PTR [rdi+0x108]
    0x223a3d6: shl    esi,0x6
    0x223a3d9: and    eax,0xffffffbf
    0x223a3dc: or     eax,esi
    0x223a3de: mov    DWORD PTR [rdi+0x108],eax
    0x223a3e4: ret
    */
    throw "TODO: reconstruct 0x223a3d0";
}
// XP2 pending 0x223a3f0
void GameCore::Definition::Improvement::SetIsCapturable(bool capturable) {
    /* XP2 assembly
    0x223a3f0: mov    eax,0xffffff7f
    0x223a3f5: and    eax,DWORD PTR [rdi+0x108]
    0x223a3fb: shl    esi,0x7
    0x223a3fe: or     eax,esi
    0x223a400: mov    DWORD PTR [rdi+0x108],eax
    0x223a406: ret
    */
    throw "TODO: reconstruct 0x223a3f0";
}
// XP2 pending 0x223a410
void GameCore::Definition::Improvement::SetIsCoast(bool coast) {
    /* XP2 assembly
    0x223a410: mov    eax,0xfffffeff
    0x223a415: and    eax,DWORD PTR [rdi+0x108]
    0x223a41b: shl    esi,0x8
    0x223a41e: or     eax,esi
    0x223a420: mov    DWORD PTR [rdi+0x108],eax
    0x223a426: ret
    */
    throw "TODO: reconstruct 0x223a410";
}
// XP2 pending 0x223a430
void GameCore::Definition::Improvement::SetDefenseModifier(int32 defenseModifier) {
    /* XP2 assembly
    0x223a430: mov    DWORD PTR [rdi+0x34],esi
    0x223a433: ret
    */
    throw "TODO: reconstruct 0x223a430";
}
// XP2 pending 0x21ff060
void GameCore::Definition::Improvement::SetDescription(const char * description) {
    /* XP2 assembly
    0x21ff060: push   r14
    0x21ff062: push   rbx
    0x21ff063: push   rax
    0x21ff064: mov    rbx,rdi
    0x21ff067: test   rsi,rsi
    0x21ff06a: je     21ff099
    0x21ff06c: mov    r14,rsp
    0x21ff06f: mov    rdi,r14
    0x21ff072: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ff077: add    rbx,0xa8
    0x21ff07e: mov    rdi,rbx
    0x21ff081: mov    rsi,r14
    0x21ff084: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ff089: mov    rdi,rsp
    0x21ff08c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff091: add    rsp,0x8
    0x21ff095: pop    rbx
    0x21ff096: pop    r14
    0x21ff098: ret
    0x21ff099: add    rbx,0xa8
    0x21ff0a0: mov    rdi,rbx
    0x21ff0a3: add    rsp,0x8
    0x21ff0a7: pop    rbx
    0x21ff0a8: pop    r14
    0x21ff0aa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ff0af: mov    rbx,rax
    0x21ff0b2: mov    rdi,rsp
    0x21ff0b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff0ba: mov    rdi,rbx
    0x21ff0bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ff060";
}
// XP2 pending 0x223a440
void GameCore::Definition::Improvement::SetDispersalGold(int32 dispersalGold) {
    /* XP2 assembly
    0x223a440: mov    DWORD PTR [rdi+0x38],esi
    0x223a443: ret
    */
    throw "TODO: reconstruct 0x223a440";
}
// XP2 pending 0x21ff0d0
void GameCore::Definition::Improvement::SetDomain(const char * domain) {
    /* XP2 assembly
    0x21ff0d0: push   r14
    0x21ff0d2: push   rbx
    0x21ff0d3: push   rax
    0x21ff0d4: mov    rbx,rsi
    0x21ff0d7: mov    r14,rdi
    0x21ff0da: sub    rdi,0xffffffffffffff80
    0x21ff0de: test   rbx,rbx
    0x21ff0e1: je     21ff0f5
    0x21ff0e3: mov    rsi,rbx
    0x21ff0e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ff0eb: mov    rdi,rbx
    0x21ff0ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ff0f3: jmp    21ff0fc
    0x21ff0f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ff0fa: xor    eax,eax
    0x21ff0fc: mov    DWORD PTR [r14+0x18],eax
    0x21ff100: add    rsp,0x8
    0x21ff104: pop    rbx
    0x21ff105: pop    r14
    0x21ff107: ret
    */
    throw "TODO: reconstruct 0x21ff0d0";
}
// XP2 pending 0x223a450
void GameCore::Definition::Improvement::SetIsEnforceTerrain(bool enforceTerrain) {
    /* XP2 assembly
    0x223a450: mov    eax,0xfffffdff
    0x223a455: and    eax,DWORD PTR [rdi+0x108]
    0x223a45b: shl    esi,0x9
    0x223a45e: or     eax,esi
    0x223a460: mov    DWORD PTR [rdi+0x108],eax
    0x223a466: ret
    */
    throw "TODO: reconstruct 0x223a450";
}
// XP2 pending 0x223a470
void GameCore::Definition::Improvement::SetIsGoody(bool goody) {
    /* XP2 assembly
    0x223a470: mov    eax,0xfffffbff
    0x223a475: and    eax,DWORD PTR [rdi+0x108]
    0x223a47b: shl    esi,0xa
    0x223a47e: or     eax,esi
    0x223a480: mov    DWORD PTR [rdi+0x108],eax
    0x223a486: ret
    */
    throw "TODO: reconstruct 0x223a470";
}
// XP2 pending 0x223a490
void GameCore::Definition::Improvement::SetIsGoodyNotify(bool goodyNotify) {
    /* XP2 assembly
    0x223a490: mov    eax,0xfffff7ff
    0x223a495: and    eax,DWORD PTR [rdi+0x108]
    0x223a49b: shl    esi,0xb
    0x223a49e: or     eax,esi
    0x223a4a0: mov    DWORD PTR [rdi+0x108],eax
    0x223a4a6: ret
    */
    throw "TODO: reconstruct 0x223a490";
}
// XP2 pending 0x223a4b0
void GameCore::Definition::Improvement::SetGoodyRange(const GameCore::Optional<int> & goodyRange) {
    /* XP2 assembly
    0x223a4b0: add    rdi,0x64
    0x223a4b4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x223a4b0";
}
// XP2 pending 0x223a4c0
void GameCore::Definition::Improvement::SetGrantFortification(int32 grantFortification) {
    /* XP2 assembly
    0x223a4c0: mov    DWORD PTR [rdi+0x3c],esi
    0x223a4c3: ret
    */
    throw "TODO: reconstruct 0x223a4c0";
}
// XP2 pending 0x223a4d0
void GameCore::Definition::Improvement::SetHousing(int32 housing) {
    /* XP2 assembly
    0x223a4d0: mov    DWORD PTR [rdi+0x40],esi
    0x223a4d3: ret
    */
    throw "TODO: reconstruct 0x223a4d0";
}
// XP2 pending 0x21ff110
void GameCore::Definition::Improvement::SetIcon(const char * icon) {
    /* XP2 assembly
    0x21ff110: add    rdi,0x88
    0x21ff117: test   rsi,rsi
    0x21ff11a: je     21ff121
    0x21ff11c: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ff121: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ff110";
}
// XP2 pending 0x21ff130
void GameCore::Definition::Improvement::SetImprovementOnRemove(const char * improvementOnRemove) {
    /* XP2 assembly
    0x21ff130: push   r15
    0x21ff132: push   r14
    0x21ff134: push   rbx
    0x21ff135: sub    rsp,0x10
    0x21ff139: mov    rbx,rsi
    0x21ff13c: mov    r14,rdi
    0x21ff13f: test   rbx,rbx
    0x21ff142: je     21ff177
    0x21ff144: lea    r15,[rsp+0x8]
    0x21ff149: mov    rdi,r15
    0x21ff14c: mov    rsi,rbx
    0x21ff14f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ff154: lea    rdi,[r14+0xb8]
    0x21ff15b: mov    rsi,r15
    0x21ff15e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ff163: lea    rdi,[rsp+0x8]
    0x21ff168: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff16d: mov    rdi,rbx
    0x21ff170: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ff175: jmp    21ff185
    0x21ff177: lea    rdi,[r14+0xb8]
    0x21ff17e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ff183: xor    eax,eax
    0x21ff185: mov    DWORD PTR [r14+0x24],eax
    0x21ff189: add    rsp,0x10
    0x21ff18d: pop    rbx
    0x21ff18e: pop    r14
    0x21ff190: pop    r15
    0x21ff192: ret
    0x21ff193: mov    rbx,rax
    0x21ff196: lea    rdi,[rsp+0x8]
    0x21ff19b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff1a0: mov    rdi,rbx
    0x21ff1a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ff130";
}
// XP2 pending 0x21ff1b0
void GameCore::Definition::Improvement::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x21ff1b0: push   r14
    0x21ff1b2: push   rbx
    0x21ff1b3: push   rax
    0x21ff1b4: mov    rbx,rsi
    0x21ff1b7: mov    r14,rdi
    0x21ff1ba: lea    rdi,[r14+0x90]
    0x21ff1c1: test   rbx,rbx
    0x21ff1c4: je     21ff1d8
    0x21ff1c6: mov    rsi,rbx
    0x21ff1c9: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ff1ce: mov    rdi,rbx
    0x21ff1d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ff1d6: jmp    21ff1df
    0x21ff1d8: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ff1dd: xor    eax,eax
    0x21ff1df: mov    DWORD PTR [r14+0x1c],eax
    0x21ff1e3: add    rsp,0x8
    0x21ff1e7: pop    rbx
    0x21ff1e8: pop    r14
    0x21ff1ea: ret
    */
    throw "TODO: reconstruct 0x21ff1b0";
}
// XP2 pending 0x223a4e0
void GameCore::Definition::Improvement::SetMinimumAppeal(const GameCore::Optional<int> & minimumAppeal) {
    /* XP2 assembly
    0x223a4e0: add    rdi,0x6c
    0x223a4e4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x223a4e0";
}
// XP2 pending 0x223a4f0
void GameCore::Definition::Improvement::SetMovementChange(int32 movementChange) {
    /* XP2 assembly
    0x223a4f0: mov    DWORD PTR [rdi+0x44],esi
    0x223a4f3: ret
    */
    throw "TODO: reconstruct 0x223a4f0";
}
// XP2 pending 0x21ff1f0
void GameCore::Definition::Improvement::SetName(const char * name) {
    /* XP2 assembly
    0x21ff1f0: add    rdi,0x98
    0x21ff1f7: test   rsi,rsi
    0x21ff1fa: je     21ff201
    0x21ff1fc: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ff201: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ff1f0";
}
// XP2 pending 0x223a500
void GameCore::Definition::Improvement::SetIsNoAdjacentSpecialtyDistrict(bool noAdjacentSpecialtyDistrict) {
    /* XP2 assembly
    0x223a500: mov    eax,0xffffefff
    0x223a505: and    eax,DWORD PTR [rdi+0x108]
    0x223a50b: shl    esi,0xc
    0x223a50e: or     eax,esi
    0x223a510: mov    DWORD PTR [rdi+0x108],eax
    0x223a516: ret
    */
    throw "TODO: reconstruct 0x223a500";
}
// XP2 pending 0x223a520
void GameCore::Definition::Improvement::SetIsOnePerCity(bool onePerCity) {
    /* XP2 assembly
    0x223a520: mov    eax,0xffffdfff
    0x223a525: and    eax,DWORD PTR [rdi+0x108]
    0x223a52b: shl    esi,0xd
    0x223a52e: or     eax,esi
    0x223a530: mov    DWORD PTR [rdi+0x108],eax
    0x223a536: ret
    */
    throw "TODO: reconstruct 0x223a520";
}
// XP2 pending 0x223a540
void GameCore::Definition::Improvement::SetIsOnlyOpenBorders(bool onlyOpenBorders) {
    /* XP2 assembly
    0x223a540: mov    eax,0xffffbfff
    0x223a545: and    eax,DWORD PTR [rdi+0x108]
    0x223a54b: shl    esi,0xe
    0x223a54e: or     eax,esi
    0x223a550: mov    DWORD PTR [rdi+0x108],eax
    0x223a556: ret
    */
    throw "TODO: reconstruct 0x223a540";
}
// XP2 pending 0x223a560
void GameCore::Definition::Improvement::SetPlunderAmount(int32 plunderAmount) {
    /* XP2 assembly
    0x223a560: mov    DWORD PTR [rdi+0x48],esi
    0x223a563: ret
    */
    throw "TODO: reconstruct 0x223a560";
}
// XP2 pending 0x21ff210
void GameCore::Definition::Improvement::SetPlunderType(const char * plunderType) {
    /* XP2 assembly
    0x21ff210: push   r14
    0x21ff212: push   rbx
    0x21ff213: push   rax
    0x21ff214: mov    rbx,rsi
    0x21ff217: mov    r14,rdi
    0x21ff21a: lea    rdi,[r14+0xa0]
    0x21ff221: test   rbx,rbx
    0x21ff224: je     21ff238
    0x21ff226: mov    rsi,rbx
    0x21ff229: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ff22e: mov    rdi,rbx
    0x21ff231: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ff236: jmp    21ff23f
    0x21ff238: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ff23d: xor    eax,eax
    0x21ff23f: mov    DWORD PTR [r14+0x20],eax
    0x21ff243: add    rsp,0x8
    0x21ff247: pop    rbx
    0x21ff248: pop    r14
    0x21ff24a: ret
    */
    throw "TODO: reconstruct 0x21ff210";
}
// XP2 pending 0x21ff250
void GameCore::Definition::Improvement::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x21ff250: push   r14
    0x21ff252: push   rbx
    0x21ff253: push   rax
    0x21ff254: mov    rbx,rdi
    0x21ff257: test   rsi,rsi
    0x21ff25a: je     21ff289
    0x21ff25c: mov    r14,rsp
    0x21ff25f: mov    rdi,r14
    0x21ff262: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ff267: add    rbx,0xc8
    0x21ff26e: mov    rdi,rbx
    0x21ff271: mov    rsi,r14
    0x21ff274: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ff279: mov    rdi,rsp
    0x21ff27c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff281: add    rsp,0x8
    0x21ff285: pop    rbx
    0x21ff286: pop    r14
    0x21ff288: ret
    0x21ff289: add    rbx,0xc8
    0x21ff290: mov    rdi,rbx
    0x21ff293: add    rsp,0x8
    0x21ff297: pop    rbx
    0x21ff298: pop    r14
    0x21ff29a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ff29f: mov    rbx,rax
    0x21ff2a2: mov    rdi,rsp
    0x21ff2a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff2aa: mov    rdi,rbx
    0x21ff2ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ff250";
}
// XP2 pending 0x21ff2c0
void GameCore::Definition::Improvement::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x21ff2c0: push   r14
    0x21ff2c2: push   rbx
    0x21ff2c3: push   rax
    0x21ff2c4: mov    rbx,rdi
    0x21ff2c7: test   rsi,rsi
    0x21ff2ca: je     21ff2f9
    0x21ff2cc: mov    r14,rsp
    0x21ff2cf: mov    rdi,r14
    0x21ff2d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ff2d7: add    rbx,0xd8
    0x21ff2de: mov    rdi,rbx
    0x21ff2e1: mov    rsi,r14
    0x21ff2e4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ff2e9: mov    rdi,rsp
    0x21ff2ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff2f1: add    rsp,0x8
    0x21ff2f5: pop    rbx
    0x21ff2f6: pop    r14
    0x21ff2f8: ret
    0x21ff2f9: add    rbx,0xd8
    0x21ff300: mov    rdi,rbx
    0x21ff303: add    rsp,0x8
    0x21ff307: pop    rbx
    0x21ff308: pop    r14
    0x21ff30a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ff30f: mov    rbx,rax
    0x21ff312: mov    rdi,rsp
    0x21ff315: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff31a: mov    rdi,rbx
    0x21ff31d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ff2c0";
}
// XP2 pending 0x223a570
void GameCore::Definition::Improvement::SetReligiousUnitHealRate(int32 religiousUnitHealRate) {
    /* XP2 assembly
    0x223a570: mov    DWORD PTR [rdi+0x4c],esi
    0x223a573: ret
    */
    throw "TODO: reconstruct 0x223a570";
}
// XP2 pending 0x223a580
void GameCore::Definition::Improvement::SetIsRemovable(bool removable) {
    /* XP2 assembly
    0x223a580: mov    eax,0xffff7fff
    0x223a585: and    eax,DWORD PTR [rdi+0x108]
    0x223a58b: shl    esi,0xf
    0x223a58e: or     eax,esi
    0x223a590: mov    DWORD PTR [rdi+0x108],eax
    0x223a596: ret
    */
    throw "TODO: reconstruct 0x223a580";
}
// XP2 pending 0x223a5a0
void GameCore::Definition::Improvement::SetIsRemoveOnEntry(bool removeOnEntry) {
    /* XP2 assembly
    0x223a5a0: mov    eax,0xfffeffff
    0x223a5a5: and    eax,DWORD PTR [rdi+0x108]
    0x223a5ab: shl    esi,0x10
    0x223a5ae: or     eax,esi
    0x223a5b0: mov    DWORD PTR [rdi+0x108],eax
    0x223a5b6: ret
    */
    throw "TODO: reconstruct 0x223a5a0";
}
// XP2 pending 0x223a5c0
void GameCore::Definition::Improvement::SetIsRequiresAdjacentBonusOrLuxury(bool requiresAdjacentBonusOrLuxury) {
    /* XP2 assembly
    0x223a5c0: mov    eax,0xfffdffff
    0x223a5c5: and    eax,DWORD PTR [rdi+0x108]
    0x223a5cb: shl    esi,0x11
    0x223a5ce: or     eax,esi
    0x223a5d0: mov    DWORD PTR [rdi+0x108],eax
    0x223a5d6: ret
    */
    throw "TODO: reconstruct 0x223a5c0";
}
// XP2 pending 0x223a5e0
void GameCore::Definition::Improvement::SetIsRequiresAdjacentLuxury(bool requiresAdjacentLuxury) {
    /* XP2 assembly
    0x223a5e0: mov    eax,0xfffbffff
    0x223a5e5: and    eax,DWORD PTR [rdi+0x108]
    0x223a5eb: shl    esi,0x12
    0x223a5ee: or     eax,esi
    0x223a5f0: mov    DWORD PTR [rdi+0x108],eax
    0x223a5f6: ret
    */
    throw "TODO: reconstruct 0x223a5e0";
}
// XP2 pending 0x223a600
void GameCore::Definition::Improvement::SetRequiresRiver(int32 requiresRiver) {
    /* XP2 assembly
    0x223a600: mov    DWORD PTR [rdi+0x50],esi
    0x223a603: ret
    */
    throw "TODO: reconstruct 0x223a600";
}
// XP2 pending 0x223a610
void GameCore::Definition::Improvement::SetIsSameAdjacentValid(bool sameAdjacentValid) {
    /* XP2 assembly
    0x223a610: mov    eax,0xfff7ffff
    0x223a615: and    eax,DWORD PTR [rdi+0x108]
    0x223a61b: shl    esi,0x13
    0x223a61e: or     eax,esi
    0x223a620: mov    DWORD PTR [rdi+0x108],eax
    0x223a626: ret
    */
    throw "TODO: reconstruct 0x223a610";
}
// XP2 pending 0x223a630
void GameCore::Definition::Improvement::SetTilesPerGoody(const GameCore::Optional<int> & tilesPerGoody) {
    /* XP2 assembly
    0x223a630: add    rdi,0x74
    0x223a634: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x223a630";
}
// XP2 pending 0x223a640
void GameCore::Definition::Improvement::SetTilesRequired(int32 tilesRequired) {
    /* XP2 assembly
    0x223a640: mov    DWORD PTR [rdi+0x54],esi
    0x223a643: ret
    */
    throw "TODO: reconstruct 0x223a640";
}
// XP2 pending 0x21ff330
void GameCore::Definition::Improvement::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21ff330: push   r14
    0x21ff332: push   rbx
    0x21ff333: push   rax
    0x21ff334: mov    rbx,rdi
    0x21ff337: test   rsi,rsi
    0x21ff33a: je     21ff369
    0x21ff33c: mov    r14,rsp
    0x21ff33f: mov    rdi,r14
    0x21ff342: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ff347: add    rbx,0xe8
    0x21ff34e: mov    rdi,rbx
    0x21ff351: mov    rsi,r14
    0x21ff354: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ff359: mov    rdi,rsp
    0x21ff35c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff361: add    rsp,0x8
    0x21ff365: pop    rbx
    0x21ff366: pop    r14
    0x21ff368: ret
    0x21ff369: add    rbx,0xe8
    0x21ff370: mov    rdi,rbx
    0x21ff373: add    rsp,0x8
    0x21ff377: pop    rbx
    0x21ff378: pop    r14
    0x21ff37a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ff37f: mov    rbx,rax
    0x21ff382: mov    rdi,rsp
    0x21ff385: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff38a: mov    rdi,rbx
    0x21ff38d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ff330";
}
// XP2 pending 0x223a650
void GameCore::Definition::Improvement::SetValidAdjacentTerrainAmount(int32 validAdjacentTerrainAmount) {
    /* XP2 assembly
    0x223a650: mov    DWORD PTR [rdi+0x58],esi
    0x223a653: ret
    */
    throw "TODO: reconstruct 0x223a650";
}
// XP2 pending 0x281fc20
int32 GameCore::Definition::Improvement::GetWeaponSlots() const {
    /* XP2 assembly
    0x281fc20: mov    eax,DWORD PTR [rdi+0x5c]
    0x281fc23: ret
    */
    throw "TODO: reconstruct 0x281fc20";
}
// XP2 pending 0x223a660
void GameCore::Definition::Improvement::SetWeaponSlots(int32 weaponSlots) {
    /* XP2 assembly
    0x223a660: mov    DWORD PTR [rdi+0x5c],esi
    0x223a663: ret
    */
    throw "TODO: reconstruct 0x223a660";
}
// XP2 pending 0x223a670
void GameCore::Definition::Improvement::SetIsWorkable(bool workable) {
    /* XP2 assembly
    0x223a670: mov    eax,0xffefffff
    0x223a675: and    eax,DWORD PTR [rdi+0x108]
    0x223a67b: shl    esi,0x14
    0x223a67e: or     eax,esi
    0x223a680: mov    DWORD PTR [rdi+0x108],eax
    0x223a686: ret
    */
    throw "TODO: reconstruct 0x223a670";
}
// XP2 pending 0x21ff3a0
void GameCore::Definition::Improvement::SetYieldFromAppeal(const char * yieldFromAppeal) {
    /* XP2 assembly
    0x21ff3a0: push   r15
    0x21ff3a2: push   r14
    0x21ff3a4: push   rbx
    0x21ff3a5: sub    rsp,0x10
    0x21ff3a9: mov    rbx,rsi
    0x21ff3ac: mov    r14,rdi
    0x21ff3af: test   rbx,rbx
    0x21ff3b2: je     21ff3e7
    0x21ff3b4: lea    r15,[rsp+0x8]
    0x21ff3b9: mov    rdi,r15
    0x21ff3bc: mov    rsi,rbx
    0x21ff3bf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ff3c4: lea    rdi,[r14+0xf8]
    0x21ff3cb: mov    rsi,r15
    0x21ff3ce: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ff3d3: lea    rdi,[rsp+0x8]
    0x21ff3d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff3dd: mov    rdi,rbx
    0x21ff3e0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ff3e5: jmp    21ff3f5
    0x21ff3e7: lea    rdi,[r14+0xf8]
    0x21ff3ee: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ff3f3: xor    eax,eax
    0x21ff3f5: mov    DWORD PTR [r14+0x28],eax
    0x21ff3f9: add    rsp,0x10
    0x21ff3fd: pop    rbx
    0x21ff3fe: pop    r14
    0x21ff400: pop    r15
    0x21ff402: ret
    0x21ff403: mov    rbx,rax
    0x21ff406: lea    rdi,[rsp+0x8]
    0x21ff40b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff410: mov    rdi,rbx
    0x21ff413: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ff3a0";
}
// XP2 pending 0x223a690
void GameCore::Definition::Improvement::SetYieldFromAppealPercent(int32 yieldFromAppealPercent) {
    /* XP2 assembly
    0x223a690: mov    DWORD PTR [rdi+0x60],esi
    0x223a693: ret
    */
    throw "TODO: reconstruct 0x223a690";
}
// XP2 pending 0x2296f70
void GameCore::Definition::Improvement::SetAdjacencyYieldChanges(GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    /* XP2 assembly
    0x2296f70: add    rdi,0x110
    0x2296f77: jmp    1f661d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>&&)@plt>
    */
    throw "TODO: reconstruct 0x2296f70";
}
// XP2 pending 0x22972f0
void GameCore::Definition::Improvement::SetBonusYieldChanges(GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges) {
    /* XP2 assembly
    0x22972f0: add    rdi,0x128
    0x22972f7: jmp    1eff1a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x22972f0";
}
// XP2 pending 0x2297670
void GameCore::Definition::Improvement::SetInvalidAdjacentFeature(GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature) {
    /* XP2 assembly
    0x2297670: add    rdi,0x140
    0x2297677: jmp    1fae080 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&&)@plt>
    */
    throw "TODO: reconstruct 0x2297670";
}
// XP2 pending 0x2297730
void GameCore::Definition::Improvement::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2297730: mov    QWORD PTR [rdi+0x158],rsi
    0x2297737: ret
    */
    throw "TODO: reconstruct 0x2297730";
}
// XP2 pending 0x2297760
void GameCore::Definition::Improvement::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2297760: mov    QWORD PTR [rdi+0x160],rsi
    0x2297767: ret
    */
    throw "TODO: reconstruct 0x2297760";
}
// XP2 pending 0x21d5e30
const GameCore::Definition::Improvement_TourismReferenceCollection & GameCore::Definition::Improvement::GetTourismCollection() const {
    /* XP2 assembly
    0x21d5e30: lea    rax,[rdi+0x168]
    0x21d5e37: ret
    */
    throw "TODO: reconstruct 0x21d5e30";
}
// XP2 pending 0x2297790
void GameCore::Definition::Improvement::SetTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection) {
    /* XP2 assembly
    0x2297790: add    rdi,0x168
    0x2297797: jmp    1f74820 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>&&)@plt>
    */
    throw "TODO: reconstruct 0x2297790";
}
// XP2 pending 0x22977c0
void GameCore::Definition::Improvement::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x22977c0: mov    QWORD PTR [rdi+0x180],rsi
    0x22977c7: ret
    */
    throw "TODO: reconstruct 0x22977c0";
}
// XP2 pending 0x2297ab0
void GameCore::Definition::Improvement::SetValidAdjacentResources(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources) {
    /* XP2 assembly
    0x2297ab0: add    rdi,0x188
    0x2297ab7: jmp    1e43a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&&)@plt>
    */
    throw "TODO: reconstruct 0x2297ab0";
}
// XP2 pending 0x2297e30
void GameCore::Definition::Improvement::SetValidAdjacentTerrains(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains) {
    /* XP2 assembly
    0x2297e30: add    rdi,0x1a0
    0x2297e37: jmp    1e71770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x2297e30";
}
// XP2 pending 0x22981b0
void GameCore::Definition::Improvement::SetValidBuildUnits(GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits) {
    /* XP2 assembly
    0x22981b0: add    rdi,0x1b8
    0x22981b7: jmp    1e1d550 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>&&)@plt>
    */
    throw "TODO: reconstruct 0x22981b0";
}
// XP2 pending 0x2298270
void GameCore::Definition::Improvement::SetValidFeatures(GameCore::Definition::FeatureReferenceCollection && validFeatures) {
    /* XP2 assembly
    0x2298270: add    rdi,0x1d0
    0x2298277: jmp    1ef0860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    throw "TODO: reconstruct 0x2298270";
}
// XP2 pending 0x2298560
void GameCore::Definition::Improvement::SetValidResources(GameCore::Definition::Improvement_ValidResourceReferenceCollection && validResources) {
    /* XP2 assembly
    0x2298560: add    rdi,0x1e8
    0x2298567: jmp    1ef51a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>&&)@plt>
    */
    throw "TODO: reconstruct 0x2298560";
}
// XP2 pending 0x2298620
void GameCore::Definition::Improvement::SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x2298620: add    rdi,0x200
    0x2298627: jmp    1f3af90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x2298620";
}
// XP2 pending 0x2298910
void GameCore::Definition::Improvement::SetYieldChanges(GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x2298910: add    rdi,0x218
    0x2298917: jmp    1efc2e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2298910";
}
// XP2 pending 0x22989d0
void GameCore::Definition::Improvement::SetYieldFromAppealReference(const GameCore::Definition::Yield * yieldFromAppealReference) {
    /* XP2 assembly
    0x22989d0: mov    QWORD PTR [rdi+0x230],rsi
    0x22989d7: ret
    */
    throw "TODO: reconstruct 0x22989d0";
}
// XP2 pending 0x231ca30
void GameCore::Definition::Improvement::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ca30: push   r14
    0x231ca32: push   rbx
    0x231ca33: push   rax
    0x231ca34: mov    r14,rsi
    0x231ca37: mov    rbx,rdi
    0x231ca3a: call   1f95a00 <GameCore::Definition::Improvement::GetTypeName() const@plt>
    0x231ca3f: mov    rdi,rbx
    0x231ca42: mov    rsi,r14
    0x231ca45: mov    rdx,rax
    0x231ca48: add    rsp,0x8
    0x231ca4c: pop    rbx
    0x231ca4d: pop    r14
    0x231ca4f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ca30";
}
#endif // XP2 scaffold
