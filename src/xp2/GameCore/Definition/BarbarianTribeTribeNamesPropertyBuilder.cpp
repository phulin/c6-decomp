#include "xp2/GameCore/Definition/BarbarianTribeTribeNamesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22837a0
const char * BarbarianTribeTribeNamesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22837a0: lea    rax,[rip+0xbc15da]        # 2e44d81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf161>
    0x22837a7: ret
    */
    xp2::unimplemented(0x22837a0);
}

// XP2 pending 0x2283830
void BarbarianTribeTribeNamesPropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames) {
    /* XP2 assembly
    0x2283830: jmp    1e3aa60 <GameCore::Definition::BarbarianTribe::SetTribeNames(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>&&)@plt>
    */
    xp2::unimplemented(0x2283830);
}

} // namespace xp2::GameCore::Definition
