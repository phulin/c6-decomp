#include "Reconstruction/src/GameCore/Governor/GrievanceScores.inl"
#include "Reconstruction/src/GameCore/Player/ResearchedTechs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include <cassert>
#include <functional>

namespace GameCore::Player::Detail {
int TouristsAt(const eastl::vector<TourismLocation>& locations, int iPlotIndex);
}

int main() {
    using namespace GameCore;
    Governor::GrievenceScoreModifierList scores{{2, 4}, {3, 4}, {2, 4}, {2, 5}};
    Governor::Detail::RemoveGrievances(scores, 2, 4);
    assert(scores.size() == 2);
    assert(scores[0].m_iScore == 3 && scores[0].m_iTurns == 4);
    assert(scores[1].m_iScore == 2 && scores[1].m_iTurns == 5);
    Governor::Detail::RemoveGrievances(scores, 2, 4);
    assert(scores.size() == 2);

    eastl::vector<Player::TourismLocation> locations;
    locations.push_back({3, 10, {}});
    locations.push_back({7, 20, {{PlayerTypes{1}, 8}, {PlayerTypes{2}, 4}}});
    locations.push_back({3, 30, {{PlayerTypes{1}, 1}}});
    assert(Player::Detail::TouristsAt(locations, 3) == 0);
    assert(Player::Detail::TouristsAt(locations, 7) == 8);
    assert(Player::Detail::TouristsAt(locations, 9) == 0);

    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> known;
    const int repeated = 3;
    assert(Player::Detail::CountTechs(known, std::cref(repeated), false) == 0);
    assert(Player::Detail::CountTechs(known, std::cref(repeated), true) == 3);
    known.push_back(true);
    known.push_back(false);
    known.push_back(true);
    assert(Player::Detail::CountTechs(known, std::cref(repeated), false) == 2);
    assert(Player::Detail::CountTechs(known, std::cref(repeated), true) == 5);
}
