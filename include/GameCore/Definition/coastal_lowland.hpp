#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class CoastalLowland : public IProperties {
public:
    std::string m_CoastalLowlandType{};
    std::string m_Description{};
    std::string m_FloodedEvent{};
    std::string m_SubmergedEvent{};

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

    void SetCoastalLowlandType(const char * coastalLowlandType);
    void SetDescription(const char * description);
    void SetFloodedEvent(const char * floodedEvent);
    void SetName(const char * name);
    void SetSubmergedEvent(const char * submergedEvent);
    // XP2 declaration 0x222a860
    static void Construct();
    // XP2 declaration 0x227a140
    // XP2 declaration 0x227a190
    void Destruct();
    // XP2 declaration 0x231b460
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
