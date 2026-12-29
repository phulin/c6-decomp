#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/History/Manager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_History_Manager = 2;

// Linux XP2 RVA 0x29d9e40
OStream& operator<<(OStream& stream, const GameCore::Game::History::Manager& value) {
    stream << CurrentVersion_Game_History_Manager;
    stream << value.m_vkMomentList;
    stream << value.m_iTotalMomentsRecorded;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x29d9e90
IStream& operator>>(IStream& stream, GameCore::Game::History::Manager& value) {
    int version;
    stream >> version;
    stream >> value.m_vkMomentList;
    ReadVersioned(stream, value.m_iTotalMomentsRecorded, version, 2, 0);
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/Platform/SourcePaths.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Reconstruction/inc/GameCore/Game/History/OnFindNewContinent/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnFindWonder/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnGreatPersonCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnImprovementDestroyedByUnit/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnPantheonFounded/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnPlayerGaveInfluenceToken/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnPlayerLevyMilitary/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnPlayersMet/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnPlotTriggerGoodyHut/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnUnitTriggerGoodyHut/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnWarDeclared/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnWorldCircumnavigated/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/StaticRegistry.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Game/History/Manager.cpp.h"

namespace GameCore::Game::History {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29d9fc0
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_History_Manager.cpp"),
        67, 51, 0) Manager();
}

// Linux XP2 RVA 0x29da030
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("GameHistoryManager"), AutoVariable::GetSyncManager()),
      m_vkMomentList(AutoVariableString("m_vkMomentList"), m_syncArchive),
      m_iTotalMomentsRecorded(AutoVariableString("m_iTotalMomentsRecorded"), m_syncArchive, 0, false),
      m_vSignalHandlers() {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_HISTORYMANAGER).GetBits());
}

// Linux XP2 RVA 0x29d9f00
const GameCore::Game::History::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29d9f20
GameCore::Game::History::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29d9f40
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x29da1d0
void Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    Data::TypedVariantManager::GetDefault().RegisterKey("MomentTypeHash");
    Data::TypedVariantManager::GetDefault().RegisterKey("MomentID");
    Reset();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x29da220
void Manager::SubscribeToSignals() {
    if (!GameCore::Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xf10572be)) return;

    m_vSignalHandlers.push_back(GameCore::Game::History::OnGreatPersonCreated::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnFindNewContinent::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnFindWonder::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnImprovementDestroyedByUnit::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnPantheonFounded::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnPlayerGaveInfluenceToken::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnPlayerLevyMilitary::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnPlayersMet::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnPlotTriggerGoodyHut::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnUnitTriggerGoodyHut::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnWarDeclared::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnWorldCircumnavigated::SubscribeToSignal());

    auto& dispatchers = GameCore::StaticRegistry<GameCore::Game::History::IHistoricMomentDispatcher>::GetTypes();
    for (auto& d : dispatchers) {
        bool result = d->Initialize();
        (void)result;
    }
}

// Linux XP2 RVA 0x29da450
void Manager::Uninitialize() {
    UnsubscribeFromSignals();
    Reset();
}

// Linux XP2 RVA 0x29da470
void Manager::UnsubscribeFromSignals() {
    if (!GameCore::Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xf10572be)) return;
    auto& dispatchers = GameCore::StaticRegistry<GameCore::Game::History::IHistoricMomentDispatcher>::GetTypes();
    for (auto& d : dispatchers) d->Shutdown();
    for (auto& handle : m_vSignalHandlers) handle.Unsubscribe();
    m_vSignalHandlers.clear();
}

// Linux XP2 RVA 0x29dafd0
void Manager::Reset() {
    m_vkMomentList.edit().clear();
    m_iTotalMomentsRecorded = 0;
    m_vSignalHandlers.clear();
}

// Linux XP2 RVA 0x29da520
const GameCore::Game::History::MomentList & Manager::GetMomentList() const {
    return m_vkMomentList.get();
}

// Linux XP2 RVA 0x29da530
const GameCore::Game::History::Moment * Manager::GetMomentByID(int iID) const {
    if (iID >= 0 && iID < static_cast<int>(m_vkMomentList.get().size())) {
        auto& moment = m_vkMomentList.get()[iID];
        if (iID == moment.GetID()) return &moment;
    }
    for (auto& moment : m_vkMomentList.get())
        if (iID == moment.GetID()) return &moment;
    return nullptr;
}

