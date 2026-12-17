#include "GameCore/Player/Culture.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/AI/Lists/Handler.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/AI/Lists/Functions.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/TriggeredTreeInfo.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"

namespace GameCore::AI::Lists {

// Linux XP2 RVA 0x2102bf0 0x2102f50 0x2103800 0x2102a20 0x21024f0 0x2101c40 0x2103b60 0x21026a0 0x2101fc0 0x21039b0 0x2102da0 0x2102170 0x2102340
template<class T>
template<class Repository>
void Handler<T>::Initialize(const char* itemTable, const char* itemColumn, const T&& defaultVal,
                            const Repository& repository, LISTFUNC&& list) {
    Initialize(itemTable, itemColumn, itemTable, std::move(defaultVal), repository, std::move(list));
}

// Linux XP2 RVA 0x2103100
template<class T>
template<class Repository>
void Handler<T>::Initialize(const char* itemTable, const char* itemColumn, const char* systemName,
                            const T&& defaultVal, const Repository& repository, LISTFUNC&& list) {
    m_leaderQuery = Factory::MakeLeaderQuery(itemTable, itemColumn, systemName);
    m_civilizationQuery = Factory::MakeCivilizationQuery(itemTable, itemColumn, systemName);
    m_agendaQuery = Factory::MakeAgendaQuery(itemTable, itemColumn, systemName);
    m_listQuery = Factory::MakeListQuery(itemTable, itemColumn, systemName);
    m_defaultValue = defaultVal;
    // Linux XP2 RVA 0x210f4c0 0x2110350 0x2113f30 0x210e8a0 0x210c9f0 0x21099e0 0x2114c90 0x210d0d0 0x210af80 0x210fc60 0x2110a40 0x2114620 0x210b800 0x210c3a0
    m_listInitializationFcn = [](LIST&) {};
    // Linux XP2 RVA 0x210f5d0 0x2110450 0x2114010 0x210eb30 0x210cad0 0x2109c50 0x2114d70 0x210d1c0 0x210b060 0x210fd60 0x2110b40 0x2114700 0x210ba80 0x210c480
    m_primaryValueFcn = [](Database::IDatabaseQuery1* query) {
        if constexpr (std::is_same_v<T, bool>) return GetQueryVal<bool>(query);
        else return T(GetQueryVal<int>(query));
    };
    // Linux XP2 RVA 0x210f6c0 0x2110550 0x21140f0 0x210edb0 0x210cbb0 0x2109ec0 0x2114e50 0x210d2a0 0x210b150 0x210fe50 0x2110c30 0x21147e0 0x210bd00 0x210c560
    m_modValueFcn = [](Database::IDatabaseQuery1* query, T& current, bool remove) {
        if constexpr (std::is_same_v<T, bool>) {
            current = GetQueryVal<bool>(query);
        } else if constexpr (std::is_same_v<T, FixedPointT<8>>) {
            const int value = GetQueryVal<int>(query);
            const FixedPointT<8> percentage(static_cast<float>(value) * 0.01f);
            const unsigned delta = percentage.GetRaw();
            current.SetRaw(static_cast<int>(current.GetRaw() + (remove ? -delta : delta)));
        } else {
            const unsigned delta = GetQueryVal<int>(query);
            current = static_cast<int>(current + (remove ? -delta : delta));
        }
    };
    // Linux XP2 RVA 0x210f820 0x21106b0 0x2114210 0x210ef20 0x210ccb0 0x210a170 0x2114f70 0x210d3c0 0x210b270 0x210ffb0 0x2110d90 0x2114900 0x210be20 0x210c660
    m_countFcn = [&repository] { return repository.GetCount(); };
    // Linux XP2 RVA 0x210f940 0x21107b0 0x2114330 0x210f020 0x210cdb0 0x210a420 0x2115090 0x210d4e0 0x210b390 0x21100b0 0x2110e90 0x2114a00 0x210bf20 0x210c760
    m_indexFcn = [&repository](int row) { return repository.AtRow(row)->GetCollectionIndex(); };
    m_listRetrievalFcn = list;
}

template void Handler<int>::Initialize(const char*, const char*, const int&&,
                                      const Definition::AgendaCollection&, LISTFUNC&&);
template void Handler<int>::Initialize(const char*, const char*, const int&&,
                                      const Definition::UnitCollection&, LISTFUNC&&);
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
                                                const Definition::YieldCollection&, LISTFUNC&&);
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const char*, const FixedPointT<8>&&,
                                                const Definition::YieldCollection&, LISTFUNC&&);
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
                                                const Definition::AiScoutUseCollection&, LISTFUNC&&);
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
                                                const Definition::UnitPromotionClassCollection&, LISTFUNC&&);
