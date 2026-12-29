#pragma once

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"

namespace GameCore::AI::Lists {

template<class T>
Handler<T>::Handler() {}

// Linux XP2 RVA 0x20f7eb0
// Linux XP2 RVA 0x20f8080
// Linux XP2 RVA 0x20f8250
// Linux XP2 RVA 0x20f85b0
// Linux XP2 RVA 0x20f8790
// Linux XP2 RVA 0x20f8950
// Linux XP2 RVA 0x20f8b20
// Linux XP2 RVA 0x20f8d00
// Linux XP2 RVA 0x20f8ed0
// Linux XP2 RVA 0x20f90a0
// Linux XP2 RVA 0x20f9280
// Linux XP2 RVA 0x20f9450
// Linux XP2 RVA 0x20f9620
// Linux XP2 RVA 0x20f9800
template<class T>
template<class Count, class Index, class InitializeList, class Modify>
void Handler<T>::Initialize(const char* table, const char* column, const char* system, const T&& initial,
                            Count&& count, Index&& index, InitializeList&& initializeList, Modify&& modify,
                            LISTFUNC retrieve) {
    m_leaderQuery = Factory::MakeLeaderQuery(table, column, system);
    m_civilizationQuery = Factory::MakeCivilizationQuery(table, column, system);
    m_agendaQuery = Factory::MakeAgendaQuery(table, column, system);
    m_listQuery = Factory::MakeListQuery(table, column, system);
    m_defaultValue = initial;
    m_countFcn = count;
    m_indexFcn = index;
    m_listInitializationFcn = initializeList;
    m_modValueFcn = modify;
    m_listRetrievalFcn = retrieve;
}

} // namespace GameCore::AI::Lists
