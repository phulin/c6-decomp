#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class StartingBoostedCivic final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_Civic;
    ::String::Basic m_Era;
    const GameCore::Definition::Civic * m_CivicReference;
    const GameCore::Definition::Era * m_EraReference;
public:
    // XP2 declaration 0x226f0e0
    StartingBoostedCivic() = default;
    // XP2 declaration 0x2280630
    // XP2 declaration 0x2280660
    StartingBoostedCivic(const GameCore::Definition::StartingBoostedCivic &);
    StartingBoostedCivic(GameCore::Definition::StartingBoostedCivic &&);
    GameCore::Definition::StartingBoostedCivic & operator=(const GameCore::Definition::StartingBoostedCivic &);
    GameCore::Definition::StartingBoostedCivic & operator=(GameCore::Definition::StartingBoostedCivic &&);
    // XP2 declaration 0x2291740
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226f140
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2307630
    void SetCollectionIndex(uint32 index);
    const char * GetCivic() const;
    // XP2 declaration 0x2218540
    void SetCivic(const char * civic);
    const char * GetEra() const;
    // XP2 declaration 0x2218560
    void SetEra(const char * era);
    // XP2 declaration 0x2b2c540
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x2321110
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2321140
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x231e620
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartingBoostedCivic; }

namespace GameCore::Definition {

class StartingBoostedCivicCollectionBuilder {
public:
    // XP2 declaration 0x2218580
    static GameCore::Definition::StartingBoostedCivic * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218620
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218630
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
