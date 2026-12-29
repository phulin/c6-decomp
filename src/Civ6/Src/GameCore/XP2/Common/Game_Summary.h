#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::District { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::GameSummary { class Object; }
namespace GameCore::Governor { class Instance; }
namespace GameCore::Message { class Handle; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::GameSummary { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::GameSummary::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::GameSummary::Instance &);
}

namespace GameCore::GameSummary {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::GameSummary::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::GameSummary::Instance &);
protected:
    GameCore::Game::Instance * m_pkParent;
    GameCore::GameSummary::DataSetType m_CultureDataSet;
    GameCore::GameSummary::DataSetType m_TotalGoldDataSet;
    GameCore::GameSummary::DataSetType m_TotalCitiesBuiltDataSet;
    GameCore::GameSummary::DataSetType m_TotalDistrictsBuiltDataSet;
    GameCore::GameSummary::DataSetType m_TotalWondersBuiltDataSet;
    GameCore::GameSummary::DataSetType m_TotalBuildingsBuiltDataSet;
    GameCore::GameSummary::DataSetType m_TotalCitiesCapturedDataSet;
    GameCore::GameSummary::DataSetType m_TotalCitiesLostDataSet;
    GameCore::GameSummary::DataSetType m_TotalCitiesDestroyedDataSet;
    GameCore::GameSummary::DataSetType m_TotalWarsDeclaredDataSet;
    GameCore::GameSummary::DataSetType m_TotalWarsAgainstPlayerDataSet;
    GameCore::GameSummary::DataSetType m_TotalWarsWonDataSet;
    GameCore::GameSummary::DataSetType m_TotalCombatsDataSet;
    GameCore::GameSummary::DataSetType m_TotalUnitsDestroyedDataSet;
    GameCore::GameSummary::DataSetType m_TotalPlayerUnitsDestroyedDataSet;
    GameCore::GameSummary::DataSetType m_TotalReligionsFoundedDataSet;
    GameCore::GameSummary::DataSetType m_TotalPantheonsFoundedDataSet;
    GameCore::GameSummary::DataSetType m_GreatPeopleEarnedDataSet;
    GameCore::GameSummary::DataSetType m_ScorePerTurnDataSet;
    GameCore::GameSummary::DataSetType m_SciencePerTurnDataSet;
    GameCore::GameSummary::DataSetType m_FaithPerTurnDataSet;
    GameCore::GameSummary::DataSetType m_EraScorePerTurnDataSet;
    GameCore::GameSummary::DataSetType m_TotalGovernorsDataSet;
    GameCore::GameSummary::DataSetType m_TotalGovernorTitlesDataSet;
    std::vector<GameCore::Message::Handle, std::allocator<GameCore::Message::Handle> > m_SignalHandles;
    bool m_bTransferredData;
    GameCore::GameSummary::Repository m_Repository;
    GameCore::Shared::GameSummaryRepository m_OldRepository;
public:
    // XP2 declaration 0x2a21ee0
    Instance(GameCore::Game::Instance * pkParent);
    // XP2 declaration 0x2a25e90
    // XP2 declaration 0x2a25ed0
    virtual ~Instance();
    Instance(const GameCore::GameSummary::Instance &);
    Instance(GameCore::GameSummary::Instance &&);
    GameCore::GameSummary::Instance & operator=(const GameCore::GameSummary::Instance &);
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
    void ResolveObjectName(const GameCore::GameSummary::Object & object, std::string & name);
    // XP2 declaration 0x2a22b70
    void TransferDataToHallofFame();
    // XP2 declaration 0x2645830
    GameCore::GameSummary::Repository & EditRepository();
    // XP2 declaration 0x2cc3220
    GameCore::GameSummary::Repository & GetRepository();
    const GameCore::GameSummary::Repository & GetRepository() const;
    GameCore::Shared::GameSummaryRepository & EditOldRepository();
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
};

inline GameCore::GameSummary::Repository & Instance::EditRepository() {
    return m_Repository;
}
}

namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetCulture() const {
    return m_CultureDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalGold() const {
    return m_TotalGoldDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesBuilt() const {
    return m_TotalCitiesBuiltDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalDistrictsBuilt() const {
    return m_TotalDistrictsBuiltDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWondersBuilt() const {
    return m_TotalWondersBuiltDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalBuildingsBuilt() const {
    return m_TotalBuildingsBuiltDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesCaptured() const {
    return m_TotalCitiesCapturedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesLost() const {
    return m_TotalCitiesLostDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesDestroyed() const {
    return m_TotalCitiesDestroyedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWarsDeclared() const {
    return m_TotalWarsDeclaredDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWarsAgainstPlayer() const {
    return m_TotalWarsAgainstPlayerDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWarsWon() const {
    return m_TotalWarsWonDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCombats() const {
    return m_TotalCombatsDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalUnitsDestroyed() const {
    return m_TotalUnitsDestroyedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalPlayerUnitsDestroyed() const {
    return m_TotalPlayerUnitsDestroyedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalReligionsFounded() const {
    return m_TotalReligionsFoundedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalPantheonsFounded() const {
    return m_TotalPantheonsFoundedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetGreatPeopleEarned() const {
    return m_GreatPeopleEarnedDataSet;
}
}
namespace GameCore::GameSummary {
inline const GameCore::Shared::GameSummaryRepository & Instance::GetOldRepository() const {
    return m_OldRepository;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::Repository & Instance::GetRepository() {
    return m_Repository;
}
}
namespace GameCore::GameSummary {
inline Instance::~Instance() = default;
}
