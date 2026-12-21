#include "GameEffects/Requirements/PlayerIsAtPeace.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23be650
const char * PlayerIsAtPeace::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_PEACE"; }

// Linux XP2 RVA 0x23be660
void PlayerIsAtPeace::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23be940
// Linux XP2 RVA 0x23bea10
PlayerIsAtPeace::~PlayerIsAtPeace() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnPlayerMetHandle.Unsubscribe();
    m_OnPlayerTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bea30
RequirementState PlayerIsAtPeace::Test() {
    const auto* owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (!owner->IsAtWarWith(player->GetID())) {
        if (owner->GetDiplomacy().HasMet(player->GetID())) {
            if (m_minNumberTurns < 0) return RequirementState::Met;
            const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
            const int changed = owner->GetDiplomacy().GetAtWarChangeTurn(player->GetID());
            if (turn - changed >= m_minNumberTurns) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
