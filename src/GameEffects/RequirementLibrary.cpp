#include "GameEffects/RequirementLibrary.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include "GameEffects/Registry.hpp"

namespace Simulation::Modifiers {
namespace {
template<class Factory>
void Index(std::vector<std::uint32_t>& index) {
    const auto& types = GameEffects::Registry<Factory>::GetTypes();
    index.reserve(types.size());
    for (const auto& entry : types)
        index.push_back(GameCore::Utilities::MakeHash(entry->GetTypeName()));
}

template<class Factory>
Factory* FindFactory(std::uint32_t type, const std::vector<std::uint32_t>& index,
                     const std::vector<std::tuple<std::uint32_t, std::unique_ptr<Factory>>>& owned) {
    const auto match = std::ranges::find(index, type);
    if (match != index.end())
        return GameEffects::Registry<Factory>::GetTypes().at(match - index.begin()).get();
    for (const auto& [id, factory] : owned)
        if (id == type) return factory.get();
    return nullptr;
}
} // namespace

}

namespace GameEffects {

void RequirementLibrary::Register(std::uint32_t type, std::unique_ptr<GameEffects::IRequirementFactory> factory) {
    factories_.emplace_back(type, std::move(factory));
}

void RequirementLibrary::Register(std::uint32_t type, std::unique_ptr<GameEffects::IRequirementSetFactory> factory) {
    set_factories_.emplace_back(type, std::move(factory));
}

// Linux XP2 RVA 0x2336130
RequirementLibrary::RequirementLibrary() {
    Simulation::Modifiers::Index<GameEffects::IRequirementFactory>(leaves_);
    Simulation::Modifiers::Index<GameEffects::IRequirementSetFactory>(sets_);
}

// Linux XP2 RVA 0x241dd80
// Linux XP2 RVA 0x2438de0
RequirementLibrary::~RequirementLibrary() {
    // libc++ releases vector elements from the end.
    while (!set_factories_.empty()) set_factories_.pop_back();
    while (!factories_.empty()) factories_.pop_back();
}

// Linux XP2 RVA 0x23362d0
GameEffects::IRequirementFactory* RequirementLibrary::GetRequirementFactoryByType(std::uint32_t type) const {
    return Simulation::Modifiers::FindFactory(type, leaves_, factories_);
}

// Linux XP2 RVA 0x2336380
GameEffects::IRequirementSetFactory* RequirementLibrary::GetRequirementSetFactoryByType(std::uint32_t type) const {
    return Simulation::Modifiers::FindFactory(type, sets_, set_factories_);
}

// Linux XP2 RVA 0x23362c0
void RequirementLibrary::Initialize() {}

} // namespace GameEffects
