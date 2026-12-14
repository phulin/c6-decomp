#include "xp2/GameCore/Unit/Commands/DisperseClan.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d80040
xp2::Type<"Localization::String"> DisperseClan::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d80040: push   r14
    0x2d80042: push   rbx
    0x2d80043: push   rax
    0x2d80044: mov    rbx,rsi
    0x2d80047: mov    r14,rdi
    0x2d8004a: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d8004f: mov    esi,DWORD PTR [rbx+0x10]
    0x2d80052: mov    rdi,r14
    0x2d80055: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d8005a: mov    rax,r14
    0x2d8005d: add    rsp,0x8
    0x2d80061: pop    rbx
    0x2d80062: pop    r14
    0x2d80064: ret
    0x2d80065: mov    rbx,rax
    0x2d80068: mov    rdi,r14
    0x2d8006b: call   1e2f960 <Localization::String::~String()@plt>
    0x2d80070: mov    rdi,rbx
    0x2d80073: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d80040);
}

// XP2 pending 0x2d80110
DisperseClan::~DisperseClan() {
    /* XP2 assembly
    0x2d80110: push   rbx
    0x2d80111: mov    rbx,rdi
    0x2d80114: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d80119: mov    rdi,rbx
    0x2d8011c: pop    rbx
    0x2d8011d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d80110);
}

} // namespace xp2::GameCore::Unit::Commands
