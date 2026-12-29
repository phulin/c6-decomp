#pragma once

#include <functional>
#include <memory>
#include <type_traits>

namespace Database { class IDatabaseQuery1; }

namespace GameCore::AI::Lists {

class Factory {
public:
    // XP2 declaration 0x21c2b80
    static std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > MakeLeaderQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    // XP2 declaration 0x21c2c30
    static std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > MakeCivilizationQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    // XP2 declaration 0x21c2ce0
    static std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > MakeAgendaQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    // XP2 declaration 0x21c2d90
    static std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > MakeListQuery(const char * itemTable, const char * itemColumn, const char * systemName);
};

} // namespace GameCore::AI::Lists

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::Lists {

template<class T>
class Handler {
    using LIST = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> >;
    using LISTFUNC = std::function<::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_leaderQuery;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_civilizationQuery;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_agendaQuery;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_listQuery;
    std::function<int ()> m_countFcn;
    std::function<int (int)> m_indexFcn;
    std::function<void (::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> > &)> m_listInitializationFcn;
    std::function<T (::Database::IDatabaseQuery1 *)> m_primaryValueFcn;
    std::function<void (::Database::IDatabaseQuery1 *, T &, bool)> m_modValueFcn;
    std::function<::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)> m_listRetrievalFcn;
    T m_defaultValue;
public:
    // XP2 declaration 0x2100d40
    // XP2 declaration 0x2100d90
    // XP2 declaration 0x2100de0
    // XP2 declaration 0x2100f10
    // XP2 declaration 0x2101040
    // XP2 declaration 0x2101090
    // XP2 declaration 0x21011c0
    // XP2 declaration 0x2101220
    Handler();
    // XP2 declaration 0x2103d10
    // XP2 declaration 0x2103d60
    // XP2 declaration 0x2103db0
    // XP2 declaration 0x2103e00
    // XP2 declaration 0x2103e50
    // XP2 declaration 0x2103ea0
    void Uninitialize();
    // XP2 declaration 0x1fcc350
    // XP2 declaration 0x1fe4280
    // XP2 declaration 0x203a940
    // XP2 declaration 0x203ac30
    // XP2 declaration 0x206e330
    // XP2 declaration 0x2126580
    // XP2 declaration 0x21274d0
    // XP2 declaration 0x26e5c30
    void ExecuteLeaderQuery(LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x1fcc660
    // XP2 declaration 0x1fe4530
    // XP2 declaration 0x203b170
    // XP2 declaration 0x203b2e0
    // XP2 declaration 0x206ee80
    // XP2 declaration 0x2126830
    // XP2 declaration 0x2127350
    // XP2 declaration 0x26e5fe0
    void ExecuteAgendaQuery(LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x21dd620
    // XP2 declaration 0x21dd7b0
    // XP2 declaration 0x21dd940
    // XP2 declaration 0x21ddae0
    // XP2 declaration 0x21ddc70
    void AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue);
    // XP2 declaration 0x2113d00
    static int GetRow(::Database::IDatabaseQuery1 * query);
    // XP2 declaration 0x21124a0
    // XP2 declaration 0x21139f0
    static int GetIndexRow(::Database::IDatabaseQuery1 * query);
    // XP2 declaration 0x2101c40
    // XP2 declaration 0x2101e10
    // XP2 declaration 0x2101fc0
    // XP2 declaration 0x2102170
    // XP2 declaration 0x2102340
    // XP2 declaration 0x21024f0
    // XP2 declaration 0x21026a0
    // XP2 declaration 0x2102850
    // XP2 declaration 0x2102a20
    // XP2 declaration 0x2102bf0
    // XP2 declaration 0x2102da0
    // XP2 declaration 0x2102f50
    // XP2 declaration 0x2103800
    // XP2 declaration 0x21039b0
    // XP2 declaration 0x2103b60
    template<class MethodT0>
    void Initialize(const char * itemTable, const char * itemColumn, const T && defaultVal, const MethodT0 & repository, LISTFUNC && list);
    // XP2 declaration 0x2103100
    template<class MethodT0>
    void Initialize(const char * itemTable, const char * itemColumn, const char * systemName, const T && defaultVal, const MethodT0 & repository, LISTFUNC && list);
    // XP2 declaration 0x20f7eb0
    // XP2 declaration 0x20f8080
    // XP2 declaration 0x20f8250
    // XP2 declaration 0x20f85b0
    // XP2 declaration 0x20f8790
    // XP2 declaration 0x20f8950
    // XP2 declaration 0x20f8b20
    // XP2 declaration 0x20f8d00
    // XP2 declaration 0x20f8ed0
    // XP2 declaration 0x20f90a0
    // XP2 declaration 0x20f9280
    // XP2 declaration 0x20f9450
    // XP2 declaration 0x20f9620
    // XP2 declaration 0x20f9800
    template<class MethodT0, class MethodT1, class MethodT2, class MethodT3>
    void Initialize(const char * itemTable, const char * itemColumn, const char * systemName, const T && defaultVal, MethodT0 && countFunction, MethodT1 && indexFunction, MethodT2 && initilizationFunction, MethodT3 && modValueFunction, LISTFUNC list);
};

} // namespace GameCore::AI::Lists

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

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

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace Database { class IDatabaseQuery1; }

