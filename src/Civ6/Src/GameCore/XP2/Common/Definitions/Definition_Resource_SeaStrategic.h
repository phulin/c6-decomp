#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Resource_SeaStrategic final : public GameCore::Definition::IProperties {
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
    // XP2 declaration 0x226ccd0
    Resource_SeaStrategic() = default;
    // XP2 declaration 0x227fec0
    virtual ~Resource_SeaStrategic() = default;
    Resource_SeaStrategic(const GameCore::Definition::Resource_SeaStrategic &);
    Resource_SeaStrategic(GameCore::Definition::Resource_SeaStrategic &&);
    GameCore::Definition::Resource_SeaStrategic & operator=(const GameCore::Definition::Resource_SeaStrategic &);
    GameCore::Definition::Resource_SeaStrategic & operator=(GameCore::Definition::Resource_SeaStrategic &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226cd20
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fedf0
    void SetCollectionIndex(uint32 index);
    int32 GetDuel() const;
    // XP2 declaration 0x226cd30
    void SetDuel(int32 duel);
    GameCore::Optional<int> GetHuge() const;
    // XP2 declaration 0x226cd40
    void SetHuge(const GameCore::Optional<int> & huge);
    GameCore::Optional<int> GetLarge() const;
    // XP2 declaration 0x226cd50
    void SetLarge(const GameCore::Optional<int> & large);
    int32 GetMapArgument() const;
    // XP2 declaration 0x226cd60
    void SetMapArgument(int32 mapArgument);
    GameCore::Optional<int> GetSmall() const;
    // XP2 declaration 0x226cd70
    void SetSmall(const GameCore::Optional<int> & small_);
    GameCore::Optional<int> GetStandard() const;
    // XP2 declaration 0x226cd80
    void SetStandard(const GameCore::Optional<int> & standard);
    GameCore::Optional<int> GetTiny() const;
    // XP2 declaration 0x226cd90
    void SetTiny(const GameCore::Optional<int> & tiny);
    // XP2 declaration 0x231df20
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_SeaStrategic; }

namespace GameCore::Definition {

class Resource_SeaStrategicCollectionBuilder {
public:
    // XP2 declaration 0x2216250
    static GameCore::Definition::Resource_SeaStrategic * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22164e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22164f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
inline void GameCore::Definition::Resource_SeaStrategic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_SeaStrategic::SetDuel(int32 duel) {
    this->m_Duel = duel;
}
inline void GameCore::Definition::Resource_SeaStrategic::SetMapArgument(int32 mapArgument) {
    this->m_MapArgument = mapArgument;
}
inline void GameCore::Definition::Resource_SeaStrategic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Resource_SeaStrategic::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Resource_SeaStrategic::SetHuge(const GameCore::Optional<int> & huge) {
    m_Huge = huge;
}
}
namespace GameCore::Definition {
inline void Resource_SeaStrategic::SetLarge(const GameCore::Optional<int> & large) {
    m_Large = large;
}
}
namespace GameCore::Definition {
inline void Resource_SeaStrategic::SetSmall(const GameCore::Optional<int> & small_) {
    m_Small = small_;
}
}
namespace GameCore::Definition {
inline void Resource_SeaStrategic::SetStandard(const GameCore::Optional<int> & standard) {
    m_Standard = standard;
}
}
namespace GameCore::Definition {
inline void Resource_SeaStrategic::SetTiny(const GameCore::Optional<int> & tiny) {
    m_Tiny = tiny;
}
}

namespace GameCore::Definition {
inline const char * Resource_SeaStrategicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_SeaStrategics";
}
}
namespace GameCore::Definition {
inline const char * Resource_SeaStrategicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duel, Huge, Large, MapArgument, Small, Standard, Tiny FROM Resource_SeaStrategics "
           "ORDER BY rowid";
}
}
