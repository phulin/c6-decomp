#include "GameEffects/Requirements/PlayerHasDesiredLuxury.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "au/GameEffects/Requirements/PlayerHasDesiredLuxury.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23811b0
const char * PlayerHasDesiredLuxury::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_DESIRED_LUXURY"; }

// Linux XP2 RVA 0x23811c0
void PlayerHasDesiredLuxury::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23811d0
bool PlayerHasDesiredLuxury::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    m_OnImprovementConstructedHandle = parameters.GameEffects.GetSignals().OnImprovementConstructed.Subscribe(
        // Linux XP2 RVA 0x2401bd0
        [this](GameCore::Map::Plot::Instance * plot,
               const GameCore::ImprovementInitializationParameters &) {
            OnLuxuriesChanged(plot);
        });
    m_OnImprovementDestroyedHandle = parameters.GameEffects.GetSignals().OnImprovementDestroyed.Subscribe(
        // Linux XP2 RVA 0x2401cb0
        [this](GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes,
               GameCore::ImprovementTypes, bool) {
            OnLuxuriesChanged(plot);
        });
    auto improvementChanged =
        // Linux XP2 RVA 0x2401d90
        [this](GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes) {
            OnLuxuriesChanged(plot);
        };
    m_OnImprovementPillagedHandle = parameters.GameEffects.GetSignals().OnImprovementPillaged.Subscribe(improvementChanged);
    m_OnImprovementRepairedHandle = parameters.GameEffects.GetSignals().OnImprovementRepaired.Subscribe(improvementChanged);
    m_OnCityConqueredHandle = parameters.GameEffects.GetSignals().OnCityConquered.Subscribe(
        // Linux XP2 RVA 0x2401e70
        [this](GameCore::PlayerTypes, const GameCore::City::Instance * city) {
            OnLuxuriesChanged(city->GetPlot());
        });
    m_OnTradeDealEnacted = parameters.GameEffects.GetSignals().OnDealEnacted.Subscribe(
        // Linux XP2 RVA 0x2401f60
        [this](GameCore::PlayerTypes first, GameCore::PlayerTypes second,
               const GameCore::Diplomacy::Deal::Instance &) {
            OnTradeDealChanged(first, second);
        });
    auto tradeItemChanged =
        // Linux XP2 RVA 0x2402040
        [this](GameCore::PlayerTypes first, GameCore::PlayerTypes second,
               const GameCore::Diplomacy::Deal::Item::Instance &) {
            OnTradeDealChanged(first, second);
        };
    m_OnTradeDealExpired = parameters.GameEffects.GetSignals().OnDealItemExpired.Subscribe(tradeItemChanged);
    m_OnTradeDealReneged = parameters.GameEffects.GetSignals().OnDealItemReneged.Subscribe(tradeItemChanged);
    return true;
}

// Linux XP2 RVA 0x23818f0
void PlayerHasDesiredLuxury::OnLuxuriesChanged(const GameCore::Map::Plot::Instance * plot) {
    const auto * playerOwner = GetContext()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    const auto * playerOpponent = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    if (playerOpponent && plot && playerOwner) {
        if (plot->GetOwner() == playerOpponent->GetID() || plot->GetOwner() == playerOwner->GetID())
            Invalidate();
    }
}

// Linux XP2 RVA 0x2381990
void PlayerHasDesiredLuxury::OnTradeDealChanged(GameCore::PlayerTypes first, GameCore::PlayerTypes second) {
    const auto * context = GetContext()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    const auto * subject = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    if (context && subject &&
        (context->GetID() == first || context->GetID() == second ||
         subject->GetID() == first || subject->GetID() == second))
        Invalidate();
}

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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasDesiredLuxury.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasDesiredLuxury>> autoregPlayerHasDesiredLuxury;
}
