#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
namespace GameCore::Game {
inline void DiplomaticRelations::SetAlliesShareVisFlag(bool flag) {
    m_alliesShareVis = flag;
}
}
namespace GameCore::Game {
inline bool DiplomaticRelations::GetAlliesShareVisFlag() const {
    return m_alliesShareVis.get();
}
}
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
inline void GameCore::Game::DiplomaticRelations::Reset() {
}
namespace GameCore::Game {
inline void DiplomaticRelations::SetAllianceModifierAmount(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                                     GameCore::AllianceTypes alliance, int amount) {
    auto & relationship = GetSymmetricDeal(a, b, m_AmountOfAlliance.edit());
    relationship.Value = alliance;
    relationship.GameTurn = amount;
}
}
namespace GameCore::Game {
inline int DiplomaticRelations::GetAllianceModifierAmount(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? 0 : GetSymmetricDealGameTurn(a, b, m_AmountOfAlliance.get());
}
}
namespace GameCore::Game {
inline GameCore::AllianceTypes DiplomaticRelations::GetAllianceModifierType(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? static_cast<GameCore::AllianceTypes>(-1) : GetSymmetricDealValue(a, b, m_AmountOfAlliance.get());
}
}
namespace GameCore::Game {
inline int DiplomaticRelations::GetSharesSuzerainTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_SharesSuzerain.get());
}
}
namespace GameCore::Game {
inline int DiplomaticRelations::GetLastTensionIncreaseTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_TensionScore.get());
}
}
