#include "xp2/GameCore/Definition/GoodyHutSubTypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fa340
GameCore::Definition::GoodyHutSubType * GoodyHutSubTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fa340: push   r14
    0x21fa342: push   rbx
    0x21fa343: push   rax
    0x21fa344: mov    rbx,rdi
    0x21fa347: mov    edi,0x58
    0x21fa34c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fa351: mov    r14,rax
    0x21fa354: xorps  xmm0,xmm0
    0x21fa357: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fa35c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fa361: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fa366: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fa36b: movaps XMMWORD PTR [r14],xmm0
    0x21fa36f: mov    QWORD PTR [r14+0x50],0x0
    0x21fa377: mov    rdi,r14
    0x21fa37a: call   1ea1f40 <GameCore::Definition::GoodyHutSubType::GoodyHutSubType()@plt>
    0x21fa37f: mov    rax,QWORD PTR [rbx]
    0x21fa382: xor    esi,esi
    0x21fa384: mov    rdi,rbx
    0x21fa387: call   QWORD PTR [rax+0xf8]
    0x21fa38d: mov    rdi,r14
    0x21fa390: mov    esi,eax
    0x21fa392: call   1f6edc0 <GameCore::Definition::GoodyHutSubType::SetDatabaseRowId(int)@plt>
    0x21fa397: mov    rax,QWORD PTR [rbx]
    0x21fa39a: mov    esi,0x1
    0x21fa39f: mov    rdi,rbx
    0x21fa3a2: call   QWORD PTR [rax+0xd0]
    0x21fa3a8: cmp    eax,0x5
    0x21fa3ab: jne    21fa3b4
    0x21fa3ad: xor    esi,esi
    0x21fa3af: mov    rdi,r14
    0x21fa3b2: jmp    21fa3cb
    0x21fa3b4: mov    rax,QWORD PTR [rbx]
    0x21fa3b7: mov    esi,0x1
    0x21fa3bc: mov    rdi,rbx
    0x21fa3bf: call   QWORD PTR [rax+0xe8]
    0x21fa3c5: mov    rdi,r14
    0x21fa3c8: mov    rsi,rax
    0x21fa3cb: call   1e9cd00 <GameCore::Definition::GoodyHutSubType::SetDescription(char const*)@plt>
    0x21fa3d0: mov    rax,QWORD PTR [rbx]
    0x21fa3d3: mov    esi,0x2
    0x21fa3d8: mov    rdi,rbx
    0x21fa3db: call   QWORD PTR [rax+0xf0]
    0x21fa3e1: movzx  esi,al
    0x21fa3e4: mov    rdi,r14
    0x21fa3e7: call   1f3a260 <GameCore::Definition::GoodyHutSubType::SetIsExperience(bool)@plt>
    0x21fa3ec: mov    rax,QWORD PTR [rbx]
    0x21fa3ef: mov    esi,0x3
    0x21fa3f4: mov    rdi,rbx
    0x21fa3f7: call   QWORD PTR [rax+0xe8]
    0x21fa3fd: mov    rdi,r14
    0x21fa400: mov    rsi,rax
    0x21fa403: call   1fb1320 <GameCore::Definition::GoodyHutSubType::SetGoodyHut(char const*)@plt>
    0x21fa408: mov    rax,QWORD PTR [rbx]
    0x21fa40b: mov    esi,0x4
    0x21fa410: mov    rdi,rbx
    0x21fa413: call   QWORD PTR [rax+0xf8]
    0x21fa419: mov    rdi,r14
    0x21fa41c: mov    esi,eax
    0x21fa41e: call   1f76e10 <GameCore::Definition::GoodyHutSubType::SetHeal(int)@plt>
    0x21fa423: mov    rax,QWORD PTR [rbx]
    0x21fa426: mov    esi,0x5
    0x21fa42b: mov    rdi,rbx
    0x21fa42e: call   QWORD PTR [rax+0xf0]
    0x21fa434: movzx  esi,al
    0x21fa437: mov    rdi,r14
    0x21fa43a: call   1fa7280 <GameCore::Definition::GoodyHutSubType::SetIsMinOneCity(bool)@plt>
    0x21fa43f: mov    rax,QWORD PTR [rbx]
    0x21fa442: mov    esi,0x6
    0x21fa447: mov    rdi,rbx
    0x21fa44a: call   QWORD PTR [rax+0xe8]
    0x21fa450: mov    rdi,r14
    0x21fa453: mov    rsi,rax
    0x21fa456: call   1ee2d40 <GameCore::Definition::GoodyHutSubType::SetModifierID(char const*)@plt>
    0x21fa45b: mov    rax,QWORD PTR [rbx]
    0x21fa45e: mov    esi,0x7
    0x21fa463: mov    rdi,rbx
    0x21fa466: call   QWORD PTR [rax+0xf0]
    0x21fa46c: movzx  esi,al
    0x21fa46f: mov    rdi,r14
    0x21fa472: call   1ebe0a0 <GameCore::Definition::GoodyHutSubType::SetIsRelic(bool)@plt>
    0x21fa477: mov    rax,QWORD PTR [rbx]
    0x21fa47a: mov    esi,0x8
    0x21fa47f: mov    rdi,rbx
    0x21fa482: call   QWORD PTR [rax+0xf0]
    0x21fa488: movzx  esi,al
    0x21fa48b: mov    rdi,r14
    0x21fa48e: call   1f46590 <GameCore::Definition::GoodyHutSubType::SetIsRequiresUnit(bool)@plt>
    0x21fa493: mov    rax,QWORD PTR [rbx]
    0x21fa496: mov    esi,0x9
    0x21fa49b: mov    rdi,rbx
    0x21fa49e: call   QWORD PTR [rax+0xe8]
    0x21fa4a4: mov    rdi,r14
    0x21fa4a7: mov    rsi,rax
    0x21fa4aa: call   1f2a430 <GameCore::Definition::GoodyHutSubType::SetSubTypeGoodyHut(char const*)@plt>
    0x21fa4af: mov    rax,QWORD PTR [rbx]
    0x21fa4b2: mov    esi,0xa
    0x21fa4b7: mov    rdi,rbx
    0x21fa4ba: call   QWORD PTR [rax+0xf0]
    0x21fa4c0: movzx  esi,al
    0x21fa4c3: mov    rdi,r14
    0x21fa4c6: call   1e93d90 <GameCore::Definition::GoodyHutSubType::SetIsTrader(bool)@plt>
    0x21fa4cb: mov    rax,QWORD PTR [rbx]
    0x21fa4ce: mov    esi,0xb
    0x21fa4d3: mov    rdi,rbx
    0x21fa4d6: call   QWORD PTR [rax+0xf8]
    0x21fa4dc: mov    rdi,r14
    0x21fa4df: mov    esi,eax
    0x21fa4e1: call   1ec9e10 <GameCore::Definition::GoodyHutSubType::SetTurn(int)@plt>
    0x21fa4e6: mov    rax,QWORD PTR [rbx]
    0x21fa4e9: mov    esi,0xc
    0x21fa4ee: mov    rdi,rbx
    0x21fa4f1: call   QWORD PTR [rax+0xf0]
    0x21fa4f7: movzx  esi,al
    0x21fa4fa: mov    rdi,r14
    0x21fa4fd: call   1f31b30 <GameCore::Definition::GoodyHutSubType::SetIsUpgradeUnit(bool)@plt>
    0x21fa502: mov    rax,QWORD PTR [rbx]
    0x21fa505: mov    esi,0xd
    0x21fa50a: mov    rdi,rbx
    0x21fa50d: call   QWORD PTR [rax+0xf8]
    0x21fa513: mov    rdi,r14
    0x21fa516: mov    esi,eax
    0x21fa518: call   1f98ec0 <GameCore::Definition::GoodyHutSubType::SetWeight(int)@plt>
    0x21fa51d: mov    rax,r14
    0x21fa520: add    rsp,0x8
    0x21fa524: pop    rbx
    0x21fa525: pop    r14
    0x21fa527: ret
    0x21fa528: mov    rbx,rax
    0x21fa52b: mov    rdi,r14
    0x21fa52e: call   1e79f60 <operator delete(void*)@plt>
    0x21fa533: mov    rdi,rbx
    0x21fa536: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fa340);
}

// XP2 pending 0x21fa540
const char * GoodyHutSubTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fa540: lea    rax,[rip+0xc40f23]        # 2e3b46a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x584a>
    0x21fa547: ret
    */
    xp2::unimplemented(0x21fa540);
}

// XP2 pending 0x21fa550
const char * GoodyHutSubTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fa550: lea    rax,[rip+0xc40f39]        # 2e3b490 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5870>
    0x21fa557: ret
    */
    xp2::unimplemented(0x21fa550);
}

} // namespace xp2::GameCore::Definition
