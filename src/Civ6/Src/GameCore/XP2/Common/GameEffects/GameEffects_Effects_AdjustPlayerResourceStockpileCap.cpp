#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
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
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "au/GameEffects/Effects/AdjustPlayerResourceStockpileCap.cpp.h"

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
    if (m_iAmount == 0) return false;

    const auto resourceType = m_eResource;
    const auto & resources = GameCore::Definitions::GetResourceDefinitions();
    if (resourceType != GameCore::ResourceTypes::NO_RESOURCE) {
        const auto * resource = resources.At(static_cast<unsigned>(m_eResource));
        if (resource) {
            const auto & consumptions = GameCore::Definitions::GetResource_ConsumptionDefinitions();
            const auto * consumption = consumptions.Find(resource->GetTypeHash());
            if (consumption && consumption->GetStockpileCap() > 0) {
                object->EditResources().ChangeResourceStockpileCapModifier(m_eResource, m_iAmount);
                GameCore::Reporting::Event::Send(
                    0x1153df52, static_cast<int>(object->GetID()),
                    static_cast<int>(m_eResource));
            }
        }
        return true;
    }

    auto resource = resources.begin();
    const auto end = resources.end();
    while (resource != end) {
        const auto * definition = *resource;
        if (definition) {
            const auto & consumptions = GameCore::Definitions::GetResource_ConsumptionDefinitions();
            const auto * consumption = consumptions.Find(definition->GetTypeHash());
            if (consumption && consumption->GetStockpileCap() > 0) {
                object->EditResources().ChangeResourceStockpileCapModifier(
                    static_cast<GameCore::ResourceTypes>(definition->GetCollectionIndex()), m_iAmount);
            }
        }
        ++resource;
    }

    GameCore::Reporting::Event::Send(
        0x1153df52, static_cast<int>(object->GetID()),
        static_cast<int>(m_eResource));
    return true;
}

// Linux XP2 RVA 0x23d4890
bool AdjustPlayerResourceStockpileCap::Remove(GameEffects::PlayerReference object) {
    if (m_iAmount == 0) return false;

    const auto resourceType = m_eResource;
    const auto & resources = GameCore::Definitions::GetResourceDefinitions();
    if (resourceType != GameCore::ResourceTypes::NO_RESOURCE) {
        const auto * resource = resources.At(static_cast<unsigned>(m_eResource));
        if (resource) {
            const auto & consumptions = GameCore::Definitions::GetResource_ConsumptionDefinitions();
            const auto * consumption = consumptions.Find(resource->GetTypeHash());
            if (consumption && consumption->GetStockpileCap() > 0) {
                object->EditResources().ChangeResourceStockpileCapModifier(
                    m_eResource, static_cast<int>(0u - static_cast<unsigned>(m_iAmount)));
                GameCore::Reporting::Event::Send(
                    0x1153df52, static_cast<int>(object->GetID()),
                    static_cast<int>(m_eResource));
            }
        }
        return true;
    }

    auto resource = resources.begin();
    const auto end = resources.end();
    while (resource != end) {
        const auto * definition = *resource;
        if (definition) {
            const auto & consumptions = GameCore::Definitions::GetResource_ConsumptionDefinitions();
            const auto * consumption = consumptions.Find(definition->GetTypeHash());
            if (consumption && consumption->GetStockpileCap() > 0) {
                object->EditResources().ChangeResourceStockpileCapModifier(
                    static_cast<GameCore::ResourceTypes>(definition->GetCollectionIndex()),
                    static_cast<int>(0u - static_cast<unsigned>(m_iAmount)));
            }
        }
        ++resource;
    }

    GameCore::Reporting::Event::Send(
        0x1153df52, static_cast<int>(object->GetID()),
        static_cast<int>(m_eResource));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceStockpileCap>> autoregAdjustPlayerResourceStockpileCap;
}
