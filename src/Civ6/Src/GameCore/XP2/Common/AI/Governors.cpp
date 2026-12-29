#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/GovernorAnalysis.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include <algorithm>
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Reconstruction/inc/GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/AI/Governors.cpp.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "au/GameCore/AI/GovernorAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2115780
OStream& operator<<(OStream& stream, const GameCore::AI::GovernorAnalysis& value) {
    const int version = 4;
    stream << version;
    stream << (value.m_player ? value.m_player->GetID() : static_cast<GameCore::PlayerTypes>(-1));
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_governor),
                     GameCore::Definitions::GetGovernorDefinitions());
    stream << value.m_cityIds;
    stream << value.m_values;
    return stream;
}

// Linux XP2 RVA 0x2115810
IStream& operator>>(IStream& stream, GameCore::AI::GovernorAnalysis& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    ReadVersioned(stream, player, version, 2, GameCore::PlayerTypes(-1));
    if (player != GameCore::PlayerTypes(-1)) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    }
    if (version <= 2) {
        unsigned int cityId;
        ReadVersioned(stream, cityId, version, 2, GameCore::INVALID_ID);
    }
    value.m_governor = static_cast<GameCore::GovernorTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGovernorDefinitions(), version, 2, -1));
    if (version <= 2) {
        GameCore::FixedPoint score;
        ReadVersioned(stream, score, version, 2, GameCore::FixedPoint(0));
    }
    if (version <= 3) {
        Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0>> cityIds;
        ReadVersioned(stream, cityIds, version, 3, cityIds);
    }
    ReadVersioned(stream, value.m_cityIds, version, 4, value.m_cityIds);
    ReadVersioned(stream, value.m_values, version, 3, value.m_values);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/GovernorPromotionAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21159c0
OStream& operator<<(OStream& stream, const GameCore::AI::GovernorPromotionAnalysis& value) {
    const int version = 2;
    stream << version;
    stream << (value.m_player ? value.m_player->GetID() : static_cast<GameCore::PlayerTypes>(-1));
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_promotion),
                     GameCore::Definitions::GetGovernorPromotionDefinitions());
    stream << value.m_forGovernors;
    stream << value.m_value;
    return stream;
}

// Linux XP2 RVA 0x2115a50
IStream& operator>>(IStream& stream, GameCore::AI::GovernorPromotionAnalysis& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    if (player != GameCore::PlayerTypes(-1)) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    }
    const auto promotion = static_cast<GameCore::GovernorPromotionTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetGovernorPromotionDefinitions()));
    value.m_promotion = promotion;
    ReadVersioned(stream, value.m_forGovernors, version, 2, value.m_forGovernors);
    if (version <= 1) {
        GameCore::GovernorTypes governor;
        stream >> governor;
        const auto& definitions = GameCore::Definitions::GetGovernorDefinitions();
        const auto& governors = GameCore::Player::Governors::Get(player);
        for (const auto* definition : definitions) {
            if (governors.CanEverEarnPromotion(
                    static_cast<GameCore::GovernorTypes>(definition->GetCollectionIndex()), promotion)) {
                value.m_forGovernors.push_back(
                    static_cast<GameCore::GovernorTypes>(definition->GetCollectionIndex()));
            }
        }
    }
    stream >> value.m_value;
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Governors.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2115ba0
OStream& operator<<(OStream& stream, const GameCore::AI::Governors& value) {
    const int version = 3;
    stream << version;
    stream << (value.m_player.IsNULL() ? GameCore::PlayerTypes(-1) : value.m_player->GetID());
    stream << value.m_doneOffTurn;
    stream << value.m_governorAnalyzers;
    stream << value.m_governorPromotionAnalyzers;
    return stream;
}

// Linux XP2 RVA 0x2115c40
IStream& operator>>(IStream& stream, GameCore::AI::Governors& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player = GameCore::PlayerTypes(-1);
    stream >> player;
    if (player != GameCore::PlayerTypes(-1)) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    }
    value.InitArchive();
    value.InitializeLists();
    ReadVersioned(stream, value.m_doneOffTurn, version, 3, false);
    stream >> value.m_governorAnalyzers;
    value.m_governorPromotionAnalyzers.edit().Reset();
    ReadVersioned(stream, value.m_governorPromotionAnalyzers, version, 2,
                  value.m_governorPromotionAnalyzers);
    return stream;
}

} // namespace Serialization

