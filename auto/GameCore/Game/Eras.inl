#pragma once
#include "GameCore/Game/Eras.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Context/Instance.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/CommemorationType.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Definition/Era_XP1.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Properties/Types.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/EraParameters.inl"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Initializer.hpp"
#include "GameCore/Optional.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/EraThreshold.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/EraAccess.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/InstanceLiberator.inl"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Context/EditGame.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/TurnManager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "GameCore/Combat/CombatMemberTypes.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "Platform/Memory.hpp"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "Types/Vector.inl"
#include "String/Basic.hpp"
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
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}
}
namespace GameCore::Game {
inline void Eras::ChangePlayerEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCurrentCivic += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}
}
namespace GameCore::Game {
inline void Eras::ChangePlayerEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerUnitPromotionEarned += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}
}
namespace GameCore::Game {
inline int Eras::GetPlayerEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCurrentTech;
}
}
namespace GameCore::Game {
inline int Eras::GetPlayerEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCurrentCivic;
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
