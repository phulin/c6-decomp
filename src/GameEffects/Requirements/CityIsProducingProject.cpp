#include "GameEffects/Requirements/CityIsProducingProject.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildQueueNode.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityIsProducingProject.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsProducingProject>> autoregCityIsProducingProject;
}
