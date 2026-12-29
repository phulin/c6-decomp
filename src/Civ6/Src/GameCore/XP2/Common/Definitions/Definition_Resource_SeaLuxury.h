#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Resource_SeaLuxury final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Duel;
    int32 m_MapArgument;
    GameCore::Optional<int> m_Huge;
    GameCore::Optional<int> m_Large;
    GameCore::Optional<int> m_Small;
    GameCore::Optional<int> m_Standard;
    GameCore::Optional<int> m_Tiny;
public:
    // XP2 declaration 0x226cc00
    Resource_SeaLuxury() = default;
    // XP2 declaration 0x227fea0
    virtual ~Resource_SeaLuxury() = default;
    Resource_SeaLuxury(const GameCore::Definition::Resource_SeaLuxury &);
    Resource_SeaLuxury(GameCore::Definition::Resource_SeaLuxury &&);
    GameCore::Definition::Resource_SeaLuxury & operator=(const GameCore::Definition::Resource_SeaLuxury &);
    GameCore::Definition::Resource_SeaLuxury & operator=(GameCore::Definition::Resource_SeaLuxury &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226cc50
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22feaf0
    void SetCollectionIndex(uint32 index);
    int32 GetDuel() const;
    // XP2 declaration 0x226cc60
    void SetDuel(int32 duel);
    GameCore::Optional<int> GetHuge() const;
    // XP2 declaration 0x226cc70
    void SetHuge(const GameCore::Optional<int> & huge);
    GameCore::Optional<int> GetLarge() const;
    // XP2 declaration 0x226cc80
    void SetLarge(const GameCore::Optional<int> & large);
    int32 GetMapArgument() const;
    // XP2 declaration 0x226cc90
    void SetMapArgument(int32 mapArgument);
    GameCore::Optional<int> GetSmall() const;
    // XP2 declaration 0x226cca0
    void SetSmall(const GameCore::Optional<int> & small_);
    GameCore::Optional<int> GetStandard() const;
    // XP2 declaration 0x226ccb0
    void SetStandard(const GameCore::Optional<int> & standard);
    GameCore::Optional<int> GetTiny() const;
    // XP2 declaration 0x226ccc0
    void SetTiny(const GameCore::Optional<int> & tiny);
    // XP2 declaration 0x231def0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_SeaLuxury; }

namespace GameCore::Definition {

class Resource_SeaLuxuryCollectionBuilder {
public:
    // XP2 declaration 0x2215fa0
    static GameCore::Definition::Resource_SeaLuxury * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216230
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216240
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
inline void GameCore::Definition::Resource_SeaLuxury::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_SeaLuxury::SetDuel(int32 duel) {
    this->m_Duel = duel;
}
inline void GameCore::Definition::Resource_SeaLuxury::SetMapArgument(int32 mapArgument) {
    this->m_MapArgument = mapArgument;
}
inline void GameCore::Definition::Resource_SeaLuxury::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Resource_SeaLuxury::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Resource_SeaLuxury::SetHuge(const GameCore::Optional<int> & huge) {
    m_Huge = huge;
}
}
namespace GameCore::Definition {
inline void Resource_SeaLuxury::SetLarge(const GameCore::Optional<int> & large) {
    m_Large = large;
}
}
namespace GameCore::Definition {
inline void Resource_SeaLuxury::SetSmall(const GameCore::Optional<int> & small_) {
    m_Small = small_;
}
}
namespace GameCore::Definition {
inline void Resource_SeaLuxury::SetStandard(const GameCore::Optional<int> & standard) {
    m_Standard = standard;
}
}
namespace GameCore::Definition {
inline void Resource_SeaLuxury::SetTiny(const GameCore::Optional<int> & tiny) {
    m_Tiny = tiny;
}
}

namespace GameCore::Definition {
inline const char * Resource_SeaLuxuryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_SeaLuxuries";
}
}
namespace GameCore::Definition {
inline const char * Resource_SeaLuxuryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duel, Huge, Large, MapArgument, Small, Standard, Tiny FROM Resource_SeaLuxuries ORDER "
           "BY rowid";
}
}
