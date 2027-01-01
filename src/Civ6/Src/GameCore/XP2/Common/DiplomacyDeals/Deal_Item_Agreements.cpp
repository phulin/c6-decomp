#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_War.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "CivTech/Libs/Platform/Common/Platform_Assert.h"

#include "CivTech/Libs/Platform/Common/Platform_dprintf.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_String.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Favor.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"

namespace Data {

Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);

Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);

} // namespace Data

namespace GameCore::Diplomacy::Deal::Item {

bool IsActionTypeAlliance(ActionTypes);

// Linux XP2 RVA 0x2c6b0a0
Agreements::Agreements() { m_uiSubType = static_cast<uint>(AgreementTypes::NO_DIPLOACTION); }

// Linux XP2 RVA 0x2c6b280
void Agreements::DoTurn(uint dealId) {
    if (!IsStillValid()) {
        Revoke();
    } else if (IsExpired()) {
        if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
            GameCore::Player::Instance& kFromPlayer =
                Context::Globals::GetPlayer(GetFromPlayer());
            const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(
                GameCore::Types::GetIndex(static_cast<GameCore::TechTypes>(static_cast<int>(GetValueType()))));
            if (!kFromPlayer.GetTechs().HasBoostBeenTriggered(eTech))
                kFromPlayer.EditTechs().TriggerBoost(eTech, GameCore::BOOST_SOURCE_RESEARCH_AGREEMENT);

            GameCore::Player::Instance& kToPlayer =
                Context::Globals::GetPlayer(GetToPlayer());
            if (!kToPlayer.GetTechs().HasBoostBeenTriggered(eTech))
                kToPlayer.EditTechs().TriggerBoost(eTech, GameCore::BOOST_SOURCE_RESEARCH_AGREEMENT);
        }
        Revoke();
    }
    (void)dealId;
}

// Linux XP2 RVA 0x2c6b380
void Agreements::Enact(uint dealId) {
    GameCore::Player::Instance& kFromPlayer =
        Context::Globals::GetPlayer(GetFromPlayer());
    GameCore::Player::Instance& kToPlayer =
        Context::Globals::GetPlayer(GetToPlayer());

    switch (GetAgreementType()) {
    case AgreementTypes::ALLIANCE: {
        kToPlayer.EditDiplomacy().SetHasAllied(kFromPlayer.GetID(), static_cast<GameCore::AllianceTypes>(
            GameCore::Types::GetIndex(static_cast<GameCore::AllianceTypes>(
                static_cast<int>(GetValueType())))));
        break;
    }
    case AgreementTypes::OPEN_BORDERS:
        kToPlayer.EditDiplomacy().SetHasOpenBordersFrom(kFromPlayer.GetID(), true);
        break;
    case AgreementTypes::MAKE_PEACE:
        if (kFromPlayer.GetDiplomacy().IsAtWarWith(kToPlayer.GetID()))
            kFromPlayer.EditDiplomacy().MakePeaceWith(kToPlayer.GetID(), false);
        break;
    case AgreementTypes::DEFENSIVE_PACT:
        kToPlayer.EditDiplomacy().SetHasDefensivePact(kFromPlayer.GetID(), true);
        break;
    case AgreementTypes::JOINT_WAR: {
        const GameCore::PlayerTypes eTargetPlayer =
            static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
        kFromPlayer.EditDiplomacy().SetFightingJointWar(eTargetPlayer, kToPlayer.GetID());
        kToPlayer.EditDiplomacy().SetFightingJointWar(eTargetPlayer, kFromPlayer.GetID());
        GameCore::WarTypes JointWarType = static_cast<GameCore::WarTypes>(0x1d3fe969u);
        if (GetParameters().FindVariant(0xc9f3bfe3u))
            JointWarType = static_cast<GameCore::WarTypes>(static_cast<uint>(
                GetParameters().GetVariant(0xc9f3bfe3u)));
        GameCore::Diplomacy::Manager::SendAction(
            GameCore::Diplomacy::Action::SetWarState::Create(
                kFromPlayer.GetID(), eTargetPlayer, JointWarType, true));
        GameCore::Diplomacy::Manager::SendAction(
            GameCore::Diplomacy::Action::SetWarState::Create(
                kToPlayer.GetID(), eTargetPlayer, JointWarType, true));
        break;
    }
    case AgreementTypes::THIRD_PARTY_WAR: {
        const GameCore::PlayerTypes eWarTargetPlayer =
            static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
        GameCore::WarTypes ThirdPartyWarType = static_cast<GameCore::WarTypes>(0x4396d725u);
        if (GetParameters().FindVariant(0xc9f3bfe3u))
            ThirdPartyWarType = static_cast<GameCore::WarTypes>(static_cast<uint>(
                GetParameters().GetVariant(0xc9f3bfe3u)));
        GameCore::Diplomacy::Manager::SendAction(
            GameCore::Diplomacy::Action::SetWarState::Create(
                kFromPlayer.GetID(), eWarTargetPlayer, ThirdPartyWarType, true));
        break;
    }
    case AgreementTypes::RESEARCH_AGREEMENT: {
        const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(
            GameCore::Types::GetIndex(static_cast<GameCore::TechTypes>(
                static_cast<int>(GetValueType()))));
        kFromPlayer.EditDiplomacy().SetResearchAgreementTech(kToPlayer.GetID(), eTech);
        const int iDuration = kFromPlayer.GetDiplomacy().ComputeResearchAgreementTurns(
            kToPlayer.GetID(), eTech);
        SetDuration(iDuration);
        break;
    }
    default:
        break;
    }
    Instance::Enact(dealId);
}

