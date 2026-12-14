#include "GameCore/AI/Lists/Handler.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/Strategy.hpp"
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

// Linux XP2 RVA 0x2102bf0 0x2102f50 0x2103800 0x2102a20 0x21024f0 0x2101c40 0x2103b60
template<class T>
template<class Repository>
void Handler<T>::Initialize(const char* itemTable, const char* itemColumn, const T&& defaultVal,
                            const Repository& repository, LISTFUNC&& list) {
    m_leaderQuery = Factory::MakeLeaderQuery(itemTable, itemColumn, itemTable);
    m_civilizationQuery = Factory::MakeCivilizationQuery(itemTable, itemColumn, itemTable);
    m_agendaQuery = Factory::MakeAgendaQuery(itemTable, itemColumn, itemTable);
    m_listQuery = Factory::MakeListQuery(itemTable, itemColumn, itemTable);
    m_defaultValue = defaultVal;
    // Linux XP2 RVA 0x210f4c0 0x2110350 0x2113f30 0x210e8a0 0x210c9f0 0x21099e0 0x2114c90
    m_listInitializationFcn = [](LIST&) {};
    // Linux XP2 RVA 0x210f5d0 0x2110450 0x2114010 0x210eb30 0x210cad0 0x2109c50 0x2114d70
    m_primaryValueFcn = [](Database::IDatabaseQuery1* query) {
        if constexpr (std::is_same_v<T, bool>) return GetQueryVal<bool>(query);
        else return T(GetQueryVal<int>(query));
    };
    // Linux XP2 RVA 0x210f6c0 0x2110550 0x21140f0 0x210edb0 0x210cbb0 0x2109ec0 0x2114e50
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
    // Linux XP2 RVA 0x210f820 0x21106b0 0x2114210 0x210ef20 0x210ccb0 0x210a170 0x2114f70
    m_countFcn = [&repository] { return repository.GetCount(); };
    // Linux XP2 RVA 0x210f940 0x21107b0 0x2114330 0x210f020 0x210cdb0 0x210a420 0x2115090
    m_indexFcn = [&repository](int row) { return repository.AtRow(row)->GetCollectionIndex(); };
    m_listRetrievalFcn = list;
}

template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
                                                const Definition::AiScoutUseCollection&, LISTFUNC&&);
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
                                                const Definition::UnitPromotionClassCollection&, LISTFUNC&&);
template void Handler<int>::Initialize(const char*, const char*, const int&&,
                                      const Definition::AiOperationTypeCollection&, LISTFUNC&&);

template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
                                                const Definition::PseudoYieldCollection&, LISTFUNC&&);
template void Handler<bool>::Initialize(const char*, const char*, const bool&&,
                                       const Definition::TechnologyCollection&, LISTFUNC&&);
template void Handler<int>::Initialize(const char*, const char*, const int&&,
                                      const Definition::SettlementPreferenceCollection&, LISTFUNC&&);
template void Handler<int>::Initialize(const char*, const char*, const int&&,
                                      const Definition::StrategyCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x21dd620 0x21dd7b0 0x21dd940 0x21ddc70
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

// Linux XP2 RVA 0x2127350 0x2126830 0x1fe4530 0x203b2e0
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
template void Handler<int>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);

// XP2 pending 0x2102da0
template<> template<> void Handler<FixedPointT<8>>::Initialize<Definition::DefinitionCollectionWithTypeIndex<Definition::Yield>>(const char* itemTable, const char* itemColumn, const FixedPointT<8>&& defaultVal, const Definition::DefinitionCollectionWithTypeIndex<Definition::Yield>& repository, LISTFUNC&& list) {
    /* XP2 assembly
    0x2102da0: push   rbp
    0x2102da1: push   r15
    0x2102da3: push   r14
    0x2102da5: push   r13
    0x2102da7: push   r12
    0x2102da9: push   rbx
    0x2102daa: push   rax
    0x2102dab: mov    r14,r9
    0x2102dae: mov    r15,r8
    0x2102db1: mov    r12,rcx
    0x2102db4: mov    rbp,rdx
    0x2102db7: mov    r13,rsi
    0x2102dba: mov    rbx,rdi
    0x2102dbd: mov    rdi,rsp
    0x2102dc0: mov    rcx,r13
    0x2102dc3: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2102dc8: mov    rax,QWORD PTR [rsp]
    0x2102dcc: mov    QWORD PTR [rsp],0x0
    0x2102dd4: mov    rdi,QWORD PTR [rbx]
    0x2102dd7: mov    QWORD PTR [rbx],rax
    0x2102dda: test   rdi,rdi
    0x2102ddd: je     2102de4
    0x2102ddf: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102de4: mov    rdi,QWORD PTR [rsp]
    0x2102de8: mov    QWORD PTR [rsp],0x0
    0x2102df0: test   rdi,rdi
    0x2102df3: je     2102dfa
    0x2102df5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102dfa: mov    rdi,rsp
    0x2102dfd: mov    rsi,r13
    0x2102e00: mov    rdx,rbp
    0x2102e03: mov    rcx,r13
    0x2102e06: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x2102e0b: mov    rax,QWORD PTR [rsp]
    0x2102e0f: mov    QWORD PTR [rsp],0x0
    0x2102e17: mov    rdi,QWORD PTR [rbx+0x8]
    0x2102e1b: mov    QWORD PTR [rbx+0x8],rax
    0x2102e1f: test   rdi,rdi
    0x2102e22: je     2102e29
    0x2102e24: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102e29: mov    rdi,QWORD PTR [rsp]
    0x2102e2d: mov    QWORD PTR [rsp],0x0
    0x2102e35: test   rdi,rdi
    0x2102e38: je     2102e3f
    0x2102e3a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102e3f: mov    rdi,rsp
    0x2102e42: mov    rsi,r13
    0x2102e45: mov    rdx,rbp
    0x2102e48: mov    rcx,r13
    0x2102e4b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2102e50: mov    rax,QWORD PTR [rsp]
    0x2102e54: mov    QWORD PTR [rsp],0x0
    0x2102e5c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102e60: mov    QWORD PTR [rbx+0x10],rax
    0x2102e64: test   rdi,rdi
    0x2102e67: je     2102e6e
    0x2102e69: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102e6e: mov    rdi,QWORD PTR [rsp]
    0x2102e72: mov    QWORD PTR [rsp],0x0
    0x2102e7a: test   rdi,rdi
    0x2102e7d: je     2102e84
    0x2102e7f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102e84: mov    rdi,rsp
    0x2102e87: mov    rsi,r13
    0x2102e8a: mov    rdx,rbp
    0x2102e8d: mov    rcx,r13
    0x2102e90: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2102e95: mov    rax,QWORD PTR [rsp]
    0x2102e99: mov    QWORD PTR [rsp],0x0
    0x2102ea1: mov    rdi,QWORD PTR [rbx+0x18]
    0x2102ea5: mov    QWORD PTR [rbx+0x18],rax
    0x2102ea9: test   rdi,rdi
    0x2102eac: je     2102eb3
    0x2102eae: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102eb3: mov    rdi,QWORD PTR [rsp]
    0x2102eb7: mov    QWORD PTR [rsp],0x0
    0x2102ebf: test   rdi,rdi
    0x2102ec2: je     2102ec9
    0x2102ec4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102ec9: lea    rdi,[rbx+0x140]
    0x2102ed0: mov    rsi,r12
    0x2102ed3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2102ed8: mov    rdi,rbx
    0x2102edb: sub    rdi,0xffffffffffffff80
    0x2102edf: mov    rsi,rsp
    0x2102ee2: call   1ebe300 <std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2102ee7: lea    rdi,[rbx+0xb0]
    0x2102eee: mov    rsi,rsp
    0x2102ef1: call   1f39300 <std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>& std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2102ef6: lea    rdi,[rbx+0xe0]
    0x2102efd: mov    rsi,rsp
    0x2102f00: call   1f03100 <std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}&&)@plt>
    0x2102f05: mov    QWORD PTR [rsp],r15
    0x2102f09: lea    rdi,[rbx+0x20]
    0x2102f0d: mov    rsi,rsp
    0x2102f10: call   1e40e30 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2102f15: mov    QWORD PTR [rsp],r15
    0x2102f19: lea    rdi,[rbx+0x50]
    0x2102f1d: mov    rsi,rsp
    0x2102f20: call   1e07440 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2102f25: add    rbx,0x110
    0x2102f2c: mov    rdi,rbx
    0x2102f2f: mov    rsi,r14
    0x2102f32: call   1e1af90 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2102f37: add    rsp,0x8
    0x2102f3b: pop    rbx
    0x2102f3c: pop    r12
    0x2102f3e: pop    r13
    0x2102f40: pop    r14
    0x2102f42: pop    r15
    0x2102f44: pop    rbp
    0x2102f45: ret
    */
    xp2::unimplemented(0x2102da0);
}

