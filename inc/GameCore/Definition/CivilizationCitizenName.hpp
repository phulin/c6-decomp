#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class CivilizationCitizenName final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CitizenName;
    ::String::Basic m_CivilizationType;
    bool m_Female : 1;
    bool m_Modern : 1;
public:
    // XP2 declaration 0x222a420
    CivilizationCitizenName() = default;
    // XP2 declaration 0x2279fb0
    // XP2 declaration 0x2279fe0
    virtual ~CivilizationCitizenName();
    CivilizationCitizenName(const GameCore::Definition::CivilizationCitizenName &);
    CivilizationCitizenName(GameCore::Definition::CivilizationCitizenName &&);
    GameCore::Definition::CivilizationCitizenName & operator=(const GameCore::Definition::CivilizationCitizenName &);
    GameCore::Definition::CivilizationCitizenName & operator=(GameCore::Definition::CivilizationCitizenName &&);
    // XP2 declaration 0x22897a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222a480
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b7d00
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x29b3710
    const char * GetCitizenName() const;
    // XP2 declaration 0x21efc90
    void SetCitizenName(const char * citizenName);
    const char * GetCivilizationType() const;
    // XP2 declaration 0x21efcb0
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2b557c0
    bool IsFemale() const;
    // XP2 declaration 0x222a490
    void SetIsFemale(bool female);
    // XP2 declaration 0x2b557d0
    bool IsModern() const;
    // XP2 declaration 0x222a4a0
    void SetIsModern(bool modern);
    // XP2 declaration 0x231b390
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
