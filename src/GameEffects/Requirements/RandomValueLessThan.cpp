#include "GameEffects/Requirements/RandomValueLessThan.hpp"
#include "c6/initialization/make_hash.hpp"
#include "c6/modifiers/events/interfaces_objects.hpp"
#include "c6/fixed_point.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2390e80
const char* RandomValueLessThan::GetTypeName() { return "REQUIREMENT_RANDOM_VALUE_LESS_THAN_OR_EQUAL_TO"; }

// Linux XP2 RVA 0x2390e90
void RandomValueLessThan::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x254e690
RandomValueLessThan::RandomValueLessThan(c6::modifiers::events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x2435590
RandomValueLessThan::~RandomValueLessThan() = default;

// Linux XP2 RVA 0x2390ea0
bool RandomValueLessThan::OnInitialize(const c6::requirements::Parameters& parameters) {
    const auto args = data_.Arguments(parameters);
    using Q8 = c6::FixedPointT<8>;
    auto chance = args.GetNumericValue("Chance", 0);
    const auto index = Q8::AsInt(args.GetNumericValue("Index", 0));
    const auto scaling = args.GetStringValue("Scaling", "");
    const auto subject = data_.Resolve(GetSubject());
    auto* random = dynamic_cast<c6::modifiers::events::RandomInterface*>(subject.get());
    if (args.GetBooleanValue("PopulationScaling", false)) {
        auto* plot = dynamic_cast<c6::modifiers::events::PlotInterface*>(subject.get());
        if (plot && plot->GetPlot() && plot->GetPlotLocation().IsValid()) {
            if (auto* city = data_.OwningCity(*plot))
                chance = std::int32_t(std::uint32_t(chance) * city->city.GetPopulation());
        }
    }
    if (!random) {
        SetState(c6::requirements::NeverMet);
        return true;
    }
    const auto roll = random->GetRandomValue(index);
    if (!scaling.empty()) {
        const auto speed = data_.Scale(100, c6::initialization::MakeHash(scaling.c_str()));
        const auto numerator = std::int32_t(std::uint32_t(chance) * 100);
        chance = std::int32_t(std::int64_t(numerator) / speed);
    }
    SetState(roll <= Q8::AsInt(chance) ? c6::requirements::AlwaysMet : c6::requirements::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
