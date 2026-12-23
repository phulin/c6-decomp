#include <EASTL/algorithm.h>
#include <EASTL/sort.h>
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Utilities/WeightedVector.inl"
#include "Types/Vector.inl"
#include "String/BasicT.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "GameCore/RelicSource.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Random.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/ArchaeologicalRecord.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

namespace GameCore { extern GreatWorkObjectTypes GREATWORKOBJECT_RELIC; }

namespace GameCore::Game {

uint Culture::ms_uiComponentIndex = ~0u;
uint Culture::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2977130
void Culture::ClearCivics() {
    m_vCivicNodes.edit().clear();
    m_vActiveCivics.edit().clear();
}

// Linux XP2 RVA 0x2977380
Culture * Culture::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Game_Culture.cpp",
        164, 51, 0) Culture();
}

// Linux XP2 RVA 0x2977680
Culture::Culture()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("Game::Culture"), AutoVariable::GetSyncManager()),
      m_vCivicNodes(AutoVariableString("m_vCivicNodes"), m_syncArchive),
      m_vActiveCivics(AutoVariableString("m_vActiveCivics"), m_syncArchive),
      m_kGreatWorks(AutoVariableString("m_kGreatWorks"), m_syncArchive),
      m_vEmptyPrereqList() {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_CULTURE).GetBits());
}

// Linux XP2 RVA 0x2977850
// Linux XP2 RVA 0x29778b0
Culture::~Culture() = default;

// Linux XP2 RVA 0x2977aa0
void Culture::InitializeNewGame() {
    BuildCivics();
}

// Linux XP2 RVA 0x2978330
const CivicNode * Culture::GetCivicNode(CivicTypes eCivic) const {
    if (eCivic == static_cast<CivicTypes>(-1)) return nullptr;
    if (static_cast<int>(eCivic) >= 0) {
        const auto & nodes = m_vCivicNodes.get();
        if (static_cast<int>(nodes.size()) > static_cast<int>(eCivic)) {
            const CivicNode * const pkCivicNode = &nodes.at(static_cast<uint>(eCivic));
            if (pkCivicNode->GetType() == eCivic) return pkCivicNode;
        }
    }
    const auto * pkNode = eastl::find_if(m_vCivicNodes.get().begin(), m_vCivicNodes.get().end(),
        // Linux XP2 RVA 0x2979560
        [eCivic](const CivicNode & node) {
            return node.GetType() == eCivic;
        });
    if (pkNode && pkNode != m_vCivicNodes.get().end()) return pkNode;
    return nullptr;
}

// Linux XP2 RVA 0x29795b0
CivicNode * Culture::EditCivicNode(CivicTypes eCivic) {
    if (eCivic == static_cast<CivicTypes>(-1)) return nullptr;
    if (static_cast<int>(eCivic) >= 0) {
        if (static_cast<int>(m_vCivicNodes.edit().size()) > static_cast<int>(eCivic)) {
            CivicNode * pkNode = &m_vCivicNodes.edit().at(static_cast<uint>(eCivic));
            if (pkNode->GetType() == eCivic) return pkNode;
        }
    }
    CivicNode * pkNode = eastl::find_if(m_vCivicNodes.edit().begin(), m_vCivicNodes.edit().end(),
        // Linux XP2 RVA 0x2979660
        [eCivic](const CivicNode & node) {
            return node.GetType() == eCivic;
        });
    if (pkNode && pkNode != m_vCivicNodes.edit().end()) return pkNode;
    return nullptr;
}

