#include "GameCore/DatabaseLogger.hpp"

namespace GameCore {

// XP2 pending 0x2d32960
// XP2 pending 0x2d32970
void DatabaseLogger::Destruct() {
    /* XP2 assembly
    0x2d32960: jmp    1f7f4e0 <Database::IDatabaseLogger::~IDatabaseLogger()@plt>
    */
    /* XP2 assembly
    0x2d32970: push   rbx
    0x2d32971: mov    rbx,rdi
    0x2d32974: call   1f6ff60 <GameCore::DatabaseLogger::~DatabaseLogger()@plt>
    0x2d32979: mov    rdi,rbx
    0x2d3297c: pop    rbx
    0x2d3297d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d32960);
}

// XP2 pending 0x2d32990
void DatabaseLogger::Log(const char * szMessage, Database::LogTypes eType) {
    /* XP2 assembly
    0x2d32990: push   rbp
    0x2d32991: push   r14
    0x2d32993: push   rbx
    0x2d32994: mov    ebp,edx
    0x2d32996: mov    r14,rsi
    0x2d32999: mov    rbx,rdi
    0x2d3299c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2d329a1: mov    rcx,QWORD PTR [rax]
    0x2d329a4: mov    esi,0xd1c6135
    0x2d329a9: mov    rdi,rax
    0x2d329ac: call   QWORD PTR [rcx+0x48]
    0x2d329af: mov    rdi,rax
    0x2d329b2: test   rdi,rdi
    0x2d329b5: je     2d329e0
    0x2d329b7: test   ebp,ebp
    0x2d329b9: je     2d329e5
    0x2d329bb: cmp    ebp,0x2
    0x2d329be: je     2d32a03
    0x2d329c0: cmp    ebp,0x1
    0x2d329c3: jne    2d329e0
    0x2d329c5: mov    rax,QWORD PTR [rdi]
    0x2d329c8: mov    r9,QWORD PTR [rax+0x10]
    0x2d329cc: mov    rdx,QWORD PTR [rbx+0x8]
    0x2d329d0: lea    rsi,[rip+0x2549f9]        # 2f873d0 <typeinfo name for Platform::HeapAllocator<19, 0>+0x60>
    0x2d329d7: lea    rcx,[rip+0x2549fd]        # 2f873db <typeinfo name for Platform::HeapAllocator<19, 0>+0x6b>
    0x2d329de: jmp    2d32a1c
    0x2d329e0: pop    rbx
    0x2d329e1: pop    r14
    0x2d329e3: pop    rbp
    0x2d329e4: ret
    0x2d329e5: mov    rax,QWORD PTR [rdi]
    0x2d329e8: mov    r8,QWORD PTR [rax+0x10]
    0x2d329ec: mov    rdx,QWORD PTR [rbx+0x8]
    0x2d329f0: lea    rsi,[rip+0x2549ed]        # 2f873e4 <typeinfo name for Platform::HeapAllocator<19, 0>+0x74>
    0x2d329f7: xor    eax,eax
    0x2d329f9: mov    rcx,r14
    0x2d329fc: pop    rbx
    0x2d329fd: pop    r14
    0x2d329ff: pop    rbp
    0x2d32a00: jmp    r8
    0x2d32a03: mov    rax,QWORD PTR [rdi]
    0x2d32a06: mov    r9,QWORD PTR [rax+0x10]
    0x2d32a0a: mov    rdx,QWORD PTR [rbx+0x8]
    0x2d32a0e: lea    rsi,[rip+0x2549bb]        # 2f873d0 <typeinfo name for Platform::HeapAllocator<19, 0>+0x60>
    0x2d32a15: lea    rcx,[rip+0x20585a]        # 2f38276 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6d6>
    0x2d32a1c: xor    eax,eax
    0x2d32a1e: mov    r8,r14
    0x2d32a21: pop    rbx
    0x2d32a22: pop    r14
    0x2d32a24: pop    rbp
    0x2d32a25: jmp    r9
    */
    ::xp2::unimplemented(0x2d32990);
}

// Linux XP2 RVA 0x2d328e0
DatabaseLogger::DatabaseLogger(Logging& logging, const char* name) {
    logging.register_file(0x0d1c6135, L"Database.log", 5, false);
    logging.enable(0x0d1c6135, true);
    context = name;
}

} // namespace GameCore
