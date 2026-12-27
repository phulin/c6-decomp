#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameEffects/Effects/GrantFreeResourceExtracted.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantFreeResourceExtracted.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>> autoregGrantFreeResourceExtracted;
}
