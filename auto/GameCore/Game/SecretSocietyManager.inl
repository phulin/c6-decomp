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
namespace GameCore::Game {
inline void SecretSocietyManager::LogEvent(SecretSocietyTypes eSociety, ::String::Basic sEvent) {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x92bed9bcu);
    if (!log || !log->IsEnabled() || !GetParent()) return;
    const auto* definition = Definitions::GetSecretSocietyDefinitions().Find(static_cast<uint32>(eSociety));
    const char* name = definition ? definition->GetName() : "None";
    const int gameTurn = GetParent()->GetCurrentGameTurn();
    ::String::Basic text("");
    text.Format("%d, %s, %s", gameTurn, name, sEvent.c_str());
    log->Message(text.c_str());
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::UnsubscribeFromSignals() {
    m_kOnGovernorAppointedHandle.Unsubscribe();
    m_kOnGameEraChangedHandle.Unsubscribe();
    m_kOnFindWonderHandle.Unsubscribe();
    m_kOnImprovementDestroyedByUnitHandle.Unsubscribe();
    m_kOnPlayerGaveInfluenceTokenHandle.Unsubscribe();
    m_kOnUnitTriggerGoodyHutHandle.Unsubscribe();
    m_kOnDiplomaticVisibilityChangedHandle.Unsubscribe();
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::LeaveSociety(GameCore::PlayerTypes ePlayer,
                                        GameCore::SecretSocietyTypes eSociety) {
    if (!Player::Manager::Get().IsMajor(ePlayer)) return;
    GameCore::Game::SecretSociety * pkSociety = EditSociety(eSociety);
    if (!pkSociety || !IsAware(ePlayer, eSociety) || !IsMember(ePlayer, eSociety)) return;
    eastl::remove(pkSociety->m_vMemberPlayers.begin(), pkSociety->m_vMemberPlayers.end(), ePlayer);
    Reporting::Event::Send(0x6de27f3du, static_cast<int>(ePlayer),
        static_cast<int>(eSociety));
    EditParent()->GetSignals().OnPlayerLeftSecretSociety.Dispatch(ePlayer, eSociety);
    String::Basic sEvent;
    sEvent.Format("Player %d Leaves", ePlayer);
    LogEvent(eSociety, sEvent);
}
}
namespace GameCore::Game {
inline const GameCore::Game::Instance * SecretSocietyManager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Game {
inline GameCore::Game::Instance * SecretSocietyManager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Game {
inline bool SecretSocietyManager::IsActive() const {
    return Capabilities::Manager::Get().HasCapability(0x3d643d2eu);
}
}
