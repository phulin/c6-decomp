#pragma once

#if 0 // XP2 scaffold
// GameCore::GameSummary::Instance
namespace GameCore::GameSummary {
class Instance {
public:
    // XP2 declaration 0x2a21ee0
    Instance(GameCore::Game::Instance * pkParent);
    // XP2 declaration 0x2a25e90
    // XP2 declaration 0x2a25ed0
    virtual ~Instance();  // virtual slot 0
    // No separate body
    Instance(const GameCore::GameSummary::Instance &);
    // No separate body
    Instance(GameCore::GameSummary::Instance &&);
    // No separate body
    GameCore::GameSummary::Instance & operator=(const GameCore::GameSummary::Instance &);
    // No separate body
    GameCore::GameSummary::Instance & operator=(GameCore::GameSummary::Instance &&);
    // XP2 declaration 0x2a21f40
    void Initialize();
    // XP2 declaration 0x2a23a70
    void Uninitialize();
    // XP2 declaration 0x2a22ae0
    void InitializeExistingGame();
    // XP2 declaration 0x2a23e70
    GameCore::FixedPoint SumTurnDataForPlayer(GameCore::PlayerTypes player, uint turn, GameCore::GameSummary::DataSetType dataSet) const;
    // XP2 declaration 0x2c891f0
    GameCore::GameSummary::DataSetType GetDataSetCulture() const;
    // XP2 declaration 0x2c89200
    GameCore::GameSummary::DataSetType GetDataSetTotalGold() const;
    // XP2 declaration 0x2c89210
    GameCore::GameSummary::DataSetType GetDataSetTotalCitiesBuilt() const;
    // XP2 declaration 0x2c89220
    GameCore::GameSummary::DataSetType GetDataSetTotalDistrictsBuilt() const;
    // XP2 declaration 0x2c89230
    GameCore::GameSummary::DataSetType GetDataSetTotalWondersBuilt() const;
    // XP2 declaration 0x2c89240
    GameCore::GameSummary::DataSetType GetDataSetTotalBuildingsBuilt() const;
    // XP2 declaration 0x2c89250
    GameCore::GameSummary::DataSetType GetDataSetTotalCitiesCaptured() const;
    // XP2 declaration 0x2c89260
    GameCore::GameSummary::DataSetType GetDataSetTotalCitiesLost() const;
    // XP2 declaration 0x2c89270
    GameCore::GameSummary::DataSetType GetDataSetTotalCitiesDestroyed() const;
    // XP2 declaration 0x2c89280
    GameCore::GameSummary::DataSetType GetDataSetTotalWarsDeclared() const;
    // XP2 declaration 0x2c89290
    GameCore::GameSummary::DataSetType GetDataSetTotalWarsAgainstPlayer() const;
    // XP2 declaration 0x2c892a0
    GameCore::GameSummary::DataSetType GetDataSetTotalWarsWon() const;
    // XP2 declaration 0x2c892b0
    GameCore::GameSummary::DataSetType GetDataSetTotalCombats() const;
    // XP2 declaration 0x2c892c0
    GameCore::GameSummary::DataSetType GetDataSetTotalUnitsDestroyed() const;
    // XP2 declaration 0x2c892d0
    GameCore::GameSummary::DataSetType GetDataSetTotalPlayerUnitsDestroyed() const;
    // XP2 declaration 0x2c892e0
    GameCore::GameSummary::DataSetType GetDataSetTotalReligionsFounded() const;
    // XP2 declaration 0x2c892f0
    GameCore::GameSummary::DataSetType GetDataSetTotalPantheonsFounded() const;
    // XP2 declaration 0x2c89300
    GameCore::GameSummary::DataSetType GetDataSetGreatPeopleEarned() const;
    // XP2 declaration 0x2a23ae0
    int GetPlayerObjectId(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a23b90
    int GetCityObjectId(const GameCore::City::Instance & city);
    // XP2 declaration 0x2a23c70
    int GetReligionObjectId(const GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x2a23da0
    void ResolveObjectName(const GameCore::GameSummary::Object & object, std::__1::string & name);
    // XP2 declaration 0x2a22b70
    void TransferDataToHallofFame();
    // XP2 declaration 0x2645830
    GameCore::GameSummary::Repository & EditRepository();
    // XP2 declaration 0x2cc3220
    GameCore::GameSummary::Repository & GetRepository();
    // No separate body
    const GameCore::GameSummary::Repository & GetRepository() const;
    // No separate body
    GameCore::Shared::GameSummaryRepository & EditOldRepository();
    // No separate body
    GameCore::Shared::GameSummaryRepository & GetOldRepository();
    // XP2 declaration 0x2cc0300
    const GameCore::Shared::GameSummaryRepository & GetOldRepository() const;
protected:
    // XP2 declaration 0x2a22890
    void Listen(GameCore::Message::Handle handle);
    // XP2 declaration 0x2a1f6b0
    void InternalUpdateDataSetReferences(bool bFullCreate);
    // XP2 declaration 0x2a23e90
    void GatherPerTurnStatistics(uint turn);
    // XP2 declaration 0x2a23f30
    void GatherPerTurnPlayerStatistics(uint turn, const GameCore::Player::Instance & player);
    // XP2 declaration 0x2a240e0
    void OnCityBuilt(GameCore::City::Instance * city);
    // XP2 declaration 0x2a24160
    void OnBuildingConstructed(GameCore::City::Instance * city, GameCore::BuildingTypes constructedBuilding, int plotIndex, bool originalConstruction);
    // XP2 declaration 0x2a24240
    void OnDistrictConstructed(GameCore::District::Instance * district);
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
    // XP2 declaration 0x2a242c0
    void OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x2a24360
    void OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city);
    // XP2 declaration 0x2a243d0
    void OnCityRazed(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x2a24850
    void OnCityNameChanged(const GameCore::City::Instance & city);
    // XP2 declaration 0x2a24950
    void OnGovernorAppointed(const GameCore::Governor::Instance * governor);
    // XP2 declaration 0x2a249c0
    void OnGovernorPromoted(const GameCore::Governor::Instance * governor, GameCore::GovernorPromotionTypes ePromotion);
    GameCore::Game::Instance * m_pkParent;  // offset 0x8
    GameCore::GameSummary::DataSetType m_CultureDataSet;  // offset 0x10
    GameCore::GameSummary::DataSetType m_TotalGoldDataSet;  // offset 0x14
    GameCore::GameSummary::DataSetType m_TotalCitiesBuiltDataSet;  // offset 0x18
    GameCore::GameSummary::DataSetType m_TotalDistrictsBuiltDataSet;  // offset 0x1c
    GameCore::GameSummary::DataSetType m_TotalWondersBuiltDataSet;  // offset 0x20
    GameCore::GameSummary::DataSetType m_TotalBuildingsBuiltDataSet;  // offset 0x24
    GameCore::GameSummary::DataSetType m_TotalCitiesCapturedDataSet;  // offset 0x28
    GameCore::GameSummary::DataSetType m_TotalCitiesLostDataSet;  // offset 0x2c
    GameCore::GameSummary::DataSetType m_TotalCitiesDestroyedDataSet;  // offset 0x30
    GameCore::GameSummary::DataSetType m_TotalWarsDeclaredDataSet;  // offset 0x34
    GameCore::GameSummary::DataSetType m_TotalWarsAgainstPlayerDataSet;  // offset 0x38
    GameCore::GameSummary::DataSetType m_TotalWarsWonDataSet;  // offset 0x3c
    GameCore::GameSummary::DataSetType m_TotalCombatsDataSet;  // offset 0x40
    GameCore::GameSummary::DataSetType m_TotalUnitsDestroyedDataSet;  // offset 0x44
    GameCore::GameSummary::DataSetType m_TotalPlayerUnitsDestroyedDataSet;  // offset 0x48
    GameCore::GameSummary::DataSetType m_TotalReligionsFoundedDataSet;  // offset 0x4c
    GameCore::GameSummary::DataSetType m_TotalPantheonsFoundedDataSet;  // offset 0x50
    GameCore::GameSummary::DataSetType m_GreatPeopleEarnedDataSet;  // offset 0x54
    GameCore::GameSummary::DataSetType m_ScorePerTurnDataSet;  // offset 0x58
    GameCore::GameSummary::DataSetType m_SciencePerTurnDataSet;  // offset 0x5c
    GameCore::GameSummary::DataSetType m_FaithPerTurnDataSet;  // offset 0x60
    GameCore::GameSummary::DataSetType m_EraScorePerTurnDataSet;  // offset 0x64
    GameCore::GameSummary::DataSetType m_TotalGovernorsDataSet;  // offset 0x68
    GameCore::GameSummary::DataSetType m_TotalGovernorTitlesDataSet;  // offset 0x6c
    std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> > m_SignalHandles;  // offset 0x70
    bool m_bTransferredData;  // offset 0x88
    GameCore::GameSummary::Repository m_Repository;  // offset 0x90
    GameCore::Shared::GameSummaryRepository m_OldRepository;  // offset 0x178
};
}
#endif // XP2 scaffold
