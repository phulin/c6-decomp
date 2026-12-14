#include "xp2/GameCore/WorldBuilder/Player/CommandSetEra.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

// XP2 pending 0x2d6d1f0
CommandSetEra::CommandSetEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eType) {
    /* XP2 assembly
    0x2d6d1f0: push   rbp
    0x2d6d1f1: push   r14
    0x2d6d1f3: push   rbx
    0x2d6d1f4: mov    ebp,edx
    0x2d6d1f6: mov    rbx,rdi
    0x2d6d1f9: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6d1fe: mov    rax,QWORD PTR [rip+0xdaafb3]        # 3b181b8 <vtable for GameCore::WorldBuilder::Player::CommandSetEra+0x1fb20>
    0x2d6d205: add    rax,0x10
    0x2d6d209: mov    QWORD PTR [rbx],rax
    0x2d6d20c: mov    DWORD PTR [rbx+0xc],ebp
    0x2d6d20f: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6d214: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6d217: mov    rdi,rax
    0x2d6d21a: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6d21f: mov    rdi,rax
    0x2d6d222: call   1f094c0 <GameCore::Configuration::Player::Instance::GetStartingEraTypeID() const@plt>
    0x2d6d227: test   eax,eax
    0x2d6d229: jne    2d6d256
    0x2d6d22b: mov    rdi,rbx
    0x2d6d22e: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d233: test   rax,rax
    0x2d6d236: je     2d6d251
    0x2d6d238: mov    rdi,rax
    0x2d6d23b: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x2d6d240: mov    rdi,rax
    0x2d6d243: call   1fb8d70 <GameCore::Player::Eras::GetEra() const@plt>
    0x2d6d248: mov    edi,eax
    0x2d6d24a: call   1f01510 <GameCore::Types::GetHash(GameCore::EraTypes)@plt>
    0x2d6d24f: jmp    2d6d256
    0x2d6d251: mov    eax,0xffffffff
    0x2d6d256: mov    DWORD PTR [rbx+0x10],eax
    0x2d6d259: pop    rbx
    0x2d6d25a: pop    r14
    0x2d6d25c: pop    rbp
    0x2d6d25d: ret
    0x2d6d25e: jmp    2d6d262
    0x2d6d260: jmp    2d6d262
    0x2d6d262: mov    r14,rax
    0x2d6d265: mov    rdi,rbx
    0x2d6d268: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6d26d: mov    rdi,r14
    0x2d6d270: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6d1f0);
}

// XP2 pending 0x2d6d280
const char * CommandSetEra::GetName() const {
    /* XP2 assembly
    0x2d6d280: lea    rax,[rip+0x21f269]        # 2f8c4f0 <rapidjson::internal::Pow10(int)::e+0x9e0>
    0x2d6d287: ret
    */
    xp2::unimplemented(0x2d6d280);
}

// XP2 pending 0x2d6d290
bool CommandSetEra::CanRedo() const {
    /* XP2 assembly
    0x2d6d290: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6d290);
}

// XP2 pending 0x2d6d2a0
bool CommandSetEra::Redo() {
    /* XP2 assembly
    0x2d6d2a0: push   rbp
    0x2d6d2a1: push   r14
    0x2d6d2a3: push   rbx
    0x2d6d2a4: mov    rbx,rdi
    0x2d6d2a7: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6d2ac: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6d2af: mov    rdi,rax
    0x2d6d2b2: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6d2b7: mov    rbp,rax
    0x2d6d2ba: mov    edi,DWORD PTR [rbx+0xc]
    0x2d6d2bd: call   1f643e0 <GameCore::WorldBuilder::Player::GetConfigEraTypeName(GameCore::EraTypes)@plt>
    0x2d6d2c2: mov    rdi,rbp
    0x2d6d2c5: mov    rsi,rax
    0x2d6d2c8: call   1e7ade0 <GameCore::Configuration::Player::Instance::SetStartingEraTypeName(char const*)@plt>
    0x2d6d2cd: mov    rdi,rbx
    0x2d6d2d0: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d2d5: mov    r14,rax
    0x2d6d2d8: test   r14,r14
    0x2d6d2db: je     2d6d2fe
    0x2d6d2dd: mov    edi,DWORD PTR [rbx+0xc]
    0x2d6d2e0: call   1f033d0 <GameCore::Types::GetIndex(GameCore::EraTypes)@plt>
    0x2d6d2e5: mov    ebp,eax
    0x2d6d2e7: cmp    ebp,0xffffffff
    0x2d6d2ea: je     2d6d2fe
    0x2d6d2ec: mov    rdi,r14
    0x2d6d2ef: call   1f2e470 <GameCore::Player::Instance::EditEras()@plt>
    0x2d6d2f4: mov    rdi,rax
    0x2d6d2f7: mov    esi,ebp
    0x2d6d2f9: call   1ebf9c0 <GameCore::Player::Eras::SetEra(GameCore::EraTypes)@plt>
    0x2d6d2fe: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d301: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6d306: mov    al,0x1
    0x2d6d308: pop    rbx
    0x2d6d309: pop    r14
    0x2d6d30b: pop    rbp
    0x2d6d30c: ret
    */
    xp2::unimplemented(0x2d6d2a0);
}

