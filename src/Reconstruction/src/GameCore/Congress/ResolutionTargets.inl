#pragma once
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include <algorithm>
namespace GameCore::Congress {

template<class T>
inline void Resolution::GetResolutionTargets(PlayerTypes player, PossibleResolutionVector<T>& output) const {
    if (m_target && static_cast<uint>(player) <= 63) output = m_target->GetPossibleResolutionTargetsFor(player, T{});
}
template<>
inline void Resolution::GetResolutionTargets<String::Basic>(PlayerTypes player, PossibleResolutionVector<String::Basic>& output) const {
    if (m_target && static_cast<uint>(player) <= 63) m_target->GetPossibleResolutionTargetStrings(player, output);
}

template<class T>
inline void Resolution::SubmitTargetAndOption(PlayerTypes player, const T& target, int option) {
    if (static_cast<uint>(player) <= 63) iSelectedOption[static_cast<int>(player)] = option;
    if (m_target) m_target->SubmitTarget(player, target);
}

template<class T>
inline void Manager::GetPossibleResolutionTargets(PlayerTypes player, ResolutionTypes type, ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    type = ::GameCore::Types::GetIndex(type);
    const Resolution* it = std::find_if(m_Resolutions.get().begin(), m_Resolutions.get().end(), [type](const Resolution& entry) { return entry.GetResolutionType() == type; });
    if (it != m_Resolutions.get().end() && it) it->GetResolutionTargets(player, output);
}

template<class T>
bool Manager::SubmitResolutionDecision(PlayerTypes player, ResolutionTypes type, const T& choice, int option) {
    type = ::GameCore::Types::GetIndex(type);
    Resolution* it = std::find_if(m_Resolutions.edit().begin(), m_Resolutions.edit().end(), [type](const Resolution& entry) { return entry.GetResolutionType() == type; });
    if (it != m_Resolutions.edit().end() && it && choice >= T{}) {
        it->SubmitTargetAndOption(player, choice, option);
        it->LogOptionsChosen(player, option, static_cast<int>(choice));
        return true;
    }
    return false;
}

template<class T>
bool Manager::SubmitResolutionDecisionFromUi(PlayerTypes player, ResolutionTypes type, const T& choice, int option) {
    type = ::GameCore::Types::GetIndex(type);
    Resolution* it = std::find_if(m_Resolutions.edit().begin(), m_Resolutions.edit().end(), [type](const Resolution& entry) { return entry.GetResolutionType() == type; });
if (it == m_Resolutions.edit().end() || !it) return false;
    if (choice >= T{}) { ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>> pt;
    it->GetResolutionTargets(player, pt);
    if (choice < static_cast<T>(pt.size())) { const T a = pt[static_cast<int>(choice)];
    it->SubmitTargetAndOption(player, a, option);
    it->LogOptionsChosen(player, option, static_cast<int>(a));
    return true; } } return false;
}

} // namespace GameCore::Congress
