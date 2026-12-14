#include "xp2/GameCore/Definition/MajorStartingUnitEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299820
const char * MajorStartingUnitEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299820: lea    rax,[rip+0xbb753a]        # 2e50d61 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b141>
    0x2299827: ret
    */
    xp2::unimplemented(0x2299820);
}

// XP2 pending 0x2299830
void MajorStartingUnitEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2299830: jmp    1f28320 <GameCore::Definition::MajorStartingUnit::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2299830);
}

} // namespace xp2::GameCore::Definition
