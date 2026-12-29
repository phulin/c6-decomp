#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustDistrictProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustDistrictProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234a880
const char * AdjustDistrictProduction::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_PRODUCTION"; }

// Linux XP2 RVA 0x234a890
void AdjustDistrictProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234a8a0
bool AdjustDistrictProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = args.GetNumericValue("Amount", 0).AsInt();
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234a960
bool AdjustDistrictProduction::Apply(GameEffects::CityReference object) {
    auto & buildQueue = object->EditBuildQueue();
    auto & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());
    m_District = player.GetDistricts().GetBuildDistrict(m_District);
    if (m_District != GameCore::DistrictTypes::NO_DISTRICT)
        buildQueue.ChangeProductionModifier(m_District, m_ProductionModifier);
    return true;
}

// Linux XP2 RVA 0x234a9c0
bool AdjustDistrictProduction::Remove(GameEffects::CityReference object) {
    auto & buildQueue = object->EditBuildQueue();
    auto & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());
    m_District = player.GetDistricts().GetBuildDistrict(m_District);
    if (m_District != GameCore::DistrictTypes::NO_DISTRICT)
        buildQueue.ChangeProductionModifier(
            m_District, static_cast<int>(0u - static_cast<unsigned int>(m_ProductionModifier)));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>> autoregAdjustDistrictProduction;
}
