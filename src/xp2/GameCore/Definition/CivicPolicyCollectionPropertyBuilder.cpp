#include "xp2/GameCore/Definition/CivicPolicyCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2288ba0
const char * CivicPolicyCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2288ba0: lea    rax,[rip+0xbbf186]        # 2e47d2d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1210d>
    0x2288ba7: ret
    */
    xp2::unimplemented(0x2288ba0);
}

// XP2 pending 0x2288be0
void CivicPolicyCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::PolicyReferenceCollection && policyCollection) {
    /* XP2 assembly
    0x2288be0: jmp    1f82ad0 <GameCore::Definition::Civic::SetPolicyCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>&&)@plt>
    */
    xp2::unimplemented(0x2288be0);
}

} // namespace xp2::GameCore::Definition
