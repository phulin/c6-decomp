#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustAllUnitsPurchaseCost.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd490
const char * AdjustAllUnitsPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_ALL_UNITS_PURCHASE_COST"; }

// Linux XP2 RVA 0x23cd4a0
void AdjustAllUnitsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cd4b0
bool AdjustAllUnitsPurchaseCost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_UnitDomain = args.GetStringValue("UnitDomain", "");
    m_bCivilian = args.GetBooleanValue("IncludeCivilian", false);
    return true;
}

// Linux XP2 RVA 0x23cd620
bool AdjustAllUnitsPurchaseCost::Apply(GameEffects::CityReference object) {
    const auto& pUnits = GameCore::Definitions::GetUnitDefinitions();
    for (const auto& unitInfo : pUnits) {
        const auto eUnitType = static_cast<GameCore::UnitTypes>(unitInfo->GetCollectionIndex());
        if (eUnitType != GameCore::UnitTypes::NO_UNIT) {
            const char* szDomain = unitInfo->GetDomain();
            if (szDomain) {
                if (m_UnitDomain == szDomain || m_UnitDomain == "" || m_UnitDomain == "DOMAIN_ALL") {
                    const auto eFormationClass = GameCore::Definition::Utility::NameToFormationClassType(unitInfo->GetFormationClassHash());
                    if ((eFormationClass != GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN && m_bCivilian == false) || m_bCivilian == true) {
                        object->EditGold().ChangeUnitCostModifier(eUnitType, m_iAmount);
                    }
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x23cd7e0
bool AdjustAllUnitsPurchaseCost::Remove(GameEffects::CityReference object) {
    const auto& pUnits = GameCore::Definitions::GetUnitDefinitions();
    for (const auto& unitInfo : pUnits) {
        const auto eUnitType = static_cast<GameCore::UnitTypes>(unitInfo->GetCollectionIndex());
        if (eUnitType != GameCore::UnitTypes::NO_UNIT) {
            const char* szDomain = unitInfo->GetDomain();
            if (szDomain) {
                if (m_UnitDomain == szDomain || m_UnitDomain == "" || m_UnitDomain == "DOMAIN_ALL") {
                    const auto eFormationClass = GameCore::Definition::Utility::NameToFormationClassType(unitInfo->GetFormationClassHash());
                    if ((eFormationClass != GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN && m_bCivilian == false) || m_bCivilian == true) {
                        object->EditGold().ChangeUnitCostModifier(eUnitType, -m_iAmount);
                    }
                }
            }
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>> autoregAdjustAllUnitsPurchaseCost;
}
