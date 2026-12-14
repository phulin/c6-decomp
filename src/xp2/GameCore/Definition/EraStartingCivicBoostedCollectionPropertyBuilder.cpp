#include "xp2/GameCore/Definition/EraStartingCivicBoostedCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22916a0
const char * EraStartingCivicBoostedCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22916a0: lea    rax,[rip+0xbba4eb]        # 2e4bb92 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15f72>
    0x22916a7: ret
    */
    xp2::unimplemented(0x22916a0);
}

// XP2 pending 0x2291730
void EraStartingCivicBoostedCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection) {
    /* XP2 assembly
    0x2291730: jmp    1fa46b0 <GameCore::Definition::Era::SetStartingCivicBoostedCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>&&)@plt>
    */
    xp2::unimplemented(0x2291730);
}

} // namespace xp2::GameCore::Definition
