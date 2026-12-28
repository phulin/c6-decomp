#include "GameEffects/Requirements/CityRazed.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityRazed.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityRazed>> autoregCityRazed;
}
