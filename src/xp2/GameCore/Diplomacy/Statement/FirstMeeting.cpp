#include "xp2/GameCore/Diplomacy/Statement/FirstMeeting.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x291a180
bool FirstMeeting::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x291a180: push   r15
    0x291a182: push   r14
    0x291a184: push   r12
    0x291a186: push   rbx
    0x291a187: sub    rsp,0x88
    0x291a18e: mov    r15,rdx
    0x291a191: mov    rbx,rsi
    0x291a194: mov    r14,rdi
    0x291a197: lea    rsi,[rip+0x6161ca]        # 2f30368 <typeinfo name for GameCore::Diplomacy::Statement::Embassy+0x28>
    0x291a19e: lea    r12,[rsp+0x8]
    0x291a1a3: mov    rdi,r12
    0x291a1a6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x291a1ab: mov    rdi,rbx
    0x291a1ae: mov    rsi,r12
    0x291a1b1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x291a1b6: lea    rdi,[rsp+0x8]
    0x291a1bb: call   1e2f960 <Localization::String::~String()@plt>
    0x291a1c0: lea    rsi,[rip+0x6161d7]        # 2f3039e <typeinfo name for GameCore::Diplomacy::Statement::Embassy+0x5e>
    0x291a1c7: lea    rbx,[rsp+0x8]
    0x291a1cc: mov    rdi,rbx
    0x291a1cf: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x291a1d4: mov    rdi,r15
    0x291a1d7: mov    rsi,rbx
    0x291a1da: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x291a1df: lea    rdi,[rsp+0x8]
    0x291a1e4: call   1e2f960 <Localization::String::~String()@plt>
    0x291a1e9: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x291a1ee: mov    rbx,rax
    0x291a1f1: mov    rdi,r14
    0x291a1f4: call   1f70bb0 <GameCore::Diplomacy::Statement::Instance::GetFromPlayer() const@plt>
    0x291a1f9: mov    rdi,rbx
    0x291a1fc: mov    esi,eax
    0x291a1fe: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x291a203: mov    rdi,rax
    0x291a206: call   1fb9280 <GameCore::Configuration::Player::Instance::GetCivilizationDescription() const@plt>
    0x291a20b: mov    rdi,r15
    0x291a20e: mov    rsi,rax
    0x291a211: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x291a216: mov    al,0x1
    0x291a218: add    rsp,0x88
    0x291a21f: pop    rbx
    0x291a220: pop    r12
    0x291a222: pop    r14
    0x291a224: pop    r15
    0x291a226: ret
    0x291a227: jmp    291a229
    0x291a229: mov    rbx,rax
    0x291a22c: lea    rdi,[rsp+0x8]
    0x291a231: call   1e2f960 <Localization::String::~String()@plt>
    0x291a236: mov    rdi,rbx
    0x291a239: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x291a180);
}

// XP2 pending 0x291a3a0
FirstMeeting::~FirstMeeting() {
    /* XP2 assembly
    0x291a3a0: push   rbx
    0x291a3a1: mov    rbx,rdi
    0x291a3a4: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x291a3a9: mov    rdi,rbx
    0x291a3ac: pop    rbx
    0x291a3ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x291a3a0);
}

} // namespace xp2::GameCore::Diplomacy::Statement
