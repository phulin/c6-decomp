#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.inl"
#include "GameCore/Player/ComponentID.inl"
#include "FAutoVariableCopy.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "String/BasicT.inl"
#include "GameCore/Utilities/WeightedVector.inl"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Civilization.inl"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Definition/NamedDesert.inl"
#include "GameCore/Definition/NamedDesertCivilization.inl"
#include "GameCore/Definition/NamedLake.inl"
#include "GameCore/Definition/NamedLakeCivilization.inl"
#include "GameCore/Definition/NamedMountain.inl"
#include "GameCore/Definition/NamedMountainCivilization.inl"
#include "GameCore/Definition/NamedOcean.inl"
#include "GameCore/Definition/NamedOceanCivilization.inl"
#include "GameCore/Definition/NamedSea.inl"
#include "GameCore/Definition/NamedSeaCivilization.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Reflection/CoastalLowLand1.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "Platform/Memory.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Territory/Instance.inl"
#include "GameCore/Types/Functions.inl"

// Linux XP2 RVA 0x2df0110
void GameCore::Map::Terrain::Manager::Uninitialize() {
}

namespace GameCore::Map::Terrain {

const int Manager_CurrentVersion = 6;

// Linux XP2 RVA 0x2defea0
Manager::Manager(GameCore::Map::IInstance * pkParent)
    : GameCore::Map::Component::IInstance(pkParent),
      m_syncArchive(*this, AutoVariableString("Terrain::Manager"),
                    AutoVariable::GetSyncManager()),
      m_kCoastalLowlandData(pkParent, m_syncArchive),
      m_aDeserts("m_aDeserts", m_syncArchive),
      m_aMountainRanges("m_aMountainRanges", m_syncArchive),
      m_aNamedLakes("m_aNamedLakes", m_syncArchive),
      m_aNamedOceans("m_aNamedOceans", m_syncArchive),
      m_aNamedSeas("m_aNamedSeas", m_syncArchive) {}

// Linux XP2 RVA 0x2df0190
bool Manager::Read(::Serialization::IStream & loadFrom, uint uiBlockSize) {
    bool bSuccess = true;
    int iVersion;
    loadFrom >> iVersion;
    Serialization::ReadVersioned(loadFrom, m_kCoastalLowlandData.EditList(), iVersion, 2,
                                  m_kCoastalLowlandData.EditList());
    Serialization::ReadVersioned(loadFrom, m_aDeserts, iVersion, 5, m_aDeserts);
    Serialization::ReadVersioned(loadFrom, m_aMountainRanges, iVersion, 5, m_aMountainRanges);
    Serialization::ReadVersioned(loadFrom, m_aNamedLakes, iVersion, 6, m_aNamedLakes);
    Serialization::ReadVersioned(loadFrom, m_aNamedOceans, iVersion, 6, m_aNamedOceans);
    Serialization::ReadVersioned(loadFrom, m_aNamedSeas, iVersion, 6, m_aNamedSeas);
    return bSuccess;
}

// Linux XP2 RVA 0x2df0340
void Manager::DiscoverTerritory(GameCore::Map::Territory::Instance * pkTerritory,
                                int iPlotIndex,
                                GameCore::CivilizationTypes eDiscoveringCiv) {
    const GameCore::Definition::Map * pMapSizeInfo =
        GameCore::Definitions::GetMapDefinitions().At(
            static_cast<unsigned int>(GetParent().GetMapSize()));
    if (!pMapSizeInfo) return;
    const GameCore::Definition::Map_XP2 * const pMapDefXP2 =
        GameCore::Definitions::GetMap_XP2Definitions().Find(pMapSizeInfo->GetMapSizeTypeHash());
    if (!pMapDefXP2) return;

    const GameCore::TerrainClassTypes eClass = pkTerritory->GetPrimaryTerrainClass();
    if (eClass == GameCore::Types::GetIndex(
                      GameCore::TerrainClassTypes::TERRAIN_CLASS_MOUNTAIN)) {
        const int iMinPlotCount = pMapDefXP2->GetMountainPlotCountToLabel();
        if (pkTerritory->GetPlotCount() < iMinPlotCount) return;
        GameCore::Map::Terrain::MountainRange kMountainRange;
        kMountainRange.m_eMountainRange = ChooseMountainName(eDiscoveringCiv);
        if (kMountainRange.m_eMountainRange == static_cast<GameCore::NamedMountainTypes>(-1))
            return;
        kMountainRange.m_uiDiscoveringCivHash =
            static_cast<uint>(eDiscoveringCiv);
        kMountainRange.m_iTerritory = pkTerritory->GetID();
        m_aMountainRanges.edit().push_back(kMountainRange);
        const GameCore::Definition::NamedMountain * pkMountain =
            GameCore::Definitions::GetNamedMountainDefinitions().Find(
                static_cast<uint>(kMountainRange.m_eMountainRange));
        if (pkMountain)
            pkTerritory->SetName(Localization::String(pkMountain->GetName()));
    } else if (eClass == GameCore::Types::GetIndex(
                             GameCore::TerrainClassTypes::TERRAIN_CLASS_DESERT)) {
        const int iMinPlotCount = pMapDefXP2->GetDesertPlotCountToLabel();
        if (pkTerritory->GetPlotCount() < iMinPlotCount) return;
        GameCore::Map::Terrain::Desert kDesert;
        kDesert.m_eDesert = ChooseDesertName(eDiscoveringCiv);
        if (kDesert.m_eDesert == static_cast<GameCore::NamedDesertTypes>(-1)) return;
        kDesert.m_uiDiscoveringCivHash = static_cast<uint>(eDiscoveringCiv);
        kDesert.m_iTerritory = pkTerritory->GetID();
        m_aDeserts.edit().push_back(kDesert);
        const GameCore::Definition::NamedDesert * pkDesert =
            GameCore::Definitions::GetNamedDesertDefinitions().Find(
                static_cast<uint>(kDesert.m_eDesert));
        if (pkDesert)
            pkTerritory->SetName(Localization::String(pkDesert->GetName()));
    } else if (eClass == GameCore::Types::GetIndex(
                             GameCore::TerrainClassTypes::TERRAIN_CLASS_WATER)) {
        if (pkTerritory->IsLake()) {
            const int iMinPlotCount = pMapDefXP2->GetLakePlotCountToLabel();
            if (pkTerritory->GetPlotCount() < iMinPlotCount) return;
            const GameCore::NamedLakeTypes eNamedLake = ChooseLakeName(eDiscoveringCiv);
            if (eNamedLake == static_cast<GameCore::NamedLakeTypes>(-1)) return;
            GameCore::Map::Terrain::NamedTerritory kNamedTerritory;
            kNamedTerritory.m_eNamedTerritory = static_cast<int>(eNamedLake);
            kNamedTerritory.m_uiDiscoveringCivHash =
                static_cast<uint>(eDiscoveringCiv);
            kNamedTerritory.m_iTerritory = pkTerritory->GetID();
            m_aNamedLakes.edit().push_back(kNamedTerritory);
            const GameCore::Definition::NamedLake * pkNamedLake =
                GameCore::Definitions::GetNamedLakeDefinitions().Find(
                    static_cast<uint>(eNamedLake));
            if (pkNamedLake)
                pkTerritory->SetName(Localization::String(pkNamedLake->GetName()));
        } else if (pkTerritory->IsSea()) {
            const int iMinPlotCount = pMapDefXP2->GetSeaPlotCountToLabel();
            if (pkTerritory->GetPlotCount() < iMinPlotCount) return;
            const GameCore::NamedSeaTypes eNamedSea = ChooseSeaName(eDiscoveringCiv);
            if (eNamedSea == static_cast<GameCore::NamedSeaTypes>(-1)) return;
            GameCore::Map::Terrain::NamedTerritory kNamedTerritory;
            kNamedTerritory.m_eNamedTerritory = static_cast<int>(eNamedSea);
            kNamedTerritory.m_uiDiscoveringCivHash =
                static_cast<uint>(eDiscoveringCiv);
            kNamedTerritory.m_iTerritory = pkTerritory->GetID();
            m_aNamedSeas.edit().push_back(kNamedTerritory);
            const GameCore::Definition::NamedSea * pkNamedSea =
                GameCore::Definitions::GetNamedSeaDefinitions().Find(
                    static_cast<uint>(eNamedSea));
            if (pkNamedSea)
                pkTerritory->SetName(Localization::String(pkNamedSea->GetName()));
        } else {
            const int iMinPlotCount = pMapDefXP2->GetOceanPlotCountToLabel();
            if (pkTerritory->GetPlotCount() < iMinPlotCount) return;
            const GameCore::NamedOceanTypes eNamedOcean = ChooseOceanName(eDiscoveringCiv);
            if (eNamedOcean == static_cast<GameCore::NamedOceanTypes>(-1)) return;
            GameCore::Map::Terrain::NamedTerritory kNamedTerritory;
            kNamedTerritory.m_eNamedTerritory = static_cast<int>(eNamedOcean);
            kNamedTerritory.m_uiDiscoveringCivHash =
                static_cast<uint>(eDiscoveringCiv);
            kNamedTerritory.m_iTerritory = pkTerritory->GetID();
            m_aNamedOceans.edit().push_back(kNamedTerritory);
            const GameCore::Definition::NamedOcean * pkNamedOcean =
                GameCore::Definitions::GetNamedOceanDefinitions().Find(
                    static_cast<uint>(eNamedOcean));
            if (pkNamedOcean)
                pkTerritory->SetName(Localization::String(pkNamedOcean->GetName()));
        }
    }
}

// Linux XP2 RVA 0x21d5420
const GameCore::Map::Terrain::CoastalLowlandDataModel & Manager::GetCoastalLowlands() const {
    return m_kCoastalLowlandData;
}

// Linux XP2 RVA 0x285fb80
bool Manager::IsFlooded(int plot) const {
    return GetCoastalLowlands().IsFlooded(plot);
}

// Linux XP2 RVA 0x285fc60
GameCore::Map::Terrain::CoastalLowlandDataHandler & Manager::EditCoastalLowlands() {
    return m_kCoastalLowlandData;
}

// Linux XP2 RVA 0x2861e60
GameCore::CoastalLowlandTypes Manager::GetCoastalLowlandType(int plot) const {
    return GetCoastalLowlands().GetCoastalLowlandType(plot);
}

// Linux XP2 RVA 0x2861e80
bool Manager::IsSubmerged(int plot) const {
    return GetCoastalLowlands().IsSubmerged(plot);
}

// Linux XP2 RVA 0x2dedb50
GameCore::Map::Terrain::Manager * Manager::CreateComponent(GameCore::Map::IInstance * parent) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.cpp",
        280, 0x33, 0) Manager(parent);
}

