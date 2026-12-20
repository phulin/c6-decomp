#include "GameEffects/Requirements/TeamDiplomaticVictory.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/ITeamInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3e40
const char * TeamDiplomaticVictory::GetTypeName() { return "REQUIREMENT_TEAM_DIPLOMATIC_VICTORY"; }

// Linux XP2 RVA 0x23f4070
// Linux XP2 RVA 0x23f40d0
TeamDiplomaticVictory::~TeamDiplomaticVictory() {
    m_OnDiplomaticVPEarnedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f3e50
void TeamDiplomaticVictory::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("TeamDiplomaticVictory");
    info.Description("Diplomatic victory is determined if any player in the team has obtained 'DIPLOMATIC_VICTORY_POINTS_REQUIRED' points.");
    info.SubjectInterface<GameEffects::ITeamInterface>();
}

} // namespace GameEffects::Requirements
