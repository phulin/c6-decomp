#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Requirements/PlayerHandicapAtOrAbove.hpp"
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
#include "au/GameEffects/Requirements/PlayerHandicapAtOrAbove.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237f450
const char * PlayerHandicapAtOrAbove::GetTypeName() { return "REQUIREMENT_PLAYER_HANDICAP_AT_OR_ABOVE"; }

// Linux XP2 RVA 0x237f460
void PlayerHandicapAtOrAbove::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237f470
bool PlayerHandicapAtOrAbove::OnInitialize(const GameEffects::RequirementParameters & params) {
    m_handicap = GameCore::HandicapTypes(ArgumentProcessor(params).GetDefinitionIndex(
        "Handicap", GameCore::Definitions::GetDifficultyDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x237f4e0
RequirementState PlayerHandicapAtOrAbove::Test() {
    const auto* player = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (player && m_handicap != GameCore::HandicapTypes::NO_HANDICAP &&
        player->GetHandicap() >= m_handicap)
        return RequirementState::AlwaysMet;
    return RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHandicapAtOrAbove.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHandicapAtOrAbove>> autoregPlayerHandicapAtOrAbove;
}
