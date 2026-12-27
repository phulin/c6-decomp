#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
