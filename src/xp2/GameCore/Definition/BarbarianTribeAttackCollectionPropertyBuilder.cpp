#include "xp2/GameCore/Definition/BarbarianTribeAttackCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2283370
const char * BarbarianTribeAttackCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2283370: lea    rax,[rip+0xbc187f]        # 2e44bf6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xefd6>
    0x2283377: ret
    */
    xp2::unimplemented(0x2283370);
}

// XP2 pending 0x2283430
void BarbarianTribeAttackCollectionPropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection) {
    /* XP2 assembly
    0x2283430: jmp    1f5bfd0 <GameCore::Definition::BarbarianTribe::SetAttackCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>&&)@plt>
    */
    xp2::unimplemented(0x2283430);
}

} // namespace xp2::GameCore::Definition
