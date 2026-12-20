#include "GameCore/AI/DealItemEval.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void deal_item_eval_lifetimes() {
    using GameCore::AI::DealItemEval;
    DealItemEval a(5, 60), b(6, 40);
    auto pair = a + b;
    check(pair.DealItemIndex == 0 && pair.DealItemValue == 100 && pair.NumItems == 2,
          "inclusive 100-point sum");
    b.DealItemValue = 60;
    b.NumItems = 3;
    check((a + b).NumItems == 3 && (a + b).DealItemIndex == 0, "over-cap tie takes right count");
    b.DealItemValue = 90;
    check(a > b && !(b > a) && pair > a && !(pair > pair), "prefer fewer than three then compare value");
    GameCore::AI::DealItemEval empty;
    check(empty.DealItemIndex == 0 && empty.DealItemValue == GameCore::FixedPoint{0} &&
          empty.NumItems == 0,
          "default DealItemEval initializes all fields to zero");

    const auto val = GameCore::FixedPoint::FromRaw(0x0380);
    GameCore::AI::DealItemEval item(5, val);
    check(item.DealItemIndex == 5 && item.DealItemValue == val && item.NumItems == 1,
          "value constructor sets index, fixed-point value, and item count 1");

    GameCore::AI::DealItemEval copied(item);
    check(copied.DealItemIndex == 5 && copied.DealItemValue == val && copied.NumItems == 1,
          "copy constructor preserves all fields");

    GameCore::AI::DealItemEval moved(std::move(copied));
    check(moved.DealItemIndex == 5 && moved.DealItemValue == val && moved.NumItems == 1,
          "move constructor preserves all fields");

    GameCore::AI::DealItemEval copy_assigned;
    copy_assigned = moved;
    check(copy_assigned.DealItemIndex == 5 && copy_assigned.DealItemValue == val &&
          copy_assigned.NumItems == 1,
          "copy assignment preserves all fields");

    GameCore::AI::DealItemEval move_assigned;
    move_assigned = std::move(copy_assigned);
    check(move_assigned.DealItemIndex == 5 && move_assigned.DealItemValue == val &&
          move_assigned.NumItems == 1,
          "move assignment preserves all fields");
}

} // namespace

int main() {
    try {
        deal_item_eval_lifetimes();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
