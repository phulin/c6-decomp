#include "xp2/GameCore/Definition/ResourceStrategicUnitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x231fd10
const char * ResourceStrategicUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fd10: lea    rax,[rip+0xb34933]        # 2e5464a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ea2a>
    0x231fd17: ret
    */
    xp2::unimplemented(0x231fd10);
}

// XP2 pending 0x231fd20
void ResourceStrategicUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::UnitReferenceCollection && strategicUnitCollection) {
    /* XP2 assembly
    0x231fd20: jmp    1e97e80 <GameCore::Definition::Resource::SetStrategicUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x231fd20);
}

} // namespace xp2::GameCore::Definition
