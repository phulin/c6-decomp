#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Effects/AdoptAllyFoundedReligions.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdoptAllyFoundedReligions.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>> autoregAdoptAllyFoundedReligions;
}