// XP2 pending 0x2103100
template<> template<> void Handler<FixedPointT<8>>::Initialize<Definition::DefinitionCollectionWithTypeIndex<Definition::Yield>>(const char* itemTable, const char* itemColumn, const char* systemName, const FixedPointT<8>&& defaultVal, const Definition::DefinitionCollectionWithTypeIndex<Definition::Yield>& repository, LISTFUNC&& list) {
    /* XP2 assembly
    0x2103100: push   rbp
    0x2103101: push   r15
    0x2103103: push   r14
    0x2103105: push   r13
    0x2103107: push   r12
    0x2103109: push   rbx
    0x210310a: push   rax
    0x210310b: mov    r14,r9
    0x210310e: mov    r15,r8
    0x2103111: mov    r12,rcx
    0x2103114: mov    r13,rdx
    0x2103117: mov    rbp,rsi
    0x210311a: mov    rbx,rdi
    0x210311d: mov    rdi,rsp
    0x2103120: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2103125: mov    rax,QWORD PTR [rsp]
    0x2103129: mov    QWORD PTR [rsp],0x0
    0x2103131: mov    rdi,QWORD PTR [rbx]
    0x2103134: mov    QWORD PTR [rbx],rax
    0x2103137: test   rdi,rdi
    0x210313a: je     2103141
    0x210313c: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103141: mov    rdi,QWORD PTR [rsp]
    0x2103145: mov    QWORD PTR [rsp],0x0
    0x210314d: test   rdi,rdi
    0x2103150: je     2103157
    0x2103152: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103157: mov    rdi,rsp
    0x210315a: mov    rsi,rbp
    0x210315d: mov    rdx,r13
    0x2103160: mov    rcx,r12
    0x2103163: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x2103168: mov    rax,QWORD PTR [rsp]
    0x210316c: mov    QWORD PTR [rsp],0x0
    0x2103174: mov    rdi,QWORD PTR [rbx+0x8]
    0x2103178: mov    QWORD PTR [rbx+0x8],rax
    0x210317c: test   rdi,rdi
    0x210317f: je     2103186
    0x2103181: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103186: mov    rdi,QWORD PTR [rsp]
    0x210318a: mov    QWORD PTR [rsp],0x0
    0x2103192: test   rdi,rdi
    0x2103195: je     210319c
    0x2103197: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210319c: mov    rdi,rsp
    0x210319f: mov    rsi,rbp
    0x21031a2: mov    rdx,r13
    0x21031a5: mov    rcx,r12
    0x21031a8: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x21031ad: mov    rax,QWORD PTR [rsp]
    0x21031b1: mov    QWORD PTR [rsp],0x0
    0x21031b9: mov    rdi,QWORD PTR [rbx+0x10]
    0x21031bd: mov    QWORD PTR [rbx+0x10],rax
    0x21031c1: test   rdi,rdi
    0x21031c4: je     21031cb
    0x21031c6: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21031cb: mov    rdi,QWORD PTR [rsp]
    0x21031cf: mov    QWORD PTR [rsp],0x0
    0x21031d7: test   rdi,rdi
    0x21031da: je     21031e1
    0x21031dc: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21031e1: mov    rdi,rsp
    0x21031e4: mov    rsi,rbp
    0x21031e7: mov    rdx,r13
    0x21031ea: mov    rcx,r12
    0x21031ed: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x21031f2: mov    rax,QWORD PTR [rsp]
    0x21031f6: mov    QWORD PTR [rsp],0x0
    0x21031fe: mov    rdi,QWORD PTR [rbx+0x18]
    0x2103202: mov    QWORD PTR [rbx+0x18],rax
    0x2103206: test   rdi,rdi
    0x2103209: je     2103210
    0x210320b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103210: mov    rbp,QWORD PTR [rsp+0x40]
    0x2103215: mov    rdi,QWORD PTR [rsp]
    0x2103219: mov    QWORD PTR [rsp],0x0
    0x2103221: test   rdi,rdi
    0x2103224: je     210322b
    0x2103226: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210322b: lea    rdi,[rbx+0x140]
    0x2103232: mov    rsi,r15
    0x2103235: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x210323a: mov    rdi,rbx
    0x210323d: sub    rdi,0xffffffffffffff80
    0x2103241: mov    rsi,rsp
    0x2103244: call   1e63740 <std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2103249: lea    rdi,[rbx+0xb0]
    0x2103250: mov    rsi,rsp
    0x2103253: call   1eb1730 <std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>& std::__1::function<FixedPointT<8u> (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2103258: lea    rdi,[rbx+0xe0]
    0x210325f: mov    rsi,rsp
    0x2103262: call   1e38490 <std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, FixedPointT<8u>&, bool)#1}&&)@plt>
    0x2103267: mov    QWORD PTR [rsp],r14
    0x210326b: lea    rdi,[rbx+0x20]
    0x210326f: mov    rsi,rsp
    0x2103272: call   1e6b1c0 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2103277: mov    QWORD PTR [rsp],r14
    0x210327b: lea    rdi,[rbx+0x50]
    0x210327f: mov    rsi,rsp
    0x2103282: call   1f52d80 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2103287: add    rbx,0x110
    0x210328e: mov    rdi,rbx
    0x2103291: mov    rsi,rbp
    0x2103294: call   1e1af90 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2103299: add    rsp,0x8
    0x210329d: pop    rbx
    0x210329e: pop    r12
    0x21032a0: pop    r13
    0x21032a2: pop    r14
    0x21032a4: pop    r15
    0x21032a6: pop    rbp
    0x21032a7: ret
    */
    xp2::unimplemented(0x2103100);
}

// XP2 pending 0x1fcc660
template<> void Handler<GameCore::AI::BoostSupport>::ExecuteAgendaQuery(LIST& list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x1fcc660: push   rbp
    0x1fcc661: push   r15
    0x1fcc663: push   r14
    0x1fcc665: push   r13
    0x1fcc667: push   r12
    0x1fcc669: push   rbx
    0x1fcc66a: push   rax
    0x1fcc66b: mov    r13d,ecx
    0x1fcc66e: mov    ebp,edx
    0x1fcc670: mov    r14,rsi
    0x1fcc673: mov    rbx,rdi
    0x1fcc676: cmp    ebp,0xffffffff
    0x1fcc679: je     1fcc7b6
    0x1fcc67f: mov    rax,QWORD PTR [rbx+0x10]
    0x1fcc683: test   rax,rax
    0x1fcc686: je     1fcc7b6
    0x1fcc68c: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x1fcc691: mov    rdi,rax
    0x1fcc694: mov    esi,ebp
    0x1fcc696: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x1fcc69b: mov    rdi,rax
    0x1fcc69e: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x1fcc6a3: mov    rbp,rax
    0x1fcc6a6: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc6aa: mov    rax,QWORD PTR [rdi]
    0x1fcc6ad: call   QWORD PTR [rax+0x38]
    0x1fcc6b0: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc6b4: mov    rax,QWORD PTR [rdi]
    0x1fcc6b7: mov    esi,0x1
    0x1fcc6bc: mov    ecx,0xffffffff
    0x1fcc6c1: mov    rdx,rbp
    0x1fcc6c4: call   QWORD PTR [rax+0x90]
    0x1fcc6ca: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc6ce: mov    rax,QWORD PTR [rdi]
    0x1fcc6d1: call   QWORD PTR [rax+0x20]
    0x1fcc6d4: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc6d8: test   al,al
    0x1fcc6da: je     1fcc7b0
    0x1fcc6e0: lea    r15,[rbx+0x50]
    0x1fcc6e4: lea    r12,[rbx+0xe0]
    0x1fcc6eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fcc6f0: mov    rax,QWORD PTR [rdi]
    0x1fcc6f3: mov    esi,0x6
    0x1fcc6f8: call   QWORD PTR [rax+0xd0]
    0x1fcc6fe: cmp    eax,0x5
    0x1fcc701: je     1fcc721
    0x1fcc703: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc707: mov    rax,QWORD PTR [rdi]
    0x1fcc70a: mov    esi,0x6
    0x1fcc70f: call   QWORD PTR [rax+0xf8]
    0x1fcc715: add    eax,0xffffffff
    0x1fcc718: cmp    eax,r13d
    0x1fcc71b: jg     1fcc7b6
    0x1fcc721: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc725: mov    rax,QWORD PTR [rdi]
    0x1fcc728: mov    esi,0x7
    0x1fcc72d: call   QWORD PTR [rax+0xd0]
    0x1fcc733: cmp    eax,0x5
    0x1fcc736: je     1fcc74f
    0x1fcc738: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc73c: mov    rax,QWORD PTR [rdi]
    0x1fcc73f: mov    esi,0x7
    0x1fcc744: call   QWORD PTR [rax+0xf8]
    0x1fcc74a: cmp    eax,r13d
    0x1fcc74d: jle    1fcc7b6
    0x1fcc74f: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc753: mov    rax,QWORD PTR [rdi]
    0x1fcc756: xor    esi,esi
    0x1fcc758: call   QWORD PTR [rax+0xf8]
    0x1fcc75e: test   eax,eax
    0x1fcc760: jle    1fcc79a
    0x1fcc762: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc766: mov    rax,QWORD PTR [rdi]
    0x1fcc769: xor    esi,esi
    0x1fcc76b: call   QWORD PTR [rax+0xf8]
    0x1fcc771: mov    rdi,r15
    0x1fcc774: mov    esi,eax
    0x1fcc776: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x1fcc77b: mov    rbp,QWORD PTR [rbx+0x10]
    0x1fcc77f: movsxd rsi,eax
    0x1fcc782: mov    rdi,r14
    0x1fcc785: call   1ed4d10 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fcc78a: xor    ecx,ecx
    0x1fcc78c: mov    rdi,r12
    0x1fcc78f: mov    rsi,rbp
    0x1fcc792: mov    rdx,rax
    0x1fcc795: call   1f06920 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::BoostSupport&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::BoostSupport&, bool) const@plt>
    0x1fcc79a: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc79e: mov    rax,QWORD PTR [rdi]
    0x1fcc7a1: call   QWORD PTR [rax+0x20]
    0x1fcc7a4: mov    rdi,QWORD PTR [rbx+0x10]
    0x1fcc7a8: test   al,al
    0x1fcc7aa: jne    1fcc6f0
    0x1fcc7b0: mov    rax,QWORD PTR [rdi]
    0x1fcc7b3: call   QWORD PTR [rax+0x38]
    0x1fcc7b6: add    rsp,0x8
    0x1fcc7ba: pop    rbx
    0x1fcc7bb: pop    r12
    0x1fcc7bd: pop    r13
    0x1fcc7bf: pop    r14
    0x1fcc7c1: pop    r15
    0x1fcc7c3: pop    rbp
    0x1fcc7c4: ret
    */
    xp2::unimplemented(0x1fcc660);
}

