#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityLiberated.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/CityLiberated.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b3510
void CityLiberated::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b3620
// Linux XP2 RVA 0x23b3680
CityLiberated::~CityLiberated() {
    m_OnCityLiberatedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b3500
const char* CityLiberated::GetTypeName() {
    return "REQUIREMENT_CITY_LIBERATED";
}

// Linux XP2 RVA 0x23b3520
bool CityLiberated::OnInitialize(const RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_onlyOwnersCity = arguments.GetBooleanValue("OnlyOwnersCity", true);
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityLiberatedHandle = signals.OnCityLiberated.Subscribe(
        // Linux XP2 RVA 0x2410b20
        [this](GameCore::PlayerTypes eLiberator, const GameCore::City::Instance* city) {
            OnCityLiberated(eLiberator, city);
        });
    return true;
}

// Linux XP2 RVA 0x23b36a0
RequirementState CityLiberated::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return RequirementState::NotMet;
    const auto& history = subject->EditPlayer()->GetDiplomacy();
    if (m_onlyOwnersCity && history.GetNumCitiesLiberated(context->GetPlayerId()) > 0)
        return RequirementState::AlwaysMet;
    const auto& observer = context->EditPlayer()->GetDiplomacy();
    for (auto id : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        if (observer.HasMet(id) && history.GetNumCitiesLiberated(id) > 0) return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b37a0
void CityLiberated::OnCityLiberated(
    GameCore::PlayerTypes eLiberator, const GameCore::City::Instance* city) {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return;

    auto* player = context->EditPlayer();
    player->GetDiplomacy();
    const auto subjectId = subject->GetPlayerId();
    const auto cityOwner = city->GetOwner();
    if (subjectId == eLiberator &&
        (!m_onlyOwnersCity || cityOwner == player->GetID())) {
        Invalidate();
    }
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityLiberated>> autoregCityLiberated;
}
