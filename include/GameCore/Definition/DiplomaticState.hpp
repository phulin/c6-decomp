#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DiplomaticState : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_StateTypeHash{};
    std::int32_t m_DiplomaticYieldBonus{};
    std::int32_t m_RelationshipLevel{};
    std::string m_Name{};
    std::string m_StateType{};
    DiplomaticStateActionReferenceCollection m_TransitionActionCollection{};
    DiplomaticStateTransitionReferenceCollection m_TransitionsOut{};
    DefinitionReferenceCollection<DiplomaticStateAction> m_ValidActions{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::int32_t GetDiplomaticYieldBonus() const;
    void SetDiplomaticYieldBonus(std::int32_t diplomaticYieldBonus);
    void SetRelationshipLevel(std::int32_t relationshipLevel);
    [[nodiscard]] const DiplomaticStateActionReferenceCollection& GetTransitionActionCollection() const;
    void SetTransitionActionCollection(DiplomaticStateActionReferenceCollection&& transitionActionCollection);
    [[nodiscard]] const DiplomaticStateTransitionReferenceCollection& GetTransitionsOut() const;
    void SetTransitionsOut(DiplomaticStateTransitionReferenceCollection&& transitionsOut);
    void SetValidActions(DiplomaticStateActionReferenceCollection&& validActions);

    [[nodiscard]] const DefinitionReferenceCollection<DiplomaticStateAction>& GetValidActions() const;

    const char * GetStateType() const;
    void SetName(const char * name);
    void SetStateType(const char * stateType);
    DiplomaticState();
    ~DiplomaticState() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetName() const;
};
}
