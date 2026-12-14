#include "GameCore/Definition/BuildingCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21ecd30
GameCore::Definition::Building * BuildingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ecd30: push   r15
    0x21ecd32: push   r14
    0x21ecd34: push   rbx
    0x21ecd35: sub    rsp,0x10
    0x21ecd39: mov    rbx,rdi
    0x21ecd3c: mov    edi,0x328
    0x21ecd41: call   1e72570 <operator new(unsigned long)@plt>
    0x21ecd46: mov    r14,rax
    0x21ecd49: xor    esi,esi
    0x21ecd4b: mov    edx,0x328
    0x21ecd50: mov    rdi,r14
    0x21ecd53: call   1f59c70 <memset@plt>
    0x21ecd58: mov    rdi,r14
    0x21ecd5b: call   1eac2f0 <GameCore::Definition::Building::Building()@plt>
    0x21ecd60: mov    rax,QWORD PTR [rbx]
    0x21ecd63: xor    esi,esi
    0x21ecd65: mov    rdi,rbx
    0x21ecd68: call   QWORD PTR [rax+0xf8]
    0x21ecd6e: mov    rdi,r14
    0x21ecd71: mov    esi,eax
    0x21ecd73: call   1e43a00 <GameCore::Definition::Building::SetDatabaseRowId(int)@plt>
    0x21ecd78: mov    rax,QWORD PTR [rbx]
    0x21ecd7b: mov    esi,0x1
    0x21ecd80: mov    rdi,rbx
    0x21ecd83: call   QWORD PTR [rax+0xf0]
    0x21ecd89: movzx  esi,al
    0x21ecd8c: mov    rdi,r14
    0x21ecd8f: call   1f75040 <GameCore::Definition::Building::SetIsAdjacentCapital(bool)@plt>
    0x21ecd94: mov    rax,QWORD PTR [rbx]
    0x21ecd97: mov    esi,0x2
    0x21ecd9c: mov    rdi,rbx
    0x21ecd9f: call   QWORD PTR [rax+0xd0]
    0x21ecda5: cmp    eax,0x5
    0x21ecda8: jne    21ecdb1
    0x21ecdaa: xor    esi,esi
    0x21ecdac: mov    rdi,r14
    0x21ecdaf: jmp    21ecdc8
    0x21ecdb1: mov    rax,QWORD PTR [rbx]
    0x21ecdb4: mov    esi,0x2
    0x21ecdb9: mov    rdi,rbx
    0x21ecdbc: call   QWORD PTR [rax+0xe8]
    0x21ecdc2: mov    rdi,r14
    0x21ecdc5: mov    rsi,rax
    0x21ecdc8: call   1f811a0 <GameCore::Definition::Building::SetAdjacentDistrict(char const*)@plt>
    0x21ecdcd: mov    rax,QWORD PTR [rbx]
    0x21ecdd0: mov    esi,0x3
    0x21ecdd5: mov    rdi,rbx
    0x21ecdd8: call   QWORD PTR [rax+0xd0]
    0x21ecdde: cmp    eax,0x5
    0x21ecde1: jne    21ecdea
    0x21ecde3: xor    esi,esi
    0x21ecde5: mov    rdi,r14
    0x21ecde8: jmp    21ece01
    0x21ecdea: mov    rax,QWORD PTR [rbx]
    0x21ecded: mov    esi,0x3
    0x21ecdf2: mov    rdi,rbx
    0x21ecdf5: call   QWORD PTR [rax+0xe8]
    0x21ecdfb: mov    rdi,r14
    0x21ecdfe: mov    rsi,rax
    0x21ece01: call   1e24a40 <GameCore::Definition::Building::SetAdjacentImprovement(char const*)@plt>
    0x21ece06: mov    rax,QWORD PTR [rbx]
    0x21ece09: mov    esi,0x4
    0x21ece0e: mov    rdi,rbx
    0x21ece11: call   QWORD PTR [rax+0xd0]
    0x21ece17: cmp    eax,0x5
    0x21ece1a: jne    21ece23
    0x21ece1c: xor    esi,esi
    0x21ece1e: mov    rdi,r14
    0x21ece21: jmp    21ece3a
    0x21ece23: mov    rax,QWORD PTR [rbx]
    0x21ece26: mov    esi,0x4
    0x21ece2b: mov    rdi,rbx
    0x21ece2e: call   QWORD PTR [rax+0xe8]
    0x21ece34: mov    rdi,r14
    0x21ece37: mov    rsi,rax
    0x21ece3a: call   1e21780 <GameCore::Definition::Building::SetAdjacentResource(char const*)@plt>
    0x21ece3f: mov    rax,QWORD PTR [rbx]
    0x21ece42: mov    esi,0x5
    0x21ece47: mov    rdi,rbx
    0x21ece4a: call   QWORD PTR [rax+0xf0]
    0x21ece50: movzx  esi,al
    0x21ece53: mov    rdi,r14
    0x21ece56: call   1ed0600 <GameCore::Definition::Building::SetIsAdjacentToMountain(bool)@plt>
    0x21ece5b: mov    rax,QWORD PTR [rbx]
    0x21ece5e: mov    esi,0x6
    0x21ece63: mov    rdi,rbx
    0x21ece66: call   QWORD PTR [rax+0xd0]
    0x21ece6c: cmp    eax,0x5
    0x21ece6f: jne    21ece78
    0x21ece71: xor    esi,esi
    0x21ece73: mov    rdi,r14
    0x21ece76: jmp    21ece8f
    0x21ece78: mov    rax,QWORD PTR [rbx]
    0x21ece7b: mov    esi,0x6
    0x21ece80: mov    rdi,rbx
    0x21ece83: call   QWORD PTR [rax+0xe8]
    0x21ece89: mov    rdi,r14
    0x21ece8c: mov    rsi,rax
    0x21ece8f: call   1e15480 <GameCore::Definition::Building::SetAdvisorType(char const*)@plt>
    0x21ece94: mov    rax,QWORD PTR [rbx]
    0x21ece97: mov    esi,0x7
    0x21ece9c: mov    rdi,rbx
    0x21ece9f: call   QWORD PTR [rax+0xf0]
    0x21ecea5: movzx  esi,al
    0x21ecea8: mov    rdi,r14
    0x21eceab: call   1f41170 <GameCore::Definition::Building::SetIsAllowsHolyCity(bool)@plt>
    0x21eceb0: mov    rax,QWORD PTR [rbx]
    0x21eceb3: mov    esi,0x8
    0x21eceb8: mov    rdi,rbx
    0x21ecebb: call   QWORD PTR [rax+0xe8]
    0x21ecec1: mov    rdi,r14
    0x21ecec4: mov    rsi,rax
    0x21ecec7: call   1e03940 <GameCore::Definition::Building::SetBuildingType(char const*)@plt>
    0x21ececc: mov    rax,QWORD PTR [rbx]
    0x21ececf: mov    esi,0x9
    0x21eced4: mov    rdi,rbx
    0x21eced7: call   QWORD PTR [rax+0xf0]
    0x21ecedd: movzx  esi,al
    0x21ecee0: mov    rdi,r14
    0x21ecee3: call   1f9f5a0 <GameCore::Definition::Building::SetIsCapital(bool)@plt>
    0x21ecee8: mov    rax,QWORD PTR [rbx]
    0x21eceeb: mov    esi,0xa
    0x21ecef0: mov    rdi,rbx
    0x21ecef3: call   QWORD PTR [rax+0xd0]
    0x21ecef9: cmp    eax,0x5
    0x21ecefc: jne    21ecf18
    0x21ecefe: mov    QWORD PTR [rsp],0x0
    0x21ecf06: lea    r15,[rsp+0x8]
    0x21ecf0b: mov    rsi,rsp
    0x21ecf0e: mov    rdi,r15
    0x21ecf11: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ecf16: jmp    21ecf3c
    0x21ecf18: mov    rax,QWORD PTR [rbx]
    0x21ecf1b: mov    esi,0xa
    0x21ecf20: mov    rdi,rbx
    0x21ecf23: call   QWORD PTR [rax+0xf8]
    0x21ecf29: mov    DWORD PTR [rsp],eax
    0x21ecf2c: lea    r15,[rsp+0x8]
    0x21ecf31: mov    rsi,rsp
    0x21ecf34: mov    rdi,r15
    0x21ecf37: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ecf3c: mov    rdi,r14
    0x21ecf3f: mov    rsi,r15
    0x21ecf42: call   1e915a0 <GameCore::Definition::Building::SetCitizenSlots(GameCore::Optional<int> const&)@plt>
    0x21ecf47: mov    rax,QWORD PTR [rbx]
    0x21ecf4a: mov    esi,0xb
    0x21ecf4f: mov    rdi,rbx
    0x21ecf52: call   QWORD PTR [rax+0xd0]
    0x21ecf58: cmp    eax,0x5
    0x21ecf5b: jne    21ecf64
    0x21ecf5d: xor    esi,esi
    0x21ecf5f: mov    rdi,r14
    0x21ecf62: jmp    21ecf7b
    0x21ecf64: mov    rax,QWORD PTR [rbx]
    0x21ecf67: mov    esi,0xb
    0x21ecf6c: mov    rdi,rbx
    0x21ecf6f: call   QWORD PTR [rax+0xe8]
    0x21ecf75: mov    rdi,r14
    0x21ecf78: mov    rsi,rax
    0x21ecf7b: call   1f8d5f0 <GameCore::Definition::Building::SetCityAdjacentTerrain(char const*)@plt>
    0x21ecf80: mov    rax,QWORD PTR [rbx]
    0x21ecf83: mov    esi,0xc
    0x21ecf88: mov    rdi,rbx
    0x21ecf8b: call   QWORD PTR [rax+0xd0]
    0x21ecf91: cmp    eax,0x5
    0x21ecf94: jne    21ecfb1
    0x21ecf96: mov    QWORD PTR [rsp+0x8],0x0
    0x21ecf9f: mov    r15,rsp
    0x21ecfa2: lea    rsi,[rsp+0x8]
    0x21ecfa7: mov    rdi,r15
    0x21ecfaa: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x21ecfaf: jmp    21ecfd5
    0x21ecfb1: mov    rax,QWORD PTR [rbx]
    0x21ecfb4: mov    esi,0xc
    0x21ecfb9: mov    rdi,rbx
    0x21ecfbc: call   QWORD PTR [rax+0xf0]
    0x21ecfc2: mov    BYTE PTR [rsp],al
    0x21ecfc5: lea    r15,[rsp+0x8]
    0x21ecfca: mov    rsi,rsp
    0x21ecfcd: mov    rdi,r15
    0x21ecfd0: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x21ecfd5: mov    rdi,r14
    0x21ecfd8: mov    rsi,r15
    0x21ecfdb: call   1ee9ff0 <GameCore::Definition::Building::SetIsCoast(GameCore::Optional<bool> const&)@plt>
    0x21ecfe0: mov    rax,QWORD PTR [rbx]
    0x21ecfe3: mov    esi,0xd
    0x21ecfe8: mov    rdi,rbx
    0x21ecfeb: call   QWORD PTR [rax+0xf8]
    0x21ecff1: mov    rdi,r14
    0x21ecff4: mov    esi,eax
    0x21ecff6: call   1ebece0 <GameCore::Definition::Building::SetCost(int)@plt>
    0x21ecffb: mov    rax,QWORD PTR [rbx]
    0x21ecffe: mov    esi,0xe
    0x21ed003: mov    rdi,rbx
    0x21ed006: call   QWORD PTR [rax+0xf8]
    0x21ed00c: mov    rdi,r14
    0x21ed00f: mov    esi,eax
    0x21ed011: call   1e0d120 <GameCore::Definition::Building::SetDefenseModifier(int)@plt>
    0x21ed016: mov    rax,QWORD PTR [rbx]
    0x21ed019: mov    esi,0xf
    0x21ed01e: mov    rdi,rbx
    0x21ed021: call   QWORD PTR [rax+0xd0]
    0x21ed027: cmp    eax,0x5
    0x21ed02a: jne    21ed033
    0x21ed02c: xor    esi,esi
    0x21ed02e: mov    rdi,r14
    0x21ed031: jmp    21ed04a
    0x21ed033: mov    rax,QWORD PTR [rbx]
    0x21ed036: mov    esi,0xf
    0x21ed03b: mov    rdi,rbx
    0x21ed03e: call   QWORD PTR [rax+0xe8]
    0x21ed044: mov    rdi,r14
    0x21ed047: mov    rsi,rax
    0x21ed04a: call   1e58690 <GameCore::Definition::Building::SetDescription(char const*)@plt>
    0x21ed04f: mov    rax,QWORD PTR [rbx]
    0x21ed052: mov    esi,0x10
    0x21ed057: mov    rdi,rbx
    0x21ed05a: call   QWORD PTR [rax+0xf0]
    0x21ed060: movzx  esi,al
    0x21ed063: mov    rdi,r14
    0x21ed066: call   1eb9c60 <GameCore::Definition::Building::SetIsEnabledByReligion(bool)@plt>
    0x21ed06b: mov    rax,QWORD PTR [rbx]
    0x21ed06e: mov    esi,0x11
    0x21ed073: mov    rdi,rbx
    0x21ed076: call   QWORD PTR [rax+0xf8]
    0x21ed07c: mov    rdi,r14
    0x21ed07f: mov    esi,eax
    0x21ed081: call   1f046c0 <GameCore::Definition::Building::SetEntertainment(int)@plt>
    0x21ed086: mov    rax,QWORD PTR [rbx]
    0x21ed089: mov    esi,0x12
    0x21ed08e: mov    rdi,rbx
    0x21ed091: call   QWORD PTR [rax+0xd0]
    0x21ed097: cmp    eax,0x5
    0x21ed09a: jne    21ed0a3
    0x21ed09c: xor    esi,esi
    0x21ed09e: mov    rdi,r14
    0x21ed0a1: jmp    21ed0ba
    0x21ed0a3: mov    rax,QWORD PTR [rbx]
    0x21ed0a6: mov    esi,0x12
    0x21ed0ab: mov    rdi,rbx
    0x21ed0ae: call   QWORD PTR [rax+0xe8]
    0x21ed0b4: mov    rdi,r14
    0x21ed0b7: mov    rsi,rax
    0x21ed0ba: call   1f5d050 <GameCore::Definition::Building::SetGovernmentTierRequirement(char const*)@plt>
    0x21ed0bf: mov    rax,QWORD PTR [rbx]
    0x21ed0c2: mov    esi,0x13
    0x21ed0c7: mov    rdi,rbx
    0x21ed0ca: call   QWORD PTR [rax+0xf8]
    0x21ed0d0: mov    rdi,r14
    0x21ed0d3: mov    esi,eax
    0x21ed0d5: call   1f12740 <GameCore::Definition::Building::SetGrantFortification(int)@plt>
    0x21ed0da: mov    rax,QWORD PTR [rbx]
    0x21ed0dd: mov    esi,0x14
    0x21ed0e2: mov    rdi,rbx
    0x21ed0e5: call   QWORD PTR [rax+0xf8]
    0x21ed0eb: mov    rdi,r14
    0x21ed0ee: mov    esi,eax
    0x21ed0f0: call   1f84440 <GameCore::Definition::Building::SetHousing(int)@plt>
    0x21ed0f5: mov    rax,QWORD PTR [rbx]
    0x21ed0f8: mov    esi,0x15
    0x21ed0fd: mov    rdi,rbx
    0x21ed100: call   QWORD PTR [rax+0xf0]
    0x21ed106: movzx  esi,al
    0x21ed109: mov    rdi,r14
    0x21ed10c: call   1eef390 <GameCore::Definition::Building::SetIsInternalOnly(bool)@plt>
    0x21ed111: mov    rax,QWORD PTR [rbx]
    0x21ed114: mov    esi,0x16
    0x21ed119: mov    rdi,rbx
    0x21ed11c: call   QWORD PTR [rax+0xf0]
    0x21ed122: movzx  esi,al
    0x21ed125: mov    rdi,r14
    0x21ed128: call   1e62190 <GameCore::Definition::Building::SetIsIsWonder(bool)@plt>
    0x21ed12d: mov    rax,QWORD PTR [rbx]
    0x21ed130: mov    esi,0x17
    0x21ed135: mov    rdi,rbx
    0x21ed138: call   QWORD PTR [rax+0xf8]
    0x21ed13e: mov    rdi,r14
    0x21ed141: mov    esi,eax
    0x21ed143: call   1e73a80 <GameCore::Definition::Building::SetMaintenance(int)@plt>
    0x21ed148: mov    rax,QWORD PTR [rbx]
    0x21ed14b: mov    esi,0x18
    0x21ed150: mov    rdi,rbx
    0x21ed153: call   QWORD PTR [rax+0xf8]
    0x21ed159: mov    rdi,r14
    0x21ed15c: mov    esi,eax
    0x21ed15e: call   1f26d20 <GameCore::Definition::Building::SetMaxPlayerInstances(int)@plt>
    0x21ed163: mov    rax,QWORD PTR [rbx]
    0x21ed166: mov    esi,0x19
    0x21ed16b: mov    rdi,rbx
    0x21ed16e: call   QWORD PTR [rax+0xf8]
    0x21ed174: mov    rdi,r14
    0x21ed177: mov    esi,eax
    0x21ed179: call   1eee8f0 <GameCore::Definition::Building::SetMaxWorldInstances(int)@plt>
    0x21ed17e: mov    rax,QWORD PTR [rbx]
    0x21ed181: mov    esi,0x1a
    0x21ed186: mov    rdi,rbx
    0x21ed189: call   QWORD PTR [rax+0xf0]
    0x21ed18f: movzx  esi,al
    0x21ed192: mov    rdi,r14
    0x21ed195: call   1eb8e40 <GameCore::Definition::Building::SetIsMustBeAdjacentLand(bool)@plt>
    0x21ed19a: mov    rax,QWORD PTR [rbx]
    0x21ed19d: mov    esi,0x1b
    0x21ed1a2: mov    rdi,rbx
    0x21ed1a5: call   QWORD PTR [rax+0xf0]
    0x21ed1ab: movzx  esi,al
    0x21ed1ae: mov    rdi,r14
    0x21ed1b1: call   1e62cd0 <GameCore::Definition::Building::SetIsMustBeLake(bool)@plt>
    0x21ed1b6: mov    rax,QWORD PTR [rbx]
    0x21ed1b9: mov    esi,0x1c
    0x21ed1be: mov    rdi,rbx
    0x21ed1c1: call   QWORD PTR [rax+0xf0]
    0x21ed1c7: movzx  esi,al
    0x21ed1ca: mov    rdi,r14
    0x21ed1cd: call   1ee3830 <GameCore::Definition::Building::SetIsMustNotBeLake(bool)@plt>
    0x21ed1d2: mov    rax,QWORD PTR [rbx]
    0x21ed1d5: mov    esi,0x1d
    0x21ed1da: mov    rdi,rbx
    0x21ed1dd: call   QWORD PTR [rax+0xf0]
    0x21ed1e3: movzx  esi,al
    0x21ed1e6: mov    rdi,r14
    0x21ed1e9: call   1efa740 <GameCore::Definition::Building::SetIsMustPurchase(bool)@plt>
    0x21ed1ee: mov    rax,QWORD PTR [rbx]
    0x21ed1f1: mov    esi,0x1e
    0x21ed1f6: mov    rdi,rbx
    0x21ed1f9: call   QWORD PTR [rax+0xe8]
    0x21ed1ff: mov    rdi,r14
    0x21ed202: mov    rsi,rax
    0x21ed205: call   1e48e20 <GameCore::Definition::Building::SetName(char const*)@plt>
    0x21ed20a: mov    rax,QWORD PTR [rbx]
    0x21ed20d: mov    esi,0x1f
    0x21ed212: mov    rdi,rbx
    0x21ed215: call   QWORD PTR [rax+0xe8]
    0x21ed21b: mov    rdi,r14
    0x21ed21e: mov    rsi,rax
    0x21ed221: call   1e3c7c0 <GameCore::Definition::Building::SetObsoleteEra(char const*)@plt>
    0x21ed226: mov    rax,QWORD PTR [rbx]
    0x21ed229: mov    esi,0x20
    0x21ed22e: mov    rdi,rbx
    0x21ed231: call   QWORD PTR [rax+0xd0]
    0x21ed237: cmp    eax,0x5
    0x21ed23a: jne    21ed256
    0x21ed23c: mov    QWORD PTR [rsp],0x0
    0x21ed244: lea    r15,[rsp+0x8]
    0x21ed249: mov    rsi,rsp
    0x21ed24c: mov    rdi,r15
    0x21ed24f: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ed254: jmp    21ed27a
    0x21ed256: mov    rax,QWORD PTR [rbx]
    0x21ed259: mov    esi,0x20
    0x21ed25e: mov    rdi,rbx
    0x21ed261: call   QWORD PTR [rax+0xf8]
    0x21ed267: mov    DWORD PTR [rsp],eax
    0x21ed26a: lea    r15,[rsp+0x8]
    0x21ed26f: mov    rsi,rsp
    0x21ed272: mov    rdi,r15
    0x21ed275: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ed27a: mov    rdi,r14
    0x21ed27d: mov    rsi,r15
    0x21ed280: call   1f8b610 <GameCore::Definition::Building::SetOuterDefenseHitPoints(GameCore::Optional<int> const&)@plt>
    0x21ed285: mov    rax,QWORD PTR [rbx]
    0x21ed288: mov    esi,0x21
    0x21ed28d: mov    rdi,rbx
    0x21ed290: call   QWORD PTR [rax+0xf8]
    0x21ed296: mov    rdi,r14
    0x21ed299: mov    esi,eax
    0x21ed29b: call   1ed3220 <GameCore::Definition::Building::SetOuterDefenseStrength(int)@plt>
    0x21ed2a0: mov    rax,QWORD PTR [rbx]
    0x21ed2a3: mov    esi,0x22
    0x21ed2a8: mov    rdi,rbx
    0x21ed2ab: call   QWORD PTR [rax+0xd0]
    0x21ed2b1: cmp    eax,0x5
    0x21ed2b4: jne    21ed2bd
    0x21ed2b6: xor    esi,esi
    0x21ed2b8: mov    rdi,r14
    0x21ed2bb: jmp    21ed2d4
    0x21ed2bd: mov    rax,QWORD PTR [rbx]
    0x21ed2c0: mov    esi,0x22
    0x21ed2c5: mov    rdi,rbx
    0x21ed2c8: call   QWORD PTR [rax+0xe8]
    0x21ed2ce: mov    rdi,r14
    0x21ed2d1: mov    rsi,rax
    0x21ed2d4: call   1e5f880 <GameCore::Definition::Building::SetPrereqCivic(char const*)@plt>
    0x21ed2d9: mov    rax,QWORD PTR [rbx]
    0x21ed2dc: mov    esi,0x23
    0x21ed2e1: mov    rdi,rbx
    0x21ed2e4: call   QWORD PTR [rax+0xd0]
    0x21ed2ea: cmp    eax,0x5
    0x21ed2ed: jne    21ed2f6
    0x21ed2ef: xor    esi,esi
    0x21ed2f1: mov    rdi,r14
    0x21ed2f4: jmp    21ed30d
    0x21ed2f6: mov    rax,QWORD PTR [rbx]
    0x21ed2f9: mov    esi,0x23
    0x21ed2fe: mov    rdi,rbx
    0x21ed301: call   QWORD PTR [rax+0xe8]
    0x21ed307: mov    rdi,r14
    0x21ed30a: mov    rsi,rax
    0x21ed30d: call   1e10d60 <GameCore::Definition::Building::SetPrereqDistrict(char const*)@plt>
    0x21ed312: mov    rax,QWORD PTR [rbx]
    0x21ed315: mov    esi,0x24
    0x21ed31a: mov    rdi,rbx
    0x21ed31d: call   QWORD PTR [rax+0xd0]
    0x21ed323: cmp    eax,0x5
    0x21ed326: jne    21ed32f
    0x21ed328: xor    esi,esi
    0x21ed32a: mov    rdi,r14
    0x21ed32d: jmp    21ed346
    0x21ed32f: mov    rax,QWORD PTR [rbx]
    0x21ed332: mov    esi,0x24
    0x21ed337: mov    rdi,rbx
    0x21ed33a: call   QWORD PTR [rax+0xe8]
    0x21ed340: mov    rdi,r14
    0x21ed343: mov    rsi,rax
    0x21ed346: call   1eef140 <GameCore::Definition::Building::SetPrereqTech(char const*)@plt>
    0x21ed34b: mov    rax,QWORD PTR [rbx]
    0x21ed34e: mov    esi,0x25
    0x21ed353: mov    rdi,rbx
    0x21ed356: call   QWORD PTR [rax+0xd0]
    0x21ed35c: cmp    eax,0x5
    0x21ed35f: jne    21ed368
    0x21ed361: xor    esi,esi
    0x21ed363: mov    rdi,r14
    0x21ed366: jmp    21ed37f
    0x21ed368: mov    rax,QWORD PTR [rbx]
    0x21ed36b: mov    esi,0x25
    0x21ed370: mov    rdi,rbx
    0x21ed373: call   QWORD PTR [rax+0xe8]
    0x21ed379: mov    rdi,r14
    0x21ed37c: mov    rsi,rax
    0x21ed37f: call   1e7c620 <GameCore::Definition::Building::SetPurchaseYield(char const*)@plt>
    0x21ed384: mov    rax,QWORD PTR [rbx]
    0x21ed387: mov    esi,0x26
    0x21ed38c: mov    rdi,rbx
    0x21ed38f: call   QWORD PTR [rax+0xd0]
    0x21ed395: cmp    eax,0x5
    0x21ed398: jne    21ed3a1
    0x21ed39a: xor    esi,esi
    0x21ed39c: mov    rdi,r14
    0x21ed39f: jmp    21ed3b8
    0x21ed3a1: mov    rax,QWORD PTR [rbx]
    0x21ed3a4: mov    esi,0x26
    0x21ed3a9: mov    rdi,rbx
    0x21ed3ac: call   QWORD PTR [rax+0xe8]
    0x21ed3b2: mov    rdi,r14
    0x21ed3b5: mov    rsi,rax
    0x21ed3b8: call   1e5d2e0 <GameCore::Definition::Building::SetQuote(char const*)@plt>
    0x21ed3bd: mov    rax,QWORD PTR [rbx]
    0x21ed3c0: mov    esi,0x27
    0x21ed3c5: mov    rdi,rbx
    0x21ed3c8: call   QWORD PTR [rax+0xd0]
    0x21ed3ce: cmp    eax,0x5
    0x21ed3d1: jne    21ed3da
    0x21ed3d3: xor    esi,esi
    0x21ed3d5: mov    rdi,r14
    0x21ed3d8: jmp    21ed3f1
    0x21ed3da: mov    rax,QWORD PTR [rbx]
    0x21ed3dd: mov    esi,0x27
    0x21ed3e2: mov    rdi,rbx
    0x21ed3e5: call   QWORD PTR [rax+0xe8]
    0x21ed3eb: mov    rdi,r14
    0x21ed3ee: mov    rsi,rax
    0x21ed3f1: call   1e25f70 <GameCore::Definition::Building::SetQuoteAudio(char const*)@plt>
    0x21ed3f6: mov    rax,QWORD PTR [rbx]
    0x21ed3f9: mov    esi,0x28
    0x21ed3fe: mov    rdi,rbx
    0x21ed401: call   QWORD PTR [rax+0xf8]
    0x21ed407: mov    rdi,r14
    0x21ed40a: mov    esi,eax
    0x21ed40c: call   1e58830 <GameCore::Definition::Building::SetRegionalRange(int)@plt>
    0x21ed411: mov    rax,QWORD PTR [rbx]
    0x21ed414: mov    esi,0x29
    0x21ed419: mov    rdi,rbx
    0x21ed41c: call   QWORD PTR [rax+0xf0]
    0x21ed422: movzx  esi,al
    0x21ed425: mov    rdi,r14
    0x21ed428: call   1ee7830 <GameCore::Definition::Building::SetIsRequiresAdjacentRiver(bool)@plt>
    0x21ed42d: mov    rax,QWORD PTR [rbx]
    0x21ed430: mov    esi,0x2a
    0x21ed435: mov    rdi,rbx
    0x21ed438: call   QWORD PTR [rax+0xf0]
    0x21ed43e: movzx  esi,al
    0x21ed441: mov    rdi,r14
    0x21ed444: call   1e96630 <GameCore::Definition::Building::SetIsRequiresPlacement(bool)@plt>
    0x21ed449: mov    rax,QWORD PTR [rbx]
    0x21ed44c: mov    esi,0x2b
    0x21ed451: mov    rdi,rbx
    0x21ed454: call   QWORD PTR [rax+0xf0]
    0x21ed45a: movzx  esi,al
    0x21ed45d: mov    rdi,r14
    0x21ed460: call   1f2b620 <GameCore::Definition::Building::SetIsRequiresReligion(bool)@plt>
    0x21ed465: mov    rax,QWORD PTR [rbx]
    0x21ed468: mov    esi,0x2c
    0x21ed46d: mov    rdi,rbx
    0x21ed470: call   QWORD PTR [rax+0xf0]
    0x21ed476: movzx  esi,al
    0x21ed479: mov    rdi,r14
    0x21ed47c: call   1f4ed80 <GameCore::Definition::Building::SetIsRequiresRiver(bool)@plt>
    0x21ed481: mov    rax,QWORD PTR [rbx]
    0x21ed484: mov    esi,0x2d
    0x21ed489: mov    rdi,rbx
    0x21ed48c: call   QWORD PTR [rax+0xd0]
    0x21ed492: cmp    eax,0x5
    0x21ed495: jne    21ed49e
    0x21ed497: xor    esi,esi
    0x21ed499: mov    rdi,r14
    0x21ed49c: jmp    21ed4b5
    0x21ed49e: mov    rax,QWORD PTR [rbx]
    0x21ed4a1: mov    esi,0x2d
    0x21ed4a6: mov    rdi,rbx
    0x21ed4a9: call   QWORD PTR [rax+0xe8]
    0x21ed4af: mov    rdi,r14
    0x21ed4b2: mov    rsi,rax
    0x21ed4b5: call   1f0d4c0 <GameCore::Definition::Building::SetTraitType(char const*)@plt>
    0x21ed4ba: mov    rax,QWORD PTR [rbx]
    0x21ed4bd: mov    esi,0x2e
    0x21ed4c2: mov    rdi,rbx
    0x21ed4c5: call   QWORD PTR [rax+0xd0]
    0x21ed4cb: cmp    eax,0x5
    0x21ed4ce: jne    21ed4eb
    0x21ed4d0: mov    QWORD PTR [rsp+0x8],0x0
    0x21ed4d9: mov    rbx,rsp
    0x21ed4dc: lea    rsi,[rsp+0x8]
    0x21ed4e1: mov    rdi,rbx
    0x21ed4e4: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x21ed4e9: jmp    21ed50f
    0x21ed4eb: mov    rax,QWORD PTR [rbx]
    0x21ed4ee: mov    esi,0x2e
    0x21ed4f3: mov    rdi,rbx
    0x21ed4f6: call   QWORD PTR [rax+0xf0]
    0x21ed4fc: mov    BYTE PTR [rsp],al
    0x21ed4ff: lea    rbx,[rsp+0x8]
    0x21ed504: mov    rsi,rsp
    0x21ed507: mov    rdi,rbx
    0x21ed50a: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x21ed50f: mov    rdi,r14
    0x21ed512: mov    rsi,rbx
    0x21ed515: call   1f61f20 <GameCore::Definition::Building::SetIsUnlocksGovernmentPolicy(GameCore::Optional<bool> const&)@plt>
    0x21ed51a: mov    rax,r14
    0x21ed51d: add    rsp,0x10
    0x21ed521: pop    rbx
    0x21ed522: pop    r14
    0x21ed524: pop    r15
    0x21ed526: ret
    0x21ed527: mov    rbx,rax
    0x21ed52a: mov    rdi,r14
    0x21ed52d: call   1e79f60 <operator delete(void*)@plt>
    0x21ed532: mov    rdi,rbx
    0x21ed535: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ecd30);
}

// Linux XP2 RVA 0x21ed540
const char* BuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Buildings";
}

// Linux XP2 RVA 0x21ed550
const char* BuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentCapital, AdjacentDistrict, AdjacentImprovement, AdjacentResource, "
           "AdjacentToMountain, AdvisorType, AllowsHolyCity, BuildingType, Capital, CitizenSlots, "
           "CityAdjacentTerrain, Coast, Cost, DefenseModifier, Description, EnabledByReligion, Entertainment, "
           "GovernmentTierRequirement, GrantFortification, Housing, InternalOnly, IsWonder, Maintenance, "
           "MaxPlayerInstances, MaxWorldInstances, MustBeAdjacentLand, MustBeLake, MustNotBeLake, MustPurchase, "
           "Name, ObsoleteEra, OuterDefenseHitPoints, OuterDefenseStrength, PrereqCivic, PrereqDistrict, "
           "PrereqTech, PurchaseYield, Quote, QuoteAudio, RegionalRange, RequiresAdjacentRiver, "
           "RequiresPlacement, RequiresReligion, RequiresRiver, TraitType, UnlocksGovernmentPolicy FROM "
           "Buildings ORDER BY rowid";
}

} // namespace GameCore::Definition
