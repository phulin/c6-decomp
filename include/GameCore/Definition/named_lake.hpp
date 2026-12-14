#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedLake : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_LakeCivilizations{};

    // Linux XP2 RVA 0x2df2d70
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetLakeCivilizations() const { return m_LakeCivilizations; }
    // Linux XP2 RVA 0x2df2900
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedLakeTypeHash{};

    // Linux XP2 RVA 0x2df2cf0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22e9eb0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedLakeTypeHash; }

public:
    // XP2 declaration 0x2203990
    void SetName(const char * name);
    // XP2 declaration 0x22039b0
    void SetNamedLakeType(const char * namedLakeType);
    // XP2 declaration 0x223fcf0
    static void Construct();
    // XP2 declaration 0x223fd60
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e2d0
    // XP2 declaration 0x227e310
    void Destruct();
    // XP2 declaration 0x229a030
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a050
    void SetLakeCivilizations(GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations);
    // XP2 declaration 0x22e9980
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d140
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d170
    const char * GetTypeName() const;
};
}
