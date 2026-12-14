#include "GameCore/Definition/RandomEventCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2208840
GameCore::Definition::RandomEvent * RandomEventCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2208840: push   r14
    0x2208842: push   rbx
    0x2208843: push   rax
    0x2208844: mov    rbx,rdi
    0x2208847: mov    edi,0x150
    0x220884c: call   1e72570 <operator new(unsigned long)@plt>
    0x2208851: mov    r14,rax
    0x2208854: xor    esi,esi
    0x2208856: mov    edx,0x150
    0x220885b: mov    rdi,r14
    0x220885e: call   1f59c70 <memset@plt>
    0x2208863: mov    rdi,r14
    0x2208866: call   1e14c00 <GameCore::Definition::RandomEvent::RandomEvent()@plt>
    0x220886b: mov    rax,QWORD PTR [rbx]
    0x220886e: xor    esi,esi
    0x2208870: mov    rdi,rbx
    0x2208873: call   QWORD PTR [rax+0xf8]
    0x2208879: mov    rdi,r14
    0x220887c: mov    esi,eax
    0x220887e: call   1e14900 <GameCore::Definition::RandomEvent::SetDatabaseRowId(int)@plt>
    0x2208883: mov    rax,QWORD PTR [rbx]
    0x2208886: mov    esi,0x1
    0x220888b: mov    rdi,rbx
    0x220888e: call   QWORD PTR [rax+0xf0]
    0x2208894: movzx  esi,al
    0x2208897: mov    rdi,r14
    0x220889a: call   1e6cf30 <GameCore::Definition::RandomEvent::SetIsAvoidTerritory(bool)@plt>
    0x220889f: mov    rax,QWORD PTR [rbx]
    0x22088a2: mov    esi,0x2
    0x22088a7: mov    rdi,rbx
    0x22088aa: call   QWORD PTR [rax+0xf8]
    0x22088b0: mov    rdi,r14
    0x22088b3: mov    esi,eax
    0x22088b5: call   1f32af0 <GameCore::Definition::RandomEvent::SetChanceIncreasePerDegree(int)@plt>
    0x22088ba: mov    rax,QWORD PTR [rbx]
    0x22088bd: mov    esi,0x3
    0x22088c2: mov    rdi,rbx
    0x22088c5: call   QWORD PTR [rax+0xf8]
    0x22088cb: mov    rdi,r14
    0x22088ce: mov    esi,eax
    0x22088d0: call   1e29790 <GameCore::Definition::RandomEvent::SetClimateChangePoints(int)@plt>
    0x22088d5: mov    rax,QWORD PTR [rbx]
    0x22088d8: mov    esi,0x4
    0x22088dd: mov    rdi,rbx
    0x22088e0: call   QWORD PTR [rax+0xe8]
    0x22088e6: mov    rdi,r14
    0x22088e9: mov    rsi,rax
    0x22088ec: call   1f667f0 <GameCore::Definition::RandomEvent::SetDescription(char const*)@plt>
    0x22088f1: mov    rax,QWORD PTR [rbx]
    0x22088f4: mov    esi,0x5
    0x22088f9: mov    rdi,rbx
    0x22088fc: call   QWORD PTR [rax+0xf8]
    0x2208902: mov    rdi,r14
    0x2208905: mov    esi,eax
    0x2208907: call   1eabbc0 <GameCore::Definition::RandomEvent::SetDuration(int)@plt>
    0x220890c: mov    rax,QWORD PTR [rbx]
    0x220890f: mov    esi,0x6
    0x2208914: mov    rdi,rbx
    0x2208917: call   QWORD PTR [rax+0xd0]
    0x220891d: cmp    eax,0x5
    0x2208920: jne    2208929
    0x2208922: xor    esi,esi
    0x2208924: mov    rdi,r14
    0x2208927: jmp    2208940
    0x2208929: mov    rax,QWORD PTR [rbx]
    0x220892c: mov    esi,0x6
    0x2208931: mov    rdi,rbx
    0x2208934: call   QWORD PTR [rax+0xe8]
    0x220893a: mov    rdi,r14
    0x220893d: mov    rsi,rax
    0x2208940: call   1f8ebe0 <GameCore::Definition::RandomEvent::SetEffectOperatorType(char const*)@plt>
    0x2208945: mov    rax,QWORD PTR [rbx]
    0x2208948: mov    esi,0x7
    0x220894d: mov    rdi,rbx
    0x2208950: call   QWORD PTR [rax+0xd0]
    0x2208956: cmp    eax,0x5
    0x2208959: jne    2208962
    0x220895b: xor    esi,esi
    0x220895d: mov    rdi,r14
    0x2208960: jmp    2208979
    0x2208962: mov    rax,QWORD PTR [rbx]
    0x2208965: mov    esi,0x7
    0x220896a: mov    rdi,rbx
    0x220896d: call   QWORD PTR [rax+0xe8]
    0x2208973: mov    rdi,r14
    0x2208976: mov    rsi,rax
    0x2208979: call   1e0a330 <GameCore::Definition::RandomEvent::SetEffectString(char const*)@plt>
    0x220897e: mov    rax,QWORD PTR [rbx]
    0x2208981: mov    esi,0x8
    0x2208986: mov    rdi,rbx
    0x2208989: call   QWORD PTR [rax+0xf8]
    0x220898f: mov    rdi,r14
    0x2208992: mov    esi,eax
    0x2208994: call   1f14540 <GameCore::Definition::RandomEvent::SetFertilityRemovalChance(int)@plt>
    0x2208999: mov    rax,QWORD PTR [rbx]
    0x220899c: mov    esi,0x9
    0x22089a1: mov    rdi,rbx
    0x22089a4: call   QWORD PTR [rax+0xf0]
    0x22089aa: movzx  esi,al
    0x22089ad: mov    rdi,r14
    0x22089b0: call   1f0d3e0 <GameCore::Definition::RandomEvent::SetIsGlobal(bool)@plt>
    0x22089b5: mov    rax,QWORD PTR [rbx]
    0x22089b8: mov    esi,0xa
    0x22089bd: mov    rdi,rbx
    0x22089c0: call   QWORD PTR [rax+0xf0]
    0x22089c6: movzx  esi,al
    0x22089c9: mov    rdi,r14
    0x22089cc: call   1e5e1b0 <GameCore::Definition::RandomEvent::SetIsHaltsFloodFertility(bool)@plt>
    0x22089d1: mov    rax,QWORD PTR [rbx]
    0x22089d4: mov    esi,0xb
    0x22089d9: mov    rdi,rbx
    0x22089dc: call   QWORD PTR [rax+0xf0]
    0x22089e2: movzx  esi,al
    0x22089e5: mov    rdi,r14
    0x22089e8: call   1e67aa0 <GameCore::Definition::RandomEvent::SetIsHaltsStormFertility(bool)@plt>
    0x22089ed: mov    rax,QWORD PTR [rbx]
    0x22089f0: mov    esi,0xc
    0x22089f5: mov    rdi,rbx
    0x22089f8: call   QWORD PTR [rax+0xf8]
    0x22089fe: mov    rdi,r14
    0x2208a01: mov    esi,eax
    0x2208a03: call   1fa1c80 <GameCore::Definition::RandomEvent::SetHexes(int)@plt>
    0x2208a08: mov    rax,QWORD PTR [rbx]
    0x2208a0b: mov    esi,0xd
    0x2208a10: mov    rdi,rbx
    0x2208a13: call   QWORD PTR [rax+0xf8]
    0x2208a19: mov    rdi,r14
    0x2208a1c: mov    esi,eax
    0x2208a1e: call   1ebffc0 <GameCore::Definition::RandomEvent::SetIceLoss(int)@plt>
    0x2208a23: mov    rax,QWORD PTR [rbx]
    0x2208a26: mov    esi,0xe
    0x2208a2b: mov    rdi,rbx
    0x2208a2e: call   QWORD PTR [rax+0xd0]
    0x2208a34: cmp    eax,0x5
    0x2208a37: jne    2208a40
    0x2208a39: xor    esi,esi
    0x2208a3b: mov    rdi,r14
    0x2208a3e: jmp    2208a57
    0x2208a40: mov    rax,QWORD PTR [rbx]
    0x2208a43: mov    esi,0xe
    0x2208a48: mov    rdi,rbx
    0x2208a4b: call   QWORD PTR [rax+0xe8]
    0x2208a51: mov    rdi,r14
    0x2208a54: mov    rsi,rax
    0x2208a57: call   1e39890 <GameCore::Definition::RandomEvent::SetIconLarge(char const*)@plt>
    0x2208a5c: mov    rax,QWORD PTR [rbx]
    0x2208a5f: mov    esi,0xf
    0x2208a64: mov    rdi,rbx
    0x2208a67: call   QWORD PTR [rax+0xd0]
    0x2208a6d: cmp    eax,0x5
    0x2208a70: jne    2208a79
    0x2208a72: xor    esi,esi
    0x2208a74: mov    rdi,r14
    0x2208a77: jmp    2208a90
    0x2208a79: mov    rax,QWORD PTR [rbx]
    0x2208a7c: mov    esi,0xf
    0x2208a81: mov    rdi,rbx
    0x2208a84: call   QWORD PTR [rax+0xe8]
    0x2208a8a: mov    rdi,r14
    0x2208a8d: mov    rsi,rax
    0x2208a90: call   1f2f0a0 <GameCore::Definition::RandomEvent::SetIconSmall(char const*)@plt>
    0x2208a95: mov    rax,QWORD PTR [rbx]
    0x2208a98: mov    esi,0x10
    0x2208a9d: mov    rdi,rbx
    0x2208aa0: call   QWORD PTR [rax+0xd0]
    0x2208aa6: cmp    eax,0x5
    0x2208aa9: jne    2208ab2
    0x2208aab: xor    esi,esi
    0x2208aad: mov    rdi,r14
    0x2208ab0: jmp    2208ac9
    0x2208ab2: mov    rax,QWORD PTR [rbx]
    0x2208ab5: mov    esi,0x10
    0x2208aba: mov    rdi,rbx
    0x2208abd: call   QWORD PTR [rax+0xe8]
    0x2208ac3: mov    rdi,r14
    0x2208ac6: mov    rsi,rax
    0x2208ac9: call   1e9a4b0 <GameCore::Definition::RandomEvent::SetLongDescription(char const*)@plt>
    0x2208ace: mov    rax,QWORD PTR [rbx]
    0x2208ad1: mov    esi,0x11
    0x2208ad6: mov    rdi,rbx
    0x2208ad9: call   QWORD PTR [rax+0xf8]
    0x2208adf: mov    rdi,r14
    0x2208ae2: mov    esi,eax
    0x2208ae4: call   1e3ae10 <GameCore::Definition::RandomEvent::SetMinTurnAtRisk(int)@plt>
    0x2208ae9: mov    rax,QWORD PTR [rbx]
    0x2208aec: mov    esi,0x12
    0x2208af1: mov    rdi,rbx
    0x2208af4: call   QWORD PTR [rax+0xf8]
    0x2208afa: mov    rdi,r14
    0x2208afd: mov    esi,eax
    0x2208aff: call   1e4f950 <GameCore::Definition::RandomEvent::SetMitigatedYieldReduction(int)@plt>
    0x2208b04: mov    rax,QWORD PTR [rbx]
    0x2208b07: mov    esi,0x13
    0x2208b0c: mov    rdi,rbx
    0x2208b0f: call   QWORD PTR [rax+0xf8]
    0x2208b15: mov    rdi,r14
    0x2208b18: mov    esi,eax
    0x2208b1a: call   1e209e0 <GameCore::Definition::RandomEvent::SetMovement(int)@plt>
    0x2208b1f: mov    rax,QWORD PTR [rbx]
    0x2208b22: mov    esi,0x14
    0x2208b27: mov    rdi,rbx
    0x2208b2a: call   QWORD PTR [rax+0xe8]
    0x2208b30: mov    rdi,r14
    0x2208b33: mov    rsi,rax
    0x2208b36: call   1fa15b0 <GameCore::Definition::RandomEvent::SetName(char const*)@plt>
    0x2208b3b: mov    rax,QWORD PTR [rbx]
    0x2208b3e: mov    esi,0x15
    0x2208b43: mov    rdi,rbx
    0x2208b46: call   QWORD PTR [rax+0xd0]
    0x2208b4c: cmp    eax,0x5
    0x2208b4f: jne    2208b58
    0x2208b51: xor    esi,esi
    0x2208b53: mov    rdi,r14
    0x2208b56: jmp    2208b6f
    0x2208b58: mov    rax,QWORD PTR [rbx]
    0x2208b5b: mov    esi,0x15
    0x2208b60: mov    rdi,rbx
    0x2208b63: call   QWORD PTR [rax+0xe8]
    0x2208b69: mov    rdi,r14
    0x2208b6c: mov    rsi,rax
    0x2208b6f: call   1f246c0 <GameCore::Definition::RandomEvent::SetNaturalWonder(char const*)@plt>
    0x2208b74: mov    rax,QWORD PTR [rbx]
    0x2208b77: mov    esi,0x16
    0x2208b7c: mov    rdi,rbx
    0x2208b7f: call   QWORD PTR [rax+0xe8]
    0x2208b85: mov    rdi,r14
    0x2208b88: mov    rsi,rax
    0x2208b8b: call   1ec8910 <GameCore::Definition::RandomEvent::SetRandomEventType(char const*)@plt>
    0x2208b90: mov    rax,QWORD PTR [rbx]
    0x2208b93: mov    esi,0x17
    0x2208b98: mov    rdi,rbx
    0x2208b9b: call   QWORD PTR [rax+0xf8]
    0x2208ba1: mov    rdi,r14
    0x2208ba4: mov    esi,eax
    0x2208ba6: call   1ef9810 <GameCore::Definition::RandomEvent::SetSeverity(int)@plt>
    0x2208bab: mov    rax,QWORD PTR [rbx]
    0x2208bae: mov    esi,0x18
    0x2208bb3: mov    rdi,rbx
    0x2208bb6: call   QWORD PTR [rax+0xf8]
    0x2208bbc: mov    rdi,r14
    0x2208bbf: mov    esi,eax
    0x2208bc1: call   1e66e50 <GameCore::Definition::RandomEvent::SetSpacing(int)@plt>
    0x2208bc6: mov    rax,QWORD PTR [rbx]
    0x2208bc9: mov    esi,0x19
    0x2208bce: mov    rdi,rbx
    0x2208bd1: call   QWORD PTR [rax+0xf0]
    0x2208bd7: movzx  esi,al
    0x2208bda: mov    rdi,r14
    0x2208bdd: call   1fb7d70 <GameCore::Definition::RandomEvent::SetIsTargetCities(bool)@plt>
    0x2208be2: mov    rax,QWORD PTR [rbx]
    0x2208be5: mov    esi,0x1a
    0x2208bea: mov    rdi,rbx
    0x2208bed: call   QWORD PTR [rax+0xf0]
    0x2208bf3: movzx  esi,al
    0x2208bf6: mov    rdi,r14
    0x2208bf9: call   1f37370 <GameCore::Definition::RandomEvent::SetIsUnitTriggered(bool)@plt>
    0x2208bfe: mov    rax,r14
    0x2208c01: add    rsp,0x8
    0x2208c05: pop    rbx
    0x2208c06: pop    r14
    0x2208c08: ret
    0x2208c09: mov    rbx,rax
    0x2208c0c: mov    rdi,r14
    0x2208c0f: call   1e79f60 <operator delete(void*)@plt>
    0x2208c14: mov    rdi,rbx
    0x2208c17: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2208840);
}

// Linux XP2 RVA 0x2208c20
const char* RandomEventCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvents";
}

// Linux XP2 RVA 0x2208c30
const char* RandomEventCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AvoidTerritory, ChanceIncreasePerDegree, ClimateChangePoints, Description, Duration, "
           "EffectOperatorType, EffectString, FertilityRemovalChance, Global, HaltsFloodFertility, "
           "HaltsStormFertility, Hexes, IceLoss, IconLarge, IconSmall, LongDescription, MinTurnAtRisk, "
           "MitigatedYieldReduction, Movement, Name, NaturalWonder, RandomEventType, Severity, Spacing, "
           "TargetCities, UnitTriggered FROM RandomEvents ORDER BY rowid";
}

} // namespace GameCore::Definition
