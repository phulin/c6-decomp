#pragma once

#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"

#include <iosfwd>

namespace GameCore::AI { struct ValueManager; }

namespace Simulation::Initialization {

struct TreasuryStream {
    GameCore::Player::Treasury& treasury;
    std::span<const std::uint32_t> improvements;

    static std::ostream& WriteDeal(std::ostream&, const GoldDealKey&);
    static std::istream& ReadDeal(std::istream&, GoldDealKey&);
    std::ostream& WriteTreasury(std::ostream&) const;
    std::istream& ReadTreasury(std::istream&) const;
};

struct ResourcesStream {
    GameCore::Player::Resources& resources; // Initialized with the owner's live visibility view.
    const GameCore::AI::ValueManager& definitions;

    std::ostream& WriteCityResource(std::ostream&, const CityResource&) const;
    std::istream& ReadCityResource(std::istream&, CityResource&) const;
    std::ostream& WriteRates(std::ostream&) const;
    std::istream& ReadRates(std::istream&) const;
    std::ostream& WriteResources(std::ostream&) const;
    std::istream& ReadResources(std::istream&) const;
};

} // namespace Simulation::Initialization
