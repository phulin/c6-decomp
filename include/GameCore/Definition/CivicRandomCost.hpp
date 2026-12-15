#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class CivicRandomCost : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_Cost{};
    std::string m_CivicType{};
    const Civic* m_CivicReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetCollectionIndex(std::uint32_t index);
    void SetCivicReference(const Civic* civicReference);

    void SetCivicType(const char* value);
    CivicRandomCost();

    [[nodiscard]] const Civic* GetCivicReference() const;

    [[nodiscard]] std::int32_t GetCost() const;
    void SetCost(std::int32_t value);
    void SetDatabaseRowId(std::int32_t value);

    ~CivicRandomCost() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
