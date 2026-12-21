#include "GameCore/Governor/GrievenceScoreModifier.hpp"
#include "GameCore/Governor/GrievenceScoreModifierList.hpp"
#include "GameCore/Player/TourismLocation.hpp"
#include "Types/Vector.inl"

#include <cassert>

// Exercise the linked collection operations independently of the game context
// needed by the owner constructors.
namespace GameCore::Governor::Detail {
void RemoveGrievances(GrievenceScoreModifierList& scores, int iDelta, int iTurns);
}
namespace GameCore::Player::Detail {
int TouristsAt(const eastl::vector<TourismLocation>& locations, int iPlotIndex);
}
namespace GameCore::Player::Detail {
int CountTechs(const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& known, int repeats);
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
    assert(Player::Detail::CountTechs(known, 3) == 3);
    known.push_back(true);
    known.push_back(false);
    known.push_back(true);
    assert(Player::Detail::CountTechs(known, 0) == 2);
    assert(Player::Detail::CountTechs(known, 3) == 5);
}
