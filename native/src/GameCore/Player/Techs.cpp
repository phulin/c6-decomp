#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "RecycledIDContainer.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8e280
const GameCore::Player::Instance & Techs::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b8e6a0
GameCore::Player::Instance & Techs::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/Techs.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Utilities/Queue.inl"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "Data/TypedVariantVectorMap.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "Localization/Functions.hpp"
#include "TrackedValue.hpp"

AutoVariableString& operator<<(AutoVariableString& saveTo, const int& readFrom);

#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Technology_XP2.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"

namespace GameCore { extern YieldTypes YIELD_SCIENCE; }
namespace GameCore::AI { extern AiEvent AI_EVENT_GAIN_TECH; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8a400
Techs::Techs(GameCore::Player::Instance* pPlayer)
    : m_syncArchive(*this, AutoVariableString("PlayerTechs"), AutoVariable::GetSyncManager()),
      m_pPlayer(pPlayer),
      m_iModifiedBoost("m_iModifiedBoost", m_syncArchive),
      m_kResearchQueue("m_kResearchQueue", m_syncArchive),
      m_xResearchOverflow("m_xResearchOverflow", m_syncArchive),
      m_xScienceRateChange("m_xScienceRateChange", m_syncArchive),
      m_abHasTech("m_abHasTech", m_syncArchive),
      m_abBoostTriggered("m_abBoostTriggered", m_syncArchive),
      m_axResearchProgress("m_axResearchProgress", m_syncArchive),
      m_iNumRandomTechBoostsOnNewEra("m_iNumRandomTechBoostsOnNewEra", m_syncArchive),
      m_iNumTechsRepeated("m_iNumTechsRepeated", m_syncArchive),
      m_iFreeTechBoostWonderEra("m_iFreeTechBoostWonderEra", m_syncArchive) {}

// Linux XP2 RVA 0x2b8a800
Techs::~Techs() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2189570
const GameCore::Player::Techs::ResearchQueue & Techs::GetResearchQueue() const {
    return m_kResearchQueue.get();
}

// Linux XP2 RVA 0x2421250
void Techs::ChangeFreeTechBoostWonderEra(int iChange) {
    m_iFreeTechBoostWonderEra.edit() += iChange;
}

// Linux XP2 RVA 0x2422400
void Techs::ChangeModifiedBoost(int iBoost) {
    m_iModifiedBoost.edit() += iBoost;
}

// Linux XP2 RVA 0x2b3d430
GameCore::FixedPoint Techs::GetScienceRateChange() const {
    return m_xScienceRateChange.get();
}

// Linux XP2 RVA 0x2b8a940
void Techs::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b8a8a0
void Techs::Initialize(GameCore::Player::Instance* pkPlayer) {
    {
        const GameCore::ParentPtr<GameCore::Player::Instance> player(pkPlayer);
        m_pPlayer = player;
    }
    Reset();
    if (pkPlayer->IsParticipant()) {
        const ComponentID id(GetPlayer().GetID(), 0, ComponentID::PLAYER_TECHS);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(0xffffffffu);
    }
}

// Linux XP2 RVA 0x2b8e860
int Techs::GetModifiedBoost() const {
    return m_iModifiedBoost.get();
}

// Linux XP2 RVA 0x2b8e8e0
int Techs::GetFreeTechBoostWonderEra() const {
    return m_iFreeTechBoostWonderEra.get();
}

// Linux XP2 RVA 0x2b8acb0
int Techs::GetResearchCost(GameCore::TechTypes eTech) const {
    const auto index = Types::GetIndex(eTech);
    return Game::Techs::Get().GetTechCost(index, false);
}

// Linux XP2 RVA 0x2b8b8d0
int Techs::GetTurnsLeft() const {
    const auto tech = GetResearchingTech();
    return tech == TechTypes::NO_TECH ? -1 : GetTurnsLeft(tech);
}

// Linux XP2 RVA 0x2b8c830
uint Techs::NumTechs() const {
    return Game::Techs::Get().GetNumTechs();
}

// Linux XP2 RVA 0x2b8d970
int Techs::GetNumTechsResearched(bool bIncludeRepeatedTechs) const {
    std::ptrdiff_t count = 0;
    for (bool researched : m_abHasTech.get()) count += researched;
    int researched = static_cast<int>(count);
    if (bIncludeRepeatedTechs) researched += m_iNumTechsRepeated.get();
    return researched;
}

// Linux XP2 RVA 0x2b8b9b0
int Techs::EstimateTurnsTo(TechTypes tech) const {
    const auto& definitions = Definitions::GetTechnologyDefinitions();
    const auto& game = Game::Techs::Get();
    if (tech == TechTypes::NO_TECH || HasTech(tech) ||
        !definitions.At(static_cast<unsigned>(tech)) || !game.HasTech(tech)) return 0;

    unsigned total = 0;
    for (auto prereq : game.GetTechPrerequisites(tech)) total += EstimateTurnsTo(prereq);
    const int turns = GetTurnsLeft(tech);
    total += turns < 0 ? 10u * GetResearchCost(tech) : turns;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x21895d0
int Techs::GetTurnsLeft(GameCore::TechTypes eTech) const {
    return GetTurnsLeft(eTech, GetScienceYield());
}

// Linux XP2 RVA 0x2b355e0
void Techs::ChangeScienceRateChange(GameCore::FixedPoint xDelta) {
    SetScienceRateChange(GetScienceRateChange() + xDelta);
}

// Linux XP2 RVA 0x2b8a280
void Techs::Reset() {
    m_kResearchQueue.edit().Clear();
    m_iModifiedBoost = 0;
    m_xResearchOverflow = GameCore::FixedPoint(0);
    m_xScienceRateChange = GameCore::FixedPoint(0);
    m_iModifiedBoost = 0;

    const uint uiTechArraySize = Game::Techs::Get().GetNumTechs();
    m_abHasTech.edit().clear();
    m_abHasTech.edit().resize(uiTechArraySize, false);
    m_abBoostTriggered.edit().clear();
    m_abBoostTriggered.edit().resize(uiTechArraySize, false);
    m_axResearchProgress.edit().clear();
    m_axResearchProgress.edit().resize(uiTechArraySize, GameCore::FixedPoint(0));
    m_iNumRandomTechBoostsOnNewEra = 0;
    m_iNumTechsRepeated = 0;
    m_iFreeTechBoostWonderEra = 0;
}

// Linux XP2 RVA 0x2b8a950
void Techs::DoResearch() {
    GameCore::FixedPoint xBeakers = GetScienceYield();
    xBeakers = xBeakers + m_xResearchOverflow.get();
    m_xResearchOverflow = GameCore::FixedPoint(0);

    const GameCore::TechTypes eCurrentResearch = GetResearchingTech();
    if (eCurrentResearch != GameCore::TechTypes::NO_TECH) {
        ChangeResearchProgress(eCurrentResearch, xBeakers);
    } else {
        m_xResearchOverflow = xBeakers;
    }
    NotifyIfTechChange();
}

// Linux XP2 RVA 0x2b8b390

GameAttribute Techs::CalculateScienceYield(bool bIncludeSteps) const {
    GameAttribute result(bIncludeSteps, GameCore::FixedPoint(0), GameCore::FixedPoint(0));
    if (GetPlayer().GetCulture().IsInAnarchy()) {
        result.Base().AddStep("LOC_PLAYER_YIELD_SCIENCE_FROM_ANARCHY");
        return result;
    }

    const auto& cities = GetPlayer().GetCities();
    if (cities.GetCount() != 0) {
        TrackedValue cityYields(bIncludeSteps, GameCore::FixedPoint(0));
        RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator city;
        city = cities.Begin();
        for (; city != cities.End(); city++) {
            const auto& cityInstance = *city;
            cityYields.AddStep(cityInstance.GetYield(GameCore::YIELD_SCIENCE),
                               "LOC_PLAYER_YIELD_SCIENCE_FROM_CITY", cityInstance.GetName());
        }
        result.Base().AddStep(std::move(cityYields), "LOC_PLAYER_YIELD_SCIENCE_FROM_CITIES");
    }

    GameCore::FixedPoint beliefs = GetPlayer().GetReligion().GetYieldFromBeliefs(GameCore::YIELD_SCIENCE);
    result.Base().AddStep(beliefs, "LOC_PLAYER_YIELD_SCIENCE_FROM_BELIEFS");
    GameCore::FixedPoint tokens = GetPlayer().GetInfluence().GetYieldFromGivenTokens(GameCore::YIELD_SCIENCE);
    result.Base().AddStep(tokens, "LOC_PLAYER_YIELD_SCIENCE_FROM_TOKENS");
    GameCore::FixedPoint tributaries = GetPlayer().GetInfluence().GetYieldFromTributaries(GameCore::YIELD_SCIENCE);
    result.Base().AddStep(tributaries, "LOC_PLAYER_YIELD_SCIENCE_FROM_TRIBUTARIES");

    int delegations = GetPlayer().GetDiplomacy().CalculateYieldPerDelegation(GameCore::YIELD_SCIENCE);
    result.Base().AddStep(GameCore::FixedPoint(delegations), "LOC_PLAYER_YIELD_SCIENCE_DELEGATIONS");
    int embassies = GetPlayer().GetDiplomacy().CalculateYieldPerEmbassy(GameCore::YIELD_SCIENCE);
    result.Base().AddStep(GameCore::FixedPoint(embassies), "LOC_PLAYER_YIELD_EMBASSIES");
    GameCore::FixedPoint scienceRateChange = GetScienceRateChange();
    result.Base().AddStep(scienceRateChange, "LOC_PLAYER_YIELD_SCIENCE_FROM_OTHER");

    result.Modifier().AddStep(
        GetPlayer().GetInfluence().GetYieldModifierFromTributaries(GameCore::YIELD_SCIENCE),
        "LOC_PLAYER_YIELD_SCIENCE_MODIFIER_FROM_TRIBUTARIES");
    result.Modifier().AddStep(
        GetPlayer().GetGreatPeoplePoints().GetYieldModifierFromEarnedGreatPeople(GameCore::YIELD_SCIENCE),
        "LOC_PLAYER_YIELD_SCIENCE_MODIFIER_FROM_EARNED_GREAT_PEOPLE");
    result.Modifier().AddStep(
        GetPlayer().GetDiplomacy().GetScienceMultiplierFromAlliances(),
        "LOC_PLAYER_YIELD_SCIENCE_MODIFIER_FROM_ALLIANCES");
    return result;
}

// Linux XP2 RVA 0x2b8aa00
GameCore::FixedPoint Techs::GetScienceYield() const {
    return CalculateScienceYield(false).Value();
}

// Linux XP2 RVA 0x2b8aa50
GameCore::TechTypes Techs::GetResearchingTech() const {
    const auto& queue = m_kResearchQueue.get();
    return queue.IsEmpty() ? GameCore::TechTypes::NO_TECH : *queue.Front();
}

// Linux XP2 RVA 0x2b8ba90
void Techs::SetResearchingTech(GameCore::TechTypes eTech, Techs::InsertMode eWhere) {
    const auto eIndex = Types::GetIndex(eTech);
    const auto* const pkTechInfo = Definitions::GetTechnologyDefinitions().At(static_cast<uint>(eIndex));
    const auto& kGameTechs = Game::Techs::Get();
    if (!pkTechInfo || !kGameTechs.HasTech(eIndex)) return;

    bool bCanSetResearch = true;
    if (HasTech(eIndex)) bCanSetResearch = pkTechInfo->IsRepeatable();

    const auto& queue = m_kResearchQueue.get();
    bool bFrontChanged = false;
    if (eWhere == APPEND) {
        if (!bCanSetResearch || queue.Contains(eIndex)) return;
        m_kResearchQueue.edit().PushBack(eIndex);
        bFrontChanged = m_kResearchQueue.get().GetSize() == 1;
    } else if (eWhere == PREPEND) {
        if (!bCanSetResearch) return;
        if (queue.IsEmpty()) {
            m_kResearchQueue.edit().PushBack(eIndex);
        } else if (*queue.GetAt(0) != eIndex) {
            m_kResearchQueue.edit().RemoveByValue(eIndex);
            m_kResearchQueue.edit().PushFront(eIndex);
        } else {
            return;
        }
        bFrontChanged = true;
    } else if (eWhere == EXCLUSIVE) {
        if (queue.IsEmpty()) {
            if (!bCanSetResearch) return;
            m_kResearchQueue.edit().PushBack(eIndex);
            bFrontChanged = true;
        } else if (*queue.GetAt(0) == eIndex) {
            if (queue.GetSize() == 1) return;
            m_kResearchQueue.edit().Clear();
            m_kResearchQueue.edit().PushBack(eIndex);
        } else {
            if (!bCanSetResearch) return;
            m_kResearchQueue.edit().Clear();
            m_kResearchQueue.edit().PushBack(eIndex);
            bFrontChanged = true;
        }
    } else {
        return;
    }

    if (bFrontChanged) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x48062f97u),
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eIndex));
    }
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x4378a305u),
        static_cast<int>(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b8bcf0
void Techs::SetResearchingTech(const Techs::ResearchQueue& kTechs, Techs::InsertMode eWhere) {
    bool bFrontChanged = false;
    bool bQueueChanged = false;
    switch (eWhere) {
    case EXCLUSIVE:
        if (kTechs != m_kResearchQueue.get()) {
            if (m_kResearchQueue.get().GetSize() == 0) {
                bFrontChanged = kTechs.GetSize() != 0;
            } else if (kTechs.GetSize() == 0) {
                bFrontChanged = true;
            } else if (*kTechs.GetAt(0) != *m_kResearchQueue.get().GetAt(0)) {
                bFrontChanged = true;
            }
            m_kResearchQueue.edit().Clear();
            m_kResearchQueue.edit().PushBack(kTechs);
            bQueueChanged = true;
        }
        break;
    case APPEND:
        if (kTechs != m_kResearchQueue.get()) {
            const auto ePrevFront = m_kResearchQueue.get().GetSize() ? *m_kResearchQueue.get().GetAt(0) : TechTypes::NO_TECH;
            ResearchQueue techList;
            techList.PushBack(kTechs);
            techList.Remove(m_kResearchQueue.get());
            m_kResearchQueue.edit().PushBack(techList);
            const auto eNewFront = m_kResearchQueue.get().GetSize() ? *m_kResearchQueue.get().GetAt(0) : TechTypes::NO_TECH;
            bFrontChanged = eNewFront != ePrevFront;
            bQueueChanged = true;
        }
        break;
    case PREPEND:
        if (kTechs != m_kResearchQueue.get()) {
            const auto ePrevFront = m_kResearchQueue.get().GetSize() ? *m_kResearchQueue.get().GetAt(0) : TechTypes::NO_TECH;
            m_kResearchQueue.edit().Remove(kTechs);
            m_kResearchQueue.edit().PushFront(kTechs);
            const auto eNewFront = m_kResearchQueue.get().GetSize() ? *m_kResearchQueue.get().GetAt(0) : TechTypes::NO_TECH;
            bFrontChanged = eNewFront != ePrevFront;
            bQueueChanged = true;
        }
        break;
    }

    const auto eTech = m_kResearchQueue.get().GetSize() ? *m_kResearchQueue.get().GetAt(0) : TechTypes::NO_TECH;
    if (bFrontChanged)
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x48062f97u),
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eTech));
    if (bQueueChanged)
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x4378a305u),
            static_cast<int>(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b8abe0
void Techs::NotifyIfTechChange() const {
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0x592df4c8u));
}

