#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class CivicPrereq : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_Civic{};
    std::string m_PrereqCivic{};
    const Civic* m_CivicReference{};
    const Civic* m_PrereqCivicReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetCollectionIndex(std::uint32_t index);
    void SetCivicReference(const Civic* civicReference);
    void SetPrereqCivicReference(const Civic* prereqCivicReference);

    void SetCivic(const char* value);
    void SetPrereqCivic(const char* value);
    CivicPrereq();

    [[nodiscard]] const Civic* GetPrereqCivicReference() const;

    void SetDatabaseRowId(std::int32_t value);

    ~CivicPrereq() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
