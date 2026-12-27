#include "FixedPointT.inl"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/PlayerAdjustEnvoysNonSpecialty.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/PlayerAdjustEnvoysNonSpecialty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236fdb0
const char * PlayerAdjustEnvoysNonSpecialty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ADJUST_ENVOYS_NON_SPECIALTY"; }

// Linux XP2 RVA 0x236fdc0
void PlayerAdjustEnvoysNonSpecialty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236fdd0
bool PlayerAdjustEnvoysNonSpecialty::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236fe50
bool PlayerAdjustEnvoysNonSpecialty::Apply(GameEffects::PlayerReference object) {
    object->EditDistricts().ChangeEnvoysNonSpecialty(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x236fe70
bool PlayerAdjustEnvoysNonSpecialty::Remove(GameEffects::PlayerReference object) {
    object->EditDistricts().ChangeEnvoysNonSpecialty(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerAdjustEnvoysNonSpecialty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>> autoregPlayerAdjustEnvoysNonSpecialty;
}