// Linux XP2 RVA 0x2b8ac20
bool Techs::ChangeCurrentResearchProgress(GameCore::FixedPoint xChange) {
    const GameCore::TechTypes eResearchingTech = GetResearchingTech();
    return ChangeResearchProgress(eResearchingTech, xChange);
}

// Linux XP2 RVA 0x2b8ac60
bool Techs::HasTech(GameCore::TechTypes eTech) const {
    if (eTech == GameCore::TechTypes::NO_TECH) return false;
    const auto& hasTech = m_abHasTech.get();
    if (hasTech.size() <= static_cast<uint>(eTech)) return false;
    if (!Game::Techs::Get().HasTech(eTech)) return false;
    return hasTech[static_cast<std::ptrdiff_t>(eTech)];
}

// Linux XP2 RVA 0x2b8b0f0

void Techs::SetTech(GameCore::TechTypes eTech, bool bValue) {
    if (eTech == GameCore::TechTypes::NO_TECH) return;
    GameCore::Game::Instance* pGame = Context::Globals::GetGame();
    auto& techResearchedEvent = pGame->GetSignals().OnTechnologyResearched;
    const auto& technologyDefinitions = Definitions::GetTechnologyDefinitions();
    const auto& kGameTechs = Game::Techs::Get();
    const auto index = static_cast<uint>(eTech);
    if (technologyDefinitions.GetCount() <= index || !kGameTechs.HasTech(eTech)) return;

    bool bAlreadyHadTech = m_abHasTech.get()[static_cast<std::ptrdiff_t>(eTech)];
    m_abHasTech.edit()[static_cast<std::ptrdiff_t>(eTech)] = bValue;
    if (!bValue) return;

    if (bAlreadyHadTech) {
        const auto* const pkTechInfo = Definitions::GetTechnologyDefinitions().At(index);
        if (pkTechInfo && pkTechInfo->IsRepeatable()) {
            const int iNumTechsRepeated = m_iNumTechsRepeated.get() + 1;
            m_iNumTechsRepeated = iNumTechsRepeated;
        }
    }

    EditPlayer().GetSignals().OnTechAdded.Dispatch(eTech);
    EditPlayer().GetSignals().OnAiUnitEvent.Dispatch(GameCore::AI::AI_EVENT_GAIN_TECH, nullptr);
    EditPlayer().EditUnits().RecomputeAllCosts();
    EditPlayer().EditUnits().DoTechUpdates();
    EditPlayer().EditDistricts().RecomputeAllCosts();
    EditPlayer().EditDiplomacy().CheckForEarlyResearchAgreementTrigger(eTech);

    for (GameCore::Player::Instance* const otherPlayer : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        if (otherPlayer->GetID() == GetPlayer().GetID() ||
            otherPlayer->GetTeam() != GetPlayer().GetTeam()) continue;
        if (!otherPlayer->GetTechs().HasBoostBeenTriggered(eTech)) {
            otherPlayer->EditTechs().TriggerBoost(eTech, static_cast<GameCore::BoostSource>(6));
        }
    }

    techResearchedEvent.Dispatch(m_pPlayer.edit(), eTech);
}

