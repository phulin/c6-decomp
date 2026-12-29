#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Player/Congress.cpp.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.parts/Government_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Player/Congress.cpp.h"
#include "au/GameCore/Player/ResolutionEffectRefund.cpp.h"
#include "au/FAutoArchiveClassContainer.cpp.h"

namespace Serialization {

static const int CurrentVersion = 12;

// Linux XP2 RVA 0x2a653e0
OStream& operator<<(OStream& stream, const GameCore::Player::ResolutionEffectRefund& value) {
    stream << CurrentVersion;
    stream << value.eResolution;
    stream << value.iWhichEffect;
    stream << value.iRefundPercent;
    return stream;
}

// Linux XP2 RVA 0x2a65430
IStream& operator>>(IStream& stream, GameCore::Player::ResolutionEffectRefund& value) {
    int version;
    stream >> version;
    stream >> value.eResolution;
    stream >> value.iWhichEffect;
    stream >> value.iRefundPercent;
    return stream;
}

// Linux XP2 RVA 0x2a65480
OStream& operator<<(OStream& stream, const GameCore::Player::Congress& value) {
    stream << CurrentVersion;
    stream << value.m_iPlayerFavor;
    stream << value.m_iLifetimeFavor;
    stream << value.m_iPlayerFavorEnteringCongress;
    stream << value.m_iExtraFavorPerTurn;
    stream << value.m_iSuzerainFavorMultiplier;
    stream << value.m_iAllianceFavorMultiplier;
    WriteIndexHashArray(stream, &value.m_aiSuzerainFavorByType.get().front(),
                        GameCore::Definitions::GetMinorCivBonusDefinitions());
    WriteIndexHashArray(stream, &value.m_aiInfluenceTokenFavorByType.get().front(),
                        GameCore::Definitions::GetMinorCivBonusDefinitions());
    WriteIndexHashArray(stream, &value.m_aiTradeRouteFavorByType.get().front(),
                        GameCore::Definitions::GetMinorCivBonusDefinitions());
    stream << value.m_iFavorFromGovernmentSlots;
    WriteIndexHashArray(stream, &value.m_aiTradeRouteByTypeModifier.get().front(),
                        GameCore::Definitions::GetMinorCivBonusDefinitions());
    stream << value.m_iEmergencyTargetFavorModifier;
    stream << value.m_iEmergencyMemberFavorModifier;
    stream << value.m_iGreatPersonFavorModifier;
    stream << value.m_iBidCostModifier;
    stream << value.m_vResolutionEffectRefunds;
    stream << value.m_bWantsCongresstoMeet;
    stream << value.m_iDiploVPLastTurn;
    return stream;
}

// Linux XP2 RVA 0x2a65600
IStream& operator>>(IStream& stream, GameCore::Player::Congress& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlayerFavor;
    ReadVersioned(stream, value.m_iLifetimeFavor, version, 3, 0);
    ReadVersioned(stream, value.m_iPlayerFavorEnteringCongress, version, 7, 0);
    stream >> value.m_iExtraFavorPerTurn;
    stream >> value.m_iSuzerainFavorMultiplier;
    ReadVersioned(stream, value.m_iAllianceFavorMultiplier, version, 12, 0);

    value.m_aiSuzerainFavorByType.edit().resize(
        GameCore::Definitions::GetMinorCivBonusDefinitions().GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiSuzerainFavorByType.edit().front(),
        GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 4, 0);

    value.m_aiInfluenceTokenFavorByType.edit().resize(
        GameCore::Definitions::GetMinorCivBonusDefinitions().GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiInfluenceTokenFavorByType.edit().front(),
        GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 5, 0);

    value.m_aiTradeRouteFavorByType.edit().resize(
        GameCore::Definitions::GetMinorCivBonusDefinitions().GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiTradeRouteFavorByType.edit().front(),
        GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 5, 0);

    ReadVersioned(stream, value.m_iFavorFromGovernmentSlots, version, 9,
                  value.m_iFavorFromGovernmentSlots);

    value.m_aiTradeRouteByTypeModifier.edit().resize(
        GameCore::Definitions::GetMinorCivBonusDefinitions().GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiTradeRouteByTypeModifier.edit().front(),
        GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 10, 0);

    stream >> value.m_iEmergencyTargetFavorModifier;
    stream >> value.m_iEmergencyMemberFavorModifier;
    ReadVersioned(stream, value.m_iGreatPersonFavorModifier, version, 8, 0);
    stream >> value.m_iBidCostModifier;
    ReadVersioned(stream, value.m_vResolutionEffectRefunds, version, 2,
                  value.m_vResolutionEffectRefunds);
    ReadVersioned(stream, value.m_bWantsCongresstoMeet, version, 6, false);
    ReadVersioned(stream, value.m_iDiploVPLastTurn, version, 11, 0);
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2a65ae0
GameCore::Player::Congress * Congress::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Player_Congress.cpp"),
        122, 51, 0) Congress();
}

