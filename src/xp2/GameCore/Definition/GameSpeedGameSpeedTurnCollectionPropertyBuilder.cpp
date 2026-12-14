#include "xp2/GameCore/Definition/GameSpeedGameSpeedTurnCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2293e00
const char * GameSpeedGameSpeedTurnCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2293e00: lea    rax,[rip+0xbb8ede]        # 2e4cce5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x170c5>
    0x2293e07: ret
    */
    xp2::unimplemented(0x2293e00);
}

// XP2 pending 0x2293e90
void GameSpeedGameSpeedTurnCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection) {
    /* XP2 assembly
    0x2293e90: jmp    1e9e080 <GameCore::Definition::GameSpeed::SetGameSpeedTurnCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>&&)@plt>
    */
    xp2::unimplemented(0x2293e90);
}

} // namespace xp2::GameCore::Definition
