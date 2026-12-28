#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Effects/AdjustPlayerResourceAccumulationModifier.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerResourceAccumulationModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d42f0
const char * AdjustPlayerResourceAccumulationModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RESOURCE_ACCUMULATION_MODIFIER"; }

// Linux XP2 RVA 0x23d4300
void AdjustPlayerResourceAccumulationModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustPlayerResourceAccumulationModifier");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Game Effect for adjusting the number of extra resources extracted by a player each turn. If no resource type is specified, the modifier applies to all accumulative resources.");
    info.Argument("ResourceType")
        .Description("A boolean value indicating if the effect only pertains to the target player.")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .DefaultValue("-1");
    info.Argument("Amount")
        .Description("Amount to adjust the extra accumulation modifier.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x23d43a0
bool AdjustPlayerResourceAccumulationModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iDelta = args.GetNumericValue("Amount", 0).AsInt();
    m_eResourceType = GameCore::ResourceTypes(args.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d4460
bool AdjustPlayerResourceAccumulationModifier::Apply(GameEffects::PlayerReference object) {
    if (m_eResourceType != GameCore::ResourceTypes::NO_RESOURCE) {
        object->EditResources().ChangeExtraAccumulationModifier(m_eResourceType, m_iDelta);
    } else {
        const auto & resources = GameCore::Definitions::GetResourceDefinitions();
        auto resource = resources.begin();
        const auto end = resources.end();
        if (resource != end) {
            do {
                const auto * resourceDefinition = *resource;
                if (!resourceDefinition) continue;
                const auto & consumptions = GameCore::Definitions::GetResource_ConsumptionDefinitions();
                const auto * consumption = consumptions.Find(resourceDefinition->GetTypeHash());
                if (consumption && consumption->IsAccumulate()) {
                    object->EditResources().ChangeExtraAccumulationModifier(
                        static_cast<GameCore::ResourceTypes>(resourceDefinition->GetCollectionIndex()), m_iDelta);
                }
            } while (++resource != end);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23d4540
bool AdjustPlayerResourceAccumulationModifier::Remove(GameEffects::PlayerReference object) {
    if (m_eResourceType != GameCore::ResourceTypes::NO_RESOURCE) {
        object->EditResources().ChangeExtraAccumulationModifier(
            m_eResourceType, static_cast<int>(0u - m_iDelta));
    } else {
        const auto & resources = GameCore::Definitions::GetResourceDefinitions();
        auto resource = resources.begin();
        const auto end = resources.end();
        if (resource != end) {
            do {
                const auto * resourceDefinition = *resource;
                if (!resourceDefinition) continue;
                const auto & consumptions = GameCore::Definitions::GetResource_ConsumptionDefinitions();
                const auto * consumption = consumptions.Find(resourceDefinition->GetTypeHash());
                if (consumption && consumption->IsAccumulate()) {
                    object->EditResources().ChangeExtraAccumulationModifier(
                        static_cast<GameCore::ResourceTypes>(resourceDefinition->GetCollectionIndex()),
                        static_cast<int>(0u - m_iDelta));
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
#include "GameEffects/Effects/AdjustPlayerResourceAccumulationModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>> autoregAdjustPlayerResourceAccumulationModifier;
}
