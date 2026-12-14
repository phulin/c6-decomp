#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedSea : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_SeaCivilizations{};

    // Linux XP2 RVA 0x2df29a0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2df2ff0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetSeaCivilizations() const { return m_SeaCivilizations; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedSeaTypeHash{};

    // Linux XP2 RVA 0x2df2f70
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ecb70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedSeaTypeHash; }

public:
    // XP2 declaration 0x22042d0
    void SetName(const char * name);
    // XP2 declaration 0x22042f0
    void SetNamedSeaType(const char * namedSeaType);
    // XP2 declaration 0x2240970
    static void Construct();
    // XP2 declaration 0x22409e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e590
    // XP2 declaration 0x227e5d0
    void Destruct();
    // XP2 declaration 0x229a470
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a490
    void SetSeaCivilizations(GameCore::Definition::CivilizationReferenceCollection && seaCivilizations);
    // XP2 declaration 0x22ec640
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d280
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d2b0
    const char * GetTypeName() const;
};
}
