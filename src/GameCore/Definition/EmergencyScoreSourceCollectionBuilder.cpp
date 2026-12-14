#include "GameCore/Definition/EmergencyScoreSourceCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f71c0
GameCore::Definition::EmergencyScoreSource * EmergencyScoreSourceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f71c0: push   r14
    0x21f71c2: push   rbx
    0x21f71c3: push   rax
    0x21f71c4: mov    rbx,rdi
    0x21f71c7: mov    edi,0xa8
    0x21f71cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f71d1: mov    r14,rax
    0x21f71d4: xorps  xmm0,xmm0
    0x21f71d7: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21f71df: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21f71e7: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f71ec: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f71f1: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f71f6: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f71fb: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f7200: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f7205: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f720a: movaps XMMWORD PTR [r14],xmm0
    0x21f720e: mov    QWORD PTR [r14+0xa0],0x0
    0x21f7219: mov    rdi,r14
    0x21f721c: call   1f944b0 <GameCore::Definition::EmergencyScoreSource::EmergencyScoreSource()@plt>
    0x21f7221: mov    rax,QWORD PTR [rbx]
    0x21f7224: xor    esi,esi
    0x21f7226: mov    rdi,rbx
    0x21f7229: call   QWORD PTR [rax+0xf8]
    0x21f722f: mov    rdi,r14
    0x21f7232: mov    esi,eax
    0x21f7234: call   1ef9c00 <GameCore::Definition::EmergencyScoreSource::SetDatabaseRowId(int)@plt>
    0x21f7239: mov    rax,QWORD PTR [rbx]
    0x21f723c: mov    esi,0x1
    0x21f7241: mov    rdi,rbx
    0x21f7244: call   QWORD PTR [rax+0xf0]
    0x21f724a: movzx  esi,al
    0x21f724d: mov    rdi,r14
    0x21f7250: call   1e879e0 <GameCore::Definition::EmergencyScoreSource::SetIsAttackedEnemyCity(bool)@plt>
    0x21f7255: mov    rax,QWORD PTR [rbx]
    0x21f7258: mov    esi,0x2
    0x21f725d: mov    rdi,rbx
    0x21f7260: call   QWORD PTR [rax+0xd0]
    0x21f7266: cmp    eax,0x5
    0x21f7269: jne    21f7272
    0x21f726b: xor    esi,esi
    0x21f726d: mov    rdi,r14
    0x21f7270: jmp    21f7289
    0x21f7272: mov    rax,QWORD PTR [rbx]
    0x21f7275: mov    esi,0x2
    0x21f727a: mov    rdi,rbx
    0x21f727d: call   QWORD PTR [rax+0xe8]
    0x21f7283: mov    rdi,r14
    0x21f7286: mov    rsi,rax
    0x21f7289: call   1e2d600 <GameCore::Definition::EmergencyScoreSource::SetDescription(char const*)@plt>
    0x21f728e: mov    rax,QWORD PTR [rbx]
    0x21f7291: mov    esi,0x3
    0x21f7296: mov    rdi,rbx
    0x21f7299: call   QWORD PTR [rax+0xe8]
    0x21f729f: mov    rdi,r14
    0x21f72a2: mov    rsi,rax
    0x21f72a5: call   1e15ae0 <GameCore::Definition::EmergencyScoreSource::SetEmergencyType(char const*)@plt>
    0x21f72aa: mov    rax,QWORD PTR [rbx]
    0x21f72ad: mov    esi,0x4
    0x21f72b2: mov    rdi,rbx
    0x21f72b5: call   QWORD PTR [rax+0xf0]
    0x21f72bb: movzx  esi,al
    0x21f72be: mov    rdi,r14
    0x21f72c1: call   1eea080 <GameCore::Definition::EmergencyScoreSource::SetIsFromAtWar(bool)@plt>
    0x21f72c6: mov    rax,QWORD PTR [rbx]
    0x21f72c9: mov    esi,0x5
    0x21f72ce: mov    rdi,rbx
    0x21f72d1: call   QWORD PTR [rax+0xf0]
    0x21f72d7: movzx  esi,al
    0x21f72da: mov    rdi,r14
    0x21f72dd: call   1ead8a0 <GameCore::Definition::EmergencyScoreSource::SetIsFromBadCO2Footprint(bool)@plt>
    0x21f72e2: mov    rax,QWORD PTR [rbx]
    0x21f72e5: mov    esi,0x6
    0x21f72ea: mov    rdi,rbx
    0x21f72ed: call   QWORD PTR [rax+0xd0]
    0x21f72f3: cmp    eax,0x5
    0x21f72f6: jne    21f72ff
    0x21f72f8: xor    esi,esi
    0x21f72fa: mov    rdi,r14
    0x21f72fd: jmp    21f7316
    0x21f72ff: mov    rax,QWORD PTR [rbx]
    0x21f7302: mov    esi,0x6
    0x21f7307: mov    rdi,rbx
    0x21f730a: call   QWORD PTR [rax+0xe8]
    0x21f7310: mov    rdi,r14
    0x21f7313: mov    rsi,rax
    0x21f7316: call   1e6f3a0 <GameCore::Definition::EmergencyScoreSource::SetFromBuilding(char const*)@plt>
    0x21f731b: mov    rax,QWORD PTR [rbx]
    0x21f731e: mov    esi,0x7
    0x21f7323: mov    rdi,rbx
    0x21f7326: call   QWORD PTR [rax+0xf0]
    0x21f732c: movzx  esi,al
    0x21f732f: mov    rdi,r14
    0x21f7332: call   1e55870 <GameCore::Definition::EmergencyScoreSource::SetIsFromCO2Footprint(bool)@plt>
    0x21f7337: mov    rax,QWORD PTR [rbx]
    0x21f733a: mov    esi,0x8
    0x21f733f: mov    rdi,rbx
    0x21f7342: call   QWORD PTR [rax+0xd0]
    0x21f7348: cmp    eax,0x5
    0x21f734b: jne    21f7354
    0x21f734d: xor    esi,esi
    0x21f734f: mov    rdi,r14
    0x21f7352: jmp    21f736b
    0x21f7354: mov    rax,QWORD PTR [rbx]
    0x21f7357: mov    esi,0x8
    0x21f735c: mov    rdi,rbx
    0x21f735f: call   QWORD PTR [rax+0xe8]
    0x21f7365: mov    rdi,r14
    0x21f7368: mov    rsi,rax
    0x21f736b: call   1f0c5c0 <GameCore::Definition::EmergencyScoreSource::SetFromDistrict(char const*)@plt>
    0x21f7370: mov    rax,QWORD PTR [rbx]
    0x21f7373: mov    esi,0x9
    0x21f7378: mov    rdi,rbx
    0x21f737b: call   QWORD PTR [rax+0xf0]
    0x21f7381: movzx  esi,al
    0x21f7384: mov    rdi,r14
    0x21f7387: call   1e5b270 <GameCore::Definition::EmergencyScoreSource::SetIsFromFavor(bool)@plt>
    0x21f738c: mov    rax,QWORD PTR [rbx]
    0x21f738f: mov    esi,0xa
    0x21f7394: mov    rdi,rbx
    0x21f7397: call   QWORD PTR [rax+0xf0]
    0x21f739d: movzx  esi,al
    0x21f73a0: mov    rdi,r14
    0x21f73a3: call   1e94420 <GameCore::Definition::EmergencyScoreSource::SetIsFromGold(bool)@plt>
    0x21f73a8: mov    rax,QWORD PTR [rbx]
    0x21f73ab: mov    esi,0xb
    0x21f73b0: mov    rdi,rbx
    0x21f73b3: call   QWORD PTR [rax+0xd0]
    0x21f73b9: cmp    eax,0x5
    0x21f73bc: jne    21f73c5
    0x21f73be: xor    esi,esi
    0x21f73c0: mov    rdi,r14
    0x21f73c3: jmp    21f73dc
    0x21f73c5: mov    rax,QWORD PTR [rbx]
    0x21f73c8: mov    esi,0xb
    0x21f73cd: mov    rdi,rbx
    0x21f73d0: call   QWORD PTR [rax+0xe8]
    0x21f73d6: mov    rdi,r14
    0x21f73d9: mov    rsi,rax
    0x21f73dc: call   1efdde0 <GameCore::Definition::EmergencyScoreSource::SetFromGreatPerson(char const*)@plt>
    0x21f73e1: mov    rax,QWORD PTR [rbx]
    0x21f73e4: mov    esi,0xc
    0x21f73e9: mov    rdi,rbx
    0x21f73ec: call   QWORD PTR [rax+0xd0]
    0x21f73f2: cmp    eax,0x5
    0x21f73f5: jne    21f73fe
    0x21f73f7: xor    esi,esi
    0x21f73f9: mov    rdi,r14
    0x21f73fc: jmp    21f7415
    0x21f73fe: mov    rax,QWORD PTR [rbx]
    0x21f7401: mov    esi,0xc
    0x21f7406: mov    rdi,rbx
    0x21f7409: call   QWORD PTR [rax+0xe8]
    0x21f740f: mov    rdi,r14
    0x21f7412: mov    rsi,rax
    0x21f7415: call   1f422d0 <GameCore::Definition::EmergencyScoreSource::SetFromProject(char const*)@plt>
    0x21f741a: mov    rax,QWORD PTR [rbx]
    0x21f741d: mov    esi,0xd
    0x21f7422: mov    rdi,rbx
    0x21f7425: call   QWORD PTR [rax+0xf0]
    0x21f742b: movzx  esi,al
    0x21f742e: mov    rdi,r14
    0x21f7431: call   1e62870 <GameCore::Definition::EmergencyScoreSource::SetIsFromSacrificedUnitStrength(bool)@plt>
    0x21f7436: mov    rax,QWORD PTR [rbx]
    0x21f7439: mov    esi,0xe
    0x21f743e: mov    rdi,rbx
    0x21f7441: call   QWORD PTR [rax+0xf0]
    0x21f7447: movzx  esi,al
    0x21f744a: mov    rdi,r14
    0x21f744d: call   1e13ca0 <GameCore::Definition::EmergencyScoreSource::SetIsKilledEnemyUnit(bool)@plt>
    0x21f7452: mov    rax,QWORD PTR [rbx]
    0x21f7455: mov    esi,0xf
    0x21f745a: mov    rdi,rbx
    0x21f745d: call   QWORD PTR [rax+0xf0]
    0x21f7463: movzx  esi,al
    0x21f7466: mov    rdi,r14
    0x21f7469: call   1e4db10 <GameCore::Definition::EmergencyScoreSource::SetIsMilitaryInEnemyTerritory(bool)@plt>
    0x21f746e: mov    rax,QWORD PTR [rbx]
    0x21f7471: mov    esi,0x10
    0x21f7476: mov    rdi,rbx
    0x21f7479: call   QWORD PTR [rax+0xf0]
    0x21f747f: movzx  esi,al
    0x21f7482: mov    rdi,r14
    0x21f7485: call   1e611c0 <GameCore::Definition::EmergencyScoreSource::SetIsReligionAttackedEnemy(bool)@plt>
    0x21f748a: mov    rax,QWORD PTR [rbx]
    0x21f748d: mov    esi,0x11
    0x21f7492: mov    rdi,rbx
    0x21f7495: call   QWORD PTR [rax+0xf0]
    0x21f749b: movzx  esi,al
    0x21f749e: mov    rdi,r14
    0x21f74a1: call   1e09e00 <GameCore::Definition::EmergencyScoreSource::SetIsReligiousInEnemyTerritory(bool)@plt>
    0x21f74a6: mov    rax,QWORD PTR [rbx]
    0x21f74a9: mov    esi,0x12
    0x21f74ae: mov    rdi,rbx
    0x21f74b1: call   QWORD PTR [rax+0xf0]
    0x21f74b7: movzx  esi,al
    0x21f74ba: mov    rdi,r14
    0x21f74bd: call   1ef0640 <GameCore::Definition::EmergencyScoreSource::SetIsReligiousUnitsInEnemyTerritory(bool)@plt>
    0x21f74c2: mov    rax,QWORD PTR [rbx]
    0x21f74c5: mov    esi,0x13
    0x21f74ca: mov    rdi,rbx
    0x21f74cd: call   QWORD PTR [rax+0xf8]
    0x21f74d3: mov    rdi,r14
    0x21f74d6: mov    esi,eax
    0x21f74d8: call   1ef8130 <GameCore::Definition::EmergencyScoreSource::SetScoreAmount(int)@plt>
    0x21f74dd: mov    rax,QWORD PTR [rbx]
    0x21f74e0: mov    esi,0x14
    0x21f74e5: mov    rdi,rbx
    0x21f74e8: call   QWORD PTR [rax+0xd0]
    0x21f74ee: cmp    eax,0x5
    0x21f74f1: jne    21f74fa
    0x21f74f3: xor    esi,esi
    0x21f74f5: mov    rdi,r14
    0x21f74f8: jmp    21f7511
    0x21f74fa: mov    rax,QWORD PTR [rbx]
    0x21f74fd: mov    esi,0x14
    0x21f7502: mov    rdi,rbx
    0x21f7505: call   QWORD PTR [rax+0xe8]
    0x21f750b: mov    rdi,r14
    0x21f750e: mov    rsi,rax
    0x21f7511: call   1f76ea0 <GameCore::Definition::EmergencyScoreSource::SetScoreSourceType(char const*)@plt>
    0x21f7516: mov    rax,QWORD PTR [rbx]
    0x21f7519: mov    esi,0x15
    0x21f751e: mov    rdi,rbx
    0x21f7521: call   QWORD PTR [rax+0xf0]
    0x21f7527: movzx  esi,al
    0x21f752a: mov    rdi,r14
    0x21f752d: call   1eec860 <GameCore::Definition::EmergencyScoreSource::SetIsSpreadReligion(bool)@plt>
    0x21f7532: mov    rax,r14
    0x21f7535: add    rsp,0x8
    0x21f7539: pop    rbx
    0x21f753a: pop    r14
    0x21f753c: ret
    0x21f753d: mov    rbx,rax
    0x21f7540: mov    rdi,r14
    0x21f7543: call   1e79f60 <operator delete(void*)@plt>
    0x21f7548: mov    rdi,rbx
    0x21f754b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f71c0);
}

// Linux XP2 RVA 0x21f7550
const char* EmergencyScoreSourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyScoreSources";
}

// Linux XP2 RVA 0x21f7560
const char* EmergencyScoreSourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackedEnemyCity, Description, EmergencyType, FromAtWar, FromBadCO2Footprint, "
           "FromBuilding, FromCO2Footprint, FromDistrict, FromFavor, FromGold, FromGreatPerson, FromProject, "
           "FromSacrificedUnitStrength, KilledEnemyUnit, MilitaryInEnemyTerritory, ReligionAttackedEnemy, "
           "ReligiousInEnemyTerritory, ReligiousUnitsInEnemyTerritory, ScoreAmount, ScoreSourceType, "
           "SpreadReligion FROM EmergencyScoreSources ORDER BY rowid";
}

} // namespace GameCore::Definition
