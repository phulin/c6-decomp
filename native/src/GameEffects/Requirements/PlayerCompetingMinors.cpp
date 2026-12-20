#include "GameEffects/Requirements/PlayerCompetingMinors.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b8c20
const char * PlayerCompetingMinors::GetTypeName() { return "REQUIREMENT_PLAYER_COMPETING_MINORS"; }

// Linux XP2 RVA 0x23b8c30
void PlayerCompetingMinors::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b8d70
// Linux XP2 RVA 0x23b8dd0
PlayerCompetingMinors::~PlayerCompetingMinors() {
    m_OnPlayerGaveInfluenceToken.Unsubscribe();
}

// Linux XP2 RVA 0x23b8f20
void PlayerCompetingMinors::OnPlayerGaveInfluenceToken(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference &,
    int) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a) Invalidate();
}

} // namespace GameEffects::Requirements
