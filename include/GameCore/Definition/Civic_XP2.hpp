#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Utilities/MakeHash.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class Civic_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivicTypeHash{};
    std::string m_CivicType{};
    bool m_HiddenUntilPrereqComplete{};
    bool m_RandomPrereqs{};

    void SetCollectionIndex(std::uint32_t index);

    void SetCivicType(const char* value);
    Civic_XP2();
    void SetIsHiddenUntilPrereqComplete(bool value);
    void SetIsRandomPrereqs(bool value);

    [[nodiscard]] bool IsHiddenUntilPrereqComplete() const;
    [[nodiscard]] bool IsRandomPrereqs() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetDatabaseRowId(std::int32_t value);

    ~Civic_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
