#include "xp2/GameCore/Definition/GoodyHutSubTypeGoodyHutCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2294620
const char * GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294620: lea    rax,[rip+0xbb8944]        # 2e4cf6b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1734b>
    0x2294627: ret
    */
    xp2::unimplemented(0x2294620);
}

// XP2 pending 0x22946b0
void GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GoodyHut * goodyHut, GameCore::Definition::GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection) {
    /* XP2 assembly
    0x22946b0: jmp    1e3d200 <GameCore::Definition::GoodyHut::SetSubTypeGoodyHutCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>&&)@plt>
    */
    xp2::unimplemented(0x22946b0);
}

} // namespace xp2::GameCore::Definition
