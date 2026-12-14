#include "GameCore/Definition/DiplomaticActionCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f2780
GameCore::Definition::DiplomaticAction * DiplomaticActionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f2780: push   r14
    0x21f2782: push   rbx
    0x21f2783: push   rax
    0x21f2784: mov    rbx,rdi
    0x21f2787: mov    edi,0x118
    0x21f278c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f2791: mov    r14,rax
    0x21f2794: xor    esi,esi
    0x21f2796: mov    edx,0x118
    0x21f279b: mov    rdi,r14
    0x21f279e: call   1f59c70 <memset@plt>
    0x21f27a3: mov    rdi,r14
    0x21f27a6: call   1f28170 <GameCore::Definition::DiplomaticAction::DiplomaticAction()@plt>
    0x21f27ab: mov    rax,QWORD PTR [rbx]
    0x21f27ae: xor    esi,esi
    0x21f27b0: mov    rdi,rbx
    0x21f27b3: call   QWORD PTR [rax+0xf8]
    0x21f27b9: mov    rdi,r14
    0x21f27bc: mov    esi,eax
    0x21f27be: call   1ebbca0 <GameCore::Definition::DiplomaticAction::SetDatabaseRowId(int)@plt>
    0x21f27c3: mov    rax,QWORD PTR [rbx]
    0x21f27c6: mov    esi,0x1
    0x21f27cb: mov    rdi,rbx
    0x21f27ce: call   QWORD PTR [rax+0xf0]
    0x21f27d4: movzx  esi,al
    0x21f27d7: mov    rdi,r14
    0x21f27da: call   1ea9680 <GameCore::Definition::DiplomaticAction::SetIsAgreement(bool)@plt>
    0x21f27df: mov    rax,QWORD PTR [rbx]
    0x21f27e2: mov    esi,0x2
    0x21f27e7: mov    rdi,rbx
    0x21f27ea: call   QWORD PTR [rax+0xf8]
    0x21f27f0: mov    rdi,r14
    0x21f27f3: mov    esi,eax
    0x21f27f5: call   1f351b0 <GameCore::Definition::DiplomaticAction::SetCaptureWarmongerPercent(int)@plt>
    0x21f27fa: mov    rax,QWORD PTR [rbx]
    0x21f27fd: mov    esi,0x3
    0x21f2802: mov    rdi,rbx
    0x21f2805: call   QWORD PTR [rax+0xd0]
    0x21f280b: cmp    eax,0x5
    0x21f280e: jne    21f2817
    0x21f2810: xor    esi,esi
    0x21f2812: mov    rdi,r14
    0x21f2815: jmp    21f282e
    0x21f2817: mov    rax,QWORD PTR [rbx]
    0x21f281a: mov    esi,0x3
    0x21f281f: mov    rdi,rbx
    0x21f2822: call   QWORD PTR [rax+0xe8]
    0x21f2828: mov    rdi,r14
    0x21f282b: mov    rsi,rax
    0x21f282e: call   1f23a60 <GameCore::Definition::DiplomaticAction::SetCivilopediaKey(char const*)@plt>
    0x21f2833: mov    rax,QWORD PTR [rbx]
    0x21f2836: mov    esi,0x4
    0x21f283b: mov    rdi,rbx
    0x21f283e: call   QWORD PTR [rax+0xf8]
    0x21f2844: mov    rdi,r14
    0x21f2847: mov    esi,eax
    0x21f2849: call   1e4d990 <GameCore::Definition::DiplomaticAction::SetCost(int)@plt>
    0x21f284e: mov    rax,QWORD PTR [rbx]
    0x21f2851: mov    esi,0x5
    0x21f2856: mov    rdi,rbx
    0x21f2859: call   QWORD PTR [rax+0xf8]
    0x21f285f: mov    rdi,r14
    0x21f2862: mov    esi,eax
    0x21f2864: call   1e904e0 <GameCore::Definition::DiplomaticAction::SetDenouncementTurnsRequired(int)@plt>
    0x21f2869: mov    rax,QWORD PTR [rbx]
    0x21f286c: mov    esi,0x6
    0x21f2871: mov    rdi,rbx
    0x21f2874: call   QWORD PTR [rax+0xd0]
    0x21f287a: cmp    eax,0x5
    0x21f287d: jne    21f2886
    0x21f287f: xor    esi,esi
    0x21f2881: mov    rdi,r14
    0x21f2884: jmp    21f289d
    0x21f2886: mov    rax,QWORD PTR [rbx]
    0x21f2889: mov    esi,0x6
    0x21f288e: mov    rdi,rbx
    0x21f2891: call   QWORD PTR [rax+0xe8]
    0x21f2897: mov    rdi,r14
    0x21f289a: mov    rsi,rax
    0x21f289d: call   1faf760 <GameCore::Definition::DiplomaticAction::SetDescription(char const*)@plt>
    0x21f28a2: mov    rax,QWORD PTR [rbx]
    0x21f28a5: mov    esi,0x7
    0x21f28aa: mov    rdi,rbx
    0x21f28ad: call   QWORD PTR [rax+0xe8]
    0x21f28b3: mov    rdi,r14
    0x21f28b6: mov    rsi,rax
    0x21f28b9: call   1efa2f0 <GameCore::Definition::DiplomaticAction::SetDiplomaticActionType(char const*)@plt>
    0x21f28be: mov    rax,QWORD PTR [rbx]
    0x21f28c1: mov    esi,0x8
    0x21f28c6: mov    rdi,rbx
    0x21f28c9: call   QWORD PTR [rax+0xf8]
    0x21f28cf: mov    rdi,r14
    0x21f28d2: mov    esi,eax
    0x21f28d4: call   1e87690 <GameCore::Definition::DiplomaticAction::SetDuration(int)@plt>
    0x21f28d9: mov    rax,QWORD PTR [rbx]
    0x21f28dc: mov    esi,0x9
    0x21f28e1: mov    rdi,rbx
    0x21f28e4: call   QWORD PTR [rax+0xd0]
    0x21f28ea: cmp    eax,0x5
    0x21f28ed: jne    21f28f6
    0x21f28ef: xor    esi,esi
    0x21f28f1: mov    rdi,r14
    0x21f28f4: jmp    21f290d
    0x21f28f6: mov    rax,QWORD PTR [rbx]
    0x21f28f9: mov    esi,0x9
    0x21f28fe: mov    rdi,rbx
    0x21f2901: call   QWORD PTR [rax+0xe8]
    0x21f2907: mov    rdi,r14
    0x21f290a: mov    rsi,rax
    0x21f290d: call   1e6bc00 <GameCore::Definition::DiplomaticAction::SetInitiatorObsoleteCivic(char const*)@plt>
    0x21f2912: mov    rax,QWORD PTR [rbx]
    0x21f2915: mov    esi,0xa
    0x21f291a: mov    rdi,rbx
    0x21f291d: call   QWORD PTR [rax+0xd0]
    0x21f2923: cmp    eax,0x5
    0x21f2926: jne    21f292f
    0x21f2928: xor    esi,esi
    0x21f292a: mov    rdi,r14
    0x21f292d: jmp    21f2946
    0x21f292f: mov    rax,QWORD PTR [rbx]
    0x21f2932: mov    esi,0xa
    0x21f2937: mov    rdi,rbx
    0x21f293a: call   QWORD PTR [rax+0xe8]
    0x21f2940: mov    rdi,r14
    0x21f2943: mov    rsi,rax
    0x21f2946: call   1fb26f0 <GameCore::Definition::DiplomaticAction::SetInitiatorPrereqCivic(char const*)@plt>
    0x21f294b: mov    rax,QWORD PTR [rbx]
    0x21f294e: mov    esi,0xb
    0x21f2953: mov    rdi,rbx
    0x21f2956: call   QWORD PTR [rax+0xd0]
    0x21f295c: cmp    eax,0x5
    0x21f295f: jne    21f2968
    0x21f2961: xor    esi,esi
    0x21f2963: mov    rdi,r14
    0x21f2966: jmp    21f297f
    0x21f2968: mov    rax,QWORD PTR [rbx]
    0x21f296b: mov    esi,0xb
    0x21f2970: mov    rdi,rbx
    0x21f2973: call   QWORD PTR [rax+0xe8]
    0x21f2979: mov    rdi,r14
    0x21f297c: mov    rsi,rax
    0x21f297f: call   1f4b260 <GameCore::Definition::DiplomaticAction::SetInitiatorPrereqTech(char const*)@plt>
    0x21f2984: mov    rax,QWORD PTR [rbx]
    0x21f2987: mov    esi,0xc
    0x21f298c: mov    rdi,rbx
    0x21f298f: call   QWORD PTR [rax+0xd0]
    0x21f2995: cmp    eax,0x5
    0x21f2998: jne    21f29a1
    0x21f299a: xor    esi,esi
    0x21f299c: mov    rdi,r14
    0x21f299f: jmp    21f29b8
    0x21f29a1: mov    rax,QWORD PTR [rbx]
    0x21f29a4: mov    esi,0xc
    0x21f29a9: mov    rdi,rbx
    0x21f29ac: call   QWORD PTR [rax+0xe8]
    0x21f29b2: mov    rdi,r14
    0x21f29b5: mov    rsi,rax
    0x21f29b8: call   1e2e600 <GameCore::Definition::DiplomaticAction::SetName(char const*)@plt>
    0x21f29bd: mov    rax,QWORD PTR [rbx]
    0x21f29c0: mov    esi,0xd
    0x21f29c5: mov    rdi,rbx
    0x21f29c8: call   QWORD PTR [rax+0xf0]
    0x21f29ce: movzx  esi,al
    0x21f29d1: mov    rdi,r14
    0x21f29d4: call   1f75df0 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentDefensivePact(bool)@plt>
    0x21f29d9: mov    rax,QWORD PTR [rbx]
    0x21f29dc: mov    esi,0xe
    0x21f29e1: mov    rdi,rbx
    0x21f29e4: call   QWORD PTR [rax+0xf0]
    0x21f29ea: movzx  esi,al
    0x21f29ed: mov    rdi,r14
    0x21f29f0: call   1eed150 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentDelegation(bool)@plt>
    0x21f29f5: mov    rax,QWORD PTR [rbx]
    0x21f29f8: mov    esi,0xf
    0x21f29fd: mov    rdi,rbx
    0x21f2a00: call   QWORD PTR [rax+0xf0]
    0x21f2a06: movzx  esi,al
    0x21f2a09: mov    rdi,r14
    0x21f2a0c: call   1eea930 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentDenunciation(bool)@plt>
    0x21f2a11: mov    rax,QWORD PTR [rbx]
    0x21f2a14: mov    esi,0x10
    0x21f2a19: mov    rdi,rbx
    0x21f2a1c: call   QWORD PTR [rax+0xf0]
    0x21f2a22: movzx  esi,al
    0x21f2a25: mov    rdi,r14
    0x21f2a28: call   1e00b40 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentDOF(bool)@plt>
    0x21f2a2d: mov    rax,QWORD PTR [rbx]
    0x21f2a30: mov    esi,0x11
    0x21f2a35: mov    rdi,rbx
    0x21f2a38: call   QWORD PTR [rax+0xf0]
    0x21f2a3e: movzx  esi,al
    0x21f2a41: mov    rdi,r14
    0x21f2a44: call   1fa46a0 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentEmbassy(bool)@plt>
    0x21f2a49: mov    rax,QWORD PTR [rbx]
    0x21f2a4c: mov    esi,0x12
    0x21f2a51: mov    rdi,rbx
    0x21f2a54: call   QWORD PTR [rax+0xf0]
    0x21f2a5a: movzx  esi,al
    0x21f2a5d: mov    rdi,r14
    0x21f2a60: call   1eaf990 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentOpenBorders(bool)@plt>
    0x21f2a65: mov    rax,QWORD PTR [rbx]
    0x21f2a68: mov    esi,0x13
    0x21f2a6d: mov    rdi,rbx
    0x21f2a70: call   QWORD PTR [rax+0xf0]
    0x21f2a76: movzx  esi,al
    0x21f2a79: mov    rdi,r14
    0x21f2a7c: call   1e99500 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentResearchAgreement(bool)@plt>
    0x21f2a81: mov    rax,QWORD PTR [rbx]
    0x21f2a84: mov    esi,0x14
    0x21f2a89: mov    rdi,rbx
    0x21f2a8c: call   QWORD PTR [rax+0xf8]
    0x21f2a92: mov    rdi,r14
    0x21f2a95: mov    esi,eax
    0x21f2a97: call   1ef9c80 <GameCore::Definition::DiplomaticAction::SetRazeWarmongerPercent(int)@plt>
    0x21f2a9c: mov    rax,QWORD PTR [rbx]
    0x21f2a9f: mov    esi,0x15
    0x21f2aa4: mov    rdi,rbx
    0x21f2aa7: call   QWORD PTR [rax+0xf0]
    0x21f2aad: movzx  esi,al
    0x21f2ab0: mov    rdi,r14
    0x21f2ab3: call   1e8bf90 <GameCore::Definition::DiplomaticAction::SetIsRequiresAdjacentEmpires(bool)@plt>
    0x21f2ab8: mov    rax,QWORD PTR [rbx]
    0x21f2abb: mov    esi,0x16
    0x21f2ac0: mov    rdi,rbx
    0x21f2ac3: call   QWORD PTR [rax+0xf0]
    0x21f2ac9: movzx  esi,al
    0x21f2acc: mov    rdi,r14
    0x21f2acf: call   1e92ce0 <GameCore::Definition::DiplomaticAction::SetIsRequiresAlliance(bool)@plt>
    0x21f2ad4: mov    rax,QWORD PTR [rbx]
    0x21f2ad7: mov    esi,0x17
    0x21f2adc: mov    rdi,rbx
    0x21f2adf: call   QWORD PTR [rax+0xf0]
    0x21f2ae5: movzx  esi,al
    0x21f2ae8: mov    rdi,r14
    0x21f2aeb: call   1f704a0 <GameCore::Definition::DiplomaticAction::SetIsRequiresArchaeologyIntrusion(bool)@plt>
    0x21f2af0: mov    rax,QWORD PTR [rbx]
    0x21f2af3: mov    esi,0x18
    0x21f2af8: mov    rdi,rbx
    0x21f2afb: call   QWORD PTR [rax+0xf0]
    0x21f2b01: movzx  esi,al
    0x21f2b04: mov    rdi,r14
    0x21f2b07: call   1e83d00 <GameCore::Definition::DiplomaticAction::SetIsRequiresCapitalPath(bool)@plt>
    0x21f2b0c: mov    rax,QWORD PTR [rbx]
    0x21f2b0f: mov    esi,0x19
    0x21f2b14: mov    rdi,rbx
    0x21f2b17: call   QWORD PTR [rax+0xf0]
    0x21f2b1d: movzx  esi,al
    0x21f2b20: mov    rdi,r14
    0x21f2b23: call   1f554c0 <GameCore::Definition::DiplomaticAction::SetIsRequiresConvertedCity(bool)@plt>
    0x21f2b28: mov    rax,QWORD PTR [rbx]
    0x21f2b2b: mov    esi,0x1a
    0x21f2b30: mov    rdi,rbx
    0x21f2b33: call   QWORD PTR [rax+0xf0]
    0x21f2b39: movzx  esi,al
    0x21f2b3c: mov    rdi,r14
    0x21f2b3f: call   1fa7010 <GameCore::Definition::DiplomaticAction::SetIsRequiresEspionageIntrusion(bool)@plt>
    0x21f2b44: mov    rax,QWORD PTR [rbx]
    0x21f2b47: mov    esi,0x1b
    0x21f2b4c: mov    rdi,rbx
    0x21f2b4f: call   QWORD PTR [rax+0xf8]
    0x21f2b55: mov    rdi,r14
    0x21f2b58: mov    esi,eax
    0x21f2b5a: call   1f9dfe0 <GameCore::Definition::DiplomaticAction::SetRequiresLeadXEras(int)@plt>
    0x21f2b5f: mov    rax,QWORD PTR [rbx]
    0x21f2b62: mov    esi,0x1c
    0x21f2b67: mov    rdi,rbx
    0x21f2b6a: call   QWORD PTR [rax+0xf0]
    0x21f2b70: movzx  esi,al
    0x21f2b73: mov    rdi,r14
    0x21f2b76: call   1f1eb40 <GameCore::Definition::DiplomaticAction::SetIsRequiresOccupiedCity(bool)@plt>
    0x21f2b7b: mov    rax,QWORD PTR [rbx]
    0x21f2b7e: mov    esi,0x1d
    0x21f2b83: mov    rdi,rbx
    0x21f2b86: call   QWORD PTR [rax+0xf0]
    0x21f2b8c: movzx  esi,al
    0x21f2b8f: mov    rdi,r14
    0x21f2b92: call   1f0c060 <GameCore::Definition::DiplomaticAction::SetIsRequiresOccupiedFriendlyCity(bool)@plt>
    0x21f2b97: mov    rax,QWORD PTR [rbx]
    0x21f2b9a: mov    esi,0x1e
    0x21f2b9f: mov    rdi,rbx
    0x21f2ba2: call   QWORD PTR [rax+0xf0]
    0x21f2ba8: movzx  esi,al
    0x21f2bab: mov    rdi,r14
    0x21f2bae: call   1eb9660 <GameCore::Definition::DiplomaticAction::SetIsRequiresTeamMembership(bool)@plt>
    0x21f2bb3: mov    rax,QWORD PTR [rbx]
    0x21f2bb6: mov    esi,0x1f
    0x21f2bbb: mov    rdi,rbx
    0x21f2bbe: call   QWORD PTR [rax+0xf0]
    0x21f2bc4: movzx  esi,al
    0x21f2bc7: mov    rdi,r14
    0x21f2bca: call   1e52080 <GameCore::Definition::DiplomaticAction::SetIsRequiresWarOnAlliedCityState(bool)@plt>
    0x21f2bcf: mov    rax,QWORD PTR [rbx]
    0x21f2bd2: mov    esi,0x20
    0x21f2bd7: mov    rdi,rbx
    0x21f2bda: call   QWORD PTR [rax+0xd0]
    0x21f2be0: cmp    eax,0x5
    0x21f2be3: jne    21f2bec
    0x21f2be5: xor    esi,esi
    0x21f2be7: mov    rdi,r14
    0x21f2bea: jmp    21f2c03
    0x21f2bec: mov    rax,QWORD PTR [rbx]
    0x21f2bef: mov    esi,0x20
    0x21f2bf4: mov    rdi,rbx
    0x21f2bf7: call   QWORD PTR [rax+0xe8]
    0x21f2bfd: mov    rdi,r14
    0x21f2c00: mov    rsi,rax
    0x21f2c03: call   1f34cb0 <GameCore::Definition::DiplomaticAction::SetTargetPrereqCivic(char const*)@plt>
    0x21f2c08: mov    rax,QWORD PTR [rbx]
    0x21f2c0b: mov    esi,0x21
    0x21f2c10: mov    rdi,rbx
    0x21f2c13: call   QWORD PTR [rax+0xd0]
    0x21f2c19: cmp    eax,0x5
    0x21f2c1c: jne    21f2c25
    0x21f2c1e: xor    esi,esi
    0x21f2c20: mov    rdi,r14
    0x21f2c23: jmp    21f2c3c
    0x21f2c25: mov    rax,QWORD PTR [rbx]
    0x21f2c28: mov    esi,0x21
    0x21f2c2d: mov    rdi,rbx
    0x21f2c30: call   QWORD PTR [rax+0xe8]
    0x21f2c36: mov    rdi,r14
    0x21f2c39: mov    rsi,rax
    0x21f2c3c: call   1f407b0 <GameCore::Definition::DiplomaticAction::SetTargetPrereqTech(char const*)@plt>
    0x21f2c41: mov    rax,QWORD PTR [rbx]
    0x21f2c44: mov    esi,0x22
    0x21f2c49: mov    rdi,rbx
    0x21f2c4c: call   QWORD PTR [rax+0xd0]
    0x21f2c52: cmp    eax,0x5
    0x21f2c55: jne    21f2c5e
    0x21f2c57: xor    esi,esi
    0x21f2c59: mov    rdi,r14
    0x21f2c5c: jmp    21f2c75
    0x21f2c5e: mov    rax,QWORD PTR [rbx]
    0x21f2c61: mov    esi,0x22
    0x21f2c66: mov    rdi,rbx
    0x21f2c69: call   QWORD PTR [rax+0xe8]
    0x21f2c6f: mov    rdi,r14
    0x21f2c72: mov    rsi,rax
    0x21f2c75: call   1e14990 <GameCore::Definition::DiplomaticAction::SetUIGroup(char const*)@plt>
    0x21f2c7a: mov    rax,QWORD PTR [rbx]
    0x21f2c7d: mov    esi,0x23
    0x21f2c82: mov    rdi,rbx
    0x21f2c85: call   QWORD PTR [rax+0xf8]
    0x21f2c8b: mov    rdi,r14
    0x21f2c8e: mov    esi,eax
    0x21f2c90: call   1f90450 <GameCore::Definition::DiplomaticAction::SetWarmongerPercent(int)@plt>
    0x21f2c95: mov    rax,r14
    0x21f2c98: add    rsp,0x8
    0x21f2c9c: pop    rbx
    0x21f2c9d: pop    r14
    0x21f2c9f: ret
    0x21f2ca0: mov    rbx,rax
    0x21f2ca3: mov    rdi,r14
    0x21f2ca6: call   1e79f60 <operator delete(void*)@plt>
    0x21f2cab: mov    rdi,rbx
    0x21f2cae: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f2780);
}

