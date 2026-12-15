#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Player/TouristCount.hpp"
#include <EASTL/vector.h>
#include <span>

namespace GameCore::Player {

class TourismLocation {
public:
    TourismLocation();
    ~TourismLocation();
    TourismLocation(TourismLocation&&) noexcept;
    TourismLocation& operator=(TourismLocation&&) noexcept;
    TourismLocation& operator=(const TourismLocation&);
    TourismLocation(const TourismLocation&);

    [[nodiscard]] bool MatchesPlot(int index) const;
    [[nodiscard]] bool MatchesVisitorPlot(int index) const;
    static bool HigherTourism(const TourismLocation& first, const TourismLocation& second);
    static void Sort(std::span<TourismLocation> plots);

    // XP2 declaration 0x2a81b20
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    bool operator==(const TourismLocation&) const = default;

    // Default construction only initializes the vector.
    int m_iPlotIndex;  // 0x0
    int m_iLifetimeTourism;  // 0x4
    eastl::vector<GameCore::Player::TouristCount> m_aTouristCounts;  // 0x8
};

} // namespace GameCore::Player
