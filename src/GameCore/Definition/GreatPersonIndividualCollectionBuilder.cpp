#include "GameCore/Definition/GreatPersonIndividualCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fcc90
GameCore::Definition::GreatPersonIndividual * GreatPersonIndividualCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fcc90: push   r15
    0x21fcc92: push   r14
    0x21fcc94: push   rbx
    0x21fcc95: sub    rsp,0x10
    0x21fcc99: mov    rbx,rdi
    0x21fcc9c: mov    edi,0x1a8
    0x21fcca1: call   1e72570 <operator new(unsigned long)@plt>
    0x21fcca6: mov    r14,rax
    0x21fcca9: xor    esi,esi
    0x21fccab: mov    edx,0x1a8
    0x21fccb0: mov    rdi,r14
    0x21fccb3: call   1f59c70 <memset@plt>
    0x21fccb8: mov    rdi,r14
    0x21fccbb: call   1e93580 <GameCore::Definition::GreatPersonIndividual::GreatPersonIndividual()@plt>
    0x21fccc0: mov    rax,QWORD PTR [rbx]
    0x21fccc3: xor    esi,esi
    0x21fccc5: mov    rdi,rbx
    0x21fccc8: call   QWORD PTR [rax+0xf8]
    0x21fccce: mov    rdi,r14
    0x21fccd1: mov    esi,eax
    0x21fccd3: call   1ec21c0 <GameCore::Definition::GreatPersonIndividual::SetDatabaseRowId(int)@plt>
    0x21fccd8: mov    rax,QWORD PTR [rbx]
    0x21fccdb: mov    esi,0x1
    0x21fcce0: mov    rdi,rbx
    0x21fcce3: call   QWORD PTR [rax+0xf8]
    0x21fcce9: mov    rdi,r14
    0x21fccec: mov    esi,eax
    0x21fccee: call   1e510f0 <GameCore::Definition::GreatPersonIndividual::SetActionCharges(int)@plt>
    0x21fccf3: mov    rax,QWORD PTR [rbx]
    0x21fccf6: mov    esi,0x2
    0x21fccfb: mov    rdi,rbx
    0x21fccfe: call   QWORD PTR [rax+0xd0]
    0x21fcd04: cmp    eax,0x5
    0x21fcd07: jne    21fcd10
    0x21fcd09: xor    esi,esi
    0x21fcd0b: mov    rdi,r14
    0x21fcd0e: jmp    21fcd27
    0x21fcd10: mov    rax,QWORD PTR [rbx]
    0x21fcd13: mov    esi,0x2
    0x21fcd18: mov    rdi,rbx
    0x21fcd1b: call   QWORD PTR [rax+0xe8]
    0x21fcd21: mov    rdi,r14
    0x21fcd24: mov    rsi,rax
    0x21fcd27: call   1efd3e0 <GameCore::Definition::GreatPersonIndividual::SetActionEffectTextOverride(char const*)@plt>
    0x21fcd2c: mov    rax,QWORD PTR [rbx]
    0x21fcd2f: mov    esi,0x3
    0x21fcd34: mov    rdi,rbx
    0x21fcd37: call   QWORD PTR [rax+0xf0]
    0x21fcd3d: movzx  esi,al
    0x21fcd40: mov    rdi,r14
    0x21fcd43: call   1f94650 <GameCore::Definition::GreatPersonIndividual::SetIsActionEffectTileHighlighting(bool)@plt>
    0x21fcd48: mov    rax,QWORD PTR [rbx]
    0x21fcd4b: mov    esi,0x4
    0x21fcd50: mov    rdi,rbx
    0x21fcd53: call   QWORD PTR [rax+0xd0]
    0x21fcd59: cmp    eax,0x5
    0x21fcd5c: jne    21fcd65
    0x21fcd5e: xor    esi,esi
    0x21fcd60: mov    rdi,r14
    0x21fcd63: jmp    21fcd7c
    0x21fcd65: mov    rax,QWORD PTR [rbx]
    0x21fcd68: mov    esi,0x4
    0x21fcd6d: mov    rdi,rbx
    0x21fcd70: call   QWORD PTR [rax+0xe8]
    0x21fcd76: mov    rdi,r14
    0x21fcd79: mov    rsi,rax
    0x21fcd7c: call   1fb5690 <GameCore::Definition::GreatPersonIndividual::SetActionNameTextOverride(char const*)@plt>
    0x21fcd81: mov    rax,QWORD PTR [rbx]
    0x21fcd84: mov    esi,0x5
    0x21fcd89: mov    rdi,rbx
    0x21fcd8c: call   QWORD PTR [rax+0xf0]
    0x21fcd92: movzx  esi,al
    0x21fcd95: mov    rdi,r14
    0x21fcd98: call   1f74d60 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentBarbarianUnit(bool)@plt>
    0x21fcd9d: mov    rax,QWORD PTR [rbx]
    0x21fcda0: mov    esi,0x6
    0x21fcda5: mov    rdi,rbx
    0x21fcda8: call   QWORD PTR [rax+0xf0]
    0x21fcdae: movzx  esi,al
    0x21fcdb1: mov    rdi,r14
    0x21fcdb4: call   1f4b5c0 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentMountain(bool)@plt>
    0x21fcdb9: mov    rax,QWORD PTR [rbx]
    0x21fcdbc: mov    esi,0x7
    0x21fcdc1: mov    rdi,rbx
    0x21fcdc4: call   QWORD PTR [rax+0xf0]
    0x21fcdca: movzx  esi,al
    0x21fcdcd: mov    rdi,r14
    0x21fcdd0: call   1f01280 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentOwnedTile(bool)@plt>
    0x21fcdd5: mov    rax,QWORD PTR [rbx]
    0x21fcdd8: mov    esi,0x8
    0x21fcddd: mov    rdi,rbx
    0x21fcde0: call   QWORD PTR [rax+0xd0]
    0x21fcde6: cmp    eax,0x5
    0x21fcde9: jne    21fcdf2
    0x21fcdeb: xor    esi,esi
    0x21fcded: mov    rdi,r14
    0x21fcdf0: jmp    21fce09
    0x21fcdf2: mov    rax,QWORD PTR [rbx]
    0x21fcdf5: mov    esi,0x8
    0x21fcdfa: mov    rdi,rbx
    0x21fcdfd: call   QWORD PTR [rax+0xe8]
    0x21fce03: mov    rdi,r14
    0x21fce06: mov    rsi,rax
    0x21fce09: call   1e47660 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectType(char const*)@plt>
    0x21fce0e: mov    rax,QWORD PTR [rbx]
    0x21fce11: mov    esi,0x9
    0x21fce16: mov    rdi,rbx
    0x21fce19: call   QWORD PTR [rax+0xf0]
    0x21fce1f: movzx  esi,al
    0x21fce22: mov    rdi,r14
    0x21fce25: call   1f44fa0 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresCityStateTerritory(bool)@plt>
    0x21fce2a: mov    rax,QWORD PTR [rbx]
    0x21fce2d: mov    esi,0xa
    0x21fce32: mov    rdi,rbx
    0x21fce35: call   QWORD PTR [rax+0xd0]
    0x21fce3b: cmp    eax,0x5
    0x21fce3e: jne    21fce47
    0x21fce40: xor    esi,esi
    0x21fce42: mov    rdi,r14
    0x21fce45: jmp    21fce5e
    0x21fce47: mov    rax,QWORD PTR [rbx]
    0x21fce4a: mov    esi,0xa
    0x21fce4f: mov    rdi,rbx
    0x21fce52: call   QWORD PTR [rax+0xe8]
    0x21fce58: mov    rdi,r14
    0x21fce5b: mov    rsi,rax
    0x21fce5e: call   1e087d0 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresCompletedDistrictType(char const*)@plt>
    0x21fce63: mov    rax,QWORD PTR [rbx]
    0x21fce66: mov    esi,0xb
    0x21fce6b: mov    rdi,rbx
    0x21fce6e: call   QWORD PTR [rax+0xd0]
    0x21fce74: cmp    eax,0x5
    0x21fce77: jne    21fce93
    0x21fce79: mov    QWORD PTR [rsp],0x0
    0x21fce81: lea    r15,[rsp+0x8]
    0x21fce86: mov    rsi,rsp
    0x21fce89: mov    rdi,r15
    0x21fce8c: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fce91: jmp    21fceb7
    0x21fce93: mov    rax,QWORD PTR [rbx]
    0x21fce96: mov    esi,0xb
    0x21fce9b: mov    rdi,rbx
    0x21fce9e: call   QWORD PTR [rax+0xf8]
    0x21fcea4: mov    DWORD PTR [rsp],eax
    0x21fcea7: lea    r15,[rsp+0x8]
    0x21fceac: mov    rsi,rsp
    0x21fceaf: mov    rdi,r15
    0x21fceb2: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fceb7: mov    rdi,r14
    0x21fceba: mov    rsi,r15
    0x21fcebd: call   1e9ed80 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresEnemyMilitaryUnitWithinXTiles(GameCore::Optional<int> const&)@plt>
    0x21fcec2: mov    rax,QWORD PTR [rbx]
    0x21fcec5: mov    esi,0xc
    0x21fceca: mov    rdi,rbx
    0x21fcecd: call   QWORD PTR [rax+0xf0]
    0x21fced3: movzx  esi,al
    0x21fced6: mov    rdi,r14
    0x21fced9: call   1f929e0 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresEnemyTerritory(bool)@plt>
    0x21fcede: mov    rax,QWORD PTR [rbx]
    0x21fcee1: mov    esi,0xd
    0x21fcee6: mov    rdi,rbx
    0x21fcee9: call   QWORD PTR [rax+0xd0]
    0x21fceef: cmp    eax,0x5
    0x21fcef2: jne    21fcf0e
    0x21fcef4: mov    QWORD PTR [rsp],0x0
    0x21fcefc: lea    r15,[rsp+0x8]
    0x21fcf01: mov    rsi,rsp
    0x21fcf04: mov    rdi,r15
    0x21fcf07: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fcf0c: jmp    21fcf32
    0x21fcf0e: mov    rax,QWORD PTR [rbx]
    0x21fcf11: mov    esi,0xd
    0x21fcf16: mov    rdi,rbx
    0x21fcf19: call   QWORD PTR [rax+0xf8]
    0x21fcf1f: mov    DWORD PTR [rsp],eax
    0x21fcf22: lea    r15,[rsp+0x8]
    0x21fcf27: mov    rsi,rsp
    0x21fcf2a: mov    rdi,r15
    0x21fcf2d: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fcf32: mov    rdi,r14
    0x21fcf35: mov    rsi,r15
    0x21fcf38: call   1eeb920 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresGoldCost(GameCore::Optional<int> const&)@plt>
    0x21fcf3d: mov    rax,QWORD PTR [rbx]
    0x21fcf40: mov    esi,0xe
    0x21fcf45: mov    rdi,rbx
    0x21fcf48: call   QWORD PTR [rax+0xf0]
    0x21fcf4e: movzx  esi,al
    0x21fcf51: mov    rdi,r14
    0x21fcf54: call   1ecf220 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresIncompleteSpaceRaceProject(bool)@plt>
    0x21fcf59: mov    rax,QWORD PTR [rbx]
    0x21fcf5c: mov    esi,0xf
    0x21fcf61: mov    rdi,rbx
    0x21fcf64: call   QWORD PTR [rax+0xf0]
    0x21fcf6a: movzx  esi,al
    0x21fcf6d: mov    rdi,r14
    0x21fcf70: call   1e15a70 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresIncompleteWonder(bool)@plt>
    0x21fcf75: mov    rax,QWORD PTR [rbx]
    0x21fcf78: mov    esi,0x10
    0x21fcf7d: mov    rdi,rbx
    0x21fcf80: call   QWORD PTR [rax+0xd0]
    0x21fcf86: cmp    eax,0x5
    0x21fcf89: jne    21fcfa5
    0x21fcf8b: mov    QWORD PTR [rsp],0x0
    0x21fcf93: lea    r15,[rsp+0x8]
    0x21fcf98: mov    rsi,rsp
    0x21fcf9b: mov    rdi,r15
    0x21fcf9e: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fcfa3: jmp    21fcfc9
    0x21fcfa5: mov    rax,QWORD PTR [rbx]
    0x21fcfa8: mov    esi,0x10
    0x21fcfad: mov    rdi,rbx
    0x21fcfb0: call   QWORD PTR [rax+0xf8]
    0x21fcfb6: mov    DWORD PTR [rsp],eax
    0x21fcfb9: lea    r15,[rsp+0x8]
    0x21fcfbe: mov    rsi,rsp
    0x21fcfc1: mov    rdi,r15
    0x21fcfc4: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fcfc9: mov    rdi,r14
    0x21fcfcc: mov    rsi,r15
    0x21fcfcf: call   1e957c0 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresLandMilitaryUnitWithinXTiles(GameCore::Optional<int> const&)@plt>
    0x21fcfd4: mov    rax,QWORD PTR [rbx]
    0x21fcfd7: mov    esi,0x11
    0x21fcfdc: mov    rdi,rbx
    0x21fcfdf: call   QWORD PTR [rax+0xd0]
    0x21fcfe5: cmp    eax,0x5
    0x21fcfe8: jne    21fcff1
    0x21fcfea: xor    esi,esi
    0x21fcfec: mov    rdi,r14
    0x21fcfef: jmp    21fd008
    0x21fcff1: mov    rax,QWORD PTR [rbx]
    0x21fcff4: mov    esi,0x11
    0x21fcff9: mov    rdi,rbx
    0x21fcffc: call   QWORD PTR [rax+0xe8]
    0x21fd002: mov    rdi,r14
    0x21fd005: mov    rsi,rax
    0x21fd008: call   1faff60 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresMilitaryUnitDomain(char const*)@plt>
    0x21fd00d: mov    rax,QWORD PTR [rbx]
    0x21fd010: mov    esi,0x12
    0x21fd015: mov    rdi,rbx
    0x21fd018: call   QWORD PTR [rax+0xd0]
    0x21fd01e: cmp    eax,0x5
    0x21fd021: jne    21fd02a
    0x21fd023: xor    esi,esi
    0x21fd025: mov    rdi,r14
    0x21fd028: jmp    21fd041
    0x21fd02a: mov    rax,QWORD PTR [rbx]
    0x21fd02d: mov    esi,0x12
    0x21fd032: mov    rdi,rbx
    0x21fd035: call   QWORD PTR [rax+0xe8]
    0x21fd03b: mov    rdi,r14
    0x21fd03e: mov    rsi,rax
    0x21fd041: call   1fa10d0 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresMissingBuildingType(char const*)@plt>
    0x21fd046: mov    rax,QWORD PTR [rbx]
    0x21fd049: mov    esi,0x13
    0x21fd04e: mov    rdi,rbx
    0x21fd051: call   QWORD PTR [rax+0xd0]
    0x21fd057: cmp    eax,0x5
    0x21fd05a: jne    21fd063
    0x21fd05c: xor    esi,esi
    0x21fd05e: mov    rdi,r14
    0x21fd061: jmp    21fd07a
    0x21fd063: mov    rax,QWORD PTR [rbx]
    0x21fd066: mov    esi,0x13
    0x21fd06b: mov    rdi,rbx
    0x21fd06e: call   QWORD PTR [rax+0xe8]
    0x21fd074: mov    rdi,r14
    0x21fd077: mov    rsi,rax
    0x21fd07a: call   1fad3f0 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagA(char const*)@plt>
    0x21fd07f: mov    rax,QWORD PTR [rbx]
    0x21fd082: mov    esi,0x14
    0x21fd087: mov    rdi,rbx
    0x21fd08a: call   QWORD PTR [rax+0xd0]
    0x21fd090: cmp    eax,0x5
    0x21fd093: jne    21fd09c
    0x21fd095: xor    esi,esi
    0x21fd097: mov    rdi,r14
    0x21fd09a: jmp    21fd0b3
    0x21fd09c: mov    rax,QWORD PTR [rbx]
    0x21fd09f: mov    esi,0x14
    0x21fd0a4: mov    rdi,rbx
    0x21fd0a7: call   QWORD PTR [rax+0xe8]
    0x21fd0ad: mov    rdi,r14
    0x21fd0b0: mov    rsi,rax
    0x21fd0b3: call   1f64780 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagB(char const*)@plt>
    0x21fd0b8: mov    rax,QWORD PTR [rbx]
    0x21fd0bb: mov    esi,0x15
    0x21fd0c0: mov    rdi,rbx
    0x21fd0c3: call   QWORD PTR [rax+0xf0]
    0x21fd0c9: movzx  esi,al
    0x21fd0cc: mov    rdi,r14
    0x21fd0cf: call   1faf660 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresNoMilitaryUnit(bool)@plt>
    0x21fd0d4: mov    rax,QWORD PTR [rbx]
    0x21fd0d7: mov    esi,0x16
    0x21fd0dc: mov    rdi,rbx
    0x21fd0df: call   QWORD PTR [rax+0xf0]
    0x21fd0e5: movzx  esi,al
    0x21fd0e8: mov    rdi,r14
    0x21fd0eb: call   1e5b780 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresNonHostileTerritory(bool)@plt>
    0x21fd0f0: mov    rax,QWORD PTR [rbx]
    0x21fd0f3: mov    esi,0x17
    0x21fd0f8: mov    rdi,rbx
    0x21fd0fb: call   QWORD PTR [rax+0xd0]
    0x21fd101: cmp    eax,0x5
    0x21fd104: jne    21fd10d
    0x21fd106: xor    esi,esi
    0x21fd108: mov    rdi,r14
    0x21fd10b: jmp    21fd124
    0x21fd10d: mov    rax,QWORD PTR [rbx]
    0x21fd110: mov    esi,0x17
    0x21fd115: mov    rdi,rbx
    0x21fd118: call   QWORD PTR [rax+0xe8]
    0x21fd11e: mov    rdi,r14
    0x21fd121: mov    rsi,rax
    0x21fd124: call   1e41220 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureType(char const*)@plt>
    0x21fd129: mov    rax,QWORD PTR [rbx]
    0x21fd12c: mov    esi,0x18
    0x21fd131: mov    rdi,rbx
    0x21fd134: call   QWORD PTR [rax+0xf0]
    0x21fd13a: movzx  esi,al
    0x21fd13d: mov    rdi,r14
    0x21fd140: call   1e91900 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresOnOrAdjacentNaturalWonder(bool)@plt>
    0x21fd145: mov    rax,QWORD PTR [rbx]
    0x21fd148: mov    esi,0x19
    0x21fd14d: mov    rdi,rbx
    0x21fd150: call   QWORD PTR [rax+0xf0]
    0x21fd156: movzx  esi,al
    0x21fd159: mov    rdi,r14
    0x21fd15c: call   1f76190 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresOwnedTile(bool)@plt>
    0x21fd161: mov    rax,QWORD PTR [rbx]
    0x21fd164: mov    esi,0x1a
    0x21fd169: mov    rdi,rbx
    0x21fd16c: call   QWORD PTR [rax+0xf0]
    0x21fd172: movzx  esi,al
    0x21fd175: mov    rdi,r14
    0x21fd178: call   1f13090 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresPlayerRelicSlot(bool)@plt>
    0x21fd17d: mov    rax,QWORD PTR [rbx]
    0x21fd180: mov    esi,0x1b
    0x21fd185: mov    rdi,rbx
    0x21fd188: call   QWORD PTR [rax+0xf0]
    0x21fd18e: movzx  esi,al
    0x21fd191: mov    rdi,r14
    0x21fd194: call   1e9cc40 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresSuzerainTerritory(bool)@plt>
    0x21fd199: mov    rax,QWORD PTR [rbx]
    0x21fd19c: mov    esi,0x1c
    0x21fd1a1: mov    rdi,rbx
    0x21fd1a4: call   QWORD PTR [rax+0xf0]
    0x21fd1aa: movzx  esi,al
    0x21fd1ad: mov    rdi,r14
    0x21fd1b0: call   1f4b790 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresUnitCanGainExperience(bool)@plt>
    0x21fd1b5: mov    rax,QWORD PTR [rbx]
    0x21fd1b8: mov    esi,0x1d
    0x21fd1bd: mov    rdi,rbx
    0x21fd1c0: call   QWORD PTR [rax+0xd0]
    0x21fd1c6: cmp    eax,0x5
    0x21fd1c9: jne    21fd1d2
    0x21fd1cb: xor    esi,esi
    0x21fd1cd: mov    rdi,r14
    0x21fd1d0: jmp    21fd1e9
    0x21fd1d2: mov    rax,QWORD PTR [rbx]
    0x21fd1d5: mov    esi,0x1d
    0x21fd1da: mov    rdi,rbx
    0x21fd1dd: call   QWORD PTR [rax+0xe8]
    0x21fd1e3: mov    rdi,r14
    0x21fd1e6: mov    rsi,rax
    0x21fd1e9: call   1f53f80 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresUnitMilitaryFormation(char const*)@plt>
    0x21fd1ee: mov    rax,QWORD PTR [rbx]
    0x21fd1f1: mov    esi,0x1e
    0x21fd1f6: mov    rdi,rbx
    0x21fd1f9: call   QWORD PTR [rax+0xf0]
    0x21fd1ff: movzx  esi,al
    0x21fd202: mov    rdi,r14
    0x21fd205: call   1f99840 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresUnownedTile(bool)@plt>
    0x21fd20a: mov    rax,QWORD PTR [rbx]
    0x21fd20d: mov    esi,0x1f
    0x21fd212: mov    rdi,rbx
    0x21fd215: call   QWORD PTR [rax+0xf0]
    0x21fd21b: movzx  esi,al
    0x21fd21e: mov    rdi,r14
    0x21fd221: call   1eb6bb0 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresVisibleLuxury(bool)@plt>
    0x21fd226: mov    rax,QWORD PTR [rbx]
    0x21fd229: mov    esi,0x20
    0x21fd22e: mov    rdi,rbx
    0x21fd231: call   QWORD PTR [rax+0xd0]
    0x21fd237: cmp    eax,0x5
    0x21fd23a: jne    21fd256
    0x21fd23c: mov    QWORD PTR [rsp],0x0
    0x21fd244: lea    r15,[rsp+0x8]
    0x21fd249: mov    rsi,rsp
    0x21fd24c: mov    rdi,r15
    0x21fd24f: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fd254: jmp    21fd27a
    0x21fd256: mov    rax,QWORD PTR [rbx]
    0x21fd259: mov    esi,0x20
    0x21fd25e: mov    rdi,rbx
    0x21fd261: call   QWORD PTR [rax+0xf8]
    0x21fd267: mov    DWORD PTR [rsp],eax
    0x21fd26a: lea    r15,[rsp+0x8]
    0x21fd26f: mov    rsi,rsp
    0x21fd272: mov    rdi,r15
    0x21fd275: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fd27a: mov    rdi,r14
    0x21fd27d: mov    rsi,r15
    0x21fd280: call   1ea7930 <GameCore::Definition::GreatPersonIndividual::SetAreaHighlightRadius(GameCore::Optional<int> const&)@plt>
    0x21fd285: mov    rax,QWORD PTR [rbx]
    0x21fd288: mov    esi,0x21
    0x21fd28d: mov    rdi,rbx
    0x21fd290: call   QWORD PTR [rax+0xd0]
    0x21fd296: cmp    eax,0x5
    0x21fd299: jne    21fd2a2
    0x21fd29b: xor    esi,esi
    0x21fd29d: mov    rdi,r14
    0x21fd2a0: jmp    21fd2b9
    0x21fd2a2: mov    rax,QWORD PTR [rbx]
    0x21fd2a5: mov    esi,0x21
    0x21fd2aa: mov    rdi,rbx
    0x21fd2ad: call   QWORD PTR [rax+0xe8]
    0x21fd2b3: mov    rdi,r14
    0x21fd2b6: mov    rsi,rax
    0x21fd2b9: call   1f23f70 <GameCore::Definition::GreatPersonIndividual::SetBirthEffectTextOverride(char const*)@plt>
    0x21fd2be: mov    rax,QWORD PTR [rbx]
    0x21fd2c1: mov    esi,0x22
    0x21fd2c6: mov    rdi,rbx
    0x21fd2c9: call   QWORD PTR [rax+0xd0]
    0x21fd2cf: cmp    eax,0x5
    0x21fd2d2: jne    21fd2db
    0x21fd2d4: xor    esi,esi
    0x21fd2d6: mov    rdi,r14
    0x21fd2d9: jmp    21fd2f2
    0x21fd2db: mov    rax,QWORD PTR [rbx]
    0x21fd2de: mov    esi,0x22
    0x21fd2e3: mov    rdi,rbx
    0x21fd2e6: call   QWORD PTR [rax+0xe8]
    0x21fd2ec: mov    rdi,r14
    0x21fd2ef: mov    rsi,rax
    0x21fd2f2: call   1e62020 <GameCore::Definition::GreatPersonIndividual::SetBirthNameTextOverride(char const*)@plt>
    0x21fd2f7: mov    rax,QWORD PTR [rbx]
    0x21fd2fa: mov    esi,0x23
    0x21fd2ff: mov    rdi,rbx
    0x21fd302: call   QWORD PTR [rax+0xe8]
    0x21fd308: mov    rdi,r14
    0x21fd30b: mov    rsi,rax
    0x21fd30e: call   1ec8b10 <GameCore::Definition::GreatPersonIndividual::SetEraType(char const*)@plt>
    0x21fd313: mov    rax,QWORD PTR [rbx]
    0x21fd316: mov    esi,0x24
    0x21fd31b: mov    rdi,rbx
    0x21fd31e: call   QWORD PTR [rax+0xe8]
    0x21fd324: mov    rdi,r14
    0x21fd327: mov    rsi,rax
    0x21fd32a: call   1ecc590 <GameCore::Definition::GreatPersonIndividual::SetGender(char const*)@plt>
    0x21fd32f: mov    rax,QWORD PTR [rbx]
    0x21fd332: mov    esi,0x25
    0x21fd337: mov    rdi,rbx
    0x21fd33a: call   QWORD PTR [rax+0xe8]
    0x21fd340: mov    rdi,r14
    0x21fd343: mov    rsi,rax
    0x21fd346: call   1f86180 <GameCore::Definition::GreatPersonIndividual::SetGreatPersonClassType(char const*)@plt>
    0x21fd34b: mov    rax,QWORD PTR [rbx]
    0x21fd34e: mov    esi,0x26
    0x21fd353: mov    rdi,rbx
    0x21fd356: call   QWORD PTR [rax+0xe8]
    0x21fd35c: mov    rdi,r14
    0x21fd35f: mov    rsi,rax
    0x21fd362: call   1fb5e20 <GameCore::Definition::GreatPersonIndividual::SetGreatPersonIndividualType(char const*)@plt>
    0x21fd367: mov    rax,QWORD PTR [rbx]
    0x21fd36a: mov    esi,0x27
    0x21fd36f: mov    rdi,rbx
    0x21fd372: call   QWORD PTR [rax+0xe8]
    0x21fd378: mov    rdi,r14
    0x21fd37b: mov    rsi,rax
    0x21fd37e: call   1f52510 <GameCore::Definition::GreatPersonIndividual::SetName(char const*)@plt>
    0x21fd383: mov    rax,r14
    0x21fd386: add    rsp,0x10
    0x21fd38a: pop    rbx
    0x21fd38b: pop    r14
    0x21fd38d: pop    r15
    0x21fd38f: ret
    0x21fd390: mov    rbx,rax
    0x21fd393: mov    rdi,r14
    0x21fd396: call   1e79f60 <operator delete(void*)@plt>
    0x21fd39b: mov    rdi,rbx
    0x21fd39e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fcc90);
}

