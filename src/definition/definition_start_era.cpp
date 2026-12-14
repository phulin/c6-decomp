
#if 0 // XP2 scaffold
// GameCore::Definition::StartEraCollectionBuilder
// XP2 pending 0x2218100
GameCore::Definition::StartEra * GameCore::Definition::StartEraCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218100: push   r14
    0x2218102: push   rbx
    0x2218103: push   rax
    0x2218104: mov    rbx,rdi
    0x2218107: mov    edi,0x78
    0x221810c: call   1e72570 <operator new(unsigned long)@plt>
    0x2218111: mov    r14,rax
    0x2218114: xorps  xmm0,xmm0
    0x2218117: movaps XMMWORD PTR [r14+0x60],xmm0
    0x221811c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2218121: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2218126: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221812b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2218130: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2218135: movaps XMMWORD PTR [r14],xmm0
    0x2218139: mov    QWORD PTR [r14+0x70],0x0
    0x2218141: mov    rdi,r14
    0x2218144: call   1f21be0 <GameCore::Definition::StartEra::StartEra()@plt>
    0x2218149: mov    rax,QWORD PTR [rbx]
    0x221814c: xor    esi,esi
    0x221814e: mov    rdi,rbx
    0x2218151: call   QWORD PTR [rax+0xf8]
    0x2218157: mov    rdi,r14
    0x221815a: mov    esi,eax
    0x221815c: call   1e26540 <GameCore::Definition::StartEra::SetDatabaseRowId(int)@plt>
    0x2218161: mov    rax,QWORD PTR [rbx]
    0x2218164: mov    esi,0x1
    0x2218169: mov    rdi,rbx
    0x221816c: call   QWORD PTR [rax+0xf8]
    0x2218172: mov    rdi,r14
    0x2218175: mov    esi,eax
    0x2218177: call   1eb7210 <GameCore::Definition::StartEra::SetDistrictProductionRate(int)@plt>
    0x221817c: mov    rax,QWORD PTR [rbx]
    0x221817f: mov    esi,0x2
    0x2218184: mov    rdi,rbx
    0x2218187: call   QWORD PTR [rax+0xe8]
    0x221818d: mov    rdi,r14
    0x2218190: mov    rsi,rax
    0x2218193: call   1f8a520 <GameCore::Definition::StartEra::SetEraType(char const*)@plt>
    0x2218198: mov    rax,QWORD PTR [rbx]
    0x221819b: mov    esi,0x3
    0x22181a0: mov    rdi,rbx
    0x22181a3: call   QWORD PTR [rax+0xf8]
    0x22181a9: mov    rdi,r14
    0x22181ac: mov    esi,eax
    0x22181ae: call   1e14610 <GameCore::Definition::StartEra::SetFaith(int)@plt>
    0x22181b3: mov    rax,QWORD PTR [rbx]
    0x22181b6: mov    esi,0x4
    0x22181bb: mov    rdi,rbx
    0x22181be: call   QWORD PTR [rax+0xf0]
    0x22181c4: movzx  esi,al
    0x22181c7: mov    rdi,r14
    0x22181ca: call   1e9f2a0 <GameCore::Definition::StartEra::SetIsFirstTurnCivicChange(bool)@plt>
    0x22181cf: mov    rax,QWORD PTR [rbx]
    0x22181d2: mov    esi,0x5
    0x22181d7: mov    rdi,rbx
    0x22181da: call   QWORD PTR [rax+0xf8]
    0x22181e0: mov    rdi,r14
    0x22181e3: mov    esi,eax
    0x22181e5: call   1eec900 <GameCore::Definition::StartEra::SetGold(int)@plt>
    0x22181ea: mov    rax,QWORD PTR [rbx]
    0x22181ed: mov    esi,0x6
    0x22181f2: mov    rdi,rbx
    0x22181f5: call   QWORD PTR [rax+0xf8]
    0x22181fb: mov    rdi,r14
    0x22181fe: mov    esi,eax
    0x2218200: call   1f15d80 <GameCore::Definition::StartEra::SetGrowthRate(int)@plt>
    0x2218205: mov    rax,QWORD PTR [rbx]
    0x2218208: mov    esi,0x7
    0x221820d: mov    rdi,rbx
    0x2218210: call   QWORD PTR [rax+0xf0]
    0x2218216: movzx  esi,al
    0x2218219: mov    rdi,r14
    0x221821c: call   1ea27c0 <GameCore::Definition::StartEra::SetIsIgnoreGoodyHutTurn(bool)@plt>
    0x2218221: mov    rax,QWORD PTR [rbx]
    0x2218224: mov    esi,0x8
    0x2218229: mov    rdi,rbx
    0x221822c: call   QWORD PTR [rax+0xf0]
    0x2218232: movzx  esi,al
    0x2218235: mov    rdi,r14
    0x2218238: call   1ee0160 <GameCore::Definition::StartEra::SetIsObsoleteReligion(bool)@plt>
    0x221823d: mov    rax,QWORD PTR [rbx]
    0x2218240: mov    esi,0x9
    0x2218245: mov    rdi,rbx
    0x2218248: call   QWORD PTR [rax+0xf8]
    0x221824e: mov    rdi,r14
    0x2218251: mov    esi,eax
    0x2218253: call   1e7f260 <GameCore::Definition::StartEra::SetProductionRate(int)@plt>
    0x2218258: mov    rax,QWORD PTR [rbx]
    0x221825b: mov    esi,0xa
    0x2218260: mov    rdi,rbx
    0x2218263: call   QWORD PTR [rax+0xf8]
    0x2218269: mov    rdi,r14
    0x221826c: mov    esi,eax
    0x221826e: call   1f98b20 <GameCore::Definition::StartEra::SetStartingAmenitiesCapital(int)@plt>
    0x2218273: mov    rax,QWORD PTR [rbx]
    0x2218276: mov    esi,0xb
    0x221827b: mov    rdi,rbx
    0x221827e: call   QWORD PTR [rax+0xf8]
    0x2218284: mov    rdi,r14
    0x2218287: mov    esi,eax
    0x2218289: call   1f976b0 <GameCore::Definition::StartEra::SetStartingAmenitiesOtherCities(int)@plt>
    0x221828e: mov    rax,QWORD PTR [rbx]
    0x2218291: mov    esi,0xc
    0x2218296: mov    rdi,rbx
    0x2218299: call   QWORD PTR [rax+0xf8]
    0x221829f: mov    rdi,r14
    0x22182a2: mov    esi,eax
    0x22182a4: call   1f8dad0 <GameCore::Definition::StartEra::SetStartingHousingCapital(int)@plt>
    0x22182a9: mov    rax,QWORD PTR [rbx]
    0x22182ac: mov    esi,0xd
    0x22182b1: mov    rdi,rbx
    0x22182b4: call   QWORD PTR [rax+0xf8]
    0x22182ba: mov    rdi,r14
    0x22182bd: mov    esi,eax
    0x22182bf: call   1f95ff0 <GameCore::Definition::StartEra::SetStartingHousingOtherCities(int)@plt>
    0x22182c4: mov    rax,QWORD PTR [rbx]
    0x22182c7: mov    esi,0xe
    0x22182cc: mov    rdi,rbx
    0x22182cf: call   QWORD PTR [rax+0xf8]
    0x22182d5: mov    rdi,r14
    0x22182d8: mov    esi,eax
    0x22182da: call   1f45190 <GameCore::Definition::StartEra::SetStartingMeleeStrengthMajor(int)@plt>
    0x22182df: mov    rax,QWORD PTR [rbx]
    0x22182e2: mov    esi,0xf
    0x22182e7: mov    rdi,rbx
    0x22182ea: call   QWORD PTR [rax+0xf8]
    0x22182f0: mov    rdi,r14
    0x22182f3: mov    esi,eax
    0x22182f5: call   1e50190 <GameCore::Definition::StartEra::SetStartingMeleeStrengthMinor(int)@plt>
    0x22182fa: mov    rax,QWORD PTR [rbx]
    0x22182fd: mov    esi,0x10
    0x2218302: mov    rdi,rbx
    0x2218305: call   QWORD PTR [rax+0xf8]
    0x221830b: mov    rdi,r14
    0x221830e: mov    esi,eax
    0x2218310: call   1ea1570 <GameCore::Definition::StartEra::SetStartingPopulationCapital(int)@plt>
    0x2218315: mov    rax,QWORD PTR [rbx]
    0x2218318: mov    esi,0x11
    0x221831d: mov    rdi,rbx
    0x2218320: call   QWORD PTR [rax+0xf8]
    0x2218326: mov    rdi,r14
    0x2218329: mov    esi,eax
    0x221832b: call   1ef7930 <GameCore::Definition::StartEra::SetStartingPopulationOtherCities(int)@plt>
    0x2218330: mov    rax,QWORD PTR [rbx]
    0x2218333: mov    esi,0x12
    0x2218338: mov    rdi,rbx
    0x221833b: call   QWORD PTR [rax+0xf8]
    0x2218341: mov    rdi,r14
    0x2218344: mov    esi,eax
    0x2218346: call   1f731a0 <GameCore::Definition::StartEra::SetStartingRangedStrengthMajor(int)@plt>
    0x221834b: mov    rax,QWORD PTR [rbx]
    0x221834e: mov    esi,0x13
    0x2218353: mov    rdi,rbx
    0x2218356: call   QWORD PTR [rax+0xf8]
    0x221835c: mov    rdi,r14
    0x221835f: mov    esi,eax
    0x2218361: call   1ec66c0 <GameCore::Definition::StartEra::SetStartingRangedStrengthMinor(int)@plt>
    0x2218366: mov    rax,QWORD PTR [rbx]
    0x2218369: mov    esi,0x14
    0x221836e: mov    rdi,rbx
    0x2218371: call   QWORD PTR [rax+0xf8]
    0x2218377: mov    rdi,r14
    0x221837a: mov    esi,eax
    0x221837c: call   1f91750 <GameCore::Definition::StartEra::SetTiles(int)@plt>
    0x2218381: mov    rax,QWORD PTR [rbx]
    0x2218384: mov    esi,0x15
    0x2218389: mov    rdi,rbx
    0x221838c: call   QWORD PTR [rax+0xf8]
    0x2218392: mov    rdi,r14
    0x2218395: mov    esi,eax
    0x2218397: call   1e31850 <GameCore::Definition::StartEra::SetYear(int)@plt>
    0x221839c: mov    rax,r14
    0x221839f: add    rsp,0x8
    0x22183a3: pop    rbx
    0x22183a4: pop    r14
    0x22183a6: ret
    0x22183a7: mov    rbx,rax
    0x22183aa: mov    rdi,r14
    0x22183ad: call   1e79f60 <operator delete(void*)@plt>
    0x22183b2: mov    rdi,rbx
    0x22183b5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218100";
}
// XP2 pending 0x22183c0
const char * GameCore::Definition::StartEraCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22183c0: lea    rax,[rip+0xc294c1]        # 2e41888 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbc68>
    0x22183c7: ret
    */
    throw "TODO: reconstruct 0x22183c0";
}
// XP2 pending 0x22183d0
const char * GameCore::Definition::StartEraCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22183d0: lea    rax,[rip+0xc294d0]        # 2e418a7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbc87>
    0x22183d7: ret
    */
    throw "TODO: reconstruct 0x22183d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartEraEraReferencePropertyBuilder
// XP2 pending 0x23210c0
const char * GameCore::Definition::StartEraEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23210c0: lea    rax,[rip+0xb3476c]        # 2e55833 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fc13>
    0x23210c7: ret
    */
    throw "TODO: reconstruct 0x23210c0";
}
// XP2 pending 0x23210d0
void GameCore::Definition::StartEraEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartEra * startEra, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x23210d0: jmp    1f78860 <GameCore::Definition::StartEra::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x23210d0";
}
#endif // XP2 scaffold
