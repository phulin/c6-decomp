#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class MutuallyExclusiveDistrict final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_District;
    ::String::Basic m_MutuallyExclusiveDistrict;
    const GameCore::Definition::District * m_DistrictReference;
    const GameCore::Definition::District * m_MutuallyExclusiveDistrictReference;
public:
    // XP2 declaration 0x223f760
    MutuallyExclusiveDistrict() = default;
    // XP2 declaration 0x227e1d0
    // XP2 declaration 0x227e200
    virtual ~MutuallyExclusiveDistrict();
    MutuallyExclusiveDistrict(const GameCore::Definition::MutuallyExclusiveDistrict &);
    MutuallyExclusiveDistrict(GameCore::Definition::MutuallyExclusiveDistrict &&);
    GameCore::Definition::MutuallyExclusiveDistrict & operator=(const GameCore::Definition::MutuallyExclusiveDistrict &);
    GameCore::Definition::MutuallyExclusiveDistrict & operator=(GameCore::Definition::MutuallyExclusiveDistrict &&);
    // XP2 declaration 0x228eb40
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223f7c0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e8b30
    void SetCollectionIndex(uint32 index);
    const char * GetDistrict() const;
    // XP2 declaration 0x2203620
    void SetDistrict(const char * district);
    const char * GetMutuallyExclusiveDistrict() const;
    // XP2 declaration 0x2203640
    void SetMutuallyExclusiveDistrict(const char * mutuallyExclusiveDistrict);
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x2299eb0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x285fcd0
    const GameCore::Definition::District * GetMutuallyExclusiveDistrictReference() const;
    // XP2 declaration 0x2299ee0
    void SetMutuallyExclusiveDistrictReference(const GameCore::Definition::District * mutuallyExclusiveDistrictReference);
    // XP2 declaration 0x231d0e0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
