
#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiInfoCollectionPropertyBuilder
// XP2 pending 0x2323860
const char * GameCore::Definition::UnitAiInfoCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323860: lea    rax,[rip+0xb33d17]        # 2e5757e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2195e>
    0x2323867: ret
    */
    throw "TODO: reconstruct 0x2323860";
}
// XP2 pending 0x23238f0
void GameCore::Definition::UnitAiInfoCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitAiInfoReferenceCollection && aiInfoCollection) {
    /* XP2 assembly
    0x23238f0: jmp    1e20550 <GameCore::Definition::Unit::SetAiInfoCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>&&)@plt>
    */
    throw "TODO: reconstruct 0x23238f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder
// XP2 pending 0x2323be0
const char * GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323be0: lea    rax,[rip+0xb33a1b]        # 2e57602 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x219e2>
    0x2323be7: ret
    */
    throw "TODO: reconstruct 0x2323be0";
}
// XP2 pending 0x2323c70
void GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && baseUnitCollection) {
    /* XP2 assembly
    0x2323c70: jmp    1f6dd50 <GameCore::Definition::Unit::SetBaseUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>&&)@plt>
    */
    throw "TODO: reconstruct 0x2323c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder
// XP2 pending 0x2323f60
const char * GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323f60: lea    rax,[rip+0xb33723]        # 2e5768a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21a6a>
    0x2323f67: ret
    */
    throw "TODO: reconstruct 0x2323f60";
}
// XP2 pending 0x2323f70
void GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    /* XP2 assembly
    0x2323f70: jmp    1f75f90 <GameCore::Definition::Unit::SetBonusMinorStartingUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>&&)@plt>
    */
    throw "TODO: reconstruct 0x2323f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCaptureCollectionPropertyBuilder
