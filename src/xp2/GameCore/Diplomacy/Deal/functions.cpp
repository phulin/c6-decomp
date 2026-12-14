#include "xp2/GameCore/Diplomacy/Deal/functions.hpp"

namespace xp2::GameCore::Diplomacy::Deal {

// XP2 pending 0x2c75a60
void Test() {
    /* XP2 assembly
    0x2c75a60: push   rbp
    0x2c75a61: push   rbx
    0x2c75a62: push   rax
    0x2c75a63: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2c75a68: mov    rdi,rax
    0x2c75a6b: call   1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x2c75a70: mov    ebp,eax
    0x2c75a72: xor    edi,edi
    0x2c75a74: mov    edx,0x1
    0x2c75a79: mov    esi,ebp
    0x2c75a7b: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2c75a80: mov    rbx,rax
    0x2c75a83: test   rbx,rbx
    0x2c75a86: je     2c75acc
    0x2c75a88: mov    rdi,rbx
    0x2c75a8b: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x2c75a90: mov    esi,0x5eb0df7
    0x2c75a95: mov    rdi,rbx
    0x2c75a98: call   1e795a0 <GameCore::Diplomacy::Deal::Instance::AddItem(GameCore::Diplomacy::Deal::Item::Types)@plt>
    0x2c75a9d: test   rax,rax
    0x2c75aa0: je     2c75ab0
    0x2c75aa2: mov    rcx,QWORD PTR [rax]
    0x2c75aa5: mov    esi,0x64
    0x2c75aaa: mov    rdi,rax
    0x2c75aad: call   QWORD PTR [rcx+0x40]
    0x2c75ab0: mov    edi,0x4
    0x2c75ab5: mov    edx,0x1
    0x2c75aba: xor    ecx,ecx
    0x2c75abc: xor    r8d,r8d
    0x2c75abf: mov    esi,ebp
    0x2c75ac1: add    rsp,0x8
    0x2c75ac5: pop    rbx
    0x2c75ac6: pop    rbp
    0x2c75ac7: jmp    1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x2c75acc: add    rsp,0x8
    0x2c75ad0: pop    rbx
    0x2c75ad1: pop    rbp
    0x2c75ad2: ret
    */
    xp2::unimplemented(0x2c75a60);
}

} // namespace xp2::GameCore::Diplomacy::Deal
