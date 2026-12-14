#include "xp2/GameCore/Definition/EraMajorStartingUnitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22912f0
const char * EraMajorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22912f0: lea    rax,[rip+0xbba794]        # 2e4ba8b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15e6b>
    0x22912f7: ret
    */
    xp2::unimplemented(0x22912f0);
}

// XP2 pending 0x2291380
void EraMajorStartingUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    /* XP2 assembly
    0x2291380: jmp    1e0c2e0 <GameCore::Definition::Era::SetMajorStartingUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>&&)@plt>
    */
    xp2::unimplemented(0x2291380);
}

} // namespace xp2::GameCore::Definition
