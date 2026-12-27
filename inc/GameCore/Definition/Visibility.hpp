#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Visibility final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_VisibilityTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_VisibilityType;
    bool m_RevealAgendas : 1;
public:
    // XP2 declaration 0x2277750
    Visibility() = default;
    // XP2 declaration 0x2281cb0
    // XP2 declaration 0x2281ce0
    virtual ~Visibility();
    Visibility(const GameCore::Definition::Visibility &);
    Visibility(GameCore::Definition::Visibility &&);
    GameCore::Definition::Visibility & operator=(const GameCore::Definition::Visibility &);
    GameCore::Definition::Visibility & operator=(GameCore::Definition::Visibility &&);
    // XP2 declaration 0x229c650
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22777b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x29fba50
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23178b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2317de0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f2f0
    const char * GetTypeName() const;
    const char * GetName() const;
    // XP2 declaration 0x221efb0
    void SetName(const char * name);
    bool IsRevealAgendas() const;
    // XP2 declaration 0x22777c0
    void SetIsRevealAgendas(bool revealAgendas);
    const char * GetVisibilityType() const;
    uint32 GetVisibilityTypeHash() const;
    // XP2 declaration 0x221efd0
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x231f2c0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
