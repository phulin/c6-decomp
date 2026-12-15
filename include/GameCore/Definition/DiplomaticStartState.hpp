#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class DiplomaticStartState : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] const DiplomaticState* GetDiplomaticStateReference() const;
    void SetDiplomaticStateReference(const DiplomaticState* diplomaticStateReference);
    [[nodiscard]] const CivilizationLevel* GetOpponentCivLevelReference() const;
    void SetOpponentCivLevelReference(const CivilizationLevel* opponentCivLevelReference);
    void SetPlayerCivLevelReference(const CivilizationLevel* playerCivLevelReference);

    void SetDiplomaticStateType(const char * diplomaticStateType);
    void SetOpponentCivLevel(const char * opponentCivLevel);
    void SetPlayerCivLevel(const char * playerCivLevel);
    DiplomaticStartState();
    virtual ~DiplomaticStartState();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const CivilizationLevel* player_civ_level_reference() const;
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_DiplomaticStateType;  // 0x18
    std::string m_OpponentCivLevel;  // 0x20
    std::string m_PlayerCivLevel;  // 0x28
    const DiplomaticState* m_DiplomaticStateReference;  // 0x30
    const CivilizationLevel* m_OpponentCivLevelReference;  // 0x38
    const CivilizationLevel* m_PlayerCivLevelReference;  // 0x40
};

} // namespace GameCore::Definition
