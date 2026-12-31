#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerMetXTurnsAgo.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2387a70
const char * PlayerMetXTurnsAgo::GetTypeName() { return "REQUIREMENT_PLAYER_MET_X_TURNS_AGO"; }

// Linux XP2 RVA 0x2387a80
void PlayerMetXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2387a90
bool PlayerMetXTurnsAgo::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iTurnsAgo = args.GetNumericValue("TurnsAgo", GameEffects::ArgumentNumeric(10)).AsInt();

    auto& onPlayersMet = parameters.GameEffects.GetSignals().OnPlayersMet;
    m_OnHasMetEventHandle = onPlayersMet.Subscribe(
        // Linux XP2 RVA 0x2404a60
        [this](GameCore::Player::Instance * a, GameCore::Player::Instance * b) {
            OnPlayersMet(a, b);
        });
    auto& onPlayerTurnStarted = parameters.GameEffects.GetSignals().OnPlayerTurnStarted;
    m_TurnStartedEventHandle = onPlayerTurnStarted.Subscribe(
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
    const auto* ownerInterface = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* playerInterface = GetSubject()->QueryInterface<IPlayerInterface>();
    if (ownerInterface && playerInterface) {
        const int iCurrentGameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        if (ownerInterface->GetPlayer()->GetDiplomacy().HasMet(playerInterface->GetPlayerId()) &&
            ownerInterface->GetPlayer()->GetDiplomacy().GetMetTurn(playerInterface->GetPlayerId()) + m_iTurnsAgo <= iCurrentGameTurn) {
            return RequirementState::AlwaysMet;
        }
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMetXTurnsAgo>> autoregPlayerMetXTurnsAgo;
}
