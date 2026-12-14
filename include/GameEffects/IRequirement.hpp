#pragma once

#include "XP2/Types.hpp"

namespace Simulation::Requirements {
struct Parameters;
class RequirementSet;
template<class...> class Signal;
}

namespace GameEffects {

class IRequirement : public std::enable_shared_from_this<IRequirement> {
public:
    IRequirement();
    virtual ~IRequirement();
    using OnStateChangedEvent = Simulation::Requirements::Signal<const IRequirement*, RequirementState, RequirementState>;
    using DefinitionRef = std::shared_ptr<const IRequirementDefinition>;
    using Object = std::shared_ptr<const IModifierObject>;

    virtual bool Initialize(const RequirementParameters&) = 0;
    virtual int GetInstanceId() const = 0;
    virtual void SetInstanceId(int) = 0;
    virtual const DefinitionRef& GetDefinition() const = 0;
    virtual const Object& GetContext() const = 0;
    virtual const Object& GetSubject() const = 0;
    virtual RequirementState GetState() = 0;
    virtual void ForceState(RequirementState) = 0;
    virtual bool IsMet() const = 0;
    virtual bool GetProgress(int&, int&) const = 0;
    virtual void Activate() = 0;
    virtual void Deactivate() = 0;
    virtual bool IsActive() const = 0;
    virtual bool IsEphemeral() const = 0;
    virtual OnStateChangedEvent& GetOnStateChanged() = 0;
    virtual std::vector<RequirementReference> GetInnerRequirements() const = 0;
    virtual std::vector<std::shared_ptr<Simulation::Requirements::RequirementSet>> GetInnerRequirementSets() const = 0;
    virtual bool References(const Object&) const = 0;
    virtual const std::string& ToString() const = 0;
    virtual void PushTextArguments(LocalizedString&) const = 0;

    // Simulator registries supply the three bindings without an engine instance.
    virtual bool Initialize(const Simulation::Requirements::Parameters&) = 0;
};

} // namespace GameEffects
