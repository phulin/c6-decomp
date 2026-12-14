#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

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
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_TargetHeuristicHash;  // 0x18
    std::string m_CommandName;  // 0x20
    std::string m_TraitName;  // 0x28
    std::optional<std::string> m_TargetHeuristic;  // 0x30
};

} // namespace GameCore::Definition
