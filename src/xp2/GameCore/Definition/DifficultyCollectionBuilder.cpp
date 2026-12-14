#include "xp2/GameCore/Definition/DifficultyCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f22e0
GameCore::Definition::Difficulty * DifficultyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f22e0: push   r14
    0x21f22e2: push   rbx
    0x21f22e3: push   rax
    0x21f22e4: mov    r14,rdi
    0x21f22e7: mov    edi,0x30
    0x21f22ec: call   1e72570 <operator new(unsigned long)@plt>
    0x21f22f1: mov    rbx,rax
    0x21f22f4: xorps  xmm0,xmm0
    0x21f22f7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f22fb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f22ff: movaps XMMWORD PTR [rbx],xmm0
    0x21f2302: mov    rdi,rbx
    0x21f2305: call   1f92380 <GameCore::Definition::Difficulty::Difficulty()@plt>
    0x21f230a: mov    rax,QWORD PTR [r14]
    0x21f230d: xor    esi,esi
    0x21f230f: mov    rdi,r14
    0x21f2312: call   QWORD PTR [rax+0xf8]
    0x21f2318: mov    rdi,rbx
    0x21f231b: mov    esi,eax
    0x21f231d: call   1e503c0 <GameCore::Definition::Difficulty::SetDatabaseRowId(int)@plt>
    0x21f2322: mov    rax,QWORD PTR [r14]
    0x21f2325: mov    esi,0x1
    0x21f232a: mov    rdi,r14
    0x21f232d: call   QWORD PTR [rax+0xe8]
    0x21f2333: mov    rdi,rbx
    0x21f2336: mov    rsi,rax
    0x21f2339: call   1e4c920 <GameCore::Definition::Difficulty::SetDifficultyType(char const*)@plt>
    0x21f233e: mov    rax,QWORD PTR [r14]
    0x21f2341: mov    esi,0x2
    0x21f2346: mov    rdi,r14
    0x21f2349: call   QWORD PTR [rax+0xe8]
    0x21f234f: mov    rdi,rbx
    0x21f2352: mov    rsi,rax
    0x21f2355: call   1e806d0 <GameCore::Definition::Difficulty::SetName(char const*)@plt>
    0x21f235a: mov    rax,rbx
    0x21f235d: add    rsp,0x8
    0x21f2361: pop    rbx
    0x21f2362: pop    r14
    0x21f2364: ret
    0x21f2365: mov    r14,rax
    0x21f2368: mov    rdi,rbx
    0x21f236b: call   1e79f60 <operator delete(void*)@plt>
    0x21f2370: mov    rdi,r14
    0x21f2373: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f22e0);
}

// XP2 pending 0x21f2380
const char * DifficultyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f2380: lea    rax,[rip+0xc468e1]        # 2e38c68 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3048>
    0x21f2387: ret
    */
    xp2::unimplemented(0x21f2380);
}

// XP2 pending 0x21f2390
const char * DifficultyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f2390: lea    rax,[rip+0xc468f3]        # 2e38c8a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x306a>
    0x21f2397: ret
    */
    xp2::unimplemented(0x21f2390);
}

} // namespace xp2::GameCore::Definition
