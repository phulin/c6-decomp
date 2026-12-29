#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustExtraGreatWorkSlots.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>> autoregAdjustExtraGreatWorkSlots;
}
