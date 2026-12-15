#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GoodyHut : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GoodyHutTypeHash{};
    std::int32_t m_Weight{};
    std::string m_GoodyHutType{};
    std::string m_ImprovementType{};
    bool m_ShowMoment{};
    const Improvement* m_ImprovementReference{};
    DefinitionReferenceCollection<GoodyHutSubType> m_SubTypeGoodyHutCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsShowMoment(bool showMoment);
    void SetWeight(std::int32_t weight);
    void SetImprovementReference(const Improvement* improvementReference);
    void SetSubTypeGoodyHutCollection(GoodyHutSubTypeReferenceCollection&& subTypeGoodyHutCollection);

    [[nodiscard]] const Improvement* GetImprovementReference() const;
    [[nodiscard]] const DefinitionReferenceCollection<GoodyHutSubType>& GetSubTypeGoodyHutCollection() const;
    [[nodiscard]] bool IsShowMoment() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::int32_t GetWeight() const;

    void SetGoodyHutType(const char * goodyHutType);
    void SetImprovementType(const char * improvementType);
    GoodyHut();
    ~GoodyHut() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
