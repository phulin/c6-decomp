#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include <cassert>
#include <memory>
#include <type_traits>
#include <utility>

namespace {
template<class T>
struct Tracked {
    struct Archive {
        Tracked* dirty = nullptr;
        unsigned changes = 0;
        int previous = 0;

        void touch(Tracked& variable) {
            dirty = &variable;
            ++changes;
            if constexpr (std::is_same<T, int>::value)
                previous = variable.m_value;
            else
                previous = *variable.m_value;
        }
    };

    Archive* m_owner;
    T m_value;
};
}

int main() {
    Tracked<int>::Archive archive;
    Tracked<int> variable{&archive, 1};
    CopyAssignment(variable, variable.m_value);
    assert(archive.changes == 0);
    const int copy = variable.m_value;
    CopyAssignment(variable, copy);
    assert(archive.changes == 1);

    MoveAssignment(variable, std::move(variable.m_value));
    assert(archive.changes == 2 && variable.m_value == 1);
    variable.m_owner = nullptr;
    CopyAssignment(variable, 2);
    assert(variable.m_value == 2 && archive.changes == 2);

    // The old value must still be present when the archive marks it dirty.
    using Owned = Tracked<std::unique_ptr<int>>;
    Owned::Archive owner;
    Owned tracked{&owner, std::make_unique<int>(3)};
    auto source = std::make_unique<int>(4);
    MoveAssignment(tracked, std::move(source));
    assert(owner.dirty == &tracked && owner.changes == 1 && owner.previous == 3);
    assert(!source && *tracked.m_value == 4);

    tracked.m_owner = nullptr;
    MoveAssignment(tracked, std::make_unique<int>(5));
    assert(owner.changes == 1 && *tracked.m_value == 5);
}
