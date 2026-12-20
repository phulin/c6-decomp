#include "GameCore/Definition/StartEra.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x226edf0
StartEra::StartEra() = default;

StartEra::StartEra(std::uint32_t hash, std::int32_t year, std::int32_t rate)
    : type(hash), year(year), district_production_rate(rate) {}

std::unique_ptr<StartEra> StartEra::Create() {
    auto row = std::make_unique<StartEra>();
    row->starting_housing_capital = row->starting_housing_other_cities = 0;
    row->starting_population_capital = row->starting_population_other_cities = 0;
    return row;
}

// Linux XP2 RVA 0x2280590
// Linux XP2 RVA 0x22805c0
StartEra::~StartEra() = default;

} // namespace GameCore::Definition
