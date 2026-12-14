#pragma once

#include <utility>

namespace c6 {
template<class T>
struct FAutoVariable {
    static T& Edit(T& value, auto mark) noexcept(noexcept(mark(value))) {
        mark(value);
        return value;
    }

    // Construct before overwriting. Several owners initialize nested arrays using rule counts.
    static void Reset(T& value, auto initialize) {
        T fresh;
        initialize(fresh);
        value = fresh;
    }
    static void DummyLoadDelta(auto read) {
        T discard;
        read(discard);
    }
};
} // namespace c6
