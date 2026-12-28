#include "GameEffects/Requirements/PlayerHasManyAlliances.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/PlayerHasManyAlliances.cpp.h"

#include <cstdlib>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23be100
const char * PlayerHasManyAlliances::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MANY_ALLIANCES"; }

// Linux XP2 RVA 0x23be110
void PlayerHasManyAlliances::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23be120
bool PlayerHasManyAlliances::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_minimumOwnerAlliances = std::abs(
        args.GetNumericValue("MinOwnerAlliances", GameEffects::ArgumentNumeric(1)).AsInt());
    // XP2 0x23be18f references the mixed-case database key at 0x2ea0330.
    m_checkForFewer = args.GetBooleanValue("ChecKForFewer", false);
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2414780
        [this](GameCore::Player::Instance* player) {
            if (player) OnTurnStarted(player);
        });
    return true;
}

// Linux XP2 RVA 0x23be290
// Linux XP2 RVA 0x23be2f0
PlayerHasManyAlliances::~PlayerHasManyAlliances() {
    m_OnTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23be3b0
void PlayerHasManyAlliances::OnTurnStarted(const GameCore::Player::Instance * player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23be310
RequirementState PlayerHasManyAlliances::Test() {
    const auto* playerOwner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* playerOpponent = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();

    int numOwnerAlliances = playerOwner->GetDiplomacy().GetNumAlliances();
    if (numOwnerAlliances >= m_minimumOwnerAlliances) {
        int numOpponentAlliances = playerOpponent->GetDiplomacy().GetNumAlliances();
        if (m_checkForFewer && numOpponentAlliances < numOwnerAlliances) {
            return RequirementState::Met;
        } else if (!m_checkForFewer && numOpponentAlliances >= numOwnerAlliances) {
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasManyAlliances.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasManyAlliances>> autoregPlayerHasManyAlliances;
}
