#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Visibility; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class RandomAgendaForCivic final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivicTypeHash;
    int32 m_NumAgendas;
    ::String::Basic m_CivicType;
    ::String::Basic m_VisibilityType;
    GameCore::Definition::AgendaTagReferenceCollection m_AgendaTagCollection;
    const GameCore::Definition::Civic * m_CivicReference;
    const GameCore::Definition::Visibility * m_VisibilityReference;
public:
    // XP2 declaration 0x22446c0
    RandomAgendaForCivic() = default;
    // XP2 declaration 0x227f220
    // XP2 declaration 0x227f260
    RandomAgendaForCivic(const GameCore::Definition::RandomAgendaForCivic &);
    RandomAgendaForCivic(GameCore::Definition::RandomAgendaForCivic &&);
    GameCore::Definition::RandomAgendaForCivic & operator=(const GameCore::Definition::RandomAgendaForCivic &);
    GameCore::Definition::RandomAgendaForCivic & operator=(GameCore::Definition::RandomAgendaForCivic &&);
    // XP2 declaration 0x229c240
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2244730
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f77d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f7d00
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d990
    const char * GetTypeName() const;
    const char * GetCivicType() const;
    uint32 GetCivicTypeHash() const;
    // XP2 declaration 0x22080b0
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x2b02770
    int32 GetNumAgendas() const;
    // XP2 declaration 0x2244740
    void SetNumAgendas(int32 numAgendas);
    const char * GetVisibilityType() const;
    // XP2 declaration 0x22080f0
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x2b02780
    const GameCore::Definition::AgendaTagReferenceCollection & GetAgendaTagCollection() const;
    // XP2 declaration 0x229c510
    void SetAgendaTagCollection(GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
    // XP2 declaration 0x2b02760
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x229c5d0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x2b02790
    const GameCore::Definition::Visibility * GetVisibilityReference() const;
    // XP2 declaration 0x229c660
    void SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference);
    // XP2 declaration 0x231d960
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomAgendaForCivic; }

namespace GameCore::Definition {

class RandomAgendaForCivicCollectionBuilder {
public:
    // XP2 declaration 0x2208110
    static GameCore::Definition::RandomAgendaForCivic * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22081e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22081f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
