#pragma once

#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"

#include <iosfwd>

namespace c6::plot_yield { struct Definitions; }

namespace c6::initialization {

struct TreasuryStream {
    Treasury& treasury;
    std::span<const std::uint32_t> improvements;

    static std::ostream& WriteDeal(std::ostream&, const GoldDealKey&);
    static std::istream& ReadDeal(std::istream&, GoldDealKey&);
    std::ostream& WriteTreasury(std::ostream&) const;
    std::istream& ReadTreasury(std::istream&) const;
};

struct ResourcesStream {
    PlayerResources& resources; // Initialized with the owner's live visibility view.
    const plot_yield::Definitions& definitions;

    std::ostream& WriteCityResource(std::ostream&, const CityResource&) const;
    std::istream& ReadCityResource(std::istream&, CityResource&) const;
    std::ostream& WriteRates(std::ostream&) const;
    std::istream& ReadRates(std::istream&) const;
    std::ostream& WriteResources(std::ostream&) const;
    std::istream& ReadResources(std::istream&) const;
};

} // namespace c6::initialization
