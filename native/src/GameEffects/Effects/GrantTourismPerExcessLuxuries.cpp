#include "FixedPointT.inl"
#include "GameEffects/Effects/GrantTourismPerExcessLuxuries.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236d8d0
bool GameEffects::Effects::GrantTourismPerExcessLuxuries::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236d700
const char * GrantTourismPerExcessLuxuries::GetTypeName() { return "EFFECT_GRANT_TOURISM_PER_EXCESS_LUXURIES"; }

// Linux XP2 RVA 0x236d710
void GrantTourismPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236d720
bool GrantTourismPerExcessLuxuries::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236d8c0
bool GrantTourismPerExcessLuxuries::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects
