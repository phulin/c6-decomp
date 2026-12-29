#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27cde40
Diplomacy::Diplomacy(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27ce620
void Diplomacy::Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool) {
    m_kValues = kEventData.m_kValues;
}

// Linux XP2 RVA 0x27cef30
int Diplomacy::GetSpyCapacity() const {
    return m_kValues.m_iSpyCapacity;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Diplomacy::~Diplomacy() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27cf080
int Diplomacy::CalcFavorPerTurnFromAlliances() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().CalcFavorPerTurnFromAlliances();
}

// Linux XP2 RVA 0x27cf0b0
int Diplomacy::ComputeDOWWarmongerPoints(GameCore::PlayerTypes eWarRecipient, GameCore::WarTypes warType) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().ComputeDOWWarmongerPoints(eWarRecipient, warType);
}

// Linux XP2 RVA 0x27ceff0
int Diplomacy::ComputeResearchAgreementTurns(GameCore::PlayerTypes eOtherPlayer, GameCore::TechTypes eTech) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().ComputeResearchAgreementTurns(eOtherPlayer, eTech);
}

// Linux XP2 RVA 0x27cea10
int Diplomacy::GetDeclaredFriendshipTurn(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().GetDeclaredFriendshipTurn(ePlayer);
}

// Linux XP2 RVA 0x27ce9e0
int Diplomacy::GetDenounceTurn(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().GetDenouncedTurn(ePlayer);
}

// Linux XP2 RVA 0x27cefc0
GameCore::TechTypes Diplomacy::GetResearchAgreementTech(GameCore::PlayerTypes ePlayer) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().GetResearchAgreementTech(ePlayer);
}

// Linux XP2 RVA 0x27ce8d0
bool Diplomacy::HasDefensivePact(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().HasDefensivePact(ePlayer);
}

// Linux XP2 RVA 0x27ce870
bool Diplomacy::HasDelegationAt(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().HasDelegationAt(ePlayer);
}

// Linux XP2 RVA 0x27ce8a0
bool Diplomacy::HasEmbassyAt(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().HasEmbassyAt(ePlayer);
}

// Linux XP2 RVA 0x27ce970
bool Diplomacy::HasOpenBordersFrom(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().HasOpenBordersFrom(ePlayer);
}

// Linux XP2 RVA 0x27ce940
bool Diplomacy::IsFightingAnyJointWarWith(GameCore::PlayerTypes ePartner) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().IsFightingAnyJointWarWith(ePartner);
}

// Linux XP2 RVA 0x27ce900
bool Diplomacy::IsFightingJointWarAgainst(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes ePartner) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().IsFightingJointWarAgainst(eTarget) == ePartner;
}

// Linux XP2 RVA 0x27cf0e0
bool Diplomacy::IsPromiseMade(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().IsPromiseMade(eOtherPlayer, ePromiseType, nullptr, nullptr, nullptr);
}

// Linux XP2 RVA 0x27cedb0
bool Diplomacy::IsVisibilitySourceActive(GameCore::PlayerTypes eTargetPlayer, GameCore::DiplomaticVisibilitySources eSource) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().IsVisibilitySourceActive(eTargetPlayer, eSource);
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27cf020
int Diplomacy::ComputeCityWarmongerPoints(GameCore::Player::ComponentID kCityID, GameCore::PlayerTypes ePreviousOwner, bool bRazeCity) {
    auto* city = GameCore::City::CManager::GetCity(kCityID);
    auto& diplomacy = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy();
    return diplomacy.ComputeCityWarmongerPoints(city, ePreviousOwner, static_cast<GameCore::WarTypes>(-1), bRazeCity);
}

// Linux XP2 RVA 0x27cede0
uint Diplomacy::GetNextEscapingSpyID() {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNextEscapingSpy()->GetID();
}

// Linux XP2 RVA 0x27cee10
uint Diplomacy::GetNextPursuedSpyID() {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNextPursuedSpy()->GetID();
}

// Linux XP2 RVA 0x27ceed0
const GameCore::Player::OffMapSpy * Diplomacy::GetNthOffMapSpy(int iIndex) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNthOffMapSpy(iIndex);
}

// Linux XP2 RVA 0x27ceea0
int Diplomacy::GetNumSpiesOffMap() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNumSpiesOffMap();
}

// Linux XP2 RVA 0x27cef00
int Diplomacy::GetSourceTurnsRemaining(GameCore::City::Instance * pkCity) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetSourceTurnsRemaining(pkCity);
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ce720
bool Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_bCanDeclareWarOn[static_cast<size_t>(ePlayer)];
    return false;
}

