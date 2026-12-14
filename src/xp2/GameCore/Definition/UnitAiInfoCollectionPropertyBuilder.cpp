#include "xp2/GameCore/Definition/UnitAiInfoCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2323860
const char * UnitAiInfoCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323860: lea    rax,[rip+0xb33d17]        # 2e5757e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2195e>
    0x2323867: ret
    */
    xp2::unimplemented(0x2323860);
}

// XP2 pending 0x23238f0
void UnitAiInfoCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitAiInfoReferenceCollection && aiInfoCollection) {
    /* XP2 assembly
    0x23238f0: jmp    1e20550 <GameCore::Definition::Unit::SetAiInfoCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>&&)@plt>
    */
    xp2::unimplemented(0x23238f0);
}

} // namespace xp2::GameCore::Definition
