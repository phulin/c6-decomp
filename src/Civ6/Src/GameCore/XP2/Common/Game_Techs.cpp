#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/TechNode.cpp.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "au/GameCore/Game/TechNode.cpp.h"

namespace Serialization {

static const int CurrentVersion = 3;

// Linux XP2 RVA 0x2a2c0c0
OStream& operator<<(OStream& stream, const GameCore::Game::TechNode& value) {
    stream << CurrentVersion;
    stream << value.m_eType;
    stream << value.m_bActive;
    stream << value.m_xCost;
    stream << value.m_vPrereqs;
    return stream;
}

// Linux XP2 RVA 0x2a2c120
IStream& operator>>(IStream& stream, GameCore::Game::TechNode& value) {
    int version;
    stream >> version;
    stream >> value.m_eType;
    ReadVersioned(stream, value.m_bActive, version, 2, true);
    ReadVersioned(stream, value.m_xCost, version, 3, -1);
    stream >> value.m_vPrereqs;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Techs.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2a2c1b0
OStream& operator<<(OStream& stream, const GameCore::Game::Techs& value) {
    stream << CurrentVersion;
    stream << value.m_vTechNodes.get();
    stream << value.m_vActiveTechs.get();
    return stream;
}

// Linux XP2 RVA 0x2a2c200
IStream& operator>>(IStream& stream, GameCore::Game::Techs& value) {
    int version;
    stream >> version;
    value.ClearTechs();
    stream >> value.m_vTechNodes.edit();
    stream >> value.m_vActiveTechs.edit();
    value.ValidateTechs();
    return stream;
}

} // namespace Serialization

#include <EASTL/algorithm.h>
#include "Reconstruction/inc/c6elems.hpp"
#include <EASTL/sort.h>
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.parts/Technology_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.parts/TechnologyPrereq.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.parts/TechnologyRandomCost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Game/Techs.cpp.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2c4b0
Techs * Techs::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_Techs.cpp"),
        0x5c, 0x33, 0) Techs();
}

// Linux XP2 RVA 0x2a2c6c0
Techs::Techs()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("Game::Techs"), AutoVariable::GetSyncManager()),
      m_vTechNodes(AutoVariableString("m_vTechNodes"), m_syncArchive),
      m_vActiveTechs(AutoVariableString("m_vActiveTechs"), m_syncArchive),
      m_vEmptyPrereqList() {
    const GameCore::Player::ComponentID componentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_TECHS);
    m_syncArchive.SetID(componentID.GetBits());
}

// Linux XP2 RVA 0x2a2c8e0
void Techs::BuildTechs() {
    ClearTechs();
    if (!Context::Globals::EditGame()) return;

    const uint uiMaxNodesPerCostColumn = 6;
    eastl::vector<eastl::pair<FixedPoint,
        eastl::vector<TechTypes, eastl::allocator>>, eastl::allocator> vCostColumns;
    for (auto * const pkTechInfo : Definitions::GetTechnologyDefinitions()) {
        if (!pkTechInfo) continue;

        TechTypes eType = static_cast<TechTypes>(pkTechInfo->GetCollectionIndex());
        bool bActive = true;
        FixedPoint xCost(pkTechInfo->GetCost());
        Utilities::WeightedVector<FixedPoint, 1> vRandomCosts;
        for (auto * const pkTechRandomCostInfo : Definitions::GetTechnologyRandomCostDefinitions()) {
            if (!pkTechRandomCostInfo || !pkTechRandomCostInfo->GetTechnologyReference()) continue;
            if (!pkTechInfo->GetTechnologyTypeHash() !=
                pkTechRandomCostInfo->GetTechnologyReference()->GetTechnologyTypeHash()) {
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
        }

        if (vRandomCosts.size() != 0) {
            Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                Context::Globals::EditGame(), &Game::Instance::GetRandNum);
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
        for (int iPreviousColumnIndex = iColumnIndex - 1;
             iPreviousColumnIndex >= 0 && vPreviousColumnTechs.size() == 0; --iPreviousColumnIndex) {
            for (TechTypes ePreviousColumnTech :
                    vCostColumns[static_cast<uint>(iPreviousColumnIndex)].second) {
                vPreviousColumnTechs.push_back(ePreviousColumnTech, 100);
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
                if (xEqualShareNumPrereqs > FixedPoint(0)) {
                    int iNumPrereqs = Context::Globals::EditGame()->GetRandNum(xEqualShareNumPrereqs.Ceil(),
                        "Choosing how many prerequisites for a tech to have");
                    iNumPrereqs = vPreviousColumnTechs.size() > iNumPrereqs
                        ? iNumPrereqs + 1 : vPreviousColumnTechs.size();
                    Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                        Context::Globals::EditGame(), &Game::Instance::GetRandNum);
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
                for (const Definition::TechnologyPrereq * const pkPrereqTechPair :
                        pkTechInfo->GetPrereqTechCollection()) {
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

// Linux XP2 RVA 0x2a2d160
bool Techs::HasTech(TechTypes eTech) const {
    const TechNode * const pkTechNode = GetTechNode(eTech);
    if (pkTechNode) return pkTechNode->IsActive();
    return false;
}

// Linux XP2 RVA 0x2a2d180
const TechNode * Techs::GetTechNode(TechTypes eTech) const {
    if (eTech != static_cast<TechTypes>(-1)) {
        if (static_cast<int>(eTech) >= 0) {
            const auto & nodes = m_vTechNodes.get();
            if (static_cast<int>(eTech) < static_cast<int>(nodes.size())) {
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
    if (eTech != static_cast<TechTypes>(-1)) {
        if (static_cast<int>(eTech) >= 0) {
            if (static_cast<int>(eTech) < static_cast<int>(m_vTechNodes.edit().size())) {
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

} // namespace GameCore::Game

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {
Techs::~Techs() = default;
}

// Linux XP2 RVA 0x2a2d6e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::TechNode & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
