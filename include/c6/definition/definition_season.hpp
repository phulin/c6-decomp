#pragma once

#include "c6/definition/definition_i_properties.hpp"

// GameCore::Definition::Season
namespace GameCore::Definition {
class Season : public GameCore::Definition::IProperties {
public:
#if 0 // XP2 scaffold
    // XP2 declaration 0x226e1e0
    Season();
    // XP2 declaration 0x2280320
    // XP2 declaration 0x2280350
    virtual ~Season();  // virtual slot 0
    // No separate body
    Season(const GameCore::Definition::Season &);
    // No separate body
    Season(GameCore::Definition::Season &&);
    // No separate body
    GameCore::Definition::Season & operator=(const GameCore::Definition::Season &);
    // No separate body
    GameCore::Definition::Season & operator=(GameCore::Definition::Season &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226e240
    void SetDatabaseRowId(int32 rowId);
    // No separate body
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
    // No separate body
    const char * GetSeasonType() const;
    // No separate body
    uint32 GetSeasonTypeHash() const;
    // XP2 declaration 0x2217650
    void SetSeasonType(const char * seasonType);
    // XP2 declaration 0x231e310
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_SeasonTypeHash;  // offset 0x18
    String::Basic m_Description;  // offset 0x20
    String::Basic m_SeasonType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::SeasonCollectionBuilder
namespace GameCore::Definition {
class SeasonCollectionBuilder {
public:
    // XP2 declaration 0x2217690
    static GameCore::Definition::Season * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217730
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217740
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
