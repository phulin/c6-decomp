#include "GameEffects/Requirements/PlayerIsSuzerainXType.hpp"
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

// Linux XP2 RVA 0x23c0b00
const char * PlayerIsSuzerainXType::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN_X_TYPE"; }

// Linux XP2 RVA 0x23c0b10
void PlayerIsSuzerainXType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c0c90
// Linux XP2 RVA 0x23c0d00
PlayerIsSuzerainXType::~PlayerIsSuzerainXType() {
    m_OnPlayerGaveInfluenceTokenEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c0e50
void PlayerIsSuzerainXType::OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference &, const GameEffects::PlayerReference &) {
    Invalidate();
}

} // namespace GameEffects::Requirements
