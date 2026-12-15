#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Utilities/MakeHash.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class Technology_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TechnologyTypeHash{};
    std::string m_TechnologyType{};
    bool m_HiddenUntilPrereqComplete{};
    bool m_RandomPrereqs{};

    void SetCollectionIndex(std::uint32_t index);

    void SetTechnologyType(const char* value);
    Technology_XP2();
    void SetIsHiddenUntilPrereqComplete(bool value);
    void SetIsRandomPrereqs(bool value);

    [[nodiscard]] bool IsHiddenUntilPrereqComplete() const;
    [[nodiscard]] bool IsRandomPrereqs() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetDatabaseRowId(std::int32_t value);

    ~Technology_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