// Linux XP2 RVA 0x21f2cc0
const char* DiplomaticActionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticActions";
}

// Linux XP2 RVA 0x21f2cd0
const char* DiplomaticActionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Agreement, CaptureWarmongerPercent, CivilopediaKey, Cost, DenouncementTurnsRequired, "
           "Description, DiplomaticActionType, Duration, InitiatorObsoleteCivic, InitiatorPrereqCivic, "
           "InitiatorPrereqTech, Name, NoCurrentDefensivePact, NoCurrentDelegation, NoCurrentDenunciation, "
           "NoCurrentDOF, NoCurrentEmbassy, NoCurrentOpenBorders, NoCurrentResearchAgreement, "
           "RazeWarmongerPercent, RequiresAdjacentEmpires, RequiresAlliance, RequiresArchaeologyIntrusion, "
           "RequiresCapitalPath, RequiresConvertedCity, RequiresEspionageIntrusion, RequiresLeadXEras, "
           "RequiresOccupiedCity, RequiresOccupiedFriendlyCity, RequiresTeamMembership, "
           "RequiresWarOnAlliedCityState, TargetPrereqCivic, TargetPrereqTech, UIGroup, WarmongerPercent FROM "
           "DiplomaticActions ORDER BY rowid";
}

} // namespace GameCore::Definition
