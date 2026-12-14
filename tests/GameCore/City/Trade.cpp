#include "GameCore/City/Trade.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace Simulation::Test {

void city_rates() {
    using Simulation::Trade::Int;
    const auto check = [](bool ok, const char* message) {
        if (!ok) throw std::runtime_error(message);
    };
    GameCore::City::Trade c;
    check(c.m_pCity.IsNULL() && c.m_vbConstructedTradingPosts.size() == 64 &&
          std::none_of(c.m_vbConstructedTradingPosts.begin(), c.m_vbConstructedTradingPosts.end(), [](bool post) { return post; }) &&
          c.m_axYieldPerMajorTradePartner.empty() && !c.GetNumForeignRoutesPassingThrough(), "empty city trade component");
    c.ChangeFlatYieldBonusForDomestic(GameCore::YieldTypes{0}, GameCore::FixedPoint::FromRaw(83));
    c.m_vbConstructedTradingPosts[63] = true;
    c.ChangeNumForeignRoutesPassingThrough(3);
    c.InitializeLists(3);
    check(c.m_vbConstructedTradingPosts[63] && c.GetNumForeignRoutesPassingThrough() == 3 &&
          c.m_axYieldPerMajorTradePartner.size() == 3 && !c.GetFlatYieldBonusForDomestic(GameCore::YieldTypes{0}).raw, "initialization keeps post state");

    auto verify = [&](auto get, auto change, auto field) {
        check(!(c.*get)(GameCore::YieldTypes{-1}).raw && !(c.*get)(GameCore::YieldTypes{3}).raw && !(c.*get)(GameCore::YieldTypes{2}).raw, "city rate bounds and zero fill");
        (c.*change)(GameCore::YieldTypes{-1}, GameCore::FixedPoint::FromRaw(4));
        (c.*change)(GameCore::YieldTypes{3}, GameCore::FixedPoint::FromRaw(5));
        (c.*change)(GameCore::YieldTypes{2}, GameCore::FixedPoint::FromRaw(std::numeric_limits<Int>::max()));
        (c.*change)(GameCore::YieldTypes{2}, GameCore::FixedPoint::FromRaw(2));
        check((c.*get)(GameCore::YieldTypes{2}).raw == std::numeric_limits<Int>::min() + 1 && (c.*field)[2].raw == (c.*get)(GameCore::YieldTypes{2}).raw &&
              !(c.*get)(GameCore::YieldTypes{1}).raw && !(c.*get)(GameCore::YieldTypes{3}).raw && c.m_axYieldPerMajorTradePartner.size() == 3, "independent wrapping city rate");
    };
    verify(&GameCore::City::Trade::GetFlatYieldBonusToOthersForDomestic,
           &GameCore::City::Trade::ChangeFlatYieldBonusToOthersForDomestic, &GameCore::City::Trade::m_axFlatYieldBonusToOthersForDomestic);
    verify(&GameCore::City::Trade::GetFlatYieldBonusToOthers,
           &GameCore::City::Trade::ChangeFlatYieldBonusToOthers, &GameCore::City::Trade::m_axFlatYieldBonusToOthers);
    verify(&GameCore::City::Trade::GetFlatYieldBonusFromOthers,
           &GameCore::City::Trade::ChangeFlatYieldBonusFromOthers, &GameCore::City::Trade::m_axFlatYieldBonusFromOthers);
    verify(&GameCore::City::Trade::GetFlatYieldBonusForDomestic,
           &GameCore::City::Trade::ChangeFlatYieldBonusForDomestic, &GameCore::City::Trade::m_axFlatYieldBonusForDomestic);
    verify(&GameCore::City::Trade::GetFlatYieldBonusForInternational,
           &GameCore::City::Trade::ChangeFlatYieldBonusForInternational, &GameCore::City::Trade::m_axFlatYieldBonusForInternational);
    verify(&GameCore::City::Trade::GetYieldPerLocalBonusResourceForDomestic,
           &GameCore::City::Trade::ChangeYieldPerLocalBonusResourceForDomestic, &GameCore::City::Trade::m_axYieldPerLocalBonusResourceForDomestic);
    verify(&GameCore::City::Trade::GetYieldPerLocalBonusResourceForInternational,
           &GameCore::City::Trade::ChangeYieldPerLocalBonusResourceForInternational, &GameCore::City::Trade::m_axYieldPerLocalBonusResourceForInternational);
    verify(&GameCore::City::Trade::GetYieldPerDestinationLuxuryResourceForInternational,
           &GameCore::City::Trade::ChangeYieldPerDestinationLuxuryResourceForInternational, &GameCore::City::Trade::m_axYieldPerDestinationLuxuryResourceForInternational);
    verify(&GameCore::City::Trade::GetYieldPerLocalLuxuryResourceForInternational,
           &GameCore::City::Trade::ChangeYieldPerLocalLuxuryResourceForInternational, &GameCore::City::Trade::m_axYieldPerLocalLuxuryResourceForInternational);
    verify(&GameCore::City::Trade::GetYieldPerDestinationStrategicResourceForDomestic,
           &GameCore::City::Trade::ChangeYieldPerDestinationStrategicResourceForDomestic, &GameCore::City::Trade::m_axYieldPerDestinationStrategicResourceForDomestic);
    verify(&GameCore::City::Trade::GetYieldPerDestinationStrategicResourceForInternational,
           &GameCore::City::Trade::ChangeYieldPerDestinationStrategicResourceForInternational, &GameCore::City::Trade::m_axYieldPerDestinationStrategicResourceForInternational);
    verify(&GameCore::City::Trade::GetYieldPerLocalStrategicResourceForInternational,
           &GameCore::City::Trade::ChangeYieldPerLocalStrategicResourceForInternational, &GameCore::City::Trade::m_axYieldPerLocalStrategicResourceForInternational);
    verify(&GameCore::City::Trade::GetYieldPerMajorTradePartner,
           &GameCore::City::Trade::ChangeYieldPerMajorTradePartner, &GameCore::City::Trade::m_axYieldPerMajorTradePartner);
    c.ChangeYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes{-1}, GameCore::FixedPoint::FromRaw(3));
    c.ChangeYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes{3}, GameCore::FixedPoint::FromRaw(9));
    c.ChangeYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes{1}, GameCore::FixedPoint::FromRaw(17));
    c.ChangeYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes{1}, GameCore::FixedPoint::FromRaw(-20));
    c.InitializeLists(2);
    c.InitializeLists(4);
    check(c.m_axYieldPerMajorTradePartner.size() == 4 && c.m_axYieldFromForeignRoutesPassingThrough[1].raw == -3 &&
          !c.m_axYieldFromForeignRoutesPassingThrough[3].raw && !c.GetYieldPerMajorTradePartner(GameCore::YieldTypes{2}).raw &&
          !c.GetFlatYieldBonusToOthers(GameCore::YieldTypes{2}).raw && c.m_vbConstructedTradingPosts[63], "resize keeps common prefix and zeroes tail");
    c.InitializeLists(0);
    check(c.m_axYieldPerMajorTradePartner.empty() && !c.GetFlatYieldBonusForDomestic(GameCore::YieldTypes{0}).raw, "zero yield definitions");
}

} // namespace Simulation::Test

// XP2 test 0x28c8850 Trade::toString
