#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "Simulation/ActiveRule.hpp"

namespace GameCore::Rules::Espionage {

// Linux XP2 RVA 0x2be61f0
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot) {
    return Simulation::Components::CreateRule<Simulation::SpyOperations::EspionageRules>(slot);
}

// XP2 pending 0x2be7fc0
void AddCityName(Localization::String & szSummary, const GameCore::City::Instance * pkCity) {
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

} // namespace GameCore::Rules::Espionage
