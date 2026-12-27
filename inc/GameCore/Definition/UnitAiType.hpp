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

class UnitAiType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_AiTypeHash;
    GameCore::Optional<int> m_TypeValue;
    ::String::Basic m_AiType;
    GameCore::Optional<bool> m_Priority;
public:
    // XP2 declaration 0x22755f0
    UnitAiType() = default;
    // XP2 declaration 0x2281580
    // XP2 declaration 0x22815b0
    virtual ~UnitAiType();
    UnitAiType(const GameCore::Definition::UnitAiType &);
    UnitAiType(GameCore::Definition::UnitAiType &&);
    GameCore::Definition::UnitAiType & operator=(const GameCore::Definition::UnitAiType &);
    GameCore::Definition::UnitAiType & operator=(GameCore::Definition::UnitAiType &&);
    // XP2 declaration 0x2324d90
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2275650
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x214f220
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2312b80
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21a6270
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ef50
    const char * GetTypeName() const;
    const char * GetAiType() const;
    // XP2 declaration 0x2159a40
    uint32 GetAiTypeHash() const;
    // XP2 declaration 0x221c640
    void SetAiType(const char * aiType);
    // XP2 declaration 0x21c1410
    GameCore::Optional<bool> IsPriority() const;
    // XP2 declaration 0x2275660
    void SetIsPriority(const GameCore::Optional<bool> & priority);
    GameCore::Optional<int> GetTypeValue() const;
    // XP2 declaration 0x2275670
    void SetTypeValue(const GameCore::Optional<int> & typeValue);
    // XP2 declaration 0x231ef20
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
