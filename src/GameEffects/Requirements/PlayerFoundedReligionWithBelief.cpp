#include "GameEffects/Requirements/PlayerFoundedReligionWithBelief.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "au/GameEffects/Requirements/PlayerFoundedReligionWithBelief.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237f1d0
const char * PlayerFoundedReligionWithBelief::GetTypeName() { return "REQUIREMENT_PLAYER_FOUNDED_RELIGION_WITH_BELIEF"; }

// Linux XP2 RVA 0x237f1e0
void PlayerFoundedReligionWithBelief::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237f1f0
bool PlayerFoundedReligionWithBelief::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_BeliefType = GameCore::BeliefTypes(args.GetDefinitionIndex(
        "BeliefType", GameCore::Definitions::GetBeliefDefinitions(), UINT32_MAX));
    m_OnBeliefAddedToReligion = parameters.GameEffects.GetSignals().OnBeliefAddedToReligion.Subscribe(
        [this](GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion, GameCore::BeliefTypes eBelief) {
            OnBeliefAddedToReligion(ePlayer, eReligion, eBelief);
        });
    return true;
}

// Linux XP2 RVA 0x237f300
// Linux XP2 RVA 0x237f360
PlayerFoundedReligionWithBelief::~PlayerFoundedReligionWithBelief() {
    m_OnBeliefAddedToReligion.Unsubscribe();
}

// Linux XP2 RVA 0x237f380
RequirementState PlayerFoundedReligionWithBelief::Test() {
    const auto* game = GameCore::Context::Globals::GetGame();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!game || !subject) return RequirementState::NotMet;
    const auto* player = subject->GetPlayer();
    if (!player) return RequirementState::NotMet;
    const auto* religion = GameCore::Game::Religion::Get().GetReligionCreatedByPlayer(player->GetID());
    if (!religion) return RequirementState::NotMet;
    for (auto belief : religion->m_Beliefs)
        if (belief == m_BeliefType) return RequirementState::Met;
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x237f440
void PlayerFoundedReligionWithBelief::OnBeliefAddedToReligion(
    GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes eBelief) {
    if (eBelief == m_BeliefType) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerFoundedReligionWithBelief.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFoundedReligionWithBelief>> autoregPlayerFoundedReligionWithBelief;
}
