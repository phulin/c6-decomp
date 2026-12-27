#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/Effects/AdjustTourismBombDistrict.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustTourismBombDistrict.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7080
const char * AdjustTourismBombDistrict::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_DISTRICT"; }

// Linux XP2 RVA 0x23d7090
void AdjustTourismBombDistrict::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d70a0
bool AdjustTourismBombDistrict::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eDistrictType = GameCore::DistrictTypes(args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d7160
bool AdjustTourismBombDistrict::Apply(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedTourismBombValueDistrict(m_eDistrictType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d7180
bool AdjustTourismBombDistrict::Remove(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedTourismBombValueDistrict(m_eDistrictType, static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustTourismBombDistrict.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>> autoregAdjustTourismBombDistrict;
}
