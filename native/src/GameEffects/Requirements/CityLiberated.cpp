#include "GameEffects/Requirements/CityLiberated.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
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

} // namespace GameEffects::Requirements
