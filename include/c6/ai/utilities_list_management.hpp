#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Factory
namespace GameCore::AI::Lists {
class Factory {
public:
    // XP2 declaration 0x21c2b80
    static std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > MakeLeaderQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    // XP2 declaration 0x21c2c30
    static std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > MakeCivilizationQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    // XP2 declaration 0x21c2ce0
    static std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > MakeAgendaQuery(const char * itemTable, const char * itemColumn, const char * systemName);
    // XP2 declaration 0x21c2d90
    static std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > MakeListQuery(const char * itemTable, const char * itemColumn, const char * systemName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<FixedPointT<8> >
namespace GameCore::AI::Lists {
class Handler<FixedPointT<8> > {
private:
    /* template argument T = FixedPointT<8> */
public:
    // XP2 declaration 0x21014a0
    ~Handler();
private:
    using LIST = Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >;
    using LISTFUNC = std::__1::function<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>;
public:
    // XP2 declaration 0x21011c0
    Handler();
    // XP2 declaration 0x2103ea0
    void Uninitialize();
    // XP2 declaration 0x21274d0
    void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<FixedPointT<8> >::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x2127350
    void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<FixedPointT<8> >::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x21dd620
    void AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue);
    // No separate body
    static int GetRow(Database::IDatabaseQuery1 *);
    // No separate body
    static int GetIndexRow(Database::IDatabaseQuery1 *);
private:
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_leaderQuery;  // offset 0x0
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_civilizationQuery;  // offset 0x8
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_agendaQuery;  // offset 0x10
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_listQuery;  // offset 0x18
    std::__1::function<int ()> m_countFcn;  // offset 0x20
    std::__1::function<int (int)> m_indexFcn;  // offset 0x50
    std::__1::function<void (Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > &)> m_listInitializationFcn;  // offset 0x80
    std::__1::function<FixedPointT<8> (Database::IDatabaseQuery1 *)> m_primaryValueFcn;  // offset 0xb0
    std::__1::function<void (Database::IDatabaseQuery1 *, FixedPointT<8> &, bool)> m_modValueFcn;  // offset 0xe0
    std::__1::function<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)> m_listRetrievalFcn;  // offset 0x110
    FixedPointT<8> m_defaultValue;  // offset 0x140
public:
    // XP2 declaration 0x2102a20
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list);
    // XP2 declaration 0x2102bf0
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list);
    // XP2 declaration 0x2102da0
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list);
    // XP2 declaration 0x2102f50
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(const char * itemTable, const char * itemColumn, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list);
    // XP2 declaration 0x2103100
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(const char * itemTable, const char * itemColumn, const char * systemName, const GameCore::FixedPoint && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & repository, GameCore::AI::Lists::Handler<FixedPointT<8> >::LISTFUNC && list);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>
namespace GameCore::AI::Lists {
class Handler<GameCore::AI::BoostSupport> {
private:
    /* template argument T = GameCore::AI::BoostSupport */
public:
    // XP2 declaration 0x2101690
    ~Handler();
private:
    using LIST = Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> >;
    using LISTFUNC = std::__1::function<Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>;
public:
    // XP2 declaration 0x2100f10
    Handler();
    // XP2 declaration 0x2103e00
    void Uninitialize();
    // XP2 declaration 0x1fcc350
    void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x1fcc660
    void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // No separate body
    void AddListDirectly(const char *, GameCore::Player::Instance &, GameCore::HandicapTypes, bool);
    // No separate body
    static int GetRow(Database::IDatabaseQuery1 *);
    // XP2 declaration 0x21139f0
    static int GetIndexRow(Database::IDatabaseQuery1 * query);
private:
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_leaderQuery;  // offset 0x0
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_civilizationQuery;  // offset 0x8
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_agendaQuery;  // offset 0x10
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_listQuery;  // offset 0x18
    std::__1::function<int ()> m_countFcn;  // offset 0x20
    std::__1::function<int (int)> m_indexFcn;  // offset 0x50
    std::__1::function<void (Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> > &)> m_listInitializationFcn;  // offset 0x80
    std::__1::function<GameCore::AI::BoostSupport (Database::IDatabaseQuery1 *)> m_primaryValueFcn;  // offset 0xb0
    std::__1::function<void (Database::IDatabaseQuery1 *, GameCore::AI::BoostSupport &, bool)> m_modValueFcn;  // offset 0xe0
    std::__1::function<Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)> m_listRetrievalFcn;  // offset 0x110
    GameCore::AI::BoostSupport m_defaultValue;  // offset 0x140
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>
namespace GameCore::AI::Lists {
class Handler<GameCore::AI::CitySiteEvaluation> {
private:
    /* template argument T = GameCore::AI::CitySiteEvaluation */
public:
    // XP2 declaration 0x2101540
    ~Handler();
private:
    using LIST = Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1, 0> >;
    using LISTFUNC = std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>;
public:
    // XP2 declaration 0x2101090
    Handler();
    // No separate body
    void Uninitialize();
    // XP2 declaration 0x2126580
    void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x2126830
    void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x21dd7b0
    void AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue);
    // No separate body
    static int GetRow(Database::IDatabaseQuery1 *);
    // No separate body
    static int GetIndexRow(Database::IDatabaseQuery1 *);
private:
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_leaderQuery;  // offset 0x0
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_civilizationQuery;  // offset 0x8
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_agendaQuery;  // offset 0x10
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_listQuery;  // offset 0x18
    std::__1::function<int ()> m_countFcn;  // offset 0x20
    std::__1::function<int (int)> m_indexFcn;  // offset 0x50
    std::__1::function<void (Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1, 0> > &)> m_listInitializationFcn;  // offset 0x80
    std::__1::function<GameCore::AI::CitySiteEvaluation (Database::IDatabaseQuery1 *)> m_primaryValueFcn;  // offset 0xb0
    std::__1::function<void (Database::IDatabaseQuery1 *, GameCore::AI::CitySiteEvaluation &, bool)> m_modValueFcn;  // offset 0xe0
    std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)> m_listRetrievalFcn;  // offset 0x110
    GameCore::AI::CitySiteEvaluation m_defaultValue;  // offset 0x140
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>
namespace GameCore::AI::Lists {
class Handler<GameCore::AI::DiplomaticPreference> {
private:
    /* template argument T = GameCore::AI::DiplomaticPreference */
public:
    // XP2 declaration 0x21015f0
    ~Handler();
private:
    using LIST = Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> >;
    using LISTFUNC = std::__1::function<Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>;
public:
    // XP2 declaration 0x2101040
    Handler();
    // No separate body
    void Uninitialize();
    // XP2 declaration 0x206e330
    void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x206ee80
    void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // No separate body
    void AddListDirectly(const char *, GameCore::Player::Instance &, GameCore::HandicapTypes, bool);
    // No separate body
    static int GetRow(Database::IDatabaseQuery1 *);
    // No separate body
    static int GetIndexRow(Database::IDatabaseQuery1 *);
private:
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_leaderQuery;  // offset 0x0
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_civilizationQuery;  // offset 0x8
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_agendaQuery;  // offset 0x10
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_listQuery;  // offset 0x18
    std::__1::function<int ()> m_countFcn;  // offset 0x20
    std::__1::function<int (int)> m_indexFcn;  // offset 0x50
    std::__1::function<void (Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> > &)> m_listInitializationFcn;  // offset 0x80
    std::__1::function<GameCore::AI::DiplomaticPreference (Database::IDatabaseQuery1 *)> m_primaryValueFcn;  // offset 0xb0
    std::__1::function<void (Database::IDatabaseQuery1 *, GameCore::AI::DiplomaticPreference &, bool)> m_modValueFcn;  // offset 0xe0
    std::__1::function<Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)> m_listRetrievalFcn;  // offset 0x110
    GameCore::AI::DiplomaticPreference m_defaultValue;  // offset 0x140
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>
namespace GameCore::AI::Lists {
class Handler<GameCore::AI::TriggeredTreeInfo> {
private:
    /* template argument T = GameCore::AI::TriggeredTreeInfo */
public:
    // XP2 declaration 0x2101740
    ~Handler();
private:
    using LIST = Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1, 0> >;
    using LISTFUNC = std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>;
public:
    // XP2 declaration 0x2100de0
    Handler();
    // XP2 declaration 0x2103db0
    void Uninitialize();
    // XP2 declaration 0x26e5c30
    void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x26e5fe0
    void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x21ddae0
    void AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue);
    // No separate body
    static int GetRow(Database::IDatabaseQuery1 *);
    // XP2 declaration 0x21124a0
    static int GetIndexRow(Database::IDatabaseQuery1 * query);
private:
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_leaderQuery;  // offset 0x0
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_civilizationQuery;  // offset 0x8
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_agendaQuery;  // offset 0x10
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_listQuery;  // offset 0x18
    std::__1::function<int ()> m_countFcn;  // offset 0x20
    std::__1::function<int (int)> m_indexFcn;  // offset 0x50
    std::__1::function<void (Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1, 0> > &)> m_listInitializationFcn;  // offset 0x80
    std::__1::function<GameCore::AI::TriggeredTreeInfo (Database::IDatabaseQuery1 *)> m_primaryValueFcn;  // offset 0xb0
    std::__1::function<void (Database::IDatabaseQuery1 *, GameCore::AI::TriggeredTreeInfo &, bool)> m_modValueFcn;  // offset 0xe0
    std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)> m_listRetrievalFcn;  // offset 0x110
    GameCore::AI::TriggeredTreeInfo m_defaultValue;  // offset 0x140
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >
namespace GameCore::AI::Lists {
class Handler<String::BasicT<String::BasicStringAlloc, ASCII> > {
private:
    /* template argument T = String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> */
public:
    // XP2 declaration 0x2101350
    ~Handler();
private:
    using LIST = Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >;
    using LISTFUNC = std::__1::function<Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>;
public:
    // XP2 declaration 0x2101220
    Handler();
    // XP2 declaration 0x2102850
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(const char * itemTable, const char * itemColumn, const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> & repository, GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::LISTFUNC && list);
    // XP2 declaration 0x2103e50
    void Uninitialize();
    // XP2 declaration 0x1fe4280
    void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x1fe4530
    void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // No separate body
    void AddListDirectly(const char *, GameCore::Player::Instance &, GameCore::HandicapTypes, bool);
    // No separate body
    static int GetRow(Database::IDatabaseQuery1 *);
    // No separate body
    static int GetIndexRow(Database::IDatabaseQuery1 *);
private:
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_leaderQuery;  // offset 0x0
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_civilizationQuery;  // offset 0x8
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_agendaQuery;  // offset 0x10
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_listQuery;  // offset 0x18
    std::__1::function<int ()> m_countFcn;  // offset 0x20
    std::__1::function<int (int)> m_indexFcn;  // offset 0x50
    std::__1::function<void (Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > &)> m_listInitializationFcn;  // offset 0x80
    std::__1::function<String::BasicT<String::BasicStringAlloc, ASCII> (Database::IDatabaseQuery1 *)> m_primaryValueFcn;  // offset 0xb0
    std::__1::function<void (Database::IDatabaseQuery1 *, String::BasicT<String::BasicStringAlloc, ASCII> &, bool)> m_modValueFcn;  // offset 0xe0
    std::__1::function<Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)> m_listRetrievalFcn;  // offset 0x110
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> m_defaultValue;  // offset 0x140
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<bool>
namespace GameCore::AI::Lists {
class Handler<bool> {
private:
    /* template argument T = bool */
public:
    // XP2 declaration 0x21017f0
    ~Handler();
private:
    using LIST = Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >;
    using LISTFUNC = std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>;
public:
    // XP2 declaration 0x2100d90
    Handler();
    // XP2 declaration 0x2102170
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(const char * itemTable, const char * itemColumn, const bool && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & repository, GameCore::AI::Lists::Handler<bool>::LISTFUNC && list);
    // XP2 declaration 0x2102340
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(const char * itemTable, const char * itemColumn, const bool && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & repository, GameCore::AI::Lists::Handler<bool>::LISTFUNC && list);
    // XP2 declaration 0x21024f0
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(const char * itemTable, const char * itemColumn, const bool && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & repository, GameCore::AI::Lists::Handler<bool>::LISTFUNC && list);
    // XP2 declaration 0x2103d10
    void Uninitialize();
    // XP2 declaration 0x203a940
    void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<bool>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x203b170
    void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<bool>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x21dd940
    void AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue);
    // No separate body
    static int GetRow(Database::IDatabaseQuery1 *);
    // No separate body
    static int GetIndexRow(Database::IDatabaseQuery1 *);
private:
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_leaderQuery;  // offset 0x0
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_civilizationQuery;  // offset 0x8
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_agendaQuery;  // offset 0x10
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_listQuery;  // offset 0x18
    std::__1::function<int ()> m_countFcn;  // offset 0x20
    std::__1::function<int (int)> m_indexFcn;  // offset 0x50
    std::__1::function<void (Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > &)> m_listInitializationFcn;  // offset 0x80
    std::__1::function<bool (Database::IDatabaseQuery1 *)> m_primaryValueFcn;  // offset 0xb0
    std::__1::function<void (Database::IDatabaseQuery1 *, bool &, bool)> m_modValueFcn;  // offset 0xe0
    std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)> m_listRetrievalFcn;  // offset 0x110
    bool m_defaultValue;  // offset 0x140
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Lists::Handler<int>
namespace GameCore::AI::Lists {
class Handler<int> {
private:
    /* template argument T = int */
public:
    // XP2 declaration 0x2101400
    ~Handler();
private:
    using LIST = Types::Vector<int, Types::LinearAlloc::Default<1, 0> >;
    using LISTFUNC = std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)>;
public:
    // XP2 declaration 0x2100d40
    Handler();
    // XP2 declaration 0x2103d60
    void Uninitialize();
    // XP2 declaration 0x203ac30
    void ExecuteLeaderQuery(GameCore::AI::Lists::Handler<int>::LIST & list, const char * leaderName, GameCore::CivilizationTypes civ, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x203b2e0
    void ExecuteAgendaQuery(GameCore::AI::Lists::Handler<int>::LIST & list, GameCore::AgendaTypes agenda, GameCore::HandicapTypes handicap);
    // XP2 declaration 0x21ddc70
    void AddListDirectly(const char * listName, GameCore::Player::Instance & player, GameCore::HandicapTypes handicap, bool removeValue);
    // XP2 declaration 0x2113d00
    static int GetRow(Database::IDatabaseQuery1 * query);
    // No separate body
    static int GetIndexRow(Database::IDatabaseQuery1 *);
private:
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_leaderQuery;  // offset 0x0
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_civilizationQuery;  // offset 0x8
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_agendaQuery;  // offset 0x10
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_listQuery;  // offset 0x18
    std::__1::function<int ()> m_countFcn;  // offset 0x20
    std::__1::function<int (int)> m_indexFcn;  // offset 0x50
    std::__1::function<void (Types::Vector<int, Types::LinearAlloc::Default<1, 0> > &)> m_listInitializationFcn;  // offset 0x80
    std::__1::function<int (Database::IDatabaseQuery1 *)> m_primaryValueFcn;  // offset 0xb0
    std::__1::function<void (Database::IDatabaseQuery1 *, int &, bool)> m_modValueFcn;  // offset 0xe0
    std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1, 0> > &(GameCore::Player::Instance &)> m_listRetrievalFcn;  // offset 0x110
    int m_defaultValue;  // offset 0x140
public:
    // XP2 declaration 0x2101c40
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    // XP2 declaration 0x2101e10
    void Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    // XP2 declaration 0x2101fc0
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    // XP2 declaration 0x21026a0
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    // XP2 declaration 0x2103800
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    // XP2 declaration 0x21039b0
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
    // XP2 declaration 0x2103b60
    void Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(const char * itemTable, const char * itemColumn, const int && defaultVal, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & repository, GameCore::AI::Lists::Handler<int>::LISTFUNC && list);
};
}
#endif // XP2 scaffold
