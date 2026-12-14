#include "xp2/GameCore/Definition/EraBonusMinorStartingUnitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2290c40
const char * EraBonusMinorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2290c40: lea    rax,[rip+0xbbad3f]        # 2e4b986 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15d66>
    0x2290c47: ret
    */
    xp2::unimplemented(0x2290c40);
}

// XP2 pending 0x2290cf0
void EraBonusMinorStartingUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    /* XP2 assembly
    0x2290cf0: jmp    1f1fc00 <GameCore::Definition::Era::SetBonusMinorStartingUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>&&)@plt>
    */
    xp2::unimplemented(0x2290cf0);
}

} // namespace xp2::GameCore::Definition
