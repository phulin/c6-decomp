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
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Technology_XP2.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "GameCore/Definition/TechnologyRandomCost.hpp"
#include "GameCore/Definition/Era.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Techs.hpp"
#include "FixedPointT.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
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
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2c260
void Techs::ClearTechs() {
    m_vTechNodes.edit().clear();
    m_vActiveTechs.edit().clear();
}

// Linux XP2 RVA 0x2a2c4b0
Techs * Techs::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Game_Techs.cpp",
        0x5c, 0x33, 0) Techs();
}

// Linux XP2 RVA 0x2a2c6c0
Techs::Techs()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("Game::Techs"), AutoVariable::GetSyncManager()),
      m_vTechNodes(AutoVariableString("m_vTechNodes"), m_syncArchive),
      m_vActiveTechs(AutoVariableString("m_vActiveTechs"), m_syncArchive),
      m_vEmptyPrereqList() {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_TECHS).GetBits());
}

// Linux XP2 RVA 0x2a2c840
// Linux XP2 RVA 0x2a2c890
Techs::~Techs() = default;

// Linux XP2 RVA 0x2a2c8d0
void Techs::InitializeNewGame() {
    BuildTechs();
}

// Linux XP2 RVA 0x2a2c8e0
void Techs::BuildTechs() {
    ClearTechs();
    Game::Instance * pkGame = Context::Globals::EditGame();
    if (!pkGame) return;

    const uint uiMaxNodesPerCostColumn = 6;
    eastl::vector<eastl::pair<FixedPoint,
        eastl::vector<TechTypes, eastl::allocator>>, eastl::allocator> vCostColumns;
    const auto & technologyDefinitions = Definitions::GetTechnologyDefinitions();
    for (auto * const pkTechInfo : technologyDefinitions) {
        if (!pkTechInfo) continue;

        TechTypes eType = static_cast<TechTypes>(pkTechInfo->GetCollectionIndex());
        bool bActive = true;
        FixedPoint xCost(pkTechInfo->GetCost());
        Utilities::WeightedVector<FixedPoint, 1> vRandomCosts;
        const auto & randomCostDefinitions = Definitions::GetTechnologyRandomCostDefinitions();
        for (auto * const pkTechRandomCostInfo : randomCostDefinitions) {
            if (!pkTechRandomCostInfo) continue;
            if (!pkTechRandomCostInfo->GetTechnologyReference()) continue;
            if (pkTechInfo->GetTechnologyTypeHash() !=
                pkTechRandomCostInfo->GetTechnologyReference()->GetTechnologyTypeHash()) continue;

            FixedPoint xRandomCost(pkTechRandomCostInfo->GetCost());
            auto * const pkRandomCostColumn = eastl::find_if(vCostColumns.begin(), vCostColumns.end(),
                // Linux XP2 RVA 0x2a2d780
                [xRandomCost](const eastl::pair<FixedPoint,
                    eastl::vector<TechTypes, eastl::allocator>> & kCostColumn) {
                    return xRandomCost == kCostColumn.first;
                });
            if (pkRandomCostColumn && pkRandomCostColumn != vCostColumns.end() &&
                pkRandomCostColumn->second.size() > uiMaxNodesPerCostColumn) continue;
            vRandomCosts.push_back(xRandomCost, 1);
        }

        if (vRandomCosts.size() > 0) {
            Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                pkGame, &Game::Instance::GetRandNum);
            xCost = vRandomCosts.ChooseAtRandom(&fcn, "Choosing a random cost for a tech to have");
        }

        TechNode kTechNode(eType, bActive, xCost);
        m_vTechNodes.edit().push_back(kTechNode);
        m_vActiveTechs.edit().push_back(eType);

        auto * const pkCostColumn = eastl::find_if(vCostColumns.begin(), vCostColumns.end(),
            // Linux XP2 RVA 0x2a2d790
            [xCost](const eastl::pair<FixedPoint,
                eastl::vector<TechTypes, eastl::allocator>> & kCostColumn) {
                return xCost == kCostColumn.first;
            });
        if (pkCostColumn && pkCostColumn != vCostColumns.end()) {
            pkCostColumn->second.push_back(eType);
        } else {
            eastl::vector<TechTypes, eastl::allocator> vTechs;
            vTechs.push_back(eType);
            vCostColumns.push_back(eastl::make_pair(FixedPoint(xCost),
                eastl::vector<TechTypes, eastl::allocator>(vTechs)));
        }
    }

    eastl::sort(vCostColumns.begin(), vCostColumns.end(),
        // Linux XP2 RVA 0x2a2dc60
        [](const eastl::pair<FixedPoint, eastl::vector<TechTypes, eastl::allocator>> & kLeft,
           const eastl::pair<FixedPoint, eastl::vector<TechTypes, eastl::allocator>> & kRight) {
            return kLeft.first < kRight.first;
        });

    for (int iColumnIndex = 0; iColumnIndex < static_cast<int>(vCostColumns.size()); ++iColumnIndex) {
        Utilities::WeightedVector<TechTypes, 1> vPreviousColumnTechs;
        if (iColumnIndex > 0) {
            int iPreviousColumnIndex = iColumnIndex;
            while (iPreviousColumnIndex > 0 && vPreviousColumnTechs.size() == 0) {
                --iPreviousColumnIndex;
                for (TechTypes ePreviousColumnTech :
                        vCostColumns[static_cast<uint>(iPreviousColumnIndex)].second) {
                    vPreviousColumnTechs.push_back(ePreviousColumnTech, 100);
                }
            }
        }

        for (const TechTypes eType : vCostColumns[static_cast<uint>(iColumnIndex)].second) {
            TechNode * pkTechNode = EditTechNode(eType);
            if (!pkTechNode) continue;
            const Definition::Technology * pkTechInfo = Definitions::GetTechnologyDefinitions().Find(
                static_cast<unsigned>(eType));
            if (!pkTechInfo) continue;
            const Definition::Technology_XP2 * pkTechInfoXP2 = Definitions::GetTechnology_XP2Definitions().Find(
                pkTechInfo->GetTechnologyTypeHash());
            if (pkTechInfoXP2 && pkTechInfoXP2->IsRandomPrereqs()) {
                if (vPreviousColumnTechs.size() == 0 ||
                    vCostColumns[static_cast<uint>(iColumnIndex)].second.size() == 0) continue;

                FixedPoint xEqualShareNumPrereqs(
                    static_cast<float>(vPreviousColumnTechs.size()) /
                    vCostColumns[static_cast<uint>(iColumnIndex)].second.size());
                FixedPoint xZero(0);
                if (xEqualShareNumPrereqs > xZero) {
                    int iNumPrereqs = pkGame->GetRandNum(xEqualShareNumPrereqs.Ceil(),
                        "Choosing how many prerequisites for a tech to have");
                    if (vPreviousColumnTechs.size() <= iNumPrereqs) {
                        iNumPrereqs = vPreviousColumnTechs.size();
                    } else {
                        ++iNumPrereqs;
                    }
                    Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                        pkGame, &Game::Instance::GetRandNum);
                    for (int iPrereq = 0; iPrereq < iNumPrereqs; ++iPrereq) {
                        TechTypes ePrereq = vPreviousColumnTechs.ChooseByWeight(
                            &fcn, "Choosing a random prerequisite for a tech to have");
                        pkTechNode->AddPrereq(ePrereq);
                        for (int i = 0; i < vPreviousColumnTechs.size(); ++i) {
                            if (vPreviousColumnTechs.GetElement(static_cast<unsigned>(i)) == ePrereq) {
                                vPreviousColumnTechs.SetWeight(static_cast<unsigned>(i), 1);
                                break;
                            }
                        }
                    }
                }
            } else {
                const auto & prereqDefinitions = pkTechInfo->GetPrereqTechCollection();
                for (const Definition::TechnologyPrereq * const pkPrereqTechPair : prereqDefinitions) {
                    if (!pkPrereqTechPair) continue;
                    const Definition::Technology * pkPrereqTechInfo =
                        pkPrereqTechPair->GetPrereqTechReference();
                    if (!pkPrereqTechInfo) continue;
                    TechTypes ePrereqTech = static_cast<TechTypes>(pkPrereqTechInfo->GetCollectionIndex());
                    pkTechNode->AddPrereq(ePrereqTech);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2a2d120
void Techs::InitializePostLoad() {
    if (m_vActiveTechs.get().empty() || m_vTechNodes.get().empty()) BuildTechs();
}

// Linux XP2 RVA 0x2a2d150
uint Techs::GetNumTechs() const {
    return Definitions::GetTechnologyDefinitions().GetCount();
}

// Linux XP2 RVA 0x2a2d160
bool Techs::HasTech(TechTypes eTech) const {
    const TechNode * const pkTechNode = GetTechNode(eTech);
    return pkTechNode && pkTechNode->IsActive();
}

// Linux XP2 RVA 0x2a2d180
const TechNode * Techs::GetTechNode(TechTypes eTech) const {
    if (eTech == static_cast<TechTypes>(-1)) return nullptr;
    if (static_cast<int>(eTech) >= 0) {
        const auto & nodes = m_vTechNodes.get();
        if (static_cast<int>(nodes.size()) > static_cast<int>(eTech)) {
            const TechNode * pkNode = &nodes.at(static_cast<uint>(eTech));
            if (pkNode->GetType() == eTech) return pkNode;
        }
    }
    const auto & nodes = m_vTechNodes.get();
    const TechNode * pkNode = eastl::find_if(nodes.begin(), nodes.end(),
        // Linux XP2 RVA 0x2a2d740
        [eTech](const TechNode & kNode) { return kNode.GetType() == eTech; });
    if (pkNode && pkNode != nodes.end()) return pkNode;
    return nullptr;
}

// Linux XP2 RVA 0x2a2d210
int Techs::GetTechCost(TechTypes eTech, bool bBaseCostOnly) const {
    FixedPoint xCost(-1);
    const TechNode * const pkTechNode = GetTechNode(eTech);
    const Definition::Technology * const pkTechInfo = Definitions::GetTechnologyDefinitions().Find(
        static_cast<unsigned>(eTech));
    if (pkTechNode && pkTechInfo) {
        int iBaseCost = pkTechNode->GetCost().AsInt();
        if (iBaseCost == -1) iBaseCost = pkTechInfo->GetCost();
        xCost = iBaseCost;
        if (!bBaseCostOnly) {
            Game::Instance * const pkGame = Context::Globals::GetGame();
            const Definition::Era * const pkEraInfo = pkTechInfo->GetEraReference();
            if (pkGame && pkEraInfo) {
                const EraTypes eEra = static_cast<EraTypes>(pkEraInfo->GetCollectionIndex());
                const EraTypes eGameEra = Game::Eras::Get().GetCurrentEra();
                if (eGameEra != static_cast<EraTypes>(-1) && eEra != eGameEra) {
                    if (Rules::Era::Get().GetMaxEra(eEra, eGameEra) == eEra) {
                        xCost = xCost.ScaleByPercentage(FixedPoint(100 +
                            Context::Globals::GetParameters()->TECH_COST_PERCENT_CHANGE_AFTER_GAME_ERA()),
                            nullptr);
                    } else if (Rules::Era::Get().GetMaxEra(eEra, eGameEra) == eGameEra) {
                        xCost = xCost.ScaleByPercentage(FixedPoint(100 +
                            Context::Globals::GetParameters()->TECH_COST_PERCENT_CHANGE_BEFORE_GAME_ERA()),
                            nullptr);
                    }
                }
            }
            xCost = Rules::Economic::Get().AdjustForGameSpeed(xCost);
        }
        FixedPoint xZero(0);
        if (xCost <= xZero) xCost = 1;
    }
    return xCost.AsInt();
}

// Linux XP2 RVA 0x2a2d3e0
const TechList & Techs::GetTechPrerequisites(TechTypes eTech) const {
    const TechNode * const pkTechNode = GetTechNode(eTech);
    return pkTechNode ? pkTechNode->GetPrereqs() : m_vEmptyPrereqList;
}

// Linux XP2 RVA 0x2a2d460
TechNode * Techs::EditTechNode(TechTypes eTech) {
    if (eTech == static_cast<TechTypes>(-1)) return nullptr;
    if (static_cast<int>(eTech) >= 0) {
        if (static_cast<int>(m_vTechNodes.edit().size()) > static_cast<int>(eTech)) {
            TechNode * pkNode = &m_vTechNodes.edit().at(static_cast<uint>(eTech));
            if (pkNode->GetType() == eTech) return pkNode;
        }
    }
    TechNode * pkNode = eastl::find_if(m_vTechNodes.edit().begin(), m_vTechNodes.edit().end(),
        // Linux XP2 RVA 0x2a2d760
        [eTech](const TechNode & kNode) { return kNode.GetType() == eTech; });
    if (pkNode && pkNode != m_vTechNodes.get().end()) return pkNode;
    return nullptr;
}

// Linux XP2 RVA 0x2a2c8b0
void Techs::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    ClearTechs();
}

uint Techs::ms_uiComponentIndex = ~0u;
uint Techs::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a2c8c0
void Techs::Uninitialize() { ClearTechs(); }

// Linux XP2 RVA 0x2a2d110
void Techs::Reset() {
    ClearTechs();
}

// Linux XP2 RVA 0x2a2c3f0
const GameCore::Game::Techs & Techs::Get() {
    return *static_cast<const Techs*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a2c410
GameCore::Game::Techs & Techs::Edit() {
    return *static_cast<Techs*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a2c430
void Techs::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2c290
void Techs::ValidateTechs() {
    const auto& definitions = Definitions::GetTechnologyDefinitions();
    auto nodesEnd = eastl::remove_if(m_vTechNodes.edit().begin(), m_vTechNodes.edit().end(),
        // Linux XP2 RVA 0x2a2e040
        [&definitions](TechNode& node) {
            return !definitions.Find(static_cast<unsigned>(node.GetType()));
        });
    m_vTechNodes.edit().erase(nodesEnd, m_vTechNodes.edit().end());
    auto activeEnd = eastl::remove_if(m_vActiveTechs.edit().begin(), m_vActiveTechs.edit().end(),
        // Linux XP2 RVA 0x2a2e100
        [&definitions](TechTypes type) {
            return !definitions.Find(static_cast<unsigned>(type));
        });
    m_vActiveTechs.edit().erase(activeEnd, m_vActiveTechs.edit().end());
    for (auto& node : m_vTechNodes.edit()) {
        auto& prerequisites = node.m_vPrereqs;
        auto end = eastl::remove_if(prerequisites.begin(), prerequisites.end(),
            // Linux XP2 RVA 0x2a2e1c0
            [&definitions](TechTypes type) {
                return !definitions.Find(static_cast<unsigned>(type));
            });
        prerequisites.erase(end, prerequisites.end());
    }
}

// Linux XP2 RVA 0x276a2e0
const TechList& Techs::GetActiveTechs() const {
    return m_vActiveTechs.get();
}

// Linux XP2 RVA 0x2189530
TechList::const_iterator Techs::begin() const {
    return m_vActiveTechs.get().begin();
}

// Linux XP2 RVA 0x2189540
TechList::const_iterator Techs::end() const {
    return m_vActiveTechs.get().end();
}

} // namespace GameCore::Game
