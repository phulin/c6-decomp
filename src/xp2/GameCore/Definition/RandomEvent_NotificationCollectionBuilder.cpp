#include "xp2/GameCore/Definition/RandomEvent_NotificationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2209590
GameCore::Definition::RandomEvent_Notification * RandomEvent_NotificationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209590: push   r15
    0x2209592: push   r14
    0x2209594: push   rbx
    0x2209595: sub    rsp,0x10
    0x2209599: mov    rbx,rdi
    0x220959c: mov    edi,0x58
    0x22095a1: call   1e72570 <operator new(unsigned long)@plt>
    0x22095a6: mov    r14,rax
    0x22095a9: xorps  xmm0,xmm0
    0x22095ac: movaps XMMWORD PTR [r14+0x40],xmm0
    0x22095b1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x22095b6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x22095bb: movaps XMMWORD PTR [r14+0x10],xmm0
    0x22095c0: movaps XMMWORD PTR [r14],xmm0
    0x22095c4: mov    QWORD PTR [r14+0x50],0x0
    0x22095cc: mov    rdi,r14
    0x22095cf: call   1fb8010 <GameCore::Definition::RandomEvent_Notification::RandomEvent_Notification()@plt>
    0x22095d4: mov    rax,QWORD PTR [rbx]
    0x22095d7: xor    esi,esi
    0x22095d9: mov    rdi,rbx
    0x22095dc: call   QWORD PTR [rax+0xf8]
    0x22095e2: mov    rdi,r14
    0x22095e5: mov    esi,eax
    0x22095e7: call   1ef72e0 <GameCore::Definition::RandomEvent_Notification::SetDatabaseRowId(int)@plt>
    0x22095ec: mov    rax,QWORD PTR [rbx]
    0x22095ef: mov    esi,0x1
    0x22095f4: mov    rdi,rbx
    0x22095f7: call   QWORD PTR [rax+0xd0]
    0x22095fd: cmp    eax,0x5
    0x2209600: jne    220961c
    0x2209602: mov    QWORD PTR [rsp],0x0
    0x220960a: lea    r15,[rsp+0x8]
    0x220960f: mov    rsi,rsp
    0x2209612: mov    rdi,r15
    0x2209615: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x220961a: jmp    2209640
    0x220961c: mov    rax,QWORD PTR [rbx]
    0x220961f: mov    esi,0x1
    0x2209624: mov    rdi,rbx
    0x2209627: call   QWORD PTR [rax+0xf8]
    0x220962d: mov    DWORD PTR [rsp],eax
    0x2209630: lea    r15,[rsp+0x8]
    0x2209635: mov    rsi,rsp
    0x2209638: mov    rdi,r15
    0x220963b: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2209640: mov    rdi,r14
    0x2209643: mov    rsi,r15
    0x2209646: call   1f548d0 <GameCore::Definition::RandomEvent_Notification::SetCompilationRadius(GameCore::Optional<int> const&)@plt>
    0x220964b: mov    rax,QWORD PTR [rbx]
    0x220964e: mov    esi,0x2
    0x2209653: mov    rdi,rbx
    0x2209656: call   QWORD PTR [rax+0xd0]
    0x220965c: cmp    eax,0x5
    0x220965f: jne    220967b
    0x2209661: mov    QWORD PTR [rsp],0x0
    0x2209669: lea    r15,[rsp+0x8]
    0x220966e: mov    rsi,rsp
    0x2209671: mov    rdi,r15
    0x2209674: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2209679: jmp    220969f
    0x220967b: mov    rax,QWORD PTR [rbx]
    0x220967e: mov    esi,0x2
    0x2209683: mov    rdi,rbx
    0x2209686: call   QWORD PTR [rax+0xf8]
    0x220968c: mov    DWORD PTR [rsp],eax
    0x220968f: lea    r15,[rsp+0x8]
    0x2209694: mov    rsi,rsp
    0x2209697: mov    rdi,r15
    0x220969a: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x220969f: mov    rdi,r14
    0x22096a2: mov    rsi,r15
    0x22096a5: call   1e60c60 <GameCore::Definition::RandomEvent_Notification::SetMaxTurn(GameCore::Optional<int> const&)@plt>
    0x22096aa: mov    rax,QWORD PTR [rbx]
    0x22096ad: mov    esi,0x3
    0x22096b2: mov    rdi,rbx
    0x22096b5: call   QWORD PTR [rax+0xd0]
    0x22096bb: cmp    eax,0x5
    0x22096be: jne    22096da
    0x22096c0: mov    QWORD PTR [rsp],0x0
    0x22096c8: lea    r15,[rsp+0x8]
    0x22096cd: mov    rsi,rsp
    0x22096d0: mov    rdi,r15
    0x22096d3: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x22096d8: jmp    22096fe
    0x22096da: mov    rax,QWORD PTR [rbx]
    0x22096dd: mov    esi,0x3
    0x22096e2: mov    rdi,rbx
    0x22096e5: call   QWORD PTR [rax+0xf8]
    0x22096eb: mov    DWORD PTR [rsp],eax
    0x22096ee: lea    r15,[rsp+0x8]
    0x22096f3: mov    rsi,rsp
    0x22096f6: mov    rdi,r15
    0x22096f9: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x22096fe: mov    rdi,r14
    0x2209701: mov    rsi,r15
    0x2209704: call   1e60c50 <GameCore::Definition::RandomEvent_Notification::SetMinTurn(GameCore::Optional<int> const&)@plt>
    0x2209709: mov    rax,QWORD PTR [rbx]
    0x220970c: mov    esi,0x4
    0x2209711: mov    rdi,rbx
    0x2209714: call   QWORD PTR [rax+0xe8]
    0x220971a: mov    rdi,r14
    0x220971d: mov    rsi,rax
    0x2209720: call   1e2d5b0 <GameCore::Definition::RandomEvent_Notification::SetNotificationType(char const*)@plt>
    0x2209725: mov    rax,QWORD PTR [rbx]
    0x2209728: mov    esi,0x5
    0x220972d: mov    rdi,rbx
    0x2209730: call   QWORD PTR [rax+0xe8]
    0x2209736: mov    rdi,r14
    0x2209739: mov    rsi,rax
    0x220973c: call   1ea2940 <GameCore::Definition::RandomEvent_Notification::SetRandomEventType(char const*)@plt>
    0x2209741: mov    rax,QWORD PTR [rbx]
    0x2209744: mov    esi,0x6
    0x2209749: mov    rdi,rbx
    0x220974c: call   QWORD PTR [rax+0xe8]
    0x2209752: mov    rdi,r14
    0x2209755: mov    rsi,rax
    0x2209758: call   1eab980 <GameCore::Definition::RandomEvent_Notification::SetSummary(char const*)@plt>
    0x220975d: mov    rax,QWORD PTR [rbx]
    0x2209760: mov    esi,0x7
    0x2209765: mov    rdi,rbx
    0x2209768: call   QWORD PTR [rax+0xe8]
    0x220976e: mov    rdi,r14
    0x2209771: mov    rsi,rax
    0x2209774: call   1e21a20 <GameCore::Definition::RandomEvent_Notification::SetTitle(char const*)@plt>
    0x2209779: mov    rax,r14
    0x220977c: add    rsp,0x10
    0x2209780: pop    rbx
    0x2209781: pop    r14
    0x2209783: pop    r15
    0x2209785: ret
    0x2209786: mov    rbx,rax
    0x2209789: mov    rdi,r14
    0x220978c: call   1e79f60 <operator delete(void*)@plt>
    0x2209791: mov    rdi,rbx
    0x2209794: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2209590);
}

// XP2 pending 0x22097a0
const char * RandomEvent_NotificationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22097a0: lea    rax,[rip+0xc369db]        # 2e40182 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa562>
    0x22097a7: ret
    */
    xp2::unimplemented(0x22097a0);
}

// XP2 pending 0x22097b0
const char * RandomEvent_NotificationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22097b0: lea    rax,[rip+0xc369fa]        # 2e401b1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa591>
    0x22097b7: ret
    */
    xp2::unimplemented(0x22097b0);
}

} // namespace xp2::GameCore::Definition