// The final FixedPoint copy in the generated analysis records can unwind in XP2.

namespace GameCore::AI {

// Linux XP2 RVA 0x2116c00
const GameCore::AI::Governors & Governors::Get(const GameCore::Player::IInstance & player) {
    return static_cast<const Governors &>(*player.GetAIComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2116c70
GameCore::AI::Governors & Governors::Edit(GameCore::Player::IInstance & player) {
    return static_cast<Governors &>(*player.EditAIComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2116d00
GameCore::AI::Governors * Governors::Create() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/Governors.cpp",
                0x186, 0x33, 0) Governors();
}

// Linux XP2 RVA 0x2116c50
GameCore::AI::Governors & Governors::Edit(GameCore::Player::IInstance * player) {
    return static_cast<Governors &>(*player->EditAIComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2116bb0
const GameCore::AI::Governors & Governors::Get(GameCore::PlayerTypes player) {
    const auto & instance = GameCore::Player::Manager::GetInstance().GetPlayer(player);
    return static_cast<const Governors &>(*instance.GetAIComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2117060
void Governors::Initialize(GameCore::Player::IInstance * player) {
    m_player = static_cast<GameCore::Player::Instance *>(player);
    InitArchive();
    InitializeLists();
}

// Linux XP2 RVA 0x2116c90
void Governors::Register(const char * componentID, GameCore::Player::CreateAIComponentFunc create) {
    ms_uiComponentIndex = GameCore::Player::Manager::GetInstance().RegisterAIComponent(componentID, create);
}

// Linux XP2 RVA 0x21170b0
void Governors::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_offTurnSignal.Unsubscribe();
    m_receivedContractSignal.Unsubscribe();
    m_startTurnSignal.Unsubscribe();
    m_player = nullptr;
}

// Linux XP2 RVA 0x2118170
bool Governors::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    return false;
}

// Linux XP2 RVA 0x2115d40
void Governors::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? GameCore::Player::ComponentID{m_player->GetID(), 0,
                                        GameCore::Player::ComponentID::AI_GOVERNORS}.GetBits()
        : UINT32_MAX);
    GameCore::Context::Globals::GetLogging()->SetLogFileName(
        AI_GOVERNOR_LOGGING, L"AI_Governors.csv", 0,
        "Game Turn, Player, Governor, Assignment, Promotions");
    GameCore::Context::Globals::GetLogging()->SetTypeEnabled(
        AI_GOVERNOR_LOGGING,
        GameCore::Context::Globals::GetLogging()->IsEnabled(0x10b39140));
}

// Linux XP2 RVA 0x2117660
void Governors::LogGovernorAnalysis() const {
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0xc048889e);
    if (!log || !log->IsEnabled()) return;
    if (!m_player->IsMajor()) return;

    const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const auto & governorDefs = GameCore::Definitions::GetGovernorDefinitions();
    for (const auto & governorDef : governorDefs) {
        String::Basic scores("");
        String::Basic addition("");
        scores.Format("%d, %d, %s, %d", turn, m_player->GetID(),
                      governorDef->GetGovernorType(),
                      m_governorAnalyzers.get()[governorDef->GetCollectionIndex()]
                          .Value().AsInt());
        for (const auto * const & promotion : governorDef->GetPromotionCollection()) {
            if (!promotion) continue;
            const auto & analysis = m_governorPromotionAnalyzers.get()[promotion->GetCollectionIndex()];
            addition.Format(", %d:%s", analysis.Value().AsInt(), promotion->GetGovernorPromotionType());
            scores += addition;
        }
        log->Message(scores.c_str());
    }
}
// Linux XP2 RVA 0x2118080
GameCore::AI::OffTurnProcessingStatus Governors::DoOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    GameCore::AI::OffTurnProcessingStatus status =
        GameCore::AI::OffTurnProcessingStatus::NOT_PROCESSED;
    if (!m_doneOffTurn.get() && m_player->GetGrandStrategicAI().GetUnitProduction().IsReady() &&
        m_player->GetCultureAI().HasAnalyzedPolicyTree() &&
        m_player->GetDiplomaticAI().HasAnalyzedDiplomaticRelations()) {
        GameCore::AI::GlobalAi & globalAi = GameCore::Context::Globals::GetGame()->GetGlobalAi();
        globalAi.SubmitJob(m_governorAnalyzer, "Governor Analyzer");
        globalAi.RunJobs();
        m_doneOffTurn = true;
        status = shouldContinue();
    }
    return status;
}

// Linux XP2 RVA 0x2117eb0
GameCore::FixedPoint Governors::BestGovernorValue() const {
    const GameCore::Player::Governors & playerGovernors =
        GameCore::Player::Governors::Get(m_player->GetID());
    GameCore::FixedPoint bestValue(0);
    for (uint governor = 0;
         governor < GameCore::Definitions::GetGovernorDefinitions().GetCount(); ++governor) {
        if (playerGovernors.HasGovernor(static_cast<GameCore::GovernorTypes>(governor))) {
            for (const auto & promotionAnalysis : m_governorPromotionAnalyzers.get()) {
                if (promotionAnalysis.HasGovernor(static_cast<GameCore::GovernorTypes>(governor)) &&
                    promotionAnalysis.Value() > bestValue) {
                    bestValue = promotionAnalysis.Value();
                }
            }
        } else {
            bestValue = std::max(bestValue, m_governorAnalyzers.get()[governor].Value());
        }
    }
    return bestValue;
}

// Linux XP2 RVA 0x2116d70
Governors::Governors()
    : m_syncArchive(*this, "AI::Governors", AutoVariable::GetSyncManager()),
      m_doneOffTurn("m_doneOffTurn", m_syncArchive, false, false),
      m_governorAnalyzers("m_governorAnalyzers", m_syncArchive),
      m_governorPromotionAnalyzers("m_governorPromotionAnalyzers", m_syncArchive) {}

// Linux XP2 RVA 0x2115e10
void Governors::InitializeLists() {
    m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
        GameCore::Message::Slot(this, &Governors::DoOffTurn));
    m_receivedContractSignal = m_player->GetSignals().OnReceivedNewContract.Subscribe(
        GameCore::Message::Slot(this, &Governors::ReceiveContract));
    m_startTurnSignal = m_player->GetSignals().OnStartNewTurn.Subscribe(
        [this](GameCore::AI::Control::ControlPriority) {
            m_doneOffTurn.edit() = false;
            m_governorAnalyzer.ResetTurn();
            return true;
        });

