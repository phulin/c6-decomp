#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class CoastalLowland : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CoastalLowlandTypeHash{};
    std::uint32_t m_FloodedEventHash{};
    std::uint32_t m_SubmergedEventHash{};
    std::string m_CoastalLowlandType{};
    std::string m_Description{};
    std::string m_FloodedEvent{};
    std::string m_Name{};
    std::string m_SubmergedEvent{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] const char* GetName() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetFloodedEventHash() const;
    [[nodiscard]] std::uint32_t GetSubmergedEventHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetCoastalLowlandType(const char * coastalLowlandType);
    void SetDescription(const char * description);
    void SetFloodedEvent(const char * floodedEvent);
    void SetName(const char * name);
    void SetSubmergedEvent(const char * submergedEvent);
    CoastalLowland();
    ~CoastalLowland() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
