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

class StartEra_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EraTypeHash;
    int32 m_DiploVP;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EraType;
public:
    // XP2 declaration 0x226f080
    StartEra_XP2() = default;
    // XP2 declaration 0x22805e0
    // XP2 declaration 0x2280610
    virtual ~StartEra_XP2();
    StartEra_XP2(const GameCore::Definition::StartEra_XP2 &);
    StartEra_XP2(GameCore::Definition::StartEra_XP2 &&);
    GameCore::Definition::StartEra_XP2 & operator=(const GameCore::Definition::StartEra_XP2 &);
    GameCore::Definition::StartEra_XP2 & operator=(GameCore::Definition::StartEra_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226f0c0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2306e20
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2307350
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e5d0
    const char * GetTypeName() const;
    // XP2 declaration 0x2b2c3b0
    int32 GetDiploVP() const;
    // XP2 declaration 0x226f0d0
    void SetDiploVP(int32 diploVP);
    const char * GetEraType() const;
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x22183e0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x231e5a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
