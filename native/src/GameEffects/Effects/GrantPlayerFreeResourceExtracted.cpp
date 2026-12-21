#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantPlayerFreeResourceExtracted.hpp"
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

// Linux XP2 RVA 0x23dcef0
const char * GrantPlayerFreeResourceExtracted::GetTypeName() { return "EFFECT_GRANT_PLAYER_FREE_RESOURCE_EXTRACTED"; }

// Linux XP2 RVA 0x23dcf00
void GrantPlayerFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dcf10
bool GrantPlayerFreeResourceExtracted::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_ResourceType = GameCore::ResourceTypes(args.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

} // namespace GameEffects::Effects
