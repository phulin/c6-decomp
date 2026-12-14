#include "xp2/GameCore/Definition/LeaderTraitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22997a0
const char * LeaderTraitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22997a0: lea    rax,[rip+0xbb7453]        # 2e50bfa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1afda>
    0x22997a7: ret
    */
    xp2::unimplemented(0x22997a0);
}

// XP2 pending 0x22997b0
void LeaderTraitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::TraitReferenceCollection && traitCollection) {
    /* XP2 assembly
    0x22997b0: jmp    1e25b60 <GameCore::Definition::Leader::SetTraitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    */
    xp2::unimplemented(0x22997b0);
}

} // namespace xp2::GameCore::Definition
