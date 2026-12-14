#include "xp2/GameCore/Definition/Project_GreatPersonPointProjectReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b930
const char * Project_GreatPersonPointProjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b930: lea    rax,[rip+0xbb75ff]        # 2e52f36 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d316>
    0x229b937: ret
    */
    xp2::unimplemented(0x229b930);
}

// XP2 pending 0x229b940
void Project_GreatPersonPointProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_GreatPersonPoint * project_GreatPersonPoint, const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b940: jmp    1ef2400 <GameCore::Definition::Project_GreatPersonPoint::SetProjectReference(GameCore::Definition::Project const*)@plt>
    */
    xp2::unimplemented(0x229b940);
}

} // namespace xp2::GameCore::Definition