// XP2 pending 0x206ee80
template<> void Handler<GameCore::AI::DiplomaticPreference>::ExecuteAgendaQuery(LIST& list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x206ee80: push   rbp
    0x206ee81: push   r15
    0x206ee83: push   r14
    0x206ee85: push   r13
    0x206ee87: push   r12
    0x206ee89: push   rbx
    0x206ee8a: push   rax
    0x206ee8b: mov    r13d,ecx
    0x206ee8e: mov    ebp,edx
    0x206ee90: mov    r14,rsi
    0x206ee93: mov    rbx,rdi
    0x206ee96: cmp    ebp,0xffffffff
    0x206ee99: je     206efd6
    0x206ee9f: mov    rax,QWORD PTR [rbx+0x10]
    0x206eea3: test   rax,rax
    0x206eea6: je     206efd6
    0x206eeac: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x206eeb1: mov    rdi,rax
    0x206eeb4: mov    esi,ebp
    0x206eeb6: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x206eebb: mov    rdi,rax
    0x206eebe: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x206eec3: mov    rbp,rax
    0x206eec6: mov    rdi,QWORD PTR [rbx+0x10]
    0x206eeca: mov    rax,QWORD PTR [rdi]
    0x206eecd: call   QWORD PTR [rax+0x38]
    0x206eed0: mov    rdi,QWORD PTR [rbx+0x10]
    0x206eed4: mov    rax,QWORD PTR [rdi]
    0x206eed7: mov    esi,0x1
    0x206eedc: mov    ecx,0xffffffff
    0x206eee1: mov    rdx,rbp
    0x206eee4: call   QWORD PTR [rax+0x90]
    0x206eeea: mov    rdi,QWORD PTR [rbx+0x10]
    0x206eeee: mov    rax,QWORD PTR [rdi]
    0x206eef1: call   QWORD PTR [rax+0x20]
    0x206eef4: mov    rdi,QWORD PTR [rbx+0x10]
    0x206eef8: test   al,al
    0x206eefa: je     206efd0
    0x206ef00: lea    r15,[rbx+0x50]
    0x206ef04: lea    r12,[rbx+0xe0]
    0x206ef0b: nop    DWORD PTR [rax+rax*1+0x0]
    0x206ef10: mov    rax,QWORD PTR [rdi]
    0x206ef13: mov    esi,0x6
    0x206ef18: call   QWORD PTR [rax+0xd0]
    0x206ef1e: cmp    eax,0x5
    0x206ef21: je     206ef41
    0x206ef23: mov    rdi,QWORD PTR [rbx+0x10]
    0x206ef27: mov    rax,QWORD PTR [rdi]
    0x206ef2a: mov    esi,0x6
    0x206ef2f: call   QWORD PTR [rax+0xf8]
    0x206ef35: add    eax,0xffffffff
    0x206ef38: cmp    eax,r13d
    0x206ef3b: jg     206efd6
    0x206ef41: mov    rdi,QWORD PTR [rbx+0x10]
    0x206ef45: mov    rax,QWORD PTR [rdi]
    0x206ef48: mov    esi,0x7
    0x206ef4d: call   QWORD PTR [rax+0xd0]
    0x206ef53: cmp    eax,0x5
    0x206ef56: je     206ef6f
    0x206ef58: mov    rdi,QWORD PTR [rbx+0x10]
    0x206ef5c: mov    rax,QWORD PTR [rdi]
    0x206ef5f: mov    esi,0x7
    0x206ef64: call   QWORD PTR [rax+0xf8]
    0x206ef6a: cmp    eax,r13d
    0x206ef6d: jle    206efd6
    0x206ef6f: mov    rdi,QWORD PTR [rbx+0x10]
    0x206ef73: mov    rax,QWORD PTR [rdi]
    0x206ef76: xor    esi,esi
    0x206ef78: call   QWORD PTR [rax+0xf8]
    0x206ef7e: test   eax,eax
    0x206ef80: jle    206efba
    0x206ef82: mov    rdi,QWORD PTR [rbx+0x10]
    0x206ef86: mov    rax,QWORD PTR [rdi]
    0x206ef89: xor    esi,esi
    0x206ef8b: call   QWORD PTR [rax+0xf8]
    0x206ef91: mov    rdi,r15
    0x206ef94: mov    esi,eax
    0x206ef96: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x206ef9b: mov    rbp,QWORD PTR [rbx+0x10]
    0x206ef9f: movsxd rsi,eax
    0x206efa2: mov    rdi,r14
    0x206efa5: call   1eb94b0 <Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x206efaa: xor    ecx,ecx
    0x206efac: mov    rdi,r12
    0x206efaf: mov    rsi,rbp
    0x206efb2: mov    rdx,rax
    0x206efb5: call   1e6c410 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::DiplomaticPreference&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::DiplomaticPreference&, bool) const@plt>
    0x206efba: mov    rdi,QWORD PTR [rbx+0x10]
    0x206efbe: mov    rax,QWORD PTR [rdi]
    0x206efc1: call   QWORD PTR [rax+0x20]
    0x206efc4: mov    rdi,QWORD PTR [rbx+0x10]
    0x206efc8: test   al,al
    0x206efca: jne    206ef10
    0x206efd0: mov    rax,QWORD PTR [rdi]
    0x206efd3: call   QWORD PTR [rax+0x38]
    0x206efd6: add    rsp,0x8
    0x206efda: pop    rbx
    0x206efdb: pop    r12
    0x206efdd: pop    r13
    0x206efdf: pop    r14
    0x206efe1: pop    r15
    0x206efe3: pop    rbp
    0x206efe4: ret
    */
    xp2::unimplemented(0x206ee80);
}

