#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class CoastalLowland : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x222a910
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b8e40
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::string m_Name{};

    // Linux XP2 RVA 0x295e9f0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CoastalLowlandTypeHash{};
    std::uint32_t m_FloodedEventHash{};
    std::uint32_t m_SubmergedEventHash{};

    // Linux XP2 RVA 0x295e880
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2974470
    [[nodiscard]] std::uint32_t GetFloodedEventHash() const { return m_FloodedEventHash; }
    // Linux XP2 RVA 0x2974480
    [[nodiscard]] std::uint32_t GetSubmergedEventHash() const { return m_SubmergedEventHash; }
    // Linux XP2 RVA 0x22b9370
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CoastalLowlandTypeHash; }

    // XP2 declaration 0x21f0270
    void SetCoastalLowlandType(const char * coastalLowlandType);
    // XP2 declaration 0x21f02b0
    void SetDescription(const char * description);
    // XP2 declaration 0x21f02d0
    void SetFloodedEvent(const char * floodedEvent);
    // XP2 declaration 0x21f0310
    void SetName(const char * name);
    // XP2 declaration 0x21f0330
    void SetSubmergedEvent(const char * submergedEvent);
    // XP2 declaration 0x222a860
    static void Construct();
    // XP2 declaration 0x227a140
    // XP2 declaration 0x227a190
    void Destruct();
    // XP2 declaration 0x231b460
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b490
    const char * GetTypeName() const;
};
}
