#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Effects/AdjustPlayerResourceAccumulationModifier.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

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
        .ArgumentType("text")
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

} // namespace GameEffects::Effects
