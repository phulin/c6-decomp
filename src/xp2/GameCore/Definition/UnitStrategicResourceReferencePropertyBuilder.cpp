#include "xp2/GameCore/Definition/UnitStrategicResourceReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23248d0
const char * UnitStrategicResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23248d0: lea    rax,[rip+0xb33687]        # 2e57f5e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2233e>
    0x23248d7: ret
    */
    xp2::unimplemented(0x23248d0);
}

// XP2 pending 0x23248e0
void UnitStrategicResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Resource * strategicResourceReference) {
    /* XP2 assembly
    0x23248e0: jmp    1e19d90 <GameCore::Definition::Unit::SetStrategicResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    xp2::unimplemented(0x23248e0);
}

} // namespace xp2::GameCore::Definition
