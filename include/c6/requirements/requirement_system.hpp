#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/requirement_library.hpp"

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

    using SetFactory = std::function<Set()>;
    struct Registry {
        std::vector<std::pair<std::string, Factory>> leaves;
        std::vector<std::pair<std::string, SetFactory>> sets;
    };

    explicit RequirementSystem(Registry registered);
    const Factory* GetRequirementFactoryByType(std::uint32_t type) const;
    const SetFactory* GetRequirementSetFactoryByType(std::uint32_t type) const;
    RequirementSystem();
    ~RequirementSystem();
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
    // libstdc++ destroys vector elements forwards. XP2 releases the most
    // recent temporary first, after the library and before the weak lists.
    struct TemporaryRequirements {
        std::vector<Leaf> entries;
        ~TemporaryRequirements() {
            while (!entries.empty()) entries.pop_back();
        }
    } temporary_;

    // The simulator binds constructors that take world queries and event sources.
    std::multimap<std::uint32_t, Factory> registered_leaves_;
    std::multimap<std::uint32_t, SetFactory> registered_sets_;

public:
    std::map<std::uint32_t, Factory> leaf_types;
    std::map<std::uint32_t, SetFactory> set_types;
    RequirementLibrary library;
};

} // namespace c6::modifiers
