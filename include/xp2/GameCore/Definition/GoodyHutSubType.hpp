#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GoodyHutSubType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fa260
    void SetDescription(const char * description);
    // XP2 declaration 0x21fa2c0
    void SetGoodyHut(const char * goodyHut);
    // XP2 declaration 0x21fa2e0
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x21fa300
    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    // XP2 declaration 0x2235a70
    GoodyHutSubType();
    // XP2 declaration 0x2235b00
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235b10
    void SetIsExperience(bool experience);
    // XP2 declaration 0x2235b20
    void SetHeal(int32_t heal);
    // XP2 declaration 0x2235b30
    void SetIsMinOneCity(bool minOneCity);
    // XP2 declaration 0x2235b40
    void SetIsRelic(bool relic);
    // XP2 declaration 0x2235b50
    void SetIsRequiresUnit(bool requiresUnit);
    // XP2 declaration 0x2235b60
    void SetIsTrader(bool trader);
    // XP2 declaration 0x2235b70
    void SetTurn(int32_t turn);
    // XP2 declaration 0x2235b80
    void SetIsUpgradeUnit(bool upgradeUnit);
    // XP2 declaration 0x2235b90
    void SetWeight(int32_t weight);
    // XP2 declaration 0x227c3b0
    // XP2 declaration 0x227c3f0
    virtual ~GoodyHutSubType();
    // XP2 declaration 0x22946c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22cfc40
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c200
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c230
    const char * GetTypeName() const;
    // XP2 declaration 0x2b07dd0
    const char * GetDescription() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_SubTypeGoodyHutHash;  // 0x18
    int32_t m_Heal;  // 0x1c
    int32_t m_Turn;  // 0x20
    int32_t m_Weight;  // 0x24
    String::Basic m_GoodyHut;  // 0x28
    String::Basic m_ModifierID;  // 0x30
    String::Basic m_SubTypeGoodyHut;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x40
    bool m_Experience;  // 0x50
    bool m_MinOneCity;  // 0x50
    bool m_Relic;  // 0x50
    bool m_RequiresUnit;  // 0x50
    bool m_Trader;  // 0x50
    bool m_UpgradeUnit;  // 0x50
};

} // namespace xp2::GameCore::Definition
