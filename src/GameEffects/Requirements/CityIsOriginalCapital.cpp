#include "GameEffects/Requirements/CityIsOriginalCapital.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/CityIsOriginalCapital.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23771c0
const char * CityIsOriginalCapital::GetTypeName() { return "REQUIREMENT_CITY_IS_ORIGINAL_CAPITAL"; }

// Linux XP2 RVA 0x23771d0
void CityIsOriginalCapital::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23771e0
bool CityIsOriginalCapital::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor arguments(parameters);
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    SetState(city && city->IsOriginalCapital()
        ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityIsOriginalCapital.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsOriginalCapital>> autoregCityIsOriginalCapital;
}
