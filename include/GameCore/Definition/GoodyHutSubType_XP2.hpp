#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GoodyHutSubType_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_SubTypeGoodyHutHash{};
    std::string m_SubTypeGoodyHut{};
    bool m_CityState{};
    bool m_StrategicResources{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsCityState(bool cityState);
    void SetIsStrategicResources(bool strategicResources);

    [[nodiscard]] bool IsCityState() const;
    [[nodiscard]] bool IsStrategicResources() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    GoodyHutSubType_XP2();
    ~GoodyHutSubType_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
