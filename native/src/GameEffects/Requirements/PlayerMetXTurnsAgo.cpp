#include "GameEffects/Requirements/PlayerMetXTurnsAgo.hpp"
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

// Linux XP2 RVA 0x2387a70
const char * PlayerMetXTurnsAgo::GetTypeName() { return "REQUIREMENT_PLAYER_MET_X_TURNS_AGO"; }

// Linux XP2 RVA 0x2387a80
void PlayerMetXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo &) {}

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
    if (!context->GetPlayer()->GetDiplomacy().HasMet(subject->GetPlayerId())) return RequirementState::NotMet;
    const int met = context->GetPlayer()->GetDiplomacy().GetMetTurn(subject->GetPlayerId());
    return met + m_iTurnsAgo <= turn ? RequirementState::AlwaysMet : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
