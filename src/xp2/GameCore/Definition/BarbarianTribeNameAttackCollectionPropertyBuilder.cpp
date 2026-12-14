#include "xp2/GameCore/Definition/BarbarianTribeNameAttackCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2283b20
const char * BarbarianTribeNameAttackCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2283b20: lea    rax,[rip+0xbc12f2]        # 2e44e19 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf1f9>
    0x2283b27: ret
    */
    xp2::unimplemented(0x2283b20);
}

// XP2 pending 0x2283b50
void BarbarianTribeNameAttackCollectionPropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection) {
    /* XP2 assembly
    0x2283b50: jmp    1e07120 <GameCore::Definition::BarbarianTribeName::SetAttackCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>&&)@plt>
    */
    xp2::unimplemented(0x2283b50);
}

} // namespace xp2::GameCore::Definition
