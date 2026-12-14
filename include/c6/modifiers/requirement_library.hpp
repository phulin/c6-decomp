#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/modifiers.hpp"

namespace c6::modifiers {
// Linux XP2 RVA 0x241dd80
// Linux XP2 RVA 0x2438de0
class RequirementLibrary {
public:
    using Leaf = requirements::Leaf;
    using LeafDefinition = std::shared_ptr<const requirements::Definition>;
    using SetDefinition = std::shared_ptr<const requirements::SetDefinition>;
    struct Factory {
        std::function<Leaf()> create;
        std::function<void(const LeafDefinition&)> registered{};
    };

    // Initialized type registries. Factory objects construct uninitialized instances.
    std::map<std::uint32_t, Factory> leaf_types;
    std::map<std::uint32_t, std::function<Set()>> set_types;

    using SetFactory = std::function<Set()>;
    struct Registry {
        std::vector<std::pair<std::string, Factory>> leaves;
        std::vector<std::pair<std::string, SetFactory>> sets;
    };

    explicit RequirementLibrary(Registry registered = {});
    const Factory* GetRequirementFactoryByType(std::uint32_t type) const;
    const SetFactory* GetRequirementSetFactoryByType(std::uint32_t type) const;
private:
    Registry registered_;
    std::vector<std::uint32_t> leaves_, sets_;

public:
    void Initialize();
};
}  // namespace c6::modifiers
