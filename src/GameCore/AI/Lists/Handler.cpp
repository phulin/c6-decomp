#include "GameCore/AI/Lists/Handler.inl"
#include "GameCore/AI/Lists/QueryValue.hpp"
#include "GameCore/Definition/AgendaCollection.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiBuildSpecializationCollection.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/AiOperationTypeCollection.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/AiScoutUseCollection.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/CityEventCollection.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CivicCollection.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PolicyCollection.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/PseudoYieldCollection.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/SavingTypeCollection.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/SettlementPreferenceCollection.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/StrategyCollection.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/TechnologyCollection.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCollection.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitPromotionClassCollection.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/YieldCollection.hpp"
#include "GameCore/AI/BoostSupport.inl"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/DiplomaticPreference.hpp"
#include "GameCore/AI/TriggeredTreeInfo.inl"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "FixedPointT.inl"
#include "String/Basic.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/AI/Lists/Handler.cpp.h"
#include <type_traits>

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

// Linux XP2 RVA 0x2100d40
template Handler<int>::Handler();
// Linux XP2 RVA 0x2100d90
template Handler<bool>::Handler();
// Linux XP2 RVA 0x2100de0
template Handler<TriggeredTreeInfo>::Handler();
// Linux XP2 RVA 0x2100f10
template Handler<BoostSupport>::Handler();
// Linux XP2 RVA 0x2101040
template Handler<DiplomaticPreference>::Handler();
// Linux XP2 RVA 0x2101090
template Handler<CitySiteEvaluation>::Handler();
// Linux XP2 RVA 0x21011c0
template Handler<FixedPointT<8>>::Handler();
// Linux XP2 RVA 0x2101220
template Handler<::String::Basic>::Handler();

// Linux XP2 RVA 0x2103d10
template void Handler<bool>::Uninitialize();
// Linux XP2 RVA 0x2103d60
template void Handler<int>::Uninitialize();
// Linux XP2 RVA 0x2103db0
template void Handler<TriggeredTreeInfo>::Uninitialize();
// Linux XP2 RVA 0x2103e00
template void Handler<BoostSupport>::Uninitialize();
// Linux XP2 RVA 0x2103e50
template void Handler<::String::Basic>::Uninitialize();
// Linux XP2 RVA 0x2103ea0
template void Handler<FixedPointT<8>>::Uninitialize();

// Linux XP2 RVA 0x2113d00
template int Handler<int>::GetRow(::Database::IDatabaseQuery1*);

// Linux XP2 RVA 0x21124a0
template int Handler<TriggeredTreeInfo>::GetIndexRow(::Database::IDatabaseQuery1*);
// Linux XP2 RVA 0x21139f0
template int Handler<BoostSupport>::GetIndexRow(::Database::IDatabaseQuery1*);

// Linux XP2 RVA 0x1fcc350
template void Handler<BoostSupport>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x1fe4280
template void Handler<::String::Basic>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x203a940
template void Handler<bool>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x203ac30
template void Handler<int>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x206e330
template void Handler<DiplomaticPreference>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x2126580
template void Handler<CitySiteEvaluation>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x21274d0
template void Handler<FixedPointT<8>>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x26e5c30
template void Handler<TriggeredTreeInfo>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);

// Linux XP2 RVA 0x1fcc660
template void Handler<BoostSupport>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x1fe4530
template void Handler<::String::Basic>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x203b170
template void Handler<bool>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x203b2e0
template void Handler<int>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x206ee80
template void Handler<DiplomaticPreference>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x2126830
template void Handler<CitySiteEvaluation>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x2127350
template void Handler<FixedPointT<8>>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x26e5fe0
template void Handler<TriggeredTreeInfo>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);

// Linux XP2 RVA 0x21dd620
template void Handler<FixedPointT<8>>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);
// Linux XP2 RVA 0x21dd7b0
template void Handler<CitySiteEvaluation>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);
// Linux XP2 RVA 0x21dd940
template void Handler<bool>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);
// Linux XP2 RVA 0x21ddae0
template void Handler<TriggeredTreeInfo>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);
// Linux XP2 RVA 0x21ddc70
template void Handler<int>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);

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

