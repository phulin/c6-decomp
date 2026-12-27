#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class MapTemperature final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MapTemperatureTypeHash;
    GameCore::Optional<float> m_AverageStartingTemperature;
    GameCore::Optional<float> m_Scale;
    ::String::Basic m_Description;
    ::String::Basic m_MapTemperatureType;
    ::String::Basic m_Name;
public:
    // XP2 declaration 0x223e8d0
    MapTemperature() = default;
    // XP2 declaration 0x227de30
    // XP2 declaration 0x227de70
    virtual ~MapTemperature();
    MapTemperature(const GameCore::Definition::MapTemperature &);
    MapTemperature(GameCore::Definition::MapTemperature &&);
    GameCore::Definition::MapTemperature & operator=(const GameCore::Definition::MapTemperature &);
    GameCore::Definition::MapTemperature & operator=(GameCore::Definition::MapTemperature &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223e960
    void SetDatabaseRowId(int32 rowId);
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
    const char * GetDescription() const;
    // XP2 declaration 0x22021f0
    void SetDescription(const char * description);
    const char * GetMapTemperatureType() const;
    uint32 GetMapTemperatureTypeHash() const;
    // XP2 declaration 0x2202210
    void SetMapTemperatureType(const char * mapTemperatureType);
    const char * GetName() const;
    // XP2 declaration 0x2202250
    void SetName(const char * name);
    GameCore::Optional<float> GetScale() const;
    // XP2 declaration 0x223e980
    void SetScale(const GameCore::Optional<float> & scale);
    // XP2 declaration 0x231cea0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