// Linux XP2 RVA 0x2977ab0
void Culture::BuildCivics() {
    ClearCivics();
    Game::Instance * pkGame = Context::Globals::EditGame();
    if (!pkGame) return;

    const uint uiMaxNodesPerCostColumn = 5;
    eastl::vector<eastl::pair<FixedPoint,
        eastl::vector<CivicTypes, eastl::allocator>>, eastl::allocator> vCostColumns;
    const auto & civicDefinitions = Definitions::GetCivicDefinitions();
    for (auto * const pkCivicInfo : civicDefinitions) {
        if (!pkCivicInfo) continue;

        CivicTypes eType = static_cast<CivicTypes>(pkCivicInfo->GetCollectionIndex());
        bool bActive = true;
        FixedPoint xCost(pkCivicInfo->GetCost());
        Utilities::WeightedVector<FixedPoint, 1> vRandomCosts;
        const auto & randomCostDefinitions = Definitions::GetCivicRandomCostDefinitions();
        for (auto * const pkCivicRandomCostInfo : randomCostDefinitions) {
            if (!pkCivicRandomCostInfo) continue;
            if (!pkCivicRandomCostInfo->GetCivicReference()) continue;
            if (pkCivicInfo->GetCivicTypeHash() !=
                pkCivicRandomCostInfo->GetCivicReference()->GetCivicTypeHash()) continue;

            FixedPoint xRandomCost(pkCivicRandomCostInfo->GetCost());
            auto * const pkRandomCostColumn = eastl::find_if(vCostColumns.begin(), vCostColumns.end(),
                // Linux XP2 RVA 0x29796b0
                [xRandomCost](const eastl::pair<FixedPoint,
                    eastl::vector<CivicTypes, eastl::allocator>> & kCostColumn) {
                    return xRandomCost == kCostColumn.first;
                });
            if (pkRandomCostColumn && pkRandomCostColumn != vCostColumns.end() &&
                pkRandomCostColumn->second.size() > uiMaxNodesPerCostColumn) continue;
            vRandomCosts.push_back(xRandomCost, 1);
        }

        if (vRandomCosts.size() > 0) {
            Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                pkGame, &Game::Instance::GetRandNum);
            xCost = vRandomCosts.ChooseAtRandom(&fcn, "Choosing a random cost for a civic to have");
        }

        CivicNode kCivicNode(eType, bActive, xCost);
        m_vCivicNodes.edit().push_back(kCivicNode);
        m_vActiveCivics.edit().push_back(eType);

        auto * const pkCostColumn = eastl::find_if(vCostColumns.begin(), vCostColumns.end(),
            // Linux XP2 RVA 0x2979700
            [xCost](const eastl::pair<FixedPoint,
                eastl::vector<CivicTypes, eastl::allocator>> & kCostColumn) {
                return xCost == kCostColumn.first;
            });
        if (pkCostColumn && pkCostColumn != vCostColumns.end()) {
            pkCostColumn->second.push_back(eType);
        } else {
            eastl::vector<CivicTypes, eastl::allocator> vCivics;
            vCivics.push_back(eType);
            vCostColumns.push_back(eastl::make_pair(FixedPoint(xCost),
                eastl::vector<CivicTypes, eastl::allocator>(vCivics)));
        }
    }

    eastl::sort(vCostColumns.begin(), vCostColumns.end(),
        // Linux XP2 RVA 0x2979750
        [](const eastl::pair<FixedPoint, eastl::vector<CivicTypes, eastl::allocator>> & kLeft,
           const eastl::pair<FixedPoint, eastl::vector<CivicTypes, eastl::allocator>> & kRight) {
            return kLeft.first < kRight.first;
        });

    for (int iColumnIndex = 0; iColumnIndex < static_cast<int>(vCostColumns.size()); ++iColumnIndex) {
        Utilities::WeightedVector<CivicTypes, 1> vPreviousColumnCivics;
        if (iColumnIndex > 0) {
            int iPreviousColumnIndex = iColumnIndex;
            while (iPreviousColumnIndex > 0 && vPreviousColumnCivics.size() == 0) {
                --iPreviousColumnIndex;
                for (CivicTypes ePreviousColumnCivic :
                        vCostColumns[static_cast<uint>(iPreviousColumnIndex)].second) {
                    vPreviousColumnCivics.push_back(ePreviousColumnCivic, 100);
                }
            }
        }

        for (const CivicTypes eType : vCostColumns[static_cast<uint>(iColumnIndex)].second) {
            CivicNode * pkCivicNode = EditCivicNode(eType);
            if (!pkCivicNode) continue;
            const Definition::Civic * pkCivicInfo = Definitions::GetCivicDefinitions().Find(
                static_cast<unsigned>(eType));
            if (!pkCivicInfo) continue;
            const Definition::Civic_XP2 * pkCivicInfoXP2 = Definitions::GetCivic_XP2Definitions().Find(
                pkCivicInfo->GetCivicTypeHash());
            if (pkCivicInfoXP2 && pkCivicInfoXP2->IsRandomPrereqs()) {
                if (vPreviousColumnCivics.size() == 0 ||
                    vCostColumns[static_cast<uint>(iColumnIndex)].second.size() == 0) continue;

                FixedPoint xEqualShareNumPrereqs(
                    static_cast<float>(vPreviousColumnCivics.size()) /
                    vCostColumns[static_cast<uint>(iColumnIndex)].second.size());
                FixedPoint xZero(0);
                if (xEqualShareNumPrereqs > xZero) {
                    int iNumPrereqs = pkGame->GetRandNum(xEqualShareNumPrereqs.Ceil(),
                        "Choosing how many prerequisites for a civic to have");
                    if (vPreviousColumnCivics.size() <= iNumPrereqs) {
                        iNumPrereqs = vPreviousColumnCivics.size();
                    } else {
                        ++iNumPrereqs;
                    }
                    Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                        pkGame, &Game::Instance::GetRandNum);
                    for (int iPrereq = 0; iPrereq < iNumPrereqs; ++iPrereq) {
                        CivicTypes ePrereq = vPreviousColumnCivics.ChooseByWeight(
                            &fcn, "Choosing a random prerequisite for a civic to have");
                        pkCivicNode->AddPrereq(ePrereq);
                        for (int i = 0; i < vPreviousColumnCivics.size(); ++i) {
                            if (vPreviousColumnCivics.GetElement(static_cast<unsigned>(i)) == ePrereq) {
                                vPreviousColumnCivics.SetWeight(static_cast<unsigned>(i), 1);
                                break;
                            }
                        }
                    }
                }
            } else {
                const auto & prereqDefinitions = pkCivicInfo->GetPrereqCivicCollection();
                for (const Definition::CivicPrereq * const pkPrereqCivicPair : prereqDefinitions) {
                    if (!pkPrereqCivicPair) continue;
                    const Definition::Civic * pkPrereqCivicInfo =
                        pkPrereqCivicPair->GetPrereqCivicReference();
                    if (!pkPrereqCivicInfo) continue;
                    CivicTypes ePrereqCivicType = static_cast<CivicTypes>(pkPrereqCivicInfo->GetCollectionIndex());
                    pkCivicNode->AddPrereq(ePrereqCivicType);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x29782e0
void Culture::InitializePostLoad() {
    if (m_vActiveCivics.get().empty() || m_vCivicNodes.get().empty()) BuildCivics();
}

// Linux XP2 RVA 0x2978310
bool Culture::HasCivic(CivicTypes eCivic) const {
    const CivicNode * const pkCivicNode = GetCivicNode(eCivic);
    return pkCivicNode && pkCivicNode->IsActive();
}

// Linux XP2 RVA 0x29783c0
uint Culture::GetNumCivics() const {
    return Definitions::GetCivicDefinitions().GetCount();
}

// Linux XP2 RVA 0x21dffe0
eastl::vector<CivicTypes, eastl::allocator>::const_iterator Culture::begin() const {
    return m_vActiveCivics.get().begin();
}

// Linux XP2 RVA 0x21dfff0
eastl::vector<CivicTypes, eastl::allocator>::const_iterator Culture::end() const {
    return m_vActiveCivics.get().end();
}

// Linux XP2 RVA 0x27467b0
const CivicList & Culture::GetActiveCivics() const {
    return m_vActiveCivics.get();
}

// Linux XP2 RVA 0x29783d0
int Culture::GetCivicCost(CivicTypes eCivic, bool bBaseCostOnly) const {
    FixedPoint xCost(-1);
    const CivicNode * const pkCivicNode = GetCivicNode(eCivic);
    const Definition::Civic * const pkCivicInfo = Definitions::GetCivicDefinitions().Find(
        static_cast<uint>(eCivic));
    if (!pkCivicNode || !pkCivicInfo) return xCost.AsInt();

    int iBaseCost = pkCivicNode->GetCost().AsInt();
    if (iBaseCost == -1) iBaseCost = pkCivicInfo->GetCost();
    xCost = iBaseCost;

    if (!bBaseCostOnly) {
        Game::Instance * const pkGame = Context::Globals::GetGame();
        const Definition::Era * const pkEraInfo = pkCivicInfo->GetEraReference();
        if (pkGame && pkEraInfo) {
            const EraTypes eEra = static_cast<EraTypes>(pkEraInfo->GetCollectionIndex());
            const EraTypes eGameEra = Eras::Get().GetCurrentEra();
            if (eGameEra != static_cast<EraTypes>(-1) && eEra != eGameEra) {
                if (Rules::Era::Get().GetMaxEra(eEra, eGameEra) == eEra) {
                    xCost = xCost.ScaleByPercentage(FixedPoint(100 + Context::Globals::GetParameters()
                        ->CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA()), nullptr);
                } else if (Rules::Era::Get().GetMaxEra(eEra, eGameEra) == eGameEra) {
                    xCost = xCost.ScaleByPercentage(FixedPoint(100 + Context::Globals::GetParameters()
                        ->CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA()), nullptr);
                }
            }
        }
        xCost = Rules::Economic::Get().AdjustForGameSpeed(xCost);
    }

    if (xCost <= FixedPoint(0)) xCost = 1;
    return xCost.AsInt();
}

// Linux XP2 RVA 0x29785a0
const CivicList & Culture::GetCivicPrerequisites(CivicTypes eCivic) const {
    const CivicNode * const pkCivicNode = GetCivicNode(eCivic);
    return pkCivicNode ? pkCivicNode->GetPrereqs() : m_vEmptyPrereqList;
}

// Linux XP2 RVA 0x203b910
const GreatWorkList & Culture::GetGreatWorks() const {
    return m_kGreatWorks.get();
}

// Linux XP2 RVA 0x29785d0
bool Culture::CanAddGreatWork(GreatPersonIndividualTypes eGreatPerson) const {
    const Definition::GreatPersonIndividual * const pkGreatPersonInfo =
        Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eGreatPerson));
    if (!pkGreatPersonInfo) return false;
    if (pkGreatPersonInfo->GetGreatWorkCollection().GetCount() == 0) return false;
    const auto & works = pkGreatPersonInfo->GetGreatWorkCollection();
    for (const Definition::GreatWork * const pkGreatWorkInfo : works) {
        if (!pkGreatWorkInfo) continue;
        const GreatWorkTypes eGreatWork = static_cast<GreatWorkTypes>(pkGreatWorkInfo->GetCollectionIndex());
        if (!HasGreatWorkBeenCreated(eGreatWork)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2978660
bool Culture::HasGreatWorkBeenCreated(GreatWorkTypes eWork) const {
    for (const GreatWork & kWork : m_kGreatWorks.get()) {
        if (kWork.m_eType == eWork) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29786b0
bool Culture::CanAddGreatWorkToTile(PlayerTypes eOwningPlayer,
                                    GreatPersonIndividualTypes eGreatPerson, PlotCoord kCoord) const {
    if (!CanAddGreatWork(eGreatPerson)) return false;
    bool bCanAddGreatWork = true;
    const Map::Plot::Instance * pkPlot = Context::Globals::GetMap()->GetPlot(kCoord);
    if (pkPlot) {
        const Map::Plot::CityAttributes & kAttrib = pkPlot->GetCityAttributes();
        const PlayerTypes ePlayer = kAttrib.GetPlayer();
        if (ePlayer != static_cast<PlayerTypes>(-1) && ePlayer == eOwningPlayer) {
            const Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
            const Player::Cities & kCities = kPlayer.GetCities();
            City::Instance * pkCity = kCities.Find(kAttrib.GetOwningCity().GetID());
            if (pkCity) bCanAddGreatWork = pkCity->GetBuildings().CanAddGreatWorkToBuilding(eGreatPerson, kCoord);
        }
    }
    return bCanAddGreatWork;
}

// Linux XP2 RVA 0x2978860
void Culture::AddGreatWorkToTile(const Unit::Instance * pkUnit,
                                 GreatPersonIndividualTypes eGreatPerson, PlotCoord kCoord) {
    if (!CanAddGreatWorkToTile(pkUnit->GetOwner(), eGreatPerson, kCoord)) return;
    const Map::Plot::Instance * pkPlot = Context::Globals::GetMap()->GetPlot(kCoord);
    if (!pkPlot) return;
    const Map::Plot::CityAttributes & kAttrib = pkPlot->GetCityAttributes();
    const PlayerTypes ePlayer = kAttrib.GetPlayer();
    if (ePlayer == static_cast<PlayerTypes>(-1)) return;
    if (pkUnit->GetOwner() != ePlayer) return;
    const Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
    City::Instance * pkCity = kPlayer.GetCities().Find(kAttrib.GetOwningCity().GetID());
    if (!pkCity) return;
    BuildingTypes eBuilding;
    const GreatWorkTypes eWork = pkCity->EditBuildings().AddGreatWorkToBuilding(
        eGreatPerson, kCoord, eBuilding);
    GreatWork kWork(eWork, ePlayer, pkUnit->GetName());
    m_kGreatWorks.edit().push_back(kWork);
    pkCity->GetBuildings().CheckForThemedBuilding(eBuilding);
    const int iIndex = static_cast<int>(m_kGreatWorks.edit().size()) - 1;
    Reporting::Event::Send(Reporting::Event::Type(0x1a71e9f0), pkUnit->GetComponentID(),
                           pkCity->GetLocation(), static_cast<int>(eBuilding), iIndex);
}

// Linux XP2 RVA 0x2978a70
GreatWorkTypes Culture::AddRelic(City::Instance * pkCity, BuildingTypes eBuilding, int iSlot,
                                 RelicSource eRelicSource) {
    Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    Utilities::WeightedVector<int, 30> aRelics;
    const Definition::DefinitionCollectionWithTypeIndex<Definition::GreatWork> & greatWorks =
        Definitions::GetGreatWorkDefinitions();
    const Definition::DefinitionCollectionWithTypeIndex<Definition::GreatWork_MODE> & greatWorksMODE =
        Definitions::GetGreatWork_MODEDefinitions();
    const Player::Governors & kPlayerGovernors = Player::Governors::Get(pkCity->GetOwner());

    for (Definition::GreatWork * const & pWork : greatWorks) {
        if (Definition::Utility::NameToGreatWorkObjectType(
                static_cast<int>(pWork->GetGreatWorkObjectTypeHash())) != GREATWORKOBJECT_RELIC) continue;
        const GreatWorkTypes eGreatWork = static_cast<GreatWorkTypes>(pWork->GetCollectionIndex());
        if (HasGreatWorkBeenCreated(eGreatWork)) continue;
        const Definition::GreatWork_MODE * const greatWorksMODEdef =
            greatWorksMODE.Find(pWork->GetGreatWorkTypeHash());
        if (greatWorksMODEdef) {
            const Definition::Governor * const kGovernor = Definitions::GetGovernorDefinitions().Find(
                greatWorksMODEdef->GetRequiredGovernorHash());
            if (kGovernor) {
                if (eRelicSource != RelicSource::RELIC_SOURCE_GOVERNOR) continue;
                if (!kPlayerGovernors.HasGovernor(static_cast<GovernorTypes>(kGovernor->GetCollectionIndex()))) continue;
                aRelics.push_back(static_cast<int>(eGreatWork), 1);
                continue;
            }
        }
        if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR) continue;
        aRelics.push_back(static_cast<int>(eGreatWork), 1);
    }

    if (aRelics.size() <= 0) return static_cast<GreatWorkTypes>(-1);
    int iChoice = aRelics.ChooseAtRandom(&fcn, "Choosing a Relic");

    const GreatWorkTypes eGreatWork = static_cast<GreatWorkTypes>(iChoice);
    String::Basic sString;
    switch (eRelicSource) {
    case RelicSource::RELIC_SOURCE_RELIGIOUS_UNIT:
        sString = "LOC_RELIGION_MARTYRED_APOSTLE";
        break;
    case RelicSource::RELIC_SOURCE_TRIBAL_VILLAGE:
        sString = "LOC_RELIC_TRIBAL_VILLAGE";
        break;
    case RelicSource::RELIC_SOURCE_CITY_STATE:
        sString = "LOC_RELIC_CITY_STATE";
        break;
    case RelicSource::RELIC_SOURCE_NATURAL_WONDER:
        sString = "LOC_NATURAL_WONDER_NAME";
        break;
    case RelicSource::RELIC_SOURCE_GOVERNOR: {
        const Definition::GreatWork * const greatWorkInfo =
            Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(eGreatWork));
        if (greatWorkInfo) {
            sString = "LOC_RELIC_GOVERNOR";
            const Definition::GreatWork_MODE * const greatWorksMODEdef =
                greatWorksMODE.Find(greatWorkInfo->GetGreatWorkTypeHash());
            if (greatWorksMODEdef) {
                const Definition::Governor * const kGovernor = Definitions::GetGovernorDefinitions().Find(
                    greatWorksMODEdef->GetRequiredGovernorHash());
                sString = kGovernor->GetName();
            }
        }
        break;
    }
    default:
        break;
    }

    GreatWork kWork(eGreatWork, pkCity->GetOwner(), sString);
    m_kGreatWorks.edit().push_back(kWork);
    const GreatWorkListIndex iIndex = static_cast<GreatWorkListIndex>(m_kGreatWorks.edit().size() - 1);
    pkCity->EditBuildings().AddGreatWorkToSlot(iIndex, eBuilding, iSlot);
    Game::Signals & gameSignals = Context::Globals::GetGame()->GetSignals();
    gameSignals.OnRelicReceived.Dispatch(pkCity->GetOwner(), eGreatWork);

    const auto & kWorks = Definitions::GetGreatWorkDefinitions();
    const auto & kBuildings = Definitions::GetBuildingDefinitions();
    Data::TypedVariantVectorMap kVarMap;
    kVarMap.SetVariant(0xa8154907, pkCity->GetLocation().x);
    kVarMap.SetVariant(0xdf127991, pkCity->GetLocation().y);
    kVarMap.SetVariant(0x7e902faf, static_cast<int>(eBuilding));
    kVarMap.SetVariant(0x8f3d7aef, static_cast<int>(iIndex));

    Localization::String szSummary;
    szSummary = static_cast<const Localization::String &>(
        Localization::Lookup("LOC_NOTIFICATION_RELIC_CREATED_SUMMARY"));
    szSummary << kWorks.At(static_cast<uint>(eGreatWork))->GetName();
    szSummary << kBuildings.At(static_cast<uint>(eBuilding))->GetName();
    szSummary << pkCity->GetName();

    Localization::String szMessage;
    szMessage = static_cast<const Localization::String &>(
        Localization::Lookup("LOC_NOTIFICATION_RELIC_CREATED_MESSAGE"));
    Reporting::Notification::Send(pkCity->GetOwner(), Reporting::Notification::Type(0xae278cfa),
                                  szMessage, szSummary, kVarMap);
    return eGreatWork;
}

// Linux XP2 RVA 0x29790f0
int Culture::AddArtifactToArchaeologist(Unit::Instance * pkUnit, bool bActingPlayer,
                                        GreatWorkTypes eGreatWorkType) {
    int iGreatWorkIndex = -1;
    if (eGreatWorkType != static_cast<GreatWorkTypes>(-1)) {
        GreatWork kWork;
        kWork.m_eType = eGreatWorkType;
        kWork.m_iTurnCreated = Game::Instance::Get().GetCurrentGameTurn();
        const Map::Plot::Instance * pkPlot = pkUnit->GetPlot();
        int iArtifactIndex = Archaeology::Get().GetObjectAtPlot(pkPlot->GetIndex());
        const eastl::vector<ArchaeologicalRecord, eastl::allocator> & kList =
            Archaeology::Get().GetArchaeologyList();
        if (iArtifactIndex >= 0 && iArtifactIndex < static_cast<int>(kList.size())) {
            const ArchaeologicalRecord & kRecord = kList[static_cast<uint>(iArtifactIndex)];
            kWork.m_ePlayer = bActingPlayer ? kRecord.m_eActingPlayerID : kRecord.m_eTargetPlayerID;
            kWork.m_szGreatPersonName = pkUnit->GetName();
            m_kGreatWorks.edit().push_back(kWork);
            pkUnit->EditArchaeology().SetArtifactIndex(iArtifactIndex);
            pkUnit->EditArchaeology().SetGreatWorkIndex(
                static_cast<GreatWorkListIndex>(m_kGreatWorks.edit().size() - 1));
            iGreatWorkIndex = static_cast<int>(m_kGreatWorks.edit().size()) - 1;
        }
    }
    return iGreatWorkIndex;
}

// Linux XP2 RVA 0x2979270
void Culture::AddArtifactToBuilding(Unit::Instance * pkUnit) {
    Player::Instance & kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
    GreatWorkListIndex iGreatWorkIndex = pkUnit->GetArchaeology().GetGreatWorkIndex();
    const GreatWorkList & kList = GetGreatWorks();
    if (static_cast<int>(iGreatWorkIndex) < 0 ||
        static_cast<int>(iGreatWorkIndex) >= static_cast<int>(kList.size())) return;
    GreatWorkTypes eGreatWork = kList[static_cast<uint>(iGreatWorkIndex)].m_eType;
    const Definition::GreatWork * const pGreatWorkInfo =
        Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(eGreatWork));
    if (pGreatWorkInfo && HeroesManager::Edit().TryAddHeroArtifactToBuilding(pkUnit)) return;
    BuildingTypes eBuilding = pkUnit->GetArchaeology().GetHomeBuilding();
    IDType kCityID = pkUnit->GetArchaeology().GetHomeCityID();
    City::Instance * pkCity = kPlayer.GetCities().Find(kCityID);
    int iFreeSlot = pkCity->GetBuildings().GetFreeSlot(eBuilding);
    if (iFreeSlot < 0) return;
    pkCity->EditBuildings().AddGreatWorkToSlot(iGreatWorkIndex, eBuilding, iFreeSlot);
    Reporting::Event::Send(Reporting::Event::Type(0x1a71e9f0), pkUnit->GetComponentID(),
                           pkCity->GetLocation(), static_cast<int>(eBuilding),
                           static_cast<int>(iGreatWorkIndex));
}

// Linux XP2 RVA 0x2978790
int Culture::FindOrAddGreatWork(GreatWorkTypes eGreatWorkType) {
    int i;
    for (i = 0; i < static_cast<int>(m_kGreatWorks.get().size()); ++i) {
        if (m_kGreatWorks.get()[static_cast<uint>(i)].m_eType == eGreatWorkType) return i;
    }
    GreatWork kWork;
    kWork.m_eType = eGreatWorkType;
    kWork.m_iTurnCreated = Game::Instance::Get().GetCurrentGameTurn();
    m_kGreatWorks.edit().push_back(kWork);
    return static_cast<int>(m_kGreatWorks.edit().size()) - 1;
}

// Linux XP2 RVA 0x29793c0
GreatWorkTypes Culture::GetFreeGreatWorkForSlot(GreatPersonIndividualTypes eGreatPerson,
                                                GreatWorkSlotTypes eSlot, GreatWorkObjectTypes eObject) const {
    const Definition::DefinitionCollectionWithTypeIndex<Definition::GreatWork> & greatWorks =
        Definitions::GetGreatWorkDefinitions();
    const Definition::DefinitionCollectionWithTypeIndex<Definition::GreatPersonIndividual> & greatPeople =
        Definitions::GetGreatPersonIndividualDefinitions();
    for (Definition::GreatWork * const & pWork : greatWorks) {
        if (HasGreatWorkBeenCreated(static_cast<GreatWorkTypes>(pWork->GetCollectionIndex()))) continue;
        if (!pWork->GetGreatPersonIndividualType()) continue;
        const uint uiGreatPersonTypeHash = Utilities::MakeHash(pWork->GetGreatPersonIndividualType());
        if (uiGreatPersonTypeHash != greatPeople.At(static_cast<uint>(eGreatPerson))
                ->GetGreatPersonIndividualTypeHash()) continue;
        const GreatWorkObjectTypes eObjectType = Definition::Utility::NameToGreatWorkObjectType(
            static_cast<int>(pWork->GetGreatWorkObjectTypeHash()));
        if (IsValidObjectForSlot(eSlot, eObjectType)) {
            return static_cast<GreatWorkTypes>(pWork->GetCollectionIndex());
        }
    }
    return static_cast<GreatWorkTypes>(-1);
}

// Linux XP2 RVA 0x29794b0
bool Culture::IsValidObjectForSlot(GreatWorkSlotTypes eSlot, GreatWorkObjectTypes eObject) const {
    const Definition::DefinitionCollection<Definition::GreatWork_ValidSubType> & validSlots =
        Definitions::GetGreatWork_ValidSubTypeDefinitions();
    for (Definition::GreatWork_ValidSubType * const & kValidObject : validSlots) {
        if (Definition::Utility::NameToGreatWorkSlotType(
                static_cast<int>(kValidObject->GetGreatWorkSlotTypeHash())) == eSlot &&
            Definition::Utility::NameToGreatWorkObjectType(
                static_cast<int>(kValidObject->GetGreatWorkObjectTypeHash())) == eObject) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2979530
void Culture::SetGreatWorkPlayer(int iIndex, PlayerTypes ePlayer) {
    m_kGreatWorks.edit()[static_cast<uint>(iIndex)].m_ePlayer = ePlayer;
}

// Linux XP2 RVA 0x2977a90
void Culture::Reset() {
    ClearCivics();
}

// Linux XP2 RVA 0x29772c0
const GameCore::Game::Culture & Culture::Get() {
    return *static_cast<const Culture*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29772e0
GameCore::Game::Culture & Culture::Edit() {
    return *static_cast<Culture*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2977300
void Culture::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2977a60
void Culture::Uninitialize() {
    m_kGreatWorks.edit().clear();
    ClearCivics();
}

} // namespace GameCore::Game

namespace GameCore {
GreatWorkSlotTypes GREATWORKSLOT_ART;
GreatWorkSlotTypes GREATWORKSLOT_ARTIFACT;
GreatWorkSlotTypes GREATWORKSLOT_CATHEDRAL;
GreatWorkSlotTypes GREATWORKSLOT_MUSIC;
GreatWorkSlotTypes GREATWORKSLOT_PALACE;
GreatWorkSlotTypes GREATWORKSLOT_RELIC;
GreatWorkSlotTypes GREATWORKSLOT_WRITING;
GreatWorkSlotTypes GREATWORKSLOT_HERO;
GreatWorkSlotTypes GREATWORKSLOT_PRODUCT;
GreatWorkObjectTypes GREATWORKOBJECT_SCULPTURE;
GreatWorkObjectTypes GREATWORKOBJECT_PORTRAIT;
GreatWorkObjectTypes GREATWORKOBJECT_LANDSCAPE;
GreatWorkObjectTypes GREATWORKOBJECT_RELIGIOUS;
GreatWorkObjectTypes GREATWORKOBJECT_ARTIFACT;
GreatWorkObjectTypes GREATWORKOBJECT_WRITING;
GreatWorkObjectTypes GREATWORKOBJECT_MUSIC;
GreatWorkObjectTypes GREATWORKOBJECT_RELIC;
GreatWorkObjectTypes GREATWORKOBJECT_HERO;
GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;
} // namespace GameCore

namespace GameCore::Game {

// Linux XP2 RVA 0x29778d0
void Culture::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    m_kGreatWorks.edit().clear();
    GREATWORKSLOT_ART = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_ART);
    GREATWORKSLOT_ARTIFACT = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_ARTIFACT);
    GREATWORKSLOT_CATHEDRAL = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_CATHEDRAL);
    GREATWORKSLOT_MUSIC = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_MUSIC);
    GREATWORKSLOT_PALACE = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_PALACE);
    GREATWORKSLOT_RELIC = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_RELIC);
    GREATWORKSLOT_WRITING = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_WRITING);
    GREATWORKSLOT_HERO = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_HERO);
    GREATWORKSLOT_PRODUCT = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_PRODUCT);
    GREATWORKOBJECT_SCULPTURE = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_SCULPTURE);
    GREATWORKOBJECT_PORTRAIT = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_PORTRAIT);
    GREATWORKOBJECT_LANDSCAPE = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_LANDSCAPE);
    GREATWORKOBJECT_RELIGIOUS = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_RELIGIOUS);
    GREATWORKOBJECT_ARTIFACT = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_ARTIFACT);
    GREATWORKOBJECT_WRITING = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_WRITING);
    GREATWORKOBJECT_MUSIC = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_MUSIC);
    GREATWORKOBJECT_RELIC = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_RELIC);
    GREATWORKOBJECT_HERO = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_HERO);
    GREATWORKOBJECT_PRODUCT = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_PRODUCT);
}

