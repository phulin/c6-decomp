
#if 0 // XP2 scaffold
// GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder
// XP2 pending 0x229abe0
const char * GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229abe0: lea    rax,[rip+0xbb7a2e]        # 2e52615 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c9f5>
    0x229abe7: ret
    */
    throw "TODO: reconstruct 0x229abe0";
}
// XP2 pending 0x229ac90
void GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference) {
    /* XP2 assembly
    0x229ac90: jmp    1e642a0 <GameCore::Definition::Project::SetAntecedantProjectCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>&&)@plt>
    */
    throw "TODO: reconstruct 0x229ac90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectCollectionBuilder
// XP2 pending 0x2206200
GameCore::Definition::Project * GameCore::Definition::ProjectCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2206200: push   r15
    0x2206202: push   r14
    0x2206204: push   rbx
    0x2206205: sub    rsp,0x10
    0x2206209: mov    rbx,rdi
    0x220620c: mov    edi,0x180
    0x2206211: call   1e72570 <operator new(unsigned long)@plt>
    0x2206216: mov    r14,rax
    0x2206219: xor    esi,esi
    0x220621b: mov    edx,0x180
    0x2206220: mov    rdi,r14
    0x2206223: call   1f59c70 <memset@plt>
    0x2206228: mov    rdi,r14
    0x220622b: call   1f036d0 <GameCore::Definition::Project::Project()@plt>
    0x2206230: mov    rax,QWORD PTR [rbx]
    0x2206233: xor    esi,esi
    0x2206235: mov    rdi,rbx
    0x2206238: call   QWORD PTR [rax+0xf8]
    0x220623e: mov    rdi,r14
    0x2206241: mov    esi,eax
    0x2206243: call   1e43090 <GameCore::Definition::Project::SetDatabaseRowId(int)@plt>
    0x2206248: mov    rax,QWORD PTR [rbx]
    0x220624b: mov    esi,0x1
    0x2206250: mov    rdi,rbx
    0x2206253: call   QWORD PTR [rax+0xd0]
    0x2206259: cmp    eax,0x5
    0x220625c: jne    2206265
    0x220625e: xor    esi,esi
    0x2206260: mov    rdi,r14
    0x2206263: jmp    220627c
    0x2206265: mov    rax,QWORD PTR [rbx]
    0x2206268: mov    esi,0x1
    0x220626d: mov    rdi,rbx
    0x2206270: call   QWORD PTR [rax+0xe8]
    0x2206276: mov    rdi,r14
    0x2206279: mov    rsi,rax
    0x220627c: call   1e9d9d0 <GameCore::Definition::Project::SetAdvisorType(char const*)@plt>
    0x2206281: mov    rax,QWORD PTR [rbx]
    0x2206284: mov    esi,0x2
    0x2206289: mov    rdi,rbx
    0x220628c: call   QWORD PTR [rax+0xd0]
    0x2206292: cmp    eax,0x5
    0x2206295: jne    22062b1
    0x2206297: mov    QWORD PTR [rsp],0x0
    0x220629f: lea    r15,[rsp+0x8]
    0x22062a4: mov    rsi,rsp
    0x22062a7: mov    rdi,r15
    0x22062aa: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x22062af: jmp    22062d5
    0x22062b1: mov    rax,QWORD PTR [rbx]
    0x22062b4: mov    esi,0x2
    0x22062b9: mov    rdi,rbx
    0x22062bc: call   QWORD PTR [rax+0xf8]
    0x22062c2: mov    DWORD PTR [rsp],eax
    0x22062c5: lea    r15,[rsp+0x8]
    0x22062ca: mov    rsi,rsp
    0x22062cd: mov    rdi,r15
    0x22062d0: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x22062d5: mov    rdi,r14
    0x22062d8: mov    rsi,r15
    0x22062db: call   1e26650 <GameCore::Definition::Project::SetAmenitiesWhileActive(GameCore::Optional<int> const&)@plt>
    0x22062e0: mov    rax,QWORD PTR [rbx]
    0x22062e3: mov    esi,0x3
    0x22062e8: mov    rdi,rbx
    0x22062eb: call   QWORD PTR [rax+0xf8]
    0x22062f1: mov    rdi,r14
    0x22062f4: mov    esi,eax
    0x22062f6: call   1f5b270 <GameCore::Definition::Project::SetCost(int)@plt>
    0x22062fb: mov    rax,QWORD PTR [rbx]
    0x22062fe: mov    esi,0x4
    0x2206303: mov    rdi,rbx
    0x2206306: call   QWORD PTR [rax+0xe8]
    0x220630c: mov    rdi,r14
    0x220630f: mov    rsi,rax
    0x2206312: call   1f7c6b0 <GameCore::Definition::Project::SetCostProgressionModel(char const*)@plt>
    0x2206317: mov    rax,QWORD PTR [rbx]
    0x220631a: mov    esi,0x5
    0x220631f: mov    rdi,rbx
    0x2206322: call   QWORD PTR [rax+0xf8]
    0x2206328: mov    rdi,r14
    0x220632b: mov    esi,eax
    0x220632d: call   1e8aff0 <GameCore::Definition::Project::SetCostProgressionParam1(int)@plt>
    0x2206332: mov    rax,QWORD PTR [rbx]
    0x2206335: mov    esi,0x6
    0x220633a: mov    rdi,rbx
    0x220633d: call   QWORD PTR [rax+0xd0]
    0x2206343: cmp    eax,0x5
    0x2206346: jne    220634f
    0x2206348: xor    esi,esi
    0x220634a: mov    rdi,r14
    0x220634d: jmp    2206366
    0x220634f: mov    rax,QWORD PTR [rbx]
    0x2206352: mov    esi,0x6
    0x2206357: mov    rdi,rbx
    0x220635a: call   QWORD PTR [rax+0xe8]
    0x2206360: mov    rdi,r14
    0x2206363: mov    rsi,rax
    0x2206366: call   1ee0820 <GameCore::Definition::Project::SetDescription(char const*)@plt>
    0x220636b: mov    rax,QWORD PTR [rbx]
    0x220636e: mov    esi,0x7
    0x2206373: mov    rdi,rbx
    0x2206376: call   QWORD PTR [rax+0xd0]
    0x220637c: cmp    eax,0x5
    0x220637f: jne    220639b
    0x2206381: mov    QWORD PTR [rsp],0x0
    0x2206389: lea    r15,[rsp+0x8]
    0x220638e: mov    rsi,rsp
    0x2206391: mov    rdi,r15
    0x2206394: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2206399: jmp    22063bf
    0x220639b: mov    rax,QWORD PTR [rbx]
    0x220639e: mov    esi,0x7
    0x22063a3: mov    rdi,rbx
    0x22063a6: call   QWORD PTR [rax+0xf8]
    0x22063ac: mov    DWORD PTR [rsp],eax
    0x22063af: lea    r15,[rsp+0x8]
    0x22063b4: mov    rsi,rsp
    0x22063b7: mov    rdi,r15
    0x22063ba: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x22063bf: mov    rdi,r14
    0x22063c2: mov    rsi,r15
    0x22063c5: call   1ec6b50 <GameCore::Definition::Project::SetMaxPlayerInstances(GameCore::Optional<int> const&)@plt>
    0x22063ca: mov    rax,QWORD PTR [rbx]
    0x22063cd: mov    esi,0x8
    0x22063d2: mov    rdi,rbx
    0x22063d5: call   QWORD PTR [rax+0xe8]
    0x22063db: mov    rdi,r14
    0x22063de: mov    rsi,rax
    0x22063e1: call   1fb1cc0 <GameCore::Definition::Project::SetName(char const*)@plt>
    0x22063e6: mov    rax,QWORD PTR [rbx]
    0x22063e9: mov    esi,0x9
    0x22063ee: mov    rdi,rbx
    0x22063f1: call   QWORD PTR [rax+0xf0]
    0x22063f7: movzx  esi,al
    0x22063fa: mov    rdi,r14
    0x22063fd: call   1e7c0a0 <GameCore::Definition::Project::SetIsOuterDefenseRepair(bool)@plt>
    0x2206402: mov    rax,QWORD PTR [rbx]
    0x2206405: mov    esi,0xa
    0x220640a: mov    rdi,rbx
    0x220640d: call   QWORD PTR [rax+0xd0]
    0x2206413: cmp    eax,0x5
    0x2206416: jne    220641f
    0x2206418: xor    esi,esi
    0x220641a: mov    rdi,r14
    0x220641d: jmp    2206436
    0x220641f: mov    rax,QWORD PTR [rbx]
    0x2206422: mov    esi,0xa
    0x2206427: mov    rdi,rbx
    0x220642a: call   QWORD PTR [rax+0xe8]
    0x2206430: mov    rdi,r14
    0x2206433: mov    rsi,rax
    0x2206436: call   1e566a0 <GameCore::Definition::Project::SetPopupText(char const*)@plt>
    0x220643b: mov    rax,QWORD PTR [rbx]
    0x220643e: mov    esi,0xb
    0x2206443: mov    rdi,rbx
    0x2206446: call   QWORD PTR [rax+0xd0]
    0x220644c: cmp    eax,0x5
    0x220644f: jne    2206458
    0x2206451: xor    esi,esi
    0x2206453: mov    rdi,r14
    0x2206456: jmp    220646f
    0x2206458: mov    rax,QWORD PTR [rbx]
    0x220645b: mov    esi,0xb
    0x2206460: mov    rdi,rbx
    0x2206463: call   QWORD PTR [rax+0xe8]
    0x2206469: mov    rdi,r14
    0x220646c: mov    rsi,rax
    0x220646f: call   1f47d70 <GameCore::Definition::Project::SetPrereqCivic(char const*)@plt>
    0x2206474: mov    rax,QWORD PTR [rbx]
    0x2206477: mov    esi,0xc
    0x220647c: mov    rdi,rbx
    0x220647f: call   QWORD PTR [rax+0xd0]
    0x2206485: cmp    eax,0x5
    0x2206488: jne    2206491
    0x220648a: xor    esi,esi
    0x220648c: mov    rdi,r14
    0x220648f: jmp    22064a8
    0x2206491: mov    rax,QWORD PTR [rbx]
    0x2206494: mov    esi,0xc
    0x2206499: mov    rdi,rbx
    0x220649c: call   QWORD PTR [rax+0xe8]
    0x22064a2: mov    rdi,r14
    0x22064a5: mov    rsi,rax
    0x22064a8: call   1f026b0 <GameCore::Definition::Project::SetPrereqDistrict(char const*)@plt>
    0x22064ad: mov    rax,QWORD PTR [rbx]
    0x22064b0: mov    esi,0xd
    0x22064b5: mov    rdi,rbx
    0x22064b8: call   QWORD PTR [rax+0xd0]
    0x22064be: cmp    eax,0x5
    0x22064c1: jne    22064ca
    0x22064c3: xor    esi,esi
    0x22064c5: mov    rdi,r14
    0x22064c8: jmp    22064e1
    0x22064ca: mov    rax,QWORD PTR [rbx]
    0x22064cd: mov    esi,0xd
    0x22064d2: mov    rdi,rbx
    0x22064d5: call   QWORD PTR [rax+0xe8]
    0x22064db: mov    rdi,r14
    0x22064de: mov    rsi,rax
    0x22064e1: call   1e63dc0 <GameCore::Definition::Project::SetPrereqResource(char const*)@plt>
    0x22064e6: mov    rax,QWORD PTR [rbx]
    0x22064e9: mov    esi,0xe
    0x22064ee: mov    rdi,rbx
    0x22064f1: call   QWORD PTR [rax+0xd0]
    0x22064f7: cmp    eax,0x5
    0x22064fa: jne    2206503
    0x22064fc: xor    esi,esi
    0x22064fe: mov    rdi,r14
    0x2206501: jmp    220651a
    0x2206503: mov    rax,QWORD PTR [rbx]
    0x2206506: mov    esi,0xe
    0x220650b: mov    rdi,rbx
    0x220650e: call   QWORD PTR [rax+0xe8]
    0x2206514: mov    rdi,r14
    0x2206517: mov    rsi,rax
    0x220651a: call   1ea1580 <GameCore::Definition::Project::SetPrereqTech(char const*)@plt>
    0x220651f: mov    rax,QWORD PTR [rbx]
    0x2206522: mov    esi,0xf
    0x2206527: mov    rdi,rbx
    0x220652a: call   QWORD PTR [rax+0xe8]
    0x2206530: mov    rdi,r14
    0x2206533: mov    rsi,rax
    0x2206536: call   1e1ef80 <GameCore::Definition::Project::SetProjectType(char const*)@plt>
    0x220653b: mov    rax,QWORD PTR [rbx]
    0x220653e: mov    esi,0x10
    0x2206543: mov    rdi,rbx
    0x2206546: call   QWORD PTR [rax+0xd0]
    0x220654c: cmp    eax,0x5
    0x220654f: jne    2206558
    0x2206551: xor    esi,esi
    0x2206553: mov    rdi,r14
    0x2206556: jmp    220656f
    0x2206558: mov    rax,QWORD PTR [rbx]
    0x220655b: mov    esi,0x10
    0x2206560: mov    rdi,rbx
    0x2206563: call   QWORD PTR [rax+0xe8]
    0x2206569: mov    rdi,r14
    0x220656c: mov    rsi,rax
    0x220656f: call   1e25a50 <GameCore::Definition::Project::SetRequiredBuilding(char const*)@plt>
    0x2206574: mov    rax,QWORD PTR [rbx]
    0x2206577: mov    esi,0x11
    0x220657c: mov    rdi,rbx
    0x220657f: call   QWORD PTR [rax+0xe8]
    0x2206585: mov    rdi,r14
    0x2206588: mov    rsi,rax
    0x220658b: call   1f9c370 <GameCore::Definition::Project::SetShortName(char const*)@plt>
    0x2206590: mov    rax,QWORD PTR [rbx]
    0x2206593: mov    esi,0x12
    0x2206598: mov    rdi,rbx
    0x220659b: call   QWORD PTR [rax+0xf0]
    0x22065a1: movzx  esi,al
    0x22065a4: mov    rdi,r14
    0x22065a7: call   1eafe50 <GameCore::Definition::Project::SetIsSpaceRace(bool)@plt>
    0x22065ac: mov    rax,QWORD PTR [rbx]
    0x22065af: mov    esi,0x13
    0x22065b4: mov    rdi,rbx
    0x22065b7: call   QWORD PTR [rax+0xf0]
    0x22065bd: movzx  esi,al
    0x22065c0: mov    rdi,r14
    0x22065c3: call   1e30950 <GameCore::Definition::Project::SetIsUnlocksFromEffect(bool)@plt>
    0x22065c8: mov    rax,QWORD PTR [rbx]
    0x22065cb: mov    esi,0x14
    0x22065d0: mov    rdi,rbx
    0x22065d3: call   QWORD PTR [rax+0xd0]
    0x22065d9: cmp    eax,0x5
    0x22065dc: jne    22065e5
    0x22065de: xor    esi,esi
    0x22065e0: mov    rdi,r14
    0x22065e3: jmp    22065fc
    0x22065e5: mov    rax,QWORD PTR [rbx]
    0x22065e8: mov    esi,0x14
    0x22065ed: mov    rdi,rbx
    0x22065f0: call   QWORD PTR [rax+0xe8]
    0x22065f6: mov    rdi,r14
    0x22065f9: mov    rsi,rax
    0x22065fc: call   1e61a60 <GameCore::Definition::Project::SetVisualBuildingType(char const*)@plt>
    0x2206601: mov    rax,QWORD PTR [rbx]
    0x2206604: mov    esi,0x15
    0x2206609: mov    rdi,rbx
    0x220660c: call   QWORD PTR [rax+0xf0]
    0x2206612: movzx  esi,al
    0x2206615: mov    rdi,r14
    0x2206618: call   1e282c0 <GameCore::Definition::Project::SetIsWMD(bool)@plt>
    0x220661d: mov    rax,r14
    0x2206620: add    rsp,0x10
    0x2206624: pop    rbx
    0x2206625: pop    r14
    0x2206627: pop    r15
    0x2206629: ret
    0x220662a: mov    rbx,rax
    0x220662d: mov    rdi,r14
    0x2206630: call   1e79f60 <operator delete(void*)@plt>
    0x2206635: mov    rdi,rbx
    0x2206638: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2206200";
}
// XP2 pending 0x2206640
const char * GameCore::Definition::ProjectCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2206640: lea    rax,[rip+0xc38ac6]        # 2e3f10d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x94ed>
    0x2206647: ret
    */
    throw "TODO: reconstruct 0x2206640";
}
// XP2 pending 0x2206650
const char * GameCore::Definition::ProjectCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2206650: lea    rax,[rip+0xc38ad4]        # 2e3f12b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x950b>
    0x2206657: ret
    */
    throw "TODO: reconstruct 0x2206650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder
