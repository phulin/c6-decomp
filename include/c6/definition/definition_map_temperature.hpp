#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::MapTemperature
namespace GameCore::Definition {
class MapTemperature : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x223e8d0
    MapTemperature();
    // XP2 declaration 0x227de30
    // XP2 declaration 0x227de70
    virtual ~MapTemperature();  // virtual slot 0
    // No separate body
    MapTemperature(const GameCore::Definition::MapTemperature &);
    // No separate body
    MapTemperature(GameCore::Definition::MapTemperature &&);
    // No separate body
    GameCore::Definition::MapTemperature & operator=(const GameCore::Definition::MapTemperature &);
    // No separate body
    GameCore::Definition::MapTemperature & operator=(GameCore::Definition::MapTemperature &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223e960
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e5450
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e5980
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ced0
    const char * GetTypeName() const;
    // XP2 declaration 0x2973ec0
    GameCore::Optional<float> GetAverageStartingTemperature() const;
    // XP2 declaration 0x223e970
    void SetAverageStartingTemperature(const GameCore::Optional<float> & averageStartingTemperature);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x22021f0
    void SetDescription(const char * description);
    // No separate body
    const char * GetMapTemperatureType() const;
    // No separate body
    uint32 GetMapTemperatureTypeHash() const;
    // XP2 declaration 0x2202210
    void SetMapTemperatureType(const char * mapTemperatureType);
    // No separate body
    const char * GetName() const;
    // XP2 declaration 0x2202250
    void SetName(const char * name);
    // No separate body
    GameCore::Optional<float> GetScale() const;
    // XP2 declaration 0x223e980
    void SetScale(const GameCore::Optional<float> & scale);
    // XP2 declaration 0x231cea0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_MapTemperatureTypeHash;  // offset 0x18
    GameCore::Optional<float> m_AverageStartingTemperature;  // offset 0x1c
    GameCore::Optional<float> m_Scale;  // offset 0x24
    String::Basic m_Description;  // offset 0x30
    String::Basic m_MapTemperatureType;  // offset 0x38
    String::Basic m_Name;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MapTemperatureCollectionBuilder
namespace GameCore::Definition {
class MapTemperatureCollectionBuilder {
public:
    // XP2 declaration 0x2202270
    static GameCore::Definition::MapTemperature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202400
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202410
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
