#include "GameEffects/Requirements/PlayerIsTeamMember.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "au/GameEffects/Requirements/PlayerIsTeamMember.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386fb0
const char * PlayerIsTeamMember::GetTypeName() { return "REQUIREMENT_PLAYER_IS_TEAM_MEMBER"; }

// Linux XP2 RVA 0x2386fc0
void PlayerIsTeamMember::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2386fd0
bool PlayerIsTeamMember::OnInitialize(const RequirementParameters&) {
    const auto context = GetContext();
    const auto subject = GetSubject();
    const auto* owner = context && subject ? context->QueryInterface<ITeamInterface>() : nullptr;
    const auto* target = owner ? subject->QueryInterface<IPlayerInterface>() : nullptr;
    const bool met = target && target->GetPlayer()->GetTeam() == owner->GetTeam();
    SetState(met ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsTeamMember.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsTeamMember>> autoregPlayerIsTeamMember;
}
