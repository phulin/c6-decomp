#pragma once

#include "Serialization/GameSummaryStream.hpp"

#include "GameCore/Message/Handle.hpp"
#include "GameCore/GameSummary/Repository.hpp"
#include "GameCore/Shared/GameSummaryRepository.hpp"
#include "XP2/Types.hpp"

#include <string>
#include <vector>

namespace GameCore::GameSummary {

class Instance {
public:
    GameCore::GameSummary::Repository & EditRepository();
protected:
    void InternalUpdateDataSetReferences(bool bFullCreate);
public:
    Instance(GameCore::Game::Instance * pkParent);
    void Initialize();
protected:
    // XP2 declaration 0x2a22890
    void Listen(GameCore::Message::Handle handle);
public:
    // XP2 declaration 0x2a22ae0
    void InitializeExistingGame();
    // XP2 declaration 0x2a22b70
    void TransferDataToHallofFame();
    void Uninitialize();
    // XP2 declaration 0x2a23ae0
    int GetPlayerObjectId(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a23b90
    int GetCityObjectId(const GameCore::City::Instance & city);
    // XP2 declaration 0x2a23c70
    int GetReligionObjectId(const GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x2a23da0
    // DWARF: void ResolveObjectName(const GameCore::GameSummary::Object & object, std::__1::string & name);
    void ResolveObjectName(const GameCore::GameSummary::Object & object, std::string & name);
    GameCore::FixedPoint SumTurnDataForPlayer(GameCore::PlayerTypes player, unsigned int turn, GameCore::GameSummary::DataSetType dataSet) const;
protected:
    // XP2 declaration 0x2a23e90
    void GatherPerTurnStatistics(unsigned int turn);
    // XP2 declaration 0x2a23f30
    void GatherPerTurnPlayerStatistics(unsigned int turn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x2a240e0
    void OnCityBuilt(GameCore::City::Instance * city);
    // XP2 declaration 0x2a24160
    void OnBuildingConstructed(GameCore::City::Instance * city, GameCore::BuildingTypes constructedBuilding, int plotIndex, bool originalConstruction);
    // XP2 declaration 0x2a24240
    void OnDistrictConstructed(GameCore::District::Instance * district);
    // XP2 declaration 0x2a242c0
    void OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x2a24360
    void OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city);
    // XP2 declaration 0x2a243d0
    void OnCityRazed(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x2a24440
    void OnWarDeclared(GameCore::Player::Instance * attacker, GameCore::Player::Instance * defender, GameCore::WarTypes warType);
    // XP2 declaration 0x2a24510
    void OnCombatOccurred(const GameCore::Combat::Results & combatResult);
    // XP2 declaration 0x2a24720
    void OnReligionFounded(GameCore::PlayerTypes player, GameCore::ReligionTypes religionType);
    // XP2 declaration 0x2a24780
    void OnPantheonFounded(GameCore::PlayerTypes player, GameCore::BeliefTypes belief);
    // XP2 declaration 0x2a247e0
    void OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson, GameCore::GreatPersonIndividualTypes individualType);
    // XP2 declaration 0x2a24850
    void OnCityNameChanged(const GameCore::City::Instance & city);
    // XP2 declaration 0x2a24950
    void OnGovernorAppointed(const GameCore::Governor::Instance * governor);
    // XP2 declaration 0x2a249c0
    void OnGovernorPromoted(const GameCore::Governor::Instance * governor, GameCore::GovernorPromotionTypes ePromotion);
public:
    virtual ~Instance();
    GameCore::GameSummary::DataSetType GetDataSetCulture() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalGold() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalCitiesBuilt() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalDistrictsBuilt() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalWondersBuilt() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalBuildingsBuilt() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalCitiesCaptured() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalCitiesLost() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalCitiesDestroyed() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalWarsDeclared() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalWarsAgainstPlayer() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalWarsWon() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalCombats() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalUnitsDestroyed() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalPlayerUnitsDestroyed() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalReligionsFounded() const;
    GameCore::GameSummary::DataSetType GetDataSetTotalPantheonsFounded() const;
    GameCore::GameSummary::DataSetType GetDataSetGreatPeopleEarned() const;
    const GameCore::Shared::GameSummaryRepository & GetOldRepository() const;
    GameCore::GameSummary::Repository & GetRepository();
private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Instance&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Instance&);
    GameCore::Game::Instance * m_pkParent;  // 0x8
    GameCore::GameSummary::DataSetType m_CultureDataSet;  // 0x10
    GameCore::GameSummary::DataSetType m_TotalGoldDataSet;  // 0x14
    GameCore::GameSummary::DataSetType m_TotalCitiesBuiltDataSet;  // 0x18
    GameCore::GameSummary::DataSetType m_TotalDistrictsBuiltDataSet;  // 0x1c
    GameCore::GameSummary::DataSetType m_TotalWondersBuiltDataSet;  // 0x20
    GameCore::GameSummary::DataSetType m_TotalBuildingsBuiltDataSet;  // 0x24
    GameCore::GameSummary::DataSetType m_TotalCitiesCapturedDataSet;  // 0x28
    GameCore::GameSummary::DataSetType m_TotalCitiesLostDataSet;  // 0x2c
    GameCore::GameSummary::DataSetType m_TotalCitiesDestroyedDataSet;  // 0x30
    GameCore::GameSummary::DataSetType m_TotalWarsDeclaredDataSet;  // 0x34
    GameCore::GameSummary::DataSetType m_TotalWarsAgainstPlayerDataSet;  // 0x38
    GameCore::GameSummary::DataSetType m_TotalWarsWonDataSet;  // 0x3c
    GameCore::GameSummary::DataSetType m_TotalCombatsDataSet;  // 0x40
    GameCore::GameSummary::DataSetType m_TotalUnitsDestroyedDataSet;  // 0x44
    GameCore::GameSummary::DataSetType m_TotalPlayerUnitsDestroyedDataSet;  // 0x48
    GameCore::GameSummary::DataSetType m_TotalReligionsFoundedDataSet;  // 0x4c
    GameCore::GameSummary::DataSetType m_TotalPantheonsFoundedDataSet;  // 0x50
    GameCore::GameSummary::DataSetType m_GreatPeopleEarnedDataSet;  // 0x54
    GameCore::GameSummary::DataSetType m_ScorePerTurnDataSet;  // 0x58
    GameCore::GameSummary::DataSetType m_SciencePerTurnDataSet;  // 0x5c
    GameCore::GameSummary::DataSetType m_FaithPerTurnDataSet;  // 0x60
    GameCore::GameSummary::DataSetType m_EraScorePerTurnDataSet;  // 0x64
    GameCore::GameSummary::DataSetType m_TotalGovernorsDataSet;  // 0x68
    GameCore::GameSummary::DataSetType m_TotalGovernorTitlesDataSet;  // 0x6c
    std::vector<GameCore::Message::Handle> m_SignalHandles;  // 0x70
    bool m_bTransferredData;  // 0x88
    GameCore::GameSummary::Repository m_Repository;  // 0x90
    GameCore::Shared::GameSummaryRepository m_OldRepository;  // 0x178
};

} // namespace GameCore::GameSummary
