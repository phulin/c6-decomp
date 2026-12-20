#include "GameEffects/Requirements/PlayerIsSuzerain.hpp"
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

// Linux XP2 RVA 0x23c0610
const char * PlayerIsSuzerain::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN"; }

// Linux XP2 RVA 0x23c0620
void PlayerIsSuzerain::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c0870
// Linux XP2 RVA 0x23c0940
PlayerIsSuzerain::~PlayerIsSuzerain() {
    m_OnPlayerGaveInfluenceTokenEventHandle.Unsubscribe();
    m_OnAllianceEndedHandle.Unsubscribe();
    m_OnAllianceStartedHandle.Unsubscribe();
    m_OnAllianceLeveledHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