// Linux XP2 RVA 0x2df0120
void Manager::Reset() {
    m_aDeserts.edit().clear();
    m_aMountainRanges.edit().clear();
    m_aNamedLakes.edit().clear();
    m_aNamedOceans.edit().clear();
    m_aNamedSeas.edit().clear();
}

} // namespace GameCore::Map::Terrain

#include "GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2deda20
const GameCore::Map::Terrain::Manager & Terrain::Manager::Get() {
    return *static_cast<const Terrain::Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2deda40
const GameCore::Map::Terrain::Manager & Terrain::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Terrain::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2deda60
const GameCore::Map::Terrain::Manager & Terrain::Manager::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Terrain::Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2deda80
GameCore::Map::Terrain::Manager & Terrain::Manager::Edit() {
    return *static_cast<Terrain::Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dedaa0
GameCore::Map::Terrain::Manager & Terrain::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Terrain::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dedac0
GameCore::Map::Terrain::Manager & Terrain::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Terrain::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2df0100
void Terrain::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
    Reset();
}

// Linux XP2 RVA 0x2dedae0
void Terrain::Manager::RegisterComponent(
    const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

} // namespace GameCore::Map

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df2770
const XP2::Map::Instance & Manager::GetParent() const {
    return *static_cast<const XP2::Map::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2974540
void Manager::FloodCoast(CoastalLowlandTypes eLowlandType, RandomEventTypes eEvent) {
    EditCoastalLowlands().FloodCoast(eLowlandType, eEvent);
}

// Linux XP2 RVA 0x2974560
void Manager::SubmergeCoast(CoastalLowlandTypes eLowlandType, RandomEventTypes eEvent) {
    EditCoastalLowlands().SubmergeCoast(eLowlandType, eEvent);
}

// Linux XP2 RVA 0x2bd7ac0
void Manager::ClearCoastalFlooding(const City::Instance * pkCity) {
    EditCoastalLowlands().ClearCoastalFlooding(pkCity);
}

// Linux XP2 RVA 0x2ccea80
void Manager::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    EditCoastalLowlands().ClearCoastalFlooding(kCityID);
}

// Linux XP2 RVA 0x2df1220
bool Manager::IsDesertInGame(NamedDesertTypes eDesert) const {
    auto current = m_aDeserts.get().begin();
    for (; current != m_aDeserts.get().end(); ++current)
        if (current->m_eDesert == eDesert) return true;
    return false;
}

// Linux XP2 RVA 0x2df1380
bool Manager::IsMountainInGame(NamedMountainTypes eMountain) const {
    auto current = m_aMountainRanges.get().begin();
    for (; current != m_aMountainRanges.get().end(); ++current)
        if (current->m_eMountainRange == eMountain) return true;
    return false;
}

// Linux XP2 RVA 0x2df1280
static bool IsNameUsable(
    const GameCore::Definition::DefinitionReferenceCollection<
        GameCore::Definition::Civilization> & kCivs,
    const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                               eastl::allocator> & wasEverAliveCivilizations,
    GameCore::CivilizationTypes eDiscoveringCiv) {
    for (const GameCore::Definition::Civilization * pkReferencedCivilization : kCivs) {
        const GameCore::Definition::Civilization * pkCivilization =
            GameCore::Definitions::GetCivilizationDefinitions().Find(
                pkReferencedCivilization->GetCivilizationType());
        if (pkCivilization &&
            pkCivilization->GetCivilizationTypeHash() !=
                static_cast<uint32>(eDiscoveringCiv)) {
            for (GameCore::Player::Instance * pkPlayer : wasEverAliveCivilizations) {
                if (static_cast<uint32>(pkPlayer->GetCivilizationType()) ==
                    pkCivilization->GetCivilizationTypeHash())
                    return false;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2df0820
GameCore::NamedMountainTypes Manager::ChooseMountainName(
    GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedMountainTypes eReturnValue;
    GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>
        aMountainCandidates;
    const GameCore::Definition::NamedMountainCollection & kMountains =
        GameCore::Definitions::GetNamedMountainDefinitions();
    const GameCore::Definition::NamedMountainCivilizationCollection & kMountainCivs =
        GameCore::Definitions::GetNamedMountainCivilizationDefinitions();
    for (auto * const & kRecord : kMountainCivs) {
        const GameCore::Definition::Civilization * civDefinition =
            GameCore::Definitions::GetCivilizationDefinitions().Find(
                kRecord->GetCivilizationType());
        if (civDefinition &&
            civDefinition->GetCivilizationTypeHash() ==
                static_cast<uint32>(eDiscoveringCiv)) {
            if (kRecord->GetNamedMountainReference()) {
                const GameCore::NamedMountainTypes eCandidate =
                    static_cast<GameCore::NamedMountainTypes>(
                        kRecord->GetNamedMountainReference()->GetCollectionIndex());
                if (!IsMountainInGame(eCandidate))
                    aMountainCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aMountainCandidates.size() == 0) {
        GameCore::Player::Manager & playerManager =
            GameCore::Context::Globals::GetGame()->GetPlayerManager();
        const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                                  eastl::allocator> & wasEverAliveCivilizations =
            playerManager.GetWasEverAliveMajors();
        for (auto * const & kRecord : kMountains) {
            const GameCore::NamedMountainTypes eCandidate =
                static_cast<GameCore::NamedMountainTypes>(
                    kRecord->GetCollectionIndex());
            if (!IsMountainInGame(eCandidate)) {
                const GameCore::Definition::DefinitionReferenceCollection<
                    GameCore::Definition::Civilization> & kCivs =
                    kRecord->GetMountainCivilizations();
                if (IsNameUsable(kCivs, wasEverAliveCivilizations, eDiscoveringCiv))
                    aMountainCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aMountainCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(),
            &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aMountainCandidates.ChooseAtRandom(
            &fcn, "Random Mountain Range");
    } else {
        eReturnValue = static_cast<GameCore::NamedMountainTypes>(-1);
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2df0a20
GameCore::NamedDesertTypes Manager::ChooseDesertName(
    GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedDesertTypes eReturnValue;
    GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>
        aDesertCandidates;
    const GameCore::Definition::NamedDesertCollection & kDeserts =
        GameCore::Definitions::GetNamedDesertDefinitions();
    const GameCore::Definition::NamedDesertCivilizationCollection & kDesertCivs =
        GameCore::Definitions::GetNamedDesertCivilizationDefinitions();
    for (auto * const & kRecord : kDesertCivs) {
        const GameCore::Definition::Civilization * civDefinition =
            GameCore::Definitions::GetCivilizationDefinitions().Find(
                kRecord->GetCivilizationType());
        if (civDefinition &&
            civDefinition->GetCivilizationTypeHash() ==
                static_cast<uint32>(eDiscoveringCiv)) {
            if (kRecord->GetNamedDesertReference()) {
                const GameCore::NamedDesertTypes eCandidate =
                    static_cast<GameCore::NamedDesertTypes>(
                        kRecord->GetNamedDesertReference()->GetCollectionIndex());
                if (!IsDesertInGame(eCandidate))
                    aDesertCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aDesertCandidates.size() == 0) {
        GameCore::Player::Manager & playerManager =
            GameCore::Context::Globals::GetGame()->GetPlayerManager();
        const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                                  eastl::allocator> & wasEverAliveCivilizations =
            playerManager.GetWasEverAliveMajors();
        for (auto * const & kRecord : kDeserts) {
            const GameCore::NamedDesertTypes eCandidate =
                static_cast<GameCore::NamedDesertTypes>(
                    kRecord->GetCollectionIndex());
            if (!IsDesertInGame(eCandidate)) {
                const GameCore::Definition::DefinitionReferenceCollection<
                    GameCore::Definition::Civilization> & kCivs =
                    kRecord->GetDesertCivilizations();
                if (IsNameUsable(kCivs, wasEverAliveCivilizations, eDiscoveringCiv))
                    aDesertCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aDesertCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(),
            &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aDesertCandidates.ChooseAtRandom(&fcn, "Random Desert");
    } else {
        eReturnValue = static_cast<GameCore::NamedDesertTypes>(-1);
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2df0c20
GameCore::NamedLakeTypes Manager::ChooseLakeName(
    GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedLakeTypes eReturnValue;
    GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>
        aLakeCandidates;
    const GameCore::Definition::NamedLakeCollection & kLakes =
        GameCore::Definitions::GetNamedLakeDefinitions();
    const GameCore::Definition::NamedLakeCivilizationCollection & kLakeCivs =
        GameCore::Definitions::GetNamedLakeCivilizationDefinitions();
    for (auto * const & kRecord : kLakeCivs) {
        const GameCore::Definition::Civilization * civDefinition =
            GameCore::Definitions::GetCivilizationDefinitions().Find(
                kRecord->GetCivilizationType());
        if (civDefinition &&
            civDefinition->GetCivilizationTypeHash() ==
                static_cast<uint32>(eDiscoveringCiv)) {
            if (kRecord->GetNamedLakeReference()) {
                const GameCore::NamedLakeTypes eCandidate =
                    static_cast<GameCore::NamedLakeTypes>(
                        kRecord->GetNamedLakeReference()->GetCollectionIndex());
                if (!IsLakeInGame(eCandidate)) aLakeCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aLakeCandidates.size() == 0) {
        GameCore::Player::Manager & playerManager =
            GameCore::Context::Globals::GetGame()->GetPlayerManager();
        const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                                  eastl::allocator> & wasEverAliveCivilizations =
            playerManager.GetWasEverAliveMajors();
        for (auto * const & kRecord : kLakes) {
            const GameCore::NamedLakeTypes eCandidate =
                static_cast<GameCore::NamedLakeTypes>(kRecord->GetCollectionIndex());
            if (!IsLakeInGame(eCandidate)) {
                const GameCore::Definition::DefinitionReferenceCollection<
                    GameCore::Definition::Civilization> & kCivs =
                    kRecord->GetLakeCivilizations();
                if (IsNameUsable(kCivs, wasEverAliveCivilizations, eDiscoveringCiv))
                    aLakeCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aLakeCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(),
            &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aLakeCandidates.ChooseAtRandom(&fcn, "Random Lake Range");
    } else {
        eReturnValue = static_cast<GameCore::NamedLakeTypes>(-1);
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2df1020
GameCore::NamedOceanTypes Manager::ChooseOceanName(
    GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedOceanTypes eReturnValue;
    GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>
        aOceanCandidates;
    const GameCore::Definition::NamedOceanCollection & kOceans =
        GameCore::Definitions::GetNamedOceanDefinitions();
    const GameCore::Definition::NamedOceanCivilizationCollection & kOceanCivs =
        GameCore::Definitions::GetNamedOceanCivilizationDefinitions();
    for (auto * const & kRecord : kOceanCivs) {
        const GameCore::Definition::Civilization * civDefinition =
            GameCore::Definitions::GetCivilizationDefinitions().Find(
                kRecord->GetCivilizationType());
        if (civDefinition &&
            civDefinition->GetCivilizationTypeHash() ==
                static_cast<uint32>(eDiscoveringCiv)) {
            if (kRecord->GetNamedOceanReference()) {
                const GameCore::NamedOceanTypes eCandidate =
                    static_cast<GameCore::NamedOceanTypes>(
                        kRecord->GetNamedOceanReference()->GetCollectionIndex());
                if (!IsOceanInGame(eCandidate)) aOceanCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aOceanCandidates.size() == 0) {
        GameCore::Player::Manager & playerManager =
            GameCore::Context::Globals::GetGame()->GetPlayerManager();
        const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                                  eastl::allocator> & wasEverAliveCivilizations =
            playerManager.GetWasEverAliveMajors();
        for (auto * const & kRecord : kOceans) {
            const GameCore::NamedOceanTypes eCandidate =
                static_cast<GameCore::NamedOceanTypes>(kRecord->GetCollectionIndex());
            if (!IsOceanInGame(eCandidate)) {
                const GameCore::Definition::DefinitionReferenceCollection<
                    GameCore::Definition::Civilization> & kCivs =
                    kRecord->GetOceanCivilizations();
                if (IsNameUsable(kCivs, wasEverAliveCivilizations, eDiscoveringCiv))
                    aOceanCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aOceanCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(),
            &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aOceanCandidates.ChooseAtRandom(&fcn, "Random Ocean");
    } else {
        eReturnValue = static_cast<GameCore::NamedOceanTypes>(-1);
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2df0e20
GameCore::NamedSeaTypes Manager::ChooseSeaName(
    GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedSeaTypes eReturnValue;
    GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>
        aSeaCandidates;
    const GameCore::Definition::NamedSeaCollection & kSeas =
        GameCore::Definitions::GetNamedSeaDefinitions();
    const GameCore::Definition::NamedSeaCivilizationCollection & kSeaCivs =
        GameCore::Definitions::GetNamedSeaCivilizationDefinitions();
    for (auto * const & kRecord : kSeaCivs) {
        const GameCore::Definition::Civilization * civDefinition =
            GameCore::Definitions::GetCivilizationDefinitions().Find(
                kRecord->GetCivilizationType());
        if (civDefinition &&
            civDefinition->GetCivilizationTypeHash() ==
                static_cast<uint32>(eDiscoveringCiv)) {
            if (kRecord->GetNamedSeaReference()) {
                const GameCore::NamedSeaTypes eCandidate =
                    static_cast<GameCore::NamedSeaTypes>(
                        kRecord->GetNamedSeaReference()->GetCollectionIndex());
                if (!IsSeaInGame(eCandidate)) aSeaCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aSeaCandidates.size() == 0) {
        GameCore::Player::Manager & playerManager =
            GameCore::Context::Globals::GetGame()->GetPlayerManager();
        const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                                  eastl::allocator> & wasEverAliveCivilizations =
            playerManager.GetWasEverAliveMajors();
        for (auto * const & kRecord : kSeas) {
            const GameCore::NamedSeaTypes eCandidate =
                static_cast<GameCore::NamedSeaTypes>(kRecord->GetCollectionIndex());
            if (!IsSeaInGame(eCandidate)) {
                const GameCore::Definition::DefinitionReferenceCollection<
                    GameCore::Definition::Civilization> & kCivs =
                    kRecord->GetSeaCivilizations();
                if (IsNameUsable(kCivs, wasEverAliveCivilizations, eDiscoveringCiv))
                    aSeaCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aSeaCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(),
            &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aSeaCandidates.ChooseAtRandom(&fcn, "Random Sea");
    } else {
        eReturnValue = static_cast<GameCore::NamedSeaTypes>(-1);
    }
    return eReturnValue;
}

static bool IsNamedTerritoryInList(
    const eastl::vector<NamedTerritory, eastl::allocator> & list, int type);

// Linux XP2 RVA 0x2df13e0
bool Manager::IsLakeInGame(NamedLakeTypes eLake) const {
    return IsNamedTerritoryInList(m_aNamedLakes.get(), static_cast<int>(eLake));
}

// Linux XP2 RVA 0x2df13f0
bool Manager::IsOceanInGame(NamedOceanTypes eOcean) const {
    return IsNamedTerritoryInList(m_aNamedOceans.get(), static_cast<int>(eOcean));
}

// Linux XP2 RVA 0x2df1400
bool Manager::IsSeaInGame(NamedSeaTypes eSea) const {
    return IsNamedTerritoryInList(m_aNamedSeas.get(), static_cast<int>(eSea));
}

// Linux XP2 RVA 0x2df1410
static bool IsNamedTerritoryInList(
    const eastl::vector<NamedTerritory, eastl::allocator> & list, int type) {
    const auto* current = list.begin();
    const auto* end = list.end();
    while (current != end) {
        if (current->m_eNamedTerritory == type) return true;
        ++current;
    }
    return false;
}

// Linux XP2 RVA 0x2df1450
bool Manager::FillCache(int plot, Reflection::CoastalLowLand1* out) const {
    if (!out) return false;
    const auto* lowland = GetCoastalLowlands().GetCoastalLowLand(plot);
    if (!lowland) return false;
    *out = *lowland;
    return true;
}

// Linux XP2 RVA 0x2df02b0
bool Manager::Write(Serialization::OStream& out) const {
    out << Manager_CurrentVersion;
    out << m_kCoastalLowlandData.GetList();
    out << m_aDeserts;
    out << m_aMountainRanges;
    out << m_aNamedLakes;
    out << m_aNamedOceans;
    out << m_aNamedSeas;
    return true;
}

} // namespace GameCore::Map::Terrain

namespace GameCore::Map::Terrain {

uint Manager::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Map::Terrain
