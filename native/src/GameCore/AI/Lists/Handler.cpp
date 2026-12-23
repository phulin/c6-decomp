#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/Lists/Handler.hpp"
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

namespace GameCore::AI::Lists {

template<class T>
Handler<T>::Handler() {}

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
    if (!m_agendaQuery || agenda == AgendaTypes{-1}) return;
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

} // namespace GameCore::AI::Lists
