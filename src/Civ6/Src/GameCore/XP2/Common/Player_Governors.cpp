#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/Governors.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Governors = 6;

template<class T>
void SkipEASTLArrayOf(IStream& stream);

// Linux XP2 RVA 0x2b0cef0
template<>
void SkipEASTLArrayOf<GameCore::GovernorTypes>(IStream& stream) {
    uint size;
    stream >> size;
    if (size) {
        uint index = 0;
        GameCore::GovernorTypes governor;
        do {
            stream >> governor;
            ++index;
        } while (index < size);
    }
}

// Linux XP2 RVA 0x2b09260
OStream& operator<<(OStream& stream, const GameCore::Player::Governors& value) {
    stream << CurrentVersion_Player_Governors;
    stream << value.m_iGovernorPoints;
    stream << value.m_aPlayerGovernors;
    stream << value.m_iNeutralizedIndefinitely;
    stream << value.m_bTitleConsidered;
    stream << value.m_eFavoredGovernor;
    stream << value.m_iDiplomaticFavor;
    return stream;
}

// Linux XP2 RVA 0x2b092e0
IStream& operator>>(IStream& stream, GameCore::Player::Governors& value) {
    int version;
    stream >> version;
    if (version == 1) {
        int oldGovernorCount;
        stream >> oldGovernorCount;
        SkipEASTLArrayOf<GameCore::GovernorTypes>(stream);
        stream >> value.m_aPlayerGovernors;
        SkipEASTLArrayOf<GameCore::GovernorTypes>(stream);
    } else {
        stream >> value.m_iGovernorPoints;
        stream >> value.m_aPlayerGovernors;
    }
    ReadVersioned(stream, value.m_iNeutralizedIndefinitely, version, 6, 0);
    ReadVersioned(stream, value.m_bTitleConsidered, version, 4, false);
    ReadVersioned(stream, value.m_eFavoredGovernor, version, 5,
                  static_cast<GameCore::GovernorTypes>(-1));
    ReadVersioned(stream, value.m_iDiplomaticFavor, version, 5, 0);
    return stream;
}

} // namespace Serialization

#include <algorithm>
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Player/Governors.cpp.h"

#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b09560
GameCore::Player::Governors * Governors::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Player_Governors.cpp"),
        127, 51, 0) Governors;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b09410