// XP2 pending 0x21ddae0
template<> void Handler<GameCore::AI::TriggeredTreeInfo>::AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue) {
    /* XP2 assembly
    0x21ddae0: push   rbp
    0x21ddae1: push   r15
    0x21ddae3: push   r14
    0x21ddae5: push   r13
    0x21ddae7: push   r12
    0x21ddae9: push   rbx
    0x21ddaea: push   rax
    0x21ddaeb: mov    r13d,r8d
    0x21ddaee: mov    r15d,ecx
    0x21ddaf1: mov    rbp,rsi
    0x21ddaf4: mov    rbx,rdi
    0x21ddaf7: cmp    QWORD PTR [rbx+0x130],0x0
    0x21ddaff: je     21ddc54
    0x21ddb05: test   rbp,rbp
    0x21ddb08: je     21ddc54
    0x21ddb0e: mov    rax,QWORD PTR [rbx+0x18]
    0x21ddb12: test   rax,rax
    0x21ddb15: je     21ddc54
    0x21ddb1b: lea    rdi,[rbx+0x110]
    0x21ddb22: mov    rsi,rdx
    0x21ddb25: call   1dffd80 <std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator()(GameCore::Player::Instance&) const@plt>
    0x21ddb2a: mov    r14,rax
    0x21ddb2d: mov    rdi,r14
    0x21ddb30: call   1ebcfe0 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21ddb35: test   eax,eax
    0x21ddb37: je     21ddc54
    0x21ddb3d: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddb41: mov    rax,QWORD PTR [rdi]
    0x21ddb44: call   QWORD PTR [rax+0x38]
    0x21ddb47: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddb4b: mov    rax,QWORD PTR [rdi]
    0x21ddb4e: mov    esi,0x1
    0x21ddb53: mov    ecx,0xffffffff
    0x21ddb58: mov    rdx,rbp
    0x21ddb5b: call   QWORD PTR [rax+0x90]
    0x21ddb61: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddb65: mov    rax,QWORD PTR [rdi]
    0x21ddb68: call   QWORD PTR [rax+0x20]
    0x21ddb6b: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddb6f: test   al,al
    0x21ddb71: je     21ddc4e
    0x21ddb77: lea    rax,[rbx+0x50]
    0x21ddb7b: mov    QWORD PTR [rsp],rax
    0x21ddb7f: lea    r12,[rbx+0xe0]
    0x21ddb86: movzx  r13d,r13b
    0x21ddb8a: nop    WORD PTR [rax+rax*1+0x0]
    0x21ddb90: mov    rax,QWORD PTR [rdi]
    0x21ddb93: mov    esi,0x6
    0x21ddb98: call   QWORD PTR [rax+0xd0]
    0x21ddb9e: cmp    eax,0x5
    0x21ddba1: je     21ddbbd
    0x21ddba3: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddba7: mov    rax,QWORD PTR [rdi]
    0x21ddbaa: mov    esi,0x6
    0x21ddbaf: call   QWORD PTR [rax+0xf8]
    0x21ddbb5: add    eax,0xffffffff
    0x21ddbb8: cmp    eax,r15d
    0x21ddbbb: jg     21ddc38
    0x21ddbbd: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddbc1: mov    rax,QWORD PTR [rdi]
    0x21ddbc4: mov    esi,0x7
    0x21ddbc9: call   QWORD PTR [rax+0xd0]
    0x21ddbcf: cmp    eax,0x5
    0x21ddbd2: je     21ddbeb
    0x21ddbd4: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddbd8: mov    rax,QWORD PTR [rdi]
    0x21ddbdb: mov    esi,0x7
    0x21ddbe0: call   QWORD PTR [rax+0xf8]
    0x21ddbe6: cmp    eax,r15d
    0x21ddbe9: jle    21ddc38
    0x21ddbeb: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddbef: mov    rax,QWORD PTR [rdi]
    0x21ddbf2: xor    esi,esi
    0x21ddbf4: call   QWORD PTR [rax+0xf8]
    0x21ddbfa: test   eax,eax
    0x21ddbfc: jle    21ddc38
    0x21ddbfe: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddc02: mov    rax,QWORD PTR [rdi]
    0x21ddc05: xor    esi,esi
    0x21ddc07: call   QWORD PTR [rax+0xf8]
    0x21ddc0d: mov    rdi,QWORD PTR [rsp]
    0x21ddc11: mov    esi,eax
    0x21ddc13: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x21ddc18: mov    rbp,QWORD PTR [rbx+0x18]
    0x21ddc1c: movsxd rsi,eax
    0x21ddc1f: mov    rdi,r14
    0x21ddc22: call   1f60240 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21ddc27: mov    rdi,r12
    0x21ddc2a: mov    rsi,rbp
    0x21ddc2d: mov    rdx,rax
    0x21ddc30: mov    ecx,r13d
    0x21ddc33: call   1e284f0 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool) const@plt>
    0x21ddc38: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddc3c: mov    rax,QWORD PTR [rdi]
    0x21ddc3f: call   QWORD PTR [rax+0x20]
    0x21ddc42: mov    rdi,QWORD PTR [rbx+0x18]
    0x21ddc46: test   al,al
    0x21ddc48: jne    21ddb90
    0x21ddc4e: mov    rax,QWORD PTR [rdi]
    0x21ddc51: call   QWORD PTR [rax+0x38]
    0x21ddc54: add    rsp,0x8
    0x21ddc58: pop    rbx
    0x21ddc59: pop    r12
    0x21ddc5b: pop    r13
    0x21ddc5d: pop    r14
    0x21ddc5f: pop    r15
    0x21ddc61: pop    rbp
    0x21ddc62: ret
    */
    xp2::unimplemented(0x21ddae0);
}

// XP2 pending 0x26e5fe0
template<> void Handler<GameCore::AI::TriggeredTreeInfo>::ExecuteAgendaQuery(LIST& list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x26e5fe0: push   rbp
    0x26e5fe1: push   r15
    0x26e5fe3: push   r14
    0x26e5fe5: push   r13
    0x26e5fe7: push   r12
    0x26e5fe9: push   rbx
    0x26e5fea: push   rax
    0x26e5feb: mov    r13d,ecx
    0x26e5fee: mov    ebp,edx
    0x26e5ff0: mov    r14,rsi
    0x26e5ff3: mov    rbx,rdi
    0x26e5ff6: cmp    ebp,0xffffffff
    0x26e5ff9: je     26e6136
    0x26e5fff: mov    rax,QWORD PTR [rbx+0x10]
    0x26e6003: test   rax,rax
    0x26e6006: je     26e6136
    0x26e600c: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x26e6011: mov    rdi,rax
    0x26e6014: mov    esi,ebp
    0x26e6016: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x26e601b: mov    rdi,rax
    0x26e601e: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x26e6023: mov    rbp,rax
    0x26e6026: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e602a: mov    rax,QWORD PTR [rdi]
    0x26e602d: call   QWORD PTR [rax+0x38]
    0x26e6030: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e6034: mov    rax,QWORD PTR [rdi]
    0x26e6037: mov    esi,0x1
    0x26e603c: mov    ecx,0xffffffff
    0x26e6041: mov    rdx,rbp
    0x26e6044: call   QWORD PTR [rax+0x90]
    0x26e604a: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e604e: mov    rax,QWORD PTR [rdi]
    0x26e6051: call   QWORD PTR [rax+0x20]
    0x26e6054: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e6058: test   al,al
    0x26e605a: je     26e6130
    0x26e6060: lea    r15,[rbx+0x50]
    0x26e6064: lea    r12,[rbx+0xe0]
    0x26e606b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26e6070: mov    rax,QWORD PTR [rdi]
    0x26e6073: mov    esi,0x6
    0x26e6078: call   QWORD PTR [rax+0xd0]
    0x26e607e: cmp    eax,0x5
    0x26e6081: je     26e60a1
    0x26e6083: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e6087: mov    rax,QWORD PTR [rdi]
    0x26e608a: mov    esi,0x6
    0x26e608f: call   QWORD PTR [rax+0xf8]
    0x26e6095: add    eax,0xffffffff
    0x26e6098: cmp    eax,r13d
    0x26e609b: jg     26e6136
    0x26e60a1: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e60a5: mov    rax,QWORD PTR [rdi]
    0x26e60a8: mov    esi,0x7
    0x26e60ad: call   QWORD PTR [rax+0xd0]
    0x26e60b3: cmp    eax,0x5
    0x26e60b6: je     26e60cf
    0x26e60b8: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e60bc: mov    rax,QWORD PTR [rdi]
    0x26e60bf: mov    esi,0x7
    0x26e60c4: call   QWORD PTR [rax+0xf8]
    0x26e60ca: cmp    eax,r13d
    0x26e60cd: jle    26e6136
    0x26e60cf: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e60d3: mov    rax,QWORD PTR [rdi]
    0x26e60d6: xor    esi,esi
    0x26e60d8: call   QWORD PTR [rax+0xf8]
    0x26e60de: test   eax,eax
    0x26e60e0: jle    26e611a
    0x26e60e2: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e60e6: mov    rax,QWORD PTR [rdi]
    0x26e60e9: xor    esi,esi
    0x26e60eb: call   QWORD PTR [rax+0xf8]
    0x26e60f1: mov    rdi,r15
    0x26e60f4: mov    esi,eax
    0x26e60f6: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x26e60fb: mov    rbp,QWORD PTR [rbx+0x10]
    0x26e60ff: movsxd rsi,eax
    0x26e6102: mov    rdi,r14
    0x26e6105: call   1f60240 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e610a: xor    ecx,ecx
    0x26e610c: mov    rdi,r12
    0x26e610f: mov    rsi,rbp
    0x26e6112: mov    rdx,rax
    0x26e6115: call   1e284f0 <std::__1::function<void (Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool)>::operator()(Database::IDatabaseQuery1*, GameCore::AI::TriggeredTreeInfo&, bool) const@plt>
    0x26e611a: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e611e: mov    rax,QWORD PTR [rdi]
    0x26e6121: call   QWORD PTR [rax+0x20]
    0x26e6124: mov    rdi,QWORD PTR [rbx+0x10]
    0x26e6128: test   al,al
    0x26e612a: jne    26e6070
    0x26e6130: mov    rax,QWORD PTR [rdi]
    0x26e6133: call   QWORD PTR [rax+0x38]
    0x26e6136: add    rsp,0x8
    0x26e613a: pop    rbx
    0x26e613b: pop    r12
    0x26e613d: pop    r13
    0x26e613f: pop    r14
    0x26e6141: pop    r15
    0x26e6143: pop    rbp
    0x26e6144: ret
    */
    xp2::unimplemented(0x26e5fe0);
}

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

