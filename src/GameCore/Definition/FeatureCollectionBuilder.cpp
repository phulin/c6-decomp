#include "GameCore/Definition/FeatureCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f8c40
GameCore::Definition::Feature * FeatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8c40: push   r14
    0x21f8c42: push   rbx
    0x21f8c43: push   rax
    0x21f8c44: mov    rbx,rdi
    0x21f8c47: mov    edi,0x1c8
    0x21f8c4c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8c51: mov    r14,rax
    0x21f8c54: xor    esi,esi
    0x21f8c56: mov    edx,0x1c8
    0x21f8c5b: mov    rdi,r14
    0x21f8c5e: call   1f59c70 <memset@plt>
    0x21f8c63: mov    rdi,r14
    0x21f8c66: call   1f35490 <GameCore::Definition::Feature::Feature()@plt>
    0x21f8c6b: mov    rax,QWORD PTR [rbx]
    0x21f8c6e: xor    esi,esi
    0x21f8c70: mov    rdi,rbx
    0x21f8c73: call   QWORD PTR [rax+0xf8]
    0x21f8c79: mov    rdi,r14
    0x21f8c7c: mov    esi,eax
    0x21f8c7e: call   1eb3540 <GameCore::Definition::Feature::SetDatabaseRowId(int)@plt>
    0x21f8c83: mov    rax,QWORD PTR [rbx]
    0x21f8c86: mov    esi,0x1
    0x21f8c8b: mov    rdi,rbx
    0x21f8c8e: call   QWORD PTR [rax+0xd0]
    0x21f8c94: cmp    eax,0x5
    0x21f8c97: jne    21f8ca0
    0x21f8c99: xor    esi,esi
    0x21f8c9b: mov    rdi,r14
    0x21f8c9e: jmp    21f8cb7
    0x21f8ca0: mov    rax,QWORD PTR [rbx]
    0x21f8ca3: mov    esi,0x1
    0x21f8ca8: mov    rdi,rbx
    0x21f8cab: call   QWORD PTR [rax+0xe8]
    0x21f8cb1: mov    rdi,r14
    0x21f8cb4: mov    rsi,rax
    0x21f8cb7: call   1ecfb70 <GameCore::Definition::Feature::SetAddCivic(char const*)@plt>
    0x21f8cbc: mov    rax,QWORD PTR [rbx]
    0x21f8cbf: mov    esi,0x2
    0x21f8cc4: mov    rdi,rbx
    0x21f8cc7: call   QWORD PTR [rax+0xf0]
    0x21f8ccd: movzx  esi,al
    0x21f8cd0: mov    rdi,r14
    0x21f8cd3: call   1e95330 <GameCore::Definition::Feature::SetIsAddsFreshWater(bool)@plt>
    0x21f8cd8: mov    rax,QWORD PTR [rbx]
    0x21f8cdb: mov    esi,0x3
    0x21f8ce0: mov    rdi,rbx
    0x21f8ce3: call   QWORD PTR [rax+0xf0]
    0x21f8ce9: movzx  esi,al
    0x21f8cec: mov    rdi,r14
    0x21f8cef: call   1e13be0 <GameCore::Definition::Feature::SetIsAdjacent(bool)@plt>
    0x21f8cf4: mov    rax,QWORD PTR [rbx]
    0x21f8cf7: mov    esi,0x4
    0x21f8cfc: mov    rdi,rbx
    0x21f8cff: call   QWORD PTR [rax+0xf8]
    0x21f8d05: mov    rdi,r14
    0x21f8d08: mov    esi,eax
    0x21f8d0a: call   1e83ce0 <GameCore::Definition::Feature::SetAntiquityPriority(int)@plt>
    0x21f8d0f: mov    rax,QWORD PTR [rbx]
    0x21f8d12: mov    esi,0x5
    0x21f8d17: mov    rdi,rbx
    0x21f8d1a: call   QWORD PTR [rax+0xf8]
    0x21f8d20: mov    rdi,r14
    0x21f8d23: mov    esi,eax
    0x21f8d25: call   1f10ea0 <GameCore::Definition::Feature::SetAppeal(int)@plt>
    0x21f8d2a: mov    rax,QWORD PTR [rbx]
    0x21f8d2d: mov    esi,0x6
    0x21f8d32: mov    rdi,rbx
    0x21f8d35: call   QWORD PTR [rax+0xf0]
    0x21f8d3b: movzx  esi,al
    0x21f8d3e: mov    rdi,r14
    0x21f8d41: call   1e56600 <GameCore::Definition::Feature::SetIsCoast(bool)@plt>
    0x21f8d46: mov    rax,QWORD PTR [rbx]
    0x21f8d49: mov    esi,0x7
    0x21f8d4e: mov    rdi,rbx
    0x21f8d51: call   QWORD PTR [rax+0xd0]
    0x21f8d57: cmp    eax,0x5
    0x21f8d5a: jne    21f8d63
    0x21f8d5c: xor    esi,esi
    0x21f8d5e: mov    rdi,r14
    0x21f8d61: jmp    21f8d7a
    0x21f8d63: mov    rax,QWORD PTR [rbx]
    0x21f8d66: mov    esi,0x7
    0x21f8d6b: mov    rdi,rbx
    0x21f8d6e: call   QWORD PTR [rax+0xe8]
    0x21f8d74: mov    rdi,r14
    0x21f8d77: mov    rsi,rax
    0x21f8d7a: call   1eed610 <GameCore::Definition::Feature::SetCustomPlacement(char const*)@plt>
    0x21f8d7f: mov    rax,QWORD PTR [rbx]
    0x21f8d82: mov    esi,0x8
    0x21f8d87: mov    rdi,rbx
    0x21f8d8a: call   QWORD PTR [rax+0xf8]
    0x21f8d90: mov    rdi,r14
    0x21f8d93: mov    esi,eax
    0x21f8d95: call   1e8fa20 <GameCore::Definition::Feature::SetDangerValue(int)@plt>
    0x21f8d9a: mov    rax,QWORD PTR [rbx]
    0x21f8d9d: mov    esi,0x9
    0x21f8da2: mov    rdi,rbx
    0x21f8da5: call   QWORD PTR [rax+0xf8]
    0x21f8dab: mov    rdi,r14
    0x21f8dae: mov    esi,eax
    0x21f8db0: call   1f614a0 <GameCore::Definition::Feature::SetDefenseModifier(int)@plt>
    0x21f8db5: mov    rax,QWORD PTR [rbx]
    0x21f8db8: mov    esi,0xa
    0x21f8dbd: mov    rdi,rbx
    0x21f8dc0: call   QWORD PTR [rax+0xd0]
    0x21f8dc6: cmp    eax,0x5
    0x21f8dc9: jne    21f8dd2
    0x21f8dcb: xor    esi,esi
    0x21f8dcd: mov    rdi,r14
    0x21f8dd0: jmp    21f8de9
    0x21f8dd2: mov    rax,QWORD PTR [rbx]
    0x21f8dd5: mov    esi,0xa
    0x21f8dda: mov    rdi,rbx
    0x21f8ddd: call   QWORD PTR [rax+0xe8]
    0x21f8de3: mov    rdi,r14
    0x21f8de6: mov    rsi,rax
    0x21f8de9: call   1ebb9c0 <GameCore::Definition::Feature::SetDescription(char const*)@plt>
    0x21f8dee: mov    rax,QWORD PTR [rbx]
    0x21f8df1: mov    esi,0xb
    0x21f8df6: mov    rdi,rbx
    0x21f8df9: call   QWORD PTR [rax+0xf0]
    0x21f8dff: movzx  esi,al
    0x21f8e02: mov    rdi,r14
    0x21f8e05: call   1f272c0 <GameCore::Definition::Feature::SetIsDoubleAdjacentTerrainYield(bool)@plt>
    0x21f8e0a: mov    rax,QWORD PTR [rbx]
    0x21f8e0d: mov    esi,0xc
    0x21f8e12: mov    rdi,rbx
    0x21f8e15: call   QWORD PTR [rax+0xe8]
    0x21f8e1b: mov    rdi,r14
    0x21f8e1e: mov    rsi,rax
    0x21f8e21: call   1e35650 <GameCore::Definition::Feature::SetFeatureType(char const*)@plt>
    0x21f8e26: mov    rax,QWORD PTR [rbx]
    0x21f8e29: mov    esi,0xd
    0x21f8e2e: mov    rdi,rbx
    0x21f8e31: call   QWORD PTR [rax+0xf0]
    0x21f8e37: movzx  esi,al
    0x21f8e3a: mov    rdi,r14
    0x21f8e3d: call   1ec8240 <GameCore::Definition::Feature::SetIsFollowRulesInWB(bool)@plt>
    0x21f8e42: mov    rax,QWORD PTR [rbx]
    0x21f8e45: mov    esi,0xe
    0x21f8e4a: mov    rdi,rbx
    0x21f8e4d: call   QWORD PTR [rax+0xf0]
    0x21f8e53: movzx  esi,al
    0x21f8e56: mov    rdi,r14
    0x21f8e59: call   1f512d0 <GameCore::Definition::Feature::SetIsForest(bool)@plt>
    0x21f8e5e: mov    rax,QWORD PTR [rbx]
    0x21f8e61: mov    esi,0xf
    0x21f8e66: mov    rdi,rbx
    0x21f8e69: call   QWORD PTR [rax+0xf0]
    0x21f8e6f: movzx  esi,al
    0x21f8e72: mov    rdi,r14
    0x21f8e75: call   1e44da0 <GameCore::Definition::Feature::SetIsImpassable(bool)@plt>
    0x21f8e7a: mov    rax,QWORD PTR [rbx]
    0x21f8e7d: mov    esi,0x10
    0x21f8e82: mov    rdi,rbx
    0x21f8e85: call   QWORD PTR [rax+0xf0]
    0x21f8e8b: movzx  esi,al
    0x21f8e8e: mov    rdi,r14
    0x21f8e91: call   1e99e30 <GameCore::Definition::Feature::SetIsLake(bool)@plt>
    0x21f8e96: mov    rax,QWORD PTR [rbx]
    0x21f8e99: mov    esi,0x11
    0x21f8e9e: mov    rdi,rbx
    0x21f8ea1: call   QWORD PTR [rax+0xf8]
    0x21f8ea7: mov    rdi,r14
    0x21f8eaa: mov    esi,eax
    0x21f8eac: call   1e0a910 <GameCore::Definition::Feature::SetMaxDistanceLand(int)@plt>
    0x21f8eb1: mov    rax,QWORD PTR [rbx]
    0x21f8eb4: mov    esi,0x12
    0x21f8eb9: mov    rdi,rbx
    0x21f8ebc: call   QWORD PTR [rax+0xf8]
    0x21f8ec2: mov    rdi,r14
    0x21f8ec5: mov    esi,eax
    0x21f8ec7: call   1e96970 <GameCore::Definition::Feature::SetMinDistanceLand(int)@plt>
    0x21f8ecc: mov    rax,QWORD PTR [rbx]
    0x21f8ecf: mov    esi,0x13
    0x21f8ed4: mov    rdi,rbx
    0x21f8ed7: call   QWORD PTR [rax+0xf8]
    0x21f8edd: mov    rdi,r14
    0x21f8ee0: mov    esi,eax
    0x21f8ee2: call   1ecdde0 <GameCore::Definition::Feature::SetMinDistanceNW(int)@plt>
    0x21f8ee7: mov    rax,QWORD PTR [rbx]
    0x21f8eea: mov    esi,0x14
    0x21f8eef: mov    rdi,rbx
    0x21f8ef2: call   QWORD PTR [rax+0xf8]
    0x21f8ef8: mov    rdi,r14
    0x21f8efb: mov    esi,eax
    0x21f8efd: call   1eec990 <GameCore::Definition::Feature::SetMovementChange(int)@plt>
    0x21f8f02: mov    rax,QWORD PTR [rbx]
    0x21f8f05: mov    esi,0x15
    0x21f8f0a: mov    rdi,rbx
    0x21f8f0d: call   QWORD PTR [rax+0xe8]
    0x21f8f13: mov    rdi,r14
    0x21f8f16: mov    rsi,rax
    0x21f8f19: call   1e0ece0 <GameCore::Definition::Feature::SetName(char const*)@plt>
    0x21f8f1e: mov    rax,QWORD PTR [rbx]
    0x21f8f21: mov    esi,0x16
    0x21f8f26: mov    rdi,rbx
    0x21f8f29: call   QWORD PTR [rax+0xf0]
    0x21f8f2f: movzx  esi,al
    0x21f8f32: mov    rdi,r14
    0x21f8f35: call   1f25dd0 <GameCore::Definition::Feature::SetIsNaturalWonder(bool)@plt>
    0x21f8f3a: mov    rax,QWORD PTR [rbx]
    0x21f8f3d: mov    esi,0x17
    0x21f8f42: mov    rdi,rbx
    0x21f8f45: call   QWORD PTR [rax+0xf0]
    0x21f8f4b: movzx  esi,al
    0x21f8f4e: mov    rdi,r14
    0x21f8f51: call   1e041f0 <GameCore::Definition::Feature::SetIsNoAdjacentFeatures(bool)@plt>
    0x21f8f56: mov    rax,QWORD PTR [rbx]
    0x21f8f59: mov    esi,0x18
    0x21f8f5e: mov    rdi,rbx
    0x21f8f61: call   QWORD PTR [rax+0xf0]
    0x21f8f67: movzx  esi,al
    0x21f8f6a: mov    rdi,r14
    0x21f8f6d: call   1e001d0 <GameCore::Definition::Feature::SetIsNoCoast(bool)@plt>
    0x21f8f72: mov    rax,QWORD PTR [rbx]
    0x21f8f75: mov    esi,0x19
    0x21f8f7a: mov    rdi,rbx
    0x21f8f7d: call   QWORD PTR [rax+0xf0]
    0x21f8f83: movzx  esi,al
    0x21f8f86: mov    rdi,r14
    0x21f8f89: call   1fa3000 <GameCore::Definition::Feature::SetIsNoResource(bool)@plt>
    0x21f8f8e: mov    rax,QWORD PTR [rbx]
    0x21f8f91: mov    esi,0x1a
    0x21f8f96: mov    rdi,rbx
    0x21f8f99: call   QWORD PTR [rax+0xf0]
    0x21f8f9f: movzx  esi,al
    0x21f8fa2: mov    rdi,r14
    0x21f8fa5: call   1f31030 <GameCore::Definition::Feature::SetIsNoRiver(bool)@plt>
    0x21f8faa: mov    rax,QWORD PTR [rbx]
    0x21f8fad: mov    esi,0x1b
    0x21f8fb2: mov    rdi,rbx
    0x21f8fb5: call   QWORD PTR [rax+0xf0]
    0x21f8fbb: movzx  esi,al
    0x21f8fbe: mov    rdi,r14
    0x21f8fc1: call   1f6ff80 <GameCore::Definition::Feature::SetIsNotCliff(bool)@plt>
    0x21f8fc6: mov    rax,QWORD PTR [rbx]
    0x21f8fc9: mov    esi,0x1c
    0x21f8fce: mov    rdi,rbx
    0x21f8fd1: call   QWORD PTR [rax+0xf0]
    0x21f8fd7: movzx  esi,al
    0x21f8fda: mov    rdi,r14
    0x21f8fdd: call   1fae0a0 <GameCore::Definition::Feature::SetIsNotNearFeature(bool)@plt>
    0x21f8fe2: mov    rax,QWORD PTR [rbx]
    0x21f8fe5: mov    esi,0x1d
    0x21f8fea: mov    rdi,rbx
    0x21f8fed: call   QWORD PTR [rax+0xd0]
    0x21f8ff3: cmp    eax,0x5
    0x21f8ff6: jne    21f8fff
    0x21f8ff8: xor    esi,esi
    0x21f8ffa: mov    rdi,r14
    0x21f8ffd: jmp    21f9016
    0x21f8fff: mov    rax,QWORD PTR [rbx]
    0x21f9002: mov    esi,0x1d
    0x21f9007: mov    rdi,rbx
    0x21f900a: call   QWORD PTR [rax+0xe8]
    0x21f9010: mov    rdi,r14
    0x21f9013: mov    rsi,rax
    0x21f9016: call   1e35fa0 <GameCore::Definition::Feature::SetQuote(char const*)@plt>
    0x21f901b: mov    rax,QWORD PTR [rbx]
    0x21f901e: mov    esi,0x1e
    0x21f9023: mov    rdi,rbx
    0x21f9026: call   QWORD PTR [rax+0xd0]
    0x21f902c: cmp    eax,0x5
    0x21f902f: jne    21f9038
    0x21f9031: xor    esi,esi
    0x21f9033: mov    rdi,r14
    0x21f9036: jmp    21f904f
    0x21f9038: mov    rax,QWORD PTR [rbx]
    0x21f903b: mov    esi,0x1e
    0x21f9040: mov    rdi,rbx
    0x21f9043: call   QWORD PTR [rax+0xe8]
    0x21f9049: mov    rdi,r14
    0x21f904c: mov    rsi,rax
    0x21f904f: call   1f87130 <GameCore::Definition::Feature::SetQuoteAudio(char const*)@plt>
    0x21f9054: mov    rax,QWORD PTR [rbx]
    0x21f9057: mov    esi,0x1f
    0x21f905c: mov    rdi,rbx
    0x21f905f: call   QWORD PTR [rax+0xf0]
    0x21f9065: movzx  esi,al
    0x21f9068: mov    rdi,r14
    0x21f906b: call   1e26f40 <GameCore::Definition::Feature::SetIsRemovable(bool)@plt>
    0x21f9070: mov    rax,QWORD PTR [rbx]
    0x21f9073: mov    esi,0x20
    0x21f9078: mov    rdi,rbx
    0x21f907b: call   QWORD PTR [rax+0xd0]
    0x21f9081: cmp    eax,0x5
    0x21f9084: jne    21f908d
    0x21f9086: xor    esi,esi
    0x21f9088: mov    rdi,r14
    0x21f908b: jmp    21f90a4
    0x21f908d: mov    rax,QWORD PTR [rbx]
    0x21f9090: mov    esi,0x20
    0x21f9095: mov    rdi,rbx
    0x21f9098: call   QWORD PTR [rax+0xe8]
    0x21f909e: mov    rdi,r14
    0x21f90a1: mov    rsi,rax
    0x21f90a4: call   1f65e20 <GameCore::Definition::Feature::SetRemoveTech(char const*)@plt>
    0x21f90a9: mov    rax,QWORD PTR [rbx]
    0x21f90ac: mov    esi,0x21
    0x21f90b1: mov    rdi,rbx
    0x21f90b4: call   QWORD PTR [rax+0xf0]
    0x21f90ba: movzx  esi,al
    0x21f90bd: mov    rdi,r14
    0x21f90c0: call   1e977f0 <GameCore::Definition::Feature::SetIsRequiresRiver(bool)@plt>
    0x21f90c5: mov    rax,QWORD PTR [rbx]
    0x21f90c8: mov    esi,0x22
    0x21f90cd: mov    rdi,rbx
    0x21f90d0: call   QWORD PTR [rax+0xf0]
    0x21f90d6: movzx  esi,al
    0x21f90d9: mov    rdi,r14
    0x21f90dc: call   1f48e40 <GameCore::Definition::Feature::SetIsSettlement(bool)@plt>
    0x21f90e1: mov    rax,QWORD PTR [rbx]
    0x21f90e4: mov    esi,0x23
    0x21f90e9: mov    rdi,rbx
    0x21f90ec: call   QWORD PTR [rax+0xf8]
    0x21f90f2: mov    rdi,r14
    0x21f90f5: mov    esi,eax
    0x21f90f7: call   1eb1a50 <GameCore::Definition::Feature::SetSightThroughModifier(int)@plt>
    0x21f90fc: mov    rax,QWORD PTR [rbx]
    0x21f90ff: mov    esi,0x24
    0x21f9104: mov    rdi,rbx
    0x21f9107: call   QWORD PTR [rax+0xf8]
    0x21f910d: mov    rdi,r14
    0x21f9110: mov    esi,eax
    0x21f9112: call   1e57720 <GameCore::Definition::Feature::SetTiles(int)@plt>
    0x21f9117: mov    rax,r14
    0x21f911a: add    rsp,0x8
    0x21f911e: pop    rbx
    0x21f911f: pop    r14
    0x21f9121: ret
    0x21f9122: mov    rbx,rax
    0x21f9125: mov    rdi,r14
    0x21f9128: call   1e79f60 <operator delete(void*)@plt>
    0x21f912d: mov    rdi,rbx
    0x21f9130: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8c40);
}

// Linux XP2 RVA 0x21f9140
const char* FeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Features";
}

// Linux XP2 RVA 0x21f9150
const char* FeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AddCivic, AddsFreshWater, Adjacent, AntiquityPriority, Appeal, Coast, CustomPlacement,"
           " DangerValue, DefenseModifier, Description, DoubleAdjacentTerrainYield, FeatureType, "
           "FollowRulesInWB, Forest, Impassable, Lake, MaxDistanceLand, MinDistanceLand, MinDistanceNW, "
           "MovementChange, Name, NaturalWonder, NoAdjacentFeatures, NoCoast, NoResource, NoRiver, NotCliff, "
           "NotNearFeature, Quote, QuoteAudio, Removable, RemoveTech, RequiresRiver, Settlement, "
           "SightThroughModifier, Tiles FROM Features ORDER BY rowid";
}

} // namespace GameCore::Definition
