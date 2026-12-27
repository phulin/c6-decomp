#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustPlayerValidBuilding.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerValidBuilding.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352040
const char * AdjustPlayerValidBuilding::GetTypeName() {
    return "EFFECT_ADJUST_PLAYER_VALID_BUILDING";
}

// Linux XP2 RVA 0x2352050
void AdjustPlayerValidBuilding::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2352060
bool AdjustPlayerValidBuilding::Initialize(const GameEffects::EffectParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_Building = GameCore::BuildingTypes(args.GetDefinitionIndex(
        "BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    m_BuildingToReplace = GameCore::BuildingTypes(args.GetDefinitionIndex(
        "BuildingTypeToReplace", GameCore::Definitions::GetBuildingDefinitions(), -1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerValidBuilding.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>> autoregAdjustPlayerValidBuilding;
}
