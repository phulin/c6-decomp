#include "xp2/GameCore/Definition/TechnologyEmbarkUnitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321f60
const char * TechnologyEmbarkUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321f60: lea    rax,[rip+0xb34661]        # 2e565c8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x209a8>
    0x2321f67: ret
    */
    xp2::unimplemented(0x2321f60);
}

// XP2 pending 0x2321f70
void TechnologyEmbarkUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, const GameCore::Definition::Unit * embarkUnitReference) {
    /* XP2 assembly
    0x2321f70: jmp    1f5f2d0 <GameCore::Definition::Technology::SetEmbarkUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x2321f70);
}

} // namespace xp2::GameCore::Definition
