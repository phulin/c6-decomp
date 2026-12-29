#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsNeighbor.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsNeighbor>> autoregPlayerIsNeighbor;
}
