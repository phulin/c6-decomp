#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerBuildingFavor.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerBuildingFavor.cpp.h"

// Linux XP2 RVA 0x23d3170
bool GameEffects::Effects::AdjustPlayerBuildingFavor::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3010
const char * AdjustPlayerBuildingFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BUILDING_FAVOR"; }

// Linux XP2 RVA 0x23d3020
void AdjustPlayerBuildingFavor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d3030
bool AdjustPlayerBuildingFavor::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eBuilding = GameCore::BuildingTypes(args.GetDefinitionIndex(
        "BuildingType", GameCore::Definitions::GetBuildingDefinitions(), UINT32_MAX));
    m_iFavor = args.GetNumericValue("Favor", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerBuildingFavor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>> autoregAdjustPlayerBuildingFavor;
}