// XP2 pending 0x203b170
template<> void Handler<bool>::ExecuteAgendaQuery(LIST& list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap) {
    /* XP2 assembly
    0x203b170: push   rbp
    0x203b171: push   r15
    0x203b173: push   r14
    0x203b175: push   r13
    0x203b177: push   r12
    0x203b179: push   rbx
    0x203b17a: push   rax
    0x203b17b: mov    r13d,ecx
    0x203b17e: mov    ebp,edx
    0x203b180: mov    r14,rsi
    0x203b183: mov    rbx,rdi
    0x203b186: cmp    ebp,0xffffffff
    0x203b189: je     203b2c6
    0x203b18f: mov    rax,QWORD PTR [rbx+0x10]
    0x203b193: test   rax,rax
    0x203b196: je     203b2c6
    0x203b19c: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x203b1a1: mov    rdi,rax
    0x203b1a4: mov    esi,ebp
    0x203b1a6: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x203b1ab: mov    rdi,rax
    0x203b1ae: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x203b1b3: mov    rbp,rax
    0x203b1b6: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b1ba: mov    rax,QWORD PTR [rdi]
    0x203b1bd: call   QWORD PTR [rax+0x38]
    0x203b1c0: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b1c4: mov    rax,QWORD PTR [rdi]
    0x203b1c7: mov    esi,0x1
    0x203b1cc: mov    ecx,0xffffffff
    0x203b1d1: mov    rdx,rbp
    0x203b1d4: call   QWORD PTR [rax+0x90]
    0x203b1da: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b1de: mov    rax,QWORD PTR [rdi]
    0x203b1e1: call   QWORD PTR [rax+0x20]
    0x203b1e4: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b1e8: test   al,al
    0x203b1ea: je     203b2c0
    0x203b1f0: lea    r15,[rbx+0x50]
    0x203b1f4: lea    r12,[rbx+0xe0]
    0x203b1fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x203b200: mov    rax,QWORD PTR [rdi]
    0x203b203: mov    esi,0x6
    0x203b208: call   QWORD PTR [rax+0xd0]
    0x203b20e: cmp    eax,0x5
    0x203b211: je     203b231
    0x203b213: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b217: mov    rax,QWORD PTR [rdi]
    0x203b21a: mov    esi,0x6
    0x203b21f: call   QWORD PTR [rax+0xf8]
    0x203b225: add    eax,0xffffffff
    0x203b228: cmp    eax,r13d
    0x203b22b: jg     203b2c6
    0x203b231: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b235: mov    rax,QWORD PTR [rdi]
    0x203b238: mov    esi,0x7
    0x203b23d: call   QWORD PTR [rax+0xd0]
    0x203b243: cmp    eax,0x5
    0x203b246: je     203b25f
    0x203b248: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b24c: mov    rax,QWORD PTR [rdi]
    0x203b24f: mov    esi,0x7
    0x203b254: call   QWORD PTR [rax+0xf8]
    0x203b25a: cmp    eax,r13d
    0x203b25d: jle    203b2c6
    0x203b25f: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b263: mov    rax,QWORD PTR [rdi]
    0x203b266: xor    esi,esi
    0x203b268: call   QWORD PTR [rax+0xf8]
    0x203b26e: test   eax,eax
    0x203b270: jle    203b2aa
    0x203b272: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b276: mov    rax,QWORD PTR [rdi]
    0x203b279: xor    esi,esi
    0x203b27b: call   QWORD PTR [rax+0xf8]
    0x203b281: mov    rdi,r15
    0x203b284: mov    esi,eax
    0x203b286: call   1ebfdb0 <std::__1::function<int (int)>::operator()(int) const@plt>
    0x203b28b: mov    rbp,QWORD PTR [rbx+0x10]
    0x203b28f: movsxd rsi,eax
    0x203b292: mov    rdi,r14
    0x203b295: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x203b29a: xor    ecx,ecx
    0x203b29c: mov    rdi,r12
    0x203b29f: mov    rsi,rbp
    0x203b2a2: mov    rdx,rax
    0x203b2a5: call   1e1f4f0 <std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>::operator()(Database::IDatabaseQuery1*, bool&, bool) const@plt>
    0x203b2aa: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b2ae: mov    rax,QWORD PTR [rdi]
    0x203b2b1: call   QWORD PTR [rax+0x20]
    0x203b2b4: mov    rdi,QWORD PTR [rbx+0x10]
    0x203b2b8: test   al,al
    0x203b2ba: jne    203b200
    0x203b2c0: mov    rax,QWORD PTR [rdi]
    0x203b2c3: call   QWORD PTR [rax+0x38]
    0x203b2c6: add    rsp,0x8
    0x203b2ca: pop    rbx
    0x203b2cb: pop    r12
    0x203b2cd: pop    r13
    0x203b2cf: pop    r14
    0x203b2d1: pop    r15
    0x203b2d3: pop    rbp
    0x203b2d4: ret
    */
    xp2::unimplemented(0x203b170);
}

