#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Lists {

template<> class Handler<xp2::Type<"FixedPointT<8>">> {
public:
    // XP2 declaration 0x21011c0
    Handler();
    // XP2 declaration 0x21014a0
    ~Handler();
    // XP2 declaration 0x2102a20
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>">);
    // XP2 declaration 0x2102bf0
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>">);
    // XP2 declaration 0x2102da0
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>">);
    // XP2 declaration 0x2102f50
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>">);
    // XP2 declaration 0x2103100
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(const char * itemTable, const char * itemColumn, const char * systemName, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const char * systemName, const GameCore::FixedPoint && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>">);
    // XP2 declaration 0x2103ea0
    void Uninitialize();
    // XP2 declaration 0x2127350
    // DWARF: void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<FixedPointT<8> >::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    void ExecuteAgendaQuery(xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >::LIST"> & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x21274d0
    // DWARF: void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<FixedPointT<8> >::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    void ExecuteLeaderQuery(xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >::LIST"> & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x21dd620
    void AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue);
private:
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_leaderQuery;  // 0x0
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_civilizationQuery;  // 0x8
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_agendaQuery;  // 0x10
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_listQuery;  // 0x18
    xp2::Type<"std::__1::function<int ()>"> m_countFcn;  // 0x20
    xp2::Type<"std::__1::function<int (int)>"> m_indexFcn;  // 0x50
    xp2::Type<"std::__1::function<void (Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > &)>"> m_listInitializationFcn;  // 0x80
    xp2::Type<"std::__1::function<FixedPointT<8> (Database::IDatabaseQuery1 *)>"> m_primaryValueFcn;  // 0xb0
    xp2::Type<"std::__1::function<void (Database::IDatabaseQuery1 *, FixedPointT<8> &, bool)>"> m_modValueFcn;  // 0xe0
    xp2::Type<"std::__1::function<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>"> m_listRetrievalFcn;  // 0x110
    xp2::Type<"FixedPointT<8>"> m_defaultValue;  // 0x140
};

template<> class Handler<xp2::Type<"GameCore::AI::BoostSupport">> {
public:
    // XP2 declaration 0x1fcc350
    // DWARF: void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    void ExecuteLeaderQuery(xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::LIST"> & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x1fcc660
    // DWARF: void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    void ExecuteAgendaQuery(xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::LIST"> & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x2100f10
    Handler();
    // XP2 declaration 0x2101690
    ~Handler();
    // XP2 declaration 0x2103e00
    void Uninitialize();
    // XP2 declaration 0x21139f0
    static int GetIndexRow(Database::IDatabaseQuery1 * query);
private:
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_leaderQuery;  // 0x0
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_civilizationQuery;  // 0x8
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_agendaQuery;  // 0x10
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_listQuery;  // 0x18
    xp2::Type<"std::__1::function<int ()>"> m_countFcn;  // 0x20
    xp2::Type<"std::__1::function<int (int)>"> m_indexFcn;  // 0x50
    xp2::Type<"std::__1::function<void (Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> > &)>"> m_listInitializationFcn;  // 0x80
    xp2::Type<"std::__1::function<GameCore::AI::BoostSupport (Database::IDatabaseQuery1 *)>"> m_primaryValueFcn;  // 0xb0
    xp2::Type<"std::__1::function<void (Database::IDatabaseQuery1 *, GameCore::AI::BoostSupport &, bool)>"> m_modValueFcn;  // 0xe0
    xp2::Type<"std::__1::function<Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>"> m_listRetrievalFcn;  // 0x110
    xp2::Type<"GameCore::AI::BoostSupport"> m_defaultValue;  // 0x140
};

template<> class Handler<xp2::Type<"GameCore::AI::CitySiteEvaluation">> {
public:
    // XP2 declaration 0x2101090
    Handler();
    // XP2 declaration 0x2101540
    ~Handler();
    // XP2 declaration 0x2126580
    // DWARF: void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    void ExecuteLeaderQuery(xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::LIST"> & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x2126830
    // DWARF: void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    void ExecuteAgendaQuery(xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::LIST"> & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x21dd7b0
    void AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue);
private:
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_leaderQuery;  // 0x0
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_civilizationQuery;  // 0x8
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_agendaQuery;  // 0x10
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_listQuery;  // 0x18
    xp2::Type<"std::__1::function<int ()>"> m_countFcn;  // 0x20
    xp2::Type<"std::__1::function<int (int)>"> m_indexFcn;  // 0x50
    xp2::Type<"std::__1::function<void (Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1, 0> > &)>"> m_listInitializationFcn;  // 0x80
    xp2::Type<"std::__1::function<GameCore::AI::CitySiteEvaluation (Database::IDatabaseQuery1 *)>"> m_primaryValueFcn;  // 0xb0
    xp2::Type<"std::__1::function<void (Database::IDatabaseQuery1 *, GameCore::AI::CitySiteEvaluation &, bool)>"> m_modValueFcn;  // 0xe0
    xp2::Type<"std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>"> m_listRetrievalFcn;  // 0x110
    xp2::Type<"GameCore::AI::CitySiteEvaluation"> m_defaultValue;  // 0x140
};

