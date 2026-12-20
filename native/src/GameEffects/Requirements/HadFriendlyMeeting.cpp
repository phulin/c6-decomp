#include "GameEffects/Requirements/HadFriendlyMeeting.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237aad0
void HadFriendlyMeeting::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237ab90
// Linux XP2 RVA 0x237abf0
HadFriendlyMeeting::~HadFriendlyMeeting() {
    m_OnPlayersMetHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237aac0
const char* HadFriendlyMeeting::GetTypeName() {
    return "REQUIREMENT_HAD_FRIENDLY_MEETING";
}

} // namespace GameEffects::Requirements
