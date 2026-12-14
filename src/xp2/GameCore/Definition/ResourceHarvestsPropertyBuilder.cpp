#include "xp2/GameCore/Definition/ResourceHarvestsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x231f870
const char * ResourceHarvestsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231f870: lea    rax,[rip+0xb349a9]        # 2e54220 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e600>
    0x231f877: ret
    */
    xp2::unimplemented(0x231f870);
}

// XP2 pending 0x231f900
void ResourceHarvestsPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_HarvestReferenceCollection && harvests) {
    /* XP2 assembly
    0x231f900: jmp    1f95b10 <GameCore::Definition::Resource::SetHarvests(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>&&)@plt>
    */
    xp2::unimplemented(0x231f900);
}

} // namespace xp2::GameCore::Definition