    m_governorAnalyzers.edit().Reset();
    m_governorPromotionAnalyzers.edit().Reset();
    for (uint i = 0; i < GameCore::Definitions::GetGovernorDefinitions().GetCount(); ++i) {
        m_governorAnalyzers.edit()[static_cast<int>(i)].Initialize(
            static_cast<GameCore::GovernorTypes>(i), m_player.get());
    }
    for (uint i = 0; i < GameCore::Definitions::GetGovernorPromotionDefinitions().GetCount(); ++i) {
        m_governorPromotionAnalyzers.edit()[static_cast<int>(i)].Initialize(
            static_cast<GameCore::GovernorPromotionTypes>(i), m_player.get());
    }
    m_governorAnalyzer.Initialize(m_governorAnalyzers.edit(), m_governorPromotionAnalyzers.edit(),
                                  m_player->IsMajor());
}

// Linux XP2 RVA 0x2117120
void Governors::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool) {
    if (priority != static_cast<GameCore::AI::Control::ControlPriority>(2)) return;
    LogGovernorAnalysis();
    if (m_player->IsHuman()) return;

    const GameCore::Player::Governors & playerGovernors =
        GameCore::Player::Governors::Get(m_player.get());
    GameCore::FixedPoint bestScore(0);
    if (playerGovernors.CanAppoint() || playerGovernors.CanPromote()) {
        const auto & kGovernors = GameCore::Definitions::GetGovernorDefinitions();
        const auto & governorPromotions = GameCore::Definitions::GetGovernorPromotionDefinitions();
        (void)governorPromotions;
        GameCore::GovernorTypes bestGovernor = static_cast<GameCore::GovernorTypes>(-1);
        GameCore::GovernorPromotionTypes bestPromotion = static_cast<GameCore::GovernorPromotionTypes>(-1);
        for (auto it = kGovernors.begin(); it != kGovernors.end(); ++it) {
            const auto & governorDefinition = *it;
            const GameCore::GovernorTypes governor =
                static_cast<GameCore::GovernorTypes>(governorDefinition->GetCollectionIndex());
            if (!playerGovernors.HasGovernor(governor)) {
                if (m_governorAnalyzers.get()[static_cast<int>(governor)].Value() > bestScore) {
                    bestScore = m_governorAnalyzers.get()[static_cast<int>(governor)].Value();
                    bestPromotion = static_cast<GameCore::GovernorPromotionTypes>(-1);
                    bestGovernor = governor;
                }
            } else {
                for (const auto * const & promotion : governorDefinition->GetPromotionCollection()) {
                    if (!promotion) continue;
                    if (m_governorPromotionAnalyzers.get()[
                            static_cast<int>(promotion->GetCollectionIndex())].Value() > bestScore) {
                        if (playerGovernors.GetGovernor(governor)) {
                            if (!playerGovernors.GetGovernor(governor)->HasPromotion(
                                    static_cast<GameCore::GovernorPromotionTypes>(
                                        promotion->GetCollectionIndex()))) {
                                if (playerGovernors.CanEarnPromotion(
                                        playerGovernors.GetGovernor(governor),
                                        static_cast<GameCore::GovernorPromotionTypes>(
                                            promotion->GetCollectionIndex()))) {
                                    if (m_governorPromotionAnalyzers.get()[
                                            static_cast<int>(promotion->GetCollectionIndex())].Value() >
                                        bestScore) {
                                        bestScore = m_governorPromotionAnalyzers.get()[
                                            static_cast<int>(promotion->GetCollectionIndex())].Value();
                                        bestPromotion = static_cast<GameCore::GovernorPromotionTypes>(
                                            promotion->GetCollectionIndex());
                                        bestGovernor = governor;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        if (bestGovernor != static_cast<GameCore::GovernorTypes>(-1)) {
            if (bestPromotion != static_cast<GameCore::GovernorPromotionTypes>(-1)) {
                GameCore::Player::Operations::Request promoteGovernorRequest;
                GameCore::Player::Operations::ParameterMap promoteGovernorData;
                promoteGovernorData.SetVariant(0xaf5e1625u, static_cast<int>(bestGovernor));
                promoteGovernorData.SetVariant(0x6d4bd4eau, static_cast<int>(bestPromotion));
                GameCore::Player::Operations::Manager::MakeRequest(
                    m_player->GetID(), GameCore::Player::Operations::Types::PROMOTE_GOVERNOR,
                    promoteGovernorData, &promoteGovernorRequest);
                if (GameCore::Player::Operations::Manager::CanStart(
                        m_player->GetID(), promoteGovernorRequest, false, nullptr)) {
                    GameCore::Messages::PlayerOperation promoteGovernor(
                        m_player->GetID(), promoteGovernorRequest);
                    promoteGovernor.Execute();
                }
            } else {
                GameCore::Player::Operations::Request appointGovernorRequest;
                GameCore::Player::Operations::ParameterMap appointGovernorData;
                appointGovernorData.SetVariant(0xaf5e1625u, static_cast<int>(bestGovernor));
                GameCore::Player::Operations::Manager::MakeRequest(
                    m_player->GetID(), GameCore::Player::Operations::Types::APPOINT_GOVERNOR,
                    appointGovernorData, &appointGovernorRequest);
                if (GameCore::Player::Operations::Manager::CanStart(
                        m_player->GetID(), appointGovernorRequest, false, nullptr)) {
                    GameCore::Messages::PlayerOperation appointGovernor(
                        m_player->GetID(), appointGovernorRequest);
                    appointGovernor.Execute();
                }
            }
        }
    }
    DoKnapsackAssignments();
}

// Linux XP2 RVA 0x21178e0
void Governors::DoKnapsackAssignments() {
    ::Types::Vector<GameCore::Player::CityID, ::Types::LinearAlloc::Default<1, 0>> cityIds;
    const auto & playerCities = m_player->GetCities();
    const uint numPlayerCities = playerCities.GetCount();
    const int numMinors = GameCore::Player::Manager::GetInstance().GetAliveMinorsCount();
    const uint numTotal = numPlayerCities + static_cast<uint>(numMinors) + 1;
    cityIds.assign(numTotal,
                   GameCore::Player::CityID(static_cast<GameCore::PlayerTypes>(-1), UINT32_MAX));

    int cityCount = 1;
    for (const auto & playerCity : playerCities) {
        cityIds[cityCount] = playerCity.GetComponentID();
        ++cityCount;
    }
    for (const auto & minorCiv : GameCore::Player::Manager::GetInstance().GetAliveMinors()) {
        auto * const capital = minorCiv->GetCities().GetCapitalCity();
        if (capital) cityIds[cityCount] = capital->GetComponentID();
        ++cityCount;
    }

    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> govsAssigned;
    govsAssigned.assign(cityIds.size(), -1);
    const auto & playerGovernors = GameCore::Player::Governors::Get(m_player->GetID());
    const auto setup = [&playerGovernors, &cityIds, &govsAssigned](
                           GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector & assignments) {
        for (const auto & governor : playerGovernors) {
            if (!governor.GetAssignedCity()) continue;
            const auto cityBegin = cityIds.begin();
            const auto found = std::find(
                cityIds.begin(), cityIds.end(), governor.GetAssignedCity()->GetComponentID());
            const int cityIndex = static_cast<int>(found - cityBegin);
            if (static_cast<int>(assignments.size()) > cityIndex) {
                assignments[static_cast<uint>(governor.GetType())] = cityIndex;
                govsAssigned[cityIndex] = static_cast<int>(governor.GetType());
            }
        }
    };
    const auto profit = [this, &playerGovernors, &cityIds](uint govIndex, uint cityIndex, uint) -> uint {
        if (!playerGovernors.HasGovernor(static_cast<GameCore::GovernorTypes>(govIndex)))
            return UINT32_MAX;
        return static_cast<uint>(m_governorAnalyzers.get()[static_cast<int>(govIndex)]
                                     .Value(cityIds[cityIndex]).AsInt());
    };
    const auto weight = [](uint, uint) -> uint { return 1; };
    const auto capacity = [](uint) -> uint { return 1; };
    const auto assign = [&govsAssigned](uint governorIndex, uint cityIndex, uint, int) -> int {
        const int displaced = govsAssigned[static_cast<uint>(cityIndex)];
        govsAssigned[static_cast<uint>(cityIndex)] = static_cast<int>(governorIndex);
        return displaced;
    };
    const auto singleKnapsack = [](
        GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector weights,
        GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector profits,
        uint cap) -> GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector {
        GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector selected;
        selected.assign(weights.size(), 0);
        if (cap == 0) return selected;
        const auto best = std::max_element(profits.begin(), profits.end());
        if (best != profits.end() && *best > 0)
            selected[static_cast<uint>(best - profits.begin())] = 1;
        return selected;
    };
    auto assignments = GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
        GameCore::Definitions::GetGovernorDefinitions().GetCount(), cityIds.size(),
        setup, profit, weight, capacity, assign, singleKnapsack, 1);

    for (uint i = 0; i < assignments.size(); ++i) {
        GameCore::GovernorTypes gov = static_cast<GameCore::GovernorTypes>(i);
        if (assignments[i] >= 0) {
            GameCore::Player::CityID cityId = cityIds[assignments[i]];
            GameCore::Player::Operations::Request request;
            GameCore::Player::Operations::ParameterMap parameters;
            parameters.SetVariant(
                GameCore::Player::Operations::Parameters::PARAM_PLAYER_ONE,
                static_cast<int>(cityId.GetOwner()));
            parameters.SetVariant(
                GameCore::Player::Operations::Parameters::PARAM_GOVERNOR_TYPE,
                static_cast<int>(gov));
            parameters.SetVariant(
                GameCore::Player::Operations::Parameters::PARAM_CITY_DEST, cityId.GetID());
            GameCore::Player::Operations::Manager::MakeRequest(
                m_player->GetID(), GameCore::Player::Operations::Types::ASSIGN_GOVERNOR,
                parameters, &request);
            if (GameCore::Player::Operations::Manager::CanStart(
                    m_player->GetID(), request, false, nullptr)) {
                GameCore::Messages::PlayerOperation appointGovernor(m_player->GetID(), request);
                appointGovernor.Execute();
            }
        }
    }
}

// Linux XP2 RVA 0x3bffc5c
uint Governors::ms_uiComponentIndex = ~0u;

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
Governors::~Governors() = default;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21162e0
void GovernorAnalysis::Evaluate() {
    if (m_governor == GovernorTypes(-1)) return;
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const auto& modifiers = Context::Globals::GetGame()->GetGlobalAi().GetGovernorModifierAnalyzers();
    const int numTargets = m_player->GetCities().GetCount() + Player::Manager::GetInstance().GetAliveMinorsCount() + 1;
    m_cityIds.assign(numTargets, Player::CityID(PlayerTypes(-1), static_cast<uint>(-1)));
    m_values.assign(numTargets, FixedPoint(0));

    const Player::Governors& governors = Player::Governors::Get(m_player->GetID());
    if (!governors.HasGovernor(m_governor) && !governors.CanEverAppointGovernor(m_governor)) return;

    const auto* definition = Definitions::GetGovernorDefinitions().At(static_cast<uint>(m_governor));
    int numMembers = 1;
    for (const auto& society : definition->GetSecretSocietyCollection()) {
        if (!society) continue;
        const int numPlayers = Game::SecretSocietyManager::Get().GetNumPlayersInSociety(
            static_cast<SecretSocietyTypes>(society->GetCollectionIndex()));
        if (numPlayers > Player::Manager::GetInstance().GetWasEverAliveMajorsCount()
                             / static_cast<int>(Definitions::GetSecretSocietyDefinitions().GetCount()) + 1)
            return;
        numMembers = numPlayers + 1;
    }

    m_cityIds[0] = Player::CityID();
    m_values[0] = ValueManager::Value(m_governor, discount, 0, 100, *m_player, nullptr,
                                      &modifiers[static_cast<int>(m_governor)]) / FixedPoint(numMembers);
    int index = 1;
    for (const City::Instance& city : m_player->GetCities()) {
        m_cityIds[index] = city.GetComponentID();
        m_values[index] = ValueManager::Value(m_governor, discount, 0, 100, *m_player, &city,
                                              &modifiers[static_cast<int>(m_governor)]);
        ++index;
    }

    if (definition->IsAssignCityState()) {
        for (const auto& minor : Player::Manager::GetInstance().GetAliveMinors()) {
            const City::Instance* capital = minor->GetCities().GetCapitalCity();
            if (capital && m_player->GetDiplomacy().HasMet(minor->GetID())) {
                m_cityIds[index] = capital->GetComponentID();
                m_values[index] = ValueManager::Value(m_governor, discount, 0, 100, *m_player, capital,
                                                      &modifiers[static_cast<int>(m_governor)]);
            }
            ++index;
        }
    }
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21160e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GovernorAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "au/GameCore/AI/GovernorPromotionAnalysis.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2116940
void GovernorPromotionAnalysis::Initialize(
    GameCore::GovernorPromotionTypes promotion,
    const GameCore::Player::Instance* player) {
    m_player = player;
    m_promotion = promotion;
    m_forGovernors.clear();

    const auto& governorDefinitions = GameCore::Definitions::GetGovernorDefinitions();
    const auto& kPlayerGovernors = GameCore::Player::Governors::Get(player);
    for (auto* governor : governorDefinitions) {
        if (kPlayerGovernors.CanEverEarnPromotion(
                static_cast<GameCore::GovernorTypes>(governor->GetCollectionIndex()), promotion)) {
            m_forGovernors.push_back(
                static_cast<GameCore::GovernorTypes>(governor->GetCollectionIndex()));
        }
    }
}

// Linux XP2 RVA 0x21169f0
void GovernorPromotionAnalysis::Evaluate() {
    if (m_promotion == GovernorPromotionTypes(-1)) return;
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const auto& modifiers = Context::Globals::GetGame()->GetGlobalAi().GetGovernorPromotionModifierAnalyzers();
    m_value = std::max(ValueManager::Value(m_promotion, discount, 0, 100, *m_player,
                                           &modifiers[static_cast<int>(m_promotion)]), FixedPoint(10));
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21161c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GovernorPromotionAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "au/GameCore/AI/GovernorAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2116b10
void GovernorAnalyzer::Execute(const uint32 nThreadID) {
    if (m_analyses && m_canUseGovernors) {
        for (auto& analysis : m_analyses->edit()) analysis.Evaluate();
        for (auto& promotion : m_promotionAnalyses->edit()) promotion.Evaluate();
    }
    m_isUpdated = true;
}

} // namespace GameCore::AI
