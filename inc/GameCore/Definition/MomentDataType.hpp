#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class MomentDataType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MomentDataTypeHash;
    GameCore::Optional<int> m_Name;
    ::String::Basic m_MomentDataType;
public:
    // XP2 declaration 0x223f320
    MomentDataType() = default;
    // XP2 declaration 0x227e030
    // XP2 declaration 0x227e060
    virtual ~MomentDataType();
    MomentDataType(const GameCore::Definition::MomentDataType &);
    MomentDataType(GameCore::Definition::MomentDataType &&);
    GameCore::Definition::MomentDataType & operator=(const GameCore::Definition::MomentDataType &);
    GameCore::Definition::MomentDataType & operator=(GameCore::Definition::MomentDataType &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223f370
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e6cc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e71f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cfd0
    const char * GetTypeName() const;
    const char * GetMomentDataType() const;
    uint32 GetMomentDataTypeHash() const;
    // XP2 declaration 0x2203030
    void SetMomentDataType(const char * momentDataType);
    GameCore::Optional<int> GetName() const;
    // XP2 declaration 0x223f380
    void SetName(const GameCore::Optional<int> & name);
    // XP2 declaration 0x231cfa0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
