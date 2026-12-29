#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Resource_Distribution final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Average;
    int32 m_Continents;
    int32 m_PercentAdjusted;
    int32 m_Plentiful;
    int32 m_Scarce;
public:
    // XP2 declaration 0x226c8e0
    Resource_Distribution() = default;
    // XP2 declaration 0x227fe20
    virtual ~Resource_Distribution() = default;
    Resource_Distribution(const GameCore::Definition::Resource_Distribution &);
    Resource_Distribution(GameCore::Definition::Resource_Distribution &&);
    GameCore::Definition::Resource_Distribution & operator=(const GameCore::Definition::Resource_Distribution &);
    GameCore::Definition::Resource_Distribution & operator=(GameCore::Definition::Resource_Distribution &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226c900
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fe4f0
    void SetCollectionIndex(uint32 index);
    int32 GetAverage() const;
    // XP2 declaration 0x226c910
    void SetAverage(int32 average);
    int32 GetContinents() const;
    // XP2 declaration 0x226c920
    void SetContinents(int32 continents);
    int32 GetPercentAdjusted() const;
    // XP2 declaration 0x226c930
    void SetPercentAdjusted(int32 percentAdjusted);
    int32 GetPlentiful() const;
    // XP2 declaration 0x226c940
    void SetPlentiful(int32 plentiful);
    int32 GetScarce() const;
    // XP2 declaration 0x226c950
    void SetScarce(int32 scarce);
    // XP2 declaration 0x231de90
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_Distribution; }

namespace GameCore::Definition {

class Resource_DistributionCollectionBuilder {
public:
    // XP2 declaration 0x2215cb0
    static GameCore::Definition::Resource_Distribution * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215da0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215db0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Resource_Distribution::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_Distribution::SetAverage(int32 average) {
    this->m_Average = average;
}
inline void GameCore::Definition::Resource_Distribution::SetContinents(int32 continents) {
    this->m_Continents = continents;
}
inline void GameCore::Definition::Resource_Distribution::SetPercentAdjusted(int32 percentAdjusted) {
    this->m_PercentAdjusted = percentAdjusted;
}
inline void GameCore::Definition::Resource_Distribution::SetPlentiful(int32 plentiful) {
    this->m_Plentiful = plentiful;
}
inline void GameCore::Definition::Resource_Distribution::SetScarce(int32 scarce) {
    this->m_Scarce = scarce;
}
inline void GameCore::Definition::Resource_Distribution::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Resource_Distribution::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace GameCore::Definition {
inline const char * Resource_DistributionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_Distribution";
}
}
namespace GameCore::Definition {
inline const char * Resource_DistributionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Average, Continents, PercentAdjusted, Plentiful, Scarce FROM Resource_Distribution "
           "ORDER BY rowid";
}
}
