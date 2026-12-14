#include "GameEffects/Effects/GrantFreeUnitOnPlot.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236b530
const char* GrantFreeUnitOnPlot::GetTypeName() { return "EFFECT_GRANT_FREE_UNIT_ON_PLOT"; }

// Linux XP2 RVA 0x236b540
void GrantFreeUnitOnPlot::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236b980
bool GrantFreeUnitOnPlot::Remove(const Simulation::Modifiers::Object&) {
    return false;
}

// Linux XP2 RVA 0x236b990
bool GrantFreeUnitOnPlot::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x24e8710
GrantFreeUnitOnPlot::GrantFreeUnitOnPlot(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x24345e0
// Linux XP2 RVA 0x2434610
GrantFreeUnitOnPlot::~GrantFreeUnitOnPlot() = default;

// Linux XP2 RVA 0x236b550
bool GrantFreeUnitOnPlot::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_UnitType = data_.UnitType(args);
    m_AllowUniqueOverride = args.GetBooleanValue("AllowUniqueOverride", true);
    m_AllowAlternative = args.GetBooleanValue("AllowAlternativeLocation", false);
    return true;
}

// Linux XP2 RVA 0x236b670
bool GrantFreeUnitOnPlot::Apply(const Simulation::Modifiers::Object& object) {
    return data_.Spawn(context, object, m_UnitType, m_AllowUniqueOverride, m_AllowAlternative, std::nullopt);
}

} // namespace GameEffects::Effects
