#include "GameEffects/Effects/AdjustCityIgnoreStrategicResourceRequirements.hpp"
#include "c6/found_city/found_city.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3490
const char* AdjustCityIgnoreStrategicResourceRequirements::GetTypeName() { return "EFFECT_ADJUST_CITY_IGNORE_STRATEGIC_RESOURCE_REQUIREMENTS"; }

// Linux XP2 RVA 0x23a34a0
void AdjustCityIgnoreStrategicResourceRequirements::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x257bd70
AdjustCityIgnoreStrategicResourceRequirements::AdjustCityIgnoreStrategicResourceRequirements() = default;

// Linux XP2 RVA 0x2435b70
AdjustCityIgnoreStrategicResourceRequirements::~AdjustCityIgnoreStrategicResourceRequirements() = default;

// Linux XP2 RVA 0x23a34b0
bool AdjustCityIgnoreStrategicResourceRequirements::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor args(definition, context);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x23a3510
bool AdjustCityIgnoreStrategicResourceRequirements::Apply(c6::found_city::Record& object) {
    object.EditBuildQueue().SetIgnoreStrategicResourceRequirements(m_Ignore);
    return true;
}

// Linux XP2 RVA 0x23a3530
bool AdjustCityIgnoreStrategicResourceRequirements::Remove(c6::found_city::Record& object) {
    object.EditBuildQueue().SetIgnoreStrategicResourceRequirements(!m_Ignore);
    return true;
}

} // namespace GameEffects::Effects
