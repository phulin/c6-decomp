#include "GameEffects/Requirements/PlayerIsSuzerainBonusEnabled.hpp"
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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3c50
const char * PlayerIsSuzerainBonusEnabled::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN_BONUS_ENABLED"; }

// Linux XP2 RVA 0x23f3c60
void PlayerIsSuzerainBonusEnabled::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f3d20
// Linux XP2 RVA 0x23f3d80
PlayerIsSuzerainBonusEnabled::~PlayerIsSuzerainBonusEnabled() {
    m_OnPlayerSuzerainUniqueBonusDisableChangedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