namespace GameCore::AI::Lists {

template<class T>
T GetQueryVal(::Database::IDatabaseQuery1* query);

template<> bool GetQueryVal<bool>(::Database::IDatabaseQuery1* query);
template<> int GetQueryVal<int>(::Database::IDatabaseQuery1* query);
template<> ::String::Basic GetQueryVal<::String::Basic>(::Database::IDatabaseQuery1* query);

} // namespace GameCore::AI::Lists

namespace Database { class IDatabaseQuery1; }

namespace GameCore::AI::Lists {

// XP2 declaration 0x21c2eb0
::String::Basic GetTooltipString(::Database::IDatabaseQuery1 * query);

} // namespace GameCore::AI::Lists

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::AI::Lists {

template<class T>
void Handler<T>::Uninitialize() {
    m_leaderQuery.reset();
    m_civilizationQuery.reset();
    m_agendaQuery.reset();
}

template<class T>
int Handler<T>::GetRow(::Database::IDatabaseQuery1* query) {
    return query->GetInt(5);
}

template<class T>
int Handler<T>::GetIndexRow(::Database::IDatabaseQuery1* query) {
    return query->GetInt(0);
}

template<class T>
void Handler<T>::ExecuteLeaderQuery(LIST& list, const char* leaderName, CivilizationTypes civ, HandicapTypes handicap) {
    if (!m_leaderQuery) return;
    m_leaderQuery->Reset();
    m_leaderQuery->BindText(1, leaderName, -1);
    list.clear();
    list.resize(m_countFcn(), m_defaultValue);
    m_listInitializationFcn(list);
    const int level = static_cast<int>(handicap);
    while (m_leaderQuery->Step()) {
        if (m_leaderQuery->ColumnType(6) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_leaderQuery->GetInt(6) - 1 > level) continue;
        if (m_leaderQuery->ColumnType(7) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_leaderQuery->GetInt(7) <= level) continue;
        if (m_leaderQuery->GetInt(0) > 0) {
            const int index = m_indexFcn(m_leaderQuery->GetInt(0));
            m_modValueFcn(m_leaderQuery.get(), list[index], false);
        }
    }
    m_leaderQuery->Reset();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<unsigned>(civ));
    if (!civilization) return;
    const char* name = civilization->GetCivilizationType();
    m_civilizationQuery->Reset();
    m_civilizationQuery->BindText(1, name, -1);
    while (m_civilizationQuery->Step()) {
        if (m_civilizationQuery->ColumnType(6) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_civilizationQuery->GetInt(6) - 1 > level) return;
        if (m_civilizationQuery->ColumnType(7) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_civilizationQuery->GetInt(7) <= level) return;
        if (m_civilizationQuery->GetInt(0) > 0) {
            const int index = m_indexFcn(m_civilizationQuery->GetInt(0));
            m_modValueFcn(m_civilizationQuery.get(), list[index], false);
        }
    }
    m_civilizationQuery->Reset();
}

template<class T>
void Handler<T>::ExecuteAgendaQuery(LIST& list, AgendaTypes agenda, HandicapTypes handicap) {
    if (!m_agendaQuery || agenda == static_cast<AgendaTypes>(-1)) return;
    const char* name = Definitions::GetAgendaDefinitions().At(static_cast<unsigned>(agenda))->GetAgendaType();
    m_agendaQuery->Reset();
    m_agendaQuery->BindText(1, name, -1);
    const int level = static_cast<int>(handicap);
    while (m_agendaQuery->Step()) {
        if (m_agendaQuery->ColumnType(6) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_agendaQuery->GetInt(6) - 1 > level) return;
        if (m_agendaQuery->ColumnType(7) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_agendaQuery->GetInt(7) <= level) return;
        if (m_agendaQuery->GetInt(0) > 0) {
            const int index = m_indexFcn(m_agendaQuery->GetInt(0));
            m_modValueFcn(m_agendaQuery.get(), list[index], false);
        }
    }
    m_agendaQuery->Reset();
}

