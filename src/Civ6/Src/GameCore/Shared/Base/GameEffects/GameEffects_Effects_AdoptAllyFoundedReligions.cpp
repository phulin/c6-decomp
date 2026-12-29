#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdoptAllyFoundedReligions.h"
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
#include "au/GameEffects/Effects/AdoptAllyFoundedReligions.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235ced0
const char * AdoptAllyFoundedReligions::GetTypeName() { return "EFFECT_ADOPT_ALLY_FOUNDED_RELIGIONS"; }

// Linux XP2 RVA 0x235cee0
void AdoptAllyFoundedReligions::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235cef0
bool AdoptAllyFoundedReligions::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bAdopt = args.GetBooleanValue("Adopt", false);
    return true;
}

// Linux XP2 RVA 0x235cf50
bool AdoptAllyFoundedReligions::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().SetAdoptsAllyFoundedReligions(m_bAdopt);
    return true;
}

// Linux XP2 RVA 0x235cf70
bool AdoptAllyFoundedReligions::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().SetAdoptsAllyFoundedReligions(!m_bAdopt);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>> autoregAdoptAllyFoundedReligions;
}
