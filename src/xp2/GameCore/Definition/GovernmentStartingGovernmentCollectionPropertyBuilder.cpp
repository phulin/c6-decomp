#include "xp2/GameCore/Definition/GovernmentStartingGovernmentCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2294da0
const char * GovernmentStartingGovernmentCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294da0: lea    rax,[rip+0xbb841d]        # 2e4d1c4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x175a4>
    0x2294da7: ret
    */
    xp2::unimplemented(0x2294da0);
}

// XP2 pending 0x2294db0
void GovernmentStartingGovernmentCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    /* XP2 assembly
    0x2294db0: jmp    1ebe260 <GameCore::Definition::Government::SetStartingGovernmentCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>&&)@plt>
    */
    xp2::unimplemented(0x2294db0);
}

} // namespace xp2::GameCore::Definition
