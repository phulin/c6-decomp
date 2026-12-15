#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class ResolutionEffect : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_ResolutionEffectId{};
    std::int32_t m_WhichEffect{};
    std::string m_ModifierId{};
    std::string m_ResolutionType{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetResolutionEffectId(std::int32_t resolutionEffectId);
    void SetWhichEffect(std::int32_t whichEffect);

    [[nodiscard]] const char* GetModifierId() const;

    [[nodiscard]] std::int32_t GetWhichEffect() const;

    void SetModifierId(const char * modifierId);
    void SetResolutionType(const char * resolutionType);
    ResolutionEffect();
    ~ResolutionEffect() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
