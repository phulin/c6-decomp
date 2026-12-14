#include "GameCore/Definition/UnitCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221b780
GameCore::Definition::Unit * UnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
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
    xp2::unimplemented(0x221b780);
}

// Linux XP2 RVA 0x221c180
const char* UnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Units";
}

// Linux XP2 RVA 0x221c190
const char* UnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, AirSlots, AllowBarbarians, AntiAirCombat, BaseMoves, BaseSightRange, "
           "Bombard, BuildCharges, CanCapture, CanEarnExperience, CanRetreatWhenCaptured, CanTargetAir, "
           "CanTrain, Combat, Cost, CostProgressionModel, CostProgressionParam1, Description, DisasterCharges, "
           "Domain, EnabledByReligion, EvangelizeBelief, ExtractsArtifacts, Flavor, FormationClass, FoundCity, "
           "FoundReligion, IgnoreMoves, ImmediatelyName, InitialLevel, LaunchInquisition, LeaderType, "
           "Maintenance, MakeTradeRoute, MandatoryObsoleteCivic, MandatoryObsoleteTech, MustPurchase, Name, "
           "NumRandomChoices, ObsoleteCivic, ObsoleteTech, ParkCharges, PopulationCost, PrereqCivic, "
           "PrereqDistrict, PrereqPopulation, PrereqTech, PromotionClass, PseudoYieldType, PurchaseYield, Range,"
           " RangedCombat, ReligionEvictPercent, ReligiousHealCharges, ReligiousStrength, RequiresInquisition, "
           "SpreadCharges, Spy, Stackable, StrategicResource, TeamVisibility, TrackReligion, TraitType, "
           "UnitType, UseMaxMeleeTrainedStrength, WMDCapable, ZoneOfControl FROM Units ORDER BY rowid";
}

} // namespace GameCore::Definition