// XP2 pending 0x2102170
template<> template<> void Handler<bool>::Initialize<Definition::DefinitionCollectionWithTypeIndex<Definition::Civic>>(const char* itemTable, const char* itemColumn, const bool&& defaultVal, const Definition::DefinitionCollectionWithTypeIndex<Definition::Civic>& repository, LISTFUNC&& list) {
    /* XP2 assembly
    0x2102170: push   rbp
    0x2102171: push   r15
    0x2102173: push   r14
    0x2102175: push   r13
    0x2102177: push   r12
    0x2102179: push   rbx
    0x210217a: push   rax
    0x210217b: mov    r14,r9
    0x210217e: mov    r15,r8
    0x2102181: mov    r12,rcx
    0x2102184: mov    rbp,rdx
    0x2102187: mov    r13,rsi
    0x210218a: mov    rbx,rdi
    0x210218d: mov    rdi,rsp
    0x2102190: mov    rcx,r13
    0x2102193: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2102198: mov    rax,QWORD PTR [rsp]
    0x210219c: mov    QWORD PTR [rsp],0x0
    0x21021a4: mov    rdi,QWORD PTR [rbx]
    0x21021a7: mov    QWORD PTR [rbx],rax
    0x21021aa: test   rdi,rdi
    0x21021ad: je     21021b4
    0x21021af: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21021b4: mov    rdi,QWORD PTR [rsp]
    0x21021b8: mov    QWORD PTR [rsp],0x0
    0x21021c0: test   rdi,rdi
    0x21021c3: je     21021ca
    0x21021c5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21021ca: mov    rdi,rsp
    0x21021cd: mov    rsi,r13
    0x21021d0: mov    rdx,rbp
    0x21021d3: mov    rcx,r13
    0x21021d6: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x21021db: mov    rax,QWORD PTR [rsp]
    0x21021df: mov    QWORD PTR [rsp],0x0
    0x21021e7: mov    rdi,QWORD PTR [rbx+0x8]
    0x21021eb: mov    QWORD PTR [rbx+0x8],rax
    0x21021ef: test   rdi,rdi
    0x21021f2: je     21021f9
    0x21021f4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21021f9: mov    rdi,QWORD PTR [rsp]
    0x21021fd: mov    QWORD PTR [rsp],0x0
    0x2102205: test   rdi,rdi
    0x2102208: je     210220f
    0x210220a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210220f: mov    rdi,rsp
    0x2102212: mov    rsi,r13
    0x2102215: mov    rdx,rbp
    0x2102218: mov    rcx,r13
    0x210221b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2102220: mov    rax,QWORD PTR [rsp]
    0x2102224: mov    QWORD PTR [rsp],0x0
    0x210222c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102230: mov    QWORD PTR [rbx+0x10],rax
    0x2102234: test   rdi,rdi
    0x2102237: je     210223e
    0x2102239: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210223e: mov    rdi,QWORD PTR [rsp]
    0x2102242: mov    QWORD PTR [rsp],0x0
    0x210224a: test   rdi,rdi
    0x210224d: je     2102254
    0x210224f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102254: mov    rdi,rsp
    0x2102257: mov    rsi,r13
    0x210225a: mov    rdx,rbp
    0x210225d: mov    rcx,r13
    0x2102260: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2102265: mov    rax,QWORD PTR [rsp]
    0x2102269: mov    QWORD PTR [rsp],0x0
    0x2102271: mov    rdi,QWORD PTR [rbx+0x18]
    0x2102275: mov    QWORD PTR [rbx+0x18],rax
    0x2102279: test   rdi,rdi
    0x210227c: je     2102283
    0x210227e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102283: mov    rdi,QWORD PTR [rsp]
    0x2102287: mov    QWORD PTR [rsp],0x0
    0x210228f: test   rdi,rdi
    0x2102292: je     2102299
    0x2102294: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102299: mov    al,BYTE PTR [r12]
    0x210229d: mov    BYTE PTR [rbx+0x140],al
    0x21022a3: mov    rdi,rbx
    0x21022a6: sub    rdi,0xffffffffffffff80
    0x21022aa: mov    rsi,rsp
    0x21022ad: call   1ee6910 <std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x21022b2: lea    rdi,[rbx+0xb0]
    0x21022b9: mov    rsi,rsp
    0x21022bc: call   1f38630 <std::__1::function<bool (Database::IDatabaseQuery1*)>& std::__1::function<bool (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x21022c1: lea    rdi,[rbx+0xe0]
    0x21022c8: mov    rsi,rsp
    0x21022cb: call   1ef0c00 <std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, bool&, bool)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, bool&, bool)#1}&&)@plt>
    0x21022d0: mov    QWORD PTR [rsp],r15
    0x21022d4: lea    rdi,[rbx+0x20]
    0x21022d8: mov    rsi,rsp
    0x21022db: call   1e38450 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x21022e0: mov    QWORD PTR [rsp],r15
    0x21022e4: lea    rdi,[rbx+0x50]
    0x21022e8: mov    rsi,rsp
    0x21022eb: call   1eea900 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x21022f0: add    rbx,0x110
    0x21022f7: mov    rdi,rbx
    0x21022fa: mov    rsi,r14
    0x21022fd: call   1e5ca50 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2102302: add    rsp,0x8
    0x2102306: pop    rbx
    0x2102307: pop    r12
    0x2102309: pop    r13
    0x210230b: pop    r14
    0x210230d: pop    r15
    0x210230f: pop    rbp
    0x2102310: ret
    */
    xp2::unimplemented(0x2102170);
}