// XP2 pending 0x229af80
const char * GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229af80: lea    rax,[rip+0xbb7724]        # 2e526ab <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ca8b>
    0x229af87: ret
    */
    throw "TODO: reconstruct 0x229af80";
}
// XP2 pending 0x229b010
void GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    /* XP2 assembly
    0x229b010: jmp    1e9baa0 <GameCore::Definition::Project::SetGreatPersonPointsReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>&&)@plt>
    */
    throw "TODO: reconstruct 0x229b010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqCivicReferencePropertyBuilder
// XP2 pending 0x229b300
const char * GameCore::Definition::ProjectPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b300: lea    rax,[rip+0xbb743f]        # 2e52746 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cb26>
    0x229b307: ret
    */
    throw "TODO: reconstruct 0x229b300";
}
// XP2 pending 0x229b310
void GameCore::Definition::ProjectPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x229b310: jmp    1ee4660 <GameCore::Definition::Project::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x229b310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqDistrictReferencePropertyBuilder
// XP2 pending 0x229b330
const char * GameCore::Definition::ProjectPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b330: lea    rax,[rip+0xbb749d]        # 2e527d4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cbb4>
    0x229b337: ret
    */
    throw "TODO: reconstruct 0x229b330";
}
// XP2 pending 0x229b340
void GameCore::Definition::ProjectPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::District * prereqDistrictReference) {
    /* XP2 assembly
    0x229b340: jmp    1edf540 <GameCore::Definition::Project::SetPrereqDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x229b340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder
// XP2 pending 0x229b360
const char * GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b360: lea    rax,[rip+0xbb7504]        # 2e5286b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cc4b>
    0x229b367: ret
    */
    throw "TODO: reconstruct 0x229b360";
}
// XP2 pending 0x229b370
void GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference) {
    /* XP2 assembly
    0x229b370: jmp    1f984f0 <GameCore::Definition::Project::SetPrereqProjectCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>&&)@plt>
    */
    throw "TODO: reconstruct 0x229b370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqResourceReferencePropertyBuilder
// XP2 pending 0x229b390
const char * GameCore::Definition::ProjectPrereqResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b390: lea    rax,[rip+0xbb7564]        # 2e528fb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ccdb>
    0x229b397: ret
    */
    throw "TODO: reconstruct 0x229b390";
}
// XP2 pending 0x229b3a0
void GameCore::Definition::ProjectPrereqResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Resource * prereqResourceReference) {
    /* XP2 assembly
    0x229b3a0: jmp    1e80e80 <GameCore::Definition::Project::SetPrereqResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x229b3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqTechReferencePropertyBuilder
// XP2 pending 0x229b3c0
const char * GameCore::Definition::ProjectPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b3c0: lea    rax,[rip+0xbb75cb]        # 2e52992 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cd72>
    0x229b3c7: ret
    */
    throw "TODO: reconstruct 0x229b3c0";
}
// XP2 pending 0x229b3d0
void GameCore::Definition::ProjectPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x229b3d0: jmp    1f8e430 <GameCore::Definition::Project::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x229b3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectRequiredBuildingReferencePropertyBuilder
// XP2 pending 0x229b3f0
const char * GameCore::Definition::ProjectRequiredBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b3f0: lea    rax,[rip+0xbb7633]        # 2e52a2a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ce0a>
    0x229b3f7: ret
    */
    throw "TODO: reconstruct 0x229b3f0";
}
// XP2 pending 0x229b400
void GameCore::Definition::ProjectRequiredBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * requiredBuildingReference) {
    /* XP2 assembly
    0x229b400: jmp    1f8e280 <GameCore::Definition::Project::SetRequiredBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x229b400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder
// XP2 pending 0x229b420
const char * GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b420: lea    rax,[rip+0xbb769c]        # 2e52ac3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cea3>
    0x229b427: ret
    */
    throw "TODO: reconstruct 0x229b420";
}
// XP2 pending 0x229b430
void GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * visualBuildingReference) {
    /* XP2 assembly
    0x229b430: jmp    1ef9710 <GameCore::Definition::Project::SetVisualBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x229b430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder
// XP2 pending 0x229b450
const char * GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b450: lea    rax,[rip+0xbb7707]        # 2e52b5e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cf3e>
    0x229b457: ret
    */
    throw "TODO: reconstruct 0x229b450";
}
// XP2 pending 0x229b4e0
void GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference) {
    /* XP2 assembly
    0x229b4e0: jmp    1f16380 <GameCore::Definition::Project::SetYieldConversionsCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>&&)@plt>
    */
    throw "TODO: reconstruct 0x229b4e0";
}
#endif // XP2 scaffold