// Linux XP2 RVA 0x2b8c840
bool Techs::HasTechFor(GameCore::UnitTypes unit) const {
    const auto& kTechs = Definitions::GetTechnologyDefinitions();
    const auto& unitInfo =
        Definitions::GetUnitDefinitions().At(static_cast<uint>(unit));
    if (unitInfo && unitInfo->GetPrereqTech() != nullptr) {
        uint prereqHash = GameCore::Utilities::MakeHash(unitInfo->GetPrereqTech());
        // Linux XP2 RVA 0x2b8dc70
        auto it = std::find_if(kTechs.begin(), kTechs.end(),
            [&prereqHash](const Definition::Technology* const& prereq) {
                return prereq->GetTypeHash() == prereqHash;
            });
        if (it != kTechs.end()) {
            return HasTech(static_cast<GameCore::TechTypes>((*it)->GetCollectionIndex()));
        }
    }
    return unitInfo != nullptr;
}

// Linux XP2 RVA 0x2b8c940
bool Techs::HasTechFor(GameCore::BuildingTypes building) const {
    const auto& kTechs = Definitions::GetTechnologyDefinitions();
    const auto& buildingInfo =
        Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
    if (buildingInfo && buildingInfo->GetPrereqTech() != nullptr) {
        uint prereqHash = GameCore::Utilities::MakeHash(buildingInfo->GetPrereqTech());
        // Linux XP2 RVA 0x2b8dc90
        auto it = std::find_if(kTechs.begin(), kTechs.end(),
            [&prereqHash](const Definition::Technology* const& prereq) {
                return prereq->GetTypeHash() == prereqHash;
            });
        if (it != kTechs.end()) {
            return HasTech(static_cast<GameCore::TechTypes>((*it)->GetCollectionIndex()));
        }
    }
    return buildingInfo != nullptr;
}

