#include "xp2/GameCore/Definition/ProjectAntecedantProjectCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229abe0
const char * ProjectAntecedantProjectCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229abe0: lea    rax,[rip+0xbb7a2e]        # 2e52615 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c9f5>
    0x229abe7: ret
    */
    xp2::unimplemented(0x229abe0);
}

// XP2 pending 0x229ac90
void ProjectAntecedantProjectCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference) {
    /* XP2 assembly
    0x229ac90: jmp    1e642a0 <GameCore::Definition::Project::SetAntecedantProjectCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>&&)@plt>
    */
    xp2::unimplemented(0x229ac90);
}

} // namespace xp2::GameCore::Definition
