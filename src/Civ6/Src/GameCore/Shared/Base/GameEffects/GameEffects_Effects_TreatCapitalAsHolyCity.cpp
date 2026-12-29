#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_TreatCapitalAsHolyCity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>> autoregTreatCapitalAsHolyCity;
}
