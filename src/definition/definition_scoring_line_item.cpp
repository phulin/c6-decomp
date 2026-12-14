
#if 0 // XP2 scaffold
// GameCore::Definition::ScoringLineItemCategoryReferencePropertyBuilder
// XP2 pending 0x2320ec0
const char * GameCore::Definition::ScoringLineItemCategoryReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320ec0: lea    rax,[rip+0xb343b3]        # 2e5527a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f65a>
    0x2320ec7: ret
    */
    throw "TODO: reconstruct 0x2320ec0";
}
// XP2 pending 0x2320f20
void GameCore::Definition::ScoringLineItemCategoryReferencePropertyBuilder::AssignProperty(GameCore::Definition::ScoringLineItem * scoringLineItem, const GameCore::Definition::ScoringCategory * categoryReference) {
    /* XP2 assembly
    0x2320f20: jmp    1f36050 <GameCore::Definition::ScoringLineItem::SetCategoryReference(GameCore::Definition::ScoringCategory const*)@plt>
    */
    throw "TODO: reconstruct 0x2320f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScoringLineItemCollectionBuilder
// XP2 pending 0x2217320
GameCore::Definition::ScoringLineItem * GameCore::Definition::ScoringLineItemCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217320: push   r14
    0x2217322: push   rbx
    0x2217323: push   rax
    0x2217324: mov    rbx,rdi
    0x2217327: mov    edi,0x50
    0x221732c: call   1e72570 <operator new(unsigned long)@plt>
    0x2217331: mov    r14,rax
    0x2217334: xorps  xmm0,xmm0
    0x2217337: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221733c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2217341: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2217346: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221734b: movaps XMMWORD PTR [r14],xmm0
    0x221734f: mov    rdi,r14
    0x2217352: call   1fab790 <GameCore::Definition::ScoringLineItem::ScoringLineItem()@plt>
    0x2217357: mov    rax,QWORD PTR [rbx]
    0x221735a: xor    esi,esi
    0x221735c: mov    rdi,rbx
    0x221735f: call   QWORD PTR [rax+0xf8]
    0x2217365: mov    rdi,r14
    0x2217368: mov    esi,eax
    0x221736a: call   1ec4150 <GameCore::Definition::ScoringLineItem::SetDatabaseRowId(int)@plt>
    0x221736f: mov    rax,QWORD PTR [rbx]
    0x2217372: mov    esi,0x1
    0x2217377: mov    rdi,rbx
    0x221737a: call   QWORD PTR [rax+0xf0]
    0x2217380: movzx  esi,al
    0x2217383: mov    rdi,r14
    0x2217386: call   1ec0d90 <GameCore::Definition::ScoringLineItem::SetIsBuildings(bool)@plt>
    0x221738b: mov    rax,QWORD PTR [rbx]
    0x221738e: mov    esi,0x2
    0x2217393: mov    rdi,rbx
    0x2217396: call   QWORD PTR [rax+0xe8]
    0x221739c: mov    rdi,r14
    0x221739f: mov    rsi,rax
    0x22173a2: call   1e56d50 <GameCore::Definition::ScoringLineItem::SetCategory(char const*)@plt>
    0x22173a7: mov    rax,QWORD PTR [rbx]
    0x22173aa: mov    esi,0x3
    0x22173af: mov    rdi,rbx
    0x22173b2: call   QWORD PTR [rax+0xf0]
    0x22173b8: movzx  esi,al
    0x22173bb: mov    rdi,r14
    0x22173be: call   1ebab30 <GameCore::Definition::ScoringLineItem::SetIsCities(bool)@plt>
    0x22173c3: mov    rax,QWORD PTR [rbx]
    0x22173c6: mov    esi,0x4
    0x22173cb: mov    rdi,rbx
    0x22173ce: call   QWORD PTR [rax+0xf0]
    0x22173d4: movzx  esi,al
    0x22173d7: mov    rdi,r14
    0x22173da: call   1ed1820 <GameCore::Definition::ScoringLineItem::SetIsCivics(bool)@plt>
    0x22173df: mov    rax,QWORD PTR [rbx]
    0x22173e2: mov    esi,0x5
    0x22173e7: mov    rdi,rbx
    0x22173ea: call   QWORD PTR [rax+0xf0]
    0x22173f0: movzx  esi,al
    0x22173f3: mov    rdi,r14
    0x22173f6: call   1f73550 <GameCore::Definition::ScoringLineItem::SetIsConverted(bool)@plt>
    0x22173fb: mov    rax,QWORD PTR [rbx]
    0x22173fe: mov    esi,0x6
    0x2217403: mov    rdi,rbx
    0x2217406: call   QWORD PTR [rax+0xf0]
    0x221740c: movzx  esi,al
    0x221740f: mov    rdi,r14
    0x2217412: call   1f8be30 <GameCore::Definition::ScoringLineItem::SetIsDistricts(bool)@plt>
    0x2217417: mov    rax,QWORD PTR [rbx]
    0x221741a: mov    esi,0x7
    0x221741f: mov    rdi,rbx
    0x2217422: call   QWORD PTR [rax+0xf0]
    0x2217428: movzx  esi,al
    0x221742b: mov    rdi,r14
    0x221742e: call   1e0aa20 <GameCore::Definition::ScoringLineItem::SetIsEraScore(bool)@plt>
    0x2217433: mov    rax,QWORD PTR [rbx]
    0x2217436: mov    esi,0x8
    0x221743b: mov    rdi,rbx
    0x221743e: call   QWORD PTR [rax+0xf0]
    0x2217444: movzx  esi,al
    0x2217447: mov    rdi,r14
    0x221744a: call   1f7fba0 <GameCore::Definition::ScoringLineItem::SetIsGoldPerTurn(bool)@plt>
    0x221744f: mov    rax,QWORD PTR [rbx]
    0x2217452: mov    esi,0x9
    0x2217457: mov    rdi,rbx
    0x221745a: call   QWORD PTR [rax+0xf0]
    0x2217460: movzx  esi,al
    0x2217463: mov    rdi,r14
    0x2217466: call   1e52fa0 <GameCore::Definition::ScoringLineItem::SetIsGreatPeople(bool)@plt>
    0x221746b: mov    rax,QWORD PTR [rbx]
    0x221746e: mov    esi,0xa
    0x2217473: mov    rdi,rbx
    0x2217476: call   QWORD PTR [rax+0xe8]
    0x221747c: mov    rdi,r14
    0x221747f: mov    rsi,rax
    0x2217482: call   1e134c0 <GameCore::Definition::ScoringLineItem::SetLineItemType(char const*)@plt>
    0x2217487: mov    rax,QWORD PTR [rbx]
    0x221748a: mov    esi,0xb
    0x221748f: mov    rdi,rbx
    0x2217492: call   QWORD PTR [rax+0x118]
    0x2217498: mov    rdi,r14
    0x221749b: call   1ea05b0 <GameCore::Definition::ScoringLineItem::SetMultiplier(float)@plt>
    0x22174a0: mov    rax,QWORD PTR [rbx]
    0x22174a3: mov    esi,0xc
    0x22174a8: mov    rdi,rbx
    0x22174ab: call   QWORD PTR [rax+0xe8]
    0x22174b1: mov    rdi,r14
    0x22174b4: mov    rsi,rax
    0x22174b7: call   1ea2990 <GameCore::Definition::ScoringLineItem::SetName(char const*)@plt>
    0x22174bc: mov    rax,QWORD PTR [rbx]
    0x22174bf: mov    esi,0xd
    0x22174c4: mov    rdi,rbx
    0x22174c7: call   QWORD PTR [rax+0xf0]
    0x22174cd: movzx  esi,al
    0x22174d0: mov    rdi,r14
    0x22174d3: call   1ea5f30 <GameCore::Definition::ScoringLineItem::SetIsPillage(bool)@plt>
    0x22174d8: mov    rax,QWORD PTR [rbx]
    0x22174db: mov    esi,0xe
    0x22174e0: mov    rdi,rbx
    0x22174e3: call   QWORD PTR [rax+0xf0]
    0x22174e9: movzx  esi,al
    0x22174ec: mov    rdi,r14
    0x22174ef: call   1fae250 <GameCore::Definition::ScoringLineItem::SetIsPopulation(bool)@plt>
    0x22174f4: mov    rax,QWORD PTR [rbx]
    0x22174f7: mov    esi,0xf
    0x22174fc: mov    rdi,rbx
    0x22174ff: call   QWORD PTR [rax+0xf0]
    0x2217505: movzx  esi,al
    0x2217508: mov    rdi,r14
    0x221750b: call   1f5e2e0 <GameCore::Definition::ScoringLineItem::SetIsReligion(bool)@plt>
    0x2217510: mov    rax,QWORD PTR [rbx]
    0x2217513: mov    esi,0x10
    0x2217518: mov    rdi,rbx
    0x221751b: call   QWORD PTR [rax+0xf0]
    0x2217521: movzx  esi,al
    0x2217524: mov    rdi,r14
    0x2217527: call   1e0c6f0 <GameCore::Definition::ScoringLineItem::SetIsScaleByCost(bool)@plt>
    0x221752c: mov    rax,QWORD PTR [rbx]
    0x221752f: mov    esi,0x11
    0x2217534: mov    rdi,rbx
    0x2217537: call   QWORD PTR [rax+0xf0]
    0x221753d: movzx  esi,al
    0x2217540: mov    rdi,r14
    0x2217543: call   1eaa7d0 <GameCore::Definition::ScoringLineItem::SetIsScoringScenario1(bool)@plt>
    0x2217548: mov    rax,QWORD PTR [rbx]
    0x221754b: mov    esi,0x12
    0x2217550: mov    rdi,rbx
    0x2217553: call   QWORD PTR [rax+0xf0]
    0x2217559: movzx  esi,al
    0x221755c: mov    rdi,r14
    0x221755f: call   1fa9e80 <GameCore::Definition::ScoringLineItem::SetIsScoringScenario2(bool)@plt>
    0x2217564: mov    rax,QWORD PTR [rbx]
    0x2217567: mov    esi,0x13
    0x221756c: mov    rdi,rbx
    0x221756f: call   QWORD PTR [rax+0xf0]
    0x2217575: movzx  esi,al
    0x2217578: mov    rdi,r14
    0x221757b: call   1f67420 <GameCore::Definition::ScoringLineItem::SetIsScoringScenario3(bool)@plt>
    0x2217580: mov    rax,QWORD PTR [rbx]
    0x2217583: mov    esi,0x14
    0x2217588: mov    rdi,rbx
    0x221758b: call   QWORD PTR [rax+0xf0]
    0x2217591: movzx  esi,al
    0x2217594: mov    rdi,r14
    0x2217597: call   1ef0a00 <GameCore::Definition::ScoringLineItem::SetIsTechs(bool)@plt>
    0x221759c: mov    rax,QWORD PTR [rbx]
    0x221759f: mov    esi,0x15
    0x22175a4: mov    rdi,rbx
    0x22175a7: call   QWORD PTR [rax+0xf8]
    0x22175ad: mov    rdi,r14
    0x22175b0: mov    esi,eax
    0x22175b2: call   1fa7d40 <GameCore::Definition::ScoringLineItem::SetTieBreakerPriority(int)@plt>
    0x22175b7: mov    rax,QWORD PTR [rbx]
    0x22175ba: mov    esi,0x16
    0x22175bf: mov    rdi,rbx
    0x22175c2: call   QWORD PTR [rax+0xf0]
    0x22175c8: movzx  esi,al
    0x22175cb: mov    rdi,r14
    0x22175ce: call   1f66220 <GameCore::Definition::ScoringLineItem::SetIsTrade(bool)@plt>
    0x22175d3: mov    rax,QWORD PTR [rbx]
    0x22175d6: mov    esi,0x17
    0x22175db: mov    rdi,rbx
    0x22175de: call   QWORD PTR [rax+0xf0]
    0x22175e4: movzx  esi,al
    0x22175e7: mov    rdi,r14
    0x22175ea: call   1e442e0 <GameCore::Definition::ScoringLineItem::SetIsWonders(bool)@plt>
    0x22175ef: mov    rax,r14
    0x22175f2: add    rsp,0x8
    0x22175f6: pop    rbx
    0x22175f7: pop    r14
    0x22175f9: ret
    0x22175fa: mov    rbx,rax
    0x22175fd: mov    rdi,r14
    0x2217600: call   1e79f60 <operator delete(void*)@plt>
    0x2217605: mov    rdi,rbx
    0x2217608: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2217320";
}
// XP2 pending 0x2217610
const char * GameCore::Definition::ScoringLineItemCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217610: lea    rax,[rip+0xc29d0b]        # 2e41322 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb702>
    0x2217617: ret
    */
    throw "TODO: reconstruct 0x2217610";
}
// XP2 pending 0x2217620
const char * GameCore::Definition::ScoringLineItemCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217620: lea    rax,[rip+0xc29d21]        # 2e41348 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb728>
    0x2217627: ret
    */
    throw "TODO: reconstruct 0x2217620";
}
#endif // XP2 scaffold
