#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityOriginalOwner.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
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
#include "au/GameEffects/Requirements/CityOriginalOwner.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23778d0
const char * CityOriginalOwner::GetTypeName() { return "REQUIREMENT_CITY_IS_ORIGINAL_OWNER"; }

// Linux XP2 RVA 0x23778e0
void CityOriginalOwner::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23778f0
bool CityOriginalOwner::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor arguments(parameters);
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    const auto owner = city ? city->GetOwner() : GameCore::PlayerTypes::NO_PLAYER;
    SetState(owner != GameCore::PlayerTypes::NO_PLAYER && city->GetOriginalOwner() == owner
        ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityOriginalOwner>> autoregCityOriginalOwner;
}