// XP2 pending 0x2323f90
const char * GameCore::Definition::UnitCaptureCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323f90: lea    rax,[rip+0xb3377f]        # 2e57716 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21af6>
    0x2323f97: ret
    */
    throw "TODO: reconstruct 0x2323f90";
}
// XP2 pending 0x2324020
void GameCore::Definition::UnitCaptureCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitCaptureReferenceCollection && captureCollection) {
    /* XP2 assembly
    0x2324020: jmp    1effc90 <GameCore::Definition::Unit::SetCaptureCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>&&)@plt>
    */
    throw "TODO: reconstruct 0x2324020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCollectionBuilder
// XP2 pending 0x221b780
GameCore::Definition::Unit * GameCore::Definition::UnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221b780: push   r15
    0x221b782: push   r14
    0x221b784: push   rbx
    0x221b785: sub    rsp,0x10
    0x221b789: mov    rbx,rdi
    0x221b78c: mov    edi,0x2f8
    0x221b791: call   1e72570 <operator new(unsigned long)@plt>
    0x221b796: mov    r14,rax
    0x221b799: xor    esi,esi
    0x221b79b: mov    edx,0x2f8
    0x221b7a0: mov    rdi,r14
    0x221b7a3: call   1f59c70 <memset@plt>
    0x221b7a8: mov    rdi,r14
    0x221b7ab: call   1ee7800 <GameCore::Definition::Unit::Unit()@plt>
    0x221b7b0: mov    rax,QWORD PTR [rbx]
    0x221b7b3: xor    esi,esi
    0x221b7b5: mov    rdi,rbx
    0x221b7b8: call   QWORD PTR [rax+0xf8]
    0x221b7be: mov    rdi,r14
    0x221b7c1: mov    esi,eax
    0x221b7c3: call   1e0ae40 <GameCore::Definition::Unit::SetDatabaseRowId(int)@plt>
    0x221b7c8: mov    rax,QWORD PTR [rbx]
    0x221b7cb: mov    esi,0x1
    0x221b7d0: mov    rdi,rbx
    0x221b7d3: call   QWORD PTR [rax+0xd0]
    0x221b7d9: cmp    eax,0x5
    0x221b7dc: jne    221b7e5
    0x221b7de: xor    esi,esi
    0x221b7e0: mov    rdi,r14
    0x221b7e3: jmp    221b7fc
    0x221b7e5: mov    rax,QWORD PTR [rbx]
    0x221b7e8: mov    esi,0x1
    0x221b7ed: mov    rdi,rbx
    0x221b7f0: call   QWORD PTR [rax+0xe8]
    0x221b7f6: mov    rdi,r14
    0x221b7f9: mov    rsi,rax
    0x221b7fc: call   1f102b0 <GameCore::Definition::Unit::SetAdvisorType(char const*)@plt>
    0x221b801: mov    rax,QWORD PTR [rbx]
    0x221b804: mov    esi,0x2
    0x221b809: mov    rdi,rbx
    0x221b80c: call   QWORD PTR [rax+0xf8]
    0x221b812: mov    rdi,r14
    0x221b815: mov    esi,eax
    0x221b817: call   1e11c40 <GameCore::Definition::Unit::SetAirSlots(int)@plt>
    0x221b81c: mov    rax,QWORD PTR [rbx]
    0x221b81f: mov    esi,0x3
    0x221b824: mov    rdi,rbx
    0x221b827: call   QWORD PTR [rax+0xf0]
    0x221b82d: movzx  esi,al
    0x221b830: mov    rdi,r14
    0x221b833: call   1e32740 <GameCore::Definition::Unit::SetIsAllowBarbarians(bool)@plt>
    0x221b838: mov    rax,QWORD PTR [rbx]
    0x221b83b: mov    esi,0x4
    0x221b840: mov    rdi,rbx
    0x221b843: call   QWORD PTR [rax+0xf8]
    0x221b849: mov    rdi,r14
    0x221b84c: mov    esi,eax
    0x221b84e: call   1ec02b0 <GameCore::Definition::Unit::SetAntiAirCombat(int)@plt>
    0x221b853: mov    rax,QWORD PTR [rbx]
    0x221b856: mov    esi,0x5
    0x221b85b: mov    rdi,rbx
    0x221b85e: call   QWORD PTR [rax+0xf8]
    0x221b864: mov    rdi,r14
    0x221b867: mov    esi,eax
    0x221b869: call   1e03b20 <GameCore::Definition::Unit::SetBaseMoves(int)@plt>
    0x221b86e: mov    rax,QWORD PTR [rbx]
    0x221b871: mov    esi,0x6
    0x221b876: mov    rdi,rbx
    0x221b879: call   QWORD PTR [rax+0xf8]
    0x221b87f: mov    rdi,r14
    0x221b882: mov    esi,eax
    0x221b884: call   1f5d920 <GameCore::Definition::Unit::SetBaseSightRange(int)@plt>
    0x221b889: mov    rax,QWORD PTR [rbx]
    0x221b88c: mov    esi,0x7
    0x221b891: mov    rdi,rbx
    0x221b894: call   QWORD PTR [rax+0xf8]
    0x221b89a: mov    rdi,r14
    0x221b89d: mov    esi,eax
    0x221b89f: call   1ef8540 <GameCore::Definition::Unit::SetBombard(int)@plt>
    0x221b8a4: mov    rax,QWORD PTR [rbx]
    0x221b8a7: mov    esi,0x8
    0x221b8ac: mov    rdi,rbx
    0x221b8af: call   QWORD PTR [rax+0xf8]
    0x221b8b5: mov    rdi,r14
    0x221b8b8: mov    esi,eax
    0x221b8ba: call   1e81960 <GameCore::Definition::Unit::SetBuildCharges(int)@plt>
    0x221b8bf: mov    rax,QWORD PTR [rbx]
    0x221b8c2: mov    esi,0x9
    0x221b8c7: mov    rdi,rbx
    0x221b8ca: call   QWORD PTR [rax+0xf0]
    0x221b8d0: movzx  esi,al
    0x221b8d3: mov    rdi,r14
    0x221b8d6: call   1e23d60 <GameCore::Definition::Unit::SetIsCanCapture(bool)@plt>
    0x221b8db: mov    rax,QWORD PTR [rbx]
    0x221b8de: mov    esi,0xa
    0x221b8e3: mov    rdi,rbx
    0x221b8e6: call   QWORD PTR [rax+0xf0]
    0x221b8ec: movzx  esi,al
    0x221b8ef: mov    rdi,r14
    0x221b8f2: call   1f4f1c0 <GameCore::Definition::Unit::SetIsCanEarnExperience(bool)@plt>
    0x221b8f7: mov    rax,QWORD PTR [rbx]
    0x221b8fa: mov    esi,0xb
    0x221b8ff: mov    rdi,rbx
    0x221b902: call   QWORD PTR [rax+0xf0]
    0x221b908: movzx  esi,al
    0x221b90b: mov    rdi,r14
    0x221b90e: call   1f963f0 <GameCore::Definition::Unit::SetIsCanRetreatWhenCaptured(bool)@plt>
    0x221b913: mov    rax,QWORD PTR [rbx]
    0x221b916: mov    esi,0xc
    0x221b91b: mov    rdi,rbx
    0x221b91e: call   QWORD PTR [rax+0xf0]
    0x221b924: movzx  esi,al
    0x221b927: mov    rdi,r14
    0x221b92a: call   1e46450 <GameCore::Definition::Unit::SetIsCanTargetAir(bool)@plt>
    0x221b92f: mov    rax,QWORD PTR [rbx]
    0x221b932: mov    esi,0xd
    0x221b937: mov    rdi,rbx
    0x221b93a: call   QWORD PTR [rax+0xf0]
    0x221b940: movzx  esi,al
    0x221b943: mov    rdi,r14
    0x221b946: call   1fb4ab0 <GameCore::Definition::Unit::SetIsCanTrain(bool)@plt>
    0x221b94b: mov    rax,QWORD PTR [rbx]
    0x221b94e: mov    esi,0xe
    0x221b953: mov    rdi,rbx
    0x221b956: call   QWORD PTR [rax+0xf8]
    0x221b95c: mov    rdi,r14
    0x221b95f: mov    esi,eax
    0x221b961: call   1ef7d50 <GameCore::Definition::Unit::SetCombat(int)@plt>
    0x221b966: mov    rax,QWORD PTR [rbx]
    0x221b969: mov    esi,0xf
    0x221b96e: mov    rdi,rbx
    0x221b971: call   QWORD PTR [rax+0xf8]
    0x221b977: mov    rdi,r14
    0x221b97a: mov    esi,eax
    0x221b97c: call   1f57970 <GameCore::Definition::Unit::SetCost(int)@plt>
    0x221b981: mov    rax,QWORD PTR [rbx]
    0x221b984: mov    esi,0x10
    0x221b989: mov    rdi,rbx
    0x221b98c: call   QWORD PTR [rax+0xe8]
    0x221b992: mov    rdi,r14
    0x221b995: mov    rsi,rax
    0x221b998: call   1e73650 <GameCore::Definition::Unit::SetCostProgressionModel(char const*)@plt>
    0x221b99d: mov    rax,QWORD PTR [rbx]
    0x221b9a0: mov    esi,0x11
    0x221b9a5: mov    rdi,rbx
    0x221b9a8: call   QWORD PTR [rax+0xf8]
    0x221b9ae: mov    rdi,r14
    0x221b9b1: mov    esi,eax
    0x221b9b3: call   1ea5130 <GameCore::Definition::Unit::SetCostProgressionParam1(int)@plt>
    0x221b9b8: mov    rax,QWORD PTR [rbx]
    0x221b9bb: mov    esi,0x12
    0x221b9c0: mov    rdi,rbx
    0x221b9c3: call   QWORD PTR [rax+0xd0]
    0x221b9c9: cmp    eax,0x5
    0x221b9cc: jne    221b9d5
    0x221b9ce: xor    esi,esi
    0x221b9d0: mov    rdi,r14
    0x221b9d3: jmp    221b9ec
    0x221b9d5: mov    rax,QWORD PTR [rbx]
    0x221b9d8: mov    esi,0x12
    0x221b9dd: mov    rdi,rbx
    0x221b9e0: call   QWORD PTR [rax+0xe8]
    0x221b9e6: mov    rdi,r14
    0x221b9e9: mov    rsi,rax
    0x221b9ec: call   1fab5e0 <GameCore::Definition::Unit::SetDescription(char const*)@plt>
    0x221b9f1: mov    rax,QWORD PTR [rbx]
    0x221b9f4: mov    esi,0x13
    0x221b9f9: mov    rdi,rbx
    0x221b9fc: call   QWORD PTR [rax+0xf8]
    0x221ba02: mov    rdi,r14
    0x221ba05: mov    esi,eax
    0x221ba07: call   1f51f50 <GameCore::Definition::Unit::SetDisasterCharges(int)@plt>
    0x221ba0c: mov    rax,QWORD PTR [rbx]
    0x221ba0f: mov    esi,0x14
    0x221ba14: mov    rdi,rbx
    0x221ba17: call   QWORD PTR [rax+0xe8]
    0x221ba1d: mov    rdi,r14
    0x221ba20: mov    rsi,rax
    0x221ba23: call   1f23630 <GameCore::Definition::Unit::SetDomain(char const*)@plt>
    0x221ba28: mov    rax,QWORD PTR [rbx]
    0x221ba2b: mov    esi,0x15
    0x221ba30: mov    rdi,rbx
    0x221ba33: call   QWORD PTR [rax+0xf0]
    0x221ba39: movzx  esi,al
    0x221ba3c: mov    rdi,r14
    0x221ba3f: call   1e23d70 <GameCore::Definition::Unit::SetIsEnabledByReligion(bool)@plt>
    0x221ba44: mov    rax,QWORD PTR [rbx]
    0x221ba47: mov    esi,0x16
    0x221ba4c: mov    rdi,rbx
    0x221ba4f: call   QWORD PTR [rax+0xf0]
    0x221ba55: movzx  esi,al
    0x221ba58: mov    rdi,r14
    0x221ba5b: call   1f46940 <GameCore::Definition::Unit::SetIsEvangelizeBelief(bool)@plt>
    0x221ba60: mov    rax,QWORD PTR [rbx]
    0x221ba63: mov    esi,0x17
    0x221ba68: mov    rdi,rbx
    0x221ba6b: call   QWORD PTR [rax+0xf0]
    0x221ba71: movzx  esi,al
    0x221ba74: mov    rdi,r14
    0x221ba77: call   1e06810 <GameCore::Definition::Unit::SetIsExtractsArtifacts(bool)@plt>
    0x221ba7c: mov    rax,QWORD PTR [rbx]
    0x221ba7f: mov    esi,0x18
    0x221ba84: mov    rdi,rbx
    0x221ba87: call   QWORD PTR [rax+0xd0]
    0x221ba8d: cmp    eax,0x5
    0x221ba90: jne    221ba99
    0x221ba92: xor    esi,esi
    0x221ba94: mov    rdi,r14
    0x221ba97: jmp    221bab0
    0x221ba99: mov    rax,QWORD PTR [rbx]
    0x221ba9c: mov    esi,0x18
    0x221baa1: mov    rdi,rbx
    0x221baa4: call   QWORD PTR [rax+0xe8]
    0x221baaa: mov    rdi,r14
    0x221baad: mov    rsi,rax
    0x221bab0: call   1e41040 <GameCore::Definition::Unit::SetFlavor(char const*)@plt>
    0x221bab5: mov    rax,QWORD PTR [rbx]
    0x221bab8: mov    esi,0x19
    0x221babd: mov    rdi,rbx
    0x221bac0: call   QWORD PTR [rax+0xe8]
    0x221bac6: mov    rdi,r14
    0x221bac9: mov    rsi,rax
    0x221bacc: call   1e754c0 <GameCore::Definition::Unit::SetFormationClass(char const*)@plt>
    0x221bad1: mov    rax,QWORD PTR [rbx]
    0x221bad4: mov    esi,0x1a
    0x221bad9: mov    rdi,rbx
    0x221badc: call   QWORD PTR [rax+0xf0]
    0x221bae2: movzx  esi,al
    0x221bae5: mov    rdi,r14
    0x221bae8: call   1e9fde0 <GameCore::Definition::Unit::SetIsFoundCity(bool)@plt>
    0x221baed: mov    rax,QWORD PTR [rbx]
    0x221baf0: mov    esi,0x1b
    0x221baf5: mov    rdi,rbx
    0x221baf8: call   QWORD PTR [rax+0xf0]
    0x221bafe: movzx  esi,al
    0x221bb01: mov    rdi,r14
    0x221bb04: call   1e396d0 <GameCore::Definition::Unit::SetIsFoundReligion(bool)@plt>
    0x221bb09: mov    rax,QWORD PTR [rbx]
    0x221bb0c: mov    esi,0x1c
    0x221bb11: mov    rdi,rbx
    0x221bb14: call   QWORD PTR [rax+0xf0]
    0x221bb1a: movzx  esi,al
    0x221bb1d: mov    rdi,r14
    0x221bb20: call   1ee8930 <GameCore::Definition::Unit::SetIsIgnoreMoves(bool)@plt>
    0x221bb25: mov    rax,QWORD PTR [rbx]
    0x221bb28: mov    esi,0x1d
    0x221bb2d: mov    rdi,rbx
    0x221bb30: call   QWORD PTR [rax+0xf0]
    0x221bb36: movzx  esi,al
    0x221bb39: mov    rdi,r14
    0x221bb3c: call   1ee3d90 <GameCore::Definition::Unit::SetIsImmediatelyName(bool)@plt>
    0x221bb41: mov    rax,QWORD PTR [rbx]
    0x221bb44: mov    esi,0x1e
    0x221bb49: mov    rdi,rbx
    0x221bb4c: call   QWORD PTR [rax+0xf8]
    0x221bb52: mov    rdi,r14
    0x221bb55: mov    esi,eax
    0x221bb57: call   1f19520 <GameCore::Definition::Unit::SetInitialLevel(int)@plt>
    0x221bb5c: mov    rax,QWORD PTR [rbx]
    0x221bb5f: mov    esi,0x1f
    0x221bb64: mov    rdi,rbx
    0x221bb67: call   QWORD PTR [rax+0xf0]
    0x221bb6d: movzx  esi,al
    0x221bb70: mov    rdi,r14
    0x221bb73: call   1ef7680 <GameCore::Definition::Unit::SetIsLaunchInquisition(bool)@plt>
    0x221bb78: mov    rax,QWORD PTR [rbx]
    0x221bb7b: mov    esi,0x20
    0x221bb80: mov    rdi,rbx
    0x221bb83: call   QWORD PTR [rax+0xd0]
    0x221bb89: cmp    eax,0x5
    0x221bb8c: jne    221bb95
    0x221bb8e: xor    esi,esi
    0x221bb90: mov    rdi,r14
    0x221bb93: jmp    221bbac
    0x221bb95: mov    rax,QWORD PTR [rbx]
    0x221bb98: mov    esi,0x20
    0x221bb9d: mov    rdi,rbx
    0x221bba0: call   QWORD PTR [rax+0xe8]
    0x221bba6: mov    rdi,r14
    0x221bba9: mov    rsi,rax
    0x221bbac: call   1eac860 <GameCore::Definition::Unit::SetLeaderType(char const*)@plt>
    0x221bbb1: mov    rax,QWORD PTR [rbx]
    0x221bbb4: mov    esi,0x21
    0x221bbb9: mov    rdi,rbx
    0x221bbbc: call   QWORD PTR [rax+0xf8]
    0x221bbc2: mov    rdi,r14
    0x221bbc5: mov    esi,eax
    0x221bbc7: call   1efdad0 <GameCore::Definition::Unit::SetMaintenance(int)@plt>
    0x221bbcc: mov    rax,QWORD PTR [rbx]
    0x221bbcf: mov    esi,0x22
    0x221bbd4: mov    rdi,rbx
    0x221bbd7: call   QWORD PTR [rax+0xf0]
    0x221bbdd: movzx  esi,al
    0x221bbe0: mov    rdi,r14
    0x221bbe3: call   1e3cc70 <GameCore::Definition::Unit::SetIsMakeTradeRoute(bool)@plt>
    0x221bbe8: mov    rax,QWORD PTR [rbx]
    0x221bbeb: mov    esi,0x23
    0x221bbf0: mov    rdi,rbx
    0x221bbf3: call   QWORD PTR [rax+0xd0]
    0x221bbf9: cmp    eax,0x5
    0x221bbfc: jne    221bc05
    0x221bbfe: xor    esi,esi
    0x221bc00: mov    rdi,r14
    0x221bc03: jmp    221bc1c
    0x221bc05: mov    rax,QWORD PTR [rbx]
    0x221bc08: mov    esi,0x23
    0x221bc0d: mov    rdi,rbx
    0x221bc10: call   QWORD PTR [rax+0xe8]
    0x221bc16: mov    rdi,r14
    0x221bc19: mov    rsi,rax
    0x221bc1c: call   1eca930 <GameCore::Definition::Unit::SetMandatoryObsoleteCivic(char const*)@plt>
    0x221bc21: mov    rax,QWORD PTR [rbx]
    0x221bc24: mov    esi,0x24
    0x221bc29: mov    rdi,rbx
    0x221bc2c: call   QWORD PTR [rax+0xd0]
    0x221bc32: cmp    eax,0x5
    0x221bc35: jne    221bc3e
    0x221bc37: xor    esi,esi
    0x221bc39: mov    rdi,r14
    0x221bc3c: jmp    221bc55
    0x221bc3e: mov    rax,QWORD PTR [rbx]
    0x221bc41: mov    esi,0x24
    0x221bc46: mov    rdi,rbx
    0x221bc49: call   QWORD PTR [rax+0xe8]
    0x221bc4f: mov    rdi,r14
    0x221bc52: mov    rsi,rax
    0x221bc55: call   1e572e0 <GameCore::Definition::Unit::SetMandatoryObsoleteTech(char const*)@plt>
    0x221bc5a: mov    rax,QWORD PTR [rbx]
    0x221bc5d: mov    esi,0x25
    0x221bc62: mov    rdi,rbx
    0x221bc65: call   QWORD PTR [rax+0xf0]
    0x221bc6b: movzx  esi,al
    0x221bc6e: mov    rdi,r14
    0x221bc71: call   1e5c530 <GameCore::Definition::Unit::SetIsMustPurchase(bool)@plt>
    0x221bc76: mov    rax,QWORD PTR [rbx]
    0x221bc79: mov    esi,0x26
    0x221bc7e: mov    rdi,rbx
    0x221bc81: call   QWORD PTR [rax+0xe8]
    0x221bc87: mov    rdi,r14
    0x221bc8a: mov    rsi,rax
    0x221bc8d: call   1e166f0 <GameCore::Definition::Unit::SetName(char const*)@plt>
    0x221bc92: mov    rax,QWORD PTR [rbx]
    0x221bc95: mov    esi,0x27
    0x221bc9a: mov    rdi,rbx
    0x221bc9d: call   QWORD PTR [rax+0xf8]
    0x221bca3: mov    rdi,r14
    0x221bca6: mov    esi,eax
    0x221bca8: call   1f83170 <GameCore::Definition::Unit::SetNumRandomChoices(int)@plt>
    0x221bcad: mov    rax,QWORD PTR [rbx]
    0x221bcb0: mov    esi,0x28
    0x221bcb5: mov    rdi,rbx
    0x221bcb8: call   QWORD PTR [rax+0xd0]
    0x221bcbe: cmp    eax,0x5
    0x221bcc1: jne    221bcca
    0x221bcc3: xor    esi,esi
    0x221bcc5: mov    rdi,r14
    0x221bcc8: jmp    221bce1
    0x221bcca: mov    rax,QWORD PTR [rbx]
    0x221bccd: mov    esi,0x28
    0x221bcd2: mov    rdi,rbx
    0x221bcd5: call   QWORD PTR [rax+0xe8]
    0x221bcdb: mov    rdi,r14
    0x221bcde: mov    rsi,rax
    0x221bce1: call   1fb2c50 <GameCore::Definition::Unit::SetObsoleteCivic(char const*)@plt>
    0x221bce6: mov    rax,QWORD PTR [rbx]
    0x221bce9: mov    esi,0x29
    0x221bcee: mov    rdi,rbx
    0x221bcf1: call   QWORD PTR [rax+0xd0]
    0x221bcf7: cmp    eax,0x5
    0x221bcfa: jne    221bd03
    0x221bcfc: xor    esi,esi
    0x221bcfe: mov    rdi,r14
    0x221bd01: jmp    221bd1a
    0x221bd03: mov    rax,QWORD PTR [rbx]
    0x221bd06: mov    esi,0x29
    0x221bd0b: mov    rdi,rbx
    0x221bd0e: call   QWORD PTR [rax+0xe8]
    0x221bd14: mov    rdi,r14
    0x221bd17: mov    rsi,rax
    0x221bd1a: call   1ec3350 <GameCore::Definition::Unit::SetObsoleteTech(char const*)@plt>
    0x221bd1f: mov    rax,QWORD PTR [rbx]
    0x221bd22: mov    esi,0x2a
    0x221bd27: mov    rdi,rbx
    0x221bd2a: call   QWORD PTR [rax+0xf8]
    0x221bd30: mov    rdi,r14
    0x221bd33: mov    esi,eax
    0x221bd35: call   1f6dce0 <GameCore::Definition::Unit::SetParkCharges(int)@plt>
    0x221bd3a: mov    rax,QWORD PTR [rbx]
    0x221bd3d: mov    esi,0x2b
    0x221bd42: mov    rdi,rbx
    0x221bd45: call   QWORD PTR [rax+0xd0]
    0x221bd4b: cmp    eax,0x5
    0x221bd4e: jne    221bd6a
    0x221bd50: mov    QWORD PTR [rsp],0x0
    0x221bd58: lea    r15,[rsp+0x8]
    0x221bd5d: mov    rsi,rsp
    0x221bd60: mov    rdi,r15
    0x221bd63: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x221bd68: jmp    221bd8e
    0x221bd6a: mov    rax,QWORD PTR [rbx]
    0x221bd6d: mov    esi,0x2b
    0x221bd72: mov    rdi,rbx
    0x221bd75: call   QWORD PTR [rax+0xf8]
    0x221bd7b: mov    DWORD PTR [rsp],eax
    0x221bd7e: lea    r15,[rsp+0x8]
    0x221bd83: mov    rsi,rsp
    0x221bd86: mov    rdi,r15
    0x221bd89: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x221bd8e: mov    rdi,r14
    0x221bd91: mov    rsi,r15
    0x221bd94: call   1ee3230 <GameCore::Definition::Unit::SetPopulationCost(GameCore::Optional<int> const&)@plt>
    0x221bd99: mov    rax,QWORD PTR [rbx]
    0x221bd9c: mov    esi,0x2c
    0x221bda1: mov    rdi,rbx
    0x221bda4: call   QWORD PTR [rax+0xd0]
    0x221bdaa: cmp    eax,0x5
    0x221bdad: jne    221bdb6
    0x221bdaf: xor    esi,esi
    0x221bdb1: mov    rdi,r14
    0x221bdb4: jmp    221bdcd
    0x221bdb6: mov    rax,QWORD PTR [rbx]
    0x221bdb9: mov    esi,0x2c
    0x221bdbe: mov    rdi,rbx
    0x221bdc1: call   QWORD PTR [rax+0xe8]
    0x221bdc7: mov    rdi,r14
    0x221bdca: mov    rsi,rax
    0x221bdcd: call   1e1c120 <GameCore::Definition::Unit::SetPrereqCivic(char const*)@plt>
    0x221bdd2: mov    rax,QWORD PTR [rbx]
    0x221bdd5: mov    esi,0x2d
    0x221bdda: mov    rdi,rbx
    0x221bddd: call   QWORD PTR [rax+0xd0]
    0x221bde3: cmp    eax,0x5
    0x221bde6: jne    221bdef
    0x221bde8: xor    esi,esi
    0x221bdea: mov    rdi,r14
    0x221bded: jmp    221be06
    0x221bdef: mov    rax,QWORD PTR [rbx]
    0x221bdf2: mov    esi,0x2d
    0x221bdf7: mov    rdi,rbx
    0x221bdfa: call   QWORD PTR [rax+0xe8]
    0x221be00: mov    rdi,r14
    0x221be03: mov    rsi,rax
    0x221be06: call   1e4d950 <GameCore::Definition::Unit::SetPrereqDistrict(char const*)@plt>
    0x221be0b: mov    rax,QWORD PTR [rbx]
    0x221be0e: mov    esi,0x2e
    0x221be13: mov    rdi,rbx
    0x221be16: call   QWORD PTR [rax+0xd0]
    0x221be1c: cmp    eax,0x5
    0x221be1f: jne    221be3b
    0x221be21: mov    QWORD PTR [rsp],0x0
    0x221be29: lea    r15,[rsp+0x8]
    0x221be2e: mov    rsi,rsp
    0x221be31: mov    rdi,r15
    0x221be34: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x221be39: jmp    221be5f
    0x221be3b: mov    rax,QWORD PTR [rbx]
    0x221be3e: mov    esi,0x2e
    0x221be43: mov    rdi,rbx
    0x221be46: call   QWORD PTR [rax+0xf8]
    0x221be4c: mov    DWORD PTR [rsp],eax
    0x221be4f: lea    r15,[rsp+0x8]
    0x221be54: mov    rsi,rsp
    0x221be57: mov    rdi,r15
    0x221be5a: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x221be5f: mov    rdi,r14
    0x221be62: mov    rsi,r15
    0x221be65: call   1e49b00 <GameCore::Definition::Unit::SetPrereqPopulation(GameCore::Optional<int> const&)@plt>
    0x221be6a: mov    rax,QWORD PTR [rbx]
    0x221be6d: mov    esi,0x2f
    0x221be72: mov    rdi,rbx
    0x221be75: call   QWORD PTR [rax+0xd0]
    0x221be7b: cmp    eax,0x5
    0x221be7e: jne    221be87
    0x221be80: xor    esi,esi
    0x221be82: mov    rdi,r14
    0x221be85: jmp    221be9e
    0x221be87: mov    rax,QWORD PTR [rbx]
    0x221be8a: mov    esi,0x2f
    0x221be8f: mov    rdi,rbx
    0x221be92: call   QWORD PTR [rax+0xe8]
    0x221be98: mov    rdi,r14
    0x221be9b: mov    rsi,rax
    0x221be9e: call   1eeaed0 <GameCore::Definition::Unit::SetPrereqTech(char const*)@plt>
    0x221bea3: mov    rax,QWORD PTR [rbx]
    0x221bea6: mov    esi,0x30
    0x221beab: mov    rdi,rbx
    0x221beae: call   QWORD PTR [rax+0xd0]
    0x221beb4: cmp    eax,0x5
    0x221beb7: jne    221bec0
    0x221beb9: xor    esi,esi
    0x221bebb: mov    rdi,r14
    0x221bebe: jmp    221bed7
    0x221bec0: mov    rax,QWORD PTR [rbx]
    0x221bec3: mov    esi,0x30
    0x221bec8: mov    rdi,rbx
    0x221becb: call   QWORD PTR [rax+0xe8]
    0x221bed1: mov    rdi,r14
    0x221bed4: mov    rsi,rax
    0x221bed7: call   1e60d70 <GameCore::Definition::Unit::SetPromotionClass(char const*)@plt>
    0x221bedc: mov    rax,QWORD PTR [rbx]
    0x221bedf: mov    esi,0x31
    0x221bee4: mov    rdi,rbx
    0x221bee7: call   QWORD PTR [rax+0xd0]
    0x221beed: cmp    eax,0x5
    0x221bef0: jne    221bef9
    0x221bef2: xor    esi,esi
    0x221bef4: mov    rdi,r14
    0x221bef7: jmp    221bf10
    0x221bef9: mov    rax,QWORD PTR [rbx]
    0x221befc: mov    esi,0x31
    0x221bf01: mov    rdi,rbx
    0x221bf04: call   QWORD PTR [rax+0xe8]
    0x221bf0a: mov    rdi,r14
    0x221bf0d: mov    rsi,rax
    0x221bf10: call   1ed1c00 <GameCore::Definition::Unit::SetPseudoYieldType(char const*)@plt>
    0x221bf15: mov    rax,QWORD PTR [rbx]
    0x221bf18: mov    esi,0x32
    0x221bf1d: mov    rdi,rbx
    0x221bf20: call   QWORD PTR [rax+0xd0]
    0x221bf26: cmp    eax,0x5
    0x221bf29: jne    221bf32
    0x221bf2b: xor    esi,esi
    0x221bf2d: mov    rdi,r14
    0x221bf30: jmp    221bf49
    0x221bf32: mov    rax,QWORD PTR [rbx]
    0x221bf35: mov    esi,0x32
    0x221bf3a: mov    rdi,rbx
    0x221bf3d: call   QWORD PTR [rax+0xe8]
    0x221bf43: mov    rdi,r14
    0x221bf46: mov    rsi,rax
    0x221bf49: call   1e3f2f0 <GameCore::Definition::Unit::SetPurchaseYield(char const*)@plt>
    0x221bf4e: mov    rax,QWORD PTR [rbx]
    0x221bf51: mov    esi,0x33
    0x221bf56: mov    rdi,rbx
    0x221bf59: call   QWORD PTR [rax+0xf8]
    0x221bf5f: mov    rdi,r14
    0x221bf62: mov    esi,eax
    0x221bf64: call   1e0e150 <GameCore::Definition::Unit::SetRange(int)@plt>
    0x221bf69: mov    rax,QWORD PTR [rbx]
    0x221bf6c: mov    esi,0x34
    0x221bf71: mov    rdi,rbx
    0x221bf74: call   QWORD PTR [rax+0xf8]
    0x221bf7a: mov    rdi,r14
    0x221bf7d: mov    esi,eax
    0x221bf7f: call   1e31120 <GameCore::Definition::Unit::SetRangedCombat(int)@plt>
    0x221bf84: mov    rax,QWORD PTR [rbx]
    0x221bf87: mov    esi,0x35
    0x221bf8c: mov    rdi,rbx
    0x221bf8f: call   QWORD PTR [rax+0xf8]
    0x221bf95: mov    rdi,r14
    0x221bf98: mov    esi,eax
    0x221bf9a: call   1e02050 <GameCore::Definition::Unit::SetReligionEvictPercent(int)@plt>
    0x221bf9f: mov    rax,QWORD PTR [rbx]
    0x221bfa2: mov    esi,0x36
    0x221bfa7: mov    rdi,rbx
    0x221bfaa: call   QWORD PTR [rax+0xf8]
    0x221bfb0: mov    rdi,r14
    0x221bfb3: mov    esi,eax
    0x221bfb5: call   1f3d610 <GameCore::Definition::Unit::SetReligiousHealCharges(int)@plt>
    0x221bfba: mov    rax,QWORD PTR [rbx]
    0x221bfbd: mov    esi,0x37
    0x221bfc2: mov    rdi,rbx
    0x221bfc5: call   QWORD PTR [rax+0xf8]
    0x221bfcb: mov    rdi,r14
    0x221bfce: mov    esi,eax
    0x221bfd0: call   1e0c050 <GameCore::Definition::Unit::SetReligiousStrength(int)@plt>
    0x221bfd5: mov    rax,QWORD PTR [rbx]
    0x221bfd8: mov    esi,0x38
    0x221bfdd: mov    rdi,rbx
    0x221bfe0: call   QWORD PTR [rax+0xf0]
    0x221bfe6: movzx  esi,al
    0x221bfe9: mov    rdi,r14
    0x221bfec: call   1f982f0 <GameCore::Definition::Unit::SetIsRequiresInquisition(bool)@plt>
    0x221bff1: mov    rax,QWORD PTR [rbx]
    0x221bff4: mov    esi,0x39
    0x221bff9: mov    rdi,rbx
    0x221bffc: call   QWORD PTR [rax+0xf8]
    0x221c002: mov    rdi,r14
    0x221c005: mov    esi,eax
    0x221c007: call   1e0a510 <GameCore::Definition::Unit::SetSpreadCharges(int)@plt>
    0x221c00c: mov    rax,QWORD PTR [rbx]
    0x221c00f: mov    esi,0x3a
    0x221c014: mov    rdi,rbx
    0x221c017: call   QWORD PTR [rax+0xf0]
    0x221c01d: movzx  esi,al
    0x221c020: mov    rdi,r14
    0x221c023: call   1e85160 <GameCore::Definition::Unit::SetIsSpy(bool)@plt>
    0x221c028: mov    rax,QWORD PTR [rbx]
    0x221c02b: mov    esi,0x3b
    0x221c030: mov    rdi,rbx
    0x221c033: call   QWORD PTR [rax+0xf0]
    0x221c039: movzx  esi,al
    0x221c03c: mov    rdi,r14
    0x221c03f: call   1f94f90 <GameCore::Definition::Unit::SetIsStackable(bool)@plt>
    0x221c044: mov    rax,QWORD PTR [rbx]
    0x221c047: mov    esi,0x3c
    0x221c04c: mov    rdi,rbx
    0x221c04f: call   QWORD PTR [rax+0xd0]
    0x221c055: cmp    eax,0x5
    0x221c058: jne    221c061
    0x221c05a: xor    esi,esi
    0x221c05c: mov    rdi,r14
    0x221c05f: jmp    221c078
    0x221c061: mov    rax,QWORD PTR [rbx]
    0x221c064: mov    esi,0x3c
    0x221c069: mov    rdi,rbx
    0x221c06c: call   QWORD PTR [rax+0xe8]
    0x221c072: mov    rdi,r14
    0x221c075: mov    rsi,rax
    0x221c078: call   1ebff50 <GameCore::Definition::Unit::SetStrategicResource(char const*)@plt>
    0x221c07d: mov    rax,QWORD PTR [rbx]
    0x221c080: mov    esi,0x3d
    0x221c085: mov    rdi,rbx
    0x221c088: call   QWORD PTR [rax+0xf0]
    0x221c08e: movzx  esi,al
    0x221c091: mov    rdi,r14
    0x221c094: call   1e92290 <GameCore::Definition::Unit::SetIsTeamVisibility(bool)@plt>
    0x221c099: mov    rax,QWORD PTR [rbx]
    0x221c09c: mov    esi,0x3e
    0x221c0a1: mov    rdi,rbx
    0x221c0a4: call   QWORD PTR [rax+0xf0]
    0x221c0aa: movzx  esi,al
    0x221c0ad: mov    rdi,r14
    0x221c0b0: call   1e49c90 <GameCore::Definition::Unit::SetIsTrackReligion(bool)@plt>
    0x221c0b5: mov    rax,QWORD PTR [rbx]
    0x221c0b8: mov    esi,0x3f
    0x221c0bd: mov    rdi,rbx
    0x221c0c0: call   QWORD PTR [rax+0xd0]
    0x221c0c6: cmp    eax,0x5
    0x221c0c9: jne    221c0d2
    0x221c0cb: xor    esi,esi
    0x221c0cd: mov    rdi,r14
    0x221c0d0: jmp    221c0e9
    0x221c0d2: mov    rax,QWORD PTR [rbx]
    0x221c0d5: mov    esi,0x3f
    0x221c0da: mov    rdi,rbx
    0x221c0dd: call   QWORD PTR [rax+0xe8]
    0x221c0e3: mov    rdi,r14
    0x221c0e6: mov    rsi,rax
    0x221c0e9: call   1f92980 <GameCore::Definition::Unit::SetTraitType(char const*)@plt>
    0x221c0ee: mov    rax,QWORD PTR [rbx]
    0x221c0f1: mov    esi,0x40
    0x221c0f6: mov    rdi,rbx
    0x221c0f9: call   QWORD PTR [rax+0xe8]
    0x221c0ff: mov    rdi,r14
    0x221c102: mov    rsi,rax
    0x221c105: call   1f367b0 <GameCore::Definition::Unit::SetUnitType(char const*)@plt>
    0x221c10a: mov    rax,QWORD PTR [rbx]
    0x221c10d: mov    esi,0x41
    0x221c112: mov    rdi,rbx
    0x221c115: call   QWORD PTR [rax+0xf0]
    0x221c11b: movzx  esi,al
    0x221c11e: mov    rdi,r14
    0x221c121: call   1ed5e60 <GameCore::Definition::Unit::SetIsUseMaxMeleeTrainedStrength(bool)@plt>
    0x221c126: mov    rax,QWORD PTR [rbx]
    0x221c129: mov    esi,0x42
    0x221c12e: mov    rdi,rbx
    0x221c131: call   QWORD PTR [rax+0xf0]
    0x221c137: movzx  esi,al
    0x221c13a: mov    rdi,r14
    0x221c13d: call   1f64c00 <GameCore::Definition::Unit::SetIsWMDCapable(bool)@plt>
    0x221c142: mov    rax,QWORD PTR [rbx]
    0x221c145: mov    esi,0x43
    0x221c14a: mov    rdi,rbx
    0x221c14d: call   QWORD PTR [rax+0xf0]
    0x221c153: movzx  esi,al
    0x221c156: mov    rdi,r14
    0x221c159: call   1f98170 <GameCore::Definition::Unit::SetIsZoneOfControl(bool)@plt>
    0x221c15e: mov    rax,r14
    0x221c161: add    rsp,0x10
    0x221c165: pop    rbx
    0x221c166: pop    r14
    0x221c168: pop    r15
    0x221c16a: ret
    0x221c16b: mov    rbx,rax
    0x221c16e: mov    rdi,r14
    0x221c171: call   1e79f60 <operator delete(void*)@plt>
    0x221c176: mov    rdi,rbx
    0x221c179: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b780";
}
// XP2 pending 0x221c180
const char * GameCore::Definition::UnitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221c180: lea    rax,[rip+0xc26656]        # 2e427dd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xcbbd>
    0x221c187: ret
    */
    throw "TODO: reconstruct 0x221c180";
}
// XP2 pending 0x221c190
const char * GameCore::Definition::UnitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221c190: lea    rax,[rip+0xc26661]        # 2e427f8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xcbd8>
    0x221c197: ret
    */
    throw "TODO: reconstruct 0x221c190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder
