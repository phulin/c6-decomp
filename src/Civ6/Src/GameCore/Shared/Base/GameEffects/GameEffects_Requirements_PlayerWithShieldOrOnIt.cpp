#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerWithShieldOrOnIt.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerWithShieldOrOnIt>> autoregPlayerWithShieldOrOnIt;
}
