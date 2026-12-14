#include "xp2/GameCore/Definition/CivicGovernmentCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2288440
const char * CivicGovernmentCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2288440: lea    rax,[rip+0xbbf6b9]        # 2e47b00 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11ee0>
    0x2288447: ret
    */
    xp2::unimplemented(0x2288440);
}

// XP2 pending 0x22884d0
void CivicGovernmentCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::GovernmentReferenceCollection && governmentCollection) {
    /* XP2 assembly
    0x22884d0: jmp    1ef8980 <GameCore::Definition::Civic::SetGovernmentCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>&&)@plt>
    */
    xp2::unimplemented(0x22884d0);
}

} // namespace xp2::GameCore::Definition
