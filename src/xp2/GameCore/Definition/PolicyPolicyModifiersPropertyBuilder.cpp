#include "xp2/GameCore/Definition/PolicyPolicyModifiersPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229a720
const char * PolicyPolicyModifiersPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a720: lea    rax,[rip+0xbb7b70]        # 2e52297 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c677>
    0x229a727: ret
    */
    xp2::unimplemented(0x229a720);
}

// XP2 pending 0x229a7d0
void PolicyPolicyModifiersPropertyBuilder::AssignProperty(GameCore::Definition::Policy * policy, GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers) {
    /* XP2 assembly
    0x229a7d0: jmp    1f82ef0 <GameCore::Definition::Policy::SetPolicyModifiers(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>&&)@plt>
    */
    xp2::unimplemented(0x229a7d0);
}

} // namespace xp2::GameCore::Definition
