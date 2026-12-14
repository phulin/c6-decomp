#include "xp2/GameCore/Definition/ImprovementValidBuildUnitsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2297ed0
const char * ImprovementValidBuildUnitsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297ed0: lea    rax,[rip+0xbb74db]        # 2e4f3b2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19792>
    0x2297ed7: ret
    */
    xp2::unimplemented(0x2297ed0);
}

// XP2 pending 0x2297f60
void ImprovementValidBuildUnitsPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits) {
    /* XP2 assembly
    0x2297f60: jmp    1ee9d70 <GameCore::Definition::Improvement::SetValidBuildUnits(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>&&)@plt>
    */
    xp2::unimplemented(0x2297f60);
}

} // namespace xp2::GameCore::Definition
