#include "GameCore/StaticRegistry.hpp"

#include <stdexcept>

namespace {
struct Dispatcher {
    static inline int live = 0;
    Dispatcher() { ++live; }
    virtual ~Dispatcher() { --live; }
};
struct Entry : Dispatcher {};
struct Other : Dispatcher {};

void registrations() {
    using Registry = GameCore::StaticRegistry<Dispatcher>;
    auto& types = Registry::GetTypes();
    if (!types.empty()) throw std::runtime_error("initial state");
    Registry::Register<Entry>();
    auto* first = types.front().get();
    types.reserve(4);
    Registry::Register<Entry>();
    if (&types != &Registry::GetTypes() || types.size() != 2 || types[0].get() != first ||
        !GameCore::StaticRegistry<Other>::GetTypes().empty() || Dispatcher::live != 2)
        throw std::runtime_error("stable registry and separate interfaces");
    types.clear();
    if (Dispatcher::live) throw std::runtime_error("registry owns its entries");
}
} // namespace

int main() { registrations(); }
