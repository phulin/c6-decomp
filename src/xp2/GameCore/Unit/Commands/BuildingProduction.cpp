#include "xp2/GameCore/Unit/Commands/BuildingProduction.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d7ea10
GameCore::UnitCommandTypes BuildingProduction::GetCommandType() {
    /* XP2 assembly
    0x2d7ea10: push   rax
    0x2d7ea11: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d7ea16: mov    rcx,QWORD PTR [rax]
    0x2d7ea19: mov    rcx,QWORD PTR [rcx+0x90]
    0x2d7ea20: mov    esi,0xfd1bd244
    0x2d7ea25: mov    rdi,rax
    0x2d7ea28: pop    rax
    0x2d7ea29: jmp    rcx
    */
    xp2::unimplemented(0x2d7ea10);
}

// XP2 pending 0x2d7ef50
BuildingProduction::~BuildingProduction() {
    /* XP2 assembly
    0x2d7ef50: push   rbx
    0x2d7ef51: mov    rbx,rdi
    0x2d7ef54: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d7ef59: mov    rdi,rbx
    0x2d7ef5c: pop    rbx
    0x2d7ef5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d7ef50);
}

} // namespace xp2::GameCore::Unit::Commands