const GameCore::Player::Governors & Governors::Get(GameCore::PlayerTypes ePlayer) {
    return *static_cast<const Governors *>(Manager::GetInstance().GetPlayer(ePlayer).GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b09440
const GameCore::Player::Governors & Governors::Get(const GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<const Governors *>(pkPlayer->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b09460
const GameCore::Player::Governors & Governors::Get(const GameCore::Player::IInstance & kPlayer) {
    return *static_cast<const Governors *>(kPlayer.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b09480
GameCore::Player::Governors & Governors::Edit(GameCore::PlayerTypes ePlayer) {
    return *static_cast<Governors *>(Manager::GetInstance().GetPlayer(ePlayer).EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b094b0
GameCore::Player::Governors & Governors::Edit(GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<Governors *>(pkPlayer->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b094d0
GameCore::Player::Governors & Governors::Edit(GameCore::Player::IInstance & kPlayer) {
    return *static_cast<Governors *>(kPlayer.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b099f0
void Governors::Reset() {
    m_iGovernorPoints = 0;
    m_aPlayerGovernors.Clear();
    m_iNeutralizedIndefinitely = 0;
    m_bTitleConsidered = false;
    m_eFavoredGovernor = GovernorTypes::NO_GOVERNOR;
    m_iDiplomaticFavor = 0;
    Definitions::GetGovernorDefinitions();
    m_iMaxGovernorTitles = Definitions::GetGovernorPromotionDefinitions().size();
}

// Linux XP2 RVA 0x2b0c6e0
void Governors::ChangeGovernorPoints(int iDelta) {
    if (!m_pPlayer->IsMajor()) return;
    if (iDelta > 0) {
        m_iGovernorPoints += iDelta;
        if (m_iGovernorPoints.get() > m_iMaxGovernorTitles)
            m_iGovernorPoints = m_iMaxGovernorTitles;
        HandleGovernorTitleMessaging();
    }
    Reporting::Event::Send(0xda3ef23du,
        static_cast<int>(m_pPlayer->GetID()), iDelta);
}

// Linux XP2 RVA 0x2b0af40
void Governors::SetTitleConsidered(bool bConsidered) {
    m_bTitleConsidered = bConsidered;
    Processor::UpdateEndTurnBlockingState(*m_pPlayer);
}

// Linux XP2 RVA 0x2b0c5e0
void Governors::NeutralizeGovernor(Governor::Instance* governor, int duration) {
    if (governor) {
        if (!HasGovernor(governor->GetType())) return;
        if (governor->GetAssignedCity()) UnassignGovernor(governor, false, true);
        governor->ChangeNeutralizedTurns(duration);
    } else if (duration < 0) {
        for (auto it = m_aPlayerGovernors.Begin(); it != m_aPlayerGovernors.End(); ++it)
            UnassignGovernor(&*it, false, true);
    }
}

// Linux XP2 RVA 0x2b0c790
void Governors::HandleGovernorTitleMessaging() {
    SetTitleConsidered(false);
    m_pPlayer->GetID();
    const bool promote = CanPromote();
    if (CanAppoint()) {
        if (promote) {
            const auto id = m_pPlayer->GetID();
            Reporting::Notification::Send(id, 0x66b458a0u);
        } else {
            const int cities = static_cast<int>(m_pPlayer->GetCities().GetCount());
            if (GetNumGovernors() >= cities) return;
            const auto id = m_pPlayer->GetID();
            Reporting::Notification::Send(id, 0x77af5297u);
        }
        Processor::UpdateEndTurnBlockingState(*m_pPlayer);
    } else if (!promote) return;
    const auto id = m_pPlayer->GetID();
    Reporting::Notification::Send(id, 0xe713cfb6u);

}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b094f0
void Governors::Register(const char * pszComponentID, GameCore::Player::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Manager::GetInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2b095d0
Governors::Governors()
    : GameCore::Player::Component::IInstance(),
      iStartingGovernorCount(0),
      m_aPlayerGovernors(),
      m_pPlayer(),
      m_syncArchive(*this, AutoVariableString("Player::Governors"), AutoVariable::GetSyncManager()),
      m_iGovernorPoints(AutoVariableString("m_iGovernorPoints"), m_syncArchive, 0, false),
      m_iNeutralizedIndefinitely(AutoVariableString("m_iNeutralizedIndefinitely"), m_syncArchive, 0, false),
      m_bTitleConsidered(AutoVariableString("m_bTitleConsidered"), m_syncArchive, false, false),
      m_eFavoredGovernor(AutoVariableString("m_eFavoredGovernor"), m_syncArchive, GovernorTypes::NO_GOVERNOR, false),
      m_iDiplomaticFavor(AutoVariableString("m_iDiplomaticFavor"), m_syncArchive, 0, false) {
}

// Linux XP2 RVA 0x2b09920
void Governors::Initialize(GameCore::Player::IInstance * pPlayer) {
    m_pPlayer = static_cast<GameCore::Player::Instance *>(pPlayer);
    Reset();
    ::String::Basic sLogHeader("Turn, EventType, GovernorName, Owner, City");
    Context::Globals::GetLogging()->SetLogFileName(GOVERNORS_LOGGING, L"Governors.csv", 0, sLogHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(GOVERNORS_LOGGING, true);
}

// Linux XP2 RVA 0x2b09aa0
void Governors::DoTurn() {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        GameCore::Player::CityID cityID = itr->GetAssignedCityID();
        itr->EditTurnsOnSite(cityID, 1);
        if (itr->GetNeutralizedTurns() > 0) {
            itr->ChangeNeutralizedTurns(-1);
            if (itr->GetNeutralizedTurns() == 0) {
                Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_RETURNING_TO_SERVICE_MESSAGE");
                szMessage << Localization::Lookup(itr->GetName().c_str());
                Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_RETURNING_TO_SERVICE_SUMMARY");
                szSummary << Localization::Lookup(itr->GetName().c_str());
                szSummary << Localization::Lookup(itr->GetDefinition()->GetTitle());
                Reporting::Notification::Send(m_pPlayer->GetID(), 0xfd35b59bu,
                    szMessage, szSummary, Data::TypedVariantVectorMap(nullptr));
            }
        }
        Reporting::Event::Send(0xcb6c9e05u,
            static_cast<int>(m_pPlayer->GetID()), static_cast<int>(itr->GetType()));
    }
}

// Linux XP2 RVA 0x2b09e20
const bool Governors::HasGovernor(GameCore::GovernorTypes eGovernor) const {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetType() == eGovernor) return true;
    return false;
}

// Linux XP2 RVA 0x2b09ec0
const GameCore::Governor::Instance * Governors::GetGovernor(GameCore::GovernorTypes eGovernor) const {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetType() == eGovernor) return &*itr;
    return nullptr;
}

// Linux XP2 RVA 0x2b09f70
const GameCore::Governor::Instance * Governors::GetGovernor(int id) const {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetID() == id) return &*itr;
    return nullptr;
}

// Linux XP2 RVA 0x2b0a020
GameCore::Governor::Instance * Governors::EditGovernor(GameCore::GovernorTypes eGovernor) {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetType() == eGovernor) return &*itr;
    return nullptr;
}

// Linux XP2 RVA 0x2b0a0d0
GameCore::Governor::Instance * Governors::EditGovernor(int id) {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetID() == id) return &*itr;
    return nullptr;
}

// Linux XP2 RVA 0x2b0a180
const bool Governors::CanAppoint() const {
    if (GetGovernorPointsSpent() < m_iGovernorPoints.get()) {
        int iMaxGovernorAppointments = Context::Globals::GetParameters()->MAX_GOVERNOR_APPOINTMENTS();
        const GameCore::Definition::GovernorCollection & kGovernors = Definitions::GetGovernorDefinitions();
        bool bUnappointedGovernor = false;
        int iNumAppointedGovernors = 0;
        for (auto it = kGovernors.begin(); it != kGovernors.end(); ++it) {
            GameCore::GovernorTypes eGovernor = static_cast<GameCore::GovernorTypes>((*it)->GetCollectionIndex());
            const bool bHasGovernor = HasGovernor(eGovernor);
            iNumAppointedGovernors += bHasGovernor;
            if (!bHasGovernor) bUnappointedGovernor = true;
        }
        if (bUnappointedGovernor) {
            if (iNumAppointedGovernors <= iMaxGovernorAppointments) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b0a240
const int Governors::GetGovernorPointsSpent() const {
    int iPointsSpent = 0;
    for (GameCore::Governor::Instance governor : m_aPlayerGovernors)
        iPointsSpent += governor.GetNumTitles();
    return iPointsSpent;
}

// Linux XP2 RVA 0x2b0a300
const bool Governors::CanPromote() const {
    if (GetGovernorPointsSpent() >= m_iGovernorPoints.get() || GetGovernorPointsSpent() >= m_iMaxGovernorTitles) return false;
    const GameCore::Definition::GovernorPromotionCollection & kGovernorPromotions =
        Definitions::GetGovernorPromotionDefinitions();
    (void)kGovernorPromotions;
    for (auto governor = m_aPlayerGovernors.Begin(); governor != m_aPlayerGovernors.End(); ++governor) {
        const auto & promotions = governor->GetDefinition()->GetPromotionCollection();
        for (const auto & promotion : promotions)
            if (!governor->HasPromotion(static_cast<GameCore::GovernorPromotionTypes>(promotion->GetCollectionIndex()))) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b0a430
const bool Governors::CanAppointGovernor(GameCore::GovernorTypes eGovernor) const {
    if (!CanAppoint() || HasGovernor(eGovernor)) return false;
    return CanEverAppointGovernor(eGovernor);
}

// Linux XP2 RVA 0x2b0a470
const bool Governors::CanEverAppointGovernor(GameCore::GovernorTypes eGovernor) const {
    const GameCore::Configuration::Game::Instance & kGameConfig = Context::Globals::GetContext()->GetConfiguration();
    const GameCore::CivilizationTypes eCivilization =
        kGameConfig.GetPlayerConfiguration(static_cast<uint>(m_pPlayer->GetID())).GetCivilizationTypeID();
    const GameCore::Definition::CivilizationCollection & kCivs = Definitions::GetCivilizationDefinitions();
    const GameCore::Definition::Civilization * const pCiv = kCivs.Find(static_cast<uint>(eCivilization));
    const GameCore::LeaderTypes eLeader =
        kGameConfig.GetPlayerConfiguration(static_cast<uint>(m_pPlayer->GetID())).GetLeaderTypeID();
    const GameCore::Definition::LeaderCollection & kLeaders = Definitions::GetLeaderDefinitions();
    const GameCore::Definition::Leader * const pLeader = kLeaders.Find(static_cast<uint>(eLeader));
    const GameCore::Definition::Governor * governorInfo =
        Definitions::GetGovernorDefinitions().At(static_cast<uint>(eGovernor));
    if (!governorInfo) return true;

    for (const auto * const secretSocietyInfo : governorInfo->GetSecretSocietyCollection()) {
        if (!secretSocietyInfo) continue;
        const GameCore::SecretSocietyTypes eSecretSociety =
            static_cast<GameCore::SecretSocietyTypes>(secretSocietyInfo->GetCollectionIndex());
        if (!IsAwareOfSecretSociety(eSecretSociety)) return false;
        const GameCore::SecretSocietyTypes ePlayerMembership = GetSecretSociety();
        if (ePlayerMembership != eSecretSociety && ePlayerMembership != GameCore::SecretSocietyTypes(-1))
            return false;
    }

    const GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace> & replacementGovernors =
        Definitions::GetGovernorReplaceDefinitions();
    GameCore::GovernorTypes eReplacementGovernor = GameCore::GovernorTypes(-1);
    if (replacementGovernors.GetCount() > 0) {
        for (auto * const & sharedReplaceIt : replacementGovernors)
            if (sharedReplaceIt && sharedReplaceIt->GetBaseGovernorReference()->GetCollectionIndex() == static_cast<uint>(eGovernor))
                eReplacementGovernor = static_cast<GameCore::GovernorTypes>(sharedReplaceIt->GetCollectionIndex());
    }

    if (eReplacementGovernor != GameCore::GovernorTypes(-1)) {
        const GameCore::Definition::Governor * replacementGovernorInfo =
            Definitions::GetGovernorDefinitions().At(static_cast<uint>(eReplacementGovernor));
        if (!replacementGovernorInfo->GetTraitType()) return true;
        if (pCiv) {
            const auto & civTraitCollection = pCiv->GetTraitCollection();
            for (const auto & trait : civTraitCollection)
                if (trait->GetTraitTypeHash() == replacementGovernorInfo->GetTraitTypeHash()) return false;
        }
        if (pLeader) {
            const auto & leaderTraitCollection = pLeader->GetTraitCollection();
            for (const auto & ldrTrait : leaderTraitCollection)
                if (ldrTrait->GetTraitTypeHash() == replacementGovernorInfo->GetTraitTypeHash()) return false;
        }
        return true;
    }

    if (!governorInfo->GetTraitType()) return true;
    if (pCiv) {
        const auto & civTraitCollection = pCiv->GetTraitCollection();
        for (const auto & trait : civTraitCollection)
            if (trait->GetTraitTypeHash() == governorInfo->GetTraitTypeHash()) return true;
    }
    if (pLeader) {
        const auto & leaderTraitCollection = pLeader->GetTraitCollection();
        for (const auto & ldrTrait : leaderTraitCollection)
            if (ldrTrait->GetTraitTypeHash() == governorInfo->GetTraitTypeHash()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b0ae20
void Governors::HandleLogging(::String::Basic sEventType, GameCore::Governor::Instance * pkGovernor,
                              GameCore::City::Instance * pkCity) {
    auto * log = Context::Globals::GetLogging()->GetLogFile(GOVERNORS_LOGGING);
    if (log && log->IsEnabled()) {
        const char * sCityName = pkCity ? pkCity->GetName() : "NO CITY";
        log->Message("%d, %s, %s, %s, %s", Context::Globals::GetGame()->GetCurrentGameTurn(),
            sEventType.c_str(), pkGovernor->GetName().c_str(),
            Manager::GetInstance().GetCivilizationName(pkGovernor->GetOwner()), sCityName);
    }
}

// Linux XP2 RVA 0x2b0a840
bool Governors::AppointGovernor(GameCore::GovernorTypes eGovernor) {
    if (!CanAppointGovernor(eGovernor)) return false;
    const GameCore::Definition::GovernorReference pDefinition =
        Definitions::GetGovernorDefinitions().Find(static_cast<uint>(eGovernor));
    if (pDefinition) {
        GameCore::Governor::Instance * pkGovernor = nullptr;
        GameCore::IDType id = m_aPlayerGovernors.Add(&pkGovernor);
        pkGovernor->SetID(id);
        pkGovernor->SetOwner(m_pPlayer->GetID());
        pkGovernor->SetType(eGovernor);
        pkGovernor->SetName(::String::Basic(pDefinition->GetName()));
        pkGovernor->EditIdentityPressure(pDefinition->GetIdentityPressure());
        pkGovernor->SetGovernCityState(pDefinition->IsAssignCityState());

        const auto * pGovernorXP2 = Definitions::GetGovernor_XP2Definitions().Find(pDefinition->GetTypeHash());
        if (pGovernorXP2) pkGovernor->SetAssignToMajorCiv(pGovernorXP2->IsAssignToMajor());

        const GameCore::Definition::GovernorPromotionCollection & kGovernorPromotions =
            Definitions::GetGovernorPromotionDefinitions();
        (void)kGovernorPromotions;
        for (const auto & promotion : pDefinition->GetPromotionCollection()) {
            if (promotion->IsBaseAbility())
                PromoteGovernor(eGovernor, static_cast<GameCore::GovernorPromotionTypes>(promotion->GetCollectionIndex()));
        }

        if (pkGovernor->GetType() == GetTargetGovernor() && GetDiplomaticFavor() != 0)
            Congress::Edit(m_pPlayer->GetID()).ChangeDiplomaticFavor(GetDiplomaticFavor(), GameCore::FavorChangeReason::RESOLUTION);

        Reporting::Event::Send(0x69356374u,
            static_cast<int>(m_pPlayer->GetID()), static_cast<int>(eGovernor));
        GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
        auto & governorAppointedEvent = pGame->GetSignals().OnGovernorAppointed;
        governorAppointedEvent.Dispatch(pkGovernor);
        HandleLogging(::String::Basic("Governor Appointed"), pkGovernor, nullptr);

        Data::TypedVariantVectorMap kVarMap;
        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_IDLE_MESSAGE");
        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_IDLE_SUMMARY");
        szSummary << Localization::Lookup(pkGovernor->GetName().c_str());
        Reporting::Notification::Send(m_pPlayer->GetID(), 0x22508f03u,
            szMessage, szSummary, kVarMap);
        SetTitleConsidered(false);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b0ac10
bool Governors::PromoteGovernor(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) {
    if (eGovernor == GameCore::GovernorTypes(-1) || ePromotion == GameCore::GovernorPromotionTypes(-1))
        return false;
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        if (itr->GetType() != eGovernor || itr->HasPromotion(ePromotion)) continue;
        itr->SetPromotion(ePromotion);
        if (itr->GetType() == GetTargetGovernor() && GetDiplomaticFavor() != 0)
            Congress::Edit(m_pPlayer->GetID()).ChangeDiplomaticFavor(GetDiplomaticFavor(), GameCore::FavorChangeReason::RESOLUTION);
        GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
        auto & promotionEarnedEvent = pGame->GetSignals().OnGovernorPromoted;
        promotionEarnedEvent.Dispatch(&*itr, ePromotion);
        Reporting::Event::Send(0x8c6b2399u,
            static_cast<int>(m_pPlayer->GetID()), static_cast<int>(itr->GetType()), static_cast<int>(ePromotion));
        HandleLogging(::String::Basic("Governor Promoted"), &*itr, nullptr);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b0af80
const bool Governors::CanPromoteGovernor(GameCore::GovernorTypes eGovernor) const {
    if (CanPromote()) {
        const auto* governor = Definitions::GetGovernorDefinitions().Find(static_cast<uint>(eGovernor));
        if (governor) {
            for (const auto& promotion : governor->GetPromotionCollection()) {
                if (promotion && CanEarnPromotion(eGovernor,
                    static_cast<GameCore::GovernorPromotionTypes>(promotion->GetCollectionIndex()))) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b0b020
const bool Governors::CanEarnPromotion(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) const {
    if (eGovernor == GameCore::GovernorTypes(-1) || ePromotion == GameCore::GovernorPromotionTypes(-1))
        return false;
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetType() == eGovernor) return CanEarnPromotion(&*itr, ePromotion);
    return false;
}

// Linux XP2 RVA 0x2b0b100
const bool Governors::CanEverEarnPromotion(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) const {
    if (eGovernor == GameCore::GovernorTypes(-1) || ePromotion == GameCore::GovernorPromotionTypes(-1))
        return false;
    const GameCore::Definition::GovernorPromotion * const promotionDefinition =
        Definitions::GetGovernorPromotionDefinitions().At(static_cast<uint>(ePromotion));
    for (const auto & governor : promotionDefinition->GetGovernorCollection())
        if (governor->GetCollectionIndex() == static_cast<uint>(eGovernor)) return true;
    return false;
}

// Linux XP2 RVA 0x2b0b180
const bool Governors::CanEarnPromotion(const GameCore::Governor::Instance * pkGovernor,
                                        GameCore::GovernorPromotionTypes ePromotion) const {
    if (!pkGovernor || ePromotion == GameCore::GovernorPromotionTypes(-1)) return false;
    if (GetGovernorPointsSpent() >= m_iGovernorPoints.get()) return false;

    const GameCore::Definition::GovernorPromotionReference pPromotionInfo =
        Definitions::GetGovernorPromotionDefinitions().At(static_cast<uint>(ePromotion));
    if (!pPromotionInfo) return false;
    if (!pkGovernor->HasPromotion(ePromotion)) {
        const GameCore::Definition::GovernorReference governorDefinition =
            Definitions::GetGovernorDefinitions().At(static_cast<uint>(pkGovernor->GetType()));
        const GameCore::Definition::GovernorPromotionReference promotionDefinition =
            Definitions::GetGovernorPromotionDefinitions().At(static_cast<uint>(ePromotion));
        if (!promotionDefinition ||
            std::find(promotionDefinition->GetGovernorCollection().begin(),
                      promotionDefinition->GetGovernorCollection().end(), governorDefinition) ==
                promotionDefinition->GetGovernorCollection().end())
            return false;

        const GameCore::Definition::GovernorPromotionReferenceCollection & prereqPromotionCollection =
            promotionDefinition->GetPrereqGovernorPromotions();
        bool hasPrereq = false;
        for (const auto * it : prereqPromotionCollection) {
            const unsigned int index = it->GetCollectionIndex();
            if (pkGovernor->HasPromotion(static_cast<GameCore::GovernorPromotionTypes>(index))) {
                hasPrereq = true;
                break;
            }
        }

        const auto & conditions = Definitions::GetGovernorPromotionConditionDefinitions();
        for (const auto * const promotionCondition : conditions) {
            if (!promotionCondition || promotionCondition->GetGovernorPromotionTypeHash() != promotionDefinition->GetTypeHash())
                continue;
            if (!promotionCondition->GetEarliestGameEraReference()) continue;
            const GameCore::EraTypes eGameEra = GameCore::Game::Eras::Get().GetCurrentEra();
            const GameCore::EraTypes eRequiredEra = static_cast<GameCore::EraTypes>(
                promotionCondition->GetEarliestGameEraReference()->GetCollectionIndex());
            if (eGameEra != eRequiredEra &&
                GameCore::Rules::Era::Get().GetMaxEra(eRequiredEra, eGameEra) == eRequiredEra)
                hasPrereq = false;
        }
        if (hasPrereq) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b0b3b0
const bool Governors::CanAssignGovernor(GameCore::GovernorTypes eGovernor, GameCore::Player::CityID cityID,
                                         GameCore::Player::Operations::ResultsType * pkResults) const {
    if (eGovernor == GameCore::GovernorTypes(-1) || !cityID.IsValid()) return false;
    const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(cityID);
    if (pkCity) {
        for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
            if (itr->GetType() == eGovernor) return CanAssignGovernor(&*itr, pkCity, pkResults);
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2b0b4a0
const bool Governors::CanAssignGovernor(const GameCore::Governor::Instance * pkGovernor,
                                         const GameCore::City::Instance * pkCity,
                                         GameCore::Player::Operations::ResultsType * pkResults) const {
    if (!pkGovernor) return false;
    const GameCore::Definition::Governor * const pkGovernorInfo =
        Definitions::GetGovernorDefinitions().Find(static_cast<uint>(pkGovernor->GetType()));
    if (!pkGovernorInfo) return false;

    bool bCanAssign = true;
    for (const auto * pkGovernorCannotAssignInfo : Definitions::GetGovernorCannotAssignDefinitions()) {
        if (pkGovernorCannotAssignInfo &&
            pkGovernorInfo->GetGovernorTypeHash() == pkGovernorCannotAssignInfo->GetGovernorTypeHash() &&
            pkGovernorCannotAssignInfo->IsCannotAssign())
            bCanAssign = false;
    }
    if (!bCanAssign) return false;
    if (pkGovernor->GetNeutralizedTurns() >= 1) return false;

    const auto & kVis = m_pPlayer->GetVisibility();
    if (!kVis.IsRevealed(pkCity->GetLocation())) {
        if (pkResults)
            Reporting::AddString(*pkResults, 0x87150719u,
                Localization::Lookup("LOC_GOVERNOR_CANNOT_ASSIGN_TO_UNREVEALED_CITY"));
        return false;
    }
    if (pkGovernor->GetAssignedCityID() != pkCity->GetComponentID()) {
        // Continue with the ordinary assignment checks below.
    } else {
        return false;
    }

    if (pkGovernor->IsGovernCityState() && pkCity->IsCityState() &&
        m_pPlayer->GetDiplomacy().HasMet(pkCity->GetOwner()) &&
        m_pPlayer->GetInfluence().CanGiveTokensToPlayer(pkCity->GetOwner())) {
        if (!m_pPlayer->GetDiplomacy().IsAtWarWith(pkCity->GetOwner())) return true;
        if (pkResults)
            Reporting::AddString(*pkResults, 0x87150719u,
                Localization::Lookup("LOC_DIPLOMACY_AT_WAR_WITH_CS"));
    }

    const bool bCanEverAssign = pkGovernor->CanAssignToMajorCiv();
    if (bCanEverAssign && !pkCity->IsCityState() && pkCity->GetOwner() != m_pPlayer->GetID() &&
        pkCity->GetOwner() != GameCore::PlayerTypes(-1)) {
        if (!m_pPlayer->GetDiplomacy().IsAtWarWith(pkCity->GetOwner())) return true;
        if (pkResults)
            Reporting::AddString(*pkResults, 0x87150719u,
                Localization::Lookup("LOC_DIPLOMACY_AT_WAR_WITH_CIVILIZATION"));
    }
    return pkCity->GetOwner() == m_pPlayer->GetID();
}

// Linux XP2 RVA 0x2b0b810
void Governors::AssignGovernor(GameCore::GovernorTypes eGovernor, GameCore::Player::CityID cityID) {
    if (GameCore::GovernorTypes(-1) == eGovernor || !cityID.IsValid()) return;
    GameCore::City::Instance * pkCity = GameCore::City::CManager::EditCity(cityID);
    if (!pkCity) return;
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        if (itr->GetType() == eGovernor) {
            AssignGovernor(&*itr, pkCity);
            return;
        }
    }
}

// Linux XP2 RVA 0x2b0b900
void Governors::AssignGovernor(GameCore::Governor::Instance * pkGovernor, GameCore::City::Instance * pkCity) {
    if (!pkGovernor || !pkCity || !CanAssignGovernor(pkGovernor, pkCity, nullptr)) return;

    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        if (itr->GetAssignedCityID() == pkCity->GetComponentID()) {
            UnassignGovernor(&*itr, true, false);
            HandleLogging(::String::Basic("Governor Unassigned"), &*itr, pkCity);
        }
    }

    if (pkGovernor->GetAssignedCityID().IsValid() &&
        pkGovernor->GetAssignedCityID() != pkCity->GetComponentID()) {
        const GameCore::City::Instance * pkCurrentCity = pkGovernor->GetAssignedCity();
        if (pkCurrentCity) {
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_CHANGED_CITIES_MESSAGE");
            szMessage << pkGovernor->GetName().c_str();
            szMessage << pkCity->GetName();
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_CHANGED_CITIES_SUMMARY");
            szSummary << pkGovernor->GetName().c_str();
            szSummary << pkCurrentCity->GetName();
            szSummary << pkCity->GetName();
            Reporting::Notification::Send(m_pPlayer->GetID(), 0xa29292b2u,
                pkCity->GetLocation(), szMessage, szSummary);
        }
        UnassignGovernor(pkGovernor, true, false);
    }

    GameCore::Player::CityID pCityID = pkCity->GetComponentID();
    pkGovernor->SetAssignedCityID(pCityID);
    pkGovernor->SetEstablished(false);
    if (pkGovernor->GetTurnsOnSite(pCityID) >=
        GetTurnsToEstablish(GameCore::HashID(static_cast<int>(pkGovernor->GetType()))))
        pkGovernor->SetEstablished(true);
    pkCity->EditCulturalIdentity().DoGovernorChanged();
    GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
    auto & governorAssignedEvent = pGame->GetSignals().OnGovernorAssignedToCity;
    governorAssignedEvent.Dispatch(pkGovernor, pkCity);
    Reporting::Event::Send(0xcf9c73f1u, pkCity->GetComponentID(),
        static_cast<int>(pkGovernor->GetOwner()), static_cast<int>(pkGovernor->GetType()));
    HandleLogging(::String::Basic("Governor Assigned"), pkGovernor, pkCity);
}

// Linux XP2 RVA 0x2b0bdc0
void Governors::UnassignGovernor(GameCore::Governor::Instance * pkGovernor, bool bIsMove, bool bIsForced) {
    pkGovernor->SetEstablished(false);
    if (pkGovernor->GetAssignedCity()) {
        GameCore::Game::Instance * pGame = Context::Globals::GetGame();
        auto & governorRemovedEvent = pGame->GetSignals().OnGovernorRemovedFromCity;
        GameCore::City::Instance * pFormerCity = pkGovernor->EditAssignedCity();
        if (pFormerCity == nullptr) return;
        governorRemovedEvent.Dispatch(pkGovernor, pFormerCity);
        pkGovernor->ClearAssignedCityID();
        pFormerCity->EditCulturalIdentity().DoGovernorChanged();
        if (!bIsMove) {
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_REMOVED_FROM_CITY_MESSAGE");
            szMessage << Localization::Lookup(pFormerCity->GetName());
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_REMOVED_FROM_CITY_SUMMARY");
            szSummary << Localization::Lookup(pkGovernor->GetName().c_str());
            szSummary << Localization::Lookup(pFormerCity->GetName());
            if (bIsForced) {
                Reporting::Event::Send(0xfcfe6900u, pFormerCity->GetComponentID(),
                    static_cast<int>(m_pPlayer->GetID()), static_cast<int>(pkGovernor->GetType()));
                Reporting::Notification::Send(m_pPlayer->GetID(), 0x8713648fu,
                    pFormerCity->GetLocation(), szMessage, szSummary);
            } else {
                Reporting::Notification::Send(m_pPlayer->GetID(), 0xef16ea65u,
                    pFormerCity->GetLocation(), szMessage, szSummary);
            }
        }
    }

    Data::TypedVariantVectorMap kVarMap;
    Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_IDLE_MESSAGE");
    Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_IDLE_SUMMARY");
    szSummary << Localization::Lookup(pkGovernor->GetName().c_str());
    Reporting::Notification::Send(m_pPlayer->GetID(), 0x22508f03u,
        szMessage, szSummary, kVarMap);
    SetTitleConsidered(false);
    Reporting::Event::Send(0xcb6c9e05u,
        static_cast<int>(m_pPlayer->GetID()), static_cast<int>(pkGovernor->GetType()));
}

// Linux XP2 RVA 0x2b0c240
const int Governors::GetTurnsToEstablish(GameCore::HashID eGovernorHash) const {
    const GameCore::Definition::Governor * const pDefinition =
        Definitions::GetGovernorDefinitions().Find(static_cast<uint>(eGovernorHash));
    if (pDefinition) {
        const int iTransitionStrength = pDefinition->GetTransitionStrength();
        const int iTurnsToEstablish = (GetBaseTurnsUntilEstablished() * 100) / iTransitionStrength;
        return iTurnsToEstablish;
    }
    return -1;
}

// Linux XP2 RVA 0x2b0cbd0
const int Governors::GetBaseTurnsUntilEstablished() const {
    return Context::Globals::GetParameters()->GOVERNOR_BASE_TURNS_TO_ESTABLISH();
}

// Linux XP2 RVA 0x2b0c290
const GameCore::Governor::Instance * Governors::GetAssignedGovernor(const GameCore::City::Instance * pkCity) const {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        if (itr->GetAssignedCityID() == pkCity->GetComponentID()) return &*itr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b0c360
const GameCore::Governor::Instance * Governors::GetAssignedGovernor(GameCore::Player::CityID cityId) const {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetAssignedCityID() == cityId) return &*itr;
    return nullptr;
}

// Linux XP2 RVA 0x2b0c430
GameCore::Governor::Instance * Governors::EditAssignedGovernor(const GameCore::City::Instance * pkCity) {
    GameCore::Governor::Instance * pkGovernor = nullptr;
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        if (itr->GetAssignedCityID() == pkCity->GetComponentID()) {
            pkGovernor = &*itr;
            break;
        }
    }
    return pkGovernor;
}

// Linux XP2 RVA 0x2b0c510
void Governors::RemoveGovernorFromCity(const GameCore::City::Instance * pkCity) {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetAssignedCityID() == pkCity->GetComponentID()) UnassignGovernor(&*itr, false, true);
}

// Linux XP2 RVA 0x2b0c8b0
const GameCore::City::Instance * Governors::GetAssignedCity(const GameCore::Governor::Instance * pkGovernor) const {
    if (pkGovernor) {
        GameCore::Player::CityID cityID = pkGovernor->GetAssignedCityID();
        const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(cityID);
        if (pkCity) return pkCity;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b0c8e0
GameCore::City::Instance * Governors::EditAssignedCity(GameCore::Governor::Instance * pkGovernor) {
    if (pkGovernor) {
        GameCore::Player::CityID cityID = pkGovernor->GetAssignedCityID();
        GameCore::City::Instance * pkCity = GameCore::City::CManager::EditCity(cityID);
        if (pkCity) return pkCity;
    }
    return nullptr;
}

} // namespace GameCore::Player

namespace GameCore::Player {

uint Governors::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

#ifdef _MSC_VER

namespace GameCore::Player {

// Linux XP2 RVA 0x2b09880 destroys the members in reverse declaration order.
Governors::~Governors() = default;

} // namespace GameCore::Player
#endif