template void Handler<int>::Initialize(const char*, const char*, const int&&,
                                      const Definition::AiOperationTypeCollection&, LISTFUNC&&);

template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
                                                const Definition::PseudoYieldCollection&, LISTFUNC&&);
template void Handler<bool>::Initialize(const char*, const char*, const bool&&,
                                       const Definition::CivicCollection&, LISTFUNC&&);
template void Handler<bool>::Initialize(const char*, const char*, const bool&&,
                                       const Definition::PolicyCollection&, LISTFUNC&&);
template void Handler<bool>::Initialize(const char*, const char*, const bool&&,
                                       const Definition::TechnologyCollection&, LISTFUNC&&);
template void Handler<int>::Initialize(const char*, const char*, const int&&,
                                      const Definition::SettlementPreferenceCollection&, LISTFUNC&&);
template void Handler<int>::Initialize(const char*, const char*, const int&&,
                                      const Definition::StrategyCollection&, LISTFUNC&&);
template void Handler<int>::Initialize(const char*, const char*, const int&&,
                                      const Definition::SavingTypeCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x21dd620 0x21dd7b0 0x21dd940 0x21ddc70 0x21ddae0
template<class T>
void Handler<T>::AddListDirectly(const char* name, Player::Instance& player, HandicapTypes handicap, bool remove) {
    if (!m_listRetrievalFcn || !name || !m_listQuery) return;
    auto& list = m_listRetrievalFcn(player);
    if (list.empty()) return;
    auto& query = *m_listQuery;
    query.Reset();
    query.Bind(1, name, false);
    const int level = static_cast<int>(handicap);
    while (query.Step()) {
        if (query.ColumnType(6) != Database::Null && static_cast<int>(query.GetInt(6) - 1u) > level) continue;
        if (query.ColumnType(7) != Database::Null && query.GetInt(7) <= level) continue;
        if (query.GetInt(0) <= 0) continue;
        const int index = m_indexFcn(query.GetInt(0));
        m_modValueFcn(&query, list[index], remove);
    }
    query.Reset();
}

template void Handler<FixedPointT<8>>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);
template void Handler<CitySiteEvaluation>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);
template void Handler<bool>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);
template void Handler<int>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);
template void Handler<TriggeredTreeInfo>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);

// Linux XP2 RVA 0x21274d0 0x1fcc350 0x2126580 0x206e330 0x26e5c30 0x1fe4280 0x203a940 0x203ac30
template<class T>
void Handler<T>::ExecuteLeaderQuery(LIST& list, const char* leaderName, CivilizationTypes civ, HandicapTypes handicap) {
    if (!m_leaderQuery) return;
    m_leaderQuery->Reset();
    m_leaderQuery->Bind(1, leaderName, false);
    list.clear();
    const unsigned count = m_countFcn();
    list.reserve(count);
    for (unsigned i = 0; i < count; ++i) list.push_back(m_defaultValue);
    m_listInitializationFcn(list);

    const auto matches = [level = static_cast<int>(handicap)](Database::IDatabaseQuery1& query) {
        // Difficulties are one-based row IDs, while the player handicap is zero-based.
        if (query.ColumnType(6) != Database::Null && static_cast<int>(query.GetInt(6) - 1u) > level)
            return false;
        return query.ColumnType(7) == Database::Null || query.GetInt(7) > level;
    };
    const auto apply = [&](Database::IDatabaseQuery1& query) {
        if (query.GetInt(0) > 0) {
            const auto index = m_indexFcn(query.GetInt(0));
            m_modValueFcn(&query, list[index], false);
        }
    };
    while (m_leaderQuery->Step()) {
        if (matches(*m_leaderQuery)) apply(*m_leaderQuery);
    }
    m_leaderQuery->Reset();

    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<unsigned>(civ));
    if (!civilization) return;
    const char* name = civilization->GetCivilizationType();
    m_civilizationQuery->Reset();
    m_civilizationQuery->Bind(1, name, false);
    while (m_civilizationQuery->Step()) {
        // Unlike the leader loop, XP2 returns before Reset on a difficulty mismatch.
        if (!matches(*m_civilizationQuery)) return;
        apply(*m_civilizationQuery);
    }
    m_civilizationQuery->Reset();
}

template void Handler<FixedPointT<8>>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
template void Handler<BoostSupport>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
template void Handler<CitySiteEvaluation>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
template void Handler<DiplomaticPreference>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
template void Handler<TriggeredTreeInfo>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
template void Handler<String::Basic>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
template void Handler<bool>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
template void Handler<int>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);

