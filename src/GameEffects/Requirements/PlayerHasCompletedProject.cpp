#include "GameEffects/Requirements/PlayerHasCompletedProject.hpp"
#include "GameCore/Game/Signals.hpp"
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
#include "FixedPointT.inl"
#include "au/GameEffects/Requirements/PlayerHasCompletedProject.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2380ec0
const char * PlayerHasCompletedProject::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_COMPLETED_PROJECT"; }

// Linux XP2 RVA 0x2380ed0
void PlayerHasCompletedProject::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2380ee0
bool PlayerHasCompletedProject::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_Project = GameCore::ProjectTypes(args.GetDefinitionIndex(
        "ProjectType", GameCore::Definitions::GetProjectDefinitions(), UINT32_MAX));
    m_MinimumCompletions = args.GetNumericValue("MinimumCompletions", FixedPointT<8>(1));

    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!view) return false;
    m_PlayerId = view->GetPlayer()->GetID();

    if (m_PlayerId != GameCore::PlayerTypes::NO_PLAYER &&
        m_Project != GameCore::ProjectTypes::NO_PROJECT) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnProjectAdvancedEventHandle = signals.OnProjectAdvancedInCity.Subscribe(
            // Linux XP2 RVA 0x2401ac0
            [this](GameCore::City::Instance* city, GameCore::ProjectTypes project) {
                if (city) OnProjectAdvanced(city->GetOwner(), project);
            });
    }
    return true;
}

// Linux XP2 RVA 0x2381090
// Linux XP2 RVA 0x23810f0
PlayerHasCompletedProject::~PlayerHasCompletedProject() {
    m_OnProjectAdvancedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2381110
RequirementState PlayerHasCompletedProject::Test() {
    if (m_Project == GameCore::ProjectTypes::NO_PROJECT) return RequirementState::NeverMet;
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view && view->GetPlayer()->GetStats().GetNumProjectsAdvanced(m_Project) >= m_MinimumCompletions.AsInt())
        return RequirementState::AlwaysMet;
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2381190
void PlayerHasCompletedProject::OnProjectAdvanced(GameCore::PlayerTypes player, GameCore::ProjectTypes project) {
    if (m_PlayerId == player && m_Project == project) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasCompletedProject.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCompletedProject>> autoregPlayerHasCompletedProject;
}
