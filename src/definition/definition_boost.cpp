
#if 0 // XP2 scaffold
// GameCore::Definition::BoostBoostReferencePropertyBuilder
// XP2 pending 0x22842c0
const char * GameCore::Definition::BoostBoostReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22842c0: lea    rax,[rip+0xbc1298]        # 2e4555f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf93f>
    0x22842c7: ret
    */
    throw "TODO: reconstruct 0x22842c0";
}
// XP2 pending 0x2284320
void GameCore::Definition::BoostBoostReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::BoostName * boostReference) {
    /* XP2 assembly
    0x2284320: jmp    1eb3370 <GameCore::Definition::Boost::SetBoostReference(GameCore::Definition::BoostName const*)@plt>
    */
    throw "TODO: reconstruct 0x2284320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostBoostingCivicReferencePropertyBuilder
// XP2 pending 0x2284230
const char * GameCore::Definition::BoostBoostingCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284230: lea    rax,[rip+0xbc11fa]        # 2e45431 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf811>
    0x2284237: ret
    */
    throw "TODO: reconstruct 0x2284230";
}
// XP2 pending 0x2284270
void GameCore::Definition::BoostBoostingCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * boostingCivicReference) {
    /* XP2 assembly
    0x2284270: jmp    1e98de0 <GameCore::Definition::Boost::SetBoostingCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2284270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostBoostingTechReferencePropertyBuilder
// XP2 pending 0x2284290
const char * GameCore::Definition::BoostBoostingTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284290: lea    rax,[rip+0xbc122c]        # 2e454c3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf8a3>
    0x2284297: ret
    */
    throw "TODO: reconstruct 0x2284290";
}
// XP2 pending 0x22842a0
void GameCore::Definition::BoostBoostingTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * boostingTechReference) {
    /* XP2 assembly
    0x22842a0: jmp    1ea1000 <GameCore::Definition::Boost::SetBoostingTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x22842a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostBuildingReferencePropertyBuilder
// XP2 pending 0x2284350
const char * GameCore::Definition::BoostBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284350: lea    rax,[rip+0xbc1297]        # 2e455ee <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf9ce>
    0x2284357: ret
    */
    throw "TODO: reconstruct 0x2284350";
}
// XP2 pending 0x2284360
void GameCore::Definition::BoostBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2284360: jmp    1ed06d0 <GameCore::Definition::Boost::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x2284360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostCivicReferencePropertyBuilder
// XP2 pending 0x2284380
const char * GameCore::Definition::BoostCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284380: lea    rax,[rip+0xbc12fa]        # 2e45681 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfa61>
    0x2284387: ret
    */
    throw "TODO: reconstruct 0x2284380";
}
// XP2 pending 0x2284390
void GameCore::Definition::BoostCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2284390: jmp    1ee29d0 <GameCore::Definition::Boost::SetCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2284390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostCollectionBuilder
// XP2 pending 0x21ebb60
GameCore::Definition::Boost * GameCore::Definition::BoostCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ebb60: push   r14
    0x21ebb62: push   rbx
    0x21ebb63: push   rax
    0x21ebb64: mov    rbx,rdi
    0x21ebb67: mov    edi,0x178
    0x21ebb6c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ebb71: mov    r14,rax
    0x21ebb74: xor    esi,esi
    0x21ebb76: mov    edx,0x178
    0x21ebb7b: mov    rdi,r14
    0x21ebb7e: call   1f59c70 <memset@plt>
    0x21ebb83: mov    rdi,r14
    0x21ebb86: call   1e0a470 <GameCore::Definition::Boost::Boost()@plt>
    0x21ebb8b: mov    rax,QWORD PTR [rbx]
    0x21ebb8e: xor    esi,esi
    0x21ebb90: mov    rdi,rbx
    0x21ebb93: call   QWORD PTR [rax+0xf8]
    0x21ebb99: mov    rdi,r14
    0x21ebb9c: mov    esi,eax
    0x21ebb9e: call   1efbaa0 <GameCore::Definition::Boost::SetDatabaseRowId(int)@plt>
    0x21ebba3: mov    rax,QWORD PTR [rbx]
    0x21ebba6: mov    esi,0x1
    0x21ebbab: mov    rdi,rbx
    0x21ebbae: call   QWORD PTR [rax+0xf8]
    0x21ebbb4: mov    rdi,r14
    0x21ebbb7: mov    esi,eax
    0x21ebbb9: call   1e3e420 <GameCore::Definition::Boost::SetBoost(int)@plt>
    0x21ebbbe: mov    rax,QWORD PTR [rbx]
    0x21ebbc1: mov    esi,0x2
    0x21ebbc6: mov    rdi,rbx
    0x21ebbc9: call   QWORD PTR [rax+0xe8]
    0x21ebbcf: mov    rdi,r14
    0x21ebbd2: mov    rsi,rax
    0x21ebbd5: call   1e04050 <GameCore::Definition::Boost::SetBoostClass(char const*)@plt>
    0x21ebbda: mov    rax,QWORD PTR [rbx]
    0x21ebbdd: mov    esi,0x3
    0x21ebbe2: mov    rdi,rbx
    0x21ebbe5: call   QWORD PTR [rax+0xf8]
    0x21ebbeb: mov    rdi,r14
    0x21ebbee: mov    esi,eax
    0x21ebbf0: call   1ea73a0 <GameCore::Definition::Boost::SetBoostID(int)@plt>
    0x21ebbf5: mov    rax,QWORD PTR [rbx]
    0x21ebbf8: mov    esi,0x4
    0x21ebbfd: mov    rdi,rbx
    0x21ebc00: call   QWORD PTR [rax+0xd0]
    0x21ebc06: cmp    eax,0x5
    0x21ebc09: jne    21ebc12
    0x21ebc0b: xor    esi,esi
    0x21ebc0d: mov    rdi,r14
    0x21ebc10: jmp    21ebc29
    0x21ebc12: mov    rax,QWORD PTR [rbx]
    0x21ebc15: mov    esi,0x4
    0x21ebc1a: mov    rdi,rbx
    0x21ebc1d: call   QWORD PTR [rax+0xe8]
    0x21ebc23: mov    rdi,r14
    0x21ebc26: mov    rsi,rax
    0x21ebc29: call   1efb840 <GameCore::Definition::Boost::SetBoostingCivicType(char const*)@plt>
    0x21ebc2e: mov    rax,QWORD PTR [rbx]
    0x21ebc31: mov    esi,0x5
    0x21ebc36: mov    rdi,rbx
    0x21ebc39: call   QWORD PTR [rax+0xd0]
    0x21ebc3f: cmp    eax,0x5
    0x21ebc42: jne    21ebc4b
    0x21ebc44: xor    esi,esi
    0x21ebc46: mov    rdi,r14
    0x21ebc49: jmp    21ebc62
    0x21ebc4b: mov    rax,QWORD PTR [rbx]
    0x21ebc4e: mov    esi,0x5
    0x21ebc53: mov    rdi,rbx
    0x21ebc56: call   QWORD PTR [rax+0xe8]
    0x21ebc5c: mov    rdi,r14
    0x21ebc5f: mov    rsi,rax
    0x21ebc62: call   1f46ed0 <GameCore::Definition::Boost::SetBoostingTechType(char const*)@plt>
    0x21ebc67: mov    rax,QWORD PTR [rbx]
    0x21ebc6a: mov    esi,0x6
    0x21ebc6f: mov    rdi,rbx
    0x21ebc72: call   QWORD PTR [rax+0xd0]
    0x21ebc78: cmp    eax,0x5
    0x21ebc7b: jne    21ebc84
    0x21ebc7d: xor    esi,esi
    0x21ebc7f: mov    rdi,r14
    0x21ebc82: jmp    21ebc9b
    0x21ebc84: mov    rax,QWORD PTR [rbx]
    0x21ebc87: mov    esi,0x6
    0x21ebc8c: mov    rdi,rbx
    0x21ebc8f: call   QWORD PTR [rax+0xe8]
    0x21ebc95: mov    rdi,r14
    0x21ebc98: mov    rsi,rax
    0x21ebc9b: call   1ece670 <GameCore::Definition::Boost::SetBuildingType(char const*)@plt>
    0x21ebca0: mov    rax,QWORD PTR [rbx]
    0x21ebca3: mov    esi,0x7
    0x21ebca8: mov    rdi,rbx
    0x21ebcab: call   QWORD PTR [rax+0xd0]
    0x21ebcb1: cmp    eax,0x5
    0x21ebcb4: jne    21ebcbd
    0x21ebcb6: xor    esi,esi
    0x21ebcb8: mov    rdi,r14
    0x21ebcbb: jmp    21ebcd4
    0x21ebcbd: mov    rax,QWORD PTR [rbx]
    0x21ebcc0: mov    esi,0x7
    0x21ebcc5: mov    rdi,rbx
    0x21ebcc8: call   QWORD PTR [rax+0xe8]
    0x21ebcce: mov    rdi,r14
    0x21ebcd1: mov    rsi,rax
    0x21ebcd4: call   1fb46b0 <GameCore::Definition::Boost::SetCivicType(char const*)@plt>
    0x21ebcd9: mov    rax,QWORD PTR [rbx]
    0x21ebcdc: mov    esi,0x8
    0x21ebce1: mov    rdi,rbx
    0x21ebce4: call   QWORD PTR [rax+0xd0]
    0x21ebcea: cmp    eax,0x5
    0x21ebced: jne    21ebcf6
    0x21ebcef: xor    esi,esi
    0x21ebcf1: mov    rdi,r14
    0x21ebcf4: jmp    21ebd0d
    0x21ebcf6: mov    rax,QWORD PTR [rbx]
    0x21ebcf9: mov    esi,0x8
    0x21ebcfe: mov    rdi,rbx
    0x21ebd01: call   QWORD PTR [rax+0xe8]
    0x21ebd07: mov    rdi,r14
    0x21ebd0a: mov    rsi,rax
    0x21ebd0d: call   1f52a30 <GameCore::Definition::Boost::SetDistrictType(char const*)@plt>
    0x21ebd12: mov    rax,QWORD PTR [rbx]
    0x21ebd15: mov    esi,0x9
    0x21ebd1a: mov    rdi,rbx
    0x21ebd1d: call   QWORD PTR [rax+0xd0]
    0x21ebd23: cmp    eax,0x5
    0x21ebd26: jne    21ebd2f
    0x21ebd28: xor    esi,esi
    0x21ebd2a: mov    rdi,r14
    0x21ebd2d: jmp    21ebd46
    0x21ebd2f: mov    rax,QWORD PTR [rbx]
    0x21ebd32: mov    esi,0x9
    0x21ebd37: mov    rdi,rbx
    0x21ebd3a: call   QWORD PTR [rax+0xe8]
    0x21ebd40: mov    rdi,r14
    0x21ebd43: mov    rsi,rax
    0x21ebd46: call   1fb80f0 <GameCore::Definition::Boost::SetGovernmentSlotType(char const*)@plt>
    0x21ebd4b: mov    rax,QWORD PTR [rbx]
    0x21ebd4e: mov    esi,0xa
    0x21ebd53: mov    rdi,rbx
    0x21ebd56: call   QWORD PTR [rax+0xd0]
    0x21ebd5c: cmp    eax,0x5
    0x21ebd5f: jne    21ebd68
    0x21ebd61: xor    esi,esi
    0x21ebd63: mov    rdi,r14
    0x21ebd66: jmp    21ebd7f
    0x21ebd68: mov    rax,QWORD PTR [rbx]
    0x21ebd6b: mov    esi,0xa
    0x21ebd70: mov    rdi,rbx
    0x21ebd73: call   QWORD PTR [rax+0xe8]
    0x21ebd79: mov    rdi,r14
    0x21ebd7c: mov    rsi,rax
    0x21ebd7f: call   1ec0160 <GameCore::Definition::Boost::SetGovernmentTierType(char const*)@plt>
    0x21ebd84: mov    rax,QWORD PTR [rbx]
    0x21ebd87: mov    esi,0xb
    0x21ebd8c: mov    rdi,rbx
    0x21ebd8f: call   QWORD PTR [rax+0xd0]
    0x21ebd95: cmp    eax,0x5
    0x21ebd98: jne    21ebda1
    0x21ebd9a: xor    esi,esi
    0x21ebd9c: mov    rdi,r14
    0x21ebd9f: jmp    21ebdb8
    0x21ebda1: mov    rax,QWORD PTR [rbx]
    0x21ebda4: mov    esi,0xb
    0x21ebda9: mov    rdi,rbx
    0x21ebdac: call   QWORD PTR [rax+0xe8]
    0x21ebdb2: mov    rdi,r14
    0x21ebdb5: mov    rsi,rax
    0x21ebdb8: call   1f407a0 <GameCore::Definition::Boost::SetImprovementType(char const*)@plt>
    0x21ebdbd: mov    rax,QWORD PTR [rbx]
    0x21ebdc0: mov    esi,0xc
    0x21ebdc5: mov    rdi,rbx
    0x21ebdc8: call   QWORD PTR [rax+0xf8]
    0x21ebdce: mov    rdi,r14
    0x21ebdd1: mov    esi,eax
    0x21ebdd3: call   1e91cd0 <GameCore::Definition::Boost::SetNumItems(int)@plt>
    0x21ebdd8: mov    rax,QWORD PTR [rbx]
    0x21ebddb: mov    esi,0xd
    0x21ebde0: mov    rdi,rbx
    0x21ebde3: call   QWORD PTR [rax+0xd0]
    0x21ebde9: cmp    eax,0x5
    0x21ebdec: jne    21ebdf5
    0x21ebdee: xor    esi,esi
    0x21ebdf0: mov    rdi,r14
    0x21ebdf3: jmp    21ebe0c
    0x21ebdf5: mov    rax,QWORD PTR [rbx]
    0x21ebdf8: mov    esi,0xd
    0x21ebdfd: mov    rdi,rbx
    0x21ebe00: call   QWORD PTR [rax+0xe8]
    0x21ebe06: mov    rdi,r14
    0x21ebe09: mov    rsi,rax
    0x21ebe0c: call   1f4a380 <GameCore::Definition::Boost::SetRequirementSetId(char const*)@plt>
    0x21ebe11: mov    rax,QWORD PTR [rbx]
    0x21ebe14: mov    esi,0xe
    0x21ebe19: mov    rdi,rbx
    0x21ebe1c: call   QWORD PTR [rax+0xf0]
    0x21ebe22: movzx  esi,al
    0x21ebe25: mov    rdi,r14
    0x21ebe28: call   1e98750 <GameCore::Definition::Boost::SetIsRequiresResource(bool)@plt>
    0x21ebe2d: mov    rax,QWORD PTR [rbx]
    0x21ebe30: mov    esi,0xf
    0x21ebe35: mov    rdi,rbx
    0x21ebe38: call   QWORD PTR [rax+0xd0]
    0x21ebe3e: cmp    eax,0x5
    0x21ebe41: jne    21ebe4a
    0x21ebe43: xor    esi,esi
    0x21ebe45: mov    rdi,r14
    0x21ebe48: jmp    21ebe61
    0x21ebe4a: mov    rax,QWORD PTR [rbx]
    0x21ebe4d: mov    esi,0xf
    0x21ebe52: mov    rdi,rbx
    0x21ebe55: call   QWORD PTR [rax+0xe8]
    0x21ebe5b: mov    rdi,r14
    0x21ebe5e: mov    rsi,rax
    0x21ebe61: call   1e07e60 <GameCore::Definition::Boost::SetResourceType(char const*)@plt>
    0x21ebe66: mov    rax,QWORD PTR [rbx]
    0x21ebe69: mov    esi,0x10
    0x21ebe6e: mov    rdi,rbx
    0x21ebe71: call   QWORD PTR [rax+0xd0]
    0x21ebe77: cmp    eax,0x5
    0x21ebe7a: jne    21ebe83
    0x21ebe7c: xor    esi,esi
    0x21ebe7e: mov    rdi,r14
    0x21ebe81: jmp    21ebe9a
    0x21ebe83: mov    rax,QWORD PTR [rbx]
    0x21ebe86: mov    esi,0x10
    0x21ebe8b: mov    rdi,rbx
    0x21ebe8e: call   QWORD PTR [rax+0xe8]
    0x21ebe94: mov    rdi,r14
    0x21ebe97: mov    rsi,rax
    0x21ebe9a: call   1e73660 <GameCore::Definition::Boost::SetTechnologyType(char const*)@plt>
    0x21ebe9f: mov    rax,QWORD PTR [rbx]
    0x21ebea2: mov    esi,0x11
    0x21ebea7: mov    rdi,rbx
    0x21ebeaa: call   QWORD PTR [rax+0xe8]
    0x21ebeb0: mov    rdi,r14
    0x21ebeb3: mov    rsi,rax
    0x21ebeb6: call   1ea3fa0 <GameCore::Definition::Boost::SetTriggerDescription(char const*)@plt>
    0x21ebebb: mov    rax,QWORD PTR [rbx]
    0x21ebebe: mov    esi,0x12
    0x21ebec3: mov    rdi,rbx
    0x21ebec6: call   QWORD PTR [rax+0xf8]
    0x21ebecc: mov    rdi,r14
    0x21ebecf: mov    esi,eax
    0x21ebed1: call   1e0b500 <GameCore::Definition::Boost::SetTriggerId(int)@plt>
    0x21ebed6: mov    rax,QWORD PTR [rbx]
    0x21ebed9: mov    esi,0x13
    0x21ebede: mov    rdi,rbx
    0x21ebee1: call   QWORD PTR [rax+0xe8]
    0x21ebee7: mov    rdi,r14
    0x21ebeea: mov    rsi,rax
    0x21ebeed: call   1f6fef0 <GameCore::Definition::Boost::SetTriggerLongDescription(char const*)@plt>
    0x21ebef2: mov    rax,QWORD PTR [rbx]
    0x21ebef5: mov    esi,0x14
    0x21ebefa: mov    rdi,rbx
    0x21ebefd: call   QWORD PTR [rax+0xd0]
    0x21ebf03: cmp    eax,0x5
    0x21ebf06: jne    21ebf0f
    0x21ebf08: xor    esi,esi
    0x21ebf0a: mov    rdi,r14
    0x21ebf0d: jmp    21ebf26
    0x21ebf0f: mov    rax,QWORD PTR [rbx]
    0x21ebf12: mov    esi,0x14
    0x21ebf17: mov    rdi,rbx
    0x21ebf1a: call   QWORD PTR [rax+0xe8]
    0x21ebf20: mov    rdi,r14
    0x21ebf23: mov    rsi,rax
    0x21ebf26: call   1e7a0e0 <GameCore::Definition::Boost::SetUnit1Type(char const*)@plt>
    0x21ebf2b: mov    rax,QWORD PTR [rbx]
    0x21ebf2e: mov    esi,0x15
    0x21ebf33: mov    rdi,rbx
    0x21ebf36: call   QWORD PTR [rax+0xd0]
    0x21ebf3c: cmp    eax,0x5
    0x21ebf3f: jne    21ebf48
    0x21ebf41: xor    esi,esi
    0x21ebf43: mov    rdi,r14
    0x21ebf46: jmp    21ebf5f
    0x21ebf48: mov    rax,QWORD PTR [rbx]
    0x21ebf4b: mov    esi,0x15
    0x21ebf50: mov    rdi,rbx
    0x21ebf53: call   QWORD PTR [rax+0xe8]
    0x21ebf59: mov    rdi,r14
    0x21ebf5c: mov    rsi,rax
    0x21ebf5f: call   1ee3870 <GameCore::Definition::Boost::SetUnit2Type(char const*)@plt>
    0x21ebf64: mov    rax,r14
    0x21ebf67: add    rsp,0x8
    0x21ebf6b: pop    rbx
    0x21ebf6c: pop    r14
    0x21ebf6e: ret
    0x21ebf6f: mov    rbx,rax
    0x21ebf72: mov    rdi,r14
    0x21ebf75: call   1e79f60 <operator delete(void*)@plt>
    0x21ebf7a: mov    rdi,rbx
    0x21ebf7d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ebb60";
}
// XP2 pending 0x21ebf90
const char * GameCore::Definition::BoostCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ebf90: lea    rax,[rip+0xc4ae8a]        # 2e36e21 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1201>
    0x21ebf97: ret
    */
    throw "TODO: reconstruct 0x21ebf90";
}
// XP2 pending 0x21ebfa0
const char * GameCore::Definition::BoostCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ebfa0: lea    rax,[rip+0xc4ae96]        # 2e36e3d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x121d>
    0x21ebfa7: ret
    */
    throw "TODO: reconstruct 0x21ebfa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostDistrictReferencePropertyBuilder
