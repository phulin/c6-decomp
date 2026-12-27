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

class ExcludedGreatPersonClass final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_GreatPersonClassType;
    ::String::Basic m_TraitType;
    const GameCore::Definition::Trait * m_TraitReference;
public:
    // XP2 declaration 0x2233290
    ExcludedGreatPersonClass() = default;
    // XP2 declaration 0x227bba0
    // XP2 declaration 0x227bbd0
    virtual ~ExcludedGreatPersonClass();
    ExcludedGreatPersonClass(const GameCore::Definition::ExcludedGreatPersonClass &);
    ExcludedGreatPersonClass(GameCore::Definition::ExcludedGreatPersonClass &&);
    GameCore::Definition::ExcludedGreatPersonClass & operator=(const GameCore::Definition::ExcludedGreatPersonClass &);
    GameCore::Definition::ExcludedGreatPersonClass & operator=(GameCore::Definition::ExcludedGreatPersonClass &&);
    // XP2 declaration 0x22928d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22332f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ca2e0
    void SetCollectionIndex(uint32 index);
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x21f8510
    void SetGreatPersonClassType(const char * greatPersonClassType);
    const char * GetTraitType() const;
    // XP2 declaration 0x21f8530
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x29d3cf0
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x22928f0
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x231beb0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
