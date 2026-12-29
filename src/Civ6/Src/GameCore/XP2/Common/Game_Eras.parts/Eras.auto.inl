#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Game/EraThreshold.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.parts/EraAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_TurnManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
namespace GameCore::Game {
inline int Eras::GetThresholdShiftFromGovernment(GameCore::GovernmentTypes) { return 0; }
}
namespace GameCore::Game {
inline int Eras::GetPlayerGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer != -1 && iPlayer < static_cast<int>(m_vCurrentThresholds.get().size()))
        return m_vCurrentThresholds.get()[iPlayer].GetGoldenAgeThreshold();
    return Context::Globals::GetParameters()->GOLDEN_AGE_SCORE_BASE_THRESHOLD();
}
}
namespace GameCore::Game {
inline void Eras::ChangePlayerEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCurrentTech += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}
}
namespace GameCore::Game {
inline void Eras::ChangePlayerEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCurrentCivic += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}
}
namespace GameCore::Game {
inline void Eras::ChangePlayerEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerUnitPromotionEarned += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}
}
namespace GameCore::Game {
inline int Eras::GetPlayerPreviousScore(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vPreviousScores.get().size())) return 0;
    return m_vPreviousScores.get()[iPlayer].GetTotalScore();
}
}
namespace GameCore::Game {
inline void Eras::GetPlayerActiveCommemorations(GameCore::PlayerTypes ePlayer, ActiveCommemorations& vCommemorations) const {
    vCommemorations.clear();
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentChoices.get().size())) return;
    vCommemorations = m_vCurrentChoices.get()[iPlayer].vActiveCommemorations;
}
}
namespace GameCore::Game {
inline int Eras::GetPlayerDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer != -1 && iPlayer < static_cast<int>(m_vCurrentThresholds.get().size()))
        return m_vCurrentThresholds.get()[iPlayer].GetDarkAgeThreshold();
    return Context::Globals::GetParameters()->DARK_AGE_SCORE_BASE_THRESHOLD();
}
}
namespace GameCore::Game {
inline int Eras::GetPlayerPreviousGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer != -1 && iPlayer < static_cast<int>(m_vPreviousThresholds.get().size()))
        return m_vPreviousThresholds.get()[iPlayer].GetGoldenAgeThreshold();
    return Context::Globals::GetParameters()->GOLDEN_AGE_SCORE_BASE_THRESHOLD();
}
}
namespace GameCore::Game {
inline int Eras::GetPlayerPreviousDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer != -1 && iPlayer < static_cast<int>(m_vPreviousThresholds.get().size()))
        return m_vPreviousThresholds.get()[iPlayer].GetDarkAgeThreshold();
    return Context::Globals::GetParameters()->DARK_AGE_SCORE_BASE_THRESHOLD();
}
}
namespace GameCore::Game {
inline void Eras::GetPlayerComplimentChoices(PlayerTypes player, eastl::vector<int>& choices) const {
    choices.clear();
    const int index = static_cast<int>(player);
    if (index == -1 || index >= static_cast<int>(m_vCurrentChoices.get().size())) return;
    choices = m_vCurrentChoices.get()[index].vComplimentOptions;
}
}
namespace GameCore::Game {
inline const GameCore::Game::Instance * Eras::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Game {
inline GameCore::Game::Instance * Eras::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Game {
inline int Eras::GetPlayerEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCorpsKilled;
}
}
namespace GameCore::Game {
inline int Eras::GetPlayerEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerArmyKilled;
}
}
namespace GameCore::Game {
inline int Eras::GetPlayerEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerNonBarbarianUnitSeaKilled;
}
}
namespace GameCore::Game {
inline int Eras::GetPlayerEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerNonBarbarianUnitKilledByGDR;
}
}
namespace GameCore::Game {
inline int Eras::GetPlayerEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerUnitPromotionEarned;
}
}
