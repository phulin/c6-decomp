#include "xp2/GameCore/Definition/EraStartingEraCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2291a50
const char * EraStartingEraCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2291a50: lea    rax,[rip+0xbba242]        # 2e4bc99 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16079>
    0x2291a57: ret
    */
    xp2::unimplemented(0x2291a50);
}

// XP2 pending 0x2291ae0
void EraStartingEraCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartEraReferenceCollection && startingEraCollection) {
    /* XP2 assembly
    0x2291ae0: jmp    1e85230 <GameCore::Definition::Era::SetStartingEraCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>&&)@plt>
    */
    xp2::unimplemented(0x2291ae0);
}

} // namespace xp2::GameCore::Definition
