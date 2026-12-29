#pragma once
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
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
