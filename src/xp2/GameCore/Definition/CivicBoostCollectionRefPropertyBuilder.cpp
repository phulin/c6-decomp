#include "xp2/GameCore/Definition/CivicBoostCollectionRefPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287d30
const char * CivicBoostCollectionRefPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287d30: lea    rax,[rip+0xbbfbb5]        # 2e478ec <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11ccc>
    0x2287d37: ret
    */
    xp2::unimplemented(0x2287d30);
}

// XP2 pending 0x2287de0
void CivicBoostCollectionRefPropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::BoostReferenceCollection && boostCollectionRef) {
    /* XP2 assembly
    0x2287de0: jmp    1dff7f0 <GameCore::Definition::Civic::SetBoostCollectionRef(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>&&)@plt>
    */
    xp2::unimplemented(0x2287de0);
}

} // namespace xp2::GameCore::Definition