template<> class Handler<xp2::Type<"GameCore::AI::DiplomaticPreference">> {
public:
    // XP2 declaration 0x206e330
    // DWARF: void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    void ExecuteLeaderQuery(xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::LIST"> & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x206ee80
    // DWARF: void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    void ExecuteAgendaQuery(xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::LIST"> & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x2101040
    Handler();
    // XP2 declaration 0x21015f0
    ~Handler();
private:
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_leaderQuery;  // 0x0
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_civilizationQuery;  // 0x8
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_agendaQuery;  // 0x10
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_listQuery;  // 0x18
    xp2::Type<"std::__1::function<int ()>"> m_countFcn;  // 0x20
    xp2::Type<"std::__1::function<int (int)>"> m_indexFcn;  // 0x50
    xp2::Type<"std::__1::function<void (Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> > &)>"> m_listInitializationFcn;  // 0x80
    xp2::Type<"std::__1::function<GameCore::AI::DiplomaticPreference (Database::IDatabaseQuery1 *)>"> m_primaryValueFcn;  // 0xb0
    xp2::Type<"std::__1::function<void (Database::IDatabaseQuery1 *, GameCore::AI::DiplomaticPreference &, bool)>"> m_modValueFcn;  // 0xe0
    xp2::Type<"std::__1::function<Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>"> m_listRetrievalFcn;  // 0x110
    GameCore::AI::DiplomaticPreference m_defaultValue;  // 0x140
};

template<> class Handler<xp2::Type<"GameCore::AI::TriggeredTreeInfo">> {
public:
    // XP2 declaration 0x2100de0
    Handler();
    // XP2 declaration 0x2101740
    ~Handler();
    // XP2 declaration 0x2103db0
    void Uninitialize();
    // XP2 declaration 0x21124a0
    static int GetIndexRow(Database::IDatabaseQuery1 * query);
    // XP2 declaration 0x21ddae0
    void AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue);
    // XP2 declaration 0x26e5c30
    // DWARF: void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    void ExecuteLeaderQuery(xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::LIST"> & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x26e5fe0
    // DWARF: void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    void ExecuteAgendaQuery(xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::LIST"> & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
private:
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_leaderQuery;  // 0x0
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_civilizationQuery;  // 0x8
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_agendaQuery;  // 0x10
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_listQuery;  // 0x18
    xp2::Type<"std::__1::function<int ()>"> m_countFcn;  // 0x20
    xp2::Type<"std::__1::function<int (int)>"> m_indexFcn;  // 0x50
    xp2::Type<"std::__1::function<void (Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1, 0> > &)>"> m_listInitializationFcn;  // 0x80
    xp2::Type<"std::__1::function<GameCore::AI::TriggeredTreeInfo (Database::IDatabaseQuery1 *)>"> m_primaryValueFcn;  // 0xb0
    xp2::Type<"std::__1::function<void (Database::IDatabaseQuery1 *, GameCore::AI::TriggeredTreeInfo &, bool)>"> m_modValueFcn;  // 0xe0
    xp2::Type<"std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>"> m_listRetrievalFcn;  // 0x110
    xp2::Type<"GameCore::AI::TriggeredTreeInfo"> m_defaultValue;  // 0x140
};

