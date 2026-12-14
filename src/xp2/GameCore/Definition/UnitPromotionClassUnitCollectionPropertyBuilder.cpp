#include "xp2/GameCore/Definition/UnitPromotionClassUnitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2325610
const char * UnitPromotionClassUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325610: lea    rax,[rip+0xb3322f]        # 2e58846 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22c26>
    0x2325617: ret
    */
    xp2::unimplemented(0x2325610);
}

// XP2 pending 0x2325620
void UnitPromotionClassUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitReferenceCollection && unitCollection) {
    /* XP2 assembly
    0x2325620: jmp    1ec0bb0 <GameCore::Definition::UnitPromotionClass::SetUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2325620);
}

} // namespace xp2::GameCore::Definition
