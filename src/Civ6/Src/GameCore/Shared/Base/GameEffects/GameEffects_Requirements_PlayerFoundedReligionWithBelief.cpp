#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerFoundedReligionWithBelief.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFoundedReligionWithBelief>> autoregPlayerFoundedReligionWithBelief;
}
