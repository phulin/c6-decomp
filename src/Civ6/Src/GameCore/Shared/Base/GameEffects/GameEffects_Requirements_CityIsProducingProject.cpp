#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityIsProducingProject.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/CityIsProducingProject.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23774e0
void CityIsProducingProject::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23775c0
// Linux XP2 RVA 0x2377620
CityIsProducingProject::~CityIsProducingProject() {
    m_OnTurnBeginsHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23774d0
const char* CityIsProducingProject::GetTypeName() {
    return "REQUIREMENT_CITY_IS_PRODUCING_PROJECT";
}

// Linux XP2 RVA 0x23774f0
bool CityIsProducingProject::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnTurnBeginsHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x23fed00
        [this](const GameCore::Player::Instance* player) {
            OnTurnBegins(player->GetID());
        });
    return true;
}

// Linux XP2 RVA 0x2377640
RequirementState CityIsProducingProject::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* city = view->GetCity();
    if (city && !city->GetBuildQueue().IsEmpty() &&
        city->GetBuildQueue().Front()->GetProjectType() != GameCore::ProjectTypes(-1))
        return RequirementState::Met;
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23776b0
void CityIsProducingProject::OnTurnBegins(GameCore::PlayerTypes player) {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view && view->GetPlayerId() == player) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsProducingProject>> autoregCityIsProducingProject;
}
