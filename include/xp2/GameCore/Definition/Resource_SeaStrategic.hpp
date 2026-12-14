#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Resource_SeaStrategic : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226ccd0
    Resource_SeaStrategic();
    // XP2 declaration 0x226cd20
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226cd30
    void SetDuel(int32_t duel);
    // XP2 declaration 0x226cd40
    // DWARF: void SetHuge(const GameCore::Optional<int> & huge);
    void SetHuge(const xp2::Type<"GameCore::Optional<int>"> & huge);
    // XP2 declaration 0x226cd50
    // DWARF: void SetLarge(const GameCore::Optional<int> & large);
    void SetLarge(const xp2::Type<"GameCore::Optional<int>"> & large);
    // XP2 declaration 0x226cd60
    void SetMapArgument(int32_t mapArgument);
    // XP2 declaration 0x226cd70
    // DWARF: void SetSmall(const GameCore::Optional<int> & small_);
    void SetSmall(const xp2::Type<"GameCore::Optional<int>"> & small_);
    // XP2 declaration 0x226cd80
    // DWARF: void SetStandard(const GameCore::Optional<int> & standard);
    void SetStandard(const xp2::Type<"GameCore::Optional<int>"> & standard);
    // XP2 declaration 0x226cd90
    // DWARF: void SetTiny(const GameCore::Optional<int> & tiny);
    void SetTiny(const xp2::Type<"GameCore::Optional<int>"> & tiny);
    // XP2 declaration 0x227fec0
    virtual ~Resource_SeaStrategic();
    // XP2 declaration 0x22fedf0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231df20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_Duel;  // 0x18
    int32_t m_MapArgument;  // 0x1c
    xp2::Type<"GameCore::Optional<int>"> m_Huge;  // 0x20
    xp2::Type<"GameCore::Optional<int>"> m_Large;  // 0x28
    xp2::Type<"GameCore::Optional<int>"> m_Small;  // 0x30
    xp2::Type<"GameCore::Optional<int>"> m_Standard;  // 0x38
    xp2::Type<"GameCore::Optional<int>"> m_Tiny;  // 0x40
};

} // namespace xp2::GameCore::Definition
