#include "FAutoVariable.inl"
#include <cassert>
#include <string>

namespace {
struct Tracked;

struct Owner {
    unsigned changes = 0;
    void touch(Tracked&) { ++changes; }
};

struct Tracked {
    std::string m_value;
    Owner* m_owner;
    const std::string& get() const { return m_value; }
    std::string& edit() {
        if (m_owner) m_owner->touch(*this);
        return m_value;
    }
};
}

int main() {
    Owner owner;
    Tracked variable{"initial", &owner};
    CopyAssignment(variable, variable.get());
    assert(owner.changes == 0);
    const std::string copy = variable.get();
    CopyAssignment(variable, copy);
    assert(owner.changes == 1);
    MoveAssignment(variable, std::string("updated"));
    assert(owner.changes == 2 && variable.get() == "updated");

    Tracked detached{"initial", nullptr};
    CopyAssignment(detached, variable.get());
    assert(detached.get() == "updated" && owner.changes == 2);
}
