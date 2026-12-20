#include "GameEffects/Effects/PurchaseProductionInCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2371080
bool GameEffects::Effects::PurchaseProductionInCity::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370f10
const char * PurchaseProductionInCity::GetTypeName() { return "EFFECT_PURCHASE_PRODUCTION_IN_CITY"; }

// Linux XP2 RVA 0x2370f20
void PurchaseProductionInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2370f30
bool PurchaseProductionInCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x2371070
bool PurchaseProductionInCity::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects
