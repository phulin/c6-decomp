#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class UnitCommand : public IProperties {
public:
    std::uint32_t m_CommandTypeHash{};
    std::int32_t m_MaxEra{};

    // Linux XP2 RVA 0x2d92740
    [[nodiscard]] std::int32_t GetMaxEra() const { return m_MaxEra; }
    // Linux XP2 RVA 0x2313bd0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CommandTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCommand
    // XP2 declaration 0x22757f0
    UnitCommand();
    // XP2 declaration 0x2281620
    // XP2 declaration 0x22816b0
    virtual ~UnitCommand();  // virtual slot 0
    // No separate body
    UnitCommand(const GameCore::Definition::UnitCommand &);
    // No separate body
    UnitCommand(GameCore::Definition::UnitCommand &&);
    // No separate body
    GameCore::Definition::UnitCommand & operator=(const GameCore::Definition::UnitCommand &);
    // No separate body
    GameCore::Definition::UnitCommand & operator=(GameCore::Definition::UnitCommand &&);
    // XP2 declaration 0x2296c50
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2275980
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295cb60
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23136a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231efe0
    const char * GetTypeName() const;
    // No separate body
    const char * GetCategoryInUI() const;
    // XP2 declaration 0x221c8f0
    void SetCategoryInUI(const char * categoryInUI);
    // No separate body
    const char * GetCommandType() const;
    // No separate body
    uint32 GetCommandTypeHash() const;
    // XP2 declaration 0x221c950
    void SetCommandType(const char * commandType);
    // XP2 declaration 0x295cb70
    const char * GetDescription() const;
    // XP2 declaration 0x221c990
    void SetDescription(const char * description);
    // No separate body
    const char * GetDisabledHelp() const;
    // XP2 declaration 0x221c9b0
    void SetDisabledHelp(const char * disabledHelp);
    // XP2 declaration 0x2d7e910
    const char * GetHelp() const;
    // XP2 declaration 0x221ca10
    void SetHelp(const char * help);
    // XP2 declaration 0x2d8bed0  stock definition
    bool IsHoldCycling() const;
    // XP2 declaration 0x2275990
    void SetIsHoldCycling(bool holdCycling);
    // No separate body
    const char * GetHotkeyId() const;
    // XP2 declaration 0x221ca70
    void SetHotkeyId(const char * hotkeyId);
    // No separate body
    const char * GetIcon() const;
    // XP2 declaration 0x221cad0
    void SetIcon(const char * icon);
    // No separate body
    const char * GetInterfaceMode() const;
    // XP2 declaration 0x221caf0
    void SetInterfaceMode(const char * interfaceMode);
    // XP2 declaration 0x22759b0
    void SetMaxEra(int32 maxEra);
    // No separate body
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x221cb50
    void SetPrereqCivic(const char * prereqCivic);
    // No separate body
    const char * GetPrereqTech() const;
    // XP2 declaration 0x221cbc0
    void SetPrereqTech(const char * prereqTech);
    // No separate body
    const char * GetSound() const;
    // XP2 declaration 0x221cc30
    void SetSound(const char * sound);
    // No separate body
    bool IsVisibleInUI() const;
    // XP2 declaration 0x22759c0
    void SetIsVisibleInUI(bool visibleInUI);
    // XP2 declaration 0x2baa450  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2324e00
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2baa460  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2324e30
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x231efb0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_CommandType;  // offset 0x20
    String::Basic m_Description;  // offset 0x28
    String::Basic m_Icon;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_CategoryInUI;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_DisabledHelp;  // offset 0x48
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Help;  // offset 0x58
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_HotkeyId;  // offset 0x68
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_InterfaceMode;  // offset 0x78
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqCivic;  // offset 0x88
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0x98
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Sound;  // offset 0xa8
    bool m_HoldCycling : 1;  // offset 0xb8
    bool m_VisibleInUI : 1;  // offset 0xb8
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // offset 0xc0
    const GameCore::Definition::Technology * m_PrereqTechReference;  // offset 0xc8
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCommandCollectionBuilder
namespace GameCore::Definition {
class UnitCommandCollectionBuilder {
public:
    // XP2 declaration 0x221cca0
    static GameCore::Definition::UnitCommand * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221cfc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221cfd0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCommandPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class UnitCommandPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCommandPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324de0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324df0
    static void AssignProperty(GameCore::Definition::UnitCommand * unitCommand, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCommandPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class UnitCommandPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCommandPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324e10
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e20
    static void AssignProperty(GameCore::Definition::UnitCommand * unitCommand, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold
