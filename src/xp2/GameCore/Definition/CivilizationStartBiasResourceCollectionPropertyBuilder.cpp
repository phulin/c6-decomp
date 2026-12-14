#include "xp2/GameCore/Definition/CivilizationStartBiasResourceCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228a500
const char * CivilizationStartBiasResourceCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228a500: lea    rax,[rip+0xbbdeb1]        # 2e483b8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12798>
    0x228a507: ret
    */
    xp2::unimplemented(0x228a500);
}

// XP2 pending 0x228a590
void CivilizationStartBiasResourceCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    /* XP2 assembly
    0x228a590: jmp    1fa5f00 <GameCore::Definition::Civilization::SetStartBiasResourceCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>&&)@plt>
    */
    xp2::unimplemented(0x228a590);
}

} // namespace xp2::GameCore::Definition
