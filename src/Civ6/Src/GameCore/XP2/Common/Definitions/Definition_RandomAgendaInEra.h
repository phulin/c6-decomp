#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Visibility; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class RandomAgendaInEra final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EraTypeHash;
    int32 m_NumAgendas;
    ::String::Basic m_EraType;
    ::String::Basic m_VisibilityType;
    GameCore::Definition::AgendaTagReferenceCollection m_AgendaTagCollection;
    const GameCore::Definition::Era * m_EraReference;
    const GameCore::Definition::Visibility * m_VisibilityReference;
public:
    // XP2 declaration 0x2244a80
    RandomAgendaInEra() = default;
    // XP2 declaration 0x227f2b0
    // XP2 declaration 0x227f2f0
    RandomAgendaInEra(const GameCore::Definition::RandomAgendaInEra &);
    RandomAgendaInEra(GameCore::Definition::RandomAgendaInEra &&);
    GameCore::Definition::RandomAgendaInEra & operator=(const GameCore::Definition::RandomAgendaInEra &);
    GameCore::Definition::RandomAgendaInEra & operator=(GameCore::Definition::RandomAgendaInEra &&);
    // XP2 declaration 0x229c6a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2244af0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f8000
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f8530
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d9d0
    const char * GetTypeName() const;
    const char * GetEraType() const;
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x2208230
    void SetEraType(const char * eraType);
    // XP2 declaration 0x29fba20
    int32 GetNumAgendas() const;
    // XP2 declaration 0x2244b00
    void SetNumAgendas(int32 numAgendas);
    const char * GetVisibilityType() const;
    // XP2 declaration 0x2208270
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x29fba30
    const GameCore::Definition::AgendaTagReferenceCollection & GetAgendaTagCollection() const;
    // XP2 declaration 0x229c6c0
    void SetAgendaTagCollection(GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
    // XP2 declaration 0x29fba10
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x229c6f0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x29fba40
    const GameCore::Definition::Visibility * GetVisibilityReference() const;
    // XP2 declaration 0x229c720
    void SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference);
    // XP2 declaration 0x231d9a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomAgendaInEra; }

namespace GameCore::Definition {

class RandomAgendaInEraCollectionBuilder {
public:
    // XP2 declaration 0x2208290
    static GameCore::Definition::RandomAgendaInEra * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208360
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2208370
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