// Linux XP2 RVA 0x2b8ca40
bool Techs::HasTechFor(GameCore::ImprovementTypes improvement) const {
    const auto& kTechs = Definitions::GetTechnologyDefinitions();
    const auto& improvementInfo =
        Definitions::GetImprovementDefinitions().At(static_cast<uint>(improvement));
    if (improvementInfo && improvementInfo->GetPrereqTech() != nullptr) {
        uint prereqHash = GameCore::Utilities::MakeHash(improvementInfo->GetPrereqTech());
        // Linux XP2 RVA 0x2b8dcb0
        auto it = std::find_if(kTechs.begin(), kTechs.end(),
            [&prereqHash](const Definition::Technology* const& prereq) {
                return prereq->GetTypeHash() == prereqHash;
            });
        if (it != kTechs.end()) {
            return HasTech(static_cast<GameCore::TechTypes>((*it)->GetCollectionIndex()));
        }
    }
    return improvementInfo != nullptr;
}

// Linux XP2 RVA 0x2b8cb40
bool Techs::HasTechFor(GameCore::DistrictTypes district) const {
    const auto& kTechs = Definitions::GetTechnologyDefinitions();
    const auto& districtInfo =
        Definitions::GetDistrictDefinitions().At(static_cast<uint>(district));
    if (districtInfo && districtInfo->GetPrereqTech() != nullptr) {
        uint prereqHash = GameCore::Utilities::MakeHash(districtInfo->GetPrereqTech());
        // Linux XP2 RVA 0x2b8dcd0
        auto it = std::find_if(kTechs.begin(), kTechs.end(),
            [&prereqHash](const Definition::Technology* const& prereq) {
                return prereq->GetTypeHash() == prereqHash;
            });
        if (it != kTechs.end()) {
            return HasTech(static_cast<GameCore::TechTypes>((*it)->GetCollectionIndex()));
        }
    }
    return districtInfo != nullptr;
}

// Linux XP2 RVA 0x2b8aa80
bool Techs::ChangeResearchProgress(GameCore::TechTypes eTech, GameCore::FixedPoint xChange) {
    const auto* pkTechInfo = Definitions::GetTechnologyDefinitions().At(static_cast<uint>(eTech));
    const auto& kGameTechs = Game::Techs::Get();
    if (eTech == GameCore::TechTypes::NO_TECH || !pkTechInfo || !kGameTechs.HasTech(eTech) ||
        (HasTech(eTech) && !pkTechInfo->IsRepeatable())) {
        m_xResearchOverflow = m_xResearchOverflow.get() + xChange;
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xdca96e74u), static_cast<int>(GetPlayer().GetID()));
        return false;
    }

    GameCore::FixedPoint xProgress = m_axResearchProgress.get()[static_cast<std::ptrdiff_t>(eTech)] + xChange;
    const GameCore::FixedPoint xCost(GetResearchCost(eTech));
    if (xProgress > xCost) m_xResearchOverflow = xProgress - xCost;
    return SetResearchProgress(eTech, xProgress);
}

