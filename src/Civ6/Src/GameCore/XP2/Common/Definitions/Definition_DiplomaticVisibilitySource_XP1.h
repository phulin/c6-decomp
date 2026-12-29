#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Trait; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class DiplomaticVisibilitySource_XP1 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_VisibilitySourceTypeHash;
    ::String::Basic m_VisibilitySourceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TradePostTrait;
    const GameCore::Definition::Trait * m_TradePostTraitReference;
public:
    // XP2 declaration 0x222e000
    DiplomaticVisibilitySource_XP1() = default;
    // XP2 declaration 0x227ab60
    // XP2 declaration 0x227ab90
    DiplomaticVisibilitySource_XP1(const GameCore::Definition::DiplomaticVisibilitySource_XP1 &);
    DiplomaticVisibilitySource_XP1(GameCore::Definition::DiplomaticVisibilitySource_XP1 &&);
    GameCore::Definition::DiplomaticVisibilitySource_XP1 & operator=(const GameCore::Definition::DiplomaticVisibilitySource_XP1 &);
    GameCore::Definition::DiplomaticVisibilitySource_XP1 & operator=(GameCore::Definition::DiplomaticVisibilitySource_XP1 &&);
    // XP2 declaration 0x228cd90
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222e060
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c1b30
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21b7320
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b9e0
    const char * GetTypeName() const;
    const char * GetTradePostTrait() const;
    // XP2 declaration 0x21f4420
    void SetTradePostTrait(const char * tradePostTrait);
    const char * GetVisibilitySourceType() const;
    uint32 GetVisibilitySourceTypeHash() const;
    // XP2 declaration 0x21f4480
    void SetVisibilitySourceType(const char * visibilitySourceType);
    // XP2 declaration 0x21b6f90
    const GameCore::Definition::Trait * GetTradePostTraitReference() const;
    // XP2 declaration 0x228cdb0
    void SetTradePostTraitReference(const GameCore::Definition::Trait * tradePostTraitReference);
    // XP2 declaration 0x231b9b0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticVisibilitySource_XP1; }

namespace GameCore::Definition {

class DiplomaticVisibilitySource_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21f44c0
    static GameCore::Definition::DiplomaticVisibilitySource_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f4580
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f4590
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::DiplomaticVisibilitySource_XP1::GetTypeHash() const {
    return m_VisibilitySourceTypeHash;
}
inline void GameCore::Definition::DiplomaticVisibilitySource_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::DiplomaticVisibilitySource_XP1::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticVisibilitySource_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void DiplomaticVisibilitySource_XP1::SetTradePostTraitReference(const GameCore::Definition::Trait * tradePostTraitReference) { m_TradePostTraitReference = tradePostTraitReference; }
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21b6f90
inline const GameCore::Definition::Trait * DiplomaticVisibilitySource_XP1::GetTradePostTraitReference() const { return m_TradePostTraitReference; }

// Linux XP2 RVA 0x231b9e0
inline const char * DiplomaticVisibilitySource_XP1::GetTypeName() const {
    return m_VisibilitySourceType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f45a0
void ResolveReferences_DiplomaticVisibilitySource_XP1TradePostTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySource_XP1Collection & diplomaticVisibilitySource_XP1, const GameCore::Definition::TraitCollection & traitDefinitions);

} // namespace GameCore::Definition
