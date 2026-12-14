#include "xp2/GameCore/Definition/UnitOperationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221d410
GameCore::Definition::UnitOperation * UnitOperationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221d410: push   r14
    0x221d412: push   rbx
    0x221d413: push   rax
    0x221d414: mov    rbx,rdi
    0x221d417: mov    edi,0xf8
    0x221d41c: call   1e72570 <operator new(unsigned long)@plt>
    0x221d421: mov    r14,rax
    0x221d424: xorps  xmm0,xmm0
    0x221d427: movaps XMMWORD PTR [r14+0xe0],xmm0
    0x221d42f: movaps XMMWORD PTR [r14+0xd0],xmm0
    0x221d437: movaps XMMWORD PTR [r14+0xc0],xmm0
    0x221d43f: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x221d447: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x221d44f: movaps XMMWORD PTR [r14+0x90],xmm0
    0x221d457: movaps XMMWORD PTR [r14+0x80],xmm0
    0x221d45f: movaps XMMWORD PTR [r14+0x70],xmm0
    0x221d464: movaps XMMWORD PTR [r14+0x60],xmm0
    0x221d469: movaps XMMWORD PTR [r14+0x50],xmm0
    0x221d46e: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221d473: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221d478: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221d47d: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221d482: movaps XMMWORD PTR [r14],xmm0
    0x221d486: mov    QWORD PTR [r14+0xf0],0x0
    0x221d491: mov    rdi,r14
    0x221d494: call   1e3d950 <GameCore::Definition::UnitOperation::UnitOperation()@plt>
    0x221d499: mov    rax,QWORD PTR [rbx]
    0x221d49c: xor    esi,esi
    0x221d49e: mov    rdi,rbx
    0x221d4a1: call   QWORD PTR [rax+0xf8]
    0x221d4a7: mov    rdi,r14
    0x221d4aa: mov    esi,eax
    0x221d4ac: call   1f03fd0 <GameCore::Definition::UnitOperation::SetDatabaseRowId(int)@plt>
    0x221d4b1: mov    rax,QWORD PTR [rbx]
    0x221d4b4: mov    esi,0x1
    0x221d4b9: mov    rdi,rbx
    0x221d4bc: call   QWORD PTR [rax+0xf8]
    0x221d4c2: mov    rdi,r14
    0x221d4c5: mov    esi,eax
    0x221d4c7: call   1f77110 <GameCore::Definition::UnitOperation::SetBaseProbability(int)@plt>
    0x221d4cc: mov    rax,QWORD PTR [rbx]
    0x221d4cf: mov    esi,0x2
    0x221d4d4: mov    rdi,rbx
    0x221d4d7: call   QWORD PTR [rax+0xd0]
    0x221d4dd: cmp    eax,0x5
    0x221d4e0: jne    221d4e9
    0x221d4e2: xor    esi,esi
    0x221d4e4: mov    rdi,r14
    0x221d4e7: jmp    221d500
    0x221d4e9: mov    rax,QWORD PTR [rbx]
    0x221d4ec: mov    esi,0x2
    0x221d4f1: mov    rdi,rbx
    0x221d4f4: call   QWORD PTR [rax+0xe8]
    0x221d4fa: mov    rdi,r14
    0x221d4fd: mov    rsi,rax
    0x221d500: call   1e69530 <GameCore::Definition::UnitOperation::SetCategoryInUI(char const*)@plt>
    0x221d505: mov    rax,QWORD PTR [rbx]
    0x221d508: mov    esi,0x3
    0x221d50d: mov    rdi,rbx
    0x221d510: call   QWORD PTR [rax+0xe8]
    0x221d516: mov    rdi,r14
    0x221d519: mov    rsi,rax
    0x221d51c: call   1e8d210 <GameCore::Definition::UnitOperation::SetDescription(char const*)@plt>
    0x221d521: mov    rax,QWORD PTR [rbx]
    0x221d524: mov    esi,0x4
    0x221d529: mov    rdi,rbx
    0x221d52c: call   QWORD PTR [rax+0xd0]
    0x221d532: cmp    eax,0x5
    0x221d535: jne    221d53e
    0x221d537: xor    esi,esi
    0x221d539: mov    rdi,r14
    0x221d53c: jmp    221d555
    0x221d53e: mov    rax,QWORD PTR [rbx]
    0x221d541: mov    esi,0x4
    0x221d546: mov    rdi,rbx
    0x221d549: call   QWORD PTR [rax+0xe8]
    0x221d54f: mov    rdi,r14
    0x221d552: mov    rsi,rax
    0x221d555: call   1f1d560 <GameCore::Definition::UnitOperation::SetDisabledHelp(char const*)@plt>
    0x221d55a: mov    rax,QWORD PTR [rbx]
    0x221d55d: mov    esi,0x5
    0x221d562: mov    rdi,rbx
    0x221d565: call   QWORD PTR [rax+0xf8]
    0x221d56b: mov    rdi,r14
    0x221d56e: mov    esi,eax
    0x221d570: call   1e72530 <GameCore::Definition::UnitOperation::SetEnemyLevelProbChange(int)@plt>
    0x221d575: mov    rax,QWORD PTR [rbx]
    0x221d578: mov    esi,0x6
    0x221d57d: mov    rdi,rbx
    0x221d580: call   QWORD PTR [rax+0xf8]
    0x221d586: mov    rdi,r14
    0x221d589: mov    esi,eax
    0x221d58b: call   1e4b1b0 <GameCore::Definition::UnitOperation::SetEnemyProbChange(int)@plt>
    0x221d590: mov    rax,QWORD PTR [rbx]
    0x221d593: mov    esi,0x7
    0x221d598: mov    rdi,rbx
    0x221d59b: call   QWORD PTR [rax+0xd0]
    0x221d5a1: cmp    eax,0x5
    0x221d5a4: jne    221d5ad
    0x221d5a6: xor    esi,esi
    0x221d5a8: mov    rdi,r14
    0x221d5ab: jmp    221d5c4
    0x221d5ad: mov    rax,QWORD PTR [rbx]
    0x221d5b0: mov    esi,0x7
    0x221d5b5: mov    rdi,rbx
    0x221d5b8: call   QWORD PTR [rax+0xe8]
    0x221d5be: mov    rdi,r14
    0x221d5c1: mov    rsi,rax
    0x221d5c4: call   1f79d60 <GameCore::Definition::UnitOperation::SetHelp(char const*)@plt>
    0x221d5c9: mov    rax,QWORD PTR [rbx]
    0x221d5cc: mov    esi,0x8
    0x221d5d1: mov    rdi,rbx
    0x221d5d4: call   QWORD PTR [rax+0xf0]
    0x221d5da: movzx  esi,al
    0x221d5dd: mov    rdi,r14
    0x221d5e0: call   1f026a0 <GameCore::Definition::UnitOperation::SetIsHoldCycling(bool)@plt>
    0x221d5e5: mov    rax,QWORD PTR [rbx]
    0x221d5e8: mov    esi,0x9
    0x221d5ed: mov    rdi,rbx
    0x221d5f0: call   QWORD PTR [rax+0xd0]
    0x221d5f6: cmp    eax,0x5
    0x221d5f9: jne    221d602
    0x221d5fb: xor    esi,esi
    0x221d5fd: mov    rdi,r14
    0x221d600: jmp    221d619
    0x221d602: mov    rax,QWORD PTR [rbx]
    0x221d605: mov    esi,0x9
    0x221d60a: mov    rdi,rbx
    0x221d60d: call   QWORD PTR [rax+0xe8]
    0x221d613: mov    rdi,r14
    0x221d616: mov    rsi,rax
    0x221d619: call   1f7d9e0 <GameCore::Definition::UnitOperation::SetHotkeyId(char const*)@plt>
    0x221d61e: mov    rax,QWORD PTR [rbx]
    0x221d621: mov    esi,0xa
    0x221d626: mov    rdi,rbx
    0x221d629: call   QWORD PTR [rax+0xe8]
    0x221d62f: mov    rdi,r14
    0x221d632: mov    rsi,rax
    0x221d635: call   1efff80 <GameCore::Definition::UnitOperation::SetIcon(char const*)@plt>
    0x221d63a: mov    rax,QWORD PTR [rbx]
    0x221d63d: mov    esi,0xb
    0x221d642: mov    rdi,rbx
    0x221d645: call   QWORD PTR [rax+0xd0]
    0x221d64b: cmp    eax,0x5
    0x221d64e: jne    221d657
    0x221d650: xor    esi,esi
    0x221d652: mov    rdi,r14
    0x221d655: jmp    221d66e
    0x221d657: mov    rax,QWORD PTR [rbx]
    0x221d65a: mov    esi,0xb
    0x221d65f: mov    rdi,rbx
    0x221d662: call   QWORD PTR [rax+0xe8]
    0x221d668: mov    rdi,r14
    0x221d66b: mov    rsi,rax
    0x221d66e: call   1e8b330 <GameCore::Definition::UnitOperation::SetInterfaceMode(char const*)@plt>
    0x221d673: mov    rax,QWORD PTR [rbx]
    0x221d676: mov    esi,0xc
    0x221d67b: mov    rdi,rbx
    0x221d67e: call   QWORD PTR [rax+0xf8]
    0x221d684: mov    rdi,r14
    0x221d687: mov    esi,eax
    0x221d689: call   1fb6680 <GameCore::Definition::UnitOperation::SetLevelProbChange(int)@plt>
    0x221d68e: mov    rax,QWORD PTR [rbx]
    0x221d691: mov    esi,0xd
    0x221d696: mov    rdi,rbx
    0x221d699: call   QWORD PTR [rax+0xf0]
    0x221d69f: movzx  esi,al
    0x221d6a2: mov    rdi,r14
    0x221d6a5: call   1f296c0 <GameCore::Definition::UnitOperation::SetIsOffensive(bool)@plt>
    0x221d6aa: mov    rax,QWORD PTR [rbx]
    0x221d6ad: mov    esi,0xe
    0x221d6b2: mov    rdi,rbx
    0x221d6b5: call   QWORD PTR [rax+0xe8]
    0x221d6bb: mov    rdi,r14
    0x221d6be: mov    rsi,rax
    0x221d6c1: call   1e022d0 <GameCore::Definition::UnitOperation::SetOperationType(char const*)@plt>
    0x221d6c6: mov    rax,QWORD PTR [rbx]
    0x221d6c9: mov    esi,0xf
    0x221d6ce: mov    rdi,rbx
    0x221d6d1: call   QWORD PTR [rax+0xd0]
    0x221d6d7: cmp    eax,0x5
    0x221d6da: jne    221d6e3
    0x221d6dc: xor    esi,esi
    0x221d6de: mov    rdi,r14
    0x221d6e1: jmp    221d6fa
    0x221d6e3: mov    rax,QWORD PTR [rbx]
    0x221d6e6: mov    esi,0xf
    0x221d6eb: mov    rdi,rbx
    0x221d6ee: call   QWORD PTR [rax+0xe8]
    0x221d6f4: mov    rdi,r14
    0x221d6f7: mov    rsi,rax
    0x221d6fa: call   1e31570 <GameCore::Definition::UnitOperation::SetPrereqCivic(char const*)@plt>
    0x221d6ff: mov    rax,QWORD PTR [rbx]
    0x221d702: mov    esi,0x10
    0x221d707: mov    rdi,rbx
    0x221d70a: call   QWORD PTR [rax+0xd0]
    0x221d710: cmp    eax,0x5
    0x221d713: jne    221d71c
    0x221d715: xor    esi,esi
    0x221d717: mov    rdi,r14
    0x221d71a: jmp    221d733
    0x221d71c: mov    rax,QWORD PTR [rbx]
    0x221d71f: mov    esi,0x10
    0x221d724: mov    rdi,rbx
    0x221d727: call   QWORD PTR [rax+0xe8]
    0x221d72d: mov    rdi,r14
    0x221d730: mov    rsi,rax
    0x221d733: call   1ecd780 <GameCore::Definition::UnitOperation::SetPrereqTech(char const*)@plt>
    0x221d738: mov    rax,QWORD PTR [rbx]
    0x221d73b: mov    esi,0x11
    0x221d740: mov    rdi,rbx
    0x221d743: call   QWORD PTR [rax+0xd0]
    0x221d749: cmp    eax,0x5
    0x221d74c: jne    221d755
    0x221d74e: xor    esi,esi
    0x221d750: mov    rdi,r14
    0x221d753: jmp    221d76c
    0x221d755: mov    rax,QWORD PTR [rbx]
    0x221d758: mov    esi,0x11
    0x221d75d: mov    rdi,rbx
    0x221d760: call   QWORD PTR [rax+0xe8]
    0x221d766: mov    rdi,r14
    0x221d769: mov    rsi,rax
    0x221d76c: call   1ed2070 <GameCore::Definition::UnitOperation::SetSound(char const*)@plt>
    0x221d771: mov    rax,QWORD PTR [rbx]
    0x221d774: mov    esi,0x12
    0x221d779: mov    rdi,rbx
    0x221d77c: call   QWORD PTR [rax+0xd0]
    0x221d782: cmp    eax,0x5
    0x221d785: jne    221d78e
    0x221d787: xor    esi,esi
    0x221d789: mov    rdi,r14
    0x221d78c: jmp    221d7a5
    0x221d78e: mov    rax,QWORD PTR [rbx]
    0x221d791: mov    esi,0x12
    0x221d796: mov    rdi,rbx
    0x221d799: call   QWORD PTR [rax+0xe8]
    0x221d79f: mov    rdi,r14
    0x221d7a2: mov    rsi,rax
    0x221d7a5: call   1e69d10 <GameCore::Definition::UnitOperation::SetTargetDistrict(char const*)@plt>
    0x221d7aa: mov    rax,QWORD PTR [rbx]
    0x221d7ad: mov    esi,0x13
    0x221d7b2: mov    rdi,rbx
    0x221d7b5: call   QWORD PTR [rax+0xf8]
    0x221d7bb: mov    rdi,r14
    0x221d7be: mov    esi,eax
    0x221d7c0: call   1f33020 <GameCore::Definition::UnitOperation::SetTurns(int)@plt>
    0x221d7c5: mov    rax,QWORD PTR [rbx]
    0x221d7c8: mov    esi,0x14
    0x221d7cd: mov    rdi,rbx
    0x221d7d0: call   QWORD PTR [rax+0xf0]
    0x221d7d6: movzx  esi,al
    0x221d7d9: mov    rdi,r14
    0x221d7dc: call   1f67ec0 <GameCore::Definition::UnitOperation::SetIsVisibleInUI(bool)@plt>
    0x221d7e1: mov    rax,r14
    0x221d7e4: add    rsp,0x8
    0x221d7e8: pop    rbx
    0x221d7e9: pop    r14
    0x221d7eb: ret
    0x221d7ec: mov    rbx,rax
    0x221d7ef: mov    rdi,r14
    0x221d7f2: call   1e79f60 <operator delete(void*)@plt>
    0x221d7f7: mov    rdi,rbx
    0x221d7fa: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221d410);
}

// XP2 pending 0x221d800
const char * UnitOperationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221d800: lea    rax,[rip+0xc2574f]        # 2e42f56 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd336>
    0x221d807: ret
    */
    xp2::unimplemented(0x221d800);
}

// XP2 pending 0x221d810
const char * UnitOperationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221d810: lea    rax,[rip+0xc25763]        # 2e42f7a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd35a>
    0x221d817: ret
    */
    xp2::unimplemented(0x221d810);
}

} // namespace xp2::GameCore::Definition
