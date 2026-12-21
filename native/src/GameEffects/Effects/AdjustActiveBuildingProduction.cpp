#include "GameCore/City/BuildQueue.hpp"
#include "GameEffects/Effects/AdjustActiveBuildingProduction.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23446f0
const char * AdjustActiveBuildingProduction::GetTypeName() { return "EFFECT_ADJUST_ACTIVE_BUILDING_PRODUCTION"; }

// Linux XP2 RVA 0x2344700
void AdjustActiveBuildingProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2344810
bool AdjustActiveBuildingProduction::Remove(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeProductionModifier(m_Building, static_cast<int>(0u - m_ProductionModifier));
    return true;
}

} // namespace GameEffects::Effects