// Linux XP2 RVA 0x2c6b6e0
const char* Agreements::ItemDescription(char* pszBuffer, size_t uiBufferSize) const {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) <= 0) return pszBuffer;
    *pszBuffer = '\0';
    switch (GetAgreementType()) {
    case AgreementTypes::MAKE_PEACE:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Peace");
        break;
    case AgreementTypes::OPEN_BORDERS:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Open Borders");
        break;
    case AgreementTypes::DEFENSIVE_PACT:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Defensive Pact");
        break;
    case AgreementTypes::RESEARCH_AGREEMENT:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Research Agreement");
        break;
    case AgreementTypes::JOINT_WAR:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Joint War");
        break;
    case AgreementTypes::THIRD_PARTY_WAR:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Third-Party War");
        break;
    case AgreementTypes::ALLIANCE: {
        const auto alliance = static_cast<AllianceTypes>(static_cast<int>(GetValueType()));
        Platform::strcpy_s(pszBuffer, uiBufferSize, GameCore::Types::GetDisplayName(alliance));
        break;
    }
    default:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Unknown agreement");
        break;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6b100
void Agreements::Revoke() {
    if (Game::GetInstance().IsInitialized() && m_iEnactTurn >= 0) {
        m_iEnactTurn = -1;

        Player::Instance & kFromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
        Player::Instance & kToPlayer = Context::Globals::GetPlayer(GetToPlayer());
        switch (GetAgreementType()) {
        case AgreementTypes::OPEN_BORDERS:
            kToPlayer.EditDiplomacy().SetHasOpenBordersFrom(kFromPlayer.GetID(), false);
            break;
        case AgreementTypes::DEFENSIVE_PACT:
            kToPlayer.EditDiplomacy().SetHasDefensivePact(kFromPlayer.GetID(), false);
            break;
        case AgreementTypes::JOINT_WAR: {
            const auto eWarAgainstPlayer = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
            kToPlayer.EditDiplomacy().SetFightingJointWar(eWarAgainstPlayer, PlayerTypes::NO_PLAYER);
            break;
        }
        case AgreementTypes::THIRD_PARTY_WAR: {
            const auto eWarAgainstPlayer = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
            kFromPlayer.EditDiplomacy().SetFightingJointWar(eWarAgainstPlayer, PlayerTypes::NO_PLAYER);
            kToPlayer.EditDiplomacy().SetFightingJointWar(eWarAgainstPlayer, PlayerTypes::NO_PLAYER);
            break;
        }
        case AgreementTypes::RESEARCH_AGREEMENT:
            kToPlayer.EditDiplomacy().SetResearchAgreementTech(kFromPlayer.GetID(), TechTypes::NO_TECH);
            break;
        }
    }
}

// Linux XP2 RVA 0x2c6b7c0
GameCore::Diplomacy::Deal::ValidationResult Agreements::IsValid(
    const GameCore::Diplomacy::Deal::Instance* pkDeal,
    GameCore::Diplomacy::Deal::ResultsType* pkResults) const {
    auto eResult = Instance::IsValid(pkDeal, pkResults);
    if (eResult == ValidationResult::VALID) {
        if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
            if (GameCore::Types::GetIndex(static_cast<TechTypes>(static_cast<int>(GetValueType()))) ==
                TechTypes::NO_TECH) {
                eResult = ValidationResult::MISSING_DEPENDENCY;
            }
        } else if (IsActionTypeAlliance(GetAgreementType())) {
            AllianceTypes iIndex = GameCore::Types::GetIndex(
                static_cast<AllianceTypes>(static_cast<int>(GetValueType())));
            if (iIndex == AllianceTypes::NO_ALLIANCE) {
                eResult = ValidationResult::MISSING_DEPENDENCY;
            } else {
                Player::Instance& kFromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
                Player::Instance& kToPlayer = Context::Globals::GetPlayer(GetToPlayer());
                if (kFromPlayer.GetDiplomacy().GetPlayerWithAllianceType(iIndex) != PlayerTypes::NO_PLAYER ||
                    kToPlayer.GetDiplomacy().GetPlayerWithAllianceType(iIndex) != PlayerTypes::NO_PLAYER ||
                    !kFromPlayer.GetDiplomacy().HasDeclaredFriendship(GetToPlayer())) {
                    eResult = ValidationResult::INVALID;
                }
            }
        } else if (GetAgreementType() == AgreementTypes::JOINT_WAR) {
            PlayerTypes eWarWithPlayer = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
            const auto& gameDiplomacy = Game::DiplomaticRelations::Get();

            if (!Player::Manager::GetInstance().IsValid(eWarWithPlayer) ||
                !Player::Manager::GetInstance().IsAlive(eWarWithPlayer) ||
                !Player::Manager::GetInstance().IsMajor(eWarWithPlayer)) {
                eResult = ValidationResult::MISSING_DEPENDENCY;
            } else if (gameDiplomacy.IsAtWar(GetFromPlayer(), eWarWithPlayer) ||
                       gameDiplomacy.IsAtWar(GetToPlayer(), eWarWithPlayer)) {
                eResult = ValidationResult::INVALID;
            } else {
                const Player::Instance& kFromPlayer =
                    Player::Manager::GetInstance().GetPlayer(GetFromPlayer());
                if (!kFromPlayer.GetDiplomacy().IsDealItemValid(*this)) {
                    eResult = ValidationResult::INVALID;
                }
            }
        } else if (GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR) {
            PlayerTypes eWarWithPlayer = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
            const auto& gameDiplomacy = Game::DiplomaticRelations::Get();

            if (!Player::Manager::GetInstance().IsValid(eWarWithPlayer) ||
                !Player::Manager::GetInstance().IsAlive(eWarWithPlayer) ||
                !Player::Manager::GetInstance().IsMajor(eWarWithPlayer)) {
                eResult = ValidationResult::MISSING_DEPENDENCY;
            } else if (!gameDiplomacy.IsAtWar(GetFromPlayer(), eWarWithPlayer) &&
                       gameDiplomacy.IsAtWar(GetToPlayer(), eWarWithPlayer)) {
                const Player::Instance& kFromPlayer =
                    Player::Manager::GetInstance().GetPlayer(GetFromPlayer());
                const Player::Instance& kToPlayer =
                    Player::Manager::GetInstance().GetPlayer(GetToPlayer());
                (void)kToPlayer;
                if (!kFromPlayer.GetDiplomacy().IsDealItemValid(*this)) {
                    eResult = ValidationResult::INVALID;
                }
            } else {
                eResult = ValidationResult::INVALID;
            }
        }
    }
    return eResult;
}

