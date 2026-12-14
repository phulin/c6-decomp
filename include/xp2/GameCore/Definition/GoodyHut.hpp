#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GoodyHut : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fa0e0
    void SetGoodyHutType(const char * goodyHutType);
    // XP2 declaration 0x21fa120
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x22357a0
    GoodyHut();
    // XP2 declaration 0x2235810
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235820
    void SetIsShowMoment(bool showMoment);
    // XP2 declaration 0x2235830
    void SetWeight(int32_t weight);
    // XP2 declaration 0x227c320
    // XP2 declaration 0x227c360
    virtual ~GoodyHut();
    // XP2 declaration 0x22945f0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2294610
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2294900
    void SetSubTypeGoodyHutCollection(GameCore::Definition::GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection);
    // XP2 declaration 0x22cf410
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c1a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c1d0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GoodyHutTypeHash;  // 0x18
    int32_t m_Weight;  // 0x1c
    String::Basic m_GoodyHutType;  // 0x20
    String::Basic m_ImprovementType;  // 0x28
    bool m_ShowMoment;  // 0x30
    const GameCore::Definition::Improvement * m_ImprovementReference;  // 0x38
    GameCore::Definition::GoodyHutSubTypeReferenceCollection m_SubTypeGoodyHutCollection;  // 0x40
};

} // namespace xp2::GameCore::Definition
