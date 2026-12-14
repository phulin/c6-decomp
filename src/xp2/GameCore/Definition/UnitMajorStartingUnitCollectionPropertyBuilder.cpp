#include "xp2/GameCore/Definition/UnitMajorStartingUnitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324310
const char * UnitMajorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324310: lea    rax,[rip+0xb3348c]        # 2e577a3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21b83>
    0x2324317: ret
    */
    xp2::unimplemented(0x2324310);
}

// XP2 pending 0x2324320
void UnitMajorStartingUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    /* XP2 assembly
    0x2324320: jmp    1f0a040 <GameCore::Definition::Unit::SetMajorStartingUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>&&)@plt>
    */
    xp2::unimplemented(0x2324320);
}

} // namespace xp2::GameCore::Definition
