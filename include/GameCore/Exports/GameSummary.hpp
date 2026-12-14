#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IGameSummary1.hpp"

namespace GameCore::Exports {

class GameSummary : public GameCore::Interfaces::IGameSummary1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    GameSummary(GameCore::GameSummary::Instance * pkGameSummary);
    ~GameSummary();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c88f10
    GameCore::FixedPoint SumTurnDataForPlayer(GameCore::PlayerTypes player, unsigned int turn, GameCore::GameSummary::DataSetType dataSet) const override;
    // XP2 declaration 0x2c88f40
    GameCore::GameSummary::DataSetType GetDataSetCulture() const override;
    // XP2 declaration 0x2c88f60
    GameCore::GameSummary::DataSetType GetDataSetTotalGold() const override;
    // XP2 declaration 0x2c88f80
    GameCore::GameSummary::DataSetType GetDataSetTotalCitiesBuilt() const override;
    // XP2 declaration 0x2c88fa0
    GameCore::GameSummary::DataSetType GetDataSetTotalDistrictsBuilt() const override;
    // XP2 declaration 0x2c88fc0
    GameCore::GameSummary::DataSetType GetDataSetTotalWondersBuilt() const override;
    // XP2 declaration 0x2c88fe0
    GameCore::GameSummary::DataSetType GetDataSetTotalBuildingsBuilt() const override;
    // XP2 declaration 0x2c89000
    GameCore::GameSummary::DataSetType GetDataSetTotalCitiesCaptured() const override;
    // XP2 declaration 0x2c89020
    GameCore::GameSummary::DataSetType GetDataSetTotalCitiesLost() const override;
    // XP2 declaration 0x2c89040
    GameCore::GameSummary::DataSetType GetDataSetTotalCitiesDestroyed() const override;
    // XP2 declaration 0x2c89060
    GameCore::GameSummary::DataSetType GetDataSetTotalWarsDeclared() const override;
    // XP2 declaration 0x2c89080
    GameCore::GameSummary::DataSetType GetDataSetTotalWarsAgainstPlayer() const override;
    // XP2 declaration 0x2c890a0
    GameCore::GameSummary::DataSetType GetDataSetTotalWarsWon() const override;
    // XP2 declaration 0x2c890c0
    GameCore::GameSummary::DataSetType GetDataSetTotalCombats() const override;
    // XP2 declaration 0x2c890e0
    GameCore::GameSummary::DataSetType GetDataSetTotalUnitsDestroyed() const override;
    // XP2 declaration 0x2c89100
    GameCore::GameSummary::DataSetType GetDataSetTotalPlayerUnitsDestroyed() const override;
    // XP2 declaration 0x2c89120
    GameCore::GameSummary::DataSetType GetDataSetTotalReligionsFounded() const override;
    // XP2 declaration 0x2c89140
    GameCore::GameSummary::DataSetType GetDataSetTotalPantheonsFounded() const override;
    // XP2 declaration 0x2c89160
    GameCore::GameSummary::DataSetType GetDataSetGreatPeopleEarned() const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::GameSummary::Instance * m_pkGameSummary;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace GameCore::Exports
