#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasManyAlliances.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasManyAlliances>> autoregPlayerHasManyAlliances;
}
