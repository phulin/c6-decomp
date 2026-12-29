#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_GrantFreeResourceExtracted.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantFreeResourceExtracted.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dcb50
const char * GrantFreeResourceExtracted::GetTypeName() { return "EFFECT_GRANT_FREE_RESOURCE_EXTRACTED"; }

// Linux XP2 RVA 0x23dcb60
void GrantFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dcb70
bool GrantFreeResourceExtracted::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_ResourceType = GameCore::ResourceTypes(args.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23dcc30
bool GrantFreeResourceExtracted::Apply(GameEffects::CityReference object) {
    GameCore::Player::Instance & player = GameCore::Context::Globals::EditPlayer(object->GetOwner());
    if (m_ResourceType != GameCore::ResourceTypes::NO_RESOURCE) {
        player.EditResources().ChangeFreeResourcesExtracted(m_ResourceType, m_Amount);
    } else {
        const auto & resources = GameCore::Definitions::GetResourceDefinitions();
        auto resource = resources.begin();
        const auto end = resources.end();
        if (resource != end) {
            do {
                const auto * consumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(
                    (*resource)->GetTypeHash());
                if (consumption && consumption->IsAccumulate()) {
                    player.EditResources().ChangeFreeResourcesExtracted(
                        static_cast<GameCore::ResourceTypes>((*resource)->GetTypeHash()), m_Amount);
                }
            } while (++resource != end);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23dcd10
bool GrantFreeResourceExtracted::Remove(GameEffects::CityReference object) {
    GameCore::Player::Instance & player = GameCore::Context::Globals::EditPlayer(object->GetOwner());
    if (m_ResourceType != GameCore::ResourceTypes::NO_RESOURCE) {
        player.EditResources().ChangeFreeResourcesExtracted(m_ResourceType, static_cast<int>(0u - m_Amount));
    } else {
        const auto & resources = GameCore::Definitions::GetResourceDefinitions();
        auto resource = resources.begin();
        const auto end = resources.end();
        if (resource != end) {
            do {
                const auto * consumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(
                    (*resource)->GetTypeHash());
                if (consumption && consumption->IsAccumulate()) {
                    player.EditResources().ChangeFreeResourcesExtracted(
                        static_cast<GameCore::ResourceTypes>((*resource)->GetTypeHash()),
                        static_cast<int>(0u - m_Amount));
                }
            } while (++resource != end);
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>> autoregGrantFreeResourceExtracted;
}
