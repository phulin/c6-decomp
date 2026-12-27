#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Continent final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ContinentTypeHash;
    ::String::Basic m_ContinentType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
public:
    // XP2 declaration 0x222b430
    Continent() = default;
    // XP2 declaration 0x227a3d0
    // XP2 declaration 0x227a400
    virtual ~Continent();
    Continent(const GameCore::Definition::Continent &);
    Continent(GameCore::Definition::Continent &&);
    GameCore::Definition::Continent & operator=(const GameCore::Definition::Continent &);
    GameCore::Definition::Continent & operator=(GameCore::Definition::Continent &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b490
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295bd10
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ba790
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22bacc0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b5a0
    const char * GetTypeName() const;
    // XP2 declaration 0x2907580
    const char * GetContinentType() const;
    uint32 GetContinentTypeHash() const;
    // XP2 declaration 0x21f0ef0
    void SetContinentType(const char * continentType);
    // XP2 declaration 0x295bd20
    const char * GetDescription() const;
    // XP2 declaration 0x21f0f30
    void SetDescription(const char * description);
    // XP2 declaration 0x231b570
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
