#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Map_GreatPersonClass : public IProperties {
public:
    std::optional<std::int32_t> m_MaxWorldInstances{};
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x29d4170
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }
    // Linux XP2 RVA 0x29d4150
    [[nodiscard]] std::optional<std::int32_t> GetMaxWorldInstances() const { return m_MaxWorldInstances; }

public:
    // XP2 declaration 0x2202420
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2202440
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x223e990
    static void Construct();
    // XP2 declaration 0x223e9f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223ea00
    // DWARF: void SetMaxWorldInstances(const GameCore::Optional<int> & maxWorldInstances);
    void SetMaxWorldInstances(const ::xp2::Type<"GameCore::Optional<int>"> & maxWorldInstances);
    // XP2 declaration 0x227de90
    // XP2 declaration 0x227dec0
    void Destruct();
    // XP2 declaration 0x2299950
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299c70
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x2299cf0
    void SetMapSizeReference(const GameCore::Definition::Map * mapSizeReference);
    // XP2 declaration 0x22e4900
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ce10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
