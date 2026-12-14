#include "xp2/GameCore/Definition/GreatWorkYieldChangesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296500
const char * GreatWorkYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296500: lea    rax,[rip+0xbb80e6]        # 2e4e5ed <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x189cd>
    0x2296507: ret
    */
    xp2::unimplemented(0x2296500);
}

// XP2 pending 0x2296590
void GreatWorkYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x2296590: jmp    1e91490 <GameCore::Definition::GreatWork::SetYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>&&)@plt>
    */
    xp2::unimplemented(0x2296590);
}

} // namespace xp2::GameCore::Definition
