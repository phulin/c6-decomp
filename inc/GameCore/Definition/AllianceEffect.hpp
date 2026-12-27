#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class AllianceEffect final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_LevelRequirement;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AllianceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ModifierID;
public:
    // XP2 declaration 0x2221a30
    AllianceEffect() = default;
    // XP2 declaration 0x2278600
    // XP2 declaration 0x2278630
    virtual ~AllianceEffect();
    AllianceEffect(const GameCore::Definition::AllianceEffect &);
    AllianceEffect(GameCore::Definition::AllianceEffect &&);
    GameCore::Definition::AllianceEffect & operator=(const GameCore::Definition::AllianceEffect &);
    GameCore::Definition::AllianceEffect & operator=(GameCore::Definition::AllianceEffect &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2221a90
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22aaa90
    void SetCollectionIndex(uint32 index);
    const char * GetAllianceType() const;
    // XP2 declaration 0x21e8fb0
    void SetAllianceType(const char * allianceType);
    int32 GetLevelRequirement() const;
    // XP2 declaration 0x2221aa0
    void SetLevelRequirement(int32 levelRequirement);
    const char * GetModifierID() const;
    // XP2 declaration 0x21e9010
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x231ac20
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
