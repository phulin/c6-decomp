#include "GameCore/AI/GreatWorkComboInfo.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void combo_lifetimes() {
    GameCore::AI::GreatWorkComboInfo info;
    check(info.Index == -1 && info.GreatWorkListIndices.empty() && info.ObjectTypes.empty() &&
          info.Creators.empty() && info.Eras.empty() && info.Civilizations.empty() &&
          info.Building == -1 && info.OriginalSlot == -1 && info.ThemedByCreator &&
          info.ThemedByEra && info.DuplicateCreators == 0 && info.DuplicateEras == 0 &&
          info.BaseYieldScore == GameCore::FixedPoint{0} &&
          info.BaseTourismScore == GameCore::FixedPoint{0} &&
          info.WorkingScore == GameCore::FixedPoint{0} &&
          info.AssignedScore == GameCore::FixedPoint{0} && info.GoalBuilding == -1,
          "default GreatWorkComboInfo matches native scalar defaults and empty vectors");

    info.Index = 7;
    info.GreatWorkListIndices.push_back(GameCore::GreatWorkListIndex{11});
    info.ObjectTypes.push_back(GameCore::GreatWorkObjectTypes{2});
    info.Creators.push_back(GameCore::GreatPersonIndividualTypes{5});
    info.Eras.push_back(GameCore::EraTypes{3});
    info.Civilizations.push_back(GameCore::PlayerTypes{1});
    info.Building = 9;
    info.OriginalSlot = 2;
    info.ThemedByCreator = false;
    info.ThemedByEra = false;
    info.DuplicateCreators = 1;
    info.DuplicateEras = 2;
    info.BaseYieldScore = GameCore::FixedPoint{4};
    info.BaseTourismScore = GameCore::FixedPoint{8};
    info.WorkingScore = GameCore::FixedPoint{12};
    info.AssignedScore = GameCore::FixedPoint{16};
    info.GoalBuilding = 14;

    GameCore::AI::GreatWorkComboInfo copied(info);
    check(copied.Index == 7 && copied.GreatWorkListIndices.size() == 1 &&
          copied.GreatWorkListIndices[0] == GameCore::GreatWorkListIndex{11} &&
          copied.ObjectTypes.size() == 1 && copied.Creators.size() == 1 &&
          copied.Eras.size() == 1 && copied.Civilizations.size() == 1 &&
          copied.Building == 9 && copied.OriginalSlot == 2 && !copied.ThemedByCreator &&
          !copied.ThemedByEra && copied.DuplicateCreators == 1 && copied.DuplicateEras == 2 &&
          copied.BaseYieldScore == GameCore::FixedPoint{4} &&
          copied.BaseTourismScore == GameCore::FixedPoint{8} &&
          copied.WorkingScore == GameCore::FixedPoint{12} &&
          copied.AssignedScore == GameCore::FixedPoint{16} && copied.GoalBuilding == 14,
          "copy constructor duplicates all vectors and scalar fields");
    info.GreatWorkListIndices.clear();
    check(copied.GreatWorkListIndices.size() == 1, "copy owns independent vector storage");

    GameCore::AI::GreatWorkComboInfo copy_assigned;
    copy_assigned = copied;
    check(copy_assigned.Index == 7 && copy_assigned.GreatWorkListIndices.size() == 1 &&
          copy_assigned.GoalBuilding == 14 && copy_assigned.WorkingScore == GameCore::FixedPoint{12},
          "copy assignment duplicates all fields");

    GameCore::AI::GreatWorkComboInfo moved(std::move(copied));
    check(moved.Index == 7 && moved.GreatWorkListIndices.size() == 1 &&
          copied.GreatWorkListIndices.empty() && moved.Civilizations.size() == 1 &&
          copied.Civilizations.empty(),
          "move constructor transfers vector storage");

    GameCore::AI::GreatWorkComboInfo move_assigned;
    move_assigned = std::move(moved);
    check(move_assigned.Index == 7 && move_assigned.GreatWorkListIndices.size() == 1 &&
          moved.GreatWorkListIndices.empty() && move_assigned.AssignedScore == GameCore::FixedPoint{16},
          "move assignment transfers vector storage");
}

} // namespace

int main() {
    try {
        combo_lifetimes();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x20543e0 GreatWorkComboInfo::GreatWorkComboInfo
// XP2 test 0x2054730 GreatWorkComboInfo::CanCombine
// XP2 test 0x20548a0 GreatWorkComboInfo::operator+
