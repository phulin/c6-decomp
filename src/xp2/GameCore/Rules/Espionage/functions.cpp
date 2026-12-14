#include "xp2/GameCore/Rules/Espionage/functions.hpp"

namespace xp2::GameCore::Rules::Espionage {

// XP2 pending 0x2be61f0
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2be61f0: push   rbp
    0x2be61f1: push   r14
    0x2be61f3: push   rbx
    0x2be61f4: cmp    QWORD PTR [rip+0x102058c],0x0        # 3c06788 <GameCore::Rules::Espionage::ms_pkInstance>
    0x2be61fc: jne    2be6238
    0x2be61fe: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2be6203: mov    ebp,eax
    0x2be6205: lea    rdx,[rip+0x387320]        # 2f6d52c <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x2c>
    0x2be620c: mov    edi,0x10
    0x2be6211: mov    ecx,0x33
    0x2be6216: mov    r8d,0x33
    0x2be621c: xor    r9d,r9d
    0x2be621f: mov    esi,ebp
    0x2be6221: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2be6226: mov    rbx,rax
    0x2be6229: mov    rdi,rbx
    0x2be622c: call   1f242b0 <GameCore::Rules::Espionage::Instance::Instance()@plt>
    0x2be6231: mov    QWORD PTR [rip+0x1020550],rbx        # 3c06788 <GameCore::Rules::Espionage::ms_pkInstance>
    0x2be6238: mov    rax,QWORD PTR [rip+0x1020549]        # 3c06788 <GameCore::Rules::Espionage::ms_pkInstance>
    0x2be623f: pop    rbx
    0x2be6240: pop    r14
    0x2be6242: pop    rbp
    0x2be6243: ret
    0x2be6244: mov    r14,rax
    0x2be6247: lea    rdx,[rip+0x3872de]        # 2f6d52c <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x2c>
    0x2be624e: mov    ecx,0x33
    0x2be6253: mov    r8d,0x33
    0x2be6259: xor    r9d,r9d
    0x2be625c: mov    rdi,rbx
    0x2be625f: mov    esi,ebp
    0x2be6261: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2be6266: mov    rdi,r14
    0x2be6269: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2be61f0);
}

// XP2 pending 0x2be7fc0
void AddCityName(xp2::Type<"Localization::String"> & szSummary, const GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x2be7fc0: push   rbx
    0x2be7fc1: sub    rsp,0x100
    0x2be7fc8: mov    rbx,rdi
    0x2be7fcb: test   rsi,rsi
    0x2be7fce: je     2be7fe6
    0x2be7fd0: mov    rax,QWORD PTR [rsi]
    0x2be7fd3: mov    rdi,rsi
    0x2be7fd6: call   QWORD PTR [rax+0x30]
    0x2be7fd9: mov    rdi,rbx
    0x2be7fdc: mov    rsi,rax
    0x2be7fdf: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2be7fe4: jmp    2be803a
    0x2be7fe6: mov    rdi,rsp
    0x2be7fe9: call   1eeb740 <Localization::String::String()@plt>
    0x2be7fee: lea    rsi,[rip+0x385a73]        # 2f6da68 <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x568>
    0x2be7ff5: lea    rdi,[rsp+0x80]
    0x2be7ffd: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be8002: mov    rdi,rsp
    0x2be8005: lea    rsi,[rsp+0x80]
    0x2be800d: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be8012: lea    rdi,[rsp+0x80]
    0x2be801a: call   1e2f960 <Localization::String::~String()@plt>
    0x2be801f: mov    rdi,rsp
    0x2be8022: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2be8027: mov    rdi,rbx
    0x2be802a: mov    rsi,rax
    0x2be802d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2be8032: mov    rdi,rsp
    0x2be8035: call   1e2f960 <Localization::String::~String()@plt>
    0x2be803a: add    rsp,0x100
    0x2be8041: pop    rbx
    0x2be8042: ret
    0x2be8043: mov    rbx,rax
    0x2be8046: lea    rdi,[rsp+0x80]
    0x2be804e: call   1e2f960 <Localization::String::~String()@plt>
    0x2be8053: jmp    2be805a
    0x2be8055: jmp    2be8057
    0x2be8057: mov    rbx,rax
    0x2be805a: mov    rdi,rsp
    0x2be805d: call   1e2f960 <Localization::String::~String()@plt>
    0x2be8062: mov    rdi,rbx
    0x2be8065: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2be7fc0);
}

} // namespace xp2::GameCore::Rules::Espionage