// Linux XP2 RVA 0x27ce760
bool Diplomacy::CanLiberateCityTo(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_bCanLiberateCityTo[static_cast<size_t>(ePlayer)];
    return false;
}

// Linux XP2 RVA 0x27ce7a0
bool Diplomacy::CanMakePeaceWith(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_bCanMakePeaceWith[static_cast<size_t>(ePlayer)];
    return false;
}

// Linux XP2 RVA 0x27ceb50
int Diplomacy::GetAllianceLevel(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAllianceLevel[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27cec50
int Diplomacy::GetAlliancePointsPerTurn(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAlliancePointsPerTurn[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27cec10
int Diplomacy::GetAllianceTurnsThisLevel(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAlliancePoints[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27cebd0
int Diplomacy::GetAllianceTurnsToNextLevel(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAlliancePointsForLevel[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27ced30
int Diplomacy::GetAllianceTurnsUntilExpiration(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAllianceTurnsToExpiration[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27ceb90
int Diplomacy::GetAllianceType(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAllianceType[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27ce9a0
int Diplomacy::GetAtWarChangeTurn(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAtWarChangeTurn[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27cef40
int Diplomacy::GetCountSpyMissions() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetMissionHistories().size();
}

// Linux XP2 RVA 0x27cecf0
int Diplomacy::GetGrievancesWithPlayer(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iGrievances[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27cea80
int Diplomacy::GetMetTurn(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iMetTurn[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27cee70
const GameCore::Player::CapturedSpy * Diplomacy::GetNthCapturedSpy(int iIndex) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNthCapturedSpy(iIndex);
}

// Linux XP2 RVA 0x27cef70
const GameCore::Player::MissionHistoryRecord * Diplomacy::GetNthSpyMission(int iIndex) const {
    if (GetCountSpyMissions() > iIndex) return &GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetMissionHistories()[iIndex];
    return nullptr;
}

// Linux XP2 RVA 0x27cee40
int Diplomacy::GetNumSpiesCaptured() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNumSpiesCaptured();
}

// Linux XP2 RVA 0x27ced70
GameCore::DiplomaticVisibilityTypes Diplomacy::GetVisibilityOn(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_diplomaticVisibility[static_cast<size_t>(ePlayer)];
    return static_cast<GameCore::DiplomaticVisibilityTypes>(-1);
}

// Linux XP2 RVA 0x27cea40
bool Diplomacy::HasMet(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iMetTurn[static_cast<size_t>(ePlayer)] != -1;
    return false;
}

// Linux XP2 RVA 0x27ce6e0
bool Diplomacy::IsAtWarWith(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_bAtWarWith[static_cast<size_t>(ePlayer)];
    return false;
}

// Linux XP2 RVA 0x27ce640
bool Diplomacy::IsAtWarWithHumans() const {
    for (auto& instance : GameCore::Cache::Player::Manager::GetInstance().GetAlive()) {
        if (instance->GetID() != m_pkPlayer->GetID() && instance->IsHuman() && IsAtWarWith(instance->GetID())) return true;
    }
    return false;
}

// Linux XP2 RVA 0x27ce820
bool Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eTargetPlayer, ::Data::TypedVariantMap * pkResults) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().IsDiplomaticActionValid(action, eTargetPlayer, true, false, false, pkResults, true);
}

// Linux XP2 RVA 0x27ce7e0
bool Diplomacy::IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_bIsEnforcingBorders[static_cast<size_t>(ePlayer)];
    return false;
}

} // namespace GameCore::Cache::Player

void GameCore::Cache::Player::Diplomacy::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ceac0
int Diplomacy::GetNumPlayersMet() const {
    int result;
    auto& aliveIDs = GameCore::Cache::Player::Manager::GetInstance().GetAliveIDs();
    auto* begin2 = aliveIDs.begin();
    auto* end2 = aliveIDs.end();
    if (begin2 != end2) {
        GameCore::PlayerTypes * it2 = const_cast<GameCore::PlayerTypes *>(begin2);
        int i2 = 0;
        do {
            if (*it2 != m_pkPlayer->GetID()) {
                result = (HasMet(*it2) ? i2 + (!GameCore::Cache::Player::Manager::GetInstance().IsBarbarian(*it2)) : i2);
            } else {
                result = i2;
            }
            ++it2;
            i2 = result;
        } while (end2 != it2);
        return i2;
    }
    return 0;
}

} // namespace GameCore::Cache::Player

#ifdef _MSC_VER

namespace GameCore::Cache::Player {

::String::Basic Diplomacy::GetAlliancePointsTooltip(PlayerTypes player) const {
    if (Manager::GetInstance().IsValid(player))
        return m_kValues.m_sAlliancePointTooltips[static_cast<size_t>(player)];
    return "";
}

} // namespace GameCore::Cache::Player
#endif

#include "EASTL/fixed_vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27cde60
void Diplomacy::Initialize(const GameCore::Player::Diplomacy* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27cde70
void Diplomacy::Update(const GameCore::Player::Diplomacy* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::PlayerDiplomacy::Reflection::Variants1 kVariants;
        Fill(pkSource, &kVariants);
    }
    Fill(pkSource, &m_kValues);
}

// Linux XP2 RVA 0x27ce210
void Diplomacy::Fill(const GameCore::Player::Diplomacy* pkDiplomacy, GameCore::PlayerDiplomacy::Reflection::Variants1* pkVariants) {
    for (const auto eOther : GameCore::Player::Manager::GetInstance().GetWasEverAliveIDs()) {
        const int i = static_cast<int>(eOther);
        pkVariants->m_iMetTurn[i] = pkDiplomacy->HasMet(eOther) ? pkDiplomacy->GetMetTurn(eOther) : -1;
        pkVariants->m_bAtWarWith[i] = pkDiplomacy->IsAtWarWith(eOther);
        pkVariants->m_iAtWarChangeTurn[i] = pkDiplomacy->GetAtWarChangeTurn(eOther);
        pkVariants->m_bCanDeclareWarOn[i] =
            pkDiplomacy->CanDeclareWarOn(eOther, static_cast<WarTypes>(0x4396d725), false, false, -1, nullptr);
        pkVariants->m_bCanLiberateCityTo[i] = pkDiplomacy->CanLiberateCityTo(eOther);
        pkVariants->m_bCanMakePeaceWith[i] = pkDiplomacy->CanMakePeaceWith(eOther, false, nullptr);
        pkVariants->m_bIsEnforcingBorders[i] = pkDiplomacy->IsEnforcingBorders(eOther);
        pkVariants->m_diplomaticVisibility[i] = pkDiplomacy->GetVisibilityOn(eOther);

        const auto* pkParameters = ::GameCore::Context::Globals::GetParameters();
        pkVariants->m_iAllianceLevel[i] = pkDiplomacy->GetAllianceLevelWithPlayer(eOther);
        int iPointsForLastLevel = 0;
        int iPointsForLevel = 0;
        switch (pkVariants->m_iAllianceLevel[i]) {
        case 1:
            iPointsForLevel = Rules::Economic::Get().AdjustForGameSpeed(pkParameters->ALLIANCE_LEVEL_TWO_XP());
            break;
        case 2:
            iPointsForLastLevel = Rules::Economic::Get().AdjustForGameSpeed(pkParameters->ALLIANCE_LEVEL_TWO_XP());
            iPointsForLevel = Rules::Economic::Get().AdjustForGameSpeed(pkParameters->ALLIANCE_LEVEL_THREE_XP());
            break;
        }
        pkVariants->m_iAlliancePoints[i] = pkDiplomacy->GetAlliancePointsWithPlayer(eOther) - iPointsForLastLevel;
        pkVariants->m_iAlliancePointsForLevel[i] = iPointsForLevel - iPointsForLastLevel;
        pkVariants->m_sAlliancePointTooltips[i].Empty();
        pkVariants->m_iAlliancePointsPerTurn[i] = GameCore::Game::DiplomaticRelations::Get().GetAlliancePointsPerTurn(
            pkDiplomacy->GetPlayer().GetID(), eOther, &pkVariants->m_sAlliancePointTooltips[i]);
        pkVariants->m_iGrievances[i] = pkDiplomacy->GetGrievancesFromPlayer(eOther);
        pkVariants->m_iAllianceTurnsToExpiration[i] = pkDiplomacy->GetAllianceTurnsUntilEnd(eOther);
        pkVariants->m_iAllianceType[i] = static_cast<int>(pkDiplomacy->GetAllianceType(eOther));
    }
    pkVariants->m_iSpyCapacity = pkDiplomacy->GetPlayer().GetEspionage().GetSpyCapacity();
}

// Linux XP2 RVA 0x27ce630
void Diplomacy::Fill(const GameCore::Player::Diplomacy* pkDiplomacy, Values& kValues) { Fill(pkDiplomacy, &kValues); }

} // namespace GameCore::Cache::Player
