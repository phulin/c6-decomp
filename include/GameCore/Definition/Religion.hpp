#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Religion : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ReligionTypeHash{};
    std::string m_Color{};
    std::string m_IconString{};
    std::string m_Name{};
    std::string m_ReligionType{};
    bool m_Pantheon{};
    bool m_RequiresCustomName{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsPantheon(bool pantheon);
    void SetIsRequiresCustomName(bool requiresCustomName);

    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const char* GetReligionType() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] bool IsRequiresCustomName() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetReligionTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetColor(const char * color);
    void SetIconString(const char * iconString);
    void SetName(const char * name);
    void SetReligionType(const char * religionType);
    Religion();
    ~Religion() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
