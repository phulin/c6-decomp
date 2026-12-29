#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustWonderAdjacentNaturalWonderProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Effects/CityModifiers.cpp.h"

#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustWonderAdjacentNaturalWonderProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8860
const char * AdjustWonderAdjacentNaturalWonderProduction::GetTypeName() { return "EFFECT_ADJUST_WONDER_ADJACENT_NATURAL_WONDER_PRODUCTION"; }

// Linux XP2 RVA 0x23d8870
void AdjustWonderAdjacentNaturalWonderProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d8880
bool AdjustWonderAdjacentNaturalWonderProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Feature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>> autoregAdjustWonderAdjacentNaturalWonderProduction;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8940
bool AdjustWonderAdjacentNaturalWonderProduction::Apply(GameEffects::CityReference object) {
    if (m_Feature != GameCore::FeatureTypes(-1))
        object->EditBuildQueue().ChangeWonderAdjacentNaturalWonderProductionModifier(m_amount, m_Feature);
    return true;
}

// Linux XP2 RVA 0x23d8970
bool AdjustWonderAdjacentNaturalWonderProduction::Remove(GameEffects::CityReference object) {
    if (m_Feature != GameCore::FeatureTypes(-1))
        object->EditBuildQueue().ChangeWonderAdjacentNaturalWonderProductionModifier(
            -m_amount, m_Feature);
    return true;
}

} // namespace GameEffects::Effects
