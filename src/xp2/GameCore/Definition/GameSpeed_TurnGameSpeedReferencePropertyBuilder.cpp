#include "xp2/GameCore/Definition/GameSpeed_TurnGameSpeedReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2294520
const char * GameSpeed_TurnGameSpeedReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294520: lea    rax,[rip+0xbb8906]        # 2e4ce2d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1720d>
    0x2294527: ret
    */
    xp2::unimplemented(0x2294520);
}

// XP2 pending 0x22945a0
void GameSpeed_TurnGameSpeedReferencePropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed_Turn * gameSpeed_Turn, const GameCore::Definition::GameSpeed * gameSpeedReference) {
    /* XP2 assembly
    0x22945a0: jmp    1f9b090 <GameCore::Definition::GameSpeed_Turn::SetGameSpeedReference(GameCore::Definition::GameSpeed const*)@plt>
    */
    xp2::unimplemented(0x22945a0);
}

} // namespace xp2::GameCore::Definition