// Linux XP2 RVA 0x2b8acd0

bool Techs::SetResearchProgress(GameCore::TechTypes eTech, GameCore::FixedPoint iNewValue) {
    if (!Game::Techs::Get().HasTech(eTech)) return false;

    m_axResearchProgress.edit()[static_cast<std::ptrdiff_t>(eTech)] = iNewValue;
    const GameCore::FixedPoint xCost(GetResearchCost(eTech));
    if (m_axResearchProgress.get()[static_cast<std::ptrdiff_t>(eTech)] >= xCost) {
        SetTech(eTech, true);
        m_axResearchProgress.edit()[static_cast<std::ptrdiff_t>(eTech)] = 0;

        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xf621c5acu),
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eTech));

        Data::TypedVariantVectorMap variables;
        variables.SetVariant(0x772a31a3u, static_cast<int>(eTech));
        const auto& technologyDefinitions = Definitions::GetTechnologyDefinitions();
        Localization::String message;
        Localization::String summary;
        message = static_cast<const Localization::String&>(
            Localization::Lookup("LOC_NOTIFICATION_TECH_DISCOVERED_MESSAGE"));
        summary = static_cast<const Localization::String&>(
            Localization::Lookup("LOC_NOTIFICATION_TECH_DISCOVERED_SUMMARY"));
        message << technologyDefinitions.At(static_cast<uint>(eTech))->GetName();
        summary << technologyDefinitions.At(static_cast<uint>(eTech))->GetName();
        GameCore::Reporting::Notification::Send(
            GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0x715a6581u),
            message, summary, variables);

        if (GetResearchingTech() == eTech) {
            auto& queue = m_kResearchQueue.edit();
            do {
                queue.PopFront();
                if (queue.GetSize() == 0) break;
            } while (HasTech(*queue.Front()));
        }
        return true;
    }

    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x48062f97u),
        static_cast<int>(GetPlayer().GetID()), static_cast<int>(eTech));
    return false;
}

// Linux XP2 RVA 0x2b8b010
bool Techs::MoreToResearch() const {
    const auto& gameTechs = Game::Techs::Get();
    return std::any_of(gameTechs.begin(), gameTechs.end(), [this](GameCore::TechTypes eTech) {
        const auto* pkTechInfo = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(eTech));
        return pkTechInfo && (pkTechInfo->IsRepeatable() || !HasTech(eTech));
    });
}

