#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class RequirementSystem {
public:
    // XP2 declaration 0x2337dd0
    ~RequirementSystem();
private:
    int m_NextInstanceId;  // 0x0
    xp2::Type<"GameEffects::Instance &"> m_GameEffects;  // 0x8
    xp2::Type<"std::MSVC2012::unordered_map<std::__1::basic_string<char>, std::__1::shared_ptr<GameEffects::IRequirementDefinition>, std::MSVC2012::hash<std::__1::basic_string<char> >, std::__1::equal_to<std::__1::basic_string<char> >, std::__1::allocator<std::__1::pair<const std::__1::basic_string<char>, std::__1::shared_ptr<GameEffects::IRequirementDefinition> > > >"> m_RequirementDefinitions;  // 0x10
    xp2::Type<"std::MSVC2012::unordered_map<std::__1::basic_string<char>, std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>, std::MSVC2012::hash<std::__1::basic_string<char> >, std::__1::equal_to<std::__1::basic_string<char> >, std::__1::allocator<std::__1::pair<const std::__1::basic_string<char>, std::__1::shared_ptr<GameEffects::IRequirementSetDefinition> > > >"> m_RequirementSetDefinitions;  // 0x58
    xp2::Type<"GameEffects::RequirementSystem::RequirementWeakReferenceList"> m_Requirements;  // 0xa0
    xp2::Type<"GameEffects::RequirementSystem::RequirementSetWeakReferenceList"> m_RequirementSets;  // 0xb8
    GameEffects::RequirementReferenceList m_TemporaryRequirements;  // 0xd0
    xp2::Type<"GameEffects::RequirementLibrary"> m_RequirementLibrary;  // 0xe8
};

} // namespace xp2::GameEffects
