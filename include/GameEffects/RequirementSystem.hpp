#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/RequirementLibrary.hpp"

#include <unordered_map>

namespace Simulation::Requirements { struct CombatConditions; struct UnitConditions; }

namespace GameEffects {

class RequirementSystem {
public:
    using Leaf = Simulation::Requirements::Leaf;
    using LeafDefinition = std::shared_ptr<const SimpleRequirementDefinition>;
    using SetDefinition = std::shared_ptr<const SimpleRequirementSetDefinition>;
    struct Factory {
        std::function<Leaf()> create;
        std::function<void(const LeafDefinition&)> registered{};
    };

    using SetFactory = std::function<Simulation::Modifiers::Set()>;
    struct Registry {
        std::vector<std::pair<std::string, Factory>> leaves;
        std::vector<std::pair<std::string, SetFactory>> sets;
    };

    explicit RequirementSystem(Registry registered);
    const Factory* GetRequirementFactoryByType(std::uint32_t type) const;
    const SetFactory* GetRequirementSetFactoryByType(std::uint32_t type) const;
    RequirementSystem();
    explicit RequirementSystem(Instance&);
    void Register(Registry);
    ~RequirementSystem();
    void Initialize();
    void AddRequirementDefinition(const LeafDefinition& definition);
    void AddRequirementSetDefinition(const SetDefinition& definition);
    void ClearAllRequirementDefinitions();
    void ClearAllRequirementSetDefinitions();
    LeafDefinition GetRequirementDefinition(const std::string& name) const;
    SetDefinition GetRequirementSetDefinition(const std::string& name) const;
    Leaf GetRequirement(const Simulation::Modifiers::Object& context, const Simulation::Modifiers::Object& subject, const std::string& name);
    Simulation::Modifiers::Set GetRequirementSet(const Simulation::Modifiers::Object& context, const Simulation::Modifiers::Object& subject, const std::string& name);
    Leaf GetRequirement(Simulation::Modifiers::Id id) const;
    Simulation::Modifiers::Set GetRequirementSet(Simulation::Modifiers::Id id) const;
    std::vector<Leaf> GetAllRequirements() const;
    std::vector<Simulation::Modifiers::Set> GetAllRequirementSets() const;
    std::vector<Leaf> GetRequirementsOwnedBy(const Simulation::Modifiers::Object& owner) const;
    std::vector<Simulation::Modifiers::Set> GetRequirementSetsOwnedBy(const Simulation::Modifiers::Object& owner) const;
    std::vector<Leaf> GetRequirementsReferencing(const Simulation::Modifiers::Object& object) const;
    std::vector<Simulation::Modifiers::Set> GetRequirementSetsReferencing(const Simulation::Modifiers::Object& object) const;
    std::vector<Leaf> GetRequirementsById(const std::string& name) const;
    std::vector<Simulation::Modifiers::Set> GetRequirementSetsById(const std::string& name) const;
    void AddTemporaryRequirement(Leaf leaf);
    void ReleaseTemporaryRequirements();
    void ReserveTemporaryRequirements(std::uint32_t count);
    Simulation::Modifiers::Resolve Resolver();

private:
    Instance* game_effects_ = nullptr;
    std::uint32_t next_ = 1;
    std::unordered_map<std::string, LeafDefinition> definitions_;
    std::unordered_map<std::string, SetDefinition> set_definitions_;
    std::vector<std::weak_ptr<GameEffects::IRequirement>> leaves_;
    std::vector<std::weak_ptr<GameEffects::RequirementSets::SimpleRequirementSet>> sets_;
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

    // Borrowed world services used only during constant requirement initialization.
    const Simulation::Requirements::CombatConditions* combat = nullptr;
    const Simulation::Requirements::UnitConditions* units = nullptr;
};

} // namespace GameEffects