// Linux XP2 RVA 0x21fd3b0
const char* GreatPersonIndividualCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatPersonIndividuals";
}

// Linux XP2 RVA 0x21fd3c0
const char* GreatPersonIndividualCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionCharges, ActionEffectTextOverride, ActionEffectTileHighlighting, "
           "ActionNameTextOverride, ActionRequiresAdjacentBarbarianUnit, ActionRequiresAdjacentMountain, "
           "ActionRequiresAdjacentOwnedTile, ActionRequiresCityGreatWorkObjectType, "
           "ActionRequiresCityStateTerritory, ActionRequiresCompletedDistrictType, "
           "ActionRequiresEnemyMilitaryUnitWithinXTiles, ActionRequiresEnemyTerritory, ActionRequiresGoldCost, "
           "ActionRequiresIncompleteSpaceRaceProject, ActionRequiresIncompleteWonder, "
           "ActionRequiresLandMilitaryUnitWithinXTiles, ActionRequiresMilitaryUnitDomain, "
           "ActionRequiresMissingBuildingType, ActionRequiresNearbyUnitWithTagA, "
           "ActionRequiresNearbyUnitWithTagB, ActionRequiresNoMilitaryUnit, ActionRequiresNonHostileTerritory, "
           "ActionRequiresOnOrAdjacentFeatureType, ActionRequiresOnOrAdjacentNaturalWonder, "
           "ActionRequiresOwnedTile, ActionRequiresPlayerRelicSlot, ActionRequiresSuzerainTerritory, "
           "ActionRequiresUnitCanGainExperience, ActionRequiresUnitMilitaryFormation, ActionRequiresUnownedTile,"
           " ActionRequiresVisibleLuxury, AreaHighlightRadius, BirthEffectTextOverride, BirthNameTextOverride, "
           "EraType, Gender, GreatPersonClassType, GreatPersonIndividualType, Name FROM GreatPersonIndividuals "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
