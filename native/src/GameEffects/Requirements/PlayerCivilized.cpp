#include "GameEffects/Requirements/PlayerCivilized.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237c700
void PlayerCivilized::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237c980
// Linux XP2 RVA 0x237c9e0
PlayerCivilized::~PlayerCivilized() {
    m_OnTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237c6f0
const char* PlayerCivilized::GetTypeName() {
    return "REQUIREMENT_PLAYER_CIVILIZED";
}

// Linux XP2 RVA 0x237cc00
void PlayerCivilized::OnTurnStarted(const GameEffects::PlayerReference player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements
