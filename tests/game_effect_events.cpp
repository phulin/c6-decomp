#include "c6/game_effect_events.hpp"
#include "c6/unit_lifetime.hpp"

#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::modifiers;

void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

struct Token : ModifierObject {
    Token(Id key, bool temp = false) : ModifierObject(0), key(key) { temporary = temp; }
    bool Equal(const ModifierObject& other) const override {
        return key == static_cast<const Token&>(other).key;
    }
    Id key;
};

void pool() {
    ObjectPool pool;
    check(pool.GetNextInstanceId() == 1 && pool.GetObjects().empty(), "empty pool");
    auto first = pool.Share(std::make_shared<Token>(1));
    auto second = pool.Share(std::make_shared<Token>(2));
    auto temp = pool.Share(std::make_shared<Token>(1, true));
    check(first->GetInstanceId() == 1 && second->GetInstanceId() == 2 && temp->GetInstanceId() == -1 &&
          pool.GetNextInstanceId() == 3 && pool.GetObjects().size() == 2, "separate numbering");
    check(pool.Share(std::make_shared<Token>(1)) == first && pool.Share(std::make_shared<Token>(1, true)) == temp &&
          pool.FindObject(-1) == temp && pool.FindObject(2) == second && !pool.FindObject(0), "canonical handles");
    first.reset();
    temp.reset();
    check(!pool.FindObject(1) && !pool.FindObject(-1) && pool.GetObjects().size() == 2, "weak storage");
    pool.Trim();
    check(pool.GetObjects().size() == 1 && pool.GetObjects()[0].second.lock() == second, "trim both indexes");
    pool.SetNextInstanceId(21);
    auto third = std::make_shared<Token>(2);
    pool.Append(third);
    check(pool.FindObject(21) == third && !pool.FindObject(20) && pool.GetNextInstanceId() == 22 &&
          pool.Share(std::make_shared<Token>(2)) == second, "append bypasses sharing");
    pool.ClearObjects();
    check(pool.GetObjects().empty() && !pool.FindObject(2) && !pool.FindObject(21) &&
          pool.GetNextInstanceId() == 22 && pool.Share(std::make_shared<Token>(2)) != second &&
          pool.Share(std::make_shared<Token>(1, true))->GetInstanceId() == -2, "clear preserves counters");
}

void movement_signals() {
    GameEventHandler::Movement moved;
    initialization::StartingUnit a{4, 1, 27}, b{4, 1, 28}, c{1, 1, 27};
    std::string trace;
    {
        GameEventHandler events;
        events.BindMovement(moved);
        events.Listen([&] { trace += 'X'; });
        auto off = events.WhenUnitMoves(unit_lifetime::GetComponentID(a),
            [&](const auto& unit, PlotCoord from, PlotCoord to) {
                check(&unit == &a && from == PlotCoord{2, 3} && to == PlotCoord{4, 5}, "movement data");
                trace += 'U';
            });
        events.WhenPlayerUnitMoves(4, [&](const auto& unit, PlotCoord, PlotCoord) {
            trace += &unit == &a ? 'A' : 'B';
        });
        moved.Emit(a, {2, 3}, {4, 5});
        moved.Emit(b, {}, {});
        moved.Emit(c, {}, {});
        off();
        moved.Emit(a, {}, {});
        check(trace == "UABA", "unit then owner, independent cancellation");
    }
    check(trace == "UABAX" && moved.Empty(), "disconnect subscriptions on destruction");
}
} // namespace

int main() {
    pool();
    movement_signals();
}

#if 0 // XP2 scaffold
// GameEffects::GameEventHandler
// XP2 test 0x23de2b0
void test_0x23de2b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23de2b0";
}
// XP2 test 0x23e7cf0
void test_0x23e7cf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e7cf0";
}
// XP2 test 0x23e6aa0
void test_0x23e6aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e6aa0";
}
// XP2 test 0x23e6580
void test_0x23e6580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e6580";
}
// XP2 test 0x23e68c0
void test_0x23e68c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e68c0";
}
// XP2 test 0x23e2a80
void test_0x23e2a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e2a80";
}
// XP2 test 0x23e2db0
void test_0x23e2db0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e2db0";
}
// XP2 test 0x23e3490
void test_0x23e3490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e3490";
}
// XP2 test 0x23e5370
void test_0x23e5370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e5370";
}
// XP2 test 0x23e6ff0
void test_0x23e6ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e6ff0";
}
// XP2 test 0x23e72c0
void test_0x23e72c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e72c0";
}
// XP2 test 0x23e77a0
void test_0x23e77a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e77a0";
}
// XP2 test 0x23e7a70
void test_0x23e7a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e7a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ObjectPool
// XP2 test 0x2335090
void test_0x2335090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2335090";
}
#endif // XP2 scaffold