// Linux XP2 RVA 0x2b8b080
GameCore::FixedPoint Techs::GetResearchProgress(GameCore::TechTypes eTech) const {
    if (eTech != GameCore::TechTypes::NO_TECH) {
        const auto& progress = m_axResearchProgress.get();
    if (progress.size() > static_cast<uint>(eTech) && Game::Techs::Get().HasTech(eTech)) {
            return progress[static_cast<std::ptrdiff_t>(eTech)];
        }
    }
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2b8b830
void Techs::SetScienceRateChange(GameCore::FixedPoint xNewValue) {
    if (m_xScienceRateChange.get() != xNewValue) {
        m_xScienceRateChange = xNewValue;
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xdca96e74u), static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b8b890
bool Techs::IsResearchingTech(GameCore::TechTypes eTech) {
    const auto& queue = m_kResearchQueue.get();
    return !queue.IsEmpty() && *queue.Front() == eTech;
}

// Linux XP2 RVA 0x2b8bfb0
bool Techs::CanResearch(GameCore::TechTypes eTech) const {
    if (eTech == GameCore::TechTypes::NO_TECH) return false;
    const auto* pkTechInfo = Definitions::GetTechnologyDefinitions().At(static_cast<uint>(eTech));
    if (!pkTechInfo) return false;
    const auto& kGameTechs = Game::Techs::Get();
    if (!kGameTechs.HasTech(eTech) || !IsTechRevealed(eTech)) return false;
    if (HasTech(eTech) && !pkTechInfo->IsRepeatable()) return false;
    const auto& prerequisites = kGameTechs.GetTechPrerequisites(eTech);
    for (GameCore::TechTypes ePrereqTech : prerequisites) {
        if (!HasTech(ePrereqTech)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2b8c080
bool Techs::IsTechRevealed(GameCore::TechTypes eTech) const {
    const auto* pkTechInfo = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(eTech));
    if (!pkTechInfo) return false;
    const auto* pkTechInfoXP2 = Definitions::GetTechnology_XP2Definitions().Find(pkTechInfo->GetTechnologyTypeHash());
    if (!pkTechInfoXP2 || !pkTechInfoXP2->IsHiddenUntilPrereqComplete() || HasTech(eTech) ||
        HasBoostBeenTriggered(eTech)) {
        return true;
    }
    const auto& kGameTechs = Game::Techs::Get();
    if (!kGameTechs.HasTech(eTech)) return false;
    const auto& prerequisites = kGameTechs.GetTechPrerequisites(eTech);
    if (prerequisites.empty()) return true;
    for (GameCore::TechTypes ePrereqTech : prerequisites) {
        if (HasTech(ePrereqTech)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b8cc40
bool Techs::CanTriggerBoost(GameCore::TechTypes eTech) const {
    if (!Game::Techs::Get().HasTech(eTech)) return false;
    const auto& kTechDefinitions = Definitions::GetTechnologyDefinitions();
    for (const auto& kBoost : Definitions::GetBoostDefinitions()) {
        if (!kBoost->GetTechnologyReference()) continue;
        const auto* pszBoostTechnology = kBoost->GetTechnologyType();
        const auto* pkTechnology = kTechDefinitions.At(static_cast<uint>(eTech));
        if (std::strcmp(pszBoostTechnology, pkTechnology->GetTechnologyType()) == 0) {
            return GameCore::Boost::Manager::CanTriggerThisBoost(kBoost, m_pPlayer.get());
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b8c1c0

void Techs::TriggerBoost(GameCore::TechTypes eTech, GameCore::BoostSource eSource) {
    if (!Game::Techs::Get().HasTech(eTech) || HasBoostBeenTriggered(eTech) || HasTech(eTech)) return;

    m_abBoostTriggered.edit()[static_cast<std::ptrdiff_t>(eTech)] = true;
    const GameCore::FixedPoint xProgress = GetResearchProgress(eTech);
    const auto& technologies = Definitions::GetTechnologyDefinitions();
    const auto* technology = technologies.At(static_cast<uint>(eTech));
    for (const auto& boost : Definitions::GetBoostDefinitions()) {
        if (!boost->GetTechnologyReference()) continue;
        if (std::strcmp(boost->GetTechnologyType(),
                        technologies.At(static_cast<uint>(eTech))->GetTechnologyType()) != 0) continue;

        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xbf48fda8u, static_cast<uint>(eTech)),
            static_cast<int>(GetPlayer().GetID()), xProgress.AsInt(), static_cast<int>(eSource));

        Data::TypedVariantVectorMap variables;
        variables.SetVariant(0x772a31a3u, static_cast<int>(eTech));
        variables.SetVariant(0xf9eab12fu, xProgress.AsInt());
        variables.SetVariant(0xb5a70b6cu, static_cast<int>(eSource));
        Localization::String message;
        Localization::String summary;
        message = static_cast<const Localization::String&>(
            Localization::Lookup("LOC_NOTIFICATION_TECH_BOOST_MESSAGE"));
        summary = static_cast<const Localization::String&>(
            Localization::Lookup("LOC_NOTIFICATION_TECH_BOOST_SUMMARY"));
        message << technology->GetName();
        summary << boost->GetBoost();
        GameCore::Reporting::Notification::Send(
            GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0x223fbe46u),
            message, summary, variables);

        if (auto* game = Context::Globals::EditGame()) {
            game->GetSignals().OnTechnologyBoostTriggered.Dispatch(m_pPlayer.edit(), eTech);
        }

        GameCore::FixedPoint xCost(GetResearchCost(eTech));
        const GameCore::FixedPoint xZero(0);
        if (xCost > xZero) {
            const GameCore::FixedPoint xBoost(GameCore::Boost::Manager::GetBoostValue(boost));
            const GameCore::FixedPoint xRatio = xBoost / xCost;
            const GameCore::FixedPoint xPercent = xRatio * GameCore::FixedPoint(100) +
                GameCore::FixedPoint(GetModifiedBoost());
            const int iAward = xCost.ScaleByPercentage(xPercent, nullptr).AsInt();
            const GameCore::FixedPoint xRemaining = xCost - xProgress;
            const GameCore::FixedPoint xAward(iAward);
            ChangeResearchProgress(eTech, xRemaining <= xAward ? xRemaining : xAward);
        }
        break;
    }
    m_pPlayer->EditDiplomacy().CheckForEarlyResearchAgreementTrigger(eTech);
}

// Linux XP2 RVA 0x2b8c170
bool Techs::HasBoostBeenTriggered(GameCore::TechTypes eTech) const {
    if (eTech == GameCore::TechTypes::NO_TECH) return false;
    const auto& hasBoost = m_abBoostTriggered.get();
    if (hasBoost.size() <= static_cast<uint>(eTech)) return false;
    if (!Game::Techs::Get().HasTech(eTech)) return false;
    return hasBoost[static_cast<std::ptrdiff_t>(eTech)];
}

// Linux XP2 RVA 0x2b8da30
void Techs::OnPlayerTechResearched(GameCore::Player::Instance* player, GameCore::TechTypes techType) {
    if (!player || !player->IsMajor() || HasTech(techType) || GetPlayer().IsMajor() || GetPlayer().IsBarbarian()) return;

    const int numLivingMajors = Manager::GetInstance().GetAliveMajorsCount();
    const int numNeeded = std::max(1, (numLivingMajors * 50 + 50) / 100);
    int curCount = 0;
    for (GameCore::Player::Instance* major : Manager::GetInstance().GetAliveMajors()) {
        curCount += major->GetTechs().HasTech(techType);
    }
    if (curCount >= numNeeded) {
        SetResearchProgress(techType, GameCore::FixedPoint(GetResearchCost(techType) - 1));
    }
}

// Linux XP2 RVA 0x2b8b8f0

int Techs::GetTurnsLeft(GameCore::TechTypes eTech, GameCore::FixedPoint xBeakersPerTurn) const {
    if (eTech == GameCore::TechTypes::NO_TECH) return -1;

    int iCost = GetResearchCost(eTech);
    GameCore::FixedPoint xProgressSoFar = GetResearchProgress(eTech);
    const GameCore::FixedPoint xZero(0);
    const GameCore::FixedPoint& xOverflow =
        xZero < m_xResearchOverflow.get() ? m_xResearchOverflow.get() : xZero;
    xProgressSoFar = xProgressSoFar + xOverflow;
    return GameCore::Utilities::ComputeTurnsLeft(iCost, xProgressSoFar, xBeakersPerTurn);
}

// Linux XP2 RVA 0x2b8c6b0
void Techs::SetAllTechsByPreviousEra(GameCore::EraTypes eEraType) {
    auto* game = Context::Globals::GetGame();
    auto& signals = game->GetSignals();
    const auto* era = Definitions::GetEraDefinitions().At(static_cast<uint>(eEraType));
    Definitions::GetEraDefinitions();
    if (era->GetChronologyIndex() < 2) return;

    const auto& gameTechs = Game::Techs::Get();
    auto tech = gameTechs.begin();
    const auto techEnd = gameTechs.end();
    if (tech == techEnd) return;

    auto& technologyResearched = signals.OnTechnologyResearched;
    for (; tech != techEnd; ++tech) {
        const GameCore::TechTypes eTech = *tech;
        const auto* techInfo = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(eTech));
        if (!techInfo) continue;
        if (!techInfo->GetEraReference()) continue;
        const int eraChronology = era->GetChronologyIndex();
        if (eraChronology <= techInfo->GetEraReference()->GetChronologyIndex()) continue;

        m_abHasTech.edit()[static_cast<std::ptrdiff_t>(static_cast<int>(eTech))] = true;
        EditPlayer().EditUnits().RecomputeAllCosts();
        EditPlayer().EditDistricts().RecomputeAllCosts();
        technologyResearched.Dispatch(m_pPlayer.edit(), eTech);
    }
}

// Linux XP2 RVA 0x2b8cd10
void Techs::ReverseBoost(GameCore::TechTypes eTech) {
    const auto eIndex = GameCore::Types::GetIndex(eTech);
    m_abBoostTriggered.edit()[static_cast<std::ptrdiff_t>(eIndex)] = false;
    SetResearchProgress(eIndex, GameCore::FixedPoint(0));
}

// Linux XP2 RVA 0x2b8d010

void Techs::GrantAllBoostsByEra(GameCore::EraTypes eStartEra, GameCore::EraTypes eEndEra) {
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1> technologies;
    const auto& eras = Definitions::GetEraDefinitions();
    const auto* start = eras.At(static_cast<uint>(eStartEra));
    const auto* end = eras.At(static_cast<uint>(eEndEra));
    if (start && end) {
        const int firstChronology = start->GetChronologyIndex();
        const int lastChronology = end->GetChronologyIndex();
        const auto& gameTechs = Game::Techs::Get();
        const auto erasEnd = eras.end();
        for (auto era = eras.begin(); era != erasEnd; ++era) {
            const auto* definition = *era;
            if (definition->GetChronologyIndex() < firstChronology) continue;
            if (definition->GetChronologyIndex() > lastChronology) continue;
            const auto& references = definition->GetTechCollectionReference();
            for (auto tech = references.begin(); tech != references.end(); ++tech) {
                if (!*tech || !GameCore::Boost::Manager::HasBoost(*tech)) continue;
                const auto index = static_cast<GameCore::TechTypes>((*tech)->GetCollectionIndex());
                if (gameTechs.HasTech(index) && !HasTech(index) && !HasBoostBeenTriggered(index)) {
                    technologies.push_back(index, 1);
                }
            }
        }
    }
    if (technologies.size() > 0) {
        for (uint i = 0; i < static_cast<uint>(technologies.size()); ++i) {
            TriggerBoost(technologies.GetElement(i), static_cast<GameCore::BoostSource>(2));
        }
    }
}

// Linux XP2 RVA 0x2b8cd70

void Techs::GrantRandomBoostsByEra(int iNumFreeBoosts, GameCore::EraTypes eStartEra,
                                  GameCore::EraTypes eEndEra) {
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1> technologies;
    const auto& eras = Definitions::GetEraDefinitions();
    const auto* start = eras.Find(static_cast<uint>(eStartEra));
    const auto* end = eras.Find(static_cast<uint>(eEndEra));
    if (start && end) {
        const int firstChronology = start->GetChronologyIndex();
        const int lastChronology = end->GetChronologyIndex();
        const auto& gameTechs = Game::Techs::Get();
        const auto erasEnd = eras.end();
        for (auto era = eras.begin(); era != erasEnd; ++era) {
            const auto* definition = *era;
            if (definition->GetChronologyIndex() < firstChronology) continue;
            if (definition->GetChronologyIndex() > lastChronology) continue;
            const auto& references = definition->GetTechCollectionReference();
            for (auto tech = references.begin(); tech != references.end(); ++tech) {
                if (!*tech || !GameCore::Boost::Manager::HasBoost(*tech)) continue;
                GameCore::TechTypes index = static_cast<GameCore::TechTypes>((*tech)->GetCollectionIndex());
                if (gameTechs.HasTech(index) && !HasTech(index) && !HasBoostBeenTriggered(index)) {
                    technologies.push_back(index, 1);
                }
            }
        }
    }

    auto random = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    AutoVariableString kLogMessage("Choosing random tech boost to grant based on era");
    const int iPlayer = static_cast<int>(GetPlayer().GetID());
    kLogMessage << iPlayer;
    for (int i = 0; i < iNumFreeBoosts && technologies.size() > 0; ++i) {
        TriggerBoost(technologies.RemoveAtRandom(&random, kLogMessage.c_str()),
                     static_cast<GameCore::BoostSource>(3));
    }
}

// Linux XP2 RVA 0x2b8d500
void Techs::GrantRandomTechs(int iNumTechs) {
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1> technologies;
    const auto& gameTechs = Game::Techs::Get();
    for (GameCore::TechTypes eTech : gameTechs) {
        const auto* tech = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(eTech));
        if (tech && !HasTech(eTech) && CanResearch(eTech)) technologies.push_back(eTech, 1);
    }

    auto random = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    for (int i = 0; i < iNumTechs && technologies.size() > 0; ++i) {
        const auto eTech = technologies.RemoveAtRandom(
            &random, "Choosing random tech to grant based on era");
        if (!HasTech(eTech)) SetResearchProgress(eTech, GameCore::FixedPoint(GetResearchCost(eTech)));
    }
}

// Linux XP2 RVA 0x2b8d220

void Techs::GrantRandomBoostGoodyHut(int iNumFreeBoosts, GameCore::BoostSource eSource) {
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1> technologies;
    const auto& eras = Definitions::GetEraDefinitions();
    const auto& gameTechs = Game::Techs::Get();
    const GameCore::Definition::Era* earliest = nullptr;
    for (auto techType = gameTechs.begin(); techType != gameTechs.end(); ++techType) {
        const auto* technology = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(*techType));
        if (!technology || HasTech(*techType) || HasBoostBeenTriggered(*techType)) continue;
        if (earliest && technology->GetEraReference()->GetChronologyIndex() >= earliest->GetChronologyIndex())
            continue;
        if (technology->GetBoostCollectionReference().GetCount() == 0) continue;
        earliest = technology->GetEraReference();
    }

    if (earliest) {
        for (auto era = eras.begin(); era != eras.end(); ++era) {
            const auto* definition = *era;
            if (definition->GetChronologyIndex() != earliest->GetChronologyIndex()) continue;
            const auto& references = definition->GetTechCollectionReference();
            for (auto technology = references.begin(); technology != references.end(); ++technology) {
                if (!*technology || !GameCore::Boost::Manager::HasBoost(*technology)) continue;
                GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>((*technology)->GetCollectionIndex());
                if (gameTechs.HasTech(eTech) && !HasTech(eTech) && !HasBoostBeenTriggered(eTech))
                    technologies.push_back(eTech, 1);
            }
        }
    }

    auto random = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    for (int i = 0; i < iNumFreeBoosts && technologies.size() > 0; ++i) {
        const auto eTech = technologies.RemoveAtRandom(
            &random, "Choosing random tech boost to grant based on era");
        if (!HasBoostBeenTriggered(eTech)) TriggerBoost(eTech, eSource);
    }
}

// Linux XP2 RVA 0x2b8d710

GameCore::TechTypes Techs::FindBestTechtoStealFromPlayer(GameCore::PlayerTypes targetPlayer) const {
    GameCore::TechTypes eReturnValue = GameCore::TechTypes::NO_TECH;
    if (targetPlayer == GameCore::PlayerTypes::NO_PLAYER) return eReturnValue;

    const GameCore::Player::Instance& kSpyingPlayer = GetPlayer();
    const GameCore::Player::Instance& kTargetedPlayer = Context::Globals::GetPlayer(targetPlayer);
    eastl::vector<GameCore::TechTypes> aCriticalBoostsToSteal;
    eastl::vector<GameCore::TechTypes> aNormalBoostsToSteal;
    const auto& kGameTechs = Game::Techs::Get();
    for (GameCore::TechTypes eTech : kGameTechs) {
        const auto* const pkTechInfo = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(eTech));
        if (!pkTechInfo) continue;
        if (!kTargetedPlayer.GetTechs().HasTech(eTech) &&
            !kTargetedPlayer.GetTechs().HasBoostBeenTriggered(eTech)) continue;
        if (kSpyingPlayer.GetTechs().HasTech(eTech) ||
            kSpyingPlayer.GetTechs().HasBoostBeenTriggered(eTech) || pkTechInfo->IsRepeatable()) continue;
        if (pkTechInfo->IsCritical()) aCriticalBoostsToSteal.push_back(eTech);
        else aNormalBoostsToSteal.push_back(eTech);
    }
    if (aCriticalBoostsToSteal.size() > 0)
        eReturnValue = aCriticalBoostsToSteal[aCriticalBoostsToSteal.size() - 1];
    else if (aNormalBoostsToSteal.size() > 0)
        eReturnValue = aNormalBoostsToSteal[aNormalBoostsToSteal.size() - 1];
    return eReturnValue;
}

// Linux XP2 RVA 0x2b8db60
void Techs::OnBuildingConstructed(GameCore::City::Instance* city, GameCore::BuildingTypes building,
                                 int, bool originalConstruction) {
    if (city->GetOwner() != GetPlayer().GetID() || !originalConstruction) return;
    if (GetFreeTechBoostWonderEra() <= 0) return;
    const auto* definition = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(building));
    if (!definition || !definition->IsIsWonder() || !definition->IsIsWonder()) return;
    const auto era = GameCore::Rules::Era::Get().GetEraOfPrereqs(building);
    if (era == GameCore::EraTypes::NO_ERA) return;
    GrantRandomBoostsByEra(GetFreeTechBoostWonderEra(), era, era);
}

// Linux XP2 RVA 0x2b8d680
void Techs::SetNumFreeTechBoostOnNewEra(int numBoosts, bool applyImmediately) {
    m_iNumRandomTechBoostsOnNewEra = m_iNumRandomTechBoostsOnNewEra.get() + numBoosts;
    if (applyImmediately) {
        const auto ePlayerEra = m_pPlayer->GetEra();
        if (numBoosts > 0 && ePlayerEra != GameCore::EraTypes::NO_ERA) {
            GrantRandomBoostsByEra(numBoosts, m_pPlayer->GetEra(), m_pPlayer->GetEra());
        }
    }
}

// Linux XP2 RVA 0x2b8d8e0
int Techs::GetPercentCompleteAllTechs() const {
    const auto& kGameTechs = Game::Techs::Get();
    const uint uiNumPossible = kGameTechs.GetNumTechs();
    int iPercentComplete = 100;
    if (uiNumPossible != 0) {
        int iNumResearched = 0;
        for (GameCore::TechTypes eTech : kGameTechs) iNumResearched += HasTech(eTech);
        if (iNumResearched <= uiNumPossible) {
            iPercentComplete = iNumResearched * 100 / static_cast<int>(uiNumPossible);
        }
    }
    return iPercentComplete;
}

// Linux XP2 RVA 0x2b8d9e0
void Techs::OnPlayerEraChanged(GameCore::Player::Instance* player, GameCore::EraTypes eraType) {
    if (player->GetID() == GetPlayer().GetID() && m_iNumRandomTechBoostsOnNewEra.get() > 0) {
        GrantRandomBoostsByEra(m_iNumRandomTechBoostsOnNewEra.get(), eraType, eraType);
    }
}

} // namespace GameCore::Player
