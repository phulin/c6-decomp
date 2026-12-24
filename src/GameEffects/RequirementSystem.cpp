#include "MSVC2012.inl"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TrimWeakList.inl"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/RequirementLibrary.inl"

#include "GameEffects/IRequirement.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/IRequirementSetDefinition.hpp"
#include "GameEffects/IRequirementSetFactory.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Logging/Functions.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSetParameters.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x2337d00
RequirementSystem::RequirementSystem(GameEffects::Instance& gameEffects)
    : m_NextInstanceId(1), m_GameEffects(gameEffects) {}

// Linux XP2 RVA 0x2337dd0
RequirementSystem::~RequirementSystem() {
    RequirementSystem_TrimWeakList(m_RequirementSets, true);
    RequirementSystem_TrimWeakList(m_Requirements, true);
}

// Linux XP2 RVA 0x2328d10
void RequirementSystem::Initialize() {
    m_RequirementDefinitions.reserve(500);
    m_RequirementSetDefinitions.reserve(500);
    m_RequirementSets.reserve(10000);
    m_Requirements.reserve(10000);
}

// Linux XP2 RVA 0x2337e90
void RequirementSystem::AddRequirementDefinition(GameEffects::RequirementDefinitionReference definition) {
    auto id = definition->GetId();
    const auto typeId = definition->GetTypeId();
    auto result = m_RequirementDefinitions.emplace(id, std::move(definition));
    if (result.second) {
        const auto& factory = m_RequirementLibrary.GetRequirementFactoryByType(typeId);
        if (factory) factory->ExtendArguments(result.first->second);
    }
}

// Linux XP2 RVA 0x2338530
void RequirementSystem::AddRequirementSetDefinition(GameEffects::RequirementSetDefinitionReference definition) {
    auto id = definition->GetId();
    m_RequirementSetDefinitions.emplace(id, std::move(definition));
}

// Linux XP2 RVA 0x23289d0
void RequirementSystem::ClearAllRequirementDefinitions() {
    m_RequirementDefinitions.clear();
}

// Linux XP2 RVA 0x23289c0
void RequirementSystem::ClearAllRequirementSetDefinitions() {
    m_RequirementSetDefinitions.clear();
}

// Linux XP2 RVA 0x2337f30
GameEffects::RequirementDefinitionReference RequirementSystem::GetRequirementDefinition(
    const GameEffects::RequirementId& id) const {
    if (id.empty()) return {};
    const auto it = m_RequirementDefinitions.find(id);
    if (it == m_RequirementDefinitions.end()) {
        GameEffects::Logging::CannotFindRequirementDefinition(id);
        return {};
    }
    return it->second;
}

// Linux XP2 RVA 0x23385a0
GameEffects::RequirementSetDefinitionReference RequirementSystem::GetRequirementSetDefinition(
    const GameEffects::RequirementSetId& id) const {
    if (id.empty()) return {};
    const auto it = m_RequirementSetDefinitions.find(id);
    if (it == m_RequirementSetDefinitions.end()) {
        GameEffects::Logging::CannotFindRequirementSetDefinition(id);
        return {};
    }
    return it->second;
}