// Linux XP2 RVA 0x2c6bad0
bool Agreements::IsStillValid() const {
    if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
        GameCore::Player::Instance& kFromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
        GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(
            GameCore::Types::GetIndex(static_cast<GameCore::TechTypes>(
                static_cast<int>(GetValueType()))));
        if (kFromPlayer.GetTechs().HasBoostBeenTriggered(eTech) || kFromPlayer.GetTechs().HasTech(eTech))
            return false;
        GameCore::Player::Instance& kToPlayer = Context::Globals::GetPlayer(GetToPlayer());
        if (kToPlayer.GetTechs().HasBoostBeenTriggered(eTech) || kToPlayer.GetTechs().HasTech(eTech))
            return false;
    } else if (GetAgreementType() == AgreementTypes::JOINT_WAR) {
        const GameCore::PlayerTypes eWarWithPlayer =
            static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
        GameCore::Player::Instance& kFromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
        if (!kFromPlayer.GetDiplomacy().IsAtWarWith(eWarWithPlayer)) return false;
        GameCore::Player::Instance& kToPlayer = Context::Globals::GetPlayer(GetToPlayer());
        if (!kToPlayer.GetDiplomacy().IsAtWarWith(eWarWithPlayer)) return false;
    } else if (GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR) {
        const GameCore::PlayerTypes eWarWithPlayer =
            static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
        GameCore::Player::Instance& kFromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
        if (!kFromPlayer.GetDiplomacy().IsAtWarWith(eWarWithPlayer)) return false;
        GameCore::Player::Instance& kToPlayer = Context::Globals::GetPlayer(GetToPlayer());
        if (!kToPlayer.GetDiplomacy().IsAtWarWith(eWarWithPlayer)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x3c0051c
uint Agreements::ms_uiTypeHash = 0x8bbf84cc;

// Linux XP2 RVA 0x2c6bc90
bool Agreements::IsBidirectional() const {
    if (GetAgreementType() == AgreementTypes::OPEN_BORDERS ||
        GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR) return false;
    return true;
}

// Linux XP2 RVA 0x2c6bcc0
bool Agreements::IsEquivalent(const Instance& other) const {
    if (!Instance::IsEquivalent(other) &&
        (!IsBidirectional() || GetType() != other.GetType() || GetSubType() != other.GetSubType()))
        return false;
    return true;
}

// Linux XP2 RVA 0x2c6bd30
bool Agreements::IsMutuallyExclusiveWith(const Instance& other) const {
    return IsBidirectional() && IsEquivalent(other) &&
           other.GetSubType() != static_cast<uint>(AgreementTypes::MAKE_PEACE);
}

// Linux XP2 RVA 0x2c6bd80
void Agreements::Read(Serialization::IStream& kLoadFrom) {
    Instance::Read(kLoadFrom);
    int iVersion;
    kLoadFrom >> iVersion;
    if (iVersion == 1) {
        AgreementTypes eAgreementType;
        Serialization::EnumFromStream(kLoadFrom, eAgreementType);
        m_uiSubType = static_cast<uint>(eAgreementType);
    }
}

const int CurrentVersion = 2;

// Linux XP2 RVA 0x2c6bdc0
void Agreements::Write(Serialization::OStream& kSaveTo) {
    Instance::Write(kSaveTo);
    kSaveTo << CurrentVersion;
}

// Linux XP2 RVA 0x2c6bde0
void Agreements::ReadParameters(Serialization::IStream& kLoadFrom) {
    int iVersion;
    kLoadFrom >> iVersion;
    kLoadFrom >> m_kParameters;
    if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
        SetValueType(Data::TypedVariant(static_cast<int>(GameCore::Types::GetIndex(
            static_cast<GameCore::TechTypes>(static_cast<int>(GetValueType()))))));
    }
}

const int CurrentParameterVersion = 1;

// Linux XP2 RVA 0x2c6be80
void Agreements::WriteParameters(Serialization::OStream& kSaveTo) {
    Data::TypedVariantMap kTemp(m_kParameters);
    if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
        kTemp.SetVariant(0x234988cfu, static_cast<int>(GameCore::Types::GetHash(
            static_cast<GameCore::TechTypes>(static_cast<int>(GetValueType())))));
    }
    kSaveTo << CurrentParameterVersion;
    Data::operator<<(kSaveTo, kTemp);
}

