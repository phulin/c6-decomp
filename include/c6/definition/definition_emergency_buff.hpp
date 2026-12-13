#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class EmergencyBuff : public IProperties {
public:
    std::string m_ModifierID{};

    // Linux XP2 RVA 0x2939100
    [[nodiscard]] const char* GetModifierID() const { return m_ModifierID.c_str(); }

    std::uint32_t m_ModifierIDHash{};

    // Linux XP2 RVA 0x2939130
    [[nodiscard]] std::uint32_t GetModifierIDHash() const { return m_ModifierIDHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyBuff
    // XP2 declaration 0x2231980
    EmergencyBuff();
    // XP2 declaration 0x227b530
    // XP2 declaration 0x227b570
    virtual ~EmergencyBuff();  // virtual slot 0
    // No separate body
    EmergencyBuff(const GameCore::Definition::EmergencyBuff &);
    // No separate body
    EmergencyBuff(GameCore::Definition::EmergencyBuff &&);
    // No separate body
    GameCore::Definition::EmergencyBuff & operator=(const GameCore::Definition::EmergencyBuff &);
    // No separate body
    GameCore::Definition::EmergencyBuff & operator=(GameCore::Definition::EmergencyBuff &&);
    // XP2 declaration 0x228fd70
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2231a00
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c65e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x272e920
    const char * GetDescription() const;
    // XP2 declaration 0x21f65b0
    void SetDescription(const char * description);
    // No separate body
    const char * GetEmergencyType() const;
    // No separate body
    uint32 GetEmergencyTypeHash() const;
    // XP2 declaration 0x21f6610
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x21f6650
    void SetModifierID(const char * modifierID);
    // No separate body
    const GameCore::Definition::EmergencyAlliance * GetEmergencyRef() const;
    // XP2 declaration 0x2290c30
    void SetEmergencyRef(const GameCore::Definition::EmergencyAlliance * emergencyRef);
    // XP2 declaration 0x231bc20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_EmergencyTypeHash;  // offset 0x18
    String::Basic m_EmergencyType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x30
    const GameCore::Definition::EmergencyAlliance * m_EmergencyRef;  // offset 0x40
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyBuffCollectionBuilder
namespace GameCore::Definition {
class EmergencyBuffCollectionBuilder {
public:
    // XP2 declaration 0x21f6690
    static GameCore::Definition::EmergencyBuff * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6780
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyBuffEmergencyRefPropertyBuilder
namespace GameCore::Definition {
class EmergencyBuffEmergencyRefPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyBuffEmergencyRefPropertyBuilder> {
public:
    // XP2 declaration 0x2290bf0
    static const char * GetPropertySql();
    // XP2 declaration 0x2290c20
    static void AssignProperty(GameCore::Definition::EmergencyBuff * emergencyBuff, const GameCore::Definition::EmergencyAlliance * emergencyRef);
};
}
#endif // XP2 scaffold
