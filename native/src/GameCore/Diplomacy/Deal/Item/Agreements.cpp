#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Platform/Functions.hpp"
#include "Platform/Memory.hpp"
#include "RecycledIDContainer.inl"
#include "Serialization/Enum.inl"
#include "String/Buffer.hpp"
#include "String/Buffer.inl"
#include "GameCore/Diplomacy/Deal/Item/Cities.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticActionReference.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "lua_State.hpp"

namespace Platform {
int strcpy_s(char*, std::size_t, const char*);
}

namespace Data {
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);
}

namespace GameCore::Diplomacy::Deal::Item {
bool IsActionTypeAlliance(ActionTypes);
}

// Linux XP2 RVA 0x2c6d440
bool GameCore::Diplomacy::Deal::Item::Agreements::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c6d450
bool GameCore::Diplomacy::Deal::Item::Agreements::HasPossibleAmounts() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6b260
// Linux XP2 RVA 0x2c6b0c0
Agreements::~Agreements() { Revoke(); }

// Linux XP2 RVA 0x2c6d3f0
bool Agreements::HasPossibleValues() const {
    return GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT ||
           GetAgreementType() == AgreementTypes::JOINT_WAR ||
           GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR ||
           GetAgreementType() == AgreementTypes::ALLIANCE;
}

// Linux XP2 RVA 0x2c6b100
void Agreements::Revoke() {
    if (!Game::GetInstance().IsInitialized() || m_iEnactTurn < 0) return;
    m_iEnactTurn = -1;
    auto& from = Context::Globals::GetPlayer(GetFromPlayer());
    auto& to = Context::Globals::GetPlayer(GetToPlayer());
    const auto type = GetAgreementType();
    if (type == AgreementTypes::RESEARCH_AGREEMENT) {
        to.EditDiplomacy().SetResearchAgreementTech(from.GetID(), TechTypes::NO_TECH);
        return;
    }
    if (type == AgreementTypes::JOINT_WAR) {
        const auto target = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
        to.EditDiplomacy().SetFightingJointWar(target, PlayerTypes::NO_PLAYER);
        return;
    }
    if (type == AgreementTypes::DEFENSIVE_PACT) {
        to.EditDiplomacy().SetHasDefensivePact(from.GetID(), false);
        return;
    }
    if (type == AgreementTypes::THIRD_PARTY_WAR) {
        const auto target = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
        from.EditDiplomacy().SetFightingJointWar(target, PlayerTypes::NO_PLAYER);
        to.EditDiplomacy().SetFightingJointWar(target, PlayerTypes::NO_PLAYER);
        return;
    }
    if (type == AgreementTypes::OPEN_BORDERS)
        to.EditDiplomacy().SetHasOpenBordersFrom(from.GetID(), false);
}

// Linux XP2 RVA 0x2c6bcc0
bool Agreements::IsEquivalent(const Instance& other) const {
    bool equivalent = true;
    if (!Instance::IsEquivalent(other) &&
        (!IsBidirectional() || GetType() != other.GetType() || GetSubType() != other.GetSubType()))
        equivalent = false;
    return equivalent;
}

// Linux XP2 RVA 0x2c6bd30
bool Agreements::IsMutuallyExclusiveWith(const Instance& other) const {
    return IsBidirectional() && IsEquivalent(other) &&
           other.GetSubType() != static_cast<uint>(AgreementTypes::MAKE_PEACE);
}

