#include "xp2/GameCore/Definition/TechnologyPolicyCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2322370
const char * TechnologyPolicyCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322370: lea    rax,[rip+0xb345c4]        # 2e5693b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20d1b>
    0x2322377: ret
    */
    xp2::unimplemented(0x2322370);
}

// XP2 pending 0x2322380
void TechnologyPolicyCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::PolicyReferenceCollection && policyCollection) {
    /* XP2 assembly
    0x2322380: jmp    1fae310 <GameCore::Definition::Technology::SetPolicyCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>&&)@plt>
    */
    xp2::unimplemented(0x2322380);
}

} // namespace xp2::GameCore::Definition
