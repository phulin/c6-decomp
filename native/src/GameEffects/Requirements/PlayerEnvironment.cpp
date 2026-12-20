#include "GameEffects/Requirements/PlayerEnvironment.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237db30
void PlayerEnvironment::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237ddb0
// Linux XP2 RVA 0x237de10
PlayerEnvironment::~PlayerEnvironment() {
    m_OnTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237db20
const char* PlayerEnvironment::GetTypeName() {
    return "REQUIREMENT_PLAYER_ENVIRONMENT";
}

// Linux XP2 RVA 0x237df40
void PlayerEnvironment::OnTurnStarted(const GameEffects::PlayerReference player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements
