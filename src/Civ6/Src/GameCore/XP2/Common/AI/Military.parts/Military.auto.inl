#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
inline bool GameCore::AI::Military::HasAnalyzedForces() const {
    return m_doneOffTurn;
}
namespace GameCore::AI {
inline bool Military::CanConstructUnits() const {
    return m_allowUnitConstruction.get();
}
}
namespace GameCore::AI {
inline bool Military::IsPreparingForWarWith(GameCore::PlayerTypes player) const {
    return m_prepareForWarWith.get()[static_cast<std::uint64_t>(player)];
}
}
namespace GameCore::AI {
inline bool Military::IsOnWarFooting() const {
    return m_onWarFooting.get();
}
}
namespace GameCore::AI {
inline GameCore::TechTypes Military::GetDesiredTech() const {
    return m_mostDesiredTech.get();
}
}
namespace GameCore::AI {
inline const Military::OperationContainer& Military::GetAllOperations() const {
    return m_activeOperations;
}
}
namespace GameCore::AI {
inline int Military::GetRegionalStrengthOf(GameCore::PlayerTypes player) const {
    return m_regionalMilitaryStrength.get()[static_cast<size_t>(player)];
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint Military::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    return m_pseudoYieldPreferences.get()[static_cast<size_t>(yield)];
}
}
inline const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetLevyCosts() const { return m_levyMilitaryCost.get(); }
inline const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetLevyValues() const { return m_levyMilitaryValue.get(); }
namespace GameCore::AI {
inline void Military::AllowUnitConstruction(bool allow) {
    m_allowUnitConstruction = allow;
}
}
namespace GameCore::AI {
inline bool Military::NeedsMoreMilitary() const {
    if (!m_player) return false;
    const int own = m_regionalCombatStrength.get();
    return own + 20 < m_regionalEnemyStrength.get() || own + 60 < m_regionalOtherStrength.get();
}
}
