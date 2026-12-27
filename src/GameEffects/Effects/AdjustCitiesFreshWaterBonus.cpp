#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustCitiesFreshWaterBonus.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCitiesFreshWaterBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2345810
const char * AdjustCitiesFreshWaterBonus::GetTypeName() { return "EFFECT_ADJUST_CITIES_FRESHWATER_HOUSING_BONUS"; }

// Linux XP2 RVA 0x2345820
void AdjustCitiesFreshWaterBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2345830
bool AdjustCitiesFreshWaterBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bHasBonus = args.GetBooleanValue("HasBonus", false);
    return true;
}

// Linux XP2 RVA 0x2345890
bool AdjustCitiesFreshWaterBonus::Apply(GameEffects::PlayerReference object) {
    object->EditCities().SetCitiesFreshWaterHousingBonus(m_bHasBonus);
    return true;
}

// Linux XP2 RVA 0x23458b0
bool AdjustCitiesFreshWaterBonus::Remove(GameEffects::PlayerReference object) {
    object->EditCities().SetCitiesFreshWaterHousingBonus(!m_bHasBonus);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCitiesFreshWaterBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>> autoregAdjustCitiesFreshWaterBonus;
}
