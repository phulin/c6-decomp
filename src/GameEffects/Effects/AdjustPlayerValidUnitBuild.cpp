#include "GameEffects/Effects/AdjustPlayerValidUnitBuild.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352300
const char* AdjustPlayerValidUnitBuild::GetTypeName() { return "EFFECT_ADJUST_PLAYER_VALID_UNIT_BUILD"; }

// Linux XP2 RVA 0x2352310
void AdjustPlayerValidUnitBuild::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24a3f30
AdjustPlayerValidUnitBuild::AdjustPlayerValidUnitBuild(Simulation::Modifiers::WorldBindings& bindings)
    : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x2432680
AdjustPlayerValidUnitBuild::~AdjustPlayerValidUnitBuild() = default;

// Linux XP2 RVA 0x2352320
bool AdjustPlayerValidUnitBuild::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    std::string type;
    m_Unit = args.TryGetValue("UnitType", type)
        ? data_.terrain.world.build.game.grants.FindIndex(type.c_str()) : -1;
    return true;
}

// Linux XP2 RVA 0x2352390
bool AdjustPlayerValidUnitBuild::Apply(const Player& object) {
    auto& grants = data_.terrain.world.build.game.grants;
    Simulation::Initialization::UnitManager::ForPlayer(grants, object.GetID()).ChangeFreePass(m_Unit);
    return true;
}

// Linux XP2 RVA 0x23523b0
bool AdjustPlayerValidUnitBuild::Remove(const Player& object) {
    auto& grants = data_.terrain.world.build.game.grants;
    Simulation::Initialization::UnitManager::ForPlayer(grants, object.GetID()).RemoveFreePass(m_Unit);
    return true;
}

} // namespace GameEffects::Effects