// Linux XP2 RVA 0x29da5d0
const int Manager::GetEraScore(GameCore::MomentTypes moment, GameCore::PlayerTypes ePlayer) const {
    int iScore = 0;
    const auto * pkMomentInfo = GameCore::Definitions::GetMomentDefinitions().Find(static_cast<uint32_t>(moment));
    if (pkMomentInfo && pkMomentInfo->GetEraScore().IsValid()) {
        iScore = pkMomentInfo->GetEraScore().Get();
        const int iExtraScore = GameCore::Game::Eras::Get().GetExtraScorePerPrideMoment(ePlayer);
        if (iExtraScore > 0 && iScore >= GameCore::Game::Eras::Get().GetMinScoreForExtraEraScore(ePlayer))
            iScore += iExtraScore;
    }
    return iScore;
}

// Linux XP2 RVA 0x29da6d0
void Manager::FindTopMoments(
    int iNumMoments, GameCore::Game::History::MomentList & kMoments,
    const std::function<bool(const GameCore::Game::History::Moment&)>& momentFilterFunction) const {
    kMoments.clear();
    GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment*, 1> kCandidates;
    for (const auto& kRecordedMoment : m_vkMomentList.get()) {
        if (!momentFilterFunction(kRecordedMoment)) continue;
        const auto* pkMomentInfo = GameCore::Definitions::GetMomentDefinitions().Find(static_cast<uint32_t>(kRecordedMoment.GetType()));
        if (!pkMomentInfo) continue;
        const int iScore = GetEraScore(kRecordedMoment.GetType(), kRecordedMoment.GetActingPlayerID());
        if (iScore > 0) kCandidates.push_back(&kRecordedMoment, iScore);
    }
    kCandidates.StableSortItems();
    if (iNumMoments > 0) {
        for (int i = 0; i < iNumMoments; ++i) {
            if (i >= kCandidates.size()) break;
            if (kCandidates.GetElement(i)) kMoments.push_back(*kCandidates.GetElement(i));
        }
    }
}

// Linux XP2 RVA 0x29da8f0
void Manager::FindGlobalTopMoments(GameCore::EraTypes eGameEra, int iNumMoments,
                                   GameCore::Game::History::MomentList & kMoments) const {
    FindTopMoments(iNumMoments, kMoments, [eGameEra](const GameCore::Game::History::Moment& kMoment) {
        return eGameEra == kMoment.GetGameEra();
    });
}

