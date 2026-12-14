#include "GameCore/Definition/ImprovementCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21ff420
GameCore::Definition::Improvement * ImprovementCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ff420: push   r15
    0x21ff422: push   r14
    0x21ff424: push   rbx
    0x21ff425: sub    rsp,0x10
    0x21ff429: mov    rbx,rdi
    0x21ff42c: mov    edi,0x238
    0x21ff431: call   1e72570 <operator new(unsigned long)@plt>
    0x21ff436: mov    r14,rax
    0x21ff439: xor    esi,esi
    0x21ff43b: mov    edx,0x238
    0x21ff440: mov    rdi,r14
    0x21ff443: call   1f59c70 <memset@plt>
    0x21ff448: mov    rdi,r14
    0x21ff44b: call   1f7a6a0 <GameCore::Definition::Improvement::Improvement()@plt>
    0x21ff450: mov    rax,QWORD PTR [rbx]
    0x21ff453: xor    esi,esi
    0x21ff455: mov    rdi,rbx
    0x21ff458: call   QWORD PTR [rax+0xf8]
    0x21ff45e: mov    rdi,r14
    0x21ff461: mov    esi,eax
    0x21ff463: call   1edce40 <GameCore::Definition::Improvement::SetDatabaseRowId(int)@plt>
    0x21ff468: mov    rax,QWORD PTR [rbx]
    0x21ff46b: mov    esi,0x1
    0x21ff470: mov    rdi,rbx
    0x21ff473: call   QWORD PTR [rax+0xf0]
    0x21ff479: movzx  esi,al
    0x21ff47c: mov    rdi,r14
    0x21ff47f: call   1ea8300 <GameCore::Definition::Improvement::SetIsAdjacentSeaResource(bool)@plt>
    0x21ff484: mov    rax,QWORD PTR [rbx]
    0x21ff487: mov    esi,0x2
    0x21ff48c: mov    rdi,rbx
    0x21ff48f: call   QWORD PTR [rax+0xf0]
    0x21ff495: movzx  esi,al
    0x21ff498: mov    rdi,r14
    0x21ff49b: call   1f99300 <GameCore::Definition::Improvement::SetIsAdjacentToLand(bool)@plt>
    0x21ff4a0: mov    rax,QWORD PTR [rbx]
    0x21ff4a3: mov    esi,0x3
    0x21ff4a8: mov    rdi,rbx
    0x21ff4ab: call   QWORD PTR [rax+0xf8]
    0x21ff4b1: mov    rdi,r14
    0x21ff4b4: mov    esi,eax
    0x21ff4b6: call   1f36bc0 <GameCore::Definition::Improvement::SetAirSlots(int)@plt>
    0x21ff4bb: mov    rax,QWORD PTR [rbx]
    0x21ff4be: mov    esi,0x4
    0x21ff4c3: mov    rdi,rbx
    0x21ff4c6: call   QWORD PTR [rax+0xf8]
    0x21ff4cc: mov    rdi,r14
    0x21ff4cf: mov    esi,eax
    0x21ff4d1: call   1e76dc0 <GameCore::Definition::Improvement::SetAppeal(int)@plt>
    0x21ff4d6: mov    rax,QWORD PTR [rbx]
    0x21ff4d9: mov    esi,0x5
    0x21ff4de: mov    rdi,rbx
    0x21ff4e1: call   QWORD PTR [rax+0xf0]
    0x21ff4e7: movzx  esi,al
    0x21ff4ea: mov    rdi,r14
    0x21ff4ed: call   1e2c070 <GameCore::Definition::Improvement::SetIsBarbarianCamp(bool)@plt>
    0x21ff4f2: mov    rax,QWORD PTR [rbx]
    0x21ff4f5: mov    esi,0x6
    0x21ff4fa: mov    rdi,rbx
    0x21ff4fd: call   QWORD PTR [rax+0xf0]
    0x21ff503: movzx  esi,al
    0x21ff506: mov    rdi,r14
    0x21ff509: call   1e6dfe0 <GameCore::Definition::Improvement::SetIsBuildable(bool)@plt>
    0x21ff50e: mov    rax,QWORD PTR [rbx]
    0x21ff511: mov    esi,0x7
    0x21ff516: mov    rdi,rbx
    0x21ff519: call   QWORD PTR [rax+0xf0]
    0x21ff51f: movzx  esi,al
    0x21ff522: mov    rdi,r14
    0x21ff525: call   1fa1de0 <GameCore::Definition::Improvement::SetIsBuildInLine(bool)@plt>
    0x21ff52a: mov    rax,QWORD PTR [rbx]
    0x21ff52d: mov    esi,0x8
    0x21ff532: mov    rdi,rbx
    0x21ff535: call   QWORD PTR [rax+0xf0]
    0x21ff53b: movzx  esi,al
    0x21ff53e: mov    rdi,r14
    0x21ff541: call   1f1d000 <GameCore::Definition::Improvement::SetIsBuildOnFrontier(bool)@plt>
    0x21ff546: mov    rax,QWORD PTR [rbx]
    0x21ff549: mov    esi,0x9
    0x21ff54e: mov    rdi,rbx
    0x21ff551: call   QWORD PTR [rax+0xf0]
    0x21ff557: movzx  esi,al
    0x21ff55a: mov    rdi,r14
    0x21ff55d: call   1e70470 <GameCore::Definition::Improvement::SetIsCanBuildOutsideTerritory(bool)@plt>
    0x21ff562: mov    rax,QWORD PTR [rbx]
    0x21ff565: mov    esi,0xa
    0x21ff56a: mov    rdi,rbx
    0x21ff56d: call   QWORD PTR [rax+0xf0]
    0x21ff573: movzx  esi,al
    0x21ff576: mov    rdi,r14
    0x21ff579: call   1ee8ce0 <GameCore::Definition::Improvement::SetIsCapturable(bool)@plt>
    0x21ff57e: mov    rax,QWORD PTR [rbx]
    0x21ff581: mov    esi,0xb
    0x21ff586: mov    rdi,rbx
    0x21ff589: call   QWORD PTR [rax+0xf0]
    0x21ff58f: movzx  esi,al
    0x21ff592: mov    rdi,r14
    0x21ff595: call   1e8d1a0 <GameCore::Definition::Improvement::SetIsCoast(bool)@plt>
    0x21ff59a: mov    rax,QWORD PTR [rbx]
    0x21ff59d: mov    esi,0xc
    0x21ff5a2: mov    rdi,rbx
    0x21ff5a5: call   QWORD PTR [rax+0xf8]
    0x21ff5ab: mov    rdi,r14
    0x21ff5ae: mov    esi,eax
    0x21ff5b0: call   1f8bf30 <GameCore::Definition::Improvement::SetDefenseModifier(int)@plt>
    0x21ff5b5: mov    rax,QWORD PTR [rbx]
    0x21ff5b8: mov    esi,0xd
    0x21ff5bd: mov    rdi,rbx
    0x21ff5c0: call   QWORD PTR [rax+0xd0]
    0x21ff5c6: cmp    eax,0x5
    0x21ff5c9: jne    21ff5d2
    0x21ff5cb: xor    esi,esi
    0x21ff5cd: mov    rdi,r14
    0x21ff5d0: jmp    21ff5e9
    0x21ff5d2: mov    rax,QWORD PTR [rbx]
    0x21ff5d5: mov    esi,0xd
    0x21ff5da: mov    rdi,rbx
    0x21ff5dd: call   QWORD PTR [rax+0xe8]
    0x21ff5e3: mov    rdi,r14
    0x21ff5e6: mov    rsi,rax
    0x21ff5e9: call   1f5dde0 <GameCore::Definition::Improvement::SetDescription(char const*)@plt>
    0x21ff5ee: mov    rax,QWORD PTR [rbx]
    0x21ff5f1: mov    esi,0xe
    0x21ff5f6: mov    rdi,rbx
    0x21ff5f9: call   QWORD PTR [rax+0xf8]
    0x21ff5ff: mov    rdi,r14
    0x21ff602: mov    esi,eax
    0x21ff604: call   1ed97a0 <GameCore::Definition::Improvement::SetDispersalGold(int)@plt>
    0x21ff609: mov    rax,QWORD PTR [rbx]
    0x21ff60c: mov    esi,0xf
    0x21ff611: mov    rdi,rbx
    0x21ff614: call   QWORD PTR [rax+0xe8]
    0x21ff61a: mov    rdi,r14
    0x21ff61d: mov    rsi,rax
    0x21ff620: call   1f24a70 <GameCore::Definition::Improvement::SetDomain(char const*)@plt>
    0x21ff625: mov    rax,QWORD PTR [rbx]
    0x21ff628: mov    esi,0x10
    0x21ff62d: mov    rdi,rbx
    0x21ff630: call   QWORD PTR [rax+0xf0]
    0x21ff636: movzx  esi,al
    0x21ff639: mov    rdi,r14
    0x21ff63c: call   1e8b720 <GameCore::Definition::Improvement::SetIsEnforceTerrain(bool)@plt>
    0x21ff641: mov    rax,QWORD PTR [rbx]
    0x21ff644: mov    esi,0x11
    0x21ff649: mov    rdi,rbx
    0x21ff64c: call   QWORD PTR [rax+0xf0]
    0x21ff652: movzx  esi,al
    0x21ff655: mov    rdi,r14
    0x21ff658: call   1e04b80 <GameCore::Definition::Improvement::SetIsGoody(bool)@plt>
    0x21ff65d: mov    rax,QWORD PTR [rbx]
    0x21ff660: mov    esi,0x12
    0x21ff665: mov    rdi,rbx
    0x21ff668: call   QWORD PTR [rax+0xf0]
    0x21ff66e: movzx  esi,al
    0x21ff671: mov    rdi,r14
    0x21ff674: call   1f0f880 <GameCore::Definition::Improvement::SetIsGoodyNotify(bool)@plt>
    0x21ff679: mov    rax,QWORD PTR [rbx]
    0x21ff67c: mov    esi,0x13
    0x21ff681: mov    rdi,rbx
    0x21ff684: call   QWORD PTR [rax+0xd0]
    0x21ff68a: cmp    eax,0x5
    0x21ff68d: jne    21ff6a9
    0x21ff68f: mov    QWORD PTR [rsp],0x0
    0x21ff697: lea    r15,[rsp+0x8]
    0x21ff69c: mov    rsi,rsp
    0x21ff69f: mov    rdi,r15
    0x21ff6a2: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ff6a7: jmp    21ff6cd
    0x21ff6a9: mov    rax,QWORD PTR [rbx]
    0x21ff6ac: mov    esi,0x13
    0x21ff6b1: mov    rdi,rbx
    0x21ff6b4: call   QWORD PTR [rax+0xf8]
    0x21ff6ba: mov    DWORD PTR [rsp],eax
    0x21ff6bd: lea    r15,[rsp+0x8]
    0x21ff6c2: mov    rsi,rsp
    0x21ff6c5: mov    rdi,r15
    0x21ff6c8: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ff6cd: mov    rdi,r14
    0x21ff6d0: mov    rsi,r15
    0x21ff6d3: call   1eaca60 <GameCore::Definition::Improvement::SetGoodyRange(GameCore::Optional<int> const&)@plt>
    0x21ff6d8: mov    rax,QWORD PTR [rbx]
    0x21ff6db: mov    esi,0x14
    0x21ff6e0: mov    rdi,rbx
    0x21ff6e3: call   QWORD PTR [rax+0xf8]
    0x21ff6e9: mov    rdi,r14
    0x21ff6ec: mov    esi,eax
    0x21ff6ee: call   1e90b70 <GameCore::Definition::Improvement::SetGrantFortification(int)@plt>
    0x21ff6f3: mov    rax,QWORD PTR [rbx]
    0x21ff6f6: mov    esi,0x15
    0x21ff6fb: mov    rdi,rbx
    0x21ff6fe: call   QWORD PTR [rax+0xf8]
    0x21ff704: mov    rdi,r14
    0x21ff707: mov    esi,eax
    0x21ff709: call   1f278d0 <GameCore::Definition::Improvement::SetHousing(int)@plt>
    0x21ff70e: mov    rax,QWORD PTR [rbx]
    0x21ff711: mov    esi,0x16
    0x21ff716: mov    rdi,rbx
    0x21ff719: call   QWORD PTR [rax+0xe8]
    0x21ff71f: mov    rdi,r14
    0x21ff722: mov    rsi,rax
    0x21ff725: call   1e22bf0 <GameCore::Definition::Improvement::SetIcon(char const*)@plt>
    0x21ff72a: mov    rax,QWORD PTR [rbx]
    0x21ff72d: mov    esi,0x17
    0x21ff732: mov    rdi,rbx
    0x21ff735: call   QWORD PTR [rax+0xd0]
    0x21ff73b: cmp    eax,0x5
    0x21ff73e: jne    21ff747
    0x21ff740: xor    esi,esi
    0x21ff742: mov    rdi,r14
    0x21ff745: jmp    21ff75e
    0x21ff747: mov    rax,QWORD PTR [rbx]
    0x21ff74a: mov    esi,0x17
    0x21ff74f: mov    rdi,rbx
    0x21ff752: call   QWORD PTR [rax+0xe8]
    0x21ff758: mov    rdi,r14
    0x21ff75b: mov    rsi,rax
    0x21ff75e: call   1e2fb30 <GameCore::Definition::Improvement::SetImprovementOnRemove(char const*)@plt>
    0x21ff763: mov    rax,QWORD PTR [rbx]
    0x21ff766: mov    esi,0x18
    0x21ff76b: mov    rdi,rbx
    0x21ff76e: call   QWORD PTR [rax+0xe8]
    0x21ff774: mov    rdi,r14
    0x21ff777: mov    rsi,rax
    0x21ff77a: call   1e3a810 <GameCore::Definition::Improvement::SetImprovementType(char const*)@plt>
    0x21ff77f: mov    rax,QWORD PTR [rbx]
    0x21ff782: mov    esi,0x19
    0x21ff787: mov    rdi,rbx
    0x21ff78a: call   QWORD PTR [rax+0xd0]
    0x21ff790: cmp    eax,0x5
    0x21ff793: jne    21ff7af
    0x21ff795: mov    QWORD PTR [rsp],0x0
    0x21ff79d: lea    r15,[rsp+0x8]
    0x21ff7a2: mov    rsi,rsp
    0x21ff7a5: mov    rdi,r15
    0x21ff7a8: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ff7ad: jmp    21ff7d3
    0x21ff7af: mov    rax,QWORD PTR [rbx]
    0x21ff7b2: mov    esi,0x19
    0x21ff7b7: mov    rdi,rbx
    0x21ff7ba: call   QWORD PTR [rax+0xf8]
    0x21ff7c0: mov    DWORD PTR [rsp],eax
    0x21ff7c3: lea    r15,[rsp+0x8]
    0x21ff7c8: mov    rsi,rsp
    0x21ff7cb: mov    rdi,r15
    0x21ff7ce: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ff7d3: mov    rdi,r14
    0x21ff7d6: mov    rsi,r15
    0x21ff7d9: call   1ed8100 <GameCore::Definition::Improvement::SetMinimumAppeal(GameCore::Optional<int> const&)@plt>
    0x21ff7de: mov    rax,QWORD PTR [rbx]
    0x21ff7e1: mov    esi,0x1a
    0x21ff7e6: mov    rdi,rbx
    0x21ff7e9: call   QWORD PTR [rax+0xf8]
    0x21ff7ef: mov    rdi,r14
    0x21ff7f2: mov    esi,eax
    0x21ff7f4: call   1f720e0 <GameCore::Definition::Improvement::SetMovementChange(int)@plt>
    0x21ff7f9: mov    rax,QWORD PTR [rbx]
    0x21ff7fc: mov    esi,0x1b
    0x21ff801: mov    rdi,rbx
    0x21ff804: call   QWORD PTR [rax+0xe8]
    0x21ff80a: mov    rdi,r14
    0x21ff80d: mov    rsi,rax
    0x21ff810: call   1f39c70 <GameCore::Definition::Improvement::SetName(char const*)@plt>
    0x21ff815: mov    rax,QWORD PTR [rbx]
    0x21ff818: mov    esi,0x1c
    0x21ff81d: mov    rdi,rbx
    0x21ff820: call   QWORD PTR [rax+0xf0]
    0x21ff826: movzx  esi,al
    0x21ff829: mov    rdi,r14
    0x21ff82c: call   1f381f0 <GameCore::Definition::Improvement::SetIsNoAdjacentSpecialtyDistrict(bool)@plt>
    0x21ff831: mov    rax,QWORD PTR [rbx]
    0x21ff834: mov    esi,0x1d
    0x21ff839: mov    rdi,rbx
    0x21ff83c: call   QWORD PTR [rax+0xf0]
    0x21ff842: movzx  esi,al
    0x21ff845: mov    rdi,r14
    0x21ff848: call   1ead7d0 <GameCore::Definition::Improvement::SetIsOnePerCity(bool)@plt>
    0x21ff84d: mov    rax,QWORD PTR [rbx]
    0x21ff850: mov    esi,0x1e
    0x21ff855: mov    rdi,rbx
    0x21ff858: call   QWORD PTR [rax+0xf0]
    0x21ff85e: movzx  esi,al
    0x21ff861: mov    rdi,r14
    0x21ff864: call   1f03170 <GameCore::Definition::Improvement::SetIsOnlyOpenBorders(bool)@plt>
    0x21ff869: mov    rax,QWORD PTR [rbx]
    0x21ff86c: mov    esi,0x1f
    0x21ff871: mov    rdi,rbx
    0x21ff874: call   QWORD PTR [rax+0xf8]
    0x21ff87a: mov    rdi,r14
    0x21ff87d: mov    esi,eax
    0x21ff87f: call   1e663e0 <GameCore::Definition::Improvement::SetPlunderAmount(int)@plt>
    0x21ff884: mov    rax,QWORD PTR [rbx]
    0x21ff887: mov    esi,0x20
    0x21ff88c: mov    rdi,rbx
    0x21ff88f: call   QWORD PTR [rax+0xe8]
    0x21ff895: mov    rdi,r14
    0x21ff898: mov    rsi,rax
    0x21ff89b: call   1ebb6d0 <GameCore::Definition::Improvement::SetPlunderType(char const*)@plt>
    0x21ff8a0: mov    rax,QWORD PTR [rbx]
    0x21ff8a3: mov    esi,0x21
    0x21ff8a8: mov    rdi,rbx
    0x21ff8ab: call   QWORD PTR [rax+0xd0]
    0x21ff8b1: cmp    eax,0x5
    0x21ff8b4: jne    21ff8bd
    0x21ff8b6: xor    esi,esi
    0x21ff8b8: mov    rdi,r14
    0x21ff8bb: jmp    21ff8d4
    0x21ff8bd: mov    rax,QWORD PTR [rbx]
    0x21ff8c0: mov    esi,0x21
    0x21ff8c5: mov    rdi,rbx
    0x21ff8c8: call   QWORD PTR [rax+0xe8]
    0x21ff8ce: mov    rdi,r14
    0x21ff8d1: mov    rsi,rax
    0x21ff8d4: call   1efeca0 <GameCore::Definition::Improvement::SetPrereqCivic(char const*)@plt>
    0x21ff8d9: mov    rax,QWORD PTR [rbx]
    0x21ff8dc: mov    esi,0x22
    0x21ff8e1: mov    rdi,rbx
    0x21ff8e4: call   QWORD PTR [rax+0xd0]
    0x21ff8ea: cmp    eax,0x5
    0x21ff8ed: jne    21ff8f6
    0x21ff8ef: xor    esi,esi
    0x21ff8f1: mov    rdi,r14
    0x21ff8f4: jmp    21ff90d
    0x21ff8f6: mov    rax,QWORD PTR [rbx]
    0x21ff8f9: mov    esi,0x22
    0x21ff8fe: mov    rdi,rbx
    0x21ff901: call   QWORD PTR [rax+0xe8]
    0x21ff907: mov    rdi,r14
    0x21ff90a: mov    rsi,rax
    0x21ff90d: call   1f40fa0 <GameCore::Definition::Improvement::SetPrereqTech(char const*)@plt>
    0x21ff912: mov    rax,QWORD PTR [rbx]
    0x21ff915: mov    esi,0x23
    0x21ff91a: mov    rdi,rbx
    0x21ff91d: call   QWORD PTR [rax+0xf8]
    0x21ff923: mov    rdi,r14
    0x21ff926: mov    esi,eax
    0x21ff928: call   1f99580 <GameCore::Definition::Improvement::SetReligiousUnitHealRate(int)@plt>
    0x21ff92d: mov    rax,QWORD PTR [rbx]
    0x21ff930: mov    esi,0x24
    0x21ff935: mov    rdi,rbx
    0x21ff938: call   QWORD PTR [rax+0xf0]
    0x21ff93e: movzx  esi,al
    0x21ff941: mov    rdi,r14
    0x21ff944: call   1f562c0 <GameCore::Definition::Improvement::SetIsRemovable(bool)@plt>
    0x21ff949: mov    rax,QWORD PTR [rbx]
    0x21ff94c: mov    esi,0x25
    0x21ff951: mov    rdi,rbx
    0x21ff954: call   QWORD PTR [rax+0xf0]
    0x21ff95a: movzx  esi,al
    0x21ff95d: mov    rdi,r14
    0x21ff960: call   1f38b90 <GameCore::Definition::Improvement::SetIsRemoveOnEntry(bool)@plt>
    0x21ff965: mov    rax,QWORD PTR [rbx]
    0x21ff968: mov    esi,0x26
    0x21ff96d: mov    rdi,rbx
    0x21ff970: call   QWORD PTR [rax+0xf0]
    0x21ff976: movzx  esi,al
    0x21ff979: mov    rdi,r14
    0x21ff97c: call   1e9e670 <GameCore::Definition::Improvement::SetIsRequiresAdjacentBonusOrLuxury(bool)@plt>
    0x21ff981: mov    rax,QWORD PTR [rbx]
    0x21ff984: mov    esi,0x27
    0x21ff989: mov    rdi,rbx
    0x21ff98c: call   QWORD PTR [rax+0xf0]
    0x21ff992: movzx  esi,al
    0x21ff995: mov    rdi,r14
    0x21ff998: call   1e754d0 <GameCore::Definition::Improvement::SetIsRequiresAdjacentLuxury(bool)@plt>
    0x21ff99d: mov    rax,QWORD PTR [rbx]
    0x21ff9a0: mov    esi,0x28
    0x21ff9a5: mov    rdi,rbx
    0x21ff9a8: call   QWORD PTR [rax+0xf8]
    0x21ff9ae: mov    rdi,r14
    0x21ff9b1: mov    esi,eax
    0x21ff9b3: call   1e68b40 <GameCore::Definition::Improvement::SetRequiresRiver(int)@plt>
    0x21ff9b8: mov    rax,QWORD PTR [rbx]
    0x21ff9bb: mov    esi,0x29
    0x21ff9c0: mov    rdi,rbx
    0x21ff9c3: call   QWORD PTR [rax+0xf0]
    0x21ff9c9: movzx  esi,al
    0x21ff9cc: mov    rdi,r14
    0x21ff9cf: call   1eab0f0 <GameCore::Definition::Improvement::SetIsSameAdjacentValid(bool)@plt>
    0x21ff9d4: mov    rax,QWORD PTR [rbx]
    0x21ff9d7: mov    esi,0x2a
    0x21ff9dc: mov    rdi,rbx
    0x21ff9df: call   QWORD PTR [rax+0xd0]
    0x21ff9e5: cmp    eax,0x5
    0x21ff9e8: jne    21ffa04
    0x21ff9ea: mov    QWORD PTR [rsp],0x0
    0x21ff9f2: lea    r15,[rsp+0x8]
    0x21ff9f7: mov    rsi,rsp
    0x21ff9fa: mov    rdi,r15
    0x21ff9fd: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ffa02: jmp    21ffa28
    0x21ffa04: mov    rax,QWORD PTR [rbx]
    0x21ffa07: mov    esi,0x2a
    0x21ffa0c: mov    rdi,rbx
    0x21ffa0f: call   QWORD PTR [rax+0xf8]
    0x21ffa15: mov    DWORD PTR [rsp],eax
    0x21ffa18: lea    r15,[rsp+0x8]
    0x21ffa1d: mov    rsi,rsp
    0x21ffa20: mov    rdi,r15
    0x21ffa23: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ffa28: mov    rdi,r14
    0x21ffa2b: mov    rsi,r15
    0x21ffa2e: call   1f5e3c0 <GameCore::Definition::Improvement::SetTilesPerGoody(GameCore::Optional<int> const&)@plt>
    0x21ffa33: mov    rax,QWORD PTR [rbx]
    0x21ffa36: mov    esi,0x2b
    0x21ffa3b: mov    rdi,rbx
    0x21ffa3e: call   QWORD PTR [rax+0xf8]
    0x21ffa44: mov    rdi,r14
    0x21ffa47: mov    esi,eax
    0x21ffa49: call   1e19480 <GameCore::Definition::Improvement::SetTilesRequired(int)@plt>
    0x21ffa4e: mov    rax,QWORD PTR [rbx]
    0x21ffa51: mov    esi,0x2c
    0x21ffa56: mov    rdi,rbx
    0x21ffa59: call   QWORD PTR [rax+0xd0]
    0x21ffa5f: cmp    eax,0x5
    0x21ffa62: jne    21ffa6b
    0x21ffa64: xor    esi,esi
    0x21ffa66: mov    rdi,r14
    0x21ffa69: jmp    21ffa82
    0x21ffa6b: mov    rax,QWORD PTR [rbx]
    0x21ffa6e: mov    esi,0x2c
    0x21ffa73: mov    rdi,rbx
    0x21ffa76: call   QWORD PTR [rax+0xe8]
    0x21ffa7c: mov    rdi,r14
    0x21ffa7f: mov    rsi,rax
    0x21ffa82: call   1f34e20 <GameCore::Definition::Improvement::SetTraitType(char const*)@plt>
    0x21ffa87: mov    rax,QWORD PTR [rbx]
    0x21ffa8a: mov    esi,0x2d
    0x21ffa8f: mov    rdi,rbx
    0x21ffa92: call   QWORD PTR [rax+0xf8]
    0x21ffa98: mov    rdi,r14
    0x21ffa9b: mov    esi,eax
    0x21ffa9d: call   1e028f0 <GameCore::Definition::Improvement::SetValidAdjacentTerrainAmount(int)@plt>
    0x21ffaa2: mov    rax,QWORD PTR [rbx]
    0x21ffaa5: mov    esi,0x2e
    0x21ffaaa: mov    rdi,rbx
    0x21ffaad: call   QWORD PTR [rax+0xf8]
    0x21ffab3: mov    rdi,r14
    0x21ffab6: mov    esi,eax
    0x21ffab8: call   1f4adf0 <GameCore::Definition::Improvement::SetWeaponSlots(int)@plt>
    0x21ffabd: mov    rax,QWORD PTR [rbx]
    0x21ffac0: mov    esi,0x2f
    0x21ffac5: mov    rdi,rbx
    0x21ffac8: call   QWORD PTR [rax+0xf0]
    0x21fface: movzx  esi,al
    0x21ffad1: mov    rdi,r14
    0x21ffad4: call   1e79a50 <GameCore::Definition::Improvement::SetIsWorkable(bool)@plt>
    0x21ffad9: mov    rax,QWORD PTR [rbx]
    0x21ffadc: mov    esi,0x30
    0x21ffae1: mov    rdi,rbx
    0x21ffae4: call   QWORD PTR [rax+0xd0]
    0x21ffaea: cmp    eax,0x5
    0x21ffaed: jne    21ffaf6
    0x21ffaef: xor    esi,esi
    0x21ffaf1: mov    rdi,r14
    0x21ffaf4: jmp    21ffb0d
    0x21ffaf6: mov    rax,QWORD PTR [rbx]
    0x21ffaf9: mov    esi,0x30
    0x21ffafe: mov    rdi,rbx
    0x21ffb01: call   QWORD PTR [rax+0xe8]
    0x21ffb07: mov    rdi,r14
    0x21ffb0a: mov    rsi,rax
    0x21ffb0d: call   1ef5b80 <GameCore::Definition::Improvement::SetYieldFromAppeal(char const*)@plt>
    0x21ffb12: mov    rax,QWORD PTR [rbx]
    0x21ffb15: mov    esi,0x31
    0x21ffb1a: mov    rdi,rbx
    0x21ffb1d: call   QWORD PTR [rax+0xf8]
    0x21ffb23: mov    rdi,r14
    0x21ffb26: mov    esi,eax
    0x21ffb28: call   1f89fd0 <GameCore::Definition::Improvement::SetYieldFromAppealPercent(int)@plt>
    0x21ffb2d: mov    rax,r14
    0x21ffb30: add    rsp,0x10
    0x21ffb34: pop    rbx
    0x21ffb35: pop    r14
    0x21ffb37: pop    r15
    0x21ffb39: ret
    0x21ffb3a: mov    rbx,rax
    0x21ffb3d: mov    rdi,r14
    0x21ffb40: call   1e79f60 <operator delete(void*)@plt>
    0x21ffb45: mov    rdi,rbx
    0x21ffb48: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ff420);
}

