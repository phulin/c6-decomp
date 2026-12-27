#include "FixedPointT.inl"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/Effects/AdjustTourismBombNationalPark.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustTourismBombNationalPark.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d71a0
const char * AdjustTourismBombNationalPark::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_NATIONAL_PARK"; }

// Linux XP2 RVA 0x23d71b0
void AdjustTourismBombNationalPark::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d71c0
bool AdjustTourismBombNationalPark::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d7240
bool AdjustTourismBombNationalPark::Apply(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedTourismBombValueNationalPark(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d7260
bool AdjustTourismBombNationalPark::Remove(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedTourismBombValueNationalPark(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustTourismBombNationalPark.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>> autoregAdjustTourismBombNationalPark;
}