// Linux XP2 RVA 0x21099e0  initialize list
// Linux XP2 RVA 0x2109c50  read value
// Linux XP2 RVA 0x2109ec0  modify value
// Linux XP2 RVA 0x210a170  count
// Linux XP2 RVA 0x210a420  index
// Linux XP2 RVA 0x2101c40
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::SettlementPreferenceCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210a8e0  initialize list
// Linux XP2 RVA 0x210a9c0  read value
// Linux XP2 RVA 0x210aaa0  modify value
// Linux XP2 RVA 0x210abc0  count
// Linux XP2 RVA 0x210ace0  index
// Linux XP2 RVA 0x2101e10
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::AiBuildSpecializationCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210af80  initialize list
// Linux XP2 RVA 0x210b060  read value
// Linux XP2 RVA 0x210b150  modify value
// Linux XP2 RVA 0x210b270  count
// Linux XP2 RVA 0x210b390  index
// Linux XP2 RVA 0x2101fc0
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::AgendaCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210b800  initialize list
// Linux XP2 RVA 0x210ba80  read value
// Linux XP2 RVA 0x210bd00  modify value
// Linux XP2 RVA 0x210be20  count
// Linux XP2 RVA 0x210bf20  index
// Linux XP2 RVA 0x2102170
template void Handler<bool>::Initialize(const char*, const char*, const bool&&,
    const Definition::CivicCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210c3a0  initialize list
// Linux XP2 RVA 0x210c480  read value
// Linux XP2 RVA 0x210c560  modify value
// Linux XP2 RVA 0x210c660  count
// Linux XP2 RVA 0x210c760  index
// Linux XP2 RVA 0x2102340
template void Handler<bool>::Initialize(const char*, const char*, const bool&&,
    const Definition::PolicyCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210c9f0  initialize list
// Linux XP2 RVA 0x210cad0  read value
// Linux XP2 RVA 0x210cbb0  modify value
// Linux XP2 RVA 0x210ccb0  count
// Linux XP2 RVA 0x210cdb0  index
// Linux XP2 RVA 0x21024f0
template void Handler<bool>::Initialize(const char*, const char*, const bool&&,
    const Definition::TechnologyCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210d0d0  initialize list
// Linux XP2 RVA 0x210d1c0  read value
// Linux XP2 RVA 0x210d2a0  modify value
// Linux XP2 RVA 0x210d3c0  count
// Linux XP2 RVA 0x210d4e0  index
// Linux XP2 RVA 0x21026a0
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::SavingTypeCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210d950  initialize list
// Linux XP2 RVA 0x210dbf0  read value
// Linux XP2 RVA 0x210de80  modify value
// Linux XP2 RVA 0x210dfc0  count
// Linux XP2 RVA 0x210e0e0  index
// Linux XP2 RVA 0x2102850
template void Handler<::String::Basic>::Initialize(const char*, const char*, const ::String::Basic&&,
    const Definition::CityEventCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210e8a0  initialize list
// Linux XP2 RVA 0x210eb30  read value
// Linux XP2 RVA 0x210edb0  modify value
// Linux XP2 RVA 0x210ef20  count
// Linux XP2 RVA 0x210f020  index
// Linux XP2 RVA 0x2102a20
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
    const Definition::PseudoYieldCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210f4c0  initialize list
// Linux XP2 RVA 0x210f5d0  read value
// Linux XP2 RVA 0x210f6c0  modify value
// Linux XP2 RVA 0x210f820  count
// Linux XP2 RVA 0x210f940  index
// Linux XP2 RVA 0x2102bf0
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
    const Definition::AiScoutUseCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210fc60  initialize list
// Linux XP2 RVA 0x210fd60  read value
// Linux XP2 RVA 0x210fe50  modify value
// Linux XP2 RVA 0x210ffb0  count
// Linux XP2 RVA 0x21100b0  index
// Linux XP2 RVA 0x2102da0
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
    const Definition::YieldCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x2110350  initialize list
// Linux XP2 RVA 0x2110450  read value
// Linux XP2 RVA 0x2110550  modify value
// Linux XP2 RVA 0x21106b0  count
// Linux XP2 RVA 0x21107b0  index
// Linux XP2 RVA 0x2102f50
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
    const Definition::UnitPromotionClassCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x2110a40  initialize list
// Linux XP2 RVA 0x2110b40  read value
// Linux XP2 RVA 0x2110c30  modify value
// Linux XP2 RVA 0x2110d90  count
// Linux XP2 RVA 0x2110e90  index
// Linux XP2 RVA 0x2103100
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const char*, const FixedPointT<8>&&,
    const Definition::YieldCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x2113f30  initialize list
// Linux XP2 RVA 0x2114010  read value
// Linux XP2 RVA 0x21140f0  modify value
// Linux XP2 RVA 0x2114210  count
// Linux XP2 RVA 0x2114330  index
// Linux XP2 RVA 0x2103800
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::AiOperationTypeCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x2114620  initialize list
// Linux XP2 RVA 0x2114700  read value
// Linux XP2 RVA 0x21147e0  modify value
// Linux XP2 RVA 0x2114900  count
// Linux XP2 RVA 0x2114a00  index
// Linux XP2 RVA 0x21039b0
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::UnitCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x2114c90  initialize list
// Linux XP2 RVA 0x2114d70  read value
// Linux XP2 RVA 0x2114e50  modify value
// Linux XP2 RVA 0x2114f70  count
// Linux XP2 RVA 0x2115090  index
// Linux XP2 RVA 0x2103b60
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::StrategyCollection&, LISTFUNC&&);

} // namespace GameCore::AI::Lists
