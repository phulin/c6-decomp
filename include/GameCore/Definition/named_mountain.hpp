#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedMountain : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_MountainCivilizations{};

    // Linux XP2 RVA 0x2df2c30
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetMountainCivilizations() const { return m_MountainCivilizations; }
    // Linux XP2 RVA 0x295dc80
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedMountainTypeHash{};

    // Linux XP2 RVA 0x295db10
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ea9e0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedMountainTypeHash; }

public:
    // XP2 declaration 0x2203be0
    void SetName(const char * name);
    // XP2 declaration 0x2203c00
    void SetNamedMountainType(const char * namedMountainType);
    // XP2 declaration 0x2240010
    static void Construct();
    // XP2 declaration 0x2240080
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e380
    // XP2 declaration 0x227e3c0
    void Destruct();
    // XP2 declaration 0x229a140
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a160
    void SetMountainCivilizations(GameCore::Definition::CivilizationReferenceCollection && mountainCivilizations);
    // XP2 declaration 0x22ea4b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d190
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d1c0
    const char * GetTypeName() const;
};
}
