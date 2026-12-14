#include "xp2/GameCore/Definition/EraStartingGovernmentCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2291dd0
const char * EraStartingGovernmentCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2291dd0: lea    rax,[rip+0xbb9f41]        # 2e4bd18 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x160f8>
    0x2291dd7: ret
    */
    xp2::unimplemented(0x2291dd0);
}

// XP2 pending 0x2291e60
void EraStartingGovernmentCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    /* XP2 assembly
    0x2291e60: jmp    1e3ee80 <GameCore::Definition::Era::SetStartingGovernmentCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>&&)@plt>
    */
    xp2::unimplemented(0x2291e60);
}

} // namespace xp2::GameCore::Definition
