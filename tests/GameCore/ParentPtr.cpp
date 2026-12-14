#include "GameCore/ParentPtr.hpp"

#include <stdexcept>
#include <type_traits>

namespace {
void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void parent_pointers() {
    struct Parent {
        int value;
        int& destroyed;
        ~Parent() { ++destroyed; }
    };
    using Ptr = GameCore::ParentPtr<Parent>;
    static_assert(sizeof(Ptr) == sizeof(Parent*));
    int destroyed = 0;
    {
        Parent parent{4, destroyed}, other{4, destroyed};
        {
            Ptr ptr;
            check(ptr.IsNULL() && !ptr.get() && !ptr.edit(), "empty parent");
            check(&(ptr = Ptr(&parent)) == &ptr && !ptr.IsNULL(), "bind temporary");
            const Ptr view(ptr);
            static_assert(std::is_same_v<decltype(*view), const Parent&>);
            static_assert(std::is_same_v<decltype(view.operator->()), const Parent*>);
            ptr->value = 12;
            check(view.get() == &parent && view->value == 12 && ptr == view, "borrow same object");
            (*ptr).value++;
            check((*view).value == 13 && ptr.edit() == &parent, "mutable dereference");
            auto& alias = ptr;
            ptr = alias;
            check(ptr == view && ptr != Ptr(&other), "compare address only");
            ptr = Ptr();
            check(ptr.IsNULL() && view.get() == &parent, "independent bindings");
        }
        check(destroyed == 0, "releasing pointers preserves parents");
    }
    check(destroyed == 2, "owner lifetime");
}
} // namespace

int main() { parent_pointers(); }
