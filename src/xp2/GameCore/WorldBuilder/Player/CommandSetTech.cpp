#include "xp2/GameCore/WorldBuilder/Player/CommandSetTech.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

// XP2 pending 0x2d6d390
CommandSetTech::CommandSetTech(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eType, int iProgress) {
    /* XP2 assembly
    0x2d6d390: push   rbp
    0x2d6d391: push   r14
    0x2d6d393: push   rbx
    0x2d6d394: mov    r14d,ecx
    0x2d6d397: mov    ebp,edx
    0x2d6d399: mov    rbx,rdi
    0x2d6d39c: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6d3a1: mov    rax,QWORD PTR [rip+0xdb2b18]        # 3b1fec0 <vtable for GameCore::WorldBuilder::Player::CommandSetTech+0x277d0>
    0x2d6d3a8: add    rax,0x10
    0x2d6d3ac: mov    QWORD PTR [rbx],rax
    0x2d6d3af: mov    DWORD PTR [rbx+0xc],ebp
    0x2d6d3b2: mov    DWORD PTR [rbx+0x10],r14d
    0x2d6d3b6: cmp    ebp,0xffffffff
    0x2d6d3b9: je     2d6d3ee
    0x2d6d3bb: mov    rdi,rbx
    0x2d6d3be: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d3c3: test   rax,rax
    0x2d6d3c6: je     2d6d3ee
    0x2d6d3c8: mov    rdi,rax
    0x2d6d3cb: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2d6d3d0: mov    rdi,rax
    0x2d6d3d3: mov    esi,ebp
    0x2d6d3d5: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2d6d3da: test   al,al
    0x2d6d3dc: je     2d6d3e7
    0x2d6d3de: mov    DWORD PTR [rbx+0x14],0x64
    0x2d6d3e5: jmp    2d6d3ee
    0x2d6d3e7: mov    DWORD PTR [rbx+0x14],0xffffffff
    0x2d6d3ee: pop    rbx
    0x2d6d3ef: pop    r14
    0x2d6d3f1: pop    rbp
    0x2d6d3f2: ret
    0x2d6d3f3: mov    rbp,rax
    0x2d6d3f6: mov    rdi,rbx
    0x2d6d3f9: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6d3fe: mov    rdi,rbp
    0x2d6d401: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6d390);
}

// XP2 pending 0x2d6d410
const char * CommandSetTech::GetName() const {
    /* XP2 assembly
    0x2d6d410: lea    rax,[rip+0x21f0e8]        # 2f8c4ff <rapidjson::internal::Pow10(int)::e+0x9ef>
    0x2d6d417: ret
    */
    xp2::unimplemented(0x2d6d410);
}

// XP2 pending 0x2d6d420
bool CommandSetTech::CanRedo() const {
    /* XP2 assembly
    0x2d6d420: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6d420);
}

// XP2 pending 0x2d6d430
bool CommandSetTech::Redo() {
    /* XP2 assembly
    0x2d6d430: push   rbx
    0x2d6d431: mov    rbx,rdi
    0x2d6d434: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d439: test   rax,rax
    0x2d6d43c: je     2d6d46c
    0x2d6d43e: mov    rdi,rax
    0x2d6d441: call   1e764c0 <GameCore::Player::Instance::EditTechs()@plt>
    0x2d6d446: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d449: xor    edx,edx
    0x2d6d44b: cmp    DWORD PTR [rbx+0x10],0x0
    0x2d6d44f: setns  dl
    0x2d6d452: mov    rdi,rax
    0x2d6d455: call   1fb88d8 <GameCore::Player::Techs::SetTech(GameCore::TechTypes, bool)@plt>
    0x2d6d45a: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d45d: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d460: mov    edx,DWORD PTR [rbx+0x10]
    0x2d6d463: call   1e19320 <GameCore::WorldBuilder::Player::Manager::OnPlayerTechEdited(GameCore::PlayerTypes, GameCore::TechTypes, int)@plt>
    0x2d6d468: mov    al,0x1
    0x2d6d46a: jmp    2d6d46e
    0x2d6d46c: xor    eax,eax
    0x2d6d46e: pop    rbx
    0x2d6d46f: ret
    */
    xp2::unimplemented(0x2d6d430);
}

// XP2 pending 0x2d6d520
bool CommandSetTech::CanUndo() const {
    /* XP2 assembly
    0x2d6d520: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6d520);
}

// XP2 pending 0x2d6d530
bool CommandSetTech::Undo() {
    /* XP2 assembly
    0x2d6d530: push   rbx
    0x2d6d531: mov    rbx,rdi
    0x2d6d534: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d539: test   rax,rax
    0x2d6d53c: je     2d6d56c
    0x2d6d53e: mov    rdi,rax
    0x2d6d541: call   1e764c0 <GameCore::Player::Instance::EditTechs()@plt>
    0x2d6d546: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d549: xor    edx,edx
    0x2d6d54b: cmp    DWORD PTR [rbx+0x14],0x0
    0x2d6d54f: setns  dl
    0x2d6d552: mov    rdi,rax
    0x2d6d555: call   1fb88d8 <GameCore::Player::Techs::SetTech(GameCore::TechTypes, bool)@plt>
    0x2d6d55a: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d55d: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6d560: mov    edx,DWORD PTR [rbx+0x14]
    0x2d6d563: call   1e19320 <GameCore::WorldBuilder::Player::Manager::OnPlayerTechEdited(GameCore::PlayerTypes, GameCore::TechTypes, int)@plt>
    0x2d6d568: mov    al,0x1
    0x2d6d56a: jmp    2d6d56e
    0x2d6d56c: xor    eax,eax
    0x2d6d56e: pop    rbx
    0x2d6d56f: ret
    */
    xp2::unimplemented(0x2d6d530);
}

// XP2 pending 0x2d6d570
bool CommandSetTech::IsValid() const {
    /* XP2 assembly
    0x2d6d570: push   rbx
    0x2d6d571: mov    rbx,rdi
    0x2d6d574: cmp    DWORD PTR [rbx+0xc],0xffffffff
    0x2d6d578: je     2d6d590
    0x2d6d57a: mov    rdi,rbx
    0x2d6d57d: call   1e7ec80 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayer() const@plt>
    0x2d6d582: test   al,al
    0x2d6d584: je     2d6d590
    0x2d6d586: mov    ecx,DWORD PTR [rbx+0x10]
    0x2d6d589: mov    al,0x1
    0x2d6d58b: cmp    ecx,DWORD PTR [rbx+0x14]
    0x2d6d58e: jne    2d6d592
    0x2d6d590: xor    eax,eax
    0x2d6d592: pop    rbx
    0x2d6d593: ret
    */
    xp2::unimplemented(0x2d6d570);
}

// XP2 pending 0x2d6e920
CommandSetTech::~CommandSetTech() {
    /* XP2 assembly
    0x2d6e920: push   rbx
    0x2d6e921: mov    rbx,rdi
    0x2d6e924: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e929: mov    rdi,rbx
    0x2d6e92c: pop    rbx
    0x2d6e92d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d6e920);
}

// XP2 pending 0x2d6e940
unsigned int CommandSetTech::GetType() const {
    /* XP2 assembly
    0x2d6e940: mov    eax,0xc85771f4
    0x2d6e945: ret
    */
    xp2::unimplemented(0x2d6e940);
}

} // namespace xp2::GameCore::WorldBuilder::Player