// XP2 pending 0x22843b0
const char * GameCore::Definition::BoostDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22843b0: lea    rax,[rip+0xbc1354]        # 2e4570b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfaeb>
    0x22843b7: ret
    */
    throw "TODO: reconstruct 0x22843b0";
}
// XP2 pending 0x22843c0
void GameCore::Definition::BoostDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x22843c0: jmp    1e63620 <GameCore::Definition::Boost::SetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x22843c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostGovernmentTierReferencePropertyBuilder
// XP2 pending 0x22843e0
const char * GameCore::Definition::BoostGovernmentTierReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22843e0: lea    rax,[rip+0xbc13b7]        # 2e4579e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfb7e>
    0x22843e7: ret
    */
    throw "TODO: reconstruct 0x22843e0";
}
// XP2 pending 0x2284440
void GameCore::Definition::BoostGovernmentTierReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::GovernmentTier * governmentTierReference) {
    /* XP2 assembly
    0x2284440: jmp    1eb12c0 <GameCore::Definition::Boost::SetGovernmentTierReference(GameCore::Definition::GovernmentTier const*)@plt>
    */
    throw "TODO: reconstruct 0x2284440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostImprovementReferencePropertyBuilder
// XP2 pending 0x2284470
const char * GameCore::Definition::BoostImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284470: lea    rax,[rip+0xbc13c2]        # 2e45839 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfc19>
    0x2284477: ret
    */
    throw "TODO: reconstruct 0x2284470";
}
// XP2 pending 0x2284480
void GameCore::Definition::BoostImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2284480: jmp    1e9ce40 <GameCore::Definition::Boost::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    throw "TODO: reconstruct 0x2284480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostResourceReferencePropertyBuilder
// XP2 pending 0x22844a0
const char * GameCore::Definition::BoostResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22844a0: lea    rax,[rip+0xbc142e]        # 2e458d5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfcb5>
    0x22844a7: ret
    */
    throw "TODO: reconstruct 0x22844a0";
}
// XP2 pending 0x22844b0
void GameCore::Definition::BoostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x22844b0: jmp    1e9b620 <GameCore::Definition::Boost::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x22844b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostTechnologyReferencePropertyBuilder
// XP2 pending 0x22844d0
const char * GameCore::Definition::BoostTechnologyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22844d0: lea    rax,[rip+0xbc1491]        # 2e45968 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfd48>
    0x22844d7: ret
    */
    throw "TODO: reconstruct 0x22844d0";
}
// XP2 pending 0x22844e0
void GameCore::Definition::BoostTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x22844e0: jmp    1ee9210 <GameCore::Definition::Boost::SetTechnologyReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x22844e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostUnit1ReferencePropertyBuilder
// XP2 pending 0x2284500
const char * GameCore::Definition::BoostUnit1ReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284500: lea    rax,[rip+0xbc14fb]        # 2e45a02 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfde2>
    0x2284507: ret
    */
    throw "TODO: reconstruct 0x2284500";
}
// XP2 pending 0x2284510
void GameCore::Definition::BoostUnit1ReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit1Reference) {
    /* XP2 assembly
    0x2284510: jmp    1eb7690 <GameCore::Definition::Boost::SetUnit1Reference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x2284510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostUnit2ReferencePropertyBuilder
// XP2 pending 0x2284530
const char * GameCore::Definition::BoostUnit2ReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284530: lea    rax,[rip+0xbc1553]        # 2e45a8a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfe6a>
    0x2284537: ret
    */
    throw "TODO: reconstruct 0x2284530";
}
// XP2 pending 0x2284540
void GameCore::Definition::BoostUnit2ReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit2Reference) {
    /* XP2 assembly
    0x2284540: jmp    1f291a0 <GameCore::Definition::Boost::SetUnit2Reference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x2284540";
}
#endif // XP2 scaffold