// Linux XP2 RVA 0x2c6bf10
void Agreements::SetAgreementType(AgreementTypes eAgreementType) { m_uiSubType = static_cast<uint>(eAgreementType); }

// Linux XP2 RVA 0x2c6bf20
Instance& Agreements::operator=(const Instance& rhs) {
    if (&rhs != this && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
    }
    return *this;
}

// Linux XP2 RVA 0x2c6bf60
Agreements* Agreements::Create() {
    return new (Platform::GetMemBlockType(),
                C6_GAME_FILE(R"(XP2\Common\DiplomacyDeals\Deal_Item_Agreements.cpp)", "XP2/Common/DiplomacyDeals/Deal_Item_Agreements.cpp"),
                0x1e4, 0x33, 0) Agreements();
}

// Linux XP2 RVA 0x2c6bfd0
const Agreements* Agreements::Find(GameCore::PlayerTypes eFromPlayer,
                                   GameCore::PlayerTypes eToPlayer,
                                   AgreementTypes eAgreementType) {
    const GameCore::Diplomacy::Deal::DealArray& kDeals =
        GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(eFromPlayer);
    for (GameCore::Diplomacy::Deal::DealArray::const_iterator itrDeal = kDeals.begin();
         itrDeal != kDeals.end(); ++itrDeal) {
        const GameCore::Diplomacy::Deal::Instance* pkDeal = *itrDeal;
        const GameCore::Diplomacy::Deal::ItemArray& kItems = pkDeal->GetItems();
        for (const auto& rItem : kItems) {
            if (rItem->GetType() != static_cast<uint>(GameCore::Diplomacy::Deal::Item::Types::AGREEMENTS) ||
                !rItem->IsEnacted() || rItem->IsExpired())
                continue;
            Agreements* pkAgreement = static_cast<Agreements*>(rItem.get());
            if (pkAgreement->GetOtherPlayer(eFromPlayer) == eToPlayer &&
                pkAgreement->GetAgreementType() == eAgreementType) return pkAgreement;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c6c0f0
void Agreements::CreatePossible(const GameCore::Diplomacy::Deal::Instance* pkForDeal,
                                GameCore::PlayerTypes eFromPlayer,
                                GameCore::PlayerTypes eToPlayer,
                                uint uiSubType,
                                GameCore::Diplomacy::Deal::ItemArray& kItems) {
    const GameCore::Definition::DiplomaticActionCollection& kDiploActions =
        GameCore::Definitions::GetDiplomaticActionDefinitions();
    if (GameCore::Player::Manager::GetInstance().IsAlive(eFromPlayer) && GameCore::Player::Manager::GetInstance().IsAlive(eToPlayer)) {
        const GameCore::Player::Instance& kFromPlayer =
            GameCore::Player::Manager::GetInstance().GetPlayer(eFromPlayer);
        const GameCore::Player::Instance& kToPlayer =
            GameCore::Player::Manager::GetInstance().GetPlayer(eToPlayer);

        switch (uiSubType) {
        case 0: {
            for (auto itr = kDiploActions.begin(); itr != kDiploActions.end(); ++itr) {
                GameCore::Definition::DiplomaticActionReference kAction = *itr;
                if (!kAction->IsAgreement()) continue;
                AgreementTypes eType = static_cast<AgreementTypes>(kAction->GetTypeHash());
                if (GameCore::Diplomacy::Deal::Manager::FindDealItemByType(
                        eFromPlayer, eToPlayer, GameCore::Diplomacy::Deal::Item::Types::AGREEMENTS,
                        static_cast<uint>(eType)))
                    continue;
                if (kFromPlayer.GetDiplomacy().IsDiplomaticActionValid( static_cast<GameCore::AI::DiplomaticActions>(kAction->GetCollectionIndex()), eToPlayer, kFromPlayer.IsHuman(), false, false, nullptr, true)) {
                    bool bAdd = true;
                    switch (eType) {
                    case AgreementTypes::RESEARCH_AGREEMENT: {
                        Agreements kTemp;
                        kTemp.SetAgreementType(AgreementTypes::RESEARCH_AGREEMENT);
                        kTemp.SetPlayers(eFromPlayer, eToPlayer);
                        bAdd = false;
                        const GameCore::Definition::TechnologyCollection& kTechnologies =
                            GameCore::Definitions::GetTechnologyDefinitions();
                        for (const auto* kTech : kTechnologies) {
                            kTemp.SetValueType(Data::TypedVariant(kTech->GetCollectionIndex()));
                            if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                                bAdd = true;
                                break;
                            }
                        }
                        break;
                    }
                    case AgreementTypes::JOINT_WAR: {
                        Agreements kTemp;
                        kTemp.SetAgreementType(AgreementTypes::JOINT_WAR);
                        kTemp.SetPlayers(eFromPlayer, eToPlayer);
                        bAdd = false;
                        const GameCore::Player::List& kAliveMajors =
                            GameCore::Player::Manager::GetInstance().GetAliveMajors();
                        for (GameCore::Player::Instance* pkPlayer : kAliveMajors) {
                            if (pkPlayer->GetID() != eFromPlayer && pkPlayer->GetID() != eToPlayer) {
                                kTemp.SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                                if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                                    bAdd = true;
                                    break;
                                }
                            }
                        }
                        break;
                    }
                    case AgreementTypes::THIRD_PARTY_WAR: {
                        Agreements kTemp;
                        kTemp.SetAgreementType(AgreementTypes::THIRD_PARTY_WAR);
                        kTemp.SetPlayers(eFromPlayer, eToPlayer);
                        bAdd = false;
                        const GameCore::Player::List& kAliveMajors =
                            GameCore::Player::Manager::GetInstance().GetAliveMajors();
                        for (GameCore::Player::Instance* pkPlayer : kAliveMajors) {
                            if (pkPlayer->GetID() != eFromPlayer && pkPlayer->GetID() != eToPlayer) {
                                kTemp.SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                                if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                                    bAdd = true;
                                    break;
                                }
                            }
                        }
                        break;
                    }
                    case AgreementTypes::ALLIANCE:
                        bAdd = false;
                        break;
                    default:
                        break;
                    }
                    if (bAdd) {
                        Agreements* pkItem = Create();
                        pkItem->SetPlayers(eFromPlayer, eToPlayer);
                        pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                            kAction->GetDuration(), static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
                        pkItem->SetAgreementType(eType);
                        kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkItem));
                    }
                }
            }
            break;
        }
        case static_cast<uint>(AgreementTypes::RESEARCH_AGREEMENT): {
            Agreements kTemp;
            kTemp.SetAgreementType(AgreementTypes::RESEARCH_AGREEMENT);
            kTemp.SetPlayers(eFromPlayer, eToPlayer);
            const GameCore::Definition::TechnologyCollection& kTechnologies =
                GameCore::Definitions::GetTechnologyDefinitions();
            for (const auto* kTech : kTechnologies) {
                kTemp.SetValueType(Data::TypedVariant(kTech->GetCollectionIndex()));
                if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                    Agreements* pkItem = Create();
                    pkItem->SetPlayers(eFromPlayer, eToPlayer);
                    pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                        kDiploActions.Find(uiSubType)->GetDuration(),
                        static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
                    pkItem->SetAgreementType(static_cast<AgreementTypes>(uiSubType));
                    pkItem->SetValueType(Data::TypedVariant(kTech->GetTypeHash()));
                    kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkItem));
                }
            }
            break;
        }
        case static_cast<uint>(AgreementTypes::JOINT_WAR): {
            Agreements kTemp;
            kTemp.SetAgreementType(AgreementTypes::JOINT_WAR);
            kTemp.SetPlayers(eFromPlayer, eToPlayer);
            const GameCore::Player::List& kAliveMajors =
                GameCore::Player::Manager::GetInstance().GetAliveMajors();
            for (GameCore::Player::Instance* pkPlayer : kAliveMajors) {
                if (pkPlayer->GetID() != eFromPlayer && pkPlayer->GetID() != eToPlayer) {
                    kTemp.SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                    const auto& kWars = GameCore::Definitions::GetWarDefinitions();
                    for (auto* const& kWar : kWars) {
                        kTemp.EditParameters().SetVariant(
                            0xc9f3bfe3u, kWar->GetWarTypeHash());
                        if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                            Agreements* pkItem = Create();
                            pkItem->SetPlayers(eFromPlayer, eToPlayer);
                            pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                                kDiploActions.Find(uiSubType)->GetDuration(),
                                static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
                            pkItem->SetAgreementType(static_cast<AgreementTypes>(uiSubType));
                            pkItem->SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                            pkItem->EditParameters().SetVariant(
                                0xc9f3bfe3u, kWar->GetWarTypeHash());
                            kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkItem));
                        }
                    }
                }
            }
            break;
        }
        case static_cast<uint>(AgreementTypes::THIRD_PARTY_WAR): {
            Agreements kTemp;
            kTemp.SetAgreementType(AgreementTypes::THIRD_PARTY_WAR);
            kTemp.SetPlayers(eFromPlayer, eToPlayer);
            const GameCore::Player::List& kAliveMajors =
                GameCore::Player::Manager::GetInstance().GetAliveMajors();
            for (GameCore::Player::Instance* pkPlayer : kAliveMajors) {
                if (pkPlayer->GetID() != eFromPlayer && pkPlayer->GetID() != eToPlayer) {
                    kTemp.SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                    const auto& kWars = GameCore::Definitions::GetWarDefinitions();
                    for (auto* const& kWar : kWars) {
                        kTemp.EditParameters().SetVariant(
                            0xc9f3bfe3u, kWar->GetWarTypeHash());
                        if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                            Agreements* pkItem = Create();
                            pkItem->SetPlayers(eFromPlayer, eToPlayer);
                            pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                                kDiploActions.Find(uiSubType)->GetDuration(),
                                static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
                            pkItem->SetAgreementType(static_cast<AgreementTypes>(uiSubType));
                            pkItem->SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                            pkItem->EditParameters().SetVariant(
                                0xc9f3bfe3u, kWar->GetWarTypeHash());
                            kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkItem));
                        }
                    }
                }
            }
            break;
        }
        case static_cast<uint>(AgreementTypes::ALLIANCE): {
            Agreements kTemp;
            kTemp.SetAgreementType(AgreementTypes::ALLIANCE);
            kTemp.SetPlayers(eFromPlayer, eToPlayer);
            const GameCore::Definition::AllianceCollection& kAlliances =
                GameCore::Definitions::GetAllianceDefinitions();
            for (auto* const kDiploAction : kAlliances) {
                kTemp.SetValueType(Data::TypedVariant(kDiploAction->GetCollectionIndex()));
                if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                    Agreements* pkItem = Create();
                    pkItem->SetPlayers(eFromPlayer, eToPlayer);
                    pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                        kDiploActions.Find(uiSubType)->GetDuration(),
                        static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
                    pkItem->SetAgreementType(static_cast<AgreementTypes>(uiSubType));
                    pkItem->SetValueType(Data::TypedVariant(kDiploAction->GetTypeHash()));
                    kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkItem));
                }
            }
            break;
        }
        }
        (void)pkForDeal;
    }
}

