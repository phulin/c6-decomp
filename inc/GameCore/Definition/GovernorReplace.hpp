#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Governor; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GovernorReplace final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ReplacesGovernorType;
    ::String::Basic m_UniqueGovernorType;
    const GameCore::Definition::Governor * m_BaseGovernorReference;
    const GameCore::Definition::Governor * m_ReplacementGovernorReference;
public:
    // XP2 declaration 0x22373d0
    GovernorReplace() = default;
    // XP2 declaration 0x227cae0
    // XP2 declaration 0x227cb10
    virtual ~GovernorReplace();
    GovernorReplace(const GameCore::Definition::GovernorReplace &);
    GovernorReplace(GameCore::Definition::GovernorReplace &&);
    GameCore::Definition::GovernorReplace & operator=(const GameCore::Definition::GovernorReplace &);
    GameCore::Definition::GovernorReplace & operator=(GameCore::Definition::GovernorReplace &&);
    // XP2 declaration 0x2295ae0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2237430
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2b0d5c0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d74f0
    void SetCollectionIndex(uint32 index);
    const char * GetReplacesGovernorType() const;
    // XP2 declaration 0x21fbfe0
    void SetReplacesGovernorType(const char * replacesGovernorType);
    const char * GetUniqueGovernorType() const;
    // XP2 declaration 0x21fc000
    void SetUniqueGovernorType(const char * uniqueGovernorType);
    // XP2 declaration 0x2b0d5b0
    const GameCore::Definition::Governor * GetBaseGovernorReference() const;
    // XP2 declaration 0x2295b00
    void SetBaseGovernorReference(const GameCore::Definition::Governor * baseGovernorReference);
    const GameCore::Definition::Governor * GetReplacementGovernorReference() const;
    // XP2 declaration 0x2295b30
    void SetReplacementGovernorReference(const GameCore::Definition::Governor * replacementGovernorReference);
    // XP2 declaration 0x231c6c0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
