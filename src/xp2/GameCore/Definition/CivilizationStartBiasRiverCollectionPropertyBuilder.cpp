#include "xp2/GameCore/Definition/CivilizationStartBiasRiverCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228a880
const char * CivilizationStartBiasRiverCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228a880: lea    rax,[rip+0xbbdbd4]        # 2e4845b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1283b>
    0x228a887: ret
    */
    xp2::unimplemented(0x228a880);
}

// XP2 pending 0x228a910
void CivilizationStartBiasRiverCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasRiverReferenceCollection && startBiasRiverCollection) {
    /* XP2 assembly
    0x228a910: jmp    1e8fcb0 <GameCore::Definition::Civilization::SetStartBiasRiverCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver>&&)@plt>
    */
    xp2::unimplemented(0x228a910);
}

} // namespace xp2::GameCore::Definition
