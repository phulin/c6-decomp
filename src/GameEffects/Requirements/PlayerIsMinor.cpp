#include "GameEffects/Requirements/PlayerIsMinor.hpp"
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
#include "au/GameEffects/Requirements/PlayerIsMinor.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386480
const char * PlayerIsMinor::GetTypeName() { return "REQUIREMENT_PLAYER_IS_MINOR"; }

// Linux XP2 RVA 0x2386490
void PlayerIsMinor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23864a0
bool PlayerIsMinor::OnInitialize(const RequirementParameters&) {
    auto state = RequirementState::NeverMet;
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!view) view = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (player && !player->IsMajor() && !player->IsBarbarian()) state = RequirementState::AlwaysMet;
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsMinor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsMinor>> autoregPlayerIsMinor;
}
