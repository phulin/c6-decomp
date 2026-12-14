#include "GameCore/GameSummary/AutoRegister.hpp"
#include "GameCore/GameSummary/GeneralPlayerDataProvider.hpp"
#include "GameCore/GameSummary/XP1PlayerDataProvider.hpp"
#include "GameCore/GameSummary/XP2PlayerDataProvider.hpp"

#include <stdexcept>
#include <type_traits>

using namespace GameCore::GameSummary;

namespace {
struct Provider {
    static inline int live = 0;
    Provider() { ++live; }
    virtual ~Provider() { --live; }
};
struct General : Provider { int value; };
struct Expansion : Provider {};
} // namespace

static_assert(std::is_base_of_v<IDataProvider, GeneralPlayerDataProvider>);
static_assert(std::is_base_of_v<IDataProvider, XP1PlayerDataProvider>);
static_assert(std::is_base_of_v<IDataProvider, XP2PlayerDataProvider>);
static_assert(sizeof(GeneralPlayerDataProvider) == 40 && sizeof(XP1PlayerDataProvider) == 40 &&
              sizeof(XP2PlayerDataProvider) == 40);

int main() {
    static_assert(std::is_same_v<decltype(Registry<IDataProvider>::GetTypes()),
                                 std::vector<std::unique_ptr<IDataProvider>>&>);
    if (!Registry<IDataProvider>::GetTypes().empty())
        throw std::runtime_error("unexpected startup registrations");

    auto& providers = Registry<Provider>::GetTypes();
    Registry<Provider>::Register<General>();
    auto* first = dynamic_cast<General*>(providers.at(0).get());
    if (!first || first->value != 0) throw std::runtime_error("missing value initialization");
    providers.reserve(3);
    AutoRegister<Provider, Expansion>{};
    AutoRegister<Provider, General>{};
    if (providers.size() != 3 || providers[0].get() != first ||
        !dynamic_cast<Expansion*>(providers[1].get()) || !dynamic_cast<General*>(providers[2].get()) ||
        providers[2].get() == first || Provider::live != 3)
        throw std::runtime_error("incorrect order or duplicate registration");
    providers.clear();
    if (Provider::live) throw std::runtime_error("provider ownership");
}
