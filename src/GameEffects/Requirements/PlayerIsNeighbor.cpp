#include "GameEffects/Requirements/PlayerIsNeighbor.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameEffects/Requirements/PlayerIsNeighbor.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386520
const char * PlayerIsNeighbor::GetTypeName() { return "REQUIREMENT_PLAYER_IS_NEIGHBOR"; }

// Linux XP2 RVA 0x23865d0
void PlayerIsNeighbor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2386530
// Linux XP2 RVA 0x23865b0
PlayerIsNeighbor::~PlayerIsNeighbor() {
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23865e0
bool PlayerIsNeighbor::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuiltHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x2404420
        [this](GameCore::City::Instance* a, bool) {
            OnCityChanged(a);
        });
    m_OnCityDestroyedHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x2404510
        [this](GameCore::City::Instance* a) {
            OnCityChanged(a);
        });
    return true;
}

// Linux XP2 RVA 0x2386720
RequirementState PlayerIsNeighbor::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto id = subject->GetID();
    return context->GetDiplomacy().AreAdjacentEmpires(id)
        ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x2386790
void PlayerIsNeighbor::OnCityChanged(const GameEffects::CityReference& city) {
    const auto contextID = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto subjectID = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    if (contextID == city->GetOwner() || subjectID == city->GetOwner()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsNeighbor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsNeighbor>> autoregPlayerIsNeighbor;
}
