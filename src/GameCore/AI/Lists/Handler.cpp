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

// Linux XP2 RVA 0x2127350 0x1fcc660 0x203b170 0x2126830 0x1fe4530 0x203b2e0 0x26e5fe0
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
