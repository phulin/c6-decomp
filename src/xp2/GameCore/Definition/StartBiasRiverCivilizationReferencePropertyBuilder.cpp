#include "xp2/GameCore/Definition/StartBiasRiverCivilizationReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321030
const char * StartBiasRiverCivilizationReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321030: lea    rax,[rip+0xb3460f]        # 2e55646 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fa26>
    0x2321037: ret
    */
    xp2::unimplemented(0x2321030);
}

// XP2 pending 0x2321040
void StartBiasRiverCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasRiver * startBiasRiver, const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2321040: jmp    1f492e0 <GameCore::Definition::StartBiasRiver::SetCivilizationReference(GameCore::Definition::Civilization const*)@plt>
    */
    xp2::unimplemented(0x2321040);
}

} // namespace xp2::GameCore::Definition