// Linux XP2 RVA 0x2c6cf40
void Agreements::SetPossibleTableItems(lua_State* L, GameCore::PlayerTypes aiPlayer) {
    Instance::SetPossibleTableItems(L, aiPlayer);
    const GameCore::Definition::DiplomaticAction* rAgreementType =
        GameCore::Definitions::GetDiplomaticActionDefinitions().Find(GetSubType());
    if (rAgreementType)
        lua_pushstring(L, rAgreementType->GetName());
    else
        lua_pushnil(L);
    lua_setfield(L, -2, "SubTypeName");

    lua_pushinteger(L, static_cast<int>(GetValueType()));
    lua_setfield(L, -2, "ForType");

    String::Buffer<512, String::ASCII> szTemp;
    const char* pszName;
    pszName = GetValueTypeID(szTemp.GetBufferWriter(), szTemp.GetBufferSize());
    if (pszName && *pszName)
        lua_pushstring(L, pszName);
    else
        lua_pushnil(L);
    lua_setfield(L, -2, "ForTypeName");

    pszName = GetValueTypeNameID(szTemp.GetBufferWriter(), szTemp.GetBufferSize());
    if (pszName && *pszName)
        lua_pushstring(L, pszName);
    else
        lua_pushnil(L);
    lua_setfield(L, -2, "ForTypeDisplayName");

    Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, GetParameters(), true);
    lua_setfield(L, -2, "Parameters");
}

