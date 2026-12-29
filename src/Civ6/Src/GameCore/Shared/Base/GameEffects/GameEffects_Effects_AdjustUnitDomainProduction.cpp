#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitDomainProduction.h"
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
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitDomainProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2356aa0
const char * AdjustUnitDomainProduction::GetTypeName() { return "EFFECT_ADJUST_UNIT_DOMAIN_PRODUCTION"; }

// Linux XP2 RVA 0x2356ab0
void AdjustUnitDomainProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2356ac0
bool AdjustUnitDomainProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Domain = args.GetStringValue("Domain", "");
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2356c00
bool AdjustUnitDomainProduction::Apply(GameEffects::CityReference object) {
    auto & buildQueue = object->EditBuildQueue();
    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    auto it = units.begin();
    const auto end = units.end();
    while (it != end) {
        const auto unitType = GameCore::UnitTypes((*it)->GetCollectionIndex());
        const auto * domain = (*it)->GetDomain();
        if (domain && m_Domain == domain)
            buildQueue.ChangeProductionModifier(unitType, m_Amount);
        ++it;
    }
    return true;
}

// Linux XP2 RVA 0x2356d00
bool AdjustUnitDomainProduction::Remove(GameEffects::CityReference object) {
    auto & buildQueue = object->EditBuildQueue();
    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    auto it = units.begin();
    const auto end = units.end();
    while (it != end) {
        const auto unitType = GameCore::UnitTypes((*it)->GetCollectionIndex());
        const auto * domain = (*it)->GetDomain();
        if (domain && m_Domain == domain)
            buildQueue.ChangeProductionModifier(
                unitType, static_cast<int>(-static_cast<unsigned int>(m_Amount)));
        ++it;
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>> autoregAdjustUnitDomainProduction;
}
