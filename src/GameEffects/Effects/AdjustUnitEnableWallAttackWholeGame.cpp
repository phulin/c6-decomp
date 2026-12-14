#include "GameEffects/Effects/AdjustUnitEnableWallAttackWholeGame.hpp"

#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7bc0
const char* AdjustUnitEnableWallAttackWholeGame::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME"; }

// Linux XP2 RVA 0x23d7bd0
void AdjustUnitEnableWallAttackWholeGame::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2611dc0
AdjustUnitEnableWallAttackWholeGame::AdjustUnitEnableWallAttackWholeGame(Simulation::Modifiers::WorldBindings& bindings)
    : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x2438530
AdjustUnitEnableWallAttackWholeGame::~AdjustUnitEnableWallAttackWholeGame() = default;

// Linux XP2 RVA 0x23d7be0
bool AdjustUnitEnableWallAttackWholeGame::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x23d7c40
bool AdjustUnitEnableWallAttackWholeGame::Apply(const Player& object) {
    auto& grants = data_.terrain.world.build.game.grants;
    auto& manager = Simulation::Initialization::UnitManager::ForPlayer(grants, object.GetID());
    manager.ChangeEnableWallAttackWholeGame(m_Enable ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d7c70
bool AdjustUnitEnableWallAttackWholeGame::Remove(const Player& object) {
    auto& grants = data_.terrain.world.build.game.grants;
    auto& manager = Simulation::Initialization::UnitManager::ForPlayer(grants, object.GetID());
    manager.ChangeEnableWallAttackWholeGame(m_Enable ? -1 : 1);
    return true;
}

} // namespace GameEffects::Effects
