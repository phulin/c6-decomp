#include "xp2/GameCore/Definition/ProjectPrereqProjectCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b360
const char * ProjectPrereqProjectCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b360: lea    rax,[rip+0xbb7504]        # 2e5286b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cc4b>
    0x229b367: ret
    */
    xp2::unimplemented(0x229b360);
}

// XP2 pending 0x229b370
void ProjectPrereqProjectCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference) {
    /* XP2 assembly
    0x229b370: jmp    1f984f0 <GameCore::Definition::Project::SetPrereqProjectCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>&&)@plt>
    */
    xp2::unimplemented(0x229b370);
}

} // namespace xp2::GameCore::Definition
