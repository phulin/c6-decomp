#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Yield; }
namespace GameCore::Game { struct HistoricalEvent; }
namespace GameCore::Game { struct PossibleEvent; }
namespace GameCore::Map::Feature { class IVolcano; }
namespace GameCore::Map { class IInstance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::XP2::Map { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetYieldDefinitions.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Game/PossibleEventList.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Component/IInstance.hpp"
#include "GameCore/Map/CreateComponentFunc.hpp"
#include "GameCore/Map/Feature/IManager.hpp"
#include "GameCore/Map/Feature/Ice.hpp"
#include "GameCore/Map/Feature/NamedVolcanoTypesVector.hpp"
#include "GameCore/Map/Feature/NaturalWonderVolcano.hpp"
#include "GameCore/Map/Feature/PlotIndexVector.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/SparsePlotData.hpp"
#include "GameCore/NamedVolcanoTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "GameCore/RealismSettingTypes.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Map::Feature {

class Manager : public GameCore::Map::Component::IInstance, public GameCore::Map::Feature::IManager {
    using VolcanoIdList = eastl::vector<int, eastl::allocator>;
    using VolcanoPlotToIndexMap = eastl::map<int, unsigned int, eastl::less<int>, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    FAutoArchiveClassContainer<GameCore::Map::Feature::Manager> m_syncArchive;
    FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager> m_aPlotExtraYields;
    FAutoVariable<eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager> m_aVolcanoes;
    FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager> m_aNaturalWonderVolcanoes;
    FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager> m_aVolcanoPlots;
    FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager> m_aIcePlots;
    const uint NW_VOLCANO_FLAG;
    GameCore::Map::Feature::Manager::VolcanoPlotToIndexMap m_mVolcanoes;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_VolcanoAdjacentTiles;
public:
    // XP2 declaration 0x2dd2a50
    static const GameCore::Map::Feature::Manager & Get();
    // XP2 declaration 0x2dd2a70
    static const GameCore::Map::Feature::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2a90
    static const GameCore::Map::Feature::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2dd2ab0
    static GameCore::Map::Feature::Manager & Edit();
    // XP2 declaration 0x2dd2ad0
    static GameCore::Map::Feature::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2af0
    static GameCore::Map::Feature::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2dd2b10
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2dd2b80
    static GameCore::Map::Feature::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2c00
    Manager(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2ea0
    virtual void Initialize(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2eb0
    virtual void Uninitialize();
    // XP2 declaration 0x2dd2ec0
    virtual void Reset();
    // XP2 declaration 0x2dd3610
    virtual void DoTurn();
    // XP2 declaration 0x2dd91a0
    const GameCore::XP2::Map::Instance & GetParent() const;
    GameCore::XP2::Map::Instance & EditParent();
    // XP2 declaration 0x2dd2fd0
    virtual bool Read(::Serialization::IStream & loadFrom, uint uiBlockSize);
    // XP2 declaration 0x2dd35a0
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2dd36f0
    void AddPlotYield(int iPlotIndex, GameCore::YieldTypes eYield, int iAmount);
    // XP2 declaration 0x2dd39b0
    int GetPlotYield(int iPlotIndex, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2dd39d0
    void RemovePlotYield(int iPlotIndex, GameCore::YieldTypes eYield, int iReductionAmount);
    // XP2 declaration 0x2dd3c90
    int ComputePlotYieldDrop(int iPlotIndex, GameCore::YieldTypes eYield, int iPercentChance);
    // XP2 declaration 0x2dd3d50
    int DropAllYields(int iPlotIndex, int iPercentChance);
    // XP2 declaration 0x2dd3dd0
    void AddVolcano(int iPlotIndex);
    // XP2 declaration 0x2dd3eb0
    void DiscoverVolcano(int iPlotIndex, GameCore::CivilizationTypes eDiscoveringCiv);
    // XP2 declaration 0x2dd4200
    void SetVolcanoActive(bool bMustBeNamed);
    // XP2 declaration 0x2dd45d0
    void SetVolcanoInactive(bool bMustBeNamed);
    // XP2 declaration 0x2dd4990
    int PopulatePossibleEvents(GameCore::RealismSettingTypes eRealism, GameCore::RandomEventTypes eEvent, float fOccurrences, GameCore::Game::PossibleEventList * pkEventList, GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList, int & iClimateIncreasedWeight);
    // XP2 declaration 0x2dd4bd0
    void TriggerEvent(GameCore::Game::PossibleEvent & kEvent, GameCore::Game::HistoricalEvent & kThisTurnEvent);
    // XP2 declaration 0x2dd4d20
    void EruptVolcano(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int & iTilesDamaged, int & iPopLost, int & iUnitsLost);
    // XP2 declaration 0x2dd5260
    void SpreadYields(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int & iFertilityAdded);
    // XP2 declaration 0x2dd54e0
    void SendNotification(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x2dd5dd0
    virtual bool IsVolcano(int iPlotIndex) const;
    // XP2 declaration 0x2dd9b50
    virtual uint GetNumVolcanoes() const;
    // XP2 declaration 0x2dd5e00
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2dd5e50
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int iPlotIndex) const;
    // XP2 declaration 0x2dd5f60
    virtual GameCore::Map::Feature::NamedVolcanoTypesVector GetVolcanosEffecting(int iPlotIndex) const;
    // XP2 declaration 0x2dd6060
    virtual Localization::String GetVolcanoName(int iPlotIndex) const;
    // XP2 declaration 0x2dd61b0
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;
    // XP2 declaration 0x2dd6300
    virtual GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const;
    // XP2 declaration 0x2dd5ea0
    virtual const GameCore::Map::Feature::IVolcano * GetVolcanoAt(int iPlotIndex) const;
    // XP2 declaration 0x2dd63a0
    virtual int GetPercentVolcanoesActive() const;
    // XP2 declaration 0x2dd6490
    virtual int GetNumActiveVolcanoes() const;
    // XP2 declaration 0x2dd6510
    virtual int GetTotalVolcanoes() const;
    // XP2 declaration 0x2dd6550
    virtual int GetNumNormalVolcanoes(bool bMustBeNamed) const;
    // XP2 declaration 0x2dd65d0
    virtual int GetNumEruptions() const;
    // XP2 declaration 0x2dd6680
    virtual bool CanSufferEruption(int iPlotIndex) const;
    // XP2 declaration 0x2dd6760
    virtual bool IsActive(int iPlotIndex) const;
    // XP2 declaration 0x2dd6790
    virtual bool IsErupting(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;
    // XP2 declaration 0x2dd67e0
    virtual bool IsAffectedByEruption(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;
    // XP2 declaration 0x2dd68f0
    void GetEruptionSusceptibleTiles(GameCore::PlayerTypes player, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & possibleLocations) const;
    // XP2 declaration 0x2dd69a0
    bool IsTileEruptionSusceptible(int iPlotIndex) const;
    // XP2 declaration 0x2dd6a70
    virtual GameCore::FixedPoint GetVolcanicPeriod(int plotIndex, int minSeverity) const;
    // XP2 declaration 0x2dd5d50
    const GameCore::Map::Feature::Volcano * GetVolcano(GameCore::NamedVolcanoTypes volcano) const;
    // XP2 declaration 0x2dd6dc0
    void AddNaturalWonderVolcano(const GameCore::Map::Feature::PlotIndexVector & aPlotIndices, GameCore::FeatureTypes eFeature);
    // XP2 declaration 0x2dd6ea0
    int PopulatePossibleEventsNaturalWonders(GameCore::RealismSettingTypes eRealism, GameCore::RandomEventTypes eEvent, float fOccurrences, GameCore::Game::PossibleEventList * pkEventList, GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList, GameCore::FeatureTypes eFeature, int & iClimateIncreasedWeight);
    // XP2 declaration 0x2dd70a0
    void TriggerNaturalWonderEvent(GameCore::Game::PossibleEvent & kEvent, GameCore::Game::HistoricalEvent & kThisTurnEvent);
    // XP2 declaration 0x2dd71a0
    void EruptVolcanoNaturalWonders(GameCore::FeatureTypes eFeature, GameCore::RandomEventTypes eEvent, int & iTilesDamaged, int & iPopLost, int & iUnitsLost);
    // XP2 declaration 0x2dd7620
    void SpreadNaturalWondersYields(GameCore::FeatureTypes eFeature, GameCore::RandomEventTypes eEvent, int & iFertilityAdded);
    // XP2 declaration 0x2dd78e0
    void SendNaturalWonderNotification(GameCore::FeatureTypes eFeature, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x2dd6cb0
    GameCore::Map::Feature::PlotIndexVector GetAffectedNaturalWonderPlots(GameCore::FeatureTypes eFeature);
    // XP2 declaration 0x2dd9b60
    virtual uint GetNumNaturalWonderVolcanoes() const;
    // XP2 declaration 0x2dd7f90
    const GameCore::Map::Feature::PlotIndexVector & GetNaturalWonderVolcanoLocation(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2dd8110
    int GetNumNaturalWondersEruptions() const;
    const GameCore::Map::Feature::NaturalWonderVolcano * GetNaturalWonderVolcanoAt(int) const;
    // XP2 declaration 0x2dd8170
    void AddIce(int iPlotIndex, GameCore::RandomEventTypes eIceLossEvent);
    // XP2 declaration 0x2dd81f0
    void MeltIce(GameCore::RandomEventTypes eIceLossEvent);
    // XP2 declaration 0x2dd82c0
    GameCore::RandomEventTypes GetIceLossEvent(int iPlotIndex) const;
    // XP2 declaration 0x2dd8310
    void OnFeatureChanged(int iPlotIndex, GameCore::FeatureTypes eNewFeature, GameCore::FeatureTypes eOldFeature);
    // XP2 declaration 0x2dd8400
    void OnFeatureChanged(const eastl::vector<int, eastl::allocator> & aPlots, GameCore::FeatureTypes eNewFeature, GameCore::FeatureTypes eOldFeature);
protected:
    // XP2 declaration 0x2dd32b0
    void RebuildVolcanoMap();
    // XP2 declaration 0x2dd3f30
    GameCore::NamedVolcanoTypes ChooseVolcanoName(GameCore::CivilizationTypes eDiscoveringCiv);
    // XP2 declaration 0x2dd6c30
    bool IsVolcanoInGame(GameCore::NamedVolcanoTypes eVolcano) const;
    // XP2 declaration 0x2dd5c30
    void MarkErupted(GameCore::NamedVolcanoTypes eVolcano, int iSeverity, int iTurn);
    // XP2 declaration 0x2dd8060
    void MarkEruptedNaturalWonder(GameCore::FeatureTypes eFeature, int iSeverity, int iTurn);
    // XP2 declaration 0x2dd3630
    void UpdateVolcanoes();
    // XP2 declaration 0x2dd5ce0
    void RemoveBonusResource(int iPlotIndex);
    // XP2 declaration 0x2dd6c90
    int GetDefaultEruptionDuration(GameCore::RandomEventSeverityTypes eSeverity);
    // XP2 declaration 0x2dd33f0
    void CalculateSusceptibleTiles();
};

} // namespace GameCore::Map::Feature
