#include "xp2/GameCore/Definition/Resource_HarvestYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320550
const char * Resource_HarvestYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320550: lea    rax,[rip+0xb3461a]        # 2e54b71 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ef51>
    0x2320557: ret
    */
    xp2::unimplemented(0x2320550);
}

// XP2 pending 0x2320560
void Resource_HarvestYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Harvest * resource_Harvest, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2320560: jmp    1e7af30 <GameCore::Definition::Resource_Harvest::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2320560);
}

} // namespace xp2::GameCore::Definition
