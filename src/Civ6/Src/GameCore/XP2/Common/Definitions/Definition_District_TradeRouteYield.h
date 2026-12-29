#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class District_TradeRouteYield final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    float m_YieldChangeAsDomesticDestination;
    float m_YieldChangeAsInternationalDestination;
    float m_YieldChangeAsOrigin;
    ::String::Basic m_DistrictType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::District * m_DistrictReference;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2230b90
    District_TradeRouteYield() = default;
    // XP2 declaration 0x227b280
    // XP2 declaration 0x227b2b0
    District_TradeRouteYield(const GameCore::Definition::District_TradeRouteYield &);
    District_TradeRouteYield(GameCore::Definition::District_TradeRouteYield &&);
    GameCore::Definition::District_TradeRouteYield & operator=(const GameCore::Definition::District_TradeRouteYield &);
    GameCore::Definition::District_TradeRouteYield & operator=(GameCore::Definition::District_TradeRouteYield &&);
    // XP2 declaration 0x228f650
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2230bf0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c4250
    void SetCollectionIndex(uint32 index);
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f5a70
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2c0d6f0
    float GetYieldChangeAsDomesticDestination() const;
    // XP2 declaration 0x2230c00
    void SetYieldChangeAsDomesticDestination(float yieldChangeAsDomesticDestination);
    // XP2 declaration 0x2c0d700
    float GetYieldChangeAsInternationalDestination() const;
    // XP2 declaration 0x2230c10
    void SetYieldChangeAsInternationalDestination(float yieldChangeAsInternationalDestination);
    // XP2 declaration 0x2c0d6e0
    float GetYieldChangeAsOrigin() const;
    // XP2 declaration 0x2230c20
    void SetYieldChangeAsOrigin(float yieldChangeAsOrigin);
    const char * GetYieldType() const;
    // XP2 declaration 0x21f5a90
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2c0d6d0
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x228fc70
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2c0d6c0
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x228fca0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231bad0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_TradeRouteYield; }

namespace GameCore::Definition {

class District_TradeRouteYieldCollectionBuilder {
public:
    // XP2 declaration 0x21f5ab0
    static GameCore::Definition::District_TradeRouteYield * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5ba0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5bb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
