#pragma once
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/PromiseData.hpp"
#include "c6elems.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "AutoVariable/Functions.hpp"
#include "FixedPointT.inl"
#include "FixedPointT.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "Localization/String.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
namespace GameCore::Game {
inline void SecretSocietyManager::InitializeLogging() {
    ::String::Basic header("Turn, SecretSociety, Event");
    Context::Globals::GetLogging()->SetLogFileName(
        0x92bed9bcu, L"Game_SecretSocietyManager.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x92bed9bcu, true);
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::OnGovernorAppointed(const Governor::Instance* governor) {
    if (!governor) return;
    for (const auto* society : Definitions::GetSecretSocietyDefinitions()) {
        if (!society || !society->GetGovernorReference()) continue;
        const auto type = static_cast<SecretSocietyTypes>(society->GetCollectionIndex());
        const auto required = static_cast<GovernorTypes>(society->GetGovernorReference()->GetCollectionIndex());
        if (required == governor->GetType()) JoinSociety(governor->GetOwner(), type);
    }
}
}
namespace GameCore::Game {
inline SecretSocietyManager * SecretSocietyManager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.cpp",
        99, 51, 0) SecretSocietyManager();
}
}
namespace GameCore::Game {
inline SecretSocietyManager::~SecretSocietyManager() = default;
}
namespace GameCore::Game {
inline bool SecretSocietyManager::IsAllowedToUse(GameCore::PlayerTypes ePlayer) const {
    if (!IsActive()) return false;
    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        if (!Player::Manager::Get().IsHuman(ePlayer)) return true;
        const auto eAllowance = Capabilities::Manager::Get().GetAllowance(ePlayer, 0x3d643d2eu);
        return eAllowance == AllowanceTypes::Full || eAllowance == AllowanceTypes::View;
    }
    return Game::GetInstance().GetLocalPlayer() == GameCore::PlayerTypes(-1) ||
        Capabilities::Manager::Get().GetAllowance(ePlayer, 0x3d643d2eu) == AllowanceTypes::Full;
}
}
namespace GameCore::Game {
inline bool SecretSocietyManager::IsMember(GameCore::PlayerTypes ePlayer,
                                    GameCore::SecretSocietyTypes eSociety) const {
    if (eSociety == GameCore::SecretSocietyTypes(-1) || !IsAllowedToUse(ePlayer)) return false;
    const GameCore::Game::SecretSociety * const pkSociety = GetSociety(eSociety);
    if (!pkSociety) return false;
    for (GameCore::PlayerTypes eMember : pkSociety->m_vMemberPlayers) {
        if (eMember == ePlayer) return true;
    }
    return false;
}
}
namespace GameCore::Game {
inline GameCore::SecretSocietyTypes SecretSocietyManager::GetSocietyMembership(
    GameCore::PlayerTypes ePlayer) const {
    const auto & vSocieties = m_vSecretSocieties.get();
    GameCore::SecretSocietyTypes eMembership = static_cast<GameCore::SecretSocietyTypes>(-1);
    if (!vSocieties.empty()) {
        for (auto it = vSocieties.begin(), itEnd = vSocieties.end(); it != itEnd; ++it) {
            if (IsMember(ePlayer, it->m_eType)) {
                eMembership = it->m_eType;
                break;
            }
        }
    }
    return eMembership;
}
}
namespace GameCore::Game {
inline bool SecretSocietyManager::IsAware(GameCore::PlayerTypes ePlayer,
                                   GameCore::SecretSocietyTypes eSociety) const {
    if (eSociety == GameCore::SecretSocietyTypes(-1)) return false;
    const GameCore::Game::SecretSociety * pkSociety = GetSociety(eSociety);
    if (!pkSociety) return false;
    const auto & vAwarePlayers = pkSociety->m_vAwarePlayers;
    auto it = vAwarePlayers.begin();
    const auto itEnd = vAwarePlayers.end();
    for (; it != itEnd; ++it) {
        if (*it == ePlayer) return true;
    }
    return false;
}
}
namespace GameCore::Game {
inline bool SecretSocietyManager::IsAwareOfAnySociety(GameCore::PlayerTypes ePlayer) const {
    const auto & vSocieties = m_vSecretSocieties.get();
    if (!vSocieties.empty()) {
        for (auto it = vSocieties.begin(), itEnd = vSocieties.end(); it != itEnd; ++it) {
            if (IsAware(ePlayer, it->m_eType)) return true;
        }
    }
    return false;
}
}
namespace GameCore::Game {
inline GameCore::Game::SecretSociety * SecretSocietyManager::EditSociety(
    GameCore::SecretSocietyTypes eSociety) {
    if (eSociety == GameCore::SecretSocietyTypes(-1) || m_vSecretSocieties.get().empty()) return nullptr;
    auto & vSocieties = m_vSecretSocieties.edit();
    for (GameCore::Game::SecretSociety & kSociety : vSocieties) {
        if (kSociety.m_eType == eSociety) return &kSociety;
    }
    return nullptr;
}
}
namespace GameCore::Game {
inline int SecretSocietyManager::GetNumPlayersInSociety(GameCore::SecretSocietyTypes society) const {
    if (society == GameCore::SecretSocietyTypes(-1)) return 0;
    const GameCore::Game::SecretSociety * pkSociety = GetSociety(society);
    return pkSociety ? pkSociety->m_vMemberPlayers.size() : 0;
}
}
namespace GameCore::Game {
inline const GameCore::Game::SecretSocietyManager & SecretSocietyManager::Get() {
    return *static_cast<const SecretSocietyManager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Game {
inline GameCore::Game::SecretSocietyManager & SecretSocietyManager::Edit() {
    return *static_cast<SecretSocietyManager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}
}
