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

class SettlementPreference final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_PreferenceTypeHash;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PreferenceType;
public:
    // XP2 declaration 0x226e4c0
    SettlementPreference() = default;
    // XP2 declaration 0x2280400
    // XP2 declaration 0x2280430
    virtual ~SettlementPreference();
    SettlementPreference(const GameCore::Definition::SettlementPreference &);
    SettlementPreference(GameCore::Definition::SettlementPreference &&);
    GameCore::Definition::SettlementPreference & operator=(const GameCore::Definition::SettlementPreference &);
    GameCore::Definition::SettlementPreference & operator=(GameCore::Definition::SettlementPreference &&);
    // XP2 declaration 0x210a4a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226e500
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x210a490
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2304ca0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x23051c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e400
    const char * GetTypeName() const;
    const char * GetPreferenceType() const;
    uint32 GetPreferenceTypeHash() const;
    // XP2 declaration 0x2217ac0
    void SetPreferenceType(const char * preferenceType);
    // XP2 declaration 0x231e3d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
