#include "xp2/GameCore/Definition/TechnologyUnitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2322750
const char * TechnologyUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322750: lea    rax,[rip+0xb3439d]        # 2e56af4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20ed4>
    0x2322757: ret
    */
    xp2::unimplemented(0x2322750);
}

// XP2 pending 0x2322760
void TechnologyUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && unitCollection) {
    /* XP2 assembly
    0x2322760: jmp    1ea0b60 <GameCore::Definition::Technology::SetUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2322760);
}

} // namespace xp2::GameCore::Definition