// Linux XP2 RVA 0x21ffb50
const char* ImprovementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvements";
}

// Linux XP2 RVA 0x21ffb60
const char* ImprovementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentSeaResource, AdjacentToLand, AirSlots, Appeal, BarbarianCamp, Buildable, "
           "BuildInLine, BuildOnFrontier, CanBuildOutsideTerritory, Capturable, Coast, DefenseModifier, "
           "Description, DispersalGold, Domain, EnforceTerrain, Goody, GoodyNotify, GoodyRange, "
           "GrantFortification, Housing, Icon, ImprovementOnRemove, ImprovementType, MinimumAppeal, "
           "MovementChange, Name, NoAdjacentSpecialtyDistrict, OnePerCity, OnlyOpenBorders, PlunderAmount, "
           "PlunderType, PrereqCivic, PrereqTech, ReligiousUnitHealRate, Removable, RemoveOnEntry, "
           "RequiresAdjacentBonusOrLuxury, RequiresAdjacentLuxury, RequiresRiver, SameAdjacentValid, "
           "TilesPerGoody, TilesRequired, TraitType, ValidAdjacentTerrainAmount, WeaponSlots, Workable, "
           "YieldFromAppeal, YieldFromAppealPercent FROM Improvements ORDER BY rowid";
}

} // namespace GameCore::Definition
