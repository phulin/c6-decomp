#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Season();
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
