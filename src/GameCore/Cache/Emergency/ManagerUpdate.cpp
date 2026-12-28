#include "GameCore/Cache/Emergency/EventStream/ManagerEntry.hpp"
#include "GameCore/Definition/EmergencyAlliance.inl"
#include "GameCore/Definition/EmergencyAllianceText.inl"
#include "GameCore/Definition/EmergencyReward.inl"
#include "GameCore/Definition/EmergencyRewardTiers.inl"
#include "GameCore/Definition/EmergencyAlliance_XP2.inl"
#include "GameCore/Definition/EmergencyAlliance_XP2Scores.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Player/ReligionAccess.inl"
#include "Types/Vector.inl"
#include "GameCore/Cache/Emergency/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/EmergencyBuff.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "GameCore/Definition/EmergencyReward.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Emergency/InstanceData.inl"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "au/GameCore/Cache/Emergency/ManagerUpdate.cpp.h"

namespace GameCore::Cache::Emergency {

// Linux XP2 RVA 0x272e7c0
void Manager::Update(const EventStream::ManagerEntry & kEventData, bool) { m_kValues = kEventData.m_kVariants; }

// Linux XP2 RVA 0x272e7d0
const Manager::Values & Manager::GetCacheValues() const { return m_kValues; }

// Linux XP2 RVA 0x272ccb0
Manager::Manager() {}

// Linux XP2 RVA 0x272ccc0
Manager::~Manager() {}

// Linux XP2 RVA 0x272ccd0
void Manager::Initialize(const GameCore::Emergency::Manager* pkEmergencyManager, bool) {
    Fill(pkEmergencyManager, m_kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x272cce0
void Manager::Fill(const GameCore::Emergency::Manager* pkEmergencyManager, Values& kValues, bool) {
    ::Types::Vector<const GameCore::Emergency::Instance*, ::Types::LinearAlloc::Default<1, 0>> kCurrent;
    pkEmergencyManager->GetCurrentEmergencies(kCurrent);
    ::Types::Vector<const GameCore::Emergency::Instance*, ::Types::LinearAlloc::Default<1, 0>> kPending;
    pkEmergencyManager->GetPendingEmergencies(kPending);
    kValues.m_vkCurrentCache.resize(kCurrent.size());
    kValues.m_vkTentativeCache.resize(kPending.size());

    for (uint i = 0; i < kCurrent.size() + kPending.size(); ++i) {
        EmergencyInfoCache* pkCache = kValues.m_vkCurrentCache.data();
        const GameCore::Emergency::Instance* pkEmergency;
        if (i < kCurrent.size()) {
            pkCache = kValues.m_vkCurrentCache.data() + i;
            pkEmergency = kCurrent[i];
        } else {
            pkCache = kValues.m_vkTentativeCache.data() + (i - kCurrent.size());
            pkEmergency = kPending[i - kCurrent.size()];
        }

        const auto* pkDefinition =
            Definitions::GetEmergencyAllianceDefinitions().Find(static_cast<uint>(pkEmergency->eEmergencyType));
        if (pkDefinition) {
        bool bChanged = false;
        const auto* pkDefinitionXP2 =
            Definitions::GetEmergencyAlliance_XP2Definitions().Find(pkDefinition->GetEmergencyTypeHash());

        if (pkCache->typeCache.m_eTarget != pkEmergency->eTarget ||
            pkCache->typeCache.m_eEmergency != pkEmergency->eEmergencyType ||
            !(pkCache->typeCache.m_sCrisisName != "")) {
            pkCache->typeCache.m_eTarget = pkEmergency->eTarget;
            pkCache->typeCache.m_eEmergency = pkEmergency->eEmergencyType;

            pkCache->typeCache.m_sBuffText.clear();
            pkCache->typeCache.m_sBuffText.reserve(pkDefinition->GetEffects().GetCount());
            for (const auto* pkBuff : pkDefinition->GetEffects())
                if (pkBuff->GetDescription())
                    pkCache->typeCache.m_sBuffText.push_back(Localization::Lookup(pkBuff->GetDescription()).toUTF8());

            pkCache->typeCache.m_sMemberRewardTextFirst.clear();
            pkCache->typeCache.m_sMemberRewardTextTop.clear();
            pkCache->typeCache.m_sMemberRewardTextBottom.clear();
            pkCache->typeCache.m_sMemberRewardTextExtra.clear();
            pkCache->typeCache.m_sTargetRewardText.clear();
            for (const auto* pkReward : pkDefinition->GetRewards()) {
                if (pkReward->GetDescription()) {
                    if (pkReward->IsOnSuccess()) {
                        if (pkReward->IsFirstPlace())
                            pkCache->typeCache.m_sMemberRewardTextFirst.push_back(
                                Localization::Lookup(pkReward->GetDescription()).toUTF8());
                        if (pkReward->IsBottomTier())
                            pkCache->typeCache.m_sMemberRewardTextBottom.push_back(
                                Localization::Lookup(pkReward->GetDescription()).toUTF8());
                        if (pkReward->IsTopTier())
                            pkCache->typeCache.m_sMemberRewardTextTop.push_back(
                                Localization::Lookup(pkReward->GetDescription()).toUTF8());
                        if (!pkReward->IsBottomTier() && !pkReward->IsTopTier() && !pkReward->IsFirstPlace())
                            pkCache->typeCache.m_sMemberRewardTextExtra.push_back(
                                Localization::Lookup(pkReward->GetDescription()).toUTF8());
                    } else {
                        pkCache->typeCache.m_sTargetRewardText.push_back(
                            Localization::Lookup(pkReward->GetDescription()).toUTF8());
                    }
                }
            }

            pkCache->typeCache.m_sScoreSourcesText.clear();
            if (pkDefinitionXP2) {
                for (const auto* pkSource : pkDefinitionXP2->GetScoreSources())
                    if (pkSource->GetDescription())
                        pkCache->typeCache.m_sScoreSourcesText.push_back(
                            Localization::Lookup(pkSource->GetDescription()).toUTF8());
            }

            pkCache->typeCache.m_sCrisisName = pkDefinition->GetName();
            auto kDescription = Localization::Lookup(pkDefinition->GetEmergencyTextBlock()->GetDescription());
            auto kDescriptionShort = Localization::Lookup(pkDefinition->GetEmergencyTextBlock()->GetDescriptionShorter());
            auto kGoal = Localization::Lookup(pkDefinition->GetGoalTextBlock()->GetGoalDescription());
            auto kTentative = Localization::Lookup(pkDefinition->GetGoalTextBlock()->GetTentativeGoalDescription());
            auto kShortGoal = Localization::Lookup(pkDefinition->GetGoalTextBlock()->GetShortGoalDescription());
            auto kTargetShortGoal = Localization::Lookup(pkDefinition->GetGoalTextBlock()->GetShortTargetGoalDescription());

            if (pkEmergency->eTarget != static_cast<PlayerTypes>(-1)) {
                const char* pszName = GameCore::Context::Globals::GetGame()->GetPlayer(pkEmergency->eTarget).GetName();
                kDescription << pszName;
                kDescription.NameArgument(kDescription.GetArgumentCount(), "TargetName");
                kDescriptionShort << pszName;
                kDescriptionShort.NameArgument(kDescriptionShort.GetArgumentCount(), "TargetName");
                kGoal << pszName;
                kGoal.NameArgument(kGoal.GetArgumentCount(), "TargetName");
                kTentative << pszName;
                kTentative.NameArgument(kTentative.GetArgumentCount(), "TargetName");
            }
            {
                const auto sData = pkEmergency->GetStringData(0);
                kDescription << sData.c_str();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "OldCityName");
                kDescriptionShort << sData.c_str();
                kDescriptionShort.NameArgument(kDescriptionShort.GetArgumentCount(), "OldCityName");
                kGoal << sData.c_str();
                kGoal.NameArgument(kGoal.GetArgumentCount(), "OldCityName");
                kTentative << sData.c_str();
                kTentative.NameArgument(kTentative.GetArgumentCount(), "OldCityName");
                pkCache->typeCache.m_sCityName = sData.c_str();
            }
            {
                const auto sData = pkEmergency->GetStringData(1);
                kDescription << sData.c_str();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "OldReligion");
                kDescriptionShort << sData.c_str();
                kDescriptionShort.NameArgument(kDescriptionShort.GetArgumentCount(), "OldReligion");
                kGoal << sData.c_str();
                kGoal.NameArgument(kGoal.GetArgumentCount(), "OldReligion");
                kTentative << sData.c_str();
                kTentative.NameArgument(kTentative.GetArgumentCount(), "OldReligion");
            }
            {
                const auto sData = pkEmergency->GetStringData(2);
                kDescription << sData.c_str();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "OldPlayerName");
                kDescriptionShort << sData.c_str();
                kDescriptionShort.NameArgument(kDescriptionShort.GetArgumentCount(), "OldPlayerName");
                kGoal << sData.c_str();
                kGoal.NameArgument(kGoal.GetArgumentCount(), "OldPlayerName");
                kTentative << sData.c_str();
                kTentative.NameArgument(kTentative.GetArgumentCount(), "OldPlayerName");
            }

            {
                const auto* pkCity = pkEmergency->GetData(GameCore::Emergency::Instance::CITY_ID) != pkEmergency->GetDataEnd()
                    ? GameCore::City::CManager::GetCityAt(*pkEmergency->GetData(GameCore::Emergency::Instance::CITY_ID))
                    : nullptr;
                if (pkCity) {
                    kDescription << pkCity->GetName();
                    kDescription.NameArgument(kDescription.GetArgumentCount(), "CityName");
                    kDescriptionShort << pkCity->GetName();
                    kDescriptionShort.NameArgument(kDescriptionShort.GetArgumentCount(), "CityName");
                    kGoal << pkCity->GetName();
                    kGoal.NameArgument(kGoal.GetArgumentCount(), "CityName");
                    kTentative << pkCity->GetName();
                    kTentative.NameArgument(kTentative.GetArgumentCount(), "CityName");
                    kShortGoal << pkCity->GetName();
                    kShortGoal.NameArgument(kShortGoal.GetArgumentCount(), "CityName");
                    kTargetShortGoal << pkCity->GetName();
                    kTargetShortGoal.NameArgument(kTargetShortGoal.GetArgumentCount(), "CityName");
                    pkCache->typeCache.m_sCityName = pkCity->GetName();
                    const auto* pkReligion =
                        GameCore::Context::Globals::GetGame()->GetPlayer(pkEmergency->eTarget).GetReligion().GetReligionCreated();
                    if (pkReligion) {
                        const auto sReligion = GameCore::Context::Globals::GetGame()
                                                   ->GetPlayer(pkEmergency->eTarget)
                                                   .GetReligion()
                                                   .GetReligionCreated()
                                                   ->GetName();
                        kDescription << sReligion.c_str();
                        kDescription.NameArgument(kDescription.GetArgumentCount(), "NewReligion");
                        kDescriptionShort << sReligion.c_str();
                        kDescriptionShort.NameArgument(kDescriptionShort.GetArgumentCount(), "NewReligion");
                        kGoal << sReligion.c_str();
                        kGoal.NameArgument(kGoal.GetArgumentCount(), "NewReligion");
                        kTentative << sReligion.c_str();
                        kTentative.NameArgument(kTentative.GetArgumentCount(), "NewReligion");
                        kShortGoal << sReligion.c_str();
                        kShortGoal.NameArgument(kShortGoal.GetArgumentCount(), "NewReligion");
                        kTargetShortGoal << sReligion.c_str();
                        kTargetShortGoal.NameArgument(kTargetShortGoal.GetArgumentCount(), "NewReligion");
                    }
                }
            }

            const int iTurns = Rules::Economic::Get().AdjustForGameSpeed(pkDefinition->GetDuration(),
                                                                         static_cast<GameSpeed_ScalingTypes>(0xafc894aa));
            kDescription << iTurns;
            kDescription.NameArgument(kDescription.GetArgumentCount(), "Turns");
            kDescriptionShort << iTurns;
            kDescriptionShort.NameArgument(kDescriptionShort.GetArgumentCount(), "Turns");
            kGoal << iTurns;
            kGoal.NameArgument(kGoal.GetArgumentCount(), "Turns");
            kTentative << iTurns;
            kTentative.NameArgument(kTentative.GetArgumentCount(), "Turns");
            {
                const int iHalfTurns = iTurns / 2 + 1;
                kDescription << iHalfTurns;
                kDescription.NameArgument(kDescription.GetArgumentCount(), "HalfTurns");
                kDescriptionShort << iHalfTurns;
                kDescriptionShort.NameArgument(kDescriptionShort.GetArgumentCount(), "HalfTurns");
                kGoal << iHalfTurns;
                kGoal.NameArgument(kGoal.GetArgumentCount(), "HalfTurns");
                kTentative << iHalfTurns;
                kTentative.NameArgument(kTentative.GetArgumentCount(), "HalfTurns");
            }

            pkCache->typeCache.m_sTypeDescription = kDescription.toUTF8();
            pkCache->typeCache.m_sTypeDescriptionShort = kDescriptionShort.toUTF8();
            pkCache->typeCache.m_sGoalDescription = kGoal.toUTF8();
            pkCache->typeCache.m_sTypeDescriptionTentative = kTentative.toUTF8();
            pkCache->typeCache.m_sShortGoalDescription = kShortGoal.toUTF8();
            pkCache->typeCache.m_sTargetShortGoalDescription = kTargetShortGoal.toUTF8();
            pkCache->typeCache.m_sFlavor = Localization::Lookup(pkDefinition->GetEmergencyTextBlock()->GetFlavor()).toUTF8();
            pkCache->typeCache.m_sExtraBuffs =
                Localization::Lookup(pkDefinition->GetEmergencyTextBlock()->GetExtraEffects()).toUTF8();
            pkCache->typeCache.m_sExtraRewards =
                Localization::Lookup(pkDefinition->GetEmergencyTextBlock()->GetExtraRewards()).toUTF8();
            bChanged = true;
        }

        const auto iTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        if (bChanged || pkEmergency->iStartingTurn == iTurn - 1) {
            pkCache->dynamicsCache.m_bStarted = pkEmergency->iEndingTurn != -1;
            pkCache->dynamicsCache.m_eMembers.clear();
            pkCache->dynamicsCache.m_eMembers.reserve(pkEmergency->m_Members.size());
            for (const auto ePlayer : pkEmergency->m_Members) pkCache->dynamicsCache.m_eMembers.push_back(ePlayer);
            pkCache->dynamicsCache.m_eCaresAbout.clear();
            pkCache->dynamicsCache.m_eCaresAbout.reserve(pkEmergency->m_Members.size() + 1);
            pkCache->dynamicsCache.m_eCaresAbout.push_back(pkEmergency->eTarget);
            for (const auto ePlayer : pkEmergency->m_Members) pkCache->dynamicsCache.m_eCaresAbout.push_back(ePlayer);

            pkCache->dynamicsCache.m_sGoalNames.clear();
            auto it = pkEmergency->GetData(GameCore::Emergency::Instance::CITY_ID);
            for (; it != pkEmergency->GetDataEnd(); ++it) {
                const auto* pkCity = GameCore::City::CManager::GetCityAt(*it);
                if (!pkCity ||
                    (pkDefinition->GetGoalTriggerHash() == 0xda9861cd && it + 1 != pkEmergency->GetDataEnd())) {
                    pkCache->dynamicsCache.m_sGoalNames.push_back("");
                    pkCache->dynamicsCache.m_sTargetGoalNames.push_back("");
                } else {
                    auto kListGoal = Localization::Lookup(pkDefinition->GetGoalTextBlock()->GetListGoal());
                    auto kTargetListGoal = Localization::Lookup(pkDefinition->GetGoalTextBlock()->GetTargetListGoal());
                    kListGoal << pkCity->GetName();
                    kTargetListGoal << pkCity->GetName();
                    const auto* pkReligion =
                        GameCore::Context::Globals::GetGame()->GetPlayer(pkEmergency->eTarget).GetReligion().GetReligionCreated();
                    if (pkReligion) {
                        const auto sReligion = GameCore::Context::Globals::GetGame()
                                                   ->GetPlayer(pkEmergency->eTarget)
                                                   .GetReligion()
                                                   .GetReligionCreated()
                                                   ->GetName();
                        kListGoal << sReligion.c_str();
                        kListGoal.NameArgument(kListGoal.GetArgumentCount(), "NewReligion");
                        kTargetListGoal << sReligion.c_str();
                        kTargetListGoal.NameArgument(kTargetListGoal.GetArgumentCount(), "NewReligion");
                    }
                    pkCache->dynamicsCache.m_sGoalNames.push_back(kListGoal.toUTF8());
                    pkCache->dynamicsCache.m_sTargetGoalNames.push_back(kTargetListGoal.toUTF8());
                }
            }
            pkCache->statusCache.m_bGoalCompleted.clear();
            pkCache->statusCache.m_bGoalCompleted.reserve(pkEmergency->GetNumGoals());
            pkCache->statusCache.m_bSuccess = true;
            for (uint uiGoal = 0; uiGoal < pkEmergency->GetNumGoals(); ++uiGoal) {
                pkCache->statusCache.m_bGoalCompleted.push_back(pkEmergency->GetStatus(uiGoal));
                if (!pkEmergency->GetStatus(uiGoal)) pkCache->statusCache.m_bSuccess = false;
            }
            pkCache->statusCache.turnsleft = pkEmergency->iEndingTurn - iTurn - 1;
            pkCache->statusCache.m_iPlayerScores.clear();
            pkCache->statusCache.m_iPlayerScores.resize(64, 0);
            for (uint uiMember = 0; uiMember < pkEmergency->m_Members.size(); ++uiMember)
                pkCache->statusCache.m_iPlayerScores[static_cast<int>(pkEmergency->m_Members[uiMember])] =
                    pkEmergency->GetPlayerScore(pkEmergency->m_Members[uiMember]);
            pkCache->statusCache.m_iPlayerTiers.clear();
            pkCache->statusCache.m_iPlayerTiers.resize(64, -1);
            for (uint uiMember = 0; uiMember < pkEmergency->m_Members.size(); ++uiMember)
                pkCache->statusCache.m_iPlayerTiers[static_cast<int>(pkEmergency->m_Members[uiMember])] =
                    pkEmergency->GetPlayerTier(pkEmergency->m_Members[uiMember]);
        } else {
            pkCache->statusCache.m_bGoalCompleted.clear();
            pkCache->statusCache.m_bGoalCompleted.reserve(pkEmergency->GetNumGoals());
            pkCache->statusCache.m_bSuccess = true;
            for (uint uiGoal = 0; uiGoal < pkEmergency->GetNumGoals(); ++uiGoal) {
                pkCache->statusCache.m_bGoalCompleted.push_back(pkEmergency->GetStatus(uiGoal));
                if (!pkEmergency->GetStatus(uiGoal)) pkCache->statusCache.m_bSuccess = false;
            }
            pkCache->statusCache.turnsleft = pkEmergency->iEndingTurn - iTurn - 1;
            pkCache->statusCache.m_iPlayerScores.clear();
            pkCache->statusCache.m_iPlayerScores.resize(64, 0);
            for (uint uiMember = 0; uiMember < pkEmergency->m_Members.size(); ++uiMember)
                pkCache->statusCache.m_iPlayerScores[static_cast<int>(pkEmergency->m_Members[uiMember])] =
                    pkEmergency->GetPlayerScore(pkEmergency->m_Members[uiMember]);
        }
        }
    }
}

// Linux XP2 RVA 0x272e720
void Manager::Update(const GameCore::Emergency::Manager* pkEmergencyManager, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkEmergencyManager, m_kValues);
    Fill(pkEmergencyManager, m_kValues, C6_CACHE_FULL);
    GameCore::Reporting::Event::Send(0x281d81d2);
}

// Linux XP2 RVA 0x272e770
void Manager::Check(const GameCore::Emergency::Manager* pkEmergencyManager, const Values&) {
    Values kValues;
    Fill(pkEmergencyManager, kValues, C6_CACHE_FULL);
}

} // namespace GameCore::Cache::Emergency
