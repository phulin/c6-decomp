#include "xp2/GameCore/Definition/CivilizationLevelCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eff50
GameCore::Definition::CivilizationLevel * CivilizationLevelCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eff50: push   r14
    0x21eff52: push   rbx
    0x21eff53: push   rax
    0x21eff54: mov    rbx,rdi
    0x21eff57: mov    edi,0x48
    0x21eff5c: call   1e72570 <operator new(unsigned long)@plt>
    0x21eff61: mov    r14,rax
    0x21eff64: xorps  xmm0,xmm0
    0x21eff67: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21eff6c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21eff71: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21eff76: movaps XMMWORD PTR [r14],xmm0
    0x21eff7a: mov    QWORD PTR [r14+0x40],0x0
    0x21eff82: mov    rdi,r14
    0x21eff85: call   1ee5ed0 <GameCore::Definition::CivilizationLevel::CivilizationLevel()@plt>
    0x21eff8a: mov    rax,QWORD PTR [rbx]
    0x21eff8d: xor    esi,esi
    0x21eff8f: mov    rdi,rbx
    0x21eff92: call   QWORD PTR [rax+0xf8]
    0x21eff98: mov    rdi,r14
    0x21eff9b: mov    esi,eax
    0x21eff9d: call   1e39420 <GameCore::Definition::CivilizationLevel::SetDatabaseRowId(int)@plt>
    0x21effa2: mov    rax,QWORD PTR [rbx]
    0x21effa5: mov    esi,0x1
    0x21effaa: mov    rdi,rbx
    0x21effad: call   QWORD PTR [rax+0xf0]
    0x21effb3: movzx  esi,al
    0x21effb6: mov    rdi,r14
    0x21effb9: call   1f40cb0 <GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithCulture(bool)@plt>
    0x21effbe: mov    rax,QWORD PTR [rbx]
    0x21effc1: mov    esi,0x2
    0x21effc6: mov    rdi,rbx
    0x21effc9: call   QWORD PTR [rax+0xf0]
    0x21effcf: movzx  esi,al
    0x21effd2: mov    rdi,r14
    0x21effd5: call   1fad100 <GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithGold(bool)@plt>
    0x21effda: mov    rax,QWORD PTR [rbx]
    0x21effdd: mov    esi,0x3
    0x21effe2: mov    rdi,rbx
    0x21effe5: call   QWORD PTR [rax+0xf0]
    0x21effeb: movzx  esi,al
    0x21effee: mov    rdi,r14
    0x21efff1: call   1ed19e0 <GameCore::Definition::CivilizationLevel::SetIsCanAnnexTilesWithReceivedInfluence(bool)@plt>
    0x21efff6: mov    rax,QWORD PTR [rbx]
    0x21efff9: mov    esi,0x4
    0x21efffe: mov    rdi,rbx
    0x21f0001: call   QWORD PTR [rax+0xf0]
    0x21f0007: movzx  esi,al
    0x21f000a: mov    rdi,r14
    0x21f000d: call   1ee0220 <GameCore::Definition::CivilizationLevel::SetIsCanBuildWonders(bool)@plt>
    0x21f0012: mov    rax,QWORD PTR [rbx]
    0x21f0015: mov    esi,0x5
    0x21f001a: mov    rdi,rbx
    0x21f001d: call   QWORD PTR [rax+0xf0]
    0x21f0023: movzx  esi,al
    0x21f0026: mov    rdi,r14
    0x21f0029: call   1e53c50 <GameCore::Definition::CivilizationLevel::SetIsCanEarnGreatPeople(bool)@plt>
    0x21f002e: mov    rax,QWORD PTR [rbx]
    0x21f0031: mov    esi,0x6
    0x21f0036: mov    rdi,rbx
    0x21f0039: call   QWORD PTR [rax+0xf0]
    0x21f003f: movzx  esi,al
    0x21f0042: mov    rdi,r14
    0x21f0045: call   1f6b520 <GameCore::Definition::CivilizationLevel::SetIsCanFoundCities(bool)@plt>
    0x21f004a: mov    rax,QWORD PTR [rbx]
    0x21f004d: mov    esi,0x7
    0x21f0052: mov    rdi,rbx
    0x21f0055: call   QWORD PTR [rax+0xf0]
    0x21f005b: movzx  esi,al
    0x21f005e: mov    rdi,r14
    0x21f0061: call   1e48600 <GameCore::Definition::CivilizationLevel::SetIsCanGiveInfluence(bool)@plt>
    0x21f0066: mov    rax,QWORD PTR [rbx]
    0x21f0069: mov    esi,0x8
    0x21f006e: mov    rdi,rbx
    0x21f0071: call   QWORD PTR [rax+0xf0]
    0x21f0077: movzx  esi,al
    0x21f007a: mov    rdi,r14
    0x21f007d: call   1e71390 <GameCore::Definition::CivilizationLevel::SetIsCanReceiveInfluence(bool)@plt>
    0x21f0082: mov    rax,QWORD PTR [rbx]
    0x21f0085: mov    esi,0x9
    0x21f008a: mov    rdi,rbx
    0x21f008d: call   QWORD PTR [rax+0xe8]
    0x21f0093: mov    rdi,r14
    0x21f0096: mov    rsi,rax
    0x21f0099: call   1e7eb10 <GameCore::Definition::CivilizationLevel::SetCivilizationLevelType(char const*)@plt>
    0x21f009e: mov    rax,QWORD PTR [rbx]
    0x21f00a1: mov    esi,0xa
    0x21f00a6: mov    rdi,rbx
    0x21f00a9: call   QWORD PTR [rax+0xf0]
    0x21f00af: movzx  esi,al
    0x21f00b2: mov    rdi,r14
    0x21f00b5: call   1f685c0 <GameCore::Definition::CivilizationLevel::SetIsIgnoresUnitStrategicResourceRequirements(bool)@plt>
    0x21f00ba: mov    rax,QWORD PTR [rbx]
    0x21f00bd: mov    esi,0xb
    0x21f00c2: mov    rdi,rbx
    0x21f00c5: call   QWORD PTR [rax+0xf8]
    0x21f00cb: mov    rdi,r14
    0x21f00ce: mov    esi,eax
    0x21f00d0: call   1e8d0c0 <GameCore::Definition::CivilizationLevel::SetStartingTilesForCity(int)@plt>
    0x21f00d5: mov    rax,r14
    0x21f00d8: add    rsp,0x8
    0x21f00dc: pop    rbx
    0x21f00dd: pop    r14
    0x21f00df: ret
    0x21f00e0: mov    rbx,rax
    0x21f00e3: mov    rdi,r14
    0x21f00e6: call   1e79f60 <operator delete(void*)@plt>
    0x21f00eb: mov    rdi,rbx
    0x21f00ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eff50);
}

// XP2 pending 0x21f0100
const char * CivilizationLevelCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f0100: lea    rax,[rip+0xc48168]        # 2e3826f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x264f>
    0x21f0107: ret
    */
    xp2::unimplemented(0x21f0100);
}

// XP2 pending 0x21f0110
const char * CivilizationLevelCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f0110: lea    rax,[rip+0xc48180]        # 2e38297 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2677>
    0x21f0117: ret
    */
    xp2::unimplemented(0x21f0110);
}

} // namespace xp2::GameCore::Definition
