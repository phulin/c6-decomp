#include "GameEffects/Requirements/UnitHasPromotion.hpp"

#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396fb0
const char* UnitHasPromotion::GetTypeName() { return "REQUIREMENT_UNIT_HAS_PROMOTION"; }

// Linux XP2 RVA 0x2396fc0
void UnitHasPromotion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x255a630
UnitHasPromotion::UnitHasPromotion(c6::requirements::UnitConditions& data) : UnitConstant(data) {}

// Linux XP2 RVA 0x2435690
UnitHasPromotion::~UnitHasPromotion() = default;

// Linux XP2 RVA 0x2396fd0
bool UnitHasPromotion::OnInitialize(const c6::requirements::Parameters& parameters) {
    c6::modifiers::ArgumentProcessor arguments(parameters.definition->GetArguments(), {});
    const auto promotion = arguments.GetDefinitionIndex(
        "UnitPromotionType", GameCore::Definitions::GetUnitPromotionDefinitions(), UINT32_MAX);
    auto state = c6::requirements::NeverMet;
    const auto& subject = GetSubject();
    const auto* unit = data_.has_unit && !data_.HasUnit(subject) ? nullptr : data_.Unit(subject);
    if (unit) {
        // The roster's experience lookup takes a mutable unit even for read-only queries.
        const auto& experience = data_.Grants().GetExperience(
            const_cast<c6::initialization::StartingUnit&>(*unit));
        if (experience.HasPromotion(static_cast<std::int32_t>(promotion)))
            state = c6::requirements::AlwaysMet;
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements
