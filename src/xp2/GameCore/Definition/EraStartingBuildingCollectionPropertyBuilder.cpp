#include "xp2/GameCore/Definition/EraStartingBuildingCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2291670
const char * EraStartingBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2291670: lea    rax,[rip+0xbba498]        # 2e4bb0f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15eef>
    0x2291677: ret
    */
    xp2::unimplemented(0x2291670);
}

// XP2 pending 0x2291680
void EraStartingBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection) {
    /* XP2 assembly
    0x2291680: jmp    1f6b1a0 <GameCore::Definition::Era::SetStartingBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>&&)@plt>
    */
    xp2::unimplemented(0x2291680);
}

} // namespace xp2::GameCore::Definition
