#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TrainUnitType.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c97d80
void TrainUnitType::GetName(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(TrainUnitType::GetTypeName()));
    if (quest && quest->GetInstanceName()) {
        const auto * unit = Definitions::GetUnitDefinitions().At(kQuestData.m_iPrimaryParameter);
        if (unit) {
            Localization::String text = Localization::Lookup(quest->GetInstanceName());
            text << unit->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c97e70
void TrainUnitType::GetDescription(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(TrainUnitType::GetTypeName()));
    if (quest && quest->GetInstanceDescription()) {
        const auto * unit = Definitions::GetUnitDefinitions().At(kQuestData.m_iPrimaryParameter);
        if (unit) {
            Localization::String text = Localization::Lookup(quest->GetInstanceDescription());
            text << unit->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c97f60
void TrainUnitType::SubscribeToSignals_Impl() {
    auto * signals = &Context::Globals::GetGame()->GetSignals();
    m_OnUnitCreated = signals->OnUnitCreated.Subscribe(
        Message::Slot(this, &TrainUnitType::OnUnitCreated));
    m_OnTechnologyResearched = signals->OnTechnologyResearched.Subscribe(
        Message::Slot(this, &TrainUnitType::OnTechnologyResearched));
    m_OnCivicCulturevated = signals->OnCivicCulturevated.Subscribe(
        Message::Slot(this, &TrainUnitType::OnCivicCulturevated));
}

// Linux XP2 RVA 0x2c97c30
// Linux XP2 RVA 0x2c97cd0
TrainUnitType::~TrainUnitType() {
    m_OnUnitCreated.Unsubscribe();
    m_OnTechnologyResearched.Unsubscribe();
    m_OnCivicCulturevated.Unsubscribe();
}

// Linux XP2 RVA 0x2c98480
void TrainUnitType::CompleteQuest_Impl(Quests::QuestData & kQuestData) {
    Context::Globals::EditPlayer(kQuestData.m_eActor).EditInfluence().GiveFreeTokenToPlayer(kQuestData.m_eClient);
}

// Linux XP2 RVA 0x2c982e0
bool TrainUnitType::IsValidToStartQuest_Impl(PlayerTypes eClient, PlayerTypes eActor) const {
    return IsAnyUnitValid(eActor);
}

// Linux XP2 RVA 0x2c984b0
bool TrainUnitType::IsUnitUpgradeAvailable(PlayerTypes eActor, UnitTypes eUnit) const {
    const auto& player = Context::Globals::GetPlayer(eActor);
    const auto* info = Definitions::GetUnitDefinitions().At(uint(eUnit));
    if (!info) return false;
    for (const auto* link : info->GetUpgradeUnitCollection()) {
        if (!link || !link->GetUpgradeUnitReference()) continue;
        const auto index = link->GetUpgradeUnitReference()->GetCollectionIndex();
        const auto* upgrade = Definitions::GetUnitDefinitions().At(index);
        if (!upgrade) continue;
        const auto* tech = upgrade->GetPrereqTechReference();
        bool hasTech = true;
        if (tech) {
            const auto techType = TechTypes(tech->GetCollectionIndex());
            hasTech = player.GetTechs().HasTech(techType);
        }
        const auto* civic = upgrade->GetPrereqCivicReference();
        bool hasCivic = true;
        if (civic) {
            const auto civicType = CivicTypes(civic->GetCollectionIndex());
            hasCivic = player.GetCulture().HasCivic(civicType);
        }
        if (hasTech && hasCivic && player.GetUnits().CanEverTrain(UnitTypes(index))) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c98630
bool TrainUnitType::IsUnitValid(PlayerTypes eActor, UnitTypes eUnit) const {
    const auto& player = Context::Globals::GetPlayer(eActor);
    if (!player.GetUnits().CanEverTrain(eUnit)) return false;
    const auto* info = Definitions::GetUnitDefinitions().At(uint(eUnit));
    if (!info || !info->IsCanTrain()) goto invalid;
    if (info->GetCombat() <= 0 && info->GetRangedCombat() <= 0 && info->GetBombard() <= 0) goto invalid;
    if (IsUnitUpgradeAvailable(eActor, eUnit)) goto invalid;
    if (Rules::Era::Get().GetEraOfPrereqs(eUnit) != player.GetEra()) goto invalid;
    return true;

invalid:
    return false;
}

// Linux XP2 RVA 0x2c982f0
bool TrainUnitType::IsAnyUnitValid(PlayerTypes eActor) const {
    for (const auto* info : Definitions::GetUnitDefinitions()) {
        const auto type = UnitTypes(info->GetCollectionIndex());
        if (IsUnitValid(eActor, type)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c983f0
void TrainUnitType::FindValidUnits(PlayerTypes eActor, Utilities::WeightedVector<UnitTypes, 1> & vCandidates) {
    vCandidates.clear();
    for (const auto* info : Definitions::GetUnitDefinitions()) {
        const auto type = UnitTypes(info->GetCollectionIndex());
        if (IsUnitValid(eActor, type)) vCandidates.push_back(type, 1);
    }
}

// Linux XP2 RVA 0x2c980e0
void TrainUnitType::OnUnitCreated(Unit::Instance * pUnit, const City::Instance * pCity) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pUnit->GetOwner() == q.m_eActor && int(pUnit->GetType()) == q.m_iPrimaryParameter)
            CompleteQuest(q);
    }
}

// Linux XP2 RVA 0x2c98180
void TrainUnitType::OnTechnologyResearched(Player::Instance * pPlayer, TechTypes eTech) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pPlayer && pPlayer->GetID() == q.m_eActor &&
            IsUnitUpgradeAvailable(pPlayer->GetID(), UnitTypes(q.m_iPrimaryParameter)))
            CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c98230
void TrainUnitType::OnCivicCulturevated(Player::Instance * pPlayer, CivicTypes eCivic) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pPlayer && pPlayer->GetID() == q.m_eActor &&
            IsUnitUpgradeAvailable(pPlayer->GetID(), UnitTypes(q.m_iPrimaryParameter)))
            CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c97cf0
void TrainUnitType::WriteParameterData(::Serialization::OStream & out, const GameCore::Quests::QuestData & data) {
    const int version = 1;
    out << version;
    Serialization::WriteIndexToHash(out, data.m_iPrimaryParameter, Definitions::GetUnitDefinitions());
}

// Linux XP2 RVA 0x2c97d40
void TrainUnitType::ReadParameterData(::Serialization::IStream & in, GameCore::Quests::QuestData & data) {
    int version;
    in >> version;
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in, Definitions::GetUnitDefinitions());
}

} // namespace GameCore::Quests::Logic

#include "CivTech/Libs/Types/Types_FastDelegate.h"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c98350
void TrainUnitType::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes, GameCore::PlayerTypes eActor) {
    int selected = -1;
    Utilities::WeightedVector<UnitTypes, 1> candidates;
    FindValidUnits(eActor, candidates);
    if (candidates.size() > 0) {
        auto roll = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        selected = int(candidates.RemoveAtRandom(&roll, "Choosing random unit type for Train Unit quest"));
    }
    kQuestData.m_iPrimaryParameter = selected;
}

// Linux XP2 RVA 0x2c984a0
void TrainUnitType::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

} // namespace GameCore::Quests::Logic
