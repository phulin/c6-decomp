#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Effects/AdjustReligionBuildingDiscount.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustReligionBuildingDiscount.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23537a0
const char * AdjustReligionBuildingDiscount::GetTypeName() { return "EFFECT_ADJUST_RELIGION_BUILDING_DISCOUNT"; }

// Linux XP2 RVA 0x23537b0
void AdjustReligionBuildingDiscount::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23537c0
bool AdjustReligionBuildingDiscount::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iDiscount = args.GetNumericValue("Discount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2353840
bool AdjustReligionBuildingDiscount::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeReligionBuildingDiscount(m_iDiscount);
    return true;
}

// Linux XP2 RVA 0x2353860
bool AdjustReligionBuildingDiscount::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeReligionBuildingDiscount(static_cast<int>(0u - m_iDiscount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustReligionBuildingDiscount.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>> autoregAdjustReligionBuildingDiscount;
}
