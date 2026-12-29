#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityRemoveOtherReligions.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>> autoregCityRemoveOtherReligions;
}
