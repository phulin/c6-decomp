#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustExtraGreatWorkSlots.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustExtraGreatWorkSlots.cpp.h"

// Linux XP2 RVA 0x234b880
bool GameEffects::Effects::AdjustExtraGreatWorkSlots::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b6c0
const char * AdjustExtraGreatWorkSlots::GetTypeName() { return "EFFECT_ADJUST_EXTRA_GREAT_WORK_SLOTS"; }

// Linux XP2 RVA 0x234b6d0
void AdjustExtraGreatWorkSlots::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234b6e0
bool AdjustExtraGreatWorkSlots::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    const auto slotType = args.GetStringValue("GreatWorkSlotType", nullptr);
    m_eSlotType = GameCore::Definition::Utility::NameToGreatWorkSlotType(
        GameCore::Utilities::MakeHash(slotType.c_str()));
    m_eBuilding = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", buildings, -1));
    return true;
}

// Linux XP2 RVA 0x234b820
bool AdjustExtraGreatWorkSlots::Apply(GameEffects::CityReference object) {
    const auto building = GameCore::Context::Globals::GetPlayer(object->GetOwner())
                              .GetCities().GetBuildBuilding(m_eBuilding);
    object->EditBuildings().ChangeExtraGreatWorkSlots(building, m_eSlotType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234b870
bool AdjustExtraGreatWorkSlots::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustExtraGreatWorkSlots.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>> autoregAdjustExtraGreatWorkSlots;
}
