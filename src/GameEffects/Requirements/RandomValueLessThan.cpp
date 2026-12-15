#include "GameEffects/Requirements/RandomValueLessThan.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "FixedPointT.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2390e80
const char* RandomValueLessThan::GetTypeName() { return "REQUIREMENT_RANDOM_VALUE_LESS_THAN_OR_EQUAL_TO"; }

// Linux XP2 RVA 0x2390e90
void RandomValueLessThan::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x254e690
RandomValueLessThan::RandomValueLessThan(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x2435590
RandomValueLessThan::~RandomValueLessThan() = default;

// Linux XP2 RVA 0x2390ea0
bool RandomValueLessThan::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto args = data_.Arguments(parameters);
    using Q8 = FixedPointT<8>;
    auto chance = args.GetNumericValue("Chance", 0);
    const auto index = Q8::AsInt(args.GetNumericValue("Index", 0));
    const auto scaling = args.GetStringValue("Scaling", "");
    const auto subject = data_.Resolve(GetSubject());
    auto* random = subject ? subject->QueryInterface<GameEffects::IRandomInterface>() : nullptr;
    if (args.GetBooleanValue("PopulationScaling", false)) {
        auto* plot = subject ? subject->QueryInterface<GameEffects::IPlotInterface>() : nullptr;
        if (plot && plot->GetPlotIndex() >= 0 && plot->GetPlotLocation().IsValid()) {
            if (auto* city = data_.OwningCity(*plot))
                chance = std::int32_t(std::uint32_t(chance) * city->city.GetPopulation());
        }
    }
    if (!random) {
        SetState(GameEffects::RequirementState::NeverMet);
        return true;
    }
    const auto roll = random->GetRandomValue(index);
    if (!scaling.empty()) {
        const auto speed = data_.Scale(100, GameCore::Utilities::MakeHash(scaling.c_str()));
        const auto numerator = std::int32_t(std::uint32_t(chance) * 100);
        chance = std::int32_t(std::int64_t(numerator) / speed);
    }
    SetState(roll <= Q8::AsInt(chance) ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
