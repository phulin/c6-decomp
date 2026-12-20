#include "GameCore/AI/GreatWorkComboInfo.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void combineWorks() {
    using namespace GameCore;
    AI::GreatWorkComboInfo a;
    a.Index = 1;
    a.GreatWorkListIndices.push_back(GreatWorkListIndex{4});
    a.ObjectTypes.push_back(GreatWorkObjectTypes{0});
    a.Creators.push_back(GreatPersonIndividualTypes{2});
    a.Eras.push_back(EraTypes{-1});
    a.Civilizations.push_back(PlayerTypes{3});
    a.ThemedByEra = false;
    a.Building = 2;
    a.OriginalSlot = 1;
    a.BaseYieldScore = 4;
    a.BaseTourismScore = 2;
    a.WorkingScore = 8;
    auto b = a;
    b.GreatWorkListIndices[0] = GreatWorkListIndex{5};
    b.Building = 3;
    b.BaseYieldScore = 10;
    b.WorkingScore = 3;
    const auto duplicate = a + b;
    check(duplicate.DuplicateCreators == 2 && !duplicate.ThemedByCreator && duplicate.Building == -1 &&
          duplicate.Index == -1 && duplicate.OriginalSlot == -1 && duplicate.WorkingScore == FixedPoint{11} &&
          duplicate.BaseYieldScore == FixedPoint{4}, "creator duplication counts both works and preserves left base score");
    b.Creators[0] = GreatPersonIndividualTypes{3};
    check((a + b).ThemedByCreator, "distinct creators of one object type");
    b.ObjectTypes[0] = GreatWorkObjectTypes{1};
    check(a.CanCombine(b) && !(a + b).ThemedByCreator, "different objects can combine with known creators");
    b.Creators[0] = GreatPersonIndividualTypes{-1};
    b.Eras[0] = EraTypes{0};
    const auto invalid = a + b;
    check(!a.CanCombine(b) && invalid.Index == a.Index && invalid.GreatWorkListIndices.size() == 1 &&
          invalid.BaseYieldScore == FixedPoint{} && invalid.BaseTourismScore == FixedPoint{} &&
          invalid.WorkingScore == a.WorkingScore, "incompatible works retain left identity but clear base scores");
    a.Creators[0] = GreatPersonIndividualTypes{-1};
    a.Eras[0] = EraTypes{0};
    a.ThemedByEra = b.ThemedByEra = true;
    check(a.CanCombine(b) && (a + b).DuplicateEras == 2 && !(a + b).ThemedByEra,
          "same civilization counts both artifacts");
    b.Civilizations[0] = PlayerTypes{4};
    check((a + b).ThemedByEra, "same era with different civilizations");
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
        combineWorks();
        combo_lifetimes();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
