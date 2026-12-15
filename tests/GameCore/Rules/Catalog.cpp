#include "GameCore/Utilities/Estimates.hpp"
#include "GameCore/City/ProductionRules.hpp"
#include "GameCore/Game/Calendar/TurnDates.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Gold.hpp"

#include <cstdint>
#include <iostream>

void compare_catalog(const char* path);

// The optional stock catalog adds definition checks after the numeric fixture rows.
int main(int argc, char** argv) {
    if (argc > 2) return 2;
    std::ios::sync_with_stdio(false);
    constexpr Simulation::Economic standard{100};
    const Simulation::Congress::Rules rules;
    GameCore::Congress::Resolution ballot;
    const Simulation::ProductionCosts costs{.tech_percent = 0, .civic_percent = 0, .game_escalation = 1000};
    std::int32_t kind, a, b, c;
    while (std::cin >> kind >> a >> b >> c) {
        switch (kind) {
        case 1:
            std::cout << Simulation::GetTurnMonthForGame(a) << ' ' << Simulation::GetTurnYearForGame(a) << '\n';
            break;
        case 2:
            std::cout << Simulation::GetTurnFromDate(a, b) << '\n';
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
            std::cout << GameCore::Utilities::ComputeTurnsLeft(a, b, c) << ' '
                      << GameCore::Utilities::ComputePercentComplete(a, b) << '\n';
            break;
        case 5:
            std::cout << rules.GetFavorCostOfVotes(a) << ' ' << rules.GetMaxVoteswithFavor(b) << '\n';
            break;
        case 6: {
            bool accepted = false;
            if (c == 0)
                accepted = ballot.SetPlayerVotes(a, b);
            else
                ballot.Reset(c == 2);
            std::cout << accepted << ' ' << ballot.GetPlayerVotes(a) << ' ' << ballot.GetTotalVotes();
            for (int i = 0; i < 64; ++i)
                std::cout << ' ' << ballot.GetPlayerVotes(i);
            std::cout << '\n';
            break;
        }
        case 7:
            std::cout << Simulation::Combat::GetStrengthReductionForDamage(a, b, c) << '\n';
            break;
        case 8: {
            const Simulation::Combat::Strength unit{a, b}, opponent{c, 0};
            std::cout << Simulation::Combat::CalculateUnitVsUnitDamage(unit, opponent) << ' '
                      << Simulation::Combat::CalculateUnitVsUnitDamage(opponent, unit) << '\n';
            break;
        }
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 18: {
            const auto production = costs.ComputeCostEscalation(kind - 10, a, b, c);
            const auto purchase = Simulation::CityPurchase::CalculatePurchaseCostFromProductionCost;
            std::cout << production << ' ' << purchase(production, Simulation::PurchaseYield::gold)
                      << ' ' << purchase(production, Simulation::PurchaseYield::faith) << '\n';
            break;
        }
        default:
            return 2;
        }
    }
    if (argc == 2) compare_catalog(argv[1]);
    return std::cin.eof() && std::cout.flush() ? 0 : 1;
}
