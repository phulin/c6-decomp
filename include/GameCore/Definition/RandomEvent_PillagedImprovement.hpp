#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_PillagedImprovement : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_ImprovementType{};
    std::string m_RandomEventType{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] const char* GetImprovementType() const;

    void SetImprovementType(const char * improvementType);
    void SetRandomEventType(const char * randomEventType);
    RandomEvent_PillagedImprovement();
    ~RandomEvent_PillagedImprovement() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
