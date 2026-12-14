#include "xp2/GameCore/Definition/ProjectYieldConversionsCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b450
const char * ProjectYieldConversionsCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b450: lea    rax,[rip+0xbb7707]        # 2e52b5e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cf3e>
    0x229b457: ret
    */
    xp2::unimplemented(0x229b450);
}

// XP2 pending 0x229b4e0
void ProjectYieldConversionsCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference) {
    /* XP2 assembly
    0x229b4e0: jmp    1f16380 <GameCore::Definition::Project::SetYieldConversionsCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>&&)@plt>
    */
    xp2::unimplemented(0x229b4e0);
}

} // namespace xp2::GameCore::Definition
