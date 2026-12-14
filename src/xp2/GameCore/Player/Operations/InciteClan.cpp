#include "xp2/GameCore/Player/Operations/InciteClan.hpp"

namespace xp2::GameCore::Player::Operations {

// XP2 pending 0x26a5fc0
xp2::Type<"Localization::String"> InciteClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const {
    /* XP2 assembly
    0x26a5fc0: push   rbp
    0x26a5fc1: push   r15
    0x26a5fc3: push   r14
    0x26a5fc5: push   r13
    0x26a5fc7: push   r12
    0x26a5fc9: push   rbx
    0x26a5fca: push   rax
    0x26a5fcb: mov    r12d,ecx
    0x26a5fce: mov    rbx,rdx
    0x26a5fd1: mov    r13,rsi
    0x26a5fd4: mov    r15,rdi
    0x26a5fd7: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26a5fdc: mov    rdi,rax
    0x26a5fdf: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x26a5fe4: mov    r14,rax
    0x26a5fe7: mov    edx,DWORD PTR [r13+0x8]
    0x26a5feb: mov    rdi,r14
    0x26a5fee: mov    rsi,rbx
    0x26a5ff1: call   1ed5ef0 <GameCore::Barbarian::ClansManager::GetOperationInterval(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a5ff6: mov    DWORD PTR [rsp+0x4],eax
    0x26a5ffa: mov    edx,DWORD PTR [r13+0x8]
    0x26a5ffe: mov    rdi,r14
    0x26a6001: mov    rsi,rbx
    0x26a6004: call   1ea2790 <GameCore::Barbarian::ClansManager::GetOperationConversionPointChange(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a6009: mov    ebp,eax
    0x26a600b: neg    ebp
    0x26a600d: cmovl  ebp,eax
    0x26a6010: cmp    r12d,0xffffffff
    0x26a6014: je     26a6088
    0x26a6016: mov    rdi,rbx
    0x26a6019: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x26a601e: mov    edx,DWORD PTR [r13+0xc]
    0x26a6022: mov    rdi,r14
    0x26a6025: mov    esi,eax
    0x26a6027: mov    ecx,r12d
    0x26a602a: call   1eecd70 <GameCore::Barbarian::ClansManager::GetInciteClanGoldCost(int, GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x26a602f: mov    ebx,eax
    0x26a6031: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x26a6036: mov    rdi,rax
    0x26a6039: mov    esi,r12d
    0x26a603c: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x26a6041: mov    r14,rax
    0x26a6044: lea    rsi,[rip+0x85d0cc]        # 2f03117 <typeinfo name for GameCore::Player::Operations::HireClan+0x87>
    0x26a604b: mov    rdi,r15
    0x26a604e: call   1f58800 <Localization::String::String(char const*)@plt>
    0x26a6053: mov    rdi,r15
    0x26a6056: mov    esi,ebx
    0x26a6058: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a605d: mov    rdi,r15
    0x26a6060: mov    esi,ebp
    0x26a6062: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a6067: mov    rdi,r15
    0x26a606a: mov    esi,DWORD PTR [rsp+0x4]
    0x26a606e: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a6073: mov    rdi,r14
    0x26a6076: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x26a607b: mov    rdi,r15
    0x26a607e: mov    rsi,rax
    0x26a6081: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x26a6086: jmp    26a60ad
    0x26a6088: lea    rsi,[rip+0x85d0b4]        # 2f03143 <typeinfo name for GameCore::Player::Operations::HireClan+0xb3>
    0x26a608f: mov    rdi,r15
    0x26a6092: call   1f58800 <Localization::String::String(char const*)@plt>
    0x26a6097: mov    rdi,r15
    0x26a609a: mov    esi,ebp
    0x26a609c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a60a1: mov    rdi,r15
    0x26a60a4: mov    esi,DWORD PTR [rsp+0x4]
    0x26a60a8: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a60ad: mov    rax,r15
    0x26a60b0: add    rsp,0x8
    0x26a60b4: pop    rbx
    0x26a60b5: pop    r12
    0x26a60b7: pop    r13
    0x26a60b9: pop    r14
    0x26a60bb: pop    r15
    0x26a60bd: pop    rbp
    0x26a60be: ret
    0x26a60bf: jmp    26a60c1
    0x26a60c1: mov    rbx,rax
    0x26a60c4: mov    rdi,r15
    0x26a60c7: call   1e2f960 <Localization::String::~String()@plt>
    0x26a60cc: mov    rdi,rbx
    0x26a60cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26a5fc0);
}

// XP2 pending 0x26a60e0
bool InciteClan::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x26a60e0: mov    al,0x1
    0x26a60e2: ret
    */
    xp2::unimplemented(0x26a60e0);
}

// XP2 pending 0x26a60f0
bool InciteClan::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x26a60f0: mov    al,0x1
    0x26a60f2: ret
    */
    xp2::unimplemented(0x26a60f0);
}

// XP2 pending 0x26a6230
InciteClan::~InciteClan() {
    /* XP2 assembly
    0x26a6230: push   rbx
    0x26a6231: mov    rbx,rdi
    0x26a6234: call   1f18cf0 <GameCore::Player::Operations::BaseHandler::~BaseHandler()@plt>
    0x26a6239: mov    rdi,rbx
    0x26a623c: pop    rbx
    0x26a623d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x26a6230);
}

} // namespace xp2::GameCore::Player::Operations
