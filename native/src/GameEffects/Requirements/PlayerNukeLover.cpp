#include "GameEffects/Requirements/PlayerNukeLover.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2388290
const char * PlayerNukeLover::GetTypeName() { return "REQUIREMENT_PLAYER_NUKE_LOVER"; }

// Linux XP2 RVA 0x23882a0
void PlayerNukeLover::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23884c0
// Linux XP2 RVA 0x2388520
PlayerNukeLover::~PlayerNukeLover() {
    m_OnTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2388660
void PlayerNukeLover::OnTurnStarted(const GameEffects::PlayerReference player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements
