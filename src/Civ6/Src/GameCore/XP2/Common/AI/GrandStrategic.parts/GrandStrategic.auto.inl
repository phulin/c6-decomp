#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
namespace GameCore::AI {
inline bool GrandStrategic::IsProjectFavored(GameCore::ProjectTypes project) const {
    return m_favoredProjects[static_cast<std::int64_t>(project)] > 0;
}
}
namespace GameCore::AI {
inline int GrandStrategic::GetUnitPriorityBoost(GameCore::UnitTypes unit) const {
    return m_unitPriorityBoost[static_cast<std::int64_t>(unit)];
}
}
namespace GameCore::AI {
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::EditSettlementValues() {
    return m_settlementValues;
}
}
namespace GameCore::AI {
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::EditFavoredAgendas() {
    return m_favoredAgendas;
}
}
namespace GameCore::AI {
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::EditFavoredProjects() {
    return m_favoredProjects;
}
}
namespace GameCore::AI {
inline ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetYieldPriorityBoosts() {
    return m_yieldPriorityBoost;
}
}
namespace GameCore::AI {
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::EditFavoredCommemorations() {
    return m_favoredCommemorations;
}
}
namespace GameCore::AI {
inline int GrandStrategic::GetAgendaPreference(GameCore::AgendaTypes agenda) const {
    return m_favoredAgendas[static_cast<std::int64_t>(agenda)];
}
}
inline const GameCore::AI::CityPlanner & GameCore::AI::GrandStrategic::GetCityPlanner() const { return m_cityPlanner.get(); }
inline bool GameCore::AI::GrandStrategic::IsOnIsland() const { return m_isOnIsland.get(); }
inline const ::Types::Vector<::Types::pair<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> >, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::GrandStrategic::GetScriptedUnitCommands() const { return m_scenarioSpecificCommands; }
