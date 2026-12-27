#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Era; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class StartingCivic final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_Civic;
    ::String::Basic m_Era;
    const GameCore::Definition::Civic * m_CivicReference;
    const GameCore::Definition::Era * m_EraReference;
public:
    // XP2 declaration 0x226fa70
    StartingCivic() = default;
    // XP2 declaration 0x2280730
    // XP2 declaration 0x2280760
    virtual ~StartingCivic();
    StartingCivic(const GameCore::Definition::StartingCivic &);
    StartingCivic(GameCore::Definition::StartingCivic &&);
    GameCore::Definition::StartingCivic & operator=(const GameCore::Definition::StartingCivic &);
    GameCore::Definition::StartingCivic & operator=(GameCore::Definition::StartingCivic &&);
    // XP2 declaration 0x22892e0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226fad0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2307f30
    void SetCollectionIndex(uint32 index);
    const char * GetCivic() const;
    // XP2 declaration 0x22189a0
    void SetCivic(const char * civic);
    const char * GetEra() const;
    // XP2 declaration 0x22189c0
    void SetEra(const char * era);
    // XP2 declaration 0x2b2c4f0
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x2321290
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x23212c0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x231e6b0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
