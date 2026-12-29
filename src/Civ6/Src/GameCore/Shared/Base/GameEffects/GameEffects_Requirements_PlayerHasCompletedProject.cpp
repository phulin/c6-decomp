#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasCompletedProject.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDistrictThreshold.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerTypeMatches.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCompletedProject>> autoregPlayerHasCompletedProject;
}
