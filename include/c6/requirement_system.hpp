#pragma once

#include "c6/modifiers.hpp"

#include <unordered_map>

namespace c6::modifiers {

class RequirementSystem {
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

    RequirementSystem();
    void Initialize();
    void AddRequirementDefinition(const LeafDefinition& definition);
    void AddRequirementSetDefinition(const SetDefinition& definition);
    void ClearAllRequirementDefinitions();
    void ClearAllRequirementSetDefinitions();
    LeafDefinition GetRequirementDefinition(const std::string& name) const;
    SetDefinition GetRequirementSetDefinition(const std::string& name) const;
    Leaf GetRequirement(const Object& context, const Object& subject, const std::string& name);
    Set GetRequirementSet(const Object& context, const Object& subject, const std::string& name);
    Leaf GetRequirement(Id id) const;
    Set GetRequirementSet(Id id) const;
    std::vector<Leaf> GetAllRequirements() const;
    std::vector<Set> GetAllRequirementSets() const;
    std::vector<Leaf> GetRequirementsOwnedBy(const Object& owner) const;
    std::vector<Set> GetRequirementSetsOwnedBy(const Object& owner) const;
    std::vector<Leaf> GetRequirementsReferencing(const Object& object) const;
    std::vector<Set> GetRequirementSetsReferencing(const Object& object) const;
    std::vector<Leaf> GetRequirementsById(const std::string& name) const;
    std::vector<Set> GetRequirementSetsById(const std::string& name) const;
    void AddTemporaryRequirement(Leaf leaf);
    void ReleaseTemporaryRequirements();
    void ReserveTemporaryRequirements(std::uint32_t count);
    Resolve Resolver();

private:
    std::uint32_t next_ = 1;
    std::unordered_map<std::string, LeafDefinition> definitions_;
    std::unordered_map<std::string, SetDefinition> set_definitions_;
    std::vector<std::weak_ptr<requirements::SimpleRequirement>> leaves_;
    std::vector<std::weak_ptr<requirements::SimpleRequirementSet>> sets_;
    std::vector<Leaf> temporary_;

#if 0 // XP2 scaffold
// GameEffects::RequirementSystem
public:
    // No separate body
    RequirementSystem(const GameEffects::RequirementSystem &);
    // No separate body
    RequirementSystem(GameEffects::RequirementSystem &&);
    // No separate body
    GameEffects::RequirementSystem & operator=(const GameEffects::RequirementSystem &);
    // No separate body
    GameEffects::RequirementSystem & operator=(GameEffects::RequirementSystem &&);
    // XP2 declaration 0x2337dd0
    ~RequirementSystem();
#endif // XP2 scaffold
};

} // namespace c6::modifiers
