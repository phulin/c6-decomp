#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerTechBoost.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99710
void TriggerTechBoost::GetName(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(TriggerTechBoost::GetTypeName()));
    if (quest && quest->GetInstanceName()) {
        const auto * technology = Definitions::GetTechnologyDefinitions().At(kQuestData.m_iPrimaryParameter);
        if (technology) {
            Localization::String text = Localization::Lookup(quest->GetInstanceName());
            text << technology->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c99800
void TriggerTechBoost::GetDescription(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(TriggerTechBoost::GetTypeName()));
    if (quest && quest->GetInstanceDescription()) {
        const auto * technology = Definitions::GetTechnologyDefinitions().At(kQuestData.m_iPrimaryParameter);
        if (technology) {
            Localization::String text = Localization::Lookup(quest->GetInstanceDescription());
            text << technology->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c998f0
void TriggerTechBoost::SubscribeToSignals_Impl() {
    auto * signals = &Context::Globals::GetGame()->GetSignals();
    m_OnTechnologyResearched = signals->OnTechnologyResearched.Subscribe(
        Message::Slot(this, &TriggerTechBoost::OnTechnologyResearched));
    m_OnTechnologyBoosted = signals->OnTechnologyBoostTriggered.Subscribe(
        Message::Slot(this, &TriggerTechBoost::OnTechnologyBoosted));
}

// Linux XP2 RVA 0x2c99ce0
void TriggerTechBoost::CompleteQuest_Impl(Quests::QuestData & kQuestData) {
    Context::Globals::EditPlayer(kQuestData.m_eActor).EditInfluence().GiveFreeTokenToPlayer(kQuestData.m_eClient);
}

// Linux XP2 RVA 0x2c99bb0
void TriggerTechBoost::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes, GameCore::PlayerTypes eActor) {
    int choice = -1;
    Utilities::WeightedVector<TechTypes, 1> candidates;
    FindValidBoosts(eActor, candidates);
    if (candidates.size() > 0) {
        auto roll = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        choice = int(candidates.RemoveAtRandom(&roll, "Choosing random tech type for Trigger Tech Boost quest"));
    }
    kQuestData.m_iPrimaryParameter = choice;
}

// Linux XP2 RVA 0x2c99b40
bool TriggerTechBoost::IsValidToStartQuest_Impl(PlayerTypes eClient, PlayerTypes eActor) const {
    return IsAnyBoostValid(eActor);
}

// Linux XP2 RVA 0x2c99b50
bool TriggerTechBoost::IsAnyBoostValid(PlayerTypes eActor) const {
    for (const auto* info : Definitions::GetTechnologyDefinitions()) {
        const auto type = TechTypes(info->GetCollectionIndex());
        if (IsBoostValid(eActor, type)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c99c50
void TriggerTechBoost::FindValidBoosts(PlayerTypes eActor, Utilities::WeightedVector<TechTypes, 1> & vCandidates) {
    vCandidates.clear();
    for (const auto* info : Definitions::GetTechnologyDefinitions()) {
        const auto type = TechTypes(info->GetCollectionIndex());
        if (IsBoostValid(eActor, type)) vCandidates.push_back(type, 1);
    }
}

// Linux XP2 RVA 0x2c99d10
bool TriggerTechBoost::IsBoostValid(PlayerTypes eActor, TechTypes eTech) const {
    const auto& player = Context::Globals::GetPlayer(eActor);
    if (!player.GetTechs().HasTech(eTech) &&
        !player.GetTechs().HasBoostBeenTriggered(eTech)) {
        const auto* const info = Definitions::GetTechnologyDefinitions().At(uint(eTech));
        if (info && Boost::Manager::HasBoost(info)) {
            const auto* const era = info->GetEraReference();
            if (era) {
                const auto eraType = EraTypes(era->GetCollectionIndex());
                if (eraType == player.GetEra()) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c999f0
void TriggerTechBoost::OnTechnologyResearched(Player::Instance * pPlayer, TechTypes eTech) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pPlayer->GetID() == q.m_eActor && int(eTech) == q.m_iPrimaryParameter)
            CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c99a80
void TriggerTechBoost::OnTechnologyBoosted(Player::Instance * pPlayer, TechTypes eTech) {
    auto& manager = Manager::Edit();
    bool completed;
    do {
        completed = false;
        for (auto& q : manager.GetCurrentQuestData()) {
            if (q.m_eType == GetType() && pPlayer->GetID() == q.m_eActor &&
                int(eTech) == q.m_iPrimaryParameter && CompleteQuest(q)) {
                completed = true;
                break;
            }
        }
    } while (completed);
}

// Linux XP2 RVA 0x2c99680
void TriggerTechBoost::WriteParameterData(::Serialization::OStream & out, const GameCore::Quests::QuestData & data) {
    const int version = 1;
    out << version;
    Serialization::WriteIndexToHash(out, data.m_iPrimaryParameter, Definitions::GetTechnologyDefinitions());
}

// Linux XP2 RVA 0x2c996d0
void TriggerTechBoost::ReadParameterData(::Serialization::IStream & in, GameCore::Quests::QuestData & data) {
    int version;
    in >> version;
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in, Definitions::GetTechnologyDefinitions());
}

// Linux XP2 RVA 0x2c99d00
void TriggerTechBoost::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

} // namespace GameCore::Quests::Logic
