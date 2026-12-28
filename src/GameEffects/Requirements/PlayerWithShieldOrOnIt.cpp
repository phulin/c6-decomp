#include "GameEffects/Requirements/PlayerWithShieldOrOnIt.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "FixedPointT.inl"
#include "au/GameEffects/Requirements/PlayerWithShieldOrOnIt.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23895d0
void PlayerWithShieldOrOnIt::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23895e0
bool PlayerWithShieldOrOnIt::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_agreementValue = arguments.GetNumericValue("AgreementValue", 0).AsInt();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDealEnactedHandle = signals.OnDealEnacted.Subscribe(
        // Linux XP2 RVA 0x2405320
        [this](GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance & deal) {
            OnDealEnacted(a, b, deal);
        });
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2405400
        [this](GameCore::Player::Instance * const & player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x2389840
GameEffects::RequirementState PlayerWithShieldOrOnIt::Test() { return GameEffects::RequirementState::Met; }

// Linux XP2 RVA 0x23897a0
// Linux XP2 RVA 0x2389820
PlayerWithShieldOrOnIt::~PlayerWithShieldOrOnIt() {
    m_OnDealEnactedHandle.Unsubscribe();
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23895c0
const char* PlayerWithShieldOrOnIt::GetTypeName() {
    return "REQUIREMENT_PLAYER_WITH_SHIELD_OR_ON_IT";
}

// Linux XP2 RVA 0x2389850
void PlayerWithShieldOrOnIt::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* context = GetContext()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    GetSubject()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    if (context && context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23898c0
void PlayerWithShieldOrOnIt::OnDealEnacted(
    GameCore::PlayerTypes a,
    GameCore::PlayerTypes b,
    const GameCore::Diplomacy::Deal::Instance & deal) {
    auto* context = GetContext()->QueryInterface<GameEffects::IPlayerInterface>()->EditPlayer();
    const auto* subject = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    if (subject->GetID() != a && subject->GetID() != b) return;

    FixedPointT<8> value = 0;
    bool peace = false;
    (void)deal.GetItemCount();
    for (const auto & item : deal.GetItems()) {
        if (item->GetSubType() == static_cast<uint>(GameCore::Diplomacy::Deal::Item::ActionTypes::MAKE_PEACE))
            peace = true;
        else if (item->GetFromPlayer() == subject->GetID())
            value = 10;
    }
    if (peace && value.AsInt() > m_agreementValue) {
        const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        context->EditDiplomacy().AddIncursionData(
            subject->GetID(),
            GameCore::PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_PAID_FOR_PEACE,
            turn);
    }
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerWithShieldOrOnIt.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerWithShieldOrOnIt>> autoregPlayerWithShieldOrOnIt;
}
