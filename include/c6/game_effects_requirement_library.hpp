#pragma once

#include "c6/modifiers.hpp"

namespace c6::modifiers {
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
};
}  // namespace c6::modifiers


#if 0 // XP2 scaffold
// GameEffects::RequirementLibrary
namespace GameEffects {
class RequirementLibrary {
public:
    // No separate body
    RequirementLibrary(const GameEffects::RequirementLibrary &);
    // No separate body
    RequirementLibrary(GameEffects::RequirementLibrary &&);
    // No separate body
    GameEffects::RequirementLibrary & operator=(const GameEffects::RequirementLibrary &);
    // No separate body
    GameEffects::RequirementLibrary & operator=(GameEffects::RequirementLibrary &&);
    // XP2 declaration 0x241dd80
    // XP2 declaration 0x2438de0
    virtual ~RequirementLibrary();  // virtual slot 0
    // XP2 declaration 0x23362c0
    void Initialize();
private:
    std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > m_RequirementFactoryIndex;  // offset 0x8
    std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > m_RequirementSetFactoryIndex;  // offset 0x20
    std::__1::vector<std::__1::tuple<unsigned int, std::__1::unique_ptr<GameEffects::IRequirementFactory, std::__1::default_delete<GameEffects::IRequirementFactory> > >, std::__1::allocator<std::__1::tuple<unsigned int, std::__1::unique_ptr<GameEffects::IRequirementFactory, std::__1::default_delete<GameEffects::IRequirementFactory> > > > > m_RequirementFactories;  // offset 0x38
    std::__1::vector<std::__1::tuple<unsigned int, std::__1::unique_ptr<GameEffects::IRequirementSetFactory, std::__1::default_delete<GameEffects::IRequirementSetFactory> > >, std::__1::allocator<std::__1::tuple<unsigned int, std::__1::unique_ptr<GameEffects::IRequirementSetFactory, std::__1::default_delete<GameEffects::IRequirementSetFactory> > > > > m_RequirementSetFactories;  // offset 0x50
};
}
#endif // XP2 scaffold
