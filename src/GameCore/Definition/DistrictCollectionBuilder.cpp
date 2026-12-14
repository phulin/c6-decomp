#include "GameCore/Definition/DistrictCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f4bb0
GameCore::Definition::District * DistrictCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f4bb0: push   r15
    0x21f4bb2: push   r14
    0x21f4bb4: push   rbx
    0x21f4bb5: sub    rsp,0x10
    0x21f4bb9: mov    rbx,rdi
    0x21f4bbc: mov    edi,0x280
    0x21f4bc1: call   1e72570 <operator new(unsigned long)@plt>
    0x21f4bc6: mov    r14,rax
    0x21f4bc9: xor    esi,esi
    0x21f4bcb: mov    edx,0x280
    0x21f4bd0: mov    rdi,r14
    0x21f4bd3: call   1f59c70 <memset@plt>
    0x21f4bd8: mov    rdi,r14
    0x21f4bdb: call   1e5d980 <GameCore::Definition::District::District()@plt>
    0x21f4be0: mov    rax,QWORD PTR [rbx]
    0x21f4be3: xor    esi,esi
    0x21f4be5: mov    rdi,rbx
    0x21f4be8: call   QWORD PTR [rax+0xf8]
    0x21f4bee: mov    rdi,r14
    0x21f4bf1: mov    esi,eax
    0x21f4bf3: call   1e08620 <GameCore::Definition::District::SetDatabaseRowId(int)@plt>
    0x21f4bf8: mov    rax,QWORD PTR [rbx]
    0x21f4bfb: mov    esi,0x1
    0x21f4c00: mov    rdi,rbx
    0x21f4c03: call   QWORD PTR [rax+0xf0]
    0x21f4c09: movzx  esi,al
    0x21f4c0c: mov    rdi,r14
    0x21f4c0f: call   1e8a540 <GameCore::Definition::District::SetIsAdjacentToLand(bool)@plt>
    0x21f4c14: mov    rax,QWORD PTR [rbx]
    0x21f4c17: mov    esi,0x2
    0x21f4c1c: mov    rdi,rbx
    0x21f4c1f: call   QWORD PTR [rax+0xd0]
    0x21f4c25: cmp    eax,0x5
    0x21f4c28: jne    21f4c31
    0x21f4c2a: xor    esi,esi
    0x21f4c2c: mov    rdi,r14
    0x21f4c2f: jmp    21f4c48
    0x21f4c31: mov    rax,QWORD PTR [rbx]
    0x21f4c34: mov    esi,0x2
    0x21f4c39: mov    rdi,rbx
    0x21f4c3c: call   QWORD PTR [rax+0xe8]
    0x21f4c42: mov    rdi,r14
    0x21f4c45: mov    rsi,rax
    0x21f4c48: call   1e18c20 <GameCore::Definition::District::SetAdvisorType(char const*)@plt>
    0x21f4c4d: mov    rax,QWORD PTR [rbx]
    0x21f4c50: mov    esi,0x3
    0x21f4c55: mov    rdi,rbx
    0x21f4c58: call   QWORD PTR [rax+0xf8]
    0x21f4c5e: mov    rdi,r14
    0x21f4c61: mov    esi,eax
    0x21f4c63: call   1e25c60 <GameCore::Definition::District::SetAirSlots(int)@plt>
    0x21f4c68: mov    rax,QWORD PTR [rbx]
    0x21f4c6b: mov    esi,0x4
    0x21f4c70: mov    rdi,rbx
    0x21f4c73: call   QWORD PTR [rax+0xf0]
    0x21f4c79: movzx  esi,al
    0x21f4c7c: mov    rdi,r14
    0x21f4c7f: call   1f26fe0 <GameCore::Definition::District::SetIsAllowsHolyCity(bool)@plt>
    0x21f4c84: mov    rax,QWORD PTR [rbx]
    0x21f4c87: mov    esi,0x5
    0x21f4c8c: mov    rdi,rbx
    0x21f4c8f: call   QWORD PTR [rax+0xf8]
    0x21f4c95: mov    rdi,r14
    0x21f4c98: mov    esi,eax
    0x21f4c9a: call   1f8efe0 <GameCore::Definition::District::SetAppeal(int)@plt>
    0x21f4c9f: mov    rax,QWORD PTR [rbx]
    0x21f4ca2: mov    esi,0x6
    0x21f4ca7: mov    rdi,rbx
    0x21f4caa: call   QWORD PTR [rax+0xf0]
    0x21f4cb0: movzx  esi,al
    0x21f4cb3: mov    rdi,r14
    0x21f4cb6: call   1e04520 <GameCore::Definition::District::SetIsAqueduct(bool)@plt>
    0x21f4cbb: mov    rax,QWORD PTR [rbx]
    0x21f4cbe: mov    esi,0x7
    0x21f4cc3: mov    rdi,rbx
    0x21f4cc6: call   QWORD PTR [rax+0xf0]
    0x21f4ccc: movzx  esi,al
    0x21f4ccf: mov    rdi,r14
    0x21f4cd2: call   1f70ba0 <GameCore::Definition::District::SetIsCanAttack(bool)@plt>
    0x21f4cd7: mov    rax,QWORD PTR [rbx]
    0x21f4cda: mov    esi,0x8
    0x21f4cdf: mov    rdi,rbx
    0x21f4ce2: call   QWORD PTR [rax+0xf0]
    0x21f4ce8: movzx  esi,al
    0x21f4ceb: mov    rdi,r14
    0x21f4cee: call   1f01ca0 <GameCore::Definition::District::SetIsCaptureRemovesBuildings(bool)@plt>
    0x21f4cf3: mov    rax,QWORD PTR [rbx]
    0x21f4cf6: mov    esi,0x9
    0x21f4cfb: mov    rdi,rbx
    0x21f4cfe: call   QWORD PTR [rax+0xf0]
    0x21f4d04: movzx  esi,al
    0x21f4d07: mov    rdi,r14
    0x21f4d0a: call   1e61250 <GameCore::Definition::District::SetIsCaptureRemovesCityDefenses(bool)@plt>
    0x21f4d0f: mov    rax,QWORD PTR [rbx]
    0x21f4d12: mov    esi,0xa
    0x21f4d17: mov    rdi,rbx
    0x21f4d1a: call   QWORD PTR [rax+0xf0]
    0x21f4d20: movzx  esi,al
    0x21f4d23: mov    rdi,r14
    0x21f4d26: call   1eaa2c0 <GameCore::Definition::District::SetIsCaptureRemovesDistrict(bool)@plt>
    0x21f4d2b: mov    rax,QWORD PTR [rbx]
    0x21f4d2e: mov    esi,0xb
    0x21f4d33: mov    rdi,rbx
    0x21f4d36: call   QWORD PTR [rax+0xd0]
    0x21f4d3c: cmp    eax,0x5
    0x21f4d3f: jne    21f4d5b
    0x21f4d41: mov    QWORD PTR [rsp],0x0
    0x21f4d49: lea    r15,[rsp+0x8]
    0x21f4d4e: mov    rsi,rsp
    0x21f4d51: mov    rdi,r15
    0x21f4d54: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f4d59: jmp    21f4d7f
    0x21f4d5b: mov    rax,QWORD PTR [rbx]
    0x21f4d5e: mov    esi,0xb
    0x21f4d63: mov    rdi,rbx
    0x21f4d66: call   QWORD PTR [rax+0xf8]
    0x21f4d6c: mov    DWORD PTR [rsp],eax
    0x21f4d6f: lea    r15,[rsp+0x8]
    0x21f4d74: mov    rsi,rsp
    0x21f4d77: mov    rdi,r15
    0x21f4d7a: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f4d7f: mov    rdi,r14
    0x21f4d82: mov    rsi,r15
    0x21f4d85: call   1e7e7e0 <GameCore::Definition::District::SetCitizenSlots(GameCore::Optional<int> const&)@plt>
    0x21f4d8a: mov    rax,QWORD PTR [rbx]
    0x21f4d8d: mov    esi,0xc
    0x21f4d92: mov    rdi,rbx
    0x21f4d95: call   QWORD PTR [rax+0xf0]
    0x21f4d9b: movzx  esi,al
    0x21f4d9e: mov    rdi,r14
    0x21f4da1: call   1fb7250 <GameCore::Definition::District::SetIsCityCenter(bool)@plt>
    0x21f4da6: mov    rax,QWORD PTR [rbx]
    0x21f4da9: mov    esi,0xd
    0x21f4dae: mov    rdi,rbx
    0x21f4db1: call   QWORD PTR [rax+0xf8]
    0x21f4db7: mov    rdi,r14
    0x21f4dba: mov    esi,eax
    0x21f4dbc: call   1ecc5f0 <GameCore::Definition::District::SetCityStrengthModifier(int)@plt>
    0x21f4dc1: mov    rax,QWORD PTR [rbx]
    0x21f4dc4: mov    esi,0xe
    0x21f4dc9: mov    rdi,rbx
    0x21f4dcc: call   QWORD PTR [rax+0xf0]
    0x21f4dd2: movzx  esi,al
    0x21f4dd5: mov    rdi,r14
    0x21f4dd8: call   1f3d370 <GameCore::Definition::District::SetIsCoast(bool)@plt>
    0x21f4ddd: mov    rax,QWORD PTR [rbx]
    0x21f4de0: mov    esi,0xf
    0x21f4de5: mov    rdi,rbx
    0x21f4de8: call   QWORD PTR [rax+0xf8]
    0x21f4dee: mov    rdi,r14
    0x21f4df1: mov    esi,eax
    0x21f4df3: call   1f6f980 <GameCore::Definition::District::SetCost(int)@plt>
    0x21f4df8: mov    rax,QWORD PTR [rbx]
    0x21f4dfb: mov    esi,0x10
    0x21f4e00: mov    rdi,rbx
    0x21f4e03: call   QWORD PTR [rax+0xe8]
    0x21f4e09: mov    rdi,r14
    0x21f4e0c: mov    rsi,rax
    0x21f4e0f: call   1e2bc90 <GameCore::Definition::District::SetCostProgressionModel(char const*)@plt>
    0x21f4e14: mov    rax,QWORD PTR [rbx]
    0x21f4e17: mov    esi,0x11
    0x21f4e1c: mov    rdi,rbx
    0x21f4e1f: call   QWORD PTR [rax+0xf8]
    0x21f4e25: mov    rdi,r14
    0x21f4e28: mov    esi,eax
    0x21f4e2a: call   1e27180 <GameCore::Definition::District::SetCostProgressionParam1(int)@plt>
    0x21f4e2f: mov    rax,QWORD PTR [rbx]
    0x21f4e32: mov    esi,0x12
    0x21f4e37: mov    rdi,rbx
    0x21f4e3a: call   QWORD PTR [rax+0xd0]
    0x21f4e40: cmp    eax,0x5
    0x21f4e43: jne    21f4e4c
    0x21f4e45: xor    esi,esi
    0x21f4e47: mov    rdi,r14
    0x21f4e4a: jmp    21f4e63
    0x21f4e4c: mov    rax,QWORD PTR [rbx]
    0x21f4e4f: mov    esi,0x12
    0x21f4e54: mov    rdi,rbx
    0x21f4e57: call   QWORD PTR [rax+0xe8]
    0x21f4e5d: mov    rdi,r14
    0x21f4e60: mov    rsi,rax
    0x21f4e63: call   1e07a10 <GameCore::Definition::District::SetDescription(char const*)@plt>
    0x21f4e68: mov    rax,QWORD PTR [rbx]
    0x21f4e6b: mov    esi,0x13
    0x21f4e70: mov    rdi,rbx
    0x21f4e73: call   QWORD PTR [rax+0xe8]
    0x21f4e79: mov    rdi,r14
    0x21f4e7c: mov    rsi,rax
    0x21f4e7f: call   1e6e1a0 <GameCore::Definition::District::SetDistrictType(char const*)@plt>
    0x21f4e84: mov    rax,QWORD PTR [rbx]
    0x21f4e87: mov    esi,0x14
    0x21f4e8c: mov    rdi,rbx
    0x21f4e8f: call   QWORD PTR [rax+0xf8]
    0x21f4e95: mov    rdi,r14
    0x21f4e98: mov    esi,eax
    0x21f4e9a: call   1eb81e0 <GameCore::Definition::District::SetEntertainment(int)@plt>
    0x21f4e9f: mov    rax,QWORD PTR [rbx]
    0x21f4ea2: mov    esi,0x15
    0x21f4ea7: mov    rdi,rbx
    0x21f4eaa: call   QWORD PTR [rax+0xf0]
    0x21f4eb0: movzx  esi,al
    0x21f4eb3: mov    rdi,r14
    0x21f4eb6: call   1f40350 <GameCore::Definition::District::SetIsFreeEmbark(bool)@plt>
    0x21f4ebb: mov    rax,QWORD PTR [rbx]
    0x21f4ebe: mov    esi,0x16
    0x21f4ec3: mov    rdi,rbx
    0x21f4ec6: call   QWORD PTR [rax+0xd0]
    0x21f4ecc: cmp    eax,0x5
    0x21f4ecf: jne    21f4eeb
    0x21f4ed1: mov    QWORD PTR [rsp],0x0
    0x21f4ed9: lea    r15,[rsp+0x8]
    0x21f4ede: mov    rsi,rsp
    0x21f4ee1: mov    rdi,r15
    0x21f4ee4: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f4ee9: jmp    21f4f0f
    0x21f4eeb: mov    rax,QWORD PTR [rbx]
    0x21f4eee: mov    esi,0x16
    0x21f4ef3: mov    rdi,rbx
    0x21f4ef6: call   QWORD PTR [rax+0xf8]
    0x21f4efc: mov    DWORD PTR [rsp],eax
    0x21f4eff: lea    r15,[rsp+0x8]
    0x21f4f04: mov    rsi,rsp
    0x21f4f07: mov    rdi,r15
    0x21f4f0a: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f4f0f: mov    rdi,r14
    0x21f4f12: mov    rsi,r15
    0x21f4f15: call   1e613f0 <GameCore::Definition::District::SetHitPoints(GameCore::Optional<int> const&)@plt>
    0x21f4f1a: mov    rax,QWORD PTR [rbx]
    0x21f4f1d: mov    esi,0x17
    0x21f4f22: mov    rdi,rbx
    0x21f4f25: call   QWORD PTR [rax+0xf8]
    0x21f4f2b: mov    rdi,r14
    0x21f4f2e: mov    esi,eax
    0x21f4f30: call   1eb1bd0 <GameCore::Definition::District::SetHousing(int)@plt>
    0x21f4f35: mov    rax,QWORD PTR [rbx]
    0x21f4f38: mov    esi,0x18
    0x21f4f3d: mov    rdi,rbx
    0x21f4f40: call   QWORD PTR [rax+0xf0]
    0x21f4f46: movzx  esi,al
    0x21f4f49: mov    rdi,r14
    0x21f4f4c: call   1f1eac0 <GameCore::Definition::District::SetIsInternalOnly(bool)@plt>
    0x21f4f51: mov    rax,QWORD PTR [rbx]
    0x21f4f54: mov    esi,0x19
    0x21f4f59: mov    rdi,rbx
    0x21f4f5c: call   QWORD PTR [rax+0xf8]
    0x21f4f62: mov    rdi,r14
    0x21f4f65: mov    esi,eax
    0x21f4f67: call   1fadfd0 <GameCore::Definition::District::SetMaintenance(int)@plt>
    0x21f4f6c: mov    rax,QWORD PTR [rbx]
    0x21f4f6f: mov    esi,0x1a
    0x21f4f74: mov    rdi,rbx
    0x21f4f77: call   QWORD PTR [rax+0x118]
    0x21f4f7d: mov    rdi,r14
    0x21f4f80: call   1e60480 <GameCore::Definition::District::SetMaxPerPlayer(float)@plt>
    0x21f4f85: mov    rax,QWORD PTR [rbx]
    0x21f4f88: mov    esi,0x1b
    0x21f4f8d: mov    rdi,rbx
    0x21f4f90: call   QWORD PTR [rax+0xe8]
    0x21f4f96: mov    rdi,r14
    0x21f4f99: mov    rsi,rax
    0x21f4f9c: call   1f68930 <GameCore::Definition::District::SetMilitaryDomain(char const*)@plt>
    0x21f4fa1: mov    rax,QWORD PTR [rbx]
    0x21f4fa4: mov    esi,0x1c
    0x21f4fa9: mov    rdi,rbx
    0x21f4fac: call   QWORD PTR [rax+0xe8]
    0x21f4fb2: mov    rdi,r14
    0x21f4fb5: mov    rsi,rax
    0x21f4fb8: call   1e977e0 <GameCore::Definition::District::SetName(char const*)@plt>
    0x21f4fbd: mov    rax,QWORD PTR [rbx]
    0x21f4fc0: mov    esi,0x1d
    0x21f4fc5: mov    rdi,rbx
    0x21f4fc8: call   QWORD PTR [rax+0xf0]
    0x21f4fce: movzx  esi,al
    0x21f4fd1: mov    rdi,r14
    0x21f4fd4: call   1f3bec0 <GameCore::Definition::District::SetIsNoAdjacentCity(bool)@plt>
    0x21f4fd9: mov    rax,QWORD PTR [rbx]
    0x21f4fdc: mov    esi,0x1e
    0x21f4fe1: mov    rdi,rbx
    0x21f4fe4: call   QWORD PTR [rax+0xf0]
    0x21f4fea: movzx  esi,al
    0x21f4fed: mov    rdi,r14
    0x21f4ff0: call   1ecd8a0 <GameCore::Definition::District::SetIsOnePerCity(bool)@plt>
    0x21f4ff5: mov    rax,QWORD PTR [rbx]
    0x21f4ff8: mov    esi,0x1f
    0x21f4ffd: mov    rdi,rbx
    0x21f5000: call   QWORD PTR [rax+0xf8]
    0x21f5006: mov    rdi,r14
    0x21f5009: mov    esi,eax
    0x21f500b: call   1ea35d0 <GameCore::Definition::District::SetPlunderAmount(int)@plt>
    0x21f5010: mov    rax,QWORD PTR [rbx]
    0x21f5013: mov    esi,0x20
    0x21f5018: mov    rdi,rbx
    0x21f501b: call   QWORD PTR [rax+0xe8]
    0x21f5021: mov    rdi,r14
    0x21f5024: mov    rsi,rax
    0x21f5027: call   1f96c10 <GameCore::Definition::District::SetPlunderType(char const*)@plt>
    0x21f502c: mov    rax,QWORD PTR [rbx]
    0x21f502f: mov    esi,0x21
    0x21f5034: mov    rdi,rbx
    0x21f5037: call   QWORD PTR [rax+0xd0]
    0x21f503d: cmp    eax,0x5
    0x21f5040: jne    21f5049
    0x21f5042: xor    esi,esi
    0x21f5044: mov    rdi,r14
    0x21f5047: jmp    21f5060
    0x21f5049: mov    rax,QWORD PTR [rbx]
    0x21f504c: mov    esi,0x21
    0x21f5051: mov    rdi,rbx
    0x21f5054: call   QWORD PTR [rax+0xe8]
    0x21f505a: mov    rdi,r14
    0x21f505d: mov    rsi,rax
    0x21f5060: call   1f76520 <GameCore::Definition::District::SetPrereqCivic(char const*)@plt>
    0x21f5065: mov    rax,QWORD PTR [rbx]
    0x21f5068: mov    esi,0x22
    0x21f506d: mov    rdi,rbx
    0x21f5070: call   QWORD PTR [rax+0xd0]
    0x21f5076: cmp    eax,0x5
    0x21f5079: jne    21f5082
    0x21f507b: xor    esi,esi
    0x21f507d: mov    rdi,r14
    0x21f5080: jmp    21f5099
    0x21f5082: mov    rax,QWORD PTR [rbx]
    0x21f5085: mov    esi,0x22
    0x21f508a: mov    rdi,rbx
    0x21f508d: call   QWORD PTR [rax+0xe8]
    0x21f5093: mov    rdi,r14
    0x21f5096: mov    rsi,rax
    0x21f5099: call   1ea7230 <GameCore::Definition::District::SetPrereqTech(char const*)@plt>
    0x21f509e: mov    rax,QWORD PTR [rbx]
    0x21f50a1: mov    esi,0x23
    0x21f50a6: mov    rdi,rbx
    0x21f50a9: call   QWORD PTR [rax+0xf0]
    0x21f50af: movzx  esi,al
    0x21f50b2: mov    rdi,r14
    0x21f50b5: call   1ec4720 <GameCore::Definition::District::SetIsRequiresPlacement(bool)@plt>
    0x21f50ba: mov    rax,QWORD PTR [rbx]
    0x21f50bd: mov    esi,0x24
    0x21f50c2: mov    rdi,rbx
    0x21f50c5: call   QWORD PTR [rax+0xf0]
    0x21f50cb: movzx  esi,al
    0x21f50ce: mov    rdi,r14
    0x21f50d1: call   1ea2c40 <GameCore::Definition::District::SetIsRequiresPopulation(bool)@plt>
    0x21f50d6: mov    rax,QWORD PTR [rbx]
    0x21f50d9: mov    esi,0x25
    0x21f50de: mov    rdi,rbx
    0x21f50e1: call   QWORD PTR [rax+0xf0]
    0x21f50e7: movzx  esi,al
    0x21f50ea: mov    rdi,r14
    0x21f50ed: call   1ee33b0 <GameCore::Definition::District::SetIsTradeEmbark(bool)@plt>
    0x21f50f2: mov    rax,QWORD PTR [rbx]
    0x21f50f5: mov    esi,0x26
    0x21f50fa: mov    rdi,rbx
    0x21f50fd: call   QWORD PTR [rax+0xd0]
    0x21f5103: cmp    eax,0x5
    0x21f5106: jne    21f510f
    0x21f5108: xor    esi,esi
    0x21f510a: mov    rdi,r14
    0x21f510d: jmp    21f5126
    0x21f510f: mov    rax,QWORD PTR [rbx]
    0x21f5112: mov    esi,0x26
    0x21f5117: mov    rdi,rbx
    0x21f511a: call   QWORD PTR [rax+0xe8]
    0x21f5120: mov    rdi,r14
    0x21f5123: mov    rsi,rax
    0x21f5126: call   1e72cd0 <GameCore::Definition::District::SetTraitType(char const*)@plt>
    0x21f512b: mov    rax,QWORD PTR [rbx]
    0x21f512e: mov    esi,0x27
    0x21f5133: mov    rdi,rbx
    0x21f5136: call   QWORD PTR [rax+0xf8]
    0x21f513c: mov    rdi,r14
    0x21f513f: mov    esi,eax
    0x21f5141: call   1ea4420 <GameCore::Definition::District::SetTravelTime(int)@plt>
    0x21f5146: mov    rax,QWORD PTR [rbx]
    0x21f5149: mov    esi,0x28
    0x21f514e: mov    rdi,rbx
    0x21f5151: call   QWORD PTR [rax+0xd0]
    0x21f5157: cmp    eax,0x5
    0x21f515a: jne    21f5177
    0x21f515c: mov    QWORD PTR [rsp+0x8],0x0
    0x21f5165: mov    rbx,rsp
    0x21f5168: lea    rsi,[rsp+0x8]
    0x21f516d: mov    rdi,rbx
    0x21f5170: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x21f5175: jmp    21f519b
    0x21f5177: mov    rax,QWORD PTR [rbx]
    0x21f517a: mov    esi,0x28
    0x21f517f: mov    rdi,rbx
    0x21f5182: call   QWORD PTR [rax+0xf0]
    0x21f5188: mov    BYTE PTR [rsp],al
    0x21f518b: lea    rbx,[rsp+0x8]
    0x21f5190: mov    rsi,rsp
    0x21f5193: mov    rdi,rbx
    0x21f5196: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x21f519b: mov    rdi,r14
    0x21f519e: mov    rsi,rbx
    0x21f51a1: call   1e9ade0 <GameCore::Definition::District::SetIsZOC(GameCore::Optional<bool> const&)@plt>
    0x21f51a6: mov    rax,r14
    0x21f51a9: add    rsp,0x10
    0x21f51ad: pop    rbx
    0x21f51ae: pop    r14
    0x21f51b0: pop    r15
    0x21f51b2: ret
    0x21f51b3: mov    rbx,rax
    0x21f51b6: mov    rdi,r14
    0x21f51b9: call   1e79f60 <operator delete(void*)@plt>
    0x21f51be: mov    rdi,rbx
    0x21f51c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f4bb0);
}

// Linux XP2 RVA 0x21f51d0
const char* DistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Districts";
}

// Linux XP2 RVA 0x21f51e0
const char* DistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentToLand, AdvisorType, AirSlots, AllowsHolyCity, Appeal, Aqueduct, CanAttack, "
           "CaptureRemovesBuildings, CaptureRemovesCityDefenses, CaptureRemovesDistrict, CitizenSlots, "
           "CityCenter, CityStrengthModifier, Coast, Cost, CostProgressionModel, CostProgressionParam1, "
           "Description, DistrictType, Entertainment, FreeEmbark, HitPoints, Housing, InternalOnly, Maintenance,"
           " MaxPerPlayer, MilitaryDomain, Name, NoAdjacentCity, OnePerCity, PlunderAmount, PlunderType, "
           "PrereqCivic, PrereqTech, RequiresPlacement, RequiresPopulation, TradeEmbark, TraitType, TravelTime, "
           "ZOC FROM Districts ORDER BY rowid";
}

} // namespace GameCore::Definition