// Linux XP2 RVA 0x2c6d170
uint Agreements::TranslateValueType(uint uiForSubType, uint eValueType) {
    if (uiForSubType == static_cast<uint>(AgreementTypes::RESEARCH_AGREEMENT))
        return static_cast<uint>(GameCore::Types::GetIndex(static_cast<TechTypes>(eValueType)));
    return eValueType;
}

// Linux XP2 RVA 0x2c6d190
Types Agreements::GetValueCategory() const { return GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT ? Types::TECHNOLOGY : Types::NONE; }

// Linux XP2 RVA 0x2c6d1b0
const char* Agreements::GetSubTypeID(char* pszBuffer, size_t uiBufferSize) const {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        const char* pszName = GameCore::Types::GetName(
            static_cast<GameCore::AI::DiplomaticActions>(GetAgreementType()));
        if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6d1f0
const char* Agreements::GetSubTypeNameID(char* pszBuffer, size_t uiBufferSize) const {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        const char* pszName = GameCore::Types::GetDisplayName(
            static_cast<GameCore::AI::DiplomaticActions>(GetAgreementType()));
        if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6d230
const char* Agreements::GetValueTypeID(char* pszBuffer, size_t uiBufferSize) {
    if (pszBuffer) {
        *pszBuffer = '\0';
        if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
            const auto tech = static_cast<TechTypes>(static_cast<int>(GetValueType()));
            const char* pszName = GameCore::Types::GetName(tech);
            if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
        }
        if (GetAgreementType() == AgreementTypes::ALLIANCE) {
            const auto alliance = static_cast<AllianceTypes>(static_cast<int>(GetValueType()));
            const char* pszName = GameCore::Types::GetName(alliance);
            if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
        }
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6d2d0
const char* Agreements::GetValueTypeNameID(char* pszBuffer, size_t uiBufferSize) {
    if (pszBuffer) {
        *pszBuffer = '\0';
        const char * pszType = nullptr;
        if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
            const auto eTech = static_cast<TechTypes>(static_cast<int>(GetValueType()));
            pszType = GameCore::Types::GetDisplayName(eTech);
        } else if (GetAgreementType() == AgreementTypes::JOINT_WAR) {
            const PlayerTypes ePlayer = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
            if (Player::Manager::GetInstance().IsValid(ePlayer)) {
                const auto & kPlayer = Player::Manager::GetInstance().GetPlayer(ePlayer);
                pszType = kPlayer.GetConfiguration().GetPlayerName();
                if (!pszType) {
                    pszType = GameCore::Types::GetName(kPlayer.GetConfiguration().GetLeaderTypeID());
                }
            }
        } else if (GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR) {
            const PlayerTypes ePlayer = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
            if (Player::Manager::GetInstance().IsValid(ePlayer)) {
                const auto & kPlayer = Player::Manager::GetInstance().GetPlayer(ePlayer);
                pszType = kPlayer.GetConfiguration().GetPlayerName();
                if (!pszType) {
                    pszType = GameCore::Types::GetName(kPlayer.GetConfiguration().GetLeaderTypeID());
                }
            }
        } else if (GetAgreementType() == AgreementTypes::ALLIANCE) {
            const auto eAlliance = static_cast<AllianceTypes>(static_cast<int>(GetValueType()));
            pszType = GameCore::Types::GetDisplayName(eAlliance);
        }
        if (pszType) {
            Platform::strcpy_s(pszBuffer, uiBufferSize, pszType);
        }
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6d3f0
bool Agreements::HasPossibleValues() const {
    if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT ||
        GetAgreementType() == AgreementTypes::JOINT_WAR ||
        GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR ||
        GetAgreementType() == AgreementTypes::ALLIANCE)
        return true;
    return false;
}

} // namespace GameCore::Diplomacy::Deal::Item

// Linux XP2 RVA 0x2c6d440
bool GameCore::Diplomacy::Deal::Item::Agreements::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c6d450
bool GameCore::Diplomacy::Deal::Item::Agreements::HasPossibleAmounts() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6d460
void Agreements::MakeAssociated(GameCore::Diplomacy::Deal::ItemArray& kList) const {
    if (IsBidirectional()) {
        GameCore::Diplomacy::Deal::ItemRef kItem =
            GameCore::Diplomacy::Deal::Manager::CreateDealItem(
                static_cast<GameCore::Diplomacy::Deal::Item::Types>(GetType()));
        if (kItem) {
            kItem->SetPlayers(GetToPlayer(), GetFromPlayer());
            ValidateAssociated(*kItem);
            GameCore::Diplomacy::Deal::ItemRef kNewItem(std::move(kItem));
            kList.push_back(std::move(kNewItem));
        }
    }

    if (GetAgreementType() != AgreementTypes::MAKE_PEACE) return;
    const GameCore::Player::Instance& fromPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(GetFromPlayer());
    for (const GameCore::City::Instance& fromPlayerCity : fromPlayer.GetCities().GetList()) {
        if (!fromPlayerCity.IsOccupied(true) ||
            fromPlayerCity.GetOwnerBeforeOccupation() != GetToPlayer())
            continue;
        Cities* cedeCity = Cities::Create();
        cedeCity->SetPlayers(GetToPlayer(), GetFromPlayer());
        cedeCity->SetCityID(fromPlayerCity.GetID());
        cedeCity->SetSubType(1);
        kList.push_back(GameCore::Diplomacy::Deal::ItemRef(cedeCity));
    }

    const GameCore::Player::Instance& toPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(GetToPlayer());
    for (const GameCore::City::Instance& toPlayerCity : toPlayer.GetCities().GetList()) {
        if (!toPlayerCity.IsOccupied(true) ||
            toPlayerCity.GetOwnerBeforeOccupation() != GetFromPlayer())
            continue;
        Cities* cedeCity = Cities::Create();
        cedeCity->SetPlayers(GetFromPlayer(), GetToPlayer());
        cedeCity->SetCityID(toPlayerCity.GetID());
        cedeCity->SetSubType(1);
        kList.push_back(GameCore::Diplomacy::Deal::ItemRef(cedeCity));
    }
}

// Linux XP2 RVA 0x2c6d840
bool Agreements::IsAssociatedWith(const Instance& other) const {
    if (other.GetType() == GetType() && other.IsBidirectional() &&
        other.GetToPlayer() == GetFromPlayer() && other.GetFromPlayer() == GetToPlayer() &&
        static_cast<const Agreements&>(other).GetAgreementType() == GetAgreementType())
        return true;

    if (GetAgreementType() == AgreementTypes::MAKE_PEACE &&
        other.GetType() == static_cast<uint>(Types::CITIES)) {
        const auto* city = static_cast<const Cities&>(other).GetCity();
#ifdef _MSC_VER
        // The 2024 build allows a deal item whose city no longer exists.
        if (!city) return false;
#endif
        if (city->IsOccupied(true)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c6d900
bool Agreements::ValidateAssociated(Instance& other) const {
    if (other.GetType() == GetType()) {
        auto & reverse = static_cast<Agreements &>(other);
        reverse.SetPlayers(GetToPlayer(), GetFromPlayer());
        reverse.EditParameters().Copy(GetParameters(), nullptr, false);
        reverse.SetAgreementType(GetAgreementType());
        reverse.SetValueType(GetValueType());
        reverse.SetDuration(GetDuration());
        reverse.SetLocked(IsLocked());
        return true;
    }
    if (GetAgreementType() == AgreementTypes::MAKE_PEACE && other.GetType() == static_cast<uint>(Types::CITIES)) {
#ifdef _MSC_VER
        const auto* pkCity = static_cast<const Cities &>(other).GetCity();
        if (pkCity) return pkCity->IsOccupied(true);
#else
        return static_cast<const Cities &>(other).GetCity()->IsOccupied(true);
#endif
    }
    return false;
}

Agreements::~Agreements() { Revoke(); }

} // namespace GameCore::Diplomacy::Deal::Item
