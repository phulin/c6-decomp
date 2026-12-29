#pragma once

#include "Reconstruction/inc/Libraries.hpp"
#include "Reconstruction/inc/MSVC2012.hpp"

namespace GameEffects { class IRequirement; }
namespace GameEffects { class IRequirementDefinition; }
namespace GameEffects { class IRequirementSet; }
namespace GameEffects { class IRequirementSetDefinition; }
namespace GameEffects { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.h"

namespace GameEffects {

class RequirementSystem {
    using RequirementWeakReferenceList = std::vector<std::weak_ptr<GameEffects::IRequirement>, std::allocator<std::weak_ptr<GameEffects::IRequirement> > >;
    using RequirementSetWeakReferenceList = std::vector<std::weak_ptr<GameEffects::IRequirementSet>, std::allocator<std::weak_ptr<GameEffects::IRequirementSet> > >;
    int m_NextInstanceId;
    GameEffects::Instance & m_GameEffects;
    std::MSVC2012::unordered_map<std::basic_string<char>, std::shared_ptr<GameEffects::IRequirementDefinition>, std::MSVC2012::hash<std::basic_string<char> >, std::equal_to<std::basic_string<char> >, std::allocator<std::pair<const std::basic_string<char>, std::shared_ptr<GameEffects::IRequirementDefinition> > > > m_RequirementDefinitions;
    std::MSVC2012::unordered_map<std::basic_string<char>, std::shared_ptr<GameEffects::IRequirementSetDefinition>, std::MSVC2012::hash<std::basic_string<char> >, std::equal_to<std::basic_string<char> >, std::allocator<std::pair<const std::basic_string<char>, std::shared_ptr<GameEffects::IRequirementSetDefinition> > > > m_RequirementSetDefinitions;
    GameEffects::RequirementSystem::RequirementWeakReferenceList m_Requirements;
    GameEffects::RequirementSystem::RequirementSetWeakReferenceList m_RequirementSets;
    GameEffects::RequirementReferenceList m_TemporaryRequirements;
    GameEffects::RequirementLibrary m_RequirementLibrary;
public:
    // XP2 declaration 0x2337d00
    RequirementSystem(GameEffects::Instance & gameEffects);
    RequirementSystem(const GameEffects::RequirementSystem &);
    RequirementSystem(GameEffects::RequirementSystem &&);
    GameEffects::RequirementSystem & operator=(const GameEffects::RequirementSystem &);
    GameEffects::RequirementSystem & operator=(GameEffects::RequirementSystem &&);
    // XP2 declaration 0x2337dd0
    ~RequirementSystem();
    // XP2 declaration 0x2328d10
    void Initialize();
    // XP2 declaration 0x2337e90
    void AddRequirementDefinition(GameEffects::RequirementDefinitionReference definition);
    // XP2 declaration 0x23289d0
    void ClearAllRequirementDefinitions();
    // XP2 declaration 0x2337f30
    GameEffects::RequirementDefinitionReference GetRequirementDefinition(const GameEffects::RequirementId & id) const;
    // XP2 declaration 0x2336a40
    GameEffects::RequirementReference GetRequirement(const GameEffects::ModifierObjectReference & context, const GameEffects::ModifierObjectReference & subject, const GameEffects::RequirementId & id);
    // XP2 declaration 0x2337fc0
    GameEffects::RequirementReference GetRequirement(int instanceId);
    // XP2 declaration 0x2338040
    GameEffects::RequirementReferenceList GetAllRequirements() const;
    // XP2 declaration 0x2338130
    GameEffects::RequirementReferenceList GetRequirementsOwnedBy(GameEffects::ModifierObjectReference context) const;
    // XP2 declaration 0x2338250
    GameEffects::RequirementReferenceList GetRequirementsReferencing(const GameEffects::ModifierObjectReference & object) const;
    // XP2 declaration 0x2338370
    GameEffects::RequirementReferenceList GetRequirementsById(const GameEffects::RequirementSetId & id) const;
    // XP2 declaration 0x2338530
    void AddRequirementSetDefinition(GameEffects::RequirementSetDefinitionReference definition);
    // XP2 declaration 0x23289c0
    void ClearAllRequirementSetDefinitions();
    // XP2 declaration 0x23385a0
    GameEffects::RequirementSetDefinitionReference GetRequirementSetDefinition(const GameEffects::RequirementSetId & id) const;
    // XP2 declaration 0x23326e0
    GameEffects::RequirementSetReference GetRequirementSet(const GameEffects::ModifierObjectReference & context, const GameEffects::ModifierObjectReference & subject, const GameEffects::RequirementSetId & id);
    // XP2 declaration 0x2338630
    GameEffects::RequirementSetReference GetRequirementSet(int instanceId);
    // XP2 declaration 0x23386b0
    GameEffects::RequirementSetReferenceList GetAllRequirementSets() const;
    // XP2 declaration 0x23387a0
    GameEffects::RequirementSetReferenceList GetRequirementSetsOwnedBy(GameEffects::ModifierObjectReference context) const;
    // XP2 declaration 0x23388c0
    GameEffects::RequirementSetReferenceList GetRequirementSetsReferencing(const GameEffects::ModifierObjectReference & object) const;
    // XP2 declaration 0x23389e0
    GameEffects::RequirementSetReferenceList GetRequirementSetsById(const GameEffects::RequirementSetId & id) const;
    // XP2 declaration 0x2338ba0
    void AddTemporaryRequirement(GameEffects::RequirementReference req);
    // XP2 declaration 0x2338bf0
    void ReleaseTemporaryRequirements();
    // XP2 declaration 0x2338c50
    void ReserveTemporaryRequirements(uint32_t count);
};

enum class CreateRequirementResultCode : int { Success = 0, UnsupportedType = 1, InvalidArguments = 2, UnknownError = 3, };

struct CreateRequirementResult {
    GameEffects::CreateRequirementResultCode Code;
    GameEffects::RequirementReference Requirement;
    // XP2 declaration 0x2338c60
    CreateRequirementResult(GameEffects::CreateRequirementResultCode code);
    // XP2 declaration 0x2338c70
    CreateRequirementResult(GameEffects::CreateRequirementResultCode code, GameEffects::RequirementReference requirement);
};

inline void RequirementSystem::ClearAllRequirementDefinitions() {
    m_RequirementDefinitions.clear();
}
}
namespace GameEffects {
inline void RequirementSystem::ClearAllRequirementSetDefinitions() {
    m_RequirementSetDefinitions.clear();
}
}
namespace GameEffects {
inline void RequirementSystem::AddTemporaryRequirement(GameEffects::RequirementReference req) {
    m_TemporaryRequirements.push_back(std::move(req));
}
}
namespace GameEffects {
inline void RequirementSystem::ReleaseTemporaryRequirements() {
    m_TemporaryRequirements.clear();
}
}
namespace GameEffects {
inline void RequirementSystem::ReserveTemporaryRequirements(uint32_t count) {
    m_TemporaryRequirements.reserve(count);
}
}