// Linux XP2 RVA 0x29da970
void Manager::HandleMoment(GameCore::Game::History::Moment & kMoment) {
    if (!GameCore::Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xdf1fe6a1)) return;
    if (kMoment.GetActingPlayerID() == GameCore::PlayerTypes(-1)) return;
    const GameCore::Player::Instance& kActingPlayer = GameCore::Context::Globals::GetPlayer(kMoment.GetActingPlayerID());
    if (!kActingPlayer.IsMajor()) return;
    auto* pkGame = EditParent();
    if (!pkGame) return;
    const int iGameTurn = pkGame->GetCurrentGameTurn();
    const GameCore::Definition::Moment *const pkMomentInfo =
        GameCore::Definitions::GetMomentDefinitions().Find(static_cast<uint32_t>(kMoment.GetType()));
    if (!pkMomentInfo) return;

    GameCore::EraTypes eGameEra = GameCore::Game::Eras::Get().GetCurrentEra();
    const GameCore::Definition::Era *const pkEarliestEraInfo = pkMomentInfo->GetMinimumGameEraReference();
    GameCore::EraTypes eEarliestEra = GameCore::EraTypes(-1);
    GameCore::EraTypes eLatestEra = GameCore::EraTypes(-1);
    if (pkEarliestEraInfo)
        eEarliestEra = static_cast<GameCore::EraTypes>(pkEarliestEraInfo->GetCollectionIndex());
    const GameCore::Definition::Era *const pkLatestEraInfo = pkMomentInfo->GetMaximumGameEraReference();
    if (pkLatestEraInfo)
        eLatestEra = static_cast<GameCore::EraTypes>(pkLatestEraInfo->GetCollectionIndex());
    const GameCore::Configuration::Game::Instance *const pkConfiguration = GameCore::Context::Globals::GetConfiguration();
    if (!pkConfiguration) return;
    const GameCore::EraTypes eGameStartEra = pkConfiguration->GetStartEra();
    const GameCore::Definition::Era *const pkObsoleteEraInfo = pkMomentInfo->GetObsoleteEraReference();
    GameCore::EraTypes eObsoleteEra = pkObsoleteEraInfo
        ? static_cast<GameCore::EraTypes>(pkObsoleteEraInfo->GetEraTypeHash()) : GameCore::EraTypes(-1);

    if (eEarliestEra != GameCore::EraTypes(-1) && eEarliestEra != eGameEra &&
        GameCore::Rules::Era::Get().GetMaxEra(eEarliestEra, eGameEra) == eEarliestEra) return;
    if (eLatestEra != GameCore::EraTypes(-1) && eLatestEra != eGameEra &&
        GameCore::Rules::Era::Get().GetMaxEra(eLatestEra, eGameEra) == eGameEra) return;
    if (eObsoleteEra == GameCore::EraTypes(-1) &&
        (eObsoleteEra == eGameStartEra ||
         GameCore::Rules::Era::Get().GetMaxEra(eObsoleteEra, eGameStartEra) == eGameStartEra)) {
        if (pkMomentInfo->GetRepeatTurnCooldown().IsValid()) {
            int iRepeatTurnCooldown = pkMomentInfo->GetRepeatTurnCooldown().Get();
            if (iRepeatTurnCooldown > 0) {
                iRepeatTurnCooldown = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iRepeatTurnCooldown);
                const auto& moments = m_vkMomentList.get();
                auto pkPastMoment = moments.rbegin();
                if (pkPastMoment != moments.rend()) {
                    const int iTurnCutoff = iGameTurn - iRepeatTurnCooldown;
                    do {
                        if (pkPastMoment->GetTurn() < iTurnCutoff) break;
                        if (pkPastMoment->GetType() == kMoment.GetType() &&
                            pkPastMoment->GetActingPlayerID() == kMoment.GetActingPlayerID()) return;
                        ++pkPastMoment;
                    } while (pkPastMoment != moments.rend());
                }
            }
        }

        if (kMoment.GetCityName().IsEmpty()) {
            if (kMoment.GetActionPlot().IsValid()) {
                const GameCore::City::Instance *const pkActionCity = GameCore::City::CManager::GetCityAt(kMoment.GetActionPlot());
                if (pkActionCity)
                    kMoment.SetCityName(GameCore::LocalizationString(pkActionCity->GetName()));
            }
        }

        const int iScore = GetEraScore(kMoment.GetType(), kMoment.GetActingPlayerID());
        kMoment.SetEraScore(iScore);
        kMoment.SetGameData(pkGame);
        kMoment.SetID(++m_iTotalMomentsRecorded - 1);
        m_vkMomentList.edit().push_back(kMoment);
        pkGame->GetSignals().OnMomentRecorded.Dispatch(kMoment.GetID(), kMoment.GetType(), kMoment.GetActingPlayerID());
        GameCore::Reporting::Event::Send(0x4710f1a4, kMoment.GetID(), static_cast<int>(kMoment.GetType()));
        if (iScore <= 0) return;

        GameCore::Game::Eras::Edit().ChangeEraScore(kMoment.GetActingPlayerID(), iScore,
            GameCore::Game::Eras::EraScoreTypes::PRIDE_MOMENT);
        Localization::String szMessage = Localization::Lookup(pkMomentInfo->GetName());
        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_PRIDE_MOMENT_RECORDED_SUMMARY");
        szSummary << kMoment.GenerateInstanceDescription();
        szSummary << iScore;
        Data::TypedVariantVectorMap kVariantMap;
        kVariantMap.SetVariant(0xa63970dd, static_cast<uint32_t>(kMoment.GetType()));
        kVariantMap.SetVariant(0x68081e66, kMoment.GetID());
        GameCore::Reporting::Notification::Send(kMoment.GetActingPlayerID(),
            0xc19b649, szMessage, szSummary, kVariantMap);
    }
}

} // namespace GameCore::Game::History

#include "Reconstruction/inc/AutoVariableBodies.hpp"
