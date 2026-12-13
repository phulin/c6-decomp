#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GoodyHutSubType : public IProperties {
public:
    std::string m_GoodyHut{};
    std::string m_SubTypeGoodyHut{};
    bool m_MinOneCity{};
    bool m_UpgradeUnit{};
    bool m_Experience{};
    bool m_Relic{};
    bool m_Trader{};
    bool m_RequiresUnit{};

    // Linux XP2 RVA 0x29eb680
    [[nodiscard]] const char* GetGoodyHut() const { return m_GoodyHut.c_str(); }
    // Linux XP2 RVA 0x242f9a0
    [[nodiscard]] const char* GetSubTypeGoodyHut() const { return m_SubTypeGoodyHut.c_str(); }
    // Linux XP2 RVA 0x2b07ba0
    [[nodiscard]] bool IsExperience() const { return m_Experience; }
    // Linux XP2 RVA 0x2b07b80
    [[nodiscard]] bool IsMinOneCity() const { return m_MinOneCity; }
    // Linux XP2 RVA 0x2b07bc0
    [[nodiscard]] bool IsRelic() const { return m_Relic; }
    // Linux XP2 RVA 0x2b07c80
    [[nodiscard]] bool IsRequiresUnit() const { return m_RequiresUnit; }
    // Linux XP2 RVA 0x2b07bd0
    [[nodiscard]] bool IsTrader() const { return m_Trader; }
    // Linux XP2 RVA 0x2b07b90
    [[nodiscard]] bool IsUpgradeUnit() const { return m_UpgradeUnit; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_SubTypeGoodyHutHash{};
    std::int32_t m_Heal{};
    std::int32_t m_Turn{};
    std::int32_t m_Weight{};

    // Linux XP2 RVA 0x2b07c90
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2b07bb0
    [[nodiscard]] std::int32_t GetHeal() const { return m_Heal; }
    // Linux XP2 RVA 0x2b07c50
    [[nodiscard]] std::uint32_t GetSubTypeGoodyHutHash() const { return m_SubTypeGoodyHutHash; }
    // Linux XP2 RVA 0x2b07b70
    [[nodiscard]] std::int32_t GetTurn() const { return m_Turn; }
    // Linux XP2 RVA 0x22d0170
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_SubTypeGoodyHutHash; }
    // Linux XP2 RVA 0x2b07a70
    [[nodiscard]] std::int32_t GetWeight() const { return m_Weight; }

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutSubType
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
    // XP2 declaration 0x22cfc40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231c230
    const char * GetTypeName() const;
    // XP2 declaration 0x2b07dd0
    const char * GetDescription() const;
    // XP2 declaration 0x21fa260
    void SetDescription(const char * description);
    // XP2 declaration 0x2235b10
    void SetIsExperience(bool experience);
    // XP2 declaration 0x21fa2c0
    void SetGoodyHut(const char * goodyHut);
    // XP2 declaration 0x2235b20
    void SetHeal(int32 heal);
    // XP2 declaration 0x2235b30
    void SetIsMinOneCity(bool minOneCity);
    // No separate body
    const char * GetModifierID() const;
    // XP2 declaration 0x21fa2e0
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x2235b40
    void SetIsRelic(bool relic);
    // XP2 declaration 0x2235b50
    void SetIsRequiresUnit(bool requiresUnit);
    // XP2 declaration 0x21fa300
    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    // XP2 declaration 0x2235b60
    void SetIsTrader(bool trader);
    // XP2 declaration 0x2235b70
    void SetTurn(int32 turn);
    // XP2 declaration 0x2235b80
    void SetIsUpgradeUnit(bool upgradeUnit);
    // XP2 declaration 0x2235b90
    void SetWeight(int32 weight);
    // XP2 declaration 0x231c200
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_ModifierID;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x40
#endif // XP2 scaffold
};
}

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
