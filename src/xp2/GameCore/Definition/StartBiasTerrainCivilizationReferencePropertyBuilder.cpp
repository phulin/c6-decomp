#include "xp2/GameCore/Definition/StartBiasTerrainCivilizationReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321060
const char * StartBiasTerrainCivilizationReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321060: lea    rax,[rip+0xb34687]        # 2e556ee <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1face>
    0x2321067: ret
    */
    xp2::unimplemented(0x2321060);
}

// XP2 pending 0x2321070
void StartBiasTerrainCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2321070: jmp    1e2e960 <GameCore::Definition::StartBiasTerrain::SetCivilizationReference(GameCore::Definition::Civilization const*)@plt>
    */
    xp2::unimplemented(0x2321070);
}

} // namespace xp2::GameCore::Definition
