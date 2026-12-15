#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DiplomaticStateAction : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_Cost{};
    std::int32_t m_DiplomaticActionType{};
    std::int32_t m_StateType{};
    std::int32_t m_Worth{};
    std::optional<std::string> m_TransitionToState{};
    bool m_AiAllowed{};
    bool m_TeamOnly{};
    const DiplomaticAction* m_DiplomaticActionReference{};
    const DiplomaticState* m_TransitionStateReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] bool IsAiAllowed() const;
    void SetIsAiAllowed(bool aiAllowed);
    [[nodiscard]] std::int32_t GetCost() const;
    void SetCost(std::int32_t cost);
    void SetDiplomaticActionType(std::int32_t diplomaticActionType);
    void SetStateType(std::int32_t stateType);
    void SetIsTeamOnly(bool teamOnly);
    [[nodiscard]] std::int32_t GetWorth() const;
    void SetWorth(std::int32_t worth);
    void SetDiplomaticActionReference(const DiplomaticAction* diplomaticActionReference);
    [[nodiscard]] const DiplomaticState* GetTransitionStateReference() const;
    void SetTransitionStateReference(const DiplomaticState* transitionStateReference);

    [[nodiscard]] const DiplomaticAction* GetDiplomaticActionReference() const;
    [[nodiscard]] bool IsTeamOnly() const;

    void SetTransitionToState(const char * transitionToState);
    DiplomaticStateAction();
    ~DiplomaticStateAction() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
