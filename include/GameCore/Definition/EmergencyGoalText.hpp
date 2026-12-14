#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class EmergencyGoalText : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2290150
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2231c10
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c6900
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22c6e30
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GoalTypeHash; }

    void SetGoalDescription(const char * goalDescription);
    void SetGoalType(const char * goalType);
    void SetListGoal(const char * listGoal);
    void SetShortGoalDescription(const char * shortGoalDescription);
    void SetShortTargetGoalDescription(const char * shortTargetGoalDescription);
    void SetTargetListGoal(const char * targetListGoal);
    void SetTentativeGoalDescription(const char * tentativeGoalDescription);
    EmergencyGoalText();
    virtual ~EmergencyGoalText();
    // XP2 declaration 0x231bc50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetGoalDescription() const;
    const char * GetTentativeGoalDescription() const;
    const char * GetShortGoalDescription() const;
    const char * GetShortTargetGoalDescription() const;
    const char * GetListGoal() const;
    const char * GetTargetListGoal() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_GoalTypeHash;  // 0x18
    std::string m_GoalType;  // 0x20
    std::optional<std::string> m_GoalDescription;  // 0x28
    std::optional<std::string> m_ListGoal;  // 0x38
    std::optional<std::string> m_ShortGoalDescription;  // 0x48
    std::optional<std::string> m_ShortTargetGoalDescription;  // 0x58
    std::optional<std::string> m_TargetListGoal;  // 0x68
    std::optional<std::string> m_TentativeGoalDescription;  // 0x78
};

} // namespace GameCore::Definition
