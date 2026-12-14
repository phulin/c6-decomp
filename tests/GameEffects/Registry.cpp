#include "GameEffects/AutoRegister.hpp"
#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/IRequirementSetFactory.hpp"

#include <stdexcept>

using namespace GameEffects;

namespace {
struct Factory {
    static inline int live = 0;
    Factory() { ++live; }
    virtual ~Factory() { --live; }
};
struct First : Factory {
    int value;
};
struct Second : Factory {};
struct Failure : Factory {
    struct Error {};
    Failure() { throw Error{}; }
};
} // namespace

int main() {
    if (!Registry<IModifierCollectionFactory>::GetTypes().empty() ||
        !Registry<IModifierEffectFactory>::GetTypes().empty() ||
        !Registry<IRequirementFactory>::GetTypes().empty() ||
        !Registry<IRequirementSetFactory>::GetTypes().empty())
        throw std::runtime_error("unexpected initial registrations");

    using Factories = Registry<Factory>;
    auto& types = Factories::GetTypes();
    Factories::Register<First>();
    auto* first = dynamic_cast<First*>(types.at(0).get());
    if (!first || first->value != 0)
        throw std::runtime_error("registered factory was not value-initialized");

    types.reserve(3);
    AutoRegister<Factory, Second>{};
    AutoRegister<Factory, First>{};
    if (types.size() != 3 || types[0].get() != first || !dynamic_cast<Second*>(types[1].get()) ||
        !dynamic_cast<First*>(types[2].get()) || types[2].get() == first || Factory::live != 3)
        throw std::runtime_error("registration order or duplicate ownership");

    try {
        Factories::Register<Failure>();
        throw std::logic_error("constructor exception was swallowed");
    } catch (const Failure::Error&) {
        if (types.size() != 3 || Factory::live != 3)
            throw std::runtime_error("failed registration changed registry");
    }
    if (!Registry<Second>::GetTypes().empty())
        throw std::runtime_error("separate base types share a registry");
    types.clear();
    if (Factory::live != 0)
        throw std::runtime_error("registry failed to release factories");
}
