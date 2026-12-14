#include "GameCore/Optional.hpp"
#include "FixedPointT.hpp"

#include <stdexcept>
#include <string>

namespace {
using GameCore::Optional;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Payload {
    static inline int live = 0;
    static inline int moves = 0;
    static inline bool fail = false;
    int value = -1;

    Payload() { ++live; }
    Payload(const Payload& rhs) : value(rhs.value) { ++live; }
    Payload& operator=(Payload&& rhs) {
        ++moves;
        if (fail) throw std::runtime_error("move");
        value = std::exchange(rhs.value, -2);
        return *this;
    }
    ~Payload() { --live; }
};

void optional_values() {
    static_assert(sizeof(Optional<bool>) == 2);
    static_assert(sizeof(Optional<int>) == 8);
    static_assert(sizeof(Optional<std::pair<int, int*>>) == 24);
    Optional<int> number;
    check(!number && !number.IsValid(), "invalid by default");
    number.Get() = 38;
    const auto invalid = number;
    check(!invalid && invalid.Get() == 38, "copy both fields even when invalid");
    number.Assign(-7);
    check(number && number.Get() == -7, "assign int");
    auto copy = number;
    check(&(copy = invalid) == &copy && !copy && copy.Get() == 38, "copy assignment");
    check(&(copy = std::move(number)) == &copy && copy && copy.Get() == -7 &&
          !number && number.Get() == 0, "move then clear");
    auto& alias = copy;
    copy = std::move(alias);
    check(copy.IsValid() && copy.Get() == -7, "self move");
    Optional<bool> flag(false);
    check(flag && !flag.Get(), "false is valid");
    Optional<float> decimal(1.25f);
    check(decimal.IsValid() && decimal.Get() == 1.25f, "float copy");
    Optional<std::pair<int, int*>> pair(nullptr);
    check(!pair.IsValid() && pair.Get() == std::pair<int, int*>{}, "default pair payload");

    using Fixed = FixedPointT<8>;
    Optional<Fixed> fixed;
    check(&(fixed = Fixed::FromRaw(-257)) == &fixed && fixed.Get().raw == -257, "assign fixed");
    auto shifted = std::move(fixed);
    check(shifted.IsValid() && shifted.Get().raw == -257 && !fixed && fixed.Get().raw == 0,
          "reset source after fixed move");
    Optional<std::string> text;
    text = std::string(80, 'x');
    text.Clear();
    check(!text && text.Get().empty(), "release string on clear");
    {
        Payload data;
        data.value = 22;
        Optional<Payload> source(data);
        Optional<Payload> moved(std::move(source));
        check(moved.Get().value == 22 && !source && source.Get().value == -1 &&
              Payload::moves == 2 && Payload::live == 3, "move assigns then resets live payload");
        Payload::fail = true;
        bool threw = false;
        try { Optional<Payload> failure(std::move(moved)); }
        catch (const std::runtime_error&) { threw = true; }
        check(threw && moved.IsValid() && Payload::live == 3, "unwind destination only");
        threw = false;
        try { moved.Clear(); }
        catch (const std::runtime_error&) { threw = true; }
        check(threw && !moved && Payload::live == 3, "invalidate before reset and clean temporary");
    }
    check(Payload::live == 0, "destroy invalid payload");
}
} // namespace

int main() { optional_values(); }
