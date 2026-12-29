#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerValidBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidBuilding>> autoregAdjustPlayerValidBuilding;
}
