#include "xp2/GameCore/Definition/UnitCaptureCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2323f90
const char * UnitCaptureCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323f90: lea    rax,[rip+0xb3377f]        # 2e57716 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21af6>
    0x2323f97: ret
    */
    xp2::unimplemented(0x2323f90);
}

// XP2 pending 0x2324020
void UnitCaptureCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitCaptureReferenceCollection && captureCollection) {
    /* XP2 assembly
    0x2324020: jmp    1effc90 <GameCore::Definition::Unit::SetCaptureCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>&&)@plt>
    */
    xp2::unimplemented(0x2324020);
}

} // namespace xp2::GameCore::Definition
