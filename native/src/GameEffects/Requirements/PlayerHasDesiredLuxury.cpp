#include "GameEffects/Requirements/PlayerHasDesiredLuxury.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23811b0
const char * PlayerHasDesiredLuxury::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_DESIRED_LUXURY"; }

// Linux XP2 RVA 0x23811c0
void PlayerHasDesiredLuxury::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2381640
// Linux XP2 RVA 0x23817b0
PlayerHasDesiredLuxury::~PlayerHasDesiredLuxury() {
    m_OnImprovementConstructedHandle.Unsubscribe();
    m_OnImprovementDestroyedHandle.Unsubscribe();
    m_OnImprovementPillagedHandle.Unsubscribe();
    m_OnImprovementRepairedHandle.Unsubscribe();
    m_OnCityConqueredHandle.Unsubscribe();
    m_OnTradeDealEnacted.Unsubscribe();
    m_OnTradeDealExpired.Unsubscribe();
    m_OnTradeDealReneged.Unsubscribe();
}

// Linux XP2 RVA 0x23817d0
RequirementState PlayerHasDesiredLuxury::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    for (const auto* resource : GameCore::Definitions::GetResourceDefinitions()) {
        const auto type = resource->GetResourceClassTypeHash();
        if (type != GameCore::Utilities::MakeHash("RESOURCECLASS_LUXURY")) continue;
        if (context->GetResources().GetAvailableResourceAmount(
                static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), true) != 0) continue;
        if (subject->GetResources().GetAvailableResourceAmount(
                static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), true) > 0)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
