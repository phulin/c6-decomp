#include "GameEffects/Requirements/PlayerAtWarAndHaveMet.hpp"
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
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b7390
const char * PlayerAtWarAndHaveMet::GetTypeName() { return "REQUIREMENT_PLAYER_AT_WAR_AND_HAS_MET"; }

// Linux XP2 RVA 0x23b73a0
void PlayerAtWarAndHaveMet::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b7590
// Linux XP2 RVA 0x23b7640
PlayerAtWarAndHaveMet::~PlayerAtWarAndHaveMet() {
    m_OnPlayersMetHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnWarDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b7820
void PlayerAtWarAndHaveMet::OnWarDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b,
    GameCore::WarTypes) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23b7870
void PlayerAtWarAndHaveMet::OnPeaceDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

} // namespace GameEffects::Requirements
