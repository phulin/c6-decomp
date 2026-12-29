#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityRazed.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/CityRazed.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b42d0
void CityRazed::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b43e0
// Linux XP2 RVA 0x23b4440
CityRazed::~CityRazed() {
    m_OnCityRazedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b42c0
const char* CityRazed::GetTypeName() {
    return "REQUIREMENT_CITY_RAZED";
}

// Linux XP2 RVA 0x23b4460
RequirementState CityRazed::Test() {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner) {
        if (target) {
            if (target->EditPlayer()->GetDiplomacy().GetNumCitiesRazed(owner->GetPlayerId()) > 0)
                return RequirementState::AlwaysMet;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b42e0
bool CityRazed::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_onlyOwnersCity = arguments.GetBooleanValue("OnlyOwnersCity", true);
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityRazedHandle = signals.OnCityRazed.Subscribe(
        [this](GameCore::PlayerTypes eOwnerBeforeOccupation, GameCore::City::Instance * city) {
            OnCityRazed(eOwnerBeforeOccupation, city);
        });
    return true;
}

// Linux XP2 RVA 0x23b44d0
void CityRazed::OnCityRazed(GameCore::PlayerTypes eOwnerBeforeOccupation,
                            GameCore::City::Instance * city) {
    auto * context = GetContext()->QueryInterface<IPlayerInterface>();
    auto * subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        auto * owner = context->EditPlayer();
        owner->GetDiplomacy();
        const auto subjectPlayerId = subject->GetPlayerId();
        if (subjectPlayerId == city->GetOwner()) {
            if (m_onlyOwnersCity) {
                if (owner->GetID() != eOwnerBeforeOccupation) return;
            }
            Invalidate();
        }
    }
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityRazed>> autoregCityRazed;
}
