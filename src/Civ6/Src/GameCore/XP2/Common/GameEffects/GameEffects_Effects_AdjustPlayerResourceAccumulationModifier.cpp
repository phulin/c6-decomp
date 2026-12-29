#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerResourceAccumulationModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerResourceAccumulationModifier>> autoregAdjustPlayerResourceAccumulationModifier;
}
