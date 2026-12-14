#include "GameCore/AutoRegister.hpp"

#include <stdexcept>

namespace {
struct Dispatcher {
    virtual ~Dispatcher() = default;
    virtual int kind() const = 0;
};
struct Created : Dispatcher { int kind() const override { return 1; } };
struct Expired : Dispatcher { int kind() const override { return 2; } };

void registrations() {
    using Registry = GameCore::StaticRegistry<Dispatcher>;
    {
        GameCore::AutoRegister<Dispatcher, Created> first;
        GameCore::AutoRegister<Dispatcher, Expired> second;
        GameCore::AutoRegister<Dispatcher, Created> repeated;
    }
    auto& types = Registry::GetTypes();
    if (types.size() != 3 || types[0]->kind() != 1 || types[1]->kind() != 2 ||
        types[2]->kind() != 1 || types[0] == types[2])
        throw std::runtime_error("registration order and distinct instances");
}
} // namespace

int main() { registrations(); }
