#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class UnitCapture : public IProperties {
public:
    const Unit* m_BecomeUnitReference{};

    // Linux XP2 RVA 0x21d65e0
    [[nodiscard]] const Unit* GetBecomeUnitReference() const { return m_BecomeUnitReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCapture
    // XP2 declaration 0x2275680
    UnitCapture();
    // XP2 declaration 0x22815d0
    // XP2 declaration 0x2281600
    virtual ~UnitCapture();  // virtual slot 0
    // No separate body
    UnitCapture(const GameCore::Definition::UnitCapture &);
    // No separate body
    UnitCapture(GameCore::Definition::UnitCapture &&);
    // No separate body
    GameCore::Definition::UnitCapture & operator=(const GameCore::Definition::UnitCapture &);
    // No separate body
    GameCore::Definition::UnitCapture & operator=(GameCore::Definition::UnitCapture &&);
    // XP2 declaration 0x2324030
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22756e0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2313380
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBecomesUnitType() const;
    // XP2 declaration 0x221c7f0
    void SetBecomesUnitType(const char * becomesUnitType);
    // No separate body
    const char * GetCapturedUnitType() const;
    // XP2 declaration 0x221c810
    void SetCapturedUnitType(const char * capturedUnitType);
    // XP2 declaration 0x2324dd0
    void SetBecomeUnitReference(const GameCore::Definition::Unit * becomeUnitReference);
    // XP2 declaration 0x231ef80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_BecomesUnitType;  // offset 0x18
    String::Basic m_CapturedUnitType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCaptureBecomeUnitReferencePropertyBuilder
namespace GameCore::Definition {
class UnitCaptureBecomeUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCaptureBecomeUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324db0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324dc0
    static void AssignProperty(GameCore::Definition::UnitCapture * unitCapture, const GameCore::Definition::Unit * becomeUnitReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCaptureCollectionBuilder
namespace GameCore::Definition {
class UnitCaptureCollectionBuilder {
public:
    // XP2 declaration 0x221c830
    static GameCore::Definition::UnitCapture * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c8d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c8e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
