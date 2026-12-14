#include "xp2/GameCore/WorldBuilder/Player/CommandSetCivic.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

// XP2 pending 0x2d6d5a0
CommandSetCivic::CommandSetCivic(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eType, int iProgress) {
    /* XP2 assembly
    0x2d6d5a0: push   rbp
    0x2d6d5a1: push   r14
    0x2d6d5a3: push   rbx
    0x2d6d5a4: mov    r14d,ecx
    0x2d6d5a7: mov    ebp,edx
    0x2d6d5a9: mov    rbx,rdi
    0x2d6d5ac: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6d5b1: mov    rax,QWORD PTR [rip+0xda2260]        # 3b0f818 <vtable for GameCore::WorldBuilder::Player::CommandSetCivic+0x170d0>
    0x2d6d5b8: add    rax,0x10
    0x2d6d5bc: mov    QWORD PTR [rbx],rax
    0x2d6d5bf: mov    DWORD PTR [rbx+0xc],ebp
    0x2d6d5c2: mov    DWORD PTR [rbx+0x10],r14d
    0x2d6d5c6: cmp    ebp,0xffffffff
    0x2d6d5c9: je     2d6d5fe
    0x2d6d5cb: mov    rdi,rbx
    0x2d6d5ce: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d5d3: test   rax,rax
    0x2d6d5d6: je     2d6d5fe
    0x2d6d5d8: mov    rdi,rax
    0x2d6d5db: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2d6d5e0: mov    rdi,rax
    0x2d6d5e3: mov    esi,ebp
    0x2d6d5e5: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x2d6d5ea: test   al,al
    0x2d6d5ec: je     2d6d5f7
    0x2d6d5ee: mov    DWORD PTR [rbx+0x14],0x64
    0x2d6d5f5: jmp    2d6d5fe
    0x2d6d5f7: mov    DWORD PTR [rbx+0x14],0xffffffff
    0x2d6d5fe: pop    rbx
    0x2d6d5ff: pop    r14
    0x2d6d601: pop    rbp
    0x2d6d602: ret
    0x2d6d603: mov    rbp,rax
    0x2d6d606: mov    rdi,rbx
    0x2d6d609: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6d60e: mov    rdi,rbp
    0x2d6d611: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6d5a0);
}

// XP2 pending 0x2d6d620
const char * CommandSetCivic::GetName() const {
    /* XP2 assembly
    0x2d6d620: lea    rax,[rip+0x21eee8]        # 2f8c50f <rapidjson::internal::Pow10(int)::e+0x9ff>
    0x2d6d627: ret
    */
    xp2::unimplemented(0x2d6d620);
}

// XP2 pending 0x2d6d630
bool CommandSetCivic::CanRedo() const {
    /* XP2 assembly
    0x2d6d630: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6d630);
}

// XP2 pending 0x2d6d640
bool CommandSetCivic::Redo() {
    /* XP2 assembly
    0x2d6d640: push   rbx
    0x2d6d641: mov    rbx,rdi
    0x2d6d644: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d649: test   rax,rax
    0x2d6d64c: je     2d6d67c
    0x2d6d64e: mov    rdi,rax
    0x2d6d651: call   1ebd660 <GameCore::Player::Instance::EditCulture()@plt>
    0x2d6d656: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d659: xor    edx,edx
    0x2d6d65b: cmp    DWORD PTR [rbx+0x10],0x0
    0x2d6d65f: setns  dl
    0x2d6d662: mov    rdi,rax
    0x2d6d665: call   1fb9668 <GameCore::Player::Culture::SetCivic(GameCore::CivicTypes, bool)@plt>
    0x2d6d66a: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d66d: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d670: mov    edx,DWORD PTR [rbx+0x10]
    0x2d6d673: call   1f9c360 <GameCore::WorldBuilder::Player::Manager::OnPlayerCivicEdited(GameCore::PlayerTypes, GameCore::CivicTypes, int)@plt>
    0x2d6d678: mov    al,0x1
    0x2d6d67a: jmp    2d6d67e
    0x2d6d67c: xor    eax,eax
    0x2d6d67e: pop    rbx
    0x2d6d67f: ret
    */
    xp2::unimplemented(0x2d6d640);
}

// XP2 pending 0x2d6d730
bool CommandSetCivic::CanUndo() const {
    /* XP2 assembly
    0x2d6d730: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6d730);
}

// XP2 pending 0x2d6d740
bool CommandSetCivic::Undo() {
    /* XP2 assembly
    0x2d6d740: push   rbx
    0x2d6d741: mov    rbx,rdi
    0x2d6d744: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d749: test   rax,rax
    0x2d6d74c: je     2d6d77c
    0x2d6d74e: mov    rdi,rax
    0x2d6d751: call   1ebd660 <GameCore::Player::Instance::EditCulture()@plt>
    0x2d6d756: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d759: xor    edx,edx
    0x2d6d75b: cmp    DWORD PTR [rbx+0x14],0x0
    0x2d6d75f: setns  dl
    0x2d6d762: mov    rdi,rax
    0x2d6d765: call   1fb9668 <GameCore::Player::Culture::SetCivic(GameCore::CivicTypes, bool)@plt>
    0x2d6d76a: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d76d: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d770: mov    edx,DWORD PTR [rbx+0x14]
    0x2d6d773: call   1f9c360 <GameCore::WorldBuilder::Player::Manager::OnPlayerCivicEdited(GameCore::PlayerTypes, GameCore::CivicTypes, int)@plt>
    0x2d6d778: mov    al,0x1
    0x2d6d77a: jmp    2d6d77e
    0x2d6d77c: xor    eax,eax
    0x2d6d77e: pop    rbx
    0x2d6d77f: ret
    */
    xp2::unimplemented(0x2d6d740);
}

// XP2 pending 0x2d6d780
bool CommandSetCivic::IsValid() const {
    /* XP2 assembly
    0x2d6d780: push   rbx
    0x2d6d781: mov    rbx,rdi
    0x2d6d784: cmp    DWORD PTR [rbx+0xc],0xffffffff
    0x2d6d788: je     2d6d7a0
    0x2d6d78a: mov    rdi,rbx
    0x2d6d78d: call   1e7ec80 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayer() const@plt>
    0x2d6d792: test   al,al
    0x2d6d794: je     2d6d7a0
    0x2d6d796: mov    ecx,DWORD PTR [rbx+0x10]
    0x2d6d799: mov    al,0x1
    0x2d6d79b: cmp    ecx,DWORD PTR [rbx+0x14]
    0x2d6d79e: jne    2d6d7a2
    0x2d6d7a0: xor    eax,eax
    0x2d6d7a2: pop    rbx
    0x2d6d7a3: ret
    */
    xp2::unimplemented(0x2d6d780);
}

// XP2 pending 0x2d6e950
CommandSetCivic::~CommandSetCivic() {
    /* XP2 assembly
    0x2d6e950: push   rbx
    0x2d6e951: mov    rbx,rdi
    0x2d6e954: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e959: mov    rdi,rbx
    0x2d6e95c: pop    rbx
    0x2d6e95d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d6e950);
}

// XP2 pending 0x2d6e970
unsigned int CommandSetCivic::GetType() const {
    /* XP2 assembly
    0x2d6e970: mov    eax,0xf543f566
    0x2d6e975: ret
    */
    xp2::unimplemented(0x2d6e970);
}

} // namespace xp2::GameCore::WorldBuilder::Player
