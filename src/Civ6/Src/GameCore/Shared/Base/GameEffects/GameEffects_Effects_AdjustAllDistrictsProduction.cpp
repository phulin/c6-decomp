#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustAllDistrictsProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23449f0
const char * AdjustAllDistrictsProduction::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_PRODUCTION"; }

// Linux XP2 RVA 0x2344a00
void AdjustAllDistrictsProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2344a10
bool AdjustAllDistrictsProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_NotSpecialty = args.GetBooleanValue("NotSpecialty", false);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2344ac0
bool AdjustAllDistrictsProduction::Apply(GameEffects::CityReference object) {
    const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
    auto it = districts.begin();
    const auto end = districts.end();
    while (it != end) {
        const auto* district = *it;
        if (district && (!m_NotSpecialty || !district->IsRequiresPopulation())) {
            const auto districtType = GameCore::DistrictTypes(district->GetCollectionIndex());
            object->EditBuildQueue().ChangeProductionModifier(districtType, m_Amount);
        }
        ++it;
    }
    return true;
}

// Linux XP2 RVA 0x2344b60
bool AdjustAllDistrictsProduction::Remove(GameEffects::CityReference object) {
    const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
    auto it = districts.begin();
    const auto end = districts.end();
    while (it != end) {
        const auto* district = *it;
        // The 2024 release removes the bonus from the same districts as Apply.
        // The 2022 release used the opposite population test during removal.
#ifdef _WIN32
        if (district && (!m_NotSpecialty || !district->IsRequiresPopulation())) {
#else
        if (district && (!m_NotSpecialty || district->IsRequiresPopulation())) {
#endif
            const auto districtType = GameCore::DistrictTypes(district->GetCollectionIndex());
            object->EditBuildQueue().ChangeProductionModifier(
                districtType, static_cast<int>(0u - static_cast<unsigned>(m_Amount)));
        }
        ++it;
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>> autoregAdjustAllDistrictsProduction;
}
