#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityIsOriginalCapital.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsOriginalCapital>> autoregCityIsOriginalCapital;
}
