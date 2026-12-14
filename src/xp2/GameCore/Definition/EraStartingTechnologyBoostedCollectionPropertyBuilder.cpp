#include "xp2/GameCore/Definition/EraStartingTechnologyBoostedCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2292150
const char * EraStartingTechnologyBoostedCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2292150: lea    rax,[rip+0xbb9c46]        # 2e4bd9d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1617d>
    0x2292157: ret
    */
    xp2::unimplemented(0x2292150);
}

// XP2 pending 0x22921e0
void EraStartingTechnologyBoostedCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection) {
    /* XP2 assembly
    0x22921e0: jmp    1e5d9d0 <GameCore::Definition::Era::SetStartingTechnologyBoostedCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>&&)@plt>
    */
    xp2::unimplemented(0x22921e0);
}

} // namespace xp2::GameCore::Definition