// XP2 pending 0x2102340
template<> template<> void Handler<bool>::Initialize<Definition::DefinitionCollectionWithTypeIndex<Definition::Policy>>(const char* itemTable, const char* itemColumn, const bool&& defaultVal, const Definition::DefinitionCollectionWithTypeIndex<Definition::Policy>& repository, LISTFUNC&& list) {
    /* XP2 assembly
    0x2102340: push   rbp
    0x2102341: push   r15
    0x2102343: push   r14
    0x2102345: push   r13
    0x2102347: push   r12
    0x2102349: push   rbx
    0x210234a: push   rax
    0x210234b: mov    r14,r9
    0x210234e: mov    r15,r8
    0x2102351: mov    r12,rcx
    0x2102354: mov    rbp,rdx
    0x2102357: mov    r13,rsi
    0x210235a: mov    rbx,rdi
    0x210235d: mov    rdi,rsp
    0x2102360: mov    rcx,r13
    0x2102363: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2102368: mov    rax,QWORD PTR [rsp]
    0x210236c: mov    QWORD PTR [rsp],0x0
    0x2102374: mov    rdi,QWORD PTR [rbx]
    0x2102377: mov    QWORD PTR [rbx],rax
    0x210237a: test   rdi,rdi
    0x210237d: je     2102384
    0x210237f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102384: mov    rdi,QWORD PTR [rsp]
    0x2102388: mov    QWORD PTR [rsp],0x0
    0x2102390: test   rdi,rdi
    0x2102393: je     210239a
    0x2102395: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210239a: mov    rdi,rsp
    0x210239d: mov    rsi,r13
    0x21023a0: mov    rdx,rbp
    0x21023a3: mov    rcx,r13
    0x21023a6: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x21023ab: mov    rax,QWORD PTR [rsp]
    0x21023af: mov    QWORD PTR [rsp],0x0
    0x21023b7: mov    rdi,QWORD PTR [rbx+0x8]
    0x21023bb: mov    QWORD PTR [rbx+0x8],rax
    0x21023bf: test   rdi,rdi
    0x21023c2: je     21023c9
    0x21023c4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21023c9: mov    rdi,QWORD PTR [rsp]
    0x21023cd: mov    QWORD PTR [rsp],0x0
    0x21023d5: test   rdi,rdi
    0x21023d8: je     21023df
    0x21023da: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21023df: mov    rdi,rsp
    0x21023e2: mov    rsi,r13
    0x21023e5: mov    rdx,rbp
    0x21023e8: mov    rcx,r13
    0x21023eb: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x21023f0: mov    rax,QWORD PTR [rsp]
    0x21023f4: mov    QWORD PTR [rsp],0x0
    0x21023fc: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102400: mov    QWORD PTR [rbx+0x10],rax
    0x2102404: test   rdi,rdi
    0x2102407: je     210240e
    0x2102409: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210240e: mov    rdi,QWORD PTR [rsp]
    0x2102412: mov    QWORD PTR [rsp],0x0
    0x210241a: test   rdi,rdi
    0x210241d: je     2102424
    0x210241f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102424: mov    rdi,rsp
    0x2102427: mov    rsi,r13
    0x210242a: mov    rdx,rbp
    0x210242d: mov    rcx,r13
    0x2102430: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2102435: mov    rax,QWORD PTR [rsp]
    0x2102439: mov    QWORD PTR [rsp],0x0
    0x2102441: mov    rdi,QWORD PTR [rbx+0x18]
    0x2102445: mov    QWORD PTR [rbx+0x18],rax
    0x2102449: test   rdi,rdi
    0x210244c: je     2102453
    0x210244e: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102453: mov    rdi,QWORD PTR [rsp]
    0x2102457: mov    QWORD PTR [rsp],0x0
    0x210245f: test   rdi,rdi
    0x2102462: je     2102469
    0x2102464: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102469: mov    al,BYTE PTR [r12]
    0x210246d: mov    BYTE PTR [rbx+0x140],al
    0x2102473: mov    rdi,rbx
    0x2102476: sub    rdi,0xffffffffffffff80
    0x210247a: mov    rsi,rsp
    0x210247d: call   1e75a70 <std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2102482: lea    rdi,[rbx+0xb0]
    0x2102489: mov    rsi,rsp
    0x210248c: call   1f2e350 <std::__1::function<bool (Database::IDatabaseQuery1*)>& std::__1::function<bool (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2102491: lea    rdi,[rbx+0xe0]
    0x2102498: mov    rsi,rsp
    0x210249b: call   1e50830 <std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, bool&, bool)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, bool&, bool)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, bool&, bool)#1}&&)@plt>
    0x21024a0: mov    QWORD PTR [rsp],r15
    0x21024a4: lea    rdi,[rbx+0x20]
    0x21024a8: mov    rsi,rsp
    0x21024ab: call   1f3c920 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x21024b0: mov    QWORD PTR [rsp],r15
    0x21024b4: lea    rdi,[rbx+0x50]
    0x21024b8: mov    rsi,rsp
    0x21024bb: call   1f7b9f0 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x21024c0: add    rbx,0x110
    0x21024c7: mov    rdi,rbx
    0x21024ca: mov    rsi,r14
    0x21024cd: call   1e5ca50 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x21024d2: add    rsp,0x8
    0x21024d6: pop    rbx
    0x21024d7: pop    r12
    0x21024d9: pop    r13
    0x21024db: pop    r14
    0x21024dd: pop    r15
    0x21024df: pop    rbp
    0x21024e0: ret
    */
    xp2::unimplemented(0x2102340);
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

// XP2 pending 0x2101fc0
template<> template<> void Handler<int>::Initialize<Definition::DefinitionCollectionWithTypeIndex<Definition::Agenda>>(const char* itemTable, const char* itemColumn, const int&& defaultVal, const Definition::DefinitionCollectionWithTypeIndex<Definition::Agenda>& repository, LISTFUNC&& list) {
    /* XP2 assembly
    0x2101fc0: push   rbp
    0x2101fc1: push   r15
    0x2101fc3: push   r14
    0x2101fc5: push   r13
    0x2101fc7: push   r12
    0x2101fc9: push   rbx
    0x2101fca: push   rax
    0x2101fcb: mov    r14,r9
    0x2101fce: mov    r15,r8
    0x2101fd1: mov    r12,rcx
    0x2101fd4: mov    rbp,rdx
    0x2101fd7: mov    r13,rsi
    0x2101fda: mov    rbx,rdi
    0x2101fdd: mov    rdi,rsp
    0x2101fe0: mov    rcx,r13
    0x2101fe3: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x2101fe8: mov    rax,QWORD PTR [rsp]
    0x2101fec: mov    QWORD PTR [rsp],0x0
    0x2101ff4: mov    rdi,QWORD PTR [rbx]
    0x2101ff7: mov    QWORD PTR [rbx],rax
    0x2101ffa: test   rdi,rdi
    0x2101ffd: je     2102004
    0x2101fff: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102004: mov    rdi,QWORD PTR [rsp]
    0x2102008: mov    QWORD PTR [rsp],0x0
    0x2102010: test   rdi,rdi
    0x2102013: je     210201a
    0x2102015: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210201a: mov    rdi,rsp
    0x210201d: mov    rsi,r13
    0x2102020: mov    rdx,rbp
    0x2102023: mov    rcx,r13
    0x2102026: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x210202b: mov    rax,QWORD PTR [rsp]
    0x210202f: mov    QWORD PTR [rsp],0x0
    0x2102037: mov    rdi,QWORD PTR [rbx+0x8]
    0x210203b: mov    QWORD PTR [rbx+0x8],rax
    0x210203f: test   rdi,rdi
    0x2102042: je     2102049
    0x2102044: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102049: mov    rdi,QWORD PTR [rsp]
    0x210204d: mov    QWORD PTR [rsp],0x0
    0x2102055: test   rdi,rdi
    0x2102058: je     210205f
    0x210205a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210205f: mov    rdi,rsp
    0x2102062: mov    rsi,r13
    0x2102065: mov    rdx,rbp
    0x2102068: mov    rcx,r13
    0x210206b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2102070: mov    rax,QWORD PTR [rsp]
    0x2102074: mov    QWORD PTR [rsp],0x0
    0x210207c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102080: mov    QWORD PTR [rbx+0x10],rax
    0x2102084: test   rdi,rdi
    0x2102087: je     210208e
    0x2102089: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210208e: mov    rdi,QWORD PTR [rsp]
    0x2102092: mov    QWORD PTR [rsp],0x0
    0x210209a: test   rdi,rdi
    0x210209d: je     21020a4
    0x210209f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21020a4: mov    rdi,rsp
    0x21020a7: mov    rsi,r13
    0x21020aa: mov    rdx,rbp
    0x21020ad: mov    rcx,r13
    0x21020b0: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x21020b5: mov    rax,QWORD PTR [rsp]
    0x21020b9: mov    QWORD PTR [rsp],0x0
    0x21020c1: mov    rdi,QWORD PTR [rbx+0x18]
    0x21020c5: mov    QWORD PTR [rbx+0x18],rax
    0x21020c9: test   rdi,rdi
    0x21020cc: je     21020d3
    0x21020ce: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21020d3: mov    rdi,QWORD PTR [rsp]
    0x21020d7: mov    QWORD PTR [rsp],0x0
    0x21020df: test   rdi,rdi
    0x21020e2: je     21020e9
    0x21020e4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21020e9: mov    eax,DWORD PTR [r12]
    0x21020ed: mov    DWORD PTR [rbx+0x140],eax
    0x21020f3: mov    rdi,rbx
    0x21020f6: sub    rdi,0xffffffffffffff80
    0x21020fa: mov    rsi,rsp
    0x21020fd: call   1eda580 <std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2102102: lea    rdi,[rbx+0xb0]
    0x2102109: mov    rsi,rsp
    0x210210c: call   1e4f9b0 <std::__1::function<int (Database::IDatabaseQuery1*)>& std::__1::function<int (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2102111: lea    rdi,[rbx+0xe0]
    0x2102118: mov    rsi,rsp
    0x210211b: call   1e391d0 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}&&)@plt>
    0x2102120: mov    QWORD PTR [rsp],r15
    0x2102124: lea    rdi,[rbx+0x20]
    0x2102128: mov    rsi,rsp
    0x210212b: call   1ebb920 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2102130: mov    QWORD PTR [rsp],r15
    0x2102134: lea    rdi,[rbx+0x50]
    0x2102138: mov    rsi,rsp
    0x210213b: call   1f722a0 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2102140: add    rbx,0x110
    0x2102147: mov    rdi,rbx
    0x210214a: mov    rsi,r14
    0x210214d: call   1f09370 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2102152: add    rsp,0x8
    0x2102156: pop    rbx
    0x2102157: pop    r12
    0x2102159: pop    r13
    0x210215b: pop    r14
    0x210215d: pop    r15
    0x210215f: pop    rbp
    0x2102160: ret
    */
    xp2::unimplemented(0x2101fc0);
}

// XP2 pending 0x21026a0
template<> template<> void Handler<int>::Initialize<Definition::DefinitionCollectionWithTypeIndex<Definition::SavingType>>(const char* itemTable, const char* itemColumn, const int&& defaultVal, const Definition::DefinitionCollectionWithTypeIndex<Definition::SavingType>& repository, LISTFUNC&& list) {
    /* XP2 assembly
    0x21026a0: push   rbp
    0x21026a1: push   r15
    0x21026a3: push   r14
    0x21026a5: push   r13
    0x21026a7: push   r12
    0x21026a9: push   rbx
    0x21026aa: push   rax
    0x21026ab: mov    r14,r9
    0x21026ae: mov    r15,r8
    0x21026b1: mov    r12,rcx
    0x21026b4: mov    rbp,rdx
    0x21026b7: mov    r13,rsi
    0x21026ba: mov    rbx,rdi
    0x21026bd: mov    rdi,rsp
    0x21026c0: mov    rcx,r13
    0x21026c3: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x21026c8: mov    rax,QWORD PTR [rsp]
    0x21026cc: mov    QWORD PTR [rsp],0x0
    0x21026d4: mov    rdi,QWORD PTR [rbx]
    0x21026d7: mov    QWORD PTR [rbx],rax
    0x21026da: test   rdi,rdi
    0x21026dd: je     21026e4
    0x21026df: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21026e4: mov    rdi,QWORD PTR [rsp]
    0x21026e8: mov    QWORD PTR [rsp],0x0
    0x21026f0: test   rdi,rdi
    0x21026f3: je     21026fa
    0x21026f5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21026fa: mov    rdi,rsp
    0x21026fd: mov    rsi,r13
    0x2102700: mov    rdx,rbp
    0x2102703: mov    rcx,r13
    0x2102706: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x210270b: mov    rax,QWORD PTR [rsp]
    0x210270f: mov    QWORD PTR [rsp],0x0
    0x2102717: mov    rdi,QWORD PTR [rbx+0x8]
    0x210271b: mov    QWORD PTR [rbx+0x8],rax
    0x210271f: test   rdi,rdi
    0x2102722: je     2102729
    0x2102724: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102729: mov    rdi,QWORD PTR [rsp]
    0x210272d: mov    QWORD PTR [rsp],0x0
    0x2102735: test   rdi,rdi
    0x2102738: je     210273f
    0x210273a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210273f: mov    rdi,rsp
    0x2102742: mov    rsi,r13
    0x2102745: mov    rdx,rbp
    0x2102748: mov    rcx,r13
    0x210274b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2102750: mov    rax,QWORD PTR [rsp]
    0x2102754: mov    QWORD PTR [rsp],0x0
    0x210275c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2102760: mov    QWORD PTR [rbx+0x10],rax
    0x2102764: test   rdi,rdi
    0x2102767: je     210276e
    0x2102769: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x210276e: mov    rdi,QWORD PTR [rsp]
    0x2102772: mov    QWORD PTR [rsp],0x0
    0x210277a: test   rdi,rdi
    0x210277d: je     2102784
    0x210277f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2102784: mov    rdi,rsp
    0x2102787: mov    rsi,r13
    0x210278a: mov    rdx,rbp
    0x210278d: mov    rcx,r13
    0x2102790: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2102795: mov    rax,QWORD PTR [rsp]
    0x2102799: mov    QWORD PTR [rsp],0x0
    0x21027a1: mov    rdi,QWORD PTR [rbx+0x18]
    0x21027a5: mov    QWORD PTR [rbx+0x18],rax
    0x21027a9: test   rdi,rdi
    0x21027ac: je     21027b3
    0x21027ae: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21027b3: mov    rdi,QWORD PTR [rsp]
    0x21027b7: mov    QWORD PTR [rsp],0x0
    0x21027bf: test   rdi,rdi
    0x21027c2: je     21027c9
    0x21027c4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21027c9: mov    eax,DWORD PTR [r12]
    0x21027cd: mov    DWORD PTR [rbx+0x140],eax
    0x21027d3: mov    rdi,rbx
    0x21027d6: sub    rdi,0xffffffffffffff80
    0x21027da: mov    rsi,rsp
    0x21027dd: call   1f722d0 <std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x21027e2: lea    rdi,[rbx+0xb0]
    0x21027e9: mov    rsi,rsp
    0x21027ec: call   1f56d70 <std::__1::function<int (Database::IDatabaseQuery1*)>& std::__1::function<int (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x21027f1: lea    rdi,[rbx+0xe0]
    0x21027f8: mov    rsi,rsp
    0x21027fb: call   1f27180 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}&&)@plt>
    0x2102800: mov    QWORD PTR [rsp],r15
    0x2102804: lea    rdi,[rbx+0x20]
    0x2102808: mov    rsi,rsp
    0x210280b: call   1e346e0 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2102810: mov    QWORD PTR [rsp],r15
    0x2102814: lea    rdi,[rbx+0x50]
    0x2102818: mov    rsi,rsp
    0x210281b: call   1f1e9c0 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2102820: add    rbx,0x110
    0x2102827: mov    rdi,rbx
    0x210282a: mov    rsi,r14
    0x210282d: call   1f09370 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2102832: add    rsp,0x8
    0x2102836: pop    rbx
    0x2102837: pop    r12
    0x2102839: pop    r13
    0x210283b: pop    r14
    0x210283d: pop    r15
    0x210283f: pop    rbp
    0x2102840: ret
    */
    xp2::unimplemented(0x21026a0);
}

// XP2 pending 0x21039b0
template<> template<> void Handler<int>::Initialize<Definition::DefinitionCollectionWithTypeIndex<Definition::Unit>>(const char* itemTable, const char* itemColumn, const int&& defaultVal, const Definition::DefinitionCollectionWithTypeIndex<Definition::Unit>& repository, LISTFUNC&& list) {
    /* XP2 assembly
    0x21039b0: push   rbp
    0x21039b1: push   r15
    0x21039b3: push   r14
    0x21039b5: push   r13
    0x21039b7: push   r12
    0x21039b9: push   rbx
    0x21039ba: push   rax
    0x21039bb: mov    r14,r9
    0x21039be: mov    r15,r8
    0x21039c1: mov    r12,rcx
    0x21039c4: mov    rbp,rdx
    0x21039c7: mov    r13,rsi
    0x21039ca: mov    rbx,rdi
    0x21039cd: mov    rdi,rsp
    0x21039d0: mov    rcx,r13
    0x21039d3: call   1f4ead0 <GameCore::AI::Lists::Factory::MakeLeaderQuery(char const*, char const*, char const*)@plt>
    0x21039d8: mov    rax,QWORD PTR [rsp]
    0x21039dc: mov    QWORD PTR [rsp],0x0
    0x21039e4: mov    rdi,QWORD PTR [rbx]
    0x21039e7: mov    QWORD PTR [rbx],rax
    0x21039ea: test   rdi,rdi
    0x21039ed: je     21039f4
    0x21039ef: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x21039f4: mov    rdi,QWORD PTR [rsp]
    0x21039f8: mov    QWORD PTR [rsp],0x0
    0x2103a00: test   rdi,rdi
    0x2103a03: je     2103a0a
    0x2103a05: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103a0a: mov    rdi,rsp
    0x2103a0d: mov    rsi,r13
    0x2103a10: mov    rdx,rbp
    0x2103a13: mov    rcx,r13
    0x2103a16: call   1ed6eb0 <GameCore::AI::Lists::Factory::MakeCivilizationQuery(char const*, char const*, char const*)@plt>
    0x2103a1b: mov    rax,QWORD PTR [rsp]
    0x2103a1f: mov    QWORD PTR [rsp],0x0
    0x2103a27: mov    rdi,QWORD PTR [rbx+0x8]
    0x2103a2b: mov    QWORD PTR [rbx+0x8],rax
    0x2103a2f: test   rdi,rdi
    0x2103a32: je     2103a39
    0x2103a34: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103a39: mov    rdi,QWORD PTR [rsp]
    0x2103a3d: mov    QWORD PTR [rsp],0x0
    0x2103a45: test   rdi,rdi
    0x2103a48: je     2103a4f
    0x2103a4a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103a4f: mov    rdi,rsp
    0x2103a52: mov    rsi,r13
    0x2103a55: mov    rdx,rbp
    0x2103a58: mov    rcx,r13
    0x2103a5b: call   1e88ff0 <GameCore::AI::Lists::Factory::MakeAgendaQuery(char const*, char const*, char const*)@plt>
    0x2103a60: mov    rax,QWORD PTR [rsp]
    0x2103a64: mov    QWORD PTR [rsp],0x0
    0x2103a6c: mov    rdi,QWORD PTR [rbx+0x10]
    0x2103a70: mov    QWORD PTR [rbx+0x10],rax
    0x2103a74: test   rdi,rdi
    0x2103a77: je     2103a7e
    0x2103a79: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103a7e: mov    rdi,QWORD PTR [rsp]
    0x2103a82: mov    QWORD PTR [rsp],0x0
    0x2103a8a: test   rdi,rdi
    0x2103a8d: je     2103a94
    0x2103a8f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103a94: mov    rdi,rsp
    0x2103a97: mov    rsi,r13
    0x2103a9a: mov    rdx,rbp
    0x2103a9d: mov    rcx,r13
    0x2103aa0: call   1e9b210 <GameCore::AI::Lists::Factory::MakeListQuery(char const*, char const*, char const*)@plt>
    0x2103aa5: mov    rax,QWORD PTR [rsp]
    0x2103aa9: mov    QWORD PTR [rsp],0x0
    0x2103ab1: mov    rdi,QWORD PTR [rbx+0x18]
    0x2103ab5: mov    QWORD PTR [rbx+0x18],rax
    0x2103ab9: test   rdi,rdi
    0x2103abc: je     2103ac3
    0x2103abe: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103ac3: mov    rdi,QWORD PTR [rsp]
    0x2103ac7: mov    QWORD PTR [rsp],0x0
    0x2103acf: test   rdi,rdi
    0x2103ad2: je     2103ad9
    0x2103ad4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2103ad9: mov    eax,DWORD PTR [r12]
    0x2103add: mov    DWORD PTR [rbx+0x140],eax
    0x2103ae3: mov    rdi,rbx
    0x2103ae6: sub    rdi,0xffffffffffffff80
    0x2103aea: mov    rsi,rsp
    0x2103aed: call   1f11570 <std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>& std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)#1}&&)@plt>
    0x2103af2: lea    rdi,[rbx+0xb0]
    0x2103af9: mov    rsi,rsp
    0x2103afc: call   1e5c610 <std::__1::function<int (Database::IDatabaseQuery1*)>& std::__1::function<int (Database::IDatabaseQuery1*)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*)#1}&&)@plt>
    0x2103b01: lea    rdi,[rbx+0xe0]
    0x2103b08: mov    rsi,rsp
    0x2103b0b: call   1ef7ed0 <std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>& std::__1::function<void (Database::IDatabaseQuery1*, int&, bool)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(Database::IDatabaseQuery1*, int&, bool)#1}&&)@plt>
    0x2103b10: mov    QWORD PTR [rsp],r15
    0x2103b14: lea    rdi,[rbx+0x20]
    0x2103b18: mov    rsi,rsp
    0x2103b1b: call   1e0aae0 <std::__1::function<int ()>& std::__1::function<int ()>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda()#1}&&)@plt>
    0x2103b20: mov    QWORD PTR [rsp],r15
    0x2103b24: lea    rdi,[rbx+0x50]
    0x2103b28: mov    rsi,rsp
    0x2103b2b: call   1eead40 <std::__1::function<int (int)>& std::__1::function<int (int)>::operator=<GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}, void>(GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)::{lambda(int)#1}&&)@plt>
    0x2103b30: add    rbx,0x110
    0x2103b37: mov    rdi,rbx
    0x2103b3a: mov    rsi,r14
    0x2103b3d: call   1f09370 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::operator=(std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)> const&)@plt>
    0x2103b42: add    rsp,0x8
    0x2103b46: pop    rbx
    0x2103b47: pop    r12
    0x2103b49: pop    r13
    0x2103b4b: pop    r14
    0x2103b4d: pop    r15
    0x2103b4f: pop    rbp
    0x2103b50: ret
    */
    xp2::unimplemented(0x21039b0);
}

} // namespace GameCore::AI::Lists
