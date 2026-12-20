#include "FAutoVariable.inl"
#include <cassert>
#include <string>

namespace {
struct Tracked {
    std::string value;
    unsigned changes = 0;
    const std::string& get() const { return value; }
    std::string& edit() { ++changes; return value; }
};
}

int main() {
    Tracked variable{"initial"};
    CopyAssignment(variable, variable.get());
    assert(variable.changes == 0);
    const std::string copy = variable.get();
    CopyAssignment(variable, copy);
    assert(variable.changes == 1);
    MoveAssignment(variable, std::string("updated"));
    assert(variable.changes == 2 && variable.get() == "updated");
}
