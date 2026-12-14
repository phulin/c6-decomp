#include "xp2/GameCore/WorldBuilder/Unit/CommandCreate.hpp"

namespace xp2::GameCore::WorldBuilder::Unit {

// XP2 pending 0x2d73cc0
CommandCreate::CommandCreate(GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2d73cc0: push   r15
    0x2d73cc2: push   r14
    0x2d73cc4: push   rbx
    0x2d73cc5: mov    rbx,rsi
    0x2d73cc8: mov    r14,rdi
    0x2d73ccb: call   1e682f0 <GameCore::WorldBuilder::Unit::BaseCommand::BaseCommand(GameCore::Unit::Instance*)@plt>
    0x2d73cd0: mov    rax,QWORD PTR [rip+0xd98271]        # 3b0bf48 <vtable for GameCore::WorldBuilder::Unit::CommandCreate+0x130e8>
    0x2d73cd7: add    rax,0x10
    0x2d73cdb: mov    QWORD PTR [r14],rax
    0x2d73cde: lea    r15,[r14+0x14]
    0x2d73ce2: mov    rdi,r15
    0x2d73ce5: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d73cea: test   rbx,rbx
    0x2d73ced: je     2d73cfd
    0x2d73cef: mov    rdi,rbx
    0x2d73cf2: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d73cf7: mov    rax,QWORD PTR [rax]
    0x2d73cfa: mov    QWORD PTR [r15],rax
    0x2d73cfd: pop    rbx
    0x2d73cfe: pop    r14
    0x2d73d00: pop    r15
    0x2d73d02: ret
    0x2d73d03: mov    rbx,rax
    0x2d73d06: mov    rdi,r14
    0x2d73d09: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d73d0e: mov    rdi,rbx
    0x2d73d11: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d73cc0);
}

// XP2 pending 0x2d73d20
const char * CommandCreate::GetName() const {
    /* XP2 assembly
    0x2d73d20: lea    rax,[rip+0x219ab1]        # 2f8d7d8 <typeinfo name for Platform::TempHeapFallbackAllocator<54, 0>+0xb8>
    0x2d73d27: ret
    */
    xp2::unimplemented(0x2d73d20);
}

// XP2 pending 0x2d73d30
bool CommandCreate::CanRedo() const {
    /* XP2 assembly
    0x2d73d30: jmp    1e64060 <GameCore::WorldBuilder::Unit::BaseCommand::IsValidPlayer() const@plt>
    */
    xp2::unimplemented(0x2d73d30);
}

// XP2 pending 0x2d73d40
bool CommandCreate::Redo() {
    /* XP2 assembly
    0x2d73d40: push   r15
    0x2d73d42: push   r14
    0x2d73d44: push   rbx
    0x2d73d45: sub    rsp,0x30
    0x2d73d49: mov    rbx,rdi
    0x2d73d4c: call   1eed5f0 <GameCore::WorldBuilder::Unit::BaseCommand::GetPlayerUnits()@plt>
    0x2d73d51: mov    r14,rax
    0x2d73d54: test   r14,r14
    0x2d73d57: je     2d73da9
    0x2d73d59: lea    r15,[rsp+0x10]
    0x2d73d5e: mov    rdi,r15
    0x2d73d61: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x2d73d66: mov    eax,DWORD PTR [rbx+0x10]
    0x2d73d69: mov    DWORD PTR [rsp+0x14],eax
    0x2d73d6d: mov    edx,DWORD PTR [rbx+0x14]
    0x2d73d70: mov    ecx,DWORD PTR [rbx+0x18]
    0x2d73d73: xor    r8d,r8d
    0x2d73d76: mov    rdi,r14
    0x2d73d79: mov    rsi,r15
    0x2d73d7c: call   1f2f2b0 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&, int, int, GameCore::Unit::Placement::Parameters const*)@plt>
    0x2d73d81: test   rax,rax
    0x2d73d84: je     2d73da9
    0x2d73d86: lea    r14,[rsp+0x8]
    0x2d73d8b: mov    rdi,r14
    0x2d73d8e: mov    rsi,rax
    0x2d73d91: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d73d96: add    rbx,0x8
    0x2d73d9a: mov    rdi,rbx
    0x2d73d9d: mov    rsi,r14
    0x2d73da0: call   1f1e760 <GameCore::Player::UnitID::operator=(GameCore::Player::UnitID&&)@plt>
    0x2d73da5: mov    al,0x1
    0x2d73da7: jmp    2d73dab
    0x2d73da9: xor    eax,eax
    0x2d73dab: add    rsp,0x30
    0x2d73daf: pop    rbx
    0x2d73db0: pop    r14
    0x2d73db2: pop    r15
    0x2d73db4: ret
    */
    xp2::unimplemented(0x2d73d40);
}

// XP2 pending 0x2d73dc0
bool CommandCreate::CanUndo() const {
    /* XP2 assembly
    0x2d73dc0: jmp    1e91b80 <GameCore::WorldBuilder::Unit::BaseCommand::IsValidID() const@plt>
    */
    xp2::unimplemented(0x2d73dc0);
}

// XP2 pending 0x2d73dd0
bool CommandCreate::Undo() {
    /* XP2 assembly
    0x2d73dd0: push   rbx
    0x2d73dd1: call   1fac7a0 <GameCore::WorldBuilder::Unit::BaseCommand::GetUnit()@plt>
    0x2d73dd6: mov    rbx,rax
    0x2d73dd9: test   rbx,rbx
    0x2d73ddc: je     2d73df5
    0x2d73dde: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2d73de3: mov    rcx,QWORD PTR [rax]
    0x2d73de6: xor    edx,edx
    0x2d73de8: mov    rdi,rax
    0x2d73deb: mov    rsi,rbx
    0x2d73dee: call   QWORD PTR [rcx+0x70]
    0x2d73df1: mov    al,0x1
    0x2d73df3: jmp    2d73df7
    0x2d73df5: xor    eax,eax
    0x2d73df7: pop    rbx
    0x2d73df8: ret
    */
    xp2::unimplemented(0x2d73dd0);
}

// XP2 pending 0x2d74390
CommandCreate::~CommandCreate() {
    /* XP2 assembly
    0x2d74390: push   rbx
    0x2d74391: mov    rbx,rdi
    0x2d74394: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d74399: mov    rdi,rbx
    0x2d7439c: pop    rbx
    0x2d7439d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d74390);
}

// XP2 pending 0x2d743b0
unsigned int CommandCreate::GetType() const {
    /* XP2 assembly
    0x2d743b0: mov    eax,0x7b055aac
    0x2d743b5: ret
    */
    xp2::unimplemented(0x2d743b0);
}

} // namespace xp2::GameCore::WorldBuilder::Unit
