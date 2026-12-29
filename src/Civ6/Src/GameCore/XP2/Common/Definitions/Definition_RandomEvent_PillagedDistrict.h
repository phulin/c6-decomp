#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_PillagedDistrict final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DistrictTypeHash;
    uint32 m_RandomEventTypeHash;
    ::String::Basic m_DistrictType;
    ::String::Basic m_RandomEventType;
public:
    // XP2 declaration 0x2246040
    RandomEvent_PillagedDistrict() = default;
    // XP2 declaration 0x227f7d0
    // XP2 declaration 0x227f800
    RandomEvent_PillagedDistrict(const GameCore::Definition::RandomEvent_PillagedDistrict &);
    RandomEvent_PillagedDistrict(GameCore::Definition::RandomEvent_PillagedDistrict &&);
    GameCore::Definition::RandomEvent_PillagedDistrict & operator=(const GameCore::Definition::RandomEvent_PillagedDistrict &);
    GameCore::Definition::RandomEvent_PillagedDistrict & operator=(GameCore::Definition::RandomEvent_PillagedDistrict &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22460a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fa540
    void SetCollectionIndex(uint32 index);
    const char * GetDistrictType() const;
    // XP2 declaration 0x2a138e0
    uint32 GetDistrictTypeHash() const;
    // XP2 declaration 0x2209900
    void SetDistrictType(const char * districtType);
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2a138d0
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2209940
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x231db70
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_PillagedDistrict; }

namespace GameCore::Definition {

class RandomEvent_PillagedDistrictCollectionBuilder {
public:
    // XP2 declaration 0x2209980
    static GameCore::Definition::RandomEvent_PillagedDistrict * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209a20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209a30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomEvent_PillagedDistrict::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_PillagedDistrict::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_PillagedDistrict::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
inline uint32 GameCore::Definition::RandomEvent_PillagedDistrict::GetDistrictTypeHash() const {
    return m_DistrictTypeHash;
}
namespace GameCore::Definition {
inline void RandomEvent_PillagedDistrict::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
        m_DistrictTypeHash = GameCore::Utilities::MakeHash(districtType);
    } else {
        m_DistrictType.Empty();
        m_DistrictTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_PillagedDistrict::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_PillagedDistrict::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
