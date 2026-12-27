#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Government; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class StartingGovernment final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_Era;
    ::String::Basic m_Government;
    bool m_Change : 1;
    const GameCore::Definition::Era * m_EraReference;
    const GameCore::Definition::Government * m_GovernmentReference;
public:
    // XP2 declaration 0x226fce0
    StartingGovernment() = default;
    // XP2 declaration 0x2280780
    // XP2 declaration 0x22807b0
    virtual ~StartingGovernment();
    StartingGovernment(const GameCore::Definition::StartingGovernment &);
    StartingGovernment(GameCore::Definition::StartingGovernment &&);
    GameCore::Definition::StartingGovernment & operator=(const GameCore::Definition::StartingGovernment &);
    GameCore::Definition::StartingGovernment & operator=(GameCore::Definition::StartingGovernment &&);
    // XP2 declaration 0x2291e70
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226fd40
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2308230
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2b2c4b0
    bool IsChange() const;
    // XP2 declaration 0x226fd50
    void SetIsChange(bool change);
    const char * GetEra() const;
    // XP2 declaration 0x2218aa0
    void SetEra(const char * era);
    const char * GetGovernment() const;
    // XP2 declaration 0x2218ac0
    void SetGovernment(const char * government);
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x23212f0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2b2c4a0
    const GameCore::Definition::Government * GetGovernmentReference() const;
    // XP2 declaration 0x2321320
    void SetGovernmentReference(const GameCore::Definition::Government * governmentReference);
    // XP2 declaration 0x231e6e0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