// Linux XP2 RVA 0x2336a40
GameEffects::RequirementReference RequirementSystem::GetRequirement(
    const GameEffects::ModifierObjectReference& context,
    const GameEffects::ModifierObjectReference& subject,
    const GameEffects::RequirementId& id) {
    if (context && subject && !id.empty()) {
        const int context_id = context->GetInstanceId();
        const int subject_id = subject->GetInstanceId();
        {
            auto req = subject->GetRequirement(id, context_id);
            if (req) return req;
        }
        const auto& definition = GetRequirementDefinition(id);
        if (definition) {
            const auto& factory = m_RequirementLibrary.GetRequirementFactoryByType(definition->GetTypeId());
            if (factory) {
                RequirementParameters parameters(m_GameEffects, definition, context, subject);
                auto requirement = factory->Create(parameters);
                if (requirement) {
                    requirement->SetInstanceId(m_NextInstanceId);
                    ++m_NextInstanceId;
                    GameEffects::Logging::CreatedRequirement(requirement.get(), context.get(), subject.get());
                    subject->CacheRequirement(requirement);
                    RequirementSystem_TrimWeakList(m_Requirements, false);
                    m_Requirements.emplace_back(requirement);
                    return requirement;
                } else {
                    const auto valid = factory->ValidateDefinition(definition);
                    if (valid == GameEffects::ValidateDefinitionResult::InvalidArguments) {
                        GameEffects::Logging::FailedToCreateRequirement(definition, subject->ToString(), "Invalid Arguments");
                    } else {
                        GameEffects::Logging::FailedToCreateRequirement(definition, subject->ToString(), "Invalid Definition");
                    }
                }
            } else {
                GameEffects::Logging::FailedToCreateRequirement(definition, subject->ToString(), "Unsupported Type");
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x23326e0
GameEffects::RequirementSetReference RequirementSystem::GetRequirementSet(
    const GameEffects::ModifierObjectReference& context,
    const GameEffects::ModifierObjectReference& subject,
    const GameEffects::RequirementSetId& id) {
    if (context && subject && !id.empty()) {
        const int context_id = context->GetInstanceId();
        const int subject_id = subject->GetInstanceId();
        {
            auto req = subject->GetRequirementSet(id, context_id);
            if (req) return req;
        }
        const auto& definition = GetRequirementSetDefinition(id);
        if (definition) {
            const auto& factory = m_RequirementLibrary.GetRequirementSetFactoryByType(definition->GetTypeId());
            if (factory) {
                RequirementSetParameters parameters(m_GameEffects, definition, context, subject);
                auto requirementSet = factory->Create(parameters);
                if (requirementSet) {
                    requirementSet->SetInstanceId(m_NextInstanceId);
                    ++m_NextInstanceId;
                    GameEffects::Logging::CreatedRequirementSet(requirementSet.get(), context.get(), subject.get());
                    subject->CacheRequirementSet(requirementSet);
                    RequirementSystem_TrimWeakList(m_RequirementSets, false);
                    m_RequirementSets.emplace_back(requirementSet);
                    return requirementSet;
                } else {
                    const auto valid = factory->ValidateDefinition(definition);
                    if (valid == GameEffects::ValidateDefinitionResult::InvalidArguments) {
                        GameEffects::Logging::FailedToCreateRequirementSet(definition, subject->ToString(), "Invalid Arguments");
                        return nullptr;
                    } else {
                        GameEffects::Logging::FailedToCreateRequirementSet(definition, subject->ToString(), "Invalid Definition");
                        return nullptr;
                    }
                }
            } else {
                GameEffects::Logging::FailedToCreateRequirementSet(definition, subject->ToString(), "Unsupported Type");
                return nullptr;
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2337fc0
GameEffects::RequirementReference RequirementSystem::GetRequirement(int instanceId) {
    for (const auto& weak : m_Requirements) {
        auto requirement = weak.lock();
        if (requirement && requirement->GetInstanceId() == instanceId) return requirement;
    }
    return {};
}

// Linux XP2 RVA 0x2338630
GameEffects::RequirementSetReference RequirementSystem::GetRequirementSet(int instanceId) {
    for (const auto& weak : m_RequirementSets) {
        auto requirementSet = weak.lock();
        if (requirementSet && requirementSet->GetInstanceId() == instanceId) return requirementSet;
    }
    return {};
}

// Linux XP2 RVA 0x2338040
GameEffects::RequirementReferenceList RequirementSystem::GetAllRequirements() const {
    GameEffects::RequirementReferenceList requirements;
    requirements.reserve(m_Requirements.size());
    for (const auto& weak : m_Requirements) {
        auto requirement = weak.lock();
        if (requirement) requirements.emplace_back(requirement);
    }
    return requirements;
}

// Linux XP2 RVA 0x23386b0
GameEffects::RequirementSetReferenceList RequirementSystem::GetAllRequirementSets() const {
    GameEffects::RequirementSetReferenceList sets;
    sets.reserve(m_RequirementSets.size());
    for (const auto& weak : m_RequirementSets) {
        auto set = weak.lock();
        if (set) sets.emplace_back(set);
    }
    return sets;
}

// Linux XP2 RVA 0x2338130
GameEffects::RequirementReferenceList RequirementSystem::GetRequirementsOwnedBy(
    GameEffects::ModifierObjectReference context) const {
    GameEffects::RequirementReferenceList requirements;
    if (context) {
        requirements.reserve(m_Requirements.size());
        for (const auto& weak : m_Requirements) {
            auto requirement = weak.lock();
            if (requirement && requirement->GetContext() == context) requirements.emplace_back(requirement);
        }
    }
    return requirements;
}

// Linux XP2 RVA 0x23387a0
GameEffects::RequirementSetReferenceList RequirementSystem::GetRequirementSetsOwnedBy(
    GameEffects::ModifierObjectReference context) const {
    GameEffects::RequirementSetReferenceList sets;
    if (context) {
        const int context_id = context->GetInstanceId();
        sets.reserve(m_RequirementSets.size());
        for (const auto& weak : m_RequirementSets) {
            auto requirementSet = weak.lock();
            if (requirementSet && requirementSet->GetContext() == context) sets.emplace_back(requirementSet);
        }
    }
    return sets;
}

// Linux XP2 RVA 0x2338250
GameEffects::RequirementReferenceList RequirementSystem::GetRequirementsReferencing(
    const GameEffects::ModifierObjectReference& object) const {
    GameEffects::RequirementReferenceList requirements;
    if (object) {
        requirements.reserve(m_Requirements.size());
        for (const auto& weak : m_Requirements) {
            auto requirement = weak.lock();
            if (requirement && requirement->References(object)) requirements.emplace_back(requirement);
        }
    }
    return requirements;
}

// Linux XP2 RVA 0x23388c0
GameEffects::RequirementSetReferenceList RequirementSystem::GetRequirementSetsReferencing(
    const GameEffects::ModifierObjectReference& object) const {
    GameEffects::RequirementSetReferenceList sets;
    if (object) {
        sets.reserve(m_RequirementSets.size());
        for (const auto& weak : m_RequirementSets) {
            auto set = weak.lock();
            if (set && set->References(object)) sets.emplace_back(set);
        }
    }
    return sets;
}

// Linux XP2 RVA 0x2338370
GameEffects::RequirementReferenceList RequirementSystem::GetRequirementsById(
    const GameEffects::RequirementSetId& id) const {
    GameEffects::RequirementReferenceList requirements;
    if (!id.empty()) {
        for (const auto& weak : m_Requirements) {
            auto requirement = weak.lock();
            if (requirement && requirement->GetDefinition()->GetId() == id) requirements.push_back(requirement);
        }
    }
    return requirements;
}

// Linux XP2 RVA 0x23389e0
GameEffects::RequirementSetReferenceList RequirementSystem::GetRequirementSetsById(
    const GameEffects::RequirementSetId& id) const {
    GameEffects::RequirementSetReferenceList sets;
    if (!id.empty()) {
        for (const auto& weak : m_RequirementSets) {
            auto set = weak.lock();
            if (set && set->GetDefinition()->GetId() == id) sets.push_back(set);
        }
    }
    return sets;
}

// Linux XP2 RVA 0x2338ba0
void RequirementSystem::AddTemporaryRequirement(GameEffects::RequirementReference req) {
    m_TemporaryRequirements.push_back(std::move(req));
}

// Linux XP2 RVA 0x2338bf0
void RequirementSystem::ReleaseTemporaryRequirements() {
    m_TemporaryRequirements.clear();
}

// Linux XP2 RVA 0x2338c50
void RequirementSystem::ReserveTemporaryRequirements(uint32_t count) {
    m_TemporaryRequirements.reserve(count);
}

} // namespace GameEffects
