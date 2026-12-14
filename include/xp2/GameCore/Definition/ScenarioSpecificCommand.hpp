#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class ScenarioSpecificCommand : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2216fa0
    void SetCommandName(const char * commandName);
    // XP2 declaration 0x2216fc0
    void SetTargetHeuristic(const char * targetHeuristic);
    // XP2 declaration 0x2217040
    void SetTraitName(const char * traitName);
    // XP2 declaration 0x226dc10
    ScenarioSpecificCommand();
    // XP2 declaration 0x226dc90
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22801c0
    // XP2 declaration 0x2280200
    virtual ~ScenarioSpecificCommand();
    // XP2 declaration 0x23028d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e220
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TargetHeuristicHash;  // 0x18
    String::Basic m_CommandName;  // 0x20
    String::Basic m_TraitName;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TargetHeuristic;  // 0x30
};

} // namespace xp2::GameCore::Definition
