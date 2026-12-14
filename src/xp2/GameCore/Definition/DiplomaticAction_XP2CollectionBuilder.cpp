#include "xp2/GameCore/Definition/DiplomaticAction_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f3120
GameCore::Definition::DiplomaticAction_XP2 * DiplomaticAction_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3120: push   r14
    0x21f3122: push   rbx
    0x21f3123: push   rax
    0x21f3124: mov    rbx,rdi
    0x21f3127: mov    edi,0x60
    0x21f312c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3131: mov    r14,rax
    0x21f3134: xorps  xmm0,xmm0
    0x21f3137: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f313c: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f3141: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f3146: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f314b: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f3150: movaps XMMWORD PTR [r14],xmm0
    0x21f3154: mov    rdi,r14
    0x21f3157: call   1f341c0 <GameCore::Definition::DiplomaticAction_XP2::DiplomaticAction_XP2()@plt>
    0x21f315c: mov    rax,QWORD PTR [rbx]
    0x21f315f: xor    esi,esi
    0x21f3161: mov    rdi,rbx
    0x21f3164: call   QWORD PTR [rax+0xf8]
    0x21f316a: mov    rdi,r14
    0x21f316d: mov    esi,eax
    0x21f316f: call   1ead620 <GameCore::Definition::DiplomaticAction_XP2::SetDatabaseRowId(int)@plt>
    0x21f3174: mov    rax,QWORD PTR [rbx]
    0x21f3177: mov    esi,0x1
    0x21f317c: mov    rdi,rbx
    0x21f317f: call   QWORD PTR [rax+0xe8]
    0x21f3185: mov    rdi,r14
    0x21f3188: mov    rsi,rax
    0x21f318b: call   1ea6410 <GameCore::Definition::DiplomaticAction_XP2::SetDiplomaticActionType(char const*)@plt>
    0x21f3190: mov    rax,QWORD PTR [rbx]
    0x21f3193: mov    esi,0x2
    0x21f3198: mov    rdi,rbx
    0x21f319b: call   QWORD PTR [rax+0xf8]
    0x21f31a1: mov    rdi,r14
    0x21f31a4: mov    esi,eax
    0x21f31a6: call   1f31e80 <GameCore::Definition::DiplomaticAction_XP2::SetFavorCost(int)@plt>
    0x21f31ab: mov    rax,QWORD PTR [rbx]
    0x21f31ae: mov    esi,0x3
    0x21f31b3: mov    rdi,rbx
    0x21f31b6: call   QWORD PTR [rax+0xf8]
    0x21f31bc: mov    rdi,r14
    0x21f31bf: mov    esi,eax
    0x21f31c1: call   1e0a880 <GameCore::Definition::DiplomaticAction_XP2::SetGrievanceCost(int)@plt>
    0x21f31c6: mov    rax,QWORD PTR [rbx]
    0x21f31c9: mov    esi,0x4
    0x21f31ce: mov    rdi,rbx
    0x21f31d1: call   QWORD PTR [rax+0xf8]
    0x21f31d7: mov    rdi,r14
    0x21f31da: mov    esi,eax
    0x21f31dc: call   1e7c700 <GameCore::Definition::DiplomaticAction_XP2::SetGrievancesForRefusal(int)@plt>
    0x21f31e1: mov    rax,QWORD PTR [rbx]
    0x21f31e4: mov    esi,0x5
    0x21f31e9: mov    rdi,rbx
    0x21f31ec: call   QWORD PTR [rax+0xf8]
    0x21f31f2: mov    rdi,r14
    0x21f31f5: mov    esi,eax
    0x21f31f7: call   1ee60b0 <GameCore::Definition::DiplomaticAction_XP2::SetGrievancesPerIncursion(int)@plt>
    0x21f31fc: mov    rax,QWORD PTR [rbx]
    0x21f31ff: mov    esi,0x6
    0x21f3204: mov    rdi,rbx
    0x21f3207: call   QWORD PTR [rax+0xd0]
    0x21f320d: cmp    eax,0x5
    0x21f3210: jne    21f3219
    0x21f3212: xor    esi,esi
    0x21f3214: mov    rdi,r14
    0x21f3217: jmp    21f3230
    0x21f3219: mov    rax,QWORD PTR [rbx]
    0x21f321c: mov    esi,0x6
    0x21f3221: mov    rdi,rbx
    0x21f3224: call   QWORD PTR [rax+0xe8]
    0x21f322a: mov    rdi,r14
    0x21f322d: mov    rsi,rax
    0x21f3230: call   1e3e680 <GameCore::Definition::DiplomaticAction_XP2::SetPromiseType(char const*)@plt>
    0x21f3235: mov    rax,QWORD PTR [rbx]
    0x21f3238: mov    esi,0x7
    0x21f323d: mov    rdi,rbx
    0x21f3240: call   QWORD PTR [rax+0xd0]
    0x21f3246: cmp    eax,0x5
    0x21f3249: jne    21f3252
    0x21f324b: xor    esi,esi
    0x21f324d: mov    rdi,r14
    0x21f3250: jmp    21f3269
    0x21f3252: mov    rax,QWORD PTR [rbx]
    0x21f3255: mov    esi,0x7
    0x21f325a: mov    rdi,rbx
    0x21f325d: call   QWORD PTR [rax+0xe8]
    0x21f3263: mov    rdi,r14
    0x21f3266: mov    rsi,rax
    0x21f3269: call   1efe760 <GameCore::Definition::DiplomaticAction_XP2::SetRequiredPromise(char const*)@plt>
    0x21f326e: mov    rax,r14
    0x21f3271: add    rsp,0x8
    0x21f3275: pop    rbx
    0x21f3276: pop    r14
    0x21f3278: ret
    0x21f3279: mov    rbx,rax
    0x21f327c: mov    rdi,r14
    0x21f327f: call   1e79f60 <operator delete(void*)@plt>
    0x21f3284: mov    rdi,rbx
    0x21f3287: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f3120);
}

// XP2 pending 0x21f3290
const char * DiplomaticAction_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3290: lea    rax,[rip+0xc45e53]        # 2e390ea <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x34ca>
    0x21f3297: ret
    */
    xp2::unimplemented(0x21f3290);
}

// XP2 pending 0x21f32a0
const char * DiplomaticAction_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f32a0: lea    rax,[rip+0xc45e6e]        # 2e39115 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x34f5>
    0x21f32a7: ret
    */
    xp2::unimplemented(0x21f32a0);
}

} // namespace xp2::GameCore::Definition