// Linux XP2 RVA 0x2a664f0
void Congress::Uninitialize() { m_syncArchive.SetID(UINT32_MAX); }

// Linux XP2 RVA 0x2a65990
const GameCore::Player::Congress & Congress::Get(GameCore::PlayerTypes ePlayer) {
    return *static_cast<const Congress *>(Manager::GetInstance().GetPlayer(ePlayer).GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a659c0
const GameCore::Player::Congress & Congress::Get(const GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<const Congress *>(pkPlayer->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a659e0
const GameCore::Player::Congress & Congress::Get(const GameCore::Player::IInstance & kPlayer) {
    return *static_cast<const Congress *>(kPlayer.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a00
GameCore::Player::Congress & Congress::Edit(GameCore::PlayerTypes ePlayer) {
    return *static_cast<Congress *>(Manager::GetInstance().GetPlayer(ePlayer).EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a30
GameCore::Player::Congress & Congress::Edit(GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<Congress *>(pkPlayer->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a50
GameCore::Player::Congress & Congress::Edit(GameCore::Player::IInstance & kPlayer) {
    return *static_cast<Congress *>(kPlayer.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a70
void Congress::Register(const char* name, CreateComponentFunc factory) {
    ms_uiComponentIndex = Manager::GetInstance().RegisterComponent(name, factory);
}

// Linux XP2 RVA 0x2a65b50
Congress::Congress()
    : m_syncArchive(*this, "Player::Congress", AutoVariable::GetSyncManager()),
      m_iPlayerFavor("m_iPlayerFavor", m_syncArchive, 0, false),
      m_iLifetimeFavor("m_iLifetimeFavor", m_syncArchive, 0, false),
      m_iPlayerFavorEnteringCongress("m_iPlayerFavorEnteringCongress", m_syncArchive, 0, false),
      m_iExtraFavorPerTurn("m_iExtraFavorPerTurn", m_syncArchive, 0, false),
      m_iSuzerainFavorMultiplier("m_iSuzerainFavorMultiplier", m_syncArchive, 0, false),
      m_iAllianceFavorMultiplier("m_iAllianceFavorMultiplier", m_syncArchive, 0, false),
      m_aiSuzerainFavorByType("m_aiSuzerainFavorByType", m_syncArchive),
      m_aiInfluenceTokenFavorByType("m_aiInfluenceTokenFavorByType", m_syncArchive),
      m_aiTradeRouteFavorByType("m_aiTradeRouteFavorByType", m_syncArchive),
      m_iFavorFromGovernmentSlots("m_iFavorFromGovernmentSlots", m_syncArchive),
      m_aiTradeRouteByTypeModifier("m_aiTradeRouteByTypeModifier", m_syncArchive),
      m_iEmergencyTargetFavorModifier("m_iEmergencyTargetFavorModifier", m_syncArchive, 0, false),
      m_iEmergencyMemberFavorModifier("m_iEmergencyMemberFavorModifier", m_syncArchive, 0, false),
      m_iGreatPersonFavorModifier("m_iGreatPersonFavorModifier", m_syncArchive, 0, false),
      m_iBidCostModifier("m_iBidCostModifier", m_syncArchive, 0, false),
      m_vResolutionEffectRefunds("m_vResolutionEffectRefunds", m_syncArchive),
      m_bWantsCongresstoMeet("m_bWantsCongresstoMeet", m_syncArchive),
      m_iDiploVPLastTurn("m_iDiploVPLastTurn", m_syncArchive) {
    Reset();
}

// Linux XP2 RVA 0x2a66450
void Congress::Initialize(GameCore::Player::IInstance* player) {
    m_pPlayer = ParentPtr<Instance>(static_cast<Instance*>(player));
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? ComponentID(m_pPlayer->GetID(), 0, ComponentID::PLAYER_CONGRESS).GetBits() : UINT32_MAX);
    Reset();
}

// Linux XP2 RVA 0x2a66500
void Congress::Reset() {
    m_vResolutionEffectRefunds.edit().clear();
    m_aiSuzerainFavorByType.edit().clear();
    m_aiSuzerainFavorByType.edit().resize(Definitions::GetMinorCivBonusDefinitions().GetCount(), 0);
    m_aiInfluenceTokenFavorByType.edit().clear();
    m_aiInfluenceTokenFavorByType.edit().resize(Definitions::GetMinorCivBonusDefinitions().GetCount(), 0);
    m_aiTradeRouteFavorByType.edit().clear();
    m_aiTradeRouteFavorByType.edit().resize(Definitions::GetMinorCivBonusDefinitions().GetCount(), 0);
    m_iFavorFromGovernmentSlots.edit().clear();
    m_iFavorFromGovernmentSlots.edit().resize(Definitions::GetGovernmentSlotDefinitions().GetCount(), 0);
    m_aiTradeRouteByTypeModifier.edit().clear();
    m_aiTradeRouteByTypeModifier.edit().resize(Definitions::GetMinorCivBonusDefinitions().GetCount(), 0);
}

// Linux XP2 RVA 0x2a66690
void Congress::DoTurn() {
    const int change = static_cast<int>(static_cast<uint32_t>(
        m_pPlayer->GetStats().GetDiplomaticVictoryPoints().Value().AsInt()) -
        static_cast<uint32_t>(m_iDiploVPLastTurn.get()));
    if (change != 0) {
        Localization::String message = Localization::Lookup("LOC_NOTIFICATION_GAIN_DIPLO_POINTS_MESSAGE");
        Localization::String summary = Localization::Lookup("LOC_NOTIFICATION_GAIN_DIPLO_POINTS_SUMMARY");
        summary << change;
        const GameCore::Reporting::Value value(0xd6fcf3e4, change);
        GameCore::Reporting::Notification::Send(m_pPlayer->GetID(),
            0xbafc3368, message, summary, value);
        m_iDiploVPLastTurn += change;
    }
}

// Linux XP2 RVA 0x2a668c0
GameAttribute Congress::GetDiplomaticFavorPerTurn(bool includeSteps) const {
    const int baseline = GameCore::Context::Globals::GetParameters()->WORLD_CONGRESS_BASELINE_FAVOR_PER_TURN();
    GameAttribute favor(includeSteps, 0, 0);
    favor.Base().AddStep(GameCore::FixedPoint(baseline),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_BASE");
    favor.Base().AddStep(GameCore::FixedPoint(GetExtraFavorPerTurn()),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_EXTRA");

    const int fromSuzerain = GameCore::Congress::Manager::Get().CalculateSuzerainFavor(m_pPlayer->GetID());
    favor.Base().AddStep(GameCore::FixedPoint(fromSuzerain),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_SUZERAIN");
    const int fromTourism = m_pPlayer->GetCulture().GetTourismIntoFavorCalculated();
    favor.Base().AddStep(GameCore::FixedPoint(fromTourism),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_TOURISM");
    const int fromPolicies = m_pPlayer->GetCulture().CalcFavorPerTurnFromCurrentPolicies();
    favor.Base().AddStep(GameCore::FixedPoint(fromPolicies),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_POLICIES");
    const int fromBuildings = m_pPlayer->GetCulture().CalcFavorPerTurnFromCurrentBuildings();
    favor.Base().AddStep(GameCore::FixedPoint(fromBuildings),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_BUILDINGS");
    const int fromPollution = GameCore::Congress::Manager::Get().CalculateCO2Favor(m_pPlayer->GetID());
    favor.Base().AddStep(GameCore::FixedPoint(fromPollution),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_CO2");
    const int fromGrievances = GameCore::Congress::Manager::Get().CalculateGrievancesFavor(m_pPlayer->GetID());
    favor.Base().AddStep(GameCore::FixedPoint(fromGrievances),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_GRIEVANCES");
    const int fromCapitals = GameCore::Congress::Manager::Get().CalculateOriginalCapitalFavor(m_pPlayer->GetID());
    favor.Base().AddStep(GameCore::FixedPoint(fromCapitals),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_ORIGINAL_CAPITALS");

    const GameCore::GovernmentTypes government = m_pPlayer->GetCulture().GetCurrentGovernment();
    if (!m_pPlayer->GetCulture().IsInAnarchy() && government != static_cast<GameCore::GovernmentTypes>(-1)) {
        uint32_t governmentFavor = 0;
        const GameCore::Definition::Government_XP2* definition =
            GameCore::Definitions::GetGovernment_XP2Definitions().Find(static_cast<uint32_t>(government));
        if (definition) governmentFavor = static_cast<uint32_t>(definition->GetFavor());
        const GameCore::Definition::GovernmentSlotCollection& slots = GameCore::Definitions::GetGovernmentSlotDefinitions();
        for (const auto& slot : slots) {
            const GameCore::GovernmentSlotTypes type =
                static_cast<GameCore::GovernmentSlotTypes>(slot->GetCollectionIndex());
            if (GetFavorFromGovernmentSlots(type) > 0) {
                governmentFavor += static_cast<uint32_t>(GetFavorFromGovernmentSlots(type)) * static_cast<uint32_t>(
                    m_pPlayer->GetCulture().GetNumPolicySlotsSpecificType(type));
            }
        }
        if (static_cast<int>(governmentFavor) > 0) {
            favor.Base().AddStep(GameCore::FixedPoint(static_cast<int>(governmentFavor)),
                "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_GOVERNMENT");
        }
    }

    const int fromTradePartners = m_pPlayer->GetTrade().CalcFavorPerTurnFromTradePartners();
    favor.Base().AddStep(GameCore::FixedPoint(fromTradePartners),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_TRADE_PARTNERS");
    const int fromAlliances = m_pPlayer->GetDiplomacy().CalcFavorPerTurnFromAlliances();
    favor.Base().AddStep(GameCore::FixedPoint(fromAlliances),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_ALLIANCES");
    const int fromDelegations = m_pPlayer->GetDiplomacy().CalculateFavorPerDelegation();
    favor.Base().AddStep(GameCore::FixedPoint(fromDelegations),
        "LOC_PLAYER_YIELD_DELEGATIONS");
    const int fromEmbassies = m_pPlayer->GetDiplomacy().CalculateFavorPerEmbassy();
    favor.Base().AddStep(GameCore::FixedPoint(fromEmbassies),
        "LOC_PLAYER_YIELD_EMBASSIES");
    return favor;
}

// Linux XP2 RVA 0x2a667f0
void Congress::ChangeDiplomaticFavor(int change, FavorChangeReason reason) {
    m_iPlayerFavor += change;
    m_iPlayerFavor = std::max(m_iPlayerFavor.get(), 0);
    if (change > 0) m_iLifetimeFavor += change;
    Reporting::Event::Send(0x68e7d3da, static_cast<int>(m_pPlayer->GetID()),
                           change, static_cast<int>(reason));
}

// Linux XP2 RVA 0x2a66e60
int Congress::GetResolutionEffectRefundPercent(ResolutionTypes resolution, int effect) const {
    uint total = 0;
    for (const auto& row : m_vResolutionEffectRefunds.get())
        if (row.eResolution == resolution && row.iWhichEffect == effect) total += row.iRefundPercent;
    return (100 > std::max(0, static_cast<int>(total)) ? std::max(0, static_cast<int>(total)) : 100);
}

// Linux XP2 RVA 0x2a66ed0
void Congress::ChangeResolutionEffectRefundPercent(ResolutionTypes resolution, int effect, int change) {
    for (auto& row : m_vResolutionEffectRefunds.edit()) {
        if (row.eResolution == resolution && row.iWhichEffect == effect) {
            row.iRefundPercent = static_cast<int>(static_cast<uint>(row.iRefundPercent) + change);
            return;
        }
    }
    const ResolutionEffectRefund refund{resolution, effect, change};
    m_vResolutionEffectRefunds.edit().push_back(refund);
}

// Linux XP2 RVA 0x2a67120
void Congress::ChangeWantsCongressToMeet(bool wants) {
    m_bWantsCongresstoMeet = wants;
    Reporting::Event::Send(0x23aceece);
}

uint Congress::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {
Congress::~Congress() = default;
}

// Linux XP2 RVA 0x2a671b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ResolutionEffectRefund & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

template const AutoVariableString* FAutoArchiveClassContainerBase<GameCore::Player::Congress>::getVariableName(const FAutoVariableBase&) const;
template void FAutoArchiveClassContainerBase<GameCore::Player::Congress>::setVariableName(const FAutoVariableBase&, const AutoVariableString&);
template AutoVariableNameMap* FAutoArchiveClassContainerBase<GameCore::Player::Congress>::getNames() const;
template AutoVariableString FAutoArchiveClassContainer<GameCore::Player::Congress>::debugDump(const FAutoVariableBase&) const;
template AutoVariableString FAutoArchiveClassContainer<GameCore::Player::Congress>::stackTraceRemark(const FAutoVariableBase&) const;
