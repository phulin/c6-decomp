#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerMetXTurnsAgo.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlayerMetXTurnsAgo.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2387a70
const char * PlayerMetXTurnsAgo::GetTypeName() { return "REQUIREMENT_PLAYER_MET_X_TURNS_AGO"; }

// Linux XP2 RVA 0x2387a80
void PlayerMetXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2387a90
bool PlayerMetXTurnsAgo::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iTurnsAgo = args.GetNumericValue("TurnsAgo", GameEffects::ArgumentNumeric(10)).AsInt();

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnHasMetEventHandle = signals.OnPlayersMet.Subscribe(
        // Linux XP2 RVA 0x2404a60
        [this](GameCore::Player::Instance * a, GameCore::Player::Instance * b) {
            OnPlayersMet(a, b);
        });
    m_TurnStartedEventHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2404b40
        [this](GameCore::Player::Instance * player) {
            OnPlayerTurnStarted(player);
        });
    return true;
}

// Linux XP2 RVA 0x2387c60
// Linux XP2 RVA 0x2387ce0
PlayerMetXTurnsAgo::~PlayerMetXTurnsAgo() {
    m_OnHasMetEventHandle.Unsubscribe();
    m_TurnStartedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2387d00
RequirementState PlayerMetXTurnsAgo::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return RequirementState::NotMet;
    const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (context->GetPlayer()->GetDiplomacy().HasMet(subject->GetPlayerId())) {
        const int met = context->GetPlayer()->GetDiplomacy().GetMetTurn(subject->GetPlayerId());
        if (met + m_iTurnsAgo <= turn) return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2387dc0
void PlayerMetXTurnsAgo::OnPlayersMet(GameEffects::PlayerReference a, GameEffects::PlayerReference b) {
    const auto * context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto * subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context == a || context == b) && (subject == a || subject == b)) Invalidate();
}

// Linux XP2 RVA 0x2387e40
void PlayerMetXTurnsAgo::OnPlayerTurnStarted(GameEffects::PlayerReference player) {
    const auto * context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto * subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context == player && context->GetDiplomacy().HasMet(subject->GetID())) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMetXTurnsAgo>> autoregPlayerMetXTurnsAgo;
}
