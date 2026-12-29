#include "Civ6/Src/GameCore/Shared/GameSummary_DataProviders.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameSummary_BaseSharedDataProviders.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameSummary_XP1SharedDataProviders.h"
#include "Civ6/Src/GameCore/Shared/XP2/GameSummary_XP2SharedDataProviders.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include <stdexcept>
#include <type_traits>

namespace {
namespace Summary = GameCore::GameSummary;

static_assert(std::is_base_of_v<Summary::IDataProvider, Summary::GeneralPlayerDataProvider>);
static_assert(std::is_base_of_v<Summary::IDataProvider, Summary::XP1PlayerDataProvider>);
static_assert(std::is_base_of_v<Summary::IDataProvider, Summary::XP2PlayerDataProvider>);
static_assert(sizeof(Summary::GeneralPlayerDataProvider) == 40);
static_assert(sizeof(Summary::XP1PlayerDataProvider) == 40);
static_assert(sizeof(Summary::XP2PlayerDataProvider) == 40);

struct Base {
    static inline int live = 0;
    Base() { ++live; }
    virtual ~Base() { --live; }
};
struct First : Base { int value; };
struct Second : Base {};
struct Failure : Base {
    struct Error {};
    Failure() { throw Error{}; }
};

template<template<class> class Registry, template<class, class> class AutoRegister>
void checkRegistration() {
    auto& types = Registry<Base>::GetTypes();
    Registry<Base>::template Register<First>();
    auto* first = dynamic_cast<First*>(types.at(0).get());
    if (!first || first->value != 0)
        throw std::runtime_error("missing value initialization");

    types.reserve(3);
    AutoRegister<Base, Second>{};
    AutoRegister<Base, First>{};
    if (types.size() != 3 || types[0].get() != first || !dynamic_cast<Second*>(types[1].get()) ||
        !dynamic_cast<First*>(types[2].get()) || types[2].get() == first || Base::live != 3)
        throw std::runtime_error("registration order or duplicate ownership");

    try {
        Registry<Base>::template Register<Failure>();
        throw std::logic_error("constructor exception was swallowed");
    } catch (const Failure::Error&) {
        if (types.size() != 3 || Base::live != 3)
            throw std::runtime_error("failed registration changed registry");
    }
    if (!Registry<Second>::GetTypes().empty())
        throw std::runtime_error("separate base types share a registry");
    types.clear();
    if (Base::live != 0)
        throw std::runtime_error("registry failed to release objects");
}
} // namespace

int main() {
    using namespace GameEffects;
    static_assert(std::is_same_v<decltype(Summary::Registry<Summary::IDataProvider>::GetTypes()),
                                 std::vector<std::unique_ptr<Summary::IDataProvider>>&>);
    if (!Registry<IModifierCollectionFactory>::GetTypes().empty() ||
        !Registry<IModifierEffectFactory>::GetTypes().empty() ||
        !Registry<IRequirementFactory>::GetTypes().empty() ||
        !Registry<IRequirementSetFactory>::GetTypes().empty() ||
        !Summary::Registry<Summary::IDataProvider>::GetTypes().empty())
        throw std::runtime_error("unexpected startup registrations");

    if (&Registry<Base>::GetTypes() == &Summary::Registry<Base>::GetTypes())
        throw std::runtime_error("game effects and summary registries share storage");
    checkRegistration<Registry, AutoRegister>();
    checkRegistration<Summary::Registry, Summary::AutoRegister>();
}
