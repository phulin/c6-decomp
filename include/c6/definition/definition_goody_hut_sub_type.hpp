#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutSubType
namespace GameCore::Definition {
class GoodyHutSubType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2235a70
    GoodyHutSubType();
    // XP2 declaration 0x227c3b0
    // XP2 declaration 0x227c3f0
    virtual ~GoodyHutSubType();  // virtual slot 0
    // No separate body
    GoodyHutSubType(const GameCore::Definition::GoodyHutSubType &);
    // No separate body
    GoodyHutSubType(GameCore::Definition::GoodyHutSubType &&);
    // No separate body
    GameCore::Definition::GoodyHutSubType & operator=(const GameCore::Definition::GoodyHutSubType &);
    // No separate body
    GameCore::Definition::GoodyHutSubType & operator=(GameCore::Definition::GoodyHutSubType &&);
    // XP2 declaration 0x22946c0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2235b00
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2b07c90  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cfc40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d0170
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c230
    const char * GetTypeName() const;
    // XP2 declaration 0x2b07dd0
    const char * GetDescription() const;
    // XP2 declaration 0x21fa260
    void SetDescription(const char * description);
    // XP2 declaration 0x2b07ba0  stock definition
    bool IsExperience() const;
    // XP2 declaration 0x2235b10
    void SetIsExperience(bool experience);
    // XP2 declaration 0x29eb680  stock definition
    const char * GetGoodyHut() const;
    // XP2 declaration 0x21fa2c0
    void SetGoodyHut(const char * goodyHut);
    // XP2 declaration 0x2b07bb0  stock definition
    int32 GetHeal() const;
    // XP2 declaration 0x2235b20
    void SetHeal(int32 heal);
    // XP2 declaration 0x2b07b80  stock definition
    bool IsMinOneCity() const;
    // XP2 declaration 0x2235b30
    void SetIsMinOneCity(bool minOneCity);
    // No separate body
    const char * GetModifierID() const;
    // XP2 declaration 0x21fa2e0
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x2b07bc0  stock definition
    bool IsRelic() const;
    // XP2 declaration 0x2235b40
    void SetIsRelic(bool relic);
    // XP2 declaration 0x2b07c80  stock definition
    bool IsRequiresUnit() const;
    // XP2 declaration 0x2235b50
    void SetIsRequiresUnit(bool requiresUnit);
    // XP2 declaration 0x242f9a0  stock definition
    const char * GetSubTypeGoodyHut() const;
    // XP2 declaration 0x2b07c50  stock definition
    uint32 GetSubTypeGoodyHutHash() const;
    // XP2 declaration 0x21fa300
    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    // XP2 declaration 0x2b07bd0  stock definition
    bool IsTrader() const;
    // XP2 declaration 0x2235b60
    void SetIsTrader(bool trader);
    // XP2 declaration 0x2b07b70  stock definition
    int32 GetTurn() const;
    // XP2 declaration 0x2235b70
    void SetTurn(int32 turn);
    // XP2 declaration 0x2b07b90  stock definition
    bool IsUpgradeUnit() const;
    // XP2 declaration 0x2235b80
    void SetIsUpgradeUnit(bool upgradeUnit);
    // XP2 declaration 0x2b07a70  stock definition
    int32 GetWeight() const;
    // XP2 declaration 0x2235b90
    void SetWeight(int32 weight);
    // XP2 declaration 0x231c200
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_SubTypeGoodyHutHash;  // offset 0x18
    int32 m_Heal;  // offset 0x1c
    int32 m_Turn;  // offset 0x20
    int32 m_Weight;  // offset 0x24
    String::Basic m_GoodyHut;  // offset 0x28
    String::Basic m_ModifierID;  // offset 0x30
    String::Basic m_SubTypeGoodyHut;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x40
    bool m_Experience : 1;  // offset 0x50
    bool m_MinOneCity : 1;  // offset 0x50
    bool m_Relic : 1;  // offset 0x50
    bool m_RequiresUnit : 1;  // offset 0x50
    bool m_Trader : 1;  // offset 0x50
    bool m_UpgradeUnit : 1;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutSubTypeCollectionBuilder
namespace GameCore::Definition {
class GoodyHutSubTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fa340
    static GameCore::Definition::GoodyHutSubType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa550
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
