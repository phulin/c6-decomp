#include "FixedPointT.inl"
#include "GameCore/City/Growth.hpp"
#include "GameEffects/Effects/AdjustCityAmenitiesFromGovernors.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameEffects/Effects/AdjustCityAmenitiesFromGovernors.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a29a0
const char * AdjustCityAmenitiesFromGovernors::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_GOVERNORS"; }

// Linux XP2 RVA 0x23a29b0
void AdjustCityAmenitiesFromGovernors::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a29c0
bool AdjustCityAmenitiesFromGovernors::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a2a40
bool AdjustCityAmenitiesFromGovernors::Apply(GameEffects::CityReference object) {
    object->EditGrowth().ChangeAmenitiesFromGovernors(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2a60
bool AdjustCityAmenitiesFromGovernors::Remove(GameEffects::CityReference object) {
    object->EditGrowth().ChangeAmenitiesFromGovernors(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityAmenitiesFromGovernors.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>> autoregAdjustCityAmenitiesFromGovernors;
}
