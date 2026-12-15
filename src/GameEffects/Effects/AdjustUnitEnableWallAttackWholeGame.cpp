#include "GameEffects/Effects/AdjustUnitEnableWallAttackWholeGame.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include "Simulation/Initialization/GrantPlayer.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7bc0
const char* AdjustUnitEnableWallAttackWholeGame::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME"; }

// Linux XP2 RVA 0x23d7bd0
void AdjustUnitEnableWallAttackWholeGame::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d7be0
bool AdjustUnitEnableWallAttackWholeGame::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x23d7c40
bool AdjustUnitEnableWallAttackWholeGame::Apply(PlayerReference player) {
    player->EditUnits()->ChangeEnableWallAttackWholeGame(m_Enable ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d7c70
bool AdjustUnitEnableWallAttackWholeGame::Remove(PlayerReference player) {
    player->EditUnits()->ChangeEnableWallAttackWholeGame(m_Enable ? -1 : 1);
    return true;
}

} // namespace GameEffects::Effects
