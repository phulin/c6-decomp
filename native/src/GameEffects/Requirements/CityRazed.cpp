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

} // namespace GameEffects::Requirements
