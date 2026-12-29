#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MapTemperature; }

namespace GameCore::Definition {

class MapTemperatureCollectionBuilder {
public:
    // XP2 declaration 0x2202270
    static GameCore::Definition::MapTemperature * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202400
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202410
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::MapTemperature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::MapTemperature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::MapTemperature::GetTypeHash() const {
    return m_MapTemperatureTypeHash;
}
namespace GameCore::Definition {
inline void MapTemperature::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MapTemperature::SetMapTemperatureType(const char * mapTemperatureType) {
    if (mapTemperatureType) {
        m_MapTemperatureType = mapTemperatureType;
        m_MapTemperatureTypeHash = GameCore::Utilities::MakeHash(mapTemperatureType);
    } else {
        m_MapTemperatureType.Empty();
        m_MapTemperatureTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void MapTemperature::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MapTemperature::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<float> MapTemperature::GetAverageStartingTemperature() const {
    return m_AverageStartingTemperature;
}
}
namespace GameCore::Definition {
inline void MapTemperature::SetAverageStartingTemperature(const GameCore::Optional<float> & averageStartingTemperature) {
    m_AverageStartingTemperature = averageStartingTemperature;
}
}
namespace GameCore::Definition {
inline void MapTemperature::SetScale(const GameCore::Optional<float> & scale) {
    m_Scale = scale;
}
}
