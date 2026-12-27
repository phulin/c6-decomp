#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~RandomEvent_PillagedDistrict();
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
