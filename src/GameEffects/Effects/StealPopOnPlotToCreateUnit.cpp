#include "GameEffects/Effects/StealPopOnPlotToCreateUnit.hpp"
#include "c6/fixed_point.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371170
const char* StealPopOnPlotToCreateUnit::GetTypeName() { return "EFFECT_STEAL_POP_ON_PLOT_TO_CREATE_UNIT"; }

// Linux XP2 RVA 0x2371180
void StealPopOnPlotToCreateUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2371670
bool StealPopOnPlotToCreateUnit::Remove(const c6::modifiers::Object&) {
    return false;
}

// Linux XP2 RVA 0x2371680
bool StealPopOnPlotToCreateUnit::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x24fa6f0
StealPopOnPlotToCreateUnit::StealPopOnPlotToCreateUnit(c6::modifiers::events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x2434d70
// Linux XP2 RVA 0x2434da0
StealPopOnPlotToCreateUnit::~StealPopOnPlotToCreateUnit() = default;

// Linux XP2 RVA 0x2371190
bool StealPopOnPlotToCreateUnit::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_UnitType = data_.UnitType(args);
    m_AllowUniqueOverride = args.GetBooleanValue("AllowUniqueOverride", true);
    m_AllowAlternative = args.GetBooleanValue("AllowAlternativeLocation", false);
    m_Amount = c6::FixedPointT<8>::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23712f0
bool StealPopOnPlotToCreateUnit::Apply(const c6::modifiers::Object& object) {
    return data_.Spawn(context, object, m_UnitType, m_AllowUniqueOverride, m_AllowAlternative, m_Amount);
}

} // namespace GameEffects::Effects
