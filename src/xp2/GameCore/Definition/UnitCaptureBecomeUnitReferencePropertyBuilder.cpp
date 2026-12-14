#include "xp2/GameCore/Definition/UnitCaptureBecomeUnitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324db0
const char * UnitCaptureBecomeUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324db0: lea    rax,[rip+0xb33506]        # 2e582bd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2269d>
    0x2324db7: ret
    */
    xp2::unimplemented(0x2324db0);
}

// XP2 pending 0x2324dc0
void UnitCaptureBecomeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCapture * unitCapture, const GameCore::Definition::Unit * becomeUnitReference) {
    /* XP2 assembly
    0x2324dc0: jmp    1ef24f0 <GameCore::Definition::UnitCapture::SetBecomeUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x2324dc0);
}

} // namespace xp2::GameCore::Definition
