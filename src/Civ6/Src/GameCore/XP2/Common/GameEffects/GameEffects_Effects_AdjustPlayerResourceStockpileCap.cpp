#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerResourceStockpileCap.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4620
const char * AdjustPlayerResourceStockpileCap::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RESOURCE_STOCKPILE_CAP"; }

// Linux XP2 RVA 0x23d4630
void AdjustPlayerResourceStockpileCap::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d4640
bool AdjustPlayerResourceStockpileCap::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eResource = GameCore::ResourceTypes(args.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d4700
bool AdjustPlayerResourceStockpileCap::Apply(GameEffects::PlayerReference object) {
    if (m_iAmount != 0) {
        if (m_eResource != GameCore::ResourceTypes::NO_RESOURCE) {
            const auto * resource = GameCore::Definitions::GetResourceDefinitions().At(static_cast<unsigned>(m_eResource));
            if (resource) {
                const auto * consumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(resource->GetTypeHash());
                if (consumption && consumption->GetStockpileCap() > 0) {
                    object->EditResources().ChangeResourceStockpileCapModifier(m_eResource, m_iAmount);
                    GameCore::Reporting::Event::Send(
                        0x1153df52, static_cast<int>(object->GetID()),
                        static_cast<int>(m_eResource));
                }
            }
        } else {
            for (const auto * resource : GameCore::Definitions::GetResourceDefinitions()) {
                if (resource) {
                    const auto * consumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(resource->GetTypeHash());
                    if (consumption && consumption->GetStockpileCap() > 0) {
                        object->EditResources().ChangeResourceStockpileCapModifier(
                            static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), m_iAmount);
                    }
                }
            }
            GameCore::Reporting::Event::Send(
                0x1153df52, static_cast<int>(object->GetID()),
                static_cast<int>(m_eResource));
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23d4890
bool AdjustPlayerResourceStockpileCap::Remove(GameEffects::PlayerReference object) {
    if (m_iAmount != 0) {
        if (m_eResource != GameCore::ResourceTypes::NO_RESOURCE) {
            const auto * resource = GameCore::Definitions::GetResourceDefinitions().At(static_cast<unsigned>(m_eResource));
            if (resource) {
                const auto * consumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(resource->GetTypeHash());
                if (consumption && consumption->GetStockpileCap() > 0) {
                    object->EditResources().ChangeResourceStockpileCapModifier(m_eResource, -m_iAmount);
                    GameCore::Reporting::Event::Send(
                        0x1153df52, static_cast<int>(object->GetID()),
                        static_cast<int>(m_eResource));
                }
            }
        } else {
            for (const auto * resource : GameCore::Definitions::GetResourceDefinitions()) {
                if (resource) {
                    const auto * consumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(resource->GetTypeHash());
                    if (consumption && consumption->GetStockpileCap() > 0) {
                        object->EditResources().ChangeResourceStockpileCapModifier(
                            static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), -m_iAmount);
                    }
                }
            }
            GameCore::Reporting::Event::Send(
                0x1153df52, static_cast<int>(object->GetID()),
                static_cast<int>(m_eResource));
        }
        return true;
    }
    return false;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>> autoregAdjustPlayerResourceStockpileCap;
}
