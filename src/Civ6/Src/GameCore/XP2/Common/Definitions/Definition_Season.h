#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Season final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_SeasonTypeHash;
    ::String::Basic m_Description;
    ::String::Basic m_SeasonType;
public:
    // XP2 declaration 0x226e1e0
    Season() = default;
    // XP2 declaration 0x2280320
    // XP2 declaration 0x2280350
    Season(const GameCore::Definition::Season &);
    Season(GameCore::Definition::Season &&);
    GameCore::Definition::Season & operator=(const GameCore::Definition::Season &);
    GameCore::Definition::Season & operator=(GameCore::Definition::Season &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226e240
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2303c50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2304180
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e340
    const char * GetTypeName() const;
    // XP2 declaration 0x29651f0
    const char * GetDescription() const;
    // XP2 declaration 0x2217630
    void SetDescription(const char * description);
    const char * GetSeasonType() const;
    uint32 GetSeasonTypeHash() const;
    // XP2 declaration 0x2217650
    void SetSeasonType(const char * seasonType);
    // XP2 declaration 0x231e310
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Season; }

namespace GameCore::Definition {

class SeasonCollectionBuilder {
public:
    // XP2 declaration 0x2217690
    static GameCore::Definition::Season * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217730
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217740
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Season::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Season::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Season::GetTypeHash() const {
    return m_SeasonTypeHash;
}

namespace GameCore::Definition {
inline void Season::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e340
inline const char * Season::GetTypeName() const {
    return m_SeasonType.c_str();
}

// Linux XP2 RVA 0x29651f0
inline const char * Season::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition
