#include "c6/calendar.hpp"
#include "c6/growth.hpp"
#include "c6/production.hpp"

#include <cstdint>
#include <iostream>

// Test adapter for the same numeric rows sent to the initialized native fixture.
int main() {
    std::ios::sync_with_stdio(false);
    constexpr c6::Economic standard{100};
    std::int32_t kind, a, b, c;
    while (std::cin >> kind >> a >> b >> c) {
        switch (kind) {
        case 1:
            std::cout << c6::GetTurnMonthForGame(a) << ' ' << c6::GetTurnYearForGame(a) << '\n';
            break;
        case 2:
            std::cout << c6::GetTurnFromDate(a, b) << '\n';
            break;
        case 3: {
            const auto level = standard.GetHappinessFromSurplusAmenities(c);
            std::cout << standard.GetGrowthThreshold(a) << ' ' << standard.GetFoodConsumption(a)
                      << ' ' << standard.GetHousingSurplusReduction(b) << ' ' << standard.GetAmenitiesNeeded(a)
                      << ' ' << static_cast<int>(level) << ' '
                      << standard.GetHappinessGrowthModifier(level) << '\n';
            break;
        }
        case 4:
            std::cout << c6::Utilities::ComputeTurnsLeft(a, b, c) << ' '
                      << c6::Utilities::ComputePercentComplete(a, b) << '\n';
            break;
        default:
            return 2;
        }
    }
    return std::cin.eof() && std::cout.flush() ? 0 : 1;
}