// Linux XP2 RVA 0x2977160
void Culture::ValidateCivics() {
    const auto& definitions = Definitions::GetCivicDefinitions();
    auto nodesEnd = eastl::remove_if(m_vCivicNodes.edit().begin(), m_vCivicNodes.edit().end(),
        // Linux XP2 RVA 0x297a1d0
        [&definitions](CivicNode& node) {
            return !definitions.Find(static_cast<unsigned>(node.GetType()));
        });
    m_vCivicNodes.edit().erase(nodesEnd, m_vCivicNodes.edit().end());
    auto activeEnd = eastl::remove_if(m_vActiveCivics.edit().begin(), m_vActiveCivics.edit().end(),
        // Linux XP2 RVA 0x297a290
        [&definitions](CivicTypes type) {
            return !definitions.Find(static_cast<unsigned>(type));
        });
    m_vActiveCivics.edit().erase(activeEnd, m_vActiveCivics.edit().end());
    for (auto& node : m_vCivicNodes.edit()) {
        auto& prerequisites = node.m_vPrereqs;
        auto end = eastl::remove_if(prerequisites.begin(), prerequisites.end(),
            // Linux XP2 RVA 0x297a350
            [&definitions](CivicTypes type) {
                return !definitions.Find(static_cast<unsigned>(type));
            });
        prerequisites.erase(end, prerequisites.end());
    }
}

} // namespace GameCore::Game
