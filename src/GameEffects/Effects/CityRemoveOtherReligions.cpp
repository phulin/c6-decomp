#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/CityRemoveOtherReligions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/CityRemoveOtherReligions.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235f2a0
const char * CityRemoveOtherReligions::GetTypeName() { return "EFFECT_CITY_REMOVE_OTHER_RELIGIONS"; }

// Linux XP2 RVA 0x235f2b0
void CityRemoveOtherReligions::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235f2c0
bool CityRemoveOtherReligions::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235f340
bool CityRemoveOtherReligions::Apply(GameEffects::CityReference object) {
    const auto religion = GameCore::Context::Globals::GetPlayer(object->GetOwner())
        .GetReligion().GetReligionTypeCreated();
    auto & cityReligion = object->EditReligion();
    const int amount = m_Amount;
    const auto owner = object->GetOwner();
    cityReligion.RemoveOtherReligions(religion, amount, owner);
    return true;
}

// Linux XP2 RVA 0x235f3b0
bool CityRemoveOtherReligions::Remove(GameEffects::CityReference object) {
    const auto religion = GameCore::Context::Globals::GetPlayer(object->GetOwner())
        .GetReligion().GetReligionTypeCreated();
    auto & cityReligion = object->EditReligion();
    const int amount = static_cast<int>(0u - std::uint32_t(m_Amount));
    const auto owner = object->GetOwner();
    cityReligion.RemoveOtherReligions(religion, amount, owner);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/CityRemoveOtherReligions.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>> autoregCityRemoveOtherReligions;
}