// Linux XP2 RVA 0x2c6d840
bool Agreements::IsAssociatedWith(const Instance& other) const {
    if (other.GetType() == GetType() && other.IsBidirectional() &&
        other.GetToPlayer() == GetFromPlayer() && other.GetFromPlayer() == GetToPlayer() &&
        static_cast<const Agreements&>(other).GetAgreementType() == GetAgreementType())
        return true;

    if (GetAgreementType() == AgreementTypes::MAKE_PEACE &&
        other.GetType() == static_cast<uint>(Types::CITIES)) {
        if (static_cast<const Cities&>(other).GetCity()->IsOccupied(true)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c6d900
bool Agreements::ValidateAssociated(Instance& other) const {
    if (other.GetType() != GetType())
        return GetAgreementType() == AgreementTypes::MAKE_PEACE &&
               other.GetType() == static_cast<uint>(Types::CITIES) &&
               static_cast<const Cities&>(other).GetCity()->IsOccupied(true);

    auto& reverse = static_cast<Agreements&>(other);
    reverse.SetPlayers(GetToPlayer(), GetFromPlayer());
    reverse.EditParameters().Copy(GetParameters(), nullptr, false);
    reverse.SetAgreementType(GetAgreementType());
    reverse.SetValueType(GetValueType());
    reverse.SetDuration(GetDuration());
    reverse.SetLocked(IsLocked());
    return true;
}

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal::Item {

const int CurrentVersion = 2;
const int CurrentParameterVersion = 1;

// Linux XP2 RVA 0x2c6b280
void Agreements::DoTurn(uint dealId) {
    if (IsStillValid()) {
        if (!IsExpired()) return;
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
    }
    Revoke();
    (void)dealId;
}

// Linux XP2 RVA 0x2c6b380
void Agreements::Enact(uint dealId) {
    GameCore::Player::Instance& kFromPlayer =
        Context::Globals::GetPlayer(GetFromPlayer());
    GameCore::Player::Instance& kToPlayer =
        Context::Globals::GetPlayer(GetToPlayer());

    switch (GetAgreementType()) {
    case AgreementTypes::DEFENSIVE_PACT:
        kToPlayer.EditDiplomacy().SetHasDefensivePact(kFromPlayer.GetID(), true);
        break;
    case AgreementTypes::MAKE_PEACE:
        if (kFromPlayer.GetDiplomacy().IsAtWarWith(kToPlayer.GetID()))
            kFromPlayer.EditDiplomacy().MakePeaceWith(kToPlayer.GetID(), false);
        break;
    case AgreementTypes::ALLIANCE: {
        GameCore::Player::Diplomacy& kDiplomacy = kToPlayer.EditDiplomacy();
        const GameCore::PlayerTypes eFromPlayer = kFromPlayer.GetID();
        const GameCore::AllianceTypes iIndex = static_cast<GameCore::AllianceTypes>(
            GameCore::Types::GetIndex(static_cast<GameCore::AllianceTypes>(
                static_cast<int>(GetValueType()))));
        kDiplomacy.SetHasAllied(eFromPlayer, iIndex);
        break;
    }
    case AgreementTypes::JOINT_WAR: {
        const GameCore::PlayerTypes eTargetPlayer =
            static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
        kFromPlayer.EditDiplomacy().SetFightingJointWar(eTargetPlayer, kToPlayer.GetID());
        kToPlayer.EditDiplomacy().SetFightingJointWar(eTargetPlayer, kFromPlayer.GetID());
        GameCore::WarTypes JointWarType;
        if (GetParameters().FindVariant(0xc9f3bfe3u))
            JointWarType = static_cast<GameCore::WarTypes>(static_cast<uint>(
                GetParameters().GetVariant(0xc9f3bfe3u)));
        else
            JointWarType = static_cast<GameCore::WarTypes>(0x1d3fe969u);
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
        GameCore::WarTypes ThirdPartyWarType;
        if (GetParameters().FindVariant(0xc9f3bfe3u))
            ThirdPartyWarType = static_cast<GameCore::WarTypes>(static_cast<uint>(
                GetParameters().GetVariant(0xc9f3bfe3u)));
        else
            ThirdPartyWarType = static_cast<GameCore::WarTypes>(0x4396d725u);
        GameCore::Diplomacy::Manager::SendAction(
            GameCore::Diplomacy::Action::SetWarState::Create(
                kFromPlayer.GetID(), eWarTargetPlayer, ThirdPartyWarType, true));
        break;
    }
    case AgreementTypes::OPEN_BORDERS:
        kToPlayer.EditDiplomacy().SetHasOpenBordersFrom(kFromPlayer.GetID(), true);
        break;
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

// Linux XP2 RVA 0x2c6b7c0
GameCore::Diplomacy::Deal::ValidationResult Agreements::IsValid(
    const GameCore::Diplomacy::Deal::Instance* pkDeal,
    GameCore::Diplomacy::Deal::ResultsType* pkResults) const {
    GameCore::Diplomacy::Deal::ValidationResult eResult = Instance::IsValid(pkDeal, pkResults);
    if (eResult == GameCore::Diplomacy::Deal::ValidationResult::VALID) {
        if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
            const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(
                GameCore::Types::GetIndex(static_cast<GameCore::TechTypes>(
                    static_cast<int>(GetValueType()))));
            if (eTech == GameCore::TechTypes::NO_TECH)
                eResult = GameCore::Diplomacy::Deal::ValidationResult::MISSING_DEPENDENCY;
        } else if (GameCore::Diplomacy::Deal::Item::IsActionTypeAlliance(GetAgreementType())) {
            GameCore::AllianceTypes iIndex = static_cast<GameCore::AllianceTypes>(
                GameCore::Types::GetIndex(static_cast<GameCore::AllianceTypes>(
                    static_cast<int>(GetValueType()))));
            if (iIndex == GameCore::AllianceTypes::NO_ALLIANCE) {
                eResult = GameCore::Diplomacy::Deal::ValidationResult::MISSING_DEPENDENCY;
            } else {
                GameCore::Player::Instance& kFromPlayer =
                    Context::Globals::GetPlayer(GetFromPlayer());
                GameCore::Player::Instance& kToPlayer =
                    Context::Globals::GetPlayer(GetToPlayer());
                if (kFromPlayer.GetDiplomacy().GetPlayerWithAllianceType(iIndex) !=
                        GameCore::PlayerTypes::NO_PLAYER) {
                    eResult = GameCore::Diplomacy::Deal::ValidationResult::INVALID;
                } else if (kToPlayer.GetDiplomacy().GetPlayerWithAllianceType(iIndex) !=
                           GameCore::PlayerTypes::NO_PLAYER) {
                    eResult = GameCore::Diplomacy::Deal::ValidationResult::INVALID;
                } else {
                    eResult = kFromPlayer.GetDiplomacy().HasDeclaredFriendship(GetToPlayer())
                        ? eResult : GameCore::Diplomacy::Deal::ValidationResult::INVALID;
                }
            }
        } else if (GetAgreementType() == AgreementTypes::JOINT_WAR) {
            const GameCore::PlayerTypes eWarWithPlayer =
                static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
            const GameCore::Game::DiplomaticRelations& gameDiplomacy =
                GameCore::Game::DiplomaticRelations::Get();
            if (!GameCore::Player::Manager::GetInstance().IsValid(eWarWithPlayer) ||
                !GameCore::Player::Manager::GetInstance().IsAlive(eWarWithPlayer) ||
                !GameCore::Player::Manager::GetInstance().IsMajor(eWarWithPlayer)) {
                eResult = GameCore::Diplomacy::Deal::ValidationResult::MISSING_DEPENDENCY;
            } else if (gameDiplomacy.IsAtWar(GetFromPlayer(), eWarWithPlayer) ||
                       gameDiplomacy.IsAtWar(GetToPlayer(), eWarWithPlayer)) {
                eResult = GameCore::Diplomacy::Deal::ValidationResult::INVALID;
            } else {
                const GameCore::Player::Instance& kFromPlayer =
                    GameCore::Player::Manager::GetInstance().GetPlayer(GetFromPlayer());
                eResult = kFromPlayer.GetDiplomacy().IsDealItemValid(*this)
                    ? eResult : GameCore::Diplomacy::Deal::ValidationResult::INVALID;
            }
        } else if (GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR) {
            const GameCore::PlayerTypes eWarWithPlayer =
                static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
            const GameCore::Game::DiplomaticRelations& gameDiplomacy =
                GameCore::Game::DiplomaticRelations::Get();
            if (!GameCore::Player::Manager::GetInstance().IsValid(eWarWithPlayer) ||
                !GameCore::Player::Manager::GetInstance().IsAlive(eWarWithPlayer) ||
                !GameCore::Player::Manager::GetInstance().IsMajor(eWarWithPlayer)) {
                eResult = GameCore::Diplomacy::Deal::ValidationResult::MISSING_DEPENDENCY;
            } else if (gameDiplomacy.IsAtWar(GetFromPlayer(), eWarWithPlayer) ||
                       !gameDiplomacy.IsAtWar(GetToPlayer(), eWarWithPlayer)) {
                eResult = GameCore::Diplomacy::Deal::ValidationResult::INVALID;
            } else {
                const GameCore::Player::Instance& kFromPlayer =
                    GameCore::Player::Manager::GetInstance().GetPlayer(GetFromPlayer());
                const GameCore::Player::Instance& kToPlayer =
                    GameCore::Player::Manager::GetInstance().GetPlayer(GetToPlayer());
                eResult = kFromPlayer.GetDiplomacy().IsDealItemValid(*this)
                    ? eResult : GameCore::Diplomacy::Deal::ValidationResult::INVALID;
                (void)kToPlayer;
            }
        }
    }
    return eResult;
}

// Linux XP2 RVA 0x2c6bad0
bool Agreements::IsStillValid() const {
    bool bStillValid = true;
    if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
        GameCore::Player::Instance& kFromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
        GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(
            GameCore::Types::GetIndex(static_cast<GameCore::TechTypes>(
                static_cast<int>(GetValueType()))));
        if (kFromPlayer.GetTechs().HasBoostBeenTriggered(eTech)) {
            bStillValid = false;
        } else if (kFromPlayer.GetTechs().HasTech(eTech)) {
            bStillValid = false;
        } else {
            GameCore::Player::Instance& kToPlayer = Context::Globals::GetPlayer(GetToPlayer());
            if (kToPlayer.GetTechs().HasBoostBeenTriggered(eTech)) {
                bStillValid = false;
            } else {
                bStillValid = true;
                if (kToPlayer.GetTechs().HasTech(eTech)) bStillValid = false;
            }
        }
    }
    if (GetAgreementType() == AgreementTypes::JOINT_WAR) {
        const GameCore::PlayerTypes eWarWithPlayer =
            static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
        GameCore::Player::Instance& kFromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
        if (kFromPlayer.GetDiplomacy().IsAtWarWith(eWarWithPlayer)) {
            GameCore::Player::Instance& kToPlayer = Context::Globals::GetPlayer(GetToPlayer());
            bStillValid = kToPlayer.GetDiplomacy().IsAtWarWith(eWarWithPlayer);
        } else {
            bStillValid = false;
        }
    }
    if (GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR) {
        const GameCore::PlayerTypes eWarWithPlayer =
            static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
        GameCore::Player::Instance& kFromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
        if (kFromPlayer.GetDiplomacy().IsAtWarWith(eWarWithPlayer)) {
            GameCore::Player::Instance& kToPlayer = Context::Globals::GetPlayer(GetToPlayer());
            bStillValid = kToPlayer.GetDiplomacy().IsAtWarWith(eWarWithPlayer);
        } else {
            bStillValid = false;
        }
    }
    return bStillValid;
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

// Linux XP2 RVA 0x2c6be80
void Agreements::WriteParameters(Serialization::OStream& kSaveTo) {
    Data::TypedVariantMap kTemp(m_kParameters);
    if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
        const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(
            static_cast<int>(GetValueType()));
        kTemp.SetVariant(0x234988cfu, static_cast<int>(GameCore::Types::GetHash(eTech)));
    }
    kSaveTo << CurrentParameterVersion;
    Data::operator<<(kSaveTo, kTemp);
}

// Linux XP2 RVA 0x2c6bf60
Agreements* Agreements::Create() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.cpp",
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
            if (rItem->GetOtherPlayer(eFromPlayer) != eToPlayer) continue;
            Agreements* pkAgreement = static_cast<Agreements*>(rItem.get());
            if (pkAgreement->GetAgreementType() == eAgreementType) return pkAgreement;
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
    if (!GameCore::Player::Manager::GetInstance().IsAlive(eFromPlayer) ||
        !GameCore::Player::Manager::GetInstance().IsAlive(eToPlayer)) return;

    const GameCore::Player::Instance& kFromPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(eFromPlayer);
    const GameCore::Player::Instance& kToPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(eToPlayer);

    if (uiSubType == static_cast<uint>(AgreementTypes::ALLIANCE)) {
        Agreements kTemp;
        kTemp.SetAgreementType(AgreementTypes::ALLIANCE);
        kTemp.SetPlayers(eFromPlayer, eToPlayer);
        const GameCore::Definition::AllianceCollection& kAlliances =
            GameCore::Definitions::GetAllianceDefinitions();
        for (auto* const kDiploAction : kAlliances) {
            Data::TypedVariant kValue(kDiploAction->GetCollectionIndex());
            kTemp.SetValueType(kValue);
            if (!kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) continue;

            Agreements* pkItem = Create();
            pkItem->SetPlayers(eFromPlayer, eToPlayer);
            pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                kDiploActions.Find(uiSubType)->GetDuration(),
                static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
            pkItem->SetAgreementType(AgreementTypes::ALLIANCE);
            pkItem->SetValueType(Data::TypedVariant(kDiploAction->GetTypeHash()));
            GameCore::Diplomacy::Deal::ItemRef kNewItem(pkItem);
            kItems.push_back(std::move(kNewItem));
        }
        (void)pkForDeal;
        return;
    }

    if (uiSubType == static_cast<uint>(AgreementTypes::JOINT_WAR)) {
        Agreements kTemp;
        kTemp.SetAgreementType(AgreementTypes::JOINT_WAR);
        kTemp.SetPlayers(eFromPlayer, eToPlayer);
        const GameCore::Player::List& kAliveMajors =
            GameCore::Player::Manager::GetInstance().GetAliveMajors();
        const GameCore::Definition::WarCollection& kWars = GameCore::Definitions::GetWarDefinitions();
        for (GameCore::Player::Instance* pkPlayer : kAliveMajors) {
            if (pkPlayer->GetID() == eFromPlayer || pkPlayer->GetID() == eToPlayer) continue;
            kTemp.SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
            for (auto* const& kWar : kWars) {
                kTemp.EditParameters().SetVariant(
                    0xc9f3bfe3u, static_cast<int>(kWar->GetWarTypeHash()));
                if (!kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) continue;

                Agreements* pkItem = Create();
                pkItem->SetPlayers(eFromPlayer, eToPlayer);
                pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                    kDiploActions.Find(uiSubType)->GetDuration(),
                    static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
                pkItem->SetAgreementType(AgreementTypes::JOINT_WAR);
                pkItem->SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                pkItem->EditParameters().SetVariant(
                    0xc9f3bfe3u, static_cast<int>(kWar->GetWarTypeHash()));
                GameCore::Diplomacy::Deal::ItemRef kNewItem(pkItem);
                kItems.push_back(std::move(kNewItem));
            }
        }
        (void)pkForDeal;
        return;
    }

    if (uiSubType == static_cast<uint>(AgreementTypes::RESEARCH_AGREEMENT)) {
        Agreements kTemp;
        kTemp.SetAgreementType(AgreementTypes::RESEARCH_AGREEMENT);
        kTemp.SetPlayers(eFromPlayer, eToPlayer);
        const GameCore::Definition::TechnologyCollection& kTechnologies =
            GameCore::Definitions::GetTechnologyDefinitions();
        for (const auto* kTech : kTechnologies) {
            Data::TypedVariant kValue(kTech->GetCollectionIndex());
            kTemp.SetValueType(kValue);
            if (!kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) continue;

            Agreements* pkItem = Create();
            pkItem->SetPlayers(eFromPlayer, eToPlayer);
            pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                kDiploActions.Find(uiSubType)->GetDuration(),
                static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
            pkItem->SetAgreementType(AgreementTypes::RESEARCH_AGREEMENT);
            pkItem->SetValueType(Data::TypedVariant(kTech->GetTypeHash()));
            GameCore::Diplomacy::Deal::ItemRef kNewItem(pkItem);
            kItems.push_back(std::move(kNewItem));
        }
        (void)pkForDeal;
        return;
    }

    if (uiSubType == static_cast<uint>(AgreementTypes::THIRD_PARTY_WAR)) {
        Agreements kTemp;
        kTemp.SetAgreementType(AgreementTypes::THIRD_PARTY_WAR);
        kTemp.SetPlayers(eFromPlayer, eToPlayer);
        const GameCore::Player::List& kAliveMajors =
            GameCore::Player::Manager::GetInstance().GetAliveMajors();
        const GameCore::Definition::WarCollection& kWars = GameCore::Definitions::GetWarDefinitions();
        for (GameCore::Player::Instance* pkPlayer : kAliveMajors) {
            if (pkPlayer->GetID() == eFromPlayer || pkPlayer->GetID() == eToPlayer) continue;
            kTemp.SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
            for (auto* const& kWar : kWars) {
                kTemp.EditParameters().SetVariant(
                    0xc9f3bfe3u, static_cast<int>(kWar->GetWarTypeHash()));
                if (!kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) continue;

                Agreements* pkItem = Create();
                pkItem->SetPlayers(eFromPlayer, eToPlayer);
                pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                    kDiploActions.Find(uiSubType)->GetDuration(),
                    static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
                pkItem->SetAgreementType(AgreementTypes::THIRD_PARTY_WAR);
                pkItem->SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                pkItem->EditParameters().SetVariant(
                    0xc9f3bfe3u, static_cast<int>(kWar->GetWarTypeHash()));
                GameCore::Diplomacy::Deal::ItemRef kNewItem(pkItem);
                kItems.push_back(std::move(kNewItem));
            }
        }
        (void)pkForDeal;
        return;
    }

    if (uiSubType != 0) return;
    for (auto itr = kDiploActions.begin(); itr != kDiploActions.end(); ++itr) {
        GameCore::Definition::DiplomaticActionReference kAction = *itr;
        if (!kAction->IsAgreement()) continue;
        AgreementTypes eType = static_cast<AgreementTypes>(kAction->GetTypeHash());
        if (GameCore::Diplomacy::Deal::Manager::FindDealItemByType(
                eFromPlayer, eToPlayer, GameCore::Diplomacy::Deal::Item::Types::AGREEMENTS,
                static_cast<uint>(eType)))
            continue;
        if (!kFromPlayer.GetDiplomacy().IsDiplomaticActionValid(
                static_cast<GameCore::AI::DiplomaticActions>(kAction->GetCollectionIndex()),
                eToPlayer, kFromPlayer.IsHuman(), false, false, nullptr, true))
            continue;

        bool bAdd = true;
        if (eType == AgreementTypes::ALLIANCE) {
            bAdd = false;
        } else if (eType == AgreementTypes::RESEARCH_AGREEMENT) {
            Agreements kTemp;
            kTemp.SetAgreementType(eType);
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
        } else if (eType == AgreementTypes::JOINT_WAR) {
            Agreements kTemp;
            kTemp.SetAgreementType(AgreementTypes::JOINT_WAR);
            kTemp.SetPlayers(eFromPlayer, eToPlayer);
            bAdd = false;
            const GameCore::Player::List& kAliveMajors =
                GameCore::Player::Manager::GetInstance().GetAliveMajors();
            for (GameCore::Player::Instance* pkPlayer : kAliveMajors) {
                if (pkPlayer->GetID() == eFromPlayer || pkPlayer->GetID() == eToPlayer) continue;
                kTemp.SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                    bAdd = true;
                    break;
                }
            }
        } else if (eType == AgreementTypes::THIRD_PARTY_WAR) {
            Agreements kTemp;
            kTemp.SetAgreementType(AgreementTypes::THIRD_PARTY_WAR);
            kTemp.SetPlayers(eFromPlayer, eToPlayer);
            bAdd = false;
            const GameCore::Player::List& kAliveMajors =
                GameCore::Player::Manager::GetInstance().GetAliveMajors();
            for (GameCore::Player::Instance* pkPlayer : kAliveMajors) {
                if (pkPlayer->GetID() == eFromPlayer || pkPlayer->GetID() == eToPlayer) continue;
                kTemp.SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                    bAdd = true;
                    break;
                }
            }
        }
        if (bAdd) {
            Agreements* pkItem = Create();
            pkItem->SetPlayers(eFromPlayer, eToPlayer);
            pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                kAction->GetDuration(), static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
            pkItem->SetAgreementType(eType);
            GameCore::Diplomacy::Deal::ItemRef kNewItem(pkItem);
            kItems.push_back(std::move(kNewItem));
        }
    }
    (void)pkForDeal;
}


// Linux XP2 RVA 0x2c6d1f0
const char* Agreements::GetSubTypeNameID(char* pszBuffer, size_t uiBufferSize) const {
    if (!pszBuffer) return pszBuffer;
    *pszBuffer = '\0';
    const char* pszName = GameCore::Types::GetDisplayName(
        static_cast<GameCore::AI::DiplomaticActions>(GetAgreementType()));
    if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
    return pszBuffer;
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
        GameCore::Diplomacy::Deal::ItemRef kItem(GameCore::Diplomacy::Deal::Item::Cities::Create());
        GameCore::Diplomacy::Deal::Item::Cities* cedeCity =
            static_cast<GameCore::Diplomacy::Deal::Item::Cities*>(kItem.get());
        cedeCity->SetPlayers(GetToPlayer(), GetFromPlayer());
        cedeCity->SetCityID(fromPlayerCity.GetID());
        cedeCity->SetSubType(1);
        kList.push_back(std::move(kItem));
    }

    const GameCore::Player::Instance& toPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(GetToPlayer());
    for (const GameCore::City::Instance& toPlayerCity : toPlayer.GetCities().GetList()) {
        if (!toPlayerCity.IsOccupied(true) ||
            toPlayerCity.GetOwnerBeforeOccupation() != GetFromPlayer())
            continue;
        GameCore::Diplomacy::Deal::ItemRef kItem(GameCore::Diplomacy::Deal::Item::Cities::Create());
        GameCore::Diplomacy::Deal::Item::Cities* cedeCity =
            static_cast<GameCore::Diplomacy::Deal::Item::Cities*>(kItem.get());
        cedeCity->SetPlayers(GetFromPlayer(), GetToPlayer());
        cedeCity->SetCityID(toPlayerCity.GetID());
        cedeCity->SetSubType(1);
        kList.push_back(std::move(kItem));
    }
}

} // namespace GameCore::Diplomacy::Deal::Item
