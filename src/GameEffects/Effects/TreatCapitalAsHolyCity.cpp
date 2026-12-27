#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Effects/TreatCapitalAsHolyCity.hpp"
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
#include "au/GameEffects/Effects/TreatCapitalAsHolyCity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371970
const char * TreatCapitalAsHolyCity::GetTypeName() { return "EFFECT_TREAT_CAPITAL_AS_HOLY_CITY"; }

// Linux XP2 RVA 0x2371980
void TreatCapitalAsHolyCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Value")
        .ArgumentType("bool")
        .IsRequired();
}

// Linux XP2 RVA 0x23719b0
bool TreatCapitalAsHolyCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bValue = args.GetBooleanValue("Value", false);
    return true;
}

// Linux XP2 RVA 0x2371a10
bool TreatCapitalAsHolyCity::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().SetTreatAllyCapitalAsHolyCity(m_bValue);
    return true;
}

// Linux XP2 RVA 0x2371a30
bool TreatCapitalAsHolyCity::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().SetTreatAllyCapitalAsHolyCity(!m_bValue);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/TreatCapitalAsHolyCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>> autoregTreatCapitalAsHolyCity;
}
