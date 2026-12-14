#include "xp2/GameCore/Definition/ResolutionAiChangeCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x231f4c0
const char * ResolutionAiChangeCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231f4c0: lea    rax,[rip+0xb34c21]        # 2e540e8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e4c8>
    0x231f4c7: ret
    */
    xp2::unimplemented(0x231f4c0);
}

// XP2 pending 0x231f4d0
void ResolutionAiChangeCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    /* XP2 assembly
    0x231f4d0: jmp    1f267d0 <GameCore::Definition::Resolution::SetAiChangeCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>&&)@plt>
    */
    xp2::unimplemented(0x231f4d0);
}

} // namespace xp2::GameCore::Definition