// Linux XP2 RVA 0x2127350 0x1fcc660 0x203b170 0x2126830 0x1fe4530 0x203b2e0 0x26e5fe0 0x206ee80
template<class T>
void Handler<T>::ExecuteAgendaQuery(LIST& list, AgendaTypes agenda, HandicapTypes handicap) {
    if (agenda == AgendaTypes{-1} || !m_agendaQuery) return;
    const auto* row = Definitions::GetAgendaDefinitions().At(static_cast<unsigned>(agenda));
    auto& query = *m_agendaQuery;
    query.Reset();
    query.Bind(1, row->GetAgendaType(), false);
    const int level = static_cast<int>(handicap);
    while (query.Step()) {
        // Like the civilization pass, either bound terminates the whole query before Reset.
        if (query.ColumnType(6) != Database::Null && static_cast<int>(query.GetInt(6) - 1u) > level) return;
        if (query.ColumnType(7) != Database::Null && query.GetInt(7) <= level) return;
        if (query.GetInt(0) > 0) {
            const int index = m_indexFcn(query.GetInt(0));
            m_modValueFcn(&query, list[index], false);
        }
    }
    query.Reset();
}

template void Handler<FixedPointT<8>>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
template void Handler<CitySiteEvaluation>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
template void Handler<String::Basic>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
template void Handler<bool>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
template void Handler<BoostSupport>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
template void Handler<int>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
template void Handler<TriggeredTreeInfo>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
template void Handler<DiplomaticPreference>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);

// Linux XP2 RVA 0x2102850
template<> template<>
void Handler<String::Basic>::Initialize<Definition::CityEventCollection>(
    const char* itemTable, const char* itemColumn, const String::Basic&& defaultVal,
    const Definition::CityEventCollection& repository, LISTFUNC&& list) {
    m_leaderQuery = Factory::MakeLeaderQuery(itemTable, itemColumn, itemTable);
    m_civilizationQuery = Factory::MakeCivilizationQuery(itemTable, itemColumn, itemTable);
    m_agendaQuery = Factory::MakeAgendaQuery(itemTable, itemColumn, itemTable);
    m_listQuery = Factory::MakeListQuery(itemTable, itemColumn, itemTable);
    m_defaultValue = defaultVal;
    // Linux XP2 RVA 0x210d950
    m_listInitializationFcn = [](LIST&) {};
    // Linux XP2 RVA 0x210dbf0
    m_primaryValueFcn = [](Database::IDatabaseQuery1* query) { return GetQueryVal<String::Basic>(query); };
    // Linux XP2 RVA 0x210de80
    m_modValueFcn = [](Database::IDatabaseQuery1* query, String::Basic& value, bool) {
        value = GetQueryVal<String::Basic>(query);
    };
    // Linux XP2 RVA 0x210dfc0
    m_countFcn = [&repository] { return repository.GetCount(); };
    // Linux XP2 RVA 0x210e0e0
    m_indexFcn = [&repository](int row) { return repository.AtRow(row)->GetCollectionIndex(); };
    m_listRetrievalFcn = list;
}

// Linux XP2 RVA 0x2101e10
template<> template<>
void Handler<int>::Initialize<Definition::AiBuildSpecializationCollection>(
    const char* itemTable, const char* itemColumn, const int&& defaultVal,
    const Definition::AiBuildSpecializationCollection& repository, LISTFUNC&& list) {
    m_leaderQuery = Factory::MakeLeaderQuery(itemTable, itemColumn, itemTable);
    m_civilizationQuery = Factory::MakeCivilizationQuery(itemTable, itemColumn, itemTable);
    m_agendaQuery = Factory::MakeAgendaQuery(itemTable, itemColumn, itemTable);
    m_listQuery = Factory::MakeListQuery(itemTable, itemColumn, itemTable);
    m_defaultValue = defaultVal;
    // Linux XP2 RVA 0x210a8e0
    m_listInitializationFcn = [](LIST&) {};
    // Linux XP2 RVA 0x210a9c0
    m_primaryValueFcn = [](Database::IDatabaseQuery1* query) { return GetQueryVal<int>(query); };
    // Linux XP2 RVA 0x210aaa0
    m_modValueFcn = [](Database::IDatabaseQuery1* query, int& value, bool remove) {
        const unsigned delta = GetQueryVal<int>(query);
        value = static_cast<int>(value + (remove ? 0u - delta : delta));
    };
    // Linux XP2 RVA 0x210abc0
    m_countFcn = [&repository] { return repository.GetCount(); };
    // Linux XP2 RVA 0x210ace0
    m_indexFcn = [&repository](int row) { return repository.AtRow(row)->GetCollectionIndex(); };
    m_listRetrievalFcn = list;
}

} // namespace GameCore::AI::Lists
