#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/Effects/AdjustCityFreePower.hpp"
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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ceab0
const char * AdjustCityFreePower::GetTypeName() { return "EFFECT_ADJUST_CITY_FREE_POWER"; }

// Linux XP2 RVA 0x23ceac0
void AdjustCityFreePower::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cead0
bool AdjustCityFreePower::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    const auto source = args.GetStringValue("SourceType", "");
    m_SourceType = GameCore::Definition::Utility::NameToFreePowerSourceType(GameCore::Utilities::MakeHash(source.c_str()));
    return true;
}

} // namespace GameEffects::Effects
