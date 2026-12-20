#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386cc0
void PlayerIsSuzerainOfX::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2386de0
// Linux XP2 RVA 0x2386e50
PlayerIsSuzerainOfX::~PlayerIsSuzerainOfX() {
    m_OnPlayerGaveInfluenceTokenEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2386cb0
const char* PlayerIsSuzerainOfX::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_SUZERAIN_OF_X";
}

// Linux XP2 RVA 0x2386fa0
void PlayerIsSuzerainOfX::OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference &, const GameEffects::PlayerReference &) {
    Invalidate();
}

} // namespace GameEffects::Requirements
