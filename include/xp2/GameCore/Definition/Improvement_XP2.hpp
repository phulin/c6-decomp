#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2200f00
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223d5a0
    Improvement_XP2();
    // XP2 declaration 0x223d5e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223d5f0
    void SetIsAllowImpassableMovement(bool allowImpassableMovement);
    // XP2 declaration 0x223d600
    void SetIsBuildOnAdjacentPlot(bool buildOnAdjacentPlot);
    // XP2 declaration 0x223d610
    void SetIsDisasterResistant(bool disasterResistant);
    // XP2 declaration 0x223d620
    void SetIsPreventsDrought(bool preventsDrought);
    // XP2 declaration 0x227d9d0
    // XP2 declaration 0x227da00
    virtual ~Improvement_XP2();
    // XP2 declaration 0x22e0c10
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cbb0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cbe0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ImprovementTypeHash;  // 0x18
    String::Basic m_ImprovementType;  // 0x20
    bool m_AllowImpassableMovement;  // 0x28
    bool m_BuildOnAdjacentPlot;  // 0x28
    bool m_DisasterResistant;  // 0x28
    bool m_PreventsDrought;  // 0x28
};

} // namespace xp2::GameCore::Definition
