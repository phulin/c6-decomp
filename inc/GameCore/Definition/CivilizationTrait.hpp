#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class CivilizationTrait final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivilizationTypeHash;
    uint32 m_TraitTypeHash;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_TraitType;
public:
    // XP2 declaration 0x222a7f0
    CivilizationTrait() = default;
    // XP2 declaration 0x227a0f0
    // XP2 declaration 0x227a120
    virtual ~CivilizationTrait();
    CivilizationTrait(const GameCore::Definition::CivilizationTrait &);
    CivilizationTrait(GameCore::Definition::CivilizationTrait &&);
    GameCore::Definition::CivilizationTrait & operator=(const GameCore::Definition::CivilizationTrait &);
    GameCore::Definition::CivilizationTrait & operator=(GameCore::Definition::CivilizationTrait &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222a850
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b8b20
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x263d600
    const char * GetCivilizationType() const;
    // XP2 declaration 0x263d6a0
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x21f0130
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x263d5b0
    const char * GetTraitType() const;
    // XP2 declaration 0x263d680
    uint32 GetTraitTypeHash() const;
    // XP2 declaration 0x21f0170
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x231b430
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
