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

    // XP2 declaration 0x21f67a0
    void SetGoalDescription(const char * goalDescription);
    // XP2 declaration 0x21f6800
    void SetGoalType(const char * goalType);
    // XP2 declaration 0x21f6840
    void SetListGoal(const char * listGoal);
    // XP2 declaration 0x21f68a0
    void SetShortGoalDescription(const char * shortGoalDescription);
    // XP2 declaration 0x21f6900
    void SetShortTargetGoalDescription(const char * shortTargetGoalDescription);
    // XP2 declaration 0x21f6960
    void SetTargetListGoal(const char * targetListGoal);
    // XP2 declaration 0x21f69c0
    void SetTentativeGoalDescription(const char * tentativeGoalDescription);
    EmergencyGoalText();
    virtual ~EmergencyGoalText();
    // XP2 declaration 0x231bc50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231bc80
    const char * GetTypeName() const;
    // XP2 declaration 0x272eab0
    const char * GetGoalDescription() const;
    // XP2 declaration 0x272eae0
    const char * GetTentativeGoalDescription() const;
    // XP2 declaration 0x272eb10
    const char * GetShortGoalDescription() const;
    // XP2 declaration 0x272eb40
    const char * GetShortTargetGoalDescription() const;
    // XP2 declaration 0x272ec80
    const char * GetListGoal() const;
    // XP2 declaration 0x272ecb0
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