// XP2 pending 0x2d6d310
bool CommandSetEra::CanUndo() const {
    /* XP2 assembly
    0x2d6d310: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6d310);
}

// XP2 pending 0x2d6d320
bool CommandSetEra::Undo() {
    /* XP2 assembly
    0x2d6d320: push   rbp
    0x2d6d321: push   r14
    0x2d6d323: push   rbx
    0x2d6d324: mov    rbx,rdi
    0x2d6d327: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6d32c: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6d32f: mov    rdi,rax
    0x2d6d332: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6d337: mov    rbp,rax
    0x2d6d33a: mov    edi,DWORD PTR [rbx+0x10]
    0x2d6d33d: call   1f643e0 <GameCore::WorldBuilder::Player::GetConfigEraTypeName(GameCore::EraTypes)@plt>
    0x2d6d342: mov    rdi,rbp
    0x2d6d345: mov    rsi,rax
    0x2d6d348: call   1e7ade0 <GameCore::Configuration::Player::Instance::SetStartingEraTypeName(char const*)@plt>
    0x2d6d34d: mov    rdi,rbx
    0x2d6d350: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d355: mov    r14,rax
    0x2d6d358: test   r14,r14
    0x2d6d35b: je     2d6d37e
    0x2d6d35d: mov    edi,DWORD PTR [rbx+0x10]
    0x2d6d360: call   1f033d0 <GameCore::Types::GetIndex(GameCore::EraTypes)@plt>
    0x2d6d365: mov    ebp,eax
    0x2d6d367: cmp    ebp,0xffffffff
    0x2d6d36a: je     2d6d37e
    0x2d6d36c: mov    rdi,r14
    0x2d6d36f: call   1f2e470 <GameCore::Player::Instance::EditEras()@plt>
    0x2d6d374: mov    rdi,rax
    0x2d6d377: mov    esi,ebp
    0x2d6d379: call   1ebf9c0 <GameCore::Player::Eras::SetEra(GameCore::EraTypes)@plt>
    0x2d6d37e: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d381: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6d386: xor    eax,eax
    0x2d6d388: pop    rbx
    0x2d6d389: pop    r14
    0x2d6d38b: pop    rbp
    0x2d6d38c: ret
    */
    xp2::unimplemented(0x2d6d320);
}

// XP2 pending 0x2d6e8f0
CommandSetEra::~CommandSetEra() {
    /* XP2 assembly
    0x2d6e8f0: push   rbx
    0x2d6e8f1: mov    rbx,rdi
    0x2d6e8f4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e8f9: mov    rdi,rbx
    0x2d6e8fc: pop    rbx
    0x2d6e8fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d6e8f0);
}

// XP2 pending 0x2d6e910
unsigned int CommandSetEra::GetType() const {
    /* XP2 assembly
    0x2d6e910: mov    eax,0x764958a7
    0x2d6e915: ret
    */
    xp2::unimplemented(0x2d6e910);
}

} // namespace xp2::GameCore::WorldBuilder::Player
