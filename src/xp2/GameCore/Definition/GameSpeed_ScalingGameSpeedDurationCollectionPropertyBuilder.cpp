#include "xp2/GameCore/Definition/GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2294180
const char * GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294180: lea    rax,[rip+0xbb8bf5]        # 2e4cd7c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1715c>
    0x2294187: ret
    */
    xp2::unimplemented(0x2294180);
}

// XP2 pending 0x2294230
void GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed_Scaling * gameSpeed_Scaling, GameCore::Definition::GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection) {
    /* XP2 assembly
    0x2294230: jmp    1f10c40 <GameCore::Definition::GameSpeed_Scaling::SetGameSpeedDurationCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>&&)@plt>
    */
    xp2::unimplemented(0x2294230);
}

} // namespace xp2::GameCore::Definition
