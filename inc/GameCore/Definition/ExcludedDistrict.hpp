#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Trait; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class ExcludedDistrict final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_DistrictType;
    ::String::Basic m_TraitType;
    const GameCore::Definition::Trait * m_TraitReference;
public:
    // XP2 declaration 0x2233120
    ExcludedDistrict() = default;
    // XP2 declaration 0x227bb50
    // XP2 declaration 0x227bb80
    virtual ~ExcludedDistrict();
    ExcludedDistrict(const GameCore::Definition::ExcludedDistrict &);
    ExcludedDistrict(GameCore::Definition::ExcludedDistrict &&);
    GameCore::Definition::ExcludedDistrict & operator=(const GameCore::Definition::ExcludedDistrict &);
    GameCore::Definition::ExcludedDistrict & operator=(GameCore::Definition::ExcludedDistrict &&);
    // XP2 declaration 0x228e440
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2233180
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c9fe0
    void SetCollectionIndex(uint32 index);
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f8400
    void SetDistrictType(const char * districtType);
    const char * GetTraitType() const;
    // XP2 declaration 0x21f8420
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2ae4820
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x2292890
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x231bea0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