template<class T>
void Handler<T>::AddListDirectly(const char* name, Player::Instance& player, HandicapTypes handicap, bool remove) {
    if (!m_listRetrievalFcn || !m_listQuery || !name) return;
    auto& list = m_listRetrievalFcn(player);
    if (!list.size()) return;
    m_listQuery->Reset();
    m_listQuery->BindText(1, name, -1);
    const int level = static_cast<int>(handicap);
    while (m_listQuery->Step()) {
        if (m_listQuery->ColumnType(6) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_listQuery->GetInt(6) - 1 > level) continue;
        if (m_listQuery->ColumnType(7) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_listQuery->GetInt(7) <= level) continue;
        if (m_listQuery->GetInt(0) > 0) {
            const int index = m_indexFcn(m_listQuery->GetInt(0));
            m_modValueFcn(m_listQuery.get(), list[index], remove);
        }
    }
    m_listQuery->Reset();
}

// XP2 defines the five callbacks inside each overload. Forwarding between
// overloads would change the callback types stored in the handler.
template<class T>
template<class Repository>
void Handler<T>::Initialize(const char* table, const char* column, const T&& initial,
                            const Repository& repository, LISTFUNC&& retrieve) {
    m_leaderQuery = Factory::MakeLeaderQuery(table, column, table);
    m_civilizationQuery = Factory::MakeCivilizationQuery(table, column, table);
    m_agendaQuery = Factory::MakeAgendaQuery(table, column, table);
    m_listQuery = Factory::MakeListQuery(table, column, table);
    m_defaultValue = initial;
    m_listInitializationFcn = [](LIST&) {};
    m_primaryValueFcn = [](::Database::IDatabaseQuery1* query) {
        return C6If(std::is_same<T, FixedPointT<8>>(),
            [&](auto id) { return T(GetQueryVal<int>(id(query))); },
            [&](auto id) { return GetQueryVal<T>(id(query)); });
    };
    m_modValueFcn = [](::Database::IDatabaseQuery1* query, T& value_, bool remove) {
        C6If(std::is_same<T, FixedPointT<8>>(), [&](auto id) { auto& value = id(value_);
            if (remove) value -= FixedPointT<8>(GetQueryVal<int>(query) * 0.01f);
            else value += FixedPointT<8>(GetQueryVal<int>(query) * 0.01f);
        }, [&](auto) { C6If(std::is_same<T, int>(), [&](auto id) { auto& value = id(value_);
            const unsigned delta = GetQueryVal<int>(query);
            value += remove ? -delta : delta;
        }, [&](auto id) { auto& value = id(value_);
            value = GetQueryVal<T>(query);
        }); });
    };
    m_countFcn = [&repository] { return repository.GetCount(); };
    m_indexFcn = [&repository](int row) { return repository.AtRow(row)->GetCollectionIndex(); };
    m_listRetrievalFcn = retrieve;
}

template<class T>
template<class Repository>
void Handler<T>::Initialize(const char* table, const char* column, const char* system, const T&& initial,
                            const Repository& repository, LISTFUNC&& retrieve) {
    m_leaderQuery = Factory::MakeLeaderQuery(table, column, system);
    m_civilizationQuery = Factory::MakeCivilizationQuery(table, column, system);
    m_agendaQuery = Factory::MakeAgendaQuery(table, column, system);
    m_listQuery = Factory::MakeListQuery(table, column, system);
    m_defaultValue = initial;
    m_listInitializationFcn = [](LIST&) {};
    m_primaryValueFcn = [](::Database::IDatabaseQuery1* query) {
        return C6If(std::is_same<T, FixedPointT<8>>(),
            [&](auto id) { return T(GetQueryVal<int>(id(query))); },
            [&](auto id) { return GetQueryVal<T>(id(query)); });
    };
    m_modValueFcn = [](::Database::IDatabaseQuery1* query, T& value_, bool remove) {
        C6If(std::is_same<T, FixedPointT<8>>(), [&](auto id) { auto& value = id(value_);
            if (remove) value -= FixedPointT<8>(GetQueryVal<int>(query) * 0.01f);
            else value += FixedPointT<8>(GetQueryVal<int>(query) * 0.01f);
        }, [&](auto) { C6If(std::is_same<T, int>(), [&](auto id) { auto& value = id(value_);
            const unsigned delta = GetQueryVal<int>(query);
            value += remove ? -delta : delta;
        }, [&](auto id) { auto& value = id(value_);
            value = GetQueryVal<T>(query);
        }); });
    };
    m_countFcn = [&repository] { return repository.GetCount(); };
    m_indexFcn = [&repository](int row) { return repository.AtRow(row)->GetCollectionIndex(); };
    m_listRetrievalFcn = retrieve;
}

} // namespace GameCore::AI::Lists
