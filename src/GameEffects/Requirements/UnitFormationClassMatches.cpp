#include "GameEffects/Requirements/UnitFormationClassMatches.hpp"

#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396b20
const char* UnitFormationClassMatches::GetTypeName() { return "REQUIREMENT_UNIT_FORMATION_CLASS_MATCHES"; }

// Linux XP2 RVA 0x2396b30
void UnitFormationClassMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2559420
UnitFormationClassMatches::UnitFormationClassMatches(c6::modifiers::events::PlotEvents& bindings)
    : data_(bindings) {}

// Linux XP2 RVA 0x2435670
UnitFormationClassMatches::~UnitFormationClassMatches() = default;

// Linux XP2 RVA 0x2396b40
bool UnitFormationClassMatches::OnInitialize(const c6::requirements::Parameters& parameters) {
    const auto expected = data_.Arguments(parameters).GetStringValue("UnitFormationClass", "");
    const auto* view = dynamic_cast<const c6::modifiers::events::UnitInterface*>(data_.Resolve(GetSubject()).get());
    const auto* unit = view ? view->GetUnit() : nullptr;
    const auto* row = unit && data_.unit_definitions ? data_.unit_definitions->At(unit->GetType()) : nullptr;
    const auto* name = row ? row->GetFormationClass() : nullptr;
    SetState(name && expected == name ? c6::requirements::AlwaysMet : c6::requirements::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
