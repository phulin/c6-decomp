#include "GameEffects/Requirements/CityOriginalOwner.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityOriginalOwner.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityOriginalOwner>> autoregCityOriginalOwner;
}