template<> class Handler<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> {
public:
    // XP2 declaration 0x1fe4280
    // DWARF: void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    void ExecuteLeaderQuery(xp2::Type<"GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::LIST"> & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x1fe4530
    // DWARF: void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    void ExecuteAgendaQuery(xp2::Type<"GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::LIST"> & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x2101220
    Handler();
    // XP2 declaration 0x2101350
    ~Handler();
    // XP2 declaration 0x2102850
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(const char * itemTable, const char * itemColumn, const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> & repository, GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>">);
    // XP2 declaration 0x2103e50
    void Uninitialize();
private:
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_leaderQuery;  // 0x0
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_civilizationQuery;  // 0x8
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_agendaQuery;  // 0x10
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_listQuery;  // 0x18
    xp2::Type<"std::__1::function<int ()>"> m_countFcn;  // 0x20
    xp2::Type<"std::__1::function<int (int)>"> m_indexFcn;  // 0x50
    xp2::Type<"std::__1::function<void (Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > &)>"> m_listInitializationFcn;  // 0x80
    xp2::Type<"std::__1::function<String::BasicT<String::BasicStringAlloc, ASCII> (Database::IDatabaseQuery1 *)>"> m_primaryValueFcn;  // 0xb0
    xp2::Type<"std::__1::function<void (Database::IDatabaseQuery1 *, String::BasicT<String::BasicStringAlloc, ASCII> &, bool)>"> m_modValueFcn;  // 0xe0
    xp2::Type<"std::__1::function<Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>"> m_listRetrievalFcn;  // 0x110
    xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> m_defaultValue;  // 0x140
};

template<> class Handler<xp2::Type<"bool">> {
public:
    // XP2 declaration 0x203a940
    // DWARF: void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<bool>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    void ExecuteLeaderQuery(xp2::Type<"GameCore::AI::Lists::Handler<bool>::LIST"> & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x203b170
    // DWARF: void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<bool>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    void ExecuteAgendaQuery(xp2::Type<"GameCore::AI::Lists::Handler<bool>::LIST"> & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x2100d90
    Handler();
    // XP2 declaration 0x21017f0
    ~Handler();
    // XP2 declaration 0x2102170
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(const char * itemTable, const char * itemColumn, const bool && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & repository, GameCore::AI::Lists::Handler<bool>::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const bool && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<bool>::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>">);
    // XP2 declaration 0x2102340
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(const char * itemTable, const char * itemColumn, const bool && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & repository, GameCore::AI::Lists::Handler<bool>::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const bool && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<bool>::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>">);
    // XP2 declaration 0x21024f0
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(const char * itemTable, const char * itemColumn, const bool && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & repository, GameCore::AI::Lists::Handler<bool>::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const bool && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<bool>::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>">);
    // XP2 declaration 0x2103d10
    void Uninitialize();
    // XP2 declaration 0x21dd940
    void AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue);
private:
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_leaderQuery;  // 0x0
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_civilizationQuery;  // 0x8
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_agendaQuery;  // 0x10
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_listQuery;  // 0x18
    xp2::Type<"std::__1::function<int ()>"> m_countFcn;  // 0x20
    xp2::Type<"std::__1::function<int (int)>"> m_indexFcn;  // 0x50
    xp2::Type<"std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > &)>"> m_listInitializationFcn;  // 0x80
    xp2::Type<"std::__1::function<bool (Database::IDatabaseQuery1 *)>"> m_primaryValueFcn;  // 0xb0
    xp2::Type<"std::__1::function<void (Database::IDatabaseQuery1 *, bool &, bool)>"> m_modValueFcn;  // 0xe0
    xp2::Type<"std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>"> m_listRetrievalFcn;  // 0x110
    bool m_defaultValue;  // 0x140
};

template<> class Handler<xp2::Type<"int">> {
public:
    // XP2 declaration 0x203ac30
    // DWARF: void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<int>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    void ExecuteLeaderQuery(xp2::Type<"GameCore::AI::Lists::Handler<int>::LIST"> & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x203b2e0
    // DWARF: void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<int>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    void ExecuteAgendaQuery(xp2::Type<"GameCore::AI::Lists::Handler<int>::LIST"> & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x2100d40
    Handler();
    // XP2 declaration 0x2101400
    ~Handler();
    // XP2 declaration 0x2101c40
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const int && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<int>::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>">);
    // XP2 declaration 0x2101e10
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const int && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<int>::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>">);
    // XP2 declaration 0x2101fc0
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const int && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<int>::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>">);
    // XP2 declaration 0x21026a0
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const int && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<int>::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>">);
    // XP2 declaration 0x2103800
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const int && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<int>::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>">);
    // XP2 declaration 0x21039b0
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const int && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<int>::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>">);
    // XP2 declaration 0x2103b60
    // DWARF: void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    void Initialize(const char * itemTable, const char * itemColumn, const int && defaultVal, const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>"> & repository, xp2::Type<"GameCore::AI::Lists::Handler<int>::LISTFUNC"> && list, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>">);
    // XP2 declaration 0x2103d60
    void Uninitialize();
    // XP2 declaration 0x2113d00
    static int GetRow(Database::IDatabaseQuery1 * query);
    // XP2 declaration 0x21ddc70
    void AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue);
private:
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_leaderQuery;  // 0x0
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_civilizationQuery;  // 0x8
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_agendaQuery;  // 0x10
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_listQuery;  // 0x18
    xp2::Type<"std::__1::function<int ()>"> m_countFcn;  // 0x20
    xp2::Type<"std::__1::function<int (int)>"> m_indexFcn;  // 0x50
    xp2::Type<"std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1, 0> > &)>"> m_listInitializationFcn;  // 0x80
    xp2::Type<"std::__1::function<int (Database::IDatabaseQuery1 *)>"> m_primaryValueFcn;  // 0xb0
    xp2::Type<"std::__1::function<void (Database::IDatabaseQuery1 *, int &, bool)>"> m_modValueFcn;  // 0xe0
    xp2::Type<"std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>"> m_listRetrievalFcn;  // 0x110
    int m_defaultValue;  // 0x140
};

} // namespace xp2::GameCore::AI::Lists
