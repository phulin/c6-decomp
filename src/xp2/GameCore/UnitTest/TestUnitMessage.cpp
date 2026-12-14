#include "xp2/GameCore/UnitTest/TestUnitMessage.hpp"

namespace xp2::GameCore::UnitTest {

// XP2 pending 0x2dcb370
TestUnitMessage::TestUnitMessage() {
    /* XP2 assembly
    0x2dcb370: push   rbx
    0x2dcb371: mov    rbx,rdi
    0x2dcb374: lea    rdx,[rip+0x1cfc79]        # 2f9aff4 <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x1b4>
    0x2dcb37b: mov    esi,0x4d2
    0x2dcb380: call   1f38d80 <GameCore::Messages::GenericUnitMessage::GenericUnitMessage(unsigned int, char const*)@plt>
    0x2dcb385: mov    rax,QWORD PTR [rip+0xd5190c]        # 3b1cc98 <vtable for GameCore::UnitTest::TestUnitMessage+0x18a30>
    0x2dcb38c: add    rax,0x10
    0x2dcb390: mov    QWORD PTR [rbx],rax
    0x2dcb393: pop    rbx
    0x2dcb394: ret
    */
    xp2::unimplemented(0x2dcb370);
}

// XP2 pending 0x2dcb3d0
TestUnitMessage::~TestUnitMessage() {
    /* XP2 assembly
    0x2dcb3d0: push   rbx
    0x2dcb3d1: mov    rbx,rdi
    0x2dcb3d4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2dcb3d9: mov    rdi,rbx
    0x2dcb3dc: pop    rbx
    0x2dcb3dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dcb3d0);
}

// XP2 pending 0x2dcb3f0
GameCore::Messages::BaseMessage * TestUnitMessage::CreateMessage() {
    /* XP2 assembly
    0x2dcb3f0: push   rbp
    0x2dcb3f1: push   r14
    0x2dcb3f3: push   rbx
    0x2dcb3f4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2dcb3f9: mov    ebp,eax
    0x2dcb3fb: lea    rdx,[rip+0x1cfc0c]        # 2f9b00e <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x1ce>
    0x2dcb402: mov    edi,0x28
    0x2dcb407: mov    ecx,0x3a
    0x2dcb40c: mov    r8d,0x33
    0x2dcb412: xor    r9d,r9d
    0x2dcb415: mov    esi,ebp
    0x2dcb417: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2dcb41c: mov    rbx,rax
    0x2dcb41f: mov    rdi,rbx
    0x2dcb422: call   1f45420 <GameCore::UnitTest::TestUnitMessage::TestUnitMessage()@plt>
    0x2dcb427: mov    rax,rbx
    0x2dcb42a: pop    rbx
    0x2dcb42b: pop    r14
    0x2dcb42d: pop    rbp
    0x2dcb42e: ret
    0x2dcb42f: mov    r14,rax
    0x2dcb432: lea    rdx,[rip+0x1cfbd5]        # 2f9b00e <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x1ce>
    0x2dcb439: mov    ecx,0x3a
    0x2dcb43e: mov    r8d,0x33
    0x2dcb444: xor    r9d,r9d
    0x2dcb447: mov    rdi,rbx
    0x2dcb44a: mov    esi,ebp
    0x2dcb44c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2dcb451: mov    rdi,r14
    0x2dcb454: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dcb3f0);
}

// XP2 pending 0x2dcb460
void TestUnitMessage::Execute() const {
    /* XP2 assembly
    0x2dcb460: push   r15
    0x2dcb462: push   r14
    0x2dcb464: push   r12
    0x2dcb466: push   rbx
    0x2dcb467: sub    rsp,0x258
    0x2dcb46e: mov    QWORD PTR [rsp+0x8],0x1
    0x2dcb477: mov    QWORD PTR [rsp+0x28],0x1
    0x2dcb480: lea    rdi,[rsp+0x8]
    0x2dcb485: lea    rsi,[rsp+0x28]
    0x2dcb48a: call   1e786c0 <Platform::GetLoggingOptions(unsigned long&, unsigned long&)@plt>
    0x2dcb48f: cmp    QWORD PTR [rsp+0x8],0x0
    0x2dcb495: je     2dcb5c8
    0x2dcb49b: call   1f3f790 <Platform::GetSecondsSinceEpoch()@plt>
    0x2dcb4a0: lea    rdi,[rsp+0x10]
    0x2dcb4a5: mov    rsi,rax
    0x2dcb4a8: call   1e78190 <Platform::LocalTimeFromEpoch(Platform::DateTime*, long)@plt>
    0x2dcb4ad: lea    rdi,[rip+0x1cfba6]        # 2f9b05a <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x21a>
    0x2dcb4b4: xor    eax,eax
    0x2dcb4b6: call   1e4df20 <Platform::vscprintf_dargs(char const*, ...)@plt>
    0x2dcb4bb: mov    r15d,eax
    0x2dcb4be: mov    ecx,DWORD PTR [rsp+0x10]
    0x2dcb4c2: mov    r8d,DWORD PTR [rsp+0x14]
    0x2dcb4c7: mov    r9d,DWORD PTR [rsp+0x18]
    0x2dcb4cc: mov    r10d,DWORD PTR [rsp+0x1c]
    0x2dcb4d1: mov    r11d,DWORD PTR [rsp+0x20]
    0x2dcb4d6: mov    ebx,DWORD PTR [rsp+0x24]
    0x2dcb4da: sub    rsp,0x8
    0x2dcb4de: lea    rdx,[rip+0x3184d]        # 2dfcd32 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x562>
    0x2dcb4e5: lea    rdi,[rsp+0x38]
    0x2dcb4ea: mov    esi,0x17
    0x2dcb4ef: mov    eax,0x0
    0x2dcb4f4: push   rbx
    0x2dcb4f5: push   r11
    0x2dcb4f7: push   r10
    0x2dcb4f9: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2dcb4fe: add    rsp,0x20
    0x2dcb502: mov    ebx,eax
    0x2dcb504: add    r15d,ebx
    0x2dcb507: cmp    r15d,0x118
    0x2dcb50e: jb     2dcb5f1
    0x2dcb514: lea    ebx,[r15+0x1]
    0x2dcb518: lea    r12,[rip+0x1cfaef]        # 2f9b00e <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x1ce>
    0x2dcb51f: mov    edx,0x3d
    0x2dcb524: mov    ecx,0x3
    0x2dcb529: xor    r8d,r8d
    0x2dcb52c: mov    rdi,rbx
    0x2dcb52f: mov    rsi,r12
    0x2dcb532: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2dcb537: mov    r14,rax
    0x2dcb53a: mov    edx,0x3d
    0x2dcb53f: mov    ecx,0x3
    0x2dcb544: xor    r8d,r8d
    0x2dcb547: mov    rdi,rbx
    0x2dcb54a: mov    rsi,r12
    0x2dcb54d: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2dcb552: mov    r12,rax
    0x2dcb555: xor    esi,esi
    0x2dcb557: mov    rdi,r14
    0x2dcb55a: mov    rdx,rbx
    0x2dcb55d: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2dcb562: xor    esi,esi
    0x2dcb564: mov    rdi,r12
    0x2dcb567: mov    rdx,rbx
    0x2dcb56a: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2dcb56f: mov    ebx,r15d
    0x2dcb572: lea    rdx,[rip+0x1cfae1]        # 2f9b05a <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x21a>
    0x2dcb579: xor    eax,eax
    0x2dcb57b: mov    rdi,r14
    0x2dcb57e: mov    rsi,rbx
    0x2dcb581: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2dcb586: lea    rsi,[rsp+0x30]
    0x2dcb58b: mov    rdi,r12
    0x2dcb58e: mov    rdx,rbx
    0x2dcb591: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2dcb596: mov    rdi,r12
    0x2dcb599: mov    rsi,r14
    0x2dcb59c: mov    rdx,rbx
    0x2dcb59f: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2dcb5a4: lea    rdi,[rip+0x31841]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2dcb5ab: mov    rsi,r12
    0x2dcb5ae: mov    edx,r15d
    0x2dcb5b1: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2dcb5b6: mov    rdi,r14
    0x2dcb5b9: call   1ecaec0 <Platform::Free(void*)@plt>
    0x2dcb5be: mov    rdi,r12
    0x2dcb5c1: call   1ecaec0 <Platform::Free(void*)@plt>
    0x2dcb5c6: jmp    2dcb638
    0x2dcb5c8: lea    rdx,[rip+0x1cfa8b]        # 2f9b05a <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x21a>
    0x2dcb5cf: lea    rbx,[rsp+0x30]
    0x2dcb5d4: mov    esi,0x117
    0x2dcb5d9: xor    eax,eax
    0x2dcb5db: mov    rdi,rbx
    0x2dcb5de: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2dcb5e3: lea    rdi,[rip+0x31802]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2dcb5ea: mov    rsi,rbx
    0x2dcb5ed: mov    edx,eax
    0x2dcb5ef: jmp    2dcb633
    0x2dcb5f1: lea    rdx,[rip+0x1cfa62]        # 2f9b05a <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x21a>
    0x2dcb5f8: lea    r14,[rsp+0x150]
    0x2dcb600: mov    esi,0x100
    0x2dcb605: xor    eax,eax
    0x2dcb607: mov    rdi,r14
    0x2dcb60a: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2dcb60f: mov    edx,0x117
    0x2dcb614: sub    edx,ebx
    0x2dcb616: lea    rbx,[rsp+0x30]
    0x2dcb61b: mov    rdi,rbx
    0x2dcb61e: mov    rsi,r14
    0x2dcb621: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2dcb626: lea    rdi,[rip+0x317bf]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2dcb62d: mov    rsi,rbx
    0x2dcb630: mov    edx,r15d
    0x2dcb633: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2dcb638: add    rsp,0x258
    0x2dcb63f: pop    rbx
    0x2dcb640: pop    r12
    0x2dcb642: pop    r14
    0x2dcb644: pop    r15
    0x2dcb646: ret
    */
    xp2::unimplemented(0x2dcb460);
}

} // namespace xp2::GameCore::UnitTest