// XP2 pending 0x2324310
const char * GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324310: lea    rax,[rip+0xb3348c]        # 2e577a3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21b83>
    0x2324317: ret
    */
    throw "TODO: reconstruct 0x2324310";
}
// XP2 pending 0x2324320
void GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    /* XP2 assembly
    0x2324320: jmp    1f0a040 <GameCore::Definition::Unit::SetMajorStartingUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>&&)@plt>
    */
    throw "TODO: reconstruct 0x2324320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder
// XP2 pending 0x2324340
const char * GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324340: lea    rax,[rip+0xb334e3]        # 2e5782a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21c0a>
    0x2324347: ret
    */
    throw "TODO: reconstruct 0x2324340";
}
// XP2 pending 0x2324350
void GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * mandatoryObsoleteCivicReference) {
    /* XP2 assembly
    0x2324350: jmp    1ede6a0 <GameCore::Definition::Unit::SetMandatoryObsoleteCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2324350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder
// XP2 pending 0x2324370
const char * GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324370: lea    rax,[rip+0xb33549]        # 2e578c0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21ca0>
    0x2324377: ret
    */
    throw "TODO: reconstruct 0x2324370";
}
// XP2 pending 0x2324380
void GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * mandatoryObsoleteTechReference) {
    /* XP2 assembly
    0x2324380: jmp    1e54c30 <GameCore::Definition::Unit::SetMandatoryObsoleteTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x2324380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder
// XP2 pending 0x23243a0
const char * GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23243a0: lea    rax,[rip+0xb335b9]        # 2e57960 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21d40>
    0x23243a7: ret
    */
    throw "TODO: reconstruct 0x23243a0";
}
// XP2 pending 0x23243b0
void GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * obsoleteCivicReference) {
    /* XP2 assembly
    0x23243b0: jmp    1ec7010 <GameCore::Definition::Unit::SetObsoleteCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x23243b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder
// XP2 pending 0x23243d0
const char * GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23243d0: lea    rax,[rip+0xb33616]        # 2e579ed <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21dcd>
    0x23243d7: ret
    */
    throw "TODO: reconstruct 0x23243d0";
}
// XP2 pending 0x23243e0
void GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * obsoleteTechReference) {
    /* XP2 assembly
    0x23243e0: jmp    1e90f80 <GameCore::Definition::Unit::SetObsoleteTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x23243e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder
// XP2 pending 0x2324400
const char * GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324400: lea    rax,[rip+0xb3367d]        # 2e57a84 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21e64>
    0x2324407: ret
    */
    throw "TODO: reconstruct 0x2324400";
}
// XP2 pending 0x2324410
void GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection) {
    /* XP2 assembly
    0x2324410: jmp    1f78590 <GameCore::Definition::Unit::SetPrereqBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    throw "TODO: reconstruct 0x2324410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder
// XP2 pending 0x2324430
const char * GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324430: lea    rax,[rip+0xb33718]        # 2e57b4f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21f2f>
    0x2324437: ret
    */
    throw "TODO: reconstruct 0x2324430";
}
// XP2 pending 0x2324440
void GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2324440: jmp    1f96200 <GameCore::Definition::Unit::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2324440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder
// XP2 pending 0x2324460
const char * GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324460: lea    rax,[rip+0xb33773]        # 2e57bda <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21fba>
    0x2324467: ret
    */
    throw "TODO: reconstruct 0x2324460";
}
// XP2 pending 0x2324470
void GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::District * prereqDistrictReference) {
    /* XP2 assembly
    0x2324470: jmp    1fb30f0 <GameCore::Definition::Unit::SetPrereqDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x2324470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPrereqTechReferencePropertyBuilder
// XP2 pending 0x2324490
const char * GameCore::Definition::UnitPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324490: lea    rax,[rip+0xb337d7]        # 2e57c6e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2204e>
    0x2324497: ret
    */
    throw "TODO: reconstruct 0x2324490";
}
// XP2 pending 0x23244a0
void GameCore::Definition::UnitPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x23244a0: jmp    1ef91b0 <GameCore::Definition::Unit::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x23244a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionClassReferencePropertyBuilder
// XP2 pending 0x23244c0
const char * GameCore::Definition::UnitPromotionClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23244c0: lea    rax,[rip+0xb3383c]        # 2e57d03 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x220e3>
    0x23244c7: ret
    */
    throw "TODO: reconstruct 0x23244c0";
}
// XP2 pending 0x23244d0
void GameCore::Definition::UnitPromotionClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::UnitPromotionClass * promotionClassReference) {
    /* XP2 assembly
    0x23244d0: jmp    1faf450 <GameCore::Definition::Unit::SetPromotionClassReference(GameCore::Definition::UnitPromotionClass const*)@plt>
    */
    throw "TODO: reconstruct 0x23244d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder
// XP2 pending 0x23244f0
const char * GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23244f0: lea    rax,[rip+0xb338b1]        # 2e57da8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22188>
    0x23244f7: ret
    */
    throw "TODO: reconstruct 0x23244f0";
}
// XP2 pending 0x2324500
void GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::PseudoYield * pseudoYieldReference) {
    /* XP2 assembly
    0x2324500: jmp    1e99ac0 <GameCore::Definition::Unit::SetPseudoYieldReference(GameCore::Definition::PseudoYield const*)@plt>
    */
    throw "TODO: reconstruct 0x2324500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplacedByCollectionPropertyBuilder
// XP2 pending 0x2324520
const char * GameCore::Definition::UnitReplacedByCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324520: lea    rax,[rip+0xb3391c]        # 2e57e43 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22223>
    0x2324527: ret
    */
    throw "TODO: reconstruct 0x2324520";
}
// XP2 pending 0x23245b0
void GameCore::Definition::UnitReplacedByCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacedByCollection) {
    /* XP2 assembly
    0x23245b0: jmp    1f0c6f0 <GameCore::Definition::Unit::SetReplacedByCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>&&)@plt>
    */
    throw "TODO: reconstruct 0x23245b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplacesCollectionPropertyBuilder
// XP2 pending 0x23248a0
const char * GameCore::Definition::UnitReplacesCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23248a0: lea    rax,[rip+0xb33629]        # 2e57ed0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x222b0>
    0x23248a7: ret
    */
    throw "TODO: reconstruct 0x23248a0";
}
// XP2 pending 0x23248b0
void GameCore::Definition::UnitReplacesCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection) {
    /* XP2 assembly
    0x23248b0: jmp    1ed4dc0 <GameCore::Definition::Unit::SetReplacesCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>&&)@plt>
    */
    throw "TODO: reconstruct 0x23248b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder
// XP2 pending 0x23248d0
const char * GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23248d0: lea    rax,[rip+0xb33687]        # 2e57f5e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2233e>
    0x23248d7: ret
    */
    throw "TODO: reconstruct 0x23248d0";
}
// XP2 pending 0x23248e0
void GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Resource * strategicResourceReference) {
    /* XP2 assembly
    0x23248e0: jmp    1e19d90 <GameCore::Definition::Unit::SetStrategicResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x23248e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitTraitReferencePropertyBuilder
// XP2 pending 0x2324900
const char * GameCore::Definition::UnitTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324900: lea    rax,[rip+0xb336ee]        # 2e57ff5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x223d5>
    0x2324907: ret
    */
    throw "TODO: reconstruct 0x2324900";
}
// XP2 pending 0x2324910
void GameCore::Definition::UnitTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2324910: jmp    1eb3010 <GameCore::Definition::Unit::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    throw "TODO: reconstruct 0x2324910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder
// XP2 pending 0x2324930
const char * GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324930: lea    rax,[rip+0xb33747]        # 2e5807e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2245e>
    0x2324937: ret
    */
    throw "TODO: reconstruct 0x2324930";
}
// XP2 pending 0x2324940
void GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection) {
    /* XP2 assembly
    0x2324940: jmp    1e47d40 <GameCore::Definition::Unit::SetUpgradeUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>&&)@plt>
    */
    throw "TODO: reconstruct 0x2324940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitYieldReferencePropertyBuilder
// XP2 pending 0x2324960
const char * GameCore::Definition::UnitYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324960: lea    rax,[rip+0xb33798]        # 2e580ff <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x224df>
    0x2324967: ret
    */
    throw "TODO: reconstruct 0x2324960";
}
// XP2 pending 0x2324970
void GameCore::Definition::UnitYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2324970: jmp    1f4ebc0 <GameCore::Definition::Unit::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x2324970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit
// XP2 pending 0x2273330
GameCore::Definition::Unit::Unit() {
    /* XP2 assembly
    0x2273330: push   rbp
    0x2273331: push   r15
    0x2273333: push   r14
    0x2273335: push   r13
    0x2273337: push   r12
    0x2273339: push   rbx
    0x227333a: sub    rsp,0x88
    0x2273341: mov    rbx,rdi
    0x2273344: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2273349: mov    rax,QWORD PTR [rip+0x189bb08]        # 3b0ee58 <vtable for GameCore::Definition::Unit+0xe7070>
    0x2273350: add    rax,0x10
    0x2273354: mov    QWORD PTR [rbx],rax
    0x2273357: mov    rdi,rbx
    0x227335a: sub    rdi,0xffffffffffffff80
    0x227335e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2273363: lea    rdi,[rbx+0x88]
    0x227336a: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x227336f: lea    r14,[rbx+0x90]
    0x2273376: mov    rdi,r14
    0x2273379: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227337e: lea    rbp,[rbx+0x98]
    0x2273385: mov    rdi,rbp
    0x2273388: mov    QWORD PTR [rsp+0x80],r14
    0x2273390: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2273395: lea    r15,[rbx+0xa0]
    0x227339c: mov    rdi,r15
    0x227339f: mov    QWORD PTR [rsp+0x78],rbp
    0x22733a4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22733a9: lea    r12,[rbx+0xa8]
    0x22733b0: mov    rdi,r12
    0x22733b3: mov    QWORD PTR [rsp+0x70],r15
    0x22733b8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22733bd: lea    r13,[rbx+0xb0]
    0x22733c4: mov    rdi,r13
    0x22733c7: mov    QWORD PTR [rsp+0x68],r12
    0x22733cc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22733d1: lea    rdi,[rbx+0xb8]
    0x22733d8: mov    QWORD PTR [rsp+0x58],rdi
    0x22733dd: mov    QWORD PTR [rsp+0x60],r13
    0x22733e2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22733e7: lea    rdi,[rbx+0xc8]
    0x22733ee: mov    QWORD PTR [rsp+0x50],rdi
    0x22733f3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22733f8: lea    rdi,[rbx+0xd8]
    0x22733ff: mov    QWORD PTR [rsp+0x48],rdi
    0x2273404: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2273409: lea    rdi,[rbx+0xe8]
    0x2273410: mov    QWORD PTR [rsp+0x40],rdi
    0x2273415: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227341a: lea    rdi,[rbx+0xf8]
    0x2273421: mov    QWORD PTR [rsp+0x38],rdi
    0x2273426: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227342b: lea    rdi,[rbx+0x108]
    0x2273432: mov    QWORD PTR [rsp+0x30],rdi
    0x2273437: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227343c: lea    rdi,[rbx+0x118]
    0x2273443: mov    QWORD PTR [rsp+0x28],rdi
    0x2273448: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227344d: lea    rdi,[rbx+0x128]
    0x2273454: mov    QWORD PTR [rsp+0x20],rdi
    0x2273459: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227345e: lea    rdi,[rbx+0x138]
    0x2273465: mov    QWORD PTR [rsp+0x18],rdi
    0x227346a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227346f: lea    rbp,[rbx+0x148]
    0x2273476: mov    rdi,rbp
    0x2273479: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227347e: lea    r14,[rbx+0x158]
    0x2273485: mov    rdi,r14
    0x2273488: mov    QWORD PTR [rsp+0x10],rbp
    0x227348d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2273492: lea    r15,[rbx+0x168]
    0x2273499: mov    rdi,r15
    0x227349c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734a1: lea    r12,[rbx+0x178]
    0x22734a8: mov    rdi,r12
    0x22734ab: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734b0: lea    r13,[rbx+0x188]
    0x22734b7: mov    rdi,r13
    0x22734ba: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734bf: lea    rbp,[rbx+0x198]
    0x22734c6: mov    rdi,rbp
    0x22734c9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734ce: lea    rdi,[rbx+0x1a8]
    0x22734d5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734da: lea    rdi,[rbx+0x1c0]
    0x22734e1: call   1e0d850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::DefinitionReferenceCollection()@plt>
    0x22734e6: lea    rdi,[rbx+0x1d8]
    0x22734ed: call   1f308b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::DefinitionReferenceCollection()@plt>
    0x22734f2: lea    rdi,[rbx+0x1f0]
    0x22734f9: call   1f68fe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x22734fe: lea    rdi,[rbx+0x208]
    0x2273505: call   1e5e9a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::DefinitionReferenceCollection()@plt>
    0x227350a: lea    rdi,[rbx+0x220]
    0x2273511: call   1e65030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x2273516: lea    rdi,[rbx+0x258]
    0x227351d: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x2273522: lea    rdi,[rbx+0x298]
    0x2273529: call   1f930b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::DefinitionReferenceCollection()@plt>
    0x227352e: lea    rdi,[rbx+0x2b0]
    0x2273535: call   1f930b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::DefinitionReferenceCollection()@plt>
    0x227353a: add    rbx,0x2d8
    0x2273541: mov    rdi,rbx
    0x2273544: add    rsp,0x88
    0x227354b: pop    rbx
    0x227354c: pop    r12
    0x227354e: pop    r13
    0x2273550: pop    r14
    0x2273552: pop    r15
    0x2273554: pop    rbp
    0x2273555: jmp    1f308b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::DefinitionReferenceCollection()@plt>
    0x227355a: mov    QWORD PTR [rsp+0x8],rax
    0x227355f: mov    rdi,rbp
    0x2273562: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273567: jmp    227356e
    0x2273569: mov    QWORD PTR [rsp+0x8],rax
    0x227356e: mov    rdi,r13
    0x2273571: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273576: jmp    227357d
    0x2273578: mov    QWORD PTR [rsp+0x8],rax
    0x227357d: mov    rdi,r12
    0x2273580: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273585: jmp    227358c
    0x2273587: mov    QWORD PTR [rsp+0x8],rax
    0x227358c: mov    rdi,r15
    0x227358f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273594: jmp    227359b
    0x2273596: mov    QWORD PTR [rsp+0x8],rax
    0x227359b: mov    rdi,r14
    0x227359e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735a3: mov    rdi,QWORD PTR [rsp+0x10]
    0x22735a8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735ad: mov    rdi,QWORD PTR [rsp+0x18]
    0x22735b2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735b7: mov    rdi,QWORD PTR [rsp+0x20]
    0x22735bc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735c1: mov    rdi,QWORD PTR [rsp+0x28]
    0x22735c6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735cb: mov    rdi,QWORD PTR [rsp+0x30]
    0x22735d0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735d5: mov    rdi,QWORD PTR [rsp+0x38]
    0x22735da: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735df: mov    rdi,QWORD PTR [rsp+0x40]
    0x22735e4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735e9: mov    rdi,QWORD PTR [rsp+0x48]
    0x22735ee: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735f3: mov    rdi,QWORD PTR [rsp+0x50]
    0x22735f8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735fd: mov    rdi,QWORD PTR [rsp+0x58]
    0x2273602: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273607: mov    rdi,QWORD PTR [rsp+0x60]
    0x227360c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2273611: mov    rdi,QWORD PTR [rsp+0x68]
    0x2273616: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227361b: mov    rdi,QWORD PTR [rsp+0x70]
    0x2273620: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2273625: mov    rdi,QWORD PTR [rsp+0x78]
    0x227362a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227362f: mov    rdi,QWORD PTR [rsp+0x80]
    0x2273637: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227363c: mov    rdi,rbx
    0x227363f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2273644: mov    rdi,QWORD PTR [rsp+0x8]
    0x2273649: call   1f76d40 <_Unwind_Resume@plt>
    0x227364e: mov    QWORD PTR [rsp+0x8],rax
    0x2273653: jmp    22735a3
    0x2273658: mov    QWORD PTR [rsp+0x8],rax
    0x227365d: jmp    22735ad
    0x2273662: mov    QWORD PTR [rsp+0x8],rax
    0x2273667: jmp    22735b7
    0x227366c: mov    QWORD PTR [rsp+0x8],rax
    0x2273671: jmp    22735c1
    0x2273676: mov    QWORD PTR [rsp+0x8],rax
    0x227367b: jmp    22735cb
    0x2273680: mov    QWORD PTR [rsp+0x8],rax
    0x2273685: jmp    22735d5
    0x227368a: mov    QWORD PTR [rsp+0x8],rax
    0x227368f: jmp    22735df
    0x2273694: mov    QWORD PTR [rsp+0x8],rax
    0x2273699: jmp    22735e9
    0x227369e: mov    QWORD PTR [rsp+0x8],rax
    0x22736a3: jmp    22735f3
    0x22736a8: mov    QWORD PTR [rsp+0x8],rax
    0x22736ad: jmp    22735fd
    0x22736b2: mov    QWORD PTR [rsp+0x8],rax
    0x22736b7: jmp    2273607
    0x22736bc: mov    QWORD PTR [rsp+0x8],rax
    0x22736c1: jmp    2273611
    0x22736c6: mov    QWORD PTR [rsp+0x8],rax
    0x22736cb: jmp    227361b
    0x22736d0: mov    QWORD PTR [rsp+0x8],rax
    0x22736d5: jmp    2273625
    0x22736da: mov    QWORD PTR [rsp+0x8],rax
    0x22736df: jmp    227362f
    0x22736e4: mov    QWORD PTR [rsp+0x8],rax
    0x22736e9: jmp    227363c
    */
    throw "TODO: reconstruct 0x2273330";
}
// XP2 pending 0x22811d0
GameCore::Definition::Unit::~Unit() {
    /* XP2 assembly
    0x22811d0: push   rbx
    0x22811d1: mov    rbx,rdi
    0x22811d4: mov    rax,QWORD PTR [rip+0x188dc7d]        # 3b0ee58 <vtable for GameCore::Definition::Unit+0xe7070>
    0x22811db: add    rax,0x10
    0x22811df: mov    QWORD PTR [rbx],rax
    0x22811e2: lea    rdi,[rbx+0x2d8]
    0x22811e9: call   1ea0240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::~DefinitionReferenceCollection()@plt>
    0x22811ee: lea    rdi,[rbx+0x2b0]
    0x22811f5: call   1e86e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::~DefinitionReferenceCollection()@plt>
    0x22811fa: lea    rdi,[rbx+0x298]
    0x2281201: call   1e86e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::~DefinitionReferenceCollection()@plt>
    0x2281206: lea    rdi,[rbx+0x258]
    0x228120d: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2281212: lea    rdi,[rbx+0x220]
    0x2281219: call   1f2e5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x228121e: lea    rdi,[rbx+0x208]
    0x2281225: call   1f33ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::~DefinitionReferenceCollection()@plt>
    0x228122a: lea    rdi,[rbx+0x1f0]
    0x2281231: call   1e7e760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x2281236: lea    rdi,[rbx+0x1d8]
    0x228123d: call   1ea0240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::~DefinitionReferenceCollection()@plt>
    0x2281242: lea    rdi,[rbx+0x1c0]
    0x2281249: call   1e3eca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::~DefinitionReferenceCollection()@plt>
    0x228124e: lea    rdi,[rbx+0x1a8]
    0x2281255: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228125a: lea    rdi,[rbx+0x198]
    0x2281261: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281266: lea    rdi,[rbx+0x188]
    0x228126d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281272: lea    rdi,[rbx+0x178]
    0x2281279: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228127e: lea    rdi,[rbx+0x168]
    0x2281285: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228128a: lea    rdi,[rbx+0x158]
    0x2281291: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281296: lea    rdi,[rbx+0x148]
    0x228129d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812a2: lea    rdi,[rbx+0x138]
    0x22812a9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812ae: lea    rdi,[rbx+0x128]
    0x22812b5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812ba: lea    rdi,[rbx+0x118]
    0x22812c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812c6: lea    rdi,[rbx+0x108]
    0x22812cd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812d2: lea    rdi,[rbx+0xf8]
    0x22812d9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812de: lea    rdi,[rbx+0xe8]
    0x22812e5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812ea: lea    rdi,[rbx+0xd8]
    0x22812f1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812f6: lea    rdi,[rbx+0xc8]
    0x22812fd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281302: lea    rdi,[rbx+0xb8]
    0x2281309: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228130e: lea    rdi,[rbx+0xb0]
    0x2281315: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228131a: lea    rdi,[rbx+0xa8]
    0x2281321: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281326: lea    rdi,[rbx+0xa0]
    0x228132d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281332: lea    rdi,[rbx+0x98]
    0x2281339: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228133e: lea    rdi,[rbx+0x90]
    0x2281345: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228134a: mov    rdi,rbx
    0x228134d: pop    rbx
    0x228134e: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22811d0";
}
// XP2 pending 0x2281360
GameCore::Definition::Unit::~Unit() {
    /* XP2 assembly
    0x2281360: push   rbx
    0x2281361: mov    rbx,rdi
    0x2281364: call   1e9d1f0 <GameCore::Definition::Unit::~Unit()@plt>
    0x2281369: mov    rdi,rbx
    0x228136c: pop    rbx
    0x228136d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281360";
}
// XP2 pending 0x2114a70
int32 GameCore::Definition::Unit::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2114a70: mov    eax,DWORD PTR [rdi+0x10]
    0x2114a73: ret
    */
    throw "TODO: reconstruct 0x2114a70";
}
// XP2 pending 0x22736f0
void GameCore::Definition::Unit::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22736f0: mov    DWORD PTR [rdi+0x10],esi
    0x22736f3: ret
    */
    throw "TODO: reconstruct 0x22736f0";
}
// XP2 pending 0x230f6e0
void GameCore::Definition::Unit::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x230f6e0: mov    DWORD PTR [rdi+0x14],esi
    0x230f6e3: ret
    */
    throw "TODO: reconstruct 0x230f6e0";
}
// XP2 pending 0x221af40
void GameCore::Definition::Unit::SetAdvisorType(const char * advisorType) {
    /* XP2 assembly
    0x221af40: push   r14
    0x221af42: push   rbx
    0x221af43: push   rax
    0x221af44: mov    rbx,rdi
    0x221af47: test   rsi,rsi
    0x221af4a: je     221af79
    0x221af4c: mov    r14,rsp
    0x221af4f: mov    rdi,r14
    0x221af52: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221af57: add    rbx,0xb8
    0x221af5e: mov    rdi,rbx
    0x221af61: mov    rsi,r14
    0x221af64: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221af69: mov    rdi,rsp
    0x221af6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221af71: add    rsp,0x8
    0x221af75: pop    rbx
    0x221af76: pop    r14
    0x221af78: ret
    0x221af79: add    rbx,0xb8
    0x221af80: mov    rdi,rbx
    0x221af83: add    rsp,0x8
    0x221af87: pop    rbx
    0x221af88: pop    r14
    0x221af8a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221af8f: mov    rbx,rax
    0x221af92: mov    rdi,rsp
    0x221af95: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221af9a: mov    rdi,rbx
    0x221af9d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221af40";
}
// XP2 pending 0x2273700
void GameCore::Definition::Unit::SetAirSlots(int32 airSlots) {
    /* XP2 assembly
    0x2273700: mov    DWORD PTR [rdi+0x30],esi
    0x2273703: ret
    */
    throw "TODO: reconstruct 0x2273700";
}
// XP2 pending 0x2273710
void GameCore::Definition::Unit::SetIsAllowBarbarians(bool allowBarbarians) {
    /* XP2 assembly
    0x2273710: mov    eax,DWORD PTR [rdi+0x1b8]
    0x2273716: and    eax,0xfffffffe
    0x2273719: or     eax,esi
    0x227371b: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273721: ret
    */
    throw "TODO: reconstruct 0x2273710";
}
// XP2 pending 0x2273730
void GameCore::Definition::Unit::SetAntiAirCombat(int32 antiAirCombat) {
    /* XP2 assembly
    0x2273730: mov    DWORD PTR [rdi+0x34],esi
    0x2273733: ret
    */
    throw "TODO: reconstruct 0x2273730";
}
// XP2 pending 0x2273740
void GameCore::Definition::Unit::SetBaseMoves(int32 baseMoves) {
    /* XP2 assembly
    0x2273740: mov    DWORD PTR [rdi+0x38],esi
    0x2273743: ret
    */
    throw "TODO: reconstruct 0x2273740";
}
// XP2 pending 0x2273750
void GameCore::Definition::Unit::SetBaseSightRange(int32 baseSightRange) {
    /* XP2 assembly
    0x2273750: mov    DWORD PTR [rdi+0x3c],esi
    0x2273753: ret
    */
    throw "TODO: reconstruct 0x2273750";
}
// XP2 pending 0x2273760
void GameCore::Definition::Unit::SetBombard(int32 bombard) {
    /* XP2 assembly
    0x2273760: mov    DWORD PTR [rdi+0x40],esi
    0x2273763: ret
    */
    throw "TODO: reconstruct 0x2273760";
}
// XP2 pending 0x2273770
void GameCore::Definition::Unit::SetBuildCharges(int32 buildCharges) {
    /* XP2 assembly
    0x2273770: mov    DWORD PTR [rdi+0x44],esi
    0x2273773: ret
    */
    throw "TODO: reconstruct 0x2273770";
}
// XP2 pending 0x2273780
void GameCore::Definition::Unit::SetIsCanCapture(bool canCapture) {
    /* XP2 assembly
    0x2273780: mov    eax,DWORD PTR [rdi+0x1b8]
    0x2273786: and    eax,0xfffffffd
    0x2273789: lea    eax,[rax+rsi*2]
    0x227378c: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273792: ret
    */
    throw "TODO: reconstruct 0x2273780";
}
// XP2 pending 0x22737a0
void GameCore::Definition::Unit::SetIsCanEarnExperience(bool canEarnExperience) {
    /* XP2 assembly
    0x22737a0: mov    eax,DWORD PTR [rdi+0x1b8]
    0x22737a6: and    eax,0xfffffffb
    0x22737a9: lea    eax,[rax+rsi*4]
    0x22737ac: mov    DWORD PTR [rdi+0x1b8],eax
    0x22737b2: ret
    */
    throw "TODO: reconstruct 0x22737a0";
}
// XP2 pending 0x22737c0
void GameCore::Definition::Unit::SetIsCanRetreatWhenCaptured(bool canRetreatWhenCaptured) {
    /* XP2 assembly
    0x22737c0: mov    eax,DWORD PTR [rdi+0x1b8]
    0x22737c6: and    eax,0xfffffff7
    0x22737c9: lea    eax,[rax+rsi*8]
    0x22737cc: mov    DWORD PTR [rdi+0x1b8],eax
    0x22737d2: ret
    */
    throw "TODO: reconstruct 0x22737c0";
}
// XP2 pending 0x22737e0
void GameCore::Definition::Unit::SetIsCanTargetAir(bool canTargetAir) {
    /* XP2 assembly
    0x22737e0: mov    eax,DWORD PTR [rdi+0x1b8]
    0x22737e6: shl    esi,0x4
    0x22737e9: and    eax,0xffffffef
    0x22737ec: or     eax,esi
    0x22737ee: mov    DWORD PTR [rdi+0x1b8],eax
    0x22737f4: ret
    */
    throw "TODO: reconstruct 0x22737e0";
}
// XP2 pending 0x2273800
void GameCore::Definition::Unit::SetIsCanTrain(bool canTrain) {
    /* XP2 assembly
    0x2273800: mov    eax,DWORD PTR [rdi+0x1b8]
    0x2273806: shl    esi,0x5
    0x2273809: and    eax,0xffffffdf
    0x227380c: or     eax,esi
    0x227380e: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273814: ret
    */
    throw "TODO: reconstruct 0x2273800";
}
// XP2 pending 0x2273820
void GameCore::Definition::Unit::SetCombat(int32 combat) {
    /* XP2 assembly
    0x2273820: mov    DWORD PTR [rdi+0x48],esi
    0x2273823: ret
    */
    throw "TODO: reconstruct 0x2273820";
}
// XP2 pending 0x2273830
void GameCore::Definition::Unit::SetCost(int32 cost) {
    /* XP2 assembly
    0x2273830: mov    DWORD PTR [rdi+0x4c],esi
    0x2273833: ret
    */
    throw "TODO: reconstruct 0x2273830";
}
// XP2 pending 0x221afb0
void GameCore::Definition::Unit::SetCostProgressionModel(const char * costProgressionModel) {
    /* XP2 assembly
    0x221afb0: push   r14
    0x221afb2: push   rbx
    0x221afb3: push   rax
    0x221afb4: mov    rbx,rsi
    0x221afb7: mov    r14,rdi
    0x221afba: lea    rdi,[r14+0x90]
    0x221afc1: test   rbx,rbx
    0x221afc4: je     221afd8
    0x221afc6: mov    rsi,rbx
    0x221afc9: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221afce: mov    rdi,rbx
    0x221afd1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221afd6: jmp    221afdf
    0x221afd8: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221afdd: xor    eax,eax
    0x221afdf: mov    DWORD PTR [r14+0x18],eax
    0x221afe3: add    rsp,0x8
    0x221afe7: pop    rbx
    0x221afe8: pop    r14
    0x221afea: ret
    */
    throw "TODO: reconstruct 0x221afb0";
}
// XP2 pending 0x2273840
void GameCore::Definition::Unit::SetCostProgressionParam1(int32 costProgressionParam1) {
    /* XP2 assembly
    0x2273840: mov    DWORD PTR [rdi+0x50],esi
    0x2273843: ret
    */
    throw "TODO: reconstruct 0x2273840";
}
// XP2 pending 0x221aff0
void GameCore::Definition::Unit::SetDescription(const char * description) {
    /* XP2 assembly
    0x221aff0: push   r14
    0x221aff2: push   rbx
    0x221aff3: push   rax
    0x221aff4: mov    rbx,rdi
    0x221aff7: test   rsi,rsi
    0x221affa: je     221b029
    0x221affc: mov    r14,rsp
    0x221afff: mov    rdi,r14
    0x221b002: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b007: add    rbx,0xc8
    0x221b00e: mov    rdi,rbx
    0x221b011: mov    rsi,r14
    0x221b014: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b019: mov    rdi,rsp
    0x221b01c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b021: add    rsp,0x8
    0x221b025: pop    rbx
    0x221b026: pop    r14
    0x221b028: ret
    0x221b029: add    rbx,0xc8
    0x221b030: mov    rdi,rbx
    0x221b033: add    rsp,0x8
    0x221b037: pop    rbx
    0x221b038: pop    r14
    0x221b03a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b03f: mov    rbx,rax
    0x221b042: mov    rdi,rsp
    0x221b045: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b04a: mov    rdi,rbx
    0x221b04d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221aff0";
}
// XP2 pending 0x2273850
void GameCore::Definition::Unit::SetDisasterCharges(int32 disasterCharges) {
    /* XP2 assembly
    0x2273850: mov    DWORD PTR [rdi+0x54],esi
    0x2273853: ret
    */
    throw "TODO: reconstruct 0x2273850";
}
// XP2 pending 0x221b060
void GameCore::Definition::Unit::SetDomain(const char * domain) {
    /* XP2 assembly
    0x221b060: push   r14
    0x221b062: push   rbx
    0x221b063: push   rax
    0x221b064: mov    rbx,rsi
    0x221b067: mov    r14,rdi
    0x221b06a: lea    rdi,[r14+0x98]
    0x221b071: test   rbx,rbx
    0x221b074: je     221b088
    0x221b076: mov    rsi,rbx
    0x221b079: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221b07e: mov    rdi,rbx
    0x221b081: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221b086: jmp    221b08f
    0x221b088: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221b08d: xor    eax,eax
    0x221b08f: mov    DWORD PTR [r14+0x1c],eax
    0x221b093: add    rsp,0x8
    0x221b097: pop    rbx
    0x221b098: pop    r14
    0x221b09a: ret
    */
    throw "TODO: reconstruct 0x221b060";
}
// XP2 pending 0x2273860
void GameCore::Definition::Unit::SetIsEnabledByReligion(bool enabledByReligion) {
    /* XP2 assembly
    0x2273860: mov    eax,DWORD PTR [rdi+0x1b8]
    0x2273866: shl    esi,0x6
    0x2273869: and    eax,0xffffffbf
    0x227386c: or     eax,esi
    0x227386e: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273874: ret
    */
    throw "TODO: reconstruct 0x2273860";
}
// XP2 pending 0x22738a0
void GameCore::Definition::Unit::SetIsExtractsArtifacts(bool extractsArtifacts) {
    /* XP2 assembly
    0x22738a0: mov    eax,0xfffffeff
    0x22738a5: and    eax,DWORD PTR [rdi+0x1b8]
    0x22738ab: shl    esi,0x8
    0x22738ae: or     eax,esi
    0x22738b0: mov    DWORD PTR [rdi+0x1b8],eax
    0x22738b6: ret
    */
    throw "TODO: reconstruct 0x22738a0";
}
// XP2 pending 0x221b0a0
void GameCore::Definition::Unit::SetFlavor(const char * flavor) {
    /* XP2 assembly
    0x221b0a0: push   r14
    0x221b0a2: push   rbx
    0x221b0a3: push   rax
    0x221b0a4: mov    rbx,rdi
    0x221b0a7: test   rsi,rsi
    0x221b0aa: je     221b0d9
    0x221b0ac: mov    r14,rsp
    0x221b0af: mov    rdi,r14
    0x221b0b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b0b7: add    rbx,0xd8
    0x221b0be: mov    rdi,rbx
    0x221b0c1: mov    rsi,r14
    0x221b0c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b0c9: mov    rdi,rsp
    0x221b0cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b0d1: add    rsp,0x8
    0x221b0d5: pop    rbx
    0x221b0d6: pop    r14
    0x221b0d8: ret
    0x221b0d9: add    rbx,0xd8
    0x221b0e0: mov    rdi,rbx
    0x221b0e3: add    rsp,0x8
    0x221b0e7: pop    rbx
    0x221b0e8: pop    r14
    0x221b0ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b0ef: mov    rbx,rax
    0x221b0f2: mov    rdi,rsp
    0x221b0f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b0fa: mov    rdi,rbx
    0x221b0fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b0a0";
}
// XP2 pending 0x221b110
void GameCore::Definition::Unit::SetFormationClass(const char * formationClass) {
    /* XP2 assembly
    0x221b110: push   r14
    0x221b112: push   rbx
    0x221b113: push   rax
    0x221b114: mov    rbx,rsi
    0x221b117: mov    r14,rdi
    0x221b11a: lea    rdi,[r14+0xa0]
    0x221b121: test   rbx,rbx
    0x221b124: je     221b138
    0x221b126: mov    rsi,rbx
    0x221b129: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221b12e: mov    rdi,rbx
    0x221b131: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221b136: jmp    221b13f
    0x221b138: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221b13d: xor    eax,eax
    0x221b13f: mov    DWORD PTR [r14+0x20],eax
    0x221b143: add    rsp,0x8
    0x221b147: pop    rbx
    0x221b148: pop    r14
    0x221b14a: ret
    */
    throw "TODO: reconstruct 0x221b110";
}
// XP2 pending 0x22738c0
void GameCore::Definition::Unit::SetIsFoundCity(bool foundCity) {
    /* XP2 assembly
    0x22738c0: mov    eax,0xfffffdff
    0x22738c5: and    eax,DWORD PTR [rdi+0x1b8]
    0x22738cb: shl    esi,0x9
    0x22738ce: or     eax,esi
    0x22738d0: mov    DWORD PTR [rdi+0x1b8],eax
    0x22738d6: ret
    */
    throw "TODO: reconstruct 0x22738c0";
}
// XP2 pending 0x22738e0
void GameCore::Definition::Unit::SetIsFoundReligion(bool foundReligion) {
    /* XP2 assembly
    0x22738e0: mov    eax,0xfffffbff
    0x22738e5: and    eax,DWORD PTR [rdi+0x1b8]
    0x22738eb: shl    esi,0xa
    0x22738ee: or     eax,esi
    0x22738f0: mov    DWORD PTR [rdi+0x1b8],eax
    0x22738f6: ret
    */
    throw "TODO: reconstruct 0x22738e0";
}
// XP2 pending 0x2273900
void GameCore::Definition::Unit::SetIsIgnoreMoves(bool ignoreMoves) {
    /* XP2 assembly
    0x2273900: mov    eax,0xfffff7ff
    0x2273905: and    eax,DWORD PTR [rdi+0x1b8]
    0x227390b: shl    esi,0xb
    0x227390e: or     eax,esi
    0x2273910: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273916: ret
    */
    throw "TODO: reconstruct 0x2273900";
}
// XP2 pending 0x2d8ce50
bool GameCore::Definition::Unit::IsImmediatelyName() const {
    /* XP2 assembly
    0x2d8ce50: mov    al,BYTE PTR [rdi+0x1b9]
    0x2d8ce56: and    al,0x10
    0x2d8ce58: shr    al,0x4
    0x2d8ce5b: ret
    */
    throw "TODO: reconstruct 0x2d8ce50";
}
// XP2 pending 0x2273920
void GameCore::Definition::Unit::SetIsImmediatelyName(bool immediatelyName) {
    /* XP2 assembly
    0x2273920: mov    eax,0xffffefff
    0x2273925: and    eax,DWORD PTR [rdi+0x1b8]
    0x227392b: shl    esi,0xc
    0x227392e: or     eax,esi
    0x2273930: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273936: ret
    */
    throw "TODO: reconstruct 0x2273920";
}
// XP2 pending 0x2273940
void GameCore::Definition::Unit::SetInitialLevel(int32 initialLevel) {
    /* XP2 assembly
    0x2273940: mov    DWORD PTR [rdi+0x58],esi
    0x2273943: ret
    */
    throw "TODO: reconstruct 0x2273940";
}
// XP2 pending 0x221b150
void GameCore::Definition::Unit::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x221b150: push   r14
    0x221b152: push   rbx
    0x221b153: push   rax
    0x221b154: mov    rbx,rdi
    0x221b157: test   rsi,rsi
    0x221b15a: je     221b189
    0x221b15c: mov    r14,rsp
    0x221b15f: mov    rdi,r14
    0x221b162: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b167: add    rbx,0xe8
    0x221b16e: mov    rdi,rbx
    0x221b171: mov    rsi,r14
    0x221b174: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b179: mov    rdi,rsp
    0x221b17c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b181: add    rsp,0x8
    0x221b185: pop    rbx
    0x221b186: pop    r14
    0x221b188: ret
    0x221b189: add    rbx,0xe8
    0x221b190: mov    rdi,rbx
    0x221b193: add    rsp,0x8
    0x221b197: pop    rbx
    0x221b198: pop    r14
    0x221b19a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b19f: mov    rbx,rax
    0x221b1a2: mov    rdi,rsp
    0x221b1a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b1aa: mov    rdi,rbx
    0x221b1ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b150";
}
// XP2 pending 0x2273970
void GameCore::Definition::Unit::SetMaintenance(int32 maintenance) {
    /* XP2 assembly
    0x2273970: mov    DWORD PTR [rdi+0x5c],esi
    0x2273973: ret
    */
    throw "TODO: reconstruct 0x2273970";
}
// XP2 pending 0x2273980
void GameCore::Definition::Unit::SetIsMakeTradeRoute(bool makeTradeRoute) {
    /* XP2 assembly
    0x2273980: mov    eax,0xffffbfff
    0x2273985: and    eax,DWORD PTR [rdi+0x1b8]
    0x227398b: shl    esi,0xe
    0x227398e: or     eax,esi
    0x2273990: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273996: ret
    */
    throw "TODO: reconstruct 0x2273980";
}
// XP2 pending 0x221b1c0
void GameCore::Definition::Unit::SetMandatoryObsoleteCivic(const char * mandatoryObsoleteCivic) {
    /* XP2 assembly
    0x221b1c0: push   r14
    0x221b1c2: push   rbx
    0x221b1c3: push   rax
    0x221b1c4: mov    rbx,rdi
    0x221b1c7: test   rsi,rsi
    0x221b1ca: je     221b1f9
    0x221b1cc: mov    r14,rsp
    0x221b1cf: mov    rdi,r14
    0x221b1d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b1d7: add    rbx,0xf8
    0x221b1de: mov    rdi,rbx
    0x221b1e1: mov    rsi,r14
    0x221b1e4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b1e9: mov    rdi,rsp
    0x221b1ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b1f1: add    rsp,0x8
    0x221b1f5: pop    rbx
    0x221b1f6: pop    r14
    0x221b1f8: ret
    0x221b1f9: add    rbx,0xf8
    0x221b200: mov    rdi,rbx
    0x221b203: add    rsp,0x8
    0x221b207: pop    rbx
    0x221b208: pop    r14
    0x221b20a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b20f: mov    rbx,rax
    0x221b212: mov    rdi,rsp
    0x221b215: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b21a: mov    rdi,rbx
    0x221b21d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b1c0";
}
// XP2 pending 0x221b230
void GameCore::Definition::Unit::SetMandatoryObsoleteTech(const char * mandatoryObsoleteTech) {
    /* XP2 assembly
    0x221b230: push   r14
    0x221b232: push   rbx
    0x221b233: push   rax
    0x221b234: mov    rbx,rdi
    0x221b237: test   rsi,rsi
    0x221b23a: je     221b269
    0x221b23c: mov    r14,rsp
    0x221b23f: mov    rdi,r14
    0x221b242: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b247: add    rbx,0x108
    0x221b24e: mov    rdi,rbx
    0x221b251: mov    rsi,r14
    0x221b254: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b259: mov    rdi,rsp
    0x221b25c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b261: add    rsp,0x8
    0x221b265: pop    rbx
    0x221b266: pop    r14
    0x221b268: ret
    0x221b269: add    rbx,0x108
    0x221b270: mov    rdi,rbx
    0x221b273: add    rsp,0x8
    0x221b277: pop    rbx
    0x221b278: pop    r14
    0x221b27a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b27f: mov    rbx,rax
    0x221b282: mov    rdi,rsp
    0x221b285: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b28a: mov    rdi,rbx
    0x221b28d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b230";
}
// XP2 pending 0x22739a0
void GameCore::Definition::Unit::SetIsMustPurchase(bool mustPurchase) {
    /* XP2 assembly
    0x22739a0: mov    eax,0xffff7fff
    0x22739a5: and    eax,DWORD PTR [rdi+0x1b8]
    0x22739ab: shl    esi,0xf
    0x22739ae: or     eax,esi
    0x22739b0: mov    DWORD PTR [rdi+0x1b8],eax
    0x22739b6: ret
    */
    throw "TODO: reconstruct 0x22739a0";
}
// XP2 pending 0x221b2a0
void GameCore::Definition::Unit::SetName(const char * name) {
    /* XP2 assembly
    0x221b2a0: add    rdi,0xa8
    0x221b2a7: test   rsi,rsi
    0x221b2aa: je     221b2b1
    0x221b2ac: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221b2b1: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221b2a0";
}
// XP2 pending 0x22739c0
void GameCore::Definition::Unit::SetNumRandomChoices(int32 numRandomChoices) {
    /* XP2 assembly
    0x22739c0: mov    DWORD PTR [rdi+0x60],esi
    0x22739c3: ret
    */
    throw "TODO: reconstruct 0x22739c0";
}
// XP2 pending 0x221b2c0
void GameCore::Definition::Unit::SetObsoleteCivic(const char * obsoleteCivic) {
    /* XP2 assembly
    0x221b2c0: push   r14
    0x221b2c2: push   rbx
    0x221b2c3: push   rax
    0x221b2c4: mov    rbx,rdi
    0x221b2c7: test   rsi,rsi
    0x221b2ca: je     221b2f9
    0x221b2cc: mov    r14,rsp
    0x221b2cf: mov    rdi,r14
    0x221b2d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b2d7: add    rbx,0x118
    0x221b2de: mov    rdi,rbx
    0x221b2e1: mov    rsi,r14
    0x221b2e4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b2e9: mov    rdi,rsp
    0x221b2ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b2f1: add    rsp,0x8
    0x221b2f5: pop    rbx
    0x221b2f6: pop    r14
    0x221b2f8: ret
    0x221b2f9: add    rbx,0x118
    0x221b300: mov    rdi,rbx
    0x221b303: add    rsp,0x8
    0x221b307: pop    rbx
    0x221b308: pop    r14
    0x221b30a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b30f: mov    rbx,rax
    0x221b312: mov    rdi,rsp
    0x221b315: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b31a: mov    rdi,rbx
    0x221b31d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b2c0";
}
// XP2 pending 0x221b330
void GameCore::Definition::Unit::SetObsoleteTech(const char * obsoleteTech) {
    /* XP2 assembly
    0x221b330: push   r14
    0x221b332: push   rbx
    0x221b333: push   rax
    0x221b334: mov    rbx,rdi
    0x221b337: test   rsi,rsi
    0x221b33a: je     221b369
    0x221b33c: mov    r14,rsp
    0x221b33f: mov    rdi,r14
    0x221b342: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b347: add    rbx,0x128
    0x221b34e: mov    rdi,rbx
    0x221b351: mov    rsi,r14
    0x221b354: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b359: mov    rdi,rsp
    0x221b35c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b361: add    rsp,0x8
    0x221b365: pop    rbx
    0x221b366: pop    r14
    0x221b368: ret
    0x221b369: add    rbx,0x128
    0x221b370: mov    rdi,rbx
    0x221b373: add    rsp,0x8
    0x221b377: pop    rbx
    0x221b378: pop    r14
    0x221b37a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b37f: mov    rbx,rax
    0x221b382: mov    rdi,rsp
    0x221b385: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b38a: mov    rdi,rbx
    0x221b38d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b330";
}
// XP2 pending 0x22739d0
void GameCore::Definition::Unit::SetParkCharges(int32 parkCharges) {
    /* XP2 assembly
    0x22739d0: mov    DWORD PTR [rdi+0x64],esi
    0x22739d3: ret
    */
    throw "TODO: reconstruct 0x22739d0";
}
// XP2 pending 0x22739e0
void GameCore::Definition::Unit::SetPopulationCost(const GameCore::Optional<int> & populationCost) {
    /* XP2 assembly
    0x22739e0: sub    rdi,0xffffffffffffff80
    0x22739e4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x22739e0";
}
// XP2 pending 0x221b3a0
void GameCore::Definition::Unit::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x221b3a0: push   r14
    0x221b3a2: push   rbx
    0x221b3a3: push   rax
    0x221b3a4: mov    rbx,rdi
    0x221b3a7: test   rsi,rsi
    0x221b3aa: je     221b3d9
    0x221b3ac: mov    r14,rsp
    0x221b3af: mov    rdi,r14
    0x221b3b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b3b7: add    rbx,0x138
    0x221b3be: mov    rdi,rbx
    0x221b3c1: mov    rsi,r14
    0x221b3c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b3c9: mov    rdi,rsp
    0x221b3cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b3d1: add    rsp,0x8
    0x221b3d5: pop    rbx
    0x221b3d6: pop    r14
    0x221b3d8: ret
    0x221b3d9: add    rbx,0x138
    0x221b3e0: mov    rdi,rbx
    0x221b3e3: add    rsp,0x8
    0x221b3e7: pop    rbx
    0x221b3e8: pop    r14
    0x221b3ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b3ef: mov    rbx,rax
    0x221b3f2: mov    rdi,rsp
    0x221b3f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b3fa: mov    rdi,rbx
    0x221b3fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b3a0";
}
// XP2 pending 0x221b410
void GameCore::Definition::Unit::SetPrereqDistrict(const char * prereqDistrict) {
    /* XP2 assembly
    0x221b410: push   r14
    0x221b412: push   rbx
    0x221b413: push   rax
    0x221b414: mov    rbx,rdi
    0x221b417: test   rsi,rsi
    0x221b41a: je     221b449
    0x221b41c: mov    r14,rsp
    0x221b41f: mov    rdi,r14
    0x221b422: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b427: add    rbx,0x148
    0x221b42e: mov    rdi,rbx
    0x221b431: mov    rsi,r14
    0x221b434: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b439: mov    rdi,rsp
    0x221b43c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b441: add    rsp,0x8
    0x221b445: pop    rbx
    0x221b446: pop    r14
    0x221b448: ret
    0x221b449: add    rbx,0x148
    0x221b450: mov    rdi,rbx
    0x221b453: add    rsp,0x8
    0x221b457: pop    rbx
    0x221b458: pop    r14
    0x221b45a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b45f: mov    rbx,rax
    0x221b462: mov    rdi,rsp
    0x221b465: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b46a: mov    rdi,rbx
    0x221b46d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b410";
}
// XP2 pending 0x22739f0
void GameCore::Definition::Unit::SetPrereqPopulation(const GameCore::Optional<int> & prereqPopulation) {
    /* XP2 assembly
    0x22739f0: add    rdi,0x88
    0x22739f7: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x22739f0";
}
// XP2 pending 0x221b480
void GameCore::Definition::Unit::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x221b480: push   r14
    0x221b482: push   rbx
    0x221b483: push   rax
    0x221b484: mov    rbx,rdi
    0x221b487: test   rsi,rsi
    0x221b48a: je     221b4b9
    0x221b48c: mov    r14,rsp
    0x221b48f: mov    rdi,r14
    0x221b492: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b497: add    rbx,0x158
    0x221b49e: mov    rdi,rbx
    0x221b4a1: mov    rsi,r14
    0x221b4a4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b4a9: mov    rdi,rsp
    0x221b4ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b4b1: add    rsp,0x8
    0x221b4b5: pop    rbx
    0x221b4b6: pop    r14
    0x221b4b8: ret
    0x221b4b9: add    rbx,0x158
    0x221b4c0: mov    rdi,rbx
    0x221b4c3: add    rsp,0x8
    0x221b4c7: pop    rbx
    0x221b4c8: pop    r14
    0x221b4ca: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b4cf: mov    rbx,rax
    0x221b4d2: mov    rdi,rsp
    0x221b4d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b4da: mov    rdi,rbx
    0x221b4dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b480";
}
// XP2 pending 0x221b4f0
void GameCore::Definition::Unit::SetPromotionClass(const char * promotionClass) {
    /* XP2 assembly
    0x221b4f0: push   r15
    0x221b4f2: push   r14
    0x221b4f4: push   rbx
    0x221b4f5: sub    rsp,0x10
    0x221b4f9: mov    rbx,rsi
    0x221b4fc: mov    r14,rdi
    0x221b4ff: test   rbx,rbx
    0x221b502: je     221b537
    0x221b504: lea    r15,[rsp+0x8]
    0x221b509: mov    rdi,r15
    0x221b50c: mov    rsi,rbx
    0x221b50f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b514: lea    rdi,[r14+0x168]
    0x221b51b: mov    rsi,r15
    0x221b51e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b523: lea    rdi,[rsp+0x8]
    0x221b528: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b52d: mov    rdi,rbx
    0x221b530: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221b535: jmp    221b545
    0x221b537: lea    rdi,[r14+0x168]
    0x221b53e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b543: xor    eax,eax
    0x221b545: mov    DWORD PTR [r14+0x28],eax
    0x221b549: add    rsp,0x10
    0x221b54d: pop    rbx
    0x221b54e: pop    r14
    0x221b550: pop    r15
    0x221b552: ret
    0x221b553: mov    rbx,rax
    0x221b556: lea    rdi,[rsp+0x8]
    0x221b55b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b560: mov    rdi,rbx
    0x221b563: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b4f0";
}
// XP2 pending 0x221b570
void GameCore::Definition::Unit::SetPseudoYieldType(const char * pseudoYieldType) {
    /* XP2 assembly
    0x221b570: push   r14
    0x221b572: push   rbx
    0x221b573: push   rax
    0x221b574: mov    rbx,rdi
    0x221b577: test   rsi,rsi
    0x221b57a: je     221b5a9
    0x221b57c: mov    r14,rsp
    0x221b57f: mov    rdi,r14
    0x221b582: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b587: add    rbx,0x178
    0x221b58e: mov    rdi,rbx
    0x221b591: mov    rsi,r14
    0x221b594: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b599: mov    rdi,rsp
    0x221b59c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b5a1: add    rsp,0x8
    0x221b5a5: pop    rbx
    0x221b5a6: pop    r14
    0x221b5a8: ret
    0x221b5a9: add    rbx,0x178
    0x221b5b0: mov    rdi,rbx
    0x221b5b3: add    rsp,0x8
    0x221b5b7: pop    rbx
    0x221b5b8: pop    r14
    0x221b5ba: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b5bf: mov    rbx,rax
    0x221b5c2: mov    rdi,rsp
    0x221b5c5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b5ca: mov    rdi,rbx
    0x221b5cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b570";
}
// XP2 pending 0x200dd30
uint32 GameCore::Definition::Unit::GetPurchaseYieldHash() const {
    /* XP2 assembly
    0x200dd30: mov    eax,DWORD PTR [rdi+0x2c]
    0x200dd33: ret
    */
    throw "TODO: reconstruct 0x200dd30";
}
// XP2 pending 0x221b5e0
void GameCore::Definition::Unit::SetPurchaseYield(const char * purchaseYield) {
    /* XP2 assembly
    0x221b5e0: push   r15
    0x221b5e2: push   r14
    0x221b5e4: push   rbx
    0x221b5e5: sub    rsp,0x10
    0x221b5e9: mov    rbx,rsi
    0x221b5ec: mov    r14,rdi
    0x221b5ef: test   rbx,rbx
    0x221b5f2: je     221b627
    0x221b5f4: lea    r15,[rsp+0x8]
    0x221b5f9: mov    rdi,r15
    0x221b5fc: mov    rsi,rbx
    0x221b5ff: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b604: lea    rdi,[r14+0x188]
    0x221b60b: mov    rsi,r15
    0x221b60e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b613: lea    rdi,[rsp+0x8]
    0x221b618: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b61d: mov    rdi,rbx
    0x221b620: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221b625: jmp    221b635
    0x221b627: lea    rdi,[r14+0x188]
    0x221b62e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b633: xor    eax,eax
    0x221b635: mov    DWORD PTR [r14+0x2c],eax
    0x221b639: add    rsp,0x10
    0x221b63d: pop    rbx
    0x221b63e: pop    r14
    0x221b640: pop    r15
    0x221b642: ret
    0x221b643: mov    rbx,rax
    0x221b646: lea    rdi,[rsp+0x8]
    0x221b64b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b650: mov    rdi,rbx
    0x221b653: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b5e0";
}
// XP2 pending 0x2273a00
void GameCore::Definition::Unit::SetRange(int32 range) {
    /* XP2 assembly
    0x2273a00: mov    DWORD PTR [rdi+0x68],esi
    0x2273a03: ret
    */
    throw "TODO: reconstruct 0x2273a00";
}
// XP2 pending 0x2273a10
void GameCore::Definition::Unit::SetRangedCombat(int32 rangedCombat) {
    /* XP2 assembly
    0x2273a10: mov    DWORD PTR [rdi+0x6c],esi
    0x2273a13: ret
    */
    throw "TODO: reconstruct 0x2273a10";
}
// XP2 pending 0x2273a20
void GameCore::Definition::Unit::SetReligionEvictPercent(int32 religionEvictPercent) {
    /* XP2 assembly
    0x2273a20: mov    DWORD PTR [rdi+0x70],esi
    0x2273a23: ret
    */
    throw "TODO: reconstruct 0x2273a20";
}
// XP2 pending 0x2273a30
void GameCore::Definition::Unit::SetReligiousHealCharges(int32 religiousHealCharges) {
    /* XP2 assembly
    0x2273a30: mov    DWORD PTR [rdi+0x74],esi
    0x2273a33: ret
    */
    throw "TODO: reconstruct 0x2273a30";
}
// XP2 pending 0x2273a40
void GameCore::Definition::Unit::SetReligiousStrength(int32 religiousStrength) {
    /* XP2 assembly
    0x2273a40: mov    DWORD PTR [rdi+0x78],esi
    0x2273a43: ret
    */
    throw "TODO: reconstruct 0x2273a40";
}
// XP2 pending 0x2273a50
void GameCore::Definition::Unit::SetIsRequiresInquisition(bool requiresInquisition) {
    /* XP2 assembly
    0x2273a50: mov    eax,0xfffeffff
    0x2273a55: and    eax,DWORD PTR [rdi+0x1b8]
    0x2273a5b: shl    esi,0x10
    0x2273a5e: or     eax,esi
    0x2273a60: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273a66: ret
    */
    throw "TODO: reconstruct 0x2273a50";
}
// XP2 pending 0x2273a70
void GameCore::Definition::Unit::SetSpreadCharges(int32 spreadCharges) {
    /* XP2 assembly
    0x2273a70: mov    DWORD PTR [rdi+0x7c],esi
    0x2273a73: ret
    */
    throw "TODO: reconstruct 0x2273a70";
}
// XP2 pending 0x2273a80
void GameCore::Definition::Unit::SetIsSpy(bool spy) {
    /* XP2 assembly
    0x2273a80: mov    eax,0xfffdffff
    0x2273a85: and    eax,DWORD PTR [rdi+0x1b8]
    0x2273a8b: shl    esi,0x11
    0x2273a8e: or     eax,esi
    0x2273a90: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273a96: ret
    */
    throw "TODO: reconstruct 0x2273a80";
}
// XP2 pending 0x2273aa0
void GameCore::Definition::Unit::SetIsStackable(bool stackable) {
    /* XP2 assembly
    0x2273aa0: mov    eax,0xfffbffff
    0x2273aa5: and    eax,DWORD PTR [rdi+0x1b8]
    0x2273aab: shl    esi,0x12
    0x2273aae: or     eax,esi
    0x2273ab0: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273ab6: ret
    */
    throw "TODO: reconstruct 0x2273aa0";
}
// XP2 pending 0x221b660
void GameCore::Definition::Unit::SetStrategicResource(const char * strategicResource) {
    /* XP2 assembly
    0x221b660: push   r14
    0x221b662: push   rbx
    0x221b663: push   rax
    0x221b664: mov    rbx,rdi
    0x221b667: test   rsi,rsi
    0x221b66a: je     221b699
    0x221b66c: mov    r14,rsp
    0x221b66f: mov    rdi,r14
    0x221b672: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b677: add    rbx,0x198
    0x221b67e: mov    rdi,rbx
    0x221b681: mov    rsi,r14
    0x221b684: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b689: mov    rdi,rsp
    0x221b68c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b691: add    rsp,0x8
    0x221b695: pop    rbx
    0x221b696: pop    r14
    0x221b698: ret
    0x221b699: add    rbx,0x198
    0x221b6a0: mov    rdi,rbx
    0x221b6a3: add    rsp,0x8
    0x221b6a7: pop    rbx
    0x221b6a8: pop    r14
    0x221b6aa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b6af: mov    rbx,rax
    0x221b6b2: mov    rdi,rsp
    0x221b6b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b6ba: mov    rdi,rbx
    0x221b6bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b660";
}
// XP2 pending 0x2273ac0
void GameCore::Definition::Unit::SetIsTeamVisibility(bool teamVisibility) {
    /* XP2 assembly
    0x2273ac0: mov    eax,0xfff7ffff
    0x2273ac5: and    eax,DWORD PTR [rdi+0x1b8]
    0x2273acb: shl    esi,0x13
    0x2273ace: or     eax,esi
    0x2273ad0: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273ad6: ret
    */
    throw "TODO: reconstruct 0x2273ac0";
}
// XP2 pending 0x2273ae0
void GameCore::Definition::Unit::SetIsTrackReligion(bool trackReligion) {
    /* XP2 assembly
    0x2273ae0: mov    eax,0xffefffff
    0x2273ae5: and    eax,DWORD PTR [rdi+0x1b8]
    0x2273aeb: shl    esi,0x14
    0x2273aee: or     eax,esi
    0x2273af0: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273af6: ret
    */
    throw "TODO: reconstruct 0x2273ae0";
}
// XP2 pending 0x29c75d0
const char * GameCore::Definition::Unit::GetTraitType() const {
    /* XP2 assembly
    0x29c75d0: push   rbx
    0x29c75d1: mov    rbx,rdi
    0x29c75d4: add    rbx,0x1a8
    0x29c75db: mov    rdi,rbx
    0x29c75de: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x29c75e3: test   al,al
    0x29c75e5: je     29c75f8
    0x29c75e7: mov    rdi,rbx
    0x29c75ea: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x29c75ef: mov    rdi,rax
    0x29c75f2: pop    rbx
    0x29c75f3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29c75f8: xor    eax,eax
    0x29c75fa: pop    rbx
    0x29c75fb: ret
    */
    throw "TODO: reconstruct 0x29c75d0";
}
// XP2 pending 0x221b6d0
void GameCore::Definition::Unit::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x221b6d0: push   r14
    0x221b6d2: push   rbx
    0x221b6d3: push   rax
    0x221b6d4: mov    rbx,rdi
    0x221b6d7: test   rsi,rsi
    0x221b6da: je     221b709
    0x221b6dc: mov    r14,rsp
    0x221b6df: mov    rdi,r14
    0x221b6e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b6e7: add    rbx,0x1a8
    0x221b6ee: mov    rdi,rbx
    0x221b6f1: mov    rsi,r14
    0x221b6f4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b6f9: mov    rdi,rsp
    0x221b6fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b701: add    rsp,0x8
    0x221b705: pop    rbx
    0x221b706: pop    r14
    0x221b708: ret
    0x221b709: add    rbx,0x1a8
    0x221b710: mov    rdi,rbx
    0x221b713: add    rsp,0x8
    0x221b717: pop    rbx
    0x221b718: pop    r14
    0x221b71a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b71f: mov    rbx,rax
    0x221b722: mov    rdi,rsp
    0x221b725: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b72a: mov    rdi,rbx
    0x221b72d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221b6d0";
}
// XP2 pending 0x221b740
void GameCore::Definition::Unit::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x221b740: push   r14
    0x221b742: push   rbx
    0x221b743: push   rax
    0x221b744: mov    rbx,rsi
    0x221b747: mov    r14,rdi
    0x221b74a: lea    rdi,[r14+0xb0]
    0x221b751: test   rbx,rbx
    0x221b754: je     221b768
    0x221b756: mov    rsi,rbx
    0x221b759: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221b75e: mov    rdi,rbx
    0x221b761: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221b766: jmp    221b76f
    0x221b768: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221b76d: xor    eax,eax
    0x221b76f: mov    DWORD PTR [r14+0x24],eax
    0x221b773: add    rsp,0x8
    0x221b777: pop    rbx
    0x221b778: pop    r14
    0x221b77a: ret
    */
    throw "TODO: reconstruct 0x221b740";
}
// XP2 pending 0x2273b00
void GameCore::Definition::Unit::SetIsUseMaxMeleeTrainedStrength(bool useMaxMeleeTrainedStrength) {
    /* XP2 assembly
    0x2273b00: mov    eax,0xffdfffff
    0x2273b05: and    eax,DWORD PTR [rdi+0x1b8]
    0x2273b0b: shl    esi,0x15
    0x2273b0e: or     eax,esi
    0x2273b10: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273b16: ret
    */
    throw "TODO: reconstruct 0x2273b00";
}
// XP2 pending 0x21d64f0
bool GameCore::Definition::Unit::IsWMDCapable() const {
    /* XP2 assembly
    0x21d64f0: mov    al,BYTE PTR [rdi+0x1ba]
    0x21d64f6: and    al,0x40
    0x21d64f8: shr    al,0x6
    0x21d64fb: ret
    */
    throw "TODO: reconstruct 0x21d64f0";
}
// XP2 pending 0x2273b20
void GameCore::Definition::Unit::SetIsWMDCapable(bool wMDCapable) {
    /* XP2 assembly
    0x2273b20: mov    eax,0xffbfffff
    0x2273b25: and    eax,DWORD PTR [rdi+0x1b8]
    0x2273b2b: shl    esi,0x16
    0x2273b2e: or     eax,esi
    0x2273b30: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273b36: ret
    */
    throw "TODO: reconstruct 0x2273b20";
}
// XP2 pending 0x2273b40
void GameCore::Definition::Unit::SetIsZoneOfControl(bool zoneOfControl) {
    /* XP2 assembly
    0x2273b40: mov    eax,0xff7fffff
    0x2273b45: and    eax,DWORD PTR [rdi+0x1b8]
    0x2273b4b: shl    esi,0x17
    0x2273b4e: or     eax,esi
    0x2273b50: mov    DWORD PTR [rdi+0x1b8],eax
    0x2273b56: ret
    */
    throw "TODO: reconstruct 0x2273b40";
}
// XP2 pending 0x2166960
const GameCore::Definition::UnitAiInfoReferenceCollection & GameCore::Definition::Unit::GetAiInfoCollection() const {
    /* XP2 assembly
    0x2166960: lea    rax,[rdi+0x1c0]
    0x2166967: ret
    */
    throw "TODO: reconstruct 0x2166960";
}
// XP2 pending 0x2323b40
void GameCore::Definition::Unit::SetAiInfoCollection(GameCore::Definition::UnitAiInfoReferenceCollection && aiInfoCollection) {
    /* XP2 assembly
    0x2323b40: add    rdi,0x1c0
    0x2323b47: jmp    1f715a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>&&)@plt>
    */
    throw "TODO: reconstruct 0x2323b40";
}
// XP2 pending 0x21d55e0
const GameCore::Definition::UnitUpgradeReferenceCollection & GameCore::Definition::Unit::GetBaseUnitCollection() const {
    /* XP2 assembly
    0x21d55e0: lea    rax,[rdi+0x1d8]
    0x21d55e7: ret
    */
    throw "TODO: reconstruct 0x21d55e0";
}
// XP2 pending 0x2323ec0
void GameCore::Definition::Unit::SetBaseUnitCollection(GameCore::Definition::UnitUpgradeReferenceCollection && baseUnitCollection) {
    /* XP2 assembly
    0x2323ec0: add    rdi,0x1d8
    0x2323ec7: jmp    1f1a980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>&&)@plt>
    */
    throw "TODO: reconstruct 0x2323ec0";
}
// XP2 pending 0x2323f80
void GameCore::Definition::Unit::SetBonusMinorStartingUnitCollection(GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    /* XP2 assembly
    0x2323f80: add    rdi,0x1f0
    0x2323f87: jmp    1e08820 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>&&)@plt>
    */
    throw "TODO: reconstruct 0x2323f80";
}
// XP2 pending 0x2324270
void GameCore::Definition::Unit::SetCaptureCollection(GameCore::Definition::UnitCaptureReferenceCollection && captureCollection) {
    /* XP2 assembly
    0x2324270: add    rdi,0x208
    0x2324277: jmp    1e05d80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>&&)@plt>
    */
    throw "TODO: reconstruct 0x2324270";
}
// XP2 pending 0x2324330
void GameCore::Definition::Unit::SetMajorStartingUnitCollection(GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    /* XP2 assembly
    0x2324330: add    rdi,0x220
    0x2324337: jmp    1e07380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>&&)@plt>
    */
    throw "TODO: reconstruct 0x2324330";
}
// XP2 pending 0x2324360
void GameCore::Definition::Unit::SetMandatoryObsoleteCivicReference(const GameCore::Definition::Civic * mandatoryObsoleteCivicReference) {
    /* XP2 assembly
    0x2324360: mov    QWORD PTR [rdi+0x238],rsi
    0x2324367: ret
    */
    throw "TODO: reconstruct 0x2324360";
}
// XP2 pending 0x2324390
void GameCore::Definition::Unit::SetMandatoryObsoleteTechReference(const GameCore::Definition::Technology * mandatoryObsoleteTechReference) {
    /* XP2 assembly
    0x2324390: mov    QWORD PTR [rdi+0x240],rsi
    0x2324397: ret
    */
    throw "TODO: reconstruct 0x2324390";
}
// XP2 pending 0x23243c0
void GameCore::Definition::Unit::SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference) {
    /* XP2 assembly
    0x23243c0: mov    QWORD PTR [rdi+0x248],rsi
    0x23243c7: ret
    */
    throw "TODO: reconstruct 0x23243c0";
}
// XP2 pending 0x23243f0
void GameCore::Definition::Unit::SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference) {
    /* XP2 assembly
    0x23243f0: mov    QWORD PTR [rdi+0x250],rsi
    0x23243f7: ret
    */
    throw "TODO: reconstruct 0x23243f0";
}
// XP2 pending 0x2324420
void GameCore::Definition::Unit::SetPrereqBuildingCollection(GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection) {
    /* XP2 assembly
    0x2324420: add    rdi,0x258
    0x2324427: jmp    1e12350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    throw "TODO: reconstruct 0x2324420";
}
// XP2 pending 0x2324450
void GameCore::Definition::Unit::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2324450: mov    QWORD PTR [rdi+0x270],rsi
    0x2324457: ret
    */
    throw "TODO: reconstruct 0x2324450";
}
// XP2 pending 0x2324480
void GameCore::Definition::Unit::SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference) {
    /* XP2 assembly
    0x2324480: mov    QWORD PTR [rdi+0x278],rsi
    0x2324487: ret
    */
    throw "TODO: reconstruct 0x2324480";
}
// XP2 pending 0x23244b0
void GameCore::Definition::Unit::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x23244b0: mov    QWORD PTR [rdi+0x280],rsi
    0x23244b7: ret
    */
    throw "TODO: reconstruct 0x23244b0";
}
// XP2 pending 0x23244e0
void GameCore::Definition::Unit::SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference) {
    /* XP2 assembly
    0x23244e0: mov    QWORD PTR [rdi+0x288],rsi
    0x23244e7: ret
    */
    throw "TODO: reconstruct 0x23244e0";
}
// XP2 pending 0x1fe4c90
const GameCore::Definition::PseudoYield * GameCore::Definition::Unit::GetPseudoYieldReference() const {
    /* XP2 assembly
    0x1fe4c90: mov    rax,QWORD PTR [rdi+0x290]
    0x1fe4c97: ret
    */
    throw "TODO: reconstruct 0x1fe4c90";
}
// XP2 pending 0x2324510
void GameCore::Definition::Unit::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) {
    /* XP2 assembly
    0x2324510: mov    QWORD PTR [rdi+0x290],rsi
    0x2324517: ret
    */
    throw "TODO: reconstruct 0x2324510";
}
// XP2 pending 0x2324800
void GameCore::Definition::Unit::SetReplacedByCollection(GameCore::Definition::UnitReplaceReferenceCollection && replacedByCollection) {
    /* XP2 assembly
    0x2324800: add    rdi,0x298
    0x2324807: jmp    1f874f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>&&)@plt>
    */
    throw "TODO: reconstruct 0x2324800";
}
// XP2 pending 0x23248c0
void GameCore::Definition::Unit::SetReplacesCollection(GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection) {
    /* XP2 assembly
    0x23248c0: add    rdi,0x2b0
    0x23248c7: jmp    1f874f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>&&)@plt>
    */
    throw "TODO: reconstruct 0x23248c0";
}
// XP2 pending 0x23248f0
void GameCore::Definition::Unit::SetStrategicResourceReference(const GameCore::Definition::Resource * strategicResourceReference) {
    /* XP2 assembly
    0x23248f0: mov    QWORD PTR [rdi+0x2c8],rsi
    0x23248f7: ret
    */
    throw "TODO: reconstruct 0x23248f0";
}
// XP2 pending 0x2324920
void GameCore::Definition::Unit::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2324920: mov    QWORD PTR [rdi+0x2d0],rsi
    0x2324927: ret
    */
    throw "TODO: reconstruct 0x2324920";
}
// XP2 pending 0x2324950
void GameCore::Definition::Unit::SetUpgradeUnitCollection(GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection) {
    /* XP2 assembly
    0x2324950: add    rdi,0x2d8
    0x2324957: jmp    1f1a980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>&&)@plt>
    */
    throw "TODO: reconstruct 0x2324950";
}
// XP2 pending 0x2324980
void GameCore::Definition::Unit::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2324980: mov    QWORD PTR [rdi+0x2f0],rsi
    0x2324987: ret
    */
    throw "TODO: reconstruct 0x2324980";
}
// XP2 pending 0x231eca0
void GameCore::Definition::Unit::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231eca0: push   r14
    0x231eca2: push   rbx
    0x231eca3: push   rax
    0x231eca4: mov    r14,rsi
    0x231eca7: mov    rbx,rdi
    0x231ecaa: call   1f345b0 <GameCore::Definition::Unit::GetTypeName() const@plt>
    0x231ecaf: mov    rdi,rbx
    0x231ecb2: mov    rsi,r14
    0x231ecb5: mov    rdx,rax
    0x231ecb8: add    rsp,0x8
    0x231ecbc: pop    rbx
    0x231ecbd: pop    r14
    0x231ecbf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231eca0";
}
#endif // XP2 scaffold
