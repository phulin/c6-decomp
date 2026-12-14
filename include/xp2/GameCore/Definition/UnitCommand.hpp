#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class UnitCommand : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221c8f0
    void SetCategoryInUI(const char * categoryInUI);
    // XP2 declaration 0x221c950
    void SetCommandType(const char * commandType);
    // XP2 declaration 0x221c990
    void SetDescription(const char * description);
    // XP2 declaration 0x221c9b0
    void SetDisabledHelp(const char * disabledHelp);
    // XP2 declaration 0x221ca10
    void SetHelp(const char * help);
    // XP2 declaration 0x221ca70
    void SetHotkeyId(const char * hotkeyId);
    // XP2 declaration 0x221cad0
    void SetIcon(const char * icon);
    // XP2 declaration 0x221caf0
    void SetInterfaceMode(const char * interfaceMode);
    // XP2 declaration 0x221cb50
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x221cbc0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x221cc30
    void SetSound(const char * sound);
    // XP2 declaration 0x22757f0
    UnitCommand();
    // XP2 declaration 0x2275980
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2275990
    void SetIsHoldCycling(bool holdCycling);
    // XP2 declaration 0x22759b0
    void SetMaxEra(int32_t maxEra);
    // XP2 declaration 0x22759c0
    void SetIsVisibleInUI(bool visibleInUI);
    // XP2 declaration 0x2281620
    // XP2 declaration 0x22816b0
    virtual ~UnitCommand();
    // XP2 declaration 0x2296c50
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23136a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231efb0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231efe0
    const char * GetTypeName() const;
    // XP2 declaration 0x2324e00
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2324e30
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x295cb60
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x295cb70
    const char * GetDescription() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CommandTypeHash;  // 0x18
    int32_t m_MaxEra;  // 0x1c
    String::Basic m_CommandType;  // 0x20
    String::Basic m_Description;  // 0x28
    String::Basic m_Icon;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_CategoryInUI;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_DisabledHelp;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Help;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_HotkeyId;  // 0x68
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_InterfaceMode;  // 0x78
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0x88
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0x98
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Sound;  // 0xa8
    bool m_HoldCycling;  // 0xb8
    bool m_VisibleInUI;  // 0xb8
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0xc0
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0xc8
};

} // namespace xp2::GameCore::Definition
