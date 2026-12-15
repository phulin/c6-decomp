#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitCapture : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_BecomesUnitType{};
    std::string m_CapturedUnitType{};
    const Unit* m_BecomeUnitReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetBecomeUnitReference(const Unit* becomeUnitReference);

    [[nodiscard]] const Unit* GetBecomeUnitReference() const;

    void SetBecomesUnitType(const char * becomesUnitType);
    void SetCapturedUnitType(const char * capturedUnitType);
    UnitCapture();
    ~UnitCapture() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
